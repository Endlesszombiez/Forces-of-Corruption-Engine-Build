#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/produce_force_status.hpp"
#include "game/lua/script/formation_status.hpp"
#include "game/foundation/memory.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
// Leaf group av: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly (STL copy and list helpers, factories whose
// virtual calls have unconfirmed signatures, a tail-jump destructor, and a
// callback passed by address) are listed in the group report, not written here.
#include "game/foundation/byte_memory.hpp"
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/ai/target_location_reference.hpp"
#include "game/ai/region_target.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/leaf/leaf_qg/leaf_api_qg.hpp"

namespace leaf {
namespace {

// ---- layouts ----------------------------------------------------------------

// 0x28-byte node with two child pointers at +0x10 and +0x18.
struct TreeNode {
    std::uint8_t Pad0[0x10];
    void* Left_10;
    void* Right_18;
    std::uint8_t Pad20[0x8];
};
static_assert(sizeof(TreeNode) == 0x28);
static_assert(offsetof(TreeNode, Left_10) == 0x10);
static_assert(offsetof(TreeNode, Right_18) == 0x18);

// A 16-byte value stored as two qwords.
struct Value16 {
    std::uint64_t Low_0;
    std::uint64_t High_8;
};
static_assert(sizeof(Value16) == 16);

// Node of a binary value tree: its own 16-byte result at +0, two children at
// +0x10 and +0x18, and a leaf source pointer at +0x20.
struct ValueTreeNode {
    Value16 Result_0;
    void* Left_10;
    void* Right_18;
    void* Leaf_20;
};
static_assert(offsetof(ValueTreeNode, Left_10) == 0x10);
static_assert(offsetof(ValueTreeNode, Right_18) == 0x18);
static_assert(offsetof(ValueTreeNode, Leaf_20) == 0x20);

// Leaf source whose 16-byte value sits at +0x28.
struct ValueLeaf {
    std::uint8_t Pad0[0x28];
    Value16 Value_28;
};
static_assert(offsetof(ValueLeaf, Value_28) == 0x28);

// List node: next pointer, object pointer at +0x10, int32 value at +0x18.
struct EntryNode {
    EntryNode* Next_0;
    std::uint8_t Pad8[0x8];
    void* Object_10;
    std::int32_t Value_18;
    std::uint8_t Pad1c[0x4];
};
static_assert(offsetof(EntryNode, Object_10) == 0x10);
static_assert(offsetof(EntryNode, Value_18) == 0x18);

// Owner with a linked list of entries at +0x228 (sentinel pointer).
struct EntryListOwner {
    std::uint8_t Pad0[0x228];
    EntryNode* Head_228;
};
static_assert(offsetof(EntryListOwner, Head_228) == 0x228);

// Object whose int32 at +0x28 is the id that the entry list is keyed on.
struct KeyedObject {
    std::uint8_t Pad0[0x28];
    std::int32_t Id_28;
};
static_assert(offsetof(KeyedObject, Id_28) == 0x28);

// Owner with a vector of pointers: begin at +0x2a0, end at +0x2a8.
struct PointerVectorOwner {
    std::uint8_t Pad0[0x2a0];
    void** Begin_2a0;
    void** End_2a8;
};
static_assert(offsetof(PointerVectorOwner, Begin_2a0) == 0x2a0);
static_assert(offsetof(PointerVectorOwner, End_2a8) == 0x2a8);

// 0x48-byte BudgetBlockStatus with an int at +0x20, a byte at +0x30 and an int at +0x40.
struct BudgetBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x18];
    std::int32_t Int_20;
    std::uint8_t Pad24[0xc];
    std::uint8_t Byte_30;
    std::uint8_t Pad31[0x7];
    std::uint64_t Zero_38;
    std::int32_t Int_40;
    std::uint8_t Pad44[0x4];
};
static_assert(sizeof(BudgetBlockStatus) == 0x48);
static_assert(offsetof(BudgetBlockStatus, Int_20) == 0x20);
static_assert(offsetof(BudgetBlockStatus, Byte_30) == 0x30);
static_assert(offsetof(BudgetBlockStatus, Zero_38) == 0x38);
static_assert(offsetof(BudgetBlockStatus, Int_40) == 0x40);

// HeroClashInterface: vtable, second argument at +8, first argument at +0x10.
struct HeroClashInterface {
    void* Vtable_00;
    std::uintptr_t Second_08;
    std::uintptr_t First_10;
};
static_assert(offsetof(HeroClashInterface, Second_08) == 0x8);
static_assert(offsetof(HeroClashInterface, First_10) == 0x10);

// TacticalUnitAITargetLocation: primary vtable at +0, secondary at +0x18.
struct TacticalUnitAITargetLocation {
    void* Vtable_00;
    std::int32_t Int_08;
    std::uintptr_t Arg_10;
    void* Vtable_18;
    std::uint64_t Zero_20;
    std::uint64_t Zero_28;
    std::int32_t Limit_30;
    std::int32_t Minus_34;
};
static_assert(offsetof(TacticalUnitAITargetLocation, Arg_10) == 0x10);
static_assert(offsetof(TacticalUnitAITargetLocation, Vtable_18) == 0x18);
static_assert(offsetof(TacticalUnitAITargetLocation, Limit_30) == 0x30);
static_assert(offsetof(TacticalUnitAITargetLocation, Minus_34) == 0x34);

// TacticalRegionAITargetLocation.
struct TacticalRegionAITargetLocation {
    void* Vtable_00;
    std::int32_t Int_08;
    std::uintptr_t Arg_10;
    std::int32_t Int_18;
    std::uint8_t Pad1c[0xc];
    std::uint64_t Zero_28;
    std::uint64_t Zero_30;
};
static_assert(offsetof(TacticalRegionAITargetLocation, Arg_10) == 0x10);
static_assert(offsetof(TacticalRegionAITargetLocation, Int_18) == 0x18);
static_assert(offsetof(TacticalRegionAITargetLocation, Zero_28) == 0x28);
static_assert(offsetof(TacticalRegionAITargetLocation, Zero_30) == 0x30);

// SpaceReinforceBlockStatus: vtables at +0 and +0x30, zeros, -1 ints at +0x74 and +0x80.
struct SpaceReinforceBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x28];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
    std::uint64_t Zero_60;
    std::uint8_t Pad68[0x0c];
    std::int32_t Minus1_74;
    std::uint64_t Zero_78;
    std::int32_t Minus1_80;
    std::uint8_t Flag_84;
};
static_assert(offsetof(SpaceReinforceBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(SpaceReinforceBlockStatus, Zero_38) == 0x38);
static_assert(offsetof(SpaceReinforceBlockStatus, Zero_60) == 0x60);
static_assert(offsetof(SpaceReinforceBlockStatus, Minus1_74) == 0x74);
static_assert(offsetof(SpaceReinforceBlockStatus, Zero_78) == 0x78);
static_assert(offsetof(SpaceReinforceBlockStatus, Minus1_80) == 0x80);
static_assert(offsetof(SpaceReinforceBlockStatus, Flag_84) == 0x84);

// ProduceForceBlockStatus: vtables at +0 and +0x30, zeros at +0x38..+0x50.
struct ProduceForceBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x28];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
};
static_assert(offsetof(ProduceForceBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(ProduceForceBlockStatus, Zero_50) == 0x50);

// TacticalObjectPerceptualEvaluatorClass: vtables at +0, +0x18, +0x88, zeros at +0xa8 and +0xb0.
struct TacticalObjectPerceptualEvaluator {
    void* Vtable_00;
    std::uint8_t Pad08[0x10];
    void* Vtable_18;
    std::uint8_t Pad20[0x68];
    void* Vtable_88;
    std::uint8_t Pad90[0x18];
    void* Zero_a8;
    void* Zero_b0;
};
static_assert(offsetof(TacticalObjectPerceptualEvaluator, Vtable_18) == 0x18);
static_assert(offsetof(TacticalObjectPerceptualEvaluator, Vtable_88) == 0x88);
static_assert(offsetof(TacticalObjectPerceptualEvaluator, Zero_a8) == 0xa8);
static_assert(offsetof(TacticalObjectPerceptualEvaluator, Zero_b0) == 0xb0);

}  // namespace

// ---- 0x1406b0df0 ------------------------------------------------------------
// Original name unknown. Destroys a tree of 0x28-byte nodes recursively
// (children at +0x10 and +0x18), and frees the node itself through the sized
// operator delete 0x140769c94 when bit 0 of flags is set. Returns self.
void* Destroy_Node_Tree(void* self, std::uint32_t flags) {
    auto* node = static_cast<TreeNode*>(self);
    if (node->Left_10 != nullptr) {
        Destroy_Node_Tree(node->Left_10, 1);
    }
    if (node->Right_18 != nullptr) {
        Destroy_Node_Tree(node->Right_18, 1);
    }
    if ((flags & 1) != 0) {
        foundation::Deallocate_Sized(self,0x28);
    }
    return self;
}

// ---- 0x1406b5f20 ------------------------------------------------------------
// Original name unknown. Evaluates a binary value tree. A node with a leaf
// source at +0x20 copies that source's 16-byte value at +0x28 into its own
// +0. Otherwise both children are evaluated recursively, and the combined
// result of 0x1406b0c90 (given the two child pointers) is copied into +0.
// The context argument is passed through unchanged to the recursive calls.
void Evaluate_Value_Tree(void* context, void* node_ptr) {
    auto* node = static_cast<ValueTreeNode*>(node_ptr);
    if (node->Leaf_20 != nullptr) {
        auto* leaf_source = static_cast<ValueLeaf*>(node->Leaf_20);
        node->Result_0 = leaf_source->Value_28;
        return;
    }
    Evaluate_Value_Tree(context, node->Left_10);
    Evaluate_Value_Tree(context, node->Right_18);
    Value16 local{};
    auto* combined = reinterpret_cast<Value16*>(leaf::Union_Positive_Rectangles_CA(reinterpret_cast<float*>(&local), reinterpret_cast<const float*>(node->Left_10), reinterpret_cast<const float*>(node->Right_18)));
    node->Result_0 = *combined;
}

// ---- 0x1406bcd50 ------------------------------------------------------------
// Original name: BudgetBlockStatus factory. Allocates 0x48 bytes through
// operator new 0x140769c58, runs the BlockingStatus base constructor
// 0x1407d8d80, sets the vtable, clears the byte at +0x30 and the fields at
// +0x38 and +0x40, and stores `value` at +0x20. When the allocation fails the
// original stores `value` through the null result pointer (rax + 0x20 with
// rax = 0), i.e. to address 0x20; that is reproduced below.
void* Factory_BudgetBlockStatus(std::int32_t value) {return engine::lua::New_Budget_Status(value);}

// ---- 0x1406caf30 ------------------------------------------------------------
// Original name unknown. Walks the entry list at this+0x228. For each entry
// whose object has id at +0x28 equal to `id`, the entry's int32 at +0x18 is
// replaced by `amount` (negated when flag is 0) if the stored value is nonzero
// and its magnitude is at most `amount`; otherwise when amount is -1 it is set
// to -1. Entries with other ids are left alone.
void Update_Entries_By_Id(void* self, std::int32_t id, std::uint8_t flag, std::int32_t amount) {
    auto* owner = static_cast<EntryListOwner*>(self);
    EntryNode* head = owner->Head_228;
    EntryNode* node = head->Next_0;
    if (node == head) {
        return;
    }
    do {
        auto* object = static_cast<KeyedObject*>(node->Object_10);
        if (object->Id_28 == id) {
            const std::int32_t value = node->Value_18;
            // Unsigned negation avoids signed overflow for INT_MIN; the
            // original compares with signed jumps (jge/jl).
            const std::int32_t magnitude =
                static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(value));
            const bool in_range = (value < 0 && magnitude <= amount) ||
                                  (0 < value && value <= amount);
            if (in_range) {
                node->Value_18 = (flag == 0) ? static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(amount))
                                             : amount;
            } else if (amount == -1) {
                node->Value_18 = -1;
            }
        }
        node = node->Next_0;
    } while (node != owner->Head_228);
}

// ---- 0x1406cafe0 ------------------------------------------------------------
// Original name unknown. Removes every occurrence of `value` from the vector
// of pointers at +0x2a0 (begin) and +0x2a8 (end). Each removal shifts the tail
// down with memmove 0x14076bd80 and then rechecks the same index. The index is
// a 32-bit register in the original.
void Remove_All_Pointer_Occurrences(void* self, void* value) {
    auto* owner = static_cast<PointerVectorOwner*>(self);
    // Element count: (end - begin) bytes, arithmetic shift right by 3 (sar).
    const auto count = [owner]() -> std::intptr_t {
        return (reinterpret_cast<std::intptr_t>(owner->End_2a8) -
                reinterpret_cast<std::intptr_t>(owner->Begin_2a0)) >> 3;
    };
    if (count() == 0) {
        return;
    }
    std::uint32_t index = 0;
    do {
        void** slot = owner->Begin_2a0 + index;
        if (*slot == value) {
            void** next = slot + 1;
            const auto tail_bytes = static_cast<std::uint64_t>(
                reinterpret_cast<std::uintptr_t>(owner->End_2a8) -
                reinterpret_cast<std::uintptr_t>(next));
            foundation::Move_Bytes( slot, next, tail_bytes);
            owner->End_2a8 = reinterpret_cast<void**>(
                reinterpret_cast<std::uintptr_t>(owner->End_2a8) - 8);
            index = index - 1;  // dec ebx: the same index is checked again
        }
        index = index + 1;  // inc ebx
    } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count()));
}

// ---- 0x1406dee50 ------------------------------------------------------------
// Original name unknown. Allocates 0xe8 bytes through operator new 0x140769c58
// and passes the object to 0x1406de5f0. Returns that call's result, or null
// when the allocation or the call returns null.
void* Allocate_E8_Object_And_Init() {
    void* object = reimpl::call<void*>(0x140769c58, std::uint64_t{0xe8});
    if (object != nullptr) {
        void* result = static_cast<void*>(leaf::Construct_HintPerceptualEvaluatorClass_QG(object));
        if (result != nullptr) {
            return result;
        }
    }
    return nullptr;
}

// ---- 0x1407247c0 ------------------------------------------------------------
// HeroClashInterface constructor with two arguments: the second (r8) is stored
// at +8, the first (rdx) at +0x10. Returns self.
void* Construct_HeroClashInterface_Pair(void* self, std::uintptr_t first, std::uintptr_t second) {
    auto* object = static_cast<HeroClashInterface*>(self);
    reimpl::use_original_vtable(self, 0x1408ce458);
    object->Second_08 = second;
    object->First_10 = first;
    return self;
}

// ---- 0x1407247e0 ------------------------------------------------------------
// HeroClashInterface reset: sets the vtable and clears the two fields at +8
// and +0x10. The original leaves rax zero, so the return is 0.
std::uint64_t Clear_HeroClashInterface(void* self) {
    auto* object = static_cast<HeroClashInterface*>(self);
    reimpl::use_original_vtable(self, 0x1408ce458);
    object->Second_08 = 0;
    object->First_10 = 0;
    return 0;
}

// ---- 0x140724b90 ------------------------------------------------------------
// TacticalUnitAITargetLocation constructor (primary vtable 0x1408ce4a0, second
// vtable 0x1408ce520 at +0x18). Stores `arg` at +0x10 and clears +8, +0x20 and
// +0x28, then sets +0x30 to 0x3fffff and +0x34 to -1. Returns self.
void* Construct_TacticalUnitAITargetLocation(void* self, std::uintptr_t arg) {
    return engine::ai::Construct_Target_Location_Reference(self,reinterpret_cast<void*>(arg));
}

// ---- 0x140725310 ------------------------------------------------------------
// TacticalRegionAITargetLocation constructor (vtable 0x1408ce548). Stores `arg`
// at +0x10, clears +8, +0x28 and +0x30, and sets +0x18 to -1. Returns self.
void* Construct_TacticalRegionAITargetLocation(void* self, std::uintptr_t arg) {
    return engine::ai::Construct_Region_Target(self,reinterpret_cast<void*>(arg));
}

// ---- 0x14072bf90 ------------------------------------------------------------
// LandUnitsBlockStatus constructor. Runs the BlockingStatus base constructor
// 0x1407d8d80 first (it does not read rdx; the entry value used to be
// passed on), then sets vtables 0x1408ce700 (+0) and 0x1408ce7b0 (+0x30) and
// clears +0x38 through +0x58. Returns self.
void* Construct_LandUnitsBlockStatus(void* self, std::uintptr_t /*rdx: unused, the base constructor clears it*/) {
    return engine::lua::Construct_Land_Units_Status(self);
}

// ---- 0x140722d50 ------------------------------------------------------------
// SpaceReinforceBlockStatus constructor. Runs the BlockingStatus base
// constructor 0x1407d8d80 first (rdx passed on as in 0x14072bf90), then sets
// vtables 0x1408ce108 (+0) and 0x1408ce1b8 (+0x30), clears +0x38..+0x60 and
// +0x78, sets the ints at +0x74 and +0x80 to -1 and the byte at +0x84 to 1.
void* Construct_SpaceReinforceBlockStatus(void* self, std::uintptr_t /*rdx: unused, the base constructor clears it*/) {
    return engine::lua::Construct_Space_Reinforcement_Status(self);
}

// ---- 0x1406c6500 ------------------------------------------------------------
// ProduceForceBlockStatus constructor. Runs the BlockingStatus base constructor
// 0x1407d8d80 first (rdx passed on), then sets vtables 0x1408bf490 (+0) and
// 0x1408bf540 (+0x30) and clears +0x38 through +0x50. Returns self.
void* Construct_ProduceForceBlockStatus(void* self, std::uintptr_t /*rdx: unused, the base constructor clears it*/) {
    return engine::lua::Construct_Produce_Force_Status(self);
}

// ---- 0x140730580 ------------------------------------------------------------
// TacticalObjectPerceptualEvaluatorClass constructor. Runs the
// GameObjectPerceptualEvaluator constructor 0x1406d7e50 first with the owner
// argument (rdx is passed through as in the original), then sets vtables
// 0x1408ce968 (+0), 0x1408ce9c8 (+0x18) and 0x1408ce9e0 (+0x88), and clears
// +0xa8 and +0xb0. Returns self.
void* Construct_TacticalObjectPerceptualEvaluator(void* self, void* owner) {
    static_cast<void*>(leaf::Construct_GameObjectPerceptualEvaluator(self, owner));
    auto* object = static_cast<TacticalObjectPerceptualEvaluator*>(self);
    engine::ai::Install_Tactical_Object_Evaluator_Tables(self);
    object->Zero_a8 = nullptr;
    object->Zero_b0 = nullptr;
    return self;
}

}  // namespace leaf

REIMPL_REPLACE(0x1406b0df0, leaf::Destroy_Node_Tree);
REIMPL_REPLACE(0x1406b5f20, leaf::Evaluate_Value_Tree);
REIMPL_REPLACE(0x1406bcd50, leaf::Factory_BudgetBlockStatus);
REIMPL_REPLACE(0x1406caf30, leaf::Update_Entries_By_Id);
REIMPL_REPLACE(0x1406cafe0, leaf::Remove_All_Pointer_Occurrences);
REIMPL_REPLACE(0x1406dee50, leaf::Allocate_E8_Object_And_Init);
REIMPL_REPLACE(0x1407247c0, leaf::Construct_HeroClashInterface_Pair);
REIMPL_REPLACE(0x1407247e0, leaf::Clear_HeroClashInterface);
// 724b90 registration is owned by the native TargetLocation reference.
REIMPL_REPLACE(0x14072bf90, leaf::Construct_LandUnitsBlockStatus);
REIMPL_REPLACE(0x140722d50, leaf::Construct_SpaceReinforceBlockStatus);
REIMPL_REPLACE(0x1406c6500, leaf::Construct_ProduceForceBlockStatus);
REIMPL_REPLACE(0x140730580, leaf::Construct_TacticalObjectPerceptualEvaluator);
