#include "game/render/frame_handoff.hpp"
#include "game/render/transparent_pass.hpp"
#include "game/render/primitive_program_session.hpp"
#include "game/anim/pose_publication.hpp"
#include "game/render/view_visibility.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/tick_attachments.hpp"
#include "game/render/sky_links.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/game_scene.hpp"
#include "game/io/verbose_log.hpp"
#include "game/render/shader_packet.hpp"
#include "game/ai/decision_trace.hpp"
#include "game/ui/keyboard_options.hpp"
#include <stdexcept>
#include <utility>
#include "game/ui/campaign_menu.hpp"
#include "game/application/menu_probe.hpp"
#include "game/simulation/sync_warning.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/modes/victory_state.hpp"
#include "game/ui/campaign_score.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/application/content_title.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/threading/battle_load_thread.hpp"
#include "game/ui/battle_load.hpp"
#include "game/audio/frame_update.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/render/frame_completion.hpp"
#include "game/application/campaign_session.hpp"
#include <chrono>
#include "game/ui/dialog_storage.hpp"
#include "game/application/development_session.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/leaf/leaf_fh/leaf_api_fh.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/render/cull_tree.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_fl/leaf_api_fl.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_ar/object_list_finalization.hpp"
#include "game/maps/load_progress.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/ui/menu_background.hpp"
#include "game/players/deferred_players.hpp"
#include "game/players/registry_access.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/leaf/leaf_acx/leaf_api_acx.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/diagnostic_overlays.hpp"
#include "game/modes/resources.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/leaf/leaf_acq/leaf_api_acq.hpp"
#include "game/video/playback.hpp"
#include "game/video/hud_hint.hpp"
#include "game/ui/notifications.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/ui/tooltip.hpp"
#include "game/ui/control_images.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/command_file.hpp"
#include "game/profile/network_profile.hpp"
#include "game/application/random_seed.hpp"
#include "game/camera/random.hpp"
#include "game/io/file_class.hpp"
#include "game/render/effect_cache.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/platform/steam_identity.hpp"
#include "game/platform/steam_context.hpp"
#include <bit>
#include "game/application/build_version.hpp"
#include "game/application/launch_display.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/render/window_platform.hpp"
#include "game/audio/controls.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/io/content_root.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/scanning.hpp"
#include "game/io/logging.hpp"
#include "game/render/graphics_startup.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/callback_queue.hpp"
#include "game/localization/database.hpp"
#include "game/io/content.hpp"
#include "game/render/unit_models.hpp"
#include "game/io/archive_manager.hpp"
#include "game/net/firewall.hpp"
#include "game/profile/registry_profile.hpp"
// Original names unknown; reconstructed from the original x64 instructions.
#include "game/timing/clock.hpp"
#include "game/timing/fast_forward.hpp"
#include "game/timing/fixed_step.hpp"
#include "game/render/rigid_scene.hpp"
#include "game/render/particle_stream.hpp"
#include "game/render/ray_packets.hpp"
#include "game/simulation/behavior_profile.hpp"
#include "game/simulation/type_index.hpp"
#include "game/simulation/population.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/ai/literal_index.hpp"
#include "game/render/effect_census.hpp"
#include "game/timing/presentation_wait.hpp"
#include "game/timing/campaign_clock.hpp"
#include "game/anim/pose_session.hpp"
#include "game/timing/frame_pacing.hpp"
#include "game/video/frame_capture_state.hpp"
#include "game/application/restart.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_act/leaf_api_act.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U8 = std::uint8_t;
using S = game_stl::String;
using W = game_stl::WString;
void* GUI_ACT() { return engine::ui::Primary_GUI_Field<void,0>(); }
I32 Staging_ID_ACT() { return *reimpl::at<I32>(0x1409cf0b8); }
W* Localized_ACT(std::uintptr_t key) {
    return static_cast<W*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(), reimpl::at<const char>(key)));
}
void Empty_ACT(W& text) { text.Buffer[0]=0; text.Size=0; text.Capacity=7; }
void Assign_ACT(S& text, std::uintptr_t source, std::uint64_t count) {
    game_stl::Construct_Empty(&text);
    leaf::Assign_String_TA(&text,reimpl::at<const char>(source),count);
}
void Allocated_Text_ACT(S& text, std::uintptr_t source, std::uint64_t count, std::uint64_t capacity=31) {
    text.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));
    text.Size=count; text.Capacity=capacity;
    std::memcpy(text.Pointer,reimpl::at<const char>(source),count);
    text.Pointer[count]=0;
}
void Copy_Wide_ACT(W& result, const W& source) {
    const wchar_t* data=source.c_str();
    const auto count=source.Size;
    if(count<8) { std::memcpy(result.Buffer,data,16); result.Capacity=7; }
    else {
        auto capacity=count|7;
        if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
        result.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&result,capacity+1));
        std::memmove(result.Pointer,data,count*2+2); result.Capacity=capacity;
    }
    result.Size=count;
}
void Move_Wide_ACT(W& result,W* source) {
    if(&result==source)return;
    game_stl::Tidy(&result);
    std::memcpy(&result,source,sizeof(W)); Empty_ACT(*source);
}
void Assign_Wide_ACT(W& result,const W* source) {
    if(&result!=source)leaf::Assign_Wide_Text_TC(&result,source->c_str(),source->Size);
}
void Hide_ACT(std::uintptr_t name,std::uint64_t count) {
    S key; Assign_ACT(key,name,count);
    leaf::Set_Gadget_Visible_NY(GUI_ACT(),Staging_ID_ACT(),reinterpret_cast<std::string*>(&key),0);
    game_stl::Tidy(&key);
}
void Disable_ACT(std::uintptr_t name,std::uint64_t count) {
    S key; Assign_ACT(key,name,count);
    leaf::Invoke_Named_Control_Slot12_RD(GUI_ACT(),Staging_ID_ACT(),reinterpret_cast<std::string*>(&key));
    game_stl::Tidy(&key);
}
void Set_Text_ACT(std::uintptr_t name,std::uint64_t count,std::uintptr_t text_key) {
    S key;Assign_ACT(key,name,count);
    W* text=Localized_ACT(text_key);
    leaf::Set_Gadget_Text_NY(GUI_ACT(),Staging_ID_ACT(),reinterpret_cast<std::string*>(&key),text);
    game_stl::Tidy(&key);
}
// Override row: 0x140027751..0x140027798 copies these fields. The entire
// 0x58-byte record is retained, including both 16-byte color members.
struct Override_ACT {
    W Text;
    std::uint64_t Data;
    U32 Value;
    float Color[4];
    float Alternate_Color[4];
    U8 Flag, Alternate_Flag;
    U8 Pad4e[2];
    float Scale;
    U32 Mode;
};
static_assert(offsetof(Override_ACT,Text)==0);
static_assert(offsetof(Override_ACT,Data)==0x20);
static_assert(offsetof(Override_ACT,Value)==0x28);
static_assert(offsetof(Override_ACT,Color)==0x2c);
static_assert(offsetof(Override_ACT,Alternate_Color)==0x3c);
static_assert(offsetof(Override_ACT,Flag)==0x4c);
static_assert(offsetof(Override_ACT,Alternate_Flag)==0x4d);
static_assert(offsetof(Override_ACT,Scale)==0x50);
static_assert(offsetof(Override_ACT,Mode)==0x54);
static_assert(sizeof(Override_ACT)==0x58);
struct Map_Options_ACT { U8 Pad[0x228]; U8 Has_Options; };
static_assert(offsetof(Map_Options_ACT,Has_Options)==0x228);
void Add_Player_Choice_ACT(const char* name,W* label,std::uintptr_t label_key,I32 value,Override_ACT& style,U8 selected) {
    S key;game_stl::Construct_Empty(&key);leaf::Assign_String_TA(&key,name,std::strlen(name));
    if(label_key)label=Localized_ACT(label_key);
    engine::ui::Add_Named_Combobox_Item
        (GUI_ACT(),Staging_ID_ACT(),&key,label,value,style.Color,style.Alternate_Color,0,selected);
    game_stl::Tidy(&key);
}
}

namespace leaf {
void Initialize_Internet_Staging_ACT(U8 host,I32 mode) {
    if(*reimpl::at<U8>(0x140a60db0)==1 &&
       engine::ui::Find_Visible_Dialog_By_Id(GUI_ACT(),Staging_ID_ACT()))return;
    *reimpl::at<I32>(0x1409cf0bc)=mode;
    *reimpl::at<I32>(0x140a60dbc)=reimpl::original<I32(*)(I32)>(0x14028ab20)(mode);
    *reimpl::at<U8>(0x140a60db1)=host;
    S key;Allocated_Text_ACT(key,0x140800008,27);
    *reimpl::at<I32>(0x1409cf0b8)=static_cast<I32>(Create_Named_Dialog_UZ(GUI_ACT(),&key,reimpl::at<void>(0x1400288c0),0,1,1.0f,1));
    game_stl::Tidy(&key);
    engine::ui::Mark_Dialog_Flag_F2(GUI_ACT(),Staging_ID_ACT());
    W blank;Empty_ACT(blank);Assign_Wide_Text_TC(&blank,reimpl::at<const wchar_t>(0x1407ff7e8),0);
    Allocated_Text_ACT(key,0x1407ffcf8,22);
    Set_Named_Control_Text_UC(GUI_ACT(),Staging_ID_ACT(),&key,&blank);
    game_stl::Tidy(&key);game_stl::Tidy(&blank);
    Allocated_Text_ACT(key,0x1407ffd10,22);
    engine::ui::Set_Named_Control_Active_By_Id(GUI_ACT(),Staging_ID_ACT(),&key,0);
    game_stl::Tidy(&key);
    Allocated_Text_ACT(key,0x1407ffb28,23);
    Set_Gadget_Visible_NY(GUI_ACT(),Staging_ID_ACT(),reinterpret_cast<std::string*>(&key),0);game_stl::Tidy(&key);
    Allocated_Text_ACT(key,0x1407ffcf8,22);
    Select_Named_Gadget_PC(GUI_ACT(),Staging_ID_ACT(),&key,1);game_stl::Tidy(&key);
    Allocated_Text_ACT(key,0x1407ffcf8,22);
    engine::ui::Set_Named_Control_Text_Limit(GUI_ACT(),Staging_ID_ACT(),&key,128);game_stl::Tidy(&key);
    auto** names=reimpl::at<const char*>(0x140a11f40);
    for(int i=0;i<9;++i) {
        const char* name=names[i];
        game_stl::Construct_Empty(&key);Assign_String_TA(&key,name,std::strlen(name));
        auto* source=static_cast<Override_ACT*>(Find_Override_Record_KW(GUI_ACT(),static_cast<U32>(Staging_ID_ACT()),&key,12));
        Override_ACT style;Copy_Wide_ACT(style.Text,source->Text);
        style.Data=source->Data;style.Value=source->Value;
        Copy_Float4(style.Color,source->Color);Copy_Float4(style.Alternate_Color,source->Alternate_Color);
        style.Flag=source->Flag;style.Alternate_Flag=source->Alternate_Flag;style.Scale=source->Scale;style.Mode=source->Mode;
        game_stl::Tidy(&key);
        if(*reimpl::at<U8>(0x140a60db1)) {
            Add_Player_Choice_ACT(name,nullptr,0x140800028,1,style,1);
            Add_Player_Choice_ACT(name,nullptr,0x140800040,0,style,0);
        }else {
            W spaces;Empty_ACT(spaces);Assign_Wide_Text_TC(&spaces,reimpl::at<const wchar_t>(0x140800050),2);
            Add_Player_Choice_ACT(name,&spaces,0,1,style,1);
            Add_Player_Choice_ACT(name,&spaces,0,0,style,0);game_stl::Tidy(&spaces);
        }
        Add_Player_Choice_ACT(name,nullptr,0x140800058,2,style,0);
        Add_Player_Choice_ACT(name,nullptr,0x140800070,3,style,0);
        Add_Player_Choice_ACT(name,nullptr,0x140800088,4,style,0);

        game_stl::Tidy(&style.Text);
    }
    Initialize_Player_Setup_Dialog_VA(Staging_ID_ACT(),host,*reimpl::at<I32>(0x1409cf0bc));
    *reimpl::at<void*>(0x140a60dc0)=nullptr;
    if(host) {
        Hide_ACT(0x1408000a0,36);Hide_ACT(0x1408000c8,37);
        reimpl::original<void(*)()>(0x14002bf10)(); // Cross callee reads no incoming arguments.
        // IAT slot 0x1407fd900: timeGetTime.
        *reimpl::at<U32>(0x140a60dc8)=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
        if(*reimpl::at<I32>(0x140a60dbc)==0) {
            Assign_ACT(key,0x1408000f0,20);
            I32 selected=engine::ui::Selected_Named_Listbox_Row_Id(GUI_ACT(),Staging_ID_ACT(),&key);
            game_stl::Tidy(&key);
            if(selected==-1) {Disable_ACT(0x140800108,18);*reimpl::at<void*>(0x140a60dc0)=nullptr;}
            else {
                auto* map=(*reimpl::at<Map_Options_ACT**>(0x140a12138))[selected];
                *reimpl::at<Map_Options_ACT*>(0x140a60dc0)=map;
                if(map && map->Has_Options) {
                    Assign_ACT(key,0x140800108,18);Named_Control_Slot11_RA(GUI_ACT(),Staging_ID_ACT(),reinterpret_cast<std::string*>(&key));game_stl::Tidy(&key);
                }else Disable_ACT(0x140800108,18);
            }
        }
    }else {Hide_ACT(0x140800120,24);Hide_ACT(0x140800140,22);Hide_ACT(0x1408000f0,20);}
    Hide_ACT(0x140800158,35);Hide_ACT(0x140800180,22);
    if(*reimpl::at<I32>(0x1409cf0bc)!=1)Disable_ACT(0x140800198,13);
    if(!host) {
        Set_Text_ACT(0x1408001c0,30,0x1408001a8);
        Disable_ACT(0x1408001e0,19);Disable_ACT(0x140800198,13);Disable_ACT(0x140800108,18);
        Set_Text_ACT(0x140800218,35,0x1408001f8);
    }
    Assign_ACT(key,0x140800240,21);Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&key,13,0,0);game_stl::Tidy(&key);
    *reimpl::at<U32>(0x140a60db4)=0;*reimpl::at<U32>(0x140a60db8)=0;*reimpl::at<U8>(0x140a60db2)=0;
    *reimpl::at<U32>(0x140a60dcc)=0;*reimpl::at<U8>(0x140a60db0)=1;
    // Rule 15: every return has only residual RAX.
}
REIMPL_REPLACE(0x1400271b0,leaf::Initialize_Internet_Staging_ACT);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Map_Label_ACT { U8 Pad[0x28];S Label; };
static_assert(offsetof(Map_Label_ACT,Label)==0x28);
struct Named_Map_ACT { U8 Pad[0x40];W Description; };
static_assert(offsetof(Named_Map_ACT,Description)==0x40);
void Append_ACT(W& out,const W* source) {leaf::Append_WString_ST(&out,source->c_str(),source->Size);}
void Append_ACT(W& out,std::uintptr_t source,std::uint64_t count) {leaf::Append_WString_ST(&out,reimpl::at<const wchar_t>(source),count);}
void Append_Label_ACT(W& out,std::uintptr_t key,std::uint64_t separator=2) {
    Append_ACT(out,Localized_ACT(key));Append_ACT(out,separator==1?0x140817dac:0x140817de0,separator);
}
}
namespace leaf {
void Refresh_Game_Options_Display_ACT(I32 mode,U8 force) {
    W labels;Empty_ACT(labels);
    Append_Label_ACT(labels,0x140817d90,1);Append_Label_ACT(labels,0x140817db0,1);Append_Label_ACT(labels,0x140817dc8);
    if(*reimpl::at<I32>(0x140a11f8c)==1) {
        Append_Label_ACT(labels,0x140817de8);Append_Label_ACT(labels,0x140817e10);Append_Label_ACT(labels,0x140817e30);
    }
    if(*reimpl::at<I32>(0x140a11f8c)!=1) {
        Append_Label_ACT(labels,0x140817e48);Append_Label_ACT(labels,0x140817e60);Append_Label_ACT(labels,0x140817e80);
        if(*reimpl::at<I32>(0x140a11f8c)!=1)Append_Label_ACT(labels,0x140817ea0);
    }
    Append_Label_ACT(labels,0x140817eb8);
    if(Back_Entry_Has_Id(GUI_ACT(),engine::ui::Current_UI_Dialog()) || force) {
        S key;Allocated_Text_ACT(key,0x1408000a0,36,47);
        Set_Gadget_Text_NY(GUI_ACT(),engine::ui::Current_UI_Dialog(),reinterpret_cast<std::string*>(&key),&labels);game_stl::Tidy(&key);
    }
    W map_name;Empty_ACT(map_name);
    if(mode==4) {
        W temp;auto* owner=static_cast<void*>(engine::steam::Get_Lobby());
        W* result=reimpl::original<W*(*)(void*,W*)>(0x14006e210)(owner,&temp);
        Move_Wide_ACT(map_name,result);game_stl::Tidy(&temp);
    }else if(mode==1)Assign_Wide_ACT(map_name,engine::net::Broadcaster_Field<W>(0x78));
    S narrow;auto* converted=static_cast<S*>(Construct_Utf8_From_Wide_BV(&narrow,map_name.c_str()));
    held::Update_Map_Preview_HELD(converted->c_str(),mode,-1);game_stl::Tidy(&narrow);
    if(*reimpl::at<I32>(0x140a62284)==0) {
        Construct_Utf8_From_Wide_BV(&narrow,map_name.c_str());
        auto* record=static_cast<Map_Label_ACT*>(Lookup_Uppercase_Name_CA(engine::resources::Campaigns(),reinterpret_cast<std::string*>(&narrow)));
        game_stl::Tidy(&narrow);
        if(record) {
            auto* text=static_cast<W*>(Find_Localized_Text_UP(localization::Master_As<void>(),record->Label.c_str()));
            Assign_Wide_ACT(map_name,text);
        }
    }
    wchar_t credits[128],timer[128];
    Format_Wide_Counted_IY(credits,128,L"%d",*reimpl::at<I32>(0x140a622b8));
    I32 time=*reimpl::at<I32>(0x140a622c8);
    if(time==250 || time==0)std::wcscpy(timer,Localized_ACT(0x140817218)->c_str());
    else Format_Wide_Counted_IY(timer,128,L"%d",time);
    S lookup;Construct_Utf8_From_Wide_BV(&lookup,map_name.c_str());
    auto* record=static_cast<Named_Map_ACT*>(Find_Named_Record_KL(engine::maps::Get(),&lookup));
    W short_name;auto* result=static_cast<W*>(Construct_Short_Map_Name_TZ(&short_name,map_name.c_str(),18));
    Assign_Wide_ACT(map_name,result);game_stl::Tidy(&short_name);
    if(record && record->Description.Size)Assign_Wide_ACT(map_name,&record->Description);
    else if(mode==4) {
        void* owner=static_cast<void*>(engine::steam::Get_Lobby());
        if(Has_State_SD(owner)) {
            owner=static_cast<void*>(engine::steam::Get_Lobby());
            W temp;W* description=reimpl::original<W*(*)(void*,W*)>(0x14006e1c0)(owner,&temp);
            Move_Wide_ACT(map_name,description);game_stl::Tidy(&temp);
        }
    }else if(mode==1 && *engine::net::Broadcaster_Field<U8>(0x228))Assign_Wide_ACT(map_name,engine::net::Broadcaster_Field<W>(0x98));
    if(map_name.Size==0)Assign_Wide_Text_TC(&map_name,reimpl::at<const wchar_t>(0x140817ed0),3);
    W values;Empty_ACT(values);
    W yes,no;Copy_Wide_ACT(yes,*Localized_ACT(0x140817ed8));Copy_Wide_ACT(no,*Localized_ACT(0x140817ee8));
    const char* type_key=reimpl::original<const char*(*)(I32)>(0x1400a6de0)(*reimpl::at<I32>(0x140a11f8c));
    I32 win=Find_Type_In_Category_CR(*reimpl::at<I32>(0x140a622cc),*reimpl::at<I32>(0x140a11f8c));
    Append_ACT(values,static_cast<W*>(Find_Localized_Text_UP(localization::Master_As<void>(),type_key)));Append_ACT(values,0x140817dac,1);
    W shortened;auto* display=static_cast<W*>(Construct_Short_Map_Name_TZ(&shortened,map_name.c_str(),18));
    Append_ACT(values,display);game_stl::Tidy(&shortened);Append_ACT(values,0x140817dac,1);
    Append_WString_ST(&values,credits,std::wcslen(credits));Append_ACT(values,0x140817dac,1);
    if(*reimpl::at<I32>(0x140a11f8c)==1) {
        W tech;Empty_ACT(tech);
        Format_Wide_String_TZ(&tech,reimpl::at<const wchar_t>(0x140817ef0),*reimpl::at<I32>(0x140a622bc));Append_ACT(values,&tech);
        Format_Wide_String_TZ(&tech,reimpl::at<const wchar_t>(0x140817ef0),*reimpl::at<I32>(0x140a622c0));Append_ACT(values,&tech);
        I32 autoresolve=*reimpl::at<I32>(0x140a622c4);
        if(autoresolve==0)Append_ACT(values,Localized_ACT(0x140817038));
        else if(autoresolve==1)Append_ACT(values,Localized_ACT(0x140817ef8));
        else if(autoresolve==2)Append_ACT(values,Localized_ACT(0x140817058));
        else Append_ACT(values,0x140817f18,2);
        Append_ACT(values,0x140817dac,1);game_stl::Tidy(&tech);
    }
    if(*reimpl::at<I32>(0x140a11f8c)!=1) {
        for(U8 mask=1;mask<=4;mask=static_cast<U8>(mask*2)) {
            Append_ACT(values,(*reimpl::at<U8>(0x140a622d8)&mask)?&yes:&no);Append_ACT(values,0x140817dac,1);
        }
        if(*reimpl::at<I32>(0x140a11f8c)!=1) {
            Append_ACT(values,(*reimpl::at<U8>(0x140a622d8)&8)?&yes:&no);Append_ACT(values,0x140817dac,1);
        }
    }
    I32 category=*reimpl::at<I32>(0x140a11f8c);
    if(category==1) {
        const char* name=reimpl::at<const char*>(0x140a2ab20)[win];
        W condition;Copy_Wide_ACT(condition,*static_cast<W*>(Find_Localized_Text_UP(localization::Master_As<void>(),name)));
        wchar_t buffer[1024];std::wcscpy(buffer,condition.c_str());
        auto* newline=reimpl::original<wchar_t*(*)(const wchar_t*,const wchar_t*)>(0x14076caf0)(buffer,reimpl::at<const wchar_t>(0x140817f20));
        if(newline)*newline=0;
        Append_WString_ST(&values,buffer,std::wcslen(buffer));game_stl::Tidy(&condition);
    }else {
        const char* name=reimpl::at<const char*>(category==3?0x140a2ab68:0x140a2ab48)[win];
        Append_ACT(values,static_cast<W*>(Find_Localized_Text_UP(localization::Master_As<void>(),name)));
    }
    Append_ACT(values,0x140817dac,1);
    if(Back_Entry_Has_Id(GUI_ACT(),engine::ui::Current_UI_Dialog()) || force) {
        S key;Allocated_Text_ACT(key,0x1408000c8,37,47);
        Set_Gadget_Text_NY(GUI_ACT(),engine::ui::Current_UI_Dialog(),reinterpret_cast<std::string*>(&key),&values);game_stl::Tidy(&key);
    }
    game_stl::Tidy(&no);game_stl::Tidy(&yes);game_stl::Tidy(&values);game_stl::Tidy(&lookup);game_stl::Tidy(&map_name);game_stl::Tidy(&labels);
    // Rule 15: residual RAX only. The formatted timer is deliberately unused.
}
REIMPL_REPLACE(0x1400fcba0,leaf::Refresh_Game_Options_Display_ACT);
}

#include "game/core/debug.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
namespace {
// SteamPeerLobbyClass: field use at 140073630/642/649 and 140072fe6.
struct Lobby_ACT {
    U8 Pad0[0x1d0];S Map_Name;
    U8 Pad1f0[0x20];I32 Mode;
    U8 Pad214[0x40];I32 State;
    U8 Pad258[0xec];U8 Host;
};
static_assert(offsetof(Lobby_ACT,Map_Name)==0x1d0);
static_assert(offsetof(Lobby_ACT,Mode)==0x210);
static_assert(offsetof(Lobby_ACT,State)==0x254);
static_assert(offsetof(Lobby_ACT,Host)==0x344);
struct Steam_Context_ACT { void* Unused;void* User; };
static_assert(offsetof(Steam_Context_ACT,User)==8);
struct Connection_ACT { U8 Pad[0xc];U8 Active; };
static_assert(offsetof(Connection_ACT,Active)==0xc);
struct Options_ACT { U32 Words[9]; };
static_assert(offsetof(Options_ACT,Words)==0);
static_assert(sizeof(Options_ACT)==0x24);
void Enable_Start_ACT() {
    S key;Allocated_Text_ACT(key,0x1408001c0,30);
    leaf::Named_Control_Slot11_RA(GUI_ACT(),Staging_ID_ACT(),reinterpret_cast<std::string*>(&key));game_stl::Tidy(&key);
}
}
namespace leaf {
void Notify_Map_Changed_ACT(void*,U8 notify) {
    if(!*reimpl::at<U8>(0x140a60db0)||*reimpl::at<U8>(0x140a60db1))return;
    Refresh_Game_Options_Display_ACT(4,0);
    if(!notify||*reimpl::at<U8>(0x140a60db1))return;
    void* lobby=static_cast<void*>(engine::steam::Get_Lobby());
    reimpl::original<void(*)(void*)>(0x14006de30)(lobby);Enable_Start_ACT();Clear_Global_Flag_SB();
    // Rule 15: only residual RAX, including the void tail call.
}
REIMPL_REPLACE(0x14002b0e0,leaf::Notify_Map_Changed_ACT);
void Enter_Steam_Staging_ACT(void* self) {
    auto* lobby=static_cast<Lobby_ACT*>(self);
    auto* context=engine::steam::Context_Call<Steam_Context_ACT*(*)(void*)>();
    std::uint64_t storage[4];
    // Signature from call site 0x140073622: RCX=Steam user, RDX=out home storage; RAX is a pointer.
    auto* id=(*static_cast<std::uint64_t*(***)(void*,void*)>(context->User))[2](context->User,storage);
    Add_Steam_Lobby_Player_VY(self,*id);
    Initialize_Internet_Staging_ACT(lobby->Host,lobby->Mode);lobby->State=7;
    W map;Construct_Wide_From_UTF8_BP(&map,reinterpret_cast<std::string*>(&lobby->Map_Name));
    Notify_Map_Changed_ACT(&map,1);game_stl::Tidy(&map); // Rule 15.
}
REIMPL_REPLACE(0x140073600,leaf::Enter_Steam_Staging_ACT);
void Apply_LAN_Options_ACT(const void* options,U8 force) {
    if(!options)return;
    if(foundation::Compare_Byte_Spans(options,reimpl::at<void>(0x140a622b8),0x24)==0 && !force)return;
    S key;Allocated_Text_ACT(key,0x140815208,25);
    Named_Control_Slot11_RA(GUI_ACT(),*reimpl::at<I32>(0x140a11750),reinterpret_cast<std::string*>(&key));game_stl::Tidy(&key);
    // The assembly copies 16, 16, then 4 bytes (the last dword includes option bits).
    auto* source=static_cast<const Options_ACT*>(options);auto* target=reimpl::at<Options_ACT>(0x140a622b8);
    std::memcpy(target->Words,source->Words,16);std::memcpy(target->Words+4,source->Words+4,16);target->Words[8]=source->Words[8];
    Refresh_Game_Options_Display_ACT(1,0);
    void* profile=Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0));
    Update_Local_Profile_UP(engine::net::Broadcaster_Field<void>(0x0),profile,0);Clear_Global_Flag_SB(); // Rule 15.
}
REIMPL_REPLACE(0x1400b9b30,leaf::Apply_LAN_Options_ACT);
void Enter_LAN_Staging_ACT(void* self) {
    auto* lobby=static_cast<Lobby_ACT*>(self);
    Close_Connection_Dialog_By_Kind(lobby->Host?2:3);
    auto* connection=reimpl::original<Connection_ACT*(*)()>(0x14007bfb0)();
    if(connection->Active)reimpl::original<void(*)(void*)>(0x1400261e0)(reimpl::original<void*(*)()>(0x14007bfb0)());
    Initialize_Internet_Staging_ACT(lobby->Host,lobby->Mode);lobby->State=7;
    W map;Construct_Wide_From_UTF8_BP(&map,reinterpret_cast<std::string*>(&lobby->Map_Name));Notify_Map_Changed_ACT(&map,1);
    if(!lobby->Host) {
        Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
        auto* wide=static_cast<W*>(Encode_Enabled_Hex_Records_UR(&engine::saves::Metadata()));
        S encoded;Construct_Utf8_From_Wide_BV(&encoded,wide->c_str());
        if(encoded.Size) {
            Debug_Printf("%s -- Broadcasting LAN SaveGame List [%s]\012",reimpl::at<const char>(0x140804058),encoded.c_str());
            Send_Steam_Chat_UU(self,9,0,&encoded);
        }
        game_stl::Tidy(&encoded);
    }
    game_stl::Tidy(&map); // Rule 15.
}
REIMPL_REPLACE(0x140072fe0,leaf::Enter_LAN_Staging_ACT);
void Apply_Internet_Options_ACT(I32 credits,I32 timer,U8 flags,I32 win,I32 start_tech,I32 max_tech,I32 autoresolve) {
    if(*reimpl::at<U8>(0x140a60db1))return;
    bool changed=false;
    if((*reimpl::at<I32>(0x1409cf0bc)==1 || (credits>=*engine::config::Game_Constants_Field<I32,0x1172c>()&&credits<=*engine::config::Game_Constants_Field<I32,0x11730>())) && *reimpl::at<I32>(0x140a622b8)!=credits) {
        *reimpl::at<I32>(0x140a622b8)=credits;changed=true;
    }
    if((timer==0 || static_cast<U32>(timer)-10<=240) && *reimpl::at<I32>(0x140a622c8)!=timer) {*reimpl::at<I32>(0x140a622c8)=timer;changed=true;}
    if(*reimpl::at<I32>(0x140a622bc)!=start_tech) {*reimpl::at<I32>(0x140a622bc)=start_tech;changed=true;}
    if(*reimpl::at<I32>(0x140a622c0)!=max_tech) {*reimpl::at<I32>(0x140a622c0)=max_tech;changed=true;}
    if(*reimpl::at<I32>(0x140a622c4)!=autoresolve) {*reimpl::at<I32>(0x140a622c4)=autoresolve;changed=true;}
    if(*reimpl::at<U8>(0x140a622d8)!=flags) {*reimpl::at<U8>(0x140a622d8)=flags;changed=true;}
    if(*reimpl::at<I32>(0x140a622cc)!=win) {*reimpl::at<I32>(0x140a622cc)=win;changed=true;}
    if(!changed)return;
    if(*reimpl::at<U8>(0x140a60db0))Refresh_Game_Options_Display_ACT(4,0);
    void* lobby=static_cast<void*>(engine::steam::Get_Lobby());reimpl::original<void(*)(void*)>(0x14006de30)(lobby);
    Enable_Start_ACT();Clear_Global_Flag_SB(); // Rule 15.
}
REIMPL_REPLACE(0x14002b1f0,leaf::Apply_Internet_Options_ACT);
}

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
namespace {
struct Save_Seed_ACT { U32 CRC,Frame,Player,Required; };
static_assert(sizeof(Save_Seed_ACT)==16);
// InternetPlayerStruct, constructed inline at 1400774f0..140077693.
struct Internet_Player_ACT {
    U8 Pad0[0x68];std::uint64_t Steam_ID;
    std::uint64_t IDs[4];U8 Pad90[0x30];
    U8 Ready,Padc1[2],Local,Host;U8 Padc5[0x7b];
    game_stl::Vector<Save_Seed_ACT> Saves;U8 Pad158[0x80];
};
static_assert(offsetof(Internet_Player_ACT,Steam_ID)==0x68);
static_assert(offsetof(Internet_Player_ACT,IDs)==0x70);
static_assert(offsetof(Internet_Player_ACT,Ready)==0xc0);
static_assert(offsetof(Internet_Player_ACT,Local)==0xc3);
static_assert(offsetof(Internet_Player_ACT,Host)==0xc4);
static_assert(offsetof(Internet_Player_ACT,Saves)==0x140);
static_assert(sizeof(Internet_Player_ACT)==0x1d8);
struct Workshop_Mod_ACT { S Path;U8 Pad20[0x20];std::uint64_t ID;U8 Pad48[0x18]; };
static_assert(offsetof(Workshop_Mod_ACT,Path)==0);
static_assert(offsetof(Workshop_Mod_ACT,ID)==0x40);
static_assert(sizeof(Workshop_Mod_ACT)==0x60);
struct Lobby_State_ACT {
    U8 Pad0[0x160];std::uint64_t Lobby_ID;U8 Pad168[0x68];S Map;
    U8 Pad1f0[0x20];I32 Mode;U8 Pad214[0x14];I32 Selected_Save;U8 Pad22c[4];Options_ACT Options;
    I32 State;U8 Pad258[0x60];game_stl::Vector<Internet_Player_ACT> Ready_Players,Players;
    U8 Pad2e8[0x40];game_stl::Vector<Workshop_Mod_ACT> Mods;
    I32 Save_Index;U8 Host,Pad345,Publish,Refresh,Pad348,Mods_Ready;
};
static_assert(offsetof(Lobby_State_ACT,Lobby_ID)==0x160);
static_assert(offsetof(Lobby_State_ACT,Map)==0x1d0);
static_assert(offsetof(Lobby_State_ACT,Mode)==0x210);
static_assert(offsetof(Lobby_State_ACT,Selected_Save)==0x228);
static_assert(offsetof(Lobby_State_ACT,Options)==0x230);
static_assert(offsetof(Lobby_State_ACT,State)==0x254);
static_assert(offsetof(Lobby_State_ACT,Ready_Players)==0x2b8);
static_assert(offsetof(Lobby_State_ACT,Players)==0x2d0);
static_assert(offsetof(Lobby_State_ACT,Mods)==0x328);
static_assert(offsetof(Lobby_State_ACT,Save_Index)==0x340);
static_assert(offsetof(Lobby_State_ACT,Host)==0x344);
static_assert(offsetof(Lobby_State_ACT,Publish)==0x346);
static_assert(offsetof(Lobby_State_ACT,Refresh)==0x347);
static_assert(offsetof(Lobby_State_ACT,Mods_Ready)==0x349);
void* Friend_Manager_ACT() { return engine::steam::Get_Connection(); }
}
namespace leaf {
void Refresh_Steam_Staging_ACT(void* self) {
    auto* lobby=static_cast<Lobby_State_ACT*>(self);if(lobby->Host)return;
    S old_map;Copy_String_Construct(&old_map,&lobby->Map);
    I32 old_save=lobby->Selected_Save,old_mode=lobby->Mode;
    Options_ACT old_options;std::memcpy(&old_options,&lobby->Options,sizeof(old_options));
    Read_Lobby_Info_TF(self,lobby->Lobby_ID,&lobby->Lobby_ID);Read_Lobby_Options_TP(self,lobby->Lobby_ID,&lobby->Options);
    reimpl::original<void(*)(void*)>(0x14007ccf0)(&lobby->Players);
    reimpl::original<void(*)(void*)>(0x14007ccf0)(&lobby->Ready_Players);
    for(U32 i=0;i<9;++i) {
        Internet_Player_ACT player;
        // The original inlines precisely the recovered constructor/destructor;
        // their calls and initial field values agree, including the padding left untouched.
        Construct_Internet_Player_UB(&player);
        if(Load_Steam_Player_Lobby_Data_UE(self,lobby->Lobby_ID,i,&player)) {
            auto* context=engine::steam::Context_Call<Steam_Context_ACT*(*)(void*)>();
            std::uint64_t out;
            // Signature from call site 0x1400776c2: RCX=Steam user, RDX=8-byte output; RAX=output pointer.
            auto* id=(*static_cast<std::uint64_t*(***)(void*,void*)>(context->User))[2](context->User,&out);
            player.Local=static_cast<U8>(player.Steam_ID==*id);
            for(auto& value:player.IDs)value=player.Steam_ID;
            void* manager=Friend_Manager_ACT();reimpl::original<void(*)(void*,std::uint64_t)>(0x14006a210)(manager,player.Steam_ID);
            auto& list=player.Ready?lobby->Ready_Players:lobby->Players;
            if(list.Last!=list.End){Copy_Internet_Player_UP(list.Last,&player);++list.Last;}
            else Insert_Internet_Player_UX(&list,list.Last,&player);
        }
        Destroy_Internet_Player_KO(&player);
    }
    // Preserve the original string allocation separately: its stack slot is
    // overwritten with a newly constructed wide string on the changed-map path.
    const auto old_capacity=old_map.Capacity;char* old_allocation=old_map.Pointer;
    if(old_map.Size!=lobby->Map.Size || foundation::Compare_Byte_Spans(old_map.c_str(),lobby->Map.c_str(),old_map.Size)!=0) {
        W wide;Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<std::string*>(&lobby->Map));Notify_Map_Changed_ACT(&wide,1);game_stl::Tidy(&wide);
    }
    if(old_mode!=lobby->Mode)*reimpl::at<I32>(0x1409cf0bc)=lobby->Mode;
    I32 selected=lobby->Selected_Save;
    if(old_save!=selected) {
        if(!lobby->Host) {
            lobby->Save_Index=-1;
            if(selected!=-1) {
                Internet_Player_ACT *host=nullptr,*local=nullptr;
                const auto count=lobby->Players.size();
                for(std::uint64_t i=0;i<count;++i) {
                    auto* player=&lobby->Players.First[i];if(player->Host)host=player;if(player->Local)local=player;
                }
                if(host&&local&&static_cast<I32>(host->Saves.size())>selected) {
                    auto& seed=host->Saves.First[selected];
                    lobby->Save_Index=reimpl::original<I32(*)(void*,U32,U32)>(0x140055600)(&engine::saves::Metadata(),seed.CRC,seed.Frame);
                }
            }
        }
        Set_Load_Game_Title_UZ(lobby->Save_Index);
    }
    if(foundation::Compare_Byte_Spans(&lobby->Options,&old_options,0x24)!=0) {
        auto* option=lobby->Options.Words;
        Apply_Internet_Options_ACT(static_cast<I32>(option[0]),static_cast<I32>(option[4]),static_cast<U8>(option[8]),static_cast<I32>(option[5]),static_cast<I32>(option[1]),static_cast<I32>(option[2]),static_cast<I32>(option[3]));
    }
    if(old_capacity>=16)game_stl::Deallocate_Bytes(old_allocation,old_capacity+1); // Rule 15.
}
REIMPL_REPLACE(0x140077410,leaf::Refresh_Steam_Staging_ACT);
void Update_Steam_Lobby_ACT(void* self) {
    auto* lobby=static_cast<Lobby_State_ACT*>(self);Refresh_Steam_Persona_CW(self);
    if(lobby->Refresh){Refresh_Steam_Staging_ACT(self);lobby->Refresh=0;}
    switch(lobby->State) {
        case 2:Reset_Lobby_Connection_YJ(self);break;
        case 4:Enter_Steam_Staging_ACT(self);break;
        case 6:Enter_LAN_Staging_ACT(self);break;
        default:break;
    }
    if(lobby->Publish){Publish_Steam_Lobby_Options_UK(self);lobby->Publish=0;}
    // Rule 15: all return paths have residual RAX.
}
REIMPL_REPLACE(0x14006d1d0,leaf::Update_Steam_Lobby_ACT);
void Add_Workshop_Shader_Paths_ACT(void* self,const void* identifier) {
    if(!engine::steam::Shared_Identity().Enabled||!engine::steam::Shared_Identity().Id)return;
    const auto* text=static_cast<const game_stl::String*>(identifier);std::uint64_t id=0;
    if(foundation::scanning::Narrow_Secure(text->c_str(),"%lld",&id)!=1)return;
    auto* lobby=static_cast<engine::steam::Lobby*>(self);
    const auto started=GetTickCount64();
    while(!lobby->Workshop_Complete){
        if(GetTickCount64()-started>30000) {
            std::fputs("Steam Workshop query timed out.\n",stderr);
            return;
        }
        engine::steam::Callbacks().Run();Update_Steam_Lobby_ACT(self);Sleep(5);
        engine::steam::Callbacks().Run();Update_Steam_Lobby_ACT(self);
    }
    for(auto* mod=lobby->Workshop.First;mod!=lobby->Workshop.Last;++mod){
        if(mod->Id!=id)continue;
        const std::string root(mod->Path.c_str(),mod->Path.Size);
        FileClass::Add_Priority_Data_Root(root);
        if (engine::development::Background() && engine::development::Environment("EAW_FORK_CAMPAIGN_COHORT")=="1")
            std::fprintf(stderr,"Fork campaign Workshop root: id=%llu\n",static_cast<unsigned long long>(id));
        engine::graphics::Add_Effect_Search_Path((root+"DATA\\ART\\SHADERS\\").c_str());
        engine::graphics::Add_Effect_Search_Path((root+"DATA\\ART\\SHADERS\\TERRAIN\\").c_str());return;
    }
}
REIMPL_REPLACE(0x140072210,leaf::Add_Workshop_Shader_Paths_ACT);
}

#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
namespace {
struct Dialog_Event_ACT { I32 Kind;U8 Pad4[4];S Name;U8 Checked;U8 Pad29[3];I32 Key; };
static_assert(offsetof(Dialog_Event_ACT,Kind)==0);
static_assert(offsetof(Dialog_Event_ACT,Name)==8);
static_assert(offsetof(Dialog_Event_ACT,Checked)==0x28);
static_assert(offsetof(Dialog_Event_ACT,Key)==0x2c);
// Current game mode; offsets read at 14008e4e2/4f4 and 14008e7e9.
struct Game_Mode_ACT {
    void** Vtable;U8 Pad8[8];I32 Frame;U8 Pad14[4];void* Objects;void* Registry;
    void* Campaign;U8 Pad30[0x40];S Map;U8 Pad90[8];U8 Active,Tactical_Paused,Audio,Pad9b;I32 Trigger;U8 Story[8];
};
static_assert(offsetof(Game_Mode_ACT,Vtable)==0);
static_assert(offsetof(Game_Mode_ACT,Frame)==0x10);
static_assert(offsetof(Game_Mode_ACT,Campaign)==0x28);
static_assert(offsetof(Game_Mode_ACT,Trigger)==0x9c);
static_assert(offsetof(Game_Mode_ACT,Story)==0xa0);
static_assert(offsetof(Game_Mode_ACT,Objects)==0x18);
static_assert(offsetof(Game_Mode_ACT,Registry)==0x20);
static_assert(offsetof(Game_Mode_ACT,Map)==0x70);
static_assert(offsetof(Game_Mode_ACT,Active)==0x98);
// Tactical slot 9 (0x1403b8940), used by Increment_Unpaused_Mode_Counter_LY.
// The manager's galactic pause count can stay nonzero throughout a battle.
static_assert(offsetof(Game_Mode_ACT,Tactical_Paused)==0x99);
static_assert(offsetof(Game_Mode_ACT,Audio)==0x9a);
// LoadingThreadClass (RTTI 140805140); local spans rbp-49 through rbp+26.
using Loading_Thread_ACT=engine::threading::Battle_Load_Thread;
Game_Mode_ACT* Current_Mode_ACT(){return *engine::modes::Manager_Field<Game_Mode_ACT*,0x38>();}
void Trace_Tactical_Load_ACT(const char* phase){
    engine::verbose::Log("battle", "%s", phase);
    if(!engine::development::Background()||(engine::development::Environment("EAW_FORK_SPACE_TACTICAL")!="1"&&engine::development::Environment("EAW_FORK_LAND_TACTICAL")!="1"))return;
    auto label=[](void* object){
        if(!object)return "null";
        auto* table=*static_cast<void***>(object);
        if(table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data())return "Land";
        if(table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data())return "Space";
        if(table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())return "Galactic";
        return "other";
    };
    auto* current=Current_Mode_ACT();auto** modes=*engine::modes::Manager_Field<void**,0x48>();
    const auto count=*engine::modes::Manager_Field<I32,0x50>();
    auto& load=engine::ui::Battle_Load();
    std::fprintf(stderr,"Fork tactical load state: phase=%s current=%p mode=%s count=%d loading=%u ready=%u dialog=%d input=%u pause=%u map=%s\n",phase,current,label(current),count,unsigned(engine::ui::Dialog_Activity().Battle_Load),unsigned(load.Ready),load.Dialog,unsigned(engine::application::Current().Input_Enabled),unsigned(*engine::simulation::Synchronizer_Field<U8,0x34>()),load.Map.c_str());
    if(modes&&count>=0&&count<=16)for(I32 i=0;i<count;++i)std::fprintf(stderr,"Fork tactical mode entry: phase=%s index=%d pointer=%p mode=%s current=%u\n",phase,i,modes[i],label(modes[i]),unsigned(modes[i]==current));
    std::fflush(stderr);
}
void Cancel_Mode_ACT(Game_Mode_ACT* mode) {
    // Signature from call sites 14008df69, 14008e6d6, 14008e7fd:
    // RCX=mode, no other defined argument; slot 8, return ignored.
    if(mode)reinterpret_cast<void(*)(void*)>(mode->Vtable[8])(mode);
}
U32 Loading_Time_ACT(){return engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();}
bool Network_Load_ACT(I32 kind){return (static_cast<U32>(kind)-1U&0xfffffffcU)==0 && kind!=3;}
void Publish_Load_Complete_ACT() {
    const I32 kind=*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Mode);
    if(!*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map)&&!Network_Load_ACT(kind)) {
        float progress=*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max)-*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base);
        progress+=*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base);*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress)=progress;
    }else {
        *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Targets)=1.0f;
        if(Network_Load_ACT(kind))leaf::Send_Load_Progress_SM(1.0f);
    }
}
}
namespace leaf {
void Process_Loading_Event_ACT(void* event) {
    auto* message=static_cast<Dialog_Event_ACT*>(event);
    if(!Back_Entry_Has_Id(GUI_ACT(),*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Dialog)))return;
    if(message->Kind==0 || (message->Kind==14&&(message->Key==32||message->Key==13))) {
        Cancel_Mode_ACT(Current_Mode_ACT());*engine::simulation::Synchronizer_Field<U8,0x34>()=0;Close_Active_Object_Dialog_CW();return;
    }
    if(message->Kind==1) {
        if(message->Name.Size!=16||std::memcmp(message->Name.c_str(),"IDC_BEGIN_BUTTON",16))return;
        auto* mode=Current_Mode_ACT();
        if(*engine::ui::Modal_Field<U8,0x10>()) {
            Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Cache_Audio_Channel_Gain(audio::Primary_Audio_Field<void,0x0>(),0);
            Set_Audio_Volume_Ramp_BZ(audio::Primary_Audio_Field<void,0x0>(),0,0.0f,0.0f);if(mode)mode->Audio=0;
        }
        Cancel_Mode_ACT(mode);*engine::simulation::Synchronizer_Field<U8,0x34>()=0;Close_Active_Object_Dialog_CW();return;
    }
    if(message->Kind!=12||!*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Ready))return;
    engine::graphics::frames::End_Generation("battle_load");
    engine::maps::Load_Progress_Scope loadProgress(&leaf::Set_Load_Progress_LK);engine::application::Current().Input_Enabled=0;
    audio::Service_With_Preferences(*audio::Audio_Constants_Field<I32,0x1d0>(),*audio::Audio_Constants_Field<I32,0x1d4>());
    if(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Object)) {
        auto* mode=Current_Mode_ACT();I32 kind=*engine::modes::Manager_Field<I32,0x1c>();
        // Signature from call site 14008e01e: RCX=current mode; slot 28, EAX read.
        if(mode)kind=reinterpret_cast<I32(*)(void*)>(mode->Vtable[28])(mode);
        if(!kind)reimpl::original<void(*)()>(0x14007fa80)();
    }
    const char* map=engine::ui::Battle_Load_Field<S>(engine::ui::Battle_Load().Map)->c_str();
    const auto extra=*engine::ui::Battle_Load_Field<std::uint64_t>(engine::ui::Battle_Load().Context);const auto flag=*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map);
    const auto first=*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Value),second=*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Kind),kind=*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Mode);
    void* reference=*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Object);
    Loading_Thread_ACT thread;Construct_Thread_PF(&thread,"LoadThread");
    engine::threading::Install_Battle_Load_Thread_Table(&thread);thread.Reference=nullptr;
    thread.Map.Pointer=nullptr;thread.Map.Size=0;thread.Map.Capacity=15;
    if(reference) {
        thread.Reference=reference;
        // Signature from call site 14008e0af: RCX=reference; slot 0 AddRef, return ignored.
        (*static_cast<void(***)(void*)>(reference))[0](reference);
    }
    thread.First=first;thread.Second=second;thread.Flag=flag;
    Assign_String_TA(&thread.Map,map,std::strlen(map));thread.Kind=kind;thread.Extra=extra;
    S key;game_stl::Construct_Empty(&key);Assign_String_TA(&key,"IDC_BEGIN_BUTTON",16);
    Set_Gadget_Visible_NY(GUI_ACT(),*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&key),0);game_stl::Tidy(&key);
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress)=*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base);*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress)=0;
    *engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Ready)=1;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Targets),0,16);*engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Smoothed[8])=0;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Targets[4]),0,16);*engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Targets[8])=0;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Smoothed),0,16);std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Smoothed[4]),0,16);
    // Native map loading mutates renderer-owned UI/GPU resources. Present the
    // genuine loading dialog, then execute the same loader on its owner thread.
    // A load exception propagates before completion UI or map publication.
    Pump_Loading_Progress_AAG();
    Trace_Tactical_Load_ACT("BeforeBody");
    engine::threading::Run_Battle_Load_On_Render_Thread(&thread);
    Trace_Tactical_Load_ACT("BodyReturned");
    const U32 start=Loading_Time_ACT();U32 last_message=0,last_received=start;
    if(*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map)||Network_Load_ACT(*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Mode))) {
        while(Loading_Time_ACT()-start<=60000 || Loading_Time_ACT()-last_received<=45000) {
            Pump_Loading_Progress_AAG();bool complete=true;
            for(I32 i=0;i<9;++i)if(engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Players)[i]!=-1&&engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Targets)[i]!=1.0f){complete=false;break;}
            if(complete){Publish_Load_Complete_ACT();break;}
            const U32 now=Loading_Time_ACT();if(now-last_message>5000){Publish_Load_Complete_ACT();last_message=now;}
            Service_Global_Connection_Group_WB();
            // 1402c2910 overwrites EDX before reading it; saved b0a320 is not an input.
            Drain_Event_Queue_RH(events::Outgoing_Field<void>());Dispatch_Received_Events_QN(events::Scheduled_Field<void,0x0>());
            Poll_Dialog_Votes_SY(engine::modes::Global_Dialog_Votes());Poll_Steam_Callbacks(Friend_Manager_ACT());
            Update_Steam_Lobby_ACT(static_cast<void*>(engine::steam::Get_Lobby()));
            if(static_cast<U8>(Receive_Load_Progress_SM()))last_received=Loading_Time_ACT();
        }
    }
    Complete_Loading_UI_YA();Trace_Tactical_Load_ACT("UICompleteReturned");engine::graphics::Run_Render_Callbacks();Trace_Tactical_Load_ACT("CallbacksReturned");
    if(auto* mode=Current_Mode_ACT()) {
        auto* name=(engine::ui::Battle_Load().Original_Map.Size?&engine::ui::Battle_Load().Original_Map:&engine::ui::Battle_Load().Map);
        Assign_String_TA(&mode->Map,name->c_str(),std::strlen(name->c_str()));
    }
    Release_Object_List_Elements_AR(Current_Mode_ACT()->Objects);
    Batch_Registry_Objects_AAH(Current_Mode_ACT()->Registry,0);Update_Shadow_Graphics_WV(engine::modes::Manager_Field<void,0x0>());
    // Callee reads only EDX/R8D, setting ECX itself before AIL_set_preference.
    audio::Set_Service_Preferences(reinterpret_cast<std::uintptr_t>(audio::Primary_Audio_Field<void,0x0>()),*audio::Audio_Constants_Field<I32,0x1c8>(),*audio::Audio_Constants_Field<I32,0x1cc>());
    bool close=false;
    if(*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map)) {
        if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())){Start_Selected_Skirmish_ABE();close=true;}
        else Start_Recorded_Skirmish_ABC();
    }
    if(!close)close=leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
    if(!close) {
        game_stl::Construct_Empty(&key);Assign_String_TA(&key,"IDC_BEGIN_BUTTON",16);
        void* control=engine::ui::Borrow_Named_Control(GUI_ACT(),*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Dialog),&key);game_stl::Tidy(&key);
        if(!control) {
            if(!*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map)){Cancel_Mode_ACT(Current_Mode_ACT());*engine::simulation::Synchronizer_Field<U8,0x34>()=0;}
            Close_Active_Object_Dialog_CW();
        }
    }else Close_Active_Object_Dialog_CW();
    engine::threading::Install_Battle_Load_Thread_Table(&thread);loadProgress.Clear();
    if(thread.Reference) {
        // Signature from call sites 14008e58f/14008e703: RCX=reference; slot 1 Release.
        (*static_cast<void(***)(void*)>(thread.Reference))[1](thread.Reference);thread.Reference=nullptr;
    }
    game_stl::Tidy(&thread.Map);
    // Signature from call site 14008e5f1: RCX=reference; slot 1, no result consumed.
    if(thread.Reference)(*static_cast<void(***)(void*)>(thread.Reference))[1](thread.Reference);
    Reset_Thread_Vtable_RX(&thread); // Rule 15: all returns are residual RAX.
    Trace_Tactical_Load_ACT("EventReturned");
}
REIMPL_REPLACE(0x14008df00,leaf::Process_Loading_Event_ACT);
}

#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
namespace {
// Campaign configuration returned by Find_Owner_Named_Element_RV, 1400c531f.
struct Campaign_Audio_ACT { U8 Pad[0x600];void* Event; };
static_assert(offsetof(Campaign_Audio_ACT,Event)==0x600);
bool Event_Name_ACT(const Dialog_Event_ACT& event,const char* name,std::uint64_t length) {
    return event.Name.Size==length&&std::memcmp(event.Name.c_str(),name,length)==0;
}
}
namespace leaf {
void Process_Campaign_Menu_Event_ACT(void* event) {
    auto& menu = engine::ui::Campaign_Menu();
    auto* message=static_cast<Dialog_Event_ACT*>(event);
    if(!Back_Entry_Has_Id(GUI_ACT(),menu.Dialog))return;
    if(message->Kind==0) {
        reimpl::original<void(*)()>(0x1400c5200)();Initialize_Single_Player_Menu_VD();return;
    }
    if(message->Kind==1) {
        if(menu.Pending)return;
        if(Event_Name_ACT(*message,"IDC_PLAY_FACTION_A_BUTTON_BIG",29)||Event_Name_ACT(*message,"IDC_MAIN_CAMPAIGN_START",23)) {
            const std::string story(engine::ui::Story_Campaign_Name);
            menu.Pending = Lookup_Uppercase_Name_CA(engine::resources::Campaigns(), &story);
            if (!menu.Pending) return;
            const std::string cancel("IDC_CANCEL_BUTTON"), progress("IDC_LOAD_FACTION_A_PROGRESS"),
                              start("IDC_MAIN_CAMPAIGN_START");
            Invoke_Named_Control_Slot12_RD(GUI_ACT(), menu.Dialog, &cancel);
            Set_Gadget_Visible_NY(GUI_ACT(), menu.Dialog, &progress, 1);
            Invoke_Named_Control_Slot12_RD(GUI_ACT(), menu.Dialog, &start);
            *engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Dialog)=menu.Dialog;
            *engine::ui::Battle_Load_Field<const char*>(engine::ui::Battle_Load().Progress_Control)="IDC_LOAD_FACTION_A_PROGRESS";
            *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base)=0.5f;*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max)=1.0f;
            Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(),0);
            engine::ui::Set_Dialog_Enabled(GUI_ACT(),menu.Dialog,0);
        }else if(Event_Name_ACT(*message,"IDC_CANCEL_BUTTON",17)) {
            reimpl::original<void(*)()>(0x1400c5200)();Initialize_Single_Player_Menu_VD();
        }
    }else if(message->Kind==2) {
        if(!message->Checked)return;
        if(Event_Name_ACT(*message,"IDC_RADIO_EASY",14))menu.Difficulty=0;
        else if(Event_Name_ACT(*message,"IDC_RADIO_MEDIUM",16))menu.Difficulty=1;
        else if(Event_Name_ACT(*message,"IDC_RADIO_HARD",14))menu.Difficulty=2;
    }else if(message->Kind==12) {
        auto* mode=Current_Mode_ACT();
        if(menu.Pending&&(!mode||!mode->Active||*engine::modes::Manager_Field<U8,0x1e4>())) {
            if(*engine::application::Demo_Field<U8,0xc>())reimpl::original<void(*)(void*,U8)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
            engine::ui::Release_Menu_Background();
            if(leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0)) {
                Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());End_Scene_Forward_RW();Advance_Frame_Time_AAK();
            }
            if(void* config=menu.Pending) {
                auto* audio=static_cast<Campaign_Audio_ACT*>(Find_Owner_Named_Element_RV(config));
                if(audio&&audio->Event) {
                    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),audio->Event,0.0f,0,0);
                    const U32 now=Loading_Time_ACT();Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now,*engine::simulation::Synchronizer_Field<U32,0x0>(),3);
                }
            }
            *audio::Primary_Sound_Manager_Field<U8,0x80>()=0;*audio::Primary_Sound_Manager_Field<U32,0x84>()=0;
            const auto started = Initialize_Campaign_ABH(engine::modes::Manager_Field<void,0x0>(),
                engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name),
                menu.Pending, 0, menu.Difficulty, nullptr);
            if (!started) throw std::runtime_error("Story campaign initialization failed");
            if (!engine::ui::Dialog_Activity().Battle_Load) {
                // A direct galactic start completes here. No tactical loader
                // will take ownership of the progress control or close it.
                auto& load = engine::ui::Battle_Load();
                if (load.Dialog == menu.Dialog) {
                    load.Dialog = -1;
                    load.Progress_Control = nullptr;
                    load.Progress_Base = 0.0f;
                    load.Progress_Max = 1.0f;
                }
                Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(), 1);
                reimpl::original<void(*)()>(0x1400c5200)();
                return;
            }
        }
        if(engine::ui::Dialog_Activity().Battle_Load) {
            Process_Loading_Event_ACT(event);
            if(*engine::ui::Modal_Field<U8,0x10>()) {
                Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Cache_Audio_Channel_Gain(audio::Primary_Audio_Field<void,0x0>(),0);
                Set_Audio_Volume_Ramp_BZ(audio::Primary_Audio_Field<void,0x0>(),0,0.0f,0.0f);if(auto* current=Current_Mode_ACT())current->Audio=0;
            }
            Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(),1);
            menu.Pending=nullptr;
            engine::ui::Set_Dialog_Enabled(GUI_ACT(),menu.Dialog,1);
            engine::ui::Menu_Dialogs().Main_Campaign=0;
        }
    }
    // Registered as the dialog callback by 0x1400c4dbf..0x1400c4e0f.
    // Rule 15: the callback returns only residual RAX on every path.
}
REIMPL_REPLACE(0x1400c5250,leaf::Process_Campaign_Menu_Event_ACT);
}

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"


#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_aby/leaf_api_aby.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_acq/leaf_api_acq.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_abu/leaf_api_abu.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_acn/leaf_api_acn.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_abv/leaf_api_abv.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/profile/registry_profile.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstdio>
namespace {
struct Listener_Vector_ACT {float X,Y,Z;U8 Padding[4];};
static_assert(offsetof(Listener_Vector_ACT,X)==0);
static_assert(offsetof(Listener_Vector_ACT,Y)==4);
static_assert(offsetof(Listener_Vector_ACT,Z)==8);
static_assert(sizeof(Listener_Vector_ACT)==16);
void* Cursor_ACT(){return engine::input::Get_Cursor_Manager();}
bool Skirmish_Mode_ACT(){return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());}
Game_Mode_ACT* Local_Mode_ACT(I32 submode) {
    const auto kind = *engine::modes::Manager_Field<I32,0x18>();
    if ((kind != 0 && kind != 3) || *engine::modes::Manager_Field<I32,0x1c>() != submode ||
        *engine::simulation::Synchronizer_Field<U8,0xb0b0>() ||
        *engine::simulation::Synchronizer_Field<U8,0x34>() ||
        *engine::simulation::Synchronizer_Field<U8,0x35>() ||
        engine::ui::Dialog_Activity().Battle_Load || engine::ui::Dialog_Activity().Battle_End ||
        *engine::video::Field<U8,0x140b3069b>() || engine::video::Frame_Capture().Continuous ||
        engine::video::Frame_Capture().Request) return nullptr;
    return Current_Mode_ACT();
}
Game_Mode_ACT* Local_Space_Battle_ACT() { return Local_Mode_ACT(2); }
// Retry only the local fixed-step admission that was waiting for time.
// All native services and input dispatch have already run on this pump.
struct Local_Admission_ACT {
    Game_Mode_ACT* mode=nullptr;
    unsigned long long epoch=0,generation=0;
    U32 boundary=0;
    I32 kind=0;
    U8 input=0,active=0,media_paused=0;
    bool galactic=false;
    void Observe(Game_Mode_ACT* owner,bool galaxy) noexcept {
        galactic=galaxy;
        mode=owner;
        epoch=engine::graphics::rigid::epoch;
        generation=engine::graphics::frames::Device_Generation();
        boundary=*engine::simulation::Synchronizer_Field<U32,0x50>();
        kind=*engine::modes::Manager_Field<I32,0x18>();
        const auto& app=engine::application::Current();
        input=app.Input_Enabled;
        active=app.Active;
        media_paused=app.Focus_Paused;
    }
    const char* Blocked(U32 frame,const engine::timing::Campaign_Clock& timeline) const {
        using namespace engine;
        const auto& app=application::Current();
        if (app.Quit || !app.UI_Ready || app.Input_Enabled!=input) return "input";
        // Focus_Paused belongs to the audio/movie activation handler.
        // A change requires servicing the window. The mode and SL own
        // simulation pause, including on a stable background pump.
        if (app.Active!=active || app.Focus_Paused!=media_paused) return "activation";
        if (app.Reload_Request_Ticks) return "reload";
        if (timeline.observed!=timing::load_sequence || graphics::rigid::epoch!=epoch ||
            graphics::frames::Device_Generation()!=generation || !graphics::frames::Enabled())
            return "generation";
        if (!mode || kind!=*modes::Manager_Field<I32,0x18>()) return "mode";
        if (galactic) {
            // The galactic pause query is a native mode method. Never
            // interpret a galaxy as a tactical object or reuse its world.
            if (ui::Deferred_Dialog().Active) return "dialog";
            if (!leaf::Can_Draw_Galaxy_ACT(mode,generation)) return "galactic_change";
        } else if (Local_Space_Battle_ACT()!=mode ||
            mode->Vtable!=modes::Native_Mode_Table(modes::Mode_Kind::Space).data()) return "mode";
        if ((!galactic && mode->Tactical_Paused) || *simulation::Synchronizer_Field<U8,0x37>() ||
            *simulation::Synchronizer_Field<U8,0xb0b5>() || *simulation::Synchronizer_Field<U8,0xb0b1>() ||
            *simulation::Synchronizer_Field<U8,0xb0b2>() || *simulation::Synchronizer_Field<U8,0xb0b3>())
            return "pacing";
        if (*simulation::Synchronizer_Field<U32,0x0>()!=frame ||
            *simulation::Synchronizer_Field<U32,0x50>()!=boundary) return "clock";
        if (ui::Dialog_Activity().Disconnect ||
            (*modes::Manager_Field<U8,0x1e4>() && *ui::Primary_GUI_Field<std::uint64_t,0x98>()) ||
            ui::Splash_Control().Requested || ui::Splash_Control().Create_After_Frame) return "dialog";
        if (*video::Field<void*,0x140b30690>() && !leaf::Recordable_Bar_Loop_WL(ui::Peek_Command_Bar(),false))
            return "movie";
        const auto clear=[](const events::Event_Queue* q) { return q && !q->Count && !q->First && !q->Last; };
        if (!clear(events::Outgoing_Field<events::Event_Queue>())) return "outgoing";
        if (!clear(events::Scheduled_Field<events::Event_Queue,0>())) return "scheduled";
        if (*events::Scheduled_Field<U8,0xbc>()) return "suppressed";
        if (*events::Scheduled_Field<U8,0xbd>()) return "recording";
        if (*events::Scheduled_Field<U8,0xbe>()) return "replaying";
        if (HIWORD(GetQueueStatus(QS_ALLINPUT))) return "messages";
        return nullptr;
    }
};
// Sky is a distinct simple scene with no RTS cull-tree requirement. Only
// inspect memberships here. QS still applies the current view, lights and
// depth range on every visit. It cannot reuse the main world's source pin.
struct Sky_Observer_ACT {
    engine::graphics::tick_transforms::Tick& tick;
    unsigned roots=0,skipped=0,dirty=0,callbacks=0,unknown=0;
    void Child(const float* rows,const void* parent,std::uint64_t root,int bone) noexcept {
        if (engine::graphics::tick_transforms::Sky_Key(rows,parent)) tick.Child(rows,parent,root,bone);
        else ++skipped;
    }
    const char* Capture(const Game_Mode_ACT* mode,const void* main_layer,unsigned frame,
                        engine::graphics::frames::Sky_Writer& assets,unsigned pose_batches) noexcept {
        using namespace engine::graphics;
        void* wrapper=nullptr;
        std::memcpy(&wrapper,reinterpret_cast<const std::byte*>(mode)+0x320,sizeof wrapper);
        auto* layer=Live_Simple_Layer(wrapper);
        if (!layer || layer==main_layer) return "layer";
        const auto& scene=*static_cast<const Scene*>(layer);
        const auto& members=*static_cast<const Simple_Scene_Members*>(layer);
        if (scene.Terrain || members.Debug_Camera || !members.Submit) return "state";
        const auto& list=members.Renderables;
        constexpr unsigned limit=128;
        const Renderable* items[limit];
        if (!list.Count || list.Count>limit) return "count";
        auto* node=list.Sentinel.RingNext;
        unsigned needed=list.Count;
        for (unsigned i=0;i<list.Count;++i,node=node->RingNext) {
            if (!node || node==&list.Sentinel || node->Owner!=&list ||
                reinterpret_cast<std::uintptr_t>(node->Reserved18)<=0x10) return "membership";
            const auto* member=static_cast<const MultiLinkedListMember*>(node->Reserved18);
            const auto* object=static_cast<const Renderable*>(member);
            if (object->Parent!=layer) return "parent";
            for (unsigned j=0;j<i;++j) if (items[j]==object) return "duplicate";
            items[i]=object;
            if (tick_attachments::Known(object) && !(object->Flags[0]&0x20)) {
                const auto count=tick_attachments::Count(static_cast<const Hierarchy_Model*>(object)->Children);
                if (count<=tick_attachments::child_limit) needed+=unsigned(count);
            }
        }
        if (node!=&list.Sentinel) return "membership";
        if (!tick.Begin_Sky(layer,motion::Scene_Birth(scene.Transform),needed)) return "capacity";
        tick_transforms::journal->background.Capture(layer,motion::Scene_Birth(scene.Transform),
                                                    Membership_Revision(layer),members.Light);
        assets.Begin(visibility::ticks.prior_sky,
                     {reinterpret_cast<std::uintptr_t>(layer),rigid::epoch,Membership_Revision(layer),
                      motion::Scene_Birth(scene.Transform)},frame);
        // Sample only numeric attachment provenance. No model name,
        // pointer or callback crosses the publication boundary.
        static thread_local unsigned samples=0;
        const bool trace=samples<3 || !(frame%512);
        if (samples<3) ++samples;
        for (unsigned i=0;i<list.Count;++i) {
            const auto* object=items[i];
            if (!tick_transforms::Sky_Key(object->Transform,layer)) { ++skipped; continue; }
            const auto root=tick.Root(object->Transform,layer);
            if (!root) { ++skipped; continue; }
            ++roots;
            if (!tick_attachments::Known(object)) { ++unknown; continue; }
            const auto& model=*static_cast<const Hierarchy_Model*>(object);
            assets.Observe(model);
            if (!model.Before_Render || model.Before_Render==&leaf::Update_Render_Color_Callback_VV)
                sky_links::Publish(model,root);
            if (trace) {
                const auto* s=model.Skeleton;
                const auto n=tick_attachments::Count(model.Children);
                const auto flags=s ? tick_attachments::Count(s->Flags) : 0;
                for (unsigned j=0;j<n && j<32;++j) {
                    const auto& link=model.Children.First[j];
                    const auto* child=link.Object;
                    if (!child) continue;
                    std::fprintf(stderr,"Fork sky link sync=%u root=%llu ordinal=%u bone=%d flags=%u bones=%d mode=%u clips=%u animation=%u dirty=%u relative=%u child=%u attached=%u callback=%u\n",
                        frame,static_cast<unsigned long long>(root),j,link.Bone,
                        unsigned(link.Bone)<flags ? unsigned(s->Flags.First[link.Bone]) : 256u,
                        s ? s->Count : 0,model.Mode,unsigned(!!model.ClipA)+2u*!!model.ClipB,
                        unsigned(s && s->Animation),unsigned(!!(model.Flags[0]&0x20)),unsigned(model.Flags[1]),
                        unsigned(child->Flags[1]),unsigned(child->Parent==&model),
                        !model.Before_Render ? 0u : model.Before_Render==&leaf::Update_Render_Color_Callback_VV ? 1u : 2u);
                }
            }
            if (model.Flags[0]&0x20) {
                ++dirty;
                // Model capture interns a clip and child keys. Optional
                // additions must not invalidate the finished RTS rows.
                if (!pose_batches) continue;
                const auto count=tick_attachments::Count(model.Children);
                bool valid=count<=tick_attachments::child_limit &&
                    (!model.ClipA || tick_transforms::Sky_Key(model.ClipA,&model));
                for (unsigned j=0;valid && j<count;++j) {
                    const auto* child=model.Children.First[j].Object;
                    if (child && !tick_transforms::Sky_Key(child->Transform,&model)) valid=false;
                }
                if (valid) engine::animation::poses::publication.Capture_Model(root,model,true);
                continue;
            }
            // The stock color callback still runs before collection. No
            // child is accepted without matching its actual post-callback
            // transform, binding, root and scene in rigid::Scene::Capture.
            if (model.Before_Render && model.Before_Render!=&leaf::Update_Render_Color_Callback_VV) ++callbacks;
            tick_attachments::Observe(model,root,*this,&leaf::Update_Render_Color_Callback_VV);
        }
        if (tick_transforms::journal->facing.overflow)
            std::fprintf(stderr,"Fork sky limit sync=%u facing=%u\n",frame,tick_transforms::journal->facing.overflow);
        return skipped ? "pages" : "none";
    }
};
// Same native boundaries as Load_Space_Mode_ACN and Enable_Model_Cull_Trees_UR.
// No virtual calls during publication. Separate workers own the copied
// rig data and numeric cull trees. Camera motion after this tick is legal.
void Publish_Space_Visibility_ACT(Game_Mode_ACT* mode,unsigned frame,engine::graphics::tick_transforms::Tick& transforms,
                                  unsigned pose_batches) {
    using namespace engine::graphics;
    if (!mode || mode->Vtable!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data()) return;
    void* wrapper=nullptr;
    std::memcpy(&wrapper,reinterpret_cast<const std::byte*>(mode)+0x328,sizeof wrapper);
    auto* layer=Live_Rts_Layer(wrapper);
    if (!layer) return;
    const auto& scene=*static_cast<const Scene*>(layer);
    const auto& members=*static_cast<const Simple_Scene_Members*>(layer);
    const auto* a=members.Static_Tree;
    const auto* b=members.Dynamic_Tree;
    if (!scene.Camera || !a || !b || scene.Terrain || members.Debug_Camera || !members.Submit) return;
    // Root history is a simulation product. Build it even if both CPU
    // packets are busy or either spatial tree exceeds the packet budget.
    if (pose_batches) engine::animation::poses::publication.Begin(frame,pose_batches==2);
    frames::Asset_Writer assets;
    if (frames::tick_assets)
        assets.Begin(visibility::ticks.prior_assets,
                     {reinterpret_cast<std::uintptr_t>(layer),rigid::epoch,Membership_Revision(layer),
                      motion::Scene_Birth(scene.Transform)},frame);
    if (frames::tick_assets && tick_transforms::writer==&transforms)
        tick_transforms::journal->ambient.Capture(layer,motion::Scene_Birth(scene.Transform),
                                                 Membership_Revision(layer),members.Light);
    const bool collect_assets=assets.Collecting();
    const auto& sentinel=members.Renderables.Sentinel;
    for (auto* node=sentinel.RingNext;node!=&sentinel;node=node->RingNext) {
        const auto* member=static_cast<const MultiLinkedListMember*>(node->Reserved18);
        const auto* object=static_cast<const Renderable*>(member);
        if (!object || object->Parent!=layer) continue;
        const auto root=transforms.Root(object->Transform,layer);
        if (root && tick_attachments::Known(object)) {
            const auto& model=*static_cast<const Hierarchy_Model*>(object);
            if (pose_batches && (model.Flags[0]&0x20))
                engine::animation::poses::publication.Capture_Model(root,model);
            else if (pose_batches && frames::tick_assets)
                engine::animation::poses::publication.Capture_Clean(root,model);
            tick_attachments::Observe(model,root,transforms);
            if (collect_assets) assets.Observe(model);
        }
    }
    // Both catalogues finish reading their preceding generation before
    // visibility publication invalidates it. Ownership remains disjoint.
    frames::Sky_Writer background;
    Sky_Observer_ACT sky{transforms};
    const auto before=transforms.Clean_Count();
    const auto* reason=frames::tick_assets ? sky.Capture(mode,layer,frame,background,pose_batches) : nullptr;
    visibility::ticks.Publish(layer,rigid::epoch,frame,*a,a->Count,*b,b->Count,
                              *static_cast<const Camera_Geometry*>(scene.Camera),Membership_Revision(layer),
                              motion::Scene_Birth(scene.Transform));
    if (frames::tick_assets) {
        assets.Publish(visibility::ticks.assets,visibility::ticks.sequence,frame);
        background.Publish(visibility::ticks.sky);
        std::fprintf(stderr,"Fork sky tick sync=%u roots=%u children=%u skipped=%u dirty=%u callbacks=%u unknown=%u reason=%s\n",
                     frame,sky.roots,transforms.Clean_Count()-before,sky.skipped,sky.dirty,sky.callbacks,sky.unknown,reason);
    }
}
// A hover animation may outlive the entire campaign. Leave its playback
// intact until the normal score screen has accepted the result and retires
// the command bar. Story and event movies still defer the transition.
bool Campaign_Movie_Allows_Score_ACT() {
    if(!*engine::video::Field<void*,0x140b30690>())return true;
    auto* mode=Current_Mode_ACT();
    if(!mode || !mode->Campaign || !leaf::Counts_Clear_And_Flag20_Set_R(mode->Campaign) ||
       reinterpret_cast<I32(*)(void*)>(mode->Vtable[28])(mode)!=0)return false;
    const bool hint=leaf::Command_Bar_Hint_Playing_WL(engine::ui::Peek_Command_Bar());
    if(engine::development::Background() && engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1") {
        static int last=-1;
        if(last!=int(hint)) {
            const auto& playback=*engine::video::Field<engine::video::Playback_State,0x140b30688>();
            std::fprintf(stderr,"Fork score movie: frame=%d owned_hint=%d loop=%u callback=%d suspended=%u cleanup=%llu\n",
                mode->Frame,int(hint),unsigned(playback.Loop),playback.Completion!=nullptr,
                unsigned(playback.Suspend_Gameplay),static_cast<unsigned long long>(engine::video::Pending_Cleanup()));
            std::fflush(stderr);
            last=int(hint);
        }
    }
    return hint;
}
void Init_Wide_ACT(W& text,std::uintptr_t source,std::uint64_t count) {
    text.Pointer=nullptr;text.Size=0;text.Capacity=7;leaf::Assign_Wide_Text_TC(&text,reimpl::at<const wchar_t>(source),count);
}
void Show_Sync_Error_ACT() {
    if(*events::Scheduled_Field<U8,0xbe>()&&!Skirmish_Mode_ACT()) {
        W proceed,blank,stop,caption;
        Init_Wide_ACT(proceed,0x140802e90,31);Init_Wide_ACT(blank,0x1407ff7e8,0);
        Init_Wide_ACT(stop,0x140802ed0,16);Init_Wide_ACT(caption,0x140802ef8,16);
        leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x140061e30)),&caption,&stop,&blank,&proceed,nullptr,nullptr,nullptr,nullptr,0);
        game_stl::Tidy(&caption);game_stl::Tidy(&stop);game_stl::Tidy(&blank);game_stl::Tidy(&proceed);
    }else {
        W proceed,blank,stop,caption;
        Init_Wide_ACT(proceed,0x1407ff7e8,0);Init_Wide_ACT(blank,0x1407ff7e8,0);
        Init_Wide_ACT(stop,0x140802ed0,16);Init_Wide_ACT(caption,0x140802ef8,16);
        leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x140061e30)),&caption,&stop,&blank,&proceed,nullptr,nullptr,nullptr,nullptr,0);
        game_stl::Tidy(&caption);game_stl::Tidy(&stop);game_stl::Tidy(&blank);game_stl::Tidy(&proceed);
    }
    engine::simulation::Sync_Warning_Shown()=1;leaf::Dump_Sync_History_ACN(engine::simulation::Synchronizer_Field<void,0x0>());
    if(*engine::application::Startup_Field<U8 >(&engine::application::Startup().Recording_Enabled)) {
        S filename;filename.Size=13;filename.Capacity=15;std::memcpy(filename.Buffer,"oosevents.log\000",14);
        leaf::Write_Demo_Recording_TO(events::Scheduled_Field<void,0x0>(),*engine::simulation::Synchronizer_Field<U32,0x0>(),&filename);
        *engine::application::Startup_Field<U8 >(&engine::application::Startup().Recording_Enabled)=0;game_stl::Tidy(&filename);
    }
    reimpl::original<I32(*)(void*)>(0x140047860)(engine::modes::Manager_Field<void,0x0>());
}
void Release_AI_Diagnostic_ACT() {
    void* manager=engine::ai::Get_Diagnostics_Manager();
    leaf::Release_Diagnostic_Link_YB(manager);
}
}
namespace leaf {
// Resolve only on ACT, after the pre-render mode callback. Never follow a
// pointer saved in a prior snapshot, even if the mode appears unchanged.
void* Tactical_Layer_ACT() {
    using namespace engine::graphics;
    auto* mode=Local_Space_Battle_ACT();
    if (!mode || reinterpret_cast<std::uintptr_t>(mode)!=rigid::mode_key ||
        mode->Vtable!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data() ||
        mode->Tactical_Paused || *engine::simulation::Synchronizer_Field<U8,0x37>() ||
        *engine::simulation::Synchronizer_Field<U8,0xb0b5>() || engine::ui::Splash_Control().Create_After_Frame ||
        *engine::video::Field<void*,0x140b30690>()) return nullptr;
    void* wrapper=nullptr;
    std::memcpy(&wrapper,reinterpret_cast<const std::byte*>(mode)+0x328,sizeof wrapper);
    return Live_Rts_Layer(wrapper);
}
// Owner-only qualification. A mode can be replaced during input, story,
// or pre-render callbacks, including a load reusing the same address.
bool Can_Draw_Galaxy_ACT(const void* sampled,unsigned long long generation) {
    if (!sampled || !engine::graphics::frames::Enabled() ||
        generation!=engine::graphics::frames::Device_Generation() ||
        *engine::simulation::Synchronizer_Field<U8,0xb0b5>() ||
        *engine::simulation::Synchronizer_Field<U8,0x37>() ||
        *engine::simulation::Synchronizer_Field<U8,0xb0b1>() ||
        *engine::simulation::Synchronizer_Field<U8,0xb0b2>() ||
        *engine::simulation::Synchronizer_Field<U8,0xb0b3>()) return false;
    auto* mode=Local_Mode_ACT(0);
    return mode==sampled &&
        mode->Vtable==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() &&
        !reinterpret_cast<U8(*)(void*)>(mode->Vtable[9])(mode);
}
I32 Run_Game_ACT(void* instance,std::uintptr_t,const char* command_line,I32 show) {
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RunGameEntered);
    engine::application::Current().Instance=static_cast<HINSTANCE>(instance);
    char initial_class_storage[0x50];
    engine::build::Copy_Startup_Identifier(initial_class_storage);
    engine::build::Current().Ensure_Source();
    engine::development::Trace_Startup_Stage("ExecutableAccess.Begin");
    if(!Verify_Executable_Access_TU())return 0;
    engine::development::Trace_Startup_Stage("ExecutableAccess.Returned");
    engine::steam::Get_Connection();
    engine::development::Trace_Startup_Stage("SteamIdentity.Begin");
    if(!Initialize_Steam_Identity_RJ())return 0;
    engine::development::Trace_Startup_Stage("SteamIdentity.Returned");
    engine::application::Seed_Random_Streams();
    const U8 parsed=Parse_Command_Line_ACT(command_line);
    engine::restart::Apply_Selection(command_line);
    engine::application::current_title=engine::development::Background()&&
        engine::development::Environment("EAW_FORK_CONTENT_TITLE")=="eaw"
        ?engine::application::Content_Title::Base:engine::application::Content_Title::Expansion;
    if(engine::application::Base_Title()){
        std::fprintf(stderr,"Fork content title: eaw primary=local expansion=0\n");
    }else if(!*engine::application::Startup_Field<U8 >(&engine::application::Startup().Skip_Base_Search)&&!*engine::application::Startup_Field<U8 >(&engine::application::Startup().Skip_Base_Search_Alternate)) {
        auto* supplied=engine::application::Startup_Field<S >(&engine::application::Startup().Base_Path_Override);if(!static_cast<U8>(Locate_Base_Game_TJ(supplied->Size?supplied->c_str():nullptr)))return 0;
    }
    // Reused later for machine/user names and startup diagnostics.
    char directory[272],drive[320];
    if(!engine::logging::Set_Executable_Working_Directory())GetLastError();
    The_Archive_Manager()->Clear();
    auto* root=(&engine_io::Base_Game_Path());
    const auto content=engine_io::Initialize_Content(*The_Archive_Manager(),std::string(root->c_str(),root->Size));
    if(!content.Success){OutputDebugStringA("Engine content initialization failed: invalid archive manifest\n");return 0;}
    engine::graphics::units::Prepare_Folders();
    if(!localization::Initialize_Master_Text(Detect_Language_ST())){OutputDebugStringA("Engine master text initialization failed\n");return 0;}
    S font;font.Pointer=nullptr;font.Size=0;font.Capacity=15;Assign_String_TA(&font,"Arial Unicode MS",16);Append_Global_Name_TX(&font);
    S application;application.Size=11;application.Capacity=15;std::memcpy(application.Buffer,"EmpireAtWar\000",12);Append_Global_Name_TX(&application);
    void* company_key;void* game_key;void* profiles_key;
    profile_registry::Open_Key(&company_key,"Software\\Petroglyph",1,1,0);
    profile_registry::Open_Key(&game_key,"Software\\Petroglyph\\StarWars FOC",1,1,0);
    profile_registry::Open_Key(&profiles_key,"Software\\Petroglyph\\StarWars FOC\\Profiles",1,1,0);
    profile_registry::Close_Key(&profiles_key);profile_registry::Close_Key(&game_key);profile_registry::Close_Key(&company_key);
    // font/application occupy reused stack storage in the original and have no tidy here.
    if(!*engine::application::Startup_Field<U8 >(&engine::application::Startup().Multiplayer)) {
        const auto instance_result=engine::application::Acquire_Instance(engine::application::Current());
        if(instance_result!=engine::application::Instance_Result::Acquired) {
            if(instance_result==engine::application::Instance_Result::Existing) {
                HWND existing=FindWindowA(engine::application::Window_Class,engine::application::Window_Title);
                if(existing)SetForegroundWindow(existing);
            }
            return 0;
        }
    }
    const I32 language=*engine::application::Startup_Field<I32 >(&engine::application::Startup().Language);const U32 language_bit=static_cast<U32>(language)+1;
    if(language_bit>11 || ((0x9c1U>>(language_bit&31))&1)==0)localization::Current_As<I32>()=language;
    if(!parsed) {
        engine::application::Release_Instance(engine::application::Current());return 0;
    }
    DWORD length=259;(*reimpl::at<BOOL(*)(LPSTR,LPDWORD)>(reimpl::Import::ADVAPI32_GetUserNameA))(directory,&length);
    length=259;(*reimpl::at<BOOL(*)(LPSTR,LPDWORD)>(reimpl::Import::KERNEL32_GetComputerNameA))(drive,&length);
    Debug_Printf("     %s\012\012",engine::application::Window_Title);
    const auto* version = Format_Version_String_Once();
    engine::verbose::Log("startup", "version=%s", version);
    Debug_Printf("     Version : %s\012",version);
    const char* timestamp=Format_Game_Build_Timestamp_CU(0,0);const char* author=engine::build::Current().Author();const I32 number=std::bit_cast<I32>(engine::build::Current().Build());
    Debug_Printf("     Build   : %d by %s at %s\012",number,author,timestamp);
    (*reimpl::at<HRESULT(*)(LPVOID)>(reimpl::Import::ole32_CoInitialize))(nullptr);
    const wchar_t* title=engine::application::Network_Title;net::Set_Network_Friendly_Name(title);
    (*reimpl::at<HCURSOR(*)(HCURSOR)>(reimpl::Import::USER32_SetCursor))(nullptr);
    // Timer capabilities and period requests are owned by the clock service.
    engine::timing::Begin_Timer_Period(engine::timing::Minimum_Timer_Period());
    engine::lua::Reset_Script_Subsystems();profile_registry::Register_Profile(&player_profile::Global(),&player_profile::Global());
    network_profile::Register_Global();
    profile_registry::Manager().RegistryProfileClass::Load();
    if(!*engine::application::Startup_Field<U8 >(&engine::application::Startup().Window_Mode_Override))engine::application::Current().Windowed=*player_profile::Field<U8>(&PlayerProfileClass::Windowed);
    auto& launch_display=engine::application::Launch_Display();
    launch_display.Resolve(player_profile::Global(),engine::application::Current().Windowed!=0);
    const I32 width=launch_display.Mode.Width,height=launch_display.Mode.Height;
    leaf::Set_Display_Dimensions_AR(engine::ui::Command_Bar(),width,height);
    if(*player_profile::Field<U8>(&PlayerProfileClass::Maximized)||!engine::application::Current().Windowed)show=3;
    if(!*engine::application::Startup_Field<U8>(&engine::application::Startup().Input_Mode_Override))engine::ui::Set_Input_Mode(engine::ui::HUD_Field<void,0x0>(),*player_profile::Field<U8>(&PlayerProfileClass::AlternateMouseControl));
    engine::simulation::Install_Default_Auto_Resolve();
    *engine::application::Startup_Field<U32>(&engine::application::Startup().XML_Checksum)=Compute_XML_Checksum_VW();
    *engine::ui::HUD_Field<U8,0x38>()=*player_profile::Field<U8>(&PlayerProfileClass::AutoScrollEnabled);
    leaf::Set_Display_Dimensions_AR(engine::ui::Command_Bar(),engine::application::Launch_Display().Mode.Width,engine::application::Launch_Display().Mode.Height);
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::WindowCreateBegin);
    if(engine::application::Create_Engine_Window(instance,show)) {
            engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::WindowCreated);
            engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::ResourcesBegin);
            if(Initialize_Game_Resources_ABY()) {
                engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::ResourcesReturnedTrue);
                engine::console::Execute_Command_File(nullptr);
                engine::ui::Release_Splash_Rectangle();
                engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PresentationBegin);
                if(engine::application::Start_Optional_Fork_Campaign()){}
                else if(engine::application::Startup().Quick_Map){if(!static_cast<U8>(Quick_Load_Map_AAY()))engine::application::Current().Quit=1;}
                else if(engine::application::Startup().Quick_Recording){if(!static_cast<U8>(Quick_Load_Recording_AAZ()))engine::application::Current().Quit=1;}
                else if(engine::application::Startup_Field<S >(&engine::application::Startup().Launch_Save)->Size) {
                    Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
                    if(!Is_Multiplayer_Save_TU(&engine::saves::Metadata(),engine::application::Startup_Field<void >(&engine::application::Startup().Launch_Save))) {
                        Reset_Cursor_UU();
                        const U8 loaded=static_cast<U8>(reimpl::original<U32(*)(void*,I32,const char*,const char*)>(0x140052d10)(&engine::saves::Metadata(),0,engine::application::Startup_Field<S >(&engine::application::Startup().Launch_Save)->c_str(),nullptr));
                        if(*static_cast<U8*>(Cursor_ACT())){Select_Cursor_PO(Cursor_ACT(),0,1);Request_Cursor_Visibility_OS(Cursor_ACT(),1);}
                        if(!loaded)engine::application::Current().Quit=1;
                    }else engine::application::Current().Quit=1;
                }else {
                    engine::application::Startup().Debug_Commands_Active=engine::application::Startup().Debug_Commands_Allowed; // 14001fa90 is the verified folded empty routine.
                    if(!engine::application::Startup().Suppress_Startup_Presentation&&!engine::application::Current().Quit) {
                        if(engine::application::Startup().Skip_Intro_Movie){Show_Main_Menu_AAY();Select_Cursor_PO(Cursor_ACT(),0,1);Request_Cursor_Visibility_OS(Cursor_ACT(),1);}
                        else {Select_Cursor_PO(Cursor_ACT(),0,1);Request_Cursor_Visibility_OS(Cursor_ACT(),0);Play_Movie_WI(engine::video::Receiver(),"Logo1",0,&Play_Second_Logo_ACQ,1,0);}
                    }
                }
                engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PresentationReturned);
                if(engine::application::Startup().Enable_Startup_Logging)engine::logging::Set_Enabled(1);
                if(!engine::application::Current().Quit) {
                    engine::ui::Restore_Preview_Bindings();
                    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::LoopEntered);
                    // Measure only work inside the real update and render branches, excluding pacing sleeps.
                    using ScaleClock=std::chrono::steady_clock;
                    const bool measure_scale=engine::development::Background()&&engine::development::Environment("EAW_FORK_SCALE_TIMING")=="1";
                    const bool all_phases=measure_scale && engine::development::Environment("EAW_FORK_SCALE_ALL_PHASES")=="1";
                    bool time_work = measure_scale;
                    auto scale_stamp=[&time_work] { return time_work?ScaleClock::now():ScaleClock::time_point{}; };
                    // Keep trace I/O outside this interval and phase clocks off in normal play.
                    auto scale_ns=[](auto duration) {
                        return static_cast<long long>(std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count());
                    };
                    U32 last_advance=0,last_render_cost=0;U8 previously_advanced=0;
                    const bool fixed_step = engine::development::Background() &&
                        engine::development::Environment("EAW_FORK_FIXED_STEP") == "1";
                    const auto bindings=engine::development::Background() ?
                        engine::development::Environment("EAW_FORK_BINDINGS") : "";
                    engine::ai::Literal_Index::Session literal_index(bindings=="index" || bindings=="verify-index");
                    const bool work_profile=measure_scale && engine::development::Background() &&
                        engine::development::Environment("EAW_FORK_WORK_PROFILE")=="1";
                    const auto profile_module=work_profile && engine::development::Environment("EAW_FORK_BEHAVIORS")=="1" ?
                        reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)) : 0;
                    const auto pose_mode=engine::development::Background() ?
                        engine::development::Environment("EAW_FORK_POSE_BANK") : "";
                    engine::animation::Pose_Session pose_bank(pose_mode=="packed" || pose_mode=="verify",
                                                              pose_mode=="verify");
                    const auto ray_mode=engine::development::Background() ?
                        engine::development::Environment("EAW_FORK_RAYS") : "";
                    std::unique_ptr<engine::graphics::rays::Index<>> ray_index;
                    const bool spatial_rays=ray_mode=="grid" || ray_mode=="grid-verify";
                    if (ray_mode=="packed" || ray_mode=="verify" || spatial_rays) {
                        ray_index.reset(new(std::nothrow) engine::graphics::rays::Index<>);
                        if (ray_index) {
                            ray_index->verify=ray_mode=="verify" || ray_mode=="grid-verify";
                            ray_index->field.enabled=spatial_rays;
                        }
                    }
                    const bool census=measure_scale && engine::development::Environment("EAW_FORK_POPULATION")=="1";
                    const bool rigid_frames = fixed_step &&
                        engine::development::Environment("EAW_FORK_RIGID_FRAMES") == "1" &&
                        engine::development::Environment("EAW_FORK_WORKERS") != "0";
                    engine::graphics::frames::scene_reuse=rigid_frames && engine::development::Background() &&
                        engine::development::Environment("EAW_FORK_SCENE_REUSE")=="1";
                    engine::graphics::frames::share_assets=engine::graphics::frames::scene_reuse &&
                        engine::development::Environment("EAW_FORK_SHARE_ASSETS")=="1";
                    engine::graphics::frames::tick_assets=engine::graphics::frames::share_assets &&
                        engine::development::Environment("EAW_FORK_TICK_ASSETS")=="1";
                    engine::graphics::frames::independent_registers=engine::graphics::frames::share_assets &&
                        engine::development::Environment("EAW_FORK_INDEPENDENT_REGISTERS")=="1";
                    engine::graphics::frames::body_frames=engine::graphics::frames::independent_registers &&
                        engine::graphics::frames::tick_assets && engine::development::Environment("EAW_FORK_BODY_FRAMES")=="1";
                    engine::graphics::frames::offscreen_worlds=engine::graphics::frames::scene_reuse &&
                        engine::development::Environment("EAW_FORK_OFFSCREEN_WORLDS")=="1";
                    engine::graphics::frames::offscreen_views=engine::graphics::frames::offscreen_worlds &&
                        engine::development::Environment("EAW_FORK_OFFSCREEN_VIEWS")=="1";
                    engine::graphics::visibility::ticks.verify=engine::graphics::frames::scene_reuse &&
                        engine::development::Environment("EAW_FORK_TICK_CULL")=="verify";
                    engine::graphics::frames::verify_endpoints=engine::graphics::visibility::ticks.verify &&
                        engine::graphics::frames::tick_assets && engine::graphics::frames::independent_registers &&
                        engine::development::Environment("EAW_FORK_VERIFY_ENDPOINTS")=="1";
                    const auto transparent=engine::graphics::frames::scene_reuse ?
                        engine::development::Environment("EAW_FORK_TRANSPARENT_PASS") : "closures";
                    engine::graphics::programs::mode=transparent=="program-verify" ? 1u : transparent=="program" ? 2u : 0u;
                    engine::graphics::frames::Transparent_Pass::enabled=transparent!="closures";
                    engine::graphics::frames::Transparent_Pass::resolve_states=transparent!="exact";
                    const unsigned pose_batches=engine::graphics::frames::scene_reuse &&
                        engine::animation::Pose_Session::Current() &&
                        engine::development::Environment("EAW_FORK_POSE_BATCH")!="inline" ?
                        (pose_mode=="verify" ? 2u : 1u) : 0u;
                    const bool parallel_transforms=engine::graphics::frames::scene_reuse &&
                        engine::development::Environment("EAW_FORK_TRANSFORM_REDUCTION")!="inline";
                    const auto lasers=rigid_frames ? engine::development::Environment("EAW_FORK_LASER_FRAMES") : "";
                    const unsigned laser_mode=lasers=="verify" ? 2u : lasers=="1" ? 1u : 0u;
                    const bool camera_frames=rigid_frames &&
                        engine::development::Environment("EAW_FORK_CAMERA_FRAMES")=="1";
                    const bool effect_frames=rigid_frames &&
                        engine::development::Environment("EAW_FORK_EFFECT_FRAMES")=="1";
                    const auto effect_index=effect_frames && engine::development::Background() ?
                        engine::development::Environment("EAW_FORK_EFFECT_INDEX") : "";
                    const unsigned effect_index_mode=effect_index=="verify" ? 2u : effect_index=="1" ? 1u : 0u;
                    const auto effect_hints=effect_index_mode ?
                        engine::development::Environment("EAW_FORK_EFFECT_HINTS") : "";
                    const unsigned effect_hint_mode=effect_hints=="verify" ? 2u : effect_hints=="1" ? 1u : 0u;
                    std::unique_ptr<engine::simulation::Registry_Work> registry;
                    if (engine::development::Background()) {
                        const auto option=engine::development::Environment("EAW_FORK_TYPE_INDEX");
                        if (option=="1" || option=="verify") {
                            registry.reset(new(std::nothrow) engine::simulation::Registry_Work);
                            if (registry) registry->verify=option=="verify";
                        }
                    }
                    engine::timing::Campaign_Clock timeline;
                    auto& clock=timeline.step;
                    auto& pacing=timeline.pacing;
                    auto& presentation=timeline.presentation;
                    auto& draws=timeline.draws;
                    const bool scheduled_draws=fixed_step &&
                        engine::development::Environment("EAW_FORK_DRAW_CLOCK")=="1";
                    const bool galaxy_frames=scheduled_draws && engine::development::Current().Installed &&
                        engine::development::Environment("EAW_FORK_GALACTIC_REPLAY")=="1";
                    const bool carry_draws=scheduled_draws &&
                        engine::development::Environment("EAW_FORK_DRAW_CARRY")=="1";
                    const bool publication_clock=scheduled_draws && effect_frames &&
                        engine::graphics::frames::tick_assets && engine::graphics::frames::independent_registers &&
                        engine::development::Environment("EAW_FORK_PUBLICATION_CLOCK")=="1";
                    const bool debt_repeat=publication_clock && !engine::graphics::frames::body_frames &&
                        !engine::graphics::frames::verify_endpoints &&
                        engine::development::Environment("EAW_FORK_DEBT_REPEAT")=="1";
                    Local_Admission_ACT repeat_owner;
                    long long repeat_offer=0;
                    const bool recover_steps=scheduled_draws &&
                        engine::development::Environment("EAW_FORK_CATCH_UP")=="1";
                    const bool split_pacing = !engine::development::Background() ||
                        engine::development::Environment("EAW_FORK_REFERENCE_PACING") != "1";
                    ULONGLONG next_status = 0;
                    void* last_mode = nullptr;
                    int last_flags = -1;
                    const bool coupled_deadlines=scheduled_draws &&
                        engine::development::Environment("EAW_FORK_DUE_STEP")=="1";
                    // One owner pump can service a repeat display and a newly due step.
                    // Reuse the entire scheduler and post-step render path, including
                    // the effect delta. Only the first pass owns the wall-clock delta.
                    const auto schedule_frame=[&](U32& frame,U32& now,U32 elapsed,bool retry,
                                                  long long repeat_source=0) -> bool {
                        bool render=true;
                        Local_Admission_ACT admission;
                        bool repeated=false;
                        Game_Mode_ACT* galaxy=nullptr;
                        unsigned long long galaxy_generation=0;
                        // A zero-delta repeat shares this pump with the ordinary
                        // SL call below. Never sample time twice.
                        if(!repeat_source&&!engine::development::Background()&&!engine::application::Current().Active&&(!Skirmish_Mode_ACT()||*engine::modes::Manager_Field<U8,0x1e4>())&&!reimpl::original<U8(*)()>(0x14024cef0)()) {
                            engine::application::Trace_Fork_Campaign_Loop("WaitMessageBegin");
                            (*reimpl::at<BOOL(*)()>(reimpl::Import::USER32_WaitMessage))();
                            engine::application::Trace_Fork_Campaign_Loop("WaitMessageReturned");
                        }else if (!repeat_source) {
                            I32 delay=0;
                            U8 command_wait=0;
                            if (fixed_step) {
                                // Input and dialog callbacks above can replace the entire
                                // campaign. Sample the restored sync and clock together.
                                const bool restored=timeline.Refresh();
                                if (restored) {
                                    frame=*engine::simulation::Synchronizer_Field<U32,0x0>();
                                    now=Loading_Time_ACT();
                                    last_render_cost=0;
                                    last_advance=now;
                                }
                                // Pauses keep the fractional phase and the debt already incurred.
                                // Explicit steps, recorded commands and network peers use SL's own clock.
                                const auto submode=*engine::modes::Manager_Field<I32,0x1c>();
                                auto* owner=Local_Mode_ACT(submode);
                                if (owner) {
                                    using namespace engine::modes;
                                    const auto expected=submode==2 ? Mode_Kind::Space :
                                        submode==1 ? Mode_Kind::Land : Mode_Kind::Galactic;
                                    if (submode<0 || submode>2 ||
                                        owner->Vtable!=Native_Mode_Table(expected).data()) owner=nullptr;
                                }
                                auto hz = *engine::simulation::Synchronizer_Field<U32,0x18>();
                                if (hz && *engine::simulation::Synchronizer_Field<U8,0xb0b5>()) hz = 120;
                                if (hz && *engine::simulation::Synchronizer_Field<U8,0x37>()) hz = 30;
                                // Use the same pause query as Increment_Unpaused_Mode_Counter_LY.
                                const bool paused=owner && (submode ? owner->Tactical_Paused!=0 :
                                    reinterpret_cast<U8(*)(void*)>(owner->Vtable[9])(owner)!=0);
                                if (!owner || hz > 1000 || paused ||
                                    *engine::simulation::Synchronizer_Field<U8,0xb0b1>() ||
                                    *engine::simulation::Synchronizer_Field<U8,0xb0b2>() ||
                                    *engine::simulation::Synchronizer_Field<U8,0xb0b3>()) hz = 0;
                                if (galaxy_frames && hz && !submode && owner && engine::graphics::frames::Enabled()) {
                                    galaxy=owner;
                                    galaxy_generation=engine::graphics::frames::Device_Generation();
                                }
                                if (coupled_deadlines && !retry && !restored && hz && owner &&
                                    ((submode==2 && engine::graphics::frames::tick_assets) || galaxy==owner) &&
                                    !*engine::simulation::Synchronizer_Field<U8,0xb0b5>() &&
                                    !*engine::simulation::Synchronizer_Field<U8,0x37>())
                                    admission.Observe(owner,galaxy==owner);
                                clock.Sample(reinterpret_cast<std::uintptr_t>(owner),frame,now,hz,
                                    *engine::simulation::Synchronizer_Field<U32,0x50>());
                            }
                            const U8 advance=static_cast<U8>(Schedule_Frame_SL(
                                engine::simulation::Synchronizer_Field<void,0x0>(),now,&delay,&command_wait,
                                fixed_step ? &clock : nullptr));
                            if (advance || delay<=0 || command_wait) admission.mode=nullptr;
                            bool wait=false;
                            if(!advance) {
                                if(previously_advanced&&command_wait){Display_Current_Event_XU();previously_advanced=advance;wait=true;}
                            }else if(*engine::modes::Manager_Field<U8,0x1e4>()&&*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()>0&&leaf_fl::Any_Entry_Is_Active(GUI_ACT())){previously_advanced=0;wait=true;}
                            if(!wait){previously_advanced=advance;wait=!advance;}
                            if(wait) {
                                Check_Disconnect_Timeout_LK(now);Poll_Dialog_Votes_SY(engine::modes::Manager_Field<void,0x180>());U32 pause=0;
                                if(!draws.Active()&&delay!=0&&delay<static_cast<I32>(last_render_cost)){pause=static_cast<U32>(delay);render=false;}
                                // A waiting pump cannot produce a fast-forward midpoint.
                                // Sleep only to the next tick when no regular draw is due.
                                if (clock.Rate() && delay>0 && !FrameTiming_Should_Update(
                                        engine::simulation::Synchronizer_Field<void,0x0>()))
                                    pause=static_cast<U32>(delay);
                                (*reimpl::at<void(*)(U32)>(reimpl::Import::KERNEL32_Sleep))(pause);
                                if(now-last_advance>500&&Skirmish_Mode_ACT()&&!*engine::modes::Manager_Field<U8,0x1e4>()){Post_Frame_Event_SX(engine::simulation::Synchronizer_Field<void,0x0>(),1);last_advance=now;}
                            }else {
                                engine::graphics::frames::Poll_Presentation("before_step");
                                if (publication_clock && clock.Rate()!=30) timeline.visual={};
                                pose_bank.Tick(frame+1u);
                                ULONG64 cycles_before=0;
                                if(measure_scale)QueryThreadCycleTime(GetCurrentThread(),&cycles_before);
                                if (measure_scale) engine::graphics::particle_stream::Report(frame);
                                const auto update_start=scale_stamp();
                                engine::graphics::shader_jobs::Update shader_work;
                                if(engine::ui::Dialog_Activity().Disconnect)reimpl::original<void(*)()>(0x14009b9f0)();
                                const bool paid_step=clock.Commit();
                                if (paid_step && measure_scale)
                                    std::fprintf(stderr,"Fork fixed step sync=%u hz=%u credit=%llu mode=%d\n",
                                        frame+1u,clock.Rate(),clock.Credit(),*engine::modes::Manager_Field<I32,0x1c>());
                                engine::simulation::Sample_Simulation_Frame(engine::simulation::Synchronizer_Field<void,0x0>(),now);
                                const U32 new_frame=*engine::simulation::Synchronizer_Field<U32,0x0>();
                                // Include event spawns and deferred player work. A paused
                                // synchronizer pump is not a simulation pose boundary.
                                const auto pose_owner=[&]() -> Game_Mode_ACT* {
                                    if (!rigid_frames || !paid_step || !split_pacing ||
                                        *engine::simulation::Synchronizer_Field<U8,0xb0b5>() ||
                                        *engine::simulation::Synchronizer_Field<U8,0x37>() ||
                                        *engine::simulation::Synchronizer_Field<U8,0xb0b1>() ||
                                        *engine::simulation::Synchronizer_Field<U8,0xb0b2>() ||
                                        *engine::simulation::Synchronizer_Field<U8,0xb0b3>()) return nullptr;
                                    auto* owner=Local_Space_Battle_ACT();
                                    return owner && !owner->Tactical_Paused ? owner : nullptr;
                                };
                                auto* initial_owner=pose_owner();
                                if (pose_batches) engine::animation::poses::publication.Invalidate();
                                if (initial_owner && engine::graphics::frames::tick_assets)
                                    engine::graphics::visibility::ticks.Advance();
                                else if (engine::graphics::frames::scene_reuse)
                                    engine::graphics::visibility::ticks.Invalidate();
                                engine::graphics::tick_transforms::Tick transforms(initial_owner,
                                    engine::graphics::rigid::epoch,new_frame,initial_owner ? U32(initial_owner->Frame) : 0,parallel_transforms);
                                engine::simulation::Work_Profile costs(work_profile,new_frame);
                                engine::simulation::Behavior_Profile behaviors(new_frame,profile_module);
                                engine::graphics::rays::Phase ray_phase(ray_index.get(),new_frame);
                                engine::simulation::Registry_Phase phase(registry.get(),new_frame);
                                Process_Frame_Events_SK(events::Scheduled_Field<void,0x0>(),static_cast<I32>(new_frame));
                                if(static_cast<I32>(new_frame)%100==0)Release_AI_Diagnostic_ACT();
                                const auto events_done=scale_stamp();
                                engine::graphics::Refresh_Cull_Trees(static_cast<float>(*engine::simulation::Synchronizer_Field<U32,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>()));
                                if(engine::application::space_trace::hardpoints)
                                    engine::application::space_trace::Observe_Player_Trees(Current_Mode_ACT(),"refreshed");
                                const auto cull_done=scale_stamp();
                                {
                                    engine::graphics::frames::Step replay_step(new_frame);
                                    Update_Active_Mode_AAY(engine::modes::Manager_Field<void,0x0>(),new_frame);
                                }
                                // Immutable setter prefix. Continue tracked models, players,
                                // script, story and deferred users while the worker reduces it.
                                transforms.Submit();
                                if (retry && measure_scale)
                                    std::fprintf(stderr,"Fork display admission sync=%u sampled=%u credit=%llu\n",
                                        new_frame,now,clock.Credit());
                                const auto mode_done=scale_stamp();
                                engine::graphics::frames::Poll_Presentation("after_mode");
                                if(!engine::ui::Dialog_Activity().Battle_Load)Update_Tracked_Models_RU(static_cast<float>(*engine::simulation::Synchronizer_Field<U32,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>()));
                                const auto models_done=scale_stamp();
                                engine::graphics::frames::Poll_Presentation("after_models");
                                Update_All_Player_States_ABV(::players::Primary_Field<void>());
                                const auto players_done=scale_stamp();
                                engine::graphics::frames::Poll_Presentation("after_players");
                                Service_Global_Script_ZB();
                                const auto script_done=scale_stamp();
                                engine::graphics::frames::Poll_Presentation("after_script");
                                float story_time=static_cast<float>(*engine::simulation::Synchronizer_Field<U32,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
                                if(auto* mode=Current_Mode_ACT()) {
                                    story_time=static_cast<float>(mode->Frame)* *engine::simulation::Synchronizer_Field<float,0x24>();Update_Story_System_ABC(mode->Story,story_time);
                                    const I32 trigger=std::bit_cast<I32>(tiny::Get_Dword_Field<0>(&mode->Trigger));leaf_fh::Send_Era_Story_Message(mode->Story,std::bit_cast<U32>(trigger));
                                }
                                const auto story_done=scale_stamp();
                                engine::graphics::frames::Poll_Presentation("after_story");
                                Update_Camera_And_Pending_Start_ABM(engine::tutorial::Field<void>(0x0),story_time);
                                if(Skirmish_Mode_ACT()||(!engine::ui::Deferred_Dialog().Active&&Campaign_Movie_Allows_Score_ACT())) {
                                    auto* mode=Current_Mode_ACT();
                                    // Signature from call site 14005f3b4: RCX=mode, slot 28, EAX consumed.
                                    if(mode&&reinterpret_cast<I32(*)(void*)>(mode->Vtable[28])(mode)==0) {
                                        void* campaign=Current_Mode_ACT()->Campaign;
                                        if(auto* result=engine::modes::Capture_Campaign_Result(campaign))
                                            Show_Campaign_Score_ABA(result,0);
                                    }
                                }
                                Advance_Current_Mode_Counter_LY(engine::modes::Manager_Field<void,0x0>());Publish_Frame_Checksum_AAC(engine::simulation::Synchronizer_Field<void,0x0>());
                                if(engine::ai::Trace_Decisions())
                                    std::fprintf(stderr,"AI trace frame=%u rng=%u\n",new_frame,engine::simulation::Random_State());
                                if(time_work) {
                                    const auto end=ScaleClock::now();
                                    const auto ns=scale_ns(end-update_start);
                                    if(ns>=30000000) {
                                        engine::verbose::Log("slow update", "frame=%u us=%lld events=%lld cull=%lld mode=%lld models=%lld players=%lld script=%lld story=%lld finish=%lld",
                                            new_frame, ns/1000, scale_ns(events_done-update_start)/1000, scale_ns(cull_done-events_done)/1000,
                                            scale_ns(mode_done-cull_done)/1000, scale_ns(models_done-mode_done)/1000, scale_ns(players_done-models_done)/1000,
                                            scale_ns(script_done-players_done)/1000, scale_ns(story_done-script_done)/1000, scale_ns(end-story_done)/1000);
                                    }
                                    if(measure_scale && (all_phases || ns>=30000000)) {
                                        ULONG64 cycles=0;
                                        if(!cycles_before || !QueryThreadCycleTime(GetCurrentThread(),&cycles) || cycles<cycles_before)
                                            cycles=cycles_before;
                                        std::fprintf(stderr,"Fork scale phases: cycles=%llu events=%lld cull=%lld mode=%lld models=%lld players=%lld script=%lld story=%lld finish=%lld\n",
                                            cycles-cycles_before,scale_ns(events_done-update_start),scale_ns(cull_done-events_done),
                                            scale_ns(mode_done-cull_done),scale_ns(models_done-mode_done),scale_ns(players_done-models_done),
                                            scale_ns(script_done-players_done),scale_ns(story_done-script_done),scale_ns(end-story_done));
                                    }
                                    if(measure_scale)std::fprintf(stderr,"Fork scale update: ns=%lld\n",ns);
                                }
                                if (census) {
                                    if (auto* current=Local_Space_Battle_ACT())
                                        engine::simulation::Population::Report(new_frame,current->Objects,current->Registry);
                                }
                                engine::application::Trace_Fork_Campaign_Loop("UpdateReturned",true);
                                if(::players::Deferred_Players().ActiveCount>0)Process_Leaving_Players_ABX(1);last_advance=now;
                                if (initial_owner) {
                                    transforms.Finish();
                                    auto* final_owner=pose_owner();
                                    const auto epoch=engine::graphics::rigid::epoch;
                                    const auto sync=*engine::simulation::Synchronizer_Field<U32,0x0>();
                                    const auto after=final_owner ? U32(final_owner->Frame) : 0;
                                    if (engine::graphics::frames::scene_reuse && engine::graphics::frames::Enabled() &&
                                        transforms.Accepts(final_owner,epoch,sync,after))
                                        Publish_Space_Visibility_ACT(final_owner,new_frame,transforms,pose_batches);
                                    if (engine::graphics::frames::tick_assets)
                                        engine::graphics::visibility::ticks.Drop_Priors();
                                    if (!transforms.Publish(final_owner,epoch,sync,after)) {
                                        engine::graphics::visibility::ticks.Invalidate();
                                        engine::animation::poses::publication.Invalidate();
                                    } else {
                                        if (pose_batches) engine::animation::poses::publication.Publish();
                                        if (publication_clock && clock.Rate()==30 &&
                                            timeline.observed==engine::timing::load_sequence)
                                            timeline.visual.Publish(reinterpret_cast<std::uintptr_t>(final_owner),epoch,
                                                                    sync,engine::graphics::frames::Stamp());
                                    }
                                }
                            }
                        }
                        if(render&&(engine::application::Current().Windowed||engine::application::Current().Active)) {
                            engine::graphics::frames::Complete("next_draw");
                            engine::graphics::frames::Check_Completion();
                            const U32 render_now=Loading_Time_ACT();const U32 current_frame=*engine::simulation::Synchronizer_Field<U32,0x0>();
                            if(engine::ui::Dialog_Activity().Battle_Load)Update_Tracked_Models_RU(static_cast<float>(render_now-engine::ui::Dialog_Activity().Battle_Load_Started)/1000.0f);
                            float delta=(static_cast<float>(current_frame)-static_cast<float>(static_cast<I32>(frame)))*static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())/1000.0f;
                            // MAXSS uses its source for unordered/equal: preserve NaN and signed zero.
                            if(delta<0.0f)delta=0.0f;
                            auto* local = Local_Space_Battle_ACT();
                            auto* battle = local && *engine::simulation::Synchronizer_Field<U8,0xb0b5>() ? local : nullptr;
                            // Modal camera sequences run at the synchronizer's own 30 Hz.
                            // They can still publish a freshly extracted, complete draw list.
                            // Keep interpolation, pose history and scene reuse off.
                            const bool modal=*engine::simulation::Synchronizer_Field<U8,0x37>()!=0;
                            // Galactic scenes publish a complete fresh command tape. Never
                            // interpret them as tactical models or borrow a tactical range.
                            if (galaxy && !Can_Draw_Galaxy_ACT(galaxy,galaxy_generation)) galaxy=nullptr;
                            auto* draw_mode=galaxy ? galaxy : local;
                            const bool local_play = split_pacing && draw_mode && !battle &&
                                !*engine::simulation::Synchronizer_Field<U8,0xb0b1>() &&
                                !*engine::simulation::Synchronizer_Field<U8,0xb0b2>() &&
                                !*engine::simulation::Synchronizer_Field<U8,0xb0b3>();
                            const bool share_wait=local_play && local && !modal;
                            const auto cap=engine::application::Startup().FPS_Cap;
                            // Sleeping in ACQ after sealing would strand a completed frame
                            // until the next pump. Keep a single deadline across camera cuts.
                            const bool schedule=scheduled_draws && local_play && clock.Rate() &&
                                cap>=static_cast<I32>(clock.Rate()) && cap<=1000 &&
                                (!modal || (clock.Rate()==30 && engine::graphics::frames::Enabled()));
                            // Completing the previous display can change pacing. Reject
                            // a stale offer before rebinding deadlines or advancing any UI.
                            const bool regular = FrameTiming_Should_Update(engine::simulation::Synchronizer_Field<void,0x0>());
                            if (repeat_source && (!regular || !schedule || !share_wait || current_frame!=frame ||
                                *engine::simulation::Synchronizer_Field<U32,0x18>()!=30 ||
                                repeat_owner.Blocked(frame,timeline))) return false;
                            draws.Bind(schedule ? reinterpret_cast<std::uintptr_t>(draw_mode) : 0,cap);
                            if (!battle) pacing = {};
                            const U32 step = battle ? static_cast<U32>(battle->Frame) : 0;
                            const bool midpoint = !regular && current_frame == frame + 1u &&
                                pacing.Midpoint(battle, current_frame, step, render_now);
                            if (regular || midpoint) {
                                const auto render_start=scale_stamp();
                                const auto before = engine::graphics::Completed_Render_Frames();
                                engine::graphics::tick_transforms::Render render_poses(
                                    rigid_frames && share_wait && clock.Rate() && !local->Tactical_Paused ? local : nullptr,
                                    engine::graphics::rigid::epoch,current_frame);
                                // Keep camera, effects and GUI clocks on their original schedule.
                                if (regular) {
                                    {
                                        engine::graphics::Effect_Census effects(census && local && delta>0,current_frame);
                                        Update_Mode_Elapsed_PE(engine::modes::Manager_Field<void,0x0>(),delta);
                                    }
                                    Broadcast_Effect_Value_CV(delta);
                                    Update_GUI_Elements_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(),delta);
                                    engine::ui::Update_Targeting_HUD(engine::ui::HUD_Field<void,0x0>());
                                    Update_Scene_Primitives_PO(engine::ui::Primary_UI_Scene<void*>(),static_cast<float>(elapsed)/1000.0f);
                                }
                                // Coalesce only a not-yet-due presentation. The simulation,
                                // effects, GUI and fog still advance on the ordinary owners.
                                // Return to the whole ACT pump, including input and SL, so
                                // neither a queued command nor a pause is bypassed.
                                const bool replay_pacing=regular && schedule && engine::graphics::frames::Enabled();
                                if (!repeat_source && regular && schedule && (recover_steps || replay_pacing) &&
                                    (current_frame==frame+1u || (replay_pacing && current_frame==frame && clock.Delay())) &&
                                    engine::application::Current().UI_Ready && Device_Is_Ready_ACQ() &&
                                    (galaxy ? Can_Draw_Galaxy_ACT(galaxy,galaxy_generation) :
                                        local==Local_Space_Battle_ACT() && !local->Tactical_Paused) &&
                                    !*engine::video::Field<void*,0x140b30690>()) {
                                    U32 ready=Loading_Time_ACT();
                                    if (replay_pacing) {
                                        while (const auto wait=draws.Step_Wait(ready,now,clock.Delay())) {
                                            engine::timing::Sleep_Frame(wait);
                                            ready=Loading_Time_ACT();
                                        }
                                    }
                                    if (draws.Yield_To_Step(ready,now,clock.Delay())) {
                                        Update_Current_Mode_LY(engine::modes::Manager_Field<void,0x0>());
                                        engine::simulation::Add_Render_Cost(engine::simulation::Synchronizer_Field<void,0x0>(),
                                            Loading_Time_ACT()-render_now);
                                        if (measure_scale) std::fprintf(stderr,
                                            "Fork deferred draw sync=%u remaining=%u credit=%llu elapsed=%u\n",
                                            current_frame,draws.Delay(ready),clock.Credit(),ready-now);
                                        return false;
                                    }
                                }
                                // Honor the previous presentation deadline after any due
                                // simulation work. Leave SL as the only advancement gate.
                                if (repeat_source) {
                                    if (*engine::simulation::Synchronizer_Field<U32,0x18>()!=30 ||
                                        !FrameTiming_Should_Update(engine::simulation::Synchronizer_Field<void,0x0>()) ||
                                        repeat_owner.Blocked(frame,timeline) ||
                                        !draws.Repeat_Due(reinterpret_cast<std::uintptr_t>(local),cap,clock.Rate(),
                                                          clock.Credit(),Loading_Time_ACT()) ||
                                        engine::graphics::frames::Repeat_Source_Veto(frame,repeat_source)) return false;
                                } else {
                                    if (auto rest = presentation.Take(Loading_Time_ACT()))
                                        engine::timing::Sleep_Frame(rest);
                                    if (draws.Active()) {
                                        while (const auto wait=draws.Delay(Loading_Time_ACT()))
                                            engine::timing::Sleep_Frame(wait);
                                        draws.Begin(Loading_Time_ACT(),carry_draws);
                                    }
                                }
                                const auto extraction_start=draws.Active() && engine::graphics::frames::Enabled()
                                    ? engine::graphics::frames::Stamp() : 0;
                                float alpha=1;
                                if (rigid_frames && clock.Rate() && clock.Credit()<1000) {
                                    const auto age=Loading_Time_ACT()-now;
                                    alpha=(clock.Credit()+std::uint64_t(age)*clock.Rate())*.001f;
                                    if (alpha>1) alpha=1;
                                }
                                // The simulation may be several paid steps late. Only the
                                // visual sample uses the completed interval's own clock.
                                auto& visual=timeline.visual;
                                const bool timed=publication_clock && extraction_start && regular && share_wait &&
                                    clock.Rate()==30 && local==Local_Space_Battle_ACT() && !local->Tactical_Paused &&
                                    timeline.observed==engine::timing::load_sequence &&
                                    visual.Matches(reinterpret_cast<std::uintptr_t>(local),
                                                   engine::graphics::rigid::epoch,current_frame);
                                if (timed && clock.Credit()>=1000)
                                    alpha=visual.Fraction(extraction_start,clock.Rate());
                                engine::graphics::rigid::Frame poses(rigid_frames,
                                    share_wait && clock.Rate() && local==Current_Mode_ACT() ? local : nullptr,
                                    current_frame,alpha,laser_mode,camera_frames);
                                engine::graphics::effects::Frame centers(
                                    effect_frames && engine::graphics::rigid::fraction>=0,
                                    engine::graphics::rigid::epoch,current_frame,effect_index_mode,effect_hint_mode);
                                // A verified cosmetic loop leaves gameplay and event timing alone.
                                // Decode stays on the owner. A captured update owns its pixels
                                // or fences the prefix before a direct write. All other movies
                                // keep the direct path, as does the draw deferral policy above.
                                auto dispatch=[&]() -> Frame_Dispatch_ACQ {
                                    if (!regular) return {false,"midpoint"};
                                    if (!draw_mode) return {false,"nonlocal_or_transition"};
                                    if (battle) return {false,"fast_forward"};
                                    if (!local_play) return {false,"special_pacing"};
                                    if (!schedule) return {false,"clock_or_cap"};
                                    if (galaxy) {
                                        if (!Can_Draw_Galaxy_ACT(galaxy,galaxy_generation)) return {false,"galactic_change"};
                                    } else {
                                        if (local!=Local_Space_Battle_ACT()) return {false,"mode_change"};
                                        if (local->Tactical_Paused) return {false,"paused"};
                                    }
                                    if (modal!=(*engine::simulation::Synchronizer_Field<U8,0x37>()!=0))
                                        return {false,"modal_transition"};
                                    if (*engine::video::Field<void*,0x140b30690>() &&
                                        !(engine::graphics::frames::Enabled() &&
                                          leaf::Recordable_Bar_Loop_WL(engine::ui::Peek_Command_Bar(),false)))
                                        return {false,"movie"};
                                    if (engine::ui::Splash_Control().Create_After_Frame) return {false,"splash"};
                                    if (galaxy) return {true,"galactic",galaxy,galaxy_generation};
                                    return {true,modal ? "modal" : "scheduled"};
                                }();
                                if (repeat_source) {
                                    if (!dispatch.Record || !timed || alpha!=1.f) return false;
                                    dispatch.Repeat=repeat_source;
                                }
                                repeated=admission.mode && dispatch.Record && !modal && regular && current_frame==frame &&
                                    (admission.galactic ? dispatch.Galaxy==admission.mode && dispatch.Generation==admission.generation :
                                        share_wait && admission.mode==local);
                                const U32 repeat_start=repeat_source ? Loading_Time_ACT() : 0;
                                const bool published=Render_Loop_Frame_ACQ(static_cast<U8>(regular && delta!=0.0f),
                                    midpoint,share_wait ? &presentation : nullptr,draws.Active(),dispatch);
                                if (repeat_source) {
                                    // A device barrier may have presented inline. Even a
                                    // fallback must consume the actual display deadline.
                                    if (published || engine::graphics::Completed_Render_Frames()!=before)
                                        draws.Begin(repeat_start,carry_draws);
                                    if (!published) return false;
                                }
                                repeated=repeated && published;
                                if (published && extraction_start && engine::graphics::frames::awaiting) {
                                    const auto elapsed_ns=engine::graphics::frames::Publication_Time()-extraction_start;
                                    if (timed && timeline.observed==engine::timing::load_sequence &&
                                        visual.Matches(reinterpret_cast<std::uintptr_t>(local),
                                                       engine::graphics::rigid::epoch,current_frame)) {
                                        if (measure_scale) std::fprintf(stderr,
                                            "Fork visual capture sync=%u age=%lld lead=%lld alpha=%.9g credit=%llu elapsed=%lld queued=%lld\n",
                                            current_frame,visual.Since(extraction_start),visual.Lead(),alpha,
                                            clock.Credit(),elapsed_ns,engine::graphics::frames::Publication_Time());
                                        visual.Captured(elapsed_ns);
                                        // Offer only the first paid display. This is a timestamp,
                                        // never a reference to an unretired worker slot.
                                        if (debt_repeat && !repeat_source && current_frame==frame+1u &&
                                            cap>30 && clock.Credit()>=1000 && alpha>0 && alpha<1) {
                                            repeat_owner.Observe(local,false);
                                            repeat_offer=engine::graphics::frames::Publication_Time();
                                        }
                                    }
                                    // Galactic draws also alternate a post-update and
                                    // a repeat capture. Train their costs separately and
                                    // wake the input pump ahead of a shared deadline.
                                    // Neither capture borrows the previous command list.
                                    draws.Align(now,clock.Rate(),clock.Credit(),elapsed_ns,current_frame,
                                                galaxy || (local && !modal && engine::graphics::frames::scene_reuse));
                                }
                                const bool completed = engine::graphics::Completed_Render_Frames() == before + 1u;
                                if (battle && completed) pacing.Completed(battle, current_frame, step, render_now, Loading_Time_ACT());
                                if (time_work) {
                                    const auto ns = scale_ns(ScaleClock::now()-render_start);
                                    if (ns >= 50000000) engine::verbose::Log("slow render", "frame=%u elapsed_us=%lld", current_frame, ns/1000);
                                    if (measure_scale) std::fprintf(stderr,"Fork scale render: ns=%lld\n",ns);
                                }
                                if(engine::development::Background() && completed)engine::application::Trace_Fork_Campaign_Loop("RenderReturned",true);
                            }
                            engine::simulation::Sample_Render_Frame(engine::simulation::Synchronizer_Field<void,0x0>(),render_now);
                            const U32 cost=Loading_Time_ACT()-render_now;engine::simulation::Add_Render_Cost(engine::simulation::Synchronizer_Field<void,0x0>(),cost);last_render_cost=cost;
                            if (draws.Active()) {
                                // Wake for input and admission before a due simulation tick.
                                auto rest=draws.Rest(Loading_Time_ACT(),now,clock.Delay());
                                if (measure_scale) std::fprintf(stderr,
                                    "Fork draw clock sync=%u cap=%d rest=%u carry=%u\n",current_frame,cap,rest,unsigned(carry_draws));
                                if (repeat_source)
                                    return engine::graphics::frames::Publication_Time()>repeat_source;
                                // Complete owner extraction before re-entering SL. Never
                                // bypass queued input, a replay, or a new mode/timeline.
                                if (!rest && repeated && engine::graphics::frames::awaiting) {
                                    const auto sample=Loading_Time_ACT();
                                    const auto* blocked=clock.Due_After_Draw(reinterpret_cast<std::uintptr_t>(admission.mode),
                                        frame,sample,*engine::simulation::Synchronizer_Field<U32,0x18>(),cap)
                                        ? admission.Blocked(frame,timeline) : "deadline";
                                    if (!blocked) {
                                        now=sample;
                                        return true;
                                    }
                                    if (measure_scale) std::fprintf(stderr,
                                        "Fork admission bypass sync=%u reason=%s age=%u delay=%u\n",
                                        frame,blocked,sample-now,clock.Delay());
                                }
                                // The next owner pump services messages and input before
                                // waiting for another deadline. Do not sleep twice here.
                                if (retry) return false;
                                if (engine::graphics::frames::awaiting && rest) {
                                    // A wake can race the deadline. Leave the packet
                                    // pending for the next pump if the budget expired.
                                    const bool ready=engine::graphics::frames::Ready(rest);
                                    rest=draws.Rest(Loading_Time_ACT(),now,clock.Delay());
                                    if (ready && rest) {
                                        engine::graphics::frames::Complete("ready");
                                        engine::graphics::frames::Check_Completion();
                                        rest=draws.Rest(Loading_Time_ACT(),now,clock.Delay());
                                    }
                                }
                                if (rest) engine::timing::Sleep_Frame(rest);
                            }
                        }
                        return false;
                    };
                    // Check exactly once, after input, Steam and the ordinary UI
                    // pump. A busy worker or a future deadline costs no waiting.
                    const auto try_repeat=[&](U32 frame,U32 now,long long source) -> const char* {
                        namespace frames=engine::graphics::frames;
                        const auto mode=reinterpret_cast<std::uintptr_t>(repeat_owner.mode);
                        const auto cap=engine::application::Startup().FPS_Cap;
                        const auto& app=engine::application::Current();
                        if (!draws.Repeat_Due(mode,cap,clock.Rate(),clock.Credit(),Loading_Time_ACT()))
                            return "deadline";
                        if ((!app.Windowed && !app.Active) || (!engine::development::Background() && !app.Active) ||
                            *engine::simulation::Synchronizer_Field<U32,0x18>()!=30 ||
                            !timeline.visual.Matches(mode,engine::graphics::rigid::epoch,frame) ||
                            !FrameTiming_Should_Update(engine::simulation::Synchronizer_Field<void,0x0>()))
                            return "state";
                        if (const auto* veto=repeat_owner.Blocked(frame,timeline)) return veto;
                        if (frames::awaiting) {
                            if (frames::Publication_Time()!=source || !frames::Ready(0)) return "busy";
                            frames::Complete("debt_repeat");
                            frames::Check_Completion();
                        }
                        if (!Device_Is_Ready_ACQ() || *engine::video::Field<void*,0x140b30690>()) return "device_or_movie";
                        if (const auto* veto=repeat_owner.Blocked(frame,timeline)) return veto;
                        if (const auto* veto=frames::Repeat_Source_Veto(frame,source)) return veto;
                        return schedule_frame(frame,now,0,false,source) ? "submitted" : "changed";
                    };
                    do {
                        time_work = measure_scale || engine::verbose::Enabled();
                        if(engine::ui::Splash_Control().Requested==1) {
                            engine::ui::Splash_Control().Requested=0;
                            if(!engine::ui::Splash_Control().Active) {
                                engine::ui::Splash_Control().Active=1;
                                if(!engine::ui::Splash_Rectangle()&&!engine::ui::Splash_Control().Create_After_Frame){Set_Global_Mode_RV(2);engine::ui::Splash_Control().Create_After_Frame=1;}
                            }
                        }
                        engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::CameraStageBegin);
                        Listener_Vector_ACT position,front,up;position.X=0;position.Y=0;position.Z=0;front.X=0;front.Y=0;front.Z=1;up.X=0;up.Y=1;up.Z=0;
                        if(auto* mode=Current_Mode_ACT()) {
                            // Signature from call site 14005e80a: mode slot 43, RCX=mode, RDX/R8/R9=three output vectors, return unused.
                            reinterpret_cast<void(*)(void*,void*,void*,void*)>(mode->Vtable[43])(mode,&position,&front,&up);
                        }
                        engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::CameraStageReturned);
                        engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PumpBegin);
                        engine::application::Pump_Messages(engine::application::Current());
                        if (!engine::application::Current().Quit) engine::application::Probe_Menu_Input();
                        engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PumpReturned);
                        if(Device_Is_Ready_ACQ()&&engine::application::Current().Active&&engine::application::Current().Reload_Request_Ticks&&Loading_Time_ACT()-engine::application::Current().Reload_Request_Ticks>1000) {
                            Reload_Changed_Databases_And_Art_AAT();Refresh_Cursor_PS(Cursor_ACT());engine::application::Current().Reload_Request_Ticks=0;
                        }
                        Refill_Lua_Array_Pool_UP();engine::lua::Service_Connection_Debugger();
                        engine::application::Trace_Fork_Campaign_Loop("LuaServicesReturned");
                        U32 frame=*engine::simulation::Synchronizer_Field<U32,0x0>();
                        if (engine::verbose::Enabled()) {
                            auto* mode = Current_Mode_ACT();
                            const auto tick = GetTickCount64();
                            const int flags = (engine::application::Current().Active ? 1 : 0) |
                                (engine::application::Current().Input_Enabled ? 2 : 0) |
                                (*engine::simulation::Synchronizer_Field<U8,0x34>() ? 4 : 0) |
                                (*engine::simulation::Synchronizer_Field<U8,0x35>() ? 8 : 0) |
                                (*engine::modes::Manager_Field<I32,0x2c>() ? 16 : 0);
                            if (tick >= next_status || mode != last_mode || flags != last_flags) {
                                const auto kind = *engine::modes::Manager_Field<I32,0x1c>();
                                const char* name = !mode ? "menu" : kind == 0 ? "galactic" :
                                    kind == 1 ? "land" : kind == 2 ? "space" : "other";
                                engine::verbose::Log("loop", "mode=%s frame=%d sync=%u renders=%u players=%d active=%d input=%d sync_paused=%d sync_error=%d mode_paused=%d",
                                    name, mode ? mode->Frame : 0, frame, engine::graphics::Completed_Render_Frames(),
                                    ::players::Primary_Count(), flags & 1, (flags >> 1) & 1, (flags >> 2) & 1, (flags >> 3) & 1, flags >> 4);
                                last_mode = mode;
                                last_flags = flags;
                                next_status = tick + 1000;
                            }
                        }
                        Service_Global_Connection_Group_WB();Drain_Event_Queue_RH(events::Outgoing_Field<void>());Dispatch_Received_Events_QN(events::Scheduled_Field<void,0x0>());
                        if(Current_Mode_ACT()&&!Skirmish_Mode_ACT()&&!*events::Scheduled_Field<U8,0xbe>())Process_Frame_Events_SK(events::Scheduled_Field<void,0x0>(),static_cast<I32>(frame));
                        Poll_Dialog_Votes_SY(engine::modes::Global_Dialog_Votes());Drain_Remote_Packets_QI();
                        engine::application::Trace_Fork_Campaign_Loop("NetworkServicesReturned");
                        if((frame&63)==63){Update_Bandwidth_Rates_SS(Loading_Time_ACT());Refresh_Network_Diagnostics_UN(engine::ui::Network_Diagnostic_Overlay());}
                        Refresh_Profile_Display_UK(engine::ui::Profile_Diagnostic_Overlay());
                        // The recovered local static persists across Run_Game invocations.
                        // Use this engine's CRT initialization and clock, never image TLS.
                        static U32 previous_profile_time=Loading_Time_ACT();
                        U32 now=Loading_Time_ACT();const U32 elapsed=now-previous_profile_time;previous_profile_time=now;
                        Refresh_Slow_Frame_Profile_VZ(static_cast<float>(elapsed)*0.001f);
                        Service_Broadcaster_XK(engine::net::Broadcaster_Field<void>(0x0),now);Update_Demo_Timer_AAY(engine::application::Demo_Field<void,0x0>(),now);
                        Poll_Steam_Callbacks(engine::steam::Get_Connection());Update_Steam_Lobby_ACT(static_cast<void*>(engine::steam::Get_Lobby()));
                        const bool probe_audio=engine::development::Background()&&engine::development::Environment("EAW_FORK_AUDIO_UPDATES")=="1";
                        if(engine::application::Current().Active==1||probe_audio) {
                            Update_Audio_Listener_VX(audio::Primary_Audio_Field<void,0x0>(),now,&position.X,&front.X,&up.X);
                            Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now,frame,1);Update_Music_Playback_UM(audio::Music_Field<void,0x0>(),now);
                            Update_Speech_Queue_TP(audio::Speech_Field<void,0x0>());/* 01fa90 notifications are linker-folded empty returns. */Update_Intermittent_Effect_KQ(static_cast<void*>(&audio::Weather_Audio()));
                            if(probe_audio){auto* state=audio::Primary_Audio_Field<audio::AudioFrameState,0>();const bool eligible=state->Enabled&&state->Driver&&state->Active&&state->Pause<=0;std::fprintf(stderr,"Fork audio update returned: frame=%u application_active=%u audio_eligible=%u pause=%d master=%g\n",frame,unsigned(engine::application::Current().Active),unsigned(eligible),state->Pause,double(state->Volumes[0].Value));std::fflush(stderr);}
                        }
                        Update_Dialog_Tooltip_ABU(GUI_ACT(),now);
                        if(Device_Is_Ready_ACQ()) {
                            if(Read_Global_Object_D0_Flag()&&reimpl::original<U8(*)()>(0x14044d780)()) {
                                Stop_Movie_Rendering_RN();
                                const auto& movie=engine::ui::Campaign_Score().Movie_C;
                                if(!movie.empty())Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),movie.c_str(),0,nullptr,1,0);
                            }
                            engine::application::Trace_Fork_Campaign_Loop("CampaignUIBegin");
                            const auto ui_start=scale_stamp();
                            Update_Campaign_Screen_ACA(engine::ui::Command_Bar_At<void,0x140b27f60>(),now);
                            if(time_work) {
                                const auto ns=scale_ns(ScaleClock::now()-ui_start);
                                if(ns>=10000000) engine::verbose::Log("slow campaign UI","elapsed_us=%lld",ns/1000);
                                if(measure_scale && ns>=1000000) std::fprintf(stderr,"Fork scale campaign UI: ns=%lld\n",ns);
                            }
                            engine::application::Trace_Fork_Campaign_Loop("CampaignUIReturned");
                            const bool probe_mouse=engine::development::Background()&&engine::development::Environment("EAW_FORK_MOUSE_INPUT")=="1";
                            if(engine::application::Current().Active||probe_mouse){Update_Mouse_Interface_ACX(engine::ui::HUD_Field<void,0x0>(),static_cast<I32>(now));if(probe_mouse){std::fprintf(stderr,"Fork mouse update returned: frame=%u application_active=%u\n",frame,unsigned(engine::application::Current().Active));std::fflush(stderr);}}
                            const float time=static_cast<float>(*engine::simulation::Synchronizer_Field<U32,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
                            // Background is an explicit development execution policy. Component
                            // animations must advance there just as rendering and simulation do;
                            // leave the actual application activation byte unchanged.
                            if(engine::application::Current().Active||engine::development::Background())Update_Tactical_Components_ABP(engine::ui::Command_Bar_At<void,0x140b27f60>(),time);
                            Update_Timed_Text_OB(engine::ui::Notifications(engine::ui::Notification_Kind::Chat),now);Update_Timed_Text_OB(engine::ui::Notifications(engine::ui::Notification_Kind::Status),now);
                        }
                        if((*engine::simulation::Synchronizer_Field<U8,0x35>()||*events::Scheduled_Field<U8,0xbc>())&&!engine::simulation::Sync_Warning_Shown()) {
                            if(engine::ui::Deferred_Dialog().Active)Cancel_Deferred_Entry_QX();Show_Sync_Error_ACT();
                        }
                        engine::application::Trace_Fork_Campaign_Loop("CursorBegin");
                        Update_Cursor_Render_ACQ(Cursor_ACT());Layout_Tooltip_PU(engine::ui::Tooltip_Field<void>());
                        engine::application::Trace_Fork_Campaign_Loop("CursorReturned");
                        if (repeat_offer) {
                            const auto source=std::exchange(repeat_offer,0LL);
                            const auto* reason=try_repeat(frame,now,source);
                            const auto queued=engine::graphics::frames::Publication_Time();
                            if (measure_scale) std::fprintf(stderr,
                                "Fork debt repeat sync=%u source=%lld reason=%s queued=%lld\n",
                                frame,source,reason,queued>source ? queued : 0LL);
                            // Present or an ordinary render callback can replace
                            // the timeline. Read the new sync and account for all
                            // elapsed time in the one normal admission below.
                            frame=*engine::simulation::Synchronizer_Field<U32,0x0>();
                            now=Loading_Time_ACT();
                        }
                        if (schedule_frame(frame,now,elapsed,false))
                            schedule_frame(frame,now,0,true);
                    }while(!engine::application::Current().Quit);
                    engine::animation::poses::publication.Reset();
                    engine::graphics::tick_transforms::Drain();
                    engine::graphics::visibility::ticks.Reset();
                    engine::graphics::frames::Drain("quit");
                    engine::graphics::frames::Check_Completion();
                    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::QuitLoopEnded);
                    // Complete the live game before CRT-owned player/resource registries
                    // disappear. AI cancellation still needs their indexed player lookup.
                    Clear_All_Game_Modes_WP(engine::modes::Manager_Field<void,0>());
                    engine::verbose::Log("shutdown", "modes cleared");
                    std::fprintf(stderr,"Fork shutdown: modes cleared\n");std::fflush(stderr);
                    Shutdown_Game_Resources_AAB();
                    engine::verbose::Log("shutdown", "resources released");
                    std::fprintf(stderr,"Fork shutdown: resources released\n");std::fflush(stderr);
                }
            }
        }
    engine::timing::End_Timer_Period(engine::timing::Minimum_Timer_Period());
    if(*engine::application::Startup_Field<U8 >(&engine::application::Startup().Media_Center)&&(*reimpl::at<int(*)(int)>(reimpl::Import::USER32_GetSystemMetrics))(87)) {
        if((*reimpl::at<DWORD(*)(LPCSTR,LPSTR,DWORD)>(reimpl::Import::KERNEL32_ExpandEnvironmentStringsA))(reimpl::at<const char>(0x140802f30),directory,260)&&(*reimpl::at<DWORD(*)(LPCSTR)>(reimpl::Import::KERNEL32_GetFileAttributesA))(directory)!=0xffffffffU)
            (*reimpl::at<HINSTANCE(*)(HWND,LPCSTR,LPCSTR,LPCSTR,LPCSTR,int)>(reimpl::Import::SHELL32_ShellExecuteA))(nullptr,reimpl::at<const char>(0x140802f50),directory,nullptr,nullptr,1);
    }
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::ShutdownBegin);
    engine::application::Shutdown(engine::application::Current());
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::ShutdownReturned);
    engine::application::Rethrow_Fork_Campaign_Failure();
    // The independent fork returns through WinMain so native static owners unwind.
    return 0;
}
REIMPL_REPLACE(0x14005d990,leaf::Run_Game_ACT);
}
