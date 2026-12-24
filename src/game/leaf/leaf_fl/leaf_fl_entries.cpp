// Leaf group fl: entry-list lookups. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_fl/leaf_api_fl.hpp"
#include <bit>
#include "game/leaf/leaf_fm/leaf_api_fm.hpp"
#include "game/leaf/leaf_hm/leaf_api_hm.hpp"
#include "game/leaf/leaf_api.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"

namespace leaf_fl {
namespace {

// Intrusive list node: next at +0, prev at +8, element pointer at +0x10.
struct ListNode {
    ListNode* Next_00;
    ListNode* Prev_08;
    void* Value_10;
};
static_assert(offsetof(ListNode, Value_10) == 0x10);

// Owner whose list has a sentinel head at +0x90 and a count at +0x98 (only
// its nonzero-ness is tested). Original class name unknown.
struct EntryListOwner {
    std::uint8_t Unknown00[0x90];
    ListNode* Head_90;
    std::uintptr_t Count_98;
};
static_assert(offsetof(EntryListOwner, Head_90) == 0x90);
static_assert(offsetof(EntryListOwner, Count_98) == 0x98);

// List element: int32 id at +0, flag byte at +0xe0 (nonzero = skipped by the
// id lookups). Original class name unknown.
struct ListEntry {
    std::int32_t Id_00;
    std::uint8_t Unknown04[0xdc];
    std::uint8_t Flag_E0;
};
static_assert(offsetof(ListEntry, Id_00) == 0x00);
static_assert(offsetof(ListEntry, Flag_E0) == 0xe0);

// Walks the list from the first node. The loop shared by 0x1401c0f80,
// 0x1401c12c0 and 0x1401c4670 tests the flag byte first and the id second, and
// returns the first element with flag clear and id equal to id, or null. An
// empty list (count zero) returns null without touching the head.
ListEntry* Find_Unflagged_Entry(void* self, std::int32_t id) {
    auto* owner = static_cast<EntryListOwner*>(self);
    if (owner->Count_98 == 0) {
        return nullptr;
    }
    ListNode* head = owner->Head_90;
    for (ListNode* node = head->Next_00; node != head; node = node->Next_00) {
        auto* entry = static_cast<ListEntry*>(node->Value_10);
        if (entry->Flag_E0 == 0 && entry->Id_00 == id) {
            return entry;
        }
    }
    return nullptr;
}

// ---- 0x1401c0c70 -----------------------------------------------------------
// Original name unknown. Returns true as soon as the predicate 0x1401e31b0,
// called with each element pointer in list order, returns true. Returns false
// when the count is zero or no element matches.
bool Any_Entry_Satisfies_Predicate(void* self) {
    auto* owner = static_cast<EntryListOwner*>(self);
    if (owner->Count_98 == 0) {
        return false;
    }
    ListNode* head = owner->Head_90;
    for (ListNode* node = head->Next_00; node != head; node = node->Next_00) {
        if (leaf::State_Matches_Unit_Value(node->Value_10)) {
            return true;
        }
    }
    return false;
}

// ---- 0x1401c0f80 -----------------------------------------------------------
// Original name unknown. Finds the first unflagged element with id edx and, if
// there is one, tail-jumps to 0x1401e1cd0(element, id). The callee's rax is
// not a result this routine can preserve (the not-found path leaves whatever
// the list walk left in rax), so the routine returns nothing.
void Forward_Unflagged_Entry(void* self, std::int32_t id) {
    ListEntry* entry = Find_Unflagged_Entry(self, id);
    if (entry != nullptr) {
        leaf::Notify_List_Payloads_QX(entry, static_cast<std::uint32_t>(id), 0, 0);  // r8/r9 undefined at the tail jump
    }
}

// ---- 0x1401c12c0 -----------------------------------------------------------
// Original name unknown. Finds the first unflagged element with id edx, then
// calls leaf::Find_Entry_By_Name(element, key) (0x1401e1ef0). If that returns
// an object, stores the byte value (r9b) at its +0x399.
struct FlagTarget399 {
    std::uint8_t Unknown000[0x399];
    std::uint8_t Flag_399;
};
static_assert(offsetof(FlagTarget399, Flag_399) == 0x399);

void Set_Found_Entry_Flag_399(void* self, std::int32_t id, const std::string* key, std::uint8_t value) {
    ListEntry* entry = Find_Unflagged_Entry(self, id);
    if (entry == nullptr) {
        return;
    }
    auto* target = static_cast<FlagTarget399*>(leaf::Find_Entry_By_Name(entry, key));
    if (target != nullptr) {
        target->Flag_399 = value;
    }
}

// ---- 0x1401c4670 -----------------------------------------------------------
// Original name unknown. Finds the first unflagged element with id edx, then
// calls leaf::Find_Entry_By_Name(element, key) (0x1401e1ef0). When that finds
// an object, returns its dword at +0x98 (the original tail-jumps to the
// dword-field getter 0x1401cec60, which reads exactly that dword). Returns 0
// when either lookup finds nothing.
struct DwordTarget98 {
    std::uint8_t Unknown00[0x98];
    std::uint32_t Dword_98;
};
static_assert(offsetof(DwordTarget98, Dword_98) == 0x98);

std::uint32_t Get_Dword98_Of_Found_Entry(void* self, std::int32_t id, const std::string* key) {
    ListEntry* entry = Find_Unflagged_Entry(self, id);
    if (entry == nullptr) {
        return 0;
    }
    auto* target = static_cast<DwordTarget98*>(leaf::Find_Entry_By_Name(entry, key));
    if (target == nullptr) {
        return 0;
    }
    return target->Dword_98;
}

// ---- 0x1401ce8d0 -----------------------------------------------------------
// Original name unknown. Calls 0x1401ce690(self, key), where key is a wide
// string object (the lookup reads it as a std::wstring: heap pointer at +0 when
// the capacity at +0x18 is 8 or more, length at +0x10). Returns the int32 at
// the start of the object it finds, or -1 when nothing is found.
std::int32_t Read_Found_Id_Or_Minus_One(void* self, const void* key) {
    void* found = leaf::Find_Named_Entry(self, key);
    if (found == nullptr) {
        return -1;
    }
    return *static_cast<std::int32_t*>(found);
}

}  // namespace
bool Any_Entry_Is_Active(void* self){return Any_Entry_Satisfies_Predicate(self);}
void Notify_Unflagged_Entry(void* self,std::int32_t id){Forward_Unflagged_Entry(self,id);}
}  // namespace leaf_fl

REIMPL_REPLACE(0x1401c0c70, leaf_fl::Any_Entry_Satisfies_Predicate);
REIMPL_REPLACE(0x1401c0f80, leaf_fl::Forward_Unflagged_Entry);
REIMPL_REPLACE(0x1401c12c0, leaf_fl::Set_Found_Entry_Flag_399);
REIMPL_REPLACE(0x1401c4670, leaf_fl::Get_Dword98_Of_Found_Entry);
REIMPL_REPLACE(0x1401ce8d0, leaf_fl::Read_Found_Id_Or_Minus_One);

namespace leaf_fl {
std::int32_t Read_Found_Id_Or_Minus_One_Entry(void* self,const void* key) {return Read_Found_Id_Or_Minus_One(self,key);}
}
namespace engine::ui {
void Set_Named_Combobox_Left_Alignment(void* manager,std::uint32_t id,const void* name,std::uint8_t value) {
    leaf_fl::Set_Found_Entry_Flag_399(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),value);
}
std::uint32_t Named_Control_Value98(void* manager,std::uint32_t id,const void* name) {
    return leaf_fl::Get_Dword98_Of_Found_Entry(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
}
