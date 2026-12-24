#include "game/modes/formation_scratch.hpp"
#include "game/modes/formation_scratch.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/render/color_names.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group iv: never-assigned small routines whose direct callees are all
// recovered (see ASSIGNMENT.txt and REPORT.txt). Original names are unknown for
// all of them; the names here describe what each routine does. Float constants
// that live in writable .data are read at run time; .rdata literals are written
// as literals.

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// CRT float helpers, reached through the game's code addresses: cosf
// 0x140776150, sinf 0x140776650, sqrtf 0x140776d48 and fabs (double) 0x1407760bc.
float Cosf(float x) { return foundation::Cosine(x); }
float Sinf(float x) { return foundation::Sine(x); }
float Sqrtf(float x) { return foundation::Square_Root(x); }
float Fabs_Via_Double(float x) {
    return static_cast<float>(foundation::Absolute(static_cast<double>(x)));
}

// The trig helpers are called only when the argument's exponent bits exceed
// 0x1d000000 (the value is not tiny); otherwise the original uses the input or
// 1.0 directly.
bool Exponent_Above_Trig_Threshold(float x) {
    std::uint32_t bits;
    std::memcpy(&bits, &x, sizeof bits);
    return (bits & 0x7f800000u) > 0x1d000000u;
}

// Layout of a point stored at +0x78 (x), +0x7c (y), +0x80 (z).
struct Point_Iv {
    std::uint8_t Pad_00[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Point_Iv, X_78) == 0x78);
static_assert(offsetof(Point_Iv, Y_7c) == 0x7c);
static_assert(offsetof(Point_Iv, Z_80) == 0x80);

// 12-byte record of three int32 values.
struct Triple_Iv {
    std::int32_t A;
    std::int32_t B;
    std::int32_t C;
};
static_assert(sizeof(Triple_Iv) == 12);

// ---- 0x140038200: counts the items on which none of three flag-gated bytes apply
// Owner: Items (Item**) at +0x48, Count (int32) at +0x50. An item counts as
// "flagged" when a flag is 1 and the matching byte is not 0xff.
struct Flagged_Item_Iv {
    std::uint8_t Pad_000[0x336];
    std::uint8_t Byte_336;
    std::uint8_t Byte_337;
    std::uint8_t Pad_338[0x348 - 0x338];
    std::uint8_t Byte_348;
};
static_assert(offsetof(Flagged_Item_Iv, Byte_336) == 0x336);
static_assert(offsetof(Flagged_Item_Iv, Byte_348) == 0x348);

struct Flagged_Item_Owner_Iv {
    std::uint8_t Pad_00[0x48];
    Flagged_Item_Iv** Items_48;
    std::int32_t Count_50;
};
static_assert(offsetof(Flagged_Item_Owner_Iv, Items_48) == 0x48);
static_assert(offsetof(Flagged_Item_Owner_Iv, Count_50) == 0x50);

std::int32_t Count_Items_Without_Flagged_Bytes(const Flagged_Item_Owner_Iv* self, std::uint8_t flag_a,
                                               std::uint8_t flag_b, std::uint8_t flag_c) {
    std::int32_t kept = 0;
    for (std::int32_t i = 0; i < self->Count_50; ++i) {
        const Flagged_Item_Iv* item = self->Items_48[i];
        const bool flagged = (flag_a == 1 && item->Byte_348 != 0xff) ||
                             (flag_b == 1 && item->Byte_336 != 0xff) ||
                             (flag_c == 1 && item->Byte_337 != 0xff);
        if (!flagged) ++kept;
    }
    return kept;
}
REIMPL_REPLACE(0x140038200, Count_Items_Without_Flagged_Bytes);

// ---- 0x14067ce80: bit-mask filter on a dword passed by pointer (rcx is unused).
// Only the low byte of the dword takes part in the tests.
bool Flags_Pass_Filter(void*, const std::uint32_t* flags) {
    const auto f = static_cast<std::uint8_t>(*flags);
    if ((f & 0xd0) == 0x80) return true;
    if ((f & 0x68) == 0x20) return true;
    if ((f & 0x0b) == 0x01) return true;
    if ((f & 0x16) == 0x04) return true;
    const bool not_50 = (f & 0x50) != 0x50;
    const bool not_48 = (f & 0x48) != 0x48;
    const bool both_clear = not_50 && not_48;
    const bool second = ((f & 0x0a) != 0x0a) && both_clear;
    const bool third = (f & 0x12) != 0x12;
    return !(third && second);
}
REIMPL_REPLACE(0x14067ce80, Flags_Pass_Filter);

// ---- 0x1405ad4d0: compares two points on a planar projection (A greater than B)
bool Compare_Projected_Points_Greater(const Point_Iv* a, const Point_Iv* b) {
    const auto& projection=*engine::modes::Formation_Projection::Current;
    const float kx=projection.X,ky=projection.Y,kz=projection.Z;
    const float k8=projection.AxisY,k9=projection.AxisX;
    const float zero = 0.0f;
    const float ax = a->X_78 - kx;
    const float ay = a->Y_7c - ky;
    const float az = a->Z_80 - kz;
    const float lhs = (k9 * ax + k8 * ay) + az * zero;
    const float bx = b->X_78 - kx;
    const float by = b->Y_7c - ky;
    const float bz = b->Z_80 - kz;
    const float rhs = (k9 * bx + k8 * by) + bz * zero;
    return lhs > rhs;
}
REIMPL_REPLACE(0x1405ad4d0, Compare_Projected_Points_Greater);

// ---- 0x1406e20e0: stores a double chosen by a global byte; returns true (rcx, rdx unused)
bool Store_Flag_Scaled_Double(void*, void*, double* out) {
    *out = *engine::tutorial::Field<std::uint8_t>(0x72) != 0 ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x1406e20e0, Store_Flag_Scaled_Double);

// ---- 0x1406e2110: stores (int global A - int global B) * float global as a double; returns true
bool Store_Scaled_Int_Difference(void*, void*, double* out) {
    const std::uint32_t a = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    const std::uint32_t b = engine::story::Story_Summary_Frame();
    const auto diff = static_cast<std::int32_t>(a - b);
    const float scaled = static_cast<float>(diff) * *engine::simulation::Synchronizer_Field<float,0x24>();
    *out = static_cast<double>(scaled);
    return true;
}
REIMPL_REPLACE(0x1406e2110, Store_Scaled_Int_Difference);

// ---- 0x14065df70: when the list at +0xc8 has a target that passes the check, *out = 1.0
// Owner: Gate at +0x98 (must be non-zero), Items (void**) at +0xc8, Count (int32) at +0xd0.
// *out is first set to 0.0; rdx is unused.
struct Target_List_Owner_Iv {
    std::uint8_t Pad_00[0x98];
    std::uint64_t Gate_98;
    std::uint8_t Pad_a0[0xc8 - 0xa0];
    void* const* Items_c8;
    std::int32_t Count_d0;
};
static_assert(offsetof(Target_List_Owner_Iv, Gate_98) == 0x98);
static_assert(offsetof(Target_List_Owner_Iv, Items_c8) == 0xc8);
static_assert(offsetof(Target_List_Owner_Iv, Count_d0) == 0xd0);

bool Scan_Targets_Store_Flag(const Target_List_Owner_Iv* self, void*, double* out) {
    if (self->Gate_98 == 0) return false;
    *out = 0.0;
    for (std::int32_t i = 0; i < self->Count_d0; ++i) {
        if (leaf::Target_Field_2f4_Not_Minus_One(self->Items_c8[i])) {
            *out = 1.0;
            break;
        }
    }
    return true;
}
REIMPL_REPLACE(0x14065df70, Scan_Targets_Store_Flag);

// ---- 0x14015a150: stores a 12-byte point at the current index of a 44-byte element
// array, then encodes the current and previous segment and rebuilds the spline.
struct Ribbon_Iv {
    std::uint8_t Pad_00[0x78];
    std::int32_t Index_78;
    std::uint8_t Pad_7c[0x98 - 0x7c];
    std::uint8_t* Begin_98;
    std::uint8_t* End_a0;
};
static_assert(offsetof(Ribbon_Iv, Index_78) == 0x78);
static_assert(offsetof(Ribbon_Iv, Begin_98) == 0x98);
static_assert(offsetof(Ribbon_Iv, End_a0) == 0xa0);

bool Store_Ribbon_Point_And_Encode(Ribbon_Iv* self, const Triple_Iv* src) {
    const std::int32_t index = self->Index_78;
    if (index < 0) return false;
    // Element count is (end - begin) / 44 (signed division, as the original's magic multiply).
    const auto count = static_cast<std::int32_t>((self->End_a0 - self->Begin_98) / 44);
    if (count <= 0) return false;
    std::memcpy(self->Begin_98 + static_cast<std::ptrdiff_t>(index) * 44, src, sizeof(Triple_Iv));
    leaf::Encode_Ribbon_Segment_Direction_CT(self, index);
    const std::int32_t previous = self->Index_78 - 1;  // reloaded after the call
    if (previous >= 0) leaf::Encode_Ribbon_Segment_Direction_CT(self, previous);
    leaf::Rebuild_Spline_Segments_BY(self);
    return true;
}
REIMPL_REPLACE(0x14015a150, Store_Ribbon_Point_And_Encode);

// ---- 0x140188530: random record from an array, copied into up to two outputs
// Owner: Count (int32) at +0x20, Records (12-byte) at +0xc0. The random state is
// the global at 0x140a13e24 when the flag is set, otherwise 0x140a13e20.
struct Pick_Owner_Iv {
    std::uint8_t Pad_00[0x20];
    std::int32_t Count_20;
    std::uint8_t Pad_24[0xc0 - 0x24];
    Triple_Iv* Records_c0;
};
static_assert(offsetof(Pick_Owner_Iv, Count_20) == 0x20);
static_assert(offsetof(Pick_Owner_Iv, Records_c0) == 0xc0);

void Pick_Random_Records_Into_Outputs(const Pick_Owner_Iv* self, Triple_Iv* out_a, Triple_Iv* out_b,
                                      std::uint8_t use_second_state) {
    std::uint32_t* state = (use_second_state != 0 ? engine::simulation::Random_State_Field<std::uint32_t>() : foundation::Free_Random_State_Field<std::uint32_t>());
    const std::int32_t index = foundation::random_integer(state, 0, self->Count_20 - 1);
    if (out_a != nullptr) *out_a = self->Records_c0[index];
    if (out_b != nullptr) *out_b = self->Records_c0[index];
}
REIMPL_REPLACE(0x140188530, Pick_Random_Records_Into_Outputs);

// ---- 0x14014b250: writes a 36-byte state block (and the text when non-empty) through a ChunkWriter
// The block is copied from the object at entry, before any writer call.
struct Chunk_Source_Iv {
    std::uint8_t Pad_00[0xc8];
    statics::GameString Text_c8;  // size at +0xd8, capacity at +0xe0
    std::uint8_t Pad_e8[0xec - 0xe8];
    std::uint8_t Block_ec[0x24];
};
static_assert(offsetof(Chunk_Source_Iv, Text_c8) == 0xc8);
static_assert(offsetof(Chunk_Source_Iv, Block_ec) == 0xec);

bool Write_Source_Block_Chunks(Chunk_Source_Iv* self, ChunkWriterClass* writer) {
    std::uint8_t block[0x24];
    std::memcpy(block, self->Block_ec, sizeof block);
    if (self->Text_c8.Size != 0) {
        writer->Begin_Chunk(0x1301);
        writer->Write_String(self->Text_c8.c_str(), nullptr);
        writer->End_Chunk();
    }
    writer->Begin_Chunk(0x1302);
    writer->Write(block, 0x24, nullptr);
    writer->End_Chunk();
    return true;
}
REIMPL_REPLACE(0x14014b250, Write_Source_Block_Chunks);

// ---- 0x14018acc0: copies a path's stem (extension cut at the first dot after the last
// separator, trailing separator removed) into dest, upper-cased by _strupr.
char* Copy_Stem_Upper(char* dest, const char* src) {
    char local[0x104];
    reimpl::call<char*>(0x140780160, local, src, std::uint64_t{0x103});  // strncpy(local, src, 259)
    local[0x103] = '\0';
    const auto last = static_cast<std::int64_t>(static_cast<std::int32_t>(std::strlen(local)) - 1);
    for (std::int64_t i = last; i >= 0; --i) {
        if (local[i] == '.') {
            local[i] = '\0';  // the scan continues: an earlier dot is cut as well
        } else if (local[i] == '/' || local[i] == '\\') {
            break;
        }
    }
    for (std::size_t k = 0;; ++k) {
        dest[k] = local[k];
        if (local[k] == '\0') break;
    }
    return foundation::Uppercase(dest);  // _strupr returns its argument
}
REIMPL_REPLACE(0x14018acc0, Copy_Stem_Upper);

// ---- 0x140684b10: true when point B lies farther from the anchor (0x140b3a1f8..200) than A
float Distance_From_Anchor(const Point_Iv* p, float kx, float ky, float kz) {
    const float dx = p->X_78 - kx;
    const float dy = p->Y_7c - ky;
    const float dz = p->Z_80 - kz;
    return Sqrtf(dx * dx + dy * dy + dz * dz);
}

// The avoidance sort is synchronous. Keep the source position local to
// the calling thread while preserving the two-argument comparator ABI.
thread_local float avoidance_origin[3]{};

bool Second_Point_Farther_From_Anchor(const Point_Iv* a, const Point_Iv* b) {
    if (a == nullptr || b == nullptr) return false;
    const auto& [kx, ky, kz] = avoidance_origin;
    const float da = Distance_From_Anchor(a, kx, ky, kz);
    const float db = Distance_From_Anchor(b, kx, ky, kz);
    return db > da;
}
REIMPL_REPLACE(0x140684b10, Second_Point_Farther_From_Anchor);

// ---- 0x140233f20: half-angle quaternion of an axis and an angle:
// out = (sin(h) * axis.x, sin(h) * axis.y, sin(h) * axis.z, cos(h)) with h = angle / 2.
void Axis_Angle_Half_Quaternion(float* out, const float* axis, float angle) {
    float s = angle * 0.5f;
    if (Exponent_Above_Trig_Threshold(s)) s = Sinf(s);
    const float half_for_cos = angle * 0.5f;
    float c = 1.0f;
    if (Exponent_Above_Trig_Threshold(half_for_cos)) c = Cosf(half_for_cos);
    out[0] = s * axis[0];
    out[1] = s * axis[1];
    out[2] = s * axis[2];
    out[3] = c;
}
REIMPL_REPLACE(0x140233f20, Axis_Angle_Half_Quaternion);

// ---- 0x140065480: evaluates sin and cos of two fixed-argument values and discards
// them. The arguments are pi * 2 / 360 * 5 and pi * 2 / 360 * 4 (the .rdata
// constants 2.0, 360.0, 5.0 and 4.0 are literals here). The results are unused in the original.
void Discarded_Trig_Probe() {
    const float pi = 3.1415927410125732f;
    float x7 = pi;
    x7 = x7 * 2.0f;
    x7 = x7 / 360.0f;
    x7 = x7 * 5.0f;
    if (Exponent_Above_Trig_Threshold(x7)) static_cast<void>(Cosf(x7));
    if (Exponent_Above_Trig_Threshold(x7)) static_cast<void>(Sinf(x7));
    float x6 = pi;
    x6 = x6 * 2.0f;
    x6 = x6 / 360.0f;
    x6 = x6 * 4.0f;
    if (Exponent_Above_Trig_Threshold(x6)) static_cast<void>(Cosf(x6));
    if (Exponent_Above_Trig_Threshold(x6)) static_cast<void>(Sinf(x6));
}
REIMPL_REPLACE(0x140065480, Discarded_Trig_Probe);

// ---- 0x1401fe180: index of a key in a 28-entry table of { name, value } pairs.
// The loop counts the entries before the match and returns that count minus one,
// so a match on the first entry returns -1. -1 when no entry matches.
struct Name_Table_Entry_Iv {
    const char* Name;
    std::uintptr_t Value;
};
static_assert(sizeof(Name_Table_Entry_Iv) == 0x10);

std::int32_t Find_Name_Table_Index(const statics::GameString* key) {return engine::graphics::Color_Name_Index(key->c_str(),key->Size);}

REIMPL_REPLACE(0x1401fe180, Find_Name_Table_Index);

// ---- 0x14041fc90: orders two records by x, then by |y| (true when B's |y| exceeds A's)
// Owner: Table (void*) at +0xa8. The index is the int at 0x140b2f0e8.
struct Record_Holder_Iv {
    std::uint8_t Pad_00[0xa8];
    void* Table_a8;
};
static_assert(offsetof(Record_Holder_Iv, Table_a8) == 0xa8);

bool Record12_Ordering_Greater(const Record_Holder_Iv* a, const Record_Holder_Iv* b) {
    void* table_a = a->Table_a8;
    void* table_b = b->Table_a8;
    float first[3];
    float second[3];
    leaf::Record12_Copy_At_Index_Or_Zero(table_a, first, engine::modes::Formation_Sample::Index());
    leaf::Record12_Copy_At_Index_Or_Zero(table_b, second, engine::modes::Formation_Sample::Index());
    if (first[0] > second[0]) return true;
    if (!(first[0] == second[0])) return false;  // unequal or NaN
    const float a_y = Fabs_Via_Double(first[1]);
    const float b_y = Fabs_Via_Double(second[1]);
    return b_y > a_y;
}
REIMPL_REPLACE(0x14041fc90, Record12_Ordering_Greater);

// ---- 0x1400863b0 and 0x1400d3e00: release a dialog's cancel / close registration
// when the entry matches the registered id. Both use the same release routine
// as the original (the template's Registered flag, Disable call and handle reset).
// An entry of kind 0 releases unconditionally; kind 1 requires the exact control name.
struct Dialog_Entry_Iv {
    std::int32_t Kind_00;
    std::uint32_t Pad_04;
    statics::GameString Name_08;
};
static_assert(offsetof(Dialog_Entry_Iv, Kind_00) == 0x00);
static_assert(offsetof(Dialog_Entry_Iv, Name_08) == 0x08);
static_assert(sizeof(Dialog_Entry_Iv) == 0x28);

void Release_Cancel_Button_Registration(const Dialog_Entry_Iv* entry) {
    if (!leaf::Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Auto_Resolve_Result().Dialog)) return;
    if (entry->Kind_00 == 0) {
        engine::ui::Close_Auto_Resolve_Result();
        return;
    }
    if (entry->Kind_00 != 1) return;
    if (entry->Name_08.Size != 17 || std::memcmp(entry->Name_08.c_str(), "IDC_CANCEL_BUTTON", 17) != 0) return;
    engine::ui::Close_Auto_Resolve_Result();
}
REIMPL_REPLACE(0x1400863b0, Release_Cancel_Button_Registration);

void Release_Close_Button_Registration(const Dialog_Entry_Iv* entry) {
    if (!leaf::Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Planet_Information().Dialog)) return;
    if (entry->Kind_00 == 0) {
        statics::Release_Global_Registration<0x140a620c9, 0x140a78510, 0x140a11bb8, 0x1401c1d20>();
        return;
    }
    if (entry->Kind_00 != 1) return;
    if (entry->Name_08.Size != 16 || std::memcmp(entry->Name_08.c_str(), "IDC_CLOSE_BUTTON", 16) != 0) return;
    statics::Release_Global_Registration<0x140a620c9, 0x140a78510, 0x140a11bb8, 0x1401c1d20>();
}
REIMPL_REPLACE(0x1400d3e00, Release_Close_Button_Registration);

// ---- 0x1401a9740: appends six bit values (0x80000000, 0, 1, 2, 4, 8) to an array
// when the mask allows them. Emitter: Enabled byte at +0x10, Target at +0x40.
// Mask: dword at +0x1c. The return value is the last eax the original leaves
// (the last append result, or the last value when nothing was appended).
struct Bit_Mask_Holder_Iv {
    std::uint8_t Pad_00[0x1c];
    std::uint32_t Mask_1c;
};
static_assert(offsetof(Bit_Mask_Holder_Iv, Mask_1c) == 0x1c);

struct Bit_Emitter_Iv {
    std::uint8_t Pad_00[0x10];
    std::uint8_t Enabled_10;
    std::uint8_t Pad_11[0x40 - 0x11];
    void* Target_40;
};
static_assert(offsetof(Bit_Emitter_Iv, Enabled_10) == 0x10);
static_assert(offsetof(Bit_Emitter_Iv, Target_40) == 0x40);

std::uint32_t Append_Selected_Bit_Values(void*, const Bit_Mask_Holder_Iv* mask, Bit_Emitter_Iv* emitter) {
    static constexpr std::uint32_t kValues[6] = {0x80000000u, 0u, 1u, 2u, 4u, 8u};
    std::uint32_t result = 0;
    for (const std::uint32_t value : kValues) {
        std::uint32_t local = value;
        result = value;
        bool append;
        if (emitter->Enabled_10 != 0 && (value == 2 || value == 4 || value == 8)) {
            append = false;
        } else {
            append = value == 0 || (mask->Mask_1c & value) != 0;
        }
        if (append) {
            result = leaf::Append_Raw_Array_Element_BY(emitter->Target_40, reinterpret_cast<std::uintptr_t>(&local));
        }
    }
    return result;
}
REIMPL_REPLACE(0x1401a9740, Append_Selected_Bit_Values);

}  // namespace
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
namespace leaf {
void Sort_Avoidance_Candidates_IV(void** first, void** last, const float* origin) {
    if (first == last) return;
    for (int axis = 0; axis < 3; ++axis) avoidance_origin[axis] = origin[axis];
    Sort_Pointers_By_Callback_VP(first, last, last-first, [](const void* a, const void* b) {
        return Second_Point_Farther_From_Anchor(static_cast<const Point_Iv*>(a), static_cast<const Point_Iv*>(b));
    });
}
}
namespace leaf { bool Game_Tutorial_Flag_IV(void* p,void* in,double* out) { return ::Store_Flag_Scaled_Double(p,in,out); } }
namespace leaf { bool Game_Elapsed_Time_IV(void* p,void* in,double* out) { return ::Store_Scaled_Int_Difference(p,in,out); } }

void leaf::Pick_Random_Record_IV(const void* owner,void* first,void* second,std::uint8_t state) {
 ::Pick_Random_Records_Into_Outputs(static_cast<const Pick_Owner_Iv*>(owner),static_cast<Triple_Iv*>(first),static_cast<Triple_Iv*>(second),state);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65df70(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Scan_Targets_Store_Flag(static_cast<const Target_List_Owner_Iv*>(self),context,const_cast<double*>(output)))!=0;}
}

bool engine::modes::Formation_Projection::Greater(const void* first,const void* second) {
    return Compare_Projected_Points_Greater(static_cast<const Point_Iv*>(first),static_cast<const Point_Iv*>(second));
}
