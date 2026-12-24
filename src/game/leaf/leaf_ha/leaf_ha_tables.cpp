// Leaf group ha: retry of routines that earlier groups skipped. Original names
// are unknown for all of these; each function is named for what it does. Field
// offsets come from the disassembly; owner classes are not identified.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ha/leaf_api_ha.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/statics/static_templates.hpp"

namespace leaf_ha {

// ---- 0x140373c30 -----------------------------------------------------------
// Same routine as Find_Tier_Value_BW (0x140373d30) with the tier array at
// +0xb60 instead of +0xad0. Each tier is a 24-byte vector (begin at +0, end at
// +8); each record is 0x18 bytes with the key at +8 and the value at +0x10.
// The search starts at the requested tier and walks down to the first
// nonempty one; a tier above 5 returns 0 without a search.
struct TierRecord_B60 {
    std::uint8_t Unknown00[8];
    void* Key_08;
    std::uint32_t Value_10;
    std::uint8_t Pad14[4];
};
static_assert(sizeof(TierRecord_B60) == 0x18);

struct TierVector_B60 {
    TierRecord_B60* Begin_00;
    TierRecord_B60* End_08;
    std::uint8_t Unknown10[8];
};
static_assert(sizeof(TierVector_B60) == 0x18);

struct TierOwner_B60 {
    std::uint8_t Unknown00[0xb60];
    TierVector_B60 Tiers_B60[6];
};
static_assert(offsetof(TierOwner_B60, Tiers_B60) == 0xb60);

std::uint32_t Find_Tier_Value_At_B60(void* self, std::uint32_t tier, void* key) {
    auto* owner = static_cast<TierOwner_B60*>(self);
    if (tier > 5) {
        return 0;
    }
    for (auto index = static_cast<std::int32_t>(tier); index >= 0; --index) {
        const TierVector_B60& slot = owner->Tiers_B60[index];
        const auto count = static_cast<std::size_t>(slot.End_08 - slot.Begin_00);
        if (count == 0) {
            continue;
        }
        for (std::size_t i = 0; i < count; ++i) {
            if (slot.Begin_00[i].Key_08 == key) {
                return slot.Begin_00[i].Value_10;
            }
        }
        return 0;
    }
    return 0;
}

// ---- 0x14035e510 -----------------------------------------------------------
// Original name unknown. Reads a float ratio from a two-level table: the row
// table at +0x1e0 (24-byte rows, count at +0x1e8) and the row's array of
// object pointers (count at row +0x10). The object's ratio owner at +0x158 is
// passed to leaf::Range_Fraction_Of_Global_Clamped (0x1404914e0), which the
// original tail-jumps to. Any failed check returns 0.0.
struct RatioObject_E510 {
    std::uint8_t Unknown00[0x158];
    void* Ratio_Owner_158;
};
static_assert(offsetof(RatioObject_E510, Ratio_Owner_158) == 0x158);

struct RatioRow_E510 {
    std::uint8_t Unknown00[8];
    RatioObject_E510** Items_08;
    std::int32_t Count_10;
    std::uint8_t Pad14[4];
};
static_assert(sizeof(RatioRow_E510) == 0x18);

struct RatioTable_E510 {
    std::uint8_t Unknown00[0x1e0];
    RatioRow_E510* Rows_1e0;
    std::int32_t Count_1e8;
};
static_assert(offsetof(RatioTable_E510, Rows_1e0) == 0x1e0);
static_assert(offsetof(RatioTable_E510, Count_1e8) == 0x1e8);

float Read_Table_Ratio_E510(void* self, std::int32_t row, std::int32_t column) {
    auto* owner = static_cast<RatioTable_E510*>(self);
    if (row < 0 || row >= owner->Count_1e8) {
        return 0.0f;
    }
    if (column < 0) {
        return 0.0f;
    }
    const RatioRow_E510& table_row = owner->Rows_1e0[row];
    if (column >= table_row.Count_10) {
        return 0.0f;
    }
    RatioObject_E510* object = table_row.Items_08[column];
    if (object == nullptr) {
        return 0.0f;
    }
    if (object->Ratio_Owner_158 == nullptr) {
        return 0.0f;
    }
    return leaf::Range_Fraction_Of_Global_Clamped(object->Ratio_Owner_158);
}

}  // namespace leaf_ha

namespace leaf {

// ---- 0x1402613f0 -----------------------------------------------------------
// Original name unknown. Clears a list of 0x48-byte nodes owned by the object
// at +0 (its head pointer). The head sentinel links to the first node at +0 and
// to the last node at +8. Each node's element at +0x10 is a game string that
// is tidied through 0x14001ec10 (statics::Destroy_String_Member<0x8>) before the
// node is freed with size 0x48. Afterwards the head is self-linked and the
// owner's count at +8 is zero. An empty list works because the last node is the
// head itself, so the head's own next pointer is zeroed first.
struct ClearList_Node48 {
    ClearList_Node48* Next_00;
    ClearList_Node48* Prev_08;
    std::uint8_t Element_10[0x38];
};
static_assert(sizeof(ClearList_Node48) == 0x48);

struct ClearList_Owner {
    ClearList_Node48* Head_00;
    std::uint64_t Count_08;
};
static_assert(offsetof(ClearList_Owner, Count_08) == 0x8);

void Clear_String_Node_List_48(void* self) {
    auto* owner = static_cast<ClearList_Owner*>(self);
    ClearList_Node48* head = owner->Head_00;
    head->Prev_08->Next_00 = nullptr;
    ClearList_Node48* node = head->Next_00;
    while (node != nullptr) {
        ClearList_Node48* next = node->Next_00;
        statics::Destroy_String_Member<0x8>(node->Element_10);
        reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::uintptr_t{0x48});
        node = next;
    }
    head->Next_00 = head;
    head->Prev_08 = head;
    owner->Count_08 = 0;
}

}  // namespace leaf

namespace leaf_ha {

// ---- 0x140394400 -----------------------------------------------------------
// Original name unknown. Does nothing for a null argument. Otherwise it builds
// the direction (Euler angles) from the object at +0x78 of the argument to the
// object at +0x78 of self, then sets self's position pair from it.
struct DirectionObject_394400 {
    std::uint8_t Unknown00[0x78];
    float Vector_78[3];
};
static_assert(offsetof(DirectionObject_394400, Vector_78) == 0x78);

void Set_Direction_To_Target_394400(void* self, void* target) {
    if (target == nullptr) {
        return;
    }
    alignas(16) float angles[4] = {};
    auto* from = static_cast<DirectionObject_394400*>(self);
    auto* to = static_cast<DirectionObject_394400*>(target);
    leaf::Direction_To_Euler_BV(angles, from->Vector_78, to->Vector_78);
    leaf::Set_Object_Position_Pair(self, angles);
}

}  // namespace leaf_ha

REIMPL_REPLACE(0x140373c30, leaf_ha::Find_Tier_Value_At_B60);
REIMPL_REPLACE(0x14035e510, leaf_ha::Read_Table_Ratio_E510);
REIMPL_REPLACE(0x1402613f0, leaf::Clear_String_Node_List_48);
REIMPL_REPLACE(0x140394400, leaf_ha::Set_Direction_To_Target_394400);
