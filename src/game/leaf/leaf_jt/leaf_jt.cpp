#include "game/ui/video_options.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/multisample_quality.hpp"
// Leaf group jt: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>
#include <limits>

namespace {

// cvttss2si: truncation toward zero, with the x86 "integer indefinite" 0x80000000 for
// NaN and out-of-range values.
std::int32_t Truncate_Float(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) {
        return std::numeric_limits<std::int32_t>::min();
    }
    return static_cast<std::int32_t>(value);
}

// cvttss2si with a 64-bit destination (0x8000000000000000 for NaN and out-of-range
// values); 0x140150570 keeps only the low byte of it.
std::int64_t Truncate_Float_64(float value) {
    if (!(value >= -9223372036854775808.0f && value < 9223372036854775808.0f)) {
        return std::numeric_limits<std::int64_t>::min();
    }
    return static_cast<std::int64_t>(value);
}

// ---- Cell index helpers (0x140136190) ----------------------------------------------
// Floors a scaled coordinate the way the original does: truncate, and when the
// truncated int is not equal to the value, subtract one for a negative value (sign
// bit of the value). The result is converted once more, as the original converts the
// adjusted float again.
std::int32_t Floor_Cell_Coordinate(float value) {
    std::int32_t truncated = Truncate_Float(value);
    float converted = value;
    if (truncated != std::numeric_limits<std::int32_t>::min() &&
        static_cast<float>(truncated) != value) {
        truncated -= std::signbit(value) ? 1 : 0;
        converted = static_cast<float>(truncated);
    }
    return Truncate_Float(converted);
}

// Clamps a cell index to [0, last]: negative values become 0, larger values last.
std::int32_t Clamp_Cell_Index(std::int32_t index, std::int32_t last) {
    if (index < 0) return 0;
    return index > last ? last : index;
}

// ---- Record array owner (0x140073a50, 0x140073c30) --------------------------------
// The owner keeps two arrays of 0x1d8-byte records: array A at +0x2d0 (begin) and +0x2d8
// (end), array B at +0x2b8 (begin) and +0x2c0 (end). The flag at +0x344 enables scanning
// both arrays; the flag at +0x210 selects the array-A path in 0x140073c30.
struct Slot_Record {
    std::uint8_t Unknown_00[0x90];
    std::int32_t Kind_90;         // 0..8 selects a slot in the lookup table
    std::int32_t Group_94;        // group id counted per slot in 0x140073c30
    std::uint8_t Unknown_98[0x8];
    std::int32_t Order_A0;        // ordering key, -1 when unset
    std::uint8_t Unknown_A4[0x1c];
    std::uint8_t Flag_C0;         // nonzero blocks the lookup
    std::uint8_t Unknown_C1[0x1d8 - 0xc1];
};
static_assert(sizeof(Slot_Record) == 0x1d8);
static_assert(offsetof(Slot_Record, Kind_90) == 0x90);
static_assert(offsetof(Slot_Record, Group_94) == 0x94);
static_assert(offsetof(Slot_Record, Order_A0) == 0xa0);
static_assert(offsetof(Slot_Record, Flag_C0) == 0xc0);

struct Slot_Owner {
    std::uint8_t Unknown_00[0x210];
    std::int32_t Flag_210;        // == 1 selects the array-A path in 0x140073c30
    std::uint8_t Unknown_214[0x2b8 - 0x214];
    Slot_Record* B_Begin;         // +0x2b8
    Slot_Record* B_End;           // +0x2c0 (byte end)
    std::uint8_t Unknown_2c8[0x2d0 - 0x2c8];
    Slot_Record* A_Begin;         // +0x2d0
    Slot_Record* A_End;           // +0x2d8 (byte end)
    std::uint8_t Unknown_2e0[0x344 - 0x2e0];
    std::uint8_t Scan_Enabled_344; // nonzero: both arrays are scanned
};
static_assert(offsetof(Slot_Owner, Flag_210) == 0x210);
static_assert(offsetof(Slot_Owner, B_Begin) == 0x2b8);
static_assert(offsetof(Slot_Owner, B_End) == 0x2c0);
static_assert(offsetof(Slot_Owner, A_Begin) == 0x2d0);
static_assert(offsetof(Slot_Owner, A_End) == 0x2d8);
static_assert(offsetof(Slot_Owner, Scan_Enabled_344) == 0x344);

// Element count of a record range: the original divides the byte span by 0x1d8 with a
// signed magic multiply, which truncates toward zero like this division.
std::int32_t Record_Count(const Slot_Record* begin, const Slot_Record* end) {
    const std::int64_t bytes = reinterpret_cast<const std::uint8_t*>(end) -
                               reinterpret_cast<const std::uint8_t*>(begin);
    return static_cast<std::int32_t>(bytes / 0x1d8);
}

}  // namespace

// 0x140073a50 (original name unknown). Argument 2 is a kind (0..8). Records of both
// arrays with Kind_90 in 0..8 are collected per kind (array A skips index skip_a, array
// B skips index skip_b; the last record wins). Returns kind when that kind has no record
// or the lookup is refused. Otherwise returns the first missing kind in 0..8 (or kind
// when all nine are present), and when a missing kind is found, writes the record of
// kind and that count through the two out pointers.
std::int32_t Kind_Slot_Lookup_Impl(Slot_Owner* owner, std::int32_t kind, std::int32_t skip_a,
                                    std::int32_t skip_b, Slot_Record** out_record,
                                    std::int32_t* out_count) {
    if (static_cast<std::uint32_t>(kind) > 8) return kind;

    bool present[9] = {};
    Slot_Record* by_kind[9] = {};
    if (owner->Scan_Enabled_344 != 0) {
        Slot_Record* const a_begin = owner->A_Begin;
        const std::int32_t a_count = Record_Count(a_begin, owner->A_End);
        for (std::int32_t i = 0; i < a_count; ++i) {
            if (i == skip_a) continue;
            const std::int32_t k = a_begin[i].Kind_90;
            if (static_cast<std::uint32_t>(k) <= 8) {
                present[k] = true;
                by_kind[k] = &a_begin[i];
            }
        }
        Slot_Record* const b_begin = owner->B_Begin;
        const std::int32_t b_count = Record_Count(b_begin, owner->B_End);
        for (std::int32_t i = 0; i < b_count; ++i) {
            if (i == skip_b) continue;
            const std::int32_t k = b_begin[i].Kind_90;
            if (static_cast<std::uint32_t>(k) <= 8) {
                present[k] = true;
                by_kind[k] = &b_begin[i];
            }
        }
    }

    if (!present[kind]) return kind;

    // The record for kind must be ordered after the record at index skip_a of array A
    // (a skip_a of -1 refuses the lookup). A refused lookup goes to the tail below.
    Slot_Record* const record = by_kind[kind];
    if (skip_a != -1 && record != nullptr && record->Order_A0 != -1 &&
        record->Flag_C0 == 0 && record->Order_A0 > owner->A_Begin[skip_a].Order_A0) {
        for (std::int32_t k = 0; k < 9; ++k) {
            if (!present[k]) {
                *out_count = k;
                *out_record = record;
                return kind;
            }
        }
    }

    // Tail: the first missing kind, or kind when every kind is present.
    if (!present[0]) return 0;
    for (std::int32_t k = 0; k < 9; ++k) {
        if (!present[k]) return k;
    }
    return kind;
}

// 0x140073c30 (original name unknown). Picks the group slot for a slot index: when the
// flag at +0x210 is 1 and array A has at least two records, slot + 1 (wrapping to 0 at
// the global limit) is returned if the neighbour record at index b ^ 1 has the same
// group. Otherwise, with slot in [0, limit), the group counts of both arrays (skipping
// indices b and c) are taken: a slot with four or more members is replaced by the first
// slot below the limit with fewer than four. Any other case returns slot.
std::int32_t Group_Slot_Advance(Slot_Owner* owner, std::int32_t slot, std::int32_t b,
                                std::int32_t c) {
    const std::int32_t limit = engine::factions::Primary().Objects.ActiveCount;

    if (owner->Flag_210 == 1) {
        const std::int32_t a_count = Record_Count(owner->A_Begin, owner->A_End);
        if (static_cast<std::uint64_t>(static_cast<std::int64_t>(a_count)) < 2) return slot;
        if (b > 1) return slot;
        const std::int64_t neighbour_index = static_cast<std::int64_t>(b ^ 1);
        const Slot_Record* const neighbour = reinterpret_cast<const Slot_Record*>(
            reinterpret_cast<const std::uint8_t*>(owner->A_Begin) + neighbour_index * 0x1d8);
        if (neighbour->Group_94 == slot) {
            slot = slot + 1;
            if (slot >= limit) slot = 0;
        }
        return slot;
    }

    if (slot < 0) return slot;
    if (slot >= limit) return slot;

    std::int32_t counts[32] = {};
    if (owner->Scan_Enabled_344 != 0) {
        const std::int32_t a_count = Record_Count(owner->A_Begin, owner->A_End);
        for (std::int32_t i = 0; i < a_count; ++i) {
            if (i == b) continue;
            const std::int32_t g = owner->A_Begin[i].Group_94;
            if (g >= 0 && g < limit) ++counts[g];
        }
        const std::int32_t b_count = Record_Count(owner->B_Begin, owner->B_End);
        for (std::int32_t i = 0; i < b_count; ++i) {
            if (i == c) continue;
            const std::int32_t g = owner->B_Begin[i].Group_94;
            if (g >= 0 && g < limit) ++counts[g];
        }
    }

    if (counts[slot] < 4) return slot;
    for (std::int32_t k = 0; k < limit; ++k) {
        if (counts[k] < 4) return k;
    }
    return slot;
}

namespace {

// ---- Insertion sort of entries by holder name (0x1400da4c0) ----------------------
// Each entry keeps a pointer to a holder at +0x298; the holder's game WString name sits
// at +0x140. The order is the wide-string order (unsigned 16-bit units, then length).
struct Named_Holder {
    std::uint8_t Unknown_00[0x140];
    game_stl::WString Name;
};
static_assert(offsetof(Named_Holder, Name) == 0x140);

struct Named_Entry {
    std::uint8_t Unknown_00[0x298];
    Named_Holder* Holder;
};
static_assert(offsetof(Named_Entry, Holder) == 0x298);

// Strict weak order used by the sort: x < y.
bool Named_Entry_Less(const Named_Entry* x, const Named_Entry* y) {
    const game_stl::WString& xs = x->Holder->Name;
    const game_stl::WString& ys = y->Holder->Name;
    const std::uint64_t common = xs.Size < ys.Size ? xs.Size : ys.Size;
    const std::uint16_t* xc = reinterpret_cast<const std::uint16_t*>(xs.c_str());
    const std::uint16_t* yc = reinterpret_cast<const std::uint16_t*>(ys.c_str());
    for (std::uint64_t i = 0; i < common; ++i) {
        if (xc[i] != yc[i]) return xc[i] < yc[i];
    }
    return xs.Size < ys.Size;
}

}  // namespace

// 0x1400da4c0 (original name unknown): insertion sort of the pointer range [first, last)
// by Named_Entry_Less. The first element that sorts before *first moves to the front
// with a block move; the others slide down while they sort before their predecessor.
// Returns last in rax.
void** Sort_Entries_By_Holder_Name(void** first, void** last) {
    if (first == last) return last;
    for (void** it = first + 1; it != last; ++it) {
        Named_Entry* const value = static_cast<Named_Entry*>(*it);
        if (Named_Entry_Less(value, static_cast<Named_Entry*>(*first))) {
            std::memmove(first + 1, first, static_cast<std::size_t>(
                reinterpret_cast<std::uint8_t*>(it) - reinterpret_cast<std::uint8_t*>(first)));
            *first = value;
            continue;
        }
        void** slot = it;
        void** hole = it;
        for (;;) {
            Named_Entry* const previous = static_cast<Named_Entry*>(slot[-1]);
            slot = slot - 1;
            if (!Named_Entry_Less(value, previous)) break;
            *hole = previous;
            hole = slot;
        }
        *hole = value;
    }
    return last;
}

// 0x140127b50 (original name unknown): the anti-alias slider level. Builds the key
// "IDC_ANTI_ALIAS_SLIDER" (21 characters, in a 0x20-byte heap block), reads the float
// field of the global object at 0x140a78510 under the id at 0x140a12318, frees the key
// and returns trunc((engine::graphics::Multisample_Quality_Levels() - 1) * value + 0.5).
std::int32_t Anti_Alias_Slider_Level() {
    game_stl::String key;
    static constexpr char anti_alias_key[] = "IDC_ANTI_ALIAS_SLIDER";
    auto* text = static_cast<char*>(game_stl::Allocate_Bytes(0x20));
    std::memcpy(text, anti_alias_key, 16);
    std::memcpy(text + 16, anti_alias_key + 16, 4);
    text[20] = anti_alias_key[20];
    text[21] = 0;
    key.Pointer = text;
    key.Size = 0x15;
    key.Capacity = 0x1f;

    // The field reader takes the game's std::string layout (identical to game_stl::String).
    const float value = leaf::Find_Float_Field_By_Id_And_Key(
        engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Video_Options().Id,
        reinterpret_cast<const std::string*>(&key));
    game_stl::Tidy(&key);

    const std::int32_t mode = engine::graphics::Multisample_Quality_Levels();
    const float scaled = static_cast<float>(mode - 1) * value;
    return Truncate_Float(scaled + 0.5f);
}

// 0x140136190 (original name unknown). The object holds the cell counts at +0x10 and
// +0x14 and a scale at +0xa0. The point (x, y) with radius z gives four scaled cell
// coordinates (x - z, y - z, x + z, y + z); they are floored, clamped into the grid
// (the x ones to count_x - 1, the y ones to count_y - 1) and stored through the four
// optional out pointers: (x - z) and (y - z) for the minimum corner and (x + z), (y + z)
// plus one for the maximum corner. Returns the fourth out pointer, as rax holds it.
namespace {
struct Cell_Grid {
    std::uint8_t Unknown_00[0x10];
    std::int32_t Count_X_10;
    std::int32_t Count_Y_14;
    std::uint8_t Unknown_18[0x88];
    float Scale_A0;
};
static_assert(offsetof(Cell_Grid, Count_Y_14) == 0x14);
static_assert(offsetof(Cell_Grid, Scale_A0) == 0xa0);
}  // namespace

std::int32_t* Cell_Range_Indices(Cell_Grid* grid, float x, float y, float z,
                                 std::int32_t* out_min_x, std::int32_t* out_max_x,
                                 std::int32_t* out_min_y, std::int32_t* out_max_y) {
    const float scale = grid->Scale_A0;
    const std::int32_t last_x = grid->Count_X_10 - 1;
    const std::int32_t last_y = grid->Count_Y_14 - 1;

    const std::int32_t min_x = Floor_Cell_Coordinate((x - z) * scale);
    const std::int32_t min_y = Floor_Cell_Coordinate((y - z) * scale);
    const std::int32_t max_x = Floor_Cell_Coordinate((x + z) * scale);
    const std::int32_t max_y = Floor_Cell_Coordinate((y + z) * scale);

    const std::int32_t out_1 = Clamp_Cell_Index(min_x, last_x);
    const std::int32_t out_2 = Clamp_Cell_Index(static_cast<std::int32_t>(
                                   static_cast<std::uint32_t>(max_x) + 1u), last_x);
    const std::int32_t out_3 = Clamp_Cell_Index(min_y, last_y);
    const std::int32_t out_4 = Clamp_Cell_Index(static_cast<std::int32_t>(
                                   static_cast<std::uint32_t>(max_y) + 1u), last_y);

    if (out_min_x != nullptr) *out_min_x = out_1;
    if (out_max_x != nullptr) *out_max_x = out_2;
    if (out_min_y != nullptr) *out_min_y = out_3;
    if (out_max_y != nullptr) *out_max_y = out_4;
    return out_max_y;
}

// 0x140136320 (original name unknown): the same four floored cell coordinates as
// 0x140136190, but the clamps use the counts themselves (not count - 1), and the second
// radius is a float stack argument (the fifth). Returns the value stored through the
// fourth out pointer (rax holds it).
std::int32_t Cell_Range_Indices_Counts(Cell_Grid* grid, float x, float y, float radius_x,
                                       float radius_y, std::int32_t* out_min_x,
                                       std::int32_t* out_max_x, std::int32_t* out_min_y,
                                       std::int32_t* out_max_y) {
    const float scale = grid->Scale_A0;
    const std::int32_t count_x = grid->Count_X_10;
    const std::int32_t count_y = grid->Count_Y_14;

    const std::int32_t min_x = Floor_Cell_Coordinate((x - radius_x) * scale);
    const std::int32_t min_y = Floor_Cell_Coordinate((y - radius_y) * scale);
    const std::int32_t max_x = Floor_Cell_Coordinate((x + radius_x) * scale);
    const std::int32_t max_y = Floor_Cell_Coordinate((y + radius_y) * scale);

    const std::int32_t out_1 = Clamp_Cell_Index(min_x, count_x);
    const std::int32_t out_2 = Clamp_Cell_Index(static_cast<std::int32_t>(
                                   static_cast<std::uint32_t>(max_x) + 1u), count_x);
    const std::int32_t out_3 = Clamp_Cell_Index(min_y, count_y);
    const std::int32_t out_4 = Clamp_Cell_Index(static_cast<std::int32_t>(
                                   static_cast<std::uint32_t>(max_y) + 1u), count_y);

    if (out_min_x != nullptr) *out_min_x = out_1;
    if (out_max_x != nullptr) *out_max_x = out_2;
    if (out_min_y != nullptr) *out_min_y = out_3;
    if (out_max_y != nullptr) *out_max_y = out_4;
    return out_4;
}

// 0x140150570 (original name unknown), no return value. The owner (parent object at
// +0x20) keeps a float B at +0x2e0 of the parent, and its own floats C (+0x148), A
// (+0x150), factor E (+0xb0), G, H, I (+0xb8, +0xbc, +0xc0) and a kind (+0x21c). A
// flag at +0xe4 suppresses the whole update. D = B - C is stored at +0x14c; the factor
// is (A - D) / A * E when A > 0 and D <= A, 0 (and the flag is set) when A > 0 and
// D > A, and E when A <= 0. The kind selects a mirror of G, H, I (1 and 4: around 1.0
// with the factor; 3 and 6: around 1.0 with the factor added; 12: packs the factor only
// into +0xfc with the value at +0x218; others: none). The four colours are packed into
// the dword at +0xfc as bytes factor, G, H, I (times 255) from high to low.
struct Packed_Parent {
    std::uint8_t Unknown_00[0x2e0];
    float Value_2e0;
};
static_assert(offsetof(Packed_Parent, Value_2e0) == 0x2e0);

struct Packed_Owner {
    std::uint8_t Unknown_00[0x20];
    Packed_Parent* Parent_20;
    std::uint8_t Unknown_28[0xb0 - 0x28];
    float Factor_B0;
    std::uint8_t Unknown_b4[0xb8 - 0xb4];
    float Ch_B8;
    float Ch_BC;
    float Ch_C0;
    std::uint8_t Unknown_c4[0xe4 - 0xc4];
    std::uint8_t Flag_E4;
    std::uint8_t Unknown_e5[0xfc - 0xe5];
    std::uint32_t Packed_FC;
    std::uint8_t Unknown_100[0x148 - 0x100];
    float Span_C_148;
    float Adj_14c;
    float Span_A_150;
    std::uint8_t Unknown_154[0x218 - 0x154];
    std::int32_t Value_218;
    std::int32_t Kind_21c;
};
static_assert(offsetof(Packed_Owner, Factor_B0) == 0xb0);
static_assert(offsetof(Packed_Owner, Ch_B8) == 0xb8);
static_assert(offsetof(Packed_Owner, Flag_E4) == 0xe4);
static_assert(offsetof(Packed_Owner, Packed_FC) == 0xfc);
static_assert(offsetof(Packed_Owner, Span_C_148) == 0x148);
static_assert(offsetof(Packed_Owner, Adj_14c) == 0x14c);
static_assert(offsetof(Packed_Owner, Span_A_150) == 0x150);
static_assert(offsetof(Packed_Owner, Value_218) == 0x218);
static_assert(offsetof(Packed_Owner, Kind_21c) == 0x21c);

void Update_Packed_Byte_Quad(Packed_Owner* self) {
    if (self->Flag_E4 != 0) return;
    Packed_Parent* const parent = self->Parent_20;

    const float a = self->Span_A_150;
    const float d = parent->Value_2e0 - self->Span_C_148;
    self->Adj_14c = d;

    float factor = 0.0f;
    const bool a_positive = a > 0.0f;
    if (a_positive && d > a) {
        self->Flag_E4 = 1;
    } else if (!a_positive) {
        factor = self->Factor_B0;
    } else {
        factor = ((a - d) / a) * self->Factor_B0;
    }

    const float c1 = 1.0f;     // .rdata 0x1407ffaf8
    const float c255 = 255.0f;  // .rdata 0x1408054e8
    float g = self->Ch_B8;
    float h = self->Ch_BC;
    float i = self->Ch_C0;
    const std::int32_t kind = self->Kind_21c;
    if (kind == 1 || kind == 4) {
        g = c1 - ((c1 - g) + (c1 - factor));
        h = c1 - ((c1 - h) + (c1 - factor));
        i = c1 - ((c1 - i) + (c1 - factor));
    } else if (kind == 3 || kind == 6) {
        g = (c1 - g) + (c1 - factor);
        h = (c1 - h) + (c1 - factor);
        i = (c1 - i) + (c1 - factor);
    } else if (kind == 12) {
        if (parent == nullptr) return;
        // The top byte of the dword is cleared, then set to the converted factor.
        const std::uint32_t low = static_cast<std::uint32_t>(self->Value_218) & 0x00ffffffu;
        const std::uint32_t top = static_cast<std::uint32_t>(Truncate_Float_64(factor * c255)) & 0xffu;
        self->Packed_FC = low | (top << 24);
        return;
    }

    const std::uint32_t factor_byte = static_cast<std::uint32_t>(Truncate_Float_64(factor * c255)) & 0xffu;
    const std::uint32_t g_byte = static_cast<std::uint32_t>(Truncate_Float_64(g * c255)) & 0xffu;
    const std::uint32_t h_byte = static_cast<std::uint32_t>(Truncate_Float_64(h * c255)) & 0xffu;
    const std::uint32_t i_byte = static_cast<std::uint32_t>(Truncate_Float_64(i * c255)) & 0xffu;
    self->Packed_FC = (factor_byte << 24) | (g_byte << 16) | (h_byte << 8) | i_byte;
}

// ---- Cursor scan over linked objects (0x140041ca0) ---------------------------------
// The list keeps its count at +0x30, a cursor (index at +0x38, node at +0x40) and the
// head node at +0x10. A node's value is an object at value - 0x18. Each object has a
// list at +0x298 (count at +0xc48 of that list), a flag at +0x33c and an element list
// at +0x2d0 (count at +0x10).
struct Cursor_Node {
    std::uint8_t Unknown_00[0x8];
    Cursor_Node* Next_08;
    std::uint8_t Unknown_10[0x8];
    std::uintptr_t Value_18;
};
static_assert(offsetof(Cursor_Node, Next_08) == 0x8);
static_assert(offsetof(Cursor_Node, Value_18) == 0x18);

struct Cursor_List {
    std::uint8_t Unknown_00[0x10];
    Cursor_Node* Head_10;
    std::uint8_t Unknown_18[0x18];
    std::int32_t Count_30;
    std::uint8_t Unknown_34[0x4];
    std::int32_t Index_38;
    Cursor_Node* Node_40;
};
static_assert(offsetof(Cursor_List, Head_10) == 0x10);
static_assert(offsetof(Cursor_List, Count_30) == 0x30);
static_assert(offsetof(Cursor_List, Index_38) == 0x38);
static_assert(offsetof(Cursor_List, Node_40) == 0x40);

struct Scan_Entry_List {
    std::uint8_t Unknown_00[0xc48];
    std::int32_t Count_c48;
};
static_assert(offsetof(Scan_Entry_List, Count_c48) == 0xc48);

struct Scan_Entry {
    std::uint8_t Unknown_00[0x45];
    std::uint8_t Flag_45;
};
static_assert(offsetof(Scan_Entry, Flag_45) == 0x45);

struct Scan_Element_List {
    std::uint8_t Unknown_00[0x10];
    std::int32_t Count_10;
};
static_assert(offsetof(Scan_Element_List, Count_10) == 0x10);

struct Scan_Link {
    std::uint8_t Unknown_00[0x45];
    std::uint8_t Flag_45;
};
static_assert(offsetof(Scan_Link, Flag_45) == 0x45);

struct Scan_Child {
    std::uint8_t Unknown_00[0x48];
    std::int32_t Level_48;
    std::uint8_t Unknown_4c;
    std::uint8_t Flag_4d;
    std::uint8_t Unknown_4e[0x210 - 0x4e];
    Scan_Link* Link_210;
};
static_assert(offsetof(Scan_Child, Level_48) == 0x48);
static_assert(offsetof(Scan_Child, Flag_4d) == 0x4d);
static_assert(offsetof(Scan_Child, Link_210) == 0x210);

struct Scan_Element {
    std::uint8_t Unknown_00[0x20];
    Scan_Child* Child_20;
    float Value_28;
};
static_assert(offsetof(Scan_Element, Value_28) == 0x28);

struct Scan_Object {
    std::uint8_t Unknown_00[0x298];
    Scan_Entry_List* Entries_298;
    std::uint8_t Unknown_2a0[0x2d0 - 0x2a0];
    Scan_Element_List* Elements_2d0;
    std::uint8_t Unknown_2d8[0x33c - 0x2d8];
    std::uint8_t Flag_33c;
};
static_assert(offsetof(Scan_Object, Entries_298) == 0x298);
static_assert(offsetof(Scan_Object, Elements_2d0) == 0x2d0);
static_assert(offsetof(Scan_Object, Flag_33c) == 0x33c);

// The original never reads rcx: the list arrives in rdx and the subject in r8.
bool Cursor_Scan_Flagged_Ratio(void* /*unused*/, Cursor_List* list, void* subject) {
    if (list->Count_30 < 1) return false;

    const float ratio = leaf::Clamped_Ratio_Of_Child_Value_Entry(subject);
    if (0.0f >= ratio) return true;

    void* const record = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(subject) + 0xf0);
    if (record != nullptr) {
        if (leaf::Ratio_100_Below_Limit(record)) return true;
        if (leaf::Ratio_108_Below_Limit(record)) return true;
    }

    for (std::int32_t r = 0; r < list->Count_30; ++r) {
        const std::int32_t cursor = list->Index_38;
        if (r == cursor + 1) {
            Cursor_Node* const node = list->Node_40;
            list->Index_38 = cursor + 1;
            list->Node_40 = node->Next_08;
        } else if (r != cursor) {
            Cursor_Node* node = list->Head_10;
            list->Node_40 = node;
            list->Index_38 = 0;
            if (r > 0) {
                std::int32_t k = 0;
                do {
                    node = node->Next_08;
                    ++k;
                    list->Node_40 = node;
                    list->Index_38 = k;
                } while (k < r);
            }
        }

        // The original forms value - 0x18 and substitutes null when the value is null.
        const std::uintptr_t value = list->Node_40->Value_18;
        const std::uintptr_t object_address = value != 0 ? value - 0x18 : 0;
        if (object_address == 0) continue;
        Scan_Object* const object = reinterpret_cast<Scan_Object*>(object_address);

        if (object->Flag_33c != 0xff) {
            const std::int32_t entry_count = object->Entries_298->Count_c48;
            for (std::int32_t b = 0; b < entry_count; ++b) {
                auto* entry = static_cast<Scan_Entry*>(leaf::Entry_Value_At_Or_Null(object->Entries_298, b));
                if (entry->Flag_45 == 0) return true;
            }
        }

        Scan_Element_List* const elements = object->Elements_2d0;
        if (elements == nullptr) continue;
        const std::int32_t element_count = elements->Count_10;
        for (std::int32_t b = 0; b < element_count; ++b) {
            auto* element = static_cast<Scan_Element*>(leaf::Vector_Element_Or_Null(object, b));
            if (element == nullptr) continue;
            Scan_Child* const child = element->Child_20;
            if (child != nullptr && child->Flag_4d == 1 && 0.0f >= element->Value_28) continue;
            const std::uint32_t level = static_cast<std::uint32_t>(child->Level_48) - 5u;
            if (level > 5u) continue;
            Scan_Link* const link = child->Link_210;
            if (link == nullptr) continue;
            if (link->Flag_45 == 0) return true;
        }
    }
    return false;
}

// ---- Wrap a vector into a box (0x1401a5b10) -----------------------------------------
// The owner's half extent h is the float at +0x1c. The range is [-h, h) with width
// 2h: a coordinate below -h is mirrored into the range as h - r, where r is the
// distance past -h reduced modulo the width (the trunc of the quotient is subtracted
// once, as the original does); a coordinate above h is moved to -h + r. The input is
// copied to the output first; the result says whether any coordinate was changed.
namespace {
struct Box_Wrap_Owner {
    std::uint8_t Unknown_00[0x1c];
    float Half_Extent_1c;
};
static_assert(offsetof(Box_Wrap_Owner, Half_Extent_1c) == 0x1c);

struct Vector3_Float {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vector3_Float) == 0xc);
}  // namespace

namespace {
// Distance past an edge reduced the way the original does: when it reaches the width, the
// truncated quotient (not quotient * width) is subtracted once.
float Reduce_Distance(float distance, float width) {
    if (distance >= width) {
        distance = distance - static_cast<float>(Truncate_Float(distance / width));
    }
    return distance;
}
}  // namespace

// All three low-side checks run first, then the three high-side checks; each check reads
// the input again (in and out may be the same vector).
bool Wrap_Vector_Into_Box(Box_Wrap_Owner* owner, const Vector3_Float* in, Vector3_Float* out) {
    *out = *in;
    const float half = owner->Half_Extent_1c;
    const float low = -half;
    const float width = half + half;
    bool changed = false;
    if (!(in->X >= low)) { out->X = half - Reduce_Distance(low - in->X, width); changed = true; }
    if (!(in->Y >= low)) { out->Y = half - Reduce_Distance(low - in->Y, width); changed = true; }
    if (!(in->Z >= low)) { out->Z = half - Reduce_Distance(low - in->Z, width); changed = true; }
    if (in->X > half) { out->X = Reduce_Distance(in->X - half, width) + low; changed = true; }
    if (in->Y > half) { out->Y = Reduce_Distance(in->Y - half, width) + low; changed = true; }
    if (in->Z > half) { out->Z = Reduce_Distance(in->Z - half, width) + low; changed = true; }
    return changed;
}

REIMPL_REPLACE(0x1401a5b10, Wrap_Vector_Into_Box);
REIMPL_REPLACE(0x140041ca0, Cursor_Scan_Flagged_Ratio);
// Entry point for the other groups' callers (the owner is an untyped pointer to Slot_Owner).
namespace leaf {
std::int32_t Kind_Slot_Lookup(void* owner, std::int32_t kind, std::int32_t skip_a,
                              std::int32_t skip_b, void** out_record,
                              std::int32_t* out_count) {
    return Kind_Slot_Lookup_Impl(static_cast<Slot_Owner*>(owner), kind, skip_a, skip_b,
                                 reinterpret_cast<Slot_Record**>(out_record), out_count);
}
}  // namespace leaf

REIMPL_REPLACE(0x140073a50, leaf::Kind_Slot_Lookup);
REIMPL_REPLACE(0x140073c30, Group_Slot_Advance);
REIMPL_REPLACE(0x1400da4c0, Sort_Entries_By_Holder_Name);
REIMPL_REPLACE(0x140127b50, Anti_Alias_Slider_Level);
REIMPL_REPLACE(0x140136190, Cell_Range_Indices);
REIMPL_REPLACE(0x140136320, Cell_Range_Indices_Counts);
REIMPL_REPLACE(0x140150570, Update_Packed_Byte_Quad);
namespace leaf { bool Wrap_Vector_KV_Entry(void* self, const void* input, void* output) { return Wrap_Vector_Into_Box(static_cast<Box_Wrap_Owner*>(self), static_cast<const Vector3_Float*>(input), static_cast<Vector3_Float*>(output)); } }  // 0x1401a5b10

namespace leaf { bool Cursor_Scan_Flagged_Ratio_LH(void* self, void* list, void* subject) { return ::Cursor_Scan_Flagged_Ratio(self,static_cast<Cursor_List*>(list),subject); } } // 0x140041ca0
