#include "game/ui/staging_menu.hpp"
#include "game/ui/campaign_menu.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/ui/battle_load.hpp"
#include "game/net/broadcaster.hpp"
#include "game/modes/resources.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/render/shader_levels.hpp"
// Leaf group hh: small renderer, UI, sound and startup routines. Original
// names are unknown for all of them; the names describe what each routine
// does. Routines that could not be reproduced exactly are listed in REPORT.txt.

#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/core/debug.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"

namespace leaf {
void Copy_First_Int3_Entry(std::int32_t index, void* owner, void* out);  // 0x14013e940 (leaf_fs)
}  // namespace leaf

namespace leaf {
namespace {

// ---- 0x14008e930 -----------------------------------------------------------
// Original name unknown. Nine keyed float slots: int32 keys at 0x140a61db0 and
// floats at 0x140a61d88. When the byte at 0x140a61d3a is zero and the dword at
// 0x140a61d54 is 3 or outside 1..4, the value goes to the float at 0x140a61d50
// and the result is true. Otherwise the slot whose key matches is raised only
// when the new value is strictly greater (an unordered compare keeps it).
bool Raise_Keyed_Float_Slot(float value, std::int32_t key) {
    if (*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map) == 0) {
        const std::uint32_t mode = static_cast<std::uint32_t>(*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Mode));
        if (((mode - 1u) & 0xfffffffcu) != 0 || mode == 3) {
            *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress) = value;
            return true;
        }
    }
    float* slots = engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Targets);
    const std::int32_t* keys = engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Players);
    for (std::int32_t i = 0; i < 9; ++i) {
        if (keys[i] == key) {
            if (value > slots[i]) {
                slots[i] = value;
                return true;
            }
            return false;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14008e930, Raise_Keyed_Float_Slot);

// ---- 0x1400950a0 and 0x1400c5200 -------------------------------------------
// Original names unknown. Each releases a subsystem when its active flag is
// set: a shared release through 0x1401c1d20 on the object at 0x140a78510 with
// the handle dword and a true flag, then the handle becomes -1.
void Release_Subsystem_A_If_Active() {
    auto& menu = engine::ui::Custom_Campaign();
    if (menu.Dialog == -1) return;
    leaf::Clear_Render_Rectangles_MP();
    leaf::Clear_Global_Draw_Text_OU();
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), menu.Dialog,
                       std::uint8_t{1});
    menu.Dialog = -1;
    menu.Maps.clear();
    menu.Scenario = nullptr;
    menu.Faction = -1;
}
REIMPL_REPLACE(0x1400950a0, Release_Subsystem_A_If_Active);

// The flag is cleared before the release call here, unlike subsystem A.
void Release_Subsystem_B_If_Active() {
    if (engine::ui::Menu_Dialogs().Main_Campaign == 0) {
        return;
    }
    engine::ui::Menu_Dialogs().Main_Campaign = 0;
    auto& menu = engine::ui::Campaign_Menu();
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), menu.Dialog, 1);
    menu = {};
}
REIMPL_REPLACE(0x1400c5200, Release_Subsystem_B_If_Active);

// ---- 0x14009c760 -----------------------------------------------------------
// Original name unknown. Starts a kick vote for the player in the given slot
// of the table at 0x140a61e80 (skipped when the slot is -1 or is the local
// player from 0x140294a70). Prints the player's name through Debug_Printf
// and calls 0x140490ba0 with kind 3.

// Wide string object as laid out in a player record (MSVC std::wstring).
struct Wide_String_Layout {
    union {
        const char16_t* Heap_0;  // used when Capacity_18 > 7
        char16_t Local_0[8];
    } Buffer;
    std::size_t Size_10;
    std::size_t Capacity_18;
};
static_assert(sizeof(Wide_String_Layout) == 0x20);

struct Player_Record_Layout {
    std::uint8_t Pad_0[0x28];
    Wide_String_Layout Name_28;
};
static_assert(offsetof(Player_Record_Layout, Name_28) == 0x28);
static_assert(offsetof(Player_Record_Layout, Name_28.Capacity_18) == 0x40);

void Start_Kick_Vote_For_Slot(std::int32_t slot) {
    const std::int32_t player = (*reimpl::at<std::int32_t*>(0x140a61e80))[slot];
    if (player == -1) {
        return;
    }
    void* list = ::players::Primary_Field<void>();
    if (player == leaf::Current_Pointer_Field_4C(list)) {
        return;
    }
    auto* record = static_cast<Player_Record_Layout*>(collision::Find_Owner_By_Index(list, player));
    const char16_t* name = record->Name_28.Capacity_18 > 7 ? record->Name_28.Buffer.Heap_0
                                                           : record->Name_28.Buffer.Local_0;
    Debug_Printf("Voting to kick player %d (%ls)\012", player, name);
    leaf::Set_Player_Values_PU(engine::modes::Global_Dialog_Votes(), std::int32_t{3}, player);
}
REIMPL_REPLACE(0x14009c760, Start_Kick_Vote_For_Slot);

// ---- 0x14009cec0 -----------------------------------------------------------
// Original name unknown. Per-frame phase dispatch. The object at 0x140b15418
// reports through vtable slot 31 whether it is ready; when it is not, the phase
// at 0x140a61e94 becomes 2. Each phase runs its handler when that phase's flag
// byte is clear; phase 3 passes the object to 0x140117c80.
void Dispatch_Phase_Update() {
    void* object = *engine::modes::Manager_Field<void*,0x38>();
    void** vtable = *static_cast<void***>(object);
    const std::uint8_t ready = reinterpret_cast<std::uint8_t (*)(void*)>(vtable[31])(object);

    std::int32_t phase = *engine::ui::Panel_Phase_Field<std::int32_t>();
    if (ready == 0) {
        phase = 2;
    }
    *engine::ui::Panel_Phase_Field<std::int32_t>() = phase;

    if (phase == 0) {
        if (engine::ui::Droid_Log().Active == 0) {
            leaf::Show_Droid_Log_Dialog_VG();
        }
    } else if (phase == 1) {
        if (*reimpl::at<std::uint8_t>(0x140a61e48) == 0) {
            leaf::Show_Campaign_Chart_XK();
        }
    } else if (phase == 2) {
        if (engine::ui::Tech_Tree().Active == 0) {
            leaf::Initialize_Tech_Tree_Dialog_VB();
        }
    } else if (phase == 3) {
        if (*reimpl::at<std::uint8_t>(0x140a62590) == 0) {
            leaf::Show_Production_Summary_YX(object);
        }
    }
}
REIMPL_REPLACE(0x14009cec0, Dispatch_Phase_Update);

// ---- 0x1400b9e00 -----------------------------------------------------------
// Original name unknown. When the flag byte at 0x140a61f29 is set, copies two
// 16-byte blocks and two dwords of the block at 0x140a621e8..0x140a62208 into
// the settings at 0x140a622b8, 0x140a622c8, 0x140a622d8, 0x140b2bb94,
// 0x140b2bba4 and 0x140b2bbb4, then calls 0x140333ac0 on 0x140b2ba20.
void Copy_Bytes_Block(std::uintptr_t destination, std::uintptr_t source, std::size_t bytes) {
    std::memcpy(reimpl::at<void>(destination), reimpl::at<void>(source), bytes);
}

void Copy_Shadow_Settings_Block() {
    if (*reimpl::at<std::uint8_t>(0x140a61f29) == 0) {
        return;
    }
    Copy_Bytes_Block(0x140a622b8, 0x140a621e8, 16);
    Copy_Bytes_Block(0x140a622c8, 0x140a621f8, 16);
    Copy_Bytes_Block(0x140a622d8, 0x140a62208, 4);
    std::memcpy(engine::net::Broadcaster_Field<void>(0x174),reimpl::at<void>(0x140a621e8),16);
    std::memcpy(engine::net::Broadcaster_Field<void>(0x184),reimpl::at<void>(0x140a621f8),16);
    std::memcpy(engine::net::Broadcaster_Field<void>(0x194),reimpl::at<void>(0x140a62208),4);
    leaf::Broadcast_Network_Setup_UO(engine::net::Broadcaster_Field<void>(0x0));
}
REIMPL_REPLACE(0x1400b9e00, Copy_Shadow_Settings_Block);

// ---- 0x140133ce0 -----------------------------------------------------------
// Original name unknown. Forwards to the child object at +0xd8 through vtable
// slot 5 with the three flag arguments. When the first flag is set, the child
// is first reset through 0x140137bf0 with the two dwords at +0x10 and +0x14.
struct Child_Host_Layout {
    std::uint8_t Pad_0[0x10];
    std::uint32_t Arg_10;
    std::uint32_t Arg_14;
    std::uint8_t Pad_18[0xc0];
    void* Child_d8;
};
static_assert(offsetof(Child_Host_Layout, Arg_10) == 0x10);
static_assert(offsetof(Child_Host_Layout, Arg_14) == 0x14);
static_assert(offsetof(Child_Host_Layout, Child_d8) == 0xd8);

void Forward_Flags_To_Child_Object(void* self, std::uint8_t reset, std::uint8_t first, std::uint8_t second) {
    auto* host = static_cast<Child_Host_Layout*>(self);
    void* child = host->Child_d8;
    if (child == nullptr) {
        return;
    }
    if (reset != 0) {
        leaf::Rebuild_Terrain_Normal_Indices_BY(self, 0, static_cast<std::int32_t>(host->Arg_10), 0, static_cast<std::int32_t>(host->Arg_14));
        child = host->Child_d8;
    }
    void** vtable = *static_cast<void***>(child);
    reinterpret_cast<void (*)(void*, std::uint8_t, std::uint8_t, std::uint8_t)>(vtable[5])(child, reset, first,
                                                                                         second);
}
REIMPL_REPLACE(0x140133ce0, Forward_Flags_To_Child_Object);

// ---- 0x14013f120 -----------------------------------------------------------
// Original name unknown. Maps a renderer name to an index: FIXEDFUNCTION is 0,
// DX8 is 1, DX8ATI is 2; anything else, including a null pointer, is 3. The
// DX9 comparison is made and its result ignored, as in the original.
std::int32_t Renderer_Name_To_Index(const char* name) {
    return engine::graphics::Renderer_Name_Level(name);
}
// Native implementation registered by its render module.

// ---- 0x14014d210 -----------------------------------------------------------
// Original name unknown. Transforms the point (x, y, z) that the function at
// 0x14013e940 produces for the index and the qword that the object's +0xf0
// pointer refers to, through the 3x4 matrix that vtable slot 12 returns:
// out_i = (y * m[4i+1] + x * m[4i]) + (z * m[4i+2] + m[4i+3]). The addition
// grouping follows the original's instruction order.
struct Point_Source_Layout {
    void* Vtable_0;
    std::uint8_t Pad_8[0xe8];
    std::uintptr_t* Key_Ref_f0;
};
static_assert(offsetof(Point_Source_Layout, Key_Ref_f0) == 0xf0);

void Transform_Point_Through_Object_Matrix(void* self, std::int32_t index, float* out) {
    auto* source = static_cast<Point_Source_Layout*>(self);
    float point[3];
    leaf::Copy_First_Int3_Entry(index, reinterpret_cast<void*>(*source->Key_Ref_f0), point);

    void** vtable = *static_cast<void***>(self);
    const float* m = reinterpret_cast<float* (*)(void*)>(vtable[12])(self);

    const float x = point[0];
    const float y = point[1];
    const float z = point[2];
    out[0] = (y * m[1] + x * m[0]) + (z * m[2] + m[3]);
    out[1] = (y * m[5] + x * m[4]) + (z * m[6] + m[7]);
    out[2] = (y * m[9] + x * m[8]) + (z * m[10] + m[11]);
}
REIMPL_REPLACE(0x14014d210, Transform_Point_Through_Object_Matrix);

}  // namespace
}  // namespace leaf

#include "game/ui/command_callbacks.hpp"
namespace leaf {void Command_Phase_Update_Callback(){Dispatch_Phase_Update();}}

namespace leaf {
void Transform_Point_Through_Object_Matrix_HH(void* self, std::int32_t index, float* out) {
    Transform_Point_Through_Object_Matrix(self, index, out);
}
}  // namespace leaf

namespace leaf {
void Copy_Shadow_Settings_Block_HH_Entry() {
    Copy_Shadow_Settings_Block();
}
}  // namespace leaf

namespace engine::ui {
void Close_Custom_Campaign() { leaf::Release_Subsystem_A_If_Active(); }
}
