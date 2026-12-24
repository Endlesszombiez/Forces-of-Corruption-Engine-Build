#include "game/foundation/hardpoint_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group hb: retries of routines skipped by earlier groups. Original names
// are unknown for all of them; the names here describe what each routine does.
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"

// ---- 0x1404c5580 -----------------------------------------------------------
// Same walk as 0x1404c5620 (leaf_ay): for each record in the global array
// (count at 0x140a2bb88, pointers at 0x140a2bb80) with a non-empty name, "None"
// clears the qword at +0x20, otherwise +0x20 becomes the result of 0x1403303d0
// called with the global at 0x140a172d0 and the record. The record layout is
// the game's string: inline text or heap pointer at +0, size at +0x10,
// capacity at +0x18.
namespace {

struct NamedRecordHB {
    union {
        char Inline_0[16];
        char* Heap_0;
    };
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
    std::uint64_t Value_20;
};
static_assert(offsetof(NamedRecordHB, Size_10) == 0x10);
static_assert(offsetof(NamedRecordHB, Capacity_18) == 0x18);
static_assert(offsetof(NamedRecordHB, Value_20) == 0x20);

}  // namespace

void Resolve_Named_Records_1403303d0() {
    foundation::Resolve_Primary_Faction_References();
}
REIMPL_REPLACE(0x1404c5580, Resolve_Named_Records_1403303d0);

// ---- 0x1404ed640 / 0x1404ed740 ---------------------------------------------
// Ranked object selection (siblings 0x14037a4c0 and 0x14037a5c0 in leaf_cq,
// which use the list at +0x20/+0x28; these use +0x10/+0x18). The rank search
// is 0x1402c7bb0 (first hit) for the minimum variant and 0x1402c8480 (last hit)
// for the maximum variant, both on the global at 0x140b15800 with the entry's
// 64-bit mask at +0x1648. Writes -1 to both out pointers first; on success it
// writes the best rank and priority and returns the object.
namespace {

struct RankedSubobjectHB {
    std::uint8_t Pad_0[0x1648];
    std::uint64_t Mask_1648;
    std::uint8_t Pad_1650[0x1660 - 0x1650];
    std::int32_t Priority_1660;
};
static_assert(offsetof(RankedSubobjectHB, Mask_1648) == 0x1648);
static_assert(offsetof(RankedSubobjectHB, Priority_1660) == 0x1660);

struct RankedEntryHB {
    std::uint8_t Pad_0[0x298];
    RankedSubobjectHB* Sub_298;
};
static_assert(offsetof(RankedEntryHB, Sub_298) == 0x298);

struct RankedListOwnerHB {
    std::uint8_t Pad_0[0x10];
    RankedEntryHB** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(RankedListOwnerHB, Items_10) == 0x10);
static_assert(offsetof(RankedListOwnerHB, Count_18) == 0x18);

template <bool kLast>
void* Select_Ranked_Object_HB(void* self, std::int32_t* rank_out, std::int32_t* priority_out) {
    auto* owner = static_cast<RankedListOwnerHB*>(self);
    *rank_out = -1;
    *priority_out = -1;
    if (owner->Count_18 == 0) {
        return nullptr;
    }
    std::int32_t best_rank = -1;
    std::int32_t best_priority = -1;
    RankedEntryHB* best = nullptr;
    for (std::int32_t i = 0; i < owner->Count_18; ++i) {
        RankedEntryHB* object = owner->Items_10[i];
        RankedSubobjectHB* sub = object->Sub_298;
        if (sub->Mask_1648 == 0) {
            continue;
        }
        const std::int32_t hit =
            kLast ? leaf::Find_Last_Mask_Hit(engine::config::Game_Constants_Field<void,0x0>(), sub->Mask_1648)
                  : leaf::Find_First_Mask_Hit(engine::config::Game_Constants_Field<void,0x0>(), sub->Mask_1648);
        if (hit < 0) {
            continue;
        }
        // A better rank takes the object and priority. An equal or worse rank
        // takes them only when the priority is better; the best rank then stays
        // at the earlier value (deliberate in the original).
        bool take = false;
        if (best_rank == -1 || hit < best_rank) {
            best_rank = hit;
            take = true;
        } else if (best_priority == -1 || sub->Priority_1660 < best_priority) {
            take = true;
        }
        if (take) {
            best = object;
            best_priority = sub->Priority_1660;
        }
    }
    if (best) {
        *rank_out = best_rank;
        *priority_out = best_priority;
    }
    return best;
}

}  // namespace

void* Select_Minimum_Ranked_Object_HB(void* self, std::int32_t* rank, std::int32_t* priority) {
    return Select_Ranked_Object_HB<false>(self, rank, priority);
}
REIMPL_REPLACE(0x1404ed640, Select_Minimum_Ranked_Object_HB);

void* Select_Maximum_Ranked_Object_HB(void* self, std::int32_t* rank, std::int32_t* priority) {
    return Select_Ranked_Object_HB<true>(self, rank, priority);
}
REIMPL_REPLACE(0x1404ed740, Select_Maximum_Ranked_Object_HB);

// ---- 0x1403fe0a0 -----------------------------------------------------------
// Appends a 0x28-byte node to the list owned by [[self+0x28]+0xb8]. The node
// holds (int32)(trunc(g * scale + 0.5) + child) where g is the int32 at
// 0x140b0a340 and child is the int32 at +0x10 of the child that
// leaf::Find_Child_By_Id returns for the global at 0x140b153e0 and id 0;
// then the child value, the payload pointer and two int32 values. The list
// holds 0x666666666666666 elements at most; a full list reports "list too
// long" through 0x1407408dc (which does not return).
namespace {

struct ScaledNodeHB {
    ScaledNodeHB* Next_0;
    ScaledNodeHB* Prev_8;
    std::int32_t Sum_10;
    std::int32_t Child_14;
    void* Payload_18;
    std::int32_t Extra_20;
    std::int32_t Extra_24;
};
static_assert(sizeof(ScaledNodeHB) == 0x28);

struct ScaledListOwnerHB {
    std::uint8_t Pad_0[0x240];
    ScaledNodeHB* Head_240;
    std::uint64_t Size_248;
};
static_assert(offsetof(ScaledListOwnerHB, Head_240) == 0x240);
static_assert(offsetof(ScaledListOwnerHB, Size_248) == 0x248);

struct ScaledHolderHB {
    std::uint8_t Pad_0[0xb8];
    ScaledListOwnerHB* Owner_b8;
};
static_assert(offsetof(ScaledHolderHB, Owner_b8) == 0xb8);

struct ScaledSelfHB {
    std::uint8_t Pad_0[0x28];
    ScaledHolderHB* Holder_28;
};
static_assert(offsetof(ScaledSelfHB, Holder_28) == 0x28);

struct ChildValueHB {
    std::uint8_t Pad_0[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(ChildValueHB, Value_10) == 0x10);

// cvttss2si with the x64 "integer indefinite" result for NaN and out-of-range.
std::int64_t Truncate_Float_To_Int64_HB(float value) {
    constexpr float kLow = -9223372036854775808.0f;
    constexpr float kHigh = 9223372036854775808.0f;
    if (!(value >= kLow && value < kHigh)) {
        return std::numeric_limits<std::int64_t>::min();
    }
    return static_cast<std::int64_t>(value);
}

}  // namespace

void Append_Scaled_Node_HB(void* self, float scale, void* payload, std::int32_t extra_20,
                           std::int32_t extra_24) {
    // comiss 0 vs scale, ja: a negative scale returns before anything happens.
    if (0.0f > scale) {
        return;
    }
    auto* source = static_cast<ScaledSelfHB*>(self);
    ScaledHolderHB* holder = source->Holder_28;
    if (!holder) {
        return;
    }
    ScaledListOwnerHB* owner = holder->Owner_b8;
    if (!owner) {
        return;
    }
    auto* child = static_cast<ChildValueHB*>(
        leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    if (!child) {
        return;
    }
    const std::int32_t child_value = child->Value_10;
    const float scaled =
        static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * scale + 0.5f;
    const std::int32_t truncated =
        static_cast<std::int32_t>(Truncate_Float_To_Int64_HB(scaled));
    const std::int32_t sum = static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) +
                                                       static_cast<std::uint32_t>(child_value));

    ScaledNodeHB* head = owner->Head_240;
    if (owner->Size_248 == 0x666666666666666ULL) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x1408182b0));  // "list too long"
        return;
    }
    auto* node = static_cast<ScaledNodeHB*>(
        reimpl::call<void*>(0x140769c58, std::uint64_t{0x28}));
    node->Sum_10 = sum;
    node->Child_14 = child_value;
    node->Payload_18 = payload;
    node->Extra_20 = extra_20;
    node->Extra_24 = extra_24;
    ++owner->Size_248;
    // Insert before the sentinel (push_back of a std::list).
    ScaledNodeHB* tail = head->Prev_8;
    node->Next_0 = head;
    node->Prev_8 = tail;
    head->Prev_8 = node;
    tail->Next_0 = node;
}
REIMPL_REPLACE(0x1403fe0a0, Append_Scaled_Node_HB);

// ---- 0x1404737c0 -----------------------------------------------------------
// Walks the std::set at self+0x28 (MSVC tree: left 0, parent 8, right 0x10,
// isnil 0x19, element 0x28) in order. For each element: Resolve_Name_Unless_None
// (0x1404c4ec0) on the slots at +0x208, +0x218 and +0x438; when the string at
// +0x410 is non-empty (size at +0x420), +0x430 becomes the result of
// Find_Name_Record_String_BX (0x140407c00) on the global at 0x140b2f020.
// The successor step is the MSVC tree increment as the original inlines it.
namespace {

struct SetNodeHB {
    SetNodeHB* Left_0;
    SetNodeHB* Parent_8;
    SetNodeHB* Right_10;
    std::uint8_t Pad_18;
    std::uint8_t IsNil_19;
    std::uint8_t Pad_1a[0x28 - 0x1a];
    struct ElementHB* Element_28;
};
static_assert(offsetof(SetNodeHB, Right_10) == 0x10);
static_assert(offsetof(SetNodeHB, IsNil_19) == 0x19);
static_assert(offsetof(SetNodeHB, Element_28) == 0x28);

struct SetOwnerHB {
    std::uint8_t Pad_0[0x28];
    SetNodeHB* Head_28;
};
static_assert(offsetof(SetOwnerHB, Head_28) == 0x28);

struct ElementHB {
    std::uint8_t Pad_0[0x208];
    std::uint8_t Slot_208[0x10];
    std::uint8_t Slot_218[0x10];
    std::uint8_t Pad_228[0x410 - 0x228];
    std::uint8_t Name_410[0x10];
    std::uint64_t NameSize_420;
    std::uint8_t Pad_428[8];
    void* Record_430;
    std::uint8_t Slot_438[0x10];
};
static_assert(offsetof(ElementHB, Slot_208) == 0x208);
static_assert(offsetof(ElementHB, Slot_218) == 0x218);
static_assert(offsetof(ElementHB, Name_410) == 0x410);
static_assert(offsetof(ElementHB, NameSize_420) == 0x420);
static_assert(offsetof(ElementHB, Record_430) == 0x430);
static_assert(offsetof(ElementHB, Slot_438) == 0x438);

SetNodeHB* Tree_Successor_HB(SetNodeHB* node) {
    SetNodeHB* right = node->Right_10;
    if (!right->IsNil_19) {
        SetNodeHB* result = right;
        SetNodeHB* cur = right->Left_0;
        if (!cur->IsNil_19) {
            do {
                SetNodeHB* next = cur->Left_0;
                result = cur;
                cur = next;
            } while (!cur->IsNil_19);
        }
        return result;
    }
    SetNodeHB* up = node->Parent_8;
    if (up->IsNil_19 || node != up->Right_10) {
        return up;
    }
    for (;;) {
        // Here child == up->Right_10 holds.
        SetNodeHB* child = up;
        up = up->Parent_8;
        if (up->IsNil_19 || child != up->Right_10) {
            return up;
        }
    }
}

}  // namespace

void Resolve_Name_Set_Elements_HB(void* self) {
    auto* owner = static_cast<SetOwnerHB*>(self);
    SetNodeHB* head = owner->Head_28;
    SetNodeHB* node = head->Left_0;
    while (node != head) {
        ElementHB* element = node->Element_28;
        if(!element){node=Tree_Successor_HB(node);continue;}
        leaf::Resolve_Name_Unless_None(element->Slot_208);
        leaf::Resolve_Name_Unless_None(element->Slot_218);
        leaf::Resolve_Name_Unless_None(element->Slot_438);
        if (element->NameSize_420 != 0) {
            element->Record_430 = leaf::Find_Name_Record_String_BX(
                foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(element->Name_410));
        }
        node = Tree_Successor_HB(node);
    }
}
REIMPL_REPLACE(0x1404737c0, Resolve_Name_Set_Elements_HB);

namespace engine::resources {void Refresh_Hardpoint_References(void* p){::Resolve_Name_Set_Elements_HB(p);}}
