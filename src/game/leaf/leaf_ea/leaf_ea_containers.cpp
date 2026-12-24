#include "game/production/pending_records.hpp"
// Leaf group ea: routines over an intrusive list, a tree map, fixed-stride
// lookup tables and the global pointer vector at 0x140b39330. Original names
// are unknown; the names describe what each routine does.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"

#include <bit>
#include "game/foundation/memory.hpp"
#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"

namespace leaf_ea {
namespace {

// Intrusive list node (MSVC layout): next, previous, value.
struct ListNode {
    ListNode* Next00;
    ListNode* Prev08;
    void* Value10;
};
static_assert(sizeof(ListNode) == 0x18);
static_assert(offsetof(ListNode, Prev08) == 0x8);
static_assert(offsetof(ListNode, Value10) == 0x10);

// List object: head node at +0, element count at +8.
struct PointerList {
    ListNode* Head00;
    std::int64_t Size08;
};
static_assert(offsetof(PointerList, Size08) == 0x8);

// Tree node (MSVC layout): left, parent, right, color, nil flag, key at +0x20,
// and a 48-byte-element vector (begin, end) at +0x28.
struct MapNode {
    MapNode* Left00;
    MapNode* Parent08;
    MapNode* Right10;
    std::uint8_t Color18;
    std::uint8_t IsNil19;
    std::uint8_t Unknown1a[0x6];
    std::int32_t Key20;
    std::uint8_t* Begin28;
    std::uint8_t* End30;
};
static_assert(offsetof(MapNode, Parent08) == 0x8);
static_assert(offsetof(MapNode, Right10) == 0x10);
static_assert(offsetof(MapNode, IsNil19) == 0x19);
static_assert(offsetof(MapNode, Key20) == 0x20);
static_assert(offsetof(MapNode, Begin28) == 0x28);
static_assert(offsetof(MapNode, End30) == 0x30);

// Map object: header node pointer at +0, size at +8.
struct MapHeader {
    MapNode* Head00;
    std::int64_t Size08;
};
static_assert(offsetof(MapHeader, Size08) == 0x8);

// 12-byte element (three dwords).
struct Triple12 {
    std::int32_t X;
    std::int32_t Y;
    std::int32_t Z;
};
static_assert(sizeof(Triple12) == 0xc);

// Lookup object: base id dword at +0, vector of 12-byte elements at +8 (begin)
// and +0x10 (end), and a mask dword at +0x50.
struct Lookup12 {
    std::int32_t Base00;
    std::uint8_t Unknown04[0x4];
    Triple12* Begin08;
    Triple12* End10;
    std::uint8_t Unknown18[0x38];
    std::int32_t Mask50;
};
static_assert(offsetof(Lookup12, Begin08) == 0x8);
static_assert(offsetof(Lookup12, End10) == 0x10);
static_assert(offsetof(Lookup12, Mask50) == 0x50);

// Object whose vector of 24-byte pairs sits at +0x38 (begin) and +0x40 (end).
struct Pair24 {
    void* First00;
    void* Second08;
    std::uint64_t Third10;
};
static_assert(sizeof(Pair24) == 0x18);

struct PairOwner {
    std::uint8_t Unknown00[0x38];
    Pair24* Begin38;
    Pair24* End40;
};
static_assert(offsetof(PairOwner, End40) == 0x40);

// The global vector of pointers at 0x140b39330 (begin, end, capacity).
struct GlobalPointerVector {
    void** Begin00;
    void** End08;
    void** Cap10;
};
static_assert(offsetof(GlobalPointerVector, End08) == 0x8);
static_assert(offsetof(GlobalPointerVector, Cap10) == 0x10);



}  // namespace

// 0x140536640. Original name unknown. Lower-bound walk of the tree for the int
// key. When the node found has the same key, returns the element count of its
// 48-byte-element vector (end - begin) / 48. Otherwise returns 0.
std::int64_t Count_Entries_For_Key(const void* map, const std::int32_t* key) {
    const auto* header = static_cast<const MapHeader*>(map);
    MapNode* const head = header->Head00;
    MapNode* best = head;
    MapNode* node = head->Parent08;
    while (node->IsNil19 == 0) {
        if (node->Key20 >= *key) {
            best = node;
            node = node->Left00;
        } else {
            node = node->Right10;
        }
    }
    if (best->IsNil19 != 0) {
        return 0;
    }
    if (*key < best->Key20) {
        return 0;
    }
    if (best == head) {
        return 0;
    }
    return static_cast<std::int64_t>(best->End30 - best->Begin28) / 48;
}

// 0x140537ab0. Original name unknown. Walks the list. A node with a null value
// is unlinked, its count decremented and the node freed (0x18). Any other
// node's value gets 0x1406951a0(value, arg).
void Notify_Or_Erase_Null_Entries(void* self, std::int32_t arg) {
    auto* list = static_cast<PointerList*>(self);
    ListNode* const head = list->Head00;
    ListNode* node = head->Next00;
    while (node != list->Head00) {
        if (node->Value10 == nullptr) {
            ListNode* const next = node->Next00;
            node->Prev08->Next00 = next;
            next->Prev08 = node->Prev08;
            list->Size08 = std::bit_cast<std::int64_t>(std::bit_cast<std::uint64_t>(list->Size08) - 1);
            foundation::Deallocate_Sized(static_cast<void*>(node), std::size_t{0x18});
            node = next;
        } else {
            leaf::Update_Player_Income_PD(node->Value10, arg);
            node = node->Next00;
        }
    }
}

// 0x1405378e0. Original name unknown. When value is non-null and found in the
// list, unlinks its node, frees the node (0x18), destroys the value through
// 0x1406946c0, frees the value (0xd0) and returns true. Otherwise false.
bool Remove_And_Destroy_Entry(void* self, void* value) {
    if (value == nullptr) {
        return false;
    }
    auto* list = static_cast<PointerList*>(self);
    ListNode* const head = list->Head00;
    for (ListNode* node = head->Next00; node != head; node = node->Next00) {
        if (node->Value10 == value) {
            node->Prev08->Next00 = node->Next00;
            node->Next00->Prev08 = node->Prev08;
            list->Size08 -= 1;
            reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::size_t{0x18});
            leaf::Destroy_Score_Owner_OA(value);
            reimpl::call<void>(0x140769c94, value, std::size_t{0xd0});
            return true;
        }
    }
    return false;
}

// 0x140538170. Original name unknown. When object is non-null and 0x140538460
// finds its lookup, grows the 12-byte vector (through 0x140141700 with
// index - base + 1) when base <= index < base + count, then applies the mask
// at +0x50 through 0x140539040.
void Ensure_Entry_Then_Apply_Mask(void* self, const void* object, std::int32_t index) {
    if (object == nullptr) {
        return;
    }
    auto* lookup = static_cast<Lookup12*>(leaf::Find_Int_Keyed_Value_By_Object_JM(self, object));
    if (lookup == nullptr) {
        return;
    }
    const auto base = static_cast<std::uint32_t>(lookup->Base00);
    const auto count = static_cast<std::uint32_t>(lookup->End10 - lookup->Begin08);
    const auto total = count + base;  // 32-bit sum, as the original's add edx, r8d
    const auto unsigned_index = static_cast<std::uint32_t>(index);
    if (unsigned_index < total && unsigned_index >= base) {
        const std::uint32_t relative = unsigned_index - base;
        leaf::Resize_Uninitialized_Triples_SV(static_cast<void*>(&lookup->Begin08),
                           std::uint64_t{relative + 1});
    }
    leaf::Mark_First_Entry_For_Each_Bit(self, static_cast<std::uint32_t>(lookup->Mask50));
}

// 0x140538790. Original name unknown. When object is non-null and has a lookup
// (0x140538460), writes base - 1 + count to *out and returns true. Returns
// false for a null object, a missing lookup, or count 0 with base 0.
bool Get_Last_Id_For_Object(void* self, const void* object, std::int32_t* out) {
    if (object == nullptr) {
        return false;
    }
    auto* lookup = static_cast<Lookup12*>(leaf::Find_Int_Keyed_Value_By_Object_JM(self, object));
    if (lookup == nullptr) {
        return false;
    }
    const std::ptrdiff_t count = lookup->End10 - lookup->Begin08;
    if (count == 0 && lookup->Base00 == 0) {
        return false;
    }
    const auto sum = static_cast<std::uint32_t>(lookup->Base00) - 1 +
                     static_cast<std::uint32_t>(count);
    *out = static_cast<std::int32_t>(sum);
    return true;
}

// 0x140538950. Original name unknown. Copies the 12-byte element at key - base.
// When that index is past the end, copies the last element instead; with no
// elements returns false. Returns true when a triple was copied.
bool Copy_Triple_By_Base_Index_Clamped(const Lookup12* lookup, std::int32_t key, Triple12* out) {
    const auto count = static_cast<std::uint32_t>(lookup->End10 - lookup->Begin08);
    const auto index = static_cast<std::uint32_t>(key) - static_cast<std::uint32_t>(lookup->Base00);
    if (index < count) {
        *out = lookup->Begin08[index];
        return true;
    }
    if (count == 0) {
        return false;
    }
    *out = lookup->Begin08[count - 1];
    return true;
}

// 0x14053b7d0. Original name unknown. Appends value to the global pointer
// vector. A full vector goes through the insert helper 0x140045580 with the
// current end as the position.
void Push_Global_Pointer(void* value) {
    auto* vector = static_cast<GlobalPointerVector*>(engine::production::Pending_Records());
    if (vector->End08 != vector->Cap10) {
        *vector->End08 = value;
        vector->End08 += 1;
    } else {
        leaf::Insert_Qword_Vector_TB(static_cast<void*>(vector),
                           static_cast<void*>(vector->End08), reinterpret_cast<const std::uint64_t*>(&value));
    }
}

// 0x14053c780. Original name unknown. Removes the first occurrence of value
// from the global pointer vector, shifting the tail down with memmove
// (0x14076bd80) and decrementing the end pointer.
void Erase_Global_Pointer(void* value) {
    auto* vector = static_cast<GlobalPointerVector*>(engine::production::Pending_Records());
    void** const begin = vector->Begin00;
    void** const end = vector->End08;
    const auto count = static_cast<std::uint64_t>(end - begin);
    for (std::uint64_t i = 0; i < count; ++i) {
        if (begin[i] == value) {
            void** const destination = &begin[i];
            void** const source = destination + 1;
            const auto bytes = static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(end) -
                                                        reinterpret_cast<std::uintptr_t>(source));
            foundation::Move_Bytes( static_cast<void*>(destination),
                                static_cast<const void*>(source), bytes);
            vector->End08 = end - 1;
            return;
        }
    }
}

// 0x14053c730. Original name unknown. When index is below the element count
// (signed 32-bit compare, no lower bound check), and the entry at index has a
// non-zero first pointer and a second pointer equal to value, clears both.
void Clear_Pair_At_Index_If_Second_Matches(void* self, std::int32_t index, void* value) {
    auto* owner = static_cast<PairOwner*>(self);
    const auto count = static_cast<std::int32_t>(owner->End40 - owner->Begin38);
    if (index >= count) {
        return;
    }
    Pair24* entry = owner->Begin38 + index;
    if (entry->First00 == nullptr || entry->Second08 != value) {
        return;
    }
    entry->First00 = nullptr;
    entry->Second08 = nullptr;
}

}  // namespace leaf_ea

REIMPL_REPLACE(0x140536640, leaf_ea::Count_Entries_For_Key);
REIMPL_REPLACE(0x140537ab0, leaf_ea::Notify_Or_Erase_Null_Entries);
REIMPL_REPLACE(0x1405378e0, leaf_ea::Remove_And_Destroy_Entry);
REIMPL_REPLACE(0x140538170, leaf_ea::Ensure_Entry_Then_Apply_Mask);
REIMPL_REPLACE(0x140538790, leaf_ea::Get_Last_Id_For_Object);
REIMPL_REPLACE(0x140538950, leaf_ea::Copy_Triple_By_Base_Index_Clamped);
REIMPL_REPLACE(0x14053b7d0, leaf_ea::Push_Global_Pointer);
REIMPL_REPLACE(0x14053c730, leaf_ea::Clear_Pair_At_Index_If_Second_Matches);
REIMPL_REPLACE(0x14053c780, leaf_ea::Erase_Global_Pointer);
namespace leaf_ea { bool Copy_Triple_By_Base_Index_Clamped_Entry(const void* lookup, std::int32_t key, void* out) { return Copy_Triple_By_Base_Index_Clamped(static_cast<const Lookup12*>(lookup), key, static_cast<Triple12*>(out)); } }  // 0x140538950
