#include "game/core/frame_profiling.hpp"
#include "game/application/background_keyboard.hpp"
#include "game/application/runtime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cull_queries.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection.hpp"
#include "game/net/local_addresses.hpp"
// Leaf group fn: pointer-list removal, owned text copy, endpoint test, key
// state, entry-list clear, timed refresh, indexed removal, slot-table row,
// warning text, global name copy, percent of a reference, counter tree reset.
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"

namespace leaf {
// 0x14023e0a0, defined in leaf_aq.cpp. Unlinks node from the list owned by self.
bool Unlink_Node_From_List(void* self, void* node);
}  // namespace leaf

namespace leaf_fn {
namespace {

// ---- 0x1402081a0 -----------------------------------------------------------
// Original name unknown. Searches the pointer array at +0x8 (count at +0x10)
// for item. On a match it calls leaf::Erase_Pointer_Vector_BP(self, index).
// Then, when item is not null, it calls 0x140209730(item) and frees item with
// the sized delete 0x140769c94(item, 0x90).
struct PointerListOwner {
    std::uint8_t Unknown00[0x8];
    void** Items_08;
    std::int32_t Count_10;
};
static_assert(offsetof(PointerListOwner, Items_08) == 0x8);
static_assert(offsetof(PointerListOwner, Count_10) == 0x10);

// Entry implemented by game/net/connection_manager.cpp.


// ---- 0x1402084a0 -----------------------------------------------------------
// Original name unknown. Replaces the owned C string at +0x20: the old copy is
// freed with 0x140769c94 (text is passed in rdx, as the original leaves it),
// then, when text is not null, strlen(text)+1 bytes come from 0x140769c9c and
// the text is copied with its terminator. The length is counted in 32 bits
// (the original increments eax), then sign-extended for the allocation.
struct OwnedTextOwner {
    std::uint8_t Unknown00[0x20];
    char* Text_20;
};
static_assert(offsetof(OwnedTextOwner, Text_20) == 0x20);

// Entry implemented by game/net/connection_manager.cpp.


// ---- 0x140208970 -----------------------------------------------------------
// Original name unknown. Returns true when the endpoint's address is the
// loopback 0x7f000001 with the configured port (global 0x140a7c490, port at
// +0xa0), or when its address equals the first dword of an entry in the table
// at 0x140a14b70 (count at 0x140a14b78) and its port is the configured port.
// Only the candidate's port is compared; the table entries' ports are not.
struct EndpointConfig {
    std::uint8_t Unknown00[0xa0];
    std::uint16_t Port_A0;
};
static_assert(offsetof(EndpointConfig, Port_A0) == 0xa0);

struct Endpoint {
    std::int32_t Address_00;
    std::uint16_t Port_04;
};
static_assert(offsetof(Endpoint, Port_04) == 0x4);

struct EndpointEntry {
    std::int32_t Address_00;
};

bool Endpoint_Is_Local_Or_Known(const Endpoint* endpoint) {
    return net::Primary_Endpoint_Is_Local(endpoint);
}

// ---- 0x14020a120 -----------------------------------------------------------
// Original name unknown. For a node of kind 4 with a child at +0x20, returns
// the value 0x14023cc10(child) found for it. When wanted is not null the value
// must also pass leaf::Mask_Key_Expected_Record_Matches(wanted, found); when it
// does not, the result is null.
struct KindNode {
    std::int32_t Kind_00;
    std::uint8_t Unknown04[0x1c];
    void* Child_20;
};
static_assert(offsetof(KindNode, Child_20) == 0x20);



// ---- 0x14020e350 -----------------------------------------------------------
// Original name unknown. Returns whether the key with virtual-key code
// virtual_key is down: the high bit of GetKeyState, as a byte of 0 or 1.
bool Virtual_Key_Is_Down(std::int32_t virtual_key) {
    bool private_down=false;
    if(engine::application::Read_Background_Key(engine::application::Current().Window,virtual_key,private_down))return private_down;
    using GetKeyStateFn = std::int16_t (*)(std::int32_t);
    const auto state = static_cast<std::uint16_t>((*reimpl::at<GetKeyStateFn>(reimpl::Import::USER32_GetKeyState))(virtual_key));
    return (state >> 15) != 0;
}

// ---- 0x14020e550 -----------------------------------------------------------
// Original name unknown. Clears the entry list owned by self: the holder's
// +0x8 becomes 0 and 0x14020f600 runs on the list at +0x10 first. Each entry
// is unlinked from its owner (entry +0x8) and freed with the sized delete
// 0x140769c94(entry, 0x48). The list's end is then reset to its begin and the
// holder's +0x18 becomes 0. The list pointer is read again after each call.
struct ListEntry {
    std::uint8_t Unknown00[0x8];
    void* Owner_08;
    std::uint8_t Unknown10[0x38];
};
static_assert(offsetof(ListEntry, Owner_08) == 0x8);

struct EntryList {
    std::uint8_t Unknown00[0x18];
    ListEntry** Begin_18;
    ListEntry** End_20;
};
static_assert(offsetof(EntryList, Begin_18) == 0x18);
static_assert(offsetof(EntryList, End_20) == 0x20);

struct EntryHolder {
    std::uint8_t Unknown00[0x8];
    std::uintptr_t Field_08;
    EntryList* List_10;
    std::uintptr_t Field_18;
};
static_assert(offsetof(EntryHolder, Field_08) == 0x8);
static_assert(offsetof(EntryHolder, List_10) == 0x10);
static_assert(offsetof(EntryHolder, Field_18) == 0x18);

void Clear_Entry_List(void* self) {engine::graphics::Clear_Cull_Tree(self);}

// ---- 0x14020f000 -----------------------------------------------------------
// Original name unknown. For each entry in the global array 0x140a7c680 ..
// 0x140a7c688: when the entry is active (+0x20) and now - time (+0x2c) is
// greater than 1.0, it stores now as its time, calls 0x14020f180(entry) and
// raises the global level at 0x140a7c678 (int) to the entry's level (+0x1c)
// when the global is <= that level. The end is re-read only after an entry
// is refreshed, as in the original.
struct TimedEntry {
    std::uint8_t Unknown00[0x1c];
    std::int32_t Level_1C;
    std::uint8_t Active_20;
    std::uint8_t Unknown21[0xb];
    float Time_2C;
};
static_assert(offsetof(TimedEntry, Level_1C) == 0x1c);
static_assert(offsetof(TimedEntry, Active_20) == 0x20);
static_assert(offsetof(TimedEntry, Time_2C) == 0x2c);

void Refresh_Stale_Entries(float now) {engine::graphics::Refresh_Cull_Trees(now);}

// ---- 0x14020fbe0 -----------------------------------------------------------
// Original name unknown. Removes node from the pointer vector owned by self
// (begin +0x18, end +0x20). Node's index is at +0x28. If the index is in range
// and the slot holds node, the last element moves into that slot, takes its
// index, and the end moves back one. Node's +0x20 becomes null in all cases.
struct IndexedNode {
    std::uint8_t Unknown00[0x20];
    void* Owner_20;
    std::uint32_t Index_28;
};
static_assert(offsetof(IndexedNode, Index_28) == 0x28);

struct IndexedListOwner {
    std::uint8_t Unknown00[0x18];
    IndexedNode** Begin_18;
    IndexedNode** End_20;
};
static_assert(offsetof(IndexedListOwner, End_20) == 0x20);

void Remove_Indexed_Node(void* self, void* node_void) {engine::graphics::Remove_Cull_Node_Entry(self,node_void);}

// ---- 0x140214a10 -----------------------------------------------------------
// Original name unknown. Writes text to "_warn_message_popup.txt" (string at
// 0x140852800) through the printf-style writer 0x140214a70, with arg1 and arg2
// as its varargs, then writes a newline (string at 0x140819c5c). Returns 0.
// The original passes text in rdx and leaves r8/r9 as they were on entry.
std::uint64_t Write_Warn_Message_Popup(const char* text, std::uint64_t arg1, std::uint64_t arg2) {
    const char* file = reimpl::at<const char>(0x140852800);
    leaf::Log_To_File_TZ(file, text, arg1, arg2);
    leaf::Log_To_File_TZ(file, reimpl::at<const char>(0x140819c5c));
    return 0;
}

// ---- 0x140215160 -----------------------------------------------------------
// Original name unknown. Copies the string to the global buffer at 0x140a7c6a0
// (terminator included) and sets the byte at 0x140a14d00 to 1.
// ---- 0x140215b40 -----------------------------------------------------------
// Original name unknown. Percent of the reference counter (self +0x8): 100
// when there is no reference; 0 when the reference or self has a zero count
// at +0x20, or the reference value at +0x28 is 0; otherwise the low 32 bits of
// (self value * 100) / reference value, both 64-bit signed.
struct CounterRef {
    std::uint8_t Unknown00[0x8];
    CounterRef* Ref_08;
    std::uint8_t Unknown10[0x10];
    std::int32_t Count_20;
    std::uint8_t Unknown24[0x4];
    std::int64_t Value_28;
};
static_assert(offsetof(CounterRef, Ref_08) == 0x8);
static_assert(offsetof(CounterRef, Count_20) == 0x20);
static_assert(offsetof(CounterRef, Value_28) == 0x28);

std::uint32_t Percent_Of_Reference(void* self) {
    auto* counter = static_cast<CounterRef*>(self);
    const CounterRef* reference = counter->Ref_08;
    if (reference == nullptr) {
        return 100;
    }
    std::uint64_t result = 0;
    if (reference->Count_20 != 0 && counter->Count_20 != 0 && reference->Value_28 != 0) {
        const auto scaled = static_cast<std::int64_t>(static_cast<std::uint64_t>(counter->Value_28) * 100u);
        result = static_cast<std::uint64_t>(scaled / reference->Value_28);
    }
    return static_cast<std::uint32_t>(result);
}

// ---- 0x140215d70 -----------------------------------------------------------
// Original name unknown. For every node in the list at 0x140a7cc28 (next at
// +0x0): resets its count at +0x20 and value at +0x28 to 0, then calls
// leaf::Reset_Child_Tree_Recursive on each child in the list at +0x10.
struct ChildLink {
    ChildLink* Next_00;
};

struct CounterNode {
    CounterNode* Next_00;
    std::uint8_t Unknown08[0x8];
    ChildLink* Children_10;
    std::uint8_t Unknown18[0x8];
    std::int32_t Count_20;
    std::uint8_t Unknown24[0x4];
    std::int64_t Value_28;
};
static_assert(offsetof(CounterNode, Children_10) == 0x10);
static_assert(offsetof(CounterNode, Count_20) == 0x20);
static_assert(offsetof(CounterNode, Value_28) == 0x28);

void Reset_Counter_Tree() {
    for (CounterNode* node = engine::profiling::Root_As<CounterNode>(); node != nullptr; node = node->Next_00) {
        ChildLink* child = node->Children_10;
        node->Count_20 = 0;
        node->Value_28 = 0;
        for (; child != nullptr; child = child->Next_00) {
            leaf::Reset_Child_Tree_Recursive(child);
        }
    }
}

}  // namespace
}  // namespace leaf_fn

// Entry implemented by game/net/connection.cpp.
REIMPL_REPLACE(0x14020e350, leaf_fn::Virtual_Key_Is_Down);
REIMPL_REPLACE(0x140214a10, leaf_fn::Write_Warn_Message_Popup);
REIMPL_REPLACE(0x140215b40, leaf_fn::Percent_Of_Reference);
REIMPL_REPLACE(0x140215d70, leaf_fn::Reset_Counter_Tree);
