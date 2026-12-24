// Leaf group ee: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original
// method names are unknown, so each function is named <Class>_<What it does>.
// Only the five functions whose whole body and callees were checked are
// registered here; the rest are listed in REPORT.txt with the open question.
#include "leaf_api_ee.hpp"
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"

namespace leaf_ee {

// ---- StealthAbilityClass ----------------------------------------------------

// 0x140592e30: StealthAbilityClass slot 5. Original name unknown.
// No calls. Returns true only when the first pointer is set and the second is
// either null or equal to the first. (The original reads rdx first, then r8.)
bool StealthAbilityClass_Pointer_Pair_Check(void* /*self*/, void* a, void* b) {
    if (a == nullptr) {
        return false;
    }
    return b == nullptr || b == a;
}
REIMPL_REPLACE(0x140592e30, leaf_ee::StealthAbilityClass_Pointer_Pair_Check);

// ---- SpacePlayerPerceptualEvaluatorClass -------------------------------------

// Owner of the perceptual evaluator; the evaluator object is at +0x98.
struct PerceptualSelfFields {
    std::uint8_t Pad_00[0x98];
    void* Ptr_98;
};
static_assert(offsetof(PerceptualSelfFields, Ptr_98) == 0x98);

// The second argument; its pointer at +0x58 leads to a record.
struct PerceptualSourceFields {
    std::uint8_t Pad_00[0x58];
    void* Ptr_58;
};
static_assert(offsetof(PerceptualSourceFields, Ptr_58) == 0x58);

// The record at +0x58 of the source; its pointer at +0x50 must equal Ptr_98.
struct PerceptualRecordFields {
    std::uint8_t Pad_00[0x50];
    void* Ptr_50;
};
static_assert(offsetof(PerceptualRecordFields, Ptr_50) == 0x50);

// The object at +0x98 of the evaluator; its float at +0x70 is the value.
struct PerceptualValueFields {
    std::uint8_t Pad_00[0x70];
    float Float_70;
};
static_assert(offsetof(PerceptualValueFields, Float_70) == 0x70);

// 0x1406e05f0: SpacePlayerPerceptualEvaluatorClass slot 10. Original name unknown.
// Always returns true (the original sets al = 1 before the compare, and the
// compare does not change al). Writes a double through the third argument:
// the float at +0x70 of the evaluator's +0x98 object when the source record's
// +0x50 pointer matches, otherwise 0.0 (stored as the zero bit pattern).
bool SpacePlayerPerceptualEvaluatorClass_Get_Value_If_Source_Matches(void* self, void* source,
                                                                    double* out) {
    auto* evaluator = static_cast<PerceptualSelfFields*>(self);
    auto* src = static_cast<PerceptualSourceFields*>(source);
    auto* record = static_cast<PerceptualRecordFields*>(src->Ptr_58);
    if (record->Ptr_50 != evaluator->Ptr_98) {
        *out = 0.0;
        return true;
    }
    auto* value = static_cast<PerceptualValueFields*>(evaluator->Ptr_98);
    *out = static_cast<double>(value->Float_70);
    return true;
}
REIMPL_REPLACE(0x1406e05f0, leaf_ee::SpacePlayerPerceptualEvaluatorClass_Get_Value_If_Source_Matches);

// ---- SpaceReinforceFOWSampler -----------------------------------------------

struct SpaceReinforceFOWSamplerFields {
    std::uint8_t Pad_00[0x08];
    void* Ptr_08;
    std::int32_t Int_10;
};
static_assert(offsetof(SpaceReinforceFOWSamplerFields, Ptr_08) == 0x08);
static_assert(offsetof(SpaceReinforceFOWSamplerFields, Int_10) == 0x10);

// 0x1404d92d0: SpaceReinforceFOWSampler slot 0. Original name unknown.
// Calls 0x1404d8d10 with the pointer at +0x08, the int at +0x10 and the second
// argument. Returns 0 when that helper returns true, otherwise 0xff (the
// original's cmovne picks 0 in that case).
std::uint32_t SpaceReinforceFOWSampler_Helper_Result_Or_FF(void* self, void* sample) {
    auto* f = static_cast<SpaceReinforceFOWSamplerFields*>(self);
    bool ok = static_cast<bool>(leaf::Any_Unrelated_Object_In_Radius_KL(f->Ptr_08, f->Int_10, static_cast<const float*>(sample)));
    return ok ? std::uint32_t{0} : std::uint32_t{0xff};
}
REIMPL_REPLACE(0x1404d92d0, leaf_ee::SpaceReinforceFOWSampler_Helper_Result_Or_FF);

// ---- SaberThrowAbilityClass -------------------------------------------------

// The owner argument: its int at +0x58 is passed to the helper.
struct SaberThrowOwnerFields {
    std::uint8_t Pad_00[0x58];
    std::int32_t Int_58;
};
static_assert(offsetof(SaberThrowOwnerFields, Int_58) == 0x58);

// The target argument: a byte at +0x33a must be 0xff and a pointer at +0x2a0
// must be set.
struct SaberThrowTargetFields {
    std::uint8_t Pad_00[0x2a0];
    void* Ptr_2a0;
    std::uint8_t Pad_2a8[0x33a - 0x2a8];
    std::uint8_t Byte_33a;
};
static_assert(offsetof(SaberThrowTargetFields, Ptr_2a0) == 0x2a0);
static_assert(offsetof(SaberThrowTargetFields, Byte_33a) == 0x33a);

// 0x140714170: SaberThrowAbilityClass slot 5. Original name unknown.
// `this` is not read. Returns false when either argument is null. Otherwise it
// calls 0x14039a450(target, owner->Int_58, 0) and returns true only when that
// call returns true, the target's byte at +0x33a is 0xff and its pointer at
// +0x2a0 is set.
bool SaberThrowAbilityClass_Target_Ready_Check(void* /*self*/, void* owner, void* target) {
    if (owner == nullptr || target == nullptr) {
        return false;
    }
    auto* o = static_cast<SaberThrowOwnerFields*>(owner);
    auto* t = static_cast<SaberThrowTargetFields*>(target);
    bool helper = static_cast<bool>(leaf::Relate_Related_Owner_Pair_Entry(target, o->Int_58, std::uint8_t{0}));
    if (!helper) {
        return false;
    }
    return t->Byte_33a == 0xff && t->Ptr_2a0 != nullptr;
}
REIMPL_REPLACE(0x140714170, leaf_ee::SaberThrowAbilityClass_Target_Ready_Check);

// ---- SpawnAbilityClass ------------------------------------------------------

struct SpawnAbilityTargetFields {
    std::uint8_t Pad_00[0x100];
    void* Ptr_100;
};
static_assert(offsetof(SpawnAbilityTargetFields, Ptr_100) == 0x100);

// 0x14071e260: SpawnAbilityClass slot 31. Original name unknown.
// A null second argument returns false. Otherwise calls 0x14071dff0(this, arg,
// arg->+0x100) and returns true, ignoring the helper's result. The helper is
// called with three arguments; r9 is not set by the original before the call.
bool SpawnAbilityClass_Call_Helper_With_Target_Ptr(void* self, void* arg) {
    if (arg == nullptr) {
        return false;
    }
    auto* a = static_cast<SpawnAbilityTargetFields*>(arg);
    leaf::Remove_Spawned_Effect_AAF(self, arg, a->Ptr_100);
    return true;
}
REIMPL_REPLACE(0x14071e260, leaf_ee::SpawnAbilityClass_Call_Helper_With_Target_Ptr);

}  // namespace leaf_ee
