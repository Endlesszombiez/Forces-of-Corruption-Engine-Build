#include "game/modes/resources.hpp"
#include "game/render/weather.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/render/trade_routes.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/players/registry_access.hpp"
#include "game/platform/steam_lobby.hpp"
// Leaf group hn: CRT dynamic initializers of global objects (colours, a
// string, empty trees, a heap arena, a record array), their at-exit
// registrations, and three small predicates over globals. None of them has a
// direct caller (callback round); the original names are unknown and the names
// here describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// The game's atexit (0x140769ee4) returns an int32. The initializers below
// tail-jump to it, so they return that result unchanged.
std::int32_t Register_At_Exit(std::uintptr_t destructor) {
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
}

// ---- Global std::string from a literal -------------------------------------
// 0x140012680: the 16-character literal at 0x1407ffab8 (".\Data\Art\Maps\") is
// copied into a 0x20-byte heap block with a terminator at index 16. The global
// string at 0x140a10cc0 then has size 16 and capacity 31 (MSVC layout).
std::int32_t Initialize_Global_Maps_Path_String() {
    auto* buffer = static_cast<char*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x20}));
    std::memcpy(buffer, ".\\Data\\Art\\Maps\\", 16);
    buffer[16] = 0;
    auto* text = reinterpret_cast<statics::GameString*>(reimpl::at<void>(0x140a10cc0));
    text->Pointer = buffer;
    text->Size = 16;
    text->Capacity = 0x1f;
    return Register_At_Exit(0x1407e76f0);
}

// ---- Empty trees ------------------------------------------------------------
// Head node of an empty std::map-style tree: all three links point to the
// node itself, colour black (1) and nil (1). Allocated with operator new
// (0x140769c58), 0x30 bytes.
struct Tree_Head_Node_Hn {
    void* Left_0;
    void* Parent_8;
    void* Right_10;
    std::uint8_t Color_18;
    std::uint8_t Is_Nil_19;
};
static_assert(offsetof(Tree_Head_Node_Hn, Left_0) == 0x0);
static_assert(offsetof(Tree_Head_Node_Hn, Parent_8) == 0x8);
static_assert(offsetof(Tree_Head_Node_Hn, Right_10) == 0x10);
static_assert(offsetof(Tree_Head_Node_Hn, Color_18) == 0x18);
static_assert(offsetof(Tree_Head_Node_Hn, Is_Nil_19) == 0x19);

Tree_Head_Node_Hn* Allocate_Empty_Tree_Head() {
    auto* node = static_cast<Tree_Head_Node_Hn*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x30}));
    node->Left_0 = node;
    node->Parent_8 = node;
    node->Right_10 = node;
    node->Color_18 = 1;
    node->Is_Nil_19 = 1;
    return node;
}

// Head pointer stored in the global at Head, and a zeroed qword at Count.
// 0x140018a90 and 0x1400195f0.
template <std::uintptr_t Head, std::uintptr_t Count, std::uintptr_t Destructor>
std::int32_t Initialize_Empty_Tree_Global() {
    Tree_Head_Node_Hn* node = Allocate_Empty_Tree_Head();
    *reimpl::at<Tree_Head_Node_Hn*>(Head) = node;
    *reimpl::at<std::uint64_t>(Count) = 0;
    return Register_At_Exit(Destructor);
}

// Same head node, with a zeroed dword at Count and a zeroed byte at Flag
// (0x140019390).
template <std::uintptr_t Head, std::uintptr_t Count, std::uintptr_t Flag, std::uintptr_t Destructor>
std::int32_t Initialize_Empty_Tree_Global_With_Flag() {
    Tree_Head_Node_Hn* node = Allocate_Empty_Tree_Head();
    *reimpl::at<Tree_Head_Node_Hn*>(Head) = node;
    *reimpl::at<std::uint32_t>(Count) = 0;
    *reimpl::at<std::uint8_t>(Flag) = 0;
    return Register_At_Exit(Destructor);
}

// ---- Heap arenas ------------------------------------------------------------
// Block of Size bytes from the process heap: GetProcessHeap() then
// HeapAlloc(heap, 0, Size), both through the game's import slots.
void* Allocate_Process_Heap_Block(std::size_t size) {
    using GetProcessHeap_Fn = void* (*)();
    using HeapAlloc_Fn = void* (*)(void*, std::uint32_t, std::size_t);
    void* heap = (*reimpl::at<GetProcessHeap_Fn>(reimpl::Import::KERNEL32_GetProcessHeap))();
    return (*reimpl::at<HeapAlloc_Fn>(reimpl::Import::KERNEL32_HeapAlloc))(heap, 0, size);
}

// Stores the block in Block, zeroes the dword at Counter and rewrites the
// dword at Flags as (flags & Mask) | Set. 0x140017c70 and 0x140017d10.
template <std::uintptr_t Block, std::uintptr_t Counter, std::uintptr_t Flags, std::size_t Size, std::uint32_t Mask,
          std::uint32_t Set, std::uintptr_t Destructor>
std::int32_t Initialize_Global_Heap_Arena() {
    *reimpl::at<std::uint32_t>(Counter) = 0;
    *reimpl::at<void*>(Block) = Allocate_Process_Heap_Block(Size);
    std::uint32_t* flags = reimpl::at<std::uint32_t>(Flags);
    *flags = (*flags & Mask) | Set;
    return Register_At_Exit(Destructor);
}

// ---- Record array -----------------------------------------------------------
// 0x1400197c0: operator new (0x140769c9c) of count * 12 bytes, where count is
// the int32 at 0x140a16fb0. A negative count makes the multiplication overflow
// (imul/mul with cmovo), and the size becomes all ones, which operator new
// rejects. The pointer is stored in 0x140a2aab8.
std::int32_t Initialize_Global_Record_Array() {
    engine::modes::Global_Dialog_Votes();
    return 0; // Native owner registers its own process-exit cleanup.
}

// ---- Predicates over globals ------------------------------------------------
// 0x140037810: false unless the int32 at 0x140a60e80 is positive; then true
// when the pointer span (*0x140a60eb0 - *0x140a60ea8) >> 3 is above one. The
// count is compared as a 32-bit value (cmp eax, 1; jbe).
bool Global_Count_Positive_And_Span_Above_One() {
    if (*engine::ui::HUD_Field<std::int32_t,0x90>() <= 0) {
        return false;
    }
    const std::int64_t span =
        (*engine::ui::HUD_Field<std::int64_t,0xc0>() - *engine::ui::HUD_Field<std::int64_t,0xb8>()) >> 3;
    return static_cast<std::uint32_t>(span) > 1;
}

// 0x140037cf0: true when any of the three global bytes at 0x140a61718..0x140a6171a
// is nonzero.
bool Any_Of_Three_Global_Flags() {
    return *engine::ui::HUD_Field<std::uint8_t,0x928>() != 0 || *engine::ui::HUD_Field<std::uint8_t,0x929>() != 0 ||
           *engine::ui::HUD_Field<std::uint8_t,0x92a>() != 0;
}

// ---- Forwarder --------------------------------------------------------------
// 0x14002b3a0: when the global byte at 0x140a60db1 is set, the lazily created
// singleton (0x140025770) and the global block at 0x140a622b8 go to
// Set_Connection_Settings (0x14006e030), which is a tail jump; otherwise the
// routine just returns.
void Forward_Connection_Settings_When_Enabled() {
    if (*reimpl::at<std::uint8_t>(0x140a60db1) == 0) {
        return;
    }
    void* object = static_cast<void*>(engine::steam::Get_Lobby());
    leaf::Set_Connection_Settings(object, reimpl::at<void>(0x140a622b8));
}

}  // namespace

// Colours: Float4_From_Bytes(global, r, g, b, a), then the at-exit destructor.
REIMPL_REPLACE(0x140012680, Initialize_Global_Maps_Path_String);
REIMPL_REPLACE(0x140018a90, engine::graphics::Initialize_Trade_Line_Database);
namespace {std::int32_t Initialize_Weather_HN(){(void)engine::graphics::Weather_Scenarios();return 0;}}
REIMPL_REPLACE(0x1400195f0, Initialize_Weather_HN);
namespace {std::int32_t Initialize_Movies_HN(){(void)engine::resources::Movies();return 0;}}
REIMPL_REPLACE(0x140019390, Initialize_Movies_HN);
REIMPL_REPLACE(0x1400197c0, Initialize_Global_Record_Array);
REIMPL_REPLACE(0x140037810, Global_Count_Positive_And_Span_Above_One);
REIMPL_REPLACE(0x140037cf0, Any_Of_Three_Global_Flags);
REIMPL_REPLACE(0x14002b3a0, Forward_Connection_Settings_When_Enabled);

#include "game/ui/command_callbacks.hpp"
namespace leaf {bool Command_Selection_Span_Callback(){return Global_Count_Positive_And_Span_Above_One();}bool Command_Global_Flags_Callback(){return Any_Of_Three_Global_Flags();}}
