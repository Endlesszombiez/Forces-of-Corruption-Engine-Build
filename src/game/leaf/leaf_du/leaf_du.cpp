#include "game/ai/perception_tokens.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group du: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI; the helper names
// describe what the code does because the original names are unknown.
// Untouched argument registers that flow into a call are passed through as
// parameters, so the callee sees the same values the original gives it.
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"

namespace leaf_du {

// cvttss2si semantics: truncation toward zero; NaN and out-of-range values
// give 0x80000000.
std::int32_t Truncate_Float_To_Int32(float value) {
    if (value >= -2147483648.0f && value < 2147483648.0f) {
        return static_cast<std::int32_t>(value);
    }
    return std::numeric_limits<std::int32_t>::min();
}

// Byte at +0x335 of an object that the helpers in this group check against
// 0xff ("no entry" marker).
struct TaggedObject335 {
    std::uint8_t Pad_00[0x335];
    std::uint8_t Tag_335;
};
static_assert(offsetof(TaggedObject335, Tag_335) == 0x335);

// ---- HeroAssassinAbilityClass -----------------------------------------------

// 0x140702760: HeroAssassinAbilityClass slot 5. Original name unknown. Both
// arguments must be non-null; then the owner test 0x14048df20 (Is_Object_Owned_By)
// runs on the same two arguments (rcx is overwritten there, so it is a dummy).
bool HeroAssassinAbilityClass_Pair_Is_Owned(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return leaf::Is_Object_Owned_By(reinterpret_cast<std::uintptr_t>(self), a, b);
}
REIMPL_REPLACE(0x140702760, leaf_du::HeroAssassinAbilityClass_Pair_Is_Owned);

// ---- IncomeStreamModAbilityClass --------------------------------------------

struct IncomeStreamModAbilityFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x180 - 0x38];
    float Interval_Multiplier_180;
    std::uint8_t Pad_184[0x199 - 0x184];
    std::uint8_t Disabled_199;   // when it equals 1 the value below is not used
};
static_assert(offsetof(IncomeStreamModAbilityFields, Name_18) == 0x18);
static_assert(offsetof(IncomeStreamModAbilityFields, Interval_Multiplier_180) == 0x180);
static_assert(offsetof(IncomeStreamModAbilityFields, Disabled_199) == 0x199);

// 0x1407045e0: IncomeStreamModAbilityClass slot 3. Original name unknown.
// Returns 0 when the flag at +0x199 is 1. Otherwise returns the global int32
// at 0x140b0a340 (writable data, read at run time) converted to float, times
// 5.0 (0x140803520), plus 0.5 (0x1408007c0), truncated to int32.
std::int32_t IncomeStreamModAbilityClass_Get_Scaled_Global_Value(void* self) {
    auto* fields = static_cast<IncomeStreamModAbilityFields*>(self);
    if (fields->Disabled_199 == 1) {
        return 0;
    }
    const float global = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return Truncate_Float_To_Int32(global * 5.0f + 0.5f);
}
REIMPL_REPLACE(0x1407045e0, leaf_du::IncomeStreamModAbilityClass_Get_Scaled_Global_Value);

// 0x140704880: IncomeStreamModAbilityClass slot 29. Original name unknown.
// Calls the base validator 0x14048f2c0 first. If Interval_Multiplier is zero
// or negative (ordered compare, so NaN is left alone), formats the error with
// the ability name, shows it in the warning popup and resets the value to 1.0.
void IncomeStreamModAbilityClass_Validate_Interval_Multiplier(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<IncomeStreamModAbilityFields*>(self);
    if (!(fields->Interval_Multiplier_180 <= 0.0f)) {
        return;
    }
    const std::string& name = *reinterpret_cast<const std::string*>(fields->Name_18);
    engine::abilities::Warn("Error: (%s) Interval_Multiplier must be greater than zero!",name.c_str());
    fields->Interval_Multiplier_180 = 1.0f;
}
REIMPL_REPLACE(0x140704880, leaf_du::IncomeStreamModAbilityClass_Validate_Interval_Multiplier);

// ---- LandBomberLocomotorBehaviorClass ---------------------------------------

struct LandBomberLocomotorFields {
    std::uint8_t Pad_00[0x28];
    void* Owner_28;  // set by BehaviorClass::Attach_To_Object
};
static_assert(offsetof(LandBomberLocomotorFields, Owner_28) == 0x28);

struct LandBomberOwnerFields {
    std::uint8_t Pad_00[0xa8];
    void* Container_a8;
};
static_assert(offsetof(LandBomberOwnerFields, Container_a8) == 0xa8);

struct LandBomberContainerFields {
    std::uint8_t Pad_00[0x1f0];
    void* Target_1f0;
};
static_assert(offsetof(LandBomberContainerFields, Target_1f0) == 0x1f0);

// 0x140645a30: LandBomberLocomotorBehaviorClass slot 9. Original name unknown.
// Attaches the locomotor to owner through BehaviorClass::Attach_To_Object.
// Then, if the owner's container at +0xa8 is set, writes 0x13 to its dword at
// +0x48 (tiny::Set_Dword_Field<0x48>, tail jump in the original). Returns the
// owner: the original leaves it in rax on both paths.
void* LandBomberLocomotorBehaviorClass_Attach_Owner_Then_Set_Dword(void* self, void* owner) {
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(
        reinterpret_cast<GameObjectClass*>(owner));
    void* attached_owner = static_cast<LandBomberLocomotorFields*>(self)->Owner_28;
    void* container = static_cast<LandBomberOwnerFields*>(attached_owner)->Container_a8;
    if (container != nullptr) {
        tiny::Set_Dword_Field<0x48>(container, 0x13);
    }
    return attached_owner;
}
REIMPL_REPLACE(0x140645a30, leaf_du::LandBomberLocomotorBehaviorClass_Attach_Owner_Then_Set_Dword);

// 0x140645ba0: LandBomberLocomotorBehaviorClass slot 56. Original name unknown.
// False unless owner->container and container->+0x1f0 are both set. Then the
// result of 0x14041b260 (true when the object's vector at +0xf8/+0x100 holds
// exactly one 0x68-byte element) on that +0x1f0 object.
bool LandBomberLocomotorBehaviorClass_Target_Has_One_Entry(void* self) {
    void* owner = static_cast<LandBomberLocomotorFields*>(self)->Owner_28;
    void* container = static_cast<LandBomberOwnerFields*>(owner)->Container_a8;
    if (container == nullptr) {
        return false;
    }
    void* target = static_cast<LandBomberContainerFields*>(container)->Target_1f0;
    if (target == nullptr) {
        return false;
    }
    return leaf::Vec104_Count_Is_One(target);
}
REIMPL_REPLACE(0x140645ba0, leaf_du::LandBomberLocomotorBehaviorClass_Target_Has_One_Entry);

// ---- MeleeHeroClashClass ----------------------------------------------------

struct MeleeHeroClashFields {
    std::uint8_t Pad_00[0x18];
    void* Hero_18;
    void* Hero_20;
    std::uint8_t Pad_28[0x40 - 0x28];
    std::int32_t Mode_40;  // the clash runs only in mode 4
    std::uint8_t Pad_44[0x48 - 0x44];
    void* Result_48;
};
static_assert(offsetof(MeleeHeroClashFields, Hero_18) == 0x18);
static_assert(offsetof(MeleeHeroClashFields, Hero_20) == 0x20);
static_assert(offsetof(MeleeHeroClashFields, Mode_40) == 0x40);
static_assert(offsetof(MeleeHeroClashFields, Result_48) == 0x48);

// 0x1406ac770: MeleeHeroClashClass slot 4. Original name unknown. Returns the
// pointer at +0x48 when the mode at +0x40 is 4, otherwise null.
void* MeleeHeroClashClass_Get_Result_If_Mode_4(void* self) {
    auto* fields = static_cast<MeleeHeroClashFields*>(self);
    if (fields->Mode_40 == 4) {
        return fields->Result_48;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1406ac770, leaf_du::MeleeHeroClashClass_Get_Result_If_Mode_4);

// 0x1406ac920: MeleeHeroClashClass slot 3. Original name unknown. False for a
// null argument; otherwise true when it equals one of the two hero pointers.
bool MeleeHeroClashClass_Is_Either_Hero(void* self, void* hero) {
    if (hero == nullptr) {
        return false;
    }
    auto* fields = static_cast<MeleeHeroClashFields*>(self);
    return hero == fields->Hero_18 || hero == fields->Hero_20;
}
REIMPL_REPLACE(0x1406ac920, leaf_du::MeleeHeroClashClass_Is_Either_Hero);

// ---- MoveActionClass --------------------------------------------------------

struct MoveActionFields {
    std::uint8_t Pad_00[0xd4];
    std::int32_t Value_d4;
};
static_assert(offsetof(MoveActionFields, Value_d4) == 0xd4);

// 0x1405ea310: MoveActionClass slot 3. Original name unknown. Returns 0.0 when
// either argument is null, otherwise the float result of 0x1405e91a0 (a tail
// jump in the original, so its xmm0 is returned unchanged).
float MoveActionClass_Distance_Or_Zero(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return 0.0f;
    }
    return static_cast<float>(leaf::Evaluate_Distance_Weight_RS(self, a, b));
}
REIMPL_REPLACE(0x1405ea310, leaf_du::MoveActionClass_Distance_Or_Zero);

// 0x1405eaca0: MoveActionClass slot 12. Original name unknown. The original
// first calls 0x14001fa90, a folded "ret 0" CFG guard with no effect, so it is
// omitted. A negative int32 at +0xd4 is replaced by 0xffff. Declared void: the
// only rax written is by that empty guard.
void MoveActionClass_Clamp_Negative_Field_D4(void* self) {
    auto* fields = static_cast<MoveActionFields*>(self);
    if (fields->Value_d4 < 0) {
        fields->Value_d4 = 0xffff;
    }
}
REIMPL_REPLACE(0x1405eaca0, leaf_du::MoveActionClass_Clamp_Negative_Field_D4);

// ---- MovingVsStoppedCollisionClass ------------------------------------------

struct MovingVsStoppedFields {
    std::uint8_t Pad_00[0x78];
    std::int32_t Mode_78;
    std::int32_t Key_7c;
};
static_assert(offsetof(MovingVsStoppedFields, Mode_78) == 0x78);
static_assert(offsetof(MovingVsStoppedFields, Key_7c) == 0x7c);

struct MovingVsStoppedOtherFields {
    std::uint8_t Pad_00[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(MovingVsStoppedOtherFields, Key_50) == 0x50);

// 0x1406845c0: MovingVsStoppedCollisionClass slot 7. The original returns a
// 12-byte value (three floats) through a hidden pointer, which is rdx here
// because this is a member function; the result pointer is returned in rax.
// When Key_7c equals the other object's Key_50 and Mode_78 is not 2, the
// result is zeroed (qword 0 and dword 0 in the original, the same bytes as
// three 0.0f). Otherwise the separation routine 0x1405c6ca0
// (leaf::Two_Object_Separation_CM) runs with the float constant 1.0 (0x1407ffaf8)
// as its stack argument. r9 is passed through as its context argument.
float* MovingVsStoppedCollisionClass_Separation_Or_Zero(void* self, float* result, void* other,
                                                        std::uint64_t context) {
    auto* fields = static_cast<MovingVsStoppedFields*>(self);
    auto* other_fields = static_cast<MovingVsStoppedOtherFields*>(other);
    if (other_fields->Key_50 == fields->Key_7c && fields->Mode_78 != 2) {
        result[0] = 0.0f;
        result[1] = 0.0f;
        result[2] = 0.0f;
        return result;
    }
    leaf::Two_Object_Separation_CM(self, result, other, context, 1.0f);
    return result;
}
REIMPL_REPLACE(0x1406845c0, leaf_du::MovingVsStoppedCollisionClass_Separation_Or_Zero);

// 0x140684a00: MovingVsStoppedCollisionClass slot 11. Original name unknown.
// True when Mode_78 is 0 or 1.
bool MovingVsStoppedCollisionClass_Mode_Is_Zero_Or_One(void* self) {
    const std::int32_t mode = static_cast<MovingVsStoppedFields*>(self)->Mode_78;
    return mode == 0 || mode == 1;
}
REIMPL_REPLACE(0x140684a00, leaf_du::MovingVsStoppedCollisionClass_Mode_Is_Zero_Or_One);

// ---- PlanetIncomeBonusAbilityClass ------------------------------------------

struct PlanetIncomeBonusFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x178 - 0x38];
    float Percentage_Income_Modifier_178;
};
static_assert(offsetof(PlanetIncomeBonusFields, Name_18) == 0x18);
static_assert(offsetof(PlanetIncomeBonusFields, Percentage_Income_Modifier_178) == 0x178);

// 0x140707fc0: PlanetIncomeBonusAbilityClass slot 5. Original name unknown.
// Null arguments give false. An object whose +0x335 tag is not 0xff and which
// is passed twice gives true. Anything else goes to 0x14048df20 with the same
// arguments.
bool PlanetIncomeBonusAbilityClass_Pair_Is_Valid(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    if (static_cast<TaggedObject335*>(a)->Tag_335 != 0xff && a == b) {
        return true;
    }
    return leaf::Is_Object_Owned_By(reinterpret_cast<std::uintptr_t>(self), a, b);
}
REIMPL_REPLACE(0x140707fc0, leaf_du::PlanetIncomeBonusAbilityClass_Pair_Is_Valid);

// 0x140708150: PlanetIncomeBonusAbilityClass slot 29. Original name unknown.
// Calls the base validator 0x14048f2c0 first. If the value is below -1.0
// (ordered compare, so NaN is left alone), formats the error with the ability
// name, shows it in the warning popup and resets the value to 0.0.
void PlanetIncomeBonusAbilityClass_Validate_Percentage_Income_Modifier(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<PlanetIncomeBonusFields*>(self);
    if (!(-1.0f > fields->Percentage_Income_Modifier_178)) {
        return;
    }
    const std::string& name = *reinterpret_cast<const std::string*>(fields->Name_18);
    engine::abilities::Warn("Error: (%s) Percentage_Income_Modifier cannot be less than -1.0",name.c_str());
    fields->Percentage_Income_Modifier_178 = 0.0f;
}
REIMPL_REPLACE(0x140708150, leaf_du::PlanetIncomeBonusAbilityClass_Validate_Percentage_Income_Modifier);

// ---- PlanetPerceptualEvaluatorClass -----------------------------------------

struct PlanetPerceptualFields {
    std::uint8_t Pad_00[0x98];
    void* Owner_98;
};
static_assert(offsetof(PlanetPerceptualFields, Owner_98) == 0x98);

struct PlanetPerceptualOwnerFields {
    std::uint8_t Pad_00[0xb8];
    void* Target_b8;
};
static_assert(offsetof(PlanetPerceptualOwnerFields, Target_b8) == 0xb8);

struct PlanetPerceptualTargetFields {
    std::uint8_t Pad_00[0x354];
    std::int32_t Value_354;
};
static_assert(offsetof(PlanetPerceptualTargetFields, Value_354) == 0x354);

// 0x140661c40: PlanetPerceptualEvaluatorClass slot 4. Original name unknown.
// False when the owner at +0x98 is null. Otherwise a tail call to 0x1405b41c0
// with the second argument, the int32 global at 0x140a43c58 and the int32 at
// +0x354 of the owner's target (+0xb8).
bool PlanetPerceptualEvaluatorClass_Evaluate_Target(void* self, void* other) {
    void* owner = static_cast<PlanetPerceptualFields*>(self)->Owner_98;
    if (owner == nullptr) {
        return false;
    }
    void* target = static_cast<PlanetPerceptualOwnerFields*>(owner)->Target_b8;
    return static_cast<bool>(leaf::Insert_Evaluator_Alias_QQ(other, *engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),
                              static_cast<PlanetPerceptualTargetFields*>(target)->Value_354));
}
REIMPL_REPLACE(0x140661c40, leaf_du::PlanetPerceptualEvaluatorClass_Evaluate_Target);

// ---- PoliticalTransitionBonusAbilityClass -----------------------------------

struct PoliticalTransitionBonusFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x178 - 0x38];
    float Time_Reduction_Percentage_178;
};
static_assert(offsetof(PoliticalTransitionBonusFields, Name_18) == 0x18);
static_assert(offsetof(PoliticalTransitionBonusFields, Time_Reduction_Percentage_178) == 0x178);

// 0x140709980: PoliticalTransitionBonusAbilityClass slot 5. Original name
// unknown. Same pair test as PlanetIncomeBonusAbilityClass_Pair_Is_Valid; the
// fallback is a tail jump to 0x14048e0c0 (Entry58_Matches_Info_C).
bool PoliticalTransitionBonusAbilityClass_Pair_Is_Valid(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    if (static_cast<TaggedObject335*>(a)->Tag_335 != 0xff && a == b) {
        return true;
    }
    return leaf::Entry58_Matches_Info_C(self, a, b);
}
REIMPL_REPLACE(0x140709980, leaf_du::PoliticalTransitionBonusAbilityClass_Pair_Is_Valid);

// 0x140709b50: PoliticalTransitionBonusAbilityClass slot 29. Original name
// unknown. Calls the base validator 0x14048f2c0 first. The value must satisfy
// 0.0 <= value < 1.0; the ordered compares leave NaN alone. Otherwise formats
// the error with the ability name, shows it in the popup and resets the value
// to 0.0.
void PoliticalTransitionBonusAbilityClass_Validate_Time_Reduction_Percentage(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<PoliticalTransitionBonusFields*>(self);
    const float value = fields->Time_Reduction_Percentage_178;
    if (!(value < 0.0f || value >= 1.0f)) {
        return;
    }
    const std::string& name = *reinterpret_cast<const std::string*>(fields->Name_18);
    engine::abilities::Warn("Error: (%s) Time_Reduction_Percentage must be >= 0.0 and < 1.0",name.c_str());
    fields->Time_Reduction_Percentage_178 = 0.0f;
}
REIMPL_REPLACE(0x140709b50,
               leaf_du::PoliticalTransitionBonusAbilityClass_Validate_Time_Reduction_Percentage);

// ---- RadioactiveContaminateAbilityClass -------------------------------------

struct TaggedObject343 {
    std::uint8_t Pad_00[0x343];
    std::uint8_t Tag_343;
};
static_assert(offsetof(TaggedObject343, Tag_343) == 0x343);

// 0x140712770: RadioactiveContaminateAbilityClass slot 5. Original name
// unknown. False for a null argument; otherwise true unless the object's tag at
// +0x343 is 0xff. The first parameter is unused (rcx is not read).
bool RadioactiveContaminateAbilityClass_Pair_Is_Set(void* self, void* a, void* b) {
    (void)self;
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return static_cast<TaggedObject343*>(b)->Tag_343 != 0xff;
}
REIMPL_REPLACE(0x140712770, leaf_du::RadioactiveContaminateAbilityClass_Pair_Is_Set);

struct RadioactiveSourceFields {
    std::uint8_t Pad_00[0x100];
    void* Target_100;
};
static_assert(offsetof(RadioactiveSourceFields, Target_100) == 0x100);

struct RadioactiveTargetFields {
    std::uint8_t Pad_00[0x2c0];
    std::int32_t Value_2c0;
};
static_assert(offsetof(RadioactiveTargetFields, Value_2c0) == 0x2c0);

// 0x140712790: RadioactiveContaminateAbilityClass slot 6. Original name
// unknown. The argument must be non-null (the original does not test it).
// True when its target at +0x100 is set and the int32 at +0x2c0 of that
// target is nonzero. The first parameter is unused.
bool RadioactiveContaminateAbilityClass_Target_Has_Nonzero_2c0(void* self, void* a) {
    (void)self;
    void* target = static_cast<RadioactiveSourceFields*>(a)->Target_100;
    if (target == nullptr) {
        return false;
    }
    return static_cast<RadioactiveTargetFields*>(target)->Value_2c0 != 0;
}
REIMPL_REPLACE(0x140712790, leaf_du::RadioactiveContaminateAbilityClass_Target_Has_Nonzero_2c0);

// ---- RemoveCorruptionAbilityClass -------------------------------------------

struct RemoveCorruptionPairFields {
    std::uint8_t Pad_00[0xb8];
    void* Target_b8;
};
static_assert(offsetof(RemoveCorruptionPairFields, Target_b8) == 0xb8);

struct RemoveCorruptionTargetFields {
    std::uint8_t Pad_00[0x2e2];
    std::uint8_t Flag_2e2;
    std::uint8_t Flag_2e3;
    std::uint8_t Pad_2e4[0x2f4 - 0x2e4];
    std::int32_t Value_2f4;
};
static_assert(offsetof(RemoveCorruptionTargetFields, Flag_2e2) == 0x2e2);
static_assert(offsetof(RemoveCorruptionTargetFields, Flag_2e3) == 0x2e3);
static_assert(offsetof(RemoveCorruptionTargetFields, Value_2f4) == 0x2f4);

// 0x1405b1770: RemoveCorruptionAbilityClass slot 5. Original name unknown.
// The pair test 0x14048e0c0 must pass first. Then the object at b+0xb8 must
// exist, have both flags at +0x2e2 and +0x2e3 clear, and have an int32 at
// +0x2f4 that is not -1.
bool RemoveCorruptionAbilityClass_Pair_Passes_Checks(void* self, void* a, void* b) {
    if (!leaf::Entry58_Matches_Info_C(self, a, b)) {
        return false;
    }
    void* target = static_cast<RemoveCorruptionPairFields*>(b)->Target_b8;
    if (target == nullptr) {
        return false;
    }
    auto* fields = static_cast<RemoveCorruptionTargetFields*>(target);
    if (fields->Flag_2e2 != 0 || fields->Flag_2e3 != 0) {
        return false;
    }
    return fields->Value_2f4 != -1;
}
REIMPL_REPLACE(0x1405b1770, leaf_du::RemoveCorruptionAbilityClass_Pair_Passes_Checks);

}  // namespace leaf_du
