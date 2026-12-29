#include "game/events/imperial_unrest.hpp"
#include "game/ui/keyboard_options.hpp"
#include "game/ui/gameplay_options.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/behaviors/simple_i/projectile_behavior.hpp"
#include "game/ui/audio_options.hpp"
#include "game/ui/video_options.hpp"
#include "game/ui/main_options.hpp"
#include "game/ui/enhancements.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/players/control_source_query.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/saves/slot_write.hpp"
#include <cwchar>
#include "game/gameobject/movement_layer.hpp"
#include "game/ui/menu_background.hpp"
#include "game/ui/cinematic_input.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/random_hash.hpp"
#include <xmmintrin.h>
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xh/leaf_api_xh.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// UI event record, original name unknown: binding code +0x2c, modifier +0x34.
struct Binding_Event_ABI {
    std::uint64_t Kind;
    game_stl::String Name;
    std::uint32_t Unknown28;
    std::uint32_t Key;
    std::uint32_t Unknown30;
    std::uint32_t Modifier;
};
static_assert(offsetof(Binding_Event_ABI, Kind) == 0);
static_assert(offsetof(Binding_Event_ABI, Name) == 8);
static_assert(offsetof(Binding_Event_ABI, Unknown28) == 0x28);
static_assert(offsetof(Binding_Event_ABI, Key) == 0x2c);
static_assert(offsetof(Binding_Event_ABI, Modifier) == 0x34);
struct Binding_ABI { std::uint32_t Key; std::uint32_t Modifier; };
static_assert(sizeof(Binding_ABI) == 8);
// State owner read by 0x1402cd870.
struct Cinematic_State_ABI {
    std::uint8_t Pad0[0x34a];
    std::uint8_t Active;
    std::uint8_t Pad34b[0x31];
    std::int32_t Mode;
};
static_assert(offsetof(Cinematic_State_ABI, Active) == 0x34a);
static_assert(offsetof(Cinematic_State_ABI, Mode) == 0x37c);
}
namespace leaf {
void Update_Cinematic_State_ABI(void* self) {
    auto* state = static_cast<Cinematic_State_ABI*>(self);
    if (*engine::config::Game_Constants_Field<std::uint8_t,0x15d2>() && state->Active && state->Mode) {
        if (!*engine::ui::Modal_Field<std::uint8_t,0xc>() && state->Mode != 4 &&
            !*engine::modes::Manager_Field<std::uint8_t,0x1e4>())
            Enable_Pair_And_Set(engine::ui::Modal_State(), (0x1p-1f));
        state->Active = Update_Cinematic_Completion_ABE(self);
        if (!state->Active) Reset_State_Block(self);
    }
}
REIMPL_REPLACE(0x1402cd870, leaf::Update_Cinematic_State_ABI);

// Original name unknown. Matches the fixed-width control-name table in order.
void Update_Galactic_Key_Binding_ABI(void* self) {
    auto* event = static_cast<Binding_Event_ABI*>(self);
    const char* name = reimpl::at<const char>(0x1408063d0);
    for (std::int32_t index = 0; index < 24; ++index, name += 0x20) {
        const auto length = std::strlen(name);
        if (event->Name.Size == length && std::memcmp(event->Name.c_str(), name, length) == 0) {
            Binding_ABI binding{event->Key, event->Modifier};
            if (binding.Key - 0x10u > 2u) Set_Galactic_Key_Binding_ABE(index, &binding);
        }
    }
}
REIMPL_REPLACE(0x1400aaf80, leaf::Update_Galactic_Key_Binding_ABI);

// Original name unknown. Matches the fixed-width control-name table in order.
void Update_Land_Key_Binding_ABI(void* self) {
    auto* event = static_cast<Binding_Event_ABI*>(self);
    const char* name = reimpl::at<const char>(0x14080cbe0);
    for (std::int32_t index = 46; index < 67; ++index, name += 0x20) {
        const auto length = std::strlen(name);
        if (event->Name.Size == length && std::memcmp(event->Name.c_str(), name, length) == 0) {
            Binding_ABI binding{event->Key, event->Modifier};
            if (binding.Key - 0x10u > 2u) Set_Keyboard_Binding_ABC(index, &binding.Key);
        }
    }
}
REIMPL_REPLACE(0x1400adcc0, leaf::Update_Land_Key_Binding_ABI);

// Original name unknown. Matches the fixed-width control-name table in order.
void Update_Space_Key_Binding_ABI(void* self) {
    auto* event = static_cast<Binding_Event_ABI*>(self);
    const char* name = reimpl::at<const char>(0x140812e00);
    for (std::int32_t index = 90; index < 123; ++index, name += 0x20) {
        const auto length = std::strlen(name);
        if (event->Name.Size == length && std::memcmp(event->Name.c_str(), name, length) == 0) {
            Binding_ABI binding{event->Key, event->Modifier};
            if (binding.Key - 0x10u > 2u) Confirm_Space_Key_Binding_ABD(index, &binding);
        }
    }
}
REIMPL_REPLACE(0x1400b0a00, leaf::Update_Space_Key_Binding_ABI);
}

namespace {
void Normalize_Mouse_ABI(float* out, std::uint32_t packed) {
    const std::int16_t pair[2] = {static_cast<std::int16_t>(packed), static_cast<std::int16_t>(packed >> 16)};
    reimpl::original<float*(*)(float*,const std::int16_t*)>(0x14026cb30)(out,pair);
}
void Mouse_Point_ABI(float* out, std::uint32_t packed) {
    out[0] = static_cast<float>(static_cast<std::int16_t>(packed));
    out[1] = static_cast<float>(static_cast<std::int16_t>(packed >> 16));
}
bool Input_Gated_ABI() {
    return (engine::ui::Cinematic_Input_Flag(engine::ui::Modal_State()) & 0xff) != 0;
}
}
namespace leaf {
// ReleaseCapture import slot 0x1407fd770, confirmed by the PE import table.
void Mouse_Right_Release_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed) {
    (*reimpl::at<int(*)()>(reimpl::Import::USER32_ReleaseCapture))();
    float normalized[2];
    Normalize_Mouse_ABI(normalized,packed);
    if ((Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),5,0,normalized,0) & 0xff) == 0) {
        Dismiss_Nonchat_Dialog_VZ();
        float point[2]; Mouse_Point_ABI(point,packed);
        Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),5,point,0,0);
    }
}
REIMPL_REPLACE(0x1400639a0, leaf::Mouse_Right_Release_ABI);
void Mouse_Left_Release_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed) {
    (*reimpl::at<int(*)()>(reimpl::Import::USER32_ReleaseCapture))();
    float normalized[2]; Normalize_Mouse_ABI(normalized,packed);
    if ((Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),3,0,normalized,0) & 0xff) == 0) {
        Dismiss_Nonchat_Dialog_VZ();
        float point[2]; Mouse_Point_ABI(point,packed);
        if (*engine::ui::HUD_Field<std::uint8_t,0xef>() || *engine::ui::HUD_Field<std::uint8_t,0xfc>() ||
            !Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),3,point)) {
            CommandBar_Set_Selection_OT(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0);
            Mouse_Point_ABI(point,packed);
            Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),3,point,0,0);
        }
    }
}
REIMPL_REPLACE(0x140063880, leaf::Mouse_Left_Release_ABI);
std::uint8_t Mouse_Double_Click_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed) {
    if (Input_Gated_ABI() || Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),7,nullptr)) return 1;
    float normalized[2]; Normalize_Mouse_ABI(normalized,packed);
    auto result = static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),7,0,normalized,0));
    if (result) return result;
    Dismiss_Nonchat_Dialog_VZ();
    float point[2]; Mouse_Point_ABI(point,packed);
    result = Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),5,point);
    if (!result) {
        Mouse_Point_ABI(point,packed);
        result = static_cast<std::uint8_t>(Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),7,point,0,0));
    }
    return result;
}
REIMPL_REPLACE(0x140063b70, leaf::Mouse_Double_Click_ABI);
std::uint32_t Mouse_Left_Press_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed) {
    (*reimpl::at<int(*)()>(reimpl::Import::USER32_ReleaseCapture))();
    float point[2]; Mouse_Point_ABI(point,packed);
    float normalized[2]; Normalize_Mouse_ABI(normalized,packed);
    auto result = static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),1,0,normalized,0));
    if (!result) {
        Dismiss_Nonchat_Dialog_VZ();
        if (!*engine::ui::HUD_Field<std::uint8_t,0xfc>() && !*engine::ui::HUD_Field<std::uint8_t,0xef>())
            result = Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),1,point);
        if (!result) CommandBar_Set_Selection_OT(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0);
    } else if (*reimpl::at<std::uint8_t>(0x140a61eb9)) {
        Click_Mouse_Widget_YD(engine::ui::Command_Bar_At<void,0x140b27f60>());
    } else if (*reimpl::at<std::uint8_t>(0x140a62320)) {
        Click_Selected_Mouse_Widget_YB(engine::ui::Command_Bar_At<void,0x140b27f60>());
    }
    if (*engine::ui::Modal_Field<std::uint8_t,0x81>()) return result;
    Mouse_Point_ABI(point,packed);
    return Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),1,point,result,0);
}
REIMPL_REPLACE(0x140063700, leaf::Mouse_Left_Press_ABI);
std::uint8_t Mouse_Wheel_ABI(std::int32_t packed) {
    const auto delta = static_cast<std::int16_t>(static_cast<std::uint32_t>(packed) >> 16);
    float point[2] = {static_cast<float>(delta),static_cast<float>(delta)};
    const std::int32_t event = delta < 0 ? 10 : 9;
    std::int16_t steps = static_cast<std::int16_t>(delta / 120);
    if (delta < 0) steps = static_cast<std::int16_t>(-steps);
    if (engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())==1) {
        float zero[2] = {};
        if (static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),event,packed,zero,0)) == 1) return 1;
    }
    if (Input_Gated_ABI() || Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),12,point)) return 1;
    float copy[2] = {point[0],point[1]};
    return static_cast<std::uint8_t>(Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),event,copy,0,static_cast<std::uint32_t>(steps)));
}
REIMPL_REPLACE(0x140063dd0, leaf::Mouse_Wheel_ABI);
}

namespace {
// Planet and game object layouts from 0x14061b790/9f0 and 0x1404cec80.
struct Planet_Data_ABI {
    std::uint8_t Pad0[0x2f4];
    std::int32_t Corruption;
};
static_assert(offsetof(Planet_Data_ABI, Corruption)==0x2f4);
struct Object_Type_ABI { std::uint8_t Pad0[0x90]; float Range; };
static_assert(offsetof(Object_Type_ABI,Range)==0x90);
struct Object_ABI {
    void** Vtable;
    std::uint8_t Pad8[0x48];
    std::uint32_t Id;
    std::uint32_t Unknown54;
    std::int32_t Player;
    std::uint8_t Pad5c[0x1c];
    float Position[3];
    float Rotation[3];
    std::uint8_t Pad90[0x28];
    Planet_Data_ABI* Planet;
    std::uint8_t Padc0[0x28];
    Object_Type_ABI* Type;
    std::uint8_t Padf0[0x1a8];
    void* Definition;
    std::uint8_t Pad2a0[0x95];
    std::uint8_t Status;
};
static_assert(offsetof(Object_ABI,Id)==0x50);
static_assert(offsetof(Object_ABI,Player)==0x58);
static_assert(offsetof(Object_ABI,Position)==0x78);
static_assert(offsetof(Object_ABI,Rotation)==0x84);
static_assert(offsetof(Object_ABI,Planet)==0xb8);
static_assert(offsetof(Object_ABI,Type)==0xe8);
static_assert(offsetof(Object_ABI,Definition)==0x298);
static_assert(offsetof(Object_ABI,Status)==0x335);
struct Faction_ABI { std::uint8_t Pad0[0x770]; void* Capture_Sound; };
static_assert(offsetof(Faction_ABI,Capture_Sound)==0x770);
struct Player_ABI {
    std::uint8_t Pad0[0x4c]; std::uint32_t Id;
    std::uint8_t Pad50[0x12]; std::uint8_t Human;
    std::uint8_t Pad63[5]; Faction_ABI* Faction; float Credits;
};
static_assert(offsetof(Player_ABI,Id)==0x4c);
static_assert(offsetof(Player_ABI,Human)==0x62);
static_assert(offsetof(Player_ABI,Faction)==0x68);
static_assert(offsetof(Player_ABI,Credits)==0x70);
Player_ABI* Player_ABI_At(std::int32_t index) {
    return static_cast<Player_ABI*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index));
}
// signature from call site: 0x14061b86d/0x14061bac7, rcx receiver, edx=3;
// prior calls clobber r8/r9. Return rax is subsequently used as the behavior pointer.
void* Planet_Behavior_ABI(Object_ABI* object) {
    using Fn=void*(*)(void*,std::uint32_t);
    return reinterpret_cast<Fn>(object->Vtable[2])(object,3);
}
void Reset_Captured_Planet_ABI(void* behavior,Object_ABI* planet,Planet_Data_ABI* data,void* source) {
    leaf_h::Release_Self_And_Child(static_cast<leaf_h::ReleasableObject*>(source));
    if(data->Corruption!=-1)
        reimpl::original<bool(*)(void*,void*,void*,float)>(0x1403f6770)(behavior,planet,nullptr,(0x1.4p+2f));
    leaf::Reset_Planet_State_ABC(behavior,planet,1);
    leaf::GameObjectClass_Refresh_Model_YW(planet);
    leaf::Remove_Objects_Except_Faction_ZV(data,nullptr,1);
    reimpl::original<bool(*)(void*,void*)>(0x1404bda40)(data,nullptr);
    game_stl::String name;
    name.Pointer=nullptr; name.Size=7;name.Capacity=15;
    std::memcpy(name.Buffer,"NEUTRAL\000",8); // NEUTRAL
    void* faction=leaf::Find_Named_Element_Entry((&engine::factions::Primary()),&name);
    game_stl::Tidy(&name);
    if(faction) {
        auto* player=leaf_c::Find_By_Key68(reinterpret_cast<leaf_c::KeyedArrayOwner*>(::players::Primary_Field<void>()),faction);
        if(player) leaf::Reset_Planet_Control_AAV(behavior,planet,reinterpret_cast<Player_ABI*>(player)->Id);
    }
}
}
namespace leaf {
std::uint8_t Try_Hack_Planet_ABI(void*,void* actor_pointer,void* planet_pointer) {
    auto* actor=static_cast<Object_ABI*>(actor_pointer);auto* planet=static_cast<Object_ABI*>(planet_pointer);
    if(!actor||!planet||planet->Status==0xff)return 0;
    auto* contained=static_cast<Object_ABI*>(Find_Special_Contained_Object_PG(planet));
    if(!contained)return 0;
    auto* player=Player_ABI_At(actor->Player);
    if(player==Current_Pointer(::players::Primary_Field<void>()) &&
       (! ::players::Control_Source_Present<bool, void*>(player)||player->Human)) {
        Show_Hack_Superweapon_Dialog_UW(engine::ui::Command_Bar_At<void,0x140b27f60>(),actor->Id,planet->Id);return 0;
    }
    if( ::players::Control_Source_Present<bool, void*>(player)!=1||player->Human)return 0;
    auto* owner=Player_ABI_At(contained->Player);if(!owner)return 0;
    Add_Unique_Pointer_1c0_CB(owner,contained->Definition);
    void* behavior=Planet_Behavior_ABI(planet);
    Planet_Data_ABI* data=planet->Planet;
    Reset_Captured_Planet_ABI(behavior,planet,data,actor);
    return 1;
}
REIMPL_REPLACE(0x14061b790, leaf::Try_Hack_Planet_ABI);
std::uint8_t Buy_Planet_Control_ABI(void* actor_pointer,void* planet_pointer,float cost) {
    auto* actor=static_cast<Object_ABI*>(actor_pointer);auto* planet=static_cast<Object_ABI*>(planet_pointer);
    if(!actor||!planet||planet->Status==0xff)return 0;
    auto* contained=static_cast<Object_ABI*>(Find_Special_Contained_Object_PG(planet));
    if(!contained||cost>Player_ABI_At(actor->Player)->Credits) {
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return 0;
    }
    Player_Add_Credits_NF(Player_ABI_At(actor->Player),-cost,0);
    auto* owner=Player_ABI_At(contained->Player);if(!owner)return 0;
    Add_Unique_Pointer_1c0_CB(owner,contained->Definition);
    void* behavior=Planet_Behavior_ABI(planet);
    Planet_Data_ABI* data=planet->Planet;
    auto* player=Player_ABI_At(actor->Player);
    Faction_ABI* faction=player?player->Faction:nullptr;
    if(faction->Capture_Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),faction->Capture_Sound,0.0f,0,0);
    Reset_Captured_Planet_ABI(behavior,planet,data,actor);
    void* effect=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),engine::config::Game_Constants_Field<const std::string,0x12070>());
    if(effect)Create_Attached_Effect_AAA(planet,effect,nullptr);
    return 1;
}
REIMPL_REPLACE(0x14061b9f0, leaf::Buy_Planet_Control_ABI);
void Update_Projectile_Range_Position_ABI(void* self,void* object_pointer) {
    auto* object=static_cast<Object_ABI*>(object_pointer);
    if(!object->Definition)return;
    float direction[3]={0.0f,0.0f,0.0f};
    const float range=object->Type->Range;
    if(Find_Range_Escape_Angle_WB(self,object,direction))Clamp_Heading_Toward_Source_Entry(object,direction,-1.0f,true,true);
    const float x=object->Position[0],y=object->Position[1],z=object->Position[2];
    const float yaw=object->Rotation[1];
    float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
    // Native conversion preserves the original ordered scalar SSE arithmetic.
    Rotate_Matrix_Z_BP(matrix,foundation::Degrees_To_Radians(object->Rotation[2]));
    Rotate_Matrix_Y_BT(matrix,foundation::Degrees_To_Radians(yaw));
    float position[3]={((matrix[1]*0.0f+matrix[0])+matrix[2]*0.0f)*range+x,
                       y+((matrix[5]*0.0f+matrix[4])+matrix[6]*0.0f)*range,
                       z+((matrix[9]*0.0f+matrix[8])+matrix[10]*0.0f)*range};
    Update_Projectile_Hit_ABD(self,object,position);
}
REIMPL_REPLACE(0x1404cec80, leaf::Update_Projectile_Range_Position_ABI);
}

namespace {
bool Event_Name_ABI(const Binding_Event_ABI* event,const char* name,std::size_t length) {
    return event->Name.Size==length && std::memcmp(event->Name.c_str(),name,length)==0;
}
}
namespace leaf {
// Dialog callback, original name unknown. Control tab strings include the NUL
// in the compared 0x16 bytes, matching the original memcmp.
void Handle_Land_Keyboard_Dialog_ABI(void* event_pointer) {
    auto* event=static_cast<Binding_Event_ABI*>(event_pointer);
    auto window=[] {return *reimpl::at<std::int32_t>(0x140a11570);};
    void* dialogs=engine::ui::Primary_GUI_Field<void,0>();
    if(!Back_Entry_Has_Id(dialogs,window()))return;
    if(static_cast<std::uint32_t>(event->Kind)==0) {
        for(std::int32_t index=24;index<46;++index) {
            const char* control=reimpl::at<const char>(0x1408063d0)+index*0x20;
            game_stl::String name;name.Pointer=nullptr;game_stl::Construct_Empty(&name);
            Assign_String_TA(&name,control,std::strlen(control));
            const auto selected=Find_Gadget_Flag_KJ(dialogs,window(),&name);
            game_stl::Tidy(&name);
            if(selected) {
                void* pair=Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettings),index);
                Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),index,pair);
                name.Pointer=nullptr;game_stl::Construct_Empty(&name);
                Assign_String_TA(&name,control,std::strlen(control));
                Select_Named_Gadget_PC(dialogs,window(),&name,0);
                game_stl::Tidy(&name);
                Refresh_Land_Key_Bindings_ABB();return;
            }
        }
        if(*reimpl::at<std::uint8_t>(0x140a61f19)) {
            Disable_Entry_By_Id_BP(dialogs,window(),1);
            *reimpl::at<std::int32_t>(0x140a11570)=-1;
            *reimpl::at<std::uint8_t>(0x140a61f19)=0;
        }
        Initialize_Options_Dialog_VB();
    } else if(static_cast<std::uint32_t>(event->Kind)==1) {
        if(Event_Name_ABI(event,"IDC_OK",6)) {
            reimpl::original<void(*)()>(0x1400abd20)();Initialize_Options_Dialog_VB();
        } else if(Event_Name_ABI(event,"IDC_APPLY",9)) {
            Copy_Assign_Vector8(player_profile::Field<void>(&PlayerProfileClass::KeySettings),player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy));
            (&player_profile::Global())->PlayerProfileClass::Save();
            game_stl::String name;std::memcpy(name.Buffer,"IDC_APPLY\000",10);name.Size=9;name.Capacity=15;
            Invoke_Named_Control_Slot12_RD(dialogs,window(),reinterpret_cast<const std::string*>(&name));
            game_stl::Tidy(&name);
        } else if(Event_Name_ABI(event,"IDC_RESTORE_DEFAULTS",20)) {
            Initialize_Default_Key_Bindings_NX(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy));Refresh_Land_Key_Bindings_ABB();
        }
    } else if(static_cast<std::uint32_t>(event->Kind)==2 && static_cast<std::uint8_t>(event->Unknown28)) {
        if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_1",22)) {reimpl::original<void(*)()>(0x1400abd20)();Open_Galactic_Keyboard_Dialog_ABE();}
        else if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_3",22)) {reimpl::original<void(*)()>(0x1400abd20)();Open_Tactical_Keyboard_Dialog_ABE();}
        else if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_4",22)) {reimpl::original<void(*)()>(0x1400abd20)();Open_Special_Key_Options_ABD();}
        else if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_5",22)) {reimpl::original<void(*)()>(0x1400abd20)();Open_Space_Keyboard_Options_ABC();}
    } else if(static_cast<std::uint32_t>(event->Kind)==14) {
        const char* control=reimpl::at<const char>(0x140809ad0);
        for(std::int32_t index=24;index<46;++index,control+=0x20) {
            const auto length=std::strlen(control);
            if(Event_Name_ABI(event,control,length)) {
                Binding_ABI binding{event->Key,event->Modifier};
                if(binding.Key-0x10u>2u)Confirm_Land_Key_Binding_ABD(index,&binding);
            }
        }
    }
}
REIMPL_REPLACE(0x1400abd60, leaf::Handle_Land_Keyboard_Dialog_ABI);
// Dialog callback, original name unknown. Control tab strings include the NUL
// in the compared 0x16 bytes, matching the original memcmp.
void Handle_Special_Keyboard_Dialog_ABI(void* event_pointer) {
    auto* event=static_cast<Binding_Event_ABI*>(event_pointer);
    auto window=[] {return *reimpl::at<std::int32_t>(0x140a11610);};
    void* dialogs=engine::ui::Primary_GUI_Field<void,0>();
    if(!Back_Entry_Has_Id(dialogs,window()))return;
    if(static_cast<std::uint32_t>(event->Kind)==0) {
        for(std::int32_t index=67;index<90;++index) {
            const char* control=reimpl::at<const char>(0x1408063d0)+index*0x20;
            game_stl::String name;name.Pointer=nullptr;game_stl::Construct_Empty(&name);
            Assign_String_TA(&name,control,std::strlen(control));
            const auto selected=Find_Gadget_Flag_KJ(dialogs,window(),&name);
            game_stl::Tidy(&name);
            if(selected) {
                void* pair=Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettings),index);
                Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),index,pair);
                name.Pointer=nullptr;game_stl::Construct_Empty(&name);
                Assign_String_TA(&name,control,std::strlen(control));
                Select_Named_Gadget_PC(dialogs,window(),&name,0);
                game_stl::Tidy(&name);
                Refresh_Key_Binding_Controls_AAZ();return;
            }
        }
        if(*reimpl::at<std::uint8_t>(0x140a61f1b)) {
            Disable_Entry_By_Id_BP(dialogs,window(),1);
            *reimpl::at<std::int32_t>(0x140a11610)=-1;
            *reimpl::at<std::uint8_t>(0x140a61f1b)=0;
        }
        Initialize_Options_Dialog_VB();
    } else if(static_cast<std::uint32_t>(event->Kind)==1) {
        if(Event_Name_ABI(event,"IDC_OK",6)) {
            reimpl::original<void(*)()>(0x1400aea60)();Initialize_Options_Dialog_VB();
        } else if(Event_Name_ABI(event,"IDC_APPLY",9)) {
            Copy_Assign_Vector8(player_profile::Field<void>(&PlayerProfileClass::KeySettings),player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy));
            (&player_profile::Global())->PlayerProfileClass::Save();
            game_stl::String name;std::memcpy(name.Buffer,"IDC_APPLY\000",10);name.Size=9;name.Capacity=15;
            Invoke_Named_Control_Slot12_RD(dialogs,window(),reinterpret_cast<const std::string*>(&name));
            game_stl::Tidy(&name);
        } else if(Event_Name_ABI(event,"IDC_RESTORE_DEFAULTS",20)) {
            Initialize_Default_Key_Bindings_NX(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy));Refresh_Key_Binding_Controls_AAZ();
        }
    } else if(static_cast<std::uint32_t>(event->Kind)==2 && static_cast<std::uint8_t>(event->Unknown28)) {
        if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_1",22)) {reimpl::original<void(*)()>(0x1400aea60)();Open_Galactic_Keyboard_Dialog_ABE();}
        else if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_2",22)) {reimpl::original<void(*)()>(0x1400aea60)();Open_Land_Keyboard_Options_ABC();}
        else if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_3",22)) {reimpl::original<void(*)()>(0x1400aea60)();Open_Tactical_Keyboard_Dialog_ABE();}
        else if(Event_Name_ABI(event,"IDC_KEYBOARD_OPTIONS_5",22)) {reimpl::original<void(*)()>(0x1400aea60)();Open_Space_Keyboard_Options_ABC();}
    } else if(static_cast<std::uint32_t>(event->Kind)==14) {
        const char* control=reimpl::at<const char>(0x14080fcd0);
        for(std::int32_t index=67;index<90;++index,control+=0x20) {
            const auto length=std::strlen(control);
            if(Event_Name_ABI(event,control,length)) {
                Binding_ABI binding{event->Key,event->Modifier};
                if(binding.Key-0x10u>2u)Set_Space_Key_Binding_ABE(index,&binding);
            }
        }
    }
}
REIMPL_REPLACE(0x1400aeaa0, leaf::Handle_Special_Keyboard_Dialog_ABI);
}

namespace {
struct Movement_State_ABI {
    std::uint8_t Pad0[0x30]; void* Spline; float Time; float Destination[3];
    void* Renderable; std::uint8_t Has_Detour; std::uint8_t Pad51[0x13];
    float Damage; std::uint8_t Pad68[8];std::uint32_t Damage_Cause;
    std::uint8_t Pad74[0x1c];float Speed;
};
static_assert(offsetof(Movement_State_ABI,Spline)==0x30);
static_assert(offsetof(Movement_State_ABI,Time)==0x38);
static_assert(offsetof(Movement_State_ABI,Destination)==0x3c);
static_assert(offsetof(Movement_State_ABI,Renderable)==0x48);
static_assert(offsetof(Movement_State_ABI,Has_Detour)==0x50);
static_assert(offsetof(Movement_State_ABI,Damage)==0x64);
static_assert(offsetof(Movement_State_ABI,Damage_Cause)==0x70);
static_assert(offsetof(Movement_State_ABI,Speed)==0x90);
struct Range_Definition_ABI {
    std::uint8_t Pad0[0x1e90];float Damage_Radius;
    std::uint8_t Pad1e94[0x554];float Obstacle_Radius;
};
static_assert(offsetof(Range_Definition_ABI,Damage_Radius)==0x1e90);
static_assert(offsetof(Range_Definition_ABI,Obstacle_Radius)==0x23e8);
struct Damage_Object_ABI {
    std::uint8_t Pad0[0x2a0];void* Damage_State;
    std::uint8_t Pad2a8[0x92];std::uint8_t Exclusion;
    std::uint8_t Pad33b[0x65];std::uint8_t Flags;
};
static_assert(offsetof(Damage_Object_ABI,Damage_State)==0x2a0);
static_assert(offsetof(Damage_Object_ABI,Exclusion)==0x33a);
static_assert(offsetof(Damage_Object_ABI,Flags)==0x3a0);
struct Radius_Record_ABI { std::uint8_t Pad0[0x20];float Radius; };
static_assert(offsetof(Radius_Record_ABI,Radius)==0x20);
struct Object_List_ABI { std::uint64_t Unknown;Object_ABI** Items;std::int32_t Count; };
static_assert(offsetof(Object_List_ABI,Items)==8);
static_assert(offsetof(Object_List_ABI,Count)==0x10);
struct Mode_ABI {void** Vtable; std::uint8_t Pad8[0x10];void* Objects;};
static_assert(offsetof(Mode_ABI,Objects)==0x18);
template<class Fn> Fn Slot_ABI(void* receiver,std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(receiver))[slot]);
}
std::int32_t Movement_Mode_ABI() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode)return *engine::modes::Manager_Field<std::int32_t,0x1c>();
    // GameModeClass slot 28, Get_Sub_Mode_Type: implementations 0x14017d070,
    // 0x14018ceb0 and 0x14018cec0 return eax and read no arguments.
    return static_cast<std::int32_t>(static_cast<game::GameModeClass*>(mode)->Get_Sub_Mode_Type());
}
void Update_Spline_Renderable_ABI(Object_ABI* object,Movement_State_ABI* state) {
    // Signatures from call sites 0x1404cf534..59f and 0x1404cfd51..dbc:
    // slots 0/1: only rcx defined (retain/release); slot 15: rcx only, rdx is
    // vtable scratch; slots 21/22: rcx scene, rdx renderable, r8 vtable scratch.
    auto scene=[&] {
        void* render=reinterpret_cast<void*>(leaf::GameObjectClass_Get_Render_Scene_OZ(object));
        return Slot_ABI<void*(*)(void*)>(render,15)(render);
    };
    if(!projectiles::Spline_Rendering_Enabled_Flag()) {
        if(state->Renderable) {
            void* receiver=scene();
            Slot_ABI<void(*)(void*,void*)>(receiver,22)(receiver,state->Renderable);
            if(state->Renderable) {
                Slot_ABI<void(*)(void*)>(state->Renderable,1)(state->Renderable);
                state->Renderable=nullptr;
            }
        }
    } else if(!state->Renderable) {
        void* renderable=game_stl::Game_New(0xf0);
        if(renderable)renderable=reimpl::original<void*(*)(void*,void*)>(0x1407ad2e0)(renderable,state->Spline);
        if(state->Renderable!=renderable) {
            if(state->Renderable)Slot_ABI<void(*)(void*)>(state->Renderable,1)(state->Renderable);
            state->Renderable=renderable;
            if(renderable)Slot_ABI<void(*)(void*)>(renderable,0)(renderable);
        }
        void* receiver=scene();
        Slot_ABI<void(*)(void*,void*)>(receiver,21)(receiver,state->Renderable);
    }
}
bool Needs_Spline_ABI(Movement_State_ABI* state) {
    const float sentinel=(-0x1.bc16d6p+59f);
    return !state->Spline && (state->Destination[0]!=sentinel||state->Destination[1]!=sentinel||state->Destination[2]!=sentinel);
}
}
namespace leaf {
void Update_Damaging_Spline_ABI(void* self,void* object_pointer) {
    auto* object=static_cast<Object_ABI*>(object_pointer);
    if(!object||!object->Definition||!object->Type)return;
    auto* definition=static_cast<Range_Definition_ABI*>(object->Definition);
    auto* state=reinterpret_cast<Movement_State_ABI*>(object->Type);
    if(Needs_Spline_ABI(state))Build_Direct_Movement_Path_XV(self,object);
    Update_Spline_Renderable_ABI(object,state);
    if(!state->Spline)return;
    state->Time=state->Speed+state->Time;
    std::int32_t segment=0;float position[3];
    if(!Evaluate_Spline_KQ(state->Spline,state->Time,position,nullptr,&segment)) {
        std::memcpy(position,object->Position,sizeof position);
        Update_Projectile_Effects_AAY(self,object,position,0,1);return;
    }
    float direction[3];Direction_To_Euler_BV(direction,object->Position,position);
    Clamp_Heading_Toward_Source_Entry(object,direction,-1.0f,true,true);
    Update_Projectile_Hit_ABD(self,object,position);
    state=reinterpret_cast<Movement_State_ABI*>(object->Type);
    const float radius=definition->Damage_Radius;
    if(!state)return;
    float origin[3];std::memcpy(origin,object->Position,sizeof origin);
    auto* list=static_cast<Object_List_ABI*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_ABI*,0x38>())->Objects,2,-1,object->Player,origin,radius,0x7fffffff,-1));
    if(!list)return;
    for(std::int32_t i=0;i<list->Count;++i) {
        Object_ABI* target=list->Items[i];if(!target)continue;
        if(!Relate_Related_Owner_Pair_Entry(target,static_cast<std::uint32_t>(object->Player),0))continue;
        auto* damage=reinterpret_cast<Damage_Object_ABI*>(target);
        if((damage->Flags&0xc2)||damage->Exclusion!=0xff||!damage->Damage_State)continue;
        const float dx=target->Position[0]-object->Position[0],dy=target->Position[1]-object->Position[1],dz=target->Position[2]-object->Position[2];
        if(radius*radius>=(dy*dy+dx*dx)+dz*dz)
            Take_Damage_ZT(target,state->Damage_Cause,state->Damage,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
    }
}
REIMPL_REPLACE(0x1404cf460, leaf::Update_Damaging_Spline_ABI);
void Update_Avoiding_Spline_ABI(void* self,void* object_pointer) {
    auto* object=static_cast<Object_ABI*>(object_pointer);
    if(!object||!object->Definition||!object->Type)return;
    auto* state=reinterpret_cast<Movement_State_ABI*>(object->Type);
    if(Needs_Spline_ABI(state)) {
        const auto mode=Movement_Mode_ABI();
        if(mode==1)Build_Curved_Movement_Path_XV(self,object);
        else if(mode==2)Build_Movement_Spline_XU(self,object);
        else return;
    }
    Update_Spline_Renderable_ABI(object,state);
    if(!state->Spline)return;
    state->Time=state->Speed+state->Time;
    std::int32_t segment=0;float position[3];
    if(!Evaluate_Spline_KQ(state->Spline,state->Time,position,nullptr,&segment)) {
        std::memcpy(position,object->Position,sizeof position);
        Update_Projectile_Effects_AAY(self,object,position,0,1);return;
    }
    float direction[3];Direction_To_Euler_BV(direction,object->Position,position);
    Clamp_Heading_Toward_Source_Entry(object,direction,-1.0f,true,true);
    auto* radius_objects=static_cast<DynamicVectorClass<void*>*>(gameobject::Radius_Objects());
    for(std::int32_t i=0;i<radius_objects->ActiveCount;++i) {
        Object_ABI* target=static_cast<Object_ABI*>(radius_objects->Vector[i]);if(!target)continue;
        if(Relate_Flag_Owner_Pair_Entry(target,static_cast<std::uint32_t>(object->Player),0))continue;
        auto* definition=static_cast<Range_Definition_ABI*>(target->Definition);
        if(!Is_Unit_Ability_Enabled_VU(reinterpret_cast<GameObjectClass*>(target),0x20,1) && !(definition->Obstacle_Radius>0.0f) &&
           !gameobject::Has_Special_Ability_Count_Positive(reinterpret_cast<GameObjectClass*>(target)))continue;
        float radius=definition->Obstacle_Radius;
        auto* record=static_cast<Radius_Record_ABI*>(Scan_Records_From_Index_Entry(target,0x20));if(record)radius=record->Radius;
        if(gameobject::Has_Special_Ability_Count_Positive(reinterpret_cast<GameObjectClass*>(target))) {
            record=static_cast<Radius_Record_ABI*>(Scan_Records_From_Index_Entry(target,0x3f));if(record)radius=record->Radius;
        }
        float dx=target->Position[0]-object->Position[0],dy=target->Position[1]-object->Position[1],dz=target->Position[2]-object->Position[2];
        const float old_distance=(dy*dy+dx*dx)+dz*dz;
        dx=target->Position[0]-position[0];dy=target->Position[1]-position[1];dz=target->Position[2]-position[2];
        if(radius*radius>=(dy*dy+dx*dx)+dz*dz && old_distance>=radius*radius) {
            if(state->Has_Detour)state->Has_Detour=0;
            const auto mode=Movement_Mode_ABI();
            if(mode==1)Build_Rear_Sphere_Detour_XW(self,object,target);
            else if(mode==2)Build_Front_Sphere_Detour_XW(self,object,target);
            else return;
        }
    }
    Update_Projectile_Hit_ABD(self,object,position);
}
REIMPL_REPLACE(0x1404cfc40, leaf::Update_Avoiding_Spline_ABI);
}

namespace {
struct Lobby_Menu_ABI {std::uint32_t Refresh_Time;std::uint32_t Dialog;};
static_assert(offsetof(Lobby_Menu_ABI,Refresh_Time)==0);
static_assert(offsetof(Lobby_Menu_ABI,Dialog)==4);
struct Lobby_Service_ABI {std::uint8_t Pad0[0x348];std::uint8_t Dirty;};
static_assert(offsetof(Lobby_Service_ABI,Dirty)==0x348);
void Return_From_Options_ABI() {
    engine::ui::Close_Main_Options();
    if(*engine::modes::Manager_Field<void*,0x38>()&&!*engine::modes::Manager_Field<std::uint8_t,0x1e4>()) {
        if(!*reimpl::at<std::uint8_t>(0x140a61eb9))leaf::Show_Game_Options_VF();
    } else leaf::Show_Main_Menu_AAY();
}
}
namespace leaf {
void Handle_Internet_Menu_ABI(void* self,void* event_pointer) {
    auto* menu=static_cast<Lobby_Menu_ABI*>(self);auto* event=static_cast<Binding_Event_ABI*>(event_pointer);
    const auto kind=static_cast<std::uint32_t>(event->Kind);
    if(kind==0) {Close_Menu_Entry_ABD(self);return;}
    if(kind==10) {if(Event_Name_ABI(event,"IDC_GAME_LIST",13))Join_Selected_Lobby_VO(self);return;}
    if(kind==12) {
        const auto now=engine::timing::Clock_Ticks(); // timeGetTime import
        if(now-menu->Refresh_Time-engine::timing::Clock_Origin()>10000u) {
            Request_Lobby_List_PS(static_cast<void*>(engine::steam::Get_Lobby()));
            menu->Refresh_Time=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
        }
        auto* service=static_cast<Lobby_Service_ABI*>(static_cast<void*>(engine::steam::Get_Lobby()));
        if(service->Dirty)Refresh_Server_List_XU(menu->Dialog);
        return;
    }
    if(kind!=1)return;
    if(Event_Name_ABI(event,"IDC_INTERNET_EXIT_BUTTON",24))Close_Menu_Entry_ABD(self);
    else if(Event_Name_ABI(event,"IDC_INTERNET_HOST_GAME_BUTTON",29))Initialize_Host_Options_VD(0);
    else if(Event_Name_ABI(event,"IDC_INTERNET_JOIN_GAME_BUTTON",29))Join_Selected_Lobby_VO(self);
    else if(Event_Name_ABI(event,"IDC_INTERNET_REFRESH_GAME_LIST_BUTTON",37))Request_Lobby_List_PS(static_cast<void*>(engine::steam::Get_Lobby()));
    else if(Event_Name_ABI(event,"IDC_INTERNET_SERVER_NAME_BUTTON",31))Toggle_Game_List_Sort(1,menu->Dialog);
    else if(Event_Name_ABI(event,"IDC_INTERNET_GAME_TYPE_BUTTON",29))Toggle_Game_List_Sort(5,menu->Dialog);
    else if(Event_Name_ABI(event,"IDC_INTERNET_PLAYERS_BUTTON",27))Toggle_Game_List_Sort(4,menu->Dialog);
    else if(Event_Name_ABI(event,"IDC_INTERNET_MAP_NAME_BUTTON",28))Toggle_Game_List_Sort(2,menu->Dialog);
    else if(Event_Name_ABI(event,"IDC_INTERNET_PING_BUTTON",24))Toggle_Game_List_Sort(3,menu->Dialog);
    else if(Event_Name_ABI(event,"IDC_SET_FILTER_BUTTON",21))return;
    else if(Event_Name_ABI(event,"IDC_INTERNET_HOME_BUTTON",24)) {static_cast<void*>(engine::steam::Get_Lobby());Open_Steam_News_US();}
    else if(Event_Name_ABI(event,"IDC_INTERNET_COMMUNITY_BUTTON",29)) {static_cast<void*>(engine::steam::Get_Lobby());Open_Steam_Community_UR();}
    else if(Event_Name_ABI(event,"IDC_INTERNET_QUICK_MATCH_BUTTON",31)||Event_Name_ABI(event,"IDC_INTERNET_CUSTOM_MATCH_BUTTON",32))return;
    else if(Event_Name_ABI(event,"IDC_INTERNET_PLAYER_PROFILE_BUTTON",34)) {static_cast<void*>(engine::steam::Get_Lobby());reimpl::original<void(*)()>(0x140071de0)();}
    else if(Event_Name_ABI(event,"IDC_INTERNET_OPTIONS_BUTTON",27)) {static_cast<void*>(engine::steam::Get_Lobby());reimpl::original<void(*)()>(0x140071db0)();}
    else if(Event_Name_ABI(event,"IDC_INTERNET_BUDDIES_BUTTON",27)) {static_cast<void*>(engine::steam::Get_Lobby());reimpl::original<void(*)()>(0x140071bd0)();}
}
REIMPL_REPLACE(0x140026220, leaf::Handle_Internet_Menu_ABI);
void Handle_Main_Options_ABI(void* event_pointer) {
    auto* event=static_cast<Binding_Event_ABI*>(event_pointer);
    if(engine::ui::enhancements::Is_Open()) return;
    if(Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Main_Options().Id)!=1)return;
    const auto kind=static_cast<std::uint32_t>(event->Kind);
    if(!kind){Return_From_Options_ABI();return;}
    if(kind!=1)return;
    if(Event_Name_ABI(event,"IDC_OK_MAIN",11)||Event_Name_ABI(event,"IDC_OK_IN_GAME",14)){Return_From_Options_ABI();return;}
    if(Event_Name_ABI(event,"IDC_MAIN_OPTIONS_AUDIO",22)||Event_Name_ABI(event,"IDC_IN_GAME_OPTIONS_AUDIO",25)) {
        if(*audio::Primary_Audio_Field<std::uint8_t,0x0>()!=1)return;
        engine::ui::Close_Main_Options();
        if(!engine::ui::Audio_Options().Active){Show_Audio_Options_VE();return;}
    }
    if(Event_Name_ABI(event,"IDC_MAIN_OPTIONS_VIDEO",22)||Event_Name_ABI(event,"IDC_IN_GAME_OPTIONS_VIDEO",25)) {
        engine::ui::Close_Main_Options();
        if(!engine::ui::Video_Options().Active){Initialize_Video_Options_WD();return;}
    }
    if(Event_Name_ABI(event,engine::ui::enhancements::ButtonName,sizeof(engine::ui::enhancements::ButtonName)-1)) {
        engine::ui::enhancements::Open();
        return;
    }
    if(Event_Name_ABI(event,"IDC_MAIN_OPTIONS_MODS",21)) {
        if (!*engine::modes::Manager_Field<void*,0x38>() || *engine::modes::Manager_Field<std::uint8_t,0x1e4>()) {
            engine::ui::Close_Main_Options();
            Open_Mod_Selection_YC();
        }
        return;
    }
    if(Event_Name_ABI(event,"IDC_MAIN_OPTIONS_NETWORK",24) ||
       Event_Name_ABI(event,"IDC_IN_GAME_OPTIONS_NETWORK",27)) return;
    if(Event_Name_ABI(event,"IDC_MAIN_OPTIONS_KEYBOARD",25)||Event_Name_ABI(event,"IDC_IN_GAME_OPTIONS_KEYBOARD",28)) {
        engine::ui::Close_Main_Options();
        engine::ui::Open_Keyboard_Options();
        return;
    }
    if(Event_Name_ABI(event,"IDC_MENU_PETRO_LOGO",19)) {
        (void)engine::steam::Get_Lobby();
        reimpl::original<void(*)()>(0x140071ed0)();
        game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=19;name.Capacity=31;
        std::memcpy(name.Pointer,"IDC_MENU_PETRO_LOGO\000",20);
        leaf::Take_Value_90_And_Mark_Q(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Main_Options().Id,reinterpret_cast<const std::string*>(&name));
        game_stl::Tidy(&name);
    }
    if(Event_Name_ABI(event,"IDC_MENU_CREDITS",16)) {
        if(*engine::video::Field<void*,0x140b30690>())Stop_Movie_Rendering_RN();
        if(*engine::application::Demo_Field<std::uint8_t,0xc>())reimpl::original<void(*)(void*,std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
        engine::ui::Release_Menu_Background();engine::ui::Close_Main_Options();
        Play_Movie_WI(engine::video::Receiver(), "Credits", 1, &Show_Main_Menu_AAY, 1, 0);
    }
    if(Event_Name_ABI(event,"IDC_MAIN_OPTIONS_GAMEPLAY",25)||Event_Name_ABI(event,"IDC_IN_GAME_OPTIONS_GAMEPLAY",28)) {
        engine::ui::Close_Main_Options();
        Open_Gameplay_Options_XH();
    }
}
REIMPL_REPLACE(0x1400d35e0, leaf::Handle_Main_Options_ABI);
}

namespace {
struct Attachment_State_ABI {std::uint8_t Pad0[0x4d];std::uint8_t Finished;};
static_assert(offsetof(Attachment_State_ABI,Finished)==0x4d);
struct Attachment_ABI {std::uint8_t Pad0[0x20];Attachment_State_ABI* State;float Time;};
static_assert(offsetof(Attachment_ABI,State)==0x20);
static_assert(offsetof(Attachment_ABI,Time)==0x28);
struct Coordinator_ABI {
    std::uint8_t Pad0[0x10];game_stl::Vector<void*> Groups;game_stl::Vector<void*> Targets;
    std::uint8_t Pad40[0x24];std::int32_t State;void* Object;Attachment_ABI* Attachment;
    std::uint8_t Pad78[0x34];std::uint32_t Schedule;std::uint32_t Start;
};
static_assert(offsetof(Coordinator_ABI,Groups)==0x10);
static_assert(offsetof(Coordinator_ABI,Targets)==0x28);
static_assert(offsetof(Coordinator_ABI,State)==0x64);
static_assert(offsetof(Coordinator_ABI,Object)==0x68);
static_assert(offsetof(Coordinator_ABI,Attachment)==0x70);
static_assert(offsetof(Coordinator_ABI,Schedule)==0xac);
static_assert(offsetof(Coordinator_ABI,Start)==0xb0);
struct Planet_Garrison_ABI {
    std::uint8_t Pad0[0x6c];std::int32_t Player;
    std::uint8_t Pad70[0x58];Object_ABI** Objects;std::int32_t Count;
    std::uint8_t Padd4[0xc];GameObjectClass** Transports;std::int32_t Transport_Count;
};
static_assert(offsetof(Planet_Garrison_ABI,Player)==0x6c);
static_assert(offsetof(Planet_Garrison_ABI,Objects)==0xc8);
static_assert(offsetof(Planet_Garrison_ABI,Count)==0xd0);
static_assert(offsetof(Planet_Garrison_ABI,Transports)==0xe0);
static_assert(offsetof(Planet_Garrison_ABI,Transport_Count)==0xe8);
struct Actor_Flags_ABI {std::uint8_t Pad0[0x3a2];std::uint8_t Flags;};
static_assert(offsetof(Actor_Flags_ABI,Flags)==0x3a2);
struct Faction_Unit_ABI {std::uint8_t Pad0[0x2ac8];void* Required_Unit;};
static_assert(offsetof(Faction_Unit_ABI,Required_Unit)==0x2ac8);
struct Story_Mode_ABI {void** Vtable;std::uint8_t Pad8[0x20];void* Story;};
static_assert(offsetof(Story_Mode_ABI,Story)==0x28);
struct Story_Record_ABI {
    std::int32_t Kind;std::int32_t Player;std::uint64_t Value;float Extra;std::uint16_t Flags;
    std::uint8_t Pad16[2];game_stl::Vector<game_stl::String> Names;
};
static_assert(offsetof(Story_Record_ABI,Kind)==0);
static_assert(offsetof(Story_Record_ABI,Player)==4);
static_assert(offsetof(Story_Record_ABI,Value)==8);
static_assert(offsetof(Story_Record_ABI,Extra)==0x10);
static_assert(offsetof(Story_Record_ABI,Flags)==0x14);
static_assert(offsetof(Story_Record_ABI,Names)==0x18);
void Tidy_Story_ABI(Story_Record_ABI* record) {
    if(!record->Names.First)return;
    for(auto* name=record->Names.First;name!=record->Names.Last;++name)game_stl::Tidy(name);
    game_stl::Free_Storage(&record->Names);
}
bool Has_Required_Transport_ABI(Planet_Garrison_ABI* data,void* required) {
    bool found=false;
    for(std::int32_t i=0;i<data->Transport_Count;++i) {
        auto* objects=gameobject::Get_Transport_Objects(data->Transports[i]);
        if(objects)for(std::int32_t j=0;j<objects->Count();++j)
            if(static_cast<Object_ABI*>(static_cast<void*>(objects->Vector[j]))->Definition==required)found=true;
    }
    return found;
}
}
namespace leaf {
std::uintptr_t Update_Movement_Groups_ABI(void* self) {
    auto* coordinator=static_cast<Coordinator_ABI*>(self);
    LandMovementCoordinatorClass_Run_OZ(self);
    const auto period=*engine::config::Game_Constants_Field<std::uint32_t,0x152c>();
    const auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    std::uintptr_t result=frame/period;
    if(engine::application::space_trace::hardpoints && coordinator->State==3){
        for(auto** group=coordinator->Groups.First;group!=coordinator->Groups.Last;++group)
            engine::application::space_trace::Observe_Formation(*group,"poll",-1,0x3fffff,coordinator,frame,period);
    }
    if(coordinator->Schedule%period!=frame%period||coordinator->Start>frame||coordinator->State!=3)return result;
    result=reinterpret_cast<std::uintptr_t>(coordinator->Targets.Last)-reinterpret_cast<std::uintptr_t>(coordinator->Targets.First);
    if(!(result&~std::uintptr_t(7)))return result;
    auto* attachment=coordinator->Attachment;
    if(coordinator->Object && (!attachment||(attachment->State&&attachment->State->Finished==1&&0.0f>=attachment->Time))) {
        auto* next=static_cast<Attachment_ABI*>(Find_Preferred_Attachment_NE(coordinator->Object,*coordinator->Targets.First));
        if(next) {
            coordinator->Attachment=next;
            for(std::uint32_t i=0;i<coordinator->Groups.size();++i)
                reimpl::original<void(*)(void*,std::uint64_t,void*)>(0x140420930)(coordinator->Groups.First[i],reinterpret_cast<std::uint64_t>(coordinator->Object),next);
        }
    }
    game_stl::Vector<void*> layer1{},layer2{},layer4{},layer32{};
    for(std::uint32_t i=0;i<coordinator->Groups.size();++i) {
        void* group=coordinator->Groups.First[i];
        if(static_cast<std::int32_t>(static_cast<std::uint64_t>(foundation::Formation_Member_Count(group)))==0)continue;
        void* object=leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(group),0);
        if(!object)continue;
        const auto layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(static_cast<GameObjectClass*>(object)),static_cast<std::uint8_t>(0)));
        game_stl::Vector<void*>* vector=nullptr;
        switch(layer){case 1:vector=&layer1;break;case 2:vector=&layer2;break;case 4:vector=&layer4;break;case 32:vector=&layer32;break;default:break;}
        if(vector){if(vector->Last==vector->End)Insert_Qword_SV(vector,vector->Last,&group);else *vector->Last++=group;}
    }
    Check_Group_Movement_ABE(self,&layer4);Check_Group_Movement_ABE(self,&layer2);
    Check_Group_Movement_ABE(self,&layer1);Check_Group_Movement_ABE(self,&layer32);
    if(layer32.First)game_stl::Free_Storage(&layer32);
    if(layer1.First)game_stl::Free_Storage(&layer1);
    if(layer2.First)game_stl::Free_Storage(&layer2);
    if(layer4.First)game_stl::Free_Storage(&layer4);
    return 0; // Only the final void helpers / sized delete leave rax on this path.
}
REIMPL_REPLACE(0x1405d51e0, leaf::Update_Movement_Groups_ABI);
std::uint8_t Apply_Planet_Effect_ABI(void* self,void* actor_pointer,void* planet_pointer,std::uintptr_t pass_r9) {
    auto* actor=static_cast<Object_ABI*>(actor_pointer);auto* planet=static_cast<Object_ABI*>(planet_pointer);
    // signature from call site 0x14070768f: rcx=self; rdx/r8 entry parameters;
    // preserve incoming integer r9 as well. Only al is consumed.
    if(!Slot_ABI<std::uint8_t(*)(void*,void*,void*,std::uintptr_t)>(self,5)(self,actor,planet,pass_r9))return 0;
    void* behavior=Planet_Behavior_ABI(planet);if(!behavior)return 0;
    auto* data=reinterpret_cast<Planet_Garrison_ABI*>(planet->Planet);if(!data)return 0;
    if(actor&&(reinterpret_cast<Actor_Flags_ABI*>(actor)->Flags&0x40)) {
        const auto count=data->Count;
        for(std::int64_t i=0;i<count;++i) {
            auto* object=data->Objects[i];
            if(object&&static_cast<std::uint8_t>(Get_Object_Gate(object))!=1 &&
               !Child_Id_Lookup_Then_Flag_Clear(actor,Player_ABI_At(object->Player),0)) {
                if(actor->Player==Current_Pointer_Field_4C(::players::Primary_Field<void>()))
                    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
                return 0;
            }
        }
    }
    auto* mode=*engine::modes::Manager_Field<Story_Mode_ABI*,0x38>();
    // signature from call site 0x140707751: rcx=mode, other volatile args undefined; al tested.
    if(Slot_ABI<std::uint8_t(*)(void*)>(mode,31)(mode) &&
       reimpl::original<bool(*)(void*,std::int32_t,std::int32_t)>(0x1403464b0)(mode->Story,7,actor->Player)==1) {
        auto* player=Player_ABI_At(data->Player);
        if(player&&player->Faction) {
            void* required=reinterpret_cast<Faction_Unit_ABI*>(player->Faction)->Required_Unit;
            if(required&&Has_Required_Transport_ABI(data,required)) {
                Story_Record_ABI record;record.Kind=7;record.Player=actor->Player;record.Value=30;record.Extra=0;record.Flags=0;record.Names={};
                Begin_Victory_YN(mode->Story,&record);Tidy_Story_ABI(&record);
            }
        }
    }
    engine::unrest::Destroyed(planet);
    Reset_Planet_State_ABC(behavior,planet,1);GameObjectClass_Refresh_Model_YW(planet);
    Apply_Effect_To_Two_Objects_CG(self,actor,planet);return 1;
}
REIMPL_REPLACE(0x140707670, leaf::Apply_Planet_Effect_ABI);
}

namespace {
struct Slice_Player_ABI { std::uint8_t Pad0[0x84]; std::int32_t Level; std::int32_t Maximum; };
static_assert(offsetof(Slice_Player_ABI,Level)==0x84);
static_assert(offsetof(Slice_Player_ABI,Maximum)==0x88);
struct Slice_Ability_ABI { std::uint8_t Pad0[0x180]; float* Minimum; std::int32_t Count; std::uint8_t Pad18c[12]; float* Maximum; };
static_assert(offsetof(Slice_Ability_ABI,Minimum)==0x180);
static_assert(offsetof(Slice_Ability_ABI,Count)==0x188);
static_assert(offsetof(Slice_Ability_ABI,Maximum)==0x198);
struct Slice_Mode_ABI { std::uint8_t Pad0[0xa0]; std::uint8_t Triggers; };
static_assert(offsetof(Slice_Mode_ABI,Triggers)==0xa0);
struct Slice_Pair_ABI { void* Type; float Cost; std::uint32_t Padding; };
static_assert(sizeof(Slice_Pair_ABI)==16);
static_assert(offsetof(Slice_Pair_ABI,Cost)==8);
struct Slice_Choice_ABI { std::int32_t Index; float Cumulative; };
static_assert(sizeof(Slice_Choice_ABI)==8);
void Insufficient_Slice_ABI(Object_ABI* object) {
    if(object->Player==leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()))
        leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
}
}
namespace leaf {
std::uint8_t Try_Slice_ABI(void* self,void* object_pointer,void* context,std::uintptr_t pass_r9) {
    auto* object=static_cast<Object_ABI*>(object_pointer);
    // signature from call site 0x1406187c9: rcx,rdx,r8,r9 retain entry values; al tested.
    if(!Slot_ABI<std::uint8_t(*)(void*,void*,void*,std::uintptr_t)>(self,5)(self,object,context,pass_r9))return 0;
    if(!Different_Main_Faction_PV(self,object,context)){Insufficient_Slice_ABI(object);return 0;}
    game_stl::Vector<void*> available{};
    Collect_Available_Types_TY(self,&available,object);
    auto* player=Player_ABI_At(object->Player);
    std::uint8_t result=0;
    if(player) {
        if(available.First==available.Last) {
            auto* progress=reinterpret_cast<Slice_Player_ABI*>(player);
            if(progress->Level==progress->Maximum)Insufficient_Slice_ABI(object);
            else {
                Advance_84_If_Below_88_Entry(player);
                // signature from call site 0x1406188af: rcx=self,rdx=object,r8=context; al consumed.
                result=Slot_ABI<std::uint8_t(*)(void*,void*,void*)>(self,30)(self,object,context);
            }
        } else {
            game_stl::Vector<Slice_Pair_ABI> pairs{};
            Build_Weighted_Pairs_UE(self,&available,&pairs,context,player);
            auto* ability=static_cast<Slice_Ability_ABI*>(self);
            const auto level=reinterpret_cast<Slice_Player_ABI*>(player)->Level;
            float effort=0.0f;
            if(ability->Count>0&&static_cast<std::uint32_t>(level)<=4)
                effort=leaf_h::Random_Float_Between(ability->Minimum[level],ability->Maximum[level]);
            if(player==Current_Pointer(::players::Primary_Field<void>())&&player->Human) {
                auto* mode=*engine::modes::Manager_Field<Slice_Mode_ABI*,0x38>();
                Post_Generic_Story_Trigger_UR(&mode->Triggers,"slice_dialog");
                Open_Slice_Dialog_ABD(engine::ui::Command_Bar_At<void,0x140b27f60>(),&pairs,object->Id,effort,context);
            } else if( ::players::Control_Source_Present<bool, void*>(player)==1) {
                game_stl::Vector<Slice_Choice_ABI> choices{};
                for(std::int32_t i=0;i<static_cast<std::int32_t>(pairs.size());++i) {
                    if(pairs.First[i].Cost>player->Credits)continue;
                    Slice_Choice_ABI choice{i,(choices.First==choices.Last?0.0f:choices.Last[-1].Cumulative)+1.0f};
                    if(choices.Last==choices.End)Insert_Qword_SU(&choices,choices.Last,&choice);
                    else *choices.Last++=choice;
                }
                const auto count=static_cast<std::uint32_t>(choices.size());
                if(count) {
                    std::int32_t index=0;
                    const auto last=count-1;
                    if(!(0.0f>=choices.First[last].Cumulative)) {
                        const double random=leaf_h::Random_Float_Between(0.0f,choices.First[last].Cumulative);
                        std::uint32_t low=0,high=last,selected=last;
                        for(;;) {
                            const auto mid=(high+low)>>1;
                            const double lower=mid?choices.First[mid-1].Cumulative:0.0;
                            if(lower>=random) {
                                if(!mid){selected=0;break;}
                                high=mid-1;
                            } else if(!(random>static_cast<double>(choices.First[mid].Cumulative))) {selected=mid;break;}
                            else if(mid<last)low=mid+1;
                            else break;
                        }
                        index=choices.First[selected].Index;
                    }
                    result=Complete_Slice_Action_ZY(pairs.First+index,pairs.size()==1,object->Id,effort,context);
                }
                if(choices.First)game_stl::Free_Storage(&choices);
            }
            if(pairs.First) {
                for(auto* p=pairs.First;p!=pairs.Last;++p)Clear_Qword_Pair_RV(p);
                game_stl::Free_Storage(&pairs);
            }
        }
    }
    if(available.First)game_stl::Free_Storage(&available);
    return result;
}
REIMPL_REPLACE(0x1406187a0, leaf::Try_Slice_ABI);
}

namespace {
// The slot title and dialog strings use the same owned table as Load and Save.
struct Quick_Text_ABI {
    game_stl::WString Value{};
    explicit Quick_Text_ABI(std::uintptr_t key) {
        Value.Capacity=7;
        const auto* text=engine::saves::Dialog_Wide_Text(key);
        leaf::Assign_Wide_Text_TC(&Value,text,std::wcslen(text));
    }
    ~Quick_Text_ABI(){game_stl::Tidy(&Value);}
    Quick_Text_ABI(const Quick_Text_ABI&)=delete;
    Quick_Text_ABI& operator=(const Quick_Text_ABI&)=delete;
};
}
namespace leaf {
void Quick_Save_ABI(void* self) {
    if(leaf_c::Kind_Is_1_2_Or_4(reinterpret_cast<leaf_c::Kind18Object*>(engine::modes::Manager_Field<void,0x0>())))return;
    Enumerate_Save_Metadata_XQ(self);
    reimpl::original<void(*)()>(0x14007fa80)();
    Quick_Text_ABI quick(0x140802750);
    ++foundation::save_load_generation();
    Create_User_Data_Directory_UU();
    reimpl::original<void(*)(void*)>(0x14028a570)(engine::modes::Manager_Field<void,0x0>());
    const bool saved=engine::saves::Write_Slot(self,&quick.Value);
    Quick_Text_ABI caption(saved?0x140802768:0x140816a00),button(0x1407fff88),empty(0x1407ff7e8);
    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(&engine::saves::Quick_Save_Acknowledged),&caption.Value,&button.Value,
                       &empty.Value,&empty.Value,nullptr,nullptr,nullptr,nullptr,0);
}
REIMPL_REPLACE(0x140055c00, leaf::Quick_Save_ABI);
}

namespace {
// TacticalSuperWeaponBehaviorClass state, read/written by 0x14042a7b0.
struct Super_State_ABI {
    std::uint8_t Pad0[8];std::uint8_t Initialized;std::uint8_t Pad9[7];
    Object_ABI* Target;void* Target_Type;std::int32_t State;std::int32_t Substate;
    float Speed;float Distance;std::int32_t Timer;float Position[3];float Rotation[3];
};
static_assert(offsetof(Super_State_ABI,Initialized)==8);
static_assert(offsetof(Super_State_ABI,Target)==0x10);
static_assert(offsetof(Super_State_ABI,Target_Type)==0x18);
static_assert(offsetof(Super_State_ABI,State)==0x20);
static_assert(offsetof(Super_State_ABI,Substate)==0x24);
static_assert(offsetof(Super_State_ABI,Speed)==0x28);
static_assert(offsetof(Super_State_ABI,Distance)==0x2c);
static_assert(offsetof(Super_State_ABI,Timer)==0x30);
static_assert(offsetof(Super_State_ABI,Position)==0x34);
static_assert(offsetof(Super_State_ABI,Rotation)==0x40);
struct Super_Owner_ABI {std::uint8_t Pad0[0x148];Super_State_ABI* State;std::uint8_t Pad150[0x246];std::uint8_t Target_Status;std::uint8_t Pad397[0x1e];std::uint8_t Moving_Audio;};
static_assert(offsetof(Super_Owner_ABI,State)==0x148);
static_assert(offsetof(Super_Owner_ABI,Target_Status)==0x396);
static_assert(offsetof(Super_Owner_ABI,Moving_Audio)==0x3b5);
struct Super_Behavior_ABI {void** Vtable;std::uint8_t Pad8[0x20];Object_ABI* Owner;};
static_assert(offsetof(Super_Behavior_ABI,Owner)==0x28);
struct Super_Effect_ABI {std::uint64_t Key;void* Type;};
static_assert(sizeof(Super_Effect_ABI)==16);
static_assert(offsetof(Super_Effect_ABI,Type)==8);
struct Super_Definition_ABI {
    std::uint8_t Pad0[0x8e];std::uint8_t Flatten;std::uint8_t Pad8f[0x69];game_stl::String Name;
    std::uint8_t Pad118[0x26c];float Speed;
    std::uint8_t Pad388[0x958];Super_Effect_ABI* Destroy_Effects;std::int32_t Destroy_Count;
    std::uint8_t Padcec[0x34];Super_Effect_ABI* After_Effects;std::int32_t After_Count;
    std::uint8_t Padd2c[0x514];void* Fire_Sound;std::uint8_t Pad1248[0x88];void* Destroy_Sound;
    std::uint8_t Pad12d8[0xe64];float Offset;float Alternate_Offset;std::uint32_t Unknown2144;
    float Charge_Time;std::int32_t Destroy_Time;std::uint8_t Pad2150[0x5c];std::int32_t Finish_Time;float Height;
};
static_assert(offsetof(Super_Definition_ABI,Flatten)==0x8e);
static_assert(offsetof(Super_Definition_ABI,Name)==0xf8);
static_assert(offsetof(Super_Definition_ABI,Speed)==0x384);
static_assert(offsetof(Super_Definition_ABI,Destroy_Effects)==0xce0);
static_assert(offsetof(Super_Definition_ABI,Destroy_Count)==0xce8);
static_assert(offsetof(Super_Definition_ABI,After_Effects)==0xd20);
static_assert(offsetof(Super_Definition_ABI,After_Count)==0xd28);
static_assert(offsetof(Super_Definition_ABI,Fire_Sound)==0x1240);
static_assert(offsetof(Super_Definition_ABI,Destroy_Sound)==0x12d0);
static_assert(offsetof(Super_Definition_ABI,Offset)==0x213c);
static_assert(offsetof(Super_Definition_ABI,Alternate_Offset)==0x2140);
static_assert(offsetof(Super_Definition_ABI,Charge_Time)==0x2148);
static_assert(offsetof(Super_Definition_ABI,Destroy_Time)==0x214c);
static_assert(offsetof(Super_Definition_ABI,Finish_Time)==0x21ac);
static_assert(offsetof(Super_Definition_ABI,Height)==0x21b0);
struct Super_Faction_ABI {std::uint8_t Pad0[0x1c68];void* Enemy_Speech;std::uint8_t Pad1c70[0xe8];void* Friendly_Speech;};
static_assert(offsetof(Super_Faction_ABI,Enemy_Speech)==0x1c68);
static_assert(offsetof(Super_Faction_ABI,Friendly_Speech)==0x1d58);
struct Super_Mode_ABI {std::uint8_t Pad0[0x18];void* Registry;void* Tactical_Registry;void* Story;};
static_assert(offsetof(Super_Mode_ABI,Registry)==0x18);
static_assert(offsetof(Super_Mode_ABI,Tactical_Registry)==0x20);
static_assert(offsetof(Super_Mode_ABI,Story)==0x28);
Super_State_ABI* Super_State_Of_ABI(Object_ABI* owner) {return reinterpret_cast<Super_Owner_ABI*>(owner)->State;}
void Super_Steer_ABI(void* self) {reimpl::original<bool(*)(void*)>(0x14042b4e0)(self);}
void Super_Reset_ABI(void* self) {reimpl::original<bool(*)(void*)>(0x14042b490)(self);}
void Super_Direction_ABI(Object_ABI* owner,Object_ABI* target) {reimpl::original<void(*)(void*,void*)>(0x140394400)(owner,target);}
}
namespace leaf {
std::uint32_t Update_Tactical_Superweapon_ABI(void* self,void* input,std::uint32_t frame) {
    auto* behavior=static_cast<Super_Behavior_ABI*>(self);
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(input), static_cast<std::int32_t>(frame));
    if(!static_cast<Super_Owner_ABI*>(input)->Moving_Audio)Set_Engine_Moving_Audio_BU(input,1);
    auto* state=Super_State_Of_ABI(behavior->Owner);
    if(!state->Initialized) {
        state->Initialized=1;state->State=0;state->Target=nullptr;
        auto* target=static_cast<Object_ABI*>(Nearest_Other_Faction_Object_QK(self));
        if(!target)Super_Reset_ABI(self);
        else {
            auto* owner=behavior->Owner;
            float distance=static_cast<Super_Definition_ABI*>(owner->Definition)->Offset;
            const bool alternate=reimpl::original<std::uint8_t(*)(void*,std::int32_t)>(0x14028aec0)(engine::modes::Manager_Field<void,0x0>(),owner->Player)==1;
            if(alternate)distance=static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Alternate_Offset;
            if(!(0.0f>=distance)) {
                owner=behavior->Owner;
                float dx=owner->Position[0]-target->Position[0],dy=owner->Position[1]-target->Position[1],dz=owner->Position[2]-target->Position[2];
                const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
                if(length>0.0f){const float reciprocal=1.0f/length;dx*=reciprocal;dy*=reciprocal;dz*=reciprocal;}
                float position[3]={target->Position[0]+dx*distance,target->Position[1]+dy*distance,target->Position[2]+dz*distance};
                owner=behavior->Owner;
                if(static_cast<Super_Definition_ABI*>(owner->Definition)->Flatten==1)position[2]=target->Position[2];
                position[2]+=static_cast<Super_Definition_ABI*>(owner->Definition)->Height;
                Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(owner),position,0);
            }
            Super_Reset_ABI(self);
            if(alternate){state->State=4;state->Target=target;}
            else if(Check_Global_Chain_Flags()&&Super_State_Of_ABI(behavior->Owner)->State==0) {
                target=static_cast<Object_ABI*>(Nearest_Other_Faction_Object_QK(self));
                if(target&&behavior->Owner&&reinterpret_cast<Super_Owner_ABI*>(target)->Target_Status!=0xff&&
                   leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(target->Definition),100,-1)&&Check_Global_Chain_Flags()) {
                    auto* current=Super_State_Of_ABI(behavior->Owner);
                    if(current->State==0&&!current->Target){current->Target=target;current->Target_Type=target->Definition;current->State=2;}
                }
            }
        }
    }
    switch(state->State) {
    case -1:case 0:Super_Steer_ABI(self);break;
    case 1: {
        auto* target=static_cast<Object_ABI*>(Nearest_Other_Faction_Object_QK(self));
        if(target){state->Target=target;state->Target_Type=target->Definition;state->State=2;state->Distance=Excess_Distance_To_Target(self);}
        break;
    }
    case 2: {
        auto* owner=behavior->Owner;auto* target=Super_State_Of_ABI(owner)->Target;
        if(target)Super_Direction_ABI(owner,target);
        state->State=3;state->Substate=0;
        state->Speed=static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Speed;
        state->Distance=Excess_Distance_To_Target(self);break;
    }
    case 3:
        if(Advance_Movement_SH(self)==1) {
            auto* other=Player_ABI_At(behavior->Owner->Player);
            auto* player=static_cast<Player_ABI*>(Current_Pointer(::players::Primary_Field<void>()));
            const auto relation=Get_Table_Dword_SD(player,other->Id);
            auto* faction=reinterpret_cast<Super_Faction_ABI*>(player->Faction);
            void* sound=relation==1?faction->Friendly_Speech:faction->Enemy_Speech;
            if(sound)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),sound);
            state->State=4;state->Speed=-static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Speed;
        }
        Super_Steer_ABI(self);break;
    case 4:Advance_Movement_SH(self);Super_Steer_ABI(self);break;
    case 5:if(TacticalSuperWeaponBehaviorClass_Tick_Countdown_MM(self)==1)state->State=6;Super_Steer_ABI(self);break;
    case 6:state->State=7;break;
    case 7: {
        Change_Object_Animation_YF(behavior->Owner,5,0,0,0.0f,1.0f,0,0,0,0);
        void* sound=static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Fire_Sound;
        if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
        state->State=8;
        state->Timer=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Charge_Time));
        auto* owner=behavior->Owner;auto* target=Super_State_Of_ABI(owner)->Target;
        if(target)Super_Direction_ABI(owner,target);break;
    }
    case 8: {
        auto* current=Super_State_Of_ABI(behavior->Owner);
        // signature from call site 0x14042ad18: rcx=self, no other defined volatile arguments; eax consumed.
        const auto elapsed=Slot_ABI<std::uint32_t(*)(void*)>(self,5)(self);
        current->Timer=static_cast<std::int32_t>(static_cast<std::uint32_t>(current->Timer)-elapsed);
        if(current->Timer<=0){current->Timer=0;state->State=9;}break;
    }
    case 9: {
        state->State=10;state->Timer=static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Destroy_Time;
        std::memcpy(state->Position,state->Target->Position,12);std::memcpy(state->Rotation,state->Target->Rotation,12);
        reimpl::original<std::uintptr_t(*)(void*)>(0x14038f750)(behavior->Owner);
        auto* target=state->Target;if(!target)break;
        auto* definition=static_cast<Super_Definition_ABI*>(target->Definition);
        if(definition->Destroy_Count>0) {
            const auto index=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,definition->Destroy_Count-1);
            definition=static_cast<Super_Definition_ABI*>(target->Definition);
            void* type=definition->Destroy_Effects[index].Type;
            if(type) {
                auto* player=static_cast<Player_ABI*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
                auto* mode=*engine::modes::Manager_Field<Super_Mode_ABI*,0x38>();
                Create_Object_ZI(mode->Tactical_Registry,type,player->Id,target->Position,target->Rotation,1,0);
                Apply_Object_Camera_Shake(engine::camera::Motion_Field<void,0x0>(),target,type,1);
                definition=static_cast<Super_Definition_ABI*>(target->Definition);
            }
        }
        if(definition->Destroy_Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),definition->Destroy_Sound,0.0f,0,0);
        Destroy_Object_ZI(target,1);
        auto* original_mode=*engine::modes::Manager_Field<Super_Mode_ABI*,0x38>();
        auto* mode=static_cast<Super_Mode_ABI*>(leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),original_mode));
        if(!mode)break;
        auto* record_id=static_cast<std::uint32_t*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>()));
        if(!record_id)break;
        auto* planet=static_cast<Object_ABI*>(collision::Find_Object_By_Id(mode->Registry,*record_id));
        if(!planet||planet->Status==0xff)break;
        auto* data=reinterpret_cast<Planet_Garrison_ABI*>(planet->Planet);
        auto* record=reimpl::original<Story_Record_ABI*(*)(void*,std::int32_t,std::int32_t)>(0x140342d10)(mode->Story,7,behavior->Owner->Player);
        if(data&&record) {
            auto* player=Player_ABI_At(data->Player);
            if(player&&player->Faction) {
                auto* required=static_cast<Super_Definition_ABI*>(reinterpret_cast<Faction_Unit_ABI*>(player->Faction)->Required_Unit);
                if(required) {
                    bool matches=record->Names.First==record->Names.Last;
                    for(std::uint32_t i=0;!matches&&i<record->Names.size();++i) {
                        if(i>=record->Names.size())reimpl::original<void(*)()>(0x140025860)();
                        matches=foundation::Compare_Case_Insensitive(required->Name.c_str(),record->Names.First[i].c_str())==0;
                    }
                    if(matches&&Has_Required_Transport_ABI(data,required)) {
                        Story_Record_ABI first;first.Kind=7;first.Player=behavior->Owner->Player;first.Value=30;first.Extra=0;first.Flags=0;first.Names={};
                        Begin_Victory_YN(mode->Story,&first);
                        Story_Record_ABI second;second.Kind=16;second.Player=behavior->Owner->Player;second.Value=30;second.Extra=0;second.Flags=0;second.Names={};
                        reimpl::original<std::uint64_t(*)(void*,std::uintptr_t)>(0x140341f00)(original_mode->Story,reinterpret_cast<std::uintptr_t>(&second));
                        ::leaf::Lookup_Through_Inner_Value(engine::modes::Manager_Field<void,0x0>(),16,behavior->Owner->Player);
                        Tidy_Story_ABI(&second);Tidy_Story_ABI(&first);
                    }
                }
            }
        }
        // signature from call site 0x14042b252: rcx=planet, edx=3; rax used as a pointer.
        if(void* planet_behavior=Planet_Behavior_ABI(planet)) {
            engine::unrest::Destroyed(planet);
            Reset_Planet_State_ABC(planet_behavior,planet,1);
        }
        break;
    }
    case 10: {
        if(TacticalSuperWeaponBehaviorClass_Tick_Countdown_MM(self)!=1)break;
        auto* current=Super_State_Of_ABI(behavior->Owner);
        auto* definition=static_cast<Super_Definition_ABI*>(current->Target_Type);
        if(definition)for(std::int32_t i=0;i<definition->After_Count;++i) {
            void* type=definition->After_Effects[i].Type;
            if(type) {
                auto* player=static_cast<Player_ABI*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
                Create_Object_ZI((*engine::modes::Manager_Field<Super_Mode_ABI*,0x38>())->Registry,type,player->Id,state->Position,state->Rotation,1,0);
                definition=static_cast<Super_Definition_ABI*>(current->Target_Type);
            }
        }
        state->State=12;state->Timer=static_cast<Super_Definition_ABI*>(behavior->Owner->Definition)->Finish_Time;break;
    }
    case 12:if(TacticalSuperWeaponBehaviorClass_Tick_Countdown_MM(self)==1)state->State=13;break;
    case 13:
        state->State=0;state->Target=nullptr;state->Target_Type=nullptr;
        Show_Command_Bar_Component_MG(engine::ui::Command_Bar_At<void,0x140b27f60>());
        End_Deferred_Pairs_YV((*engine::modes::Manager_Field<Super_Mode_ABI*,0x38>())->Story,1);break;
    default:break;
    }
    return 0x650000;
}
REIMPL_REPLACE(0x14042a7b0, leaf::Update_Tactical_Superweapon_ABI);
}

namespace engine::ui {
void Close_Main_Options(){
 auto& state=Main_Options();
 enhancements::Close();
 if(!state.Active)return;
 leaf::Disable_Entry_By_Id_BP(Primary_GUI_Field<void,0>(),state.Id,1);
 state.Id=-1;state.Active=0;
}
}
REIMPL_REPLACE(0x1400d35a0,engine::ui::Close_Main_Options);
