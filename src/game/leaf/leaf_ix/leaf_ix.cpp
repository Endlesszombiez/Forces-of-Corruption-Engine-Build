#include "game/input/mouse_command_maps.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/saved_pointer_diagnostics.hpp"
#include "game/foundation/reference_fixup_runtime.hpp"
#include "game/foundation/reference_identity_maps.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/dynamic_buffers.hpp"
// Leaf group ix: never-assigned small routines whose callees are all recovered.
// Original names are unknown for all of them; the names here describe the
// behaviour (see ASSIGNMENT.txt and REPORT.txt for the skipped addresses).

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/datapack/dp_b/spline_handle.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/statics/tiny_templates.hpp"

#include <intrin.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// ucomiss sets ZF for equal and for unordered operands. This is the test the
// original branches on with `jne` (no parity check), so NaN counts as equal.
bool Zero_Flag_Equal(float a, float b) {
    return !(a < b) && !(a > b);
}

// ---- 0x14004a3d0: move a point toward a target, limited by a step -------------
// Records are 0x40 bytes; the point is at +0xc (x) and +0x10 (y). Returns the
// output pointer. If the record equals the input, or the two fields at 0x48/0x50
// and 0x4c/0x54 are equal, the input is copied. Otherwise the step length is
// t = [0x60] * [0x5c], and each axis whose distance from the record is at least
// t (or equals it) keeps the record coordinate. Only when one of the two axes
// is still within t is the point interpolated by the scale [0x5c]; otherwise the
// input is copied. Field names are unknown.
struct Step_Record_IX {
    std::uint8_t pad_0000[0xc];
    float X_c;
    float Y_10;
    std::uint8_t pad_0014[0x40 - 0x14];
};
static_assert(sizeof(Step_Record_IX) == 0x40);
static_assert(offsetof(Step_Record_IX, X_c) == 0xc);
static_assert(offsetof(Step_Record_IX, Y_10) == 0x10);

struct Step_Object_IX {
    std::uint8_t pad_0000[0x38];
    Step_Record_IX* Records_38;
    std::uint8_t pad_0040[0x8];
    float F_48;
    float F_4c;
    float F_50;
    float F_54;
    std::uint8_t pad_0058[0x4];
    float Scale_5c;
    float Limit_60;
};
static_assert(offsetof(Step_Object_IX, Records_38) == 0x38);
static_assert(offsetof(Step_Object_IX, F_48) == 0x48);
static_assert(offsetof(Step_Object_IX, F_54) == 0x54);
static_assert(offsetof(Step_Object_IX, Scale_5c) == 0x5c);
static_assert(offsetof(Step_Object_IX, Limit_60) == 0x60);

float* Clamp_Step_Toward_Point_IX(void* self, float* out, std::int32_t index, const float* in) {
    auto* obj = static_cast<Step_Object_IX*>(self);
    const Step_Record_IX* record = obj->Records_38 + index;
    const float px = record->X_c;
    const float py = record->Y_10;
    if (px == in[0] && py == in[1]) {
        out[0] = in[0];
        out[1] = in[1];
        return out;
    }
    if (obj->F_48 == obj->F_50 && obj->F_4c == obj->F_54) {
        out[0] = in[0];
        out[1] = in[1];
        return out;
    }
    const float limit = obj->Limit_60 * obj->Scale_5c;
    const float dx = px - in[0];
    const float dy = py - in[1];
    // jbe after comiss(limit, |d|): taken when !(limit > |d|). An axis within
    // the limit makes the whole point interpolate.
    const bool x_near = !(limit > std::fabs(dx));
    const bool y_near = !(limit > std::fabs(dy));
    float x = in[0];
    float y = in[1];
    if (x_near || y_near) {
        x = (in[0] - px) * obj->Scale_5c + px;
        y = (in[1] - py) * obj->Scale_5c + py;
    }
    out[0] = x;
    out[1] = y;
    return out;
}

// ---- 0x14006e070: every flagged record, and begin != end ----------------------
// Records are 0x1d8 bytes, the range is [+0x2d0, +0x2d8) and the record count is
// (end - begin) / 0x1d8 (signed). Returns false when the byte gate at +0x344 is
// zero or when a record's dword at +0x60 has bit 3 clear. Otherwise returns
// whether begin != end (true for a non-empty range even with count 0).
struct Flagged_Record_IX {
    std::uint8_t pad_0000[0x60];
    std::uint32_t Flags_60;
    std::uint8_t pad_0064[0x1d8 - 0x64];
};
static_assert(sizeof(Flagged_Record_IX) == 0x1d8);
static_assert(offsetof(Flagged_Record_IX, Flags_60) == 0x60);

struct Flagged_Set_IX {
    std::uint8_t pad_0000[0x2d0];
    std::uintptr_t Begin_2d0;
    std::uintptr_t End_2d8;
    std::uint8_t pad_02e0[0x344 - 0x2e0];
    std::uint8_t Gate_344;
};
static_assert(offsetof(Flagged_Set_IX, Begin_2d0) == 0x2d0);
static_assert(offsetof(Flagged_Set_IX, End_2d8) == 0x2d8);
static_assert(offsetof(Flagged_Set_IX, Gate_344) == 0x344);

bool Flagged_Records_Nonempty_IX(void* self) {
    auto* set = static_cast<Flagged_Set_IX*>(self);
    if (set->Gate_344 == 0) {
        return false;
    }
    const std::uintptr_t begin = set->Begin_2d0;
    const std::uintptr_t end = set->End_2d8;
    const std::int64_t count = (static_cast<std::int64_t>(end) - static_cast<std::int64_t>(begin)) / 0x1d8;
    for (std::int64_t i = 0; i < count; ++i) {
        const auto* record = reinterpret_cast<const Flagged_Record_IX*>(begin + static_cast<std::uintptr_t>(i) * 0x1d8);
        if (((record->Flags_60 >> 3) & 1u) == 0) {
            return false;
        }
    }
    return begin != end;
}

// ---- 0x14013b3b0: pack the colour fields into one dword ----------------------
// The mode at +0xc8 selects the transform of the factor a (+0x118) and the
// colour components r, g, b (+0x11c, +0x120, +0x124): mode 1 multiplies r, g, b
// by a and squares a; mode 2 takes the alpha from +0x128; mode 3 maps each
// component (1 stays 0, 0 becomes 1, otherwise c + (1 - a)). Each channel is
// scaled by 255 and truncated, then packed as 0xAARRGGBB with the bytes laid out
// by the original shifts. Result is stored at +0x130.
struct Colour_Source_IX {
    std::uint8_t pad_0000[0xc8];
    std::int32_t Mode_c8;
    std::uint8_t pad_00cc[0x118 - 0xcc];
    float A_118;
    float R_11c;
    float G_120;
    float B_124;
    float Alpha_128;
    std::uint8_t pad_012c[0x130 - 0x12c];
    std::uint32_t Packed_130;
};
static_assert(offsetof(Colour_Source_IX, Mode_c8) == 0xc8);
static_assert(offsetof(Colour_Source_IX, A_118) == 0x118);
static_assert(offsetof(Colour_Source_IX, Alpha_128) == 0x128);
static_assert(offsetof(Colour_Source_IX, Packed_130) == 0x130);

void Pack_Colour_From_Floats_IX(void* self) {
    auto* colour = static_cast<Colour_Source_IX*>(self);
    const float factor = colour->A_118;
    float r = colour->R_11c;
    float g = colour->G_120;
    float b = colour->B_124;
    float alpha = factor;
    const float one = 1.0f;
    const float zero = 0.0f;
    const std::int32_t mode = colour->Mode_c8;
    if (mode == 1) {
        r = r * factor;
        g = g * factor;
        b = b * factor;
        alpha = factor * factor;
    } else if (mode == 2) {
        alpha = colour->Alpha_128;
    } else if (mode == 3) {
        const auto map = [&](float c) -> float {
            if (Zero_Flag_Equal(c, one)) {
                return zero;
            }
            if (Zero_Flag_Equal(c, zero)) {
                return one;
            }
            return c + (one - factor);
        };
        r = map(r);
        g = map(g);
        b = map(b);
    }
    const float scale = 255.0f;
    const std::uint32_t r8 = static_cast<std::uint32_t>(static_cast<std::int64_t>(r * scale)) & 0xffu;
    const std::uint32_t a32 = static_cast<std::uint32_t>(static_cast<std::int64_t>(alpha * scale));
    const std::uint32_t g8 = static_cast<std::uint32_t>(static_cast<std::int64_t>(g * scale)) & 0xffu;
    const std::uint32_t b8 = static_cast<std::uint32_t>(static_cast<std::int64_t>(b * scale)) & 0xffu;
    std::uint32_t packed = r8;
    packed |= a32 << 8;
    packed <<= 8;
    packed |= g8;
    packed <<= 8;
    packed |= b8;
    colour->Packed_130 = packed;
}

// ---- 0x1401b7e20: mid and half range of a 2x2 height cell --------------------
// Samples the heightmap (0x140135920, through the object at +0) at the cell
// corner (x + [+0x30], y + [+0x34]) and its right, diagonal and upper
// neighbours, in that call order. Tracks the largest and smallest sample with
// the original's comiss branch structure (a comparison with NaN takes the
// "below" path). Writes (max + min) / 2 to mid and (max - min) / 2 to half.
struct Height_Cell_IX {
    void* Heightmap_0;
    std::uint8_t pad_0008[0x30 - 0x8];
    std::int32_t X_Offset_30;
    std::int32_t Y_Offset_34;
};
static_assert(offsetof(Height_Cell_IX, X_Offset_30) == 0x30);
static_assert(offsetof(Height_Cell_IX, Y_Offset_34) == 0x34);

void Cell_Height_Mid_Half_IX(void* self, std::int32_t x, std::int32_t y, float* mid, float* half) {
    auto* cell = static_cast<Height_Cell_IX*>(self);
    const std::int32_t cx = cell->X_Offset_30 + x;
    const std::int32_t cy = cell->Y_Offset_34 + y;
    const float a = leaf::Heightmap_Height_Clamped_CB(cell->Heightmap_0, cx, cy);
    const float b = leaf::Heightmap_Height_Clamped_CB(cell->Heightmap_0, cx + 1, cy);
    float mx;
    float mn;
    if (!(a >= b)) {  // jb: a < b or unordered
        mx = b;
        mn = a;
    } else {
        mn = b;
        mx = (a > b) ? a : b;
    }
    const float c = leaf::Heightmap_Height_Clamped_CB(cell->Heightmap_0, cx + 1, cy + 1);
    if (mn >= c) {
        mn = c;
    }
    if (!(mx > c)) {
        mx = c;
    }
    const float d = leaf::Heightmap_Height_Clamped_CB(cell->Heightmap_0, cx, cy + 1);
    if (mn >= d) {
        mn = d;
    }
    if (!(mx > d)) {
        mx = d;
    }
    *mid = (mx + mn) * 0.5f;
    *half = (mx - mn) * 0.5f;
}

// ---- 0x1401feef0: clear one of two identity maps -----------------------------
// If the byte at 0x140a7bed4 is set, copies the qword at 0x140a7bee0 to
// 0x140a7bee8 and clears the map at 0x140a7c000. Otherwise copies 0x140a7bef8 to
// 0x140a7bf00 and clears the map at 0x140a7bf80. Both paths tail-jump to
// clear_identity_map (0x1400db9f0).
void Clear_Identity_Map_Global_Pair_IX() {
    foundation::clear_saved_pointer_linkage();
}

// ---- 0x140041e70: id remapping through a table selected by two flags ---------
// The table is 0x1409cf2a0 when byte +0x120 is 1, else 0x1409cf230 when byte
// +0x121 is 1, else none. When the global at 0x140b15418 is set and the leaf
// 0x14035f790 test passes, keys 0, 1, 2, 3 and 11 return 0x16, 0x17, 0x18, 0x19
// and 0x15. Otherwise the table of (key, value) dword pairs ends at key -1 and
// returns the value of the first matching key, or -1.
struct Remap_Owner_IX {
    std::uint8_t pad_0000[0x120];
    std::uint8_t Flag_120;
    std::uint8_t Flag_121;
};
static_assert(offsetof(Remap_Owner_IX, Flag_120) == 0x120);
static_assert(offsetof(Remap_Owner_IX, Flag_121) == 0x121);

std::int32_t Lookup_Id_Remap_IX(void* self, std::int32_t key) {
    auto* owner = static_cast<Remap_Owner_IX*>(self);
    const engine::input::Mouse_Command_Mapping* table = nullptr;
    if (owner->Flag_120 == 1) {
        table = engine::input::Primary_Mouse_Commands;
    } else if (owner->Flag_121 == 1) {
        table = engine::input::Alternate_Mouse_Commands;
    }
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    if (manager != nullptr &&
        static_cast<std::uint8_t>(leaf::Byte_30_Of_Ptr_1F0_Or_Zero(manager)) != 0) {
        if (key == 0) {
            return 0x16;
        }
        if (key == 1) {
            return 0x17;
        }
        if (key == 2) {
            return 0x18;
        }
        if (key == 3) {
            return 0x19;
        }
        if (key == 0xb) {
            return 0x15;
        }
    }
    if (table != nullptr) {
        for (const auto* entry = table; entry->Event != -1; ++entry) {
            if (entry->Event == key) {
                return entry->Action;
            }
        }
    }
    return -1;
}

// ---- 0x140155fc0: nearest point of a spline to a 2D target -------------------
// The spline handle is at +0x20. For each point (0x14022fd40) the 2D distance to
// the target is computed; the best index is the last index whose distance was
// not greater than the best so far (cmovbe), and the best distance starts at
// 1e17. Stores the index at +0xec and returns true when the best distance is
// below the limit at +0xe8; otherwise stores -1 and returns false.
struct Nearest_Owner_IX {
    std::uint8_t pad_0000[0x20];
    SplineClass* Spline_20;
    std::uint8_t pad_0028[0xe8 - 0x28];
    float Limit_e8;
    std::int32_t Index_ec;
};
static_assert(offsetof(Nearest_Owner_IX, Spline_20) == 0x20);
static_assert(offsetof(Nearest_Owner_IX, Limit_e8) == 0xe8);
static_assert(offsetof(Nearest_Owner_IX, Index_ec) == 0xec);

bool Find_Nearest_Spline_Point_IX(void* self, const float* target) {return engine::graphics::Select_Nearest_Terrain_Track_Point(*static_cast<engine::graphics::Terrain_Spline*>(self),{target[0],target[1],0});}

// ---- 0x140419f30: is the second adjusted position farther from the origin? ---
// Each argument holds a pointer at +0xa8 (both must be non-null). The pointed
// objects give a position through 0x1405566a0 (leaf_t) and an offset (+0x12c,
// +0x130, +0x134). Compares the squared length of the second point, after
// subtracting the three global floats at 0x140b2f0f8/0x140b2f0fc/0x140b2f100,
// with the first point's; returns d2 > d1 (false for NaN).
struct Adjusted_Object_IX {
    std::uint8_t pad_0000[0x12c];
    float Offset_x_12c;
    float Offset_y_130;
    float Offset_z_134;
};
static_assert(offsetof(Adjusted_Object_IX, Offset_x_12c) == 0x12c);
static_assert(offsetof(Adjusted_Object_IX, Offset_z_134) == 0x134);

struct Adjusted_Holder_IX {
    std::uint8_t pad_0000[0xa8];
    Adjusted_Object_IX* Object_a8;
};
static_assert(offsetof(Adjusted_Holder_IX, Object_a8) == 0xa8);

bool Second_Adjusted_Distance_Greater_IX(void* first_holder, void* second_holder) {
    auto* first_outer = static_cast<Adjusted_Holder_IX*>(first_holder);
    auto* second_outer = static_cast<Adjusted_Holder_IX*>(second_holder);
    Adjusted_Object_IX* a = first_outer->Object_a8;
    Adjusted_Object_IX* b = second_outer->Object_a8;
    if (a == nullptr || b == nullptr) {
        return false;
    }
    alignas(16) std::uint8_t buffer_a[16];
    const float* p1 = static_cast<const float*>(leaf::Record12_Copy_Current_Or_Default_Entry(a, buffer_a));
    const float x1 = (p1[0] + a->Offset_x_12c) - foundation::Formation_Neighbor_Center()[0];
    const float y1 = (p1[1] + a->Offset_y_130) - foundation::Formation_Neighbor_Center()[1];
    const float z1 = (p1[2] + a->Offset_z_134) - foundation::Formation_Neighbor_Center()[2];
    alignas(16) std::uint8_t buffer_b[16];
    const float* p2 = static_cast<const float*>(leaf::Record12_Copy_Current_Or_Default_Entry(b, buffer_b));
    const float x2 = (b->Offset_x_12c + p2[0]) - foundation::Formation_Neighbor_Center()[0];
    const float y2 = (p2[1] + b->Offset_y_130) - foundation::Formation_Neighbor_Center()[1];
    const float z2 = (p2[2] + b->Offset_z_134) - foundation::Formation_Neighbor_Center()[2];
    const float d1 = ((x1 * x1) + (y1 * y1)) + (z1 * z1);
    const float d2 = ((x2 * x2) + (y2 * y2)) + (z2 * z2);
    return d2 > d1;
}

// ---- 0x1402384c0: squared area of a triangle (Heron form) --------------------
// Side lengths: L1 = |p2 - p1|, L2 = |p3 - p2|, L3 = |p1 - p3|, each a float
// square root (0x140776d48) widened to double. With s = (L2 + L1 + L3) / 2 the
// result is ((s - L1) * s) * (s - L2) * (s - L3), computed in double.
double Triangle_Area_Squared_IX(const float* p1, const float* p2, const float* p3) {
    const float dx1 = p2[0] - p1[0];
    const float dy1 = p2[1] - p1[1];
    const float dz1 = p2[2] - p1[2];
    const float l1 = foundation::Square_Root(((dx1 * dx1) + (dy1 * dy1)) + (dz1 * dz1));
    const float dx2 = p3[0] - p2[0];
    const float dy2 = p3[1] - p2[1];
    const float dz2 = p3[2] - p2[2];
    const float l2 = foundation::Square_Root(((dx2 * dx2) + (dy2 * dy2)) + (dz2 * dz2));
    const float dx3 = p1[0] - p3[0];
    const float dy3 = p1[1] - p3[1];
    const float dz3 = p1[2] - p3[2];
    const float l3 = foundation::Square_Root(((dx3 * dx3) + (dy3 * dy3)) + (dz3 * dz3));
    const double d1 = static_cast<double>(l1);
    const double d2 = static_cast<double>(l2);
    const double d3 = static_cast<double>(l3);
    const double s = ((d2 + d1) + d3) * 0.5;
    const double sa = s - d1;
    const double sb = s - d2;
    const double sc = s - d3;
    return ((sa * s) * sb) * sc;
}

// ---- 0x140202020 / 0x140202260: lock-protected byte ring buffer --------------
// Ring holder: the block pointer at +0x10. Block: capacity dword at +0x0, read
// index at +0xc, write index at +0x10, count (atomic) at +0x14, data at +0x18.
// Write: fails with 0 when count + n exceeds the capacity or there is no block;
// otherwise copies in (split at the end of the buffer) and adds n to the count
// atomically. Read: copies min(count, want) bytes out (split at the end), moves
// the read index and subtracts the copied count atomically. Both return the
// number of bytes moved.
struct Ring_Block_IX {
    std::uint32_t Capacity_0;
    std::uint8_t pad_0004[0xc - 0x4];
    std::uint32_t Read_Index_0c;
    std::uint32_t Write_Index_10;
    std::int32_t Count_14;
    std::uint8_t Data_18[1];
};
static_assert(offsetof(Ring_Block_IX, Read_Index_0c) == 0xc);
static_assert(offsetof(Ring_Block_IX, Write_Index_10) == 0x10);
static_assert(offsetof(Ring_Block_IX, Count_14) == 0x14);
static_assert(offsetof(Ring_Block_IX, Data_18) == 0x18);

struct Ring_Holder_IX {
    std::uint8_t pad_0000[0x10];
    Ring_Block_IX* Block_10;
};
static_assert(offsetof(Ring_Holder_IX, Block_10) == 0x10);

// lock cmpxchg loop: retries until the observed count is still the value that
// was replaced.
void Atomic_Add_Count_IX(std::int32_t* count, std::uint32_t delta) {
    for (;;) {
        const long observed = *reinterpret_cast<volatile long*>(count);
        const long desired = static_cast<long>(static_cast<std::uint32_t>(observed) + delta);
        if (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(count), desired, observed) == observed) {
            return;
        }
    }
}

std::int32_t Ring_Buffer_Write_IX(void* self, const void* source, std::int32_t count) {
    auto* holder = static_cast<Ring_Holder_IX*>(self);
    Ring_Block_IX* block = holder->Block_10;
    if (block == nullptr) {
        return 0;
    }
    const std::uint32_t n = static_cast<std::uint32_t>(count);
    const std::uint32_t capacity = block->Capacity_0;
    if (static_cast<std::uint32_t>(block->Count_14) + n > capacity) {
        return 0;
    }
    std::uint8_t* data = block->Data_18;
    const std::uint32_t write = block->Write_Index_10;
    if (write + n <= capacity) {
        foundation::Move_Bytes( data + write, source, static_cast<std::size_t>(n));
        block->Write_Index_10 = write + n;
    } else {
        const std::uint32_t first = capacity - write;
        foundation::Move_Bytes( data + write, source, static_cast<std::size_t>(first));
        const std::uint32_t second = n - first;
        foundation::Move_Bytes( data, static_cast<const std::uint8_t*>(source) + first,
                            static_cast<std::size_t>(second));
        block->Write_Index_10 = second;
    }
    if (n != 0) {
        Atomic_Add_Count_IX(&block->Count_14, n);
    }
    return count;
}

std::uint32_t Ring_Buffer_Read_IX(void* self, void* destination, std::uint32_t want) {
    auto* holder = static_cast<Ring_Holder_IX*>(self);
    Ring_Block_IX* block = holder->Block_10;
    if (block == nullptr) {
        return 0;
    }
    std::uint32_t count = static_cast<std::uint32_t>(block->Count_14);
    if (want < count) {
        count = want;
    }
    if (count == 0) {
        return 0;
    }
    const std::uint32_t capacity = block->Capacity_0;
    std::uint8_t* data = block->Data_18;
    const std::uint32_t read = block->Read_Index_0c;
    if (read + count > capacity) {
        const std::uint32_t first = capacity - read;
        foundation::Move_Bytes( destination, data + read, static_cast<std::size_t>(first));
        const std::uint32_t second = count - first;
        foundation::Move_Bytes( static_cast<std::uint8_t*>(destination) + first, data,
                            static_cast<std::size_t>(second));
        block->Read_Index_0c = second;
    } else {
        foundation::Move_Bytes( destination, data + read, static_cast<std::size_t>(count));
        block->Read_Index_0c = read + count;
    }
    Atomic_Add_Count_IX(&block->Count_14, 0u - count);
    return count;
}

// ---- 0x14017ef60: clear flags on the global entry objects --------------------
// Sets byte +0x14 to 1 on the objects at 0x140a6fe48, 0x140a6fe50 and
// 0x140a6fe58 when non-null, calls the byte store 0x1401ace00 on the object at
// 0x140a6fe60 and the clear routine 0x1401855a0 on the one at 0x140a6fe68. The
// two pointer lists at 0x140a6fe70 and 0x140a6fe78 get their dword/qword fields
// cleared, and the byte +0x14 of each listed entry is set to 1.
void Reset_Entry_Flags_And_Lists_IX() {
    engine::graphics::Reset_Primitive_Buffer_Ranges();
}

}  // namespace

// Registration: the address of each recovered routine.
REIMPL_REPLACE(0x14004a3d0, Clamp_Step_Toward_Point_IX);
REIMPL_REPLACE(0x14006e070, Flagged_Records_Nonempty_IX);
REIMPL_REPLACE(0x14013b3b0, Pack_Colour_From_Floats_IX);
REIMPL_REPLACE(0x1401b7e20, Cell_Height_Mid_Half_IX);
REIMPL_REPLACE(0x1401feef0, Clear_Identity_Map_Global_Pair_IX);
REIMPL_REPLACE(0x140041e70, Lookup_Id_Remap_IX);
REIMPL_REPLACE(0x140155fc0, Find_Nearest_Spline_Point_IX);
REIMPL_REPLACE(0x140419f30, Second_Adjusted_Distance_Greater_IX);
REIMPL_REPLACE(0x1402384c0, Triangle_Area_Squared_IX);
REIMPL_REPLACE(0x140202020, Ring_Buffer_Write_IX);
REIMPL_REPLACE(0x140202260, Ring_Buffer_Read_IX);
REIMPL_REPLACE(0x14017ef60, Reset_Entry_Flags_And_Lists_IX);

namespace leaf {void Clear_Identity_Map_Global_Pair_IX(){::Clear_Identity_Map_Global_Pair_IX();}}

namespace foundation {bool Compare_Formation_Neighbor_Distance(const void* a,const void* b){return ::Second_Adjusted_Distance_Greater_IX(const_cast<void*>(a),const_cast<void*>(b));}}

namespace leaf {std::int32_t Lookup_Id_Remap_IX(void* self,std::int32_t key){return ::Lookup_Id_Remap_IX(self,key);}}
