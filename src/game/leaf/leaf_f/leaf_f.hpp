#pragma once
// Leaf group leaf_f: small original routines. Original names are unknown for
// every object type here; each struct names only the fields the recovered
// routines touch, at their verified offsets.
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <string>

namespace leaf_f {

// 0x14021dc70 (leaf_f_objects.cpp).
int Vsprintf_S_Checked(char* buffer, std::size_t count, const char* format, ...);

// 0x14025b900 (leaf_f_objects.cpp).
float Measure_Text_Width_Ratio(const std::wstring* text, void* font, std::uint8_t extra);

// Calls vtable slot `slot` of an object whose class is not recovered. Only
// `this` is passed and the result is ignored; each caller checks that the
// slot takes no other argument in the disassembly.
inline void Call_Vslot_Void(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(vtable[slot])(object);
}

// 0x50-byte record. The wstring at +0 is a std::wstring; the two float[4]
// blocks hold RGBA-style values; the owned object at +0x48 has an unknown
// class (vtable slot 0 is a deleting destructor, slot 22 clones it).
struct Record50 {
    std::wstring Name_0;
    float Vec_20[4];
    float Vec_30[4];
    std::int32_t Field_40;
    void* Object_48;
};
static_assert(offsetof(Record50, Vec_20) == 0x20);
static_assert(offsetof(Record50, Vec_30) == 0x30);
static_assert(offsetof(Record50, Field_40) == 0x40);
static_assert(offsetof(Record50, Object_48) == 0x48);
static_assert(sizeof(Record50) == 0x50);

// 72-byte entry; original type unknown.
struct Record72 {
    std::uint8_t Bytes[72];
};
static_assert(sizeof(Record72) == 72);

// Owner of a Record72 array at +0xc8, indexed by a signed int.
struct Record72Owner {
    std::uint8_t pad_0[0xc8];
    Record72* Records_c8;
};
static_assert(offsetof(Record72Owner, Records_c8) == 0xc8);

// 8-byte record: int at +0, 16-bit flag at +4, two bytes of padding at +6.
struct IntWordRecord {
    std::int32_t Value_0;
    std::uint16_t Flag_4;
    std::uint16_t Pad_6;
};
static_assert(sizeof(IntWordRecord) == 8);

// Two-pointer element and the vector of them (global pair queues).
struct PointerPair {
    void* First_0;
    void* Second_8;
};
static_assert(sizeof(PointerPair) == 0x10);

struct PointerPairVector {
    PointerPair* Begin_0;
    PointerPair* Last_8;
    PointerPair* End_10;
};
static_assert(sizeof(PointerPairVector) == 0x18);

// Owner with two lazily cached ints. The source object at +0x10 has an
// unknown class and is passed to the helper 0x14013e360.
struct CachedPairOwner {
    std::uint8_t pad_0[0x10];
    void* Source_10;
    std::int32_t Cache_18;
    std::int32_t Cache_1c;
};
static_assert(offsetof(CachedPairOwner, Source_10) == 0x10);
static_assert(offsetof(CachedPairOwner, Cache_18) == 0x18);
static_assert(offsetof(CachedPairOwner, Cache_1c) == 0x1c);

// Owner holding a flag object at +0x48; the object has a flag byte at +0x30.
struct FlagObject {
    std::uint8_t pad_0[0x30];
    std::uint8_t Flags_30;
};
static_assert(offsetof(FlagObject, Flags_30) == 0x30);

struct FlagOwner {
    std::uint8_t pad_0[0x48];
    FlagObject* Object_48;
};
static_assert(offsetof(FlagOwner, Object_48) == 0x48);
void Set_Flag_Bit7(FlagOwner* self, std::uint8_t flag);

// Object owned through +0x48 with a back-link pointer at +0xb8.
struct LinkedObject {
    std::uint8_t pad_0[0xb8];
    void* Back_b8;
};
static_assert(offsetof(LinkedObject, Back_b8) == 0xb8);

struct LinkedOwner {
    std::uint8_t pad_0[0x48];
    LinkedObject* Object_48;
};
static_assert(offsetof(LinkedOwner, Object_48) == 0x48);

void Set_Owned_Object_Linked(LinkedOwner*,LinkedObject*);

// Owner with an int array at +0x370 (index is signed).
struct FlagTableOwner {
    std::uint8_t pad_0[0x370];
    std::int32_t* Flags_370;
};
static_assert(offsetof(FlagTableOwner, Flags_370) == 0x370);

// Owner whose item count at +0x490 gates the pointer at +0x488.
struct HeadOwner {
    std::uint8_t pad_0[0x488];
    void* Head_488;
    std::int32_t Count_490;
};
static_assert(offsetof(HeadOwner, Count_490) == 0x490);

// Object with a kind at +0x18, a second int at +0x20 and a pointer at +0x38.
struct KindOwner {
    std::uint8_t pad_0[0x18];
    std::int32_t Kind_18;
    std::uint8_t pad_1c[4];
    std::int32_t Kind_20;
    std::uint8_t pad_24[0x38 - 0x24];
    void* Pointer_38;
};
static_assert(offsetof(KindOwner, Kind_18) == 0x18);
static_assert(offsetof(KindOwner, Kind_20) == 0x20);
static_assert(offsetof(KindOwner, Pointer_38) == 0x38);

// Owner of a void* item array at +0x48 with its count at +0x50. Items are
// pointers to SuccessorEntry objects.
struct PointerArrayOwner {
    std::uint8_t pad_0[0x48];
    void** Items_48;
    std::int32_t Count_50;
};
static_assert(offsetof(PointerArrayOwner, Items_48) == 0x48);
static_assert(offsetof(PointerArrayOwner, Count_50) == 0x50);

// Inner object at +0x18 of a successor entry; the field at +0x498 is only
// used by address.
struct SuccessorInner {
    std::uint8_t pad_0[0x498];
    std::uint8_t Field_498[1];
};
static_assert(offsetof(SuccessorInner, Field_498) == 0x498);

struct SuccessorEntry {
    std::uint8_t pad_0[0x18];
    SuccessorInner* Inner_18;
};
static_assert(offsetof(SuccessorEntry, Inner_18) == 0x18);

// Linked-list node (next at +0, object at +0x10) and the owner whose sentinel
// is at +0x90 and whose non-null pointer at +0x98 gates the lookup.
struct ListNode {
    ListNode* Next_0;
    ListNode* Prev_8;
    void* Value_10;
};
static_assert(offsetof(ListNode, Value_10) == 0x10);

struct KeyedFloatEntry {
    std::int32_t Id_0;
    std::uint8_t pad_4[0xe0 - 4];
    std::uint8_t Skip_e0;
};
static_assert(offsetof(KeyedFloatEntry, Skip_e0) == 0xe0);

struct KeyedFloatTable {
    std::uint8_t pad_0[0x90];
    ListNode* Sentinel_90;
    void* Guard_98;
};
static_assert(offsetof(KeyedFloatTable, Sentinel_90) == 0x90);
static_assert(offsetof(KeyedFloatTable, Guard_98) == 0x98);

// Result object of the keyed lookup; float at +0x9c.
struct FloatResultObject {
    std::uint8_t pad_0[0x9c];
    float Value_9c;
};
static_assert(offsetof(FloatResultObject, Value_9c) == 0x9c);

// Owner with a critical section at +0xa0 and two embedded sub-objects.
struct KeyedMemberOwner {
    std::int32_t Id_0;
    std::uint8_t pad_4[0x8 - 4];
    std::uint8_t Member_8[0x50 - 0x8];
    std::uint8_t Member_50[0xa0 - 0x50];
    CRITICAL_SECTION Lock_a0;
};
static_assert(offsetof(KeyedMemberOwner, Member_8) == 0x8);
static_assert(offsetof(KeyedMemberOwner, Member_50) == 0x50);
static_assert(offsetof(KeyedMemberOwner, Lock_a0) == 0xa0);

// Member object: container at +0x50, an object with a vtable at +0x60 and
// the int id at +0x70.
struct KeyedMemberObject {
    std::uint8_t pad_0[0x50];
    std::uint8_t Container_50[0x60 - 0x50];
    std::uint8_t Ref_60[0x70 - 0x60];
    std::int32_t Id_70;
};
static_assert(offsetof(KeyedMemberObject, Ref_60) == 0x60);
static_assert(offsetof(KeyedMemberObject, Id_70) == 0x70);

}  // namespace leaf_f

namespace leaf_f {
bool Has_Kind3_Pointer_Not_Kind1(KindOwner* self); // 0x14028b060
}

namespace leaf_f {
std::int32_t Get_Cached_Value_1C(CachedPairOwner* self); // 0x140271c80
std::int32_t Get_Cached_Value_18(CachedPairOwner* self); // 0x140271cd0
}

namespace leaf_f {
bool Get_Flag_Is_One(FlagTableOwner* self, std::int32_t index); // 0x1402824d0
}
