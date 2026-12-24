#include "game/foundation/string_case.hpp"
// Leaf group ii: STL helper instantiations (STL round, see STL_ROUND.txt).

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// 0x30-byte record: an owned pointer released through 0x1404c4770, then a
// std::string.
struct OwnedNameRecord {
    void* Owned;
    std::uint64_t Unknown08;
    game_stl::String Name;
};
static_assert(sizeof(OwnedNameRecord) == 0x30);
static_assert(offsetof(OwnedNameRecord, Name) == 0x10);

// 1402c5980. std::vector<OwnedNameRecord>::_Tidy: destroys every record
// (string tidy, then the owned pointer), frees the storage and clears the
// vector.
void Tidy_Owned_Name_Vector(game_stl::Vector<OwnedNameRecord>* vector) {
    if (vector->First == nullptr) return;
    for (OwnedNameRecord* record = vector->First; record != vector->Last; ++record) {
        game_stl::Tidy(&record->Name);
        leaf::Release_Owned_Pointer_Base(&record->Owned);
    }
    game_stl::Free_Storage(vector);
}

}  // namespace

namespace leaf {void Tidy_Owned_Name_Vector_II(void* p){Tidy_Owned_Name_Vector(static_cast<game_stl::Vector<OwnedNameRecord>*>(p));}}
REIMPL_REPLACE(0x1402c5980, Tidy_Owned_Name_Vector);

namespace {

// ---------------------------------------------------------------------------
// Shared layouts
// ---------------------------------------------------------------------------

// MSVC std::_Tree node header (value bytes follow; the node size differs per
// container). Left, Parent, Right, then the color and the _Isnil flag.
struct TreeNode {
    TreeNode* Left;
    TreeNode* Parent;
    TreeNode* Right;
    std::uint8_t Color;
    std::uint8_t IsNil;
};
static_assert(offsetof(TreeNode, Parent) == 0x8);
static_assert(offsetof(TreeNode, Right) == 0x10);
static_assert(offsetof(TreeNode, Color) == 0x18);
static_assert(offsetof(TreeNode, IsNil) == 0x19);

// std::_Tree header: the sentinel head node (Parent = root) and the count.
struct TreeHeader {
    TreeNode* Head;
    std::uint64_t Size;
};
static_assert(sizeof(TreeHeader) == 0x10);

// 0x40-byte element (only its storage size matters here).
struct Blob64 {
    std::uint8_t Unknown00[0x40];
};
static_assert(sizeof(Blob64) == 0x40);

// 0x60-byte record: two std::string members and five more fields.
struct Record60 {
    game_stl::String A;
    game_stl::String B;
    std::uint64_t Unknown40;
    std::uint32_t Unknown48;
    std::uint8_t Unknown4C[4];
    std::uint64_t Unknown50;
    std::uint8_t Unknown58;
    std::uint8_t Unknown59;
    std::uint8_t Unknown5A[6];
};
static_assert(sizeof(Record60) == 0x60);
static_assert(offsetof(Record60, B) == 0x20);
static_assert(offsetof(Record60, Unknown40) == 0x40);
static_assert(offsetof(Record60, Unknown48) == 0x48);
static_assert(offsetof(Record60, Unknown50) == 0x50);
static_assert(offsetof(Record60, Unknown58) == 0x58);
static_assert(offsetof(Record60, Unknown59) == 0x59);

// 0x38-byte node owned through a pointer ring.
struct Node38 {
    std::uint8_t Unknown00[0x38];
};
static_assert(sizeof(Node38) == 0x38);

// Ring buffer of Node38 pointers: slot array, power-of-two slot count,
// start index and element count.
struct Node38Ring {
    std::uint8_t Unknown00[8];
    Node38** Slots;
    std::uint64_t SlotCount;
    std::uint64_t Start;
    std::uint64_t Size;
};
static_assert(offsetof(Node38Ring, Slots) == 0x8);
static_assert(offsetof(Node38Ring, SlotCount) == 0x10);
static_assert(offsetof(Node38Ring, Start) == 0x18);
static_assert(offsetof(Node38Ring, Size) == 0x20);

// 8-byte heap entry: an id and a float key (compared through +4).
struct HeapEntry {
    std::int32_t Id;
    float Key;
};
static_assert(sizeof(HeapEntry) == 8);

// 0x2c/0x30/0x24-byte plain-data records copied and erased dword by dword.
struct Pod48 {
    std::uint32_t Dwords[12];
};
static_assert(sizeof(Pod48) == 0x30);

struct Pod44 {
    std::uint32_t Dwords[11];
};
static_assert(sizeof(Pod44) == 0x2c);

struct Pod36 {
    std::uint32_t Dwords[9];
};
static_assert(sizeof(Pod36) == 0x24);

struct Pod44Vector {
    Pod44* First;
    Pod44* Last;
    Pod44* End;
};
static_assert(sizeof(Pod44Vector) == 0x18);

// MSVC std::exception object for std::bad_array_new_length: vptr, then
// __std_exception_data {_What, _DoFree}.
struct StdExceptionObject {
    void* Vtable;
    const char* What;
    std::uint64_t DoFreeWord;
};
static_assert(sizeof(StdExceptionObject) == 0x18);
static_assert(offsetof(StdExceptionObject, What) == 0x8);
static_assert(offsetof(StdExceptionObject, DoFreeWord) == 0x10);

// Moves one std::string into raw storage: the destination takes the source's
// 0x20 bytes, then the source becomes empty (size 0, capacity 15, NUL).
void Move_String_Uninitialized(game_stl::String* destination, game_stl::String* source) {
    *destination = *source;
    game_stl::Construct_Empty(source);
}

// ---------------------------------------------------------------------------
// Recovered functions
// ---------------------------------------------------------------------------

// 14001e800. Default constructor of std::bad_array_new_length (the exception
// object only): _DoFree = false (the whole qword is zeroed), _What = the
// static message, then the bad_array_new_length vtable. Returns this.
void* Bad_Array_New_Length_Construct(void* object) {
    auto* exception = static_cast<StdExceptionObject*>(object);
    exception->DoFreeWord = 0;
    exception->What = reimpl::at<const char>(0x1407ff850);
    reimpl::use_original_vtable(object, 0x1407ff840);
    return object;
}

// 140069f40. MSVC _Tree::_Lrotate (original name unknown): rotate left at
// node; its right child takes node's place and its left subtree becomes
// node's right subtree.
void Tree_Rotate_Left(TreeHeader* tree, TreeNode* node) {
    TreeNode* head = tree->Head;
    TreeNode* successor = node->Right;
    node->Right = successor->Left;
    if (successor->Left->IsNil == 0) successor->Left->Parent = node;
    successor->Parent = node->Parent;
    if (node == head->Parent) {
        head->Parent = successor;
    } else if (node == node->Parent->Left) {
        node->Parent->Left = successor;
    } else {
        node->Parent->Right = successor;
    }
    successor->Left = node;
    node->Parent = successor;
}

// 140069fa0. MSVC _Tree::_Rrotate (original name unknown): mirror of
// Tree_Rotate_Left.
void Tree_Rotate_Right(TreeHeader* tree, TreeNode* node) {
    TreeNode* head = tree->Head;
    TreeNode* predecessor = node->Left;
    node->Left = predecessor->Right;
    if (predecessor->Right->IsNil == 0) predecessor->Right->Parent = node;
    predecessor->Parent = node->Parent;
    if (node == head->Parent) {
        head->Parent = predecessor;
    } else if (node == node->Parent->Right) {
        node->Parent->Right = predecessor;
    } else {
        node->Parent->Left = predecessor;
    }
    predecessor->Right = node;
    node->Parent = predecessor;
}

// 14007a6a0. Destructor body of a pair of std::strings: the string at +0x20
// is tidied first, then the one at +0.
struct StringPair {
    game_stl::String First;
    game_stl::String Second;
};
static_assert(sizeof(StringPair) == 0x40);
static_assert(offsetof(StringPair, Second) == 0x20);

void Tidy_String_Pair(std::uintptr_t /*unused rcx*/, StringPair* pair) {  // the pair is in rdx
    game_stl::Tidy(&pair->Second);
    game_stl::Tidy(&pair->First);
}

// 14007c3a0. std::vector<0x40-byte>::_Tidy plus reassignment of the storage:
// destroys the old range through 0x140079450 (two strings per element, 0x40
// stride), frees the old block, then sets First/Last/End from the arguments.
// The byte count of the old block is (End - First) rounded down to 0x40.
void Blob64_Vector_Assign_Storage(game_stl::Vector<Blob64>* vector, Blob64* first, std::uint64_t count,
                                  std::uint64_t capacity) {
    if (vector->First != nullptr) {
        statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x40>(reinterpret_cast<std::uint8_t*>(vector->First), reinterpret_cast<std::uint8_t*>(vector->Last));
        const std::uint64_t bytes = (reinterpret_cast<std::uintptr_t>(vector->End) -
                                     reinterpret_cast<std::uintptr_t>(vector->First)) &
                                    ~std::uintptr_t{0x3f};
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
}

// 14007c950. Clears a ring of Node38 pointers: pops each live element from
// the back (index (Start + Size - 1) & (SlotCount - 1)) through the element
// destructor 0x14001ec10, resetting Start when empty; then deletes every
// non-null slot as a 0x38-byte block, frees the slot array and clears it.


// 14007cb70. Uninitialized move of 0x60-byte records: both strings move
// (the destination takes the bytes, the source becomes empty), the five
// plain fields are copied, and the tail call destroys the empty range
// [end, end) through 0x140079530 (no effect); the first argument is unused.
void Uninitialized_Move_Record60(void* /*extra*/, Record60* first, Record60* last, Record60* destination) {
    for (; first != last; ++first, ++destination) {
        Move_String_Uninitialized(&destination->A, &first->A);
        Move_String_Uninitialized(&destination->B, &first->B);
        destination->Unknown40 = first->Unknown40;
        destination->Unknown48 = first->Unknown48;
        destination->Unknown50 = first->Unknown50;
        destination->Unknown58 = first->Unknown58;
        destination->Unknown59 = first->Unknown59;
    }
    statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x60>(reinterpret_cast<std::uint8_t*>(destination), reinterpret_cast<std::uint8_t*>(destination));
}

// 14008c770. std::_Tree destructor for 0x30-byte nodes: erases each subtree
// through 0x14006c2e0 and frees the nodes along the left spine, then frees the
// sentinel head.
void Tree_Destroy_Free_Head_30(TreeHeader* tree) {
    TreeNode* head = tree->Head;
    TreeNode* node = head->Parent;
    if (node->IsNil == 0) {
        do {
            statics::Erase_Tree_Trivial<0x30>(tree, tree, reinterpret_cast<statics::TreeNodeLayout*>(node->Right));
            TreeNode* left = node->Left;
            game_stl::Game_Delete(node, 0x30);
            node = left;
        } while (node->IsNil == 0);
    }
    game_stl::Game_Delete(head, 0x30);
}

// 14008c7d0. _Tree iterator post-increment: stores the current node into
// *result, advances the iterator to the in-order successor (leftmost node of
// the right subtree, or the first ancestor reached from a left child), and
// returns result.
struct TreeIterator {
    TreeNode* Node;
};
static_assert(sizeof(TreeIterator) == 8);

TreeIterator* Tree_Iterator_Post_Increment(TreeIterator* self, TreeIterator* result) {
    TreeNode* node = self->Node;
    result->Node = node;
    if (node->Right->IsNil == 0) {
        TreeNode* next = node->Right;
        while (next->Left->IsNil == 0) next = next->Left;
        self->Node = next;
    } else {
        TreeNode* parent = node->Parent;
        while (parent->IsNil == 0 && node == parent->Right) {
            node = parent;
            parent = parent->Parent;
        }
        self->Node = parent;
    }
    return result;
}

// 14008cab0. std::wstring::c_str (small-buffer check at capacity 8).
const wchar_t* WString_Data(const game_stl::WString* text) { return text->c_str(); }

// 1400b4ac0. operator!= for std::wstring: unequal when the sizes differ or a
// code unit differs.
bool WString_Not_Equal(const game_stl::WString* lhs, const game_stl::WString* rhs) {
    const wchar_t* lhs_chars = lhs->c_str();
    const wchar_t* rhs_chars = rhs->c_str();
    if (lhs->Size != rhs->Size) return true;
    for (std::uint64_t i = 0; i < lhs->Size; ++i) {
        if (lhs_chars[i] != rhs_chars[i]) return true;
    }
    return false;
}

// 14010ca80. std::_Tree destructor for 0x38-byte nodes: as Tree_Destroy_Free_Head_30
// with the extra argument passed to the subtree eraser 0x14010cb00.
void Tree_Destroy_Free_Head_38(TreeHeader* tree, void* arg) {
    TreeNode* head = tree->Head;
    TreeNode* node = head->Parent;
    if (node->IsNil == 0) {
        do {
            statics::Erase_Tree_Trivial<0x38>(tree, arg, reinterpret_cast<statics::TreeNodeLayout*>(node->Right));
            TreeNode* left = node->Left;
            game_stl::Game_Delete(node, 0x38);
            node = left;
        } while (node->IsNil == 0);
    }
    game_stl::Game_Delete(head, 0x38);
}

// 140148a10. Uninitialized move of std::string elements (0x20 bytes each);
// the tail call 0x140025180 destroys the empty range [end, end) and returns
// with an unrelated rax, so the result is void. The first argument is unused.
void Uninitialized_Move_Strings(void* /*extra*/, game_stl::String* first, game_stl::String* last,
                                game_stl::String* destination) {
    for (; first != last; ++first, ++destination) Move_String_Uninitialized(destination, first);
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(destination), reinterpret_cast<std::uint8_t*>(destination));
}

// 14014e3f0. Uninitialized copy of 0x30-byte plain records; returns the
// end of the destination. The first argument is unused by the original.
Pod48* Uninitialized_Copy_Pod48(void* /*unused*/, const Pod48* first, const Pod48* last, Pod48* destination) {
    for (; first != last; ++first, ++destination) {
        for (std::size_t k = 0; k < 12; ++k) destination->Dwords[k] = first->Dwords[k];
    }
    return destination;
}

// 14015d3f0. Vector of 1-byte elements: frees the old block (end - first
// bytes, no rounding) and sets First/Last/End from the arguments.
std::uint8_t* Byte_Vector_Assign_Storage(game_stl::Vector<std::uint8_t>* vector, std::uint8_t* first,
                                std::uint64_t count, std::uint64_t capacity) {
    if (vector->First != nullptr) {
        const std::uint64_t bytes =
            static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(vector->End) -
                                       reinterpret_cast<std::uintptr_t>(vector->First));
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
    return vector->End;  // rax holds the new end at the ret
}

// 14015d530. Uninitialized copy of 0x2c-byte plain records; returns the end
// of the destination. The first argument is unused by the original.
Pod44* Uninitialized_Copy_Pod44(void* /*unused*/, const Pod44* first, const Pod44* last, Pod44* destination) {
    for (; first != last; ++first, ++destination) {
        for (std::size_t k = 0; k < 11; ++k) destination->Dwords[k] = first->Dwords[k];
    }
    return destination;
}

// 14015d6f0. Erases the 0x2c-byte element at position: later elements move
// down by one, the end is pulled back one element, and the position is
// written to *result, which is returned.
Pod44** Pod44_Vector_Erase(Pod44Vector* vector, Pod44** result, Pod44* position) {
    Pod44* last = vector->Last;
    Pod44* destination = position;
    for (Pod44* source = position + 1; source != last; ++source, ++destination) {
        for (std::size_t k = 0; k < 11; ++k) destination->Dwords[k] = source->Dwords[k];
    }
    vector->Last = last - 1;
    *result = position;
    return result;
}

// 14016dfd0. MSVC _Adjust_heap (original name unknown) over 8-byte entries
// keyed by the float at +4: sifts the hole at start down to a leaf (the
// larger child wins, ties and NaN go to the right child), then pushes the
// value back up while its key is greater than the parent's.
void Heap_Adjust_Float_Key(HeapEntry* first, std::int64_t start, std::int64_t length, const HeapEntry* value) {
    std::int64_t hole = start;
    std::int64_t child = start;
    const std::int64_t bottom = (length - 1) >> 1;
    while (child < bottom) {
        const std::int64_t right = 2 * child + 2;
        const std::int64_t left = right - 1;
        child = !(first[left].Key > first[right].Key) ? right : left;
        first[hole] = first[child];
        hole = child;
    }
    if (child == bottom && (length & 1) == 0) {
        first[hole] = first[length - 1];
        hole = length - 1;
    }
    while (start < hole) {
        const std::int64_t parent = (hole - 1) >> 1;
        if (!(value->Key > first[parent].Key)) break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = *value;
}

// 14019a6b0. Uninitialized copy of 0x24-byte plain records; returns the end
// of the destination. The first argument is unused by the original.
Pod36* Uninitialized_Copy_Pod36(void* /*unused*/, const Pod36* first, const Pod36* last, Pod36* destination) {
    for (; first != last; ++first, ++destination) {
        for (std::size_t k = 0; k < 9; ++k) destination->Dwords[k] = first->Dwords[k];
    }
    return destination;
}

}  // namespace

REIMPL_REPLACE(0x14001e800, Bad_Array_New_Length_Construct);
REIMPL_REPLACE(0x140069f40, Tree_Rotate_Left);
REIMPL_REPLACE(0x140069fa0, Tree_Rotate_Right);
REIMPL_REPLACE(0x14007a6a0, Tidy_String_Pair);
REIMPL_REPLACE(0x14007c3a0, Blob64_Vector_Assign_Storage);

REIMPL_REPLACE(0x14007cb70, Uninitialized_Move_Record60);
REIMPL_REPLACE(0x14008c770, Tree_Destroy_Free_Head_30);
REIMPL_REPLACE(0x14008c7d0, Tree_Iterator_Post_Increment);
REIMPL_REPLACE(0x14008cab0, WString_Data);
REIMPL_REPLACE(0x1400b4ac0, WString_Not_Equal);
REIMPL_REPLACE(0x14010ca80, Tree_Destroy_Free_Head_38);

REIMPL_REPLACE(0x140148a10, Uninitialized_Move_Strings);
REIMPL_REPLACE(0x14014e3f0, Uninitialized_Copy_Pod48);
REIMPL_REPLACE(0x14015d3f0, Byte_Vector_Assign_Storage);
REIMPL_REPLACE(0x14015d530, Uninitialized_Copy_Pod44);
REIMPL_REPLACE(0x14015d6f0, Pod44_Vector_Erase);
REIMPL_REPLACE(0x14016dfd0, Heap_Adjust_Float_Key);
REIMPL_REPLACE(0x14019a6b0, Uninitialized_Copy_Pod36);
namespace leaf { void* Bad_Array_New_Length_Construct_Entry(void* object) { return ::Bad_Array_New_Length_Construct(object); } }  // 0x14001e800
namespace leaf { void* Erase_Pod44_KV_Entry(void* self, void* result, void* position) { return Pod44_Vector_Erase(static_cast<Pod44Vector*>(self), static_cast<Pod44**>(result), static_cast<Pod44*>(position)); } }  // 0x14015d6f0

namespace leaf { void Rotate_Left_LH(void* tree, void* node) { ::Tree_Rotate_Left(static_cast<TreeHeader*>(tree),static_cast<TreeNode*>(node)); } } // 0x140069f40

namespace leaf { void Rotate_Right_LH(void* tree, void* node) { ::Tree_Rotate_Right(static_cast<TreeHeader*>(tree),static_cast<TreeNode*>(node)); } } // 0x140069fa0



namespace leaf { void Uninitialized_Move_Strings_Entry(void* context,void* first,void* last,void* destination) { ::Uninitialized_Move_Strings(context,static_cast<game_stl::String*>(first),static_cast<game_stl::String*>(last),static_cast<game_stl::String*>(destination)); } } // 0x140148a10
