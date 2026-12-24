#include "game/audio/animation_database.hpp"
#include "game/foundation/type_directory_records.hpp"
// Leaf group ik: STL helper instantiations (STL round, see STL_ROUND.txt).

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// Frees the buffer [first, end) the way the original does: the byte count is
// End - First with its low bits cleared (mask is ~3 or ~0xf), then it goes to
// the aligned deallocation.
void Deallocate_Rounded(void* first, void* end, std::uintptr_t mask) {
    const std::uint64_t bytes = static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(end) - reinterpret_cast<std::uintptr_t>(first)) & mask;
    game_stl::Deallocate_Bytes(first, bytes);
}

// std::string::clear() as inlined here: size becomes 0 and the first byte is
// zeroed only for heap buffers (capacity >= 16); small buffers are left alone.
void Clear_String_Like_Original(game_stl::String* text) {
    text->Size = 0;
    if (text->Capacity >= 0x10) text->Pointer[0] = 0;
}

// Resets a std::map/_Tree head node to the empty tree (parent, left, right all
// point at the head).
void Reset_Tree_Head(statics::TreeNodeLayout* head) {
    head->Parent = head;
    head->Left = head;
    head->Right = head;
}

// Byte-buffer vector (First, Last, End); the element type is not known because
// the tidy path never runs element destructors.
struct ByteBufferVector {
    std::uint8_t* First;
    std::uint8_t* Last;
    std::uint8_t* End;
};
static_assert(sizeof(ByteBufferVector) == 0x18);
static_assert(offsetof(ByteBufferVector, End) == 0x10);

// 140369d10. Frees a byte-buffer vector (End - First rounded down to 4) and
// clears its three pointers. Original name unknown.
void Tidy_Byte_Buffer_Vector(ByteBufferVector* vector) {
    if (vector->First == nullptr) return;
    Deallocate_Rounded(vector->First, vector->End, ~std::uintptr_t{3});
    vector->First = nullptr;
    vector->Last = nullptr;
    vector->End = nullptr;
}

// 0x18-byte record whose first qword is an owned pointer.
struct OwnedRecord18 {
    void* Owned;
    std::uint8_t Unknown_08[0x10];
};
static_assert(sizeof(OwnedRecord18) == 0x18);

// 140369e90. std::vector of OwnedRecord18: each owned pointer is released
// through leaf::Release_Owned_Pointer_Base, then the storage is freed.
void Tidy_Owned_Vector_18(game_stl::Vector<OwnedRecord18>* vector) {
    if (vector->First == nullptr) return;
    for (OwnedRecord18* record = vector->First; record != vector->Last; ++record) {
        leaf::Release_Owned_Pointer_Base(&record->Owned);
    }
    game_stl::Free_Storage(vector);
}

// 0x74-byte element. Its destructor (0x1401f9440 at +0x10) is an empty routine
// in the original, so no per-element work is needed here.
struct Record74 {
    std::uint8_t Unknown_00[0x74];
};
static_assert(sizeof(Record74) == 0x74);

// 14037e490. std::vector of Record74: runs the (empty) element destructor for
// each element, then frees the storage.
void Tidy_Record74_Vector(game_stl::Vector<Record74>* vector) {
    if (vector->First == nullptr) return;
    for (Record74* record = vector->First; record != vector->Last; ++record) {
        tiny::Do_Nothing();
    }
    game_stl::Free_Storage(vector);
}

// 140380250. Tidies a Record74 vector, then rebinds it to the caller's buffer:
// First = first, Last = first + count, End = first + capacity. Returns the new
// End (the original leaves it in rax).
void* Rebind_Record74_Vector(game_stl::Vector<Record74>* vector, Record74* first, std::uint64_t count, std::uint64_t capacity) {
    Tidy_Record74_Vector(vector);
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
    return vector->End;
}

// 0x38-byte record: five dwords at +0..+0x14, a std::string at +0x18.
struct Record38Name24 {
    std::uint32_t A;
    std::uint32_t B;
    std::uint32_t C;
    std::uint32_t D;
    std::uint32_t E;
    std::uint8_t Unknown_14[4];
    game_stl::String Name;
};
static_assert(sizeof(Record38Name24) == 0x38);
static_assert(offsetof(Record38Name24, Name) == 0x18);

// 140388680. Uninitialized move of Record38Name24 from [first, last) to dest.
// The string moves by two 16-byte copies, then the source is reset to empty.
// Returns the end of the destination range.
void* Move_Records_Name24(Record38Name24* first, Record38Name24* last, Record38Name24* dest) {
    Record38Name24* out = dest;
    for (Record38Name24* in = first; in != last; ++in, ++out) {
        out->A = in->A;
        out->B = in->B;
        out->C = in->C;
        out->D = in->D;
        out->E = in->E;
        out->Name.Pointer = nullptr;
        out->Name.Size = 0;
        out->Name.Capacity = 0;
        std::memcpy(&out->Name.Buffer, &in->Name.Buffer, 16);
        std::memcpy(&out->Name.Size, &in->Name.Size, 16);
        game_stl::Construct_Empty(&in->Name);
    }
    return out;
}

// 0x38-byte node header of a std::map<..., 0x38 nodes> (the value is trivial).
// 1403c5db0. Tidies a map: the nodes are erased from the root down (right
// subtree recursively, then the node, then the left spine), then the head node
// is freed. The map object holds the head pointer at +0. Original name unknown.
void Clear_Map_0x38(void* map) {
    auto* head = *static_cast<statics::TreeNodeLayout**>(map);
    statics::TreeNodeLayout* node = head->Parent;
    if (node->IsNil == 0) {
        do {
            statics::Erase_Tree_Trivial<0x38>(map, map, node->Right);
            statics::TreeNodeLayout* left = node->Left;
            game_stl::Game_Delete(node, 0x38);
            node = left;
        } while (node->IsNil == 0);
    }
    game_stl::Game_Delete(head, 0x38);
}

// 16-byte element of a vector of Holder20 pointers' storage.
struct Elem16 {
    std::uint8_t Unknown_00[0x10];
};
static_assert(sizeof(Elem16) == 0x10);

// 0x20-byte object: a qword, then a vector of Elem16 at +8.
struct Holder20 {
    std::uint64_t Unknown_00;
    game_stl::Vector<Elem16> Items;
};
static_assert(sizeof(Holder20) == 0x20);
static_assert(offsetof(Holder20, Items) == 8);

// 1403ef3f0. Destroys every Holder20 referenced by the vector (frees its Elem16
// storage with the 16-byte rounding, zeroes the storage fields, deletes the
// holder), then sets Last back to First. The outer storage is kept.
void Clear_Holder_Pointer_Vector_Impl(game_stl::Vector<Holder20*>* vector) {
    for (std::size_t i = 0; i < vector->size(); ++i) {
        Holder20* holder = vector->First[i];
        if (holder == nullptr) continue;
        if (holder->Items.First != nullptr) {
            Deallocate_Rounded(holder->Items.First, holder->Items.End, ~std::uintptr_t{0xf});
        }
        holder->Items.First = nullptr;
        holder->Items.Last = nullptr;
        holder->Items.End = nullptr;
        game_stl::Game_Delete(holder, 0x20);
    }
    vector->Last = vector->First;
}

// 1403f2d10. Uninitialized fill of count dwords with *value; returns the end of
// the filled range. A zero value goes through memset.
void* Uninitialized_Fill_N_Dword(void* /*unused_rcx*/, std::uint32_t* destination, std::uint64_t count, const std::uint32_t* value) {
    if (*value == 0) {
        foundation::Fill_Bytes( destination, std::int32_t{0}, count * 4);
        return destination + count;
    }
    for (std::uint64_t i = 0; i < count; ++i) {
        destination[i] = *value;
    }
    return destination + count;
}

// 0x30-byte element: std::string at +0, then two qwords at +0x20 and +0x28.
struct StringRecord30 {
    game_stl::String Name;
    std::uint64_t Extra20;
    std::uint64_t Extra28;
};
static_assert(sizeof(StringRecord30) == 0x30);
static_assert(offsetof(StringRecord30, Extra20) == 0x20);

// 1404074e0. Uninitialized move of StringRecord30 from [first, last) to dest:
// each string moves (the source becomes empty) and the two qwords are copied.
// Then the (empty) destination range goes through Destroy_Range_Strings<0x30>.
// Returns the end of the destination range.
void* Move_String_Records_30(StringRecord30* first, StringRecord30* last, StringRecord30* dest, void* /*allocator*/) {
    return foundation::Move_Type_Directory_Records(first,last,dest,nullptr);
}

// 0x30-byte list node: next, prev, then a std::string at +0x10.
struct StringListNode30 {
    game_stl::ListNode Link;
    game_stl::String Name;
};
static_assert(sizeof(StringListNode30) == 0x30);

// 1404075e0. Clears a std::list of StringListNode30 (sentinel-based): the last
// node's next is cleared, every node's string is tidied and the node deleted,
// then the sentinel is deleted. The list's head pointer and size are not reset
// here.
void Clear_String_List(game_stl::List* list) {
    foundation::Destroy_Type_Directory_Filenames(list);
}

// Object with a flag byte, a std::string at +8, a map (head at +0x28, size at
// +0x30) and a second map (head at +0x38, size at +0x40).
struct NameAndTwoMaps {
    std::uint8_t Flag;
    std::uint8_t Unknown_01[7];
    game_stl::String Name;
    statics::TreeNodeLayout* Map2Head;
    std::uint64_t Map2Size;
    statics::TreeNodeLayout* Map1Head;
    std::uint64_t Map1Size;
};
static_assert(sizeof(NameAndTwoMaps) == 0x48);
static_assert(offsetof(NameAndTwoMaps, Name) == 0x8);
static_assert(offsetof(NameAndTwoMaps, Map2Head) == 0x28);
static_assert(offsetof(NameAndTwoMaps, Map1Head) == 0x38);

// 140471530. Clears the object: flag byte zeroed, the name cleared, the map at
// +0x38 erased (0x50-byte nodes, value destructor 0x14001ec10) and its head
// reset, then the map at +0x28 erased (0x30-byte nodes) and its head reset.
// The heads are kept; only the sizes are zeroed. Original name unknown.
void Clear_Name_And_Two_Maps(NameAndTwoMaps* self) {
    self->Flag = 0;
    Clear_String_Like_Original(&self->Name);
    statics::Erase_Tree<0x14001ec10, 0x20, 0x50>(&self->Map1Head, &self->Map1Head, self->Map1Head->Parent);
    Reset_Tree_Head(self->Map1Head);
    self->Map1Size = 0;

    statics::TreeNodeLayout* head2 = self->Map2Head;
    statics::TreeNodeLayout* node = head2->Parent;
    if (node->IsNil == 0) {
        do {
            statics::Erase_Tree_Trivial<0x30>(&self->Map2Head, &self->Map2Head, node->Right);
            statics::TreeNodeLayout* left = node->Left;
            game_stl::Game_Delete(node, 0x30);
            node = left;
        } while (node->IsNil == 0);
    }
    Reset_Tree_Head(head2);
    self->Map2Size = 0;
}

// 0x38-byte record: three dwords at +0, zero padding, a std::string at +0x10,
// a qword at +0x30.
struct Record38Name16 {
    std::uint32_t A;
    std::uint32_t B;
    std::uint32_t C;
    std::uint8_t Unknown_0c[4];
    game_stl::String Name;
    std::uint64_t Tail;
};
static_assert(sizeof(Record38Name16) == 0x38);
static_assert(offsetof(Record38Name16, Name) == 0x10);
static_assert(offsetof(Record38Name16, Tail) == 0x30);

// 140476b60. Uninitialized move of Record38Name16 from [first, last) to dest;
// returns the end of the destination range.
void* Move_Records_Name16(Record38Name16* first, Record38Name16* last, Record38Name16* dest) {
    Record38Name16* out = dest;
    for (Record38Name16* in = first; in != last; ++in, ++out) {
        out->A = in->A;
        out->B = in->B;
        out->Name.Pointer = nullptr;
        out->Name.Size = 0;
        out->Name.Capacity = 0;
        out->C = in->C;
        std::memcpy(&out->Name.Buffer, &in->Name.Buffer, 16);
        std::memcpy(&out->Name.Size, &in->Name.Size, 16);
        game_stl::Construct_Empty(&in->Name);
        out->Tail = in->Tail;
    }
    return out;
}

// Object with a flag byte, a std::string at +8, a qword at +0x28 and a map
// (head at +0x30, size at +0x38).
struct NameAndMap30 {
    std::uint8_t Flag;
    std::uint8_t Unknown_01[7];
    game_stl::String Name;
    std::uint64_t Unknown_28;
    statics::TreeNodeLayout* Head;
    std::uint64_t Size;
};
static_assert(sizeof(NameAndMap30) == 0x40);
static_assert(offsetof(NameAndMap30, Head) == 0x30);

// 140477030. Clears the object: flag zeroed, name cleared, the qword at +0x28
// zeroed, the map at +0x30 erased (0x28 value offset, 0x40-byte nodes through
// 0x140476c00) and its head reset, size zeroed. Original name unknown.
void Clear_Name_And_Map30(NameAndMap30* self) {
    audio::Clear_Animation_Mapper(*reinterpret_cast<audio::Animation_Mapper*>(self));
}

// Object holding three std::strings at +0, +0x20 and +0x40, then two qwords.
struct ThreeStringObject {
    game_stl::String Name00;
    game_stl::String Name20;
    game_stl::String Name40;
    std::uint64_t Unknown_60;
    std::uint64_t Unknown_68;
};
static_assert(sizeof(ThreeStringObject) == 0x70);
static_assert(offsetof(ThreeStringObject, Name20) == 0x20);
static_assert(offsetof(ThreeStringObject, Name40) == 0x40);

// 140477f60. Constructs the three empty strings and zeroes the two qwords.
// The original's capacity >= 16 branch after the Name40 setup is never taken
// (its capacity was just stored as 15), so it is not reproduced.
void* Construct_Three_Strings(ThreeStringObject* self) {
    self->Name00.Capacity = 0xf;
    self->Name00.Pointer = nullptr;
    self->Name20.Pointer = nullptr;
    self->Name40.Pointer = nullptr;
    self->Unknown_60 = 0;
    self->Unknown_68 = 0;
    self->Name00.Size = 0;
    self->Name20.Capacity = 0xf;
    self->Name40.Capacity = 0xf;
    self->Name20.Size = 0;
    self->Name20.Buffer[0] = 0;
    self->Name40.Size = 0;
    self->Name40.Buffer[0] = 0;
    return self;
}

// 14047d720. Tidies the three strings (Name40, then Name20, then Name00).
void Tidy_Three_Strings(ThreeStringObject* self) {
    game_stl::Tidy(&self->Name40);
    game_stl::Tidy(&self->Name20);
    game_stl::Tidy(&self->Name00);
}

// Object with two std::strings at +0 and +0x20; the two members at +0x60 and
// +0x70 have empty destructors (0x1401f9440).
struct TwoStringObject {
    game_stl::String Name00;
    game_stl::String Name20;
    std::uint8_t Unknown_40[0x30];
};
static_assert(sizeof(TwoStringObject) == 0x70);

// 140481940. Runs the two (empty) member destructors, then tidies Name20 and
// Name00.
void Tidy_Two_Strings(TwoStringObject* self) {
    tiny::Do_Nothing();
    tiny::Do_Nothing();
    game_stl::Tidy(&self->Name20);
    game_stl::Tidy(&self->Name00);
}

// 0x30-byte record: a qword, a std::string at +8, a qword at +0x28.
struct Name8Record30 {
    std::uint8_t Unknown_00[8];
    game_stl::String Name;
    std::uint8_t Unknown_28[8];
};
static_assert(sizeof(Name8Record30) == 0x30);
static_assert(offsetof(Name8Record30, Name) == 0x8);

// 1404c5ac0. std::vector of Name8Record30: each string is tidied (element
// destructor 0x14001ec10 is the same string tidy), then the storage is freed.
void Tidy_Name8_Vector_30(game_stl::Vector<Name8Record30>* vector) {
    if (vector->First == nullptr) return;
    for (Name8Record30* record = vector->First; record != vector->Last; ++record) {
        game_stl::Tidy(&record->Name);
    }
    game_stl::Free_Storage(vector);
}

// 0x70-byte list node: next, prev, a std::string at +0x10, and a hash map at
// +0x30 destroyed through statics::Destroy_Hash_Map_Trivial<0x20>.
struct ListNode70 {
    game_stl::ListNode Link;
    game_stl::String Name;
    std::uint8_t Unknown_30[0x40];
};
static_assert(sizeof(ListNode70) == 0x70);
static_assert(offsetof(ListNode70, Name) == 0x10);

// 1404da170. Clears a sentinel-based list of ListNode70 nodes: the last node's
// next is cleared, then each node's hash map and string are destroyed and the
// node is deleted. The sentinel itself is kept. Original name unknown.
void Clear_Node70_List(void* /*unused_rcx*/, game_stl::ListNode* sentinel) {
    sentinel->Prev->Next = nullptr;
    auto* node = reinterpret_cast<ListNode70*>(sentinel->Next);
    while (node != nullptr) {
        auto* next = reinterpret_cast<ListNode70*>(node->Link.Next);
        statics::Destroy_Hash_Map_Trivial<0x20>(node->Unknown_30);
        game_stl::Tidy(&node->Name);
        game_stl::Game_Delete(node, 0x70);
        node = next;
    }
}

// 1404da210. Destroys one ListNode70: its hash map, its string, then deletes it.
void Destroy_Node70(void* /*unused_rcx*/, ListNode70* node) {
    statics::Destroy_Hash_Map_Trivial<0x20>(node->Unknown_30);
    game_stl::Tidy(&node->Name);
    game_stl::Game_Delete(node, 0x70);
}

// Object with a byte buffer vector at +0x18 and a 0x30-byte size.
struct ByteBufferOwner30 {
    std::uint8_t Unknown_00[0x18];
    ByteBufferVector Items;
};
static_assert(sizeof(ByteBufferOwner30) == 0x30);
static_assert(offsetof(ByteBufferOwner30, Items) == 0x18);

// 1405039c0. Releases the byte buffer of the object, zeroes its three pointers,
// then deletes the 0x30-byte object. The rcx argument is overwritten before
// use and ignored.
void Release_Byte_Buffer_Owner_And_Delete(void* /*unused_rcx*/, ByteBufferOwner30* owner) {
    if (owner->Items.First != nullptr) {
        Deallocate_Rounded(owner->Items.First, owner->Items.End, ~std::uintptr_t{3});
    }
    owner->Items.First = nullptr;
    owner->Items.Last = nullptr;
    owner->Items.End = nullptr;
    game_stl::Game_Delete(owner, 0x30);
}

// 1405137d0. Aligned deallocation of a block of bytes (std::_Deallocate tail).
void Deallocate_Bytes_Entry(void* pointer, std::uint64_t bytes) {
    game_stl::Deallocate_Bytes(pointer, bytes);
}

}  // namespace

namespace leaf {

// 1403ef3f0 entry point for the other leaf groups (untyped vector parameter).
void Clear_Holder_Pointer_Vector(void* vector) {
    Clear_Holder_Pointer_Vector_Impl(static_cast<game_stl::Vector<Holder20*>*>(vector));
}

}  // namespace leaf

REIMPL_REPLACE(0x140369d10, Tidy_Byte_Buffer_Vector);
REIMPL_REPLACE(0x140369e90, Tidy_Owned_Vector_18);
REIMPL_REPLACE(0x14037e490, Tidy_Record74_Vector);
REIMPL_REPLACE(0x140380250, Rebind_Record74_Vector);
REIMPL_REPLACE(0x140388680, Move_Records_Name24);
REIMPL_REPLACE(0x1403c5db0, Clear_Map_0x38);
REIMPL_REPLACE(0x1403ef3f0, leaf::Clear_Holder_Pointer_Vector);
REIMPL_REPLACE(0x1403f2d10, Uninitialized_Fill_N_Dword);
REIMPL_REPLACE(0x1404074e0, Move_String_Records_30);
REIMPL_REPLACE(0x1404075e0, Clear_String_List);
REIMPL_REPLACE(0x140471530, Clear_Name_And_Two_Maps);
REIMPL_REPLACE(0x140476b60, Move_Records_Name16);
REIMPL_REPLACE(0x140477030, Clear_Name_And_Map30);
REIMPL_REPLACE(0x140477f60, Construct_Three_Strings);
REIMPL_REPLACE(0x14047d720, Tidy_Three_Strings);
REIMPL_REPLACE(0x140481940, Tidy_Two_Strings);
REIMPL_REPLACE(0x1404c5ac0, Tidy_Name8_Vector_30);
REIMPL_REPLACE(0x1404da170, Clear_Node70_List);
REIMPL_REPLACE(0x1404da210, Destroy_Node70);
REIMPL_REPLACE(0x1405039c0, Release_Byte_Buffer_Owner_And_Delete);
REIMPL_REPLACE(0x1405137d0, Deallocate_Bytes_Entry);
namespace leaf { void Clear_Name_And_Two_Maps_Entry(void* self) { Clear_Name_And_Two_Maps(static_cast<NameAndTwoMaps*>(self)); } }  // 0x140471530
namespace leaf { void Destroy_Node70_Entry(void* list, void* node) { Destroy_Node70(list, static_cast<ListNode70*>(node)); } }  // 0x1404da210

namespace leaf { void Tidy_Three_Strings_KZ_Entry(void* self) { Tidy_Three_Strings(static_cast<ThreeStringObject*>(self)); } }  // 0x14047d720

namespace leaf { void Release_Byte_Buffer_Node_LA_Entry(void* list, void* node) { Release_Byte_Buffer_Owner_And_Delete(list, static_cast<ByteBufferOwner30*>(node)); } } // 0x1405039c0

namespace leaf {void* Move_Name56_Records_Entry(void* first,void* last,void* destination){return Move_Records_Name24(static_cast<Record38Name24*>(first),static_cast<Record38Name24*>(last),static_cast<Record38Name24*>(destination));}}

namespace leaf {void* Move_Name16_Records_IK(void* first,void* last,void* dest){return Move_Records_Name16(static_cast<Record38Name16*>(first),static_cast<Record38Name16*>(last),static_cast<Record38Name16*>(dest));}}

namespace leaf {void Tidy_Line_Record_Vector_IK(void* vector){Tidy_Record74_Vector(static_cast<game_stl::Vector<Record74>*>(vector));}}

namespace leaf {void* Construct_Three_String_Record_IK(void* p){return ::Construct_Three_Strings(static_cast<::ThreeStringObject*>(p));}}

namespace leaf {std::uint32_t* Fill_Dwords_IK(void* owner,void* destination,std::uint64_t count,const void* value){return static_cast<std::uint32_t*>(::Uninitialized_Fill_N_Dword(owner,static_cast<std::uint32_t*>(destination),count,static_cast<const std::uint32_t*>(value)));}}
namespace leaf {void* Rebind_Line_Record_Vector_IK(void* vector,void* first,std::uint64_t count,std::uint64_t capacity){return ::Rebind_Record74_Vector(static_cast<game_stl::Vector<Record74>*>(vector),static_cast<Record74*>(first),count,capacity);}}
