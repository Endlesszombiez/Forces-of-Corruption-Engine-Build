#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group fv: small geometry, bounds and record routines. Original names are
// unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"

namespace leaf {
namespace {

// Win32 import slots used by the routines below.
using GetCurrentThreadIdFn = std::uint32_t (*)();
using GetModuleHandleAFn = void* (*)(const char*);
using GetProcAddressFn = void* (*)(void*, const char*);
using GlobalMemoryStatusExFn = std::int32_t (*)(void*);
using GlobalMemoryStatusFn = void (*)(void*);

// The guard used by the routines that touch the shared object (the owner thread
// is recorded at 0x140a155d0 while the byte at 0x140a62740 is set). The body
// runs when the current thread is not that owner, or when the byte is clear.
bool Body_Runs_On_This_Thread() {
    const std::uint32_t thread_id = (*reimpl::at<GetCurrentThreadIdFn>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    return thread_id != *engine::threading::Main_Id_Field<std::uint32_t>() ||
           *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() == 0;
}

// minss / maxss: minss returns the first operand when it is less than the
// second and the second otherwise; maxss returns the first when it is greater.
// A NaN in either operand therefore yields the second operand.
float Min_Ss(float a, float b) {
    return a < b ? a : b;
}

float Max_Ss(float a, float b) {
    return a > b ? a : b;
}

// Center of an object in the 2D plane (the same +0x10 / +0x14 floats that
// leaf_u's pair sum reads).
struct Axis_Center_Object {
    std::uint8_t Pad_0[0x10];
    float X_10;
    float Y_14;
};
static_assert(offsetof(Axis_Center_Object, X_10) == 0x10);
static_assert(offsetof(Axis_Center_Object, Y_14) == 0x14);

// MEMORYSTATUSEX (0x40 bytes); the legacy MEMORYSTATUS has the same total field
// at +8, so one buffer type serves both calls.
struct Memory_Status_Buffer {
    std::uint32_t Length_0;
    std::uint32_t Load_4;
    std::uint64_t Total_Phys_8;
    std::uint8_t Pad_10[0x30];
};
static_assert(sizeof(Memory_Status_Buffer) == 0x40);
static_assert(offsetof(Memory_Status_Buffer, Total_Phys_8) == 0x8);

// Record node of the list owned by 0x1402611c0. Sub_18 is the address of an
// embedded sub-object that is passed on, not read.
struct Record_Node {
    Record_Node* Next_0;
    Record_Node* Prev_8;
    void* Object_10;
    std::uint8_t Sub_18[0x20];
    std::int32_t Int_38;
    std::uint8_t Pad_3c[4];
    float Float_40;
    std::uint8_t Byte_44;
    std::uint8_t Byte_45;
    std::uint8_t Byte_46;
};
static_assert(offsetof(Record_Node, Object_10) == 0x10);
static_assert(offsetof(Record_Node, Int_38) == 0x38);
static_assert(offsetof(Record_Node, Float_40) == 0x40);
static_assert(offsetof(Record_Node, Byte_44) == 0x44);
static_assert(offsetof(Record_Node, Byte_45) == 0x45);
static_assert(offsetof(Record_Node, Byte_46) == 0x46);

struct Record_List_Owner {
    std::uint8_t Pad_0[8];
    Record_Node* Sentinel_8;
};
static_assert(offsetof(Record_List_Owner, Sentinel_8) == 0x8);

// Box and extents of the object used by 0x14026a470.
struct Extent_Box_Owner {
    std::uint8_t Pad_0[0xa4];
    float Min_X_A4;
    float Min_Y_A8;
    float Max_X_AC;
    float Max_Y_B0;
    std::uint8_t Pad_B4[0xe8 - 0xb4];
    std::int32_t Extent_E8;
    std::int32_t Extent_EC;
};
static_assert(offsetof(Extent_Box_Owner, Min_X_A4) == 0xa4);
static_assert(offsetof(Extent_Box_Owner, Max_Y_B0) == 0xb0);
static_assert(offsetof(Extent_Box_Owner, Extent_E8) == 0xe8);
static_assert(offsetof(Extent_Box_Owner, Extent_EC) == 0xec);

}  // namespace

// 0x14020dc90: projects both objects onto the 2D axis (axis[0], axis[1]) with
// 0x14020d140 (leaf::Abs_Weighted_Pair_Sum), sums the two extents, and returns
// how far |offset| between the two centres (0x1407760bc = fabs) exceeds that
// sum. Returns 0 when the sum is zero or when the sum is not less than the
// magnitude. A NaN sum falls through to the subtraction, because the original
// compares with jae, which a NaN does not take.
float Axis_Separation_Gap(void* first, void* second, const float* axis) {
    const float first_proj = Abs_Weighted_Pair_Sum(first, axis);
    const float second_proj = Abs_Weighted_Pair_Sum(second, axis);
    const float sum = second_proj + first_proj;
    if (sum != 0.0f) {
        const auto* a = static_cast<const Axis_Center_Object*>(first);
        const auto* b = static_cast<const Axis_Center_Object*>(second);
        const float offset = (b->Y_14 - a->Y_14) * axis[1] + (b->X_10 - a->X_10) * axis[0];
        const float magnitude = static_cast<float>(
            foundation::Absolute(static_cast<double>(offset)));
        if (sum >= magnitude) {
            return 0.0f;
        }
        return magnitude - sum;
    }
    return 0.0f;
}

// 0x140216650: returns the total physical memory in kilobytes. It loads
// GetModuleHandleA and GetProcAddress from the import slots and looks up
// GlobalMemoryStatusEx (struct size 0x40, dwLength set to 0x40). The total at
// +8 shifted right by 10 is the result when that call succeeds. Otherwise it
// falls back to GlobalMemoryStatus and returns its total the same way. Returns 0
// when Kernel32 is not found. Both proc addresses are looked up before either is
// used, as in the original.
// 0x14026a470: under the thread guard, stores both points at +0xa4..+0xb0, then
// keeps the lower corner (minss per axis) and the upper corner (maxss per axis)
// of the two points in that box, and stores the two int arguments at +0xe8 and
// +0xec. Under the guard again, it calls 0x14026c1e0(self, +0xe8, +0xec, false).
// The original returns that call's rax on one path; every caller treats the
// routine as void, so it is declared void here.
void Expand_Extent_Box(void* self, const float* lower, const float* upper,
                       std::int32_t extent_e8, std::int32_t extent_ec) {
    auto* owner = static_cast<Extent_Box_Owner*>(self);
    const float lower_x = lower[0];
    const float lower_y = lower[1];
    const float upper_x = upper[0];
    const float upper_y = upper[1];
    if (!Body_Runs_On_This_Thread()) {
        return;
    }
    owner->Min_X_A4 = lower_x;
    owner->Min_Y_A8 = lower_y;
    owner->Max_X_AC = upper_x;
    owner->Max_Y_B0 = upper_y;
    owner->Min_X_A4 = Min_Ss(lower_x, upper_x);
    owner->Min_Y_A8 = Min_Ss(lower_y, upper_y);
    owner->Max_X_AC = Max_Ss(lower_x, upper_x);
    owner->Max_Y_B0 = Max_Ss(lower_y, upper_y);
    owner->Extent_E8 = extent_e8;
    owner->Extent_EC = extent_ec;
    if (Body_Runs_On_This_Thread()) {
        static_cast<bool>(leaf::Ensure_Minimap_Textures_VU(self, owner->Extent_E8, owner->Extent_EC,
                           std::uint8_t{0}));
    }
}

// 0x1402611c0: the owner's list (sentinel at +8) holds records. The first pass
// calls 0x140270280 (leaf::Release_Raster_Buffers_CV) on each record's object at
// +0x10. The second pass calls 0x1402706c0(object, arg, &record+0x18, dword +0x38,
// byte +0x45, byte +0x46, byte +0x44, float +0x40) on each record. The routine
// always returns true.
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
} // namespace leaf
REIMPL_REPLACE(0x14020dc90, leaf::Axis_Separation_Gap);
REIMPL_REPLACE(0x14026a470, leaf::Expand_Extent_Box);
