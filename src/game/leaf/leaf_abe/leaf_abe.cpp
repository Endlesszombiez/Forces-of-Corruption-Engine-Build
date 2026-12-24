#include "game/ui/menu_dialogs.hpp"
#include "game/simulation/sync_warning.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/players/control_source_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/saves/path_storage.hpp"
#include "game/leaf/leaf_v/configuration_flags.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/menu_background.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/maps/catalog.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/application/runtime.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include <intrin.h>
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include <cmath>
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown. Fields read by 1404ae0d0 and 1400a7980.
struct Resume_Request_ABE { std::uint8_t Padding[0x48]; std::uint8_t Activate; };
static_assert(offsetof(Resume_Request_ABE, Activate)==0x48);
struct Lobby_State_ABE { std::uint8_t Padding[0xc]; std::uint8_t Connected; };
static_assert(offsetof(Lobby_State_ABE, Connected)==0xc);
void Make_Dialog_Name_ABE(game_stl::String& name,std::uintptr_t text,std::uint64_t size) {
    name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    name.Size=size; name.Capacity=0x1f;
    std::memcpy(name.Pointer,reimpl::at<const char>(text),static_cast<std::size_t>(size));
    name.Pointer[size]=0;
}
void Open_Keyboard_Dialog_ABE(std::uintptr_t flag,std::uintptr_t id,std::uintptr_t text,
                             std::uint64_t size,std::uintptr_t callback,bool tactical) {
    void* manager=engine::ui::Primary_GUI_Field<void,0>();
    if(*reimpl::at<std::uint8_t>(flag)==1 &&
       engine::ui::Find_Visible_Dialog_By_Id(manager,*reimpl::at<std::int32_t>(id)))return;
    game_stl::String name;
    Make_Dialog_Name_ABE(name,text,size);
    *reimpl::at<std::uint32_t>(id)=leaf::Create_Named_Dialog_UZ(manager,&name,reimpl::at<void>(callback),0,1,1.0f,0);
    game_stl::Tidy(&name);
    Make_Dialog_Name_ABE(name,0x1407ffb28,0x17);
    leaf::Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(id),reinterpret_cast<const std::string*>(&name),0);
    game_stl::Tidy(&name);
    const std::uintptr_t names[]={0x140809210,0x140809228,0x140809240,0x140809258,0x140809270};
    for(auto address:names) {
        Make_Dialog_Name_ABE(name,address,0x16);
        engine::ui::Set_Named_Listbox_Visible_Count(manager,*reimpl::at<std::int32_t>(id),&name,1);
        game_stl::Tidy(&name);
    }
    Make_Dialog_Name_ABE(name,tactical?0x140809240:0x140809210,0x16);
    leaf::Dispatch_Gadget_Flag21_BS(manager,*reimpl::at<std::int32_t>(id),reinterpret_cast<const std::string*>(&name),1);
    game_stl::Tidy(&name);
    if(tactical)leaf::Refresh_Tactical_Key_Bindings_AAY();else leaf::Refresh_Galactic_Key_Bindings_AAY();
    *reimpl::at<std::uint8_t>(flag)=1;
}
}
namespace leaf {
void Open_Galactic_Keyboard_Dialog_ABE() { Open_Keyboard_Dialog_ABE(0x140a61f18,0x140a11520,0x1408091f0,0x1b,0x1400a9e70,false); }
REIMPL_REPLACE(0x1400a98d0,leaf::Open_Galactic_Keyboard_Dialog_ABE);
void Open_Tactical_Keyboard_Dialog_ABE() { Open_Keyboard_Dialog_ABE(0x140a61f1a,0x140a115c0,0x14080f440,0x1d,0x1400ad400,true); }
REIMPL_REPLACE(0x1400ace60,leaf::Open_Tactical_Keyboard_Dialog_ABE);
// The two phase callbacks' tail targets return void; the other path has no defined result.
void Apply_Space_Key_Conflict_ABE(std::int32_t phase) {
    if(phase!=3)return;
    Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),*reimpl::at<std::int32_t>(0x140a11664),reimpl::at<void>(0x140a11668));
    Refresh_Space_Key_Bindings_ABB();
}
REIMPL_REPLACE(0x1400b1210,leaf::Apply_Space_Key_Conflict_ABE);
void Apply_Land_Key_Conflict_ABE(std::int32_t phase) {
    if(phase!=3)return;
    Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),*reimpl::at<std::int32_t>(0x140a11574),reimpl::at<void>(0x140a11578));
    Refresh_Land_Key_Bindings_ABB();
}
REIMPL_REPLACE(0x1400ace30,leaf::Apply_Land_Key_Conflict_ABE);
std::int32_t Resume_And_Take_Pause_Request_ABE(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    (void)pass_rdx;
    Resume_Campaign_Mode_AAY(engine::modes::Manager_Field<void,0x0>(),static_cast<Resume_Request_ABE*>(self)->Activate,pass_r8,pass_r9);
    return reimpl::original<std::int32_t(*)(void*)>(0x14028c7c0)(engine::modes::Manager_Field<void,0x0>());
}
REIMPL_REPLACE(0x1404ae0d0,leaf::Resume_And_Take_Pause_Request_ABE);
std::uintptr_t Enter_Paused_Mode_ABE() {
    void* manager=engine::modes::Manager_Field<void,0x0>();
    if(*engine::config::Game_Constants_Field<std::uint8_t,0x118a1>()==1 && reimpl::original<bool(*)(void*)>(0x14028af00)(manager)==1) {
        if(!leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(manager)))Resume_Campaign_Mode_AAY(manager,0,0,0);
        else Set_Local_Player_Values_QD(manager,0);
    }
    if(!leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(manager)))Disable_Menu_Components_OI();
    return Enter_Paused_GUI_PQ(engine::ui::Command_Bar_At<void,0x140b27f60>());
}
REIMPL_REPLACE(0x140347580,leaf::Enter_Paused_Mode_ABE);
extern "C" void* Owned_Named_Method_140347580() noexcept {return reinterpret_cast<void*>(&leaf::Enter_Paused_Mode_ABE);}
void Destroy_Named_Player_Assets_ABE(const char* text) {
    game_stl::String name{};name.Capacity=15;
    leaf::Assign_String_TA(&name,text,std::strlen(text));
    void* key=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
    game_stl::Tidy(&name);
    auto* player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),key);
    if(player)Destroy_Player_Assets_ABA(player,0,0,0);
}
REIMPL_REPLACE(0x14005fdb0,leaf::Destroy_Named_Player_Assets_ABE);
std::uint32_t Update_Target_By_Mode_ABE(void* self,void* object,std::int32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
    // signature from call site 140633a5d: rcx object, edx=1; result is a pointer.
    using Interface=void*(*)(void*,std::uint32_t);
    void* mode=(*static_cast<Interface**>(object))[2](object,1);
    std::int32_t kind;
    if(mode) {
        // signature from call site 140633a6b: rcx returned interface; eax used.
        using Kind=std::int32_t(*)(void*);kind=(*static_cast<Kind**>(mode))[71](mode);
    } else {
        mode=*engine::modes::Manager_Field<void*,0x38>();
        if(mode) {
            // signature from call site 140633a8a: rcx current mode; eax used.
            using Kind=std::int32_t(*)(void*);kind=(*static_cast<Kind**>(mode))[28](mode);
        } else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    }
    Refresh_Targeting_Target_PB(self);
    if(kind==1)return Update_Combat_Target_AAY(self,object,static_cast<std::uint32_t>(frame));
    if(kind==2)return Update_Attack_Target_ABB(self,object,static_cast<std::uint32_t>(frame));
    return 0x650000;
}
REIMPL_REPLACE(0x140633a30,leaf::Update_Target_By_Mode_ABE);
bool Leave_Lobby_ABE() {
    const auto mode=*reimpl::at<std::int32_t>(0x140a61edc);
    if(mode<1 || mode>3)return 0;
    Reset_Lobby_Connection_YJ(static_cast<void*>(engine::steam::Get_Lobby()));
    if(*reimpl::at<std::uint8_t>(0x140a61ed8)) {
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11510),1);
        *reimpl::at<std::int32_t>(0x140a11510)=-1;*reimpl::at<std::uint8_t>(0x140a61ed8)=0;
    }
    if(mode==1){Show_Main_Menu_AAY();return 0;}
    if(mode==3 && reimpl::original<Lobby_State_ABE*(*)()>(0x14007bfb0)()->Connected)return 0;
    return Open_Internet_Lobby_WN(reimpl::original<void*(*)()>(0x14007bfb0)());
}
REIMPL_REPLACE(0x1400a7980,leaf::Leave_Lobby_ABE);
}

namespace {
// UI callback record: kind at 0, MSVC string at 8 (1400242a0/1400cd550).
struct UI_Event_ABE { std::int32_t Kind; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(UI_Event_ABE,Kind)==0);
static_assert(offsetof(UI_Event_ABE,Name)==8);
// Cinematic timer and per-player camera flags, from 1404aaf00.
struct Player_Camera_Record_ABE { std::uint8_t Padding[0x28];std::uint8_t Active;std::uint8_t Tail[0x4f]; };
static_assert(sizeof(Player_Camera_Record_ABE)==0x78);
static_assert(offsetof(Player_Camera_Record_ABE,Active)==0x28);
struct Player_Camera_Table_ABE { std::uint8_t Enabled;std::uint8_t Padding[0x1f];Player_Camera_Record_ABE* Records;std::int32_t Count; };
static_assert(offsetof(Player_Camera_Table_ABE,Enabled)==0);
static_assert(offsetof(Player_Camera_Table_ABE,Records)==0x20);
static_assert(offsetof(Player_Camera_Table_ABE,Count)==0x28);
struct Camera_Table_Holder_ABE { std::uint8_t Padding[0x38];Player_Camera_Table_ABE* Table; };
static_assert(offsetof(Camera_Table_Holder_ABE,Table)==0x38);
struct Cinematic_ABE {
 std::uint8_t Padding[0x14c];std::int32_t Timer[2];std::int32_t Remaining;
 std::uint8_t Gap[8];Camera_Table_Holder_ABE* Holder;std::uint8_t Disabled;
 std::uint8_t Gap169[0x317-0x169];std::uint8_t Special;
 std::uint8_t Gap318[0x14];std::uint8_t Waiting;
};
static_assert(offsetof(Cinematic_ABE,Timer)==0x14c);
static_assert(offsetof(Cinematic_ABE,Remaining)==0x154);
static_assert(offsetof(Cinematic_ABE,Holder)==0x160);
static_assert(offsetof(Cinematic_ABE,Disabled)==0x168);
static_assert(offsetof(Cinematic_ABE,Special)==0x317);
static_assert(offsetof(Cinematic_ABE,Waiting)==0x32c);
bool Event_Name_ABE(const UI_Event_ABE* e,const char* name,std::size_t length) {
 return e->Name.Size==length && std::memcmp(e->Name.c_str(),name,length)==0;
}
}
namespace leaf {
void Mods_Dialog_Event_ABE(void* event) {
 auto* e=static_cast<UI_Event_ABE*>(event);
 if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf094)))return;
 if(e->Kind==10) {
  if(Event_Name_ABE(e,"IDC_MODS_LIST",13) && Launch_Selected_Mod_UL()==1)reimpl::original<void(*)()>(0x140024260)();
 } else if(e->Kind==1) {
  if(Event_Name_ABE(e,"IDC_LOAD_MOD_BUTTON",19)) {
   const auto result=Launch_Selected_Mod_UL();
   if(result==1)engine::application::Current().Quit=1;
  }
  if(Event_Name_ABE(e,"IDC_LOAD_CANCEL_BUTTON",22)) {reimpl::original<void(*)()>(0x140024260)();Show_Main_Menu_AAY();}
 } else if(e->Kind==0) {reimpl::original<void(*)()>(0x140024260)();Show_Main_Menu_AAY();}
}
REIMPL_REPLACE(0x1400242a0,leaf::Mods_Dialog_Event_ABE);
// Deliberate original null write at 140061e3f is retained.
void Exit_Game_Mode_ABE(std::int32_t requested) {
 Set_File_Cache_Enabled_OE(0);
 *static_cast<volatile std::uint32_t*>(nullptr)=1;
 if(requested!=1)return;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return;
 // signature from call site 140061e66: rcx mode; eax compared to zero.
 using Kind=std::int32_t(*)(void*);
 auto kind=(*static_cast<Kind**>(mode))[28](mode);
 void* manager=engine::modes::Manager_Field<void,0x0>();
 void* reticles=engine::ui::HUD_Field<void,0x0>();
 auto clear=[&]() {
  Clear_Targeting_Reticles_RV(reticles);Clear_All_Game_Modes_WP(manager);
  Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
  ::players::Required_Players()=0;
  Clear_Link_SB(reticles);
  engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
  Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
  engine::simulation::Sync_Warning_Shown()=0;
 };
 if(kind==0){clear();Clear_Global_Identity_Map_KI();Show_Main_Menu_AAY();return;}
 auto count=static_cast<std::int32_t>(::tiny::Get_Dword_Field<0x50>(manager));
 if(count>1) {
  Clear_Link_SB(reticles);Clear_Targeting_Reticles_RV(reticles);Pop_Active_Mode_WQ(manager,1);
  // The reset helper reads only rcx; the explicit edx=0 is unused.
  GalacticCameraClass_Reset_NP(engine::graphics::Galactic_Camera<void>());
  engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());return;
 }
 clear();Show_Main_Menu_AAY();
}
REIMPL_REPLACE(0x140061e30,leaf::Exit_Game_Mode_ABE);
bool Update_Cinematic_Completion_ABE(void* self) {
 auto* c=static_cast<Cinematic_ABE*>(self);
 auto update=[&](){auto span=leaf::Pair_Span_Against_Frame_Base_Clamped_AX(c->Timer);c->Remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(c->Timer[1])-static_cast<std::uint32_t>(span));return true;};
 if(c->Disabled)return update();
 const bool expired=leaf_h::Span_Sum_Within_Global_Limit(reinterpret_cast<const leaf_h::IntSpan*>(c->Timer));
 if(expired) {
  if(c->Waiting)c->Waiting=0;
  if(!leaf_ff::Is_Cinematic_Mode_Three_Active(engine::camera::Motion_Field<void,0x0>())) {End_Cinematic_Mode(self);return false;}
  if(c->Special || statics::Is_Key_Down<0x9>())return true;
  const bool next=Start_Next_Selected_Cinematic_AAY(engine::camera::Motion_Field<void,0x0>());
  if(!next)End_Cinematic_Mode(self);return next;
 }
 if(!c->Waiting)return update();
 auto* table=c->Holder->Table;
 if(table) {
  auto player=leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>());
  if(table->Enabled && player>=0 && player<table->Count && table->Records[player].Active)return update();
 }
 c->Waiting=0;
 bool started=Start_Next_Selected_Cinematic_AAY(engine::camera::Motion_Field<void,0x0>());
 if(!started)started=Start_Interesting_Object_Cinematic_AAP(engine::camera::Motion_Field<void,0x0>(),0);
 if(!started)End_Cinematic_Mode(self);return started;
}
REIMPL_REPLACE(0x1404aaf00,leaf::Update_Cinematic_Completion_ABE);
std::uint32_t Load_Selected_Save_ABE() {
 game_stl::WString wide{};wide.Capacity=7;
 game_stl::String name;
 Make_Dialog_Name_ABE(name,0x140815540,0x13);
 auto selected=Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11808),reinterpret_cast<const std::string*>(&name),&wide,nullptr,nullptr,nullptr);
 game_stl::Tidy(&name);
 game_stl::String filename;Construct_Utf8_From_Wide_BV(&filename,wide.c_str());
 std::uint32_t result=0;
 if(selected!=0xffffffffu) {
  if(*engine::application::Demo_Field<std::uint8_t,0xc>())reimpl::original<void(*)(void*,std::uint32_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
  engine::ui::Release_Menu_Background();
  Make_Dialog_Name_ABE(name,0x1408054b8,0x11);
  Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);game_stl::Tidy(&name);
  const auto now=engine::timing::Clock_Ticks();
  Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now-engine::timing::Clock_Origin(),*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(),3);
  foundation::set_load_flag(1);
  result=Load_Map_Dialog_AAY(filename.c_str());
  foundation::set_load_flag(0);
 }
 game_stl::Tidy(&filename);game_stl::Tidy(&wide);return result;
}
REIMPL_REPLACE(0x1400c0ac0,leaf::Load_Selected_Save_ABE);
}

namespace {
void Copy_Wide_ABE(game_stl::WString& dst,const game_stl::WString& src) {
 dst.Buffer[0]=0;dst.Size=0;dst.Capacity=0;
 if(src.Size<8){std::memcpy(dst.Buffer,src.c_str(),16);dst.Capacity=7;}
 else {
  dst.Capacity=src.Size|7;if(dst.Capacity>0x7ffffffffffffffeULL)dst.Capacity=0x7ffffffffffffffeULL;
  dst.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&dst,dst.Capacity+1));
  std::memmove(dst.Pointer,src.c_str(),static_cast<std::size_t>(src.Size*2+2));
 }
 dst.Size=src.Size;
}
void Handle_Key_Conflict_ABE(std::int32_t index,const void* pair,bool space) {
 auto conflict=profile_keys::Find_Conflict(player_profile::Global().KeySettingsCopy.Storage(),index,static_cast<const KeySetting*>(pair));
 if(conflict==-1) {
  leaf::Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),index,pair);
  if(space)reimpl::original<void(*)()>(0x1400aefa0)();else leaf::Refresh_Galactic_Key_Bindings_AAY();return;
 }
 if(!space && conflict>0x7a)conflict=(conflict-0x7b)%10;
 game_stl::WString first,second,key{},own,other;
 auto text=[](std::uintptr_t va){return static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(va)));};
 Copy_Wide_ABE(first,*text(0x140809730));Copy_Wide_ABE(second,*text(0x140809748));
 key.Capacity=7;leaf::Format_Key_Binding_AAS(pair,&key);
 const auto table=space?0x1408103d0ULL:0x140807330ULL;
 Copy_Wide_ABE(own,*text(table+static_cast<std::int64_t>(index)*0x40));
 Copy_Wide_ABE(other,*text(table+static_cast<std::int64_t>(conflict)*0x40));
 // The original passes R8D marker indices. The older shared declaration omits
 // this vararg consumed by 140200c00; preserve the exact three-position ABI.
 using Replace=std::uint32_t(*)(void*,const void*,std::uint32_t);
 reimpl::original<Replace>(0x140201290)(&first,&key,0);
 reimpl::original<Replace>(0x140201290)(&second,&key,0);
 reimpl::original<Replace>(0x140201290)(&first,&other,1);
 reimpl::original<Replace>(0x140201290)(&second,&own,2);
 const auto state=space?0x140a11614ULL:0x140a11524ULL;
 *reimpl::at<std::int32_t>(state)=index;
 std::memcpy(reimpl::at<void>(state+4),pair,8);
 leaf::Append_WString_ST(&first,L"  ",2);
 leaf::Append_WString_ST(&first,second.c_str(),second.Size);
 game_stl::WString ok{},empty{},cancel{},caption{};
 ok.Capacity=empty.Capacity=cancel.Capacity=caption.Capacity=7;
 leaf::Assign_Wide_Text_TC(&ok,L"TEXT_BUTTON_OK",14);
 leaf::Assign_Wide_Text_TC(&empty,L"",0);
 leaf::Assign_Wide_Text_TC(&cancel,L"TEXT_BUTTON_CANCEL",18);
 leaf::Assign_Wide_Text_TC(&caption,L"TEXT_KEYBOARD_OPTIONS",21);
 leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(space?0x1400afb70:0x1400ab790)),&caption,&cancel,&empty,&ok,&first,nullptr,nullptr,nullptr,0);
 game_stl::Tidy(&caption);game_stl::Tidy(&cancel);game_stl::Tidy(&empty);
 if(ok.Capacity>=8)game_stl::Deallocate_Bytes(ok.Pointer,(ok.Capacity+1)*2);
 game_stl::Tidy(&other);game_stl::Tidy(&own);game_stl::Tidy(&key);game_stl::Tidy(&second);
 if(first.Capacity>=8)game_stl::Deallocate_Bytes(first.Pointer,(first.Capacity+1)*2);
}
}
namespace leaf {
void Set_Galactic_Key_Binding_ABE(std::int32_t index,const void* pair){Handle_Key_Conflict_ABE(index,pair,false);}
REIMPL_REPLACE(0x1400ab020,leaf::Set_Galactic_Key_Binding_ABE);
void Set_Space_Key_Binding_ABE(std::int32_t index,const void* pair){Handle_Key_Conflict_ABE(index,pair,true);}
REIMPL_REPLACE(0x1400af410,leaf::Set_Space_Key_Binding_ABE);
}

namespace {
struct Movement_Record_ABE {std::uint8_t Padding[0x28];void* Object;};
static_assert(offsetof(Movement_Record_ABE,Object)==0x28);
struct Movement_Owner_ABE {std::uint8_t Padding[0x40];std::uint8_t Settings[0x24];std::int32_t Kind;void* Target;std::uintptr_t Context;};
static_assert(offsetof(Movement_Owner_ABE,Settings)==0x40);
static_assert(offsetof(Movement_Owner_ABE,Kind)==0x64);
static_assert(offsetof(Movement_Owner_ABE,Target)==0x68);
static_assert(offsetof(Movement_Owner_ABE,Context)==0x70);
struct Movement_Object_ABE {
 std::uint8_t Padding[0x48];std::uint32_t Flags;std::uint8_t Gap4c[4];std::uint32_t Id;
 std::uint8_t Gap54[4];std::int32_t Player;std::uint8_t Gap5c[0x1c];float Position[3];
 std::uint8_t Gap84[0x214];void* Type;std::uint8_t Gap2a0[0xa8];std::uint8_t Attached;
};
static_assert(offsetof(Movement_Object_ABE,Flags)==0x48);
static_assert(offsetof(Movement_Object_ABE,Id)==0x50);
static_assert(offsetof(Movement_Object_ABE,Player)==0x58);
static_assert(offsetof(Movement_Object_ABE,Position)==0x78);
static_assert(offsetof(Movement_Object_ABE,Type)==0x298);
static_assert(offsetof(Movement_Object_ABE,Attached)==0x348);
}
namespace leaf {
void Check_Group_Movement_ABE(void* self,void* input) {
 auto* owner=static_cast<Movement_Owner_ABE*>(self);
 auto* vector=static_cast<game_stl::Vector<void*>*>(input);
 if(vector->First==vector->Last)return;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1405d562c: only rcx defined; rax is pointer.
 using Get=void*(*)(void*);void* grid=(*static_cast<Get**>(mode))[71](mode);if(!grid)return;
 bool ready=true;
 for(std::uint32_t i=0;i<vector->size();++i) {
  auto* record=static_cast<Movement_Object_ABE*>(static_cast<void*>(foundation::Last_Movement_Command(vector->First[i])));
  if(record->Flags&0x40)continue;
  auto* object=static_cast<Movement_Object_ABE*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(vector->First[i]),0));
  void* movement=Find_Last_Kind3_Record_Or_Sentinel(vector->First[i]);
  float target[4],position[4],grid_position[4];
  Clamp_Target_Position_WP(movement,target,nullptr);Clamp_Position_To_Mode_PT(movement,position,nullptr);
  auto* current=static_cast<Movement_Record_ABE*>(movement)->Object;
  if(!current || (current!=owner->Target && owner->Kind!=3))return;
  if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),object->Player,current,1))return;
  auto* selected=static_cast<Movement_Object_ABE*>(owner->Target);
  if(selected && selected->Attached!=0xff && Group_Contains_Object_CA(self,Find_Attached_Target_BQ(selected,nullptr)))return;
  if(!reimpl::original<bool(*)(void*,std::uint32_t,std::int32_t,float*)>(0x140538830)(grid,object->Id,-1,grid_position))continue;
  float original[4];std::memcpy(original,object->Position,12);
  bool blocked=false;
  if(Has_Mask_Bits_SD(movement,2)) {
   float radius=Get_Object_Scale_WI(object->Type,object);
   const float maximum=*engine::config::Game_Constants_Field<float,0x11ec0>();
   if(!(maximum>radius))radius=maximum;
   const float radius2=radius*radius;
   const float dy=position[1]-original[1],dx=position[0]-original[0];
   if(!(dy*dy+dx*dx>radius2))continue;
   const float gy=target[1]-grid_position[1],gx=target[0]-grid_position[0];
   if(!(gy*gy+gx*gx>radius2))continue;
   blocked=true;
  } else {
   float offset[4];std::memcpy(offset,target,12);
   bool query=Query_Targeting_Segment_OE(grid_position,object,owner->Target,owner->Context,offset);
   if(!query){std::memcpy(offset,position,12);query=Query_Targeting_Segment_OE(original,object,owner->Target,owner->Context,offset);}
   if(query)blocked=(Query_Targeting_At_Object_OS(object,owner->Target,reinterpret_cast<void*>(owner->Context))&0xff)!=0;
   else blocked=true;
  }
  if(blocked)ready=false;
 }
 if(!ready) {
  auto duration=::tiny::Get_Float_Field<0x21c>(vector->First[0]);
  Issue_Group_Movement_ABA(self,input,owner->Settings,duration);
 }
}
REIMPL_REPLACE(0x1405d55f0,leaf::Check_Group_Movement_ABE);
}

namespace leaf {
void Multiplayer_Menu_Event_ABE(void* event) {
 auto* e=static_cast<UI_Event_ABE*>(event);void* gui=engine::ui::Primary_GUI_Field<void,0>();
 const auto id = engine::ui::Multiplayer_Dialog_Id();
 if(Back_Entry_Has_Id(gui,id)!=1)return;
 auto close=[](){reimpl::original<void(*)()>(0x1400cd510)();};
 if(e->Kind==0){close();Show_Main_Menu_AAY();return;}
 if(e->Kind!=1)return;
 if(Event_Name_ABE(e,"IDC_MULTIPLAYER_INTERNET_BUTTON",31)) {
  *engine::simulation::Synchronizer_Field<std::uint32_t,0x44>()=*engine::simulation::Synchronizer_Field<std::uint32_t,0x40>();
  close();Open_Internet_Lobby_WN(reimpl::original<void*(*)()>(0x14007bfb0)());
 }
 if(Event_Name_ABE(e,"IDC_MULTIPLAYER_LAN_BUTTON",26)) {
  *engine::simulation::Synchronizer_Field<std::uint32_t,0x44>()=*engine::simulation::Synchronizer_Field<std::uint32_t,0x40>();
  close();Initialize_Lan_Lobby_WE();
 }
 if(Event_Name_ABE(e,"IDC_MAIN_OPTIONS_NETWORK",24)){close();Open_Network_Options_WH(0,1);}
 if(Event_Name_ABE(e,"IDC_MENU_PETRO_LOGO",19)) {
  reimpl::original<std::uintptr_t(*)(void*)>(0x140071ed0)(static_cast<void*>(engine::steam::Get_Lobby()));
  const std::string name("IDC_MENU_PETRO_LOGO");
  leaf::Take_Value_90_And_Mark_Q(gui,id,&name);
 }
 if(Event_Name_ABE(e,"IDC_MENU_CREDITS",16)) {
  if(*engine::video::Field<void*,0x140b30690>())Stop_Movie_Rendering_RN();
  if(*engine::application::Demo_Field<std::uint8_t,0xc>())reimpl::original<void(*)(void*,std::uint32_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
  engine::ui::Release_Menu_Background();close();
  Play_Movie_WI(engine::video::Receiver(), "Credits", 1, &Show_Main_Menu_AAY, 1, 0);
 }
 if(Event_Name_ABE(e,"IDC_OK_MAIN",11)){close();Show_Main_Menu_AAY();}
}
REIMPL_REPLACE(0x1400cd550,leaf::Multiplayer_Menu_Event_ABE);
}

namespace {
struct Resolve_Budget_Record_ABE {double Values[3];};
static_assert(sizeof(Resolve_Budget_Record_ABE)==0x18);
struct Resolve_Budget_ABE {double Padding;double Ground;double Middle[2];double Space;};
static_assert(sizeof(Resolve_Budget_ABE)==0x28);
static_assert(offsetof(Resolve_Budget_ABE,Ground)==8);
static_assert(offsetof(Resolve_Budget_ABE,Space)==0x20);
struct Resolve_Team_ABE {
 std::int32_t Player;std::uint8_t Padding[0x2c];void* Source;void* State;
 Resolve_Budget_ABE* Budget;std::uint8_t Gap48[0x10];game_stl::Vector<void*> Objects;
 void* Preserved;std::uint8_t Gap78[0x20];game_stl::Vector<void*> Effects;std::uint8_t Tail[8];
};
static_assert(sizeof(Resolve_Team_ABE)==0xb8);
static_assert(offsetof(Resolve_Team_ABE,Player)==0);
static_assert(offsetof(Resolve_Team_ABE,Source)==0x30);
static_assert(offsetof(Resolve_Team_ABE,State)==0x38);
static_assert(offsetof(Resolve_Team_ABE,Budget)==0x40);
static_assert(offsetof(Resolve_Team_ABE,Objects)==0x58);
static_assert(offsetof(Resolve_Team_ABE,Preserved)==0x70);
static_assert(offsetof(Resolve_Team_ABE,Effects)==0x98);
struct Resolve_Object_ABE {std::uint8_t Padding[0xb8];void* Battle;};
static_assert(offsetof(Resolve_Object_ABE,Battle)==0xb8);
struct Auto_Resolve_ABE {
 void** Vtable;std::uint8_t Gap8;std::uint8_t Active;std::uint8_t Special;
 std::uint8_t Gapb[5];std::int32_t Result;std::int32_t Winner;
 std::uint8_t Gap18[0x20];std::int32_t Start;std::uint8_t Processed;std::uint8_t Space;
 std::uint8_t Gap3e[0x22];Resolve_Object_ABE* Object;std::uint8_t Gap68[0x18];Resolve_Team_ABE Teams[2];
};
static_assert(offsetof(Auto_Resolve_ABE,Vtable)==0);
static_assert(offsetof(Auto_Resolve_ABE,Active)==9);
static_assert(offsetof(Auto_Resolve_ABE,Special)==10);
static_assert(offsetof(Auto_Resolve_ABE,Result)==0x10);
static_assert(offsetof(Auto_Resolve_ABE,Winner)==0x14);
static_assert(offsetof(Auto_Resolve_ABE,Start)==0x38);
static_assert(offsetof(Auto_Resolve_ABE,Processed)==0x3c);
static_assert(offsetof(Auto_Resolve_ABE,Space)==0x3d);
static_assert(offsetof(Auto_Resolve_ABE,Object)==0x60);
static_assert(offsetof(Auto_Resolve_ABE,Teams)==0x80);
struct Resolve_Player_ABE {std::uint8_t Padding[0x68];leaf_c::TaggedNode* Type;};
static_assert(offsetof(Resolve_Player_ABE,Type)==0x68);
struct Resolve_Mode_ABE {std::uint8_t Padding[0x28];void* World;};
static_assert(offsetof(Resolve_Mode_ABE,World)==0x28);
struct Victory_Record_ABE {std::uint32_t Kind;std::int32_t Player;std::uint64_t Value;std::uint32_t Zero;std::uint16_t Flags;std::uint16_t Padding;game_stl::Vector<game_stl::String> Text;};
static_assert(offsetof(Victory_Record_ABE,Kind)==0);
static_assert(offsetof(Victory_Record_ABE,Player)==4);
static_assert(offsetof(Victory_Record_ABE,Value)==8);
static_assert(offsetof(Victory_Record_ABE,Zero)==0x10);
static_assert(offsetof(Victory_Record_ABE,Flags)==0x14);
static_assert(offsetof(Victory_Record_ABE,Text)==0x18);
void Add_Resolve_Ref_ABE(void* p) {
 // IRootClass AddRef slot 0 (1404c2ee0); only self is read.
 if(p){using F=std::uint32_t(*)(void*);(*static_cast<F**>(p))[0](p);}
}
void Release_Resolve_Ref_ABE(void* p) {
 // IRootClass Release slot 1 (1404c2f00); only self is read.
 if(p){using F=std::uint32_t(*)(void*);(*static_cast<F**>(p))[1](p);}
}
}
namespace leaf {
std::uint32_t Update_Auto_Resolve_ABE(void* self,std::uint8_t force) {
 auto* a=static_cast<Auto_Resolve_ABE*>(self);if(!a->Active)return 0x80670003;
 const auto elapsed_ticks=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-static_cast<std::uint32_t>(a->Start));
 const float elapsed=static_cast<float>(elapsed_ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 const float deadline=*engine::config::Game_Constants_Field<float,0x1594>();
 const float fraction=deadline*0.6666f;
 if(!a->Special && !force && fraction>elapsed)return 0;
 const float remaining=fraction-elapsed;
 if(remaining>0) {
  auto ticks=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*remaining));
  a->Start=static_cast<std::int32_t>(static_cast<std::uint32_t>(a->Start)-static_cast<std::uint32_t>(ticks));
 }
 if(!a->Processed) {
  float loser_rate=*engine::config::Game_Constants_Offset<float>(a->Special?0x1598:0x15a0);
  float winner_rate=*engine::config::Game_Constants_Offset<float>(a->Special?0x159c:0x15a4);
  game_stl::Vector<Resolve_Budget_Record_ABE> budgets[2]{};
  Update_Combat_Effect_Balances_XW(self,&a->Teams[0].Objects,&a->Teams[1].Budget,&budgets[1],a->Teams[0].Player);
  Update_Combat_Effect_Balances_XW(self,&a->Teams[1].Objects,&a->Teams[0].Budget,&budgets[0],a->Teams[1].Player);
  const auto winner=static_cast<std::int32_t>(Compare_Resolve_Strength_MZ(self,&budgets[0],&budgets[1]));
  const auto loser=winner==0?1:0;
  auto* player=static_cast<Resolve_Player_ABE*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),a->Teams[loser].Player));
  const auto enabled=player->Type->Flag_20a8;
  a->Winner=a->Teams[winner].Player;
  void* winner_ref=nullptr;void* loser_ref=nullptr;void* temporary;
  if(a->Teams[winner].Objects.First!=&temporary){winner_ref=*a->Teams[winner].Objects.First;Add_Resolve_Ref_ABE(winner_ref);}
  if(a->Teams[loser].Objects.First!=&temporary){loser_ref=*a->Teams[loser].Objects.First;Add_Resolve_Ref_ABE(loser_ref);}
  temporary=winner_ref;Add_Resolve_Ref_ABE(winner_ref);
  if(Filter_And_Dispatch_References_VU(self,&a->Teams[loser].Objects,enabled==0,&temporary)) {
   // AutoResolveClass slot 5, 14060cf00: self/player, uint32 status ignored.
   using F=std::uint32_t(*)(void*,std::int32_t);reinterpret_cast<F*>(a->Vtable)[5](self,a->Teams[loser].Player);
  }
  double& lb=budgets[loser].First[a->Space?1:0].Values[1];
  double& wb=budgets[winner].First[a->Space?1:0].Values[1];
  const double old_loser=a->Space?a->Teams[loser].Budget->Space:a->Teams[loser].Budget->Ground;
  const double old_winner=a->Space?a->Teams[winner].Budget->Space:a->Teams[winner].Budget->Ground;
  lb=(old_loser-lb)*static_cast<double>(1.0f-loser_rate)+lb;
  wb=(old_winner-wb)*static_cast<double>(1.0f-winner_rate)+wb;
  if(a->Teams[loser].Preserved){Release_Resolve_Ref_ABE(a->Teams[loser].Preserved);a->Teams[loser].Preserved=nullptr;}
  if(!enabled)lb=0;
  for(std::int32_t i=0;i<2;++i) {
   void* killer=i==loser?winner_ref:loser_ref;Add_Resolve_Ref_ABE(killer);
   if(Select_Combat_Survivors_ABB(self,&a->Teams[i].Objects,&budgets[i],reinterpret_cast<void**>(&a->Teams[i].Preserved),i==loser,i,&killer) && i==loser) {
    using F=std::uint32_t(*)(void*,std::int32_t);reinterpret_cast<F*>(a->Vtable)[5](self,a->Teams[i].Player);
   }
  }
  if(a->Teams[loser].Objects.First==a->Teams[loser].Objects.Last && a->Special){a->Special=0;a->Result=-1;}
  if(!a->Space && a->Object && a->Object->Battle)reimpl::original<void(*)(void*,std::int32_t)>(0x1404b7d90)(a->Object->Battle,a->Teams[winner].Player);
  if(a->Teams[loser].Source && a->Teams[winner].State) {
   auto* mode=static_cast<Resolve_Mode_ABE*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
   if(mode && static_cast<Resolve_Mode_ABE*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0))->World) {
    Victory_Record_ABE record;record.Kind=3;record.Player=a->Teams[winner].Player;record.Value=5;record.Zero=0;record.Flags=0;record.Text={};
    mode=static_cast<Resolve_Mode_ABE*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    Begin_Victory_YN(mode->World,&record);
    if(record.Text.First){for(auto* t=record.Text.First;t!=record.Text.Last;++t)game_stl::Tidy(t);game_stl::Free_Storage(&record.Text);}
   }
  }
  a->Processed=1;Release_Resolve_Ref_ABE(loser_ref);Release_Resolve_Ref_ABE(winner_ref);
  for(std::int32_t i=1;i>=0;--i)if(budgets[i].First){
   game_stl::Free_Storage(&budgets[i]);
  }
 }
 if(force || !(*engine::config::Game_Constants_Field<float,0x1594>()>elapsed))return 0x670001u+(a->Special!=0);
 return 0;
}
}
REIMPL_REPLACE(0x14060b930,leaf::Update_Auto_Resolve_ABE);

namespace {
// Map cell records: 28-byte stride, coordinates +18/+1a (1403b8cd0).
struct Terrain_Cell_ABE {std::uint8_t Padding[0x18];std::uint16_t X,Y;};
static_assert(sizeof(Terrain_Cell_ABE)==0x1c);
static_assert(offsetof(Terrain_Cell_ABE,X)==0x18);
static_assert(offsetof(Terrain_Cell_ABE,Y)==0x1a);
struct Terrain_Grid_ABE {std::int32_t Width,Height;float ScaleX,ScaleY;std::uint8_t Padding[8];Terrain_Cell_ABE* Cells;};
static_assert(offsetof(Terrain_Grid_ABE,Width)==0);
static_assert(offsetof(Terrain_Grid_ABE,Height)==4);
static_assert(offsetof(Terrain_Grid_ABE,ScaleX)==8);
static_assert(offsetof(Terrain_Grid_ABE,ScaleY)==0xc);
static_assert(offsetof(Terrain_Grid_ABE,Cells)==0x18);
struct Camera_ABE {
 std::uint8_t Padding[0x10];float Pitch,Yaw;float Position[3];std::uint8_t Gap24[0xc];
 float Minimum[3];std::uint8_t Gap3c[8];float Maximum[3];std::uint8_t Gap50[8];float Default[3];
};
static_assert(offsetof(Camera_ABE,Pitch)==0x10);
static_assert(offsetof(Camera_ABE,Yaw)==0x14);
static_assert(offsetof(Camera_ABE,Position)==0x18);
static_assert(offsetof(Camera_ABE,Minimum)==0x30);
static_assert(offsetof(Camera_ABE,Maximum)==0x44);
static_assert(offsetof(Camera_ABE,Default)==0x58);
struct Environment_ABE {std::uint8_t Padding[0xa0];std::uint32_t Seed;};
static_assert(offsetof(Environment_ABE,Seed)==0xa0);
struct Map_World_ABE {
 void** Vtable;std::uint8_t Gap8[0x48];game_stl::String Filename;
 std::uint8_t Gap70[0x190];void* Progress;
 std::uint8_t Gap208[0x120];Environment_ABE* Environment;Camera_ABE* Camera;void* Terrain;
 std::uint8_t Gap340[0xd8];float Center[3];float Extents[3];
};
static_assert(offsetof(Map_World_ABE,Vtable)==0);
static_assert(offsetof(Map_World_ABE,Filename)==0x50);
static_assert(offsetof(Map_World_ABE,Progress)==0x200);
static_assert(offsetof(Map_World_ABE,Environment)==0x328);
static_assert(offsetof(Map_World_ABE,Camera)==0x330);
static_assert(offsetof(Map_World_ABE,Terrain)==0x338);
static_assert(offsetof(Map_World_ABE,Center)==0x418);
static_assert(offsetof(Map_World_ABE,Extents)==0x424);
void Cell_Coordinates_ABE(Terrain_Cell_ABE* cell,float& x,float& y) {
 const auto& grid=engine::modes::Terrain_Grid();
 x=static_cast<float>(cell->X)*grid.Cell_Width;
 y=static_cast<float>(cell->Y)*grid.Cell_Height;
}
}
namespace leaf {
bool Load_Map_World_ABE(void* self,void* input,std::uint8_t mode,std::int32_t level,std::uint32_t flags) {
 auto* world=static_cast<Map_World_ABE*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 if(level<0)level=5;
 std::uint8_t success=1;bool found=false;
 float lower[3]{},upper[3]{};float minimum=-1.0f,maximum=-1.0f;
 foundation::set_legacy_reference_flag(1);
 const auto total=reader->Get_File_Size();const float progress_limit=(0x1.e66666p-1f);
 const float progress_step=progress_limit/static_cast<float>(total);
 while(reader->Open_Chunk()) {
  const auto id=reader->Cur_Chunk_Id();
  switch(id) {
  case 0x100:success&=static_cast<std::uint8_t>(Load_Environment_Lighting_XQ(world->Environment,reader));found=true;break;
  case 0x101:{
   if(!world->Terrain){void* allocation=game_stl::Game_New(0x2e8);void* terrain=allocation?Construct_Terrain_YZ(allocation):nullptr;
    if(world->Terrain!=terrain){Release_Resolve_Ref_ABE(world->Terrain);world->Terrain=terrain;if(terrain)Add_Resolve_Ref_ABE(terrain);}}
   success&=static_cast<std::uint8_t>(Load_Terrain_ZQ(world->Terrain,reader));found=true;Update_Playable_Bounds_UI(self);break;
  }
  case 0x102:{
   // signature from call site 1403b8ea3: rcx self, rdx reader, r8b=1,
   // r9d level and a dword stack argument; AL contributes to success.
   using F=std::uint8_t(*)(void*,void*,std::uint8_t,std::int32_t,std::uint32_t);
   success&=reinterpret_cast<F*>(world->Vtable)[13](self,reader,1,level,flags);found=true;break;
  }
  case 0x103:
   while(reader->Open_Micro_Chunk()) {
    void* value=nullptr;std::int32_t bytes=4;
    switch(reader->Cur_Micro_Chunk_Id()) {
    case 0:value=&world->Camera->Pitch;break;case 1:value=&world->Camera->Yaw;break;
    case 2:value=&minimum;break;case 3:value=world->Camera->Position;bytes=12;break;
    case 4:value=&maximum;break;case 5:value=lower;bytes=12;break;case 6:value=upper;bytes=12;break;
    default:break;
    }
    if(value)reader->Read(value,bytes,nullptr);reader->Close_Micro_Chunk();
   }break;
  case 0x104:case 0x10a:{
   auto* grid=reinterpret_cast<Terrain_Grid_ABE*>(&engine::modes::Terrain_Grid());
   const auto width=grid->Width,height=grid->Height;
   const auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height));
   const auto unit=id==0x104?1u:4u;
   const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
   const auto bytes=elements>~std::uint64_t{0}/unit?~std::uint64_t{0}:elements*unit;
   auto* storage=static_cast<std::uint8_t*>(reimpl::call<void*>(0x140769c9c,bytes));
   const auto loaded=reader->Read(storage,static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*unit),nullptr);
   auto* cursor=storage;
   for(std::int32_t x=0;x<width;++x)for(std::int32_t y=0;y<height;++y) {
    const auto row=id==0x104?height-1-y:y;
    auto* cell=grid->Cells+static_cast<std::int64_t>(row)*width+x;
    if(!cell)continue;
    std::uint32_t value;
    if(id==0x104){auto v=*cursor++;value=v==0?1u:v==1?2u:v==2?4u:0xffffffffu;}
    else{std::memcpy(&value,cursor,4);cursor+=4;}
    Set_Owner_Flags_SC(cell,value,id==0x104);
    if(world->Terrain) {
     const auto* point=static_cast<const float*>(Scale_Word_Pair_LU(grid,cell));float px=point[0],py=point[1];
     const auto color=Terrain_Cell_Color_CI(self,cell->X,cell->Y);
     std::int32_t gx,gy;
     if(Coordinates_To_Grid_KO(world->Terrain,px+0.5f,py+0.5f,&gx,&gy)&0xff)
      reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::uint32_t)>(0x140136120)(world->Terrain,gx,gy,color);
    }
   }
   reimpl::call<void>(0x140769c94,storage,0);
   Update_Terrain_Region_RG(world->Terrain,0,0,width,height,0,0,1);
   if(id==0x104)engine::modes::Collision_Grid().Dirty=1;
   success&=static_cast<std::uint8_t>(loaded);found=true;break;
  }
  case 0x105:success&=1;found=true;break;
  case 0x109:success&=static_cast<std::uint8_t>(Load_Terrain_Colors_SM(self,reader));found=true;break;
  case 0x10b:{
   // signature from call site 1403b92e5: rcx self, rdx reader, AL read.
   using F=std::uint8_t(*)(void*,void*);success&=reinterpret_cast<F*>(world->Vtable)[46](self,reader);found=true;break;
  }
  case 0x10c:success&=static_cast<std::uint8_t>(Load_Environment_Micros_MZ(world->Camera,reader));found=true;break;
  default:break;
  }
  reader->Close_Chunk();
  if(world->Progress){const float current=static_cast<float>(reader->Get_Position())*progress_step;Invoke_Load_Progress_Callback_AAX(self,progress_limit<current?progress_limit:current);}
 }
 foundation::set_legacy_reference_flag(0);
 if((lower[0]!=0 || lower[1]!=0 || lower[2]!=0) && (upper[0]!=0 || upper[1]!=0 || upper[2]!=0)) {
  for(int i=0;i<3;++i){world->Center[i]=(upper[i]+lower[i])*0.5f;world->Extents[i]=std::fabs(upper[i]-lower[i])*0.5f;}
 }
 auto* grid=reinterpret_cast<Terrain_Grid_ABE*>(&engine::modes::Terrain_Grid());
 const auto width=grid->Width,height=grid->Height;
 for(std::int32_t x=0;x<width;++x)for(std::int32_t y=0;y<height;++y) {
  auto* cell=grid->Cells+static_cast<std::int64_t>(y)*width+x;if(!cell)continue;
  float px,py;Cell_Coordinates_ABE(cell,px,py);
  const bool outside=px<=world->Center[0]-world->Extents[0] || world->Center[0]+world->Extents[0]<=px || py<=world->Center[1]-world->Extents[1] || world->Center[1]+world->Extents[1]<=py;
  reimpl::original<void(*)(void*,std::uint8_t)>(0x14059f110)(cell,outside);
 }
 engine::modes::Collision_Grid().Dirty=1;
 reimpl::original<void(*)(void*)>(0x1405a17d0)(reimpl::original<void*(*)()>(0x1403b7cb0)());
 if(world->Camera) {
  std::uint8_t bounds[0x88];
  // signature from call site 1403b963b: rcx self, rdx local bounds.
  using Bounds=void(*)(void*,void*);reinterpret_cast<Bounds*>(world->Vtable)[63](self,bounds);
  Set_Camera_Bounds(world->Camera,bounds,world->Center);
  if(minimum!=-1){world->Camera->Minimum[0]=minimum;world->Camera->Minimum[1]=minimum;world->Camera->Minimum[2]=0;}
  if(maximum!=-1){world->Camera->Maximum[0]=maximum;world->Camera->Maximum[1]=maximum;world->Camera->Maximum[2]=0;}
  world->Camera->Default[0]=world->Camera->Position[2];world->Camera->Default[1]=world->Camera->Position[2];world->Camera->Default[2]=0;
  Select_Camera_Limits_CB(world->Camera,*engine::config::Game_Constants_Field<std::uint8_t,0x49>(),1);
  Set_Clamped_Fraction_Lerp_AA(world->Camera,1.0f,1);
  Move_Camera_Plane_ND(world->Camera,0,0);Save_Camera_State(world->Camera);
 }
 if(success && found && reader->Get_Filename()) {
  const char* file=reader->Get_Filename();if(std::strlen(file)) {
   file=reader->Get_Filename();leaf::Assign_String_TA(&world->Filename,file,std::strlen(file));
  }
 }
 if(!*engine::modes::Manager_Field<std::uint8_t,0xb0>() && mode!=1) {
  // signature from call site 1403b97a7: rcx self; result ignored.
  using F=void(*)(void*);reinterpret_cast<F*>(world->Vtable)[26](self);
 }else {
  // signature from call site 1403b97c2: rcx self, edx environment seed;
  // r8 is the vtable scratch (rule 6), not a third argument.
  using F=void(*)(void*,std::uint32_t);reinterpret_cast<F*>(world->Vtable)[25](self,world->Environment->Seed);
 }
 Invoke_Load_Progress_Callback_AAX(self,progress_limit);
 return success!=0 && found;
}
REIMPL_REPLACE(0x1403b8cd0,leaf::Load_Map_World_ABE);
}

#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"

namespace {
struct Replay_Record_ABE {std::uint8_t Padding[0xb5];std::uint8_t Special;};
static_assert(offsetof(Replay_Record_ABE,Special)==0xb5);
struct Replay_Game_ABE {void** Vtable;std::uint8_t Gap[0x10];void* Registry;};
static_assert(offsetof(Replay_Game_ABE,Registry)==0x18);
struct Replay_Config_ABE {std::uint8_t Bytes[0x1d8];};
static_assert(sizeof(Replay_Config_ABE)==0x1d8);
struct Replay_List_ABE {void* Vtable;Replay_Config_ABE* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Replay_List_ABE,Data)==8);
static_assert(offsetof(Replay_List_ABE,Count)==0x10);
static_assert(offsetof(Replay_List_ABE,Capacity)==0x14);
Replay_Game_ABE* Replay_Game_Current_ABE(){return *engine::modes::Manager_Field<Replay_Game_ABE*,0x38>();}
}
namespace leaf {
void Start_Selected_Skirmish_ABE() {
 if(*reimpl::at<std::uint8_t>(0x140a61aaf))leaf::Set_Flag_If_Ok_V_Entry(events::Scheduled_Field<void,0x0>(),reimpl::at<void>(0x140a10bc0),0);
 if(!*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)) {
  *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)=1;*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Auxiliary)=1;
  game_stl::String path;auto* built=static_cast<game_stl::String*>(Build_User_Data_Path_UA(&path,engine::saves::Recordings_Name));
  if(built->Capacity-built->Size<13)built=static_cast<game_stl::String*>(Grow_String_Append_SW(built,13,0,"\\AutoSave.rec",13));
  else{auto size=built->Size;built->Size=size+13;auto* data=built->Capacity>=16?built->Pointer:built->Buffer;std::memmove(data+size,"\\AutoSave.rec",13);data[size+13]=0;}
  const auto moved=*built;built->Size=0;built->Capacity=15;built->Buffer[0]=0;
  auto* autosave=engine::application::Startup_Field<game_stl::String >(&engine::application::Startup().Recording_Path);if(autosave->Capacity>=16)game_stl::Deallocate_Bytes(autosave->Pointer,autosave->Capacity+1);*autosave=moved;game_stl::Tidy(&path);
  Rename_And_Clear_Buffers_TX(events::Scheduled_Field<void,0x0>(),reimpl::at<void>(0x140a11908));
  const auto mode=*reimpl::at<std::int32_t>(0x140a118fc);
  if(mode==1)Assign_Internet_Players_WP(events::Scheduled_Field<void,0x150>(),reimpl::at<void>(0x140a11780));
  else if(mode==4) {
   auto* dest=events::Scheduled_Field<Replay_List_ABE,0x150>();auto* source=reimpl::at<Replay_List_ABE>(0x140a119a8);
   if(dest!=source){reimpl::original<void(*)(void*)>(0x14002cc20)(dest);dest->Capacity=source->Capacity;
    const auto capacity=static_cast<std::int32_t>(dest->Capacity<<1)>>1;
    if(capacity){Resize_Internet_Players_UP(dest,capacity,0,1);for(std::int32_t i=0;i<source->Count;++i)Assign_Configuration_TR(dest->Data+i,source->Data+i);dest->Count=source->Count;}}
  }
 }else Rename_And_Clear_Buffers_TX(events::Scheduled_Field<void,0x0>(),reimpl::at<void>(0x140a11908));
 *events::Scheduled_Field<std::uint8_t,0x168>()=1;
 auto mode=*reimpl::at<std::int32_t>(0x140a118fc);
 if(mode==1)::players::Required_Players()=reimpl::at<void>(0x140a11780);
 else if(mode==4)::players::Required_Players()=reimpl::at<void>(0x140a119a8);
 game_stl::WString wide;wide.Buffer[0]=0;wide.Size=0;wide.Capacity=7;
 if(mode==1 || mode==4){auto* text=(mode==1?engine::net::Broadcaster_Field<game_stl::WString>(0x78):reimpl::at<game_stl::WString>(0x140a11948));Assign_Wide_Text_TC(&wide,text->c_str(),text->Size);}
 game_stl::String narrow;Construct_Utf8_From_Wide_BV(&narrow,wide.c_str());
 auto* record=static_cast<Replay_Record_ABE*>(Find_Named_Record_KL(engine::maps::Get(),&narrow));
 if(!record){
  auto* guard=reimpl::at<std::int32_t>(0x140a62078);const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
  auto* blocks=reinterpret_cast<const std::uintptr_t*>(__readgsqword(0x58));auto epoch=*reinterpret_cast<const std::int32_t*>(blocks[index]+0xd4);
  if(*guard>epoch){reimpl::call<void>(0x14076a054,guard);if(*guard==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407e98c0));reimpl::call<void>(0x140769ff4,guard);}}
  *reimpl::at<std::uint8_t>(0x140a11a94)=0;game_stl::String temporary;Construct_Utf8_From_Wide_BV(&temporary,wide.c_str());
  Parse_Map_Header_UX(engine::maps::Get(),&temporary,reimpl::at<void>(0x140a119e0));
  if(*reimpl::at<std::uint8_t>(0x140a11a94))record=reimpl::at<Replay_Record_ABE>(0x140a119e0);
 }
 if(record && record->Special)Remap_Players_And_Objects_AAZ(::players::Primary_Field<void>(),::players::Alternate_Field<void>());
 else Remap_Players_And_Objects_ABB(::players::Primary_Field<void>(),::players::Alternate_Field<void>(),0);
 Reset_Players_And_Colors_AAP(::players::Alternate_Field<void>(),0);
 auto* game=Replay_Game_Current_ABE();
 // Signature from call site 1400ca1ef: rcx game, edx zero, slot 74; result ignored.
 reinterpret_cast<void(*)(void*,std::uint32_t)>(game->Vtable[74])(game,0);game=Replay_Game_Current_ABE();
 // Signature from call site 1400ca1ff: rcx game, slot 73; result ignored.
 reinterpret_cast<void(*)(void*)>(game->Vtable[73])(game);Set_Contained_Render_Color_XA(Replay_Game_Current_ABE()->Registry,1);
 const auto saved=*engine::modes::Manager_Field<std::uint32_t,0xbc>();
 reimpl::original<void(*)(void*,std::uint32_t)>(0x140291d40)(::players::Primary_Field<void>(),saved);
 auto count=[](){auto* v=::players::Primary_Field<game_stl::Vector<void*>>();return static_cast<std::int32_t>(v->Last-v->First);};
 for(std::int32_t i=0;i<count();++i){auto* player=static_cast<Resolve_Player_ABE*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));
  if(player->Type->Flag_20a8){if(*engine::modes::Manager_Field<std::uint32_t,0xdc>()&2)reimpl::original<void(*)(void*,std::uint8_t)>(0x140288810)(player,*reimpl::at<std::int32_t>(0x140a62024)==2);
   if(player->Type->Flag_20a8)Create_Starting_Skirmish_Forces_ZW(Replay_Game_Current_ABE()->Registry,i,static_cast<std::uint8_t>(record && record->Special));}}
 reimpl::original<void(*)(void*,std::uint32_t)>(0x140291d40)(::players::Primary_Field<void>(),saved);
 game=Replay_Game_Current_ABE();
 // Signature from call site 1400ca2f3: rcx game, slot 4; result ignored.
 reinterpret_cast<void(*)(void*)>(game->Vtable[4])(game);Set_View_Position_TA(Replay_Game_Current_ABE()->Registry,0,0,0);Post_Player_Mode_Events_LH();Reset_Cursor_UU();game_stl::Tidy(&narrow);game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x1400c9e10,leaf::Start_Selected_Skirmish_ABE);
}

#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/statics/singletons.hpp"
namespace {
// AIBuildTaskClass, field accesses in 14064aec0; original descriptive names unknown.
struct Build_Object_ABE {void** Vtable;std::uint8_t Gap8[0x30];std::uint8_t Signals[0x18];std::uint32_t Id;std::uint8_t Gap54[0x244];void* Type;std::uint8_t Gap2a0[0x10];Build_Object_ABE* Parent;std::uint8_t Gap2b8[0x7d];std::int8_t Surface,Orbit,Transport;};
static_assert(offsetof(Build_Object_ABE,Signals)==0x38);
static_assert(offsetof(Build_Object_ABE,Id)==0x50);
static_assert(offsetof(Build_Object_ABE,Type)==0x298);
static_assert(offsetof(Build_Object_ABE,Parent)==0x2b0);
static_assert(offsetof(Build_Object_ABE,Surface)==0x335);
static_assert(offsetof(Build_Object_ABE,Orbit)==0x336);
static_assert(offsetof(Build_Object_ABE,Transport)==0x337);
struct Build_Context_ABE {void** Vtable;std::uint8_t Gap8[0x2c];std::int32_t Mode;std::uint8_t Gap38[0x18];void* Manager;};
static_assert(offsetof(Build_Context_ABE,Mode)==0x34);
static_assert(offsetof(Build_Context_ABE,Manager)==0x50);
struct Build_Target_ABE {std::uint8_t Gap[0x28];Build_Context_ABE* Context;};
static_assert(offsetof(Build_Target_ABE,Context)==0x28);
struct Build_Manager_ABE {std::uint8_t Gap[0x38];void* Objects;};
static_assert(offsetof(Build_Manager_ABE,Objects)==0x38);
struct Build_Subcontext_ABE {std::uint8_t Gap[0x68];void* Objects;};
static_assert(offsetof(Build_Subcontext_ABE,Objects)==0x68);
struct Build_Source_ABE {std::uint8_t Gap[0x88];Build_Subcontext_ABE* Subcontext;};
static_assert(offsetof(Build_Source_ABE,Subcontext)==0x88);
struct Build_Owner_ABE {void** Vtable;std::uint8_t Gap[0xe8];Build_Source_ABE* Source;};
static_assert(offsetof(Build_Owner_ABE,Source)==0xf0);
struct Build_Player_ABE {std::uint8_t Gap[0x4c];std::int32_t Id;};
static_assert(offsetof(Build_Player_ABE,Id)==0x4c);
struct Build_Dependency_ABE {std::uint8_t Gap[0x30];std::int32_t Count;};
static_assert(offsetof(Build_Dependency_ABE,Count)==0x30);
struct Build_Path_ABE {void** Vtable;std::uint8_t Gap[0x18];std::uint32_t Flags;};
static_assert(offsetof(Build_Path_ABE,Flags)==0x20);
struct Build_Task_ABE {void** Vtable;std::uint32_t Gap8;std::int32_t Next,Current,Global;const char* StateName;const char* EventName;std::uint8_t Transition;std::uint8_t Gap29[0x17];std::uint8_t Listener[0x28];Build_Object_ABE* Object;Build_Object_ABE* Producer;std::uint64_t Gap78;void* MergeTarget;void* Type;std::uint64_t Gap90;Build_Object_ABE* Destination;Build_Owner_ABE* Owner;std::uint8_t Disabled;std::uint8_t Gapa9[7];Build_Path_ABE* Path;void* Taskforce;Build_Dependency_ABE* Dependency;std::uint8_t Gapc8[0x10];std::uint8_t Allocated,Gapd9,Sync;std::uint8_t Gapdb;float Delay,Remaining;};
static_assert(offsetof(Build_Task_ABE,Next)==0xc);
static_assert(offsetof(Build_Task_ABE,Current)==0x10);
static_assert(offsetof(Build_Task_ABE,Global)==0x14);
static_assert(offsetof(Build_Task_ABE,StateName)==0x18);
static_assert(offsetof(Build_Task_ABE,EventName)==0x20);
static_assert(offsetof(Build_Task_ABE,Transition)==0x28);
static_assert(offsetof(Build_Task_ABE,Listener)==0x40);
static_assert(offsetof(Build_Task_ABE,Object)==0x68);
static_assert(offsetof(Build_Task_ABE,Producer)==0x70);
static_assert(offsetof(Build_Task_ABE,MergeTarget)==0x80);
static_assert(offsetof(Build_Task_ABE,Type)==0x88);
static_assert(offsetof(Build_Task_ABE,Destination)==0x98);
static_assert(offsetof(Build_Task_ABE,Owner)==0xa0);
static_assert(offsetof(Build_Task_ABE,Disabled)==0xa8);
static_assert(offsetof(Build_Task_ABE,Path)==0xb0);
static_assert(offsetof(Build_Task_ABE,Taskforce)==0xb8);
static_assert(offsetof(Build_Task_ABE,Dependency)==0xc0);
static_assert(offsetof(Build_Task_ABE,Allocated)==0xd8);
static_assert(offsetof(Build_Task_ABE,Sync)==0xda);
static_assert(offsetof(Build_Task_ABE,Delay)==0xdc);
static_assert(offsetof(Build_Task_ABE,Remaining)==0xe0);
struct Fleet_Command_ABE {void* Vtable;std::uint32_t Kind;std::uint32_t Gapc;std::uint32_t Header[4];std::uint32_t Code;std::int32_t Player;std::uint32_t Value;std::uint32_t Gap2c;game_stl::Vector<std::uint32_t> Names;std::uint32_t Fields[8];};
static_assert(offsetof(Fleet_Command_ABE,Player)==0x24);
static_assert(offsetof(Fleet_Command_ABE,Names)==0x30);
static_assert(sizeof(Fleet_Command_ABE)==0x68);
Build_Player_ABE* Build_Player_Current_ABE(Build_Task_ABE* task){return reinterpret_cast<Build_Player_ABE*>(reimpl::original<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x1405f7020)(task->Owner->Source,0,0,0));}
Build_Context_ABE* Build_Context_Current_ABE(Build_Task_ABE* task){return static_cast<Build_Target_ABE*>(leaf::Get_Target_Child_Value_UB(task->Owner->Source))->Context;}
void Build_Transition_ABE(Build_Task_ABE* task,std::int32_t state){task->Transition=1;task->Next=state;}
void* Build_Interface_ABE(Build_Object_ABE* object,std::uint32_t id){
 // Signature from call sites 14064b322, 14064b4e4, 14064b54f, 14064b7bc, 14064bb55: rcx receiver, edx id, rax consumed, slot 2.
 return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,id);
}
struct Build_Type_Node_ABE {const void* Name;Build_Type_Node_ABE* Parent;};
static_assert(offsetof(Build_Type_Node_ABE,Parent)==8);
struct Build_Wrapper_ABE {void** Vtable;std::uint64_t Gap8;void** Value;};
static_assert(offsetof(Build_Wrapper_ABE,Value)==0x10);
bool Build_Is_Type_ABE(void* object,std::uintptr_t type) {
 // Signature from call sites 14064bcfc, 14064be03, 14064be5d: rcx receiver, slot 4; full rax used as type-info chain.
 auto** table=*static_cast<void***>(object);auto* node=reinterpret_cast<Build_Type_Node_ABE*(*)(void*)>(table[4])(object);
 for(;node;node=node->Parent)if(engine::lua::Type_Matches(node,type))return true;return false;
}
void Reset_Fleet_Command_ABE(Fleet_Command_ABE& command,bool inlined) {
 Fleet_Command_ABE empty;leaf::Construct_FleetManagementEvent_Entry(&empty);
 if(inlined){for(int i=0;i<4;++i)command.Header[i]=empty.Header[i];command.Kind=empty.Kind;command.Code=empty.Code;command.Player=empty.Player;command.Value=empty.Value;
  reimpl::original<void*(*)(void*,const void*)>(0x14029b2c0)(&command.Names,&empty.Names);for(int i=0;i<7;++i)command.Fields[i]=empty.Fields[i];}
 else leaf::Record100_Copy_Entry(&command,&empty);
 ::engine::modes::Destroy_Indices(&empty.Names);
}
void Execute_Fleet_Pair_ABE(Build_Task_ABE* t,Build_Object_ABE* origin,std::uint32_t via,std::int32_t first,std::int32_t second,bool inlined) {
 Fleet_Command_ABE command;leaf::Construct_FleetManagementEvent_Entry(&command);
 leaf::Set_Object_Reference_Ids(&command,origin->Id,via,t->Object->Id,first,0,0x3fffff,0x3fffff);
 command.Player=Build_Player_Current_ABE(t)->Id;leaf::FleetManagementEvent_Execute_AAU(&command);
 Reset_Fleet_Command_ABE(command,inlined);
 leaf::Set_Object_Reference_Ids(&command,origin->Id,0x3fffff,t->Object->Id,second,0,0x3fffff,0x3fffff);
 command.Player=Build_Player_Current_ABE(t)->Id;leaf::FleetManagementEvent_Execute_AAU(&command);
 ::engine::modes::Destroy_Indices(&command.Names);
}
Build_Object_ABE* Build_Location_ABE(Build_Task_ABE* t,Build_Object_ABE* parent) {
 if(!parent || Build_Context_Current_ABE(t)->Mode!=0)return nullptr;
 return parent->Surface==-1?parent->Parent:parent;
}

}
namespace leaf {
bool Process_Build_Task_ABE(void* self,std::int32_t event,std::int32_t state) {
 auto* t=static_cast<Build_Task_ABE*>(self);if(t->Disabled)return true;
 if(state==t->Global){t->StateName="STATE_Global";return false;}
 switch(state){
 case 1:t->StateName="BUILD_STATE_INIT_TASK";break;
 case 17:t->StateName="BUILD_STATE_WAIT_FOR_CREDITS";break;
 case 18:t->StateName="BUILD_STATE_BUILD_TASK_LIST";break;
 case 2:t->StateName="BUILD_STATE_PRODUCTION_QUEUED";break;
 case 14:t->StateName="BUILD_STATE_PRE_PATH_SEPERATE";break;
 case 22:t->StateName="BUILD_STATE_WAIT_FOR_FREESTORE_ALLOC";break;
 case 3:t->StateName="BUILD_STATE_FREESTORE_ALLOC";break;
 case 23:t->StateName="BUILD_STATE_HIJACK_UNIT";break;
 case 4:t->StateName="BUILD_STATE_GROUND_UNIT_PRODUCTION";break;
 case 5:t->StateName="BUILD_STATE_PRODUCTION_BEGIN";break;
 case 6:t->StateName="BUILD_STATE_PRODUCTION_END";break;
 case 9:t->StateName="BUILD_STATE_DEPENDANT_WAIT";break;
 case 10:t->StateName="BUILD_STATE_FLEET_MERGE";break;
 case 11:t->StateName="BUILD_STATE_PATHING_DEST";break;
 case 15:t->StateName="BUILD_STATE_WAIT_FOR_ALL";break;
 case 19:t->StateName="BUILD_STATE_TRANSPORTS_TO_ORBIT";break;
 case 20:t->StateName="BUILD_STATE_READY_TO_MERGE";break;
 case 16:t->StateName="BUILD_STATE_DO_TASK_FORCE_MERGE";break;
 case 13:t->StateName="BUILD_STATE_JOIN_TASK_FORCE";break;
 case 8:t->StateName="BUILD_STATE_PRODUCTION_FINISHED";break;
 case 7:t->StateName="BUILD_STATE_PRODUCTION_FAILED";break;
 case 21:t->StateName="BUILD_STATE_ALL_FINISHED";break;
 case 24:t->StateName="BUILD_STATE_WAIT_FOR_SYNC_MOVE";break;
 case 25:t->StateName="BUILD_STATE_SYNC_MOVE_COUNTDOWN";break;
 default:return false;
 }
 if(event==1)t->Current=state;
 switch(state){
 case 1:case 10:case 0x15:return false;
 case 0x11:if(event!=2)return false;t->EventName="EVENT_Enter";Build_Transition_ABE(t,0x12);return true;
 case 0x12:if(event!=2)return false;t->EventName="EVENT_Enter";Start_AI_Build_Plan_YL(t);return true;
 case 3:if(event!=2)return false;t->EventName="EVENT_Enter";Build_Transition_ABE(t,6);return true;
 case 0x17:if(event!=2)return false;t->EventName="EVENT_Enter";Resolve_Fleet_Target_ABB(t);return true;
 case 4:if(event!=2)return false;t->EventName="EVENT_Enter";Advance_Fleet_Task_AAY(t);return true;

 case 2:case 5:{
  if(event!=1)return false;t->EventName="EVENT_Update";
  auto* game=Replay_Game_Current_ABE();std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
  // Signature from call site 14064b464: rcx game, slot 28, eax tested.
  if(game)mode=reinterpret_cast<std::int32_t(*)(void*)>(game->Vtable[28])(game);
  if(mode!=0)return true;
  auto* player=Build_Player_Current_ABE(t);
  if(!Population_Has_Capacity_PL(Replay_Game_Current_ABE()->Registry,t->Type,player->Id,0))Build_Transition_ABE(t,7);
  if(!t->Producer)return true;
  if(leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(t->Type),0x5f,-1)){
   auto* part=Build_Interface_ABE(t->Producer,3);if(part){auto count=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8af0)(part,t->Producer);
    auto limit=reimpl::original<std::int32_t(*)(void*,void*)>(0x140372740)(t->Producer->Type,t->Producer);if(count>=limit)Build_Transition_ABE(t,7);}}
  if(!t->Producer)return true;
  if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(t->Type),0x60,-1))return true;
  auto* part=Build_Interface_ABE(t->Producer,3);if(!part)return true;
  auto count=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b10)(part,t->Producer);
  auto limit=reimpl::original<std::int32_t(*)(void*,void*)>(0x140372760)(t->Producer->Type,t->Producer);if(count>=limit)Build_Transition_ABE(t,7);return true;
 }
 case 14:{
  if(event!=2)return false;t->EventName="EVENT_Enter";
  auto* parent=t->Object->Parent;auto* origin=parent->Parent;
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),t->Object?t->Object->Signals:nullptr,t->Listener,5);
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),t->Object?t->Object->Signals:nullptr,t->Listener,6);
  Execute_Fleet_Pair_ABE(t,origin,parent->Id,2,0,true);return true;
 }
 case 22:{
  if(event!=1)return false;t->EventName="EVENT_Update";auto* parent=t->Object->Parent;
  if(!parent || (parent->Surface==-1 && (parent->Orbit==-1 || !parent->Parent)))return true;
  if(Candidate_Already_Handled_NF(static_cast<Build_Manager_ABE*>(Build_Context_Current_ABE(t)->Manager)->Objects,t->Object))return true;
  if(!t->Destination){Increment_Keyed_Entry(t->Owner,reinterpret_cast<std::uint64_t>(t->Type));auto* object=t->Object;Build_Transition_ABE(t,8);
   if(t->Owner->Source->Subcontext->Objects)Remove_Indexed_Object_SO(t->Owner->Source->Subcontext->Objects,object);
   else{auto* manager=static_cast<Build_Manager_ABE*>(Build_Context_Current_ABE(t)->Manager)->Objects;
    // Signature from call site 14064b2bc: rcx manager, rdx object, slot 19; result ignored.
    reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(manager))[19])(manager,object);}return true;}
  if(t->Sync){Build_Transition_ABE(t,24);return true;}
  parent=t->Object->Parent;
  if(t->Object->Transport==-1 || !parent || parent->Surface==-1){auto* part=Build_Interface_ABE(parent,4);if(part){auto count=static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(part,parent));Build_Transition_ABE(t,count>1?14:3);}return true;}
  Build_Transition_ABE(t,4);return true;
 }
 case 6:{
  if(event!=1)return false;t->EventName="EVENT_Update";
  if(t->Producer){Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),t->Producer->Signals,t->Listener,2);Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),t->Producer?t->Producer->Signals:nullptr,t->Listener,4);}
  if(!t->Allocated)Increment_Keyed_Entry(t->Owner,reinterpret_cast<std::uint64_t>(t->Type));Publish_Fleet_Task_AAY(t);return true;
 }
 case 9:if(event!=1)return false;t->EventName="EVENT_Update";if(!t->Dependency->Count)Build_Transition_ABE(t,11);return true;
 case 11:{
  if(event==1){t->EventName="EVENT_Update";
   if(!reimpl::original<std::uint8_t(*)(void*)>(0x1406af3e0)(t->Path))return true;
   if(Build_Location_ABE(t,t->Object->Parent)!=t->Destination){if(t->Sync)reimpl::original<void(*)(void*)>(0x14064ad00)(t);else Build_Transition_ABE(t,7);return true;}
   if(!t->Disabled && t->Object->Transport!=-1){auto* origin=t->Object->Parent->Parent;
    if(origin && Child_Id_Lookup_Then_Flag_Clear(origin,Build_Player_Current_ABE(t),1)){
     auto* part=Build_Interface_ABE(origin,3);
     if(Count_Entries_Without_Flag2_Entry(part,origin)<*engine::config::Game_Constants_Field<std::int32_t,0x10c8>() && (Flag_B9_Or_Linked_2C8_Entry(origin->Type,origin)&0xff))
      events::Try_Land_From_Fleet(origin->Id,t->Object->Parent->Id,t->Object->Id,Build_Player_Current_ABE(t)->Id);}}
   Build_Transition_ABE(t,15);if(t->Path){Release_Resolve_Ref_ABE(t->Path);t->Path=nullptr;}return true;
  }
  if(event!=2)return false;t->EventName="EVENT_Enter";auto* parent=t->Object->Parent;auto* location=Build_Location_ABE(t,parent);
  if(location==t->Destination){Build_Transition_ABE(t,15);return true;}
  if(parent==location){Build_Transition_ABE(t,4);return true;}
  auto* allocation=game_stl::Game_New(0x60);auto* path=allocation?reimpl::original<Build_Path_ABE*(*)(void*)>(0x1406aeb20)(allocation):nullptr;path->Flags=0x808;
  if(t->Path!=path){Release_Resolve_Ref_ABE(t->Path);t->Path=path;Add_Resolve_Ref_ABE(path);}
  const auto flags=(Get_Object_Gate(t->Object)&0xff)?5u:t->Sync?3u:0u;
  auto* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(t->Owner->Source));auto* destination=Wrap_Game_Object_RP(t->Destination,script,1);
  script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(t->Owner->Source));auto* origin=Wrap_Game_Object_RP(parent,script,1);
  Attach_Movement_Hop_AAC(t->Path,t->Owner,origin,destination,flags);return true;
 }
 case 15:if(event!=1)return false;t->EventName="EVENT_Update";if(Check_Evaluator_Keys_UU(t,15))Build_Transition_ABE(t,Build_Context_Current_ABE(t)->Mode?8:19);return true;
 case 19:{
  if(event!=2)return false;t->EventName="EVENT_Enter";auto* parent=t->Object->Parent;
  if(!parent || parent->Surface==-1){Build_Transition_ABE(t,20);return true;}
  auto* part=Build_Interface_ABE(parent,3);if(First_Eligible_Team_Object_Is_Hostile_CC(part,parent)){Build_Transition_ABE(t,7);return true;}
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),t->Object?t->Object->Signals:nullptr,t->Listener,5);
  Execute_Fleet_Pair_ABE(t,parent,0x3fffff,4,0,false);return true;
 }
 case 20:{
  if(event!=1)return false;t->EventName="EVENT_Update";if(!Check_Evaluator_Keys_UU(t,20))return true;
  if(t->MergeTarget){Build_Transition_ABE(t,13);return true;}
  auto* owner=t->Owner;auto* parent=t->Object->Parent;if(!owner || !Build_Is_Type_ABE(owner,0x140a44a40))return true;
  if(!reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x120>(owner)))return true;
  auto* force=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x120>(owner));auto* target=::engine::lua::Wrapped_Object_Value<void*>(force);Build_Transition_ABE(t,target==parent?16:13);return true;
 }
 case 16:{
  if(event==1){t->EventName="EVENT_Update";if(reimpl::original<std::uint8_t(*)(void*)>(0x140512160)(t->Taskforce))Build_Transition_ABE(t,13);return true;}
  if(event!=2)return false;t->EventName="EVENT_Enter";auto* owner=t->Owner;auto** table=owner->Vtable;
  auto* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(owner->Source));
  // Signature from call site 14064bde4: rcx owner, rdx script, r8d zero, slot 23, rax consumed.
  auto* raw=reinterpret_cast<void*(*)(void*,void*,std::uint32_t)>(table[23])(owner,script,0);Build_Wrapper_ABE* wrapper=nullptr;
  if(raw){Add_Resolve_Ref_ABE(raw);if(Build_Is_Type_ABE(raw,0x140a15790)){Add_Resolve_Ref_ABE(raw);wrapper=static_cast<Build_Wrapper_ABE*>(raw);}Release_Resolve_Ref_ABE(raw);}
  raw=*wrapper->Value;bool matches=false;if(raw){Add_Resolve_Ref_ABE(raw);matches=Build_Is_Type_ABE(raw,0x140a2bf80);}
  auto* force=matches?raw:nullptr;if(t->Taskforce!=force){Release_Resolve_Ref_ABE(t->Taskforce);t->Taskforce=force;if(force)Add_Resolve_Ref_ABE(force);}
  Release_Resolve_Ref_ABE(raw);Release_Resolve_Ref_ABE(wrapper);return true;
 }
 case 13:if(event!=1)return false;t->EventName="EVENT_Update";if(Check_Evaluator_Keys_UU(t,13))Build_Transition_ABE(t,8);return true;
 case 8:if(event!=2)return false;t->EventName="EVENT_Enter";reimpl::original<void(*)(void*)>(0x14064ad00)(t);return true;
 case 7:if(event!=2)return false;t->EventName="EVENT_Enter";Remove_Type_From_Command_ZG(t->Owner,t->Type);Remove_Build_Task_From_Lists_PA(static_cast<Build_Manager_ABE*>(Build_Context_Current_ABE(t)->Manager)->Objects,t);reimpl::original<void(*)(void*)>(0x14064ad00)(t);return true;
 case 24:if(event!=1)return false;t->EventName="EVENT_Update";if(Check_Evaluator_Keys_UU(t,24))Build_Transition_ABE(t,25);return true;
 case 25:{
  if(event==1){t->EventName="EVENT_Update";auto* manager=Build_Context_Current_ABE(t)->Manager;
   // Signature from call site 14064c094: rcx manager, slot 3, xmm0 read as float.
   const float elapsed=reinterpret_cast<float(*)(void*)>((*static_cast<void***>(manager))[3])(manager);t->Remaining=t->Remaining-elapsed;
   if(t->Delay>=t->Remaining)Select_Production_Build_State_MP(t);return true;}
  if(event!=2)return false;t->EventName="EVENT_Enter";if(Compute_Path_Travel_Time_UJ(t))Raise_Matching_List_Value_UT(t,t->Delay);else Build_Transition_ABE(t,7);return true;
 }
 default:return false;
 }
}
REIMPL_REPLACE(0x14064aec0,leaf::Process_Build_Task_ABE);
}


#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include <windows.h>
namespace {
struct Space_Battle_Record_ABE {std::uint32_t Object;std::int32_t Attacker,Defender;std::uint8_t Gapc[0x4c];};
static_assert(offsetof(Space_Battle_Record_ABE,Attacker)==4);
static_assert(offsetof(Space_Battle_Record_ABE,Defender)==8);
static_assert(sizeof(Space_Battle_Record_ABE)==0x58);
struct Battle_List_ABE {void* Vtable;Build_Object_ABE** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Battle_List_ABE,Data)==8);
static_assert(offsetof(Battle_List_ABE,Count)==0x10);
static_assert(offsetof(Battle_List_ABE,Capacity)==0x14);
struct Space_Battle_Manager_ABE {std::uint8_t Gap[0x30];leaf_h::IntSpan Timer;std::uint8_t Gap38[0x438];Space_Battle_Record_ABE* Queue;std::int32_t Count;std::uint32_t Capacity;std::uint8_t Gap480[0x198];std::int32_t State;std::uint8_t Gap61c[0x18];std::uint8_t Forced,Retreat;std::uint16_t Gap636;std::int32_t RetreatPlayer;};
static_assert(offsetof(Space_Battle_Manager_ABE,Timer)==0x30);
static_assert(offsetof(Space_Battle_Manager_ABE,Queue)==0x470);
static_assert(offsetof(Space_Battle_Manager_ABE,Count)==0x478);
static_assert(offsetof(Space_Battle_Manager_ABE,Capacity)==0x47c);
static_assert(offsetof(Space_Battle_Manager_ABE,State)==0x618);
static_assert(offsetof(Space_Battle_Manager_ABE,Forced)==0x634);
static_assert(offsetof(Space_Battle_Manager_ABE,Retreat)==0x635);
static_assert(offsetof(Space_Battle_Manager_ABE,RetreatPlayer)==0x638);
struct Battle_Player_ABE {std::uint8_t Gap[0x4c];std::int32_t Id;std::uint8_t Gap50[0x12];std::uint8_t Human;std::uint8_t Gap63[5];void* Faction;std::uint8_t Gap70[0x110];std::uint8_t Ready;};
static_assert(offsetof(Battle_Player_ABE,Id)==0x4c);
static_assert(offsetof(Battle_Player_ABE,Human)==0x62);
static_assert(offsetof(Battle_Player_ABE,Faction)==0x68);
static_assert(offsetof(Battle_Player_ABE,Ready)==0x180);
struct Battle_Owned_Object_ABE {std::uint8_t Gap[0x58];std::int32_t Player;};
static_assert(offsetof(Battle_Owned_Object_ABE,Player)==0x58);
struct Battle_Visibility_ABE {void* Vtable;std::uint32_t Id;std::uint32_t Padding;void* Player;};
static_assert(offsetof(Battle_Visibility_ABE,Id)==8);
static_assert(offsetof(Battle_Visibility_ABE,Player)==0x10);
static_assert(sizeof(Battle_Visibility_ABE)==0x18);
// Borrowed encounter object. The registry owns it; every queued encounter
// selects its actual object before processing (original b15680).
void*& Current_Battle_Storage_ABE(){static void* object=nullptr;return object;}
Build_Object_ABE* Current_Battle_ABE(){return static_cast<Build_Object_ABE*>(Current_Battle_Storage_ABE());}
Battle_Player_ABE* Battle_Player_For_ABE(std::int32_t id){return static_cast<Battle_Player_ABE*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id));}
bool Battle_Multiplayer_ABE(){return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());}
void Notify_Battle_Closed_ABE(){
 // Signatures from call sites 1402b9451/1402b946b, 1402b9ec5/1402b9ed7 and 1402ba08f/1402ba0a1: no defined arguments, AL tested for predicate, action return ignored.
 auto predicate=*engine::ui::Game_Callback_Field<bool(*)()>(0x140b155f8);if(predicate && predicate()){auto callback=*engine::ui::Game_Callback_Field<void(*)()>(0x140b15600);if(callback)callback();}
}
void Open_Space_Battle_ABE(Space_Battle_Manager_ABE* manager){
 const auto defender=manager->Queue->Defender;auto* battle=Current_Battle_ABE();
 // Signature from call sites 1402b94bd/1402b9d11: ecx mode, edx 2, r8 battle, r9d defender, three zero qword stack arguments.
 auto callback=*engine::ui::Game_Callback_Field<void(*)(std::uint32_t,std::uint32_t,void*,std::int32_t,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x140b15648);
 if(callback)callback(*engine::modes::Manager_Field<std::uint32_t,0x18>(),2,battle,defender,0,0,0);
 else leaf::Load_Tactical_Map_AAX(engine::modes::Manager_Field<void,0x0>(),2,battle,static_cast<std::uint32_t>(defender),nullptr,1);
}
void Notify_Battle_Objects_ABE(Battle_List_ABE* list){
 for(std::int32_t i=0;i<list->Count;++i){auto* object=list->Data[i];if(!object)continue;
  if(object->Orbit==-1)reimpl::original<bool(*)(void*,void*)>(0x14039fe00)(object,Current_Battle_ABE());
  else{leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signals,0x11,reinterpret_cast<std::uintptr_t>(Current_Battle_ABE()));
   Battle_List_ABE children;engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);children.Data=nullptr;children.Count=0;children.Capacity=0;
   leaf::Append_Contained_Objects_CF(object,&children,1);
   for(std::int32_t n=0;n<children.Count;++n)if(children.Data[n])reimpl::original<bool(*)(void*,void*)>(0x14039fe00)(children.Data[n],Current_Battle_ABE());
   engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);
   if(children.Data){if(children.Capacity&0x80000000){auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,children.Data);}else game_stl::Game_Delete(children.Data,0);}
  }
 }
}
struct Battle_Result_Type_ABE {std::uint8_t Gap[0x13];std::uint8_t Hero;std::uint8_t Gap14[0x12c];game_stl::WString Name;};
static_assert(offsetof(Battle_Result_Type_ABE,Hero)==0x13);
static_assert(offsetof(Battle_Result_Type_ABE,Name)==0x140);
struct Battle_Result_Item_ABE {Battle_Result_Type_ABE* Type;std::int32_t Owner;std::uint32_t Padding;};
static_assert(offsetof(Battle_Result_Item_ABE,Owner)==8);
static_assert(sizeof(Battle_Result_Item_ABE)==0x10);
struct Battle_Results_ABE {void* Vtable;Battle_Result_Item_ABE* First;Battle_Result_Item_ABE* Last;};
static_assert(offsetof(Battle_Results_ABE,First)==8);
static_assert(offsetof(Battle_Results_ABE,Last)==0x10);
struct Battle_Faction_Name_ABE {std::uint8_t Gap[0x68];game_stl::WString Name;};
static_assert(offsetof(Battle_Faction_Name_ABE,Name)==0x68);
struct Battle_Game_Story_ABE {std::uint8_t Gap[0xa0];std::uint8_t Story[8];};
static_assert(offsetof(Battle_Game_Story_ABE,Story)==0xa0);
void* Auto_Resolve_Current_ABE(){return *engine::simulation::Auto_Resolve_Field<void*,0x0>();}
void Auto_Resolve_Clear_ABE(){auto* resolve=Auto_Resolve_Current_ABE();
 // Signature from call site 1402b9dd0: rcx AutoResolveClass, slot 1, no return consumed.
 reinterpret_cast<void(*)(void*)>((*static_cast<void***>(resolve))[1])(resolve);
}
void Auto_Resolve_Add_ABE(void* object){auto* resolve=Auto_Resolve_Current_ABE();
 // Signature from call sites 1402b9df3/1402b9e24/1402b9e8c: rcx AutoResolveClass, rdx object, slot 3, result ignored.
 reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(resolve))[3])(resolve,object);
}
void Auto_Resolve_End_ABE(){auto* resolve=Auto_Resolve_Current_ABE();
 // Signature from call sites 1402b9eb6/1402ba009: rcx AutoResolveClass, slot 7, result ignored.
 reinterpret_cast<void(*)(void*)>((*static_cast<void***>(resolve))[7])(resolve);
}
std::int32_t Auto_Resolve_Special_ABE(){auto* resolve=Auto_Resolve_Current_ABE();
 // Signature from call sites 1402b9f45/1402ba05d: rcx AutoResolveClass, slot 21, eax compared / passed.
 return reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(resolve))[21])(resolve);
}
std::int32_t Auto_Resolve_Winner_ABE(){auto* resolve=Auto_Resolve_Current_ABE();
 // Signature from call sites 1402ba0ad/1402ba0ef: rcx AutoResolveClass, slot 10, eax player ID.
 return reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(resolve))[10])(resolve);
}
Battle_Results_ABE* Auto_Resolve_Results_ABE(void* resolve){auto** table=*static_cast<void***>(resolve);
 // Signature from call sites 1402ba144/1402ba14f and 1402ba5de/1402ba5e9: slot29 rcx -> eax, then slot30 rcx plus edx result -> rax pointer.
 const auto id=reinterpret_cast<std::uint32_t(*)(void*)>(table[29])(resolve);
 return reinterpret_cast<Battle_Results_ABE*(*)(void*,std::uint32_t)>(table[30])(resolve,id);
}
void Replace_Battle_Marker_ABE(game_stl::WString* text,const void* replacement,std::uint32_t index){
 // Shared declaration omits the R8D marker number used by the original.
 reimpl::original<void(*)(void*,const void*,std::uint32_t)>(0x140201290)(text,replacement,index);
}
void Queue_Battle_Message_ABE(game_stl::WString* text){float color[4];auto* out=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,24,39,255);
 leaf::Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),text,out,0,nullptr);
}
void Report_Space_Battle_Result_ABE(Space_Battle_Manager_ABE* manager){
 auto* winner=Battle_Player_For_ABE(Auto_Resolve_Winner_ABE());auto* game=static_cast<Battle_Game_Story_ABE*>(*engine::modes::Manager_Field<void*,0x38>());leaf::Story_Won_Space_Battle(game->Story,Current_Battle_ABE(),winner);
 auto* previous=manager->Queue;auto winner_id=Auto_Resolve_Winner_ABE();auto* loser=Battle_Player_For_ABE(winner_id==previous->Defender?manager->Queue->Attacker:manager->Queue->Defender);
 game=static_cast<Battle_Game_Story_ABE*>(*engine::modes::Manager_Field<void*,0x38>());leaf::Story_Lost_Space_Battle(game->Story,Current_Battle_ABE(),loser);
 auto* resolve=Auto_Resolve_Current_ABE();auto* results=Auto_Resolve_Results_ABE(resolve);
 auto* current=static_cast<Battle_Player_ABE*>(leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>()));auto friendly=current->Id;auto enemy=manager->Queue->Defender;bool involved=false;
 if(enemy==friendly){involved=true;enemy=manager->Queue->Attacker;}else if(friendly==manager->Queue->Attacker)involved=true;else{friendly=winner->Id;enemy=loser->Id;}
 const auto loser_id=loser->Id;
 for(std::int32_t i=1;i<manager->Count;++i)if(manager->Queue[i].Defender==loser->Id)manager->Queue[i].Defender=winner->Id;
 std::uint32_t friendly_losses=0,enemy_losses=0;
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(results->Last-results->First);++i){
  auto* item=results->First+i;if(item->Owner==friendly)++friendly_losses;if(item->Owner==enemy)++enemy_losses;
  if(item->Type->Hero){
   auto* localized=static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_AR_HERO_LOSS"));game_stl::WString message;message.Size=0;message.Capacity=0;message.Pointer=nullptr;
   const auto length=localized->Size;const auto* data=localized->c_str();
   if(length<8){std::memcpy(message.Buffer,data,16);message.Capacity=7;}
   else{auto capacity=length|7;if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
    message.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&message,capacity+1));std::memmove(message.Pointer,data,static_cast<std::size_t>(length*2+2));message.Capacity=capacity;}
   message.Size=length;
   Replace_Battle_Marker_ABE(&message,&results->First[i].Type->Name,0);Replace_Battle_Marker_ABE(&message,&static_cast<Battle_Result_Type_ABE*>(Current_Battle_ABE()->Type)->Name,1);Queue_Battle_Message_ABE(&message);game_stl::Tidy(&message);
  }
 }
 const char* key;
 if(loser_id==friendly){if(static_cast<std::int32_t>(friendly_losses)>static_cast<std::int32_t>(enemy_losses*3u))key="TEXT_AR_SPACE_LOSS_MAJOR";else key=static_cast<std::int32_t>(friendly_losses)>static_cast<std::int32_t>(enemy_losses)?"TEXT_AR_SPACE_LOSS_REGULAR":"TEXT_AR_SPACE_LOSS_MINOR";}
 else{if(static_cast<std::int32_t>(enemy_losses)>static_cast<std::int32_t>(friendly_losses*3u))key="TEXT_AR_SPACE_WIN_MAJOR";else key=static_cast<std::int32_t>(enemy_losses)>static_cast<std::int32_t>(friendly_losses)?"TEXT_AR_SPACE_WIN_REGULAR":"TEXT_AR_SPACE_WIN_MINOR";}
 char name[0x120];leaf::Format_Narrow_Unbounded_Flagged_IY(name,key);const bool show=involved || leaf::Can_Produce_Space_Fallback_QL(Current_Battle_ABE(),-1);
 current=Battle_Player_For_ABE(friendly);auto* localized=static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),name));const auto* text=localized->c_str();
 game_stl::WString message;message.Buffer[0]=0;message.Size=0;message.Capacity=7;leaf::Assign_Wide_Text_TC(&message,text,std::wcslen(text));
 game_stl::WString count;count.Buffer[0]=0;count.Size=0;count.Capacity=7;leaf::Format_Wide_String_TZ(&count,L"%d",friendly_losses);
 Replace_Battle_Marker_ABE(&message,&static_cast<Battle_Faction_Name_ABE*>(current->Faction)->Name,0);Replace_Battle_Marker_ABE(&message,&static_cast<Battle_Result_Type_ABE*>(Current_Battle_ABE()->Type)->Name,1);Replace_Battle_Marker_ABE(&message,&count,2);
 if(show){Queue_Battle_Message_ABE(&message);if(involved){
   // Signature from call site 1402ba5b5: rcx WString local, return ignored; callback is unconditional after mode check.
   if(Battle_Multiplayer_ABE())(*engine::ui::Game_Callback_Field<void(*)(void*)>(0x140b15660))(&message);
   if(!manager->Retreat && !Battle_Multiplayer_ABE()){
    // Signature from call site 1402ba5f2: rcx result record from slots29/30, return ignored.
    auto* report=Auto_Resolve_Results_ABE(resolve);(*engine::ui::Game_Callback_Field<void(*)(void*)>(0x140b15658))(report);
   }
  }}
 game_stl::Tidy(&count);game_stl::Tidy(&message);
}

}
namespace leaf {
void Process_Space_Battle_ABE(void* self,void* first,void* second){
 auto* manager=static_cast<Space_Battle_Manager_ABE*>(self);auto* attackers=static_cast<Battle_List_ABE*>(first);auto* defenders=static_cast<Battle_List_ABE*>(second);auto* record=manager->Queue;
 if(manager->Count>0)Current_Battle_Storage_ABE()=::collision::Find_Object_By_Id(self,record->Object);
 if(!Has_Opposing_Active_Forces_OG(self,record)){
  auto* object=Current_Battle_ABE();Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->Signals:nullptr,0x11,reinterpret_cast<std::uintptr_t>(Current_Battle_ABE()));Record_Command_Bar_Object_LX(engine::ui::Command_Bar_At<void,0x140b27f60>(),Current_Battle_ABE());
  if(manager->Count>0){auto left=manager->Count-1;if(left){if(manager->Capacity&0x80000000)std::memmove(manager->Queue,manager->Queue+1,static_cast<std::size_t>(left)*0x58);else for(std::int32_t i=0;i<left;++i)reimpl::original<void*(*)(void*,const void*)>(0x14029b350)(manager->Queue+i,manager->Queue+i+1);}--manager->Count;}
  Consolidate_Fleet_Squadrons_AAL(self,reinterpret_cast<std::uintptr_t>(first),Current_Battle_ABE());Consolidate_Fleet_Squadrons_AAL(self,reinterpret_cast<std::uintptr_t>(second),Current_Battle_ABE());
  if(*engine::modes::Manager_Field<std::int32_t,0x2c>()>0 && manager->State!=-1)Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);manager->State=-1;Notify_Battle_Closed_ABE();return;
 }
 if(manager->State==0)return;
 if(manager->State==3){Open_Space_Battle_ABE(manager);return;}
 if(manager->State==-1){Notify_Battle_Objects_ABE(attackers);Notify_Battle_Objects_ABE(defenders);manager->State=4;auto* object=Current_Battle_ABE();Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->Signals:nullptr,0x11,reinterpret_cast<std::uintptr_t>(Current_Battle_ABE()));return;}
 if(manager->State==4){
  auto* attacker=Battle_Player_For_ABE(manager->Queue->Attacker);
  // 1402b97af is 48 8B C8 (mov rcx, rax): preserve the full player pointer.
  if( ::players::Control_Source_Present<bool, const void*>(attacker)){
   Battle_Visibility_ABE visibility;engine::signals::Install_Visibility_Data(&visibility);visibility.Id=0x70;visibility.Player=attacker;auto* object=Current_Battle_ABE();Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->Signals:nullptr,0xe,reinterpret_cast<std::uintptr_t>(&visibility));
  }
  bool human_battle=false,requires_vote=false;
  bool choose=true;
  if(Battle_Multiplayer_ABE()){auto* defender=Battle_Player_For_ABE(manager->Queue->Defender);attacker=Battle_Player_For_ABE(manager->Queue->Attacker);if(attacker && defender && (!attacker->Human || !defender->Human)){human_battle=true;choose=false;}}
  if(choose){requires_vote=reimpl::original<bool(*)(void*,void*)>(0x1404472a0)(engine::tutorial::Field<void>(0x0),Current_Battle_ABE());
   if(*engine::modes::Manager_Field<std::uint32_t,0xdc>()&0x20){if(!requires_vote)requires_vote=*engine::modes::Manager_Field<std::int32_t,0xc8>()==1;human_battle=*engine::modes::Manager_Field<std::int32_t,0xc8>()==0;}}
  bool local=false;manager->Forced=0;
  if(!Battle_Multiplayer_ABE()){
   auto* current=manager->Queue;
   if(Current_Pointer_Field_4C(::players::Primary_Field<void>())==current->Defender || (current=manager->Queue,Current_Pointer_Field_4C(::players::Primary_Field<void>())==current->Attacker)){Collect_Unattached_Type_Ids_NP(engine::tutorial::Field<void>(0x0),Current_Battle_ABE());local=true;}
   manager->Retreat=0;
   const auto ratio=*engine::config::Game_Constants_Field<float,0x1588>();
   if(ratio!=0.0f){
    const float attack=Sum_Owner_Fleet_Values_VR(self,reinterpret_cast<const std::int32_t*>(manager->Queue),1,1);auto* entry=manager->Queue;float defense=0;
    auto* object=::collision::Find_Object_By_Id(self,entry->Object);
    if(object){auto* fleets=static_cast<Battle_List_ABE*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));auto owner=entry->Attacker;
     if(fleets)for(std::int32_t i=0;i<fleets->Count;++i){auto* fleet=fleets->Data[i];if(fleet && reinterpret_cast<Battle_Owned_Object_ABE*>(fleet)->Player==owner)defense=defense+Get_Fleet_Size_VO(fleet,1);}}
    // MINSS/MAXSS select their second operand on unordered or equal inputs.
    const float lower=defense<attack?defense:attack;const float upper=defense>attack?defense:attack;
    if(upper>lower*ratio && !requires_vote){manager->RetreatPlayer=attack>defense?manager->Queue->Attacker:manager->Queue->Defender;
     auto* fleets=static_cast<Battle_List_ABE*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(Current_Battle_ABE()));bool selectable=false;
     for(std::int32_t i=0;i<fleets->Count;++i){auto* fleet=fleets->Data[i];if(reinterpret_cast<Battle_Owned_Object_ABE*>(fleet)->Player==manager->RetreatPlayer && Find_Selectable_In_Hierarchy_VM(fleet,nullptr)){manager->Retreat=0;manager->RetreatPlayer=-1;selectable=true;break;}}
     if(!selectable)manager->Retreat=1;
    }
   }
   if(!local || manager->Retreat || *player_profile::Field<std::uint8_t>(&PlayerProfileClass::AutoResolve)){manager->State=6;manager->Forced=1;Store_Pair_With_Global_Base(&manager->Timer,0);}
  }else{if(*engine::modes::Manager_Field<std::int32_t,0xc8>()==0)manager->Forced=1;if(human_battle || manager->Forced){manager->State=6;manager->Forced=1;Store_Pair_With_Global_Base(&manager->Timer,0);}}
  if(!manager->Forced){
   if(human_battle){
    // Signature from call site 1402b9d3f: no defined arguments; AL tested.
    auto predicate=*engine::ui::Game_Callback_Field<bool(*)()>(0x140b155f8);
    if(predicate && !predicate()){
     // Signature from call site 1402b9d5e: rcx/r dx are the two lists; result ignored.
     auto callback=*engine::ui::Game_Callback_Field<void(*)(void*,void*)>(0x140b15608);if(callback){manager->State=5;callback(first,second);}
     Set_Registry_Value_And_Scaled(&manager->Timer,*engine::config::Game_Constants_Field<float,0x118>());if(*engine::modes::Manager_Field<std::int32_t,0x2c>()<1)reimpl::original<std::int32_t(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());
    }
   }else if(requires_vote || !(*engine::modes::Manager_Field<std::uint32_t,0xdc>()&0x20) || *engine::modes::Manager_Field<std::int32_t,0xc8>()==2){
    Collect_Battle_Sides_UB(self,first,second,nullptr,1);
    if((!(*engine::modes::Manager_Field<std::uint32_t,0xdc>()&0x20) || *engine::modes::Manager_Field<std::int32_t,0xc8>()!=0) && *engine::config::Game_Constants_Field<std::uint8_t,0x118a1>() && manager->Count>0){
     bool vote=false;
     if(Battle_Multiplayer_ABE()){auto* defender=Battle_Player_For_ABE(manager->Queue->Defender);auto* attack_player=Battle_Player_For_ABE(manager->Queue->Attacker);vote=defender && attack_player && defender->Human && defender->Ready && attack_player->Human && attack_player->Ready;}
     else{auto* current=manager->Queue;vote=current->Defender==Current_Pointer_Field_4C(::players::Primary_Field<void>());if(!vote){current=manager->Queue;vote=current->Attacker==Current_Pointer_Field_4C(::players::Primary_Field<void>());}}
     if(!vote){Open_Space_Battle_ABE(manager);return;}
     manager->State=0;reimpl::original<std::int32_t(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());Begin_Pending_Battle_AAM(engine::modes::Manager_Field<void,0x0>(),0x3fffff,0);GameMode_Initialize_Vote(engine::modes::Manager_Field<void,0x0>(),"PENDING_TACTICAL_BATTLE_VOTE");return;
    }
   }else{
    // Signature from call sites 1402b9b7f/1402b9ba5: predicate has no defined arguments; action gets ecx=2.
    auto predicate=*engine::ui::Game_Callback_Field<bool(*)()>(0x140b15640);if(predicate && !predicate()){
     auto callback=*engine::ui::Game_Callback_Field<void(*)(std::uint32_t)>(0x140b15638);if(callback){manager->State=5;callback(2);Collect_Battle_Sides_UB(self,first,second,nullptr,1);if(*engine::modes::Manager_Field<std::int32_t,0x2c>()<1)reimpl::original<std::int32_t(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());}}
   }
  }
 }

 if(manager->State==5)return;
 if(manager->State==6){manager->State=7;if(*engine::modes::Manager_Field<std::int32_t,0x2c>()<1)reimpl::original<std::int32_t(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());Auto_Resolve_Clear_ABE();
  for(std::int32_t i=0;i<attackers->Count;++i)Auto_Resolve_Add_ABE(attackers->Data[i]);for(std::int32_t i=0;i<defenders->Count;++i)Auto_Resolve_Add_ABE(defenders->Data[i]);
  auto* object=(attackers->Count>0?attackers:defenders)->Data[0];auto* part=object?Build_Interface_ABE(object,4):nullptr;if(part)Add_Resolve_Ref_ABE(part);
  struct Planet_Interface_ABE {std::uint8_t Gap[0x28];void* Owner;};static_assert(offsetof(Planet_Interface_ABE,Owner)==0x28);
  Current_Battle_Storage_ABE()=reimpl::original<void*(*)(void*,void*)>(0x140432c40)(part,static_cast<Planet_Interface_ABE*>(part)->Owner);Auto_Resolve_Add_ABE(Current_Battle_ABE());
  auto* resolve=Auto_Resolve_Current_ABE();
  // Signature from call site 1402b9ea4: rcx AutoResolveClass, edx attacker ID, slot4, signed EAX tested.
  const auto result=reinterpret_cast<std::int32_t(*)(void*,std::int32_t)>((*static_cast<void***>(resolve))[4])(resolve,manager->Queue->Attacker);
  if(result<0){Auto_Resolve_End_ABE();Notify_Battle_Closed_ABE();auto* player=Battle_Player_For_ABE(manager->Queue->Attacker);if( ::players::Control_Source_Present<bool, const void*>(player))Notify_Owner_Visibility_VR(Current_Battle_ABE(),player);manager->State=-1;}
  // Signature from call site 1402b9f1a: rcx interface, slot1 release, result ignored; no null check in original.
  reinterpret_cast<void(*)(void*)>((*static_cast<void***>(part))[1])(part);
 }
 if(manager->State==7 && leaf_h::Span_Sum_Within_Global_Limit(&manager->Timer)){
  const auto special=Auto_Resolve_Special_ABE();const float interval=*engine::config::Game_Constants_Field<float,0x11c>();Set_Registry_Value_And_Scaled(&manager->Timer,special!=-1?interval/3.0f:interval);
  if(manager->Retreat){auto* resolve=Auto_Resolve_Current_ABE();
   // Signature from call site 1402b9f82: rcx AutoResolveClass, edx retreat player, slot5; result ignored.
   reinterpret_cast<void(*)(void*,std::int32_t)>((*static_cast<void***>(resolve))[5])(resolve,manager->RetreatPlayer);}
  do{auto* resolve=Auto_Resolve_Current_ABE();
   // Signature from call site 1402b9f9a: rcx AutoResolveClass, movzx edx forced byte, slot6; EAX status consumed.
   const auto status=reinterpret_cast<std::uint32_t(*)(void*,std::uint32_t)>((*static_cast<void***>(resolve))[6])(resolve,manager->Forced);
   // Signature from call sites 1402b9fab/1402b9fbd: predicate has no defined args; action target occupies RCX only as call scratch, no args.
   auto predicate=*engine::ui::Game_Callback_Field<bool(*)()>(0x140b155f8);if(predicate && predicate()){auto callback=*engine::ui::Game_Callback_Field<void(*)()>(0x140b15610);if(callback)callback();}
   if(status>0x670000 && static_cast<std::int32_t>(status)<0x670003){manager->State=-1;auto* player=Battle_Player_For_ABE(manager->Queue->Attacker);Auto_Resolve_End_ABE();Consolidate_Fleet_Squadrons_AAL(self,reinterpret_cast<std::uintptr_t>(first),Current_Battle_ABE());Consolidate_Fleet_Squadrons_AAL(self,reinterpret_cast<std::uintptr_t>(second),Current_Battle_ABE());
    if( ::players::Control_Source_Present<bool, const void*>(player))Notify_Owner_Visibility_VR(Current_Battle_ABE(),player);if(status==0x670002)Evacuate_Owner_Fleets_AAM(self,Current_Battle_ABE(),Auto_Resolve_Special_ABE());Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);Notify_Battle_Closed_ABE();Report_Space_Battle_Result_ABE(manager);return;}
  }while(manager->Forced);
 }

}
}

REIMPL_REPLACE(0x1402b92e0,leaf::Process_Space_Battle_ABE);
