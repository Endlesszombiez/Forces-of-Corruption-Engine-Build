#include "game/ability/earthquake_runtime.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Virtual group leaf_dp: methods of GarrisonVehicleBehaviorClass,
// MovingVsMovingCollisionClass, SquadronCombatantClass,
// StarshipLocomotorBehaviorClass, TaskForceClass, EarthquakeAttackAbilityClass
// and EnhanceDefenseAbilityClass. Functions that could not be reproduced exactly
// are listed in REPORT.txt.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"

namespace leaf_dp {

// ---- GarrisonVehicleBehaviorClass ------------------------------------------

// Three fields copied from the owner: two dwords and a float.
struct GarrisonTripleDp {
    std::uint32_t A;
    std::uint32_t B;
    float C;
};
static_assert(sizeof(GarrisonTripleDp) == 0xc);

// Owner game object at behavior +0x28.
struct GarrisonOwnerDp {
    std::uint8_t Pad0[0x78];
    std::uint32_t Dword_78;
    std::uint32_t Dword_7c;
    float Float_80;
};
static_assert(offsetof(GarrisonOwnerDp, Dword_78) == 0x78);
static_assert(offsetof(GarrisonOwnerDp, Dword_7c) == 0x7c);
static_assert(offsetof(GarrisonOwnerDp, Float_80) == 0x80);

struct GarrisonVehicleDp {
    std::uint8_t Pad0[0x28];
    GarrisonOwnerDp* Owner_28;
};
static_assert(offsetof(GarrisonVehicleDp, Owner_28) == 0x28);

// GarrisonVehicleBehaviorClass slot 26 (0x140635e80). The second parameter (rdx)
// is overwritten by the first load, so it is not read. Without an owner the
// output is zeroed and eax is 0; with one, eax keeps the last dword copied
// (Dword_7c), so the function returns that zero-extended value.
std::uint64_t GarrisonVehicleBehaviorClass_Copy_Owner_Triple(void* self, void* /*rdx: not read*/,
                                                             GarrisonTripleDp* out) {
    GarrisonOwnerDp* owner = static_cast<GarrisonVehicleDp*>(self)->Owner_28;
    if (owner == nullptr) {
        out->A = 0;
        out->B = 0;
        out->C = 0.0f;
        return 0;
    }
    out->A = owner->Dword_78;
    out->B = owner->Dword_7c;
    out->C = owner->Float_80;
    return owner->Dword_7c;
}
REIMPL_REPLACE(0x140635e80, GarrisonVehicleBehaviorClass_Copy_Owner_Triple);

// ---- MovingVsMovingCollisionClass ------------------------------------------

struct MovingCollisionDp {
    std::uint8_t Pad0[0x78];
    std::int32_t Kind_78;
    std::int32_t Int_7c;
    std::int32_t Int_80;
};
static_assert(offsetof(MovingCollisionDp, Kind_78) == 0x78);
static_assert(offsetof(MovingCollisionDp, Int_7c) == 0x7c);
static_assert(offsetof(MovingCollisionDp, Int_80) == 0x80);

struct CollisionOtherDp {
    std::uint8_t Pad0[0x50];
    std::int32_t Int_50;
};
static_assert(offsetof(CollisionOtherDp, Int_50) == 0x50);

struct Vec3Dp {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vec3Dp) == 0xc);

// MovingVsMovingCollisionClass slot 7 (0x140680c40). Kind 3 or 11 with a
// non-null object runs the separation query with a fifth (stack) argument of 1.0f
// (the constant at 0x1407ffaf8). Otherwise the output is zeroed. Returns out.
Vec3Dp* MovingVsMovingCollisionClass_Separation_Or_Zero(void* self, Vec3Dp* out, void* object,
                                                       std::uint64_t context) {
    const std::uint32_t kind = static_cast<std::uint32_t>(static_cast<MovingCollisionDp*>(self)->Kind_78);
    // test eax, 0xfffffff7 after sub eax, 3: kind - 3 is 0 or 8.
    if (object != nullptr && ((kind - 3u) & ~std::uint32_t{8}) == 0) {
        leaf::Two_Object_Separation_CM(self, &out->X, object, context, 1.0f);
    } else {
        out->X = 0.0f;
        out->Y = 0.0f;
        out->Z = 0.0f;
    }
    return out;
}
REIMPL_REPLACE(0x140680c40, MovingVsMovingCollisionClass_Separation_Or_Zero);

// MovingVsMovingCollisionClass slot 11 (0x140680ed0). True for kind 0, 1 or 4.
bool MovingVsMovingCollisionClass_Kind_Is_0_1_Or_4(void* self) {
    const std::int32_t kind = static_cast<MovingCollisionDp*>(self)->Kind_78;
    return kind == 0 || kind == 1 || kind == 4;
}
REIMPL_REPLACE(0x140680ed0, MovingVsMovingCollisionClass_Kind_Is_0_1_Or_4);

// MovingVsMovingCollisionClass slot 15 (0x140680ef0). Compares the other object's
// +0x50 with this+0x80 (kind 1) or this+0x7c (kind 4); false otherwise.
bool MovingVsMovingCollisionClass_Other_Field_50_Matches_Kind_Field(void* self, void* other) {
    if (other == nullptr) {
        return false;
    }
    auto* me = static_cast<MovingCollisionDp*>(self);
    auto* target = static_cast<CollisionOtherDp*>(other);
    if (me->Kind_78 == 1) {
        return target->Int_50 == me->Int_80;
    }
    if (me->Kind_78 == 4) {
        return target->Int_50 == me->Int_7c;
    }
    return false;
}
REIMPL_REPLACE(0x140680ef0, MovingVsMovingCollisionClass_Other_Field_50_Matches_Kind_Field);

// ---- SquadronCombatantClass -------------------------------------------------

struct SquadronCombatantDp {
    std::uint8_t Pad0[0x48];
    void* Link_48;  // first hop of the pointer chase used by slots 27 and 31
    std::uint8_t Pad50[0x58 - 0x50];
    float Float_58;
};
static_assert(offsetof(SquadronCombatantDp, Link_48) == 0x48);
static_assert(offsetof(SquadronCombatantDp, Float_58) == 0x58);

// Object at Link_48 with a pointer at +0x10 (second hop).
struct SquadronLinkDp {
    std::uint8_t Pad0[0x10];
    void* Inner_10;
};
static_assert(offsetof(SquadronLinkDp, Inner_10) == 0x10);

// Reads the object the chain ends at, as the original does: the first qword of
// the object at +0x10 is treated as a pointer (the decompiled code reads it as
// [rcx] before the field access).
void* SquadronCombatantClass_Chain_Base(void* self) {
    void* link = static_cast<SquadronCombatantDp*>(self)->Link_48;
    void* inner = static_cast<SquadronLinkDp*>(link)->Inner_10;
    return *static_cast<void**>(inner);
}

struct SquadronChainDp {
    std::uint8_t Pad0[0x58];
    std::uint32_t Dword_58;
};
static_assert(offsetof(SquadronChainDp, Dword_58) == 0x58);

struct SquadronChainPtrDp {
    std::uint8_t Pad0[0x298];
    void* Ptr_298;
};
static_assert(offsetof(SquadronChainPtrDp, Ptr_298) == 0x298);

struct SquadronDeepDp {
    std::uint8_t Pad0[0x650];
    std::uint32_t Dword_650;
};
static_assert(offsetof(SquadronDeepDp, Dword_650) == 0x650);

// SquadronCombatantClass slot 27 (0x1406cbbc0).
std::uint32_t SquadronCombatantClass_Chain_Dword_58(void* self) {
    return static_cast<SquadronChainDp*>(SquadronCombatantClass_Chain_Base(self))->Dword_58;
}
REIMPL_REPLACE(0x1406cbbc0, SquadronCombatantClass_Chain_Dword_58);

// SquadronCombatantClass slot 31 (0x1406cbb90).
std::uint32_t SquadronCombatantClass_Chain_Deep_Dword_650(void* self) {
    auto* first = static_cast<SquadronChainPtrDp*>(SquadronCombatantClass_Chain_Base(self));
    return static_cast<SquadronDeepDp*>(first->Ptr_298)->Dword_650;
}
REIMPL_REPLACE(0x1406cbb90, SquadronCombatantClass_Chain_Deep_Dword_650);

// SquadronCombatantClass slot 26 (0x1406cbbd0): this+0x58 > 0.0f (unordered is false).
bool SquadronCombatantClass_Float_58_Greater_Than_Zero(void* self) {
    return static_cast<SquadronCombatantDp*>(self)->Float_58 > 0.0f;
}
REIMPL_REPLACE(0x1406cbbd0, SquadronCombatantClass_Float_58_Greater_Than_Zero);

// ---- StarshipLocomotorBehaviorClass ----------------------------------------

struct StarshipPackDp {
    std::uint8_t Pad0[0x14];
    std::uint32_t Dword_14;
    std::uint32_t Dword_18;
    std::uint32_t Dword_1c;
    std::uint8_t Pad20[0x48 - 0x20];
    std::uint32_t Kind_48;  // written by tiny::Set_Dword_Field<0x48>
    std::uint32_t Int_4c;
};
static_assert(offsetof(StarshipPackDp, Dword_14) == 0x14);
static_assert(offsetof(StarshipPackDp, Dword_18) == 0x18);
static_assert(offsetof(StarshipPackDp, Dword_1c) == 0x1c);
static_assert(offsetof(StarshipPackDp, Kind_48) == 0x48);
static_assert(offsetof(StarshipPackDp, Int_4c) == 0x4c);

struct StarshipOwnerDp {
    std::uint8_t Pad0[0xa8];
    StarshipPackDp* Pack_a8;
};
static_assert(offsetof(StarshipOwnerDp, Pack_a8) == 0xa8);

struct StarshipBehaviorDp {
    std::uint8_t Pad0[0x28];
    StarshipOwnerDp* Owner_28;
};
static_assert(offsetof(StarshipBehaviorDp, Owner_28) == 0x28);

struct Dword3Dp {
    std::uint32_t A;
    std::uint32_t B;
    std::uint32_t C;
};
static_assert(sizeof(Dword3Dp) == 0xc);

// StarshipLocomotorBehaviorClass slot 32 (0x140622480). Sets the pack kind to 1
// when the pack exists and its kind is 8. rax holds the owner throughout, so the
// owner is returned on both paths.
void* StarshipLocomotorBehaviorClass_Owner_Kind_8_To_1(void* self) {
    StarshipOwnerDp* owner = static_cast<StarshipBehaviorDp*>(self)->Owner_28;
    StarshipPackDp* pack = owner->Pack_a8;
    if (pack != nullptr && pack->Kind_48 == 8) {
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{1});
    }
    return owner;
}
REIMPL_REPLACE(0x140622480, StarshipLocomotorBehaviorClass_Owner_Kind_8_To_1);

// StarshipLocomotorBehaviorClass slot 97 (0x140623310). rcx is overwritten
// before any use, so the behavior pointer is not read; the object comes in rdx.
// rax is never written, so the function returns nothing.
void StarshipLocomotorBehaviorClass_Object_Pack_Kind_6(void* /*rcx: not read*/, void* object) {
    StarshipPackDp* pack = static_cast<StarshipOwnerDp*>(object)->Pack_a8;
    if (pack != nullptr) {
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{6});
    }
}
REIMPL_REPLACE(0x140623310, StarshipLocomotorBehaviorClass_Object_Pack_Kind_6);

// StarshipLocomotorBehaviorClass slot 98 (0x140623410). Sets the pack kind to 5
// and clears Int_4c. rax is not written (void).
void StarshipLocomotorBehaviorClass_Pack_Kind_5_Clear_4c(void* self) {
    StarshipOwnerDp* owner = static_cast<StarshipBehaviorDp*>(self)->Owner_28;
    if (owner == nullptr) {
        return;
    }
    StarshipPackDp* pack = owner->Pack_a8;
    if (pack == nullptr) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{5});
    pack->Int_4c = 0;
}
REIMPL_REPLACE(0x140623410, StarshipLocomotorBehaviorClass_Pack_Kind_5_Clear_4c);

// StarshipLocomotorBehaviorClass slot 31 (0x140623fb0). Copies three dwords into
// the pack at +0x14/+0x18/+0x1c. Without a pack, rax still holds the owner and is
// returned; otherwise rax holds the last dword read.
std::uintptr_t StarshipLocomotorBehaviorClass_Copy_Triple_To_Pack(void* self, Dword3Dp* src) {
    StarshipOwnerDp* owner = static_cast<StarshipBehaviorDp*>(self)->Owner_28;
    StarshipPackDp* pack = owner->Pack_a8;
    if (pack == nullptr) {
        return reinterpret_cast<std::uintptr_t>(owner);
    }
    pack->Dword_14 = src->A;
    pack->Dword_18 = src->B;
    pack->Dword_1c = src->C;
    return src->C;
}
REIMPL_REPLACE(0x140623fb0, StarshipLocomotorBehaviorClass_Copy_Triple_To_Pack);

// ---- TaskForceClass ---------------------------------------------------------

struct TaskForceChildDp {
    std::uint8_t Pad0[0x40];
    void* Target_40;
};
static_assert(offsetof(TaskForceChildDp, Target_40) == 0x40);

struct TaskForceGoalSourceDp {
    std::uint8_t Pad0[0x28];
    TaskForceChildDp* Child_28;
};
static_assert(offsetof(TaskForceGoalSourceDp, Child_28) == 0x28);

struct TaskForceGoalDp {
    std::uint8_t Pad0[0x88];
    void* Value_88;
};
static_assert(offsetof(TaskForceGoalDp, Value_88) == 0x88);

struct TaskForceDp {
    std::uint8_t Pad0[0xf0];
    TaskForceGoalDp* Goal_f0;
    std::uint8_t Padf8[0x108 - 0xf8];
    std::uint8_t* Begin_108;  // pointer vector: 4-byte elements
    std::uint8_t* End_110;
};
static_assert(offsetof(TaskForceDp, Goal_f0) == 0xf0);
static_assert(offsetof(TaskForceDp, Begin_108) == 0x108);
static_assert(offsetof(TaskForceDp, End_110) == 0x110);

// TaskForceClass slot 28 (0x1405fa150). When the goal has a value, the source
// returned by 0x1405f6fb0 gets it queued. Always returns 0.
std::uint32_t TaskForceClass_Queue_Goal_Value(void* self) {
    TaskForceGoalDp* goal = static_cast<TaskForceDp*>(self)->Goal_f0;
    if (goal->Value_88 != nullptr) {
        auto* source = static_cast<TaskForceGoalSourceDp*>(static_cast<void*>(leaf::Get_Target_Child_Value_UB(goal)));
        leaf::Queue_Goal_Pointer_CX(source->Child_28->Target_40, goal->Value_88);
    }
    return 0;
}
REIMPL_REPLACE(0x1405fa150, TaskForceClass_Queue_Goal_Value);

// TaskForceClass slot 29 (0x140600a50): as slot 28 but removes the value.
std::uint32_t TaskForceClass_Remove_Goal_Value(void* self) {
    TaskForceGoalDp* goal = static_cast<TaskForceDp*>(self)->Goal_f0;
    if (goal->Value_88 != nullptr) {
        auto* source = static_cast<TaskForceGoalSourceDp*>(static_cast<void*>(leaf::Get_Target_Child_Value_UB(goal)));
        leaf::Remove_All_Pointer_Occurrences(source->Child_28->Target_40, goal->Value_88);
    }
    return 0;
}
REIMPL_REPLACE(0x140600a50, TaskForceClass_Remove_Goal_Value);

// TaskForceClass slot 37 (0x1405fc010). Empties the pointer range at 0x108..0x110
// (end is set to begin when the range is not empty). Always returns 0.
std::uint32_t TaskForceClass_Clear_Pointer_Range(void* self) {
    auto* tf = static_cast<TaskForceDp*>(self);
    if (((tf->End_110 - tf->Begin_108) >> 2) != 0) {
        tf->End_110 = tf->Begin_108;
    }
    return 0;
}
REIMPL_REPLACE(0x1405fc010, TaskForceClass_Clear_Pointer_Range);

// ---- EarthquakeAttackAbilityClass -------------------------------------------

// Layout of the object: two vtable pointers (primary at 0, secondary at 8) and the
// fields the scalar deleting destructor clears. The qword stores of zero at 0x17c
// and 0x184 cover two dwords each, so they are declared as dwords.
struct EarthquakeAbilityDp {
    void* Vptr_0;
    void* Vptr_8;
    std::uint8_t Pad10[0x178 - 0x10];
    std::uint32_t Dword_178;
    std::uint32_t Dword_17c;
    std::uint32_t Dword_180;
    std::uint32_t Dword_184;
    std::uint32_t Dword_188;
    std::uint32_t Dword_18c;
};
static_assert(offsetof(EarthquakeAbilityDp, Vptr_8) == 0x8);
static_assert(offsetof(EarthquakeAbilityDp, Dword_178) == 0x178);
static_assert(offsetof(EarthquakeAbilityDp, Dword_18c) == 0x18c);
static_assert(sizeof(EarthquakeAbilityDp) == 0x190);

// EarthquakeAttackAbilityClass slot 0 (0x1406f71d0): the scalar deleting destructor.
// Sets both vtables, clears the fields, runs the SpecialAbility destructor and,
// when bit 0 of flags is set, frees the 0x190-byte object. Returns self.
void* EarthquakeAttackAbilityClass_Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    auto* ability = static_cast<EarthquakeAbilityDp*>(self);
    engine::abilities::Install_Earthquake_Table(self);
    ability->Dword_178 = 0;
    ability->Dword_17c = 0;
    ability->Dword_180 = 0;
    ability->Dword_184 = 0;
    ability->Dword_188 = 0;
    ability->Dword_18c = 0;
    game::Destroy_Special_Ability(self);
    if ((flags & 1u) != 0) {
        game_stl::Game_Delete(self,0x190);
    }
    return self;
}
REIMPL_REPLACE(0x1406f71d0, EarthquakeAttackAbilityClass_Scalar_Deleting_Destructor);

// EarthquakeAttackAbilityClass slot 3 (0x1406f74e0). Returns the global int at
// 0x140b0a340 divided by 10 (signed); the compiler emits the same magic-number
// sequence. rcx is not read.
std::int32_t EarthquakeAttackAbilityClass_Global_Int_Div_10(void* /*rcx: not read*/) {
    return *engine::simulation::Synchronizer_Field<std::int32_t,0x20>() / 10;
}
REIMPL_REPLACE(0x1406f74e0, EarthquakeAttackAbilityClass_Global_Int_Div_10);

// EarthquakeAttackAbilityClass slot 6 (0x1406f75e0). The manager at 0x140b15418
// reports a state (vtable slot 0xe0, no null check in the original); only state 1
// goes on to test the object's type (Get_Unknown2A0) in the range 0x25..0x27.
bool EarthquakeAttackAbilityClass_Object_State_1_And_Type_25_To_27(void* /*rcx: not read*/, void* object) {
    if (object == nullptr) {
        return false;
    }
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    auto state_of = reinterpret_cast<std::int32_t (*)(void*)>(
        (*static_cast<void***>(manager))[0xe0 / sizeof(void*)]);
    if (state_of(manager) != 1) {
        return false;
    }
    const std::int32_t type = gameobject::Get_Unknown2A0_Int_Or_Minus_One(
        reinterpret_cast<GameObjectClass*>(object));
    return static_cast<std::uint32_t>(type - 0x25) <= 2;
}
REIMPL_REPLACE(0x1406f75e0, EarthquakeAttackAbilityClass_Object_State_1_And_Type_25_To_27);

// ---- EnhanceDefenseAbilityClass ---------------------------------------------

struct EnhanceDefenseDp {
    std::uint8_t Pad0[0x3c];
    std::int32_t Mode_3c;
    std::uint8_t Pad40[0x48 - 0x40];
    std::uint64_t Qword_48;
    std::uint8_t Pad50[0x178 - 0x50];
    std::uint32_t Bits_178;  // float bits; read as a float by slot 32, as bits by slot 14
};
static_assert(offsetof(EnhanceDefenseDp, Mode_3c) == 0x3c);
static_assert(offsetof(EnhanceDefenseDp, Qword_48) == 0x48);
static_assert(offsetof(EnhanceDefenseDp, Bits_178) == 0x178);

// EnhanceDefenseAbilityClass slot 32 (0x1406fad50). Stores this+0x48 through the
// fourth argument and (float)(this+0x178 + 1.0f) through the fifth. Returns the
// fifth argument.
double* EnhanceDefenseAbilityClass_Store_Qword_And_Scaled_Double(void* self, void* /*rdx: not read*/,
                                                                 void* /*r8: not read*/,
                                                                 std::uint64_t* out_qword,
                                                                 double* out_double) {
    auto* ability = static_cast<EnhanceDefenseDp*>(self);
    *out_qword = ability->Qword_48;
    float field;
    std::memcpy(&field, &ability->Bits_178, sizeof field);
    const float sum = field + 1.0f;  // 1.0f at 0x1407ffaf8
    *out_double = static_cast<double>(sum);
    return out_double;
}
REIMPL_REPLACE(0x1406fad50, EnhanceDefenseAbilityClass_Store_Qword_And_Scaled_Double);

struct EnhanceDefenseTargetDp {
    std::uint8_t Pad0[0x90];
    std::uint32_t Dword_90;
    std::uint32_t Dword_94;
};
static_assert(offsetof(EnhanceDefenseTargetDp, Dword_90) == 0x90);
static_assert(offsetof(EnhanceDefenseTargetDp, Dword_94) == 0x94);

struct EnhanceDefenseObjectDp {
    std::uint8_t Pad0[0x100];
    EnhanceDefenseTargetDp* Target_100;
};
static_assert(offsetof(EnhanceDefenseObjectDp, Target_100) == 0x100);

// EnhanceDefenseAbilityClass slot 14 (0x1406fad90). With a target at object+0x100,
// copies the this+0x178 bits into the target's dwords chosen by Mode_3c:
// modes 1 and 2 write +0x90 and +0x94, mode 4 writes +0x94, mode 5 writes +0x90,
// other modes write nothing. The copied dword is returned on the copy paths and 0
// otherwise (the original leaves eax as the caller had it).
std::uint32_t EnhanceDefenseAbilityClass_Copy_Bits_To_Target(void* self, void* object) {
    if (object == nullptr) {
        return 0;
    }
    EnhanceDefenseTargetDp* target = static_cast<EnhanceDefenseObjectDp*>(object)->Target_100;
    if (target == nullptr) {
        return 0;
    }
    auto* ability = static_cast<EnhanceDefenseDp*>(self);
    const std::int32_t mode = ability->Mode_3c;
    const std::uint32_t bits = ability->Bits_178;
    if (mode == 1 || mode == 2) {
        target->Dword_90 = bits;
        target->Dword_94 = bits;
        return bits;
    }
    if (mode == 4) {
        target->Dword_94 = bits;
        return bits;
    }
    if (mode == 5) {
        target->Dword_90 = bits;
        return bits;
    }
    return 0;
}
REIMPL_REPLACE(0x1406fad90, EnhanceDefenseAbilityClass_Copy_Bits_To_Target);

}  // namespace leaf_dp
