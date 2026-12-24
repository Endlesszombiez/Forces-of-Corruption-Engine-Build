#include "game/leaf/leaf_am/ability_type_match.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group am: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/events/event.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"

namespace {

// ---- 0x14044d1d0 ------------------------------------------------------------
// ChatEventClass constructor (RTTI name from the vtable at 0x14086bb18). Calls
// the base constructor 0x1405126c0 on self first, then installs the vtable and
// sets the fields below.
struct ChatEvent {
    void* Vtable_0;
    std::uint8_t Pad8[0x20 - 0x8];
    std::uint32_t D_20;
    std::uint8_t Pad24[0x28 - 0x24];
    std::uint64_t Q_28;
    std::uint8_t Pad30[0x38 - 0x30];
    std::uint64_t Q_38;
    std::uint64_t Q_40;
};
static_assert(offsetof(ChatEvent, D_20) == 0x20);
static_assert(offsetof(ChatEvent, Q_28) == 0x28);
static_assert(offsetof(ChatEvent, Q_38) == 0x38);
static_assert(offsetof(ChatEvent, Q_40) == 0x40);

void* Construct_ChatEvent(void* self) {
    new (self) EventClass();
    auto* obj = static_cast<ChatEvent*>(self);
    reimpl::use_original_vtable(obj, 0x14086bb18);
    obj->D_20 = 0x10;
    obj->Q_28 = 0;
    obj->Q_38 = 0;
    obj->Q_40 = 7;
    return self;
}
REIMPL_REPLACE(0x14044d1d0, Construct_ChatEvent);

// ---- 0x140468860 ------------------------------------------------------------
// Original name unknown. Returns the address of the slot at +0x40 when the
// float at +0x448 is <= 0.5 (NaN takes the other branch), otherwise the slot
// at +0x40 + index * 0xd0 where index is the int32 at +0x43c.
struct SlotSelector {
    std::uint8_t Pad0[0x40];
    std::uint8_t Slot_40[0x1];  // address of the first 0xd0-byte slot
    std::uint8_t Pad41[0x43c - 0x41];
    std::int32_t Index_43c;
    std::uint8_t Pad440[0x448 - 0x440];
    float Ratio_448;
};
static_assert(offsetof(SlotSelector, Slot_40) == 0x40);
static_assert(offsetof(SlotSelector, Index_43c) == 0x43c);
static_assert(offsetof(SlotSelector, Ratio_448) == 0x448);

void* Select_Slot_By_Ratio(void* self) {
    constexpr std::ptrdiff_t kSlotStride = 0xd0;
    auto* obj = static_cast<SlotSelector*>(self);
    if (obj->Ratio_448 <= 0.5f) {
        return &obj->Slot_40;
    }
    auto* slots = reinterpret_cast<std::uint8_t*>(&obj->Slot_40);
    return slots + static_cast<std::ptrdiff_t>(obj->Index_43c) * kSlotStride;
}
REIMPL_REPLACE(0x140468860, Select_Slot_By_Ratio);

// ---- 0x140482ca0 ------------------------------------------------------------
// Original name unknown. Hashes the NUL-terminated string *name_ref with 64-bit
// FNV-1a, keeps the low 31 bits of the low dword, then reduces it modulo
// 0x7fffffff with Schrage's method (multiplier 0x41a7, modulus 0x1f31d) and
// returns the signed result. The first argument is unused.
std::int64_t Hash_String_To_Seed(std::uint64_t /*unused*/, const char* const* name_ref) {
    const char* name = *name_ref;
    std::uint64_t length = 0;
    while (name[length] != '\0') {
        ++length;
    }
    std::uint64_t hash = 0xcbf29ce484222325ull;
    for (std::uint64_t i = 0; i < length; ++i) {
        hash ^= static_cast<std::uint8_t>(name[i]);
        hash *= 0x100000001b3ull;
    }
    // btr r9d, 0x1f then a 32-bit view: low dword with bit 31 cleared.
    const std::uint32_t h = static_cast<std::uint32_t>(hash) & 0x7fffffffu;
    // mul r9d by 0x69c16bd: edx (the high dword) is the quotient estimate.
    const std::uint32_t q = static_cast<std::uint32_t>((std::uint64_t{0x69c16bdu} * h) >> 32);
    const std::uint32_t r = (((h - q) >> 1) + q) >> 16;
    const std::uint32_t rem = h - r * 0x1f31du;
    const std::uint32_t t = rem * 0x41a7u - r * 0xb14u;
    // cmovns: negative values (SF from the sub) get 0x7fffffff added.
    const std::int32_t signed_t = static_cast<std::int32_t>(t);
    const std::int32_t result =
        signed_t < 0 ? static_cast<std::int32_t>(t + 0x7fffffffu) : signed_t;
    return static_cast<std::int64_t>(result);
}
REIMPL_REPLACE(0x140482ca0, Hash_String_To_Seed);

// ---- 0x14048df20 ------------------------------------------------------------
// Original name unknown. Returns false when `owner` or `object` is null or when
// object->+0x335 is 0xff. Otherwise returns whether `object` equals the pointer
// 0x1403963f0(owner) returns. The first argument is unused.
struct TaggedObject335 {
    std::uint8_t Pad0[0x335];
    std::uint8_t Tag_335;
};
static_assert(offsetof(TaggedObject335, Tag_335) == 0x335);

bool Is_Object_Owned_By(std::uint64_t /*unused*/, void* owner, void* object) {
    if (owner == nullptr || object == nullptr) {
        return false;
    }
    if (static_cast<TaggedObject335*>(object)->Tag_335 == 0xff) {
        return false;
    }
    void* found = gameobject::Find_Chain_Object_With_Marker(static_cast<GameObjectClass*>(owner));
    return object == found;
}
REIMPL_REPLACE(0x14048df20, Is_Object_Owned_By);

// ---- 0x14048e240 ------------------------------------------------------------
// Original name unknown. True when param_3 equals the int32 at +0x3c. Otherwise
// true when param_2 is non-null, 0x14048d5e0(self, param_2, param_3) returns
// non-zero, param_3 is 9 and the field at +0x3c is 0xb.
struct TypedObject3c {
    std::uint8_t Pad0[0x3c];
    std::int32_t Value_3c;
};
static_assert(offsetof(TypedObject3c, Value_3c) == 0x3c);

bool Field_3c_Matches_Or_Remapped(void* self, void* param_2, std::int32_t param_3) {
    auto* obj = static_cast<TypedObject3c*>(self);
    if (param_3 == obj->Value_3c) {
        return true;
    }
    if (param_2 != nullptr &&
        static_cast<std::uint8_t>(leaf::Query_Object_Property_OK(self, param_2)) != 0 &&
        param_3 == 9 && obj->Value_3c == 0xb) {
        return true;
    }
    return false;
}
REIMPL_REPLACE(0x14048e240, Field_3c_Matches_Or_Remapped);

// ---- 0x14048fa80 ------------------------------------------------------------
// SaveGameEventClass constructor (vtable 0x140875390). Calls the base
// constructor 0x140512c50 first, then installs the vtable and fields.
struct SaveGameEvent {
    void* Vtable_0;
    std::uint8_t Pad8[0x20 - 0x8];
    std::uint32_t D_20;
    std::uint8_t Pad24[0x48 - 0x24];
    std::int32_t D_48;
    std::uint8_t Pad4c[0x50 - 0x4c];
    std::uint64_t Q_50;
    std::uint8_t Pad58[0x60 - 0x58];
    std::uint64_t Q_60;
    std::uint64_t Q_68;
};
static_assert(offsetof(SaveGameEvent, D_20) == 0x20);
static_assert(offsetof(SaveGameEvent, D_48) == 0x48);
static_assert(offsetof(SaveGameEvent, Q_50) == 0x50);
static_assert(offsetof(SaveGameEvent, Q_60) == 0x60);
static_assert(offsetof(SaveGameEvent, Q_68) == 0x68);

void* Construct_SaveGameEvent(void* self) {
    new (self) ScheduledEventClass();
    auto* obj = static_cast<SaveGameEvent*>(self);
    reimpl::use_original_vtable(obj, 0x140875390);
    obj->D_48 = -1;
    obj->Q_50 = 0;
    obj->Q_60 = 0;
    obj->Q_68 = 7;
    obj->D_20 = 0x24;
    return self;
}
REIMPL_REPLACE(0x14048fa80, Construct_SaveGameEvent);

// ---- 0x140496140 ------------------------------------------------------------
// Original name unknown. Releases the owned buffer at +0x20 (if any) and resets
// the object. A buffer whose flags have bit 31 set is freed with HeapFree on the
// process heap through the IAT slots at 0x1407fd208/0x1407fd210; otherwise it
// goes through 0x140492670(buffer, 3). The flags keep only bit 31.
struct OwnedBuffer {
    std::uint8_t Flag_0;
    std::uint8_t Pad1[0x8 - 0x1];
    std::uint64_t Q_8;
    std::int32_t Index_10;
    std::int32_t D_14;
    std::uint8_t Pad18[0x20 - 0x18];
    void* Data_20;
    std::uint32_t D_28;
    std::uint32_t Flags_2c;
};
static_assert(offsetof(OwnedBuffer, Q_8) == 0x8);
static_assert(offsetof(OwnedBuffer, Index_10) == 0x10);
static_assert(offsetof(OwnedBuffer, D_14) == 0x14);
static_assert(offsetof(OwnedBuffer, Data_20) == 0x20);
static_assert(offsetof(OwnedBuffer, D_28) == 0x28);
static_assert(offsetof(OwnedBuffer, Flags_2c) == 0x2c);

using Get_Process_Heap_Fn = void* (*)();
using Heap_Free_Fn = std::int32_t (*)(void*, std::uint32_t, void*);

void Release_Owned_Buffer(void* self) {
    auto* obj = static_cast<OwnedBuffer*>(self);
    if (obj->Data_20 != nullptr) {
        void* data = obj->Data_20;
        if ((obj->Flags_2c & 0x80000000u) == 0) {
            leaf::Delete_Bomber_States_PO(data, std::uint32_t{3});
        } else {
            void* heap = (*reimpl::at<Get_Process_Heap_Fn>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<Heap_Free_Fn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0u, data);
        }
        obj->Flags_2c &= 0x80000000u;
        obj->Data_20 = nullptr;
        obj->D_28 = 0;
    }
    obj->Q_8 = 0;
    obj->Flag_0 = 0;
    obj->D_14 = 0;
    obj->Index_10 = -1;
}
REIMPL_REPLACE(0x140496140, Release_Owned_Buffer);

// ---- 0x140497580 ------------------------------------------------------------
// Original name unknown. For group in {2, 3} returns the qword at +8 of the
// entry at index `index` of the pointer array held by the 0x18-byte group
// record (group - 2); other groups return 0.
struct GroupRecord {
    void* Items_0;
    std::uint8_t Pad8[0x18 - 0x8];
};
static_assert(sizeof(GroupRecord) == 0x18);

struct GroupValue {
    std::uint8_t Pad0[0x8];
    std::uint64_t Value_8;
};
static_assert(offsetof(GroupValue, Value_8) == 0x8);

std::uint64_t Get_Group_Entry_Value(void* self, std::int32_t group, std::int32_t index) {
    if (static_cast<std::uint32_t>(group - 2) > 1u) {
        return 0;
    }
    auto* groups = static_cast<GroupRecord*>(self);
    auto* items = static_cast<void**>(groups[group - 2].Items_0);
    auto* entry = static_cast<GroupValue*>(items[index]);
    return entry->Value_8;
}
REIMPL_REPLACE(0x140497580, Get_Group_Entry_Value);

// ---- 0x1404ad870 ------------------------------------------------------------
// Original name unknown. Initializes the object at self with a 0x40-byte
// self-linked node (allocated with operator new 0x140769c58) at +0x10. Returns
// self.
struct NodeHolder {
    std::int32_t A_0;
    std::int32_t B_4;
    std::int32_t C_8;
    std::int32_t D_c;
    void* Node_10;
    std::uint64_t Q_18;
    std::uint32_t D_20;
    std::uint32_t D_24;
    std::uint8_t B_28;
    std::uint8_t B_29;
};
static_assert(offsetof(NodeHolder, Node_10) == 0x10);
static_assert(offsetof(NodeHolder, Q_18) == 0x18);
static_assert(offsetof(NodeHolder, D_20) == 0x20);
static_assert(offsetof(NodeHolder, B_28) == 0x28);
static_assert(sizeof(NodeHolder) == 0x30);

struct SelfLinkedNode {
    SelfLinkedNode* Prev_0;
    SelfLinkedNode* Next_8;
    SelfLinkedNode* Head_10;
    std::uint16_t Word_18;
    std::uint8_t Pad1a[0x40 - 0x1a];
};
static_assert(sizeof(SelfLinkedNode) == 0x40);
static_assert(offsetof(SelfLinkedNode, Word_18) == 0x18);

void* Construct_Node_Holder(void* self) {
    auto* obj = static_cast<NodeHolder*>(self);
    obj->A_0 = 0;
    obj->B_4 = -1;
    obj->C_8 = 0;
    obj->D_c = -1;
    obj->Node_10 = nullptr;
    obj->Q_18 = 0;
    auto* node = static_cast<SelfLinkedNode*>(foundation::Allocate(0x40));
    node->Prev_0 = node;
    node->Next_8 = node;
    node->Head_10 = node;
    node->Word_18 = 0x101;
    obj->Node_10 = node;
    // Zero the qword at +0x20 and the word at +0x28, then store the float bit
    // pattern 0x3c23d70a (0.01f) as a dword at +0x20 and the byte 1 at +0x28.
    obj->D_20 = 0;
    obj->D_24 = 0;
    obj->B_28 = 0;
    obj->B_29 = 0;
    obj->D_20 = 0x3c23d70au;
    obj->B_28 = 1;
    return self;
}
REIMPL_REPLACE(0x1404ad870, Construct_Node_Holder);

// 0x1404b3580 is owned by the native SetAbilityAutofireEventClass constructor.

// ---- 0x1404b7d90 ------------------------------------------------------------
// Original name unknown. Walks the 0x18-byte entry array at +0x10 (count at
// +0x18) from the last entry down and removes every entry whose int32 key at
// +0x14 differs from `key`, by calling 0x1404bad70(self+8, index, index+1,
// count-index-1) and decrementing the count. Entries equal to `key` are kept.
struct KeyedEntry {
    std::uint8_t Pad0[0x14];
    std::int32_t Key_14;
};
static_assert(sizeof(KeyedEntry) == 0x18);

struct KeyedList {
    std::uint8_t Pad0[0x8];
    std::uint8_t Owner_8[0x8];
    KeyedEntry* Entries_10;
    std::int32_t Count_18;
};
static_assert(offsetof(KeyedList, Owner_8) == 0x8);
static_assert(offsetof(KeyedList, Entries_10) == 0x10);
static_assert(offsetof(KeyedList, Count_18) == 0x18);

void Remove_Entries_Not_Matching_Key(void* self, std::int32_t key) {
    auto* list = static_cast<KeyedList*>(self);
    for (std::int32_t index = list->Count_18 - 1; index >= 0; --index) {
        if (list->Entries_10[index].Key_14 == key) {
            continue;
        }
        const std::int32_t count = list->Count_18;
        if (index < count) {
            leaf::Move_Records24_OL(list->Owner_8, index, index + 1, count - index - 1);
            --list->Count_18;
        }
    }
}
REIMPL_REPLACE(0x1404b7d90, Remove_Entries_Not_Matching_Key);

// ---- 0x1404b8000 ------------------------------------------------------------
// Original name unknown. Returns the sum (float) over the entries of the 0x18-
// byte array at +0x10 (count at +0x18) of 0x140370e60(object) for every object
// that 0x140407db0(global, id) returns, where id is the int32 at each entry's
// +0 and the object's qword at +0x1648 shares a bit with `mask`. Returns 0 when
// the count is not positive. The global is the address 0x140b2f020.
// Each addend is 0x140370e60(object).
struct IdEntry {
    std::int32_t Id_0;
    std::uint8_t Pad4[0x18 - 0x4];
};
static_assert(sizeof(IdEntry) == 0x18);

struct IdList {
    std::uint8_t Pad0[0x10];
    IdEntry* Entries_10;
    std::int32_t Count_18;
};
static_assert(offsetof(IdList, Entries_10) == 0x10);
static_assert(offsetof(IdList, Count_18) == 0x18);

struct FlaggedObject {
    std::uint8_t Pad0[0x1648];
    std::uint64_t Flags_1648;
};
static_assert(offsetof(FlaggedObject, Flags_1648) == 0x1648);

float Sum_Flagged_Entry_Values(void* self, std::uint64_t mask) {
    auto* list = static_cast<IdList*>(self);
    float sum = 0.0f;
    for (std::int32_t index = 0; index < list->Count_18; ++index) {
        void* object = static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),
                                           list->Entries_10[index].Id_0));
        if (object != nullptr && (static_cast<FlaggedObject*>(object)->Flags_1648 & mask) != 0) {
            sum += static_cast<float>(leaf::Get_Type_Scaled_Value_MC(object));
        }
    }
    return sum;
}
REIMPL_REPLACE(0x1404b8000, Sum_Flagged_Entry_Values);

// ---- 0x1404bdf20 ------------------------------------------------------------
// Original name unknown. Stores `value` as the first qword of the 16-byte
// object and zero as the second qword. Returns self.
struct Pair16 {
    std::uint64_t First_0;
    std::uint64_t Second_8;
};
static_assert(sizeof(Pair16) == 0x10);

void* Init_Pair_From_Value(void* self, std::uint64_t value) {
    auto* obj = static_cast<Pair16*>(self);
    obj->First_0 = value;
    obj->Second_8 = 0;
    return self;
}
REIMPL_REPLACE(0x1404bdf20, Init_Pair_From_Value);

// ---- 0x1404c4e30 ------------------------------------------------------------
// Original name unknown. For each entry of the 0x10-byte array at +8 (count at
// +0x10) whose key at +0 is non-null: if 0x140775fec(key, "literal") is non-zero
// the value at +8 becomes 0x140407e00(global, key), otherwise it becomes null.
// The literal is at 0x140818fd4 and the global object at 0x140b2f020.
struct KeyValueEntry {
    void* Key_0;
    void* Value_8;
};
static_assert(sizeof(KeyValueEntry) == 0x10);

struct KeyValueList {
    std::uint8_t Pad0[0x8];
    KeyValueEntry* Entries_8;
    std::int32_t Count_10;
};
static_assert(offsetof(KeyValueList, Entries_8) == 0x8);
static_assert(offsetof(KeyValueList, Count_10) == 0x10);

void Refresh_Key_Values(void* self) {
    foundation::Resolve_Primary_Name_Reference_Vector(self);
}
REIMPL_REPLACE(0x1404c4e30, Refresh_Key_Values);

}  // namespace

namespace leaf {

// Entry point for other groups (0x1404c4e30 is registered above).
void Refresh_Key_Values(void* self) {
    return ::Refresh_Key_Values(self);
}

bool Is_Object_Owned_By(std::uint64_t self, void* owner, void* object) {  // 0x14048df20
    return ::Is_Object_Owned_By(self, owner, object);
}

}  // namespace leaf
namespace leaf { void Release_Owned_Buffer(void* self) { ::Release_Owned_Buffer(self); } }  // 0x140496140

namespace leaf { void* Construct_Node_Holder_Entry(void* self) { return Construct_Node_Holder(self); } }  // 0x1404ad870
namespace leaf { void* Init_Pair_From_Value_LE_Entry(void* self, std::uint64_t value) { return ::Init_Pair_From_Value(self, value); } }  // 0x1404bdf20
namespace leaf { std::int64_t Hash_String_To_Seed_MD_Entry(void* self, const void* key) { return ::Hash_String_To_Seed(reinterpret_cast<std::uint64_t>(self), static_cast<const char* const*>(key)); } }  // 0x140482ca0

namespace leaf {
bool Ability_Type_Matches(void* self, void* owner, std::int32_t kind) {
    return ::Field_3c_Matches_Or_Remapped(self, owner, kind);
}
}


namespace leaf {std::uint64_t Production_Group_Value_AM(void* self,std::int32_t group,std::int32_t index){return ::Get_Group_Entry_Value(self,group,index);}}
