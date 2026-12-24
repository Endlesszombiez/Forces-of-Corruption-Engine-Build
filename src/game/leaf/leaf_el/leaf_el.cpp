#include "game/foundation/last_formation_order.hpp"
// Leaf group el: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original method
// names are unknown, so each function is named <Class>_<What it does>.
// rdx is passed through as a parameter only when the original reaches a call
// with rdx still holding its entry value (the first call of the function).
// After any call, rdx is the callee's leftover value, so later calls do not get it.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"

namespace leaf_dd {
// leaf_dd.cpp:309 (0x14042cbd0). Not in a header; declared here for a direct call.
bool LocomotorCommonClass_Has_Queued_Marker(void* self, std::int32_t marker);
}  // namespace leaf_dd

namespace leaf_el {

// Vtable slot N of an object is the pointer at byte 8 * N of its vtable.
template <class Fn>
Fn Virtual_Slot(void* self, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(self))[slot]);
}

// ---- Locomotor behavior objects (Fighter, Flying, Walk) ---------------------

// The behavior object itself. Its owner at +0x28 holds the substate at +0xa8.
struct LocomotorFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Block_18[0x10];  // passed by address to a helper (Flying slot 79)
    void* Ptr_28;                 // owner object
};
static_assert(offsetof(LocomotorFields, Block_18) == 0x18);
static_assert(offsetof(LocomotorFields, Ptr_28) == 0x28);

// The owner object at this+0x28 (type not identified).
struct OwnerFields {
    std::uint8_t Pad_00[0x38];
    std::uint8_t Block_38[0x1c];  // address taken and passed on (Flying slot 41)
    std::int32_t Int_54;
    std::uint8_t Pad_58[0x78 - 0x58];
    float Float_78;  // Vec3 at +0x78, +0x7c, +0x80
    float Float_7c;
    float Float_80;
    float Float_84;  // Vec3 at +0x84, +0x88, +0x8c
    float Float_88;
    float Float_8c;
    std::uint8_t Pad_90[0xa8 - 0x90];
    void* Ptr_a8;    // substate object
    std::uint8_t Pad_b0[0x2b0 - 0xb0];
    void* Ptr_2b0;   // optional object whose Vec3 at +0x78 is used instead of the owner's
};
static_assert(offsetof(OwnerFields, Block_38) == 0x38);
static_assert(offsetof(OwnerFields, Int_54) == 0x54);
static_assert(offsetof(OwnerFields, Float_78) == 0x78);
static_assert(offsetof(OwnerFields, Float_84) == 0x84);
static_assert(offsetof(OwnerFields, Ptr_a8) == 0xa8);
static_assert(offsetof(OwnerFields, Ptr_2b0) == 0x2b0);

// Source of a Vec3 copy: either the owner or the object at owner+0x2b0.
struct Vec3SourceFields {
    std::uint8_t Pad_00[0x78];
    float Float_78;
    float Float_7c;
    float Float_80;
};
static_assert(offsetof(Vec3SourceFields, Float_78) == 0x78);

// The substate at owner+0xa8 (type not identified).
struct SubstateFields {
    std::uint8_t Pad_00[0x8];
    float Float_08;  // Vec3 at +0x08, +0x0c, +0x10
    float Float_0c;
    float Float_10;
    std::uint8_t Pad_14[0x38 - 0x14];
    float Float_38;  // Vec3 at +0x38, +0x3c, +0x40
    float Float_3c;
    float Float_40;
    std::uint8_t Pad_44[0x48 - 0x44];
    std::int32_t Int_48;
    std::uint8_t Pad_4c[0x5c - 0x4c];
    std::int32_t Int_5c;
    std::uint8_t Pad_60[0x1f0 - 0x60];
    void* Ptr_1f0;
    std::uint8_t Pad_1f8[0x268 - 0x1f8];
    float Float_268;  // Vec3 at +0x268, +0x26c, +0x270
    float Float_26c;
    float Float_270;
    std::uint8_t Pad_274[0x278 - 0x274];
    void* Ptr_278;
    float Float_280;
    float Float_284;
    std::uint8_t Pad_288[0x2b3 - 0x288];
    std::uint8_t Byte_2b3;
};
static_assert(offsetof(SubstateFields, Float_08) == 0x08);
static_assert(offsetof(SubstateFields, Float_38) == 0x38);
static_assert(offsetof(SubstateFields, Int_48) == 0x48);
static_assert(offsetof(SubstateFields, Int_5c) == 0x5c);
static_assert(offsetof(SubstateFields, Ptr_1f0) == 0x1f0);
static_assert(offsetof(SubstateFields, Float_268) == 0x268);
static_assert(offsetof(SubstateFields, Ptr_278) == 0x278);
static_assert(offsetof(SubstateFields, Float_280) == 0x280);
static_assert(offsetof(SubstateFields, Float_284) == 0x284);
static_assert(offsetof(SubstateFields, Byte_2b3) == 0x2b3);

// Object passed to a Walk slot: only its flag byte at +0x3a0 is read.
struct WalkParamFields {
    std::uint8_t Pad_00[0x3a0];
    std::uint8_t Byte_3a0;  // bit 0x80 suppresses the slot 95 call
};
static_assert(offsetof(WalkParamFields, Byte_3a0) == 0x3a0);

// Object passed to a Flying slot 79 call: only its block at +0x38 is used.
struct ParamObjectFields {
    std::uint8_t Pad_00[0x38];
    std::uint8_t Block_38[0x8];
};
static_assert(offsetof(ParamObjectFields, Block_38) == 0x38);

inline OwnerFields* Owner_Of(void* self) {
    return static_cast<OwnerFields*>(static_cast<LocomotorFields*>(self)->Ptr_28);
}

// ---- FighterLocomotorBehaviorClass ------------------------------------------

// 0x1405caf40: FighterLocomotorBehaviorClass slot 85. Original name unknown.
// flag is dl (low byte) and value is r8d. If the substate is set, calls this
// object's slot 39 with edx 0, slot 64, and helper 0x140559250(substate, 0x28),
// then stores value + 0x5a at substate+0x5c. The owner's dword at +0x54 becomes
// 0x3fffff only when flag is 0. Nothing happens when the substate is null.
void FighterLocomotorBehaviorClass_Set_Substate_Int_5c_And_Owner_Limit(void* self,
                                                                      std::uint8_t flag,
                                                                      std::int32_t value) {
    auto* owner = Owner_Of(self);
    auto* substate = static_cast<SubstateFields*>(owner->Ptr_a8);
    if (substate == nullptr) {
        return;
    }
    Virtual_Slot<void (*)(void*, std::int32_t)>(self, 39)(self, 0);
    Virtual_Slot<void (*)(void*)>(self, 64)(self);
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x28));
    substate->Int_5c = static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 0x5a);
    if (flag == 0) {
        owner->Int_54 = 0x3fffff;
    }
}
REIMPL_REPLACE(0x1405caf40, leaf_el::FighterLocomotorBehaviorClass_Set_Substate_Int_5c_And_Owner_Limit);

// 0x1405cb420: FighterLocomotorBehaviorClass slot 40. Original name unknown.
// Calls helper 0x14042c920(this) first, then this's slot 46 with the int edx. If
// that returns true, calls 0x140559250(substate, 0x1f) and copies the owner's Vec3
// at +0x84 into the substate's Vec3 at +0x38.
void FighterLocomotorBehaviorClass_Copy_Owner_Vec3_84_To_Substate_If_Slot46(void* self,
                                                                           std::uintptr_t rdx) {
    leaf::Clear_Locomotor_And_Animate_YN(self, static_cast<std::int32_t>(rdx));
    auto edx = static_cast<std::int32_t>(rdx);
    if (!Virtual_Slot<bool (*)(void*, std::int32_t)>(self, 46)(self, edx)) {
        return;
    }
    auto* owner = Owner_Of(self);
    auto* substate = static_cast<SubstateFields*>(owner->Ptr_a8);
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x1f));
    owner = Owner_Of(self);
    substate->Float_38 = owner->Float_84;
    substate->Float_3c = owner->Float_88;
    substate->Float_40 = owner->Float_8c;
}
REIMPL_REPLACE(0x1405cb420, leaf_el::FighterLocomotorBehaviorClass_Copy_Owner_Vec3_84_To_Substate_If_Slot46);

// 0x1405cb4f0: FighterLocomotorBehaviorClass slot 39. Original name unknown.
// Calls helper 0x14042c920(this), then this's slot 46 with the int edx. If that
// returns true, calls 0x140559250(substate, 0x1c) and 0x140554480(substate, owner,
// edx), then copies a Vec3 into the substate at +0x08. The source is the object at
// owner+0x2b0 when it is set, otherwise the owner (the original uses cmove).
void FighterLocomotorBehaviorClass_Copy_Owner_Vec3_78_To_Substate_If_Slot46(void* self,
                                                                           std::uintptr_t rdx) {
    leaf::Clear_Locomotor_And_Animate_YN(self, static_cast<std::int32_t>(rdx));
    auto edx = static_cast<std::int32_t>(rdx);
    if (!Virtual_Slot<bool (*)(void*, std::int32_t)>(self, 46)(self, edx)) {
        return;
    }
    auto* owner = Owner_Of(self);
    auto* substate = static_cast<SubstateFields*>(owner->Ptr_a8);
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x1c));
    reinterpret_cast<LocomotorDataPackClass*>(substate)->Clear_Queued_Elements(owner, edx);
    owner = Owner_Of(self);
    auto* source = static_cast<Vec3SourceFields*>(
        owner->Ptr_2b0 != nullptr ? owner->Ptr_2b0 : static_cast<void*>(owner));
    substate->Float_08 = source->Float_78;
    substate->Float_0c = source->Float_7c;
    substate->Float_10 = source->Float_80;
}
REIMPL_REPLACE(0x1405cb4f0, leaf_el::FighterLocomotorBehaviorClass_Copy_Owner_Vec3_78_To_Substate_If_Slot46);

// ---- FlyingLocomotorBehaviorClass -------------------------------------------

// 0x14063bf20: FlyingLocomotorBehaviorClass slot 79. Original name unknown.
// Does nothing when the substate, the object pointer or either float is not
// positive (0 >= x fails for NaN, so NaN passes, as in the original comiss/jae).
// Otherwise stores the object at substate+0x278, calls 0x140559250(substate, 0x26),
// stores the two floats at +0x280 and +0x284, then calls 0x140220e90 with the
// object's block at +0x38, this's block at +0x18 and 0x28.
void FlyingLocomotorBehaviorClass_Set_Substate_Target_And_Limits(void* self, void* target,
                                                                 float limit_a, float limit_b) {
    auto* substate = static_cast<SubstateFields*>(Owner_Of(self)->Ptr_a8);
    if (substate == nullptr || target == nullptr) {
        return;
    }
    if (0.0f >= limit_a || 0.0f >= limit_b) {
        return;
    }
    substate->Ptr_278 = target;
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x26));
    substate->Float_280 = limit_a;
    substate->Float_284 = limit_b;
    void* helper_arg = statics::Signal_Generator();
    auto* block = static_cast<ParamObjectFields*>(target);
    auto* self_fields = static_cast<LocomotorFields*>(self);
    leaf::Attach_Signal_If_Present_QP(helper_arg, static_cast<void*>(block->Block_38),
                       static_cast<void*>(self_fields->Block_18), std::uint32_t(0x28));
}
REIMPL_REPLACE(0x14063bf20, leaf_el::FlyingLocomotorBehaviorClass_Set_Substate_Target_And_Limits);

// 0x14063c290: FlyingLocomotorBehaviorClass slot 56. Original name unknown.
// Returns false when the substate is null or helper 0x14042cbd0(this) is false.
// Then checks the object at substate+0x1f0: true if helper 0x14041b260 accepts it,
// otherwise true when 0x140583670(0x14041af10(object), 8) is true.
bool FlyingLocomotorBehaviorClass_Substate_Child_Check(void* self, std::uintptr_t rdx) {
    auto* substate = static_cast<SubstateFields*>(Owner_Of(self)->Ptr_a8);
    if (substate == nullptr) {
        return false;
    }
    if (!leaf_dd::LocomotorCommonClass_Has_Queued_Marker(self, static_cast<std::int32_t>(rdx))) {
        return false;
    }
    void* child = substate->Ptr_1f0;
    if (child == nullptr) {
        return false;
    }
    if (leaf::Vec104_Count_Is_One(child)) {
        return true;
    }
    void* converted = foundation::Last_Movement_Command(static_cast<std::uint8_t*>(child));
    return static_cast<bool>(leaf::Has_Mask_Bits_SD(converted, std::int32_t(8)));
}
REIMPL_REPLACE(0x14063c290, leaf_el::FlyingLocomotorBehaviorClass_Substate_Child_Check);

// 0x14063cfd0: FlyingLocomotorBehaviorClass slot 41. Original name unknown.
// Does nothing when the substate is null. When the substate's int at +0x48 is
// 0x16, calls 0x140220ed0(0x140058570(rdx), owner+0x38 or null, 0x2e, 0) first.
// Then calls helper 0x14042ced0(this, edx).
void FlyingLocomotorBehaviorClass_Slot41_Substate_Check_Then_Call(void* self, std::uintptr_t rdx) {
    auto edx = static_cast<std::int32_t>(rdx);
    auto* owner = Owner_Of(self);
    auto* substate = static_cast<SubstateFields*>(owner->Ptr_a8);
    if (substate == nullptr) {
        return;
    }
    if (substate->Int_48 == 0x16) {
        void* helper_arg = statics::Signal_Generator();
        void* block = owner != nullptr ? static_cast<void*>(owner->Block_38) : nullptr;
        leaf::Dispatch_Optional_Signal_UB(helper_arg, block, std::uint32_t(0x2e), std::uint32_t(0));
    }
    leaf::Stop_Locomotor_With_Audio_XJ(self, edx);
}
REIMPL_REPLACE(0x14063cfd0, leaf_el::FlyingLocomotorBehaviorClass_Slot41_Substate_Check_Then_Call);

// 0x14063d040: FlyingLocomotorBehaviorClass slot 39. Original name unknown.
// Calls helper 0x14042cfc0(this, rdx), then this's slot 46 with the int edx. If
// that returns true, and helper 0x1405569b0(substate) returns 0 and the substate's
// int at +0x48 is not 0x16, calls 0x140559250(substate, 0x27).
void FlyingLocomotorBehaviorClass_Slot39_Set_Kind_27_If_Unclaimed(void* self, std::uintptr_t rdx) {
    leaf_dd::LocomotorCommonClass_Clear_Queued_If_Marker_Matches(self, static_cast<std::int32_t>(rdx));
    auto edx = static_cast<std::int32_t>(rdx);
    if (!Virtual_Slot<bool (*)(void*, std::int32_t)>(self, 46)(self, edx)) {
        return;
    }
    auto* substate = static_cast<SubstateFields*>(Owner_Of(self)->Ptr_a8);
    void* found = collision::Collision_Last_Ticket(substate);
    if (found != nullptr || substate->Int_48 == 0x16) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x27));
}
REIMPL_REPLACE(0x14063d040, leaf_el::FlyingLocomotorBehaviorClass_Slot39_Set_Kind_27_If_Unclaimed);

// ---- WalkLocomotorBehaviorClass ---------------------------------------------

// 0x14061dea0: WalkLocomotorBehaviorClass slot 9. Original name unknown.
// param is an object whose byte at +0x3a0 has bit 0x80 when this slot's slot 95
// call is suppressed. Calls helper 0x1404c2f90(this, param) first. Unless the bit
// is set, calls this's slot 95 with the owner's Vec3 at +0x78. Then calls
// 0x140559250(substate, 0x16) and copies the owner's Vec3 at +0x84 into the
// substate's Vec3 at +0x268, each step reloading the owner and substate.
void WalkLocomotorBehaviorClass_Slot9_Refresh_Substate_Vec3(void* self, void* param) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(param));
    if ((static_cast<WalkParamFields*>(param)->Byte_3a0 & 0x80) == 0) {
        Virtual_Slot<void (*)(void*, void*)>(self, 95)(self, &Owner_Of(self)->Float_78);
    }
    auto* substate = static_cast<SubstateFields*>(Owner_Of(self)->Ptr_a8);
    if (substate == nullptr) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x16));
    auto* owner = Owner_Of(self);
    if (owner == nullptr) {
        return;
    }
    substate = static_cast<SubstateFields*>(owner->Ptr_a8);
    if (substate == nullptr) {
        return;
    }
    substate->Float_268 = owner->Float_84;
    substate->Float_26c = owner->Float_88;
    substate->Float_270 = owner->Float_8c;
}
REIMPL_REPLACE(0x14061dea0, leaf_el::WalkLocomotorBehaviorClass_Slot9_Refresh_Substate_Vec3);

// 0x14061e3d0: WalkLocomotorBehaviorClass slot 43. Original name unknown.
// Calls helper 0x14042ce30(this, rdx), then this's slot 46 with the int edx. If
// that returns true and the substate's int at +0x48 is not 0x18, 0x19 or 0x1a,
// and its byte at +0x2b3 is 0, calls 0x140559250(substate, 0x16). The substate is
// not null-checked, as in the original.
void WalkLocomotorBehaviorClass_Slot43_Set_Kind_16_If_Ready(void* self,
                                                                     std::uintptr_t rdx) {
    leaf_dd::LocomotorCommonClass_Pop_Queued_If_Marker_Matches(self, static_cast<std::int32_t>(rdx));
    auto edx = static_cast<std::int32_t>(rdx);
    if (!Virtual_Slot<bool (*)(void*, std::int32_t)>(self, 46)(self, edx)) {
        return;
    }
    auto* substate = static_cast<SubstateFields*>(Owner_Of(self)->Ptr_a8);
    std::int32_t kind = substate->Int_48;
    if (kind == 0x18 || kind == 0x19 || kind == 0x1a) {
        return;
    }
    if (substate->Byte_2b3 != 0) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x16));
}
REIMPL_REPLACE(0x14061e3d0, leaf_el::WalkLocomotorBehaviorClass_Slot43_Set_Kind_16_If_Ready);

// 0x14061e690: WalkLocomotorBehaviorClass slot 10. Original name unknown.
// Calls helper 0x1404c3000(this, rdx) first. When flag (r8b) is set and the
// substate exists: calls 0x140559250(substate, 0x16), then this's slot 95 with the
// owner's Vec3 at +0x78, then copies the owner's Vec3 at +0x84 into the substate's
// Vec3 at +0x268. Each step reloads the owner and substate.
void WalkLocomotorBehaviorClass_Slot10_Refresh_Substate_Vec3(void* self, void* object,
                                                             std::uint8_t flag) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Reattach_To_Object(static_cast<GameObjectClass*>(object));
    if (flag == 0) {
        return;
    }
    auto* substate = static_cast<SubstateFields*>(Owner_Of(self)->Ptr_a8);
    if (substate == nullptr) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(substate, std::uint32_t(0x16));
    Virtual_Slot<void (*)(void*, void*)>(self, 95)(self, &Owner_Of(self)->Float_78);
    auto* owner = Owner_Of(self);
    if (owner == nullptr) {
        return;
    }
    substate = static_cast<SubstateFields*>(owner->Ptr_a8);
    if (substate == nullptr) {
        return;
    }
    substate->Float_268 = owner->Float_84;
    substate->Float_26c = owner->Float_88;
    substate->Float_270 = owner->Float_8c;
}
REIMPL_REPLACE(0x14061e690, leaf_el::WalkLocomotorBehaviorClass_Slot10_Refresh_Substate_Vec3);

// ---- CompanyCombatantClass --------------------------------------------------

struct CompanyCombatantFields {
    std::uint8_t Pad_00[0x40];
    void* Ptr_40;  // sub-object whose byte at +0x3a5 receives the flag
    std::uint8_t Pad_48[0x60 - 0x48];
    std::uint8_t Byte_60;  // set to the flag by this slot
};
static_assert(offsetof(CompanyCombatantFields, Ptr_40) == 0x40);
static_assert(offsetof(CompanyCombatantFields, Byte_60) == 0x60);

struct CompanySubobjectFields {
    std::uint8_t Pad_00[0x3a5];
    std::uint8_t Byte_3a5;
};
static_assert(offsetof(CompanySubobjectFields, Byte_3a5) == 0x3a5);

// 0x1406cbfd0: CompanyCombatantClass slot 28. Original name unknown.
// flag is rdx (low byte). When flag is 1, byte +0x60 is 0 and this's slot 26
// (given rdx) returns false, stores flag at +0x60 and calls this's slot 37. Then,
// if the sub-object at +0x40 is set, stores flag at its byte +0x3a5. Slot 37 gets
// no rdx because slot 26 has clobbered it (the original's leftover value).
void CompanyCombatantClass_Set_Flag_60_And_Sub_3a5(void* self, std::uintptr_t rdx) {
    auto* fields = static_cast<CompanyCombatantFields*>(self);
    auto* sub = static_cast<CompanySubobjectFields*>(fields->Ptr_40);
    auto flag = static_cast<std::uint8_t>(rdx);
    if (flag == 1 && fields->Byte_60 == 0 &&
        !Virtual_Slot<bool (*)(void*, std::uintptr_t)>(self, 26)(self, rdx)) {
        fields->Byte_60 = flag;
        Virtual_Slot<void (*)(void*)>(self, 37)(self);
    }
    if (sub != nullptr) {
        sub->Byte_3a5 = flag;
    }
}
REIMPL_REPLACE(0x1406cbfd0, leaf_el::CompanyCombatantClass_Set_Flag_60_And_Sub_3a5);

}  // namespace leaf_el
