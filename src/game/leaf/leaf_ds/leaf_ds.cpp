#include "game/ai/player_restore.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"

// Virtual-method leaf group ds. Each function is a free function with the
// original x64 argument registers. Where a function never reads rcx, the
// object it works on arrives in rdx (the original never touches rcx); the
// parameter list below follows the registers the disassembly reads.

namespace leaf_ds {

namespace {

// AIDiagsNode: one child pointer at +0x58.
struct DiagsNodeFields {
    std::uint8_t Unknown00[0x58];
    void* Child;  // +0x58
};
static_assert(offsetof(DiagsNodeFields, Child) == 0x58);

// AIPerceptionSystemClass: identity map of owned objects at +0x38. Its
// sentinel node pointer sits at map+0x08 (object +0x40).
struct PerceptionFields {
    std::uint8_t Unknown00[0x38];
    foundation::IdentityMap Entries;  // +0x38
};
static_assert(offsetof(PerceptionFields, Entries) == 0x38);
static_assert(offsetof(foundation::IdentityMap, sentinel) == 0x08);

// Object created by AIPerceptionSystemClass slot 1: vtable, owner, zero.
// The vtable is 0x140879788 (AIPerceptionSystemDiagnosticsNodeClass).
struct DiagnosticsNode {
    void* Vtable;
    void* Owner;  // +0x08
    std::uint64_t Unknown10;
};
static_assert(sizeof(DiagnosticsNode) == 0x18);
static_assert(offsetof(DiagnosticsNode, Owner) == 0x08);

// BaseCombatantClass: 32-bit count at +0x48.
struct CombatantFields {
    std::uint8_t Unknown00[0x48];
    std::int32_t Count48;  // +0x48
};
static_assert(offsetof(CombatantFields, Count48) == 0x48);

// BaseDestructionAbilityClass: two vtable words (primary and the
// second-base subobject at +0x08) and a flag word at +0x178.
struct DestructionFields {
    void* Vtable0;
    void* Vtable1;  // +0x08
    std::uint8_t Unknown10[0x168];
    std::uint16_t Flag178;  // +0x178
    std::uint8_t Unknown17A[6];
};
static_assert(offsetof(DestructionFields, Flag178) == 0x178);
static_assert(sizeof(DestructionFields) == 0x180);

// DrainLifeAbilityClass: pointer to a target at +0x100, which has an int at +0x390.
struct DrainLifeTarget {
    std::uint8_t Unknown00[0x390];
    std::int32_t Level390;  // +0x390
};
static_assert(offsetof(DrainLifeTarget, Level390) == 0x390);
struct DrainLifeFields {
    std::uint8_t Unknown00[0x100];
    DrainLifeTarget* Target;  // +0x100
};
static_assert(offsetof(DrainLifeFields, Target) == 0x100);

// FighterLocomotorBehaviorClass: child pointer at +0xa8 whose qword at +0x1e0 is compared.
struct FighterChild {
    std::uint8_t Unknown00[0x1e0];
    std::uint64_t Field1E0;  // +0x1e0
};
static_assert(offsetof(FighterChild, Field1E0) == 0x1e0);
struct FighterFields {
    std::uint8_t Unknown00[0xa8];
    FighterChild* Child;  // +0xa8
};
static_assert(offsetof(FighterFields, Child) == 0xa8);

// BudgetInstantiationMarshallerClass: the marshaller itself (rcx) has an
// int32 at +0x08 that the copy routine fills.
struct BudgetMarshaller {
    std::uint8_t Unknown00[8];
    std::int32_t Value08;  // +0x08
};
static_assert(offsetof(BudgetMarshaller, Value08) == 0x08);

// Source record at budget+0x50: two floats at +0xac and +0xb0.
struct BudgetSource {
    std::uint8_t Unknown00[0xac];
    float First;   // +0xac
    float Second;  // +0xb0
};
static_assert(offsetof(BudgetSource, First) == 0xac);
static_assert(offsetof(BudgetSource, Second) == 0xb0);

// Budget object passed in rdx.
struct BudgetFields {
    std::uint8_t Unknown00[0x40];
    float Limit;    // +0x40
    float Current;  // +0x44
    std::uint8_t Unknown48[4];
    std::uint8_t Flag4C;  // +0x4c
    std::uint8_t Unknown4D[3];
    BudgetSource* Source;  // +0x50
    std::uint8_t Unknown58[0x154];
    std::int32_t Value1AC;  // +0x1ac
};
static_assert(offsetof(BudgetFields, Limit) == 0x40);
static_assert(offsetof(BudgetFields, Current) == 0x44);
static_assert(offsetof(BudgetFields, Flag4C) == 0x4c);
static_assert(offsetof(BudgetFields, Source) == 0x50);
static_assert(offsetof(BudgetFields, Value1AC) == 0x1ac);

// Vtable slot access: vtable pointer at object+0, function at slot*8.
template <class Fn>
Fn Vtable_Slot(const void* object, std::size_t slot) {
    void* const* vtable = *static_cast<void* const* const*>(object);
    return reinterpret_cast<Fn>(vtable[slot]);
}

// Gate used by EnableAbilityAbilityClass slots 30 and 31: slot 5 (1406eff20)
// tests (rdx, r8); on success the tail callee 0x1406f8fb0 runs with flag.
std::uint64_t Enable_Ability_Dispatch(void* self, void* object, std::uintptr_t extra, std::uint64_t flag) {
    using Gate = bool (*)(void*, void*, std::uintptr_t);
    if (!Vtable_Slot<Gate>(self, 5)(self, object, extra)) return 0;
    return static_cast<std::uint64_t>(leaf::Apply_Player_Buffs_ZV(self, object, static_cast<std::uint8_t>(flag)));
}

}  // namespace

// 0x1405f64d0 (AIDiagsNode slot 9). Takes the child at +0x58, clears the
// field, and if there was a child, detaches it through 0x14018cf60 (the
// setter that stores its argument at child+0x18 and releases the old value).
void AIDiagsNode_Detach_Child(void* self) {
    auto* node = static_cast<DiagsNodeFields*>(self);
    void* child = node->Child;
    node->Child = nullptr;
    if (child != nullptr) leaf::alD3dTextureEffectParam_Set_Texture_OP(child, static_cast<void*>(nullptr));
}
REIMPL_REPLACE(0x1405f64d0, leaf_ds::AIDiagsNode_Detach_Child);

// 0x1404dc410 (AIPerceptionSystemClass slot 1). Allocates a 0x18-byte
// AIPerceptionSystemDiagnosticsNodeClass that refers back to this object.
// Returns the new node, or null when operator new fails.
void* AIPerceptionSystemClass_New_Diagnostics_Node(void* self) {
    void* memory = reimpl::call<void*>(0x140769c58, std::uintptr_t{0x18});
    if (memory == nullptr) return nullptr;
    reimpl::use_original_vtable(memory, 0x140879788);
    auto* node = static_cast<DiagnosticsNode*>(memory);
    node->Owner = self;
    node->Unknown10 = 0;
    return memory;
}
REIMPL_REPLACE(0x1404dc410, leaf_ds::AIPerceptionSystemClass_New_Diagnostics_Node);

// 0x1404e0220 (AIPerceptionSystemClass slot 7). Walks the identity map at
// +0x38 from its first node to the sentinel, scalar-deleting every value
// object (vtable slot 0 with flags 1; the values are pointers to objects
// with a virtual destructor), then clears the map through
// foundation::clear_identity_map (0x1400db9f0).
void AIPerceptionSystemClass_Clear_Entries(void* self) {
    auto* owner = static_cast<PerceptionFields*>(self);
    foundation::IdentityMap* map = &owner->Entries;
    const auto destroy=[](void* object) {
        using ScalarDelete = void* (*)(void*, std::uint32_t);
        Vtable_Slot<ScalarDelete>(object, 0)(object, 1);
    };
    // Until fixups, map values are file IDs, including aliases or missing IDs.
    if (!engine::ai::Player_Restore::Retire_System(self,destroy)) {
        for (auto* node=map->sentinel->next; node!=map->sentinel; node=node->next)
            if (node->value) destroy(reinterpret_cast<void*>(node->value));
    }
    foundation::clear_identity_map(map);
}
REIMPL_REPLACE(0x1404e0220, leaf_ds::AIPerceptionSystemClass_Clear_Entries);

// 0x1406cb8c0 (BaseCombatantClass slot 30). Returns 1.0 when the int32 at
// +0x48 is positive and 0.0 otherwise (the constant at 0x1407ffaf8 is 1.0f).
float BaseCombatantClass_Get_Positive_Count_Flag(void* self) {
    return static_cast<CombatantFields*>(self)->Count48 > 0 ? 1.0f : 0.0f;
}
REIMPL_REPLACE(0x1406cb8c0, leaf_ds::BaseCombatantClass_Get_Positive_Count_Flag);

// 0x1406cb8e0 (BaseCombatantClass slots 44 and 45). The original zeroes xmm0
// before comparing it with xmm1 (also zero), so it always returns false.
bool BaseCombatantClass_Predicate_False(void* /*self*/) {
    return false;
}
REIMPL_REPLACE(0x1406cb8e0, leaf_ds::BaseCombatantClass_Predicate_False);

// 0x1406ef800 (BaseDestructionAbilityClass slot 0): scalar deleting
// destructor. Clears the flag word, installs this class's two vtables, runs
// the SpecialAbilityClass destructor body (0x14048c8d0), then deletes the 0x180-byte
// object when bit 0 of flags is set. Returns this.
void* BaseDestructionAbilityClass_Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    auto* object = static_cast<DestructionFields*>(self);
    object->Flag178 = 0;
    reimpl::use_original_vtable(&object->Vtable0, 0x1408c5200);
    reimpl::use_original_vtable(&object->Vtable1, 0x1408c5308);
    game::Destroy_Special_Ability(self);
    if ((flags & 1) != 0) reimpl::call<void>(0x140769c94, self, std::uintptr_t{0x180});
    return self;
}
REIMPL_REPLACE(0x1406ef800, leaf_ds::BaseDestructionAbilityClass_Scalar_Deleting_Destructor);

// 0x1406eff20 (BasePowerAbilityClass slot 5, shared by the ability classes
// that derive from SpecialAbilityClass). Returns first != 0 && second == 0.
// The first argument is not read.
bool BasePowerAbilityClass_First_Set_Second_Clear(void* /*self*/, std::uintptr_t first, std::uintptr_t second) {
    if (first == 0) return false;
    return second == 0;
}
REIMPL_REPLACE(0x1406eff20, leaf_ds::BasePowerAbilityClass_First_Set_Second_Clear);

// 0x1406f6860 (DemolitionAbilityClass slot 31). Returns first != 0 && second != 0.
bool DemolitionAbilityClass_Both_Set(void* /*self*/, const void* first, const void* second) {
    return first != nullptr && second != nullptr;
}
REIMPL_REPLACE(0x1406f6860, leaf_ds::DemolitionAbilityClass_Both_Set);

// 0x14071b540 (DrainLifeAbilityClass slot 6). The object is rdx (rcx is
// unused). Returns true when the object's +0x100 target is non-null and its
// int32 at +0x390 is positive.
bool DrainLifeAbilityClass_Target_Positive_390(void* /*self*/, const void* object) {
    auto* fields = static_cast<const DrainLifeFields*>(object);
    if (object == nullptr) return false;
    const DrainLifeTarget* target = fields->Target;
    if (target == nullptr) return false;
    return target->Level390 > 0;
}
REIMPL_REPLACE(0x14071b540, leaf_ds::DrainLifeAbilityClass_Target_Positive_390);

// 0x1405c9c80 (FighterLocomotorBehaviorClass slot 16). The object is rdx
// (rcx is unused). Clears the child's qword at +0x1e0 when it equals the
// argument r8. The original leaves the child pointer in rax; callers cannot
// use it, so the function is void.
void FighterLocomotorBehaviorClass_Clear_Child_Match(void* /*self*/, void* object, std::uintptr_t value) {
    auto* fields = static_cast<FighterFields*>(object);
    FighterChild* child = fields->Child;
    if (child->Field1E0 == value) child->Field1E0 = 0;
}
REIMPL_REPLACE(0x1405c9c80, leaf_ds::FighterLocomotorBehaviorClass_Clear_Child_Match);

// 0x140728310 (BudgetInstantiationMarshallerClass slot 6). The budget object
// is rdx (rcx is unused). When source->+0xb0 + source->+0xac is greater than
// the budget's float at +0x40, the flag byte at +0x4c is cleared. The sum is
// formed as b0 + ac, as in the original, and a NaN compare falls through to
// the skip branch, matching the jbe in the original.
void BudgetInstantiationMarshallerClass_Clear_Flag_Over_Limit(void* /*self*/, void* object) {
    auto* budget = static_cast<BudgetFields*>(object);
    float sum = budget->Source->Second + budget->Source->First;
    if (sum > budget->Limit) budget->Flag4C = 0;
}
REIMPL_REPLACE(0x140728310, leaf_ds::BudgetInstantiationMarshallerClass_Clear_Flag_Over_Limit);

// 0x1407284d0 (BudgetInstantiationMarshallerClass slot 5). Copies the
// budget's int32 at +0x1ac into the marshaller at +0x08, and sets both
// floats at +0x40 and +0x44 to the source's +0xac value.
void BudgetInstantiationMarshallerClass_Copy_Budget_Values(void* self, void* object) {
    auto* marshaller = static_cast<BudgetMarshaller*>(self);
    auto* budget = static_cast<BudgetFields*>(object);
    marshaller->Value08 = budget->Value1AC;
    float value = budget->Source->First;
    budget->Limit = value;
    budget->Current = value;
}
REIMPL_REPLACE(0x1407284d0, leaf_ds::BudgetInstantiationMarshallerClass_Copy_Budget_Values);

// 0x14046e9a0 (DynamicBitfieldConversionClass slot 1). Calls slot 4 of this
// object with (rdx, &local), then stores the 64-bit local at *r8. The
// original does not initialize the local; zero is used here because the
// slot-4 callee always writes it.
// Returns slot 4's result: rax is left untouched after the virtual call, and
// the parsers test it (declared void, perception parsing failed at startup).
std::uint64_t DynamicBitfieldConversionClass_Read_Qword(void* self, const void* text, std::uint64_t* output) {
    using Slot4 = std::uint64_t (*)(void*, const void*, std::uint64_t*);
    std::uint64_t value = 0;
    const std::uint64_t result = Vtable_Slot<Slot4>(self, 4)(self, text, &value);
    *output = value;
    return result;
}
REIMPL_REPLACE(0x14046e9a0, leaf_ds::DynamicBitfieldConversionClass_Read_Qword);

// 0x14046fe10 (DynamicBitfieldConversionClass slot 2). Calls slot 5 of this
// object with the first and second arguments untouched (rdx and r8 pass
// through), then returns rdx.
std::uintptr_t DynamicBitfieldConversionClass_Forward_Then_Return(void* self, std::uintptr_t value, std::uintptr_t extra) {
    using Slot5 = void* (*)(void*, std::uintptr_t, std::uintptr_t);
    Vtable_Slot<Slot5>(self, 5)(self, value, extra);
    return value;
}
REIMPL_REPLACE(0x14046fe10, leaf_ds::DynamicBitfieldConversionClass_Forward_Then_Return);

// 0x1406f6770 (DemolitionAbilityClass slot 13). Returns false when rdx or r8
// is null. Otherwise calls 0x14048df60 (a bool lookup of the marshal key at
// rdx, rdx+0x100 and r8); when that returns true, it tail-dispatches slot 31
// (0x1406f6860, Both_Set) and returns its result. The original leaves a
// stale rax on the null paths; false is returned here.
bool DemolitionAbilityClass_Dispatch_If_Ready(void* self, void* object, void* extra) {
    if (object == nullptr || extra == nullptr) return false;
    if (!static_cast<bool>(leaf::Named_List_Contains_Object_UB(self, object, extra))) return false;
    using Slot31 = bool (*)(void*, void*, void*);
    return Vtable_Slot<Slot31>(self, 31)(self, object, extra);
}
REIMPL_REPLACE(0x1406f6770, leaf_ds::DemolitionAbilityClass_Dispatch_If_Ready);

// 0x1406f8f70 (EnableAbilityAbilityClass slot 30). Gates on slot 5 (rdx, r8),
// then tail-calls 0x1406f8fb0 with flag 1. Returns 0 when the gate fails.
std::uint64_t EnableAbilityAbilityClass_Dispatch_Gated_Flag(void* self, void* object, std::uintptr_t extra) {
    return Enable_Ability_Dispatch(self, object, extra, std::uint64_t{1});
}
REIMPL_REPLACE(0x1406f8f70, leaf_ds::EnableAbilityAbilityClass_Dispatch_Gated_Flag);

// 0x1406f9460 (EnableAbilityAbilityClass slot 31). Same gate as slot 30, but
// the tail call passes the flag as full-width zero (xor r8d, r8d).
std::uint64_t EnableAbilityAbilityClass_Dispatch_Gated_Clear(void* self, void* object, std::uintptr_t extra) {
    return Enable_Ability_Dispatch(self, object, extra, std::uint64_t{0});
}
REIMPL_REPLACE(0x1406f9460, leaf_ds::EnableAbilityAbilityClass_Dispatch_Gated_Clear);

}  // namespace leaf_ds
