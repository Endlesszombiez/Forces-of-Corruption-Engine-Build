#include <bit>
#include "game/foundation/memory.hpp"
#include "game/core/frame_profiling.hpp"
#include "game/foundation/process_memory.hpp"
// Leaf group fo: profile-tree cursor, child-list, process-memory and sentinel
// object routines. Original names are unknown for all of them; the names
// describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"

namespace leaf {
// Recovered elsewhere; called directly because the original addresses are
// replaced (reimpl::call would forward to the replacement by address).
void Delete_Profile_Subtree(void* node);     // 0x140215e90 (leaf_bj)
void* Create_Mutex_Handle_Pair(void* self);  // 0x14023c2a0 (leaf_aq)
}  // namespace leaf

namespace leaf_fo {
namespace {

// Profile-tree node: 0x40-byte records. +0 is the next sibling, +0x10 the head
// of the child list, +0x20 and +0x28 are a flag and a 64-bit value. Every node
// is freed with size 0x40. +8 is a second link that only the cursor-step
// routine follows.
struct TreeNodeFo {
    TreeNodeFo* Next_00;
    TreeNodeFo* Link_08;
    TreeNodeFo* Child_10;
    std::uint8_t Unknown_18[0x08];
    std::int32_t Flag_20;
    std::uint8_t Unknown_24[0x04];
    std::int64_t Value_28;
    std::uint8_t Unknown_30[0x10];
};
static_assert(sizeof(TreeNodeFo) == 0x40);
static_assert(offsetof(TreeNodeFo, Link_08) == 0x08);
static_assert(offsetof(TreeNodeFo, Child_10) == 0x10);
static_assert(offsetof(TreeNodeFo, Flag_20) == 0x20);
static_assert(offsetof(TreeNodeFo, Value_28) == 0x28);

// A cursor is a single pointer to the node it currently points at; null means
// the top-level list.
struct TreeCursorFo {
    TreeNodeFo* Current_00;
};
static_assert(offsetof(TreeCursorFo, Current_00) == 0x00);

// Head of the top-level list, stored at 0x140a7cc28.
TreeNodeFo* Root_List_Head() {
    return engine::profiling::Root_As<TreeNodeFo>();
}

// The list a cursor walks: the child list of the node it points at, or the
// top-level list when it is null.
TreeNodeFo* Cursor_List_Head(const TreeCursorFo* cursor) {
    if (cursor->Current_00 != nullptr) {
        return cursor->Current_00->Child_10;
    }
    return Root_List_Head();
}

// ---- 0x140215e10 -----------------------------------------------------------
// Original name unknown. Frees the whole top-level list at 0x140a7cc28: each
// node's child items are passed to the profile-subtree deleter (the next item
// is read first), then the node itself is freed with size 0x40. The global
// head is cleared at the end.
void Clear_Global_Profile_Tree() {
    TreeNodeFo* node = Root_List_Head();
    while (node != nullptr) {
        TreeNodeFo* next_node = node->Next_00;
        TreeNodeFo* item = node->Child_10;
        while (item != nullptr) {
            TreeNodeFo* next_item = item->Next_00;
            leaf::Delete_Profile_Subtree(item);
            item = next_item;
        }
        foundation::Deallocate_Sized(node, 0x40);
        node = next_node;
    }
    engine::profiling::Root() = nullptr;
}

// ---- 0x140216360 -----------------------------------------------------------
// Original name unknown. Walks the cursor's list to index. When the node found
// there has children (+0x10 is not null), the cursor moves onto it. The walk
// stops quietly when it runs off the end of the list.
void Set_Cursor_To_Indexed_Node(TreeCursorFo* cursor, std::int32_t index) {
    TreeNodeFo* node = Cursor_List_Head(cursor);
    std::int32_t position = 0;
    if (node == nullptr) {
        return;
    }
    while (position != index) {
        node = node->Next_00;
        ++position;
        if (node == nullptr) {
            return;
        }
    }
    if (node->Child_10 != nullptr) {
        cursor->Current_00 = node;
    }
}

// ---- 0x1402163a0 -----------------------------------------------------------
// Original name unknown. Moves a non-null cursor to the node at +8 of the node
// it points at (a link other than +0 and +0x10; the other routines do not use
// it). A null cursor stays null.
void Step_Cursor_Via_Link_08(TreeCursorFo* cursor) {
    if (cursor->Current_00 != nullptr) {
        cursor->Current_00 = cursor->Current_00->Link_08;
    }
}

// ---- 0x1402163c0 -----------------------------------------------------------
// Original name unknown. Returns the node at index in the cursor's list, or
// null when the list ends first.
TreeNodeFo* Find_Indexed_Node(const TreeCursorFo* cursor, std::int32_t index) {
    TreeNodeFo* node = Cursor_List_Head(cursor);
    std::int32_t position = 0;
    while (true) {
        if (node == nullptr) {
            return nullptr;
        }
        if (position == index) {
            return node;
        }
        node = node->Next_00;
        ++position;
    }
}

// ---- 0x140216400 -----------------------------------------------------------
// Original name unknown. Returns the number of nodes in the cursor's list. The
// original re-walks the list for each index; the result is the same as one
// walk, so this counts once.
std::int32_t Count_Cursor_List(const TreeCursorFo* cursor) {
    std::int32_t count = 0;
    for (const TreeNodeFo* node = Cursor_List_Head(cursor); node != nullptr; node = node->Next_00) {
        ++count;
    }
    return count;
}

// ---- 0x140216450 -----------------------------------------------------------
// Original name unknown. Percentage of the node's value at +0x28 relative to
// the top-level root's value. Returns 100 when either pointer is null, and 0
// when either flag at +0x20 is clear or the root value is zero. The quotient is
// truncated to its low 32 bits.
std::uint32_t Percent_Of_Root_Value(const TreeNodeFo* node) {
    const TreeNodeFo* root = Root_List_Head();
    if (root == nullptr || node == nullptr) {
        return 100;
    }
    std::uint32_t percent = 0;
    if (root->Flag_20 != 0 && node->Flag_20 != 0 && root->Value_28 != 0) {
        const auto scaled = std::bit_cast<std::int64_t>(static_cast<std::uint64_t>(node->Value_28) * std::uint64_t{100});
        percent = static_cast<std::uint32_t>(scaled / root->Value_28);
    }
    return percent;
}

// The original process-memory entries share the native Windows provider.
std::uint64_t Read_Process_Pagefile_Usage() { return foundation::Process_Pagefile_Usage(); }
std::uint64_t Read_Process_Working_Set() { return foundation::Process_Working_Set(); }

// ---- 0x140216a50 -----------------------------------------------------------
// Original name unknown. Constructor for a two-list object without a vtable.
// Head_00 and Head_10 are self-linked list sentinels of 0x18 and 0x48 bytes
// (next at +0, previous at +8). The member at +0x28 is built by
// Create_Mutex_Handle_Pair, then the object goes through 0x140219f10. Returns
// the object.
struct SentinelNodeFo {
    SentinelNodeFo* Next_00;
    SentinelNodeFo* Prev_08;
};

struct TwoSentinelObjectFo {
    SentinelNodeFo* Head_00;
    std::uintptr_t Unknown_08;
    SentinelNodeFo* Head_10;
    std::uintptr_t Unknown_18;
    std::int32_t Count_20;
    std::uint8_t Unknown_24[0x04];
    std::uint8_t Member_28[0x08];
};
static_assert(offsetof(TwoSentinelObjectFo, Head_00) == 0x00);
static_assert(offsetof(TwoSentinelObjectFo, Head_10) == 0x10);
static_assert(offsetof(TwoSentinelObjectFo, Count_20) == 0x20);
static_assert(offsetof(TwoSentinelObjectFo, Member_28) == 0x28);

SentinelNodeFo* Allocate_Self_Linked_Sentinel(std::size_t size) {
    auto* node = static_cast<SentinelNodeFo*>(reimpl::call<void*>(0x140769c58, size));
    node->Next_00 = node;
    node->Prev_08 = node;
    return node;
}

// Native implementation in game/io/archive_manager.cpp.

}  // namespace

void Clear_Global_Profile_Tree_Entry() {
    Clear_Global_Profile_Tree();
}

}  // namespace leaf_fo

REIMPL_REPLACE(0x140215e10, leaf_fo::Clear_Global_Profile_Tree);
REIMPL_REPLACE(0x140216360, leaf_fo::Set_Cursor_To_Indexed_Node);
REIMPL_REPLACE(0x1402163a0, leaf_fo::Step_Cursor_Via_Link_08);
REIMPL_REPLACE(0x1402163c0, leaf_fo::Find_Indexed_Node);
REIMPL_REPLACE(0x140216400, leaf_fo::Count_Cursor_List);
REIMPL_REPLACE(0x140216450, leaf_fo::Percent_Of_Root_Value);
REIMPL_REPLACE(0x140216710, leaf_fo::Read_Process_Pagefile_Usage);
REIMPL_REPLACE(0x140216790, leaf_fo::Read_Process_Working_Set);
