#pragma once
// Leaf group leaf_e: small original routines. The original class names are
// unknown for every object type here; each struct names only the fields the
// recovered routines touch, at their verified offsets.
#include <cstddef>
#include <cstdint>

namespace leaf_e {

// Holder whose byte array base pointer is at +0x10.
struct ByteArrayHolder {
    std::uint8_t pad_0[0x10];
    std::uint8_t* Bytes_10;
};
static_assert(offsetof(ByteArrayHolder, Bytes_10) == 0x10);

// Owner reaching its byte array through the holder at +0xe8.
struct BitFlagOwner {
    std::uint8_t pad_0[0xe8];
    ByteArrayHolder* Holder_e8;
};
static_assert(offsetof(BitFlagOwner, Holder_e8) == 0xe8);

// Object with a single flag byte at +0x2c.
struct Byte2cOwner {
    std::uint8_t pad_0[0x2c];
    std::uint8_t Flag_2c;
};
static_assert(offsetof(Byte2cOwner, Flag_2c) == 0x2c);

// Object with a vtable (class unknown). Its +0xb0 field links to the next
// object of the same kind.
struct VirtualObject {
    void** Vtable;
    std::uint8_t pad_8[0xb0 - 8];
    VirtualObject* Next_b0;
};
static_assert(offsetof(VirtualObject, Next_b0) == 0xb0);

// Owner with a flags byte at +0x30 and a VirtualObject pointer at +0xb0.
struct FlaggedChainOwner {
    std::uint8_t pad_0[0x30];
    std::uint8_t Flags_30;
    std::uint8_t pad_31[0xb0 - 0x31];
    VirtualObject* Child_b0;
};
static_assert(offsetof(FlaggedChainOwner, Flags_30) == 0x30);
static_assert(offsetof(FlaggedChainOwner, Child_b0) == 0xb0);

// Node of a list returned by a virtual call; the link is at +8.
struct LinkNode {
    std::uint8_t pad_0[8];
    void* Next_08;
};
static_assert(offsetof(LinkNode, Next_08) == 0x8);

// Pending state with two flag bytes, an int at +0x10 (copied to a global).
struct PendingState {
    std::uint8_t pad_0[0xc];
    std::uint8_t Flag_0c;
    std::uint8_t Flag_0d;
    std::int32_t Value_10;
};
static_assert(offsetof(PendingState, Flag_0c) == 0xc);
static_assert(offsetof(PendingState, Flag_0d) == 0xd);
static_assert(offsetof(PendingState, Value_10) == 0x10);

// Entry of an intrusive std::list<ListedObject*> (MSVC layout: next, prev,
// value). The list head is a sentinel node.
struct ListedObject;
struct ListNode {
    ListNode* Next_00;
    ListNode* Prev_08;
    ListedObject* Value_10;
};
static_assert(offsetof(ListNode, Value_10) == 0x10);

// Object stored in an ObjectListOwner list: int key at +0, an int at +0x9c,
// and a hidden flag byte at +0xe0 (nonzero entries are skipped by lookups).
struct ListedObject {
    std::int32_t Key_00;
    std::uint8_t pad_4[0x9c - 4];
    std::int32_t Field_9c;
    std::uint8_t pad_a0[0xe0 - 0xa0];
    std::uint8_t Hidden_e0;
};
static_assert(offsetof(ListedObject, Key_00) == 0x0);
static_assert(offsetof(ListedObject, Field_9c) == 0x9c);
static_assert(offsetof(ListedObject, Hidden_e0) == 0xe0);

// Owner of an intrusive list: sentinel head at +0x90, element count at +0x98.
struct ObjectListOwner {
    std::uint8_t pad_0[0x90];
    ListNode* Head_90;
    std::uint64_t Count_98;
};
static_assert(offsetof(ObjectListOwner, Head_90) == 0x90);
static_assert(offsetof(ObjectListOwner, Count_98) == 0x98);
// 0x1401c2960. First visible dialog entry with this key, or null.
ListedObject* ObjectList_Find_By_Key(ObjectListOwner* self, std::int32_t key);

// Entry found by name; only the int at +0x9c is touched here.
struct NamedEntry {
    std::uint8_t pad_0[0x9c];
    std::int32_t Field_9c;
};
static_assert(offsetof(NamedEntry, Field_9c) == 0x9c);

// Mode-dependent box: float values, an int mode at +0x44, and a sub-object at
// +0xb4 that is passed by address (its size is not needed here).
struct ModeBox {
    std::uint8_t pad_0[0x30];
    float Value_30;
    float Value_34;
    float Factor_38;
    std::uint8_t pad_3c[0x44 - 0x3c];
    std::int32_t Mode_44;
    float Value_48;
    float Value_4c;
    float Value_50;
    float Value_54;
    float Value_58;
    float Value_5c;
    std::uint8_t pad_60[0xb4 - 0x60];
    std::uint8_t Sub_b4;
};
static_assert(offsetof(ModeBox, Value_30) == 0x30);
static_assert(offsetof(ModeBox, Factor_38) == 0x38);
static_assert(offsetof(ModeBox, Mode_44) == 0x44);
static_assert(offsetof(ModeBox, Value_48) == 0x48);
static_assert(offsetof(ModeBox, Value_5c) == 0x5c);
static_assert(offsetof(ModeBox, Sub_b4) == 0xb4);

}  // namespace leaf_e
