#include "game/render/display_publication.hpp"
#include "game/render/fog_resources.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/render_references.hpp"
#include "game/render/asset_manager_state.hpp"
// Leaf group kg: unrecovered routines in 0x1407d9ed0-0x1407e0000 (FOW grid, timed blends).
// Original names are unknown for every routine; the names describe the behaviour.
// REPORT.txt lists every assigned address and whether it was done or skipped.

#include "game/foundation/byte_memory.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"

namespace {

// ---- helpers ----------------------------------------------------------------

// minss / maxss: the result is the destination unless the comparison fails, in which
// case the source is returned (second operand on ties and NaN).
float Min_Sse(float dest, float src) {
    return dest < src ? dest : src;
}

float Max_Sse(float dest, float src) {
    return dest > src ? dest : src;
}

// Calls virtual slot `slot` of an object whose vtable pointer is its first qword.
template <class R, class... Args>
R Call_Slot(void* object, std::size_t slot, Args... args) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, Args...)>(vtable[slot])(object, args...);
}

// Releases a reference held in a field (virtual slot 1), then clears the field.
void Release_Field(void*& field) {
    if (field != nullptr) {
        Call_Slot<void>(field, 1);
    }
    field = nullptr;
}

// Reference update used for the two cached handles: when the new handle differs,
// release the old one (slot 1), store the new one, and add a reference (slot 0).
void Replace_Handle(void*& field, void* next) {
    void* old = field;
    if (old != next) {
        if (old != nullptr) {
            Call_Slot<void>(old, 1);
        }
        field = next;
        if (next != nullptr) {
            Call_Slot<void>(next, 0);
        }
    }
}

// Calls the original memset (0x14076c430) with a 32-bit count, sign-extended like movsxd.
void Zero_Bytes(void* destination, std::int32_t count) {
    foundation::Fill_Bytes( destination, std::int32_t{0},
                       static_cast<std::uint64_t>(static_cast<std::int64_t>(count)));
}

// cvttss2si: truncation, with 0x80000000 for NaN and out-of-range values.
std::int32_t Truncate_Float_To_Int(float value) {
    if (!(value > -2147483648.0f && value < 2147483648.0f)) {
        return INT32_MIN;
    }
    return static_cast<std::int32_t>(value);
}

// The original's floor: cvttss2si, then (unless the result is 0x80000000 or equals the
// float exactly) subtract one when the float is negative (movmskps sign bit).
std::int32_t Floor_Adjusted(float value) {
    std::int32_t truncated = Truncate_Float_To_Int(value);
    if (truncated == INT32_MIN) {
        return truncated;
    }
    if (static_cast<float>(truncated) == value) {
        return truncated;
    }
    return truncated - (std::signbit(value) ? 1 : 0);
}

// ---- object layouts ---------------------------------------------------------

// Per-object sub-record at +0x350 of a Fow grid object. Offsets from the disassembly of
// 1407dae70 (Float_104, Qword_f8, Float_100) and 1407de700 (Matrix_c8, 12 dwords).
struct Fow_Sub_Object {
    std::uint8_t Pad_00[0xc8];
    float Matrix_c8[12];   // 0xc8..0xf4
    std::uintptr_t Qword_f8;
    float Float_100;
    float Float_104;
};
static_assert(offsetof(Fow_Sub_Object, Matrix_c8) == 0xc8, "Matrix_c8 offset");
static_assert(offsetof(Fow_Sub_Object, Qword_f8) == 0xf8, "Qword_f8 offset");
static_assert(offsetof(Fow_Sub_Object, Float_100) == 0x100, "Float_100 offset");
static_assert(offsetof(Fow_Sub_Object, Float_104) == 0x104, "Float_104 offset");

// Fow grid object. The routines here read and write these fields; the names are the
// offsets' meaning as far as the code shows it.
struct Fow_Grid_Object {
    float Bounds[4];         // 0x00: min x, min y, max x, max y (1407daec0)
    float Float_10;          // 0x10
    std::uint8_t Flag_14;    // 0x14: nonzero when the cells are blurred first (1407dbc70)
    std::uint8_t Pad_15[3];
    float Matrix[12];        // 0x18..0x47: 3x4 transform, rows of four floats
    std::uint8_t Pad_48[0x350 - 0x48];
    void* Sub_350;           // 0x350: Fow_Sub_Object
    std::int32_t Width_358;  // 0x358: sample grid width
    std::int32_t Height_35c; // 0x35c: sample grid height
    void* Handle_360;        // 0x360
    void* Handle_368;        // 0x368
    void* Handle_370;        // 0x370: object with slots 17 and 23 (lookup and set)
    std::uint8_t* Cells_378; // 0x378: width * height byte cells
    void* Handle_380;        // 0x380
    void* Handle_388;        // 0x388
    std::int32_t Table_390[256];  // 0x390: per-cell values (mode 0 and other modes)
    std::int32_t Table_790[256];  // 0x790: mode 1
    std::int32_t Table_b90[256];  // 0xb90: mode 2
    std::int32_t Table_f90[256];  // 0xf90: mode 3
};
static_assert(offsetof(Fow_Grid_Object, Matrix) == 0x18, "Matrix offset");
static_assert(offsetof(Fow_Grid_Object, Sub_350) == 0x350, "Sub_350 offset");
static_assert(offsetof(Fow_Grid_Object, Width_358) == 0x358, "Width offset");
static_assert(offsetof(Fow_Grid_Object, Height_35c) == 0x35c, "Height offset");
static_assert(offsetof(Fow_Grid_Object, Handle_360) == 0x360, "Handle_360 offset");
static_assert(offsetof(Fow_Grid_Object, Handle_368) == 0x368, "Handle_368 offset");
static_assert(offsetof(Fow_Grid_Object, Handle_370) == 0x370, "Handle_370 offset");
static_assert(offsetof(Fow_Grid_Object, Cells_378) == 0x378, "Cells offset");
static_assert(offsetof(Fow_Grid_Object, Handle_380) == 0x380, "Handle_380 offset");
static_assert(offsetof(Fow_Grid_Object, Handle_388) == 0x388, "Handle_388 offset");
static_assert(offsetof(Fow_Grid_Object, Table_390) == 0x390, "Table_390 offset");
static_assert(offsetof(Fow_Grid_Object, Table_790) == 0x790, "Table_790 offset");
static_assert(offsetof(Fow_Grid_Object, Table_b90) == 0xb90, "Table_b90 offset");
static_assert(offsetof(Fow_Grid_Object, Table_f90) == 0xf90, "Table_f90 offset");

// ---- 0x1407da320: blend a sequence of timed entries ------------------------------

// Target of one entry: its virtual slot 4 is called with (t, context) and four floats
// are read back at 0x28..0x34.
struct Timed_Pose_Target {
    std::uint8_t Pad_00[0x28];
    float F_28;
    float F_2c;
    float F_30;
    float F_34;
};

struct Timed_Entry {
    std::uint8_t Pad_00[0x10];
    Timed_Pose_Target* Target_10;
    std::int32_t Start_18;
    std::int32_t Duration_1c;
    float T_20;
    float Out_24;
    float Out_28;
    float Out_2c;
    float Out_30;
};
static_assert(offsetof(Timed_Entry, Target_10) == 0x10, "Target offset");
static_assert(offsetof(Timed_Entry, Start_18) == 0x18, "Start offset");
static_assert(offsetof(Timed_Entry, T_20) == 0x20, "T offset");
static_assert(offsetof(Timed_Entry, Out_30) == 0x30, "Out_30 offset");

struct Timed_Blend_Set {
    Timed_Entry** Begin_00;
    Timed_Entry** End_08;
    std::uint8_t Pad_10[8];
    float Acc_18;
    float Acc_1c;
    float Acc_20;
    float Acc_24;
};
static_assert(offsetof(Timed_Blend_Set, Acc_18) == 0x18, "Acc_18 offset");
static_assert(offsetof(Timed_Blend_Set, Acc_24) == 0x24, "Acc_24 offset");

// Original name unknown. For each entry, t = (time - start) / duration. Entries with t
// outside [0, 1] (a NaN fails the test too) get zero outputs; the others run the target's
// slot 4 with (t, context) and copy its floats 0x28..0x34. The four accumulators sum
// the outputs over the sequence. The accumulators are zeroed even for an empty sequence.
void Blend_Timed_Entries(Timed_Blend_Set* set, std::int32_t time, void* context) {
    set->Acc_18 = 0.0f;
    set->Acc_1c = 0.0f;
    set->Acc_20 = 0.0f;
    set->Acc_24 = 0.0f;

    Timed_Entry** slot = set->Begin_00;
    if (slot == set->End_08) {
        return;
    }
    do {
        Timed_Entry* entry = *slot;
        const std::int32_t elapsed = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(time) - static_cast<std::uint32_t>(entry->Start_18));
        const float t = static_cast<float>(elapsed) / static_cast<float>(entry->Duration_1c);
        entry->T_20 = t;
        if (!(t >= 0.0f) || t > 1.0f) {
            entry->Out_24 = 0.0f;
            entry->Out_28 = 0.0f;
            entry->Out_2c = 0.0f;
            entry->Out_30 = 0.0f;
        } else {
            Call_Slot<void>(entry->Target_10, 4, t, context);
            // The original reloads the target after the call.
            Timed_Pose_Target* target = entry->Target_10;
            entry->Out_24 = target->F_28;
            entry->Out_28 = target->F_2c;
            entry->Out_2c = target->F_30;
            entry->Out_30 = target->F_34;
        }
        Timed_Entry* current = *slot;
        set->Acc_18 = set->Acc_18 + current->Out_24;
        set->Acc_1c = current->Out_28 + set->Acc_1c;
        set->Acc_20 = current->Out_2c + set->Acc_20;
        ++slot;
        set->Acc_24 = current->Out_30 + set->Acc_24;
    } while (slot != set->End_08);
}
REIMPL_REPLACE(0x1407da320, Blend_Timed_Entries);

// ---- 0x1407da450: clamped smoothstep window over three floats ------------------

// Original name unknown. The first and second arguments are clamped to [0, 1] (NaN
// gives 0); the third gives cap = 1 - clamp(c). lo and hi are the min and max of cap and
// the clamped second argument. Inside [lo, hi] the result is 1 (above hi it fades out
// with a smoothstep over (a - hi) / (1 - hi), 0 once a reaches 1). Below lo the result
// rises as a smoothstep of a / lo, and is 0 for a <= 0 or NaN. The constants 1.0 and 3.0
// come from .rdata (0x1407ffaf8, 0x1408007d8).
float Smoothstep_Window(float a, float b, float c) {
    const float one = 1.0f;
    const float three = 3.0f;

    const float clamped_c = (c >= 0.0f) ? Min_Sse(c, one) : 0.0f;
    const float clamped_b = (b >= 0.0f) ? Min_Sse(b, one) : 0.0f;
    const float cap = one - clamped_c;
    const float hi = Max_Sse(cap, clamped_b);
    const float lo = Min_Sse(cap, clamped_b);

    if (a >= lo) {
        if (!(a > hi)) {
            return one;
        }
        if (a >= one) {
            // The original subtracts one from itself; retain signed zero for
            // the current SSE rounding mode instead of folding to literal zero.
            const volatile float zero_operand = one;
            return zero_operand - zero_operand;
        }
        const float x = (a - hi) / (one - hi);
        return one - (three - (x + x)) * (x * x);
    }
    if (!(a > 0.0f)) {
        return 0.0f;
    }
    const float x = a / lo;
    return (three - (x + x)) * (x * x);
}
REIMPL_REPLACE(0x1407da450, Smoothstep_Window);

// ---- 0x1407da9e0: release the handles and buffer of a Fow grid object ---------------



// ---- 0x1407dab30: refresh the global float4 pairs from the object ---------------

// Original name unknown. Chooses the object at 0x360 when it is set and the global byte
// 0x140a12501 is nonzero, otherwise the object at 0x368; stores it into the global
// reference 0x140a704d0; copies the float4 at +0x18 into 0x140a12b70/0x140a701e0 and
// the float4 at +0x28 into 0x140a12b80/0x140a700a8 (a tail jump).
void Refresh_Global_Pair(Fow_Grid_Object* self) {
    void* target = self->Handle_368;
    if (self->Handle_360 != nullptr && engine::graphics::Fog_Of_War_Rendering() != 0) {
        target = self->Handle_360;
    }
    engine::graphics::Set_Fog_Of_War_Texture(target);
    statics::Set_Two_Global_Float4<0x140a12b70, 0x140a701e0>(&self->Matrix[0]);
    statics::Set_Two_Global_Float4<0x140a12b80, 0x140a700a8>(&self->Matrix[4]);
}
REIMPL_REPLACE(0x1407dab30, Refresh_Global_Pair);

// ---- 0x1407dab80: refresh the two cached handles and notify the manager -----------

// Original name unknown. Looks up two named resources through the global manager at
// 0x140a62700 (0x1401427f0), and replaces the cached handles at 0x380 and 0x388 when they
// change: the old handle is released (slot 1), the new one is referenced (slot 0). Then
// it asks the object at 0x370 for the id of the name 0x1408ff0a0 (slot 17) and, unless
// the id is -1, passes that id and the handle at 0x380 to its slot 23.
void Refresh_Cached_Handles(Fow_Grid_Object* self) {
    void* manager = *engine::graphics::Asset_Manager_Field<void*>();

    void* first = static_cast<void*>(leaf::Find_Load_Texture_YI(manager, engine::graphics::fog::Grid_Texture,
                                      static_cast<std::uint8_t>(1), static_cast<std::uint8_t>(1),
                                      std::int32_t{0}));
    Replace_Handle(self->Handle_380, first);

    void* second = static_cast<void*>(leaf::Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),
                                       engine::graphics::fog::Reinforcement_Texture,
                                       static_cast<std::uint8_t>(1), static_cast<std::uint8_t>(1),
                                       std::int32_t{0}));
    Replace_Handle(self->Handle_388, second);

    const std::int32_t id = Call_Slot<std::int32_t>(self->Handle_370, 17,
                                                    engine::graphics::fog::Grid_Parameter);
    if (id != -1) {
        Call_Slot<void>(self->Handle_370, 23, id, self->Handle_380);
    }
}
REIMPL_REPLACE(0x1407dab80, Refresh_Cached_Handles);

// ---- 0x1407dac80: bilinear sample of a byte grid at a 3-component point ---------

// Original name unknown. p = (x, y, z) maps through the 2x4 matrix to (u, v); both must
// be strictly inside (0, 1) (NaN fails) or the sample is 0. The cell coordinates are
// (u * (W-1), v * (H-1)) floored, and each of the four neighbours is weighted by a
// fraction product scaled by 255. Each weight is truncated to a byte before the
// multiply, as the original does, and the sum is shifted right by 8. The result is
// returned in al; the failure path returns 0. The floor and the int->float->int round
// trip of the cell indices are identities for grid sizes below 2^24, so they are not
// repeated. The constant 255.0 comes from .rdata at 0x1408054e8.
std::uint8_t Sample_Grid_Bilinear(Fow_Grid_Object* self, const float* p) {
    const std::uint8_t* cells = self->Cells_378;
    if (cells == nullptr) {
        return 0;
    }
    const float x = p[0];
    const float y = p[1];
    const float z = p[2];
    const float u = (y * self->Matrix[1] + x * self->Matrix[0]) + (z * self->Matrix[2] + self->Matrix[3]);
    const float v = (y * self->Matrix[5] + x * self->Matrix[4]) + (z * self->Matrix[6] + self->Matrix[7]);
    if (!(u > 0.0f) || !(u < 1.0f) || !(v > 0.0f) || !(v < 1.0f)) {
        return 0;
    }

    const std::int32_t width = self->Width_358;
    const std::int32_t height = self->Height_35c;
    const float fx_scaled = static_cast<float>(width - 1) * u;
    const float fy_scaled = static_cast<float>(height - 1) * v;

    const std::int32_t x0 = Floor_Adjusted(fx_scaled);
    const std::int32_t y0 = Floor_Adjusted(fy_scaled);
    const float fx = fx_scaled - static_cast<float>(x0);
    const float fy = fy_scaled - static_cast<float>(y0);
    const float scale = 255.0f;

    // Corner weights: (x0+1, y0), (x0+1, y0+1), (x0, y0), (x0, y0+1), each truncated to a byte.
    const std::uint8_t w_right_low = static_cast<std::uint8_t>(
        Truncate_Float_To_Int(((1.0f - fy) * fx) * scale));
    const std::uint8_t w_right_high = static_cast<std::uint8_t>(
        Truncate_Float_To_Int((fy * fx) * scale));
    const std::uint8_t w_left_low = static_cast<std::uint8_t>(
        Truncate_Float_To_Int(((1.0f - fx) * (1.0f - fy)) * scale));
    const std::uint8_t w_left_high = static_cast<std::uint8_t>(
        Truncate_Float_To_Int(((1.0f - fx) * fy) * scale));

    const std::int32_t base = y0 * width + x0;
    const std::int32_t next_row = (y0 + 1) * width + x0;
    std::uint32_t sum = static_cast<std::uint32_t>(w_right_low) * cells[base + 1];
    sum += static_cast<std::uint32_t>(w_right_high) * cells[next_row + 1];
    sum += static_cast<std::uint32_t>(w_left_low) * cells[base];
    sum += static_cast<std::uint32_t>(w_left_high) * cells[next_row];
    return static_cast<std::uint8_t>(sum >> 8);
}
REIMPL_REPLACE(0x1407dac80, Sample_Grid_Bilinear);

// ---- 0x1407dae70: set the sub-record's float and reset its qword ---------------

// Original name unknown. Stores value_104 into the sub-record at +0x104, zeroes its qword
// at +0xf8, sets the float at +0x100 to 1.0, stores value_10 at this+0x10, and returns
// the sub-record (rax still holds it at the ret).
void* Set_Sub_104_Reset_100(Fow_Grid_Object* self, float value_104, float value_10) {
    Fow_Sub_Object* sub = static_cast<Fow_Sub_Object*>(self->Sub_350);
    sub->Float_104 = value_104;
    sub->Qword_f8 = 0;
    sub->Float_100 = 1.0f;
    self->Float_10 = value_10;
    return sub;
}
REIMPL_REPLACE(0x1407dae70, Set_Sub_104_Reset_100);

// ---- 0x1407daec0: bounds and transform of a Fow grid object ---------------------

// Original name unknown. Writes the min/max box of the two points a and b into
// Bounds[0..3], then builds the transform in Matrix: an identity 3x4 whose translation
// column is set from the points, scaled by the differences (b.x - a.x) and (a.y - b.y).
// The matrix is then replaced by 1407dae70's result through 0x14022d390 (a copy/inverse of
// the 3x4 into a local buffer), and the local is copied back. The tail jump to 0x1407de700
// copies twelve dwords into the sub-record at +0x350 from Matrix (recovered as
// leaf::Set_Transform_C8_12 in leaf_kh). The routine returns the dword it read last, which
// is Matrix[11], as its eax.
std::uint32_t Set_Bounds_And_Matrix(Fow_Grid_Object* self, const float* a, const float* b) {
    const float a_x = a[0];
    const float a_y = a[1];
    const float b_x = b[0];
    const float b_y = b[1];

    self->Bounds[0] = Min_Sse(a_x, b_x);
    self->Bounds[1] = Min_Sse(a_y, b_y);
    self->Bounds[2] = Max_Sse(b_x, a_x);
    self->Bounds[3] = Max_Sse(a_y, b_y);

    // Identity 3x4 (the original stores these as qword/dword writes).
    self->Matrix[0] = 1.0f;
    self->Matrix[1] = 0.0f;
    self->Matrix[2] = 0.0f;
    self->Matrix[3] = 0.0f;
    self->Matrix[4] = 0.0f;
    self->Matrix[5] = 1.0f;
    self->Matrix[6] = 0.0f;
    self->Matrix[7] = 0.0f;
    self->Matrix[8] = 0.0f;
    self->Matrix[9] = 0.0f;
    self->Matrix[10] = 1.0f;
    self->Matrix[11] = 0.0f;

    const float dy = a_y - b_y;
    const float dx = b_x - a_x;
    self->Matrix[3] = a_x;
    self->Matrix[7] = b_y * self->Matrix[5] + self->Matrix[7];
    self->Matrix[11] = b_y * self->Matrix[9] + self->Matrix[11];
    self->Matrix[0] = dx;
    self->Matrix[1] = dy * self->Matrix[1];
    self->Matrix[4] = dx * self->Matrix[4];
    self->Matrix[5] = dy * self->Matrix[5];
    self->Matrix[8] = dx * self->Matrix[8];
    self->Matrix[9] = dy * self->Matrix[9];

    float transformed[12];
    leaf::Invert_Affine_Matrix_RC(static_cast<void*>(self->Matrix), static_cast<void*>(transformed));
    std::memcpy(self->Matrix, transformed, sizeof transformed);

    leaf::Set_Transform_C8_12(self->Sub_350, reinterpret_cast<const std::uint32_t*>(self->Matrix));
    std::uint32_t last_dword;
    std::memcpy(&last_dword, &self->Matrix[11], sizeof last_dword);
    return last_dword;
}
REIMPL_REPLACE(0x1407daec0, Set_Bounds_And_Matrix);

// ---- 0x1407dc220: clear part of a byte grid for a column span -------------------

// Span record passed by the caller (four ints). Original name unknown.
struct Clear_Span {
    std::int32_t Col_Begin_00;
    std::int32_t Col_End_04;
    std::int32_t Row_Begin_08;
    std::int32_t Row_End_0c;
};
static_assert(sizeof(Clear_Span) == 0x10, "Clear_Span size");

// Original name unknown. Clears bytes of the grid at +0x378 for the span: the first row's
// columns [Col_Begin, Col_End) once (Row_Begin == 0), the last row when Row_End equals the
// row limit, column 0 of rows Row_Begin..Row_End-1 when Col_Begin is 0, and the last
// column of the same rows when Col_End equals the stride. Rows are `stride` bytes apart.
// Each block updates the span record as the original does.
void Clear_Span_Cells(Fow_Grid_Object* self, std::int32_t row_limit, std::int32_t stride,
                      Clear_Span* span) {
    std::uint8_t* cells = self->Cells_378;
    const std::int32_t count = span->Col_End_04 - span->Col_Begin_00;

    if (span->Row_Begin_08 == 0) {
        Zero_Bytes(cells + span->Col_Begin_00, count);
        span->Row_Begin_08 = span->Row_Begin_08 + 1;
    }
    if (span->Row_End_0c == row_limit) {
        Zero_Bytes(cells + (span->Row_End_0c - 1) * stride + span->Col_Begin_00, count);
        span->Row_End_0c = span->Row_End_0c - 1;
    }

    if (span->Col_Begin_00 == 0) {
        std::int32_t row = span->Row_Begin_08;
        if (row < span->Row_End_0c) {
            std::int32_t offset = row * stride;
            do {
                ++row;
                cells[offset] = 0;
                offset += stride;
            } while (row < span->Row_End_0c);
        }
        span->Col_Begin_00 = 1;
    }

    if (span->Col_End_04 == stride) {
        std::int32_t row = span->Row_Begin_08;
        if (row < span->Row_End_0c) {
            std::int32_t offset = (row + 1) * stride;
            do {
                ++row;
                cells[offset - 1] = 0;
                offset += stride;
            } while (row < span->Row_End_0c);
        }
        span->Col_End_04 = span->Col_End_04 - 1;
    }
}
REIMPL_REPLACE(0x1407dc220, Clear_Span_Cells);

// ---- 0x1407dba80: box blur of a byte region with two running column tables -----------

// Region record passed by the caller: four ints. Original name unknown.
struct Box_Region {
    std::int32_t Left_00;    // p0: first column is Left - 1
    std::int32_t Right_04;   // p1: columns run to Right + 1 (exclusive)
    std::int32_t Top_08;     // p2: rows Top - 1 .. Bottom
    std::int32_t Bottom_0c;  // p3
};
static_assert(sizeof(Box_Region) == 0x10, "Box_Region size");

// Original name unknown. Clears two 0x2000-byte int tables at 0x140b40ea0 (column sums)
// and 0x140b42ea0 (pair sums). The first two rows (Top - 1 and Top) fill the tables: a
// running sum along each row (prev byte plus the previous pair sum) feeds
// table1[c] = running sum and table2[c] = old table1[c] + running sum. Rows Top + 1 to
// Bottom then slide the same way and write
//   data[Top * stride + c - 1] = (table2_old[c] + 8 + (table1_old[c] + run)) >> 4
// for columns c >= Left + 1 (low byte), so the output overwrites the input buffer one row
// up from the row being read. The rcx argument is never read.
void Box_Blur_Region(std::uintptr_t, std::uint8_t* data, std::int32_t stride, Box_Region* region) {
    const std::int32_t left = region->Left_00;
    const std::int32_t right = region->Right_04;
    const std::int32_t top = region->Top_08;
    const std::int32_t bottom = region->Bottom_0c;

    // Each invocation owns the same two 0x2000-byte zeroed tables.
    std::int32_t column_sum[2048]{};
    std::int32_t pair_sum[2048]{};

    const std::int32_t start_col = left - 1;
    const std::int32_t end_col = right + 1;

    // Rows Top - 1 and Top: the test "Top - 1 < Top + 1" always holds, so both run.
    std::uint8_t* row = data + static_cast<std::ptrdiff_t>(top - 1) * stride;
    for (int pass = 0; pass < 2; ++pass) {
        std::uint32_t prev = 0;
        std::int32_t run = 0;
        for (std::int32_t col = start_col; col < end_col; ++col) {
            const std::uint8_t b = row[col];
            const std::int32_t t = static_cast<std::int32_t>(b) + static_cast<std::int32_t>(prev);
            const std::int32_t new_run = t + run;
            const std::int32_t old_column = column_sum[col];
            column_sum[col] = new_run;
            pair_sum[col] = old_column + new_run;
            prev = b;
            run = t;
        }
        row += stride;
    }

    if (top + 1 < bottom + 1) {
        std::int32_t out_row = top * stride;
        std::uint8_t* src_row = data + static_cast<std::ptrdiff_t>(top + 1) * stride;
        std::int32_t remaining = bottom - top;
        do {
            std::uint32_t prev = 0;
            std::int32_t run = 0;
            for (std::int32_t col = start_col; col < end_col; ++col) {
                const std::uint8_t b = src_row[col];
                const std::int32_t t = static_cast<std::int32_t>(b) + static_cast<std::int32_t>(prev);
                const std::int32_t new_run = t + run;
                const std::int32_t old_column = column_sum[col];
                const std::int32_t sum_pair = old_column + new_run;
                column_sum[col] = new_run;
                const std::int32_t old_pair = pair_sum[col];
                if (col >= left + 1) {
                    const std::int32_t value = (old_pair + 8 + sum_pair) >> 4;
                    data[out_row + col - 1] = static_cast<std::uint8_t>(value);
                }
                pair_sum[col] = sum_pair;
                run = t;
                prev = b;
            }
            src_row += stride;
            out_row += stride;
            --remaining;
        } while (remaining != 0);
    }
}
REIMPL_REPLACE(0x1407dba80, Box_Blur_Region);

// ---- 0x1407dbc70: blur the cells (flag at +0x14), then fill and flush a region -------

// Original name unknown. When the flag at +0x14 is set, the box blur (0x1407dba80)
// runs over the cells with blur_region (fourth argument). Then the table selected by
// mode (1: +0x790, 2: +0xb90, 3: +0xf90, otherwise +0x390) provides a value per cell:
// for each row in [Top, Bottom) and column in [Left, Right) of region, the cell's byte
// indexes the table and the value goes to 0x14013e490 with (object, column, row). The
// object's begin and flush calls are 0x14013e3e0 and 0x14013e5c0. Afterwards mode 0 uses
// the handle at +0x380 and mode 3 the handle at +0x388 (other modes return): if the
// handle is set and the object at +0x370 returns an id for "GridTexture" (slot 17), its
// slot 23 receives that id and the handle. The fourth argument (r9) is only passed to the
// blur; r8 is not read.
void Blur_And_Flush_Grid(Fow_Grid_Object* self, std::int32_t stride, std::uintptr_t,
                         Box_Region* blur_region, Box_Region* region, std::int32_t mode) {
    if (self->Flag_14 != 0) {
        Box_Blur_Region(reinterpret_cast<std::uintptr_t>(self), self->Cells_378, stride, blur_region);
    }

    const std::int32_t* table = self->Table_390;
    if (mode == 1) {
        table = self->Table_790;
    } else if (mode == 2) {
        table = self->Table_b90;
    } else if (mode == 3) {
        table = self->Table_f90;
    }

    {
        engine::graphics::frames::Display_Writer write(self->Handle_360,engine::graphics::frames::Display_Layer::Fog);
        leaf::Lock_2D_Texture_NA(self->Handle_360, nullptr, nullptr);
    }

    std::int32_t row = region->Top_08;
    if (row < region->Bottom_0c) {
        std::int32_t end_col = region->Right_04;
        std::int32_t row_offset = row * stride;
        do {
            std::int32_t col = region->Left_00;
            if (col < end_col) {
                std::int32_t index = row_offset + col;
                do {
                    const std::uint8_t cell = self->Cells_378[index];
                    leaf::Write_Texture_Pixel_MS(self->Handle_360, static_cast<std::uint32_t>(col), row,
                                       table[cell]);
                    end_col = region->Right_04;
                    ++index;
                    ++col;
                } while (col < end_col);
            }
            ++row;
            row_offset += stride;
        } while (row < region->Bottom_0c);
    }

    leaf::Unlock_2D_Texture_MG(self->Handle_360);

    void* handle;
    if (mode == 0) {
        handle = self->Handle_380;
    } else {
        if (mode != 3) {
            return;
        }
        handle = self->Handle_388;
    }
    if (handle != nullptr) {
        const std::int32_t id = Call_Slot<std::int32_t>(self->Handle_370, 17,
                                                        engine::graphics::fog::Grid_Parameter);
        if (id != -1) {
            Call_Slot<void>(self->Handle_370, 23, id, handle);
        }
    }
}
REIMPL_REPLACE(0x1407dbc70, Blur_And_Flush_Grid);

}  // namespace

namespace leaf {
void Blend_Timed_Camera_Entries_KG(void* self,std::int32_t time,void* context) {Blend_Timed_Entries(static_cast<Timed_Blend_Set*>(self),time,context);}
float Evaluate_Camera_Noise_Envelope_KG(float time,float fadeIn,float fadeOut) {return Smoothstep_Window(time,fadeIn,fadeOut);}
void Refresh_Fog_Global_Pair_Entry(void* self) {Refresh_Global_Pair(static_cast<Fow_Grid_Object*>(self));}
void Refresh_Fog_Cached_Handles_Entry(void* self) {Refresh_Cached_Handles(static_cast<Fow_Grid_Object*>(self));}
std::uint32_t Set_Fog_Bounds_And_Matrix_Entry(void* self,const float* first,const float* second) {return Set_Bounds_And_Matrix(static_cast<Fow_Grid_Object*>(self),first,second);}
}
namespace leaf { void* Set_Fog_Sub_104_Reset_100_Entry(void* self,float value104,float value10) { return ::Set_Sub_104_Reset_100(static_cast<Fow_Grid_Object*>(self),value104,value10); } } // 0x1407dae70
