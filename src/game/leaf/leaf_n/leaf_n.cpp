#include "game/render/game_scene.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/input/client_coordinates.hpp"
// Leaf group n: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
// Constructors and destructor bodies (SplineClass, SignalGeneratorClass,
// DrawTextClass, FillRectClass) and routines that call through vtables of
// unidentified classes are left to original code; see the group report.
#include <cmath>
#include <cstddef>
#include <cstdint>

#include <windows.h>

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"

namespace {

// ---- 0x14020af60 ----------------------------------------------------------
// Heading (degrees) at +8 of both objects. The difference is wrapped into
// [-180, 180] and compared by absolute value with the threshold. A threshold
// of 90 or more is replaced by 0.01. The comparison is written as "not
// greater than" so that a NaN difference reports true, as the original's
// setbe after comiss does.
struct HeadingObject {
    std::uint8_t Pad0[8];
    float Heading_8;
};
static_assert(offsetof(HeadingObject, Heading_8) == 0x8);

// Constants read from the image: 90.0f, 0.01f, 180.0f, 360.0f, -180.0f.
bool Heading_Difference_Within_Impl(void* first, void* second, float threshold) {
    const auto* a = static_cast<const HeadingObject*>(first);
    const auto* b = static_cast<const HeadingObject*>(second);
    float difference = a->Heading_8 - b->Heading_8;
    float limit = threshold;
    if (90.0f <= threshold) {
        limit = 0.01f;
    }
    while (180.0f < difference) {
        difference -= 360.0f;
    }
    while (difference <= -180.0f) {
        difference += 360.0f;
    }
    return !(std::fabs(difference) > limit);
}

// ---- 0x14020b070 ----------------------------------------------------------
// Component-wise sum of two 3-float vectors (out = a + b). Components 1 and 2
// are headings in degrees and are wrapped: at or above 360 loses 360; at or
// below -360 (y) or below 0 (z) gains 360. Component 0 is not wrapped.
// Returns out. Inputs are fully read before out is written, so out may alias.
float* Angle_Vec3_Add(const float* a, float* out, const float* b) {
    const float x = b[0] + a[0];
    float y = b[1] + a[1];
    float z = b[2] + a[2];
    if (y >= 360.0f) {
        y -= 360.0f;
    } else if (-360.0f >= y) {
        y += 360.0f;
    }
    if (z >= 360.0f) {
        z -= 360.0f;
    } else if (z < 0.0f) {
        z += 360.0f;
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
REIMPL_REPLACE(0x14020b070, Angle_Vec3_Add);

// ---- 0x14020d690 ----------------------------------------------------------
// Four calls to the pair predicate 0x14020d710(first, second, x) with x taken
// in order from first, first + 8, second and second + 8 (the last float of
// each object). Returns true only when all four succeed.
struct PairVectorHead {
    std::uint8_t Pad0[8];
    float Last_8;
};
static_assert(offsetof(PairVectorHead, Last_8) == 0x8);

bool Both_Vec_Checks_Pass(void* first, void* second) {
    auto* a = static_cast<PairVectorHead*>(first);
    auto* b = static_cast<PairVectorHead*>(second);
    if (!leaf::Separating_Axis_Test(first, second, static_cast<const float*>(first))) {
        return false;
    }
    if (!leaf::Separating_Axis_Test(first, second, &a->Last_8)) {
        return false;
    }
    if (!leaf::Separating_Axis_Test(first, second, static_cast<const float*>(second))) {
        return false;
    }
    return leaf::Separating_Axis_Test(first, second, &b->Last_8);
}
REIMPL_REPLACE(0x14020d690, Both_Vec_Checks_Pass);

// ---- 0x14021cf20 ----------------------------------------------------------
// Float table with 0x14-byte entries starting at +0xfa0 (entry 200 onward).
// Native mixer factor: game/audio/sample_playback.cpp.

// ---- 0x14022a220 ----------------------------------------------------------
// Owner with a count at +0x14 and 0x50-byte entries starting at +0x20. An entry
// with kind byte 1 (+8) and a pending byte (+9) set has the pending byte
// cleared, and when the byte at +0x3c is zero the entry's pointer (+0) is
// passed to 0x14021d550.
struct PendingEntry {
    void* Pointer_0;
    std::uint8_t Kind_8;
    std::uint8_t Pending_9;
    std::uint8_t Pad_a[0x32];
    std::uint8_t Other_3c;
    std::uint8_t Pad_3d[0x13];
};
static_assert(sizeof(PendingEntry) == 0x50);
static_assert(offsetof(PendingEntry, Kind_8) == 0x8);
static_assert(offsetof(PendingEntry, Pending_9) == 0x9);
static_assert(offsetof(PendingEntry, Other_3c) == 0x3c);

struct PendingEntryOwner {
    std::uint8_t Pad0[0x14];
    std::int32_t Count_14;
};
static_assert(offsetof(PendingEntryOwner, Count_14) == 0x14);

constexpr std::size_t kPendingEntriesOffset = 0x20;

void Release_Pending_Entries(void* self) { audio::Resume_Held_Stream_Samples(self); }
REIMPL_REPLACE(0x14022a220, Release_Pending_Entries);

// ---- 0x14022fd40 ----------------------------------------------------------
// Copies element `index` (12-byte, three dwords) of the vector whose begin
// pointer is at +0x10 into out, and returns out. No bounds check, as in the
// original.
struct Vec3Dwords {
    std::uint32_t X;
    std::uint32_t Y;
    std::uint32_t Z;
};
static_assert(sizeof(Vec3Dwords) == 0xc);

struct Vec3VectorHead {
    std::uint8_t Pad0[0x10];
    Vec3Dwords* Items_10;
};
static_assert(offsetof(Vec3VectorHead, Items_10) == 0x10);

// ---- 0x140261ab0 ----------------------------------------------------------
// Sub-object at +0x40 with two floats at +0x30/+0x34, a zero dword at +0x44 and
// floats at +0x48 and +0x4c. Stores ratio = |(p3 - p2) / (p5 - p4)| at +0x4c
// and 0x140783898(p3 - p2) at +0x48, refreshes the sub-object with
// 0x140141260 and 0x1401417c0, then stores p6 and p7 at +0x30 and +0x34 and
// refreshes again (the last call is a tail jump in the original). The sub-object
// pointer is reloaded for the second half.
struct IntervalSub {
    std::uint8_t Pad0[0x30];
    float Value_30;
    float Value_34;
    std::uint8_t Pad_38[0xc];
    std::int32_t Zero_44;
    float Value_48;
    float Value_4c;
};
static_assert(offsetof(IntervalSub, Value_30) == 0x30);
static_assert(offsetof(IntervalSub, Value_34) == 0x34);
static_assert(offsetof(IntervalSub, Zero_44) == 0x44);
static_assert(offsetof(IntervalSub, Value_48) == 0x48);
static_assert(offsetof(IntervalSub, Value_4c) == 0x4c);

struct IntervalOwner {
    std::uint8_t Pad0[0x40];
    IntervalSub* Sub_40;
};
static_assert(offsetof(IntervalOwner, Sub_40) == 0x40);

void Set_Interval_Ratio_And_Refresh(void* self, float p2, float p3, float p4, float p5, float p6, float p7) {
    auto* owner = static_cast<IntervalOwner*>(self);
    IntervalSub* sub = owner->Sub_40;
    sub->Zero_44 = 0;
    const float span = p3 - p2;
    const float ratio = std::fabs(span / (p5 - p4));
    const float helper = std::atan(span); // Native supported CRT arctangent.
    sub->Value_4c = ratio;
    sub->Value_48 = helper;
    leaf::Dispatch_Box_Layout_By_Mode(sub);
    leaf::Update_Camera_Frusta_QP(sub);
    sub = owner->Sub_40;
    sub->Value_30 = p6;
    sub->Value_34 = p7;
    leaf::Dispatch_Box_Layout_By_Mode(sub);
    leaf::Update_Camera_Frusta_QP(sub);
}
REIMPL_REPLACE(0x140261ab0, Set_Interval_Ratio_And_Refresh);

// ---- 0x14026cb30 ----------------------------------------------------------
// Writes two floats into out: out[0] = in[0] / 0x14025e960(), out[1] = in[1] /
// 0x14025e930(). Both getters ignore their register arguments and return an
// int. The input shorts are read around the first getter call, as in the
// original.
float* Client_Coordinates_Impl(float* out, const void* in) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    std::int16_t first;std::memcpy(&first,in,sizeof first);
    const float divisor0 = static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
    std::int16_t second;std::memcpy(&second,static_cast<const unsigned char*>(in)+sizeof first,sizeof second);
    out[0] = static_cast<float>(first) / divisor0;
    const float divisor1 = static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair());
    out[1] = static_cast<float>(second) / divisor1;
    return out;
}
float* Short_Pair_Ratio_To_Float2(float* out,const std::int16_t* in) {return Client_Coordinates_Impl(out,in);}
REIMPL_REPLACE(0x14026cb30, Short_Pair_Ratio_To_Float2);

// ---- 0x140276f90 ----------------------------------------------------------
// Stores a float into a grid of rows of 0x66 floats that starts at +0x78 of the
// data object pointed to by +0x90. A negative row means the current row count
// stored at +0xa0.
struct GridData {
    std::uint8_t Pad0[0x78];
    float Cells_78[1];
};
static_assert(offsetof(GridData, Cells_78) == 0x78);

struct GridOwner {
    std::uint8_t Pad0[0x90];
    GridData* Grid_90;
    std::uint8_t Pad_98[8];
    std::int32_t Count_a0;
};
static_assert(offsetof(GridOwner, Grid_90) == 0x90);
static_assert(offsetof(GridOwner, Count_a0) == 0xa0);

void Set_Grid_Cell(void* self, std::int32_t column, float value, std::int32_t row) {
    auto* owner = static_cast<GridOwner*>(self);
    if (row < 0) {
        row = owner->Count_a0;
    }
    float* cells = owner->Grid_90->Cells_78;
    cells[static_cast<std::int64_t>(row) * 0x66 + column] = value;
}
REIMPL_REPLACE(0x140276f90, Set_Grid_Cell);

}  // namespace

namespace leaf {

// Heading-difference predicate, forwarded to by recovered code (see
// leaf_api_n.hpp). The object parameters are HeadingObject pointers.
bool Heading_Difference_Within(void* first, void* second, float threshold) {
    return Heading_Difference_Within_Impl(first, second, threshold);
}

// Copies element `index` of the Vec3 vector at +0x10 into out (three dwords) and
// returns out. Forwarded to by recovered code (spline_handle.hpp). No bounds
// check, as in the original.
void* Copy_Vec3_At_Index(void* self, void* out, std::uint32_t index) {
    auto* vector = static_cast<Vec3VectorHead*>(self);
    const Vec3Dwords& item = vector->Items_10[index];
    auto* dwords = static_cast<std::uint32_t*>(out);
    dwords[0] = item.X;
    dwords[1] = item.Y;
    dwords[2] = item.Z;
    return out;
}



}  // namespace leaf
REIMPL_REPLACE(0x14020af60, leaf::Heading_Difference_Within);
REIMPL_REPLACE(0x14022fd40, leaf::Copy_Vec3_At_Index);

// Untyped entry point for other groups (leaf_api.hpp).

namespace leaf {

// Entry point for other groups (0x14022a220 is registered above).
void Release_Pending_Entries(void* self) {
    ::Release_Pending_Entries(self);
}

}  // namespace leaf
namespace engine::input {float* Normalize_Client_Coordinates(float* out,const std::uint32_t* packed) {return Client_Coordinates_Impl(out,packed);}}
namespace leaf { void Set_Interval_Ratio_And_Refresh(void* self, float p2, float p3, float p4, float p5, float p6, float p7) { ::Set_Interval_Ratio_And_Refresh(self, p2, p3, p4, p5, p6, p7); } }  // 0x140261ab0
namespace leaf { float* Angle_Vec3_Add_Entry(const float* a, float* out, const float* b) { return ::Angle_Vec3_Add(a, out, b); } }  // 0x14020b070

namespace engine::graphics {void Set_Game_Scene_Light_Intensity(void* scene,std::int32_t column,float value,std::int32_t row){::Set_Grid_Cell(scene,column,value,row);}}
