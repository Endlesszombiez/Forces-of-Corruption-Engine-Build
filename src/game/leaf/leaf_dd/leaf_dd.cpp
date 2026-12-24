#include "game/behaviors/locomotor_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/trigonometry.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_dh/leaf_api_dh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"

// Virtual group leaf_dd: LocomotorCommonClass methods (vtable 0x140869ea0,
// slots 39-93). Each object reaches the game object at +0x28 (GO:%d traces use
// its id at +0x50), and that object's locomotor data pack at +0xa8
// (LocomotorDataPackClass, see game/datapack/dp_f/locomotor_data_pack.hpp).
// Original names are unknown; names describe what each function does.

namespace leaf_dd {

// Float constants of the original's degrees-to-radians multiply, read from
// .rdata: C1 = 0x1408007dc (0x40490fdb = pi), C2 = 0x1408007d4 (2.0),
// C3 = 0x1408007f4 (360.0). The original computes (C1 * C2) / C3 * degrees.
constexpr float kPi = 3.1415927f;
constexpr float kTwo = 2.0f;
constexpr float k360 = 360.0f;

// Heading source: a float at +8 read as degrees (original type unknown).
struct HeadingDd {
    std::uint8_t Pad0[8];
    float Degrees;
};
static_assert(offsetof(HeadingDd, Degrees) == 8);

// Type object at game object +0x298; only the float at +0x23b0 is touched.
struct ObjectTypeDd {
    std::uint8_t Pad0[0x23b0];
    float Float_23b0;
};
static_assert(offsetof(ObjectTypeDd, Float_23b0) == 0x23b0);

// 0x70-byte queued element of the datapack vector at +0x138. Fields are the
// LocomotorSubObject fields at sub +0x30 and +0x44 plus the byte at +0x6d.
struct LocomotorElementDd {
    std::uint8_t Pad0[0x48];
    std::int32_t Tag_48;     // +0x48 (sub +0x30): 1 and 5 are tested by callers
    std::uint8_t Pad4c[0x5c - 0x4c];
    std::uint8_t Flag_5c;    // +0x5c (sub +0x44)
    std::uint8_t Pad5d[0x6d - 0x5d];
    std::uint8_t Flag_6d;    // +0x6d
    std::uint8_t Pad6e[2];
};
static_assert(sizeof(LocomotorElementDd) == 0x70);
static_assert(offsetof(LocomotorElementDd, Tag_48) == 0x48);
static_assert(offsetof(LocomotorElementDd, Flag_5c) == 0x5c);
static_assert(offsetof(LocomotorElementDd, Flag_6d) == 0x6d);

// Locomotor data pack at game object +0xa8 (LocomotorDataPackClass). The
// element vector is {first, last, capacity} at +0x138, +0x140, +0x148.
struct LocomotorDataPackDd {
    std::uint8_t Pad0[0x48];
    std::int32_t Kind_48;                  // +0x48: locomotor kind, switched on
    std::uint8_t Pad4c[0xec - 0x4c];
    float Float_ec;                        // +0xec
    std::uint8_t Padf0[0x138 - 0xf0];
    LocomotorElementDd* Elements_First;    // +0x138
    LocomotorElementDd* Elements_End;      // +0x140 (one past the last element)
    LocomotorElementDd* Elements_Capacity; // +0x148
    std::uint8_t Pad150[0x248 - 0x150];
    std::int32_t Marker_248;               // +0x248: queued marker
    std::uint8_t Pad24c[0x260 - 0x24c];
    std::uint8_t Suspended_260;            // +0x260: 1 while the locomotor is suspended
    std::uint8_t Pad261[0x264 - 0x261];
    std::uint32_t Value_264;               // +0x264: copy of the global at 0x140b0a320
};
static_assert(offsetof(LocomotorDataPackDd, Kind_48) == 0x48);
static_assert(offsetof(LocomotorDataPackDd, Float_ec) == 0xec);
static_assert(offsetof(LocomotorDataPackDd, Elements_First) == 0x138);
static_assert(offsetof(LocomotorDataPackDd, Elements_End) == 0x140);
static_assert(offsetof(LocomotorDataPackDd, Marker_248) == 0x248);
static_assert(offsetof(LocomotorDataPackDd, Suspended_260) == 0x260);
static_assert(offsetof(LocomotorDataPackDd, Value_264) == 0x264);

// Game object (the owner of the locomotor behavior).
struct GameObjectDd {
    std::uint8_t Pad0[0x50];
    std::int32_t Id;                 // +0x50, printed by the GO:%d traces
    std::uint8_t Pad54[0x84 - 0x54];
    float Angles[3];                 // +0x84
    std::uint8_t Pad90[0xa8 - 0x90];
    LocomotorDataPackDd* Locomotor;  // +0xa8
    std::uint8_t Padb0[0x298 - 0xb0];
    ObjectTypeDd* Type;              // +0x298
};
static_assert(offsetof(GameObjectDd, Id) == 0x50);
static_assert(offsetof(GameObjectDd, Angles) == 0x84);
static_assert(offsetof(GameObjectDd, Locomotor) == 0xa8);
static_assert(offsetof(GameObjectDd, Type) == 0x298);

// LocomotorCommonClass: the object at +0x28 is the game object.
struct LocomotorCommonDd {
    std::uint8_t Pad0[0x28];
    GameObjectDd* Object;
};
static_assert(offsetof(LocomotorCommonDd, Object) == 0x28);

namespace {

// Calls the virtual slot of the object's vtable (slot = byte offset / 8).
template <class Fn>
Fn Vtable_Slot(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}

// Same operation order as the original: ((pi * 2) / 360) * degrees.
float Degrees_To_Radians(float degrees) {
    float scale = kPi * kTwo;
    scale = scale / k360;
    return scale * degrees;
}

// Recovered 0x14042caf0 / 0x1402bab90 cos and sin: below the exponent threshold
// 0x1d000000 the original uses sin = angle and cos = 1.0f instead of calling
// 0x140776650 (sin) and 0x140776150 (cos).
void Cos_Sin_Of_Radians(float angle, float* cosine, float* sine) {
    std::uint32_t bits;
    std::memcpy(&bits, &angle, sizeof bits);
    const bool large = (bits & 0x7f800000u) > 0x1d000000u;
    *sine = angle;
    *cosine = 1.0f;
    if (large) {
        *sine = foundation::Sine(angle);
        *cosine = foundation::Cosine(angle);
    }
}

// Rotates the 2D vector v by angle (radians), the same computation as the
// recovered 0x1402bab90 (leaf_g). Both new components use the old values.
void Rotate_Vec2_Like_1402bab90(float* v, float angle) {
    float cosine;
    float sine;
    Cos_Sin_Of_Radians(angle, &cosine, &sine);
    const float old_x = v[0];
    const float old_y = v[1];
    v[1] = cosine * old_y + sine * old_x;
    v[0] = cosine * old_x - sine * old_y;
}

// Last element of the queued vector, or null when the vector is empty
// (the original's 0x1405569b0 with the 0x70 element stride).
LocomotorElementDd* Last_Element(LocomotorDataPackDd* dp) {
    if (dp->Elements_First == dp->Elements_End) return nullptr;
    return dp->Elements_End - 1;
}

// Recovered 0x140559230 (Set_Flag_260_And_Copy_Global_264, in leaf_as's anonymous
// namespace): stores the flag at +0x260 and, for a nonzero flag, copies the
// global dword at 0x140b0a320 to +0x264.
void Set_Suspend_Flag_And_Stamp(LocomotorDataPackDd* dp, std::uint8_t flag) {
    dp->Suspended_260 = flag;
    if (flag != 0) dp->Value_264 = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
}

// Recovered LocomotorDataPackClass methods are reached through the same object.
LocomotorDataPackClass* As_Pack(LocomotorDataPackDd* dp) {
    return reinterpret_cast<LocomotorDataPackClass*>(dp);
}

// The kinds whose bit is set in 0x2002400000 (kinds 0x16, 0x19 and 0x25).
constexpr std::uint64_t kKindBitSet = 0x2002400000ULL;

LocomotorCommonDd* As_Common(void* self) {
    return static_cast<LocomotorCommonDd*>(self);
}

}  // namespace

// 0x14042c1c0 (slot 84). Offsets a position by the heading direction: the
// direction (1, 0, 0) is rotated by heading->Degrees into scratch, then
// out = position - scale * scratch, with scale read from the writable global
// 0x140b27b7c. self is unused.
void LocomotorCommonClass_Offset_Position_By_Heading(void* self, const float* position,
                                                     const HeadingDd* heading, float* out,
                                                     float* scratch) {
    (void)self;
    scratch[0] = 1.0f;
    scratch[1] = 0.0f;
    scratch[2] = 0.0f;
    const float scale = *engine::camera::Motion_Field<float,0x16c>();
    const float angle = Degrees_To_Radians(heading->Degrees);
    Rotate_Vec2_Like_1402bab90(scratch, angle);
    const float x = position[0] - scale * scratch[0];
    const float y = position[1] - scale * scratch[1];
    const float z = position[2] - scale * scratch[2];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

// 0x14042c5c0 (slot 75). The type's scalar from 0x140372560, or 0.0f when the
// owner has no type. The original passes rdx/r8/r9 through untouched, and
// 0x140372560 reads only its first argument.
float LocomotorCommonClass_Type_Scalar_Or_Zero(void* self) {
    ObjectTypeDd* type = As_Common(self)->Object->Type;
    if (type == nullptr) return 0.0f;
    return leaf::Scaled_Field_38C_By_Mode(type);
}

// 0x14042c5e0 (slot 74). Collision type speed of the owner's type, or 0.0f
// when there is no type. The owner is passed as the second argument.
float LocomotorCommonClass_Type_Speed_Or_Zero(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    ObjectTypeDd* type = owner->Type;
    if (type == nullptr) return 0.0f;
    return collision::Collision_Type_Speed(type, owner);
}

// 0x14042c600 (slot 61). Copies the owner's three angle floats to out and
// returns out.
float* LocomotorCommonClass_Copy_Owner_Angles(void* self, float* out) {
    const GameObjectDd* owner = As_Common(self)->Object;
    out[0] = owner->Angles[0];
    out[1] = owner->Angles[1];
    out[2] = owner->Angles[2];
    return out;
}

// 0x14042c640 (slot 86). True when the owner has a datapack whose kind is 4,
// 5, 0x28, 0x2b or 0x2c.
bool LocomotorCommonClass_Kind_In_Set_4_5_28_2b_2c(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    if (owner == nullptr) return false;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr) return false;
    switch (dp->Kind_48) {
    case 4:
    case 5:
    case 0x28:
    case 0x2b:
    case 0x2c:
        return true;
    default:
        return false;
    }
}

// 0x14042c890 (slot 42). True for kinds 0, 0x16, 0x1c, 0x1e, 0x1f, 0x25, 0x26
// and 0x27; for kind 0x19 when the owner's type float at +0x23b0 is above zero
// (a NaN is false). The owner is not null-checked, as in the original.
bool LocomotorCommonClass_Kind_Or_Type_Value_Positive(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr) return false;
    switch (dp->Kind_48) {
    case 0x00:
    case 0x16:
    case 0x1c:
    case 0x1e:
    case 0x1f:
    case 0x25:
    case 0x26:
    case 0x27:
        return true;
    case 0x19:
        return owner->Type->Float_23b0 > 0.0f;
    default:
        return false;
    }
}

// 0x14042cad0 (slot 49). The datapack's queued marker (+0x248), or 0 when the
// owner or its datapack is missing.
std::int32_t LocomotorCommonClass_Get_Queued_Marker(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    if (owner != nullptr) {
        LocomotorDataPackDd* dp = owner->Locomotor;
        if (dp != nullptr) return dp->Marker_248;
    }
    return 0;
}

// 0x14042caf0 (slot 81). Writes (cos, sin, 0) of heading->Degrees to out and
// returns out. Below the exponent threshold 0x1d000000 the original uses
// sin = angle and cos = 1.0f instead of calling 0x140776650 / 0x140776150.
float* LocomotorCommonClass_Heading_To_Cos_Sin(void* self, float* out, const HeadingDd* heading) {
    (void)self;
    const float angle = Degrees_To_Radians(heading->Degrees);
    float cosine;
    float sine;
    Cos_Sin_Of_Radians(angle, &cosine, &sine);
    out[1] = sine;
    out[0] = cosine;
    out[2] = 0.0f;
    return out;
}

// 0x14042cba0 (slot 46). True when no marker is queued (+0x248 is 0), or when
// marker equals the queued marker. False without an owner or datapack.
bool LocomotorCommonClass_Queued_Marker_Matches(void* self, std::int32_t marker) {
    GameObjectDd* owner = As_Common(self)->Object;
    if (owner == nullptr) return false;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr) return false;
    if (dp->Marker_248 == 0) return true;
    return marker == dp->Marker_248;
}

// 0x14042cbd0 (slot 56). Tail-calls LocomotorDataPackClass::Has_Queued_Marker
// (0x1405569f0) with the marker; false without a datapack. The owner is not
// null-checked, as in the original.
bool LocomotorCommonClass_Has_Queued_Marker(void* self, std::int32_t marker) {
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return false;
    return As_Pack(dp)->Has_Queued_Marker(marker);
}

// 0x14042cbf0 (slot 58). The Flag_5c byte of the last queued element, or 0
// when there is no datapack or no element.
std::uint32_t LocomotorCommonClass_Last_Element_Flag_5c(void* self) {
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return 0;
    LocomotorElementDd* last = Last_Element(dp);
    if (last == nullptr) return 0;
    return last->Flag_5c;
}

// 0x14042cc20 (slot 57). True when the last queued element has Tag_48 == 1.
bool LocomotorCommonClass_Last_Element_Tag_Is_1(void* self) {
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return false;
    LocomotorElementDd* last = Last_Element(dp);
    if (last == nullptr) return false;
    return last->Tag_48 == 1;
}

// 0x14042cc60 (slot 53). False when there is no datapack or the object is
// suspended (virtual slot 66). Otherwise true, unless the datapack's float at
// +0xec is not above zero and the queue is empty.
bool LocomotorCommonClass_Can_Act_With_Queue(void* self) {
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return false;
    if (Vtable_Slot<bool (*)(void*)>(self, 0x210 / 8)(self)) return false;
    if (!(dp->Float_ec > 0.0f) && Last_Element(dp) == nullptr) return false;
    return true;
}

// 0x14042ccb0 (slot 52). The last queued element must exist. True when its
// Flag_6d byte is 0, or when the datapack kind is 0x25 or below and in
// kKindBitSet.
bool LocomotorCommonClass_Last_Unflagged_Or_Kind_Bit(void* self) {
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return false;
    LocomotorElementDd* last = Last_Element(dp);
    if (last == nullptr) return false;
    if (last->Flag_6d == 0) return true;
    const auto kind = static_cast<std::uint32_t>(dp->Kind_48);
    return kind < 0x26 && ((kKindBitSet >> kind) & 1) != 0;
}

// 0x14042cd10 (slot 66, IsSuspended). The datapack's Suspended_260 byte, or 0
// without a datapack. The owner is not null-checked, as in the original.
std::uint32_t LocomotorCommonClass_Is_Suspended(void* self) {
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return 0;
    return dp->Suspended_260;
}

// 0x14042cd30 (slot 54). False while suspended (slot 66). Otherwise true when
// the datapack kind is 0xf, 0x10, 0x11 or 0x20.
bool LocomotorCommonClass_Not_Suspended_Kind_Group(void* self) {
    if (Vtable_Slot<bool (*)(void*)>(self, 0x210 / 8)(self)) return false;
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return false;
    const std::int32_t kind = dp->Kind_48;
    return kind == 0xf || kind == 0x10 || kind == 0x11 || kind == 0x20;
}

// 0x14042cd80 (slot 55). False while suspended (slot 66). Otherwise true when
// the last queued element has Tag_48 == 5.
bool LocomotorCommonClass_Not_Suspended_Last_Tag_Is_5(void* self) {
    if (Vtable_Slot<bool (*)(void*)>(self, 0x210 / 8)(self)) return false;
    LocomotorDataPackDd* dp = As_Common(self)->Object->Locomotor;
    if (dp == nullptr) return false;
    LocomotorElementDd* last = Last_Element(dp);
    if (last == nullptr) return false;
    return last->Tag_48 == 5;
}

// 0x14042cdd0 (slot 47). Sets the queued marker. When it changes, the new
// value must be accepted by virtual slot 45 (0x14042c7d0); then the queued
// elements that carry a marker are removed (0x140559410). Returns true when
// the marker is already set or was accepted.
bool LocomotorCommonClass_Set_Queued_Marker(void* self, std::int32_t marker) {
    GameObjectDd* owner = As_Common(self)->Object;
    if (owner == nullptr) return false;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr) return false;
    if (dp->Marker_248 != marker) {
        if (!Vtable_Slot<bool (*)(void*, std::int32_t)>(self, 0x168 / 8)(self, marker)) return false;
        dp->Marker_248 = marker;
        As_Pack(dp)->Remove_Marked_Queued_Elements();
    }
    return true;
}

// 0x14042ce30 (slot 43). When virtual slot 46 accepts the marker, pops the
// last queued element (LocomotorDataPackClass::Pop_Last_Queued_Element,
// 0x140557b10) with the owner as its object argument.
void LocomotorCommonClass_Pop_Queued_If_Marker_Matches(void* self, std::int32_t marker) {
    if (!Vtable_Slot<bool (*)(void*, std::int32_t)>(self, 0x170 / 8)(self, marker)) return;
    GameObjectDd* owner = As_Common(self)->Object;
    As_Pack(owner->Locomotor)->Pop_Last_Queued_Element(owner);
}

// 0x14042ce70 (slot 65). Resumes a suspended locomotor: when the datapack is
// suspended, 0x140557c20 runs, the suspend flag is cleared
// (0x140559230 with 0), and a GO:%d trace is printed.
void LocomotorCommonClass_Resume_Locomotion(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr || dp->Suspended_260 == 0) return;
    leaf::Flush_Pending_Command_To_Target(dp, owner);
    Set_Suspend_Flag_And_Stamp(dp, 0);
    leaf::Log_Masked_Stack_UT(std::int32_t{0x40}, "GO:%d resuming loco\n",
                       owner->Id);
}

// 0x14042cfc0 (slot 39). When virtual slot 46 accepts the value, clears the
// queued elements (LocomotorDataPackClass::Clear_Queued_Elements, 0x140554480)
// with the owner and the value as the force flag.
void LocomotorCommonClass_Clear_Queued_If_Marker_Matches(void* self, std::int32_t force) {
    if (!Vtable_Slot<bool (*)(void*, std::int32_t)>(self, 0x170 / 8)(self, force)) return;
    GameObjectDd* owner = As_Common(self)->Object;
    As_Pack(owner->Locomotor)->Clear_Queued_Elements(owner, force);
}

// 0x14042d000 (slot 64). Suspends an active locomotor: when the datapack is
// not suspended, 0x1405591b0 runs, the suspend flag is set
// (0x140559230 with 1), and a GO:%d trace is printed.
void LocomotorCommonClass_Suspend_Locomotion(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr || dp->Suspended_260 != 0) return;
    leaf::Load_Pending_From_Source(dp, owner);
    Set_Suspend_Flag_And_Stamp(dp, 1);
    leaf::Log_Masked_Stack_UT(std::int32_t{0x40}, "GO:%d suspending loco\n",
                       owner->Id);
}

// 0x14042d060 (slot 48). Clears the queued marker when it equals marker.
void LocomotorCommonClass_Clear_Marker_If_Equal(void* self, std::int32_t marker) {
    GameObjectDd* owner = As_Common(self)->Object;
    if (owner == nullptr) return;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr) return;
    if (dp->Marker_248 == marker) dp->Marker_248 = 0;
}

// 0x14042d090 (slot 51). True when the last queued element has Tag_48 == 1
// and the helper 0x14039a370 (owner) returns a zero low byte. The owner is not
// null-checked, as in the original.
bool LocomotorCommonClass_Last_Tag_Is_1_Unless_Byte_Helper(void* self) {
    GameObjectDd* owner = As_Common(self)->Object;
    LocomotorDataPackDd* dp = owner->Locomotor;
    if (dp == nullptr) return false;
    LocomotorElementDd* last = Last_Element(dp);
    if (last == nullptr) return false;
    if (leaf::Byte_D1_Of_Ptr_298_Or_Zero(owner) != 0) return false;
    return last->Tag_48 == 1;
}

}  // namespace leaf_dd

REIMPL_REPLACE(0x14042c1c0, leaf_dd::LocomotorCommonClass_Offset_Position_By_Heading);
REIMPL_REPLACE(0x14042c5c0, leaf_dd::LocomotorCommonClass_Type_Scalar_Or_Zero);
REIMPL_REPLACE(0x14042c5e0, leaf_dd::LocomotorCommonClass_Type_Speed_Or_Zero);
REIMPL_REPLACE(0x14042c600, leaf_dd::LocomotorCommonClass_Copy_Owner_Angles);
REIMPL_REPLACE(0x14042c640, leaf_dd::LocomotorCommonClass_Kind_In_Set_4_5_28_2b_2c);
REIMPL_REPLACE(0x14042c890, leaf_dd::LocomotorCommonClass_Kind_Or_Type_Value_Positive);
REIMPL_REPLACE(0x14042cad0, leaf_dd::LocomotorCommonClass_Get_Queued_Marker);
REIMPL_REPLACE(0x14042caf0, leaf_dd::LocomotorCommonClass_Heading_To_Cos_Sin);
REIMPL_REPLACE(0x14042cba0, leaf_dd::LocomotorCommonClass_Queued_Marker_Matches);
REIMPL_REPLACE(0x14042cbd0, leaf_dd::LocomotorCommonClass_Has_Queued_Marker);
REIMPL_REPLACE(0x14042cbf0, leaf_dd::LocomotorCommonClass_Last_Element_Flag_5c);
REIMPL_REPLACE(0x14042cc20, leaf_dd::LocomotorCommonClass_Last_Element_Tag_Is_1);
REIMPL_REPLACE(0x14042cc60, leaf_dd::LocomotorCommonClass_Can_Act_With_Queue);
REIMPL_REPLACE(0x14042ccb0, leaf_dd::LocomotorCommonClass_Last_Unflagged_Or_Kind_Bit);
REIMPL_REPLACE(0x14042cd10, leaf_dd::LocomotorCommonClass_Is_Suspended);
REIMPL_REPLACE(0x14042cd30, leaf_dd::LocomotorCommonClass_Not_Suspended_Kind_Group);
REIMPL_REPLACE(0x14042cd80, leaf_dd::LocomotorCommonClass_Not_Suspended_Last_Tag_Is_5);
REIMPL_REPLACE(0x14042cdd0, leaf_dd::LocomotorCommonClass_Set_Queued_Marker);
REIMPL_REPLACE(0x14042ce30, leaf_dd::LocomotorCommonClass_Pop_Queued_If_Marker_Matches);
REIMPL_REPLACE(0x14042ce70, leaf_dd::LocomotorCommonClass_Resume_Locomotion);
REIMPL_REPLACE(0x14042cfc0, leaf_dd::LocomotorCommonClass_Clear_Queued_If_Marker_Matches);
REIMPL_REPLACE(0x14042d000, leaf_dd::LocomotorCommonClass_Suspend_Locomotion);
REIMPL_REPLACE(0x14042d060, leaf_dd::LocomotorCommonClass_Clear_Marker_If_Equal);
REIMPL_REPLACE(0x14042d090, leaf_dd::LocomotorCommonClass_Last_Tag_Is_1_Unless_Byte_Helper);

bool behaviors::Common_Locomotor_Has_Active_Orders(void* locomotor){return leaf_dd::LocomotorCommonClass_Kind_Or_Type_Value_Positive(locomotor);}
