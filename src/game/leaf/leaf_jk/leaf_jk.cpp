#include "game/foundation/converter_registry.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/render/fill_rect.hpp"
#include "game/gui/resource_script.hpp"
#include "game/render/window_state.hpp"
// Leaf group jk: small original routines from leaf_jk/ASSIGNMENT.txt that earlier
// workers skipped. Callees are called directly through their public names or the
// leaf:: entry points, the msvc_stl helpers, or original runtime code with
// reimpl::call. Original names are unknown for most of them; the names describe
// what each routine does.
#include "game/foundation/byte_memory.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/net/bit_stream.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

// Hash of a game std::string (leaf_a/string_hash.cpp, global symbol).
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name);

// game::crc32_words (game/crc32.cpp): CRC-32 of `bytes` bytes, continuing `previous`.
namespace game {
std::uint32_t crc32_words(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}

namespace leaf {
void Free_Named_Object_IZ_Entry(void* list, void* node);     // 0x140144c90 (leaf_iz)
void* Copy_Object_Key_Record_Entry(void* destination, const void* source);  // 0x1404ad4a0 (leaf_d)
}  // namespace leaf

namespace {

float From_Bits(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

}  // namespace

namespace leaf {

// ---- 0x1401a4bb0 -------------------------------------------------------------
// std::vector<std::uint32_t>::_Reallocate_exactly. Allocates storage for
// new_capacity dwords, copies the old bytes (last - first) into it, then resets the
// vector to that storage (0x140048380 returns its result, which is the new first).
struct Dword_Vector_JK {
    std::uint8_t* First;
    std::uint8_t* Last;
    std::uint8_t* End;
};
static_assert(sizeof(Dword_Vector_JK) == 0x18);



// ---- 0x1401c2bf0 -------------------------------------------------------------
// Looks up the placed entry with the key (its flag byte at +0xe0 must be clear) in
// the owner's entry list, then asks the entry table (leaf::Find_Entry_By_Name, given
// the name) for a record and returns the entry's (x, y) at +0xb8/+0xbc plus the
// record's floats at +0x44/+0x48. Writes zeros when nothing matches. Returns out.
struct Placed_Entry_JK {
    std::int32_t Key;  // +0x00
    std::uint8_t Pad_04[0xb4];
    float X_B8;  // +0xb8
    float Y_BC;  // +0xbc
    std::uint8_t Pad_C0[0x20];
    std::uint8_t Inactive_E0;  // +0xe0: nonzero skips the entry
};
static_assert(offsetof(Placed_Entry_JK, X_B8) == 0xb8);
static_assert(offsetof(Placed_Entry_JK, Inactive_E0) == 0xe0);

struct Placed_Node_JK {
    game_stl::ListNode Link;
    Placed_Entry_JK* Value;  // +0x10
};
static_assert(offsetof(Placed_Node_JK, Value) == 0x10);

struct Placed_Owner_JK {
    std::uint8_t Pad_00[0x90];
    game_stl::List Entries_90;  // +0x90 head and size
};
static_assert(offsetof(Placed_Owner_JK, Entries_90) == 0x90);

struct Found_Record_JK {
    std::uint8_t Pad_00[0x44];
    float X_44;  // +0x44
    float Y_48;  // +0x48
};
static_assert(offsetof(Found_Record_JK, Y_48) == 0x48);

float* Find_Placed_Offset_JK(void* self, float* out, std::int32_t key, const void* name) {
    auto* owner = static_cast<Placed_Owner_JK*>(self);
    out[0] = 0.0f;
    out[1] = 0.0f;
    if (owner->Entries_90.Size != 0) {
        game_stl::ListNode* head = owner->Entries_90.Head;
        game_stl::ListNode* node = head->Next;
        if (node != head) {
            Placed_Entry_JK* entry = nullptr;
            for (;;) {
                entry = static_cast<Placed_Node_JK*>(static_cast<void*>(node))->Value;
                if (entry->Inactive_E0 == 0 && entry->Key == key) break;
                node = node->Next;
                if (node == head) return out;
            }
            if (entry != nullptr) {
                auto* found = static_cast<Found_Record_JK*>(Find_Entry_By_Name(entry, static_cast<const std::string*>(name)));
                if (found != nullptr) {
                    out[0] = entry->X_B8 + found->X_44;
                    out[1] = entry->Y_BC + found->Y_48;
                }
            }
        }
    }
    return out;
}
REIMPL_REPLACE(0x1401c2bf0, leaf::Find_Placed_Offset_JK);

// ---- 0x1401c9a40 -------------------------------------------------------------
// std::list::_Tidy for nodes of 0x18 bytes: the last node's next is cleared first,
// then every node from the first one is deleted, and the head is made self-linked
// with size 0.
void Clear_Node18_List_JK(void* self) {
    auto* list = static_cast<game_stl::List*>(self);
    game_stl::ListNode* head = list->Head;
    head->Prev->Next = nullptr;
    game_stl::ListNode* node = head->Next;
    while (node != nullptr) {
        game_stl::ListNode* next = node->Next;
        game_stl::Game_Delete(node, 0x18);
        node = next;
    }
    head->Next = head;
    head->Prev = head;
    list->Size = 0;
}
REIMPL_REPLACE(0x1401c9a40, leaf::Clear_Node18_List_JK);

// ---- 0x1401cacb0 -------------------------------------------------------------
// Find in a hashed map keyed by a dword. The hash is Park-Miller (multiplier 16807,
// Schrage) of (key ^ 0xdeadbeef) & 0x7fffffff, masked into the bucket table. Each
// bucket is a [first, last] range of a list sorted by ascending key. Writes the node
// with the key (or the largest key below it, rejected unless equal) to *out, else the
// sentinel. Returns out.
struct Dword_Key_Node_JK {
    Dword_Key_Node_JK* Next;      // +0x00
    Dword_Key_Node_JK* Previous;  // +0x08
    std::int32_t Key;             // +0x10 (only the low dword is compared)
    std::uint32_t Key_High;       // +0x14
    std::uint64_t Value;          // +0x18
};
static_assert(sizeof(Dword_Key_Node_JK) == 0x20);

struct Dword_Key_Bucket_JK {
    Dword_Key_Node_JK* First;
    Dword_Key_Node_JK* Last;
};

struct Dword_Key_Map_JK {
    std::uint8_t Pad_00[8];
    Dword_Key_Node_JK* Sentinel_08;  // +0x08
    std::uint64_t Count_10;          // +0x10
    Dword_Key_Bucket_JK* Buckets_18; // +0x18
    std::uint8_t Pad_20[0x10];
    std::uint64_t Mask_30;           // +0x30
};
static_assert(offsetof(Dword_Key_Map_JK, Buckets_18) == 0x18);
static_assert(offsetof(Dword_Key_Map_JK, Mask_30) == 0x30);

void** Find_Node_By_Dword_Key_JK(void* self, void** out, const std::uint32_t* key_pointer) {
    auto* map = static_cast<Dword_Key_Map_JK*>(self);
    auto** result = reinterpret_cast<Dword_Key_Node_JK**>(out);
    const std::uint32_t key = *key_pointer;
    const std::uint32_t seed = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = seed / 0x1f31du;
    const std::uint32_t remainder = seed % 0x1f31du;
    std::int32_t hash = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (hash < 0) hash += 0x7fffffff;
    const std::uint64_t index = static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)) & map->Mask_30;
    Dword_Key_Bucket_JK* bucket = &map->Buckets_18[index];
    Dword_Key_Node_JK* sentinel = map->Sentinel_08;
    Dword_Key_Node_JK* last = bucket->Last;
    if (last != sentinel) {
        Dword_Key_Node_JK* current = last;
        for (;;) {
            if (current->Key <= static_cast<std::int32_t>(key)) {
                if (current->Key < static_cast<std::int32_t>(key)) current = nullptr;
                if (current == nullptr) current = sentinel;
                *result = current;
                return out;
            }
            if (current == bucket->First) break;
            current = current->Previous;
        }
    }
    *result = sentinel;
    return out;
}
REIMPL_REPLACE(0x1401cacb0, leaf::Find_Node_By_Dword_Key_JK);

// ---- 0x1401e0330 -------------------------------------------------------------
// Two fixed tables of { text, code } pairs (16-byte entries; a zero code ends the
// table). The first table matches when its text occurs inside the argument (strstr);
// the second needs an equal string. Returns the code, or 0 when nothing matches.
std::int32_t Find_Text_Code_JK(const char* text) {
    return engine::gui::script::Find_Code(text);
}
REIMPL_REPLACE(0x1401e0330, leaf::Find_Text_Code_JK);

// ---- 0x14020a8c0 -------------------------------------------------------------
// Owner links: a doubly linked ring (Next/Previous) plus a singly linked chain
// (Chain) headed at the owner's +0x08. Every link whose target matches the head's
// target is unlinked, its target's count is decremented and its state set to
// 0xfffffc19, and the link (0x28 bytes) is freed.
struct Owner_Target_JK {
    std::uint8_t Pad_00[0x30];
    std::int32_t Count_30;  // +0x30
    std::uint32_t Pad_34;
    std::int32_t State_38;  // +0x38
};
static_assert(offsetof(Owner_Target_JK, State_38) == 0x38);

struct Owner_Link_JK {
    Owner_Link_JK* Next;          // +0x00
    Owner_Link_JK* Previous;      // +0x08
    Owner_Link_JK* Chain;         // +0x10
    std::uint64_t Pad_18;
    Owner_Target_JK* Target_20;   // +0x20
};
static_assert(sizeof(Owner_Link_JK) == 0x28);

struct Owner_Links_JK {
    std::uint8_t Pad_00[8];
    Owner_Link_JK* Head_08;  // +0x08
};

void Unlink_Owner_Links_JK(void* self) {
    auto* owner = static_cast<Owner_Links_JK*>(self);
    for (;;) {
        Owner_Link_JK* cursor = owner->Head_08;
        if (cursor == nullptr) return;
        Owner_Target_JK* target = cursor->Target_20;
        Owner_Link_JK* previous = nullptr;
        Owner_Link_JK* current = nullptr;
        do {
            current = cursor;
            if (current->Target_20 == target) {
                current->Next->Previous = current->Previous;
                current->Previous->Next = current->Next;
                if (previous == nullptr) {
                    owner->Head_08 = current->Chain;
                } else {
                    previous->Chain = current->Chain;
                }
                game_stl::Deallocate_Bytes(current, 0x28);
                target->Count_30 = target->Count_30 - 1;
                target->State_38 = static_cast<std::int32_t>(0xfffffc19u);
                break;
            }
            cursor = current->Chain;
            previous = current;
        } while (current->Chain != nullptr);
    }
}
REIMPL_REPLACE(0x14020a8c0, leaf::Unlink_Owner_Links_JK);

// ---- 0x140221940 -------------------------------------------------------------
// Frees a null-terminated chain of 0x30-byte nodes. Each node owns a byte vector at
// +0x18 (storage size (end - begin) rounded down to 8); the chain's count (through
// a pointer) is set to 0 first. The first argument is not read.
struct Chain_Node_JK {
    Chain_Node_JK* Next;  // +0x00
    std::uint8_t Pad_08[0x10];
    game_stl::Vector<std::uint8_t> Storage_18;  // +0x18
};
static_assert(sizeof(Chain_Node_JK) == 0x30);
static_assert(offsetof(Chain_Node_JK, Storage_18) == 0x18);

struct Chain_JK {
    Chain_Node_JK* Head_00;      // +0x00
    std::uint64_t* Count_08;     // +0x08
};

void Free_Chain_Nodes_JK(void* unused, void* chain_pointer) {
    engine::signals::Free_Deferred_Chain(unused,chain_pointer);
}
REIMPL_REPLACE(0x140221940, leaf::Free_Chain_Nodes_JK);

// ---- 0x1402377f0 -------------------------------------------------------------
// Scales 27 floats in place: values 0..2 by pi, 3..11 by 2*pi/3, 12..26 by pi/4.
// The original does the same single-precision multiplies, four at a time, with
// constants read from .rdata: 0x40490fdc, 0x40060a91 and 0x3f490fd8.
void Scale_Float_Groups_JK(float* values) {
    const float pi = From_Bits(0x40490fdcu);
    const float two_pi_thirds = From_Bits(0x40060a91u);
    const float pi_quarters = From_Bits(0x3f490fd8u);
    for (int index = 0; index < 3; ++index) values[index] = values[index] * pi;
    for (int index = 3; index < 12; ++index) values[index] = values[index] * two_pi_thirds;
    for (int index = 12; index < 27; ++index) values[index] = values[index] * pi_quarters;
}
REIMPL_REPLACE(0x1402377f0, leaf::Scale_Float_Groups_JK);

// ---- 0x14023af60 -------------------------------------------------------------
// DatabaseUIntConversionClass destructor body: sets the vtable, then removes the
// object from the registry list (0x140b09358, count at +8) and from its hash bucket
// (buckets at 0x140b09368, mask 0x140b09380, hash of the name at +0x10), then frees
// the 0x38-byte registry node through leaf::Free_Named_Object_IZ_Entry.
struct Registry_Node_JK {
    Registry_Node_JK* Next;      // +0x00
    Registry_Node_JK* Previous;  // +0x08
    game_stl::String Name_10;    // +0x10
    void* Owner_30;              // +0x30
};
static_assert(sizeof(Registry_Node_JK) == 0x38);

struct Registry_Bucket_JK {
    Registry_Node_JK* First;
    Registry_Node_JK* Last;
};

void Unregister_DatabaseUInt_JK(void* self) {foundation::Install_Conversion_Base_Table(self);foundation::Erase_Conversion_Owner(reinterpret_cast<std::uint64_t>(self));}
REIMPL_REPLACE(0x14023af60, leaf::Unregister_DatabaseUInt_JK);

// ---- 0x14024c3c0 -------------------------------------------------------------
// Resets a vector of 0x20-byte records: frees the old storage ((end - begin) rounded
// down to 0x20) when there is any, then sets begin, end = begin + count records and
// end of storage = begin + capacity records.
void Reset_Records32_JK(void* vector_pointer, void* first, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<std::uint8_t>*>(vector_pointer);
    if (vector->First != nullptr) {
        const std::uintptr_t bytes = (reinterpret_cast<std::uintptr_t>(vector->End) - reinterpret_cast<std::uintptr_t>(vector->First)) & ~std::uintptr_t{0x1f};
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    auto* begin = static_cast<std::uint8_t*>(first);
    vector->First = begin;
    vector->Last = begin + count * 0x20;
    vector->End = begin + capacity * 0x20;
}
REIMPL_REPLACE(0x14024c3c0, leaf::Reset_Records32_JK);

// ---- 0x14025c3c0 -------------------------------------------------------------
// Moves `count` qwords of the container's data (at +0x08) from index src to index
// dst. With bit 31 of the flags word (+0x14) set, the original tail-calls memmove and
// returns its result. Otherwise it copies element by element, forward when dst <= src
// and backward otherwise; the returned rax is the last element it loaded. A zero
// count returns 0 here; the original returns whatever rax held on entry.
struct Qword_Store_JK {
    std::uint8_t Pad_00[8];
    std::uint64_t* Data_08;  // +0x08
    std::uint8_t Pad_10[4];
    std::uint32_t Flags_14;  // +0x14 bit 31: use memmove
};
static_assert(offsetof(Qword_Store_JK, Flags_14) == 0x14);

std::uintptr_t Move_Qword_Range_JK(void* self, std::int32_t dst, std::int32_t src, std::uint32_t count) {
    auto* store = static_cast<Qword_Store_JK*>(self);
    if (count == 0) return 0;
    std::uint64_t* data = store->Data_08;
    if ((store->Flags_14 & 0x80000000u) != 0) {
        const auto bytes = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count)) * 8);
        return reinterpret_cast<std::uintptr_t>(foundation::Move_Bytes( data + static_cast<std::int64_t>(dst),
                                                                     data + static_cast<std::int64_t>(src), bytes));
    }
    if (static_cast<std::int32_t>(count) <= 0) return 0;
    std::uint64_t last = 0;
    const auto total = static_cast<std::int64_t>(static_cast<std::int32_t>(count));
    if (dst <= src) {
        for (std::int64_t index = 0; index < total; ++index) {
            last = data[src + index];
            data[dst + index] = last;
        }
    } else {
        for (std::int64_t index = total - 1; index >= 0; --index) {
            last = data[src + index];
            data[dst + index] = last;
        }
    }
    return static_cast<std::uintptr_t>(last);
}
REIMPL_REPLACE(0x14025c3c0, leaf::Move_Qword_Range_JK);

// ---- 0x14025d470 -------------------------------------------------------------
// Destroys an object: its dword vector at +0x88 (storage (end - begin) rounded down to
// 4, then cleared), the string vector at +0x28 (Tidy_Vector_Of_Strings_IY), then the
// string at +0x00.
struct Object_Dwords_JK {
    game_stl::String Name_00;                    // +0x00
    std::uint8_t Pad_20[8];
    std::uint8_t Strings_28[0x60];               // +0x28 string vector
    game_stl::Vector<std::uint32_t> Dwords_88;   // +0x88
};
static_assert(offsetof(Object_Dwords_JK, Strings_28) == 0x28);
static_assert(offsetof(Object_Dwords_JK, Dwords_88) == 0x88);

void Destroy_Object_Dwords_JK(void* self) {
    auto* object = static_cast<Object_Dwords_JK*>(self);
    auto& dwords = object->Dwords_88;
    if (dwords.First != nullptr) {
        const std::uintptr_t bytes = (reinterpret_cast<std::uintptr_t>(dwords.End) - reinterpret_cast<std::uintptr_t>(dwords.First)) & ~std::uintptr_t{3};
        game_stl::Deallocate_Bytes(dwords.First, bytes);
        dwords.First = nullptr;
        dwords.Last = nullptr;
        dwords.End = nullptr;
    }
    Tidy_Vector_Of_Strings_IY(object->Strings_28);
    game_stl::Tidy(&object->Name_00);
}
REIMPL_REPLACE(0x14025d470, leaf::Destroy_Object_Dwords_JK);



// ---- 0x140268200 -------------------------------------------------------------
// FillRectClass constructor: runs the DrawPrimitive base constructor, sets the
// primary vtable, clears the dword at +0x48, sets the secondary vtable at +0x40,
// stores the four floats (+0x1c..+0x28) and copies the 16-byte rect to +0x08.

void* FillRect_Construct_JK(void* self, float first, float second, float third, float fourth, const void* rect) {
    return engine::graphics::Construct_Fill_Rect(self,first,second,third,fourth,rect);
}
REIMPL_REPLACE(0x140268200, leaf::FillRect_Construct_JK);

// ---- 0x14027ec50 -------------------------------------------------------------
// std::map::_Tidy for 0x40-byte tree nodes with a value at +0x28: erases the tree
// under the head, resets the head to self-linked, clears the count and flags, erases
// the (now empty) tree again and frees the head (0x40 bytes).
struct Tree_Map_JK {
    std::uint8_t Pad_00[8];
    statics::TreeNodeLayout* Head_08;  // +0x08
    std::uint64_t Count_10;            // +0x10
    std::uint64_t Field_18;            // +0x18
    std::uint16_t Flag_20;             // +0x20
};
static_assert(offsetof(Tree_Map_JK, Head_08) == 0x08);
static_assert(offsetof(Tree_Map_JK, Flag_20) == 0x20);

void Tidy_Tree_Map_JK(void* self) {
    auto* map = static_cast<Tree_Map_JK*>(self);
    statics::TreeNodeLayout* head = map->Head_08;
    statics::Erase_Tree<0x140084f90, 0x28, 0x40>(&map->Head_08, &map->Head_08, head->Parent);
    head->Parent = head;
    head->Left = head;
    head->Right = head;
    map->Count_10 = 0;
    map->Field_18 = 0;
    map->Flag_20 = 0;
    statics::Erase_Tree<0x140084f90, 0x28, 0x40>(&map->Head_08, &map->Head_08, map->Head_08->Parent);
    game_stl::Game_Delete(map->Head_08, 0x40);
}
REIMPL_REPLACE(0x14027ec50, leaf::Tidy_Tree_Map_JK);

// ---- 0x140281540 -------------------------------------------------------------
// Appends a copy of every key record of the source list (non-empty) to the
// destination list, in order. Each copy is a 0x40-byte node: list link, a flag byte
// at +0x10, a dword at +0x14, an int at +0x18 and an ObjectKeyRecord at +0x20.
struct Key_Record_JK {
    std::int32_t ObjectId;  // +0x00
    std::uint32_t Pad_04;
    void* Type;             // +0x08
    std::uint64_t Key;      // +0x10
    std::int32_t Extra;     // +0x18
    std::uint32_t Pad_1c;
};
static_assert(sizeof(Key_Record_JK) == 0x20);

struct Key_Node_JK {
    game_stl::ListNode Link;  // +0x00
    std::uint8_t Flag_10;     // +0x10
    std::uint8_t Pad_11[3];
    std::uint32_t Field_14;   // +0x14
    std::int32_t Field_18;    // +0x18
    std::uint8_t Pad_1c[4];
    Key_Record_JK Record_20;  // +0x20
};
static_assert(sizeof(Key_Node_JK) == 0x40);
static_assert(offsetof(Key_Node_JK, Record_20) == 0x20);

void Copy_Key_Record_List_JK(void* source_pointer, void* destination_pointer) {
    auto* source = static_cast<game_stl::List*>(source_pointer);
    auto* destination = static_cast<game_stl::List*>(destination_pointer);
    if (destination == nullptr) return;
    game_stl::ListNode* source_head = source->Head;
    if (source_head->Next == source_head) return;
    auto* node = static_cast<Key_Node_JK*>(static_cast<void*>(source_head->Next));
    do {
        game_stl::ListNode* destination_head = destination->Head;
        if (destination->Size == 0x3ffffffffffffffu) reimpl::call<void>(0x1407408dc, "list too long");
        auto* copy = static_cast<Key_Node_JK*>(game_stl::Game_New(0x40));
        copy->Flag_10 = node->Flag_10;
        copy->Field_14 = node->Field_14;
        copy->Field_18 = node->Field_18;
        Copy_Object_Key_Record_Entry(&copy->Record_20, &node->Record_20);
        destination->Size += 1;
        game_stl::ListNode* tail = destination_head->Prev;
        copy->Link.Next = destination_head;
        copy->Link.Prev = tail;
        destination_head->Prev = &copy->Link;
        tail->Next = &copy->Link;
        node = static_cast<Key_Node_JK*>(static_cast<void*>(node->Link.Next));
    } while (static_cast<void*>(node) != static_cast<void*>(source->Head));
}
REIMPL_REPLACE(0x140281540, leaf::Copy_Key_Record_List_JK);

// ---- 0x140285e40 -------------------------------------------------------------
// Removes every key record whose Field_14 is below the registry value (unsigned
// compare), clearing its record and freeing the node. Returns true when any was
// removed.
bool Prune_Key_Record_List_JK(void* list_pointer) {
    auto* list = static_cast<game_stl::List*>(list_pointer);
    const std::uint32_t threshold = static_cast<std::uint32_t>(Get_Registry_Value10());
    std::int32_t removed = 0;
    game_stl::ListNode* head = list->Head;
    if (head->Next != head) {
        auto* node = static_cast<Key_Node_JK*>(static_cast<void*>(head->Next));
        do {
            game_stl::ListNode* next = node->Link.Next;
            if (node->Field_14 < threshold) {
                node->Link.Prev->Next = next;
                next->Prev = node->Link.Prev;
                list->Size = list->Size - 1;
                Clear_Object_Key_Record(&node->Record_20);
                game_stl::Game_Delete(node, 0x40);
                removed += 1;
            }
            node = static_cast<Key_Node_JK*>(static_cast<void*>(next));
        } while (static_cast<void*>(node) != static_cast<void*>(list->Head));
    }
    return removed > 0;
}
REIMPL_REPLACE(0x140285e40, leaf::Prune_Key_Record_List_JK);

}  // namespace leaf
