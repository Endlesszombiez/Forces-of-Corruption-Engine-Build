#pragma once
// Leaf group leaf_c: small original routines. The original class names are
// unknown for every object type here; each struct names only the fields the
// recovered routines touch, at their verified offsets.
#include <cstddef>
#include <cstdint>

#include "game/io/dynamic_vector.hpp"

namespace leaf_c {

// Pointer-sized list cursor (global at 0x140a16fd0): Begin/End delimit a
// void* array; Index selects the current element.
struct PointerList {
    void** Begin;
    void** End;
    std::uint8_t pad_10[0x20];
    std::int32_t Index;
};
static_assert(offsetof(PointerList, End) == 0x8);
static_assert(offsetof(PointerList, Index) == 0x30);

// Object reached through a PointerList element; int field at +0x4c.
struct IntAt4cObject {
    std::uint8_t pad_0[0x4c];
    std::int32_t Field_4c;
};
static_assert(offsetof(IntAt4cObject, Field_4c) == 0x4c);

// Object reached through a pointer array; key pointer at +0x68 and a flag
// byte at +0x3c0.
struct Keyed68Object {
    std::uint8_t pad_0[0x68];
    void* Key_68;
    std::uint8_t pad_70[0x3c0 - 0x70];
    std::uint8_t Flag_3c0;
};
static_assert(offsetof(Keyed68Object, Key_68) == 0x68);
static_assert(offsetof(Keyed68Object, Flag_3c0) == 0x3c0);

// Owner of a void* array at +0x48 with its int count at +0x50.
struct PointerArrayOwner {
    std::uint8_t pad_0[0x48];
    void** Items;
    std::int32_t Count;
};
static_assert(offsetof(PointerArrayOwner, Items) == 0x48);
static_assert(offsetof(PointerArrayOwner, Count) == 0x50);

// Owner of a Keyed68Object* array at +0x20 with its int count at +0x28.
struct KeyedArrayOwner {
    std::uint8_t pad_0[0x20];
    Keyed68Object** Items;
    std::int32_t Count;
};
static_assert(offsetof(KeyedArrayOwner, Items) == 0x20);
static_assert(offsetof(KeyedArrayOwner, Count) == 0x28);

// 72-byte entry; original type unknown.
struct Entry72 {
    std::uint8_t bytes[72];
};
static_assert(sizeof(Entry72) == 72);

// Owner of a 72-byte entry array at +0x1c0.
struct Entry72Owner {
    std::uint8_t pad_0[0x1c0];
    Entry72* Entries;
};
static_assert(offsetof(Entry72Owner, Entries) == 0x1c0);

// Object with an int kind at +0x18.
struct Kind18Object {
    std::uint8_t pad_0[0x18];
    std::int32_t Kind;
};
static_assert(offsetof(Kind18Object, Kind) == 0x18);

// Owner of a DynamicVectorClass<void*> pointer at +0x2d0.
struct DynamicVectorOwner {
    std::uint8_t pad_0[0x2d0];
    DynamicVectorClass<void*>* List;
};
static_assert(offsetof(DynamicVectorOwner, List) == 0x2d0);

// Node in a parent chain (+0x28); slots at +0x48 indexed by the caller.
struct ParentSlotNode {
    std::uint8_t pad_0[0x28];
    ParentSlotNode* Parent;
    std::uint8_t pad_30[0x18];
    std::uint64_t Slots[1];  // indexed beyond 1 by callers
};
static_assert(offsetof(ParentSlotNode, Parent) == 0x28);
static_assert(offsetof(ParentSlotNode, Slots) == 0x48);

// Node in a parent chain (+0x88) with a flags byte at +0xc0.
struct FlagNode {
    std::uint8_t pad_0[0x88];
    FlagNode* Parent;
    std::uint8_t pad_90[0x30];
    std::uint8_t Flags;
};
static_assert(offsetof(FlagNode, Parent) == 0x88);
static_assert(offsetof(FlagNode, Flags) == 0xc0);

// Table entry (16 bytes): first qword is a bitmap pointer.
struct BitTableEntry {
    std::uint8_t* Bits;
    std::uint8_t pad_8[8];
};
static_assert(sizeof(BitTableEntry) == 16);

// Owner of the bitmap table; entry 0 sits at +0x750.
struct BitTableOwner {
    std::uint8_t pad_0[0x750];
    BitTableEntry Tables[1];  // indexed beyond 1 by callers
};
static_assert(offsetof(BitTableOwner, Tables) == 0x750);

// 72-byte entry (index * 9 * 8 in the original) of the global table at
// 0x140a174e8; first qword is the value.
struct Table72Entry {
    std::uint64_t Value;
    std::uint8_t pad_8[64];
};
static_assert(sizeof(Table72Entry) == 72);

// Object whose fields are returned by address from Select_Field_By_Current.
struct TaggedNode {
    std::uint8_t pad_0[0xa8];
    std::uint8_t Field_a8[0x40];
    std::uint8_t Field_e8[0x10];
    std::uint8_t Field_f8[0x10];
    std::uint8_t Flag_108;
    std::uint8_t pad_109[0x20a8 - 0x109];
    std::uint8_t Flag_20a8;
};
static_assert(offsetof(TaggedNode, Field_a8) == 0xa8);
static_assert(offsetof(TaggedNode, Field_e8) == 0xe8);
static_assert(offsetof(TaggedNode, Field_f8) == 0xf8);
static_assert(offsetof(TaggedNode, Flag_108) == 0x108);
static_assert(offsetof(TaggedNode, Flag_20a8) == 0x20a8);

// Original name unknown for all functions below.
void* Item_After_Match(PointerArrayOwner* self, void* key);                       // 0x14028aa00
bool Kind_Is_1_2_Or_4(Kind18Object* self);                                        // 0x14028af60
Entry72* Entry72_At(Entry72Owner* self, std::int32_t index);                      // 0x1402ad080
void* Current_Pointer(PointerList* self);                                         // 0x140294a40
std::int32_t Current_Pointer_Field_4C(PointerList* self);                         // 0x140294a70
Keyed68Object* Find_By_Key68(KeyedArrayOwner* self, void* key);                   // 0x140294d30
void* Vector_Element_Or_Null(DynamicVectorOwner* self, std::int32_t index);       // 0x140396cb0
std::uint64_t Root_Slot(ParentSlotNode* self, std::int32_t index);                // 0x14034c770
bool Has_Flag2_In_Chain(FlagNode* self);                                          // 0x14034ce60
bool Bit_Test_Table(BitTableOwner* self, std::int32_t bit, std::int32_t table);   // 0x140370320
std::uint64_t Global_Table72_Value(std::int32_t index);                           // 0x140347b50
void* Select_Field_By_Current(TaggedNode* self, std::uint8_t flag);               // 0x14033e340

}  // namespace leaf_c
