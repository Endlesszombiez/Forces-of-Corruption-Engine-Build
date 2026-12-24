#pragma once
// Leaf routines in group leaf_av that other recovered code may call directly.
// Object parameters are untyped; the definitions in leaf_av.cpp cast them to
// their own partial layout structs. Original names are unknown unless noted.
#include <cstdint>

namespace leaf {

// Recursively destroys the tree of 0x28-byte nodes at self (children at +0x10
// and +0x18); frees self through operator delete when bit 0 of flags is set.
// Returns self.
void* Destroy_Node_Tree(void* self, std::uint32_t flags);  // 0x1406b0df0

// Evaluates the value tree node at node into its own 16-byte result at +0.
void Evaluate_Value_Tree(void* context, void* node);  // 0x1406b5f20

// BudgetBlockStatus factory: returns a new 0x48-byte object with `value` at
// +0x20, or null (after the original's store to address 0x20).
void* Factory_BudgetBlockStatus(std::int32_t value);  // 0x1406bcd50

// Updates the int32 at +0x18 of entries in the list at self+0x228 whose
// object id at +0x28 equals id. See leaf_av.cpp for the exact rule.
void Update_Entries_By_Id(void* self, std::int32_t id, std::uint8_t flag,
                          std::int32_t amount);  // 0x1406caf30

// Removes every occurrence of value from the pointer vector at self+0x2a0.
void Remove_All_Pointer_Occurrences(void* self, void* value);  // 0x1406cafe0

// Allocates 0xe8 bytes and passes them to 0x1406de5f0; null on failure.
void* Allocate_E8_Object_And_Init();  // 0x1406dee50

// HeroClashInterface constructor with two qword arguments.
void* Construct_HeroClashInterface_Pair(void* self, std::uintptr_t first,
                                        std::uintptr_t second);  // 0x1407247c0

// HeroClashInterface reset; returns 0 (rax is zero at the original's return).
std::uint64_t Clear_HeroClashInterface(void* self);  // 0x1407247e0

// TacticalUnitAITargetLocation constructor.
void* Construct_TacticalUnitAITargetLocation(void* self, std::uintptr_t arg);  // 0x140724b90

// TacticalRegionAITargetLocation constructor.
void* Construct_TacticalRegionAITargetLocation(void* self, std::uintptr_t arg);  // 0x140725310

// LandUnitsBlockStatus constructor (base_arg is passed to the base constructor).
void* Construct_LandUnitsBlockStatus(void* self, std::uintptr_t base_arg);  // 0x14072bf90

// SpaceReinforceBlockStatus constructor (base_arg is passed to the base constructor).
void* Construct_SpaceReinforceBlockStatus(void* self, std::uintptr_t base_arg);  // 0x140722d50

// ProduceForceBlockStatus constructor (base_arg is passed to the base constructor).
void* Construct_ProduceForceBlockStatus(void* self, std::uintptr_t base_arg);  // 0x1406c6500

// TacticalObjectPerceptualEvaluatorClass constructor (owner is passed to the
// GameObjectPerceptualEvaluator base constructor).
void* Construct_TacticalObjectPerceptualEvaluator(void* self, void* owner);  // 0x140730580

}  // namespace leaf
