#include "game/events/ev_a/move_to_garrison_event.hpp"
#include "game/events/ev_d/garrison_event.hpp"
#include "game/events/ev_c/move_to_position_event.hpp"
#include "game/events/ev_b/control_group_event.hpp"
#include "game/events/ev_a/tactical_special_ability_event.hpp"
#include "game/modes/planet_connections.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/config/modal.hpp"
// Leaf group leaf_al: small original routines called from many places. Each
// struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
// Routines that could not be reproduced exactly are listed in the group
// report, not written here.
#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/events/event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"

namespace {

// ---- 0x1403a00b0 ------------------------------------------------------------
// Original name unknown. Returns false when `key` is zero. Otherwise returns
// true when the pointer at +0x100 is null; else calls 0x14037ccf0 with the
// target's field at +8, `key`, and a byte out-parameter, and returns that
// byte (as a bool).
struct Target_100 {
    std::uint8_t Pad0[8];
    std::uint8_t Body_8;
};
static_assert(offsetof(Target_100, Body_8) == 8);

struct Holder_100 {
    std::uint8_t Pad0[0x100];
    Target_100* Target_100_Ptr;
};
static_assert(offsetof(Holder_100, Target_100_Ptr) == 0x100);

// Returns the out byte zero-extended (movzx eax), so the result is uint32.
std::uint32_t Check_Target_100_Key(void* self, std::uint64_t key) {
    if (key == 0) {
        return 0;
    }
    auto* holder = static_cast<Holder_100*>(self);
    if (holder->Target_100_Ptr == nullptr) {
        return 1;
    }
    std::uint8_t out = 0;
    leaf::Query_Count_With_Out_Flag(&holder->Target_100_Ptr->Body_8, key,
                                    reinterpret_cast<bool*>(&out));
    return out;
}
REIMPL_REPLACE(0x1403a00b0, Check_Target_100_Key);

// ---- 0x1403f94f0 ------------------------------------------------------------
// Original name unknown. Returns 0 when `owner` or `key` is zero or the
// manager at +0xb8 is null. Otherwise tail-calls 0x1404b8170 with the manager
// and the key, which counts the entries whose key at +0x298 equals it.
struct Owner_B8 {
    std::uint8_t Pad0[0xb8];
    void* Child_b8;
};
static_assert(offsetof(Owner_B8, Child_b8) == 0xb8);

std::int32_t Count_Entries_Matching_Key_298(void* /*rcx: unused*/, void* owner_ptr,
                                            std::uint64_t key) {
    if (owner_ptr == nullptr || key == 0) {
        return 0;
    }
    auto* owner = static_cast<Owner_B8*>(owner_ptr);
    if (owner->Child_b8 == nullptr) {
        return 0;
    }
    return static_cast<std::int32_t>(leaf::Count_Entries_With_Key(owner->Child_b8, key));
}
REIMPL_REPLACE(0x1403f94f0, Count_Entries_Matching_Key_298);

// ---- 0x1403f95a0 ------------------------------------------------------------
// Original name unknown. Searches the table at +0xb8 (items at +0x58, count at
// +0x60, 0x20-byte items) for the first item whose qword key at +0x18 equals
// `key`, and returns that item's qword at +8. Returns 0 when none matches.
struct Item_20 {
    std::uint8_t Pad0[8];
    std::uint64_t Value_8;
    std::uint8_t Pad10[8];
    std::uint64_t Key_18;
};
static_assert(sizeof(Item_20) == 0x20);
static_assert(offsetof(Item_20, Value_8) == 8);
static_assert(offsetof(Item_20, Key_18) == 0x18);

struct Table_58 {
    std::uint8_t Pad0[0x58];
    Item_20* Items_58;
    std::int32_t Count_60;
};
static_assert(offsetof(Table_58, Items_58) == 0x58);
static_assert(offsetof(Table_58, Count_60) == 0x60);

std::uint64_t Find_Table_Value_By_Key(void* /*rcx: unused*/, void* owner_ptr,
                                      std::uint64_t key) {
    auto* table = static_cast<Table_58*>(static_cast<Owner_B8*>(owner_ptr)->Child_b8);
    for (std::int32_t i = 0; i < table->Count_60; ++i) {
        if (table->Items_58[i].Key_18 == key) {
            return table->Items_58[i].Value_8;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1403f95a0, Find_Table_Value_By_Key);

// ---- 0x1403f95f0 ------------------------------------------------------------
// Original name unknown. Returns the int32 count at +0x60 of the table at
// +0xb8, or 0 when that table pointer is null.
std::int32_t Get_Table_Count_Or_Zero(void* /*rcx: unused*/, void* owner_ptr) {
    auto* table = static_cast<Table_58*>(static_cast<Owner_B8*>(owner_ptr)->Child_b8);
    if (table == nullptr) {
        return 0;
    }
    return table->Count_60;
}
REIMPL_REPLACE(0x1403f95f0, Get_Table_Count_Or_Zero);

// ---- 0x1403fa300 and 0x1403fdb40 --------------------------------------------
// Doubly linked node list at manager+0x240 (sentinel head, count qword at
// +0x248). The manager is reached through owner+0x28 -> holder+0xb8. Nodes are
// 0x28 bytes: next, prev, int32 at +0x10, qword key at +0x18, int32 at +0x20,
// int32 at +0x24.
struct ListNode {
    ListNode* Next_0;
    ListNode* Prev_8;
    std::int32_t A_10;
    std::uint8_t Pad14[4];
    std::uint64_t Key_18;
    std::int32_t B_20;
    std::int32_t C_24;
};
static_assert(sizeof(ListNode) == 0x28);
static_assert(offsetof(ListNode, Key_18) == 0x18);
static_assert(offsetof(ListNode, B_20) == 0x20);

struct ListManager {
    std::uint8_t Pad0[0x240];
    ListNode* Head_240;
    std::uint64_t Count_248;
};
static_assert(offsetof(ListManager, Head_240) == 0x240);
static_assert(offsetof(ListManager, Count_248) == 0x248);

struct ListHolder {
    std::uint8_t Pad0[0xb8];
    ListManager* Manager_b8;
};
static_assert(offsetof(ListHolder, Manager_b8) == 0xb8);

struct ListOwner {
    std::uint8_t Pad0[0x28];
    ListHolder* Holder_28;
};
static_assert(offsetof(ListOwner, Holder_28) == 0x28);

// Walks the list for a node whose key equals `key` (key zero never matches).
// On a match, copies node+0x20 to *out_b20 (r8), node+0x10 to *out_a10 (r9)
// and node+0x24 to *out_c24 (fifth argument); each output is skipped when its
// pointer is null. Returns false when the list or key is missing or no node
// matches.
bool Find_Node_By_Key_Copy_Fields(void* self, std::uint64_t key, std::int32_t* out_b20,
                                  std::int32_t* out_a10, std::int32_t* out_c24) {
    auto* owner = static_cast<ListOwner*>(self);
    if (owner->Holder_28 == nullptr || owner->Holder_28->Manager_b8 == nullptr ||
        key == 0) {
        return false;
    }
    ListManager* manager = owner->Holder_28->Manager_b8;
    ListNode* sentinel = manager->Head_240;
    ListNode* node = sentinel->Next_0;
    while (node != sentinel) {
        if (node->Key_18 == key) {
            if (out_b20 != nullptr) {
                *out_b20 = node->B_20;
            }
            if (out_a10 != nullptr) {
                *out_a10 = node->A_10;
            }
            if (out_c24 != nullptr) {
                *out_c24 = node->C_24;
            }
            return true;
        }
        node = node->Next_0;
    }
    return false;
}
REIMPL_REPLACE(0x1403fa300, Find_Node_By_Key_Copy_Fields);

// Unlinks the first node whose key equals `key`, decrements the manager's
// count, frees the node through the game's sized operator delete (0x28), and
// returns true. Returns false (touching nothing) when no node matches.
bool Erase_Node_By_Key(void* self, std::uint64_t key) {
    auto* owner = static_cast<ListOwner*>(self);
    if (owner->Holder_28 == nullptr || owner->Holder_28->Manager_b8 == nullptr ||
        key == 0) {
        return false;
    }
    ListManager* manager = owner->Holder_28->Manager_b8;
    ListNode* sentinel = manager->Head_240;
    ListNode* node = sentinel->Next_0;
    while (node != sentinel) {
        if (node->Key_18 == key) {
            node->Prev_8->Next_0 = node->Next_0;
            node->Next_0->Prev_8 = node->Prev_8;
            manager->Count_248 -= 1;
            reimpl::call<void>(0x140769c94, node, std::uint64_t{0x28});
            return true;
        }
        node = node->Next_0;
    }
    return false;
}
REIMPL_REPLACE(0x1403fdb40, Erase_Node_By_Key);

// ---- 0x140404c00 ------------------------------------------------------------
// Original name unknown. Returns the address of the object at +0x110 of the
// object at +0x28, plus 0x20. When that pointer is null, returns the address of
// a static object at 0x140b2efd0.
struct Mid_110 {
    std::uint8_t Pad0[0x110];
    void* Ptr_110;
};
static_assert(offsetof(Mid_110, Ptr_110) == 0x110);

struct Ptr_110_Target {
    std::uint8_t Pad0[0x20];
    std::uint8_t Body_20;
};
static_assert(offsetof(Ptr_110_Target, Body_20) == 0x20);

struct Top_28 {
    std::uint8_t Pad0[0x28];
    Mid_110* Mid_28;
};
static_assert(offsetof(Top_28, Mid_28) == 0x28);

void* Get_Body_20_Of_Mid_110_Or_Static(void* self) {
    auto* top = static_cast<Top_28*>(self);
    auto* target = static_cast<Ptr_110_Target*>(top->Mid_28->Ptr_110);
    if (target != nullptr) {
        return &target->Body_20;
    }
    return reimpl::at<std::uint8_t>(0x140b2efd0);
}
REIMPL_REPLACE(0x140404c00, Get_Body_20_Of_Mid_110_Or_Static);

// ---- 0x14042a6b0 ------------------------------------------------------------
// Original name unknown. True when the int32 at +0x20 of the object at +0x148
// of the object at +0x28 equals 4. No null checks, as in the original.
struct Inner_148 {
    std::uint8_t Pad0[0x20];
    std::int32_t Value_20;
};
static_assert(offsetof(Inner_148, Value_20) == 0x20);

struct Mid_148 {
    std::uint8_t Pad0[0x148];
    Inner_148* Inner_148_Ptr;
};
static_assert(offsetof(Mid_148, Inner_148_Ptr) == 0x148);

struct Top_148 {
    std::uint8_t Pad0[0x28];
    Mid_148* Mid_28;
};
static_assert(offsetof(Top_148, Mid_28) == 0x28);

bool Is_Inner_Value_Four(void* self) {
    auto* top = static_cast<Top_148*>(self);
    return top->Mid_28->Inner_148_Ptr->Value_20 == 4;
}
REIMPL_REPLACE(0x14042a6b0, Is_Inner_Value_Four);

// ---- 0x1404355a0 ------------------------------------------------------------
// Original name unknown. When `owner` is non-null and the object at +0xc0 is
// non-null, stores `value` as a qword at +0x88 of that object.
struct Target_88 {
    std::uint8_t Pad0[0x88];
    std::uint64_t Value_88;
};
static_assert(offsetof(Target_88, Value_88) == 0x88);

struct Owner_C0 {
    std::uint8_t Pad0[0xc0];
    Target_88* Target_c0;
};
static_assert(offsetof(Owner_C0, Target_c0) == 0xc0);

void Store_Value_At_Target_88(void* /*rcx: unused*/, void* owner_ptr, std::uint64_t value) {
    if (owner_ptr == nullptr) {
        return;
    }
    auto* owner = static_cast<Owner_C0*>(owner_ptr);
    if (owner->Target_c0 == nullptr) {
        return;
    }
    owner->Target_c0->Value_88 = value;
}
REIMPL_REPLACE(0x1404355a0, Store_Value_At_Target_88);

// ---- 0x14044cd50 ------------------------------------------------------------
// Original name unknown. Stores the flag byte at +0xe, calls 0x14044afe0 with
// the object and the flag, then sets the float at +0x1c from the global at
// 0x140b27334 (writable data, read at run time).
struct Obj_E {
    std::uint8_t Pad0[0xe];
    std::uint8_t Flag_e;
    std::uint8_t Pad_f[0xd];
    float Value_1c;
};
static_assert(offsetof(Obj_E, Flag_e) == 0xe);
static_assert(offsetof(Obj_E, Value_1c) == 0x1c);

void Set_Flag_E_And_Reset_Value_1c(void* self, std::uint8_t flag) {
    auto* obj = static_cast<Obj_E*>(self);
    obj->Flag_e = flag;
    leaf::Set_Modal_Suspension_CA(self, flag);
    obj->Value_1c = engine::config::Current_Modal_Configuration().Letterbox_Height;
}
REIMPL_REPLACE(0x14044cd50, Set_Flag_E_And_Reset_Value_1c);

// ---- 0x140444440 ------------------------------------------------------------
// Original name unknown. Reached through the object at +0x28 (holder). When
// the block at holder+0x210 is non-null, calls 0x14038f7b0 with the holder,
// then fills the block: int32 5 at +8, qword 0x3f800000 at +0x1c, dword
// 0x3cf5c28f (0.03f) at +0x28, and the float 1.0f / 0.03f at +0x2c.
// The qword at +0x1c is split into two dwords: it is not 8-aligned, and the
// original's single qword store writes exactly these two halves.
struct Block_Timer {
    std::uint8_t Pad0[8];
    std::int32_t Field_8;
    std::uint8_t Pad_c[0x10];
    std::uint32_t Lo_1c;
    std::uint32_t Hi_20;
    std::uint8_t Pad_24[4];
    std::uint32_t Bits_28;
    float Value_2c;
};
static_assert(offsetof(Block_Timer, Field_8) == 8);
static_assert(offsetof(Block_Timer, Lo_1c) == 0x1c);
static_assert(offsetof(Block_Timer, Hi_20) == 0x20);
static_assert(offsetof(Block_Timer, Bits_28) == 0x28);
static_assert(offsetof(Block_Timer, Value_2c) == 0x2c);

struct Holder_210 {
    std::uint8_t Pad0[0x210];
    Block_Timer* Block_210;
};
static_assert(offsetof(Holder_210, Block_210) == 0x210);

struct Owner_28 {
    std::uint8_t Pad0[0x28];
    Holder_210* Holder_28;
};
static_assert(offsetof(Owner_28, Holder_28) == 0x28);

void Reset_Timer_Block_210(void* self) {
    auto* holder = static_cast<Owner_28*>(self)->Holder_28;
    Block_Timer* block = holder->Block_210;
    if (block == nullptr) {
        return;
    }
    leaf::Ensure_Garrison_Pack_And_Release_Entry(holder);
    block->Field_8 = 5;
    block->Lo_1c = 0x3f800000;  // qword store of 1.0f: low dword, high dword zero
    block->Hi_20 = 0;
    block->Bits_28 = 0x3cf5c28f;
    // 0x1407ffaf8 is 1.0f and 0x1408007ac is 0.03f in the image.
    block->Value_2c = 1.0f / 0.03f;
}
REIMPL_REPLACE(0x140444440, Reset_Timer_Block_210);

// ---- Event constructors -----------------------------------------------------
// Raw storage from the command bar needs the same native dispatch as the factory.
void* Construct_Move_To_Position_Event(void* self) {
    return ::new (self) MoveToPositionEventClass();
}
REIMPL_REPLACE(0x1403acee0, Construct_Move_To_Position_Event);

void* Construct_Move_To_Garrison_Event(void* self) {
    return ::new (self) MoveToGarrisonEventClass();
}
REIMPL_REPLACE(0x1403ad3b0, Construct_Move_To_Garrison_Event);

void* Construct_Garrison_Event(void* self) {
    return ::new (self) GarrisonEventClass();
}
REIMPL_REPLACE(0x140440ad0, Construct_Garrison_Event);

void* Construct_Tactical_Special_Ability_Event(void* self) {
    return ::new (self) TacticalSpecialAbilityEventClass();
}
REIMPL_REPLACE(0x1404292e0, Construct_Tactical_Special_Ability_Event);

void* Construct_Control_Group_Event(void* self) {
    return ::new (self) ControlGroupEventClass();
}
REIMPL_REPLACE(0x140436060, Construct_Control_Group_Event);

}  // namespace
namespace leaf { bool Is_Inner_Value_Four_Entry(void* self) { return Is_Inner_Value_Four(self); } }  // 0x14042a6b0
namespace leaf { void* Construct_Move_To_Garrison_Event_Entry(void* self) { return ::Construct_Move_To_Garrison_Event(self); } }  // 0x1403ad3b0
namespace leaf { std::uint32_t Check_Target_100_Key_Entry(void* self, std::uint64_t key) { return ::Check_Target_100_Key(self, key); } }  // 0x1403a00b0
namespace leaf { bool Erase_Node_By_Key_Entry(void* self, std::uint64_t key) { return ::Erase_Node_By_Key(self, key); } }  // 0x1403fdb40

namespace leaf {void Store_Value_At_Target_88_Entry(void* self,void* owner,std::uint64_t value){::Store_Value_At_Target_88(self,owner,value);}}
namespace engine::modes {
std::uint64_t Galactic_Connection_Value(void* ignored,void* owner,std::uint64_t key){return ::Find_Table_Value_By_Key(ignored,owner,key);}
}

namespace engine::modes {std::int32_t Planet_Connection_Count(void* behavior,void* planet){return ::Get_Table_Count_Or_Zero(behavior,planet);}}
