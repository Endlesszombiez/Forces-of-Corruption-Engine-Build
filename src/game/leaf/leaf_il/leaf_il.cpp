#include "game/leaf/leaf_il/owned_pointer_table.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/name_references.hpp"
#include <stdexcept>
// Leaf group il: STL helper instantiations (STL round, see STL_ROUND.txt).

#include "core/hook.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// ---- Records -----------------------------------------------------------------

// 0x48-byte record: two std::strings at +0 and +0x20, dword at +0x40.
struct NamePairRecord48 {
    game_stl::String First00;
    game_stl::String Second20;
    std::uint32_t Key40;
    std::uint8_t Unknown44[4];
};
static_assert(sizeof(NamePairRecord48) == 0x48);
static_assert(offsetof(NamePairRecord48, Second20) == 0x20);
static_assert(offsetof(NamePairRecord48, Key40) == 0x40);

// 0x50-byte record: two std::strings at +0 and +0x20, qwords at +0x40 and +0x48.
struct NamePairRecord50 {
    game_stl::String First00;
    game_stl::String Second20;
    std::uint64_t Qword40;
    std::uint64_t Qword48;
};
static_assert(sizeof(NamePairRecord50) == 0x50);
static_assert(offsetof(NamePairRecord50, Qword40) == 0x40);
static_assert(offsetof(NamePairRecord50, Qword48) == 0x48);

// 0x28-byte record: dword key at +0 and a 0x20-byte NameRef vector at +8.
struct DwordKeyVectorRecord28 {
    std::uint32_t Key00;
    std::uint8_t Unknown04[4];
    std::uint8_t Vector08[0x20];
};
static_assert(sizeof(DwordKeyVectorRecord28) == 0x28);
static_assert(offsetof(DwordKeyVectorRecord28, Vector08) == 0x08);

// 0x28-byte record: qword key at +0 and a 0x20-byte NameRef vector at +8.
struct QwordKeyVectorRecord28 {
    std::uint64_t Key00;
    std::uint8_t Vector08[0x20];
};
static_assert(sizeof(QwordKeyVectorRecord28) == 0x28);
static_assert(offsetof(QwordKeyVectorRecord28, Vector08) == 0x08);

// 0x38-byte list node: list link at +0, std::string at +0x10, qword at +0x30.
struct NameNode56 {
    game_stl::ListNode Link00;
    game_stl::String Name10;
    std::uint8_t Unknown30[8];
};
static_assert(sizeof(NameNode56) == 0x38);
static_assert(offsetof(NameNode56, Name10) == 0x10);

// 16-byte value copied into a list node.
struct PairValue16 {
    std::uint64_t Low00;
    std::uint64_t High08;
};
static_assert(sizeof(PairValue16) == 0x10);

// 0x20-byte list node: list link at +0, the 16-byte value at +0x10.
struct PairNode {
    game_stl::ListNode Link00;
    PairValue16 Value10;
};
static_assert(sizeof(PairNode) == 0x20);

// Vector object (first, last, end) whose element size is not recovered; the
// original frees (end - first) masked to 8 bytes.
struct ByteSpanVector {
    void* First00;
    void* Last08;
    void* End10;
};
static_assert(sizeof(ByteSpanVector) == 0x18);

// Two vectors: 16-byte elements at +0..+0x10 and 32-byte elements at +0x18..+0x28.
struct TwoBufferVectors {
    void* Bytes16_First00;
    void* Bytes16_Last08;
    void* Bytes16_End10;
    void* Bytes32_First18;
    void* Bytes32_Last20;
    void* Bytes32_End28;
};
static_assert(offsetof(TwoBufferVectors, Bytes32_First18) == 0x18);
static_assert(sizeof(TwoBufferVectors) == 0x30);

// 0x28-byte record: std::string at +0 and a dword at +0x20.
struct StringDwordRecord28 {
    game_stl::String Name00;
    std::uint32_t Key20;
    std::uint8_t Unknown24[4];
};
static_assert(sizeof(StringDwordRecord28) == 0x28);
static_assert(offsetof(StringDwordRecord28, Key20) == 0x20);

// 0x28-byte record with an owned pointer at +0x10.
struct OwnedRecord28 {
    std::uint8_t Unknown00[0x10];
    void* Owned10;
    std::uint8_t Unknown18[0x10];
};
static_assert(sizeof(OwnedRecord28) == 0x28);
static_assert(offsetof(OwnedRecord28, Owned10) == 0x10);

// Object with a std::string at +0x30 (the rest of the object is not recovered).
struct StringAt30Object {
    std::uint8_t Unknown00[0x30];
    game_stl::String Name30;
};
static_assert(offsetof(StringAt30Object, Name30) == 0x30);

// Object whose string is at +0x08 (vtable at +0).
struct AIDiagnosticsNode {
    void* Vtable00;
    game_stl::String Name08;
};
static_assert(offsetof(AIDiagnosticsNode, Name08) == 0x08);

// Table of owned 0x10-byte pointers: owner at +0 (used by 0x140673d50 only),
// item array at +8, item count at +0x10, +0x18 zeroed, and a counter at +0x20.
struct OwnedPointerTable {
    void* Owner00;
    void** Items08;
    std::uint64_t Count10;
    std::uint64_t Extra18;
    std::uint64_t Counter20;
};
static_assert(offsetof(OwnedPointerTable, Items08) == 0x08);
static_assert(offsetof(OwnedPointerTable, Count10) == 0x10);
static_assert(offsetof(OwnedPointerTable, Extra18) == 0x18);
static_assert(offsetof(OwnedPointerTable, Counter20) == 0x20);

// ---- Shared pieces -----------------------------------------------------------

// Frees a byte span vector's storage: (end - first) with the low three bits
// cleared, then nulls the three pointers. Callers check first != null.
void Tidy_Span_Vector_Mask7(ByteSpanVector* vector) {
    if (vector->First00 == nullptr) return;
    const std::uint64_t bytes = (reinterpret_cast<std::uintptr_t>(vector->End10) -
                                 reinterpret_cast<std::uintptr_t>(vector->First00)) &
                                ~std::uintptr_t{0x7};
    game_stl::Deallocate_Bytes(vector->First00, bytes);
    vector->First00 = nullptr;
    vector->Last08 = nullptr;
    vector->End10 = nullptr;
}

// Frees the nodes of a 0x38-byte name list, leaving the sentinel (head) node
// in place: the last node's next pointer is cleared, then each node after the
// head is tidied and freed with size 0x38. The caller relinks or frees the head.
// Used by both list routines (14051f470 and 1405db660).
void Free_Name_Nodes_Keep_Head(game_stl::List* list) {
    game_stl::ListNode* head = list->Head;
    head->Prev->Next = nullptr;
    NameNode56* node = reinterpret_cast<NameNode56*>(head->Next);
    while (node != nullptr) {
        NameNode56* next = reinterpret_cast<NameNode56*>(node->Link00.Next);
        game_stl::Tidy(&node->Name10);
        game_stl::Game_Delete(node, 0x38);
        node = next;
    }
}

// Clears the owned pointer table: the counter at +0x20 is counted down to
// zero (the original stores each step), +0x18 is zeroed, each non-null item
// is freed with size 0x10, the item array is freed with count * 8 bytes
// (the count, not the capacity), then the array and count are zeroed.
void Clear_Owned_Pointer_Items(OwnedPointerTable* table) {
    std::uint64_t counter = table->Counter20;
    if (counter != 0) {
        do {
            --counter;
            table->Counter20 = counter;
        } while (counter != 0);
        table->Extra18 = 0;
    }
    std::uint64_t index = table->Count10;
    while (index != 0) {
        --index;
        void* item = table->Items08[index];
        if (item != nullptr) game_stl::Game_Delete(item, 0x10);
    }
    void** items = table->Items08;
    if (items != nullptr) {
        game_stl::Deallocate_Bytes(items, table->Count10 * 8);
    }
    table->Count10 = 0;
    table->Items08 = nullptr;
}

}  // namespace

// ---- 0x1405158f0 / 0x140515990 ------------------------------------------------

// 1405158f0. Uninitialized move of [first, last) into dest, 0x48-byte records:
// each std::string is moved (its 0x20 bytes copied to dest, the source reset
// to empty), then the dword at +0x40 is copied. Returns the end of dest.
namespace {
NamePairRecord48* Relocate_Name_Pairs_0x48(NamePairRecord48* first, NamePairRecord48* last,
                                           NamePairRecord48* dest) {
    for (; first != last; ++first, ++dest) {
        dest->First00 = first->First00;
        game_stl::Construct_Empty(&first->First00);
        dest->Second20 = first->Second20;
        game_stl::Construct_Empty(&first->Second20);
        dest->Key40 = first->Key40;
    }
    return dest;
}
}  // namespace
REIMPL_REPLACE(0x1405158f0, Relocate_Name_Pairs_0x48);
namespace leaf { void* Relocate_Name_Pairs_IL(void* first,void* last,void* dest){return Relocate_Name_Pairs_0x48(static_cast<NamePairRecord48*>(first),static_cast<NamePairRecord48*>(last),static_cast<NamePairRecord48*>(dest));} }

// 140515990. Same as 1405158f0 for 0x50-byte records: two moved strings, then
// qwords at +0x40 and +0x48 are copied. Returns the end of dest.
namespace {
NamePairRecord50* Relocate_Name_Pairs_0x50(NamePairRecord50* first, NamePairRecord50* last,
                                           NamePairRecord50* dest) {
    for (; first != last; ++first, ++dest) {
        dest->First00 = first->First00;
        game_stl::Construct_Empty(&first->First00);
        dest->Second20 = first->Second20;
        game_stl::Construct_Empty(&first->Second20);
        dest->Qword40 = first->Qword40;
        dest->Qword48 = first->Qword48;
    }
    return dest;
}
}  // namespace
REIMPL_REPLACE(0x140515990, Relocate_Name_Pairs_0x50);
namespace leaf { void* Relocate_String_Pairs_IL(void* first,void* last,void* dest) noexcept{return Relocate_Name_Pairs_0x50(static_cast<NamePairRecord50*>(first),static_cast<NamePairRecord50*>(last),static_cast<NamePairRecord50*>(dest));} }

// ---- 0x140515a40 ------------------------------------------------------------

// 140515a40. std::string::_Tidy_deallocate and reset to empty. The first
// argument (rcx) is not read by the original.
namespace {
void Tidy_String_Field(std::uintptr_t /*unused rcx*/, game_stl::String* text) { game_stl::Tidy(text); }
}  // namespace
REIMPL_REPLACE(0x140515a40, Tidy_String_Field);

// ---- 0x14051f0e0 / 0x14051f300 ----------------------------------------------

// 14051f0e0. Uninitialized copy of [first, last) into dest, 0x28-byte records:
// the dword key is copied, then the NameRef vector at +8 is copy-constructed
// from the source's vector by 0x1404c3a80. Returns the end of dest. The first
// argument (rcx) is not read.
namespace {
DwordKeyVectorRecord28* Uninit_Copy_Dword_Key_Vector_28(std::uintptr_t /*unused rcx*/,
                                                        DwordKeyVectorRecord28* first,
                                                        DwordKeyVectorRecord28* last,
                                                        DwordKeyVectorRecord28* dest) {
    return static_cast<DwordKeyVectorRecord28*>(foundation::Copy_Name_Reference_Record_Range(first,last,dest,false));
}
}  // namespace
REIMPL_REPLACE(0x14051f0e0, Uninit_Copy_Dword_Key_Vector_28);

// 14051f300. As 14051f0e0 with a qword key.
namespace {
QwordKeyVectorRecord28* Uninit_Copy_Qword_Key_Vector_28(std::uintptr_t /*unused rcx*/,
                                                        QwordKeyVectorRecord28* first,
                                                        QwordKeyVectorRecord28* last,
                                                        QwordKeyVectorRecord28* dest) {
    return static_cast<QwordKeyVectorRecord28*>(foundation::Copy_Name_Reference_Record_Range(first,last,dest,true));
}
}  // namespace
REIMPL_REPLACE(0x14051f300, Uninit_Copy_Qword_Key_Vector_28);

// ---- 0x14051f470 / 0x1405db660 (list of 0x38-byte name nodes) ----------------

// 14051f470. std::list _Tidy of 0x38-byte nodes holding a std::string: the
// nodes are freed, the head node is kept and linked to itself, size is 0.
namespace {
void Tidy_Name_List(game_stl::List* list) {
    Free_Name_Nodes_Keep_Head(list);
    game_stl::ListNode* head = list->Head;
    head->Next = head;
    head->Prev = head;
    list->Size = 0;
}
}  // namespace
REIMPL_REPLACE(0x14051f470, Tidy_Name_List);

// 1405db660. std::list destructor body for 0x38-byte name nodes: as the tidy
// above, then the head node itself is freed with size 0x38.
namespace {
void Destroy_Name_List(game_stl::List* list) {
    Free_Name_Nodes_Keep_Head(list);
    game_stl::Game_Delete(list->Head, 0x38);
}
}  // namespace
REIMPL_REPLACE(0x1405db660, Destroy_Name_List);

// ---- 0x14051f6b0 ------------------------------------------------------------

// 14051f6b0. std::list push_back of a 16-byte value: a 0x20-byte node is
// allocated, the value copied to +0x10, the node linked before the sentinel.
// Throws "list too long" when the size is already 0x7ffffffffffffff.
namespace {
PairNode* List_Push_Back_Pair16(game_stl::List* list, const PairValue16* value) {
    if (list->Size == 0x7ffffffffffffff) {
        throw std::length_error("list too long");
    }
    auto* node = static_cast<PairNode*>(game_stl::Game_New(0x20));
    node->Value10 = *value;
    ++list->Size;
    game_stl::ListNode* head = list->Head;
    game_stl::ListNode* tail = head->Prev;
    node->Link00.Next = head;
    node->Link00.Prev = tail;
    head->Prev = &node->Link00;
    tail->Next = &node->Link00;
    return node;  // left in rax at the ret
}
}  // namespace
REIMPL_REPLACE(0x14051f6b0, List_Push_Back_Pair16);

// ---- 0x140532bb0 ------------------------------------------------------------

// 140532bb0. Vector tidy (frees (end - first) & ~7 bytes, nulls the pointers)
// and, when bit 0 of flags is set, a scalar delete of the 0x18-byte object.
// Returns the object.
namespace {
void* Tidy_Span_Vector_Scalar_Delete(ByteSpanVector* vector, std::uint32_t flags) {
    Tidy_Span_Vector_Mask7(vector);
    if ((flags & 1) != 0) game_stl::Game_Delete(vector, 0x18);
    return vector;
}
}  // namespace
REIMPL_REPLACE(0x140532bb0, Tidy_Span_Vector_Scalar_Delete);

// ---- 0x1405594c0 ------------------------------------------------------------

// 1405594c0. std::vector<LocomotorElement> assign-to-new-buffer: when storage
// exists, every element is destroyed (0x70 bytes each, in order) and the
// storage is freed with (end - first) bytes; then the vector takes the new
// first pointer with count and capacity in elements.
namespace {
LocomotorElement* Assign_Locomotor_Element_Array(game_stl::Vector<LocomotorElement>* vector,
                                    LocomotorElement* first, std::uint64_t count,
                                    std::uint64_t capacity) {
    if (vector->First != nullptr) {
        for (LocomotorElement* element = vector->First; element != vector->Last; ++element) {
            element->~LocomotorElement();
        }
        const std::uint64_t bytes = static_cast<std::uint64_t>(vector->End - vector->First) * 0x70;
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
    return vector->End;  // rax holds the new end at the ret
}
}  // namespace
REIMPL_REPLACE(0x1405594c0, Assign_Locomotor_Element_Array);

// ---- 0x14059fab0 ------------------------------------------------------------

// 14059fab0. Tidy of two vectors: the 32-byte-element vector at +0x18 first
// (bytes masked to 0x20), then the 16-byte-element vector at +0 (mask 0x10).
namespace {
void Tidy_Two_Buffer_Vectors(TwoBufferVectors* vectors) {
    if (vectors->Bytes32_First18 != nullptr) {
        const std::uint64_t bytes =
            (reinterpret_cast<std::uintptr_t>(vectors->Bytes32_End28) -
             reinterpret_cast<std::uintptr_t>(vectors->Bytes32_First18)) &
            ~std::uintptr_t{0x1f};
        game_stl::Deallocate_Bytes(vectors->Bytes32_First18, bytes);
        vectors->Bytes32_First18 = nullptr;
        vectors->Bytes32_Last20 = nullptr;
        vectors->Bytes32_End28 = nullptr;
    }
    if (vectors->Bytes16_First00 != nullptr) {
        const std::uint64_t bytes =
            (reinterpret_cast<std::uintptr_t>(vectors->Bytes16_End10) -
             reinterpret_cast<std::uintptr_t>(vectors->Bytes16_First00)) &
            ~std::uintptr_t{0xf};
        game_stl::Deallocate_Bytes(vectors->Bytes16_First00, bytes);
        vectors->Bytes16_First00 = nullptr;
        vectors->Bytes16_Last08 = nullptr;
        vectors->Bytes16_End10 = nullptr;
    }
}
}  // namespace
REIMPL_REPLACE(0x14059fab0, Tidy_Two_Buffer_Vectors);

// ---- 0x1405a6090 ------------------------------------------------------------

// 1405a6090. Uninitialized move of [first, last) into dest, 0x28-byte records
// (a std::string at +0, a dword at +0x20): strings are moved and the sources
// reset, the dwords copied. The destroy call on the (empty) moved-from range
// follows, as in the original; the fourth argument (r9) is not read.
// Returns the end of dest.
namespace {
StringDwordRecord28* Relocate_String_Dword_Records_0x28(StringDwordRecord28* first,
                                                        StringDwordRecord28* last,
                                                        StringDwordRecord28* dest,
                                                        std::uintptr_t /*unused r9*/) {
    StringDwordRecord28* out = dest;
    for (; first != last; ++first, ++out) {
        out->Name00 = first->Name00;
        game_stl::Construct_Empty(&first->Name00);
        out->Key20 = first->Key20;
    }
    statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(out),
                                         reinterpret_cast<std::uint8_t*>(out));
    return out;
}
}  // namespace
REIMPL_REPLACE(0x1405a6090, Relocate_String_Dword_Records_0x28);

// ---- 0x1405d79a0 / 0x140673c40 ----------------------------------------------

// 1405d79a0. Clears the element vector through 0x1405d7a50 (recovered in
// leaf_ab), then tidies the byte-span vector.
namespace {
void Clear_Elements_Then_Tidy_Span_Vector(ByteSpanVector* vector) {
    leaf::Delete_Elements_And_Clear_0x30_Entry(static_cast<void*>(vector));
    Tidy_Span_Vector_Mask7(vector);
}
}  // namespace
REIMPL_REPLACE(0x1405d79a0, Clear_Elements_Then_Tidy_Span_Vector);

// 140673c40. Clears the owned entries through 0x140679fa0 (leaf_gc), then
// tidies the byte-span vector.
namespace {
void Clear_Owned_Entries_Then_Tidy_Span_Vector(ByteSpanVector* vector) {
    leaf::Clear_Owned_Entry_Pointers(static_cast<void*>(vector));
    Tidy_Span_Vector_Mask7(vector);
}
}  // namespace
REIMPL_REPLACE(0x140673c40, Clear_Owned_Entries_Then_Tidy_Span_Vector);

// ---- 0x1406066d0 ------------------------------------------------------------

// 1406066d0. Makes the std::string at +0x30 of the object empty (size 0,
// capacity 15, the first 8 buffer bytes zeroed). Returns the object.
namespace {
void* Init_Empty_String_At_0x30(void* self) {
    auto* object = static_cast<StringAt30Object*>(self);
    std::memset(object->Name30.Buffer, 0, 8);
    object->Name30.Size = 0;
    object->Name30.Capacity = 0xf;
    return self;
}
}  // namespace
REIMPL_REPLACE(0x1406066d0, Init_Empty_String_At_0x30);

// ---- 0x14064ca30 ------------------------------------------------------------

// 14064ca30. Tidies the std::string at +0x08, then stores the AIDiagnosticsNode
// vtable (0x1408736f8) at +0. Original name unknown.
namespace {
void Tidy_AIDiagnostics_Name_Set_Vtable(void* self) {
    auto* node = static_cast<AIDiagnosticsNode*>(self);
    game_stl::Tidy(&node->Name08);
    engine::ai::Delete_Diagnostics_Node(self,0,0x30);
}
}  // namespace
REIMPL_REPLACE(0x14064ca30, Tidy_AIDiagnostics_Name_Set_Vtable);

// ---- 0x14068e6f0 ------------------------------------------------------------

// 14068e6f0. Replaces the storage of a vector of 0x28-byte records with owned
// pointers at +0x10: each record's owned pointer is released (1404c4770), the
// storage is freed with (end - first) bytes (rounded to whole records), and the
// vector takes the new first pointer with count and capacity in records.
namespace {
void Change_Owned_Record28_Array(game_stl::Vector<OwnedRecord28>* vector, OwnedRecord28* first,
                                 std::uint64_t count, std::uint64_t capacity) {
    if (vector->First != nullptr) {
        for (OwnedRecord28* record = vector->First; record != vector->Last; ++record) {
            leaf::Release_Owned_Pointer_Base(&record->Owned10);
        }
        const std::uint64_t bytes = static_cast<std::uint64_t>(vector->End - vector->First) * 0x28;
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
}
}  // namespace
REIMPL_REPLACE(0x14068e6f0, Change_Owned_Record28_Array);

// ---- 0x1406b5fb0 / 0x140673d50 ----------------------------------------------

// 1406b5fb0. Clears the owned pointer table (see Clear_Owned_Pointer_Items).
namespace {
void Clear_Owned_Pointer_Table(OwnedPointerTable* table) { Clear_Owned_Pointer_Items(table); }
}  // namespace
REIMPL_REPLACE(0x1406b5fb0, Clear_Owned_Pointer_Table);

// 140673d50. Clears the owned pointer table, then frees the owner object at
// +0 with size 0x10 (called even when the owner is null, as the original does).
namespace {
void Destroy_Owned_Pointer_Table(OwnedPointerTable* table) {
    Clear_Owned_Pointer_Items(table);
    void* owner = table->Owner00;
    table->Owner00 = nullptr;
    game_stl::Game_Delete(owner, 0x10);
}
}  // namespace
REIMPL_REPLACE(0x140673d50, Destroy_Owned_Pointer_Table);
namespace leaf { void Clear_Owned_Entries_Then_Tidy_LB_Entry(void* self) { Clear_Owned_Entries_Then_Tidy_Span_Vector(static_cast<ByteSpanVector*>(self)); } } // 0x140673c40

namespace leaf {void Replace_Weighted_Record_Storage_IL(void* v,void* p,std::uint64_t n,std::uint64_t c){Change_Owned_Record28_Array(static_cast<game_stl::Vector<OwnedRecord28>*>(v),static_cast<OwnedRecord28*>(p),n,c);}}

namespace leaf {void* Append_Pair16_IL(void* list,const void* value){return List_Push_Back_Pair16(static_cast<game_stl::List*>(list),static_cast<const PairValue16*>(value));}}

namespace leaf {void Clear_String_Int_List_IL(void* p){Tidy_Name_List(static_cast<game_stl::List*>(p));} void Destroy_String_Int_List_IL(void* p){Destroy_Name_List(static_cast<game_stl::List*>(p));}}

namespace leaf {
void Clear_Owned_Pointer_Table_Entry(void* self) {
    ::Clear_Owned_Pointer_Table(static_cast<OwnedPointerTable*>(self));
}
}

namespace leaf {void* Replace_Locomotor_Buffer_IL(void* vector,void* first,std::uint64_t count,std::uint64_t capacity){return ::Assign_Locomotor_Element_Array(static_cast<game_stl::Vector<LocomotorElement>*>(vector),static_cast<LocomotorElement*>(first),count,capacity);}}
