#pragma once
// Leaf group leaf_h: small original routines. The original class names are
// unknown for every object type here; each struct names only the fields the
// recovered routines touch, at their verified offsets.
#include <cstddef>
#include <cstdint>

namespace leaf_h {

// Pointer array with Begin at +0x10 and End at +0x18 (byte span / 8 = count).
struct PointerSpanOwner {
    std::uint8_t pad_0[0x10];
    void** Begin_10;
    void** End_18;
};
static_assert(offsetof(PointerSpanOwner, Begin_10) == 0x10);
static_assert(offsetof(PointerSpanOwner, End_18) == 0x18);

// Owner whose pointer at +0xc0 leads to a PointerArray.
struct PointerArray {
    std::uint8_t pad_0[0x10];
    void** Items_10;
    std::uint32_t Count_18;
};
static_assert(offsetof(PointerArray, Items_10) == 0x10);
static_assert(offsetof(PointerArray, Count_18) == 0x18);

struct PointerHolderOwner {
    std::uint8_t pad_0[0xc0];
    PointerArray* Array_c0;
};
static_assert(offsetof(PointerHolderOwner, Array_c0) == 0xc0);

// Owner -> sub-object at +0x28 -> table at +0x1e8. The table is indexed by a
// 1-based slot number 1..76 (0x4c as the highest valid value).
struct SlotTable {
    std::uint8_t pad_0[0x8];
    std::int32_t Value_8[0x4d];
    std::int32_t Value_13c[0x4d];
    std::uint8_t Flag_270[0x4d];
};
static_assert(offsetof(SlotTable, Value_8) == 0x8);
static_assert(offsetof(SlotTable, Value_13c) == 0x13c);
static_assert(offsetof(SlotTable, Flag_270) == 0x270);

struct SlotSub {
    std::uint8_t pad_0[0x1e8];
    SlotTable* Table_1e8;
};
static_assert(offsetof(SlotSub, Table_1e8) == 0x1e8);

struct SlotOwner {
    std::uint8_t pad_0[0x28];
    SlotSub* Sub_28;
};
static_assert(offsetof(SlotOwner, Sub_28) == 0x28);

// Object whose child at +0x2b0 has a flag byte at +0x337.
struct ReleasableChild {
    std::uint8_t pad_0[0x337];
    std::uint8_t Flag_337;
};
static_assert(offsetof(ReleasableChild, Flag_337) == 0x337);

struct ReleasableObject {
    std::uint8_t pad_0[0x2b0];
    ReleasableChild* Child_2b0;
};
static_assert(offsetof(ReleasableObject, Child_2b0) == 0x2b0);

// Owner with two value fields (+0x60, +0x88) and two inline blocks whose
// addresses are passed to a helper (+0x68 and +0x90).
struct PairFieldsOwner {
    std::uint8_t pad_0[0x60];
    std::uint64_t Value_60;
    std::uint8_t Block_68[0x20];
    std::uint64_t Value_88;
    std::uint8_t Block_90[8];
};
static_assert(offsetof(PairFieldsOwner, Value_60) == 0x60);
static_assert(offsetof(PairFieldsOwner, Block_68) == 0x68);
static_assert(offsetof(PairFieldsOwner, Value_88) == 0x88);
static_assert(offsetof(PairFieldsOwner, Block_90) == 0x90);

// Two-int span: a start and a length.
struct IntSpan {
    std::int32_t First_0;
    std::int32_t Second_4;
};
static_assert(sizeof(IntSpan) == 8);

// Global limit object (pointer at 0x140b15418) with an int at +0x10.
struct LimitObject {
    std::uint8_t pad_0[0x10];
    std::int32_t Limit_10;
};
static_assert(offsetof(LimitObject, Limit_10) == 0x10);

// Key record: an int id at 0, a pointer-sized value at 8, a pointer-sized
// value at 0x10 (-2 is a wildcard) and an int at 0x18.
struct RecordKey {
    std::int32_t Id_0;
    std::uint64_t Ptr_8;
    std::uint64_t Value_10;
    std::int32_t Value_18;
};
static_assert(offsetof(RecordKey, Ptr_8) == 0x8);
static_assert(offsetof(RecordKey, Value_10) == 0x10);
static_assert(offsetof(RecordKey, Value_18) == 0x18);

// Source object for RecordKey: an int at +0x50 and a pointer-sized value at +0x298.
struct RecordSource {
    std::uint8_t pad_0[0x50];
    std::int32_t Field_50;
    std::uint8_t pad_54[0x298 - 0x54];
    std::uint64_t Field_298;
};
static_assert(offsetof(RecordSource, Field_50) == 0x50);
static_assert(offsetof(RecordSource, Field_298) == 0x298);

// 13-dword (52-byte) record copied by value.
struct ToolTipInfo {
    std::uint32_t Words[13];
};
static_assert(sizeof(ToolTipInfo) == 0x34);

// 52-byte record: two 3-dword vectors, then zero fields and a 0x3fffff
// sentinel at 0x2c (written as a qword in the original). The zero fields are
// dword arrays so the struct keeps 4-byte alignment (size 0x34).
struct Record52 {
    std::uint32_t First_0[3];
    std::uint32_t Second_c[3];
    std::uint32_t Zero_18[4];
    std::uint32_t Zero_28;
    std::uint32_t Sentinel_2c;
    std::uint32_t Zero_30;
};
static_assert(offsetof(Record52, Second_c) == 0xc);
static_assert(offsetof(Record52, Zero_18) == 0x18);
static_assert(offsetof(Record52, Sentinel_2c) == 0x2c);
static_assert(sizeof(Record52) == 0x34);

// Default record: seven zeroed qwords, an int from a global at +0x38, then
// zeroed fields through +0x44.
struct DefaultRecord {
    std::uint64_t Zero_0[7];
    std::int32_t Default_38;
    std::int32_t Zero_3c;
    std::int32_t Zero_40;
    std::uint8_t Zero_44;
};
static_assert(offsetof(DefaultRecord, Default_38) == 0x38);
static_assert(offsetof(DefaultRecord, Zero_40) == 0x40);
static_assert(offsetof(DefaultRecord, Zero_44) == 0x44);

// Record with five zeroed qwords, two 0x3fffff sentinels at +0x28 and +0x2c,
// and zeroed fields at +0x30, +0x38 and +0x40. Offset 0x3c is not written.
struct SentinelRecord {
    std::uint64_t Zero_0[5];
    std::uint32_t Sentinel_28;
    std::uint32_t Sentinel_2c;
    std::uint64_t Zero_30;
    std::uint32_t Zero_38;
    std::uint8_t pad_3c[4];
    std::uint64_t Zero_40;
};
static_assert(offsetof(SentinelRecord, Sentinel_28) == 0x28);
static_assert(offsetof(SentinelRecord, Zero_30) == 0x30);
static_assert(offsetof(SentinelRecord, Zero_40) == 0x40);

// Owner of a 52-byte element vector (Begin at +0x18, End at +0x20) and an
// int cursor at +0x60.
struct Entries52Owner {
    std::uint8_t pad_0[0x18];
    void* Begin_18;
    void* End_20;
    std::uint8_t pad_28[0x60 - 0x28];
    std::int32_t Cursor_60;
};
static_assert(offsetof(Entries52Owner, Begin_18) == 0x18);
static_assert(offsetof(Entries52Owner, End_20) == 0x20);
static_assert(offsetof(Entries52Owner, Cursor_60) == 0x60);

// Node of an MSVC-style tree keyed by a 32-bit hash (Key at +0x1c, Value at
// +0x20). The header node's Parent is the root.
struct HashNode {
    HashNode* Left_0;
    HashNode* Parent_8;
    HashNode* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
    std::uint8_t pad_1a[2];
    std::uint32_t Key_1c;
    std::uint32_t Value_20;
};
static_assert(offsetof(HashNode, Right_10) == 0x10);
static_assert(offsetof(HashNode, IsNil_19) == 0x19);
static_assert(offsetof(HashNode, Key_1c) == 0x1c);
static_assert(offsetof(HashNode, Value_20) == 0x20);

// Original names unknown for all functions below.
void* Pointer_Span_At_Or_Null(PointerSpanOwner* self, std::uint32_t index);                 // 0x14041b450
bool Slot_Flag_Clear_Or_Value_Ordered(SlotOwner* self, std::int32_t index);                 // 0x14042f7a0
bool Slot_Value_Nonpositive(SlotOwner* self, std::int32_t index);                           // 0x14042f8e0
void* Holder_Pointer_At_Or_Null(void*, PointerHolderOwner* self, std::uint32_t index);      // 0x140432710
std::uint32_t Hashed_Name_Value(const char* name);                                          // 0x14045c3f0
void Release_Self_And_Child(ReleasableObject* self);                                        // 0x14048cf20
bool Test_Object_Against_Owner(PairFieldsOwner* self, void* object);                        // 0x14048e290
RecordKey* Key_Init_From_Source(RecordKey* self, const RecordSource* source,
                                std::uint64_t value_10, std::int32_t value_18);             // 0x1404ad4c0
bool Span_Sum_Within_Global_Limit(const IntSpan* span);                                     // 0x1404ad350
bool Record_Key_Equal(const RecordKey* a, const RecordKey* b);                              // 0x1404ad550
bool Record_Key_Not_Equal(const RecordKey* a, const RecordKey* b);                          // 0x1404ad580
// Same comparator for raw, possibly unaligned key storage; reads only required fields.
bool Record_Key_Not_Equal_Raw(const void* a, const void* b);
// Exact positive predicate for raw, possibly unaligned wildcard-key storage.
bool Record_Key_Equal_Raw(const void* a, const void* b);
float Random_Float_Between(float a, float b);                                               // 0x140532480
float Random_Unit();                                                                        // 0x1405324d0
ToolTipInfo* ToolTipInfo_Assign(ToolTipInfo* self, const ToolTipInfo* other);              // 0x14054e450
Record52* Construct_Record52(Record52* self, const std::uint32_t* first,
                             const std::uint32_t* second);                                  // 0x14054e4a0
DefaultRecord* Init_Default_Record(DefaultRecord* self);                                    // 0x14054e620
bool Cursor_At_Last_Or_Empty(Entries52Owner* self);                                         // 0x1405c5910
SentinelRecord* Init_Sentinel_Record(SentinelRecord* self);                                 // 0x1405c8a30

}  // namespace leaf_h
