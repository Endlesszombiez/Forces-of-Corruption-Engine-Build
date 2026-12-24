#include "game/modes/manager.hpp"
// Leaf group hr: callback-round routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// here describe what each routine does. Routines whose callees or virtual
// classes could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// The game's atexit (0x140769ee4) returns an int32. The CRT initializers below
// tail-jump to it, so they return that result unchanged.
std::int32_t Register_At_Exit(std::uintptr_t destructor) {
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
}

// ---- Global std::string from a .rdata literal -------------------------------
// The literal's bytes are copied into a 0x20-byte heap block (operator new,
// 0x140769c58) with a terminator at index Length, and the global string at
// Global gets size Length and capacity 0x1f (MSVC layout, statics::GameString).
// The at-exit destructor is the recovered Destroy_Global_String for that
// global (0x1407e7360, 0x1407e9480).
template <std::uintptr_t Global, std::uintptr_t Literal, std::size_t Length, std::uintptr_t Destructor>
std::int32_t Initialize_Global_Literal_String() {
    auto* buffer = static_cast<char*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x20}));
    std::memcpy(buffer, reimpl::at<const char>(Literal), Length);
    buffer[Length] = 0;
    auto* text = reinterpret_cast<statics::GameString*>(reimpl::at<void>(Global));
    text->Pointer = buffer;
    text->Size = Length;
    text->Capacity = 0x1f;
    return Register_At_Exit(Destructor);
}

// ---- Empty tree global ------------------------------------------------------
// Head node of an empty std::map-style tree, 0x48 bytes from operator new
// (0x140769c58): all three links point to the node, colour black (1) and nil
// (1). Only the fields the routine writes are named; the rest is heap memory.
struct Tree_Head_Node_Hr {
    void* Left_0;
    void* Parent_8;
    void* Right_10;
    std::uint8_t Color_18;
    std::uint8_t Is_Nil_19;
};
static_assert(offsetof(Tree_Head_Node_Hr, Left_0) == 0x0);
static_assert(offsetof(Tree_Head_Node_Hr, Parent_8) == 0x8);
static_assert(offsetof(Tree_Head_Node_Hr, Right_10) == 0x10);
static_assert(offsetof(Tree_Head_Node_Hr, Color_18) == 0x18);
static_assert(offsetof(Tree_Head_Node_Hr, Is_Nil_19) == 0x19);

// Global block of an empty tree container (0x28 bytes). The two globals
// 0x140a7bc28 and 0x140a7bc58 (0x30 apart) are two such blocks. Original
// field names are unknown.
struct Empty_Tree_Block_Hr {
    std::uint8_t Flag_0;
    std::uint8_t pad_1[3];
    std::uint32_t Count_4;
    std::uint8_t Zero_8[16];     // zeroed as one 16-byte store
    std::uint64_t Size_18;
    Tree_Head_Node_Hr* Head_20;
};
static_assert(offsetof(Empty_Tree_Block_Hr, Flag_0) == 0x0);
static_assert(offsetof(Empty_Tree_Block_Hr, Count_4) == 0x4);
static_assert(offsetof(Empty_Tree_Block_Hr, Zero_8) == 0x8);
static_assert(offsetof(Empty_Tree_Block_Hr, Size_18) == 0x18);
static_assert(offsetof(Empty_Tree_Block_Hr, Head_20) == 0x20);
static_assert(sizeof(Empty_Tree_Block_Hr) == 0x28);

// Allocates the head node and stores the tree state in the block at Block:
// head pointer, zeroed count, flag and size. Stores are in the order of the
// original code (the head is written first, then the zeroed fields).
template <std::uintptr_t Block, std::uintptr_t Destructor>
std::int32_t Initialize_Empty_Tree_Block() {
    auto* node = static_cast<Tree_Head_Node_Hr*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x48}));
    node->Left_0 = node;
    node->Parent_8 = node;
    node->Right_10 = node;
    node->Color_18 = 1;
    node->Is_Nil_19 = 1;

    auto* block = reimpl::at<Empty_Tree_Block_Hr>(Block);
    block->Head_20 = node;
    block->Count_4 = 0;
    block->Size_18 = 0;
    std::memset(block->Zero_8, 0, sizeof(block->Zero_8));
    block->Flag_0 = 0;
    return Register_At_Exit(Destructor);
}

// ---- Flag of an owner object ------------------------------------------------
// Original name unknown. Takes the object (an unidentified class; only the
// byte at +0x8e4 is touched). When the global Kind18Object at 0x140b153e0 is
// of kind 1, 2 or 4 (leaf_c::Kind_Is_1_2_Or_4, 0x14028af60) the flag is
// cleared; otherwise it is toggled (set when it was zero, cleared when it was
// not). The routine is referenced through a pointer only (no direct caller
// was found) and returns nothing the caller can rely on.
struct Flag_Owner_Hr {
    std::uint8_t pad_0000[0x8e4];
    std::uint8_t Flag_8e4;
};
static_assert(offsetof(Flag_Owner_Hr, Flag_8e4) == 0x8e4);

void Update_Flag_8e4_By_Kind_Check(void* self) {
    auto* owner = static_cast<Flag_Owner_Hr*>(self);
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        owner->Flag_8e4 = 0;
        return;
    }
    owner->Flag_8e4 = owner->Flag_8e4 == 0 ? 1 : 0;
}

}  // namespace

// Console filename lifetime is owned by game/console/command_file.cpp.
// Remaining global literal: "Full_Story_Campaign_Underworld" (length 30).
REIMPL_REPLACE(0x140012fc0, (Initialize_Global_Literal_String<0x140a118c0, 0x1408157a8, 30, 0x1407e9480>));

// Empty tree blocks at 0x140a7bc28 and 0x140a7bc58.
// Text database initialization is owned by game/localization/database.cpp.


// Flag update on an owner object (no direct callers).
REIMPL_REPLACE(0x140036cd0, Update_Flag_8e4_By_Kind_Check);
