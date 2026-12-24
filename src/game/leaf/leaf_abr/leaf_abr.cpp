#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
// Original names unknown except AvoidDangerBehaviorClass (RTTI 0x1408a2af0).
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/sum_of_squares_sqrt.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/statics/msvc_stl.hpp"

#include <intrin.h>
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace leaf {
void Copy_Config_Block_And_Forward_HF_Entry();
void Copy_Shadow_Settings_Block_HH_Entry();
}

namespace leaf_fr { void Copy_Global_Block_36_Entry(); }
namespace leaf_gd { void Copy_Global_Block_36_To_61e20_Entry(); }

namespace {

#define ABR_FIELD(T, F, O) static_assert(offsetof(T, F) == O)

struct Vector3_ABR { float X, Y, Z; };
static_assert(sizeof(Vector3_ABR) == 12);

// UI event: the switch, string, checkbox and combo selection in 0x1400eb1c0.
struct Settings_Event_ABR {
    std::uint32_t Kind;
    std::uint32_t Pad04;
    game_stl::String Control;
    std::uint8_t Checked;
    std::uint8_t Pad29[3];
    std::int32_t Selection;
};
ABR_FIELD(Settings_Event_ABR, Kind, 0);
ABR_FIELD(Settings_Event_ABR, Control, 8);
ABR_FIELD(Settings_Event_ABR, Checked, 0x28);
ABR_FIELD(Settings_Event_ABR, Selection, 0x2c);

// GameObjectClass fields read by AvoidDanger's update.
struct Object_ABR {
    std::uint8_t Pad00[0x58];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x1c];
    Vector3_ABR Position;
    std::uint8_t Pad84[0x8c];
    void* Team;
    std::uint8_t Pad118[0x180];
    void* Type;
    std::uint8_t Pad2a0[0xa8];
    std::int8_t Team_Category;
};
ABR_FIELD(Object_ABR, Owner, 0x58);
ABR_FIELD(Object_ABR, Position, 0x78);
ABR_FIELD(Object_ABR, Team, 0x110);
ABR_FIELD(Object_ABR, Type, 0x298);
ABR_FIELD(Object_ABR, Team_Category, 0x348);

struct Danger_Type_ABR { std::uint8_t Pad00[0x2050]; float Radius; };
ABR_FIELD(Danger_Type_ABR, Radius, 0x2050);
struct Spatial_Node_ABR {
    void* Unused00;
    void* Object_Link;
    std::uint8_t Pad10[8];
    Spatial_Node_ABR* Next;
};
ABR_FIELD(Spatial_Node_ABR, Object_Link, 8);
ABR_FIELD(Spatial_Node_ABR, Next, 0x18);
struct Spatial_Query_ABR { void* Unused00; Spatial_Node_ABR* First; };
ABR_FIELD(Spatial_Query_ABR, First, 8);

struct Mode_Flag_ABR { std::uint8_t Pad00[0x20]; std::uint8_t Disabled; };
ABR_FIELD(Mode_Flag_ABR, Disabled, 0x20);
struct Mode_ABR {
    void** Vtable;
    std::uint8_t Pad08[0x10];
    void* Scene;
    std::uint8_t Pad20[8];
    Mode_Flag_ABR* Flag;
    void* Session;
};
ABR_FIELD(Mode_ABR, Vtable, 0);
ABR_FIELD(Mode_ABR, Scene, 0x18);
ABR_FIELD(Mode_ABR, Flag, 0x28);
ABR_FIELD(Mode_ABR, Session, 0x30);
struct Owner_Sound_ABR {
    std::uint8_t Pad00[0x68];
    struct Sound_Table { std::uint8_t Pad00[0x2250]; void* Event; } *Sounds;
    std::uint8_t Pad70[0x32c];
    std::uint8_t Notifications;
};
ABR_FIELD(Owner_Sound_ABR, Sounds, 0x68);
ABR_FIELD(Owner_Sound_ABR::Sound_Table, Event, 0x2250);
ABR_FIELD(Owner_Sound_ABR, Notifications, 0x39c);
struct Recruitment_Panel_ABR {
    std::uint8_t Pad00[0xff8];
    float Width;
    float Height;
    std::uint8_t Pad1000[0x111c];
    std::uint32_t Count;
    std::uint8_t Pad2120[0x580];
    std::int32_t Pending;
};
ABR_FIELD(Recruitment_Panel_ABR, Width, 0xff8);
ABR_FIELD(Recruitment_Panel_ABR, Height, 0xffc);
ABR_FIELD(Recruitment_Panel_ABR, Count, 0x211c);
ABR_FIELD(Recruitment_Panel_ABR, Pending, 0x26a0);

// Original bounds local spans rbp-0x10..rbp+8; the next local is rbp+0x10.
struct Bounds_ABR { Vector3_ABR Center; Vector3_ABR Extent; };
static_assert(sizeof(Bounds_ABR) == 0x18);
ABR_FIELD(Bounds_ABR, Center, 0);
ABR_FIELD(Bounds_ABR, Extent, 0xc);

// Formation command at rbp-0x80, with the next local at rbp-0x10.
// All fields written by 0x14058ee81..0x14058eeea, including the packed flags.
struct Formation_Command_ABR {
    Vector3_ABR Position;
    std::uint32_t Flags;
    std::uint64_t Reserved10;
    std::uint32_t Defaults[3];
    std::uint32_t Kind;
    void* Target;
    std::uint64_t Reserved30;
    std::uint64_t Reserved38;
    std::uint64_t Reserved40;
    std::uint32_t Reserved48;
    std::uint32_t Mask;
    std::uint32_t Reserved50;
    float Tolerance;
    std::uint64_t Reserved58;
    std::uint32_t Packed_Flags;
    std::uint8_t Pad64[0xc];
};
static_assert(sizeof(Formation_Command_ABR) == 0x70);
ABR_FIELD(Formation_Command_ABR, Position, 0);
ABR_FIELD(Formation_Command_ABR, Flags, 0xc);
ABR_FIELD(Formation_Command_ABR, Reserved10, 0x10);
ABR_FIELD(Formation_Command_ABR, Defaults, 0x18);
ABR_FIELD(Formation_Command_ABR, Kind, 0x24);
ABR_FIELD(Formation_Command_ABR, Target, 0x28);
ABR_FIELD(Formation_Command_ABR, Reserved30, 0x30);
ABR_FIELD(Formation_Command_ABR, Reserved38, 0x38);
ABR_FIELD(Formation_Command_ABR, Reserved40, 0x40);
ABR_FIELD(Formation_Command_ABR, Reserved48, 0x48);
ABR_FIELD(Formation_Command_ABR, Mask, 0x4c);
ABR_FIELD(Formation_Command_ABR, Reserved50, 0x50);
ABR_FIELD(Formation_Command_ABR, Tolerance, 0x54);
ABR_FIELD(Formation_Command_ABR, Reserved58, 0x58);
ABR_FIELD(Formation_Command_ABR, Packed_Flags, 0x60);

// Cell array passed by address at +0x90 to 0x1406552a0.
struct Terrain_Cells_ABR { std::uint8_t Pad00[0x90]; std::uint8_t Cells[0x18]; };
ABR_FIELD(Terrain_Cells_ABR, Cells, 0x90);

// Script state object loaded by 0x1405f7660, field sizes from its microchunks.
struct Script_State_ABR {
    std::uint8_t Pad00[0x48];
    void* Script;
    void* Value50;
    void* Value58;
    std::uint64_t Named_Value;
    game_stl::Vector<void*> References;
    std::uint8_t Flag80;
    std::uint8_t Pad81[7];
    void* Saved_Reference;
    void* Lua_Vectors;
    std::uint8_t Flag98;
    std::uint8_t Pad99[7];
    void* ValueA0;
};
ABR_FIELD(Script_State_ABR, Script, 0x48);
ABR_FIELD(Script_State_ABR, Value50, 0x50);
ABR_FIELD(Script_State_ABR, Value58, 0x58);
ABR_FIELD(Script_State_ABR, Named_Value, 0x60);
ABR_FIELD(Script_State_ABR, References, 0x68);
ABR_FIELD(Script_State_ABR, Flag80, 0x80);
ABR_FIELD(Script_State_ABR, Saved_Reference, 0x88);
ABR_FIELD(Script_State_ABR, Lua_Vectors, 0x90);
ABR_FIELD(Script_State_ABR, Flag98, 0x98);
ABR_FIELD(Script_State_ABR, ValueA0, 0xa0);

struct Goal_Maps_ABR { foundation::IdentityMap Maps; foundation::IdentityMap Vectors; };
ABR_FIELD(Goal_Maps_ABR, Maps, 0);
ABR_FIELD(Goal_Maps_ABR, Vectors, 0x40);
struct Thread_State_ABR { std::uint8_t Pad00[0xd4]; std::int32_t Epoch; };
ABR_FIELD(Thread_State_ABR, Epoch, 0xd4);

// GameModeClass slot 28, as declared in game_interfaces.hpp (land
// implementation 0x14018ceb0); RCX only, EAX tested at these call sites.
std::int32_t Mode_Kind_ABR() {
    auto* mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
    if (!mode) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
    return static_cast<std::int32_t>(reinterpret_cast<game::GameModeClass*>(mode)->Get_Sub_Mode_Type());
}

bool Matches_Control_ABR(Settings_Event_ABR* event, std::uintptr_t text, std::uint64_t size) {
    return event->Control.Size == size &&
        foundation::Compare_Byte_Spans( event->Control.c_str(), reimpl::at<const char>(text), size) == 0;
}

// These IDs were compared as immediate qwords/words in the original.
template <std::size_t N>
bool Matches_Inline_Control_ABR(Settings_Event_ABR* event, const char (&text)[N]) {
    return event->Control.Size == N - 1 && std::memcmp(event->Control.c_str(), text, N - 1) == 0;
}

void Construct_Base_Control_Name_ABR(game_stl::String* text) {
    text->Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    text->Size = 0x12;
    text->Capacity = 0x1f;
    // RIP targets 0x140817078 and 0x140817088: "IDC_PRE_BUILT_BASE\0".
    std::memcpy(text->Pointer, "IDC_PRE_BUILT_BASE\000", 0x13);
}

} // namespace

namespace leaf {

// Rule 15 and ASSIGNMENT ruling: every RAX path is residual, including the
// default switch path and the close-dialog path. Callback registered at
// 0x1400ea93c/0x1400ea9f6; switch table decoded from 0x1400eb9e8.
void Handle_Skirmish_Settings_Event_ABR(void* event_object) {
    const auto tls_index = *reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto* blocks = reinterpret_cast<void**>(__readgsqword(0x58));
    auto* guard = reimpl::at<std::int32_t>(0x140a6220c);
    if (*guard > static_cast<Thread_State_ABR*>(blocks[tls_index])->Epoch) {
        reimpl::call<void>(0x14076a054, guard);
        if (*guard == -1) {
            reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(0x1407e9fe0));
            reimpl::call<void>(0x140769ff4, guard);
        }
    }
    auto* event = static_cast<Settings_Event_ABR*>(event_object);
    auto* flags = reimpl::at<std::uint8_t>(0x140a62208);
    switch (event->Kind) {
    case 0:
        Close_Skirmish_Settings_Dialog();
        return;
    case 1:
        if (Matches_Inline_Control_ABR(event, "IDC_CANCEL_BUTTON")) Close_Skirmish_Settings_Dialog();
        if (Matches_Inline_Control_ABR(event, "IDC_BUTTON_ACCEPT")) {
            leaf::Copy_Config_Block_And_Forward_HF_Entry();
            leaf_fr::Copy_Global_Block_36_Entry();
            leaf::Copy_Shadow_Settings_Block_HH_Entry();
            leaf_gd::Copy_Global_Block_36_To_61e20_Entry();
            Close_Skirmish_Settings_Dialog();
        }
        if (Matches_Control_ABR(event, 0x140805f60, 0x13)) {
            if (*reimpl::at<void*>(0x140a621e0)) {
                *flags &= 0xdf;
                Reset_Skirmish_Options_VA();
            } else {
                Apply_Global_Option_Overrides_CC(reimpl::at<void>(0x140a621e8), *reimpl::at<std::int32_t>(0x140a621d8), 0);
            }
            Refresh_Skirmish_Options_VE();
        }
        return;
    case 3: {
        auto updated = static_cast<std::uint8_t>(*flags | 0x20);
        *flags = updated;
        if (Matches_Inline_Control_ABR(event, "IDC_ALLOW_HEROES")) {
            updated = static_cast<std::uint8_t>((updated & 0xfe) | (event->Checked != 0));
            *flags = updated;
        }
        if (Matches_Control_ABR(event, 0x140817130, 0x20)) {
            updated = static_cast<std::uint8_t>((updated & 0xfd) | (event->Checked ? 2 : 0));
            *flags = updated;
        }
        if (Matches_Control_ABR(event, 0x140817158, 0x17)) {
            updated = static_cast<std::uint8_t>((updated & 0xfb) | (event->Checked ? 4 : 0));
            *flags = updated;
        }
        if (Matches_Inline_Control_ABR(event, "IDC_PRE_BUILT_BASE")) {
            *flags = static_cast<std::uint8_t>((updated & 0xf7) | (event->Checked ? 8 : 0));
        }
        return;
    }
    case 4:
    case 5: {
        *flags |= 0x20;
        const bool final_update = event->Kind == 5;
        if (Matches_Control_ABR(event, 0x1408170a8, 0x1b)) {
            if (final_update || event->Checked) *reimpl::at<std::int32_t>(0x140a621e8) = Get_Skirmish_Credits_Slider_CW();
            Refresh_Skirmish_Credits_Value_CW();
        }
        if (Matches_Control_ABR(event, 0x1408170c8, 0x27) && *reimpl::at<void*>(0x140a621e0)) {
            if (final_update || event->Checked) {
                *reimpl::at<std::int32_t>(0x140a621ec) = Starting_Tech_Level_CN();
                Update_Tech_Sliders_TY();
            } else Update_Tech_Level_Text_TR();
        }
        if (Matches_Control_ABR(event, 0x1408170f0, 0x22) && *reimpl::at<void*>(0x140a621e0)) {
            if (final_update || event->Checked) {
                *reimpl::at<std::int32_t>(0x140a621f0) = Maximum_Tech_Level_CN();
                Update_Tech_Sliders_TY();
            } else Update_Tech_Level_Text_TR();
        }
        return;
    }
    case 7: {
        *flags |= 0x20;
        if (Matches_Control_ABR(event, 0x140817090, 0x17)) {
            const auto mode = *reimpl::at<std::uint32_t>(0x140a621d8);
            if (mode == 3) {
                *reimpl::at<std::int32_t>(0x140a621fc) = reimpl::at<std::int32_t>(0x140875d80)[event->Selection];
            } else if (mode == 4) {
                *reimpl::at<std::int32_t>(0x140a621fc) = 0x15;
            } else {
                *reimpl::at<std::int32_t>(0x140a621fc) = reimpl::at<std::int32_t>(0x140875d70)[event->Selection];
                // EDX still holds mode from 0x1400eb272 at 0x1400eb2bd.
                const bool prebuilt = reimpl::original<bool (*)(std::int32_t, std::uint32_t)>(0x1404aceb0)(event->Selection, mode);
                game_stl::String name;
                Construct_Base_Control_Name_ABR(&name);
                if (!prebuilt) {
                    const bool checked = engine::ui::Named_Checkbox_State(
                        engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name)) != 0;
                    game_stl::Tidy(&name);
                    if (!checked) {
                        Construct_Base_Control_Name_ABR(&name);
                        Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name), 1);
                        game_stl::Tidy(&name);
                        *flags |= 8;
                    }
                    Construct_Base_Control_Name_ABR(&name);
                    Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name));
                } else {
                    Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name));
                }
                game_stl::Tidy(&name);
            }
        } else if (Matches_Control_ABR(event, 0x140817018, 0x1b)) {
            *reimpl::at<std::int32_t>(0x140a621f4) = event->Selection;
        }
        return;
    }
    default: return;
    }
}
REIMPL_REPLACE(0x1400eb1c0, leaf::Handle_Skirmish_Settings_Event_ABR);

// ASSIGNMENT ruling: void; copies exactly two float components before calling.
void Issue_Global_Map_Move_ABR(const float* point, std::uint8_t queued, std::uint8_t sound) {
    const float copy[2] = {point[0], point[1]};
    Issue_Map_Move_AAB(engine::ui::HUD_Field<void,0x0>(), copy, queued, sound);
}
REIMPL_REPLACE(0x140037410, leaf::Issue_Global_Map_Move_ABR);

// Rule 15: null-root and tail-call paths only leave residual RAX.
// Callback pointer at 0x140a20b70.
void Remove_Rooted_Component_ABR(void* component) {
    if (leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component), 0)) {
        Remove_Component_YM(engine::ui::Command_Bar_At<void,0x140b27f60>(), component);
    }
}
REIMPL_REPLACE(0x140346d50, leaf::Remove_Rooted_Component_ABR);
extern "C" void* Owned_Named_Method_140346d50() noexcept {return reinterpret_cast<void*>(&leaf::Remove_Rooted_Component_ABR);}

// Rule 15: tail callee clear_identity_map is void.
void Clear_Goal_Reference_Maps_ABR(void* self) {
    auto* maps = static_cast<Goal_Maps_ABR*>(self);
    for (auto* node = maps->Maps.sentinel->next; node != maps->Maps.sentinel; node = node->next) {
        auto* value = reinterpret_cast<void*>(node->value);
        if (value) {
            engine::ai::Destroy_Plan_Reference_Map(value);
            game_stl::Game_Delete(value, 0x40);
        }
    }
    foundation::clear_identity_map(&maps->Maps);
    for (auto* node = maps->Vectors.sentinel->next; node != maps->Vectors.sentinel; node = node->next) {
        auto* value = reinterpret_cast<void*>(node->value);
        if (value) {
            Tidy_Reference_Vector_MC(value);
            game_stl::Game_Delete(value, 0x18);
        }
    }
    foundation::clear_identity_map(&maps->Vectors);
}
REIMPL_REPLACE(0x140721820, leaf::Clear_Goal_Reference_Maps_ABR);

void Update_Recruitment_Notification_ABR(void* self) {
    auto* panel = static_cast<Recruitment_Panel_ABR*>(self);
    if (panel->Count <= 1) return;
    auto* owner = static_cast<Owner_Sound_ABR*>(Current_Pointer(::players::Primary_Field<void>()));
    if (!owner->Notifications || panel->Pending > 0) return;
    auto* mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
    if (mode && mode->Flag && mode->Flag->Disabled) return;
    void* gadget = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x218));
    if (!gadget) return;
    if (!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(gadget))) {
        // Signature from call site 0x1402e5614: RCX receiver, DL=1;
        // R8 is vtable scratch, R9 is volatile. Rule 15: void tail.
        using Fn = void (*)(void*, std::uint8_t, std::uintptr_t, std::uintptr_t);
        (*static_cast<Fn**>(gadget))[0x78 / 8](gadget, 1, 0, 0);
        return;
    }
    mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
    if (::collision::Session_Has_Owner(mode->Session)) return;
    // Signature from call site 0x1402e5638: RCX receiver, EDX=0; no return used.
    using Set_Flag = void (*)(void*, std::uint32_t);
    (*static_cast<Set_Flag**>(gadget))[0x78 / 8](gadget, 0);
    const float color[3] = {1.0f, 1.0f, 1.0f};
    const float offset[3] = {-panel->Width / 2.0f, panel->Height / 2.0f - 100.0f, 0.0f};
    // ASSIGNMENT ruling at 0x1402e56a6: RDX offset, R8 color;
    // XMM2 is the stored Y component, not another argument (rule 16).
    using Place = void (*)(void*, const float*, const float*);
    (*static_cast<Place**>(gadget))[0xc8 / 8](gadget, offset, color);
    owner = static_cast<Owner_Sound_ABR*>(Current_Pointer(::players::Primary_Field<void>()));
    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), owner->Sounds->Event, 0.0f, 0, 0);
    Update_Recruitment_Panel_UW(self);
    gadget = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xe7));
    if (gadget) {
        const char* name = Text_CStr_Or_Null_Entry(gadget);
        Debug_Printf("STORY REWARD - Flashing command bar component %s\012", name);
        // Signature from call site 0x1402e5724: RCX, DL=1, R8D=0,
        // XMM3=0.0f, stack dword=0; R9 is vtable scratch.
        using Flash = void (*)(void*, std::uint8_t, std::uint32_t, float, std::uint32_t);
        (*static_cast<Flash**>(gadget))[0x120 / 8](gadget, 1, 0, 0.0f, 0);
    }
}
REIMPL_REPLACE(0x1402e5580, leaf::Update_Recruitment_Notification_ABR);

std::uint32_t Load_Script_State_ABR(void* self, void* reader_object, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* state = static_cast<Script_State_ABR*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(reader_object);
    game_stl::String script_name;
    game_stl::String value_name;
    // The original initializes the first qword, size and capacity only.
    script_name.Pointer = nullptr; script_name.Size = 0; script_name.Capacity = 15;
    value_name.Pointer = nullptr; value_name.Size = 0; value_name.Capacity = 15;
    std::int32_t count = 0;
    std::int32_t index = 0;
    std::uint8_t success = 1;
    Resize_Reference_Vector_TX(&state->References, 0, pass_r8, pass_r9);
    // Jump tables: 0x1405f7a90 (outer) and 0x1405f7ac8 (microchunks).
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 4: reader->Read_String(reinterpret_cast<std::string*>(&value_name), nullptr); break;
                case 5: reader->Read_String(reinterpret_cast<std::string*>(&script_name), nullptr); break;
                case 6: reader->Read(&state->Flag80, 1, nullptr); break;
                case 7:
                    success &= static_cast<std::uint8_t>(reader->Read(&state->Saved_Reference, 8, nullptr));
                    if (state->Saved_Reference) {
                        // ASSIGNMENT ruling: RDX was freshly loaded at
                        // 0x1405f7801 before the call at 0x1405f781d.
                        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&state->Saved_Reference),
                            reinterpret_cast<std::uint64_t>(state->Saved_Reference), 0, 0);
                    }
                    break;
                case 9: reader->Read(&state->Flag98, 1, nullptr); break;
                case 10:
                case 14: {
                    std::uint64_t saved = 0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(self));
                    break;
                }
                case 11:
                    success &= static_cast<std::uint8_t>(reader->Read(&count, 4, nullptr));
                    Resize_Reference_Vector_TX(&state->References, static_cast<std::uint64_t>(static_cast<std::int64_t>(count)), 0, 0);
                    break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 1: {
            const char* source = script_name.c_str();
            if (state->Script) Shutdown_Script_YQ(state->Script);
            game_stl::String copy;
            copy.Pointer = nullptr; copy.Size = 0; copy.Capacity = 15;
            Assign_String_TA(&copy, source, std::strlen(source));
            void* script = Allocate_Named_Lua_Script_ZM(&copy);
            if (state->Script != script) {
                if (state->Script) {
                    // Signature from call site 0x1405f7922: RCX old script;
                    // RDX is the vtable scratch. No return read.
                    using Release = void (*)(void*);
                    (*static_cast<Release**>(state->Script))[1](state->Script);
                }
                state->Script = script;
                if (script) {
                    // Signature from call site 0x1405f7934: RCX new script only.
                    using AddRef = void (*)(void*);
                    (*static_cast<AddRef**>(script))[0](script);
                }
            }
            game_stl::Tidy(&copy);
            const bool available = state->Script != nullptr;
            if (available) {
                Register_Script_Builtins_XB(state->Script);
                Register_Game_Lua_Commands_XC(state->Script);
            }
            const auto loaded = Load_Script_ZF(state->Script, reader);
            success &= static_cast<std::uint8_t>(loaded & static_cast<std::uint32_t>(available));
            break;
        }
        case 2: success &= Load_Lua_Value_VO(reader, &state->Value50, nullptr); break;
        case 3: success &= Load_Lua_Value_VO(reader, &state->Value58, nullptr); break;
        case 8: {
            void* storage = game_stl::Game_New(0x10);
            if (storage) storage = Construct_Linked_Owner_SE(storage, self);
            state->Lua_Vectors = storage;
            success &= static_cast<std::uint8_t>(Load_Lua_Vectors_VS(storage, reader));
            break;
        }
        case 12:
            success &= Load_Lua_Value_VO(reader, state->References.First + index, nullptr);
            ++index;
            break;
        case 13: success &= Load_Lua_Value_VO(reader, &state->ValueA0, nullptr); break;
        default: break;
        }
        reader->Close_Chunk();
    }
    state->Named_Value = Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()), &value_name);
    game_stl::Tidy(&value_name);
    game_stl::Tidy(&script_name);
    return success; // movzx eax,dil, not a byte-only result.
}
REIMPL_REPLACE(0x1405f7660, leaf::Load_Script_State_ABR);

std::uint32_t Update_Avoid_Danger_ABR(void* self, void* object, std::int32_t frame) {
    auto* behavior = static_cast<BehaviorClass*>(self);
    behavior->BehaviorClass::Update(static_cast<GameObjectClass*>(object), frame);
    auto* candidate = static_cast<Object_ABR*>(object);
    if (Mode_Kind_ABR() == 1 && candidate->Team_Category != -1) {
        candidate = static_cast<Object_ABR*>(Get_First_Node_Link(candidate->Team));
    }
    if (GameObjectClass_Has_Active_Orders_OI(candidate)) return 0x650000;
    auto* type = static_cast<Danger_Type_ABR*>(GameObject_Get_Effective_Type_OV(behavior->Owner));
    const float radius = type->Radius;
    if (radius == 0.0f) return 0x650000;
    auto* owner = reinterpret_cast<Object_ABR*>(behavior->Owner);
    const Bounds_ABR query_box = {owner->Position, {radius, radius, radius}};
    auto* mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
    auto* query = reinterpret_cast<Spatial_Query_ABR*>(::tiny::Get_Qword_Field<0xd8>(mode->Scene));
    Query_Spatial_Bounds_VW(query, &query_box);
    Object_ABR* danger = nullptr;
    float highest = 0.0f;
    for (auto* node = query->First; node; node = node->Next) {
        auto* other = node->Object_Link ? reinterpret_cast<Object_ABR*>(static_cast<std::uint8_t*>(node->Object_Link) - 0x28) : nullptr;
        if (other && Relate_Related_Owner_Pair_Entry(other, static_cast<std::uint32_t>(static_cast<Object_ABR*>(object)->Owner), 0)) {
            const float value = Get_Type_Scaled_Value_MC(other->Type);
            // comiss highest,value; jae skips ordered >=, but accepts NaNs.
            if (!(highest >= value)) { danger = other; highest = value; }
        }
    }
    if (!danger) return 0x650000;
    mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
    // GameModeClass slot 69, declared in game_interfaces.hpp.
    void* manager = reinterpret_cast<game::GameModeClass*>(mode)->Get_Movement_Coordinator_System();
    if (!manager) return 0x650000;
    owner = reinterpret_cast<Object_ABR*>(behavior->Owner);
    void* formation_owner = owner->Team_Category != -1 ? Get_First_Node_Link(owner->Team) : owner;
    using Find_Formation = void* (*)(const void*, const std::uint8_t*);
    void* formation = gameobject::Locomotor_Formation(manager, static_cast<const std::uint8_t*>(formation_owner));
    if (!formation) return 0x650000;
    owner = reinterpret_cast<Object_ABR*>(behavior->Owner);
    const float danger_x = danger->Position.X;
    const float danger_y = danger->Position.Y;
    const Vector3_ABR origin = owner->Position;
    const auto* record = static_cast<const Vector3_ABR*>(foundation::First_Movement_Order(formation));
    const float record_x = record->X;
    const float record_y = record->Y;
    float dz = record->Z - origin.Z;
    float dx = record_x - origin.X;
    float dy = record_y - origin.Y;
    // 0x140776d48 is sqrtf; the original adds y*y, x*x, then z*z.
    const float distance = leaf_math::Sqrt_Sum_Of_Squares( (dy * dy + dx * dx) + dz * dz);
    if (distance > 0.0f) {
        const float inverse = 1.0f / distance; // 1.0 at 0x1407ffaf8.
        dx *= inverse; dy *= inverse; dz *= inverse;
    }
    Vector3_ABR perpendicular;
    const float side = ((danger_y - record_y) * origin.X - (origin.Y - record_y) * danger_x) + (origin.Y - danger_y) * record_x;
    if (side > 0.0f) perpendicular = {-dy, dx, dz};
    else perpendicular = {dy, -dx, dz}; // unordered also takes this path.
    Vector3_ABR direction = {dx + perpendicular.X, dy + perpendicular.Y, 0.0f};
    Normalize_Vector3_Fast_BP(&direction);
    const float reach = Get_Object_Scale_WI(danger->Type, danger) - distance;
    Vector3_ABR position = {reach * direction.X + origin.X, reach * direction.Y + origin.Y, reach * direction.Z + origin.Z};
    Bounds_ABR bounds;
    mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
    // GameModeClass slot 65; ASSIGNMENT ruling at 0x14058ecbd:
    // RCX receiver, RDX=&bounds;
    // XMM1 is already stored in position (rule 16).
    using Get_Bounds = void (*)(void*, void*);
    reinterpret_cast<Get_Bounds>(mode->Vtable[0x208 / 8])(mode, &bounds);
    const auto clamp = [](float value, float center, float extent) {
        const float low = center - extent;
        if (low > value) return low;
        // minss returns its second operand for unordered/equal, preserving
        // the input NaN and signed zero, unlike a reordered clamp.
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(center + extent), _mm_set_ss(value)));
    };
    position.X = clamp(position.X, bounds.Center.X, bounds.Extent.X);
    position.Y = clamp(position.Y, bounds.Center.Y, bounds.Extent.Y);
    if (*engine::modes::Tactical_Perception_Grid_Field<void*>()) {
        const auto kind = Mode_Kind_ABR();
        mode = *engine::modes::Manager_Field<Mode_ABR*,0x38>();
        if (kind == 1) {
            // GameModeClass slot 48, signature from call site 0x14058ed93: RCX mode,
            // RDX=&position, full RAX cell object returned.
            using Find_Cell = Terrain_Cells_ABR* (*)(void*, const Vector3_ABR*);
            auto* cells = reinterpret_cast<Find_Cell>(mode->Vtable[0x180 / 8])(mode, &position);
            if (cells) {
                void* player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), reinterpret_cast<Object_ABR*>(behavior->Owner)->Owner);
                float* result = Least_Threat_Cell_Position_CD(*engine::modes::Tactical_Perception_Grid_Field<void*>(), &perpendicular.X, cells->Cells, ~std::uint64_t{0}, player);
                position = {result[0], result[1], result[2]};
            }
        } else {
            const float size = *engine::config::Game_Constants_Field<float,0x10d0>();
            const float rectangle[4] = {position.X - size / 2.0f, position.Y - size / 2.0f, size, size}; // 2.0 at 0x1408007d4.
            void* player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), reinterpret_cast<Object_ABR*>(behavior->Owner)->Owner);
            float* result = Find_Least_Threat_Cell_CJ(*engine::modes::Tactical_Perception_Grid_Field<void*>(), &perpendicular.X, rectangle, ~std::uint64_t{0}, player);
            position = {result[0], result[1], result[2]};
        }
    }
    Formation_Command_ABR command;
    command.Position = position;
    command.Flags = 0;
    command.Reserved10 = 0;
    // 0x140800850 vector constant and scalar 0x140800804 checked in image.
    command.Defaults[0] = command.Defaults[1] = command.Defaults[2] = 0x5d5e0b6b;
    command.Kind = 1;
    command.Target = nullptr;
    command.Reserved30 = command.Reserved38 = command.Reserved40 = 0;
    command.Reserved48 = 0;
    command.Mask = 0x3f;
    command.Reserved50 = 0;
    command.Tolerance = 0.01f; // 0x1408007a8.
    command.Reserved58 = 0;
    command.Packed_Flags = 0x01000001;
    owner = reinterpret_cast<Object_ABR*>(behavior->Owner);
    if (owner->Team_Category != -1) {
        formation_owner = Get_First_Node_Link(owner->Team);
        Remove_Object_From_Formation_ZH(formation, formation_owner);
    } else {
        Remove_Object_From_Formation_ZH(formation, owner);
        formation_owner = behavior->Owner;
    }
    formation = gameobject::Locomotor_Formation(manager, static_cast<const std::uint8_t*>(formation_owner));
    if (formation) {
        // Original local rbp+0x10..rbp+0x80: 0x70 bytes. Copy helper
        // writes through +0x63; preserve its complete record, not just XYZ.
        Formation_Command_ABR saved_order;
        const void* previous = foundation::First_Movement_Order(formation);
        Copy_Record_64_JR(&saved_order, previous);
        Queue_Formation_Command_ZJ(formation, &command);
        Set_Unit_Order_UU(formation, &saved_order, 0);
    }
    return 0x650000;
}
REIMPL_REPLACE(0x14058e8e0, leaf::Update_Avoid_Danger_ABR);

} // namespace leaf
