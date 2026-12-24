#include "game/render/cull_tree.hpp"
// Leaf group ij: STL helper instantiations (STL round, see STL_ROUND.txt).

#include "core/hook.hpp"
#include "game/leaf/leaf_ij/leaf_api_ij.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// 0xc-byte element: three dwords copied by value.
struct Dword_Triple {
    std::uint32_t Word00;
    std::uint32_t Word04;
    std::uint32_t Word08;
};
static_assert(sizeof(Dword_Triple) == 0xc);

// 0x10-byte element: a qword, a dword and a byte cleared by the tidy loop.
struct Element16_Record {
    std::uint64_t Unknown00;
    std::uint32_t Unknown08;
    std::uint8_t Unknown0C;
    std::uint8_t Unknown0D[3];
};
static_assert(sizeof(Element16_Record) == 0x10);

// 10-byte element (stride 10 in every vector helper that uses it).
struct Stride10_Record {
    std::uint8_t Unknown[10];
};
static_assert(sizeof(Stride10_Record) == 10);

// 0x90-byte element (vector storage reset).
struct Record_90 {
    std::uint8_t Unknown[0x90];
};
static_assert(sizeof(Record_90) == 0x90);

// Vector of qwords at +0x18 (the element type is not identified).
struct Qword_Storage_Owner {
    std::uint8_t Unknown00[0x18];
    game_stl::Vector<std::uint64_t> Storage;
};
static_assert(offsetof(Qword_Storage_Owner, Storage) == 0x18);
static_assert(sizeof(Qword_Storage_Owner) == 0x30);

// Three qword vectors at +0x18, +0x68 and +0xb8, object size 0xf0.
struct Three_Qword_Vector_Owner {
    std::uint8_t Unknown00[0x18];
    game_stl::Vector<std::uint64_t> Vector_18;
    std::uint8_t Unknown30[0x38];
    game_stl::Vector<std::uint64_t> Vector_68;
    std::uint8_t Unknown80[0x38];
    game_stl::Vector<std::uint64_t> Vector_B8;
    std::uint8_t UnknownD0[0x20];
};
static_assert(offsetof(Three_Qword_Vector_Owner, Vector_18) == 0x18);
static_assert(offsetof(Three_Qword_Vector_Owner, Vector_68) == 0x68);
static_assert(offsetof(Three_Qword_Vector_Owner, Vector_B8) == 0xb8);
static_assert(sizeof(Three_Qword_Vector_Owner) == 0xf0);

// Object with two std::string members: 0x8 (tidied second) and 0x30 (tidied first).
struct Two_String_Record {
    std::uint8_t Unknown00[0x8];
    game_stl::String Text_08;
    std::uint8_t Unknown28[0x8];
    game_stl::String Text_30;
};
static_assert(offsetof(Two_String_Record, Text_08) == 0x8);
static_assert(offsetof(Two_String_Record, Text_30) == 0x30);

// Element of a list searched by min key. Payload at node +0x10.
struct Min_Key_Payload {
    std::uint8_t Unknown00[0x20];
    std::uint32_t Key_Unsigned_20;
    std::int32_t Key_Signed_24;
};
static_assert(offsetof(Min_Key_Payload, Key_Unsigned_20) == 0x20);
static_assert(offsetof(Min_Key_Payload, Key_Signed_24) == 0x24);

struct Min_Key_Node {
    Min_Key_Node* Next;
    std::uint8_t Unknown08[0x8];
    Min_Key_Payload* Payload;
};
static_assert(offsetof(Min_Key_Node, Payload) == 0x10);

struct Min_Key_Owner {
    std::uint8_t Unknown00[0x18];
    Min_Key_Node* Head;
    std::uint64_t Count;
};
static_assert(offsetof(Min_Key_Owner, Head) == 0x18);
static_assert(offsetof(Min_Key_Owner, Count) == 0x20);

// std::map node of 0x50 bytes; the header's Parent field is the root.
struct Map_Node_Record {
    Map_Node_Record* Left;
    Map_Node_Record* Parent;
    Map_Node_Record* Right;
    std::uint8_t Unknown18;
    std::uint8_t IsNil;
    std::uint8_t Unknown1A[2];
    std::uint32_t Key;
    std::uint64_t Value[6];
};
static_assert(sizeof(Map_Node_Record) == 0x50);
static_assert(offsetof(Map_Node_Record, IsNil) == 0x19);
static_assert(offsetof(Map_Node_Record, Key) == 0x1c);
static_assert(offsetof(Map_Node_Record, Value) == 0x20);

// Frees a qword vector's storage when it has any (the element size is 8, so
// the byte count is (end - first) rounded down to 8, as in Free_Storage).
void Free_Qword_Storage_If_Allocated(game_stl::Vector<std::uint64_t>* storage) {
    if (storage->First == nullptr) return;
    game_stl::Free_Storage(storage);
}

// Comparator used by the median-of-three helper: the context is passed by
// address, the two elements are the element addresses.
bool Compare_Pointers(void* context, void* second, void* first) {
    return leaf::Is_Third_Farther_From_Origin_Entry(context, second, first);
}

// 14019c910. std::vector<Dword_Triple> copy constructor: the new vector
// holds exactly the source's element count, allocated through the vector
// allocator (statics::Allocate<0xc>), then the elements are copied by value.
// Returns this.
game_stl::Vector<Dword_Triple>* Copy_Construct_Dword_Triple_Vector(game_stl::Vector<Dword_Triple>* self,
                                                                 const game_stl::Vector<Dword_Triple>* source) {
    self->First = nullptr;
    self->Last = nullptr;
    self->End = nullptr;
    const Dword_Triple* source_first = source->First;
    const Dword_Triple* source_last = source->Last;
    if (source_first != source_last) {
        const std::uint64_t count = static_cast<std::uint64_t>(source_last - source_first);
        auto* destination = static_cast<Dword_Triple*>(statics::Allocate<0xc>(self, count));
        self->First = destination;
        self->End = destination + count;
        for (const Dword_Triple* element = source_first; element != source_last; ++element, ++destination) {
            *destination = *element;
        }
        self->Last = destination;
    }
    return self;
}

// 1401a4c20. std::vector<Stride10_Record>::_Tidy: frees the storage and
// clears the three pointers when the vector has storage.
void Tidy_Stride10_Vector(game_stl::Vector<Stride10_Record>* vector) {
    if (vector->First == nullptr) return;
    game_stl::Free_Storage(vector);
}

// 1401a4d10. Deallocates count stride-10 elements at pointer. The first
// argument (rcx) is never read by the original.
void Deallocate_Stride10_Array(std::uintptr_t /*unused_rcx*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 10);
}

// 14020f590. Frees the qword storage at +0x18 and clears its three pointers.
void Tidy_Qword_Storage_At_18(Qword_Storage_Owner* owner) {
    Free_Qword_Storage_If_Allocated(&owner->Storage);
}

// 1402116d0. Frees the three qword vectors at +0xb8, +0x68 and +0x18 (in that
// order), then deletes the object (0xf0 bytes) when bit 0 of flags is set.
// Returns this.
Three_Qword_Vector_Owner* Teardown_Three_Qword_Vectors(Three_Qword_Vector_Owner* self, std::uint32_t flags) {return static_cast<Three_Qword_Vector_Owner*>(engine::graphics::Delete_Cull_Node_Bank(self,flags));}

// 14022d320. Scans the node list at owner +0x18 (count at +0x20) and writes
// the best node to *out: the first node with the smallest signed key at
// payload +0x24, ties broken by the smallest unsigned key at +0x20 (strict
// comparisons, so the first of equal nodes wins). Empty list: the head.
// Returns out.
Min_Key_Node** Find_Min_Key_Node(Min_Key_Owner* owner, Min_Key_Node** out) {
    Min_Key_Node* head = owner->Head;
    if (owner->Count == 0) {
        *out = head;
        return out;
    }
    Min_Key_Node* best = head;
    Min_Key_Payload* best_payload = nullptr;
    for (Min_Key_Node* node = head->Next; node != head; node = node->Next) {
        Min_Key_Payload* payload = node->Payload;
        if (best == head || payload->Key_Signed_24 < best_payload->Key_Signed_24 ||
            (payload->Key_Signed_24 == best_payload->Key_Signed_24 &&
             payload->Key_Unsigned_20 < best_payload->Key_Unsigned_20)) {
            best = node;
            best_payload = payload;
        }
    }
    *out = best;
    return out;
}

// 140298de0. Median-of-three over three pointer-sized elements, as the MSVC
// std::sort helper arranges them, with the comparator's context passed by
// value (copied to a local whose address the comparator receives).
void Median_Of_Three_Pointers(std::uint64_t* first, std::uint64_t* second, std::uint64_t* third,
                              std::uint64_t context) {
    std::uint64_t comparator_context = context;
    std::uint64_t value = 0;
    if (Compare_Pointers(&comparator_context, second, first)) {
        value = *second;
        *second = *first;
        *first = value;
    }
    if (Compare_Pointers(&comparator_context, third, second)) {
        value = *third;
        *third = *second;
        *second = value;
        if (Compare_Pointers(&comparator_context, second, first)) {
            *second = *first;
            *first = value;
        }
    }
}

// 1402daab0. Zeroes every 16-byte element (qword, dword and byte fields) and
// frees the storage; clears the three pointers when the vector has storage.
void Clear_And_Free_Element16_Vector(game_stl::Vector<Element16_Record>* vector) {
    if (vector->First == nullptr) return;
    if (vector->First != vector->Last) {
        for (Element16_Record* element = vector->First; element != vector->Last; ++element) {
            element->Unknown00 = 0;
            element->Unknown08 = 0;
            element->Unknown0C = 0;
        }
    }
    game_stl::Free_Storage(vector);
}

// 140250eb0. Tidies the two std::string members of the record (the one at
// +0x30 first, then the one at +0x8); each becomes empty with capacity 15.
// The first argument (rcx) is never read by the original.
void Tidy_Two_Strings(std::uintptr_t /*unused_rcx*/, Two_String_Record* record) {
    game_stl::Tidy(&record->Text_30);
    game_stl::Tidy(&record->Text_08);
}

// 140369cb0. Frees a singly linked list of 0x20-byte nodes ending in null:
// the node the head's Prev field points at gets a null Next (end of the
// walk), every node after the head is freed, then the head itself.
void Free_List_Nodes(game_stl::List* list) {
    game_stl::ListNode* head = list->Head;
    head->Prev->Next = nullptr;
    game_stl::ListNode* node = head->Next;
    while (node != nullptr) {
        game_stl::ListNode* next = node->Next;
        game_stl::Game_Delete(node, 0x20);
        node = next;
    }
    game_stl::Game_Delete(list->Head, 0x20);
}

// 1401d4920. Frees the old storage (when it has any), then sets the vector to
// the new storage: last = first + size, end = first + capacity (elements).
Record_90* Reset_Record90_Storage(game_stl::Vector<Record_90>* vector, Record_90* first, std::uint64_t size,
                            std::uint64_t capacity) {
    if (vector->First != nullptr) game_stl::Free_Storage(vector);
    vector->First = first;
    vector->Last = first + size;
    vector->End = first + capacity;
    return vector->End;  // rax holds the new end at the ret
}

// 14025e6c0. std::map<std::uint32_t, six-qword value> lookup: finds the
// lower bound of *key from the root (header at the global 0x140b0a0d8). If
// that node has exactly this key, its 0x30-byte value is copied to out and
// true is returned.


}  // namespace

REIMPL_REPLACE(0x14019c910, Copy_Construct_Dword_Triple_Vector);
REIMPL_REPLACE(0x1401a4c20, Tidy_Stride10_Vector);
REIMPL_REPLACE(0x1401a4d10, Deallocate_Stride10_Array);
REIMPL_REPLACE(0x14020f590, Tidy_Qword_Storage_At_18);
REIMPL_REPLACE(0x14022d320, Find_Min_Key_Node);
REIMPL_REPLACE(0x140298de0, Median_Of_Three_Pointers);
REIMPL_REPLACE(0x1402daab0, Clear_And_Free_Element16_Vector);
REIMPL_REPLACE(0x140250eb0, Tidy_Two_Strings);
REIMPL_REPLACE(0x140369cb0, Free_List_Nodes);
REIMPL_REPLACE(0x1401d4920, Reset_Record90_Storage);
namespace leaf { void* Copy_Construct_Dword_Triple_Vector_Entry(void* self, const void* source) { return Copy_Construct_Dword_Triple_Vector(static_cast<game_stl::Vector<Dword_Triple>*>(self), static_cast<const game_stl::Vector<Dword_Triple>*>(source)); } }  // 0x14019c910
namespace leaf { void Tidy_Two_Strings_KX_Entry(void* unused, void* record) { Tidy_Two_Strings(reinterpret_cast<std::uintptr_t>(unused), static_cast<Two_String_Record*>(record)); } }  // 0x140250eb0
namespace leaf { void Tidy_Stride10_Vector_LL_Entry(void* self) { Tidy_Stride10_Vector(static_cast<game_stl::Vector<Stride10_Record>*>(self)); } }  // 0x1401a4c20

namespace leaf { void Median_Of_Three_Pointers_LR_Entry(void* a, void* b, void* c, std::uint64_t context) { ::Median_Of_Three_Pointers(static_cast<std::uint64_t*>(a), static_cast<std::uint64_t*>(b), static_cast<std::uint64_t*>(c), context); } } // 0x140298de0
