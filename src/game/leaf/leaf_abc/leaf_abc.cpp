#include "game/io/script_probe_scope.hpp"
#include "game/lua/script/chunk_cache.hpp"
#include "game/render/texture_scratch.hpp"
#include "game/ui/staging_menu.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/signals/invasion_result.hpp"
#include "game/application/background_pointer.hpp"
#include "game/input/mouse_command_maps.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/saves/path_storage.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_v/configuration_flags.hpp"
#include "game/leaf/leaf_ba/minimap_refresh.hpp"
#include "game/story/queued_events.hpp"
#include "game/players/index_lookup.hpp"
#include "game/players/ship_names.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/ui/notifications.hpp"
#include "game/maps/catalog.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ai/the_ai.hpp"
#include "game/render/radar_database.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/ui/tooltip.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/render/window_state.hpp"
#include "game/render/startup_window.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/saves/object_id.hpp"
#include <cstdio>
#include "game/foundation/save_load_state.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/storage.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/audio/sfx_persistence.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/input/mouse_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include <memory>
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/text/font_manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/render/global_colors.hpp"
#include "game/profile/player_profile.hpp"
#include "game/foundation/processor_power.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/multisample_quality.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
// Original names unknown; layouts follow the named instruction offsets.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include <emmintrin.h>
namespace {
struct Game_ABC { void** VTable; std::uint8_t Pad08[0x10]; void* Registry; };
static_assert(offsetof(Game_ABC, Registry)==0x18);
struct Story_ABC { std::uint8_t Pad[0x660]; std::uint8_t Active; };
static_assert(offsetof(Story_ABC,Active)==0x660);
struct Story_Node_ABC { Story_Node_ABC* Next; std::uint8_t Pad[0x10]; Story_ABC* Story; };
static_assert(offsetof(Story_Node_ABC,Story)==0x18);
struct Story_Owner_ABC { std::uint8_t Pad[0x68]; Story_Node_ABC* Head; };
static_assert(offsetof(Story_Owner_ABC,Head)==0x68);
struct Event_ABC { std::int32_t Kind; std::uint8_t Pad[4]; game_stl::String Name; std::uint8_t Pad28[0x80]; std::uint32_t State; };
static_assert(offsetof(Event_ABC,Name)==8);
static_assert(offsetof(Event_ABC,State)==0xa8);
struct Planet_ABC { std::uint8_t Pad[0x13c]; std::uint32_t Player; };
static_assert(offsetof(Planet_ABC,Player)==0x13c);
struct Type_ABC { std::uint8_t Pad[0x83]; std::uint8_t Attackable; std::uint8_t Pad84[0x74]; game_stl::String Name; };
static_assert(offsetof(Type_ABC,Attackable)==0x83);
static_assert(offsetof(Type_ABC,Name)==0xf8);
struct Timers_ABC { std::uint8_t Pad[0x318]; std::int32_t Remaining; std::int32_t Delay; std::uint8_t Pad320[0x18]; std::int32_t Highlight; };
static_assert(offsetof(Timers_ABC,Remaining)==0x318);
static_assert(offsetof(Timers_ABC,Delay)==0x31c);
static_assert(offsetof(Timers_ABC,Highlight)==0x338);
struct Object_ABC { void** VTable; std::uint8_t Pad08[0x70]; float Position[3]; std::uint8_t Pad84[0x34]; Planet_ABC* Planet; std::uint8_t Padc0[0x40]; Timers_ABC* Timers; std::uint8_t Pad108[0x190]; Type_ABC* Type; std::uint8_t Pad2a0[0x101]; std::uint8_t Flags; };
static_assert(offsetof(Object_ABC,Position)==0x78);
static_assert(offsetof(Object_ABC,Planet)==0xb8);
static_assert(offsetof(Object_ABC,Timers)==0x100);
static_assert(offsetof(Object_ABC,Type)==0x298);
static_assert(offsetof(Object_ABC,Flags)==0x3a1);
struct Highlight_ABC { void** VTable; std::uint8_t Pad08[0x1d4]; std::int32_t Period; std::uint8_t Pad1e0[0x48]; float Delay; };
static_assert(offsetof(Highlight_ABC,Period)==0x1dc);
static_assert(offsetof(Highlight_ABC,Delay)==0x228);
struct Proximity_ABC { std::uint8_t Pad[0x360]; game_stl::String* First; game_stl::String* Last; };
static_assert(offsetof(Proximity_ABC,First)==0x360);
static_assert(offsetof(Proximity_ABC,Last)==0x368);
struct Results_ABC { void* VTable; void** Items; std::int32_t Count; };
static_assert(offsetof(Results_ABC,Items)==8);
static_assert(offsetof(Results_ABC,Count)==0x10);
Game_ABC* Current_Game_ABC() { return *engine::modes::Manager_Field<Game_ABC*,0x38>(); }
bool Tactical_ABC() { return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()); }
std::int32_t Game_Mode_ABC() {
 auto* game=Current_Game_ABC();
 // Signature from call site 0x14062ee65: rcx is defined; eax is consumed.
 return game ? reinterpret_cast<std::int32_t(*)(void*)>(game->VTable[28])(game) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
}
}
namespace leaf {
void Dispatch_Global_Mouse_Command_ABC(std::int32_t command,const float* mouse,void* object,void* ability) {
 Dispatch_Mouse_Command_AAY(engine::ui::HUD_Field<void,0x0>(),command,mouse,object,ability);
}
REIMPL_REPLACE(0x140037cb0,leaf::Dispatch_Global_Mouse_Command_ABC);
void Refresh_Keyboard_Phase_ABC(std::int32_t phase) {
 if(phase!=3) return;
 Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),*reimpl::at<std::int32_t>(0x140a115c4),reimpl::at<void>(0x140a115c8));
 Refresh_Tactical_Key_Bindings_AAY();
}
REIMPL_REPLACE(0x1400ae4d0,leaf::Refresh_Keyboard_Phase_ABC);
void Cancel_Active_Story_Speech_ABC(void* self) {
 auto* owner=static_cast<Story_Owner_ABC*>(self);
 for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) if(node->Story->Active) Cancel_Speech_Events_ABB(node->Story);
}
REIMPL_REPLACE(0x14032e910,leaf::Cancel_Active_Story_Speech_ABC);
std::uintptr_t Handle_State_Change_ABC(void* event) {
 if(static_cast<Event_ABC*>(event)->State!=0x236 || *engine::modes::Manager_Field<std::uint8_t,0xf0>()) return 0;
 if(!Tactical_ABC()) { Activate_State_Six_SG(Current_Game_ABC()->Registry); Clear_Battle_Selection_AAZ(engine::modes::Manager_Field<void,0x0>()); }
 else Set_Local_Player_Values_QD(engine::modes::Manager_Field<void,0x0>(),1);
 if(!Tactical_ABC()) return Disable_Menu_Components_OI();
 return 0;
}
REIMPL_REPLACE(0x140347850,leaf::Handle_State_Change_ABC);
extern "C" void* Owned_Named_Method_140347850() noexcept {return reinterpret_cast<void*>(&leaf::Handle_State_Change_ABC);}
void Dispatch_Auto_Resolve_ABC(std::int32_t phase) {
 if(phase==1) { Show_Auto_Resolve_Dialog_VG(0); return; }
 if(phase!=3) return;
 auto* id=static_cast<std::uint32_t*>(Get_Item_470_If_Count_Positive_Entry(Current_Game_ABC()->Registry));
 auto* object=static_cast<Object_ABC*>(collision::Find_Object_By_Id(Current_Game_ABC()->Registry,*id));
 if(object && object->Planet) Load_Tactical_Map_AAX(engine::modes::Manager_Field<void,0x0>(),2,object,object->Planet->Player,nullptr,1);
}
REIMPL_REPLACE(0x140084ab0,leaf::Dispatch_Auto_Resolve_ABC);
void Handle_Planet_Dialog_ABC(void* event) {
 auto* e=static_cast<Event_ABC*>(event);
 if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11030))) return;
 if(e->Kind==0) {
  if(*reimpl::at<std::uint8_t>(0x140a61c28)) {
   Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11030),1);
   *reimpl::at<std::int32_t>(0x140a11030)=-1; *reimpl::at<std::uint8_t>(0x140a61c28)=0;
  }
 } else if(e->Kind==1) {
  if(e->Name.Size==0x13 && std::memcmp(e->Name.c_str(),"IDC_CONTINUE_BUTTON",0x13)==0) reimpl::original<void(*)()>(0x140085200)();
  if(e->Name.Size==0x16 && std::memcmp(e->Name.c_str(),"IDC_GOTO_PLANET_BUTTON",0x16)==0) {
   auto* results=static_cast<Results_ABC*>(Collect_Objects_Of_Type_BQ(Current_Game_ABC()->Registry,*reimpl::at<void*>(0x140a61c30),nullptr));
   if(results && results->Count>0) Focus_And_Select_Campaign_Object_ABA(results->Items[0],0,0,0);
   reimpl::original<void(*)()>(0x140085200)();
  }
 }
}
REIMPL_REPLACE(0x140085240,leaf::Handle_Planet_Dialog_ABC);
void Check_Filtered_Proximity_ABC(void* self,void* input) {
 if(!input) return;
 auto* object=static_cast<Object_ABC*>(input); auto* owner=static_cast<Proximity_ABC*>(self);
 float position[3]; std::memcpy(position,object->Position,sizeof position);
 if(owner->First==owner->Last) { Check_Proximity_Story_AAZ(self,position); return; }
 if(owner->Last-owner->First==0) return;
 std::uint32_t i=0;
 do {
  auto& name=owner->First[i]; auto& type=object->Type->Name;
  if(name.Size==type.Size && std::memcmp(name.c_str(),type.c_str(),name.Size)==0) Check_Proximity_Story_AAZ(self,position);
  ++i;
 } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->Last-owner->First));
}
REIMPL_REPLACE(0x140455480,leaf::Check_Filtered_Proximity_ABC);
void Update_Highlight_Timers_ABC(void* self,void* input) {
 if(!input) return;
 auto* object=static_cast<Object_ABC*>(input); auto* timers=object->Timers; auto* behavior=static_cast<Highlight_ABC*>(self);
 if(!timers || timers->Remaining==0) return;
 if(timers->Remaining%behavior->Period==0) {
  if(timers->Highlight>=0) { Clear_AI_Plan_Display_PS(self,input); timers->Highlight=-1; }
 } else if(timers->Highlight>=0) Update_Object_Highlight_AAT(self,input);
 if(timers->Delay<=0) {
  Select_Highlight_Target_AAZ(self,input);
  timers->Delay=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*behavior->Delay));
 } else --timers->Delay;
 --timers->Remaining;
 // Signature from call site 0x1407167f9: rcx=self, rdx=input, r8d=3; return ignored, slot 15.
 if(timers->Remaining<=0) reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(behavior->VTable[15])(self,input,3);
}
REIMPL_REPLACE(0x140716730,leaf::Update_Highlight_Timers_ABC);
std::uint32_t Update_Attack_Behavior_ABC(void* self,void* input,std::int32_t frame) {
 auto result=static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(input),frame);
 Refresh_Targeting_Target_PB(self);
 auto* object=static_cast<Object_ABC*>(input);
 // Signature from call site 0x14062ee37: rcx=object, edx=1; rax consumed, slot 2.
 auto* interface=static_cast<Object_ABC*>(reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->VTable[2])(input,1));
 // Signature from call site 0x14062ee46: rcx=interface, rdx is vtable scratch; eax consumed, slot 71.
 auto mode=interface ? reinterpret_cast<std::int32_t(*)(void*)>(interface->VTable[71])(interface) : Game_Mode_ABC();
 if(((object->Flags&2)==0 || object->Type->Attackable!=0) && mode==1) result=Update_Attack_Order_AAZ(self,static_cast<std::uint32_t>(frame));
 return result;
}
REIMPL_REPLACE(0x14062ee00,leaf::Update_Attack_Behavior_ABC);
}

namespace {
// These dialog strings deliberately retain the original size values, including
// their embedded terminating NUL. Each temporary uses a 32-byte game block.
game_stl::String Dialog_String_ABC(std::uintptr_t va,std::uint64_t size) {
 game_stl::String result; result.Pointer=static_cast<char*>(game_stl::Game_New(32)); result.Size=size; result.Capacity=31;
 std::memcpy(result.Pointer,reimpl::at<const char>(va),static_cast<std::size_t>(size+1)); return result;
}
void Open_Keyboard_Page_ABC(std::uintptr_t flag_va,std::uintptr_t id_va,std::uintptr_t name_va,std::uintptr_t callback_va,int page) {
 auto* gui=engine::ui::Primary_GUI_Field<void,0>();
 auto* id=reimpl::at<std::int32_t>(id_va);
 if(*reimpl::at<std::uint8_t>(flag_va)==1 && engine::ui::Find_Visible_Dialog_By_Id(gui,*id)) return;
 auto name=Dialog_String_ABC(name_va,29);
 *id=leaf::Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(callback_va),0,1,1.0f,0);
 game_stl::Tidy(&name);
 name=Dialog_String_ABC(0x1407ffb28,23);
 leaf::Set_Gadget_Visible_NY(gui,*id,reinterpret_cast<const std::string*>(&name),0);
 game_stl::Tidy(&name);
 constexpr std::uintptr_t names[]={0x140809210,0x140809228,0x140809240,0x140809258,0x140809270};
 for(auto va:names) {
  name=Dialog_String_ABC(va,22);
  engine::ui::Set_Named_Listbox_Visible_Count(gui,*id,&name,1);
  game_stl::Tidy(&name);
 }
 name=Dialog_String_ABC(names[page-1],22);
 leaf::Dispatch_Gadget_Flag21_BS(gui,*id,reinterpret_cast<const std::string*>(&name),1);
 game_stl::Tidy(&name);
 if(page==2) leaf::Refresh_Land_Key_Bindings_ABB(); else leaf::Refresh_Space_Key_Bindings_ABB();
 *reimpl::at<std::uint8_t>(flag_va)=1;
}
}
namespace leaf {
void Open_Land_Keyboard_Options_ABC() { Open_Keyboard_Page_ABC(0x140a61f19,0x140a11570,0x14080c5f0,0x1400abd60,2); }
REIMPL_REPLACE(0x1400ab7c0,leaf::Open_Land_Keyboard_Options_ABC);
void Open_Space_Keyboard_Options_ABC() { Open_Keyboard_Page_ABC(0x140a61f1c,0x140a11660,0x1408150e0,0x1400b0140,5); }
REIMPL_REPLACE(0x1400afba0,leaf::Open_Space_Keyboard_Options_ABC);
}

namespace {
struct Delayed_Event_ABC { std::int32_t Kind; std::uint8_t Pad[4]; void* Player; void* First; void* Second; game_stl::String Text; };
static_assert(offsetof(Delayed_Event_ABC,Player)==8);
static_assert(offsetof(Delayed_Event_ABC,First)==0x10);
static_assert(offsetof(Delayed_Event_ABC,Second)==0x18);
static_assert(offsetof(Delayed_Event_ABC,Text)==0x20);
static_assert(sizeof(Delayed_Event_ABC)==0x40);
struct Story_System_ABC { std::uint8_t Pad[0x40]; Game_ABC* Game; std::uint8_t Pad48[0x20]; Story_Node_ABC* Head; std::uint8_t Pad70[0x30]; void* Delayed_VTable; Delayed_Event_ABC** Delayed; std::int32_t Count; std::uint32_t Capacity; std::uint8_t Padb8[0x30]; std::uint8_t Battle_Closed; };
static_assert(offsetof(Story_System_ABC,Game)==0x40);
static_assert(offsetof(Story_System_ABC,Head)==0x68);
static_assert(offsetof(Story_System_ABC,Delayed_VTable)==0xa0);
static_assert(offsetof(Story_System_ABC,Delayed)==0xa8);
static_assert(offsetof(Story_System_ABC,Count)==0xb0);
static_assert(offsetof(Story_System_ABC,Battle_Closed)==0xe8);
struct Object_Link_ABC { Object_Link_ABC* Next; Object_Link_ABC* Prev; std::uint64_t Unknown; void* Object_Base; };
static_assert(offsetof(Object_Link_ABC,Prev)==8);
static_assert(offsetof(Object_Link_ABC,Object_Base)==0x18);
struct Registry_List_ABC { std::uint8_t Pad[0x2a8]; Object_Link_ABC Head; };
static_assert(offsetof(Registry_List_ABC,Head)==0x2a8);
struct Player_Object_ABC { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Pad5c[0x2de]; std::int8_t State; };
static_assert(offsetof(Player_Object_ABC,Player)==0x58);
static_assert(offsetof(Player_Object_ABC,State)==0x33a);
struct Tree_Node_ABC { Tree_Node_ABC* Left; Tree_Node_ABC* Parent; Tree_Node_ABC* Right; };
static_assert(offsetof(Tree_Node_ABC,Parent)==8);
static_assert(offsetof(Tree_Node_ABC,Right)==0x10);
struct Tree_ABC { Tree_Node_ABC* Head; std::uint64_t Size; };
struct Planet_State_ABC {
 std::uint8_t Pad[0xa0]; Tree_ABC Relations; std::uint8_t Padb0[0x150]; std::int32_t Target;
 std::uint32_t Pair[2]; std::uint32_t Value; std::uint8_t Active; std::uint8_t Pad211[7]; std::uint64_t First; std::uint64_t Last;
 std::uint8_t Pad228[8]; std::uint32_t Counter; std::uint8_t Pad234[0x94]; std::uint8_t Dirty; std::uint8_t Pad2c9[0x2b]; std::int32_t Corruption;
};
static_assert(offsetof(Planet_State_ABC,Relations)==0xa0);
static_assert(offsetof(Planet_State_ABC,Target)==0x200);
static_assert(offsetof(Planet_State_ABC,Pair)==0x204);
static_assert(offsetof(Planet_State_ABC,Value)==0x20c);
static_assert(offsetof(Planet_State_ABC,Active)==0x210);
static_assert(offsetof(Planet_State_ABC,First)==0x218);
static_assert(offsetof(Planet_State_ABC,Last)==0x220);
static_assert(offsetof(Planet_State_ABC,Counter)==0x230);
static_assert(offsetof(Planet_State_ABC,Dirty)==0x2c8);
static_assert(offsetof(Planet_State_ABC,Corruption)==0x2f4);
struct Planet_Owner_ABC { std::uint8_t Pad[0x28]; Object_ABC* Object; };
static_assert(offsetof(Planet_Owner_ABC,Object)==0x28);
struct Player_ABC { std::uint8_t Pad[0x68]; void* Faction; };
static_assert(offsetof(Player_ABC,Faction)==0x68);
struct Planet_Object_ABC { std::uint8_t Pad[0x50]; std::int32_t Id; std::uint8_t Pad54[0x64]; Planet_State_ABC* Planet; std::uint8_t Padc0[0x40]; struct Ability_ABC* Ability; std::uint8_t Pad108[0x190]; void* Type; };
static_assert(offsetof(Planet_Object_ABC,Id)==0x50);
static_assert(offsetof(Planet_Object_ABC,Planet)==0xb8);
static_assert(offsetof(Planet_Object_ABC,Ability)==0x100);
static_assert(offsetof(Planet_Object_ABC,Type)==0x298);
struct Ability_ABC { std::uint8_t Pad[8]; std::uint8_t Effects[1]; };
static_assert(offsetof(Ability_ABC,Effects)==8);
struct Game_Events_ABC { std::uint8_t Pad[0xa0]; std::uint8_t Story[1]; };
static_assert(offsetof(Game_Events_ABC,Story)==0xa0);
std::int32_t Player_Count_ABC() { return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); }
}
namespace leaf {
void Update_Story_System_ABC(void* self,float elapsed) {
 // A single story event can spawn whole fleets. Reuse compiled bytes for
 // identical file reads only within this pass, never share Lua objects.
 engine::io::ScriptProbeScope story_probes;
 engine::lua::ScriptChunkScope story_chunks;
 engine::graphics::Texture_Scratch texture_buffers;
 auto* system=static_cast<Story_System_ABC*>(self);
 std::uint8_t flags[16]; flags[0]=0;
 if(Game_Mode_ABC()==0 && *engine::modes::Manager_Field<std::int32_t,0x2c>()>0) flags[0]=1;
 auto* running=engine::application::Current().Story_Activity;
 if(running && system->Game==Current_Game_ABC() && !*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() && (*running==1 || engine::story::Background_Story_Updates() || Tactical_ABC())) {
  engine::story::Pump(self);
 }
 // Home-slot arrays are eight and sixteen bytes in the original frame.
 float time[2]; time[0]=elapsed;
 Dispatch_Or_Queue_Story_Event_TY(self,0x10,nullptr,time,flags);
 const float delta=time[0];
 for(auto* node=system->Head->Next;node!=system->Head;node=node->Next) {
  auto* story=node->Story; Service_Story_Script_ZF(story);
  if(story->Active) { Update_Inactive_Stories_AAZ(story,delta); Evaluate_Active_Story_Events_MC(story); tiny::Do_Nothing(); }
 }
 if(engine::story::Needs_Unit_Proximity_Scan(self)) {
  const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  auto* registry=static_cast<Registry_List_ABC*>(Current_Game_ABC()->Registry);
  for(auto* node=registry->Head.Prev;node!=&registry->Head;node=node->Prev) {
   auto* object=node->Object_Base ? reinterpret_cast<Player_Object_ABC*>(static_cast<std::uint8_t*>(node->Object_Base)-0x18) : nullptr;
   if(object->Player==player && object->State==-1)
    Dispatch_Or_Queue_Story_Event_TY(self,engine::story::Unit_Proximity,Current_Pointer(::players::Primary_Field<void>()),object,nullptr);
  }
 }
 Dispatch_Or_Queue_Story_Event_TY(self,0x2e,nullptr,nullptr,nullptr);
 Dispatch_Or_Queue_Story_Event_TY(self,0x1f,nullptr,nullptr,nullptr);
 Dispatch_Or_Queue_Story_Event_TY(self,0x20,nullptr,nullptr,nullptr);
 Dispatch_Or_Queue_Story_Event_TY(self,0x34,nullptr,time,flags);
 if(system->Battle_Closed) {
  char text[272]; std::strcpy(text,"battle_end_closed");
  Log_Format_JL("TUTORIAL - Generic string based trigger - %s\015\012",text);
  Dispatch_Or_Queue_Story_Event_TY(self,0x21,nullptr,text,nullptr); system->Battle_Closed=0;
 }
}
REIMPL_REPLACE(0x1403271d0,leaf::Update_Story_System_ABC);
void Reset_Planet_State_ABC(void* self,void* input,std::uint8_t notify) {
 auto* object=static_cast<Planet_Object_ABC*>(input); if(!object || !object->Planet)return;
 auto* state=object->Planet;
 // rdx still holds the incoming object at 0x1403f7713 (review fix).
 if(notify) reimpl::original<void(*)(void*,void*)>(0x14032a7a0)(reinterpret_cast<Game_Events_ABC*>(Current_Game_ABC())->Story,input);
 auto* old=reinterpret_cast<Planet_State_ABC*>(static_cast<Planet_Owner_ABC*>(self)->Object->Planet);
 if(old) { old->Target=-1; old->Pair[0]=0; old->Pair[1]=0; old->Value=0; old->Active=0; old->First=0; old->Last=0; }
 Destroy_Filtered_Objects_ZX(state,nullptr,1); Remove_All_Contained_AAJ(state,input);
 if(notify) state->Counter=0;
 auto* head=state->Relations.Head;
 ::engine::modifiers::Erase_Modifier_Tree(&state->Relations,&state->Relations,head->Parent);
 head->Parent=head; head->Left=head; head->Right=head; state->Relations.Size=0;
 auto kind=state->Corruption;
 reimpl::original<std::uint32_t(*)(void*)>(0x1404b6c50)(state);
 if(kind!=-1) {
  state->Corruption=-1; Update_Planet_Corruption_Links_AAH(self,input,state);
  void* underworld=reimpl::original<void*(*)(void*)>(0x1402948d0)(::players::Primary_Field<void>());
  if(object->Planet) {
   for(std::int32_t i=0;i<Player_Count_ABC();++i) {
    auto* player=static_cast<Player_ABC*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));
    if(player && player->Faction) if(auto* value=reimpl::original<void*(*)(void*,std::int32_t)>(0x14033e310)(player->Faction,kind)) Player_Remove_Relation(player,object->Id,value);
   }
   if(underworld) {
    if(auto* value=reimpl::original<void*(*)(void*,std::int32_t)>(0x1403715d0)(object->Type,kind)) Player_Remove_Relation(underworld,object->Id,value);
    if(auto* value=reimpl::original<void*(*)(void*,std::int32_t)>(0x140371610)(object->Type,kind)) reimpl::original<void(*)(void*,void*)>(0x140286150)(underworld,value);
   }
   if(object->Ability) Dispatch_Effect_Event_US(object->Ability->Effects,input,static_cast<std::uint32_t>(kind),0xffffffff);
   Check_Planetary_Revolt_AAV(self,input,kind,-1);
  }
 }
 // Signature from call site 0x1403f7907: current game in rcx, eax consumed, slot 28.
 if(Game_Mode_ABC()==0 && object->Ability) Detach_Object_Abilities_NM(object->Ability->Effects);
 if(notify)state->Dirty=1;
}
REIMPL_REPLACE(0x1403f76c0,leaf::Reset_Planet_State_ABC);
}

namespace {
struct Config_Record_ABC { std::uint8_t Data[0x1d8]; };
static_assert(sizeof(Config_Record_ABC)==0x1d8);
struct Config_List_ABC { void* VTable; Config_Record_ABC* Records; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Config_List_ABC,Records)==8);
static_assert(offsetof(Config_List_ABC,Count)==0x10);
static_assert(offsetof(Config_List_ABC,Capacity)==0x14);
struct Lobby_ABC { std::uint8_t Pad[0x230]; std::uint32_t Settings[9]; };
static_assert(offsetof(Lobby_ABC,Settings)==0x230);
void Register_Singleton_ABC(std::uintptr_t va) {
 auto* vector=&foundation::Singleton_Registry(); void* value=reimpl::at<void>(va);
 if(vector->Last==vector->End) foundation::Append_Singleton_Holder(value);
 else *vector->Last++=value;
}
void Copy_Lobby_List_ABC(Config_List_ABC* destination,Config_List_ABC* source) {
 if(destination!=source) {
  reimpl::original<void(*)(void*)>(0x14002cc20)(destination);
  destination->Capacity=source->Capacity;
  auto capacity=static_cast<std::int32_t>(destination->Capacity<<1)>>1;
  if(capacity) {
   leaf::Resize_Internet_Players_UP(destination,static_cast<std::uint32_t>(capacity),0,1);
   std::int32_t i=0;
   while(i<source->Count) { leaf::Assign_Configuration_TR(destination->Records+i,source->Records+i); ++i; }
   destination->Count=source->Count;
  }
 }
}
}
namespace leaf {
void Initialize_Multiplayer_Lobby_ABC() {
 if(*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*,std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
 Initialize_Steam_Connection_UX(engine::steam::Get_Connection());
 Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(),4,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
 auto* lobby=static_cast<Lobby_ABC*>(static_cast<void*>(engine::steam::Get_Lobby()));
 const auto special=*reimpl::at<std::uint8_t>(0x140a60db1);
 std::memcpy(engine::modes::Manager_Field<void,0xbc>(),lobby->Settings,sizeof lobby->Settings);
 *engine::modes::Manager_Field<std::uint32_t,0x20>()=*reimpl::at<std::uint32_t>(0x1409cf0bc);
 if(special) {
  *player_profile::Field<std::uint32_t>(&PlayerProfileClass::LastInternetGameTimer)=*reimpl::at<std::uint32_t>(0x140a622c8);
  *player_profile::Field<std::uint32_t>(&PlayerProfileClass::LastInternetCredits)=*reimpl::at<std::uint32_t>(0x140a622b8);
  player_profile::Global().PlayerProfileClass::Save();
  reimpl::original<void(*)(void*)>(0x14006e830)(static_cast<void*>(engine::steam::Get_Lobby()));
 }
 Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
 auto* source=static_cast<Config_List_ABC*>(Merge_Internet_Player_Lists_UW(static_cast<void*>(engine::steam::Get_Lobby())));
 auto* destination=reimpl::at<Config_List_ABC>(0x1409cf0c0);
 Copy_Lobby_List_ABC(destination,source);
 ::players::Required_Players()=destination;
 Rebuild_Lobby_Players_UZ(::players::Primary_Field<void>());
 *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b4>()=1;
 Connect_Player_Web_UW();
 Open_Multiplayer_Connect_ABB(4,*reimpl::at<std::uint8_t>(0x140a60db1));
 if(*reimpl::at<std::uint8_t>(0x140a60db0)) {
  Clear_Render_Rectangles_MP(); Clear_Global_Draw_Text_OU(); Clear_Global_Texture_Rectangles_PA(); Release_Preview_Texture_LZ();
  Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf0b8),1);
  *reimpl::at<std::int32_t>(0x1409cf0b8)=-1; *reimpl::at<std::uint8_t>(0x140a60db0)=0;
  Reset_Lobby_Connection_YJ(static_cast<void*>(engine::steam::Get_Lobby()));
 }
}
REIMPL_REPLACE(0x14002b800,leaf::Initialize_Multiplayer_Lobby_ABC);
std::uint32_t Initialize_Display_And_UI_ABC(std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor) {
 if(engine::ui::Primary_UI_Scene())return engine::application::Current().UI_Ready ? 1u:0u;
 // 0x14025d7b0 is a direct jump to the recovered Append_Global_String_TG.
 Append_Global_String_TG("./Data/art/Textures/");
 Initialize_Display_TZ(engine::application::Current().Window,fullscreen,width,height,format,monitor,foundation::Processor().Maximum_MHz);
 engine::graphics::Set_Multisample_Quality(*player_profile::Field<std::uint32_t>(&PlayerProfileClass::ScreenAA));
 engine::graphics::Set_Vsync_Enabled(*player_profile::Field<std::uint8_t>(&PlayerProfileClass::VsyncEnabled));
 Benchmark_And_Apply_Graphics_AAY(); Initialize_Render_Targets_MW(); // 14001fa90 is the verified folded RET-only routine.
 bool fonts_acquired=false;
 auto release_fonts=[&](void*){if(fonts_acquired)engine::text::Shutdown_Startup_Fonts();};
 std::unique_ptr<void,decltype(release_fonts)> font_unwind(reinterpret_cast<void*>(1),release_fonts);
 engine::ui::UI_Scene_Startup scenes([]{Clear_Render_Rectangles_MP();Clear_Global_Draw_Text_OU();Clear_Global_Texture_Rectangles_PA();});
 if(!scenes.Acquired())return 0;
 bool textures_started=false,cursors_started=false;engine::ui::Tooltip_Font_Acquisition tooltip_fonts;
 engine::graphics::Galactic_Camera_Acquisition acquired_camera;engine::console::Acquisition acquired_console;
 auto rollback=[&](void*){
  if(textures_started)Clear_Resource_Manager_ZT(engine::ui::HUD_Field<void,0x0>());
  engine::ui::Rollback_Tooltip_Fonts(tooltip_fonts);
  if(cursors_started)Stop_Texture_Manager_RN(engine::input::Get_Cursor_Manager());
  engine::console::Release_If(acquired_console);
  engine::graphics::Release_Galactic_Camera_If(acquired_camera);
 };
 std::unique_ptr<void,decltype(rollback)> unwind(reinterpret_cast<void*>(1),rollback);
 acquired_camera=engine::graphics::Acquire_Galactic_Camera();
 acquired_console=engine::console::Acquire_For_Startup();
 Register_Player_Commands_UO();
 const bool fonts_existed=engine::text::Startup_Font(engine::text::Startup_Font_Kind::Menu)!=nullptr;
 if(!engine::text::Initialize_Startup_Fonts())return 0;
 fonts_acquired=!fonts_existed;
 cursors_started=!static_cast<engine::input::Cursor_Manager*>(engine::input::Get_Cursor_Manager())->Initialized;Initialize_Mouse_Cursors_SN(engine::input::Get_Cursor_Manager());
 tooltip_fonts=engine::ui::Acquire_Tooltip_Fonts();
 scenes.Bind_Borrowers(engine::ui::Tooltip_Field<void>());
 textures_started=true;Load_Gameplay_UI_Textures_WR(engine::ui::HUD_Field<void,0x0>());
 engine::ui::Battle_Summary_Callback()=leaf::Open_Battle_Summary_ABH;
 engine::ui::Commit_Tooltip_Fonts(tooltip_fonts);unwind.release();scenes.Commit();font_unwind.release();engine::application::Current().UI_Ready=1;
 return 1;
}
REIMPL_REPLACE(0x14004df10,leaf::Initialize_Display_And_UI_ABC);
}

namespace {
game_stl::WString Copy_Wide_ABC(const game_stl::WString* source) {
 game_stl::WString result; result.Pointer=nullptr; result.Size=0; result.Capacity=0;
 auto size=source->Size;
 if(size<8) { std::memcpy(result.Buffer,source->c_str(),16); result.Capacity=7; }
 else {
  auto capacity=size|7; if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
  result.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&result,capacity+1));
  std::memmove(result.Pointer,source->c_str(),static_cast<std::size_t>(size*2+2)); result.Capacity=capacity;
 }
 result.Size=size;return result;
}
}
namespace leaf {
void Set_Keyboard_Binding_ABC(std::int32_t command,const std::uint32_t* binding) {
 const KeySetting requested{binding[0],binding[1]};
 auto conflict=profile_keys::Find_Conflict(player_profile::Global().KeySettingsCopy.Storage(),command,&requested);
 if(conflict==-1) { Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),command,binding); Refresh_Tactical_Key_Bindings_AAY();return; }
 auto text=Copy_Wide_ABC(static_cast<const game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(0x140809730))));
 auto warning=Copy_Wide_ABC(static_cast<const game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(0x140809748))));
 game_stl::WString key;key.Pointer=nullptr;key.Size=0;key.Capacity=7;
 Format_Key_Binding_AAS(binding,&key);
 auto selected=Copy_Wide_ABC(static_cast<const game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(0x14080d580)+static_cast<std::int64_t>(command)*0x40)));
 auto existing=Copy_Wide_ABC(static_cast<const game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(0x14080d580)+static_cast<std::int64_t>(conflict)*0x40)));
 // The recovered formatter ignores r8; original calls supply marker indices 0,0,1,2.
 Replace_Format_Marker_UQ(&text,&key,0);Replace_Format_Marker_UQ(&warning,&key,0);Replace_Format_Marker_UQ(&text,&existing,1);Replace_Format_Marker_UQ(&warning,&selected,2);
 *reimpl::at<std::int32_t>(0x140a115c4)=command;*reimpl::at<std::uint32_t>(0x140a115c8)=binding[0];*reimpl::at<std::uint32_t>(0x140a115cc)=binding[1];
 Append_WString_ST(&text,L"  ",2);Append_WString_ST(&text,warning.c_str(),warning.Size);
 game_stl::WString ok;ok.Pointer=nullptr;ok.Size=0;ok.Capacity=7;Assign_Wide_Text_TC(&ok,L"TEXT_BUTTON_OK",14);
 game_stl::WString empty;empty.Pointer=nullptr;empty.Size=0;empty.Capacity=7;Assign_Wide_Text_TC(&empty,L"",0);
 game_stl::WString cancel;cancel.Pointer=nullptr;cancel.Size=0;cancel.Capacity=7;Assign_Wide_Text_TC(&cancel,L"TEXT_BUTTON_CANCEL",18);
 game_stl::WString caption;caption.Pointer=nullptr;caption.Size=0;caption.Capacity=7;Assign_Wide_Text_TC(&caption,L"TEXT_KEYBOARD_OPTIONS",21);
 Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x1400ae4d0)),&caption,&cancel,&empty,&ok,&text,nullptr,nullptr,nullptr,0);
 game_stl::Tidy(&caption);game_stl::Tidy(&cancel);game_stl::Tidy(&empty);game_stl::Tidy(&ok);game_stl::Tidy(&existing);game_stl::Tidy(&selected);game_stl::Tidy(&key);game_stl::Tidy(&warning);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400add70,leaf::Set_Keyboard_Binding_ABC);
}

namespace {
struct Saved_Game_ABC { void** VTable; };
struct Saved_Object_ABC { std::uint8_t Pad[0x11c]; std::uint32_t Id; };
static_assert(offsetof(Saved_Object_ABC,Id)==0x11c);
// Save state fields, established by the micro-chunk writes in 0x14028c900.
struct Save_State_ABC {
 std::uint8_t Pad0[0x18];
 std::uint32_t Mode;
 std::int32_t Fallback_Mode;
 std::uint8_t Pad20[0x4];
 std::uint32_t Counter24;
 std::uint32_t Counter28;
 std::int32_t Has_Active_Game;
 std::uint32_t Counter30;
 std::uint8_t Flag34;
 std::uint8_t Pad35[0x3];
 Saved_Game_ABC* Active_Game;
 std::uint8_t Pad40[0x8];
 Saved_Game_ABC** Games;
 std::int32_t Game_Count;
 std::uint8_t Pad54[0x44];
 std::uint32_t Flags98;
 std::uint8_t Pad9c[0x1c];
 std::uint32_t Flagsb8;
 std::uint8_t Padbc[0x34];
 std::uint8_t Flagf0;
 std::uint8_t Padf1[0x3];
 std::uint32_t Valuef4;
 std::uint32_t Valuef8;
 std::uint32_t Valuefc;
 game_stl::String Map_Name;
 game_stl::String Campaign_Name;
 Saved_Object_ABC* Object;
 game_stl::String Replay_Name;
 std::uint8_t Flag168;
 std::uint8_t Pad169[0x3];
 std::uint32_t Value16c;
 std::uint8_t Flag170;
 std::uint8_t Flag171;
 std::uint8_t Pad172[0x2];
 std::uint32_t Value174;
 std::uint8_t Flag178;
 std::uint8_t Flag179;
 std::uint8_t Pad17a[0x56];
 std::uint64_t Value1d0;
 std::uint8_t Pad1d8[0xa];
 std::uint8_t Flag1e2;
 std::uint8_t Flag1e3;
 std::uint8_t Pad1e4[0x1];
 std::uint8_t Flag1e5;
 std::uint8_t Pad1e6[0x6];
 std::uint32_t Value1ec;
 std::uint8_t Pad1f0[0x4];
 std::uint32_t Value1f4;
 std::uint32_t Value1f8;
 std::uint32_t Value1fc;
};
static_assert(offsetof(Save_State_ABC,Mode)==0x18);
static_assert(offsetof(Save_State_ABC,Fallback_Mode)==0x1c);
static_assert(offsetof(Save_State_ABC,Counter24)==0x24);
static_assert(offsetof(Save_State_ABC,Counter28)==0x28);
static_assert(offsetof(Save_State_ABC,Has_Active_Game)==0x2c);
static_assert(offsetof(Save_State_ABC,Counter30)==0x30);
static_assert(offsetof(Save_State_ABC,Flag34)==0x34);
static_assert(offsetof(Save_State_ABC,Active_Game)==0x38);
static_assert(offsetof(Save_State_ABC,Games)==0x48);
static_assert(offsetof(Save_State_ABC,Game_Count)==0x50);
static_assert(offsetof(Save_State_ABC,Flags98)==0x98);
static_assert(offsetof(Save_State_ABC,Flagsb8)==0xb8);
static_assert(offsetof(Save_State_ABC,Flagf0)==0xf0);
static_assert(offsetof(Save_State_ABC,Valuef4)==0xf4);
static_assert(offsetof(Save_State_ABC,Valuef8)==0xf8);
static_assert(offsetof(Save_State_ABC,Valuefc)==0xfc);
static_assert(offsetof(Save_State_ABC,Map_Name)==0x100);
static_assert(offsetof(Save_State_ABC,Campaign_Name)==0x120);
static_assert(offsetof(Save_State_ABC,Object)==0x140);
static_assert(offsetof(Save_State_ABC,Replay_Name)==0x148);
static_assert(offsetof(Save_State_ABC,Flag168)==0x168);
static_assert(offsetof(Save_State_ABC,Value16c)==0x16c);
static_assert(offsetof(Save_State_ABC,Flag170)==0x170);
static_assert(offsetof(Save_State_ABC,Flag171)==0x171);
static_assert(offsetof(Save_State_ABC,Value174)==0x174);
static_assert(offsetof(Save_State_ABC,Flag178)==0x178);
static_assert(offsetof(Save_State_ABC,Flag179)==0x179);
static_assert(offsetof(Save_State_ABC,Value1d0)==0x1d0);
static_assert(offsetof(Save_State_ABC,Flag1e2)==0x1e2);
static_assert(offsetof(Save_State_ABC,Flag1e3)==0x1e3);
static_assert(offsetof(Save_State_ABC,Flag1e5)==0x1e5);
static_assert(offsetof(Save_State_ABC,Value1ec)==0x1ec);
static_assert(offsetof(Save_State_ABC,Value1f4)==0x1f4);
static_assert(offsetof(Save_State_ABC,Value1f8)==0x1f8);
static_assert(offsetof(Save_State_ABC,Value1fc)==0x1fc);
}
namespace leaf {
std::uint8_t Save_Game_State_ABC(void* self,ChunkWriterClass* writer,std::uint8_t partial) {
 auto* state=static_cast<Save_State_ABC*>(self);std::uint8_t good=1;
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
 good &= static_cast<std::uint8_t>(reimpl::original<bool(*)(void*,ChunkWriterClass*)>(0x1404d9ed0)(engine::ai::Get_The_AI(),writer));
 good &= static_cast<std::uint8_t>(writer->End_Chunk());
 if(state->Active_Game) Invoke_Load_Progress_Callback_AAX(state->Active_Game,0.05f);
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));good &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Scoring_Manager_ZE(statics::Quit_Handler_Singleton(),writer)));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(4));good &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Identity_List_MD(::players::ship_names::Get(),writer)));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(5));good &= static_cast<std::uint8_t>(audio::Write_SFX_Categories(&audio::Primary_Sound_Manager(),writer));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x12));good &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Global_Values_YX(writer)));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 if(!partial) {
  good &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x17));good &= static_cast<std::uint8_t>(Save_Global_Evaluators_ZR(writer));good &= static_cast<std::uint8_t>(writer->End_Chunk());
  good &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x23));good &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Command_Bar_State_NR(engine::ui::Command_Bar_At<void,0x140b27f60>(),writer)));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 }
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
 std::uint32_t time=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
 std::uint32_t first=*engine::simulation::Synchronizer_Field<std::uint32_t,0xb094>(),second=*engine::simulation::Synchronizer_Field<std::uint32_t,0xb098>();
 auto count=state->Game_Count;
 auto write=[&](std::uint8_t id,const void* value,std::int32_t bytes) { good &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));good &= static_cast<std::uint8_t>(writer->Write(value,bytes,nullptr));good &= static_cast<std::uint8_t>(writer->End_Micro_Chunk()); };
 if(!partial) { void* identity=self;write(8,&identity,8);foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity)); }
 write(0,&state->Mode,4);write(3,&state->Fallback_Mode,4);write(1,&time,4);write(4,&count,4);
 write(9,&state->Flags98,4);write(10,&state->Flagsb8,4);write(0x19,&state->Value1d0,8);write(0x1a,&state->Flag1e3,1);write(0x1b,&first,4);write(0x1e,&second,4);write(0x1d,&state->Flag1e5,1);write(6,&state->Counter24,4);write(7,&state->Counter28,4);
 std::uint32_t active=0;
 if(state->Has_Active_Game) {
  // Signature from call site 0x14028cd06: rcx=Active_Game; eax read, slot 28.
  auto mode=state->Active_Game ? reinterpret_cast<std::int32_t(*)(void*)>(state->Active_Game->VTable[28])(state->Active_Game):state->Fallback_Mode;
  if(mode)active=1;
 }
 write(0x16,&active,4);write(0x21,&state->Flag1e2,1);write(0x24,&state->Value1ec,4);write(0xb,&state->Flagf0,1);write(0xc,&state->Valuef4,4);write(0xd,&state->Valuef8,4);write(0xe,&state->Valuefc,4);
 good &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0xf));good &= static_cast<std::uint8_t>(writer->Write_String(state->Map_Name.c_str(),nullptr));good &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
 good &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x10));good &= static_cast<std::uint8_t>(writer->Write_String(state->Campaign_Name.c_str(),nullptr));good &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
 std::uint32_t id=state->Object ? state->Object->Id:0;write(0x11,&id,4);
 write(0x15,&state->Flag168,1);write(0x1f,&state->Flag178,1);write(0x22,&state->Flag179,1);
 good &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x25));good &= static_cast<std::uint8_t>(writer->Write_String(state->Replay_Name.c_str(),nullptr));good &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
 write(0x26,&state->Value16c,4);write(0x27,&state->Flag170,1);write(0x28,&state->Flag171,1);write(0x29,&state->Value174,4);write(0x2a,&state->Counter30,4);write(0x2b,&state->Flag34,1);write(0x2c,&state->Value1f4,4);write(0x2d,&state->Value1f8,4);write(0x2e,&state->Value1fc,4);
 if(!partial) {
  const auto& manager=*static_cast<const engine::modes::ModeManagerGlobals*>(self);
  good &= static_cast<std::uint8_t>(engine::saves::Save_Object_Id(*writer,manager));
  std::fprintf(stderr,"Fork manager save: next_object_id=%u\n",manager.State80);
 }
 for(std::int64_t i=state->Game_Count-1;i>=0;--i) {
  auto* game=state->Games[i];
  // Signature from call site 0x14028d28d: rcx=game; eax read, slot 28.
  id=reinterpret_cast<std::uint32_t(*)(void*)>(game->VTable[28])(game);write(0x1c,&id,4);
 }
 writer->End_Chunk();
 if(state->Active_Game) Invoke_Load_Progress_Callback_AAX(state->Active_Game,0.1f);
 auto chunk=state->Game_Count-1+1000;
 for(std::int64_t i=state->Game_Count-1;i>=0;--i,--chunk) {
  auto* game=state->Games[i];good &= static_cast<std::uint8_t>(writer->Begin_Chunk(static_cast<std::uint32_t>(chunk)));
  // Signature from call site 0x14028d323: rcx=game, rdx=writer, r8b=partial; result ignored, slot 12.
  reinterpret_cast<void(*)(void*,ChunkWriterClass*,std::uint8_t)>(game->VTable[12])(game,writer,partial);
  good &= static_cast<std::uint8_t>(writer->End_Chunk());if(good!=1)break;
 }
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x14));good &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Global_Records_MD(writer)));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 if(!partial) { good &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x18));good &= static_cast<std::uint8_t>(Save_Options_PV(engine::ui::Modal_State(),writer));good &= static_cast<std::uint8_t>(writer->End_Chunk()); }
 good &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x13));good &= static_cast<std::uint8_t>(Save_Configuration_PZ(engine::tutorial::Field<void>(0x0),writer));good &= static_cast<std::uint8_t>(writer->End_Chunk());
 if(state->Active_Game)Invoke_Load_Progress_Callback_AAX(state->Active_Game,0.2f);
 return good;
}
REIMPL_REPLACE(0x14028c900,leaf::Save_Game_State_ABC);
}

namespace {
struct Replay_Record_ABC { std::uint8_t Pad[0xb5]; std::uint8_t Special; };
static_assert(offsetof(Replay_Record_ABC,Special)==0xb5);
struct Faction_ABC { std::uint8_t Pad[0x20a8]; std::uint8_t Computer; };
static_assert(offsetof(Faction_ABC,Computer)==0x20a8);
struct Replay_Player_ABC { std::uint8_t Pad[0x4c]; std::uint32_t Id; std::uint8_t Pad50[0x18]; Faction_ABC* Faction; };
static_assert(offsetof(Replay_Player_ABC,Id)==0x4c);
static_assert(offsetof(Replay_Player_ABC,Faction)==0x68);
struct Player_Command_ABC { std::uint32_t Kind; std::uint32_t Player; std::uint64_t Code; std::uint32_t Value; std::uint16_t Flags; std::uint8_t Pad[2]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Player_Command_ABC,Player)==4);
static_assert(offsetof(Player_Command_ABC,Code)==8);
static_assert(offsetof(Player_Command_ABC,Value)==0x10);
static_assert(offsetof(Player_Command_ABC,Flags)==0x14);
static_assert(offsetof(Player_Command_ABC,Names)==0x18);
static_assert(sizeof(Player_Command_ABC)==0x30);
struct Hash_Node_ABC { Hash_Node_ABC* Next; Hash_Node_ABC* Prev; std::uint8_t Data[0x28]; };
static_assert(sizeof(Hash_Node_ABC)==0x38);
struct Hash_ABC { std::uint64_t Unknown; Hash_Node_ABC* Head; std::uint64_t Size; Hash_Node_ABC** First; Hash_Node_ABC** Last; Hash_Node_ABC** End; std::uint64_t Mask; std::uint64_t Buckets; };
static_assert(offsetof(Hash_ABC,Head)==8);
static_assert(offsetof(Hash_ABC,Size)==0x10);
static_assert(offsetof(Hash_ABC,First)==0x18);
static_assert(offsetof(Hash_ABC,Last)==0x20);
static_assert(offsetof(Hash_ABC,Buckets)==0x38);
game_stl::String Copy_String_ABC(const game_stl::String* source) {
 game_stl::String result;auto size=source->Size;
 if(size<16) {std::memcpy(result.Buffer,source->c_str(),16);result.Capacity=15;}
 else {auto capacity=size|15;if(capacity>0x7fffffffffffffffULL)capacity=0x7fffffffffffffffULL;result.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));std::memmove(result.Pointer,source->c_str(),static_cast<std::size_t>(size+1));result.Capacity=capacity;}
 result.Size=size;return result;
}
void Prepare_Replay_Players_ABC(Replay_Record_ABC* record,bool from_recording) {
 if(record && record->Special) leaf::Remap_Players_And_Objects_AAZ(::players::Primary_Field<void>(),nullptr);
 else leaf::Remap_Players_And_Objects_ABB(::players::Primary_Field<void>(),nullptr,0);
 auto* game=Current_Game_ABC();
 if(from_recording) leaf::Set_Contained_Render_Color_XA(game->Registry,1);
 // Signature from call sites 0x1400ef11d / 0x1400bd7be: rcx=current game, edx=0; result ignored, slot 74.
 reinterpret_cast<void(*)(void*,std::uint32_t)>(game->VTable[74])(game,0);
 game=Current_Game_ABC();
 // Signature from call site 0x1400ef12d: only rcx defined after preceding call, result ignored, slot 73.
 reinterpret_cast<void(*)(void*)>(game->VTable[73])(game);
 if(!from_recording) leaf::Set_Contained_Render_Color_XA(Current_Game_ABC()->Registry,1);
 reimpl::original<void(*)(void*,std::uint32_t)>(0x140291d40)(::players::Primary_Field<void>(),*engine::modes::Manager_Field<std::uint32_t,0xbc>());
 for(std::int32_t i=0;i<Player_Count_ABC();++i) {
  auto* player=static_cast<Replay_Player_ABC*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));
  if(player->Faction->Computer && (*engine::modes::Manager_Field<std::uint32_t,0xdc>()&2)) reimpl::original<void(*)(void*,std::uint8_t)>(0x140288810)(player,from_recording ? engine::ui::Skirmish().Space:static_cast<std::uint8_t>(Game_Mode_ABC()==2));
  if(player->Faction->Computer) leaf::Create_Starting_Skirmish_Forces_ZW(Current_Game_ABC()->Registry,i,static_cast<std::uint8_t>(record && record->Special));
  if(from_recording) {
   auto kind=*engine::modes::Manager_Field<std::uint32_t,0xd0>();
   if(kind>=0x12 && kind<=0x16) {
    Player_Command_ABC command;command.Kind=kind;command.Player=player->Id;command.Code=0xd2;command.Value=0;command.Flags=0;command.Names.First=nullptr;command.Names.Last=nullptr;command.Names.End=nullptr;
    leaf::Append_Through_Holder_LH(engine::modes::Manager_Field<void,0x0>(),reinterpret_cast<std::uintptr_t>(&command));
    if(command.Names.First) {for(auto* text=command.Names.First;text!=command.Names.Last;++text)game_stl::Tidy(text);game_stl::Deallocate_Bytes(command.Names.First,static_cast<std::uint64_t>(command.Names.End-command.Names.First)*32);}
   }
  }
 }
 game=Current_Game_ABC();
 // Signature from call site 0x1400ef634: only rcx defined, result ignored, slot 4.
 reinterpret_cast<void(*)(void*)>(game->VTable[4])(game);
 leaf::Set_View_Position_TA(Current_Game_ABC()->Registry,0,0,0);
}
}
namespace leaf {
void Start_Recorded_Skirmish_ABC() {
 game_stl::String map;game_stl::Construct_Empty(&map);
 auto* source=player_profile::Field<game_stl::String>(engine::ui::Skirmish().Space ? &PlayerProfileClass::LastInternetMapSpace:&PlayerProfileClass::LastInternetMapLand);
 Assign_String_TA(&map,source->c_str(),source->Size);
 if(!engine::ui::Skirmish().Replay_Path.empty()) leaf::Set_Flag_If_Ok_V_Entry(events::Scheduled_Field<void,0x0>(),&engine::ui::Skirmish().Replay_Path,0);
 if(!*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)) {
  *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)=1;*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Auxiliary)=1;
  game_stl::String path;auto* built=static_cast<game_stl::String*>(Build_User_Data_Path_UA(&path,engine::saves::Recordings_Name));
  if(built->Capacity-built->Size<13) built=static_cast<game_stl::String*>(Grow_String_Append_SW(built,13,0,"\\AutoSave.rec",13));
  else {auto size=built->Size;built->Size=size+13;auto* data=built->Capacity>=16 ? built->Pointer:built->Buffer;std::memmove(data+size,"\\AutoSave.rec",13);data[size+13]=0;}
  game_stl::String moved=*built;built->Size=0;built->Capacity=15;built->Buffer[0]=0;
  auto* autosave=engine::application::Startup_Field<game_stl::String >(&engine::application::Startup().Recording_Path);if(autosave->Capacity>=16)game_stl::Deallocate_Bytes(autosave->Pointer,autosave->Capacity+1);*autosave=moved;
  if(path.Capacity>=16)game_stl::Deallocate_Bytes(path.Pointer,path.Capacity+1);
  Rename_And_Clear_Buffers_TX(events::Scheduled_Field<void,0x0>(),&map);
  Copy_Lobby_List_ABC(events::Scheduled_Field<Config_List_ABC,0x150>(),reinterpret_cast<Config_List_ABC*>(&engine::ui::Skirmish().Players));
 } else Rename_And_Clear_Buffers_TX(events::Scheduled_Field<void,0x0>(),&map);
 *events::Scheduled_Field<std::uint8_t,0x168>()=1;::players::Required_Players()=&engine::ui::Skirmish().Players;
 game_stl::String key;game_stl::Construct_Empty(&key);Assign_String_TA(&key,map.c_str(),std::strlen(map.c_str()));
 auto* record=static_cast<Replay_Record_ABC*>(Find_Named_Record_KL(engine::maps::Get(),&key));game_stl::Tidy(&key);
 Prepare_Replay_Players_ABC(record,true);
 Reset_Cursor_UU();game_stl::Tidy(&map);
}
REIMPL_REPLACE(0x1400eed80,leaf::Start_Recorded_Skirmish_ABC);
void Load_Recorded_Skirmish_ABC(const char* filename) {
 Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());Pop_Active_Mode_WQ(engine::modes::Manager_Field<void,0x0>(),1);Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
 Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());Clear_Draw_Queue_OE(engine::ui::Notifications(engine::ui::Notification_Kind::Chat));Clear_Draw_Queue_OE(engine::ui::Notifications(engine::ui::Notification_Kind::Status));Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
 story::Clear();
 *engine::modes::Manager_Field<std::uint32_t,0x80>()=1;Shutdown_Script_Globals_ZB();Reset_Lua_Debugger_RB();engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
 game_stl::String key;game_stl::Construct_Empty(&key);Assign_String_TA(&key,filename,std::strlen(filename));
 auto map=Copy_String_ABC(static_cast<const game_stl::String*>(Get_Configuration_Result_VS(events::Scheduled_Field<void,0x0>(),&key)));game_stl::Tidy(&key);
 game_stl::Construct_Empty(&key);Assign_String_TA(&key,filename,std::strlen(filename));auto result=Resolve_Changed_Name_CB(events::Scheduled_Field<void,0x0>(),reinterpret_cast<const std::string*>(&key));game_stl::Tidy(&key);
 *engine::modes::Manager_Field<std::uint32_t,0xe0>()=result;Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(),3,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));Clear_Queue_Owner_TH(events::Scheduled_Field<void,0x0>());
 game_stl::Construct_Empty(&key);Assign_String_TA(&key,filename,std::strlen(filename));leaf::Set_Flag_If_Ok_V_Entry(events::Scheduled_Field<void,0x0>(),&key,0);game_stl::Tidy(&key);
 if(*events::Scheduled_Field<std::uint8_t,0x168>()) {
  ::players::Required_Players()=events::Scheduled_Field<void,0x150>();
  foundation::set_load_flag(1);Load_Map_AAP(&map,0,0xffffffff,3,1);foundation::set_load_flag(0);
  auto* record=static_cast<Replay_Record_ABC*>(Find_Named_Record_KL(engine::maps::Get(),&map));Prepare_Replay_Players_ABC(record,false);Post_Player_Mode_Events_LH();
 }
 Reset_Cursor_UU();engine::graphics::Set_Fog_Of_War_Rendering(0);leaf::Set_Target_Byte_134_BA_Entry(engine::graphics::Radar_Field<void,0x0>(),0);game_stl::Tidy(&map);
}
REIMPL_REPLACE(0x1400bd380,leaf::Load_Recorded_Skirmish_ABC);
}

namespace {
struct Battle_Record_ABC { std::uint32_t Object; std::int32_t Player; std::uint8_t Pad[0x10]; std::uint32_t* Units; std::int32_t Count; std::uint8_t Pad24[0x34]; };
static_assert(offsetof(Battle_Record_ABC,Player)==4);
static_assert(offsetof(Battle_Record_ABC,Units)==0x18);
static_assert(offsetof(Battle_Record_ABC,Count)==0x20);
static_assert(sizeof(Battle_Record_ABC)==0x58);
struct Battle_Queue_ABC { void* VTable; Battle_Record_ABC* Data; std::int32_t Count; std::uint32_t Capacity; };
struct Battle_Manager_ABC { std::uint8_t Pad[0x468]; Battle_Queue_ABC Space; Battle_Queue_ABC Land; std::uint8_t Pad498[0x180]; std::int32_t State; std::int32_t Retreat; };
static_assert(offsetof(Battle_Manager_ABC,Space)==0x468);
static_assert(offsetof(Battle_Manager_ABC,Land)==0x480);
static_assert(offsetof(Battle_Manager_ABC,State)==0x618);
static_assert(offsetof(Battle_Manager_ABC,Retreat)==0x61c);
struct Battle_Object_ABC { void** VTable; std::uint8_t Pad08[0x30]; std::uint8_t Signals[0x20]; std::int32_t Player; std::uint8_t Pad5c[0x254]; Battle_Object_ABC* Parent; std::uint8_t Pad2b8[0x7e]; std::int8_t State; std::uint8_t Pad337[0x69]; std::uint8_t Flags; };
static_assert(offsetof(Battle_Object_ABC,Signals)==0x38);
static_assert(offsetof(Battle_Object_ABC,Player)==0x58);
static_assert(offsetof(Battle_Object_ABC,Parent)==0x2b0);
static_assert(offsetof(Battle_Object_ABC,State)==0x336);
static_assert(offsetof(Battle_Object_ABC,Flags)==0x3a0);
struct Battle_Interface_ABC { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Battle_Interface_ABC,Owner)==0x28);
struct Battle_Player_ABC { std::uint8_t Pad[0x62]; std::uint8_t Human; };
static_assert(offsetof(Battle_Player_ABC,Human)==0x62);
struct Game_Pause_ABC { std::uint8_t Pad[0xc]; std::uint32_t Paused; };
static_assert(offsetof(Game_Pause_ABC,Paused)==0xc);
// InvasionResultClass (RTTI 0x14085b9b8), stack record at rsp+0x48.
struct Invasion_Result_ABC { void* VTable; std::uint8_t Won; std::uint8_t Pad[7]; };
static_assert(offsetof(Invasion_Result_ABC,Won)==8);
Battle_Interface_ABC* Battle_Interface_For_ABC(Battle_Object_ABC* object,std::uint32_t id) {
 // Signatures from call sites 0x1402a777b, 0x1402a77df, 0x1402a7805,
 // 0x1402a78e8, 0x1402a7978, 0x1402a7a1b: rcx receiver, edx id;
 // any r8 vtable is addressing scratch. Rax is consumed; slot 2.
 return reinterpret_cast<Battle_Interface_ABC*(*)(void*,std::uint32_t)>(object->VTable[2])(object,id);
}
void Pop_Battle_Queue_ABC(Battle_Queue_ABC* queue) {
 if(queue->Count<=0)return;auto remaining=queue->Count-1;
 if(remaining) {
  if(queue->Capacity&0x80000000)std::memmove(queue->Data,queue->Data+1,static_cast<std::size_t>(remaining)*0x58);
  else for(std::int32_t i=0;i<remaining;++i)reimpl::original<void*(*)(void*,const void*)>(0x14029b350)(queue->Data+i,queue->Data+i+1);
 }
 --queue->Count;
}
}
namespace leaf {
void Finish_Galactic_Battle_ABC(void* self,std::int32_t kind,std::int32_t winner) {
 auto* manager=static_cast<Battle_Manager_ABC*>(self);auto prior=manager->State;manager->State=-1;
 auto lookup=[&](std::uint32_t id){return static_cast<Battle_Object_ABC*>(collision::Find_Object_By_Id(self,id));};
 if(kind==2 && manager->Space.Count!=0) {
  auto* object=lookup(manager->Space.Data->Object);
  Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object ? object->Signals:nullptr,0x12,0);
  Record_Command_Bar_Object_LX(engine::ui::Command_Bar_At<void,0x140b27f60>(),object);
  if(prior==9)*engine::modes::Manager_Field<std::uint8_t,0x1e3>()=1;
  auto* player=static_cast<Battle_Player_ABC*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),winner));
  if(player && player->Human && manager->Retreat)Resolve_Planet_Asset_Ownership_ABA(self,object);else manager->Retreat=0;
  Pop_Battle_Queue_ABC(&manager->Space);
 } else if(kind==1) {
  auto* record=manager->Land.Data;auto* object=lookup(record->Object);
  Record_Command_Bar_Object_LX(engine::ui::Command_Bar_At<void,0x140b27f60>(),object);
  Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object ? object->Signals:nullptr,0x14,0);
  if(object) {
   bool won=winner==record->Player;
   if(won) {
    auto* planet=Battle_Interface_For_ABC(object,3);
    for(std::int32_t i=0;i<record->Count;++i) {
     if(planet && Count_Entries_Without_Flag2_Entry(planet,object)>=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>())break;
     auto* unit=lookup(record->Units[i]);
     if(unit && !(unit->Flags&2)) {
      auto* member=Battle_Interface_For_ABC(unit,5);auto* parent=unit->Parent;
      if(parent && parent->State!=-1) {
       auto* fleet=Battle_Interface_For_ABC(parent,4);
       Remove_Fleet_Contained_Object_AAF(fleet,fleet->Owner,unit);
       if(!Attach_Unowned_Object_WI(member,unit,object))Attach_Team_Member_WE(fleet,fleet->Owner,unit);
      }
     }
    }
    if(planet) {
     auto excess=Count_Entries_Without_Flag2_Entry(planet,object)-*engine::config::Game_Constants_Field<std::int32_t,0x10c8>();
     if(excess>0) {
      auto* fleets=static_cast<Results_ABC*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
      Battle_Object_ABC* fleet_object=nullptr;Battle_Interface_ABC* fleet=nullptr;bool found=false;
      if(fleets && fleets->Count>0)for(std::int64_t i=0;i<fleets->Count;++i) {
       auto* item=static_cast<Battle_Object_ABC*>(fleets->Items[i]);
       if(item && item->Player==record->Player && !(item->Flags&2)) {fleet_object=item;fleet=Battle_Interface_For_ABC(item,4);found=true;break;}
      }
      if(!found) {
       fleet_object=static_cast<Battle_Object_ABC*>(Create_Galactic_Fleet_ZY(self,record->Player));fleet=Battle_Interface_For_ABC(fleet_object,4);
       if(fleet)Attach_Fleet_To_Planet_XL(fleet,fleet->Owner,object,-2,0);
      }
      auto* units=static_cast<Results_ABC*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
      if(units && fleet) {
       for(std::int64_t i=units->Count-1;i>=0;--i) {
        if(excess<1)break;auto* unit=static_cast<Battle_Object_ABC*>(units->Items[i]);
        if(unit && unit->Player==record->Player && !(unit->Flags&2))if(auto* member=Battle_Interface_For_ABC(unit,5)) {
         Detach_Unit_Effect_WL(member,member->Owner,object);Attach_Team_Member_WE(fleet,fleet->Owner,unit);--excess;
        }
       }
       if(static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner))==0)Destroy_Object_ZI(fleet_object,1);
      }
     }
    }
   }
   Invasion_Result_ABC result;engine::signals::Install_Invasion_Result(&result);result.Won=static_cast<std::uint8_t>(won);
   Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signals,0xf,reinterpret_cast<std::uintptr_t>(&result));
  }
  if(prior==9)*engine::modes::Manager_Field<std::uint8_t,0x1e3>()=1;
  auto* player=static_cast<Battle_Player_ABC*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),winner));
  if(player && player->Human && manager->Retreat)Process_Surface_Retreat_AAS(self,object);else manager->Retreat=0;
  Pop_Battle_Queue_ABC(&manager->Land);
 }
 if(reinterpret_cast<Game_Pause_ABC*>(Current_Game_ABC())->Paused)Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);
 reimpl::original<void(*)(void*)>(0x140409130)(foundation::Type_Directory_Field<void,0x0>());
}
REIMPL_REPLACE(0x1402a7580,leaf::Finish_Galactic_Battle_ABC);
}

#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include <Windows.h>
#include <cmath>
namespace {
// Mouse input controller; fields established by 0x140030fc0.
struct Mouse_Controller_ABC {
 std::uint8_t Pad0[0x68];
 void* Route;
 std::uint8_t Pad70[0x48];
 void* Hover;
 void* LastHover;
 std::uint8_t Padc8[0x14];
 std::int32_t PixelX;
 std::int32_t PixelY;
 std::uint8_t RouteActive;
 std::uint8_t DragAudio;
 std::uint8_t Left;
 std::uint8_t Right;
 std::uint8_t Middle;
 std::uint8_t Chord;
 std::uint8_t SwallowLeft;
 std::uint8_t SwallowRight;
 std::uint8_t CameraDragging;
 std::uint8_t CameraLocked;
 std::uint8_t SelectionPending;
 std::uint8_t SelectionDragging;
 std::uint32_t SelectionTicks;
 float SelectionX;
 float SelectionY;
 std::uint8_t CameraPressed;
 std::uint8_t Padfd[0x3];
 float CameraX;
 float CameraY;
 float CameraDeltaX;
 float CameraDeltaY;
 std::uint8_t CommandPending;
 std::uint8_t CommandDragging;
 std::uint8_t Pad112[0x2];
 std::uint32_t CommandTicks;
 float CommandX;
 float CommandY;
 std::uint8_t PrimaryMap;
 std::uint8_t AlternateMap;
 std::uint8_t Pad122[0x6fe];
 void* BuildType;
 std::uint8_t Pad828[0x20];
 std::uint8_t AllowCursorEight;
 std::uint8_t Pad849[0x3f];
 void* PlacementObject;
 std::uint8_t Pad890[0x98];
 std::uint8_t SpecialModeA;
 std::uint8_t SpecialModeB;
 std::uint8_t SpecialModeC;
 std::uint8_t Pad92b[0x3d];
 std::uint8_t SpawnMode;
 std::uint8_t Pad969[0x7];
 void* SpawnType;
 std::int32_t SpawnOwner;
};
static_assert(offsetof(Mouse_Controller_ABC,Route)==0x68);
static_assert(offsetof(Mouse_Controller_ABC,Hover)==0xb8);
static_assert(offsetof(Mouse_Controller_ABC,LastHover)==0xc0);
static_assert(offsetof(Mouse_Controller_ABC,PixelX)==0xdc);
static_assert(offsetof(Mouse_Controller_ABC,PixelY)==0xe0);
static_assert(offsetof(Mouse_Controller_ABC,RouteActive)==0xe4);
static_assert(offsetof(Mouse_Controller_ABC,DragAudio)==0xe5);
static_assert(offsetof(Mouse_Controller_ABC,Left)==0xe6);
static_assert(offsetof(Mouse_Controller_ABC,Right)==0xe7);
static_assert(offsetof(Mouse_Controller_ABC,Middle)==0xe8);
static_assert(offsetof(Mouse_Controller_ABC,Chord)==0xe9);
static_assert(offsetof(Mouse_Controller_ABC,SwallowLeft)==0xea);
static_assert(offsetof(Mouse_Controller_ABC,SwallowRight)==0xeb);
static_assert(offsetof(Mouse_Controller_ABC,CameraDragging)==0xec);
static_assert(offsetof(Mouse_Controller_ABC,CameraLocked)==0xed);
static_assert(offsetof(Mouse_Controller_ABC,SelectionPending)==0xee);
static_assert(offsetof(Mouse_Controller_ABC,SelectionDragging)==0xef);
static_assert(offsetof(Mouse_Controller_ABC,SelectionTicks)==0xf0);
static_assert(offsetof(Mouse_Controller_ABC,SelectionX)==0xf4);
static_assert(offsetof(Mouse_Controller_ABC,SelectionY)==0xf8);
static_assert(offsetof(Mouse_Controller_ABC,CameraPressed)==0xfc);
static_assert(offsetof(Mouse_Controller_ABC,CameraX)==0x100);
static_assert(offsetof(Mouse_Controller_ABC,CameraY)==0x104);
static_assert(offsetof(Mouse_Controller_ABC,CameraDeltaX)==0x108);
static_assert(offsetof(Mouse_Controller_ABC,CameraDeltaY)==0x10c);
static_assert(offsetof(Mouse_Controller_ABC,CommandPending)==0x110);
static_assert(offsetof(Mouse_Controller_ABC,CommandDragging)==0x111);
static_assert(offsetof(Mouse_Controller_ABC,CommandTicks)==0x114);
static_assert(offsetof(Mouse_Controller_ABC,CommandX)==0x118);
static_assert(offsetof(Mouse_Controller_ABC,CommandY)==0x11c);
static_assert(offsetof(Mouse_Controller_ABC,PrimaryMap)==0x120);
static_assert(offsetof(Mouse_Controller_ABC,AlternateMap)==0x121);
static_assert(offsetof(Mouse_Controller_ABC,BuildType)==0x820);
static_assert(offsetof(Mouse_Controller_ABC,AllowCursorEight)==0x848);
static_assert(offsetof(Mouse_Controller_ABC,PlacementObject)==0x888);
static_assert(offsetof(Mouse_Controller_ABC,SpecialModeA)==0x928);
static_assert(offsetof(Mouse_Controller_ABC,SpecialModeB)==0x929);
static_assert(offsetof(Mouse_Controller_ABC,SpecialModeC)==0x92a);
static_assert(offsetof(Mouse_Controller_ABC,SpawnMode)==0x968);
static_assert(offsetof(Mouse_Controller_ABC,SpawnType)==0x970);
static_assert(offsetof(Mouse_Controller_ABC,SpawnOwner)==0x978);
// Game-mode fields observed in the dispatcher, independent of its runtime subclass.
struct Mouse_Game_ABC { void** VTable; std::uint8_t Pad08[0x20]; void* Submode; std::uint8_t Pad30[0x60]; void* Camera; std::uint8_t Enabled; std::uint8_t Pad99[0x238]; std::uint8_t DisableChord; };
static_assert(offsetof(Mouse_Game_ABC,Submode)==0x28);
static_assert(offsetof(Mouse_Game_ABC,Camera)==0x90);
static_assert(offsetof(Mouse_Game_ABC,Enabled)==0x98);
static_assert(offsetof(Mouse_Game_ABC,DisableChord)==0x2d1);
struct Mouse_Reticle_ABC { std::uint8_t Pad[0x10]; void* Object; };
static_assert(offsetof(Mouse_Reticle_ABC,Object)==0x10);
struct Mouse_Type_ABC { std::uint8_t Pad[0x27]; std::uint8_t AlliedSelection; };
static_assert(offsetof(Mouse_Type_ABC,AlliedSelection)==0x27);
struct Mouse_Object_ABC { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Pad5c[0x23c]; Mouse_Type_ABC* Type; std::uint8_t Pad2a0[0x10]; Mouse_Object_ABC* Parent; std::uint8_t Pad2b8[0x7d]; std::int8_t ParentState; std::int8_t State; };
static_assert(offsetof(Mouse_Object_ABC,Player)==0x58);
static_assert(offsetof(Mouse_Object_ABC,Type)==0x298);
static_assert(offsetof(Mouse_Object_ABC,Parent)==0x2b0);
static_assert(offsetof(Mouse_Object_ABC,ParentState)==0x335);
static_assert(offsetof(Mouse_Object_ABC,State)==0x336);
struct Mouse_Player_ABC { std::uint8_t Pad[0x68]; void* Colors; };
static_assert(offsetof(Mouse_Player_ABC,Colors)==0x68);
struct Mouse_Campaign_ABC { std::uint8_t Pad[0x44]; std::int32_t Mode; };
static_assert(offsetof(Mouse_Campaign_ABC,Mode)==0x44);
using Mouse_Map_ABC=engine::input::Mouse_Command_Mapping;
Mouse_Game_ABC* Mouse_Game_Get_ABC() { return reinterpret_cast<Mouse_Game_ABC*>(Current_Game_ABC()); }
// Signature from call sites 0x140031116 / 0x140032ab5: rcx receiver,
// AL is tested. Game-mode slots 30 (tactical), 31 (campaign).
std::uint8_t Mouse_Mode_ABC(unsigned slot) { auto* g=Mouse_Game_Get_ABC(); return reinterpret_cast<std::uint8_t(*)(void*)>(g->VTable[slot])(g); }
// Signature from call site 0x1400314f4: only rcx defined after last call;
// full RAX is the camera receiver for 0x1402cef10. Game-mode slot 61.
void* Mouse_Camera_ABC() { auto* g=Mouse_Game_Get_ABC(); return reinterpret_cast<void*(*)(void*)>(g->VTable[61])(g); }
std::uint8_t Mouse_Control_ABC() { return reimpl::original<std::uint8_t(*)()>(0x14020e2b0)(); }
std::uint8_t Mouse_Alt_ABC() { return reimpl::original<std::uint8_t(*)()>(0x14020e290)(); }
std::uint8_t Mouse_Shift_ABC() { return reimpl::original<std::uint8_t(*)()>(0x14020e2d0)(); }
std::uint32_t Mouse_Placing_ABC() { return leaf::Byte_30_Of_Ptr_1F0_Or_Zero(Current_Game_ABC()); }
void* Mouse_Placer_ABC() { return reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(Current_Game_ABC())); }
Mouse_Campaign_ABC* Mouse_Campaign_Get_ABC() { return engine::graphics::Galactic_Camera<Mouse_Campaign_ABC>(); }
bool Mouse_Special_ABC(const Mouse_Controller_ABC* m) { return m->SpecialModeA || m->SpecialModeB || m->SpecialModeC; }
void Mouse_Clear_Drag_ABC(Mouse_Controller_ABC* m) { m->SelectionPending=0;m->SelectionDragging=0;m->SelectionTicks=0; }
void Mouse_Clear_Command_ABC(Mouse_Controller_ABC* m) { m->CommandPending=0;m->CommandDragging=0;m->CommandTicks=0; }
float Mouse_Max_Distance_ABC(float x,float y) {
 const float ax=static_cast<float>(std::fabs(static_cast<double>(x)));
 const float ay=static_cast<float>(std::fabs(static_cast<double>(y)));
 return static_cast<float>(std::fabs(static_cast<double>(ax>ay ? x:y)));
}
void Mouse_World_ABC(float* world,bool ray=true,engine::application::Barrage_Move_Trace* trace=nullptr) {
 world[0]=0;world[1]=0;world[2]=0;
 const auto mode=Game_Mode_ABC();
 const auto cached=engine::input::Mouse_Position();
 POINT pixel{cached[0],cached[1]};
 // The render cache can stay at the origin across a hidden tactical reload.
 // Use actual private client input for land commands, even with a hidden cursor.
 const bool observed=mode==1 && engine::development::Background() &&
     engine::application::Read_Observed_Background_Pointer(engine::graphics::Startup_Display_Window(),pixel);
 const auto x=pixel.x,y=pixel.y;
 if(trace){
  trace->cache_x=cached[0];trace->cache_y=cached[1];trace->observed=observed;
  trace->mouse_x=x;trace->mouse_y=y;
 }
 if(mode==1)leaf::Screen_Terrain_Point_TA(Current_Game_ABC(),x,y,world);
 else if(ray) {
  // Original stack locals are 16 bytes each, including the unused fourth component.
  float origin[4],direction[4];leaf::Camera_Pixel_Ray_RY(Mouse_Game_Get_ABC()->Camera,x,y,origin,direction);
  const float z=origin[2]+direction[2]*10000.0f;
  world[0]=((origin[0]+direction[0]*10000.0f)-origin[0])/(z-origin[2])*(0.0f-origin[2])+origin[0];
  world[1]=((origin[1]+direction[1]*10000.0f)-origin[1])/(z-origin[2])*(0.0f-origin[2])+origin[1];
 }
}
void* Mouse_Pick_ABC(void* self,const float* point,void*& reticle,engine::application::Barrage_Move_Trace* trace=nullptr) {
 float copy[4];copy[0]=point[0];copy[1]=point[1];void* out=nullptr;
 void* obj=leaf::Pick_Object_At_Point_SO(self,copy,&out);
 if(trace)trace->direct=obj;
 reticle=leaf::Hit_Test_Reticle_PO(self,point);
 return reticle ? static_cast<Mouse_Reticle_ABC*>(reticle)->Object:obj;
}
std::uint32_t Mouse_Cursor_ABC(Mouse_Controller_ABC* m,void* object,const float* world,const float* point) {
 return static_cast<std::uint32_t>(leaf::Determine_Interaction_Cursor_ZR(m,object,world,point,m->BuildType,nullptr));
}
bool Mouse_Preserves_Selection_ABC(std::uint32_t cursor) { return cursor==0x16 || cursor==0x14 || cursor==0x18 || cursor==0x1c || cursor==0x1a; }
void Mouse_Clear_Queue_ABC(void* self) {
 if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc1>()==1)*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc1>()=0;
 else if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc2>()==1)*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc2>()=0;
 else leaf::Queue_Clear_Selection_Event(self);
}
void Mouse_Cancel_Chord_ABC(Mouse_Controller_ABC* m) {
 if(*player_profile::Field<std::uint8_t>(&PlayerProfileClass::BothButtonsRotate)) {leaf::Clear_Selection_Drag_OI(m);m->Chord=0;}
}
void Mouse_Reset_Camera_ABC() {
 if(Current_Game_ABC())if(void* camera=Mouse_Camera_ABC())leaf::Restore_Camera_State(camera,false);
}
}

namespace leaf {
std::uint32_t Handle_Mouse_Command_ABC(void* self,std::int32_t event,float* point,std::uint8_t suppressed,std::uint32_t wheel) {
 auto* m=static_cast<Mouse_Controller_ABC*>(self);
 auto* move_trace=engine::application::barrage_move_trace;
 if(move_trace)move_trace->controller=event;
 if(*engine::modes::Manager_Field<std::uint8_t,0x1e4>())return 0;
 if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1)return 0;
 auto* game=Mouse_Game_Get_ABC();if(!game)return 0;
 if(game->Submode && leaf::Counts_Clear_And_Flag20_Set_R(game->Submode)==1)return 0;
 if(m->SpawnMode) {
  if(event==0) {
   float screen[4],ground[4],world[4],zero[4],euler[4];screen[0]=static_cast<float>(m->PixelX);screen[1]=static_cast<float>(m->PixelY);
   world[0]=world[1]=world[2]=1.0e18f;
   auto* result=Screen_To_Ground_TX(m,ground,screen);world[0]=result[0];world[1]=result[1];world[2]=result[2];
   if(world[0]==1.0e18f && world[1]==1.0e18f && world[2]==1.0e18f)return 1;
   zero[0]=zero[1]=zero[2]=0;Direction_To_Euler_BV(euler,world,zero);
   if(!Mouse_Mode_ABC(30))return 1;
   struct Spawn_List_ABC {void* VTable;void* Data;std::int32_t Count;std::uint32_t Capacity;};
   static_assert(offsetof(Spawn_List_ABC,Data)==8);static_assert(offsetof(Spawn_List_ABC,Count)==0x10);static_assert(offsetof(Spawn_List_ABC,Capacity)==0x14);
   Spawn_List_ABC list;reimpl::use_original_vtable(&list,0x140800488);list.Data=nullptr;list.Count=0;list.Capacity=0x80000000;
   // DynamicVectorClass<GameObjectClass*> cleanup matches both normal paths.
   auto release=[&]() {if(list.Data) {if(list.Capacity&0x80000000) {
    auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<BOOL(*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,list.Data);
   }else reimpl::original<void(*)(void*,std::uintptr_t)>(0x140769c94)(list.Data,0);
   list.Capacity&=0x80000000;list.Data=nullptr;list.Count=0;}};
   Create_Type_Members_ZI(Current_Game_ABC()->Registry,m->SpawnType,world,euler,m->SpawnOwner,nullptr,&list,1,0,0);
   release();reimpl::use_original_vtable(&list,0x140800488);release();return 1;
  }
  if(event==2) {m->SpawnMode=0;m->SpawnType=nullptr;return 1;}
 }
 const auto previous=engine::input::Previous_Mouse_Event();engine::input::Previous_Mouse_Event()=event;
 if(!Current_Game_ABC() || !Mouse_Game_Get_ABC()->Enabled)return 0;
 if(m->SwallowLeft==1 && event==1) {m->Chord=0;m->SwallowLeft=0;m->Left=0;return 1;}
 if(m->SwallowRight==1 && event==3) {m->Chord=0;m->Right=0;m->SwallowRight=0;return 1;}
 if((event==1 && previous==6)||(event==3 && previous==7)||(event==5 && previous==8)) {Reset_Command_Mode_ZW(m);return 1;}
 if(*engine::tutorial::Field<std::uint8_t>(0x42)) {Mouse_Clear_Drag_ABC(m);reimpl::original<void(*)(void*)>(0x1400393d0)(m);return 1;}
 if(!Mouse_Placing_ABC())m->PlacementObject=nullptr;
 if((event==0 && m->Right==1)||(event==2 && m->Left==1)) {
  Reset_Command_Mode_ZW(m);m->Left=1;m->Right=1;
  if(!Current_Game_ABC())return 1;
  if(Mouse_Mode_ABC(30)==1 && *player_profile::Field<std::uint8_t>(&PlayerProfileClass::BothButtonsRotate)) {
   if(Current_Game_ABC() && Mouse_Game_Get_ABC()->DisableChord!=1 && Mouse_Mode_ABC(30)==1)m->Chord=1;
   Mark_Pending_OP(m);
  }return 1;
 }
 auto* map=m->PrimaryMap==1?engine::input::Primary_Mouse_Commands:(m->AlternateMap==1?engine::input::Alternate_Mouse_Commands:nullptr);
 std::int32_t action=-1;
 if(Current_Game_ABC() && Mouse_Placing_ABC()) {
  switch(event) {case 0:action=0x16;break;case 1:action=0x17;break;case 2:action=0x18;break;case 3:action=0x19;break;case 0xb:action=0x15;break;default:break;}
 }
 if(action==-1) {if(!map)return 0;while(map->Event!=-1 && map->Event!=event)++map;if(map->Event==-1)return 0;action=map->Action;}
 if(move_trace)move_trace->action=action;
 auto dispatch=[&](std::uint32_t c,void* obj,void* reticle) {Dispatch_Mouse_Command_AAY(m,static_cast<std::int32_t>(c),point,obj,reticle);};
 auto start_selection=[&]() {m->SelectionPending=1;m->SelectionTicks=0;m->SelectionX=point[0];m->SelectionY=point[1];};
 auto start_command=[&]() {m->CommandPending=1;m->CommandTicks=0;m->CommandX=point[0];m->CommandY=point[1];};
 auto begin_camera=[&]() {reimpl::original<void(*)(void*,const float*)>(0x1400390d0)(m,point);};
 auto finish_release=[&](bool primary) {
  if(primary) {Destroy_Pending_Game_Object(m);Flush_Resource_References_PB(m);Mouse_Clear_Command_ABC(m);Mouse_Clear_Drag_ABC(m);Destroy_Selection_Overlay_OI(m);}
  else {Destroy_Selection_Overlay_OI(m);Mouse_Clear_Drag_ABC(m);}
 };
 switch(action) {
 case 0:m->Left=1;start_selection();start_command();return 1;
 case 1:case 10: {
  const bool primary=action==1;m->Left=0;
  if(m->Chord==1) {m->SwallowRight=1;Mouse_Cancel_Chord_ABC(m);return 1;}
  const float distance=Mouse_Max_Distance_ABC(m->SelectionX-point[0],m->SelectionY-point[1]);
  if(m->SelectionDragging && *engine::config::Game_Constants_Field<float,0x11f8>()<distance) {
   if(Current_Game_ABC() && Mouse_Mode_ABC(30)==1) {
    if(!suppressed) {m->DragAudio=0;const auto additive=Mouse_Shift_ABC()==1;float copy[4];copy[0]=point[0];copy[1]=point[1];Drag_Select_Objects_XJ(m,copy,static_cast<std::uint8_t>(additive),1);}
    else Mouse_Clear_Drag_ABC(m);
   }finish_release(primary);return 1;
  }
  if(suppressed) {finish_release(primary);return 1;}
  void* reticle;auto* object=static_cast<Mouse_Object_ABC*>(Mouse_Pick_ABC(m,point,reticle));float world[4];Mouse_World_ABC(world);
  auto cursor=Mouse_Cursor_ABC(m,object,world,point);
  if(primary) {
   if(cursor==8 && !m->AllowCursorEight)cursor=7;
   if(m->RouteActive && m->Route)cursor=0x12;
   const float d=Mouse_Max_Distance_ABC(m->SelectionX-point[0],m->SelectionY-point[1]);
   const bool mid_drag=m->SelectionDragging && d>*engine::config::Game_Constants_Field<float,0x11f4>() && *engine::config::Game_Constants_Field<float,0x11f8>()>d;
   bool clear=true;
   if(cursor==1 && !mid_drag) {
    if(!object || object->State==-1 || !object->Parent || object->Parent->ParentState==-1) {
     dispatch(cursor,object,reticle);clear=!Mouse_Preserves_Selection_ABC(cursor);
    }else dispatch(0x10,object->Parent,reticle);
   }else {
    if(cursor==1)cursor=4;
    bool select=cursor-10U<2;
    if(cursor==4 && object) {
     bool eligible=true;
     const auto owner=object->Player;
     if(owner!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
      void* p=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner);
      void* current=Current_Pointer(::players::Primary_Field<void>());
      if(!Flag_Table_Is_Clear_For_Entry(p,current) || !object->Type->AlliedSelection)eligible=false;
     }
     if(eligible && ::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object)) && Current_Game_ABC() && Mouse_Mode_ABC(30) && (!m->SelectionDragging || *engine::config::Game_Constants_Field<float,0x11f4>()>=d || d>=*engine::config::Game_Constants_Field<float,0x11f8>()))select=true;
    }
    if(select)dispatch(1,object,reticle);
    else {dispatch(cursor,object,reticle);clear=!Mouse_Preserves_Selection_ABC(cursor);}
   }
   if(clear)Clear_Selection_And_Release_Objects_BV(m);
  }else {
   if(cursor-10U<2)cursor=1;
   else if(cursor==4 && object)cursor=1;
   else if(!(cursor<0x23 && ((0x41ffd002eULL>>(cursor&63))&1))) {
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc1>()==1)*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc1>()=0;
    else if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc2>()==1)*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc2>()=0;
    else if(cursor!=0x1f) {
     Queue_Clear_Selection_Event(m);
     if(!*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a993>() && Current_Game_ABC() && Mouse_Mode_ABC(31)==1 && Mouse_Campaign_Get_ABC() && Mouse_Campaign_Get_ABC()->Mode==0)Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),nullptr,0);
    }
   }
   bool clear=false;
   if(m->RouteActive && m->Route) {dispatch(0x12,object,reticle);clear=true;}
   else if(cursor==1 && object && object->State!=-1 && object->Parent && object->Parent->ParentState!=-1) {dispatch(0x10,object->Parent,reticle);clear=true;}
   else if(cursor==1 || (cursor<=0x1f && ((0xc0057e04U>>(cursor&31))&1)) || cursor-0x13U<=9) {dispatch(cursor,object,reticle);clear=!Mouse_Preserves_Selection_ABC(cursor);}
   if(clear)Clear_Selection_And_Release_Objects_BV(m);
  }
  finish_release(primary);return 1;
 }
 case 2:case 0xb: {
  float copy[4];copy[0]=point[0];copy[1]=point[1];
  if(Current_Game_ABC() && Mouse_Mode_ABC(31)==1) {
   if(Pick_Object_At_Point_SO(m,copy,nullptr)==*engine::ui::Command_Bar_At<void*,0x140b2a0b0>())Process_Campaign_Selection_AAZ(engine::ui::Command_Bar_At<void,0x140b27f60>());
   return 1;
  }
  void* reticle;auto* object=static_cast<Mouse_Object_ABC*>(Mouse_Pick_ABC(m,point,reticle));float world[4];Mouse_World_ABC(world);
  const auto cursor=Mouse_Cursor_ABC(m,object,world,point);
  if(cursor-10U<2 || (object && cursor==4 && action==0xb) || cursor==1 || cursor==2) {
   if(Mouse_Control_ABC())Select_Matching_Category_TP(m,object->Type,0);else Select_All_Of_Type_TV(m,object->Type,0);
  }else if(action==2) {
   if(cursor==4) {copy[0]=point[0];copy[1]=point[1];Issue_Mouse_Movement_AAE(m,copy,1,0);}
   else if(cursor==5 || cursor==0x22)Issue_Attack_Command_YC(m,object,reticle,1,0);
  }return 1;
 }
 case 3:case 0xc:
  m->Right=1;
  if(action==0xc && Mouse_Special_ABC(m))return 1;
  if((!Current_Game_ABC() || Mouse_Mode_ABC(30)!=1) && Mouse_Campaign_Get_ABC()->Mode==3)return 1;
  if(action==0xc && !*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RMBScroll))start_command();else begin_camera();
  return 1;
 case 4: {
  m->Right=0;
  if(m->Chord==1) {m->SwallowLeft=1;Mouse_Cancel_Chord_ABC(m);return 1;}
  if(Current_Game_ABC() && Mouse_Mode_ABC(30)==1) {
   float copy[4];copy[0]=point[0];copy[1]=point[1];void* out=nullptr;
   void* obj=Pick_Object_At_Point_SO(m,copy,&out);float world[4];Mouse_World_ABC(world);
   const auto cursor=Mouse_Cursor_ABC(m,obj,world,point);
   if(cursor==0x1e) {*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc5>()=0;*engine::ui::Command_Bar_At<std::uint32_t,0x140b29fc8>()=0;}
   else if(cursor==0x1f) {if(!Mouse_Alt_ABC())*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()=0;}
   else if(cursor-10U<2)dispatch(cursor,obj,nullptr);
  }
  bool clear=true;
  if((m->CameraX==point[0] && m->CameraY==point[1]) || (Current_Game_ABC() && Mouse_Mode_ABC(31)==1)) {
   engine::ui::Clear_Targeting_HUD_Lines(m);
   if(m->BuildType)Clear_Selection_References_YF(m,1);
   if(!Mouse_Special_ABC(m)) {
    Mouse_Clear_Queue_ABC(m);Clear_Command_Mode_Flags_PG(m);m->CameraPressed=0;Reset_Mode_Object_Flags_NT();return 1;
   }
  }else if(m->CameraDragging)clear=false;
  if(clear)Clear_Selection_And_Release_Objects_BV(m);
  Clear_Command_Mode_Flags_PG(m);m->CameraPressed=0;return 1;
 }
 case 6:m->Middle=1;return 1;
 case 7:m->Middle=0;Mouse_Reset_Camera_ABC();return 1;
 case 9:
  m->Left=1;if(m->BuildType)Clear_Selection_References_YF(m,1);
  if(!Mouse_Special_ABC(m))start_selection();return 1;
 case 0xd: {
  if(move_trace)move_trace->dragging=m->CommandDragging;
  m->Right=0;
  if(m->Chord==1) {m->SwallowLeft=1;Mouse_Cancel_Chord_ABC(m);return 1;}
  if(!suppressed) {
   const auto distance=Mouse_Max_Distance_ABC(m->CameraDeltaX,m->CameraDeltaY);
   if(!(0.08f<distance) || !*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RMBScroll) || (Current_Game_ABC() && Mouse_Mode_ABC(31)==1)) {
    const bool special=Mouse_Special_ABC(m);
    if(move_trace)move_trace->special=special;
    if(special) {Clear_Selection_And_Release_Objects_BV(m);return 1;}
    Reset_Mode_Object_Flags_NT();void* reticle;void* obj=Mouse_Pick_ABC(m,point,reticle,move_trace);
    float world[4];Mouse_World_ABC(world,true,move_trace);
    if(move_trace){
     move_trace->reticle=reticle;
     move_trace->object=obj;
     move_trace->terrain=world;
    }
    auto cursor=Mouse_Cursor_ABC(m,obj,world,point);bool send=false;
    if(move_trace)move_trace->terrain=nullptr;
    if(move_trace)move_trace->cursor=static_cast<int>(cursor);
    if(cursor==8)send=m->AllowCursorEight!=0;
    else if(cursor-0xcU<3)Reset_Mode_Object_Flags_NT();
    else if(cursor==0x1e) {*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc5>()=0;*engine::ui::Command_Bar_At<std::uint32_t,0x140b29fc8>()=0;}
    else if(cursor==0x1f) {if(!Mouse_Alt_ABC())*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()=0;else send=true;}
    else if(cursor>0x10 || !((0x10086U>>(cursor&31))&1))send=true;
    if(send) {
     const auto d=Mouse_Max_Distance_ABC(m->CommandX-point[0],m->CommandY-point[1]);
     if(m->CommandDragging && *engine::config::Game_Constants_Field<float,0x11f8>()<d && cursor==4)cursor=0;
     if(move_trace)move_trace->dispatch=static_cast<int>(cursor);
     dispatch(cursor,obj,reticle);
    }
   }
  }
  if(*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RMBScroll)) {Clear_Command_Mode_Flags_PG(m);m->CameraPressed=0;Clear_Selection_And_Release_Objects_BV(m);return 1;}
  Mouse_Clear_Command_ABC(m);Destroy_Pending_Game_Object(m);Flush_Resource_References_PB(m);Clear_Selection_And_Release_Objects_BV(m);return 1;
 }
 case 0xe: {
  if(!Current_Game_ABC() || Mouse_Mode_ABC(30)!=1)return 1;
  void* reticle;void* obj=Mouse_Pick_ABC(m,point,reticle);float world[4];Mouse_World_ABC(world);
  const auto cursor=Mouse_Cursor_ABC(m,obj,world,point);
  if(cursor==4) {float copy[4];copy[0]=point[0];copy[1]=point[1];Issue_Mouse_Movement_AAE(m,copy,1,0);}
  else if(cursor==5 || cursor==0x22)Issue_Attack_Command_YC(m,obj,reticle,1,0);
  return 1;
 }
 case 0xf:
  m->Middle=1;
  if((!Current_Game_ABC() || !Mouse_Mode_ABC(30)) && Mouse_Campaign_Get_ABC()->Mode==3)return 1;
  begin_camera();Begin_Camera_Drag_CW(m);return 1;
 case 0x10: {
  m->Middle=0;Clear_Command_Mode_Flags_PG(m);m->CameraPressed=0;
  float dx=m->CameraX-point[0],dy=m->CameraY-point[1];const float distance=std::sqrt(dx*dx+dy*dy);
  if(Mouse_Control_ABC() || 0.01f<distance)return 1;
  Mouse_Reset_Camera_ABC();return 1;
 }
 case 0x12:case 0x13:
  if(m->CameraPressed || !Current_Game_ABC())return 1;
  if(Mouse_Mode_ABC(30)==1) {void* camera=Mouse_Camera_ABC();reimpl::original<void(*)(void*,std::uint8_t,std::uint32_t)>(0x1402cf190)(camera,static_cast<std::uint8_t>(action==0x13),wheel);return 0;}
  if(!Current_Game_ABC() || Mouse_Mode_ABC(31)!=1)return 1;
  if(action==0x12)Refresh_Campaign_Selection_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>());else Select_Campaign_Object_AAL(engine::ui::Command_Bar_At<void,0x140b27f60>());
  return 0;
 case 0x15: {
  float now[4],previous_point[4];reimpl::original<float*(*)(float*,const float*)>(0x14026cba0)(now,point);
  reimpl::original<float*(*)(float*,const float*)>(0x14026cba0)(previous_point,engine::input::Camera_Mouse_Anchor());
  *engine::input::Camera_Mouse_Anchor()=point[0];*(engine::input::Camera_Mouse_Anchor()+1)=point[1];now[1]=1.0f-now[1];previous_point[1]=1.0f-previous_point[1];
  float speed=Mouse_Control_ABC()?1.0f:4.0f;const float dx=(now[0]-previous_point[0])*speed,dy=(now[1]-previous_point[1])*speed;
  Apply_Camera_Mouse_Delta_UG(Mouse_Camera_ABC(),dx,dy,0);
  void* obj=m->PlacementObject;if(!obj)return 0;
  if(Current_Game_ABC()) {Preview_Selection_Placement_ZW(Mouse_Placer_ABC(),reinterpret_cast<std::uint64_t>(obj),point);return 1;}return 0;
 }
 case 0x16:case 0x18: {
  if(action==0x16) {if(m->BuildType)Clear_Selection_References_YF(m,1);if(Mouse_Special_ABC(m))Clear_Selection_And_Release_Objects_BV(m);}
  if(m->SelectionPending)return 0;
  start_selection();Mouse_Clear_Command_ABC(m);
  float copy[4];copy[0]=point[0];copy[1]=point[1];void* out=nullptr;
  void* obj=Pick_Object_At_Point_SO(m,copy,&out);m->PlacementObject=obj;
  if(obj) {
   if(!Current_Game_ABC())return 0;void* placer=Mouse_Placer_ABC();
   const bool accepted=action==0x16?Begin_Object_Selection_WC(placer,obj,point):Select_Owned_Object_WI(placer,obj,point);
   if(!accepted)m->PlacementObject=nullptr;
  }return 1;
 }
 case 0x17:case 0x19: {
  // 0x17 reads the stored object after the two cleanup calls; 0x19 reads it first.
  void* obj=nullptr;if(action==0x19)obj=m->PlacementObject;
  Mouse_Clear_Drag_ABC(m);Mouse_Clear_Command_ABC(m);
  if(action==0x17) {Destroy_Pending_Game_Object(m);Flush_Resource_References_PB(m);obj=m->PlacementObject;}
  if(!obj) {
   float world[4];void* reticle=nullptr;
   if(action==0x17) {obj=Mouse_Pick_ABC(m,point,reticle);Mouse_World_ABC(world,false);}
   else Mouse_World_ABC(world,false);
   auto cursor=Mouse_Cursor_ABC(m,obj,world,point);
   if(action==0x19 || cursor-9U<3)dispatch(cursor,obj,reticle);
  }else {
   if(!Current_Game_ABC())return 0;
   Commit_Selection_Placement_ZW(Mouse_Placer_ABC(),reinterpret_cast<std::uint64_t>(obj),point);
  }
  m->PlacementObject=nullptr;return 0;
 }
 case 0x14: {
  Project_Tactical_Cursor_XM(m,point);Update_Tactical_Markers_AAK(m,point,0);
  if(Current_Game_ABC() && (Mouse_Mode_ABC(30)==1 || (Current_Game_ABC() && Mouse_Mode_ABC(31)==1))) {
   CURSORINFO info;info.cbSize=sizeof(info);info.flags=0;POINT pixel;
   HWND window=engine::graphics::Startup_Display_Window();
   if(!engine::application::Read_Background_Pointer(window,pixel)){
    if((*reimpl::at<BOOL(*)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&info))pixel=info.ptScreenPos;else {pixel.x=0;pixel.y=0;}
    (*reimpl::at<BOOL(*)(HWND,LPPOINT)>(reimpl::Import::USER32_ScreenToClient))(window,&pixel);
   }
   point[0]=static_cast<float>(pixel.x);point[1]=static_cast<float>(pixel.y);
   float now[4],prior[4];reimpl::original<float*(*)(float*,const float*)>(0x14026cba0)(now,point);
   reimpl::original<float*(*)(float*,const float*)>(0x14026cba0)(prior,engine::input::Camera_Mouse_Anchor());
   now[1]=1.0f-now[1];prior[1]=1.0f-prior[1];const float speed=Mouse_Control_ABC()?1.0f:4.0f;
   if(m->CameraLocked || *player_profile::Field<std::uint8_t>(&PlayerProfileClass::AbsoluteScroll) || !m->CameraPressed) {
    const float dx=(now[0]-prior[0])*speed,dy=(now[1]-prior[1])*speed;bool moved;
    if(Current_Game_ABC() && Mouse_Mode_ABC(31)==1)moved=reimpl::original<bool(*)(void*,float,float,std::uint8_t)>(0x1403c3510)(Mouse_Campaign_Get_ABC(),dx,dy,0);
    else moved=Apply_Camera_Mouse_Delta_UG(Mouse_Camera_ABC(),dx,dy,0);
    m->CameraDeltaX=dx+m->CameraDeltaX;m->CameraDeltaY=dy+m->CameraDeltaY;
    if(moved) {
     POINT anchor;anchor.x=_mm_cvtt_ss2si(_mm_set_ss(*engine::input::Camera_Mouse_Anchor()));anchor.y=_mm_cvtt_ss2si(_mm_set_ss(*(engine::input::Camera_Mouse_Anchor()+1)));
     window=engine::graphics::Startup_Display_Window();
     (*reimpl::at<BOOL(*)(HWND,LPPOINT)>(reimpl::Import::USER32_ClientToScreen))(window,&anchor);
     (*reimpl::at<BOOL(*)(int,int)>(reimpl::Import::USER32_SetCursorPos))(anchor.x,anchor.y);
     m->CameraX=0;m->CameraY=0;return 0;
    }
   }
   *engine::input::Camera_Mouse_Anchor()=point[0];*(engine::input::Camera_Mouse_Anchor()+1)=point[1];
  }
  if(m->SelectionPending && !m->SelectionDragging && !*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a012>() && !*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>() && !Mouse_Alt_ABC() && m->SelectionPending && !m->SelectionDragging && Current_Game_ABC() && Mouse_Mode_ABC(30)==1) {
   m->SelectionDragging=1;auto* player=static_cast<Mouse_Player_ABC*>(Current_Pointer(::players::Primary_Field<void>()));
   if(player->Colors) {
    float color[4];Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(player->Colors,0)));
    if(*engine::config::Game_Constants_Field<std::uint8_t,0x321>()) {
     float override_color[4];Copy_Float4(override_color,engine::config::Game_Constants_Field<float,0x324>());std::memcpy(color,override_color,16);

    }
    engine::graphics::Set_Tactical_Selection_Colors(color);

   }
  }
  if(m->CommandPending && !m->CommandDragging && !*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a012>() && Current_Game_ABC() && Mouse_Mode_ABC(30)==1)m->CommandDragging=1;
  if(m->CameraPressed && !m->CameraDragging) {
   const float d=Mouse_Max_Distance_ABC(m->CameraDeltaX,m->CameraDeltaY);
   if(m->AlternateMap || !*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RMBScroll) || 0.08f<d || (Current_Game_ABC() && Mouse_Mode_ABC(31)==1))Begin_Camera_Drag_CW(m);
  }
  if(!m->RouteActive)m->LastHover=m->Hover;else if(!Update_Route_Preview_XB(m,point))return 0;
  if(m->SelectionDragging)Update_Selection_Drag_ZU(m,point);
  return 1;
 }
 default:return 0;
 }
}
}

REIMPL_REPLACE(0x140030fc0,leaf::Handle_Mouse_Command_ABC);
