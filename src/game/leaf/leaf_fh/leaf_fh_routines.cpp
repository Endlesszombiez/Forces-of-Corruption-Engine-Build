#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_fh/leaf_api_fh.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/profile/player_profile.hpp"
// Leaf group fh: small flag, global, text-table and story routines. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"

namespace leaf_fh {
namespace {

// ---- 0x140305fb0 -----------------------------------------------------------
// Original name unknown. Stores into the owner's dword at +0x59c one of two
// global dwords: 0x140b15ab0 when the byte flag at 0x140a7c472 is non-zero,
// otherwise 0x140b15aac (cmovne). Both globals are read on every call.
struct FlagGlobalOwner {
    std::uint8_t Unknown00[0x59c];
    std::uint32_t Value_59C;
};
static_assert(offsetof(FlagGlobalOwner, Value_59C) == 0x59c);

void Select_Global_Dword_Into_59C(void* self) {
    auto* owner = static_cast<FlagGlobalOwner*>(self);
    const std::uint32_t when_zero = *engine::config::Game_Constants_Field<std::uint32_t,0x2ac>();
    const std::uint32_t when_set = *engine::config::Game_Constants_Field<std::uint32_t,0x2b0>();
    owner->Value_59C = *player_profile::Field<std::uint8_t>(&PlayerProfileClass::TooltipDelayed) != 0 ? when_set : when_zero;
}

// Two adjacent byte flags used by the routines below: the first gates the
// second.
struct FlagPair {
    std::uint8_t First_00;
    std::uint8_t Second_01;
};
static_assert(sizeof(FlagPair) == 2);

// ---- 0x140320760 ----------------------------------------------------------
// Original name unknown. Clears two globals (0x140b2b2e8 qword and
// 0x140b2b2e0 dword), the dword 0x140a171f0, sets the pair to (1, 0) and
// returns true.
bool Init_Flag_Pair_And_Globals(void* self) {
    auto* pair = static_cast<FlagPair*>(self);
    *audio::SFX_Conversation_Field<std::uint64_t,0x8>() = 0;
    pair->First_00 = 1;
    *reinterpret_cast<std::uint32_t*>(&audio::SFX_Conversation_Phase()) = 0;
    *audio::SFX_Conversation_Field<std::uint32_t,0x0>() = 0;
    pair->Second_01 = 0;
    return true;
}

// ---- 0x140320780 ----------------------------------------------------------
// Original name unknown. If the first flag is set, sets the second to 1 unless
// it already is 1.
void Set_Second_Flag_If_First_Armed(void* self) {
    auto* pair = static_cast<FlagPair*>(self);
    if (pair->First_00 != 0 && pair->Second_01 != 1) {
        pair->Second_01 = 1;
    }
}

// ---- 0x140320790 ----------------------------------------------------------
// Original name unknown. If the first flag is set, clears the second when it
// is set.
void Clear_Second_Flag_If_First_Armed(void* self) {
    auto* pair = static_cast<FlagPair*>(self);
    if (pair->First_00 != 0 && pair->Second_01 != 0) {
        pair->Second_01 = 0;
    }
}

// ---- 0x1403207a0 ----------------------------------------------------------
// Original name unknown. Clears the pair, the globals 0x140b2b2e0 (dword) and
// 0x140b2b2e8 (qword), and sets the dword 0x140a171f0 to -1.
void Reset_Flag_Pair_And_Globals(void* self) {
    auto* pair = static_cast<FlagPair*>(self);
    pair->First_00 = 0;
    *audio::SFX_Conversation_Field<std::uint32_t,0x0>() = 0;
    *audio::SFX_Conversation_Field<std::uint64_t,0x8>() = 0;
    *reinterpret_cast<std::uint32_t*>(&audio::SFX_Conversation_Phase()) = 0xffffffffu;
    pair->Second_01 = 0;
}

// ---- 0x140320c80 ----------------------------------------------------------
// Original name unknown. A list of pointers at +0x60 (begin) and +0x68 (end).
// The first element points to a node whose qword at +0 is an item pointer and
// whose byte at +8 is an active flag. Returns the item when the list is not
// empty, the node and item are non-null and the node is active; otherwise null.
struct ItemNode {
    void* Item_00;
    std::uint8_t Active_08;
    std::uint8_t Unknown09[0x0b];
    std::int32_t Index_14;
};
static_assert(sizeof(ItemNode) == 0x18);
static_assert(offsetof(ItemNode, Active_08) == 0x08);
static_assert(offsetof(ItemNode, Index_14) == 0x14);

struct NodeListOwner {
    std::uint8_t Unknown00[0x60];
    ItemNode** Begin_60;
    ItemNode** End_68;
};
static_assert(offsetof(NodeListOwner, Begin_60) == 0x60);
static_assert(offsetof(NodeListOwner, End_68) == 0x68);

void* Get_First_Active_Item_Or_Null(void* self) {
    auto* owner = static_cast<NodeListOwner*>(self);
    if (owner->Begin_60 == owner->End_68) {
        return nullptr;
    }
    ItemNode* node = *owner->Begin_60;
    if (node == nullptr) {
        return nullptr;
    }
    void* item = node->Item_00;
    if (item == nullptr) {
        return nullptr;
    }
    if (node->Active_08 == 0) {
        return nullptr;
    }
    return item;
}

// Item layout used by the two routines below. Both 0x20-byte-element arrays
// have the same count when the item is consistent (checked by the routines).
// The second pair of pointers at +0x40 and +0x48 is only counted.
struct TextItem {
    std::uint8_t Unknown00[0x20];
    std::int32_t Id_20;
    std::uint8_t Unknown24[0x4];
    // The game's std::string objects (inline characters or a heap pointer at
    // +0, size at +0x10, capacity at +0x18; inline when capacity < 16).
    struct Text {
        void* Data_00;
        std::uint8_t Unknown08[8];
        std::uint64_t Size_10;
        std::uint64_t Capacity_18;
    };
    Text* Texts_28;
    Text* TextsEnd_30;
    std::uint8_t Unknown38[8];
    std::uintptr_t Counted_40;
    std::uintptr_t CountedEnd_48;
};
static_assert(sizeof(TextItem::Text) == 0x20);
static_assert(offsetof(TextItem, Id_20) == 0x20);
static_assert(offsetof(TextItem, Texts_28) == 0x28);
static_assert(offsetof(TextItem, TextsEnd_30) == 0x30);
static_assert(offsetof(TextItem, Counted_40) == 0x40);
static_assert(offsetof(TextItem, CountedEnd_48) == 0x48);

// ---- 0x140320cb0 ----------------------------------------------------------
// Original name unknown. Same node list as 0x140320c80. For the first active
// node with a non-negative index below the item's text count (both text
// arrays must have equal counts), returns the c_str of that text: the inline
// characters when the capacity is below 16, otherwise the heap pointer. Null
// when no such node exists.
const char* Get_Active_Node_Text_C_Str_Or_Null(void* self) {
    auto* owner = static_cast<NodeListOwner*>(self);
    if (owner->Begin_60 == owner->End_68) {
        return nullptr;
    }
    ItemNode* node = *owner->Begin_60;
    if (node == nullptr) {
        return nullptr;
    }
    TextItem* item = static_cast<TextItem*>(node->Item_00);
    if (item == nullptr) {
        return nullptr;
    }
    if (node->Active_08 == 0) {
        return nullptr;
    }
    const std::int32_t index = node->Index_14;
    if (index < 0) {
        return nullptr;
    }
    const auto counted = static_cast<std::int32_t>(
        static_cast<std::int64_t>(item->CountedEnd_48 - item->Counted_40) >> 5);
    if (index >= counted) {
        return nullptr;
    }
    const auto texts = static_cast<std::int32_t>(
        static_cast<std::int64_t>(
            reinterpret_cast<std::intptr_t>(item->TextsEnd_30) - reinterpret_cast<std::intptr_t>(item->Texts_28)) >>
        5);
    if (counted != texts) {
        return nullptr;
    }
    const TextItem::Text* text = &item->Texts_28[index];
    if (text->Capacity_18 < 0x10) {
        return reinterpret_cast<const char*>(text);
    }
    return static_cast<const char*>(text->Data_00);
}

// ---- 0x140320d50 ----------------------------------------------------------
// Original name unknown. For a non-zero id, returns true when some node in the
// list at +0x60 has an item whose id at +0x20 equals the argument. Null nodes
// and null items are skipped. Returns false for id 0 or no match.
bool Any_Node_Item_Has_Id(void* self, std::int32_t id) {
    if (id == 0) {
        return false;
    }
    auto* owner = static_cast<NodeListOwner*>(self);
    for (ItemNode** it = owner->Begin_60; it != owner->End_68; ++it) {
        ItemNode* node = *it;
        if (node == nullptr) {
            continue;
        }
        TextItem* item = static_cast<TextItem*>(node->Item_00);
        if (item != nullptr && item->Id_20 == id) {
            return true;
        }
    }
    return false;
}

// ---- 0x1403223c0 ----------------------------------------------------------
// Original name unknown. True when the global dword 0x140a17250 is neither 4
// nor -1, the global index 0x140b2b398 is non-negative, and the pointer table
// at 0x140a17260 has a non-null entry at that index.
bool Global_Index_Table_Entry_Present(void) {
    const std::int32_t state = *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase());
    if (state == 4 || state == -1) {
        return false;
    }
    const std::int32_t index = *audio::Speech_Conversation_Field<std::int32_t,0x0>();
    if (index < 0) {
        return false;
    }
    auto* table = audio::Speech_Conversation_Names();
    return table[index] != nullptr;
}

// ---- 0x1403223f0 ----------------------------------------------------------
// Original name unknown. Returns true when the global dword 0x140a17250 minus
// one is at most 1 as an unsigned value, that is, when it is 1 or 2.
bool Global_State_Is_1_Or_2(void) {
    const std::uint32_t state = *reinterpret_cast<std::uint32_t*>(&audio::Speech_Conversation_Phase());
    return (state - 1u) <= 1u;
}

// ---- 0x14031d2b0 ----------------------------------------------------------
// Original name unknown. When the byte at +0x2040 is zero, sends the object at
// +0x2050 three virtual calls: slot 0x78 (0), slot 0x148 (the third argument
// as passed, 1 as a byte, 0), and slot 0x128 with the three colour channels
// scaled by 255 and truncated, then alpha 0xff and the byte 1. Sets the byte at
// +0x2058 to 1 afterwards. The object is re-read from +0x2050 before each call.
struct ColourOwner {
    std::uint8_t Unknown00[0x2040];
    std::uint8_t Disabled_2040;
    std::uint8_t Unknown2041[0x2050 - 0x2041];
    void* Object_2050;
    std::uint8_t Sent_2058;
};
static_assert(offsetof(ColourOwner, Disabled_2040) == 0x2040);
static_assert(offsetof(ColourOwner, Object_2050) == 0x2050);
static_assert(offsetof(ColourOwner, Sent_2058) == 0x2058);

void Send_Colour_To_Object(void* self, const float* colour, std::uintptr_t argument) {
    auto* owner = static_cast<ColourOwner*>(self);
    if (owner->Disabled_2040 != 0) {
        return;
    }
    // Scale factor loaded from 0x1408054e8 (IEEE single 255.0).
    const float scale = 255.0f;
    {
        void** vtable = *static_cast<void***>(owner->Object_2050);
        reinterpret_cast<void (*)(void*, std::int32_t)>(vtable[0x78 / 8])(owner->Object_2050, 0);
    }
    {
        void** vtable = *static_cast<void***>(owner->Object_2050);
        reinterpret_cast<void (*)(void*, std::uintptr_t, std::uint8_t, std::int32_t)>(vtable[0x148 / 8])(
            owner->Object_2050, argument, 1, 0);
    }
    {
        void** vtable = *static_cast<void***>(owner->Object_2050);
        reinterpret_cast<void (*)(void*, std::int32_t, std::int32_t, std::int32_t, std::uint8_t, std::uint8_t)>(
            vtable[0x128 / 8])(owner->Object_2050, static_cast<std::int32_t>(colour[0] * scale),
                               static_cast<std::int32_t>(colour[1] * scale),
                               static_cast<std::int32_t>(colour[2] * scale), 0xff, 1);
    }
    owner->Sent_2058 = 1;
}

// ---- 0x140326400 ----------------------------------------------------------
// Original name unknown. Sends a story message through 0x14032e5f0 with message
// id 0xe, the second argument as the third parameter, a pointer to a local
// dword holding the argument, and 0 as the fifth argument. The local's other
// three dwords are in the caller's home space and are never set by the
// original; they are zeroed here.
std::uint64_t Send_Story_Message_Dword_0E(void* self, std::uintptr_t second, std::uint32_t value) {
    std::uint32_t local[4] = {value, 0, 0, 0};
    // 0x14032e5f0 leaves the rax of its last log call: recovered as void, so 0.
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{0xe}, reinterpret_cast<void *>(second), local, reinterpret_cast<void *>(std::uintptr_t{0}));
    return 0;
}

// ---- 0x140326430 ----------------------------------------------------------
// Original name unknown. Calls 0x140328370 with its own rcx/rdx passed through
// (the map and the name string). When it returns a
// non-null object, sets the byte at +0x660 to 1 and returns true.
struct FlaggedObject660 {
    std::uint8_t Unknown00[0x660];
    std::uint8_t Flag_660;
};
static_assert(offsetof(FlaggedObject660, Flag_660) == 0x660);

bool Set_Flag_660_On_Current_Object(void* map, const void* name) {
    auto* object = reinterpret_cast<FlaggedObject660*>(leaf::Find_Named_Value_By_Crc_JR(map, name));
    if (object == nullptr) {
        return false;
    }
    object->Flag_660 = 1;
    return true;
}

// ---- 0x140326820 ----------------------------------------------------------
// Original name unknown. Prints a "STORY" debug line through 0x140327b10, then
// sends story message 0x19 through 0x14032e5f0 with the argument as the fourth
// parameter and the qword at 0x140b30428 as the fifth.
std::uint64_t Story_Start_Land_Battle(void* self, std::uintptr_t argument) {
    leaf::Log_Format_JL("STORY - Starting a land battle\015\012");
    // 0x14032e5f0 leaves the rax of its last log call: recovered as void, so 0.
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{0x19}, nullptr, reinterpret_cast<void*>(argument),
                       *engine::tutorial::Field<void*>(0xd8));
    return 0;
}

// ---- 0x140326870 ----------------------------------------------------------
// Original name unknown. Same as the land battle routine with the space battle
// debug line and message id 0x18.
std::uint64_t Story_Start_Space_Battle(void* self, std::uintptr_t argument) {
    leaf::Log_Format_JL("STORY - Starting a space battle\015\012");
    // 0x14032e5f0 leaves the rax of its last log call: recovered as void, so 0.
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{0x18}, nullptr, reinterpret_cast<void*>(argument),
                       *engine::tutorial::Field<void*>(0xd8));
    return 0;
}

// ---- 0x1403268c0 ----------------------------------------------------------
// Original name unknown. Sends story message 9 through 0x14032e5f0 with the
// dword argument stored in a local (the fourth parameter points to it) and 0
// as the fifth argument. The first argument passes through untouched.
std::uint64_t Story_Send_Dword_Message_09(void* self, std::uint32_t value) {
    std::uint32_t local[4] = {value, 0, 0, 0};
    // 0x14032e5f0 leaves the rax of its last log call: recovered as void, so 0.
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{9}, reinterpret_cast<void *>(std::uintptr_t{0}), local, reinterpret_cast<void *>(std::uintptr_t{0}));
    return 0;
}

}  // namespace
void Send_Era_Story_Message(void* self, std::uint32_t era) {
    (void)Story_Send_Dword_Message_09(self, era);
}
std::uint64_t Send_Credit_Story_Message(void* self, std::uintptr_t player, std::uint32_t credits) {
    return Send_Story_Message_Dword_0E(self, player, credits);
}
}  // namespace leaf_fh

REIMPL_REPLACE(0x140305fb0, leaf_fh::Select_Global_Dword_Into_59C);
REIMPL_REPLACE(0x140320760, leaf_fh::Init_Flag_Pair_And_Globals);
REIMPL_REPLACE(0x140320780, leaf_fh::Set_Second_Flag_If_First_Armed);
REIMPL_REPLACE(0x140320790, leaf_fh::Clear_Second_Flag_If_First_Armed);
REIMPL_REPLACE(0x1403207a0, leaf_fh::Reset_Flag_Pair_And_Globals);
REIMPL_REPLACE(0x140320c80, leaf_fh::Get_First_Active_Item_Or_Null);
REIMPL_REPLACE(0x140320cb0, leaf_fh::Get_Active_Node_Text_C_Str_Or_Null);
REIMPL_REPLACE(0x140320d50, leaf_fh::Any_Node_Item_Has_Id);
REIMPL_REPLACE(0x1403223c0, leaf_fh::Global_Index_Table_Entry_Present);
REIMPL_REPLACE(0x1403223f0, leaf_fh::Global_State_Is_1_Or_2);
REIMPL_REPLACE(0x14031d2b0, leaf_fh::Send_Colour_To_Object);
REIMPL_REPLACE(0x140326400, leaf_fh::Send_Story_Message_Dword_0E);
REIMPL_REPLACE(0x140326430, leaf_fh::Set_Flag_660_On_Current_Object);
REIMPL_REPLACE(0x140326820, leaf_fh::Story_Start_Land_Battle);
REIMPL_REPLACE(0x140326870, leaf_fh::Story_Start_Space_Battle);
REIMPL_REPLACE(0x1403268c0, leaf_fh::Story_Send_Dword_Message_09);

namespace audio {
bool Initialize_SFX_Conversation(void* flags){return leaf_fh::Init_Flag_Pair_And_Globals(flags);}
void Reset_SFX_Conversation(void* flags){leaf_fh::Reset_Flag_Pair_And_Globals(flags);}
void Pause_Conversation(void* flags){leaf_fh::Set_Second_Flag_If_First_Armed(flags);}
void Resume_Conversation(void* flags){leaf_fh::Clear_Second_Flag_If_First_Armed(flags);}
}

namespace leaf_fh {
void Start_Land_Battle_Story(void* self, void* story) {
    (void)Story_Start_Land_Battle(self, reinterpret_cast<std::uintptr_t>(story));
}
void Start_Space_Battle_Story(void* self, void* story) {
    (void)Story_Start_Space_Battle(self, reinterpret_cast<std::uintptr_t>(story));
}
}
