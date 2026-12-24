#include "game/modes/planet_connections.hpp"
#include "game/leaf/leaf_es/member_values.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/modes/manager.hpp"
// Leaf group es: list, record and sub-object routines. Original names are
// unknown for all of them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"

#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_es/leaf_api_es.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"

namespace leaf_es {
namespace {

// Object reached through the pointer at +0x28 of a routine's first parameter
// (call it the owner); its +0xb8 pointer is the sub-object below.
struct OwnerX;

// Entry of the sub-object's list at +0xc8 (count at +0xd0).
struct Child {
    std::uint8_t Pad0[0x48];
    std::int32_t Id_48;
    std::uint8_t Pad4c[0x7c - 0x4c];
    std::uint8_t Flag_7c;
};
static_assert(offsetof(Child, Id_48) == 0x48);
static_assert(offsetof(Child, Flag_7c) == 0x7c);

struct Entry {
    std::uint8_t Pad0[0x58];
    std::int32_t Id_58;
    std::uint8_t Pad5c[0xc0 - 0x5c];
    Child* Child_c0;
};
static_assert(offsetof(Entry, Id_58) == 0x58);
static_assert(offsetof(Entry, Child_c0) == 0xc0);

// Array of 0x20-byte records (the sub-object's +0x58 pointer).
struct Record32 {
    std::uint8_t Pad0[0x18];
    void* Value_18;
};
static_assert(sizeof(Record32) == 0x20);

// Node of a circular list (sentinel pointer at the sub-object's +0x240).
struct ListNode {
    ListNode* Next;         // +0x00
    ListNode* Prev;         // +0x08
    std::int32_t Value_10;  // +0x10
    std::uint8_t Pad14[4];
    void* Key_18;           // +0x18
};
static_assert(offsetof(ListNode, Value_10) == 0x10);
static_assert(offsetof(ListNode, Key_18) == 0x18);

// The sub-object reached through +0xb8 of an owner.
struct SubB8 {
    std::uint8_t Pad0[0x58];
    Record32* Records_58;
    std::uint8_t Pad60[0xc8 - 0x60];
    Entry** Entries_c8;
    std::int32_t Count_d0;
    std::uint8_t Pad_d4[0xe0 - 0xd4];
    void** Pointer_e0;
    std::int32_t Int_e8;
    std::uint8_t Pad_ec[0x124 - 0xec];
    std::int32_t Int_124;
    std::uint8_t Pad_128[0x130 - 0x128];
    std::int32_t Int_130;
    std::uint8_t Pad_134[0x1b8 - 0x134];
    void** Table_1b8;
    std::uint8_t Pad_1c0[0x200 - 0x1c0];
    std::int32_t Int_200;
    std::uint8_t Pad_204[0x220 - 0x204];
    void* Ptr_220;
    std::uint8_t Pad_228[0x240 - 0x228];
    ListNode* ListHead_240;
    std::uint8_t Pad_248[0x2e0 - 0x248];
    std::uint8_t Flag_2e0;
    std::uint8_t Flag_2e1;
};
static_assert(offsetof(SubB8, Records_58) == 0x58);
static_assert(offsetof(SubB8, Entries_c8) == 0xc8);
static_assert(offsetof(SubB8, Count_d0) == 0xd0);
static_assert(offsetof(SubB8, Pointer_e0) == 0xe0);
static_assert(offsetof(SubB8, Int_e8) == 0xe8);
static_assert(offsetof(SubB8, Int_124) == 0x124);
static_assert(offsetof(SubB8, Int_130) == 0x130);
static_assert(offsetof(SubB8, Table_1b8) == 0x1b8);
static_assert(offsetof(SubB8, Int_200) == 0x200);
static_assert(offsetof(SubB8, Ptr_220) == 0x220);
static_assert(offsetof(SubB8, ListHead_240) == 0x240);
static_assert(offsetof(SubB8, Flag_2e0) == 0x2e0);
static_assert(offsetof(SubB8, Flag_2e1) == 0x2e1);

// A GameString at +0xf8 (capacity at +0x110), reached through the +0x298 pointer.
struct NamedSub298 {
    std::uint8_t Pad0[0xf8];
    statics::GameString Name_f8;
};
static_assert(offsetof(NamedSub298, Name_f8) == 0xf8);

struct OwnerX {
    std::uint8_t Pad0[0xb8];
    SubB8* Sub_b8;
    std::uint8_t Pad_c0[0x110 - 0xc0];
    void* Ptr_110;
    std::uint8_t Pad_118[0x298 - 0x118];
    NamedSub298* Named_298;
};
static_assert(offsetof(OwnerX, Sub_b8) == 0xb8);
static_assert(offsetof(OwnerX, Ptr_110) == 0x110);
static_assert(offsetof(OwnerX, Named_298) == 0x298);

// The routines' first parameter: its +0x28 pointer is the owner.
struct Holder28 {
    std::uint8_t Pad0[0x28];
    OwnerX* Owner_28;
};
static_assert(offsetof(Holder28, Owner_28) == 0x28);

// ---- 0x1403f6d90 -----------------------------------------------------------
// Original name unknown. Counts the entries of the sub-object's list (count
// +0xd0) whose child at +0xc0 has the dword +0x48 equal to id. Null entries are
// skipped. Returns 0 when the list is empty. Called by leaf_eo.
std::int32_t Count_Entries_With_Child_Id(void* self, std::int32_t id) {
    SubB8* sub = static_cast<Holder28*>(self)->Owner_28->Sub_b8;
    const std::int32_t count = sub->Count_d0;
    if (count <= 0) {
        return 0;
    }
    std::int32_t matches = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        const Entry* entry = sub->Entries_c8[i];
        if (entry != nullptr && entry->Child_c0 != nullptr && entry->Child_c0->Id_48 == id) {
            ++matches;
        }
    }
    return matches;
}

// ---- 0x1403f8000 -----------------------------------------------------------
// Original name unknown. For every node of the sub-object's circular list
// (sentinel at +0x240) whose key at +0x18 equals the second argument, stores
// the int at +0x10 of the global object at 0x140b15418 (0 when that pointer is
// null). Does nothing when the owner, the sub-object or the key is null.
struct GlobalValue {
    std::uint8_t Pad0[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(GlobalValue, Value_10) == 0x10);

void Refresh_Matching_Node_Values(void* self, void* key) {
    OwnerX* owner = static_cast<Holder28*>(self)->Owner_28;
    if (owner == nullptr) {
        return;
    }
    SubB8* sub = owner->Sub_b8;
    if (sub == nullptr || key == nullptr) {
        return;
    }
    ListNode* sentinel = sub->ListHead_240;
    ListNode* node = sentinel->Next;
    if (node == sentinel) {
        return;
    }
    do {
        if (node->Key_18 == key) {
            GlobalValue* global = *engine::modes::Manager_Field<GlobalValue*,0x38>();
            node->Value_10 = global != nullptr ? global->Value_10 : 0;
        }
        node = node->Next;
    } while (node != sub->ListHead_240);
}

// ---- 0x1403f9220 -----------------------------------------------------------
// Original name unknown. When the sub-object's int at +0x130 is positive, looks
// up the owner whose index is the int at +0x124 (collision::Find_Owner_By_Index
// on the list at 0x140a16fd0). Otherwise returns null when the int at +0xe8 is
// zero; else looks up the index stored in the object that the pointer at +0xe0
// refers to (its +0x58 field).
void* Find_Owner_By_Sub_Index(void* self) {
    SubB8* sub = static_cast<Holder28*>(self)->Owner_28->Sub_b8;
    if (sub->Int_130 > 0) {
        return collision::Find_Owner_By_Index(::players::Primary_Field<void>(), sub->Int_124);
    }
    if (sub->Int_e8 == 0) {
        return nullptr;
    }
    const Entry* object = static_cast<const Entry*>(*sub->Pointer_e0);
    return collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->Id_58);
}

// ---- 0x1403f9480 -----------------------------------------------------------
// Original name unknown. Returns the pointer at +0x220 of the sub-object, or
// null when there is no sub-object.
void* Get_Sub_Pointer_220(void* self) {
    SubB8* sub = static_cast<Holder28*>(self)->Owner_28->Sub_b8;
    if (sub == nullptr) {
        return nullptr;
    }
    return sub->Ptr_220;
}

// ---- 0x1403f9570 -----------------------------------------------------------
// Original name unknown. Returns the pointer at +0x18 of record `index` of the
// sub-object's 0x20-byte record array (+0x58); null when there is no sub-object.
// The index is a signed int.
void* Get_Record_Value_18(void* self, std::int32_t index) {
    SubB8* sub = static_cast<Holder28*>(self)->Owner_28->Sub_b8;
    if (sub == nullptr) {
        return nullptr;
    }
    return sub->Records_58[index].Value_18;
}

// ---- 0x1403fa950 -----------------------------------------------------------
// Original name unknown. The first parameter is unused. Returns true when the
// object's list (+0xc8, count +0xd0) holds an entry whose id at +0x58 equals
// the current id from 0x140294a70 on the list at 0x140a16fd0. An id of -1 or a
// null object or sub-object gives false.
bool Has_Entry_With_Current_Id(void*, void* object_void) {
    const std::int32_t id = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if (object_void == nullptr || id == -1) {
        return false;
    }
    SubB8* sub = static_cast<OwnerX*>(object_void)->Sub_b8;
    if (sub == nullptr) {
        return false;
    }
    const std::int32_t count = sub->Count_d0;
    for (std::int32_t i = 0; i < count; ++i) {
        const Entry* entry = sub->Entries_c8[i];
        if (entry != nullptr && entry->Id_58 == id) {
            return true;
        }
    }
    return false;
}

// ---- 0x1403fa9c0 -----------------------------------------------------------
// Original name unknown. Clears the byte at +0x7c of the child (+0xc0) of every
// entry in the sub-object's list. Entries are not checked for null (as in the
// original); a null child is skipped.
void Clear_Child_Flags_7c(void* self) {
    SubB8* sub = static_cast<Holder28*>(self)->Owner_28->Sub_b8;
    if (sub == nullptr) {
        return;
    }
    const std::int32_t count = sub->Count_d0;
    for (std::int32_t i = 0; i < count; ++i) {
        Child* child = sub->Entries_c8[i]->Child_c0;
        if (child != nullptr) {
            child->Flag_7c = 0;
        }
    }
}

// ---- 0x1403fad70 -----------------------------------------------------------
// Original name unknown. When the object (second parameter) and the owner of
// this are set and this owner's sub-object id at +0x200 equals the current id,
// prints the credit-siphon message (format text at 0x140868860) with the
// +0x298 names of this owner and of the second parameter. Debug_Printf is
// empty in retail; the names are still read as the original does.
void Print_Siphon_Terminated(void* self, void* other_void) {
    OwnerX* owner = static_cast<Holder28*>(self)->Owner_28;
    if (owner == nullptr || other_void == nullptr) {
        return;
    }
    SubB8* sub = owner->Sub_b8;
    if (sub == nullptr) {
        return;
    }
    const std::int32_t id = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if (sub->Int_200 == id) {
        OwnerX* other = static_cast<OwnerX*>(other_void);
        const char* owner_name = owner->Named_298->Name_f8.c_str();
        const char* other_name = other->Named_298->Name_f8.c_str();
        Debug_Printf("Your credit siphon on %s has been terminated by %s!\012", owner_name, other_name);
    }
}

// ---- 0x1403fb010 -----------------------------------------------------------
// Original name unknown. True when the object (second parameter) is not null,
// the owner of this has a sub-object and that sub-object's int at +0x200 is not
// -1.
bool Owner_Sub_Id_Is_Set(void* self, void* object) {
    if (object == nullptr) {
        return false;
    }
    SubB8* sub = static_cast<Holder28*>(self)->Owner_28->Sub_b8;
    if (sub == nullptr) {
        return false;
    }
    return sub->Int_200 != -1;
}

// ---- 0x1403fe730 -----------------------------------------------------------
// Original name unknown. The first parameter is unused. When the object (second
// parameter) and its sub-object at +0xb8 are set, stores the two byte arguments
// at +0x2e0 and +0x2e1 of the sub-object.
void Set_Sub_Flags_2e0_2e1(void*, void* object_void, std::uint8_t first, std::uint8_t second) {
    if (object_void == nullptr) {
        return;
    }
    SubB8* sub = static_cast<OwnerX*>(object_void)->Sub_b8;
    if (sub == nullptr) {
        return;
    }
    sub->Flag_2e0 = first;
    sub->Flag_2e1 = second;
}

// ---- 0x1403feb90 -----------------------------------------------------------
// Original name unknown. Does nothing when the owner of this has no sub-object.
// Otherwise: builds a key record from the owner (0x1404ad4c0 with the second
// argument as the 64-bit value and 0 as the int), calls 0x1403fe9e0 with the
// object at table[index] (table = sub-object +0x1b8, index = the int at +0x48 of
// the second parameter), a two-dword array holding the first value (the second
// dword is not set by the original), the key record, 0 and the float argument
// (fifth, on the stack); clears the key record (0x1404ad530) and then calls
// virtual slot 21 (+0xa8) of this with the second parameter.
struct IndexedObject {
    std::uint8_t Pad0[0x48];
    std::int32_t Index_48;
};
static_assert(offsetof(IndexedObject, Index_48) == 0x48);

void Set_Key_Record_And_Notify(void* self, void* object_void, std::uint32_t value,
                               std::int32_t key_value, float weight) {
    OwnerX* owner = static_cast<Holder28*>(self)->Owner_28;
    SubB8* sub = owner->Sub_b8;
    if (sub == nullptr) {
        return;
    }
    const auto* object = static_cast<const IndexedObject*>(object_void);
    std::uint32_t words[2];
    words[0] = value;
    alignas(8) std::uint8_t key_record[0x20];
    void* key = leaf::Key_Init_From_Source(key_record, static_cast<void*>(owner),
                                           static_cast<std::uint64_t>(static_cast<std::int64_t>(key_value)),
                                           std::int32_t{0});
    void* target = sub->Table_1b8[object->Index_48];
    leaf::Set_Timed_Object_Key_SH(target, words, key, nullptr, weight);
    leaf::Clear_Object_Key_Record(key_record);
    // The class of `self` is not recovered; slot 21 is read from its vtable.
    void** vtable = *static_cast<void***>(self);
    reinterpret_cast<void (*)(void*, void*)>(vtable[21])(self, object_void);
}

// ---- 0x1404001e0 -----------------------------------------------------------
// Original name unknown. The object's +0xd0 pointer leads to two groups at
// +0x10 and +0x28, each with an item pointer array and an int count (+0x18 and
// +0x30). Returns true when some item's +0x8 object has an int at +0xf80 that is
// positive. Null items are skipped. Returns false when the object or the +0xd0
// pointer is null.
struct WithF80 {
    std::uint8_t Pad0[0xf80];
    std::int32_t Value_f80;
};
static_assert(offsetof(WithF80, Value_f80) == 0xf80);

struct GroupMember {
    std::uint8_t Pad0[8];
    WithF80* Next_8;
};
static_assert(offsetof(GroupMember, Next_8) == 8);

struct Group {
    void** Items;           // +0x00
    std::int32_t Count;     // +0x08
    std::uint8_t Pad0c[0x18 - 0x0c];
};
static_assert(sizeof(Group) == 0x18);

struct GroupSet {
    std::uint8_t Pad0[0x10];
    Group Groups[2];
};
static_assert(offsetof(GroupSet, Groups) == 0x10);

struct OwnerWithD0 {
    std::uint8_t Pad0[0xd0];
    GroupSet* Groups_d0;
};
static_assert(offsetof(OwnerWithD0, Groups_d0) == 0xd0);

bool Any_Member_Value_Positive(void*, void* object_void) {
    if (object_void == nullptr) {
        return false;
    }
    GroupSet* groups = static_cast<OwnerWithD0*>(object_void)->Groups_d0;
    if (groups == nullptr) {
        return false;
    }
    for (const Group& group : groups->Groups) {
        for (std::int32_t i = 0; i < group.Count; ++i) {
            const auto* member = static_cast<const GroupMember*>(group.Items[i]);
            if (member != nullptr && member->Next_8->Value_f80 > 0) {
                return true;
            }
        }
    }
    return false;
}

// ---- 0x140404100 -----------------------------------------------------------
// Original name unknown. Stores the dword argument at +0x48 and copies the
// three dwords at the third argument to +0x4c, +0x50 and +0x54 (raw 32-bit
// values; their type is not visible here).
struct IdWords {
    std::uint8_t Pad0[0x48];
    std::uint32_t Id_48;
    std::uint32_t Words_4c[3];
};
static_assert(offsetof(IdWords, Id_48) == 0x48);
static_assert(offsetof(IdWords, Words_4c) == 0x4c);
static_assert(sizeof(IdWords) == 0x58);

void Set_Id_And_Words(void* self, std::uint32_t id, const std::uint32_t* words) {
    auto* object = static_cast<IdWords*>(self);
    object->Id_48 = id;
    object->Words_4c[0] = words[0];
    object->Words_4c[1] = words[1];
    object->Words_4c[2] = words[2];
}

// ---- 0x140404c40 -----------------------------------------------------------
// Original name unknown. Returns the address of the dword at +0x8c of the object
// at +0x110 of the owner, or the address of the global dword at 0x140b2f008
// when that pointer is null.
struct Sub110 {
    std::uint8_t Pad0[0x8c];
    std::uint32_t Value_8c;
};
static_assert(offsetof(Sub110, Value_8c) == 0x8c);

std::uint32_t* Get_Sub110_Value_Address(void* self) {
    OwnerX* owner = static_cast<Holder28*>(self)->Owner_28;
    auto* sub = static_cast<Sub110*>(owner->Ptr_110);
    if (sub != nullptr) {
        return &sub->Value_8c;
    }
    return reimpl::at<std::uint32_t>(0x140b2f008);
}

// ---- 0x140404f30 -----------------------------------------------------------
// Original name unknown. Returns the smallest value that 0x140372560 gives for
// the +0x298 object of each entry of the list at +0x110 of the owner (the list
// has items at +0x10 and a count at +0x18). Starts from 1e18, which is returned
// when the list is empty; returns 0 when the owner's list pointer is null. Null
// entries and entries without a +0x298 object are skipped. The minimum uses
// minss operand order: (value < minimum) ? value : minimum, so a NaN value
// leaves the minimum unchanged.
struct List110 {
    std::uint8_t Pad0[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(List110, Items_10) == 0x10);
static_assert(offsetof(List110, Count_18) == 0x18);

struct ElementWithObject {
    std::uint8_t Pad0[0x298];
    void* Object_298;
};
static_assert(offsetof(ElementWithObject, Object_298) == 0x298);

float Min_Object_Metric(void* self) {
    OwnerX* owner = static_cast<Holder28*>(self)->Owner_28;
    auto* list = static_cast<List110*>(owner->Ptr_110);
    if (list == nullptr) {
        return 0.0f;
    }
    // 1e18 from .rdata 0x140800804 (bits 0x5d5e0b6b).
    float minimum = 1.0e18f;
    for (std::int32_t i = 0; i < list->Count_18; ++i) {
        const auto* element = static_cast<const ElementWithObject*>(list->Items_10[i]);
        if (element != nullptr && element->Object_298 != nullptr) {
            const float value = leaf::Scaled_Field_38C_By_Mode(element->Object_298);
            minimum = (value < minimum) ? value : minimum;
        }
    }
    return minimum;
}

// ---- 0x140401b30 -----------------------------------------------------------
// Original name unknown. rcx is unused. For group 0 or 1 of the object's +0xd0
// set, takes the first item and returns (1 - its clamped remaining ratio,
// 0x140498fd0) * its float at +0x28. Returns 0 when the object or the +0xd0
// pointer is null, the index is above 1 (unsigned) or the group is empty.
struct RatioItem {
    std::uint8_t Pad0[0x28];
    float Scale_28;
};
static_assert(offsetof(RatioItem, Scale_28) == 0x28);

float Group_First_Item_Used_Scale(void*, void* object_void, std::uint32_t index) {
    if (object_void == nullptr || index > 1) {
        return 0.0f;
    }
    GroupSet* groups = static_cast<OwnerWithD0*>(object_void)->Groups_d0;
    if (groups == nullptr || groups->Groups[index].Count == 0) {
        return 0.0f;
    }
    auto* item = static_cast<RatioItem*>(groups->Groups[index].Items[0]);
    const float ratio = leaf::Remaining_Ratio_Clamped(item);
    return (1.0f - ratio) * item->Scale_28;  // 1.0 from 0x1407ffaf8
}

}  // namespace

}  // namespace leaf_es

// Entry point for leaf_eo (the forwarded call from 0x140431c20).
namespace leaf {
std::int32_t Count_Entries_With_Child_Id(void* self, std::int32_t id) {
    return leaf_es::Count_Entries_With_Child_Id(self, id);
}
bool Any_Member_Value_Positive_ES(void* receiver,void* object) {
    return leaf_es::Any_Member_Value_Positive(receiver,object);
}
}  // namespace leaf

REIMPL_REPLACE(0x1403f6d90, leaf_es::Count_Entries_With_Child_Id);
REIMPL_REPLACE(0x1403f8000, leaf_es::Refresh_Matching_Node_Values);
REIMPL_REPLACE(0x1403f9220, leaf_es::Find_Owner_By_Sub_Index);
REIMPL_REPLACE(0x1403f9480, leaf_es::Get_Sub_Pointer_220);
REIMPL_REPLACE(0x1403f9570, leaf_es::Get_Record_Value_18);
REIMPL_REPLACE(0x1403fa950, leaf_es::Has_Entry_With_Current_Id);
REIMPL_REPLACE(0x1403fa9c0, leaf_es::Clear_Child_Flags_7c);
REIMPL_REPLACE(0x1403fad70, leaf_es::Print_Siphon_Terminated);
REIMPL_REPLACE(0x1403fb010, leaf_es::Owner_Sub_Id_Is_Set);
REIMPL_REPLACE(0x1403fe730, leaf_es::Set_Sub_Flags_2e0_2e1);
REIMPL_REPLACE(0x1403feb90, leaf_es::Set_Key_Record_And_Notify);
REIMPL_REPLACE(0x1404001e0, leaf_es::Any_Member_Value_Positive);
REIMPL_REPLACE(0x140404100, leaf_es::Set_Id_And_Words);
REIMPL_REPLACE(0x140404c40, leaf_es::Get_Sub110_Value_Address);
REIMPL_REPLACE(0x140404f30, leaf_es::Min_Object_Metric);
REIMPL_REPLACE(0x140401b30, leaf_es::Group_First_Item_Used_Scale);

float engine::modes::Minimum_Formation_Member_Turn_Rate(void* team){return leaf_es::Min_Object_Metric(team);}

namespace engine::modes {void* Planet_Connection_At(void* behavior,std::int32_t index){return leaf_es::Get_Record_Value_18(behavior,index);}}
