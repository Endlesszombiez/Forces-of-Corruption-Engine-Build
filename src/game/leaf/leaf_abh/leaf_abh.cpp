#include "game/io/verbose_log.hpp"
#include "game/saves/slot_write.hpp"
#include <climits>
#include "game/ui/battle_summary.hpp"
#include "game/leaf/leaf_acs/leaf_api_acs.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include <Windows.h>
#include "game/application/campaign_commands.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/saves/dialog_state.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/story/queued_events.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/saves/path_storage.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/menu_background.hpp"
#include "game/players/deferred_players.hpp"
#include "game/ui/cinematic_input.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/lobby_storage.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/io/file_class.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
namespace {
// Dialog event layout from the string comparison and key loads in both callbacks.
struct Key_Event_ABH {
    std::uint32_t Kind;
    std::uint32_t Padding;
    game_stl::String Name;
    std::uint32_t Unknown28;
    std::uint32_t Key;
    std::uint32_t Unknown30;
    std::uint32_t Modifiers;
};
static_assert(offsetof(Key_Event_ABH, Kind)==0);
static_assert(offsetof(Key_Event_ABH, Name)==8);
static_assert(offsetof(Key_Event_ABH, Key)==0x2c);
static_assert(offsetof(Key_Event_ABH, Modifiers)==0x34);
// Original names unknown. Shared input dispatch sequence; the normalized local
// is eight bytes (the conversion helper writes exactly two floats).
std::uint8_t Dispatch_Mouse_ABH(std::uint32_t packed, int camera, int ui, int mouse, bool useMouse) {
    if ((engine::ui::Cinematic_Input_Flag(engine::ui::Modal_State()) & 0xff) ||
        leaf::Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),camera,nullptr)) return 1;
    std::int16_t shorts[2];
    std::memcpy(shorts,&packed,4);
    float normalized[2];
    reimpl::original<float*(*)(float*,const std::int16_t*)>(0x14026cb30)(normalized,shorts);
    auto result=static_cast<std::uint8_t>(leaf::Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),ui,0,normalized,0));
    if(result) return result;
    leaf::Dismiss_Nonchat_Dialog_VZ();
    const float x=static_cast<float>(shorts[0]);
    const float y=static_cast<float>(shorts[1]);
    float point[2]={x,y};
    if(useMouse) {
        result=leaf::Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),mouse,point);
        if(result) return result;
        point[0]=x; point[1]=y;
    }
    return static_cast<std::uint8_t>(leaf::Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),ui,point,0,0));
}
void Read_Key_Binding_ABH(void* event, std::uintptr_t table, int first, int end, bool space) {
    auto* input=static_cast<Key_Event_ABH*>(event);
    const char* name=reimpl::at<const char>(table);
    for(int index=first;index<end;++index,name+=32) {
        const auto length=std::strlen(name);
        if(input->Name.Size==length && std::memcmp(input->Name.c_str(),name,length)==0) {
            std::uint32_t pair[2]={input->Key,input->Modifiers};
            if(pair[0]-16u>2u) {
                if(space) leaf::Set_Space_Key_Binding_ABE(index,pair);
                else leaf::Confirm_Land_Key_Binding_ABD(index,pair);
            }
        }
    }
}
}
namespace leaf {
std::uint8_t Mouse_Right_Down_ABH(void* window,std::uintptr_t,std::uint32_t packed) {
    (*reimpl::at<void*(*)(void*)>(reimpl::Import::USER32_SetCapture))(window); // IAT SetCapture
    return Dispatch_Mouse_ABH(packed,5,2,2,true);
}
REIMPL_REPLACE(0x1400634f0,leaf::Mouse_Right_Down_ABH);
std::uint8_t Mouse_Left_Up_ABH(void* window,std::uintptr_t,std::uint32_t packed) {
    (*reimpl::at<void*(*)(void*)>(reimpl::Import::USER32_SetCapture))(window); // IAT SetCapture
    return Dispatch_Mouse_ABH(packed,8,4,0,false);
}
REIMPL_REPLACE(0x140063620,leaf::Mouse_Left_Up_ABH);
std::uint8_t Mouse_Middle_Up_ABH(void*,std::uintptr_t,std::uint32_t packed) { return Dispatch_Mouse_ABH(packed,4,6,4,true); }
REIMPL_REPLACE(0x140063a40,leaf::Mouse_Middle_Up_ABH);
std::uint8_t Mouse_Extra_Up_ABH(void*,std::uintptr_t,std::uint32_t packed) { return Dispatch_Mouse_ABH(packed,10,8,6,true); }
REIMPL_REPLACE(0x140063ca0,leaf::Mouse_Extra_Up_ABH);
void Read_Space_Key_Binding_ABH(void* event) { Read_Key_Binding_ABH(event,0x14080fcd0,0x43,0x5a,true); }
REIMPL_REPLACE(0x1400af360,leaf::Read_Space_Key_Binding_ABH);
void Read_Land_Key_Binding_ABH(void* event) { Read_Key_Binding_ABH(event,0x140809ad0,0x18,0x2e,false); }
REIMPL_REPLACE(0x1400ac620,leaf::Read_Land_Key_Binding_ABH);
bool Internet_Wait_Event_ABH(void* event) {
    const auto* input=static_cast<Key_Event_ABH*>(event);
    if(input->Kind==0) return Leave_Lobby_ABE();
    if(input->Kind==1) {
        if(input->Name.Size==31 && std::memcmp(input->Name.c_str(),"IDC_INTERNET_WAIT_CANCEL_BUTTON",31)==0) return Leave_Lobby_ABE();
    } else if(input->Kind==12 && *reimpl::at<std::uint32_t>(0x140a61ee4)!=0) {
        const auto now=engine::timing::Clock_Ticks();
        if(*reimpl::at<std::uint32_t>(0x140a61ee0)+*reimpl::at<std::uint32_t>(0x140a61ee4)<now-engine::timing::Clock_Origin()) {
            *reimpl::at<std::uint32_t>(0x140a61ee4)=0;
            return Leave_Lobby_ABE();
        }
    }
    return false; // Untouched/residual RAX on the ignored-event paths (rule 5).
}
REIMPL_REPLACE(0x1400a78e0,leaf::Internet_Wait_Event_ABH);
}

namespace {
bool Name_Is_ABH(const Key_Event_ABH* event,const char* text) {
    const auto size=std::strlen(text);
    return event->Name.Size==size && std::memcmp(event->Name.c_str(),text,size)==0;
}
game_stl::String Make_Text_ABH(const char* text) {
    game_stl::String value;
    value.Pointer=nullptr;
    game_stl::Construct_Empty(&value);
    leaf::Assign_String_TA(&value,text,std::strlen(text));
    return value;
}
void Keyboard_Event_ABH(void* event,std::uintptr_t handle,std::uintptr_t registered,int first,int end,
                        void(*close)(),void(*refresh)(),void(*set)(std::int32_t,const void*),int page) {
    void* owner=engine::ui::Primary_GUI_Field<void,0>();
    auto id=[&] { return *reimpl::at<std::int32_t>(handle); };
    if(!leaf::Back_Entry_Has_Id(owner,id())) return;
    const auto* input=static_cast<Key_Event_ABH*>(event);
    if(input->Kind==0) {
        for(int i=first;i<end;++i) {
            const char* name=reimpl::at<const char>(0x1408063d0)+i*32;
            auto key=Make_Text_ABH(name);
            const auto found=leaf::Find_Gadget_Flag_KJ(owner,id(),&key);
            game_stl::Tidy(&key);
            if(found) {
                auto* pair=leaf::Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettings),i);
                leaf::Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),i,pair);
                auto selected=Make_Text_ABH(name);
                leaf::Select_Named_Gadget_PC(owner,id(),&selected,0);
                game_stl::Tidy(&selected);
                refresh();
                return;
            }
        }
        if(*reimpl::at<std::uint8_t>(registered)) {
            leaf::Disable_Entry_By_Id_BP(owner,id(),1);
            *reimpl::at<std::int32_t>(handle)=-1;
            *reimpl::at<std::uint8_t>(registered)=0;
        }
        leaf::Initialize_Options_Dialog_VB();
    } else if(input->Kind==1) {
        if(Name_Is_ABH(input,"IDC_OK")) { close(); leaf::Initialize_Options_Dialog_VB(); }
        else if(Name_Is_ABH(input,"IDC_APPLY")) {
            leaf::Copy_Assign_Vector8(player_profile::Field<void>(&PlayerProfileClass::KeySettings),player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy));
            (&player_profile::Global())->PlayerProfileClass::Save();
            game_stl::String key; std::memcpy(key.Buffer,"IDC_APPLY",10); key.Size=9; key.Capacity=15;
            leaf::Invoke_Named_Control_Slot12_RD(owner,id(),reinterpret_cast<const std::string*>(&key));
            game_stl::Tidy(&key);
        } else if(Name_Is_ABH(input,"IDC_RESTORE_DEFAULTS")) {
            leaf::Initialize_Default_Key_Bindings_NX(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy)); refresh();
        }
    } else if(input->Kind==2 && (input->Unknown28&0xff)!=0) {
        for(int tab=1;tab<=5;++tab) {
            if(tab==page) continue;
            if(Name_Is_ABH(input,reimpl::at<const char>(0x140809210)+(tab-1)*24)) {
                close();
                switch(tab) {
                    case 1: leaf::Open_Galactic_Keyboard_Dialog_ABE(); break;
                    case 2: leaf::Open_Land_Keyboard_Options_ABC(); break;
                    case 3: leaf::Open_Tactical_Keyboard_Dialog_ABE(); break;
                    case 4: leaf::Open_Special_Key_Options_ABD(); break;
                    case 5: leaf::Open_Space_Keyboard_Options_ABC(); break;
                }
                return;
            }
        }
    } else if(input->Kind==14) {
        for(int i=first;i<end;++i) {
            if(Name_Is_ABH(input,reimpl::at<const char>(0x1408063d0)+i*32)) {
                std::uint32_t pair[2]={input->Key,input->Modifiers};
                if(pair[0]-16u>2u) set(i,pair);
            }
        }
    }
}
void Close_Galactic_Keyboard_ABH() { statics::Release_Global_Registration<0x140a61f18,0x140a78510,0x140a11520,0x1401c1d20>(); }
void Close_Tactical_Keyboard_ABH() { statics::Release_Global_Registration<0x140a61f1a,0x140a78510,0x140a115c0,0x1401c1d20>(); }
void Close_Space_Keyboard_ABH() { statics::Release_Global_Registration<0x140a61f1c,0x140a78510,0x140a11660,0x1401c1d20>(); }
void Set_Tactical_Key_ABH(std::int32_t i,const void* pair) { leaf::Set_Keyboard_Binding_ABC(i,static_cast<const std::uint32_t*>(pair)); }
}
namespace leaf {
void Galactic_Keyboard_Event_ABH(void* event) {
    Keyboard_Event_ABH(event,0x140a11520,0x140a61f18,0,0x18,Close_Galactic_Keyboard_ABH,Refresh_Galactic_Key_Bindings_AAY,Set_Galactic_Key_Binding_ABE,1);
}
REIMPL_REPLACE(0x1400a9e70,leaf::Galactic_Keyboard_Event_ABH);
void Tactical_Keyboard_Event_ABH(void* event) {
    Keyboard_Event_ABH(event,0x140a115c0,0x140a61f1a,0x2e,0x43,Close_Tactical_Keyboard_ABH,Refresh_Tactical_Key_Bindings_AAY,Set_Tactical_Key_ABH,3);
}
REIMPL_REPLACE(0x1400ad400,leaf::Tactical_Keyboard_Event_ABH);
void Space_Keyboard_Event_ABH(void* event) {
    Keyboard_Event_ABH(event,0x140a11660,0x140a61f1c,0x5a,0x7b,Close_Space_Keyboard_ABH,Refresh_Space_Key_Bindings_ABB,Confirm_Space_Key_Binding_ABD,5);
}
REIMPL_REPLACE(0x1400b0140,leaf::Space_Keyboard_Event_ABH);
}

namespace {
void Close_Load_Map_ABH() { statics::Release_Global_Registration<0x140a61f80,0x140a78510,0x140a11808,0x1401c1d20>(); }
void Close_Load_Replay_ABH() { statics::Release_Global_Registration<0x140a61f82,0x140a78510,0x140a11810,0x1401c1d20>(); }
// Corruption latch fields read before/after Commit_Pending_Value (0x1404b7a50).
struct Corruption_Latch_ABH {
    std::uint8_t Pad0[0x2e2];
    std::uint8_t First;
    std::uint8_t Second;
    std::uint8_t Pad2e4[8];
    std::uint32_t Frame;
    std::uint32_t Unknown2f0;
    std::int32_t Kind;
};
static_assert(offsetof(Corruption_Latch_ABH,First)==0x2e2);
static_assert(offsetof(Corruption_Latch_ABH,Second)==0x2e3);
static_assert(offsetof(Corruption_Latch_ABH,Frame)==0x2ec);
static_assert(offsetof(Corruption_Latch_ABH,Kind)==0x2f4);
struct Owned_Planet_ABH { std::uint8_t Pad0[0x58]; std::int32_t Owner; };
static_assert(offsetof(Owned_Planet_ABH,Owner)==0x58);
struct Corruption_Sounds_ABH { std::uint8_t Pad0[0x720]; void* Applied; std::uint8_t Pad728[8]; void* Removed; };
static_assert(offsetof(Corruption_Sounds_ABH,Applied)==0x720);
static_assert(offsetof(Corruption_Sounds_ABH,Removed)==0x730);
struct Player_Type_ABH { std::uint8_t Pad0[0x68]; Corruption_Sounds_ABH* Type; };
static_assert(offsetof(Player_Type_ABH,Type)==0x68);
struct Story_Mode_ABH { std::uint8_t Pad0[0xa0]; std::uint8_t Story[1]; };
static_assert(offsetof(Story_Mode_ABH,Story)==0xa0);
}
namespace leaf {
void Load_Map_Event_ABH(void* event) {
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11808))) return;
    const auto* input=static_cast<Key_Event_ABH*>(event);
    switch(input->Kind) {
        case 0: Close_Load_Map_ABH(); Initialize_Single_Player_Menu_VD(); break;
        case 1:
            if(Name_Is_ABH(input,"IDC_LOAD_MAP_BUTTON") && (Load_Selected_Save_ABE()&0xff)==1) Close_Load_Map_ABH();
            if(Name_Is_ABH(input,"IDC_LOAD_CANCEL_BUTTON")) { Close_Load_Map_ABH(); Initialize_Single_Player_Menu_VD(); }
            if(Name_Is_ABH(input,"IDC_PLAYBACK_BUTTON")) { Close_Load_Map_ABH(); Initialize_Replay_Dialog_WV(); }
            break;
        case 3:
            if(Name_Is_ABH(input,"IDC_RECORD_GAME")) {
                game_stl::String name;
                std::memcpy(name.Buffer,"IDC_RECORD_GAME",16); name.Size=15; name.Capacity=15;
                *reimpl::at<std::uint8_t>(0x140a61f81)=engine::ui::Named_Checkbox_State(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11808),reinterpret_cast<const std::string*>(&name));
                game_stl::Tidy(&name);
            } break;
        case 10:
            if(Name_Is_ABH(input,"IDC_SAVED_MAPS_LIST") && (Load_Selected_Save_ABE()&0xff)==1) Close_Load_Map_ABH();
            break;
    }
}
REIMPL_REPLACE(0x1400c0860,leaf::Load_Map_Event_ABH);
void Load_Replay_Event_ABH(void* event) {
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11810))) return;
    const auto* input=static_cast<Key_Event_ABH*>(event);
    if(input->Kind==0) { Close_Load_Replay_ABH(); Open_Load_Map_Dialog_YD(); }
    else if(input->Kind==1) {
        if(Name_Is_ABH(input,"IDC_LOAD_REPLAY_BUTTON")) { Load_Selected_Recording_ABD(); Close_Load_Replay_ABH(); }
        if(Name_Is_ABH(input,"IDC_LOAD_CANCEL_BUTTON")) { Close_Load_Replay_ABH(); Open_Load_Map_Dialog_YD(); }
    } else if(input->Kind==10 && Name_Is_ABH(input,"IDC_SAVED_MAPS_LIST")) {
        Load_Selected_Recording_ABD(); Close_Load_Replay_ABH();
    }
}
REIMPL_REPLACE(0x1400c16d0,leaf::Load_Replay_Event_ABH);
void Load_Selected_Replay_ABH() {
    game_stl::WString output;
    output.Pointer=nullptr; output.Size=0; output.Capacity=7;
    game_stl::String name;
    name.Pointer=static_cast<char*>(game_stl::Game_New(32)); name.Size=18; name.Capacity=31;
    std::memcpy(name.Pointer,"IDC_SAVE_GAME_LIST",19);
    const auto selected=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Load_Dialog().Dialog,reinterpret_cast<const std::string*>(&name),&output,nullptr,nullptr,nullptr));
    game_stl::Tidy(&name);
    if(selected!=-1) {
        engine::saves::Close_Load_Dialog();
        engine::ui::Release_Menu_Background();
        if(*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*,std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
        auto* files=*reimpl::at<game_stl::String*>(0x140a61f68);
        Load_Recorded_Skirmish_ABC(files[selected].c_str());
    }
    game_stl::Tidy(&output);
}
REIMPL_REPLACE(0x1400bd1d0,leaf::Load_Selected_Replay_ABH);
void Commit_Planet_Corruption_ABH(void* self,void* planet,void* data,std::uint32_t frame) {
    if(!planet || !data) return;
    auto* latch=static_cast<Corruption_Latch_ABH*>(data);
    if((!latch->First && !latch->Second) || frame<latch->Frame) return;
    const auto old=latch->Kind;
    reimpl::original<void(*)(void*)>(0x1404b7a50)(data);
    Update_Planet_Corruption_Links_AAH(self,planet,data);
    auto* player=static_cast<Player_Type_ABH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Owned_Planet_ABH*>(planet)->Owner));
    auto* special=static_cast<Player_Type_ABH*>(reimpl::original<void*(*)(void*)>(0x1402948d0)(::players::Primary_Field<void>()));
    const auto kind=latch->Kind;
    auto* mode=*engine::modes::Manager_Field<Story_Mode_ABH*,0x38>();
    statics::Forward_Event_With_Int<0x36,0x14032e5f0>(mode->Story,planet,kind);
    Player_Type_ABH* audible=nullptr;
    if(player && player==Current_Pointer(::players::Primary_Field<void>())) audible=player;
    else if(special && special==Current_Pointer(::players::Primary_Field<void>())) audible=special;
    if(audible) {
        void* sound=kind==-1?audible->Type->Removed:audible->Type->Applied;
        if(sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    }
    Change_Planet_Corruption_ABD(self,planet,kind,old,special);
}
REIMPL_REPLACE(0x1403fc5b0,leaf::Commit_Planet_Corruption_ABH);
}

namespace {
struct Vec3_ABH { float X,Y,Z; };
static_assert(sizeof(Vec3_ABH)==12);
struct Aim_Object_ABH;
struct Aim_Target_ABH { std::uint8_t Pad0[0x248]; float Matrix[12]; };
static_assert(offsetof(Aim_Target_ABH,Matrix)==0x248);
struct Aim_State_ABH {
    std::uint8_t Pad0[0x18]; Aim_Target_ABH* Target;
    std::int32_t Bone; Vec3_ABH Offset;
    std::uint8_t Pad30[0x60]; float Radius;
};
static_assert(offsetof(Aim_State_ABH,Target)==0x18);
static_assert(offsetof(Aim_State_ABH,Bone)==0x20);
static_assert(offsetof(Aim_State_ABH,Offset)==0x24);
static_assert(offsetof(Aim_State_ABH,Radius)==0x90);
struct Aim_Object_ABH {
    std::uint8_t Pad0[0x78]; Vec3_ABH Position;
    std::uint32_t Unknown84; float Yaw,Pitch;
    std::uint8_t Pad90[0x58]; Aim_State_ABH* Aim;
    std::uint8_t Padf0[0x1a8]; void* Type;
};
static_assert(offsetof(Aim_Object_ABH,Position)==0x78);
static_assert(offsetof(Aim_Object_ABH,Yaw)==0x88);
static_assert(offsetof(Aim_Object_ABH,Pitch)==0x8c);
static_assert(offsetof(Aim_Object_ABH,Aim)==0xe8);
static_assert(offsetof(Aim_Object_ABH,Type)==0x298);
struct Lobby_Record_ABH {
    std::uint8_t Pad0[0x68]; std::uint64_t Identity;
    std::uint8_t Pad70[0x24]; std::uint32_t Value;
    std::uint8_t Pad98[0x140];
};
static_assert(offsetof(Lobby_Record_ABH,Identity)==0x68);
static_assert(offsetof(Lobby_Record_ABH,Value)==0x94);
static_assert(sizeof(Lobby_Record_ABH)==0x1d8);
struct Lobby_Message_ABH {
    std::uint32_t Kind; std::uint32_t Padding; game_stl::String Text;
    std::uint64_t Value; std::uint64_t Identity;
};
static_assert(offsetof(Lobby_Message_ABH,Kind)==0);
static_assert(offsetof(Lobby_Message_ABH,Text)==8);
static_assert(offsetof(Lobby_Message_ABH,Value)==0x28);
static_assert(offsetof(Lobby_Message_ABH,Identity)==0x30);
static_assert(sizeof(Lobby_Message_ABH)==0x38);
struct Lobby_Queue_ABH {
    void* Proxy; Lobby_Message_ABH** Map; std::uint64_t Capacity,Offset,Size;
};
static_assert(offsetof(Lobby_Queue_ABH,Map)==8);
static_assert(offsetof(Lobby_Queue_ABH,Capacity)==0x10);
static_assert(offsetof(Lobby_Queue_ABH,Offset)==0x18);
static_assert(offsetof(Lobby_Queue_ABH,Size)==0x20);
struct Lobby_ABH {
    std::uint8_t Pad0[0x254]; std::uint32_t State;
    std::uint8_t Pad258[0x78]; Lobby_Record_ABH* First; Lobby_Record_ABH* Last;
    std::uint8_t Pad2e0[8]; Lobby_Queue_ABH Queue;
    std::uint8_t Pad310[0x34]; std::uint8_t Host,Changed;
};
static_assert(offsetof(Lobby_ABH,State)==0x254);
static_assert(offsetof(Lobby_ABH,First)==0x2d0);
static_assert(offsetof(Lobby_ABH,Last)==0x2d8);
static_assert(offsetof(Lobby_ABH,Queue)==0x2e8);
static_assert(offsetof(Lobby_ABH,Host)==0x344);
static_assert(offsetof(Lobby_ABH,Changed)==0x345);
struct Steam_Context_ABH { void* Client; void* User; };
static_assert(offsetof(Steam_Context_ABH,User)==8);
}
namespace leaf {
void Update_Projectile_Aim_ABH(void* self,void* object) {
    auto* unit=static_cast<Aim_Object_ABH*>(object);
    auto* aim=unit->Aim;
    if(!aim->Target || !unit->Type) return;
    Vec3_ABH position=unit->Position;
    const float radius=aim->Radius;
    Vec3_ABH angles{};
    if(!Find_Range_Escape_Angle_WB(self,object,&angles.X)) {
        Vec3_ABH target;
        const auto* source=static_cast<const Vec3_ABH*>(aim->Bone<0
            ?static_cast<void*>(gameobject::Get_Position_With_Type_Offset(reinterpret_cast<GameObjectClass*>(aim->Target),&target.X))
            :Get_Attachment_Position_BU(aim->Target,&target,aim->Bone));
        Vec3_ABH predicted=*source;
        target=predicted;
        Vec3_ABH origin=position;
        // Original rsp+0x90..0xc0 holds the intercept output (0x30 bytes).
        float solution[12];
        Solve_Curved_Motion_Intercept_RT(object,solution,aim->Target,&target.X,&origin.X,radius);
        if(aim->Offset.X!=0.0f && aim->Offset.Y!=0.0f && aim->Offset.Z!=0.0f) {
            const auto* m=aim->Target->Matrix;
            predicted.X+=((m[1]*aim->Offset.Y+m[0]*aim->Offset.X)+m[2]*aim->Offset.Z);
            predicted.Y+=((m[5]*aim->Offset.Y+m[4]*aim->Offset.X)+m[6]*aim->Offset.Z);
            predicted.Z+=((m[9]*aim->Offset.Y+m[8]*aim->Offset.X)+m[10]*aim->Offset.Z);
        }
        angles=*static_cast<Vec3_ABH*>(Direction_To_Euler_BV(solution,&position,&predicted));
    }
    Clamp_Heading_Toward_Source_Entry(object,&angles,-1.0f,true,true);
    float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
    const float yaw=unit->Yaw;
    // .rdata pi * 2 / 360, with the original single-precision operation order.
    float factor=3.1415927410125732f*2.0f; factor/=360.0f;
    Rotate_Matrix_Z_BP(matrix,factor*unit->Pitch);
    factor=3.1415927410125732f*2.0f; factor/=360.0f;
    Rotate_Matrix_Y_BT(matrix,factor*yaw);
    Vec3_ABH destination;
    destination.X=((matrix[1]*0.0f+matrix[0])+matrix[2]*0.0f)*radius+position.X;
    destination.Y=((matrix[5]*0.0f+matrix[4])+matrix[6]*0.0f)*radius+position.Y;
    destination.Z=((matrix[9]*0.0f+matrix[8])+matrix[10]*0.0f)*radius+position.Z;
    Update_Projectile_Hit_ABD(self,object,&destination.X);
}
REIMPL_REPLACE(0x1404cf870,leaf::Update_Projectile_Aim_ABH);
void Receive_Lobby_Message_ABH(void* self,void* message) {
    auto* lobby=static_cast<Lobby_ABH*>(self);
    auto* input=static_cast<Lobby_Message_ABH*>(message);
    switch(input->Kind) {
        case 1: {
            engine::steam::Append_Message(*reinterpret_cast<engine::steam::Message_Queue*>(&lobby->Queue),*reinterpret_cast<const engine::steam::Lobby_Message*>(input));
            return;
        }
        case 2: reimpl::original<void(*)(void*,std::uint64_t,std::uint8_t)>(0x140078510)(self,input->Identity,1); return;
        case 3: reimpl::original<void(*)(void*,std::uint64_t,std::uint8_t)>(0x140078510)(self,input->Identity,0); return;
        case 4:
            if(lobby->Host) {
                for(auto* record=lobby->First;record!=lobby->Last;++record) {
                    if(record->Identity==input->Identity) { record->Value=static_cast<std::uint32_t>(input->Value); break; }
                }
                Update_Sum_Of_Spans_Div_472(self);
            } break;
        case 5: Set_Lobby_Record_Key_CW(self,input->Identity,static_cast<std::int32_t>(input->Value)); return;
        case 6: Set_Lobby_Record_Color_CW(self,input->Identity,static_cast<std::int32_t>(input->Value)); return;
        case 7:
            lobby->Changed=1;
            if(!lobby->Host) { lobby->State=8; Initialize_Multiplayer_Lobby_ABC(); }
            break;
        case 8: {
            auto* context=static_cast<Steam_Context_ABH*>(engine::steam::Context_Call<void*(*)(void*)>());
            std::uint64_t identity;
            // signature from call site 0x1400784ae: RCX Steam user, RDX output local.
            using Get_Identity_ABH=std::uint64_t*(*)(void*,std::uint64_t*);
            auto get=(*reinterpret_cast<Get_Identity_ABH**>(context->User))[2];
            if(input->Value==*get(context->User,&identity)) Show_Kicked_Dialog_YS(self);
            break;
        }
        case 9: {
            Lobby_Record_ABH* found=nullptr;
            for(auto* record=lobby->First;record!=lobby->Last;++record) if(record->Identity==input->Identity) {found=record;break;}
            Debug_Printf("%s -- Received SaveGame List [%s] from player %llu\n","SteamPeerLobbyClass::On_Receive_Lobby_Message",input->Text.c_str(),input->Identity);
            if(found) {
                game_stl::WString text;
                auto* result=Construct_Wide_From_UTF8_BP(&text,reinterpret_cast<const std::string*>(&input->Text));
                Decode_Hex_Records_UR(&engine::saves::Metadata(),result,found);
                game_stl::Tidy(&text);
            } break;
        }
    }
}
REIMPL_REPLACE(0x140078180,leaf::Receive_Lobby_Message_ABH);
}

namespace engine::saves {
bool Write_Slot(void* self,const game_stl::WString* title) {
    struct Save_Report {
        bool Committed = false;
        ~Save_Report() { verbose::Log("save", "committed=%d", Committed); }
    } report;
    verbose::Log("save", "begin");
    // Metadata field zero includes a UTF-16 terminator within 255 bytes.
    if(!title || !title->Size || title->Size>126)return false;
    const std::wstring_view stem(title->c_str(),title->Size);
    if(stem.find_first_of(L"\\/:*?\"<>|")!=stem.npos || stem.find(L'\0')!=stem.npos)return false;
    const auto* extension=*engine::application::Startup_Field<const char*>(&engine::application::Startup().Save_Extension);
    if(!extension || !*extension)return false;
    const auto* directory=Path_Text(Path_Kind::Directory);
    if(!directory || !directory->Size)return false;
    game_stl::String narrow;
    leaf::Construct_Utf8_From_Wide_BV(&narrow,title->c_str());
    std::string filename(directory->c_str(),directory->Size);
    filename+='\\';
    filename.append(narrow.c_str(),narrow.Size);
    game_stl::Tidy(&narrow);
    filename+='.';
    filename+=extension;
    // The native load and delete paths still use 272-byte filename buffers.
    if(filename.size()>=272)return false;
    const auto& dialog=Save_Dialog();
    const bool create_only=dialog.Confirmation && title==&Pending_Title() && dialog.New_Slot==dialog.Replace_Slot;
    const bool trace=engine::development::Background()&&engine::development::Environment("EAW_FORK_SAVE_GAME")=="1";
    if(trace){std::fprintf(stderr,"Fork save file begin: path=%s\n",filename.c_str());std::fflush(stderr);}
    Slot_Output file;
    try {
        if(!file.Begin(std::filesystem::u8path(filename)))return false;
    } catch(const std::system_error&) {
        return false;
    }
    std::uint8_t result=0;
    if(trace){std::fprintf(stderr,"Fork save file stage: recording_header\n");std::fflush(stderr);}
    leaf::Write_Recording_Header_WQ(self,&file,title);
    {
        ChunkWriterClass writer(&file);
        if(trace){std::fprintf(stderr,"Fork save file stage: metadata\n");std::fflush(stderr);}
        result=static_cast<std::uint8_t>(writer.Begin_Chunk(1000))&1;
        result &= leaf::Save_Game_Metadata_TU(self,&writer,title);
        result &= static_cast<std::uint8_t>(writer.End_Chunk());
        if(trace){std::fprintf(stderr,"Fork save file stage: players\n");std::fflush(stderr);}
        result &= static_cast<std::uint8_t>(writer.Begin_Chunk(1002));
        result &= static_cast<std::uint8_t>(leaf::Save_Object_List_QJ(::players::Primary_Field<void>(),&writer,0));
        result &= static_cast<std::uint8_t>(writer.End_Chunk());
        if(trace){std::fprintf(stderr,"Fork save file stage: modes\n");std::fflush(stderr);}
        result &= static_cast<std::uint8_t>(writer.Begin_Chunk(1001));
        result &= leaf::Save_Game_State_ABC(engine::modes::Manager_Field<void,0x0>(),&writer,0);
        result &= static_cast<std::uint8_t>(writer.End_Chunk());
        if(trace){std::fprintf(stderr,"Fork save file stage: signals\n");std::fflush(stderr);}
        result &= static_cast<std::uint8_t>(writer.Begin_Chunk(1003));
        result &= leaf::Save_Reference_Collection_CO(statics::Signal_Generator(),&writer);
        result &= static_cast<std::uint8_t>(writer.End_Chunk());
        if(trace){std::fprintf(stderr,"Fork save file stage: speech\n");std::fflush(stderr);}
        result &= static_cast<std::uint8_t>(writer.Begin_Chunk(1004));
        result &= static_cast<std::uint8_t>(leaf::Save_Name_Hashes_KQ(audio::Speech_Field<void,0x0>(),&writer));
        result &= static_cast<std::uint8_t>(writer.End_Chunk());
        // The loader copies the complete slot to a signed-size RAMFile.
        if(writer.Depth || writer.Micro_Active || file.Tell()>INT_MAX)result=0;
    }
    leaf::Test_Save_Pointer_Linkage_TA();
    report.Committed = result && file.Commit(!create_only);
    return report.Committed;
}
}
namespace {
std::uint8_t Write_Save_ABH(void* self,const game_stl::WString* title) {
    const bool result=engine::saves::Write_Slot(self,title);
    engine::application::Observe_Fork_Save_Write(result);
    return result;
}
}
namespace leaf {
std::uint8_t Save_Game_ABH(void* self,void*,const void* title) {
    ++foundation::save_load_generation();
    Create_User_Data_Directory_UU();
    reimpl::original<void(*)(void*)>(0x14028a570)(engine::modes::Manager_Field<void,0x0>());
    return Write_Save_ABH(self,static_cast<const game_stl::WString*>(title));
}
REIMPL_REPLACE(0x1400528b0,leaf::Save_Game_ABH);
void Auto_Save_Game_ABH(void* self) {
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    Enumerate_Save_Metadata_XQ(self);
    game_stl::WString title;
    title.Pointer=nullptr; title.Size=0; title.Capacity=7;
    Assign_Wide_Text_TC(&title,L"[AutoSave]",10);
    ++foundation::save_load_generation();
    Create_User_Data_Directory_UU();
    reimpl::original<void(*)(void*)>(0x14028a570)(engine::modes::Manager_Field<void,0x0>());
    Write_Save_ABH(self,&title);
    game_stl::Tidy(&title);
}
REIMPL_REPLACE(0x140055690,leaf::Auto_Save_Game_ABH);
}

namespace {
struct Corruption_Choice_ABH { std::int32_t Kind; std::uint8_t Rest[0x64]; };
static_assert(offsetof(Corruption_Choice_ABH,Kind)==0);
static_assert(sizeof(Corruption_Choice_ABH)==0x68);
struct Choice_Vector_ABH { void* Vtable; Corruption_Choice_ABH* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Choice_Vector_ABH,Data)==8);
static_assert(offsetof(Choice_Vector_ABH,Count)==16);
static_assert(offsetof(Choice_Vector_ABH,Capacity)==20);
struct Choice_Allocation_ABH { std::uint64_t Count; Corruption_Choice_ABH Items[3]; };
static_assert(offsetof(Choice_Allocation_ABH,Items)==8);
struct Weighted_Choice_ABH { std::int32_t Index; float Weight; };
static_assert(sizeof(Weighted_Choice_ABH)==8);
struct Choice_Object_ABH { std::uint8_t Pad0[0x50]; std::uint32_t Id,Unknown54; std::int32_t Owner; };
static_assert(offsetof(Choice_Object_ABH,Id)==0x50);
static_assert(offsetof(Choice_Object_ABH,Owner)==0x58);
struct Choice_Player_ABH { std::uint8_t Pad0[0x62]; std::uint8_t Human; };
static_assert(offsetof(Choice_Player_ABH,Human)==0x62);
void Free_Choice_Vector_ABH(Choice_Vector_ABH& choices) {
    engine::ui::Install_Command_Vector(&choices,engine::ui::CommandVector::Corruption);
    if(!choices.Data) return;
    if(choices.Capacity&0x80000000u) {
        ::HeapFree(::GetProcessHeap(),0,choices.Data);
    } else {
        auto* allocation=reinterpret_cast<Choice_Allocation_ABH*>(reinterpret_cast<std::uint8_t*>(choices.Data)-8);
        // Cookie precedes the first element by eight bytes, rather than by a full allocation.
        auto count=allocation->Count;
        for(auto* end=choices.Data+count;count;--count) leaf::Clear_Type_Selection_PU(--end);
        foundation::Deallocate_Sized(allocation,allocation->Count*0x68+8);
    }
}
}
namespace leaf {
std::uintptr_t Choose_Corruption_Action_ABH(void* self,void* object,void* planet) {
    // CorruptionAbilityClass slot 5. Signature from call site 0x14052b183:
    // RCX receiver, RDX object and R8 planet are the incoming parameters.
    using Can_Execute_ABH=std::uintptr_t(*)(void*,void*,void*);
    const auto allowed=(*reinterpret_cast<Can_Execute_ABH**>(self))[5](self,object,planet);
    if(!(allowed&0xff)) return allowed;
    Choice_Vector_ABH choices;
    engine::ui::Install_Command_Vector(&choices,engine::ui::CommandVector::Corruption);
    auto* allocation=static_cast<Choice_Allocation_ABH*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(0x140));
    choices.Data=nullptr;
    if(allocation) {
        allocation->Count=3;
        for(auto& choice:allocation->Items) Init_Object_With_Two_Vectors_And_Name_LE_Entry(&choice);
        choices.Data=allocation->Items;
    }
    choices.Count=0; choices.Capacity=3;
    Append_Type_Selections_TS(&choices,reinterpret_cast<std::uintptr_t>(object),planet);
    auto* unit=static_cast<Choice_Object_ABH*>(object);
    std::uint8_t result=0;
    if(choices.Count<1) {
        if(unit->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);
    } else {
        auto* player=static_cast<Choice_Player_ABH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),unit->Owner));
        if(player) {
            if(player==Current_Pointer(::players::Primary_Field<void>()) && player->Human) {
                Post_Generic_Story_Trigger_UR((*engine::modes::Manager_Field<Story_Mode_ABH*,0x38>())->Story,"corruption_dialog");
                Show_Corruption_Dialog_VF(engine::ui::Command_Bar_At<void,0x140b27f60>(),&choices,unit->Id,planet,0);
            } else if( ::players::Control_Source_Present<bool, void*>(player) && !player->Human) {
                game_stl::Vector<Weighted_Choice_ABH> weights{};
                for(std::int32_t i=0;i<choices.Count;++i) {
                    auto* choice=&choices.Data[i];
                    if(!Corruption_Requirements_Met(choice,player)) continue;
                    float weight;
                    switch(choice->Kind) {
                        case 0: weight=2.0f/(static_cast<float>(Get_Dword_Entry_Or_Zero(player,0))+1.0f); break;
                        case 1: weight=1.0f/(static_cast<float>(Get_Dword_Entry_Or_Zero(player,1))+1.0f)+1.0f; break;
                        case 2: case 7: weight=0.75f; break;
                        case 3: weight=1.5f; break;
                        case 4: weight=1.0f/(static_cast<float>(Get_Dword_Entry_Or_Zero(player,4))+1.0f)+0.5f; break;
                        case 5: weight=0.25f; break;
                        case 6: weight=2.5f; break;
                        default: continue;
                    }
                    if((choice->Kind==0 || choice->Kind==1 || choice->Kind==4) && !(weight>0.0f)) continue;
                    const auto count=static_cast<std::int32_t>(weights.Last-weights.First);
                    Weighted_Choice_ABH item{i,(count?weights.First[count-1].Weight:0.0f)+weight};
                    if(weights.Last==weights.End) Insert_Qword_SU(&weights,weights.Last,&item);
                    else *weights.Last++=item;
                }
                const auto count=static_cast<std::int32_t>(weights.Last-weights.First);
                if(count) {
                    std::int32_t index=0;
                    const std::uint32_t last=static_cast<std::uint32_t>(count-1);
                    // Original jae permits NaN totals to enter the selection search.
                    if(!(0.0f>=weights.First[last].Weight)) {
                        const double sample=static_cast<double>(leaf_h::Random_Float_Between(0.0f,weights.First[last].Weight));
                        std::uint32_t lo=0,hi=last,selected=0;
                        for(;;) {
                            const auto middle=(hi+lo)>>1;
                            const double previous=middle?weights.First[middle-1].Weight:0.0;
                            if(previous>=sample) {
                                if(middle==0) break;
                                hi=middle-1;
                            } else if(!(sample>static_cast<double>(weights.First[middle].Weight))) {selected=middle;break;}
                            else if(middle>=last) {selected=last;break;}
                            else lo=middle+1;
                        }
                        index=weights.First[selected].Index;
                    }
                    result=static_cast<std::uint8_t>(Complete_Corruption_Action_ABD(&choices.Data[index],unit->Id,planet));
                }
                if(weights.First) game_stl::Free_Storage(&weights);
            }
        }
    }
    Free_Choice_Vector_ABH(choices);
    return result;
}
REIMPL_REPLACE(0x14052b160,leaf::Choose_Corruption_Action_ABH);
}

namespace {
struct Battle_Registry_ABH { std::uint8_t Pad0[0x61c]; std::int32_t Locked; };
static_assert(offsetof(Battle_Registry_ABH,Locked)==0x61c);
struct Battle_Mode_ABH { std::uint8_t Pad0[0x18]; Battle_Registry_ABH* Registry; std::uint8_t Pad20[0x80]; std::uint8_t Story[1]; };
static_assert(offsetof(Battle_Mode_ABH,Registry)==0x18);
static_assert(offsetof(Battle_Mode_ABH,Story)==0xa0);
struct Battle_Manager_ABH {
    std::uint8_t Pad0[0x38]; Battle_Mode_ABH* Mode;
    std::uint8_t Pad40[0x1b4]; std::int32_t CorruptPlayer,CorruptKind; float CorruptScale;
};
static_assert(offsetof(Battle_Manager_ABH,Mode)==0x38);
static_assert(offsetof(Battle_Manager_ABH,CorruptPlayer)==0x1f4);
static_assert(offsetof(Battle_Manager_ABH,CorruptKind)==0x1f8);
static_assert(offsetof(Battle_Manager_ABH,CorruptScale)==0x1fc);
struct Battle_Planet_Data_ABH { std::uint8_t Pad0[0x13c]; std::int32_t Owner; std::uint8_t Pad140[0x1a4]; std::uint8_t Notify; };
static_assert(offsetof(Battle_Planet_Data_ABH,Owner)==0x13c);
static_assert(offsetof(Battle_Planet_Data_ABH,Notify)==0x2e4);
struct Battle_Object_ABH {
    void* Vtable; std::uint8_t Pad8[0x50]; std::int32_t Owner;
    std::uint8_t Pad5c[0x5c]; Battle_Planet_Data_ABH* Planet;
    std::uint8_t Padc0[0x1d8]; void* Type;
    std::uint8_t Pad2a0[0x100]; std::uint8_t Flags;
};
static_assert(offsetof(Battle_Object_ABH,Owner)==0x58);
static_assert(offsetof(Battle_Object_ABH,Planet)==0xb8);
static_assert(offsetof(Battle_Object_ABH,Type)==0x298);
static_assert(offsetof(Battle_Object_ABH,Flags)==0x3a0);
struct Fleet_Behavior_ABH { std::uint8_t Pad0[0x28]; void* Object; };
static_assert(offsetof(Fleet_Behavior_ABH,Object)==0x28);
void* Query_Battle_Behavior_ABH(void* object,std::uint32_t kind) {
    // signature from call sites 0x14028c0d1, 0x14028c186,
    // 0x14028c2a6, 0x14028c2b8 and 0x14028c332: RCX receiver,
    // EDX behavior id; R8 is the vtable scratch at the latter three sites.
    using Query_ABH=void*(*)(void*,std::uint32_t);
    return (*reinterpret_cast<Query_ABH**>(object))[2](object,kind);
}
// Space passengers can have no parent-mode ID. In that case the tactical
// death marks only their carrier. Propagate its pending loss before the
// regular cleanup sends notifications and removes members before containers.
// Only the two fleets' current, bidirectionally linked passengers qualify.
void Mark_Lost_Transport_Passengers_ABH(const DynamicVectorClass<Battle_Object_ABH*>& fleets) {
    constexpr std::uint8_t removed=2, pending=4;
    for(int i=0;i<fleets.ActiveCount;++i) {
        auto* fleet=reinterpret_cast<GameObjectClass*>(fleets.Vector[i]);
        if(!fleet || !fleet->FleetData) continue;
        const auto& members=fleet->FleetData->Objects;
        for(int j=0;j<members.ActiveCount;++j) {
            auto* craft=members.Vector[j];
            if(!craft || craft->Unknown2B0!=fleet || (craft->Flags3A0&(removed|pending))!=pending) continue;
            auto* passengers=gameobject::Get_Transport_Objects(craft);
            if(!passengers) continue;
            int marked=0;
            for(int k=0;k<passengers->ActiveCount;++k) {
                auto* unit=static_cast<GameObjectClass*>(passengers->Vector[k]);
                if(!unit || unit->Unknown2B0!=craft || (unit->Flags3A0&(removed|pending))) continue;
                unit->Flags3A0|=pending;
                ++marked;
            }
            if(engine::development::Background() && engine::development::Environment("EAW_FORK_BATTLE_FINISH")=="1")
                std::fprintf(stderr,"Fork lost transport: id=%d fleet=%d passengers=%d marked=%d\n",
                    craft->Unknown50,fleet->Unknown50,passengers->ActiveCount,marked);
        }
    }
}
void Notify_Corruption_Result_ABH(Battle_Manager_ABH* manager,Battle_Object_ABH* object,bool won) {
    const auto kind=manager->CorruptKind;
    void* text=reimpl::original<void*(*)(void*,std::int32_t)>(won?0x140371650:0x140371370)(object->Type,kind);
    const auto value=reimpl::original<std::uint64_t(*)(void*,std::int32_t)>(won?0x1403716f0:0x1403713d0)(object->Type,manager->CorruptKind);
    reimpl::original<void(*)(void*,std::uint64_t,void*)>(0x140362510)(manager->Mode,value,text);
}
}
namespace leaf {
void Finish_Battle_ABH(void* self,std::int32_t kind,std::int32_t winner,std::int32_t loser,std::int32_t planetId,std::uint8_t alternate) {
    auto* manager=static_cast<Battle_Manager_ABH*>(self);
    const bool trace=engine::development::Background()&&(engine::development::Environment("EAW_FORK_UTAPAU_COMPOUND")=="1"||!engine::development::Environment("EAW_FORK_INTIMIDATION").empty());
    if(trace){
        std::fprintf(stderr,"Fork compound result: kind=%d planet=%d winner=%d loser=%d player=%d choice=%d scale=%.1f\n",
                     kind,planetId,winner,loser,manager->CorruptPlayer,manager->CorruptKind,manager->CorruptScale);
        std::fflush(stderr);
    }
    if(winner==-1) return;
    if(!manager->Mode) return;
    auto registry=[&] {return manager->Mode->Registry;};
    engine::application::Observe_Tactical_Campaign_Finish(registry(),kind,false);
    auto find=[&] {return static_cast<Battle_Object_ABH*>(collision::Find_Object_By_Id(registry(),static_cast<std::uint32_t>(planetId)));};
    if(manager->CorruptPlayer!=-1) {
        auto* object=find();
        if(object) {
            auto* data=object->Planet;
            auto* behavior=Query_Battle_Behavior_ABH(object,3);
            if(behavior && data) {
                if(winner==manager->CorruptPlayer) {
                    const bool started=Begin_Planet_Corruption_CL(behavior,object,nullptr,manager->CorruptScale,manager->CorruptKind);
                    if(trace)std::fprintf(stderr,"Fork compound corruption: started=%d\n",int(started));
                    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),winner);
                    if(player) Player_Increment_Type_Counter(player,static_cast<std::uint32_t>(manager->CorruptKind));
                    if(player==Current_Pointer(::players::Primary_Field<void>()) && data->Notify==1) Notify_Corruption_Result_ABH(manager,object,true);
                    statics::Forward_Event_With_Int<0x3a,0x14032e5f0>(manager->Mode->Story,object,manager->CorruptKind);
                } else {
                    if(manager->CorruptPlayer==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && data->Notify==1) Notify_Corruption_Result_ABH(manager,object,false);
                    statics::Forward_Event_With_Int<0x3b,0x14032e5f0>(manager->Mode->Story,object,manager->CorruptKind);
                }
            }
        }
        manager->CorruptPlayer=-1; manager->CorruptKind=-1; manager->CorruptScale=0;
    } else {
        if(kind==1) {
            Cleanup_Destroyed_Objects_ZW(registry());
            Rebalance_Transport_Groups_AAU(registry());
            if(loser!=-1 && (Current_Pointer_Field_4C(::players::Primary_Field<void>())!=winner || !registry()->Locked) && planetId!=-1) {
                auto* object=find();
                if(object) Retreat_Surface_Objects_AAD(registry(),object,loser,alternate);
            }
        } else if(kind==2) {
            foundation::OwnedTrivialVector<Battle_Object_ABH*> first_owner,second_owner;
            auto& first=*first_owner.Storage();auto& second=*second_owner.Storage();
            Split_Pending_Owner_Objects_KX(registry(),&first,&second);
            Mark_Lost_Transport_Passengers_ABH(first);
            Mark_Lost_Transport_Passengers_ABH(second);
            Cleanup_Destroyed_Objects_ZW(registry());
            for(auto* vector:{&first,&second}) for(int i=vector->ActiveCount-1;i>=0;--i) if(vector->Vector[i]->Flags&2) Erase_Pointer_Vector_BP(vector,i);
            auto evacuate=[&](DynamicVectorClass<Battle_Object_ABH*>& vector,bool checkLock) {
                if(!vector.ActiveCount) return;
                auto* object=vector.Vector[0];
                auto* behavior=static_cast<Fleet_Behavior_ABH*>(Query_Battle_Behavior_ABH(object,4));
                auto* planet=static_cast<Battle_Object_ABH*>(reimpl::original<void*(*)(void*,void*)>(0x140432c40)(behavior,behavior->Object));
                const auto owner=object->Owner;
                Consolidate_Fleet_Squadrons_AAL(registry(),reinterpret_cast<std::uintptr_t>(&vector),planet);
                if(checkLock && Current_Pointer_Field_4C(::players::Primary_Field<void>())==winner && registry()->Locked) return;
                if(loser==-1?owner==winner:owner!=loser) return;
                Evacuate_Owner_Fleets_AAM(registry(),planet,owner);
                auto* data=planet->Planet;
                if(data && data->Owner==owner) {
                    reimpl::original<void(*)(void*,std::int32_t)>(0x1404bda40)(data,0);
                    Process_Pending_Objects_BU(data,planet);
                }
            };
            evacuate(first,true); evacuate(second,false);
            // Scoped owners release second then first, including on unwind.
        }
        auto* object=find();
        if(object) {
            auto* production=Query_Battle_Behavior_ABH(object,6);
            auto* corruption=Query_Battle_Behavior_ABH(object,3);
            if(production && corruption) {
                const auto ground=reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8aa0)(corruption,object);
                Reevaluate_Ground_Production_UT(production,object,ground);
                const auto space=reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8b30)(corruption,object);
                Reevaluate_Space_Production_UU(production,object,space);
            }
        }
    }
    Finish_Galactic_Battle_ABC(registry(),kind,winner);
    if(engine::development::Background()&&engine::development::Environment("EAW_FORK_BATTLE_FINISH")=="1"){
        std::fprintf(stderr,"Fork battle cleanup: kind=%d winner=%d loser=%d planet=%d\n",kind,winner,loser,planetId);
        std::fflush(stderr);
    }
    engine::application::Observe_Tactical_Campaign_Finish(registry(),kind,true);
}
REIMPL_REPLACE(0x14028bf10,leaf::Finish_Battle_ABH);
}

namespace {
struct Summary_Mode_ABH {
    void* Vtable; std::uint8_t Pad8[0x10]; void* Registry;
    std::uint8_t Pad20[8]; void* Result;
    std::uint8_t Pad30[0x278]; void* PlanetType;
    std::uint8_t Pad2b0[12]; std::int32_t Winner;
    std::uint32_t Unknown2c0; std::uint32_t PlanetId; std::int32_t Kind;
};
static_assert(offsetof(Summary_Mode_ABH,Registry)==0x18);
static_assert(offsetof(Summary_Mode_ABH,Result)==0x28);
static_assert(offsetof(Summary_Mode_ABH,PlanetType)==0x2a8);
static_assert(offsetof(Summary_Mode_ABH,Winner)==0x2bc);
static_assert(offsetof(Summary_Mode_ABH,PlanetId)==0x2c4);
static_assert(offsetof(Summary_Mode_ABH,Kind)==0x2c8);
struct Summary_Game_ABH { std::uint8_t Pad0[0x188]; std::uint8_t End; };
static_assert(offsetof(Summary_Game_ABH,End)==0x188);
struct Summary_Player_ABH { std::uint8_t Pad0[0x4c]; std::int32_t Index; std::uint8_t Pad50[0x13]; std::uint8_t Special; };
static_assert(offsetof(Summary_Player_ABH,Index)==0x4c);
static_assert(offsetof(Summary_Player_ABH,Special)==0x63);
struct Summary_Record_ABH { std::int32_t First,Winner; std::uint64_t Unknown8; float Value; std::uint16_t Flags; std::uint16_t Padding; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Summary_Record_ABH,Winner)==4);
static_assert(offsetof(Summary_Record_ABH,Names)==0x18);
static_assert(sizeof(Summary_Record_ABH)==0x30);
game_stl::String Fixed_Heap_Text_ABH(const char* text,std::uint64_t length) {
    game_stl::String value;
    value.Pointer=static_cast<char*>(game_stl::Game_New(32)); value.Size=length; value.Capacity=31;
    std::memcpy(value.Pointer,text,static_cast<std::size_t>(length+1));
    return value;
}
void Show_Summary_Control_ABH(const char* text,std::uint64_t length,std::uint8_t show) {
    auto name=Fixed_Heap_Text_ABH(text,length);
    leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Battle_End().Dialog,reinterpret_cast<const std::string*>(&name),show);
    game_stl::Tidy(&name);
}
std::int32_t Summary_Mode_Kind_ABH(void* mode) {
    // signature from call sites 0x140087d14 and 0x140087ee4: RCX mode;
    // EAX is tested/copied after GameMode slot 28.
    using Get_Kind_ABH=std::int32_t(*)(void*);
    return (*reinterpret_cast<Get_Kind_ABH**>(mode))[28](mode);
}
}
namespace leaf {
void Open_Battle_Summary_ABH(void* mode,std::uint8_t force) {
    void* manager=engine::modes::Manager_Field<void,0x0>();
    void* players=::players::Primary_Field<void>();
    void* ui=engine::ui::Primary_GUI_Field<void,0>();
    auto tactical=[&] {return leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(manager));};
    if(engine::ui::Dialog_Activity().Battle_End==1 && engine::ui::Find_Visible_Dialog_By_Id(ui,engine::ui::Battle_End().Dialog)) return;
    if(!mode) return;
    if(*engine::tutorial::Field<std::uint8_t>(0x29d)) {
        *engine::tutorial::Field<std::uint8_t>(0x29d)=0;
        while(*engine::modes::Manager_Field<std::int32_t,0x2c>()>0 && !reimpl::original<bool(*)(void*)>(0x14028af00)(manager)) Decrement_Pause_Count_BT(manager,1);
        Cancel_Active_Story_Speech_ABC((*engine::modes::Manager_Field<Story_Mode_ABH*,0x38>())->Story);
        (*engine::modes::Manager_Field<Summary_Game_ABH*,0x38>())->End=1;
        return;
    }
    if(*engine::modes::Manager_Field<std::uint8_t,0xf0>()==1) return;
    if(!force && Is_Unblocked_Tactical_Owner_NA(manager) && tactical()) {
        const auto current=Current_Pointer_Field_4C(players);
        if(auto* ids=::players::Deferred_Players().Vector) for(std::int32_t i=0;i<::players::Deferred_Players().ActiveCount;++i) if(ids[i]==current && i!=-1) return;
        const auto id=Current_Pointer_Field_4C(players);
        ::players::Append_Deferred_Player(id);
        return;
    }
    if(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()>0 && tactical()) engine::ui::Close_All_Dialogs(ui);
    engine::ui::Battle_End().Mode=*engine::modes::Manager_Field<std::uint32_t,0x18>();
    engine::ui::Battle_End().Continue_Vote=0;
    engine::ui::Battle_End().Results=nullptr;
    engine::ui::Battle_End().Forced=force;
    if(!force && tactical() && *engine::modes::Manager_Field<void*,0x38>() && reimpl::original<bool(*)(void*)>(0x14028af30)(manager)) engine::ui::Battle_End().Continue_Vote=1;
    auto name=Fixed_Heap_Text_ABH("IDD_BATTLE_END_DIALOG",21);
    engine::ui::Battle_End().Dialog=Create_Named_Dialog_UZ(ui,&name,reinterpret_cast<void*>(&leaf::Process_Battle_End_Event_ACS),9,1,1.0f,0);
    game_stl::Tidy(&name);
    if(engine::ui::Battle_End().Continue_Vote) {
        Set_Name_And_Player_Records_TZ(engine::ui::Battle_Result_Votes(),reimpl::at<const char>(0x140804c88));
        *reimpl::at<std::uint32_t>(0x140a61c84)=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
        reimpl::original<void(*)(void*)>(0x14028bb80)(manager);
        *engine::modes::Manager_Field<std::uint8_t,0x1e0>()=1;
    } else ::tiny::Store_Byte_Field<0x44, 0x0>(engine::ui::Battle_Result_Votes());
    if(!tactical() && *engine::modes::Manager_Field<std::int32_t,0x2c>()<1) reimpl::original<void(*)(void*)>(0x14028bb80)(manager);
    if(!tactical()) {
        // signature from call sites 0x140087aa1 / 0x140087aae: only RCX
        // is defined after the preceding calls; AL is the slot 9 predicate.
        using Predicate_ABH=bool(*)(void*); using Stop_ABH=void(*)(void*);
        if(!(*reinterpret_cast<Predicate_ABH**>(mode))[9](mode)) (*reinterpret_cast<Stop_ABH**>(mode))[7](mode);
    }
    Show_Summary_Control_ABH("IDC_SAVE_REPLAY_BUTTON",22,*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Auxiliary));
    Show_Summary_Control_ABH("IDC_DIALOG_CLOSE_BUTTON",23,0);
    Show_Summary_Control_ABH("IDC_LAND_INVADE_BUTTON",22,0);
    Show_Summary_Control_ABH("IDC_STATIC_BOUNTY",17,0);
    auto* state=static_cast<Summary_Mode_ABH*>(mode);
    std::int32_t kind=Summary_Mode_Kind_ABH(mode),winner;
    void* planet;
    if(kind==0) {
        auto* object=static_cast<Battle_Object_ABH*>(collision::Find_Object_By_Id(state->Registry,state->PlanetId));
        planet=object->Type; kind=state->Kind; winner=state->Winner;
    } else {
        if(leaf::Counts_Clear_And_Flag20_Set_R(state->Result)) {
            Summary_Record_ABH record;
            record.First=-1; record.Winner=-1; record.Unknown8=0; record.Value=0; record.Flags=0; record.Names={};
            reimpl::original<bool(*)(void*,void*)>(0x140342d80)(state->Result,&record);
            winner=record.Winner;
            if(record.Names.First) {
                for(auto* text=record.Names.First;text!=record.Names.Last;++text) game_stl::Tidy(text);
                game_stl::Free_Storage(&record.Names);
            }
        } else {
            auto count=[&] {return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);};
            bool special=false;
            for(std::int32_t i=0;i<count();++i) {
                auto* player=static_cast<Summary_Player_ABH*>(collision::Find_Owner_By_Index(players,i));
                if(player->Special) special=true;
            }
            winner=-1;
            if(special) {
                auto* current=static_cast<Summary_Player_ABH*>(Current_Pointer(players));
                if(!current->Special) winner=Current_Pointer_Field_4C(players);
                else winner=static_cast<Summary_Player_ABH*>(First_Player_With_Flag_OS(Current_Pointer(players)))->Index;
            }
            if(winner==-1) winner=static_cast<Summary_Player_ABH*>(First_Player_With_Flag_OS(Current_Pointer(players)))->Index;
        }
        planet=state->PlanetType; kind=Summary_Mode_Kind_ABH(mode);
    }
    const auto outcome=Populate_Battle_Summary_ZN(kind,winner,planet);
    if(engine::development::Background() && engine::development::Environment("EAW_FORK_BATTLE_FINISH")=="1"){
        std::fprintf(stderr,"Fork battle results: kind=%d winner=%d player=%d victory=%u forced=%u\n",
                     kind,winner,Current_Pointer_Field_4C(players),unsigned((outcome&0xff)==1),unsigned(force));
        std::fflush(stderr);
    }
    void* sound=*((outcome&0xff)==1?audio::Audio_Constants_Field<void*,0xe8>():audio::Audio_Constants_Field<void*,0x110>());
    if(sound) Queue_Playback_TX(audio::Music_Field<void,0x0>(),sound,16,0,0);
    *engine::modes::Manager_Field<std::uint8_t,0x1e1>()=1;
    if(!engine::saves::Recordings_Available() || !tactical()) Show_Summary_Control_ABH("IDC_SAVE_REPLAY_BUTTON",22,0);
    *audio::Saved_Music_Kind_Field<std::uint32_t>()=*audio::Music_Field<std::uint32_t,0xc>();
    *audio::Saved_Music_Event_Field<void*>()=Get_First_Playback_Sequence(audio::Music_Field<void,0x0>());
    engine::ui::Dialog_Activity().Battle_End=1;
}
REIMPL_REPLACE(0x140087770,leaf::Open_Battle_Summary_ABH);
}

namespace {
// Start-game layouts evidenced by 0x14028dbe0's member accesses.
struct Start_Manager_ABH {
    std::uint8_t Pad0[0x18]; std::uint32_t Kind;
    std::uint8_t Pad1c[0x1c]; Battle_Mode_ABH* Mode;
    std::uint8_t Pad40[0x40]; std::uint32_t Starting;
    std::uint8_t Pad84[0x34]; std::int32_t Adjustment; std::uint8_t Settings[1];
};
static_assert(offsetof(Start_Manager_ABH,Kind)==0x18);
static_assert(offsetof(Start_Manager_ABH,Mode)==0x38);
static_assert(offsetof(Start_Manager_ABH,Starting)==0x80);
static_assert(offsetof(Start_Manager_ABH,Adjustment)==0xb8);
static_assert(offsetof(Start_Manager_ABH,Settings)==0xbc);
struct Start_Record_ABH { game_stl::String Name; std::int32_t Value; std::uint32_t Padding; };
static_assert(offsetof(Start_Record_ABH,Value)==0x20);
static_assert(sizeof(Start_Record_ABH)==0x28);
struct Start_Config_ABH {
    std::uint8_t Pad0[0x48]; game_stl::String Plots[3];
    std::uint8_t Pada8[0x130]; Start_Record_ABH* Records; std::int32_t RecordCount;
    std::uint8_t Pad1e4[0x2c]; game_stl::Vector<void*> Hints;
    std::uint8_t Pad228[0x120]; std::uint8_t Names[0x30]; std::uint8_t Disable,Second,Third;
};
static_assert(offsetof(Start_Config_ABH,Plots)==0x48);
static_assert(offsetof(Start_Config_ABH,Records)==0x1d8);
static_assert(offsetof(Start_Config_ABH,RecordCount)==0x1e0);
static_assert(offsetof(Start_Config_ABH,Hints)==0x210);
static_assert(offsetof(Start_Config_ABH,Names)==0x348);
static_assert(offsetof(Start_Config_ABH,Disable)==0x378);
static_assert(offsetof(Start_Config_ABH,Second)==0x379);
static_assert(offsetof(Start_Config_ABH,Third)==0x37a);
struct Start_Player_ABH {
    std::uint8_t Pad0[0x62]; std::uint8_t Special;
    std::uint8_t Pad63[5]; void* Faction;
    std::uint8_t Pad70[0x110]; std::uint8_t Active;
    std::uint8_t Pad181[0x1df]; void* Adjustment;
};
static_assert(offsetof(Start_Player_ABH,Special)==0x62);
static_assert(offsetof(Start_Player_ABH,Faction)==0x68);
static_assert(offsetof(Start_Player_ABH,Active)==0x180);
static_assert(offsetof(Start_Player_ABH,Adjustment)==0x360);
struct Start_Planet_ABH { std::uint8_t Pad0[0x2c9]; std::uint8_t Selected; std::uint8_t Pad2ca[0x2a]; std::int32_t Corruption; };
static_assert(offsetof(Start_Planet_ABH,Selected)==0x2c9);
static_assert(offsetof(Start_Planet_ABH,Corruption)==0x2f4);
struct Start_Object_ABH {
    std::uint8_t Pad0[0x58]; std::int32_t Owner;
    std::uint8_t Pad5c[0x5c]; Start_Planet_ABH* Planet;
    std::uint8_t Padc0[0x275]; std::uint8_t Marker;
};
static_assert(offsetof(Start_Object_ABH,Owner)==0x58);
static_assert(offsetof(Start_Object_ABH,Planet)==0xb8);
static_assert(offsetof(Start_Object_ABH,Marker)==0x335);
struct Start_Strings_ABH { void* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Start_Strings_ABH,Data)==0);
static_assert(offsetof(Start_Strings_ABH,Count)==8);
static_assert(offsetof(Start_Strings_ABH,Capacity)==12);
void* Find_Start_Player_ABH(void* players,void* named) {
    return leaf_c::Find_By_Key68(static_cast<leaf_c::KeyedArrayOwner*>(players),named);
}
Start_Object_ABH* First_Start_Object_ABH(void* registry,void* type) {
    auto* list=static_cast<DynamicVectorClass<Start_Object_ABH*>*>(leaf::Collect_Objects_Of_Type_BQ(registry,type,nullptr));
    return list->ActiveCount>0?list->Vector[0]:nullptr;
}
}
namespace leaf {
std::uint8_t Initialize_Campaign_ABH(void* self,void* window,void* config,std::int32_t mode,std::int32_t adjustment,const char* faction) {
    auto* manager=static_cast<Start_Manager_ABH*>(self);
    auto* settings=static_cast<Start_Config_ABH*>(config);
    void* players=::players::Primary_Field<void>();
    engine::verbose::Log("campaign", "begin mode=%d adjustment=%d", mode, adjustment);
    manager->Starting=1;
    if(mode==0) {
        if(*engine::lua::Debugger_Field<std::uint8_t,0x140b09d30>()) {
            auto singleton=[] {return engine::ai::Get_Personality_Manager();};
            engine::ai::Clear_Personality_Manager(singleton());
            DatabaseObjectManagerClass_Clear_MM(static_cast<void*>(engine::ai::Template_Registry_Slot()));
            DatabaseObjectManagerClass_Clear_MM(static_cast<void*>(engine::ai::Plan_Registry_Slot()));
            Load_Plan_Directories_AAD(static_cast<void*>(engine::ai::Plan_Registry_Slot()),0);
            Load_AI_Template_Directory_XB(static_cast<void*>(engine::ai::Template_Registry_Slot()),0);
            Load_AI_Player_Files_XW(singleton(),0);
            *engine::lua::Debugger_Field<std::uint8_t,0x140b09d30>()=0;
        }
    } else { Shutdown_Script_Globals_ZB(); Reset_Lua_Debugger_RB(); }
    Initialize_Editor_Context_WU(self,static_cast<std::uint32_t>(mode),window);
    Start_Game_Mode_AAP(self,0,config);
    manager->Adjustment=adjustment;
    for(std::int32_t i=0;i<*::players::Primary_Field<std::int32_t, 0x28>();++i) {
        auto* player=(*::players::Primary_Field<Start_Player_ABH**, 0x20>())[i];
        if(!player) continue;
        Post_Configured_Player_Records_UN(self,player,config,mode);
        if( ::players::Control_Source_Present<std::uint8_t, void*>(player)==1 && !player->Special)
            Change_Player_Adjustment_AAA(player->Adjustment,adjustment);
    }
    GalacticCameraClass_Reset_NP(engine::graphics::Galactic_Camera<void>());
    float color[4];
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,220);
    auto* current=static_cast<Start_Player_ABH*>(Current_Pointer(players));
    void* type=reinterpret_cast<void*>(leaf::Campaign_Start_Planet(config,current->Faction));
    if(type) if(auto* object=First_Start_Object_ABH((*engine::modes::Manager_Field<Battle_Mode_ABH*,0x38>())->Registry,type)) {
        if(object->Marker!=255 && object->Planet) {
            object->Planet->Selected=1;
            Notify_Owner_Visibility_VR(object,Current_Pointer(players));
        }
        Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),object,1);
        *engine::ui::Command_Bar_At<void*,0x140b28ee0>()=object;
    }
    if(faction) {
        auto text=Make_Text_ABH(faction);
        void* named=Find_Named_Element_Entry((&engine::factions::Primary()),&text);
        game_stl::Tidy(&text);
        void* keep=Find_Owner_Named_Element_RV(config);
        reimpl::original<void(*)(void*,void*,void*)>(0x140294310)(players,keep,named);
    }
    void* story=(*engine::modes::Manager_Field<Battle_Mode_ABH*,0x38>())->Story;
    Destroy_Listed_Story_Objects_FI(story);
    for(std::uint32_t i=0;i<3;++i) {
        auto& plot=settings->Plots[i];
        if(!plot.Size) continue;
        const char* plotText=plot.c_str();
        if(!plotText) continue;
        auto text=Make_Text_ABH(engine::config::Game_Constants_Offset<game_stl::String>(0x12e0+i*0x40)->c_str());
        void* named=Find_Named_Element_Entry((&engine::factions::Primary()),&text);
        auto* player=static_cast<Start_Player_ABH*>(Find_Start_Player_ABH(players,named));
        game_stl::Tidy(&text);
        if(player && player->Active) {
            Debug_Printf("TheStoryMode::Load_Plots( %s )\n",plotText);
            auto filename=Make_Text_ABH(plotText);
            Load_Story_XML_AAG(story,&filename,player); game_stl::Tidy(&filename);
        }
    }
    auto getFaction=[&](std::int32_t index) {return Pair_First_Text_EG(config,index);};
    for(std::int32_t i=0;getFaction(i);++i) {
        const char* owner=getFaction(i);
        const char* plot=Pair_Second_Text_EG(config,i);
        Debug_Printf("TheStoryMode::Load_Plots( %s, %s )\n",owner,plot);
        if(!owner || !plot) break;
        auto text=Make_Text_ABH(owner);
        void* named=Find_Named_Element_Entry((&engine::factions::Primary()),&text);
        auto* player=static_cast<Start_Player_ABH*>(Find_Start_Player_ABH(players,named));
        game_stl::Tidy(&text);
        if(!player || !player->Active) { Debug_Printf("Player not found for faction %s\n",owner); break; }
        auto filename=Make_Text_ABH(plot);
        Load_Story_XML_AAG(story,&filename,player); game_stl::Tidy(&filename);
    }
    Initialize_Galactic_Players_AAP(players,manager->Kind,config,manager->Settings);
    Refresh_Income_Values_NF(players,manager->Kind,config,manager->Settings);
    Update_Player_Technology_YL(players,reinterpret_cast<void*>(static_cast<std::uintptr_t>(manager->Kind)),config,manager->Settings);
    Apply_AI_Player_Names_AAK(players,reinterpret_cast<void*>(static_cast<std::uintptr_t>(manager->Kind)),config);
    Notify_Mode_Objects((*engine::modes::Manager_Field<Battle_Mode_ABH*,0x38>())->Registry,config);
    const auto kind=manager->Kind;
    if(((kind-1)&0xfffffffcU)!=0 || kind==3) {
        Select_Named_Item_SW(players,kind,config,nullptr);
        Forward_Value_To_Child_Objects(players,adjustment);
    }
    if(settings->Hints.First!=settings->Hints.Last) Load_Player_Hints_WV(&settings->Hints);
    auto* strings=engine::tutorial::Field<Start_Strings_ABH>(0x270);
    if(strings->Data) {
        if(!(strings->Capacity&0x80000000U)) Delete_Strings_KO(strings->Data,3);
        else {
            void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,strings->Data);
        }
        strings->Data=nullptr; strings->Count=0;
    }
    strings->Capacity=0;
    *engine::tutorial::Field<std::uint8_t>(0x41)=settings->Disable==0;
    *engine::tutorial::Field<std::uint8_t>(0x298)=settings->Second;
    *engine::tutorial::Field<std::uint8_t>(0x72)=settings->Third;
    Copy_Owner_Names_TX(engine::tutorial::Field<void>(0x0),settings->Names);
    if(manager->Mode) {
        // signature from call site 0x14028e61c: only RCX receiver defined; slot 4 result ignored.
        using Initialize_ABH=void(*)(void*);
        (*reinterpret_cast<Initialize_ABH**>(manager->Mode))[4](manager->Mode);
        void* singleton=engine::modes::Get_Galactic_Pathfinder();
        Build_Object_Connection_Graph_UH(singleton);
        if(manager->Mode) {
            void* registry=manager->Mode->Registry;
            const auto count=settings->RecordCount;
            for(std::int32_t i=0;i<count;++i) {
                auto* record=&settings->Records[i];
                void* objectType=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&record->Name));
                if(!objectType) continue;
                auto* object=First_Start_Object_ABH(registry,objectType);
                if(!object) continue;
                // GameObject slot 2, signature from call site 0x14028e716: RCX object, EDX=3, RAX behavior.
                void* behavior=Query_Battle_Behavior_ABH(object,3);
                if(!behavior || !object->Planet) continue;
                const std::int32_t corruption=settings->Records[i].Value>0?3:-1;
                object->Planet->Corruption=corruption;
                Update_Planet_Corruption_Links_AAH(behavior,object,object->Planet);
                void* player=collision::Find_Owner_By_Index(players,object->Owner);
                Change_Planet_Corruption_ABD(behavior,object,corruption,-1,player);
            }
        }
    }

    engine::verbose::Log("campaign", "initialized players=%d", *::players::Primary_Field<std::int32_t, 0x28>());
    return 1;
}
REIMPL_REPLACE(0x14028dbe0,leaf::Initialize_Campaign_ABH);
}
