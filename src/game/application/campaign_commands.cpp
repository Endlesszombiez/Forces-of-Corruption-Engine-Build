#include "game/ui/enhancement_panel.hpp"
#include "game/events/hyper_jump_returns.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_acx/leaf_api_acx.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/localization/database.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/ai/travel_weight_cache.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/config/game_constants.hpp"
#include "game/events/ev_c/set_gui_index_event.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/application/content_title.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/profile/player_profile.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/ability/planet_notice.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/camera/random.hpp"
namespace leaf { void Get_Transform_Translation_Entry(void*,float*); }
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/simulation/random_state.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/ui/contained_widget_slots.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/ui/battle_load.hpp"
#include "game/ui/gadget.hpp"
#include "game/datapack/dp_b/flagship_data_pack.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/dialog_input_activity.hpp"
#include "game/ui/story_summary.hpp"
#include "game/story/queued_events.hpp"
#include "game/ui/land_auto_resolve.hpp"
#include "game/render/skeleton_count.hpp"
#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/events/ev_a/select_event.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/events/ev_c/move_to_position_event.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/events/ev_d/move_through_objects_event.hpp"
#include "game/events/ev_a/invade_event.hpp"
#include "game/events/ev_c/reinforce_event.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/render/frame_diagnostic_capture.hpp"
#include "game/render/frame_completion.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include <memory>
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/modes/mode_vectors.hpp"
#include <algorithm>
#include "game/ui/dialog_storage.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_acv/leaf_api_acv.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/resources.hpp"
#include "game/modes/time_scale.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/queue.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/event.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_pl/fleet_tolls.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include <vector>
#include <string>
#include <charconv>
#include <limits>
#include "campaign_commands.hpp"
#include "game/timing/campaign_clock.hpp"
#include "game/modes/victory_state.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/ui/campaign_score.hpp"
#include "game/ui/menu_state.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/video/playback.hpp"
#include "runtime.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include <cmath>
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "development_session.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdio>
#include <cstring>
#include <stdexcept>
namespace engine::application {
namespace {
template<class T> T Read(const void* p,unsigned offset){T value;std::memcpy(&value,static_cast<const char*>(p)+offset,sizeof value);return value;}
// AAO's actual command-bar record stride; first field is a borrowed planet.
void Probe_Fleet_Movement(unsigned,bool survey=false);
void Probe_Planet_Clicks(unsigned);
void Probe_Fleet_Drag(unsigned);
struct Orbital_Begin {
 unsigned Hover=0;
 bool Issued=false;
 LPARAM Point=0;
} kuat_orbit;
struct Base_Encounter {
 unsigned Destination=0,Ship=0,Queued=0;
 bool Departed=false;
 int Defender=-1;
} base_encounter;
// Only the tactical scout recipe may choose Begin.
bool Scout_Tactical(){
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_SCOUT_SLOT")!="load"&&
     (engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="tactical"||
      engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="ping");
 return enabled;
}
bool Scout_Journey(){
 static const bool enabled=engine::development::Background()&&
     (Scout_Tactical()||engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="travel");
 return enabled;
}
std::vector<unsigned> scout_manifest;
bool Ion_Encounter(){
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
     engine::development::Environment("EAW_FORK_ION")==(Base_Title()?"1":"foc");
 return enabled;
}
// This opt-in Equal Footing fixture keeps the bomber source separate from
// the order of the merged fleet. Never retain object pointers across updates.
struct Ion_Escort {
 unsigned Lead=0,Origin=0,Goal=0,Sent=0;
 unsigned Sources[3]{}; // bomber squadron, fighter squadron, frigate
 bool InSpace=false;
 static bool Enabled(){
  static const bool enabled=Ion_Encounter()&&!Base_Title()&&
      engine::development::Environment("EAW_FORK_ION_ESCORT")=="1";
  return enabled;
 }
 static const char* Name(void* type){
  return type?reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8)->c_str():"";
 }
 static bool Live(void* object){
  return object&&!(Read<unsigned char>(object,0x3a0)&2)&&Read<int>(object,0x58)==0;
 }
 static void* Singleton(void* fleet,void* planet){
  if(!Live(fleet)||Read<void*>(fleet,0x2b0)!=planet||::gameobject::Fleet_Target(nullptr,fleet))return nullptr;
  auto* list=Read<void*>(fleet,0xc0);
  if(!list||Read<int>(list,0x18)!=1||!Read<void**>(list,0x10))return nullptr;
  auto* ship=Read<void**>(list,0x10)[0];
  return Live(ship)&&Read<void*>(ship,0x2b0)==fleet?ship:nullptr;
 }
 void Merge(void* fleet,void* origin,void* goal,const std::vector<void*>& fleets,unsigned updates){
  void* groups[]{fleet,nullptr,nullptr};
  const char* kinds[]{"Y-WING_SQUADRON","REBEL_X-WING_SQUADRON","NEBULON_B_FRIGATE"};
  for(auto* candidate:fleets){
   auto* ship=Singleton(candidate,origin);
   if(!ship)continue;
   const auto* type=Name(leaf::GameObject_Get_Effective_Type_OV(ship));
   for(int j=1;j<3;++j)if(!groups[j]&&!std::strcmp(type,kinds[j]))groups[j]=candidate;
  }
  Lead=Read<unsigned>(fleet,0x50);Origin=Read<unsigned>(origin,0x50);Goal=Read<unsigned>(goal,0x50);
  for(int j=0;j<3;++j){
   auto* ship=Singleton(groups[j],origin);
   if(!ship||std::strcmp(Name(leaf::GameObject_Get_Effective_Type_OV(ship)),kinds[j]))
    throw std::runtime_error("Missing local singleton for FoC ion escort");
   Sources[j]=Read<unsigned>(ship,0x50);
   std::fprintf(stderr,"Fork escort source: origin=%u fleet=%u ship=%u effective=%s owner=0\n",
                Origin,Read<unsigned>(groups[j],0x50),Sources[j],kinds[j]);
  }
  for(int j=1;j<3;++j){
   auto* event=new FleetManagementEventClass;
   const auto from=Read<unsigned>(groups[j],0x50);
   leaf::Set_Object_Reference_Ids(event,Origin,Lead,from,3,0,0x3fffff,0x3fffff);
   if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),event))
    throw std::runtime_error("FoC escort merge rejected");
   std::fprintf(stderr,"Fork escort merge: planet=%u into=%u from=%u update=%u\n",Origin,Lead,from,updates);
  }
  Sent=updates;std::fflush(stderr);
 }
 bool Verify(void* registry,void* fleet,const char* phase,unsigned updates)const{
  if(!Live(fleet)||Read<unsigned>(fleet,0x50)!=Lead)throw std::runtime_error("Lost FoC escort fleet");
  auto* list=Read<void*>(fleet,0xc0);
  const auto count=list?Read<int>(list,0x18):0;
  if(count<3&&phase&&!std::strcmp(phase,"merged")&&updates<=Sent+90)return false;
  if(count!=3||!Read<void**>(list,0x10))throw std::runtime_error("Wrong FoC escort size");
  auto** members=Read<void**>(list,0x10);
  for(unsigned id:Sources){
   auto* ship=collision::Find_Object_By_Id(registry,id);
   if(!Live(ship)||Read<void*>(ship,0x2b0)!=fleet||std::count(members,members+count,ship)!=1)
    throw std::runtime_error("FoC escort identity or parent changed");
  }
  if(phase)std::fprintf(stderr,"Fork escort roster: phase=%s fleet=%u bomber=%u fighter=%u frigate=%u owner=0 update=%u\n",
    phase,Lead,Sources[0],Sources[1],Sources[2],updates);
  return true;
 }
 // Send the frigate and fighter team ahead through ordinary queued orders.
 // The later native mouse selection must replace this group with bombers only.
 unsigned FighterTeam=0,Frigate=0,Ordered=0;
 std::vector<unsigned> Fighters;
 bool Selected=false,Measured=false;
 static bool Advance(){
  static const bool enabled=Enabled()&&engine::development::Environment("EAW_FORK_ION_ADVANCE")=="1";
  return enabled;
 }
 void Advance_Escorts(void* registry,unsigned frame){
  if(!InSpace||frame<220||Measured)return;
  auto actor=[&](unsigned id){
   auto* unit=collision::Find_Object_By_Id(registry,id);
   if(!Live(unit))throw std::runtime_error("FoC escort lost during approach check");
   return unit;
  };
  auto* team=actor(FighterTeam);
  auto* ship=actor(Frigate);
  for(auto id:Fighters){
   auto* fighter=actor(id);
   if(Read<void*>(fighter,0x2b0)!=team||Read<unsigned>(fighter,0x54)!=Sources[1])
    throw std::runtime_error("FoC fighter team changed before approach");
  }
  if(Read<unsigned>(ship,0x54)!=Sources[2])throw std::runtime_error("FoC frigate source changed");
  auto positions=[&](const char* phase){
   auto log=[&](unsigned id){
    auto* object=actor(id);
    std::fprintf(stderr,"Fork advance position: phase=%s frame=%u actor=%u x=%.3f y=%.3f\n",
                 phase,frame,id,Read<float>(object,0x78),Read<float>(object,0x7c));
   };
   log(FighterTeam);log(Frigate);
   for(auto id:Fighters)log(id);
  };
  if(!Ordered){
   auto publish=[](EventClass* event){
    event->PlayerID=0;
    auto* q=events::Outgoing_Field<events::Event_Queue>();
    const int before=q->Count;
    if(!leaf::Add_Outgoing_Event_SL(q,event)||q->Last!=event||q->Count!=before+1)
     throw std::runtime_error("FoC escort command rejected");
   };
   positions("start");
   auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
   select->Entries_48[0]=FighterTeam;select->Entries_48[1]=Frigate;
   select->Field_244=2;
   for(auto id:Fighters)select->Entries_48[select->Field_244++]=id;
   publish(select);
   auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
   move->PosX=-450.f;move->PosY=250.f;move->PosZ=0.f;
   publish(move);
   Ordered=frame;
   std::fprintf(stderr,"Fork advance order: frame=%u team=%u frigate=%u count=7 goal=-450,250\n",frame,FighterTeam,Frigate);
   return;
  }
  if(!Selected){
   auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),0);
   if(!list||Read<int>(list,0x30)!=7){
    if(frame<=Ordered+12)return;
    throw std::runtime_error("FoC escort selection not observed");
   }
   auto* node=Read<const void*>(list,0x10);
   auto* head=reinterpret_cast<const char*>(list)+8;
   auto expected=Fighters;
   expected.push_back(FighterTeam);expected.push_back(Frigate);
   for(unsigned j=0;j<7;++j){
    if(!node||node==head||!Read<void*>(node,0x18))throw std::runtime_error("Broken FoC escort selection");
    auto* obj=Read<char*>(node,0x18)-0x18;
    auto it=std::find(expected.begin(),expected.end(),Read<unsigned>(obj,0x50));
    if(it==expected.end()||actor(*it)!=obj)throw std::runtime_error("Unexpected FoC escort recipient");
    expected.erase(it);node=Read<const void*>(node,8);
   }
   if(node!=head)throw std::runtime_error("Extra FoC escort recipient");
   std::fprintf(stderr,"Fork advance selected: frame=%u team=%u frigate=%u fighters=5 bombers=0\n",frame,FighterTeam,Frigate);
   Selected=true;
  }
  if(frame==Ordered+180)positions("midpoint");
  if(frame>=Ordered+360){positions("moving");Measured=true;std::fflush(stderr);}
 }
 void Tactical(void* registry,unsigned frame){
  if(InSpace||frame<30||engine::ui::Dialog_Activity().Battle_Load)return;
  const char* names[]{"Y-WING","X-WING","NEBULON_B_FRIGATE"};
  unsigned counts[3]{};
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!Live(unit))continue;
   const auto source=Read<unsigned>(unit,0x54);
   for(int j=0;j<3;++j)if(source==Sources[j]){
    const auto* type=Name(Read<void*>(unit,0x298));
    if(std::strcmp(type,names[j]))continue;
    const auto id=Read<unsigned>(unit,0x50);
    if(collision::Find_Object_By_Id(registry,id)!=unit)throw std::runtime_error("Stale FoC escort ID");
    if(Advance()&&j==1){
     auto* parent=Read<void*>(unit,0x2b0);
     if(!Live(parent)||(FighterTeam&&Read<unsigned>(parent,0x50)!=FighterTeam))
      throw std::runtime_error("Missing common X-wing team");
     FighterTeam=Read<unsigned>(parent,0x50);
     Fighters.push_back(id);
    }
    if(Advance()&&j==2)Frigate=id;
    ++counts[j];
    std::fprintf(stderr,"Fork escort deployed: source=%u actor=%u type=%s owner=0 frame=%u\n",source,id,type,frame);
   }
  }
  std::fprintf(stderr,"Fork escort deployed totals: bombers=%u fighters=%u frigates=%u frame=%u\n",counts[0],counts[1],counts[2],frame);
  if(counts[0]!=3||counts[1]!=5||counts[2]!=1)throw std::runtime_error("Incomplete FoC escort deployment");
  InSpace=true;
 }
} ion_escort;
// Private ID 28 encounter. Use only existing stationary Empire singletons.
struct Scout_Escort {
 static bool Rebel_Station(){
  static const bool alternate=!Base_Title()&&engine::development::Environment("EAW_FORK_SCOUT_RECAST")=="foc";
  return alternate;
 }
 static const char* Home(){return Base_Title()?"TARIS":Rebel_Station()?"DANTOOINE":"CORELLIA";}
 static const char* Goal(){return Base_Title()?"ATZERRI":Rebel_Station()?"MUUNILINST":"BOTHAWUI";}

 unsigned Sent=0,Lead=0,Scout=0,Support=0,Origin=0;
 static bool Enabled(){
  static const bool enabled=Scout_Tactical()&&engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="ping"&&
      engine::development::Environment("EAW_FORK_SCOUT_ESCORT")=="1";
  return enabled;
 }
 static bool Owned(void* registry,void* p){
  return p&&Read<int>(p,0x58)==1&&!(Read<unsigned char>(p,0x3a0)&2)&&
      collision::Find_Object_By_Id(registry,Read<unsigned>(p,0x50))==p;
 }
 bool Prepare(void* registry,int local,const std::vector<void*>& fleets,unsigned updates){
  if(local!=1)throw std::runtime_error("Unexpected scout escort owner");
  if(Sent){
   auto* fleet=collision::Find_Object_By_Id(registry,Lead);
   auto* planet=collision::Find_Object_By_Id(registry,Origin);
   if(!Owned(registry,fleet)||!Owned(registry,planet)||Read<void*>(fleet,0x2b0)!=planet||
      ::gameobject::Fleet_Target(nullptr,fleet))throw std::runtime_error("Lost stationary scout fleet");
   auto* list=Read<void*>(fleet,0xc0);
   const auto count=list?Read<int>(list,0x18):0;
   if(count==1&&updates<=Sent+90)return false;
   auto** units=list?Read<void**>(list,0x10):nullptr;
   if(count!=2||!units)throw std::runtime_error("Unexpected scout merge size");
   for(unsigned id:{Scout,Support}){
    auto* unit=collision::Find_Object_By_Id(registry,id);
    if(!Owned(registry,unit)||Read<void*>(unit,0x2b0)!=fleet||std::count(units,units+2,unit)!=1)
     throw std::runtime_error("Lost scout merge member");
   }
   return true;
  }
  void* groups[2]{};
  void* units[2]{};
  for(auto* fleet:fleets){
   if(!Owned(registry,fleet)||::gameobject::Fleet_Target(nullptr,fleet))continue;
   auto* planet=Read<void*>(fleet,0x2b0);
   if(!Owned(registry,planet)||Read<unsigned char>(planet,0x335)==0xff||
      std::strcmp(Ion_Escort::Name(Read<void*>(planet,0x298)),Home()))continue;
   auto* data=Read<void*>(fleet,0xc0);
   if(!data||Read<int>(data,0x18)!=1||!Read<void**>(data,0x10))continue;
   auto* ship=Read<void**>(data,0x10)[0];
   if(!Owned(registry,ship)||Read<void*>(ship,0x2b0)!=fleet)continue;
   const auto* name=Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(ship));
   const int slot=!std::strcmp(name,"TIE_SCOUT_SQUADRON")?0:!std::strcmp(name,"ACCLAMATOR_ASSAULT_SHIP")?1:-1;
   if(slot<0)continue;
   if(groups[slot])throw std::runtime_error("Ambiguous scout escort source");
   groups[slot]=fleet;units[slot]=ship;
  }
  if(!groups[0]||!groups[1]||Read<void*>(groups[0],0x2b0)!=Read<void*>(groups[1],0x2b0))
   throw std::runtime_error("Missing colocated scout escort");
  Origin=Read<unsigned>(Read<void*>(groups[0],0x2b0),0x50);
  Lead=Read<unsigned>(groups[0],0x50);Scout=Read<unsigned>(units[0],0x50);Support=Read<unsigned>(units[1],0x50);
  const auto from=Read<unsigned>(groups[1],0x50);
  auto* event=new FleetManagementEventClass;
  leaf::Set_Object_Reference_Ids(event,Origin,Lead,from,3,0,0x3fffff,0x3fffff);
  if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),event))
   throw std::runtime_error("Scout escort merge rejected");
  Sent=updates;
  std::fprintf(stderr,"Fork scout merge: origin=%u fleet=%u scout=%u from=%u support=%u owner=1 update=%u\n",
      Origin,Lead,Scout,from,Support,Sent);
  return false;
 }
 void Tactical(void* registry,unsigned frame)const{
  unsigned count=0;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<unsigned>(unit,0x54)!=Support||!Owned(registry,unit)||
      std::strcmp(Ion_Escort::Name(Read<void*>(unit,0x298)),"ACCLAMATOR_ASSAULT_SHIP"))continue;
   ++count;
   std::fprintf(stderr,"Fork scout support: frame=%u source=%u actor=%u type=ACCLAMATOR_ASSAULT_SHIP owner=1\n",
       frame,Support,Read<unsigned>(unit,0x50));
  }
  if(count!=1)throw std::runtime_error("Scout escort deployment not confirmed");
 }
} scout_escort;
bool Wing_Encounter(){
 if(Ion_Encounter())return true;
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
     engine::development::Environment("EAW_FORK_BASE_SPOILER")==(Base_Title()?"1":"foc");
 return enabled;
}
bool Base_Turbo(){
 static const bool enabled=Base_Title()&&engine::development::Background()&&
     engine::development::Environment("EAW_FORK_BASE_TURBO")=="1";
 return enabled;
}
bool Interdict_Attack(){
 static const bool enabled=Base_Title()&&engine::development::Background()&&
     engine::development::Environment("EAW_FORK_BASE_INTERDICT")=="1";
 return enabled;
}
bool Base_Attack(){
 static const bool enabled=(Base_Title()||Wing_Encounter())&&engine::development::Background()&&
     engine::development::Environment("EAW_FORK_BASE_ATTACK")=="1";
 return enabled;
}
bool tactical_begin_requested=false;void* tactical_campaign=nullptr;unsigned tactical_target=0x3fffff,tactical_requested_at=0;
bool tactical_button_held=false;DWORD tactical_down_tick=0;unsigned tactical_down_render=0;LPARAM tactical_point=0;
struct Planet_Record {void* Object;char Padding[0x180];};
bool Defend_Survey(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_DEFEND_SURVEY")=="1";
 return enabled;
}
const char* Defend_Name(const void* type){
 return type?reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8)->c_str():"<none>";
}
static_assert(sizeof(Planet_Record)==0x188);
}
namespace {
struct Retreat_Save_Probe {
 bool Ready=false;
 unsigned ReturnPlanet=0x3fffff;
 std::vector<unsigned> Survivors,Casualties;
};
Retreat_Save_Probe retreat_save;
bool replay_battle_autosave=false;
bool story_map_resumed=false;
std::vector<unsigned> postbattle_ids;
}
// Carry IDs only. Loading replaces the mode, its registry and its GUI.
void Begin_Postbattle_Save(const unsigned* ids,unsigned count){
 if(!count||count>127||!postbattle_ids.empty())throw std::runtime_error("Invalid postbattle roster");
 postbattle_ids.assign(ids,ids+count);
}
void Probe_Fork_Save_Dialog(unsigned,unsigned,bool tactical_write=false);
namespace {
void Probe_Tactical_Load_Button(unsigned renders){
 // The real loading screen has its own Begin control after native load
 // completion. Treat it as a separate user action, including during pause.
 static unsigned begin_stage=0,begin_render=0;static DWORD begin_tick=0;static LPARAM begin_point=0;static bool described=false;
 if(!engine::ui::Dialog_Activity().Battle_Load){
  begin_stage=0;described=false;return;
 }
 if(!engine::ui::Battle_Load().Ready){
  auto* gui=engine::ui::Primary_GUI_Field<void,0>();
  auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Battle_Load().Dialog));
  game_stl::String key;game_stl::Construct_Empty(&key);leaf::Assign_String_TA(&key,"IDC_BEGIN_BUTTON",16);
  auto* button=dialog?static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&key))):nullptr;game_stl::Tidy(&key);
  if(!described){described=true;std::fprintf(stderr,"Fork tactical loading Begin state: dialog_found=%u control_found=%u dialog_enabled=%u fade=%g active=%u enabled=%u text=%llu x=%g y=%g width=%g height=%g\n",unsigned(dialog!=nullptr),unsigned(button!=nullptr),dialog?unsigned(dialog->Enabled):0,dialog?double(dialog->Fade):0,button?unsigned(button->Active):0,button?unsigned(button->Enabled):0,button?static_cast<unsigned long long>(button->Text.Size):0,button?double(button->Geometry[0]):0,button?double(button->Geometry[1]):0,button?double(button->Geometry[2]):0,button?double(button->Geometry[3]):0);std::fflush(stderr);}
  if(dialog&&button&&dialog->Fade==1.0f&&dialog->Enabled&&!dialog->Closed&&button->Active&&button->Enabled&&button->Text.Size){
   if(begin_stage==0){
    RECT client{};GetClientRect(Current().Window,&client);
    const float x=(dialog->X+button->Geometry[0]+button->Geometry[2]*.5f)*client.right;
    const float y=(dialog->Y+button->Geometry[1]+button->Geometry[3]*.5f)*client.bottom;
    if(!std::isfinite(x)||!std::isfinite(y)||x<1||y<1||x>=client.right-1||y>=client.bottom-1)throw std::runtime_error("Loading Begin control center is outside the actual client");
    begin_point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));SendMessageA(Current().Window,WM_MOUSEMOVE,0,begin_point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(begin_point));begin_stage=1;begin_render=renders;begin_tick=GetTickCount();
   }else if(begin_stage==1&&renders>begin_render+2&&GetTickCount()-begin_tick>=100){
    begin_stage=2;begin_render=renders;begin_tick=GetTickCount();SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,begin_point);
    std::fprintf(stderr,"Fork tactical loading Begin down: dialog=%d render=%u\n",dialog->Id,renders);std::fflush(stderr);
   }else if(begin_stage==2&&renders>begin_render+2&&GetTickCount()-begin_tick>=75){
    begin_stage=3;SendMessageA(Current().Window,WM_LBUTTONUP,0,begin_point);
    std::fprintf(stderr,"Fork tactical loading Begin released: render=%u\n",renders);std::fflush(stderr);
   }
  }
 }
}

static void Observe_Defiler_Plot(void* mode,unsigned frame) {
 const bool bothawui=engine::development::Environment("EAW_FORK_BOTHAWUI")=="1";
 if(!bothawui&&engine::development::Environment("EAW_FORK_DEFILER_MISSION")!="1")return;
 auto* owner=static_cast<char*>(mode)+0xa0;
 const auto* source=reinterpret_cast<const game_stl::String*>(owner);
 auto* plots=reinterpret_cast<foundation::UInt32PointerMap*>(owner+0x60);
 const char* name=bothawui?"Story_Underworld_Bothawui_Intimidation.xml":"Story_Underworld_Utapau_Kidnapping.xml";
 auto* found=foundation::Find_UInt32_Pointer_Map(plots,leaf::crc32_bytes_Entry(name,static_cast<unsigned>(std::strlen(name)),0));
 auto* plot=found?reinterpret_cast<void*>(found->Value):nullptr;
 auto* script=plot?Read<const char*>(plot,0x610):nullptr;
 auto* player=plot?Read<void*>(plot,0x638):nullptr;
 std::fprintf(stderr,"Fork %s plot: frame=%u file=%s plots=%llu found=%u active=%u owner=%u player=%d script=%s\n",
              bothawui?"Bothawui":"Utapau",frame,source->c_str(),static_cast<unsigned long long>(plots->Count),unsigned(plot!=nullptr),
              plot?unsigned(Read<unsigned char>(plot,0x660)):0,unsigned(plot&&Read<void*>(plot,0x630)==owner),
              player?Read<int>(player,0x4c):-1,script?reinterpret_cast<const game_stl::String*>(script+0x68)->c_str():"-");
 std::fflush(stderr);
}

// Private direct invasion probe. The two campaign reserves are distinct from
// the deployed transport that Probe_Land_Contact identifies via its soldiers.
struct Yavin_Retreat_Probe {
 void* Registry=nullptr;
 bool Settled=false,Interactive=false,SaveStarted=false;
};
Yavin_Retreat_Probe yavin_retreat;
bool Yavin_Retreat_Requested(){
 static const bool requested=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_YAVIN_LAND_RETREAT")=="1";
 return requested;
}
void Observe_Yavin_Return(void* mode,unsigned updates){
 if(yavin_retreat.Interactive||!Current().Input_Enabled||!engine::ui::Peek_Command_Bar()||
    engine::ui::Dialog_Activity().Battle_End||engine::ui::Dialog_Activity().Battle_Load||
    *engine::modes::Manager_Field<int,0x2c>())return;
 auto* registry=Read<void*>(mode,0x18);
 if(!yavin_retreat.Settled||mode!=tactical_campaign||!registry||registry!=yavin_retreat.Registry)
  throw std::runtime_error("Yavin withdrawal returned without terrain movement or to a different campaign");
 if(Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1)return;
 auto* planet=collision::Find_Object_By_Id(registry,tactical_target);
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 const int owner=planet?Read<int>(planet,0x58):-1;
 if(tactical_target!=22||(owner!=0&&owner!=1)||local!=1)
  throw std::runtime_error("Yavin return lost the local player or a participating planet owner");
 // This is the first interactive update only. Probe_Tactical_Return must still
 // confirm the actual planet click, selection and continuing campaign clock.
 std::fprintf(stderr,"Fork Yavin galaxy interactive: planet=%u owner=%d player=%d same_registry=1 input=1 paused=0 queues=0,0 frame=%u update=%u\n",
              tactical_target,owner,local,Read<unsigned>(mode,0x10),updates);
 std::fflush(stderr);yavin_retreat.Interactive=true;
}

bool Observe_Land_Battle(const char* stage,unsigned updates,unsigned renders){
 static void* tactical=nullptr;
 static unsigned first_update=0,first_render=0,first_frame=0;
 static bool started=false,captured=false,complete=false;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 static const bool compound=engine::development::Background()&&
   engine::development::Environment("EAW_FORK_UTAPAU_COMPOUND")=="1"&&
   engine::development::Environment("EAW_FORK_DEFILER_MISSION")=="1"&&
   engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 static const bool intimidation=engine::development::Background()&&
   !engine::development::Environment("EAW_FORK_INTIMIDATION").empty();
 if(mode&&complete&&(Land_Contact_Enabled()||Kuat_Withdrawal_Enabled()||compound||intimidation)){
  if(Yavin_Retreat_Requested()&&!std::strcmp(stage,"UpdateReturned")&&
     *static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   Observe_Yavin_Return(mode,updates);
  Probe_Tactical_Return(mode,stage,updates,renders,tactical_target,compound||intimidation);
  if(*static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||
     engine::ui::Dialog_Activity().Battle_End)return true;
 }
 if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()){
  if(tactical||updates>tactical_requested_at+600)
   throw std::runtime_error("Land battle did not remain in native land mode");
  return true;
 }
 if(!Current().Windowed||!Read<void*>(mode,0x18))throw std::runtime_error("Land probe lost its window or registry");
 const auto frame=Read<unsigned>(mode,0x10);
 if(!tactical){
  tactical=mode;first_update=updates;first_render=renders;first_frame=frame;
  Observe_Defiler_Plot(mode,frame);
  std::fprintf(stderr,"Fork land tactical observed: planet=%u native_mode=LandMode registry_present=1 frame=%u update=%u render=%u windowed=1\n",
               tactical_target,frame,updates,renders);
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(mode!=tactical)throw std::runtime_error("Land battle changed mode instance");
 Probe_Tactical_Load_Button(renders);
 if(engine::ui::Dialog_Activity().Battle_Load)return true;
 if(!started&&frame>first_frame){
  started=true;
  std::fprintf(stderr,"Fork land simulation started: frame=%u update=%u render=%u\n",frame,updates,renders);
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(!captured&&frame>=first_frame+30){
  captured=true;
  engine::graphics::Request_Development_Stage_Capture();
 }
 static const bool orders=engine::development::Environment("EAW_FORK_LAND_ORDERS")=="1";
 static const bool restore=engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 static const bool save=engine::development::Environment("EAW_FORK_TACTICAL_SAVE")=="1";
 if(restore&&Land_Clock_Reader()){
  if(!std::strcmp(stage,"RenderReturned"))Probe_Land_Recast(mode);
  return true;
 }
 if(restore){
  // Keep the restored order entirely passive, including its arrival capture.
  // Only a subsequent render may start a new selection on the landing site.
  static const bool follow=engine::development::Environment("EAW_FORK_LAND_FOLLOWUP")=="1";
  static bool settled=false,announced=false;
  static unsigned settled_frame=0;
  if(!settled&&!Await_Restored_Order(mode)){
   settled=true;
   settled_frame=frame;
  }
  static const bool reinforce=engine::development::Environment("EAW_FORK_LAND_REINFORCEMENT")=="1";
  if(complete&&!std::strcmp(stage,"UpdateReturned")&&(reinforce||Land_Contact_Enabled()))
   Observe_Landing_Zone(mode,updates);
  if(complete&&!std::strcmp(stage,"RenderReturned")&&(reinforce||Land_Contact_Enabled())){
   if(reinforce){
    if(!settled||frame<=settled_frame+3)return true;
    Probe_Land_Reinforcement(mode,updates,renders);
    if(!Land_Contact_Enabled()||!Land_Reinforcement_Ready(updates))return true;
   }
   static bool requested=false;
   if(!requested&&engine::ui::Peek_Command_Bar()){
    requested=true;
    engine::ui::Named_Callback_1403477d0(nullptr);
   }
   if(settled&&frame>settled_frame+3)Probe_Land_Contact(mode,updates,renders);
  }
  if(compound&&settled&&complete&&frame>settled_frame+3&&!std::strcmp(stage,"RenderReturned"))
   Probe_Defiler_Objectives(mode,updates,renders);
  if(settled&&follow&&complete&&frame>settled_frame+3&&!std::strcmp(stage,"RenderReturned")){
   if(!announced){
    std::fprintf(stderr,"Fork land followup: settled_frame=%u frame=%u update=%u\n",settled_frame,frame,updates);
    std::fflush(stderr);announced=true;
   }
   Probe_Land_Orders(mode,updates,renders);
  }
 }else if(intimidation&&complete&&frame>=first_frame+150&&!std::strcmp(stage,"RenderReturned")){
  Probe_Defiler_Objectives(mode,updates,renders);
 }else if(complete&&frame>=first_frame+130&&!std::strcmp(stage,"RenderReturned")&&
          Kuat_Drop_Enabled()){
  Probe_Land_Reinforcement(mode,updates,renders);
 }else if(orders&&complete&&frame>=first_frame+130&&!std::strcmp(stage,"RenderReturned")){
  Probe_Land_Orders(mode,updates,renders);
  if(Yavin_Retreat_Requested()){
   if(!yavin_retreat.Registry||tactical_target!=22)
    throw std::runtime_error("Direct Yavin retreat lacks the invasion registry");
   // Phase 8 requires an accepted position event, observed displacement,
   // native idle and arrival within tolerance. Leave time for its capture.
   if(Land_Reinforcement_Ready(updates)){
    if(!yavin_retreat.Settled){
     const int player=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
     if(player!=1)throw std::runtime_error("Yavin tactical player changed");
     std::fprintf(stderr,"Fork Yavin terrain settled: planet=%u player=%d frame=%u update=%u\n",
                  tactical_target,player,frame,updates);
     std::fflush(stderr);yavin_retreat.Settled=true;
    }
    // The normal group order must be moving before it can request the HUD
    // withdrawal. No coordinator, winner or result is written by this probe.
    Probe_Land_Contact(mode,updates,renders);
   }
  }
  if(save&&Tactical_Save_Unit()!=0x3fffff)Probe_Fork_Save_Dialog(updates,renders,true);
 }
 if(!complete&&frame>=first_frame+120&&updates>=first_update+120&&renders>=first_render+120){
  Observe_Defiler_Plot(mode,frame);
  Observe_Land_Units(mode,updates);
  complete=true;
  std::fprintf(stderr,"Fork land tactical complete: planet=%u native_mode=LandMode updates=%u renders=%u advanced_frames=%u windowed=1 native_loop=1 update=%u\n",
               tactical_target,updates-first_update,renders-first_render,frame-first_frame,updates);
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }
 return true;
}
}
namespace {
bool patrol_overview=false,byss_settled=false;
unsigned sortie_ship=0x3fffff,sortie_fleet=0x3fffff;
unsigned hero_battle_ship=0x3fffff;
int hero_battle_opponent=-1;
void* Returned_Hero_Ship(void*);
std::vector<unsigned> Returned_Hero_Roster(void*);
constexpr unsigned droids_type=3559030650u;
void Trace_Hero_Timers(void*,const char*,unsigned* hero_due=nullptr,unsigned watched_type=2029742590u);
bool Return_To_Byss(){
 static const bool requested=engine::development::Background()&&
   engine::development::Environment("EAW_FORK_BYSS_RETURN")=="load"&&
   engine::development::Environment("EAW_FORK_BYSS_REVISIT")=="1"&&
   engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1";
 return requested;
}
// Track both sides, the former squadron containers and their original fighters.
// Keep Tatooine last so the post-load input test selects the destination.
constexpr unsigned refuge_ids[]{5,13,41203,7,137,138,279,280,281,282,283,284,286,287,288,289,
                                291,292,293,294,296,298,787,831,832,833,41202,295,24};
void Observe_Orbit_Registry(void* registry,bool space,unsigned frame,unsigned planet=16,int opponent=6){
 const char* phase=space?"space":"galaxy";
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
  const int player=Read<int>(unit,0x58);
  if(player!=0&&player!=opponent)continue;
  if(!space){
   auto* obj=unit;
   for(unsigned depth=0;obj&&depth<8&&Read<unsigned>(obj,0x50)!=planet;++depth)obj=Read<void*>(obj,0x2b0);
   if(!obj||Read<unsigned>(obj,0x50)!=planet)continue;
  }
  auto* parent=Read<void*>(unit,0x2b0);
  auto* type=Read<void*>(unit,0x298);
  if(!type)continue;
  auto* name=reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8);
  std::fprintf(stderr,"Fork %s object: phase=%s frame=%u id=%u owner=%d type=%s crc=%u parent=%u source=%u\n",
    planet==16?"kuat":"sortie",phase,frame,Read<unsigned>(unit,0x50),player,name->c_str(),Read<unsigned>(type,0x11c),
    parent?Read<unsigned>(parent,0x50):0x3fffffu,Read<unsigned>(unit,0x54));
 }
 std::fflush(stderr);
}
void Begin_Kuat_Orbit(unsigned updates,unsigned renders){
 if(updates<kuat_orbit.Hover+4)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
 if(!mode||!bar||!widget||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
  throw std::runtime_error("Kuat orbital decision lost its campaign");
 auto* registry=Read<void*>(mode,0x18);
 auto* head=leaf::Get_Item_470_If_Count_Positive_Entry(registry);
 float pixel[2]{float(LOWORD(kuat_orbit.Point)),float(HIWORD(kuat_orbit.Point))};
 void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
 if(hit!=widget||!head||Read<unsigned>(head,0)!=16||Read<int>(head,4)!=6||Read<int>(head,8)!=0||
    Read<int>(registry,0x478)!=1||Read<int>(registry,0x490))throw std::runtime_error("Kuat orbital decision moved");
 Observe_Orbit_Registry(registry,false,Read<unsigned>(mode,0x10));
 tactical_campaign=mode;tactical_target=16;tactical_requested_at=updates;
 tactical_point=kuat_orbit.Point;tactical_button_held=true;tactical_down_tick=GetTickCount();tactical_down_render=renders;
 kuat_orbit.Issued=true;
 std::fprintf(stderr,"Fork space tactical begin input issued: planet=16 widget=565 native_picker=1 update=%u\n",updates);
 std::fflush(stderr);
 SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,tactical_point);
}
}
unsigned Hero_Battle_Source(){return hero_battle_ship;}
void Trace_Aura_Campaign(void* mode,const char* phase){
 static void* suspended=nullptr;
 static void* registry=nullptr;
 if(!suspended){suspended=mode;registry=Read<void*>(mode,0x18);}
 if(mode!=suspended||Read<void*>(mode,0x18)!=registry)
  throw std::runtime_error("Restored battle returned to a different campaign");
 Trace_Assault_Galaxy(mode,phase);
 Trace_Hero_Timers(registry,phase);
}
// Observe the campaign squadron's tactical instances after 120 native frames.
// A registered power and a clock do not prove selection, use or reveal.
bool Defend_Tactical(){
 static const bool enabled=Defend_Survey()&&engine::development::Environment("EAW_FORK_DEFEND_TACTICAL")=="1";
 return enabled;
}
struct Defend_Encounter {
 unsigned Target=0,Decision=0;
 int Opponent=-1;
 std::vector<unsigned> Ships,Roots;
};
Defend_Encounter defend_encounter;
void Observe_Defend_Roster(void* registry,unsigned frame){
 // The campaign objects belong to a different registry. Match only durable
 // source IDs, then obtain every behavior from the current tactical hull.
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 if(local!=0||defend_encounter.Ships.size()!=2)throw std::runtime_error("Missing Defend tactical cohort");
 unsigned count=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&2))continue;
  auto* type=Read<void*>(unit,0x298);
  if(!type||Read<unsigned>(type,0x11c)!=761102125u)continue;
  const auto id=Read<unsigned>(unit,0x50),source=Read<unsigned>(unit,0x54);
  if(collision::Find_Object_By_Id(registry,id)!=unit)throw std::runtime_error("Unregistered tactical cruiser");
  auto* ship=static_cast<GameObjectClass*>(unit);
  auto* combat=Read<void*>(unit,0xf0);
  auto* shield=ship->Get_Interface(0x10);
  auto* ability=ship->Get_Interface(0x46);
  auto* owner=ability?Read<void*>(ability,0x28):nullptr;
  auto* table=owner?Read<void*>(owner,0x1e8):nullptr;
  std::fprintf(stderr,"Fork cruiser tactical: frame=%u source=%u id=%u local=%d type=%s effective=%s has1=%u clock=%u remaining=%d total=%d\n",
      frame,source,id,local,Defend_Name(type),Defend_Name(leaf::GameObject_Get_Effective_Type_OV(unit)),
      unsigned(leaf::Has_Unit_Ability_VO(unit,1)!=0),owner?Read<unsigned>(owner,0x50):0x3fffffu,
      table?Read<int>(table,8+4):-1,table?Read<int>(table,0x13c+4):-1);
  std::fprintf(stderr,"Fork cruiser shield: frame=%u source=%u id=%u owner_match=%u next=%d period=%d amount=%.9g budget=%u energy=%.9g eligible=%d generators=%d\n",
      frame,source,id,unsigned(shield&&Read<void*>(shield,0x28)==unit),shield?Read<int>(shield,0x30):-1,
      shield?Read<int>(shield,0x34):-1,combat?Read<float>(combat,0xfc):-1.f,
      unsigned(Read<signed char>(unit,0x341)!=-1),combat?Read<float>(combat,0xf8):-1.f,
      ::gameobject::Count_Eligible_Hard_Points_Of_Kind(ship,1),::gameobject::Count_Hard_Points_Of_Kind(ship,1));
  ++count;
 }
 std::fprintf(stderr,"Fork cruiser roster: frame=%u planet=%u count=%u rate=%d\n",
              frame,defend_encounter.Target,count,*engine::simulation::Synchronizer_Field<int,0x20>());
 std::fflush(stderr);
}

// The Defend reader has no outstanding movement order. Capture identities and
// combat data at native load return, before any tactical update can run.
struct Defend_Restore {
 unsigned Id[2]{},Source[2]{},Planet=0,Last=0;
 bool Bound=false,Ready=false;
 static bool Enabled(){
  static const bool enabled=engine::development::Background()&&
      engine::development::Environment("EAW_FORK_DEFEND_LOAD")=="1";
  return enabled;
 }
 void Boundary(void* mode,void* galaxy){
  if(Bound||!mode||!galaxy)throw std::runtime_error("Missing or duplicate Defend restore");
  auto* registry=Read<void*>(mode,0x18);
  if(!registry)throw std::runtime_error("Missing restored Defend registry");
  Last=Read<unsigned>(mode,0x10);
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2))continue;
   auto* type=Read<void*>(unit,0x298);
   if(!type||Read<unsigned>(type,0x11c)!=761102125u)continue;
   const int j=leaf::Is_Unit_Ability_Enabled_VU(unit,1,1)?0:1;
   if(Id[j])throw std::runtime_error("Ambiguous restored Defend cohort");
   Id[j]=Read<unsigned>(unit,0x50);Source[j]=Read<unsigned>(unit,0x54);
   auto* ship=collision::Find_Object_By_Id(galaxy,Source[j]);
   auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
   auto* planet=fleet?Read<void*>(fleet,0x2b0):nullptr;
   if(!planet||Read<int>(ship,0x58)!=0||Read<int>(fleet,0x58)!=0||
      !Read<void*>(ship,0x298)||Read<unsigned>(Read<void*>(ship,0x298),0x11c)!=761102125u||
      collision::Find_Object_By_Id(galaxy,Read<unsigned>(fleet,0x50))!=fleet||
      collision::Find_Object_By_Id(galaxy,Read<unsigned>(planet,0x50))!=planet||
      (Planet&&Planet!=Read<unsigned>(planet,0x50)))throw std::runtime_error("Restored Defend fleet changed");
   Planet=Read<unsigned>(planet,0x50);
   std::fprintf(stderr,"Fork Defend link: id=%u source=%u fleet=%u planet=%u\n",
                Id[j],Source[j],Read<unsigned>(fleet,0x50),Planet);
  }
  if(!Id[0]||!Id[1]||Source[0]==Source[1])throw std::runtime_error("Missing restored Defend pair");
  Bound=true;
  Sample(mode,true);
 }
 void Sample(void* mode,bool boundary){
  const auto frame=Read<unsigned>(mode,0x10);
  if(!boundary&&frame==Last)return;
  if(!Bound||frame<Last||frame>Last+5u)throw std::runtime_error("Defend restore frame gap");
  Last=frame;
  auto* registry=Read<void*>(mode,0x18);
  for(int j=0;j<2;++j){
   auto* unit=collision::Find_Object_By_Id(registry,Id[j]);
   if(!unit||Read<unsigned>(unit,0x54)!=Source[j]||Read<int>(unit,0x58)!=0||
      (Read<unsigned char>(unit,0x3a0)&2)||Read<signed char>(unit,0x341)==-1||!leaf::Has_Unit_Ability_VO(unit,1))
    throw std::runtime_error("Lost restored Defend recipient");
   auto* table=Read<void*>(unit,0x1e8);
   auto* combat=Read<void*>(unit,0xf0);
   auto* shield=static_cast<GameObjectClass*>(unit)->Get_Interface(0x10);
   if(!table||!combat||!shield||Read<void*>(shield,0x28)!=unit)throw std::runtime_error("Missing Defend state");
   const int timer=Read<int>(table,0xc);
   const bool active=leaf::Is_Unit_Ability_Enabled_VU(unit,1,1)!=0;
   std::fprintf(stderr,"Fork Defend %s: frame=%u id=%u active=%u timer=%d total=%d next=%d period=%d shield=%.9g energy=%.9g storm=%d\n",
       boundary?"boundary":"resume",frame,Id[j],unsigned(active),timer,Read<int>(table,0x140),
       Read<int>(shield,0x30),Read<int>(shield,0x34),Read<float>(combat,0xfc),Read<float>(combat,0xf8),Read<int>(combat,0x100));
   if(j&&(active||timer))throw std::runtime_error("Defend control changed after restore");
   if(!j&&!active&&!timer)Ready=true;
  }
 }
 void Advance(void* mode,unsigned updates,unsigned renders){
  if(!Ready){
   Sample(mode,false);
   if(!Ready)return;
   std::fprintf(stderr,"Fork Defend ready: frame=%u actor=%u control=%u\n",Last,Id[0],Id[1]);
  }
  Probe_Defend_Cycle(mode,updates,renders,Source[0],Source[1]);
 }
} defend_restore;

void Observe_Scout_Roster(void* registry,unsigned frame,unsigned source){
 if(Scout_Escort::Enabled())scout_escort.Tactical(registry,frame);
 const auto local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 const auto live=[&](void* p){
  return p&&Read<int>(p,0x58)==local&&!(Read<unsigned char>(p,0x3a0)&2)&&
      collision::Find_Object_By_Id(registry,Read<unsigned>(p,0x50))==p;
 };
 const auto observe=[&](void* object,const char* role,unsigned parent){
  auto* behavior=(*reinterpret_cast<void*(***)(void*,int)>(object))[2](object,0x46);
  auto* owner=behavior?Read<void*>(behavior,0x28):nullptr;
  auto* table=owner?Read<void*>(owner,0x1e8):nullptr;
  const auto id=Read<unsigned>(object,0x50);
  std::fprintf(stderr,"Fork scout tactical: frame=%u source=%u role=%s id=%u parent=%u local=%d type=%s effective=%s has28=%u clock=%u remaining=%d total=%d\n",
     frame,source,role,id,parent,local,Ion_Escort::Name(Read<void*>(object,0x298)),
     Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(object)),unsigned(leaf::Has_Unit_Ability_VO(object,28)!=0),
     owner?Read<unsigned>(owner,0x50):0x3fffffu,table?Read<int>(table,8+4*28):-1,table?Read<int>(table,0x13c+4*28):-1);
 };
 void* team=nullptr;
 unsigned count=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<unsigned>(unit,0x54)!=source||!live(unit))continue;
  if(std::strcmp(Ion_Escort::Name(Read<void*>(unit,0x298)),"TIE_SCOUT"))continue;
  auto* parent=Read<void*>(unit,0x2b0);
  if(!live(parent)||(team&&parent!=team))throw std::runtime_error("Invalid tactical scout team");
  if(!team){
   team=parent;
   observe(team,"team",0x3fffff);
  }
  observe(unit,"member",Read<unsigned>(team,0x50));
  ++count;
 }
 if(!count&&engine::development::Environment("EAW_FORK_SCOUT_ROUNDTRIP")=="1")
  throw std::runtime_error("No deployed members of the selected scout");
 std::fprintf(stderr,"Fork scout tactical roster: frame=%u source=%u count=%u\n",frame,source,count);
 std::fflush(stderr);
}
#include "arena_probe.inl"
bool Observe_Fork_Tactical(const char* stage,unsigned updates,unsigned renders){
 static const bool arena=engine::development::Background()&&!engine::development::Environment("EAW_FORK_ARENA").empty();
 if(arena){
  static Arena_Probe probe;
  probe.Run(stage,updates,renders);
  return true;
 }
 static const bool start_land=engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1";
 static const bool enabled=engine::development::Background()&&(start_land||engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1");
 const bool land=start_land&&!kuat_orbit.Issued;
 if(!enabled||!tactical_begin_requested)return false;
 if(std::strcmp(stage,"UpdateReturned")&&std::strcmp(stage,"RenderReturned"))return true;
 // Let ordinary window/UI updates sample the press before releasing it. These
 // window messages affect only the hidden fork window, never desktop input.
 if(tactical_button_held&&updates>tactical_requested_at+1&&renders>tactical_down_render+1&&GetTickCount()-tactical_down_tick>=75){
  tactical_button_held=false;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,tactical_point);
  std::fprintf(stderr,"Fork %s tactical begin input released: update=%u render=%u held_ms=%u\n",land?"land":"space",updates,renders,unsigned(GetTickCount()-tactical_down_tick));std::fflush(stderr);
 }

 // A campaign load replaces the registry. After the verified journey, only
 // durable IDs cross the load boundary, never the tactical probe's pointers.
 if(retreat_save.Ready||!postbattle_ids.empty()||byss_settled){
  if(!std::strcmp(stage,"RenderReturned"))Probe_Fork_Save_Dialog(updates,renders);
  return true;
 }
 if(land&&kuat_orbit.Hover){
  if(!std::strcmp(stage,"RenderReturned"))Begin_Kuat_Orbit(updates,renders);
  return true;
 }
 if(land)return Observe_Land_Battle(stage,updates,renders);
 static void* tactical=nullptr;static unsigned at_update=0,at_render=0,initial_frame=0;static bool complete=false,returned=false;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return true;
 // Sample resumed combat before issuing any input on a loaded Byss battle.
 if(!kuat_orbit.Issued&&(complete||!Restoring_Byss_Battle()))
  Probe_Tactical_Return(mode,stage,updates,renders,tactical_target);
 const auto* table=*static_cast<void***>(mode);const bool is_space=table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data();
 if(!is_space){
  if(complete){if(table!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())throw std::runtime_error("Completed tactical probe reached an unexpected mode");if(!returned){returned=true;std::fprintf(stderr,"Fork space tactical returned to campaign: update=%u render=%u native_mode=GalacticMode\n",updates,renders);std::fflush(stderr);}return true;}
  if(tactical)throw std::runtime_error("Space tactical mode ended before real update/render coverage completed");
  if(mode!=tactical_campaign||updates>tactical_requested_at+600)throw std::runtime_error("Native Begin did not publish the expected space mode within ordinary updates");return true;
 }
 if(!Current().Windowed)throw std::runtime_error("Tactical probe lost explicit windowed presentation");
 auto* registry=Read<void*>(mode,0x18);if(!registry)throw std::runtime_error("Native space mode has no object registry");
 if(!tactical){tactical=mode;at_update=updates;at_render=renders;initial_frame=Read<unsigned>(mode,0x10);std::fprintf(stderr,"Fork space tactical observed: planet=%u native_mode=SpaceMode registry_present=1 frame=%u update=%u render=%u windowed=1\n",tactical_target,initial_frame,updates,renders);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
 if(mode!=tactical)throw std::runtime_error("Space tactical probe changed native mode instance unexpectedly");
 Probe_Tactical_Load_Button(renders);
 const auto frame=Read<unsigned>(mode,0x10);
 static bool world_capture=false;if(!world_capture&&frame>=initial_frame+30&&!engine::ui::Dialog_Activity().Battle_Load){world_capture=true;engine::graphics::Request_Development_Stage_Capture();}
 // Capture both sides of a real cinematic key cycle in a private replay.
 static const bool camera_probe=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_CAMERA_INPUT_TEST")=="1"&&
     engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1";
 if(camera_probe&&world_capture&&!std::strcmp(stage,"UpdateReturned")){
  static unsigned step=0,last_update=0,last_render=0;
  auto press=[](unsigned key){
   SendMessageA(Current().Window,WM_KEYDOWN,key,1);
   SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);
  };
  const bool active=*engine::camera::Motion_Field<std::uint8_t,0x34a>()!=0;
  // Let the scripted arrival finish. It can own more than one suspension.
  const bool interactive=!active&&!engine::ui::Input_Disable_Count()&&Current().Input_Enabled&&
      !engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
  if(step<5&&frame>=initial_frame+60&&updates>=last_update+30&&renders>last_render+3&&
     ((step!=0&&step!=4)||interactive)){
   std::fprintf(stderr,"Fork tactical camera step: step=%u active=%u radar_suspended=%d render=%u update=%u\n",
                step,unsigned(active),engine::ui::Input_Disable_Count(),renders,updates);
   if(step==0){
    engine::graphics::Request_Development_Stage_Capture();
   }else if(step==1){
    auto* keys=player_profile::Field<Key_Settings>(&PlayerProfileClass::KeySettings)->Storage();
    if(active||!keys->Vector||keys->ActiveCount<=0x4e)throw std::runtime_error("Unexpected initial tactical camera state");
    const auto code=keys->Vector[0x4e].Keycode;
    if(leaf::Find_Key_Binding_BZ(keys,code)!=0x4e)throw std::runtime_error("Missing tactical cinematic key");
    press(code);
   }else if(step==3){
    if(!active)throw std::runtime_error("Tactical flyby ended before Escape");
    press(VK_ESCAPE);
   }else{
    if(active!=(step==2)||(engine::ui::Input_Disable_Count()!=0)!=active||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))
     throw std::runtime_error("Unexpected tactical cinematic transition");
    std::fprintf(stderr,"Fork tactical camera capture: cinematic=%u render=%u update=%u\n",unsigned(active),renders,updates);
    engine::graphics::Request_Development_Stage_Capture();
   }
   ++step;last_render=renders;last_update=updates;
  }
 }
 // Exercise the same post-focus work after a battle has replaced the
 // campaign's GUI. No focus or readiness state is changed by the replay.
 static bool refreshed=false;
 if(!refreshed&&frame>=180&&!std::strcmp(stage,"UpdateReturned")&&
    engine::development::Background()&&engine::development::Environment("EAW_FORK_BATTLE_VOLLEY")=="1"){
  leaf::Reload_Changed_Databases_And_Art_AAT();
  leaf::Refresh_Cursor_PS(engine::input::Get_Cursor_Manager());
  refreshed=true;
  std::fprintf(stderr,"Fork space refresh returned: frame=%u active=%u\n",frame,unsigned(Current().Active));std::fflush(stderr);
 }
 if(Ion_Escort::Enabled()){
  ion_escort.Tactical(registry,frame);
  if(Ion_Escort::Advance()&&!std::strcmp(stage,"UpdateReturned"))ion_escort.Advance_Escorts(registry,frame);
 }
 if(Defend_Restore::Enabled()){
  if(!std::strcmp(stage,"UpdateReturned"))defend_restore.Advance(mode,updates,renders);
 }else if(!Ion_Escort::Advance()||ion_escort.Measured)
  Probe_Space_Player_Orders(mode,stage,updates,renders,base_encounter.Ship,Interdict_Attack()?base_encounter.Defender:-1);
 static const bool save_space=engine::development::Environment("EAW_FORK_TACTICAL_SAVE")=="1";
 if((save_space||Transport_Resave_Enabled())&&complete&&Tactical_Save_Unit()!=0x3fffff&&!std::strcmp(stage,"RenderReturned"))
  Probe_Fork_Save_Dialog(updates,renders,true);
 static const bool restored=engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 static bool resumed=false;
 if(restored&&!resumed&&complete&&Arrived_Space_Unit()!=0x3fffff){
  resumed=true;
  std::fprintf(stderr,"Fork tactical restore complete: frame=%u ordered=%u update=%u\n",frame,Arrived_Space_Unit(),updates);
  std::fflush(stderr);
 }
 if(!complete&&updates>=at_update+120&&renders>=at_render+120&&frame>=initial_frame+120){
  complete=true;
  if(Scout_Tactical())Observe_Scout_Roster(registry,frame,base_encounter.Ship);
  if(Defend_Tactical())Observe_Defend_Roster(registry,frame);
  if(engine::development::Environment("EAW_FORK_KUAT_ORBIT")=="1")Observe_Orbit_Registry(registry,true,frame);
  if(hero_battle_ship!=0x3fffff)Observe_Orbit_Registry(registry,true,frame,tactical_target,hero_battle_opponent);
  if(patrol_overview||Byss_Assault())Observe_Orbit_Registry(registry,true,frame,7,1);
  if(Restoring_Byss_Battle()||Return_To_Byss()||Byss_Assault()){
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* object=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!object||Read<int>(object,0x58)!=1)continue;
    auto* type=Read<void*>(object,0x298);
    if(type&&!std::strcmp(reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8)->c_str(),"EMPIRE_STAR_BASE_2"))
     Trace_Byss_Station(object,Return_To_Byss()?"revisited":"resumed",frame);
   }
  }
  std::fprintf(stderr,"Fork space tactical complete: planet=%u native_mode=SpaceMode updates=%u renders=%u advanced_frames=%u windowed=1 native_loop=1 update=%u\n",tactical_target,updates-at_update,renders-at_render,frame-initial_frame,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
 static const bool cycle=Defend_Tactical()&&engine::development::Environment("EAW_FORK_DEFEND_CYCLE")=="1";
 if(cycle&&complete&&!std::strcmp(stage,"UpdateReturned"))
  Probe_Defend_Cycle(mode,updates,renders,defend_encounter.Ships.at(0),defend_encounter.Ships.at(1));
 return true;
}
// This dialog pauses the simulation. Drive the visible Close gadget from completed
// renders, then require the map to advance again before accepting the session.
void Probe_Fork_Story_Dialog(unsigned renders) {
 if(!engine::story::Background_Story_Updates())return;
 static unsigned stage=0,at=0,frame=0;
 static int id=-1;
 static LPARAM point=0;
 static DWORD tick=0;
 auto& ui=engine::ui::Story_Summary();
 auto* gui=engine::ui::Primary_GUI_Field<void,0>();
 const auto active=engine::ui::Dialog_Input_Activity().Story_Summary;
 if(stage==4) {
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(active||engine::ui::Find_Visible_Dialog_By_Id(gui,id)||!mode||Read<unsigned>(mode,0x10)<=frame)return;
  std::fprintf(stderr,"Fork story map resumed: dialog=%d before=%u after=%u application_active=%u\n",
      id,frame,Read<unsigned>(mode,0x10),unsigned(Current().Active));std::fflush(stderr);
  stage=0;
  story_map_resumed=true;
  replay_battle_autosave=engine::development::Background() &&
      engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1";
 }
 if(!active)return;
 auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,ui.Dialog));
 const std::string name="IDC_SUMMARY_DIALOG_CLOSE_BUTTON";
 auto* close=dialog?static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,ui.Dialog,&name)):nullptr;
 if(!stage) {
  id=ui.Dialog;at=renders;stage=1;
  std::fprintf(stderr,"Fork story dialog observed: id=%d record=%d lines=%u commands=%u close_found=%u render=%u\n",
      id,ui.Record,ui.Lines,ui.Command,unsigned(close!=nullptr),renders);std::fflush(stderr);
 }
 if(!dialog||!close||ui.Dialog!=id||dialog->Fade!=1.f||!dialog->Enabled||dialog->Closed||!close->Active||!close->Enabled)return;
 if(stage==1&&renders>at+15) {
  if(ui.Record<0||!ui.Goals||ui.Record>=ui.Goals->Records.Count||!ui.Lines)return;
  RECT client{};GetClientRect(Current().Window,&client);
  const float x=(dialog->X+close->Geometry[0]+close->Geometry[2]*.5f)*client.right;
  const float y=(dialog->Y+close->Geometry[1]+close->Geometry[3]*.5f)*client.bottom;
  if(!(x>=1&&y>=1&&x<client.right-1&&y<client.bottom-1))throw std::runtime_error("Story Close outside client");
  point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));
  frame=Read<unsigned>(*engine::modes::Manager_Field<void*,0x38>(),0x10);
  engine::graphics::Request_Development_Stage_Capture();
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  std::fprintf(stderr,"Fork story dialog ready: id=%d record=%d lines=%u commands=%u close=%.1f,%.1f render=%u\n",
      id,ui.Record,ui.Lines,ui.Command,x,y,renders);std::fflush(stderr);
  stage=2;at=renders;tick=GetTickCount();
 }else if(stage==2&&renders>at+2&&GetTickCount()-tick>=75) {
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  stage=3;at=renders;tick=GetTickCount();
 }else if(stage==3&&renders>at+2&&GetTickCount()-tick>=75) {
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  std::fprintf(stderr,"Fork story Close released: id=%d render=%u\n",id,renders);std::fflush(stderr);
  stage=4;
 }
}
// Re-run the normal post-focus refresh without ever activating a test window.
static void Probe_Play_Refresh(unsigned updates,void* bar){
 static unsigned phase=0,started=0;
 if(phase==4||updates<160)return;
 if(!phase||phase==2){
  if(phase==2&&updates<started+12)return;
  std::fprintf(stderr,"Fork play refresh start: cycle=%u update=%u\n",phase/2+1,updates);std::fflush(stderr);
  leaf::Reload_Changed_Databases_And_Art_AAT();
  leaf::Refresh_Cursor_PS(engine::input::Get_Cursor_Manager());
  const int id=phase==0?4:0x3d;
  // Text widgets use a scene hit rather than the template's empty bounds.
  RECT client{};GetClientRect(Current().Window,&client);
  float pixel[2]{};void* hit=nullptr;
  for(int y=client.bottom*3/5;y<client.bottom&&!hit;y+=5)
   for(int x=4;x<client.right/4;x+=6){
    pixel[0]=float(x);pixel[1]=float(y);
    leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
    if(hit&&Read<int>(hit,0xa8)==id)break;
    hit=nullptr;
   }
  std::fprintf(stderr,"Fork play refresh returned: id=%d x=%.1f y=%.1f hit=%d active=%u\n",id,pixel[0],pixel[1],hit?Read<int>(hit,0xa8):-1,unsigned(Current().Active));std::fflush(stderr);
  if(!hit)throw std::runtime_error("Credit widget not pickable");
  auto point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  ++phase;started=updates;return;
 }
 const int id=phase==1?4:0x3d;
 auto* help=Read<void*>(bar,0x2138);
 if(updates>=started+40&&help&&Read<int>(help,0xa8)==id&&Read<void*>(bar,0x590)==help&&
    Read<unsigned char>(bar,0x5a1)&&Read<int>(bar,0x570)>0){
  std::fprintf(stderr,"Fork play hover complete: id=%d planet=%u rows=%d update=%u\n",id,Read<unsigned>(Read<void*>(bar,0x2150),0x50),Read<int>(bar,0x570),updates);std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();started=updates;++phase;
 }else if(updates>started+120)throw std::runtime_error("Credit tooltip did not appear");
}
// Keep the two admission observations before crossing the mode boundary.
static unsigned defiler_ready_at=0;
static void Probe_Defiler_Begin(unsigned updates,unsigned renders) {
 static DWORD since=0;
 static LPARAM stable=0;
 static unsigned hovered=0;
 if(updates<=defiler_ready_at)return;
 if(updates>defiler_ready_at+240)throw std::runtime_error("Defiler Begin was not pickable");
 const int expected=engine::development::Environment("EAW_FORK_BOTHAWUI")=="1"?6:26;
 auto* request=engine::modes::Manager_Field<engine::modes::Mode_Request,0xf0>();
 if(!request->Active||!request->Started||!request->Ready||request->Planet_Id!=expected||
    request->Kind!=1||request->Attacker!=6)throw std::runtime_error("Lost pending Defiler battle");
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* widget=engine::ui::Named_Binding(0x2b0);
 if(!bar||!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return;
 float world[4]{},x=0,y=0;
 (*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);
 if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return;
 RECT client{};
 GetClientRect(Current().Window,&client);
 float pixel[2]{x*client.right,y*client.bottom};
 if(!std::isfinite(x)||!std::isfinite(y)||pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom-2)return;
 void* hit=nullptr;
 leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
 if(hit!=widget){since=hovered=0;return;}
 const LPARAM point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
 if(!since||stable!=point){stable=point;since=GetTickCount();hovered=0;return;}
 if(GetTickCount()-since<100)return;
 if(!hovered){
  hovered=updates;since=GetTickCount();
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  return;
 }
 if(updates<=hovered)return;
 tactical_target=request->Planet_Id;
 tactical_campaign=*engine::modes::Manager_Field<void*,0x38>();
 tactical_requested_at=updates;
 tactical_begin_requested=tactical_button_held=true;
 tactical_point=point;tactical_down_render=renders;tactical_down_tick=GetTickCount();
 std::fprintf(stderr,"Fork land tactical begin input issued: planet=%u widget=688 native_picker=1 update=%u\n",tactical_target,updates);
 std::fflush(stderr);
 SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
}
static bool Probe_Defiler_Dialog(unsigned updates,unsigned planet_id,float credits) {
 static unsigned queued=0,opened=0,closed=0,actor=0,submitted=0;
 static const bool mission=engine::development::Environment("EAW_FORK_DEFILER_MISSION")=="1";
 if(submitted){
  if(updates!=submitted+1&&updates!=submitted+165)return false;
  if(updates==submitted+165&&engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1")
   defiler_ready_at=updates;
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  auto* manager=engine::modes::Manager_Field<void,0>();
  auto* request=engine::modes::Manager_Field<engine::modes::Mode_Request,0xf0>();
  std::fprintf(stderr,"Fork Defiler payment: credits=%.2f player=%u kind=%u weight=%.2f mode=%d update=%u\n",
               player?Read<float>(player,0x70):-1,Read<unsigned>(manager,0x1f4),Read<unsigned>(manager,0x1f8),
               Read<float>(manager,0x1fc),Read<int>(manager,0x18),updates);
  std::fprintf(stderr,"Fork Defiler battle: active=%u started=%u ready=%u kind=%d attacker=%d planet=%d map=%s script=%s update=%u\n",
               unsigned(request->Active),unsigned(request->Started),unsigned(request->Ready),request->Kind,request->Attacker,
               request->Planet_Id,request->Map.c_str(),request->Override.c_str(),updates);std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
  return false;
 }
 if(closed)return updates>=closed+4;
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* planet=collision::Find_Object_By_Id(registry,planet_id);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const auto before=queue->Count;
 if(!bar||!planet||!player||credits!=Read<float>(player,0x70))throw std::runtime_error("Lost Defiler campaign context");
 if(!queued){
  const float zero[3]{};
  auto* all=static_cast<DynamicVectorClass<void*>*>(leaf::Filter_Objects_KX(registry,-1,-1,-1,zero,0.f,INT_MAX,-1));
  for(int i=0;all&&i<all->ActiveCount;++i){
   auto* team=all->Vector[i];
   if(!team||Read<int>(team,0x58)!=Read<int>(player,0x4c)||(Read<unsigned char>(team,0x3a0)&2))continue;
   auto* type=static_cast<const char*>(leaf::GameObject_Get_Effective_Type_OV(team));
   if(!type)continue;
   auto& name=*reinterpret_cast<const game_stl::String*>(type+0xf8);
   if(_stricmp(name.c_str(),"Underworld_Saboteur_Team")!=0)continue;
   auto* members=::gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(team));
   std::fprintf(stderr,"Fork Defiler team: id=%u members=%d target=%u update=%u\n",Read<unsigned>(team,0x50),members?members->ActiveCount:0,planet_id,updates);std::fflush(stderr);
   if(!leaf::Queue_Special_Ability_SZ(bar,team,planet))continue;
   if(queue->Count!=before+1)throw std::runtime_error("No Defiler activation event");
   queued=updates;
   return false;
  }
  throw std::runtime_error("No available Defiler team for planet");
 }
 if(!Read<unsigned char>(bar,0x2b58)){
  if(opened||updates>queued+30)throw std::runtime_error("Missing active Defiler dialog");
  return false;
 }
 auto* records=Read<char*>(bar,0x2b30);
 if(!records||Read<int>(bar,0x2b38)!=2||Read<unsigned char>(bar,0x2b44)||Read<void*>(bar,0x2b48)!=planet)
  throw std::runtime_error("Wrong Defiler options");
 if(!opened){
  opened=updates;
  actor=Read<unsigned>(bar,0x2b40);
  auto* unit=collision::Find_Object_By_Id(registry,actor);
  if(!unit||Read<int>(unit,0x58)!=Read<int>(player,0x4c)||
     !leaf::Corruption_Requirements_Met(records,player)||leaf::Corruption_Requirements_Met(records+0x68,player))
   throw std::runtime_error("Unexpected Defiler eligibility");
  // Invoke the locked callback directly to check that a stale click cannot queue it.
  engine::ui::Named_Callback_140347970(engine::ui::Named_Binding(0x38a));
  if(queue->Count!=before||!Read<unsigned char>(bar,0x2b58))throw std::runtime_error("Locked corruption mission submitted");
  std::fprintf(stderr,"Fork Defiler choices: actor=%u planet=%u available=1 locked=1 events_added=0 credits=%.2f update=%u\n",
               actor,planet_id,credits,updates);std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }else if(updates>=opened+10){
  if(mission){
   engine::ui::Named_Callback_140347970(engine::ui::Named_Binding(0x389));
   auto* event=queue->Last;
   if(queue->Count!=before+1||!event||event->Type!=13||Read<unsigned>(event,0x138)!=6||
      Read<unsigned>(event,0x13c)!=planet_id||Read<unsigned>(event,0x140)!=actor||
      Read<int>(event,0xd0)!=2||Read<float>(event,0xd4)!=800||Read<unsigned char>(bar,0x2b58))
    throw std::runtime_error("Defiler mission order missing");
   submitted=updates;
   std::fprintf(stderr,"Fork Defiler mission: actor=%u planet=%u kind=2 price=800 update=%u\n",actor,planet_id,updates);std::fflush(stderr);
   return false;
  }
  engine::ui::Named_Callback_140347990(engine::ui::Named_Binding(0x385));
  if(queue->Count!=before||Read<unsigned char>(bar,0x2b58)||Read<int>(bar,0x2b38)||Read<void*>(bar,0x2b50)||
     !collision::Find_Object_By_Id(registry,actor)||credits!=Read<float>(player,0x70))throw std::runtime_error("Defiler cancellation failed");
  closed=updates;
  std::fprintf(stderr,"Fork Defiler closed: actor=%u planet=%u events_added=0 credits=%.2f update=%u\n",actor,planet_id,credits,updates);std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }
 return false;
}
// Private Utapau test. Compare the actual wrapped body rows against the
// localized message, independently of the icon, title and separator rows.
static void Probe_Requirement_Text(void* bar,int kind,int id,const char* key){
 if(!engine::development::Background()||!Current().Windowed||Current().Active||
    !Read<unsigned char>(bar,0x2b58)||Read<int>(bar,0x570))
  throw std::runtime_error("Expected an idle tooltip in the hidden corruption dialog");
 if(id){
  auto* control=engine::ui::Named_Binding(id);
  if(!control||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),0)!=kind)
   throw std::runtime_error("Missing Utapau requirement widget");
  leaf::Update_Detail_Tooltip_ACX(bar,control);
  if(Read<void*>(bar,0x590)!=control||!Read<unsigned char>(bar,0x5a1))
   throw std::runtime_error("Corruption requirement tooltip did not open");
 }else{
  // Utapau has no planet prerequisite. Supply only the two input slots
  // consumed by the builder, using the actual dialog planet's type.
  struct PlanetInput {leaf_c::ParentSlotNode Node;void* Type;} input{};
  static_assert(offsetof(PlanetInput,Type)==0x50);
  input.Node.Slots[0]=3;
  input.Type=Read<void*>(Read<void*>(bar,0x2b48),0x298);
  if(!input.Type)throw std::runtime_error("Missing Utapau type");
  leaf::Build_Corruption_Requirement_ZG(bar,&input.Node);
 }
 const auto* expected=static_cast<const game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),key));
 const auto* rows=reinterpret_cast<const DynamicVectorClass<void*>*>(static_cast<const char*>(bar)+0x560);
 std::wstring body;
 int lines=0;
 for(int i=0;i<rows->ActiveCount;++i){
  auto* row=rows->Vector[i];
  if(!row||Read<int>(row,0xa8)!=0x1e7)continue;
  const auto& text=*reinterpret_cast<const game_stl::WString*>(static_cast<const char*>(row)+0x608);
  if(lines++)body+=L' ';
  body.append(text.c_str(),text.Size);
 }
 if(!expected||body.empty()||body!=expected->c_str()||body.starts_with(L"TEXT_"))
  throw std::runtime_error("Wrong localized corruption requirement text");
 std::fprintf(stderr,"Fork requirement text: kind=%d widget=%d key=%s lines=%d chars=%zu\n",kind,id,key,lines,body.size());
 leaf::Clear_UI_Entries_BW(bar);
}
// Check the real planet badge before opening the dialog. Repeated updates on
// the same control must reuse the rows, and hovering must not issue an order.
static std::wstring Probe_Corruption_Badge(void* bar,void* icon) {
 if(!engine::development::Background()||!Current().Windowed||Current().Active||Read<unsigned char>(bar,0x2b58))
  throw std::runtime_error("Expected a hidden campaign with the corruption dialog closed");
 auto* rows=reinterpret_cast<const DynamicVectorClass<void*>*>(static_cast<const char*>(bar)+0x560);
 leaf::Update_Detail_Tooltip_ACX(bar,icon);
 const auto count=rows->ActiveCount;
 leaf::Update_Detail_Tooltip_ACX(bar,icon);
 if(!count||rows->ActiveCount!=count||Read<void*>(bar,0x590)!=icon||!Read<unsigned char>(bar,0x5a1)||
    Read<unsigned char>(bar,0x2b58)||Read<int>(bar,0x2b38))
  throw std::runtime_error("Corruption badge tooltip did not remain open independently");
 std::wstring body;
 for(int i=0;i<count;++i){
  auto* row=rows->Vector[i];
  if(!row||Read<int>(row,0xa8)!=0x1e7)continue;
  const auto& text=*reinterpret_cast<const game_stl::WString*>(static_cast<const char*>(row)+0x608);
  body.append(text.c_str(),text.Size);
  body+=L' ';
 }
 leaf::Clear_UI_Entries_BW(bar);
 if(body.empty()||body.find(L"TEXT_")!=std::wstring::npos)
  throw std::runtime_error("Missing localized corruption badge text");
 return body;
}
// Exercise the same row and cancel callbacks used by the galactic command bar.
static bool Probe_Corruption_Info(unsigned updates) {
 static unsigned opened=0,closed=0,id=0;
 static float credits=0;
 if(closed)return updates>closed+4&&Probe_Defiler_Dialog(updates,id,credits);
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 if(!bar||!player)throw std::runtime_error("Missing corruption campaign context");
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const auto before=queue->Count;
 auto hidden=[](void* w){return !w||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w));};
 if(!opened){
  auto* rows=Read<Planet_Record*>(bar,0xde0);
  auto count=Read<int>(bar,0xde8);
  for(int i=0;rows&&i<count;++i){
   auto* planet=rows[i].Object;
   auto* icon=Read<void*>(rows+i,0x178);
   if(!planet||hidden(icon))continue;
   auto* type=Read<void*>(planet,0x298);
   if(!type||Read<int>(type,0x2464)==-1)continue;
   auto& name=*reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8);
   if(_stricmp(name.c_str(),"UTAPAU")!=0)continue;
   auto* node=static_cast<leaf_c::ParentSlotNode*>(icon);
   if(int(leaf_c::Root_Slot(node,0))!=i||int(leaf_c::Root_Slot(node,1))!=-1)continue;
   id=Read<unsigned>(planet,0x50);
   credits=Read<float>(player,0x70);
   std::fprintf(stderr,"Fork corruption icon: row=%d planet=%u credits=%.2f update=%u\n",i,id,credits,updates);std::fflush(stderr);
   const bool check_text=engine::development::Environment("EAW_FORK_REQUIREMENT_TEXT")=="1";
   const auto body=check_text?Probe_Corruption_Badge(bar,icon):std::wstring{};
   if(queue->Count!=before||Read<float>(player,0x70)!=credits)
    throw std::runtime_error("Corruption hover changed credits or queued an order");
   engine::ui::Named_Callback_1403479c0(icon);
   if(check_text){
    const auto* choices=Read<const char*>(bar,0x2b30);
    const int count=Read<int>(bar,0x2b38);
    if(!choices||count!=2)throw std::runtime_error("Expected two Utapau choices");
    for(int j=0;j<count;++j){
     const auto* option=choices+0x68*j;
     auto* key=static_cast<game_stl::String*>(statics::Element_Or_Null<0x11fa8,0x11fa0,32>(
       engine::config::Game_Constants_Field<void,0>(),Read<int>(option,0)));
     auto* label=key?static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),key->c_str())):nullptr;
     if(!label||!label->Size||body.find(label->c_str())==std::wstring::npos||
        body.find(L"$ "+std::to_wstring(int(Read<float>(option,4))))==std::wstring::npos)
      throw std::runtime_error("Corruption badge disagrees with dialog choice or price");
    }
    std::fprintf(stderr,"Fork corruption badge verified: choices=%d chars=%zu events_added=0\n",count,body.size());
   }
   if(Read<void*>(bar,0x2b48)!=planet)throw std::runtime_error("Wrong corruption dialog planet");
   opened=updates;
   break;
  }
  if(!opened){
   if(updates>180)throw std::runtime_error("No visible planetary corruption icon");
   return false;
  }
 }
 auto* choices=Read<const char*>(bar,0x2b30);
 auto count=Read<int>(bar,0x2b38);
 if(updates==opened){
  std::fprintf(stderr,"Fork corruption panel: choices=%d active=%u info=%u actor=%u preview=%u hidden=%u events_added=%d credits=%.2f\n",
               count,unsigned(Read<unsigned char>(bar,0x2b58)),unsigned(Read<unsigned char>(bar,0x2b44)),Read<unsigned>(bar,0x2b40),
               unsigned(Read<void*>(bar,0x2b50)!=nullptr),unsigned(hidden(engine::ui::Named_Binding(0x381))),queue->Count-before,Read<float>(player,0x70));
  std::fflush(stderr);
 }
 if(!choices||count<1||count>3||!Read<unsigned char>(bar,0x2b58)||!Read<unsigned char>(bar,0x2b44)||
    Read<unsigned>(bar,0x2b40)!=0x3fffff||!Read<void*>(bar,0x2b50)||Read<void*>(bar,0x2b60)||Read<void*>(bar,0x2b68)||
    hidden(engine::ui::Named_Binding(0x381))||queue->Count!=before||Read<float>(player,0x70)!=credits)
  throw std::runtime_error("Invalid planetary corruption information state");
 if(updates==opened+12){
  for(int i=0;i<count;++i){
   auto* option=choices+0x68*i;
   std::fprintf(stderr,"Fork corruption info: planet=%u slot=%d kind=%d cost=%.2f mission=%d required=%d update=%u\n",
                id,i,Read<int>(option,0),Read<float>(option,4),Read<int>(option,0x24),Read<int>(option,0x28),updates);
  }
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(updates==opened+16&&engine::development::Environment("EAW_FORK_REQUIREMENT_TEXT")=="1"){
  Probe_Requirement_Text(bar,1,0x3a1,"TEXT_CORRUPTION_UNIT_REQUIREMENT");
  Probe_Requirement_Text(bar,2,0x3a9,"TEXT_CORRUPTION_MISSION_REQUIREMENT");
  Probe_Requirement_Text(bar,3,0,"TEXT_CORRUPTION_PLANET_REQUIREMENT");
 }
 if(updates>=opened+24){
  auto* cancel=engine::ui::Named_Binding(0x385);
  if(hidden(cancel))throw std::runtime_error("Missing corruption cancel button");
  engine::ui::Named_Callback_140347990(cancel);
  if(!hidden(engine::ui::Named_Binding(0x381))||Read<int>(bar,0x2b38)||Read<void*>(bar,0x2b48)||Read<void*>(bar,0x2b50)||
     Read<unsigned char>(bar,0x2b58)||Read<unsigned char>(bar,0x2b44)||queue->Count!=before||Read<float>(player,0x70)!=credits)
   throw std::runtime_error("Corruption dialog did not close cleanly");
  closed=updates;
  std::fprintf(stderr,"Fork corruption closed: planet=%u credits=%.2f events_added=0 update=%u\n",id,credits,updates);std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
 }
 return false;
}
// Private restored-reader role. The normal opening and the separate click proof stay disjoint.
static bool Origin_Landing_Mode() {
    static const bool enabled=[] {
        const auto get=[](const char* name){return engine::development::Environment(name);};
        if(!engine::development::Background() || get("EAW_FORK_ORIGIN_LANDING").empty()) return false;
        if(get("EAW_FORK_ORIGIN_LANDING")!="1" || Base_Title() ||
           get("EAW_FORK_ORIGIN_CHECKPOINT")!="load" || get("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE" ||
           get("EAW_FORK_LOAD_GAME")!="1" || get("EAW_FORK_CAMPAIGN_END")!="1" ||
           get("EAW_FORK_CAPTURE_FRAME")!="500" || get("EAW_FORK_MOUSE_INPUT")!="1")
            throw std::runtime_error("Expected a private Origin landing reader");
        for(const char* key:{"EAW_FORK_ORIGIN_CLICKS","EAW_FORK_SELECT_PLANETS","EAW_FORK_CLICK_PLANETS",
                            "EAW_FORK_SAVE_GAME","EAW_FORK_GROUND_BATTLE","EAW_FORK_CAMPAIGN_INVASION",
                            "EAW_FORK_LAND_RETRY","EAW_FORK_LAND_AUTO_RESOLVE","EAW_FORK_BATTLE_FINISH"})
            if(!get(key).empty()) throw std::runtime_error("Conflicting Origin landing control");
        return true;
    }();
    return enabled;
}
// Only the independent Origin reader may opt into the tactical continuation.
static bool Origin_Deployment_Mode() {
    static const bool enabled=[] {
        if(!engine::development::Background()) return false;
        const auto get=[](const char* name){return engine::development::Environment(name);};
        const auto deploy=get("EAW_FORK_ORIGIN_DEPLOY"),reserve=get("EAW_FORK_ORIGIN_REINFORCE");
        if(deploy.empty() && reserve.empty()) return false;
        if(deploy!="1" || (!reserve.empty() && reserve!="1") ||
           !Origin_Landing_Mode() || get("EAW_FORK_LAND_TACTICAL")!="1" ||
           !Current().Windowed || Current().Active)
            throw std::runtime_error("Expected a hidden Origin landing deployment");
        for(const char* key:{"EAW_FORK_LAND_REINFORCEMENT","EAW_FORK_LAND_ORDERS","EAW_FORK_LAND_CONTACT",
                            "EAW_FORK_LAND_RETREAT","EAW_FORK_LAND_FOLLOWUP","EAW_FORK_LAND_RESUPPLY",
                            "EAW_FORK_TACTICAL_SAVE","EAW_FORK_TACTICAL_RESTORE","EAW_FORK_SPACE_TACTICAL",
                            "EAW_FORK_ARENA","EAW_FORK_BOTHAWUI","EAW_FORK_KUAT_WITHDRAWAL",
                            "EAW_FORK_YAVIN_LAND_RETREAT","EAW_FORK_INTIMIDATION","EAW_FORK_DEFILER_MISSION"})
            if(!get(key).empty()) throw std::runtime_error("Conflicting Origin tactical control");
        return true;
    }();
    return enabled;
}
void Probe_Fork_Campaign_Commands(unsigned updates){
 if(Origin_Deployment_Mode())return;
 if(Origin_Landing_Mode())return;
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_SELECT_PLANETS")=="1";
 if(!enabled||updates<120)return;
 static unsigned selections=0,verified=0;static void* pending=nullptr;static unsigned selected_at=0;static bool waiting_logged=false,complete=false;
 static const bool refresh=engine::development::Environment("EAW_FORK_PLAY_REFRESH")=="1";
 static const bool info=engine::development::Environment("EAW_FORK_CORRUPTION_INFO")=="1";
 if(complete&&info&&!Probe_Corruption_Info(updates))return;
 if(complete&&refresh){Probe_Play_Refresh(updates,engine::ui::Peek_Command_Bar());return;}
 if(complete){Probe_Fleet_Movement(updates);Probe_Planet_Clicks(updates);Probe_Fleet_Drag(updates);return;}auto* bar=engine::ui::Peek_Command_Bar();if(!bar)throw std::runtime_error("Selection diagnostic has no command bar");
 if(pending){
  if(updates<=selected_at)return;
  if(Read<void*>(bar,0x2150)!=pending)throw std::runtime_error("Immediate planet selection did not persist through the next normal update");
  ++verified;std::fprintf(stderr,"Fork planet selection verified: ordinal=%u object_id=%u update=%u\n",verified,Read<unsigned>(pending,0x50),updates);std::fflush(stderr);pending=nullptr;
  if(verified==2){complete=true;std::fprintf(stderr,"Fork planet selection complete: selections=2 verified=2\n");std::fflush(stderr);}return;
 }
 const auto state=Read<int>(bar,0x211c);const bool busy=Read<void*>(bar,0x28e0)||Read<void*>(bar,0x2908)||Read<void*>(bar,0x2930);
 if(state!=1||busy){if(!waiting_logged){std::fprintf(stderr,"Fork planet selection waiting: state=%d busy=%u update=%u\n",state,unsigned(busy),updates);std::fflush(stderr);waiting_logged=true;}return;}
 auto* records=Read<Planet_Record*>(bar,0xde0);const auto count=Read<int>(bar,0xde8);auto* selected=Read<void*>(bar,0x2150);
 for(int i=0;i<count;++i){auto* planet=records[i].Object;if(!planet||planet==selected)continue;auto* data=Read<const unsigned char*>(planet,0xb8);if(!data||!data[0x2c9])continue;
  if(Defend_Survey()){
   const bool target=!std::strcmp(Defend_Name(Read<void*>(planet,0x298)),"MONCALIMARI");
   if(target!=(selections==1))continue;
  }
  std::fprintf(stderr,"Fork planet selection request: ordinal=%u object_id=%u update=%u delayed=0 records=%d\n",selections+1,Read<unsigned>(planet,0x50),updates,count);std::fflush(stderr);
  if(!leaf::Select_Campaign_Planet_AAO(bar,planet,0))throw std::runtime_error("Eligible immediate planet selection was rejected");
  auto* record=Read<Planet_Record*>(bar,0xdf0);if(Read<void*>(bar,0x2150)!=planet||!record||record->Object!=planet)throw std::runtime_error("Planet selection returned without publishing its selected object and UI record");
  ++selections;pending=planet;selected_at=updates;return;
 }
 throw std::runtime_error("Selection diagnostic found no different naturally selectable planet");
}
}

namespace engine::application {
namespace {
struct Search_Request {void* Player;void* From;void* To;unsigned char Flags[6];unsigned char Padding[2];};
struct Graph_Edge {std::uint32_t Index,Padding;void* Connection;};
struct Object_List {void* Table;void** Data;int Count;unsigned Capacity;};
static_assert(sizeof(Search_Request)==0x20&&sizeof(Graph_Edge)==0x10&&sizeof(Object_List)==0x18);
struct Transit_Probe {
 bool Return = engine::development::Background() && engine::development::Environment("EAW_FORK_RETURN_FLIGHT")=="save";
 bool Paid = engine::development::Environment("EAW_FORK_TRANSIT")=="paid";
 bool Enabled = engine::development::Background() && (Paid || engine::development::Environment("EAW_FORK_TRANSIT")=="own");
 std::uint32_t Stop = 0;
 std::vector<std::uint32_t> Route;
 int Payer = -1, Recipient = -1, Cost = 0;

 // Distinguish a free crossing of our own territory from an affordable foreign crossing.
 bool Consider(void* registry, void* player, void* fleet, const game_stl::Vector<void*>& path,
               unsigned& invalid, unsigned& free, bool crossing) {
  if(path.size()<3 || (!crossing&&path.size()!=3) || !Read<unsigned char>(Read<void*>(player,0x68),0x10b))return false;
  const int payer=Read<int>(fleet,0x58);
  Route.clear();
  unsigned stop=1;
  for(unsigned i=0;i<path.size();++i){
   Route.push_back(Read<unsigned>(path.First[i],0x50));
   if(crossing&&i&&i+1<path.size()&&Route.back()==6)stop=i;
  }
  const int recipient=Read<int>(path.First[stop],0x58);
  if(!crossing&&Paid==(payer==recipient))return false;
  if(!Paid&&Read<int>(path.Last[-1],0x58)!=payer)return false;
  auto* behavior=static_cast<GameObjectClass*>(fleet)->Get_Interface(4);
  auto quote=leaf::Quote_Fleet_Route_PL(registry,behavior,Route,players::Primary_Count());
  if(!quote){++invalid;return false;}
  if(Return){
   // A second order after restoring the paid crossing must be quoted again
   // by the pathfinder for this fleet, including all intermediate stops.
   if(!crossing||Route.front()!=12)return false;
   std::fprintf(stderr,"Fork return route: fleet=%u price=%d path=%u",Read<unsigned>(fleet,0x50),quote->Total,Route.front());
   for(std::size_t i=1;i<Route.size();++i)std::fprintf(stderr,",%u",Route[i]);
   std::fprintf(stderr,"\n");
   if(Paid){
    if(Route.back()!=10||Route[stop]!=6||recipient!=0||quote->Total!=1||quote->ByOwner[0]!=1)return false;
   }else if(quote->Total!=0||Route.back()!=19)return false;
   for(unsigned i=0;i<path.size();++i)
    if((!Paid||i!=stop)&&Read<int>(path.First[i],0x58)!=payer)return false;
  }else if(crossing){
   std::fprintf(stderr,"Fork Bothawui route: fleet=%u price=%d path=%u",Read<unsigned>(fleet,0x50),quote->Total,Route.front());
   for(std::size_t i=1;i<Route.size();++i)std::fprintf(stderr,",%u",Route[i]);
   std::fprintf(stderr,"\n");
   // Only attribute a debit to Bothawui when it is the sole foreign stop.
   if(Route[stop]!=6||recipient==payer||quote->ByOwner[recipient]!=quote->Total)return false;
   for(unsigned i=1;i+1<path.size();++i)if(i!=stop&&Read<int>(path.First[i],0x58)!=payer)return false;
  }
  if(!quote->Total){++free;if(Paid)return false;}
  else if(!Paid)return false;
  if(quote->Total>Read<float>(player,0x70))return false;
  Payer=payer;
  Recipient=recipient;
  Stop=Route[stop];
  Cost=quote->Total;
  return true;
 }

 void Observe(const char* phase,unsigned update) const {
  if(!Enabled)return;
  auto* payer=collision::Find_Owner_By_Index(players::Primary_Field<void>(),Payer);
  auto* recipient=collision::Find_Owner_By_Index(players::Primary_Field<void>(),Recipient);
  if(!payer||!recipient)throw std::runtime_error("Missing transit account");
  std::fprintf(stderr,"Fork transit balances: phase=%s stop=%u payer=%d recipient=%d price=%d from=%.2f to=%.2f update=%u\n",
               phase,Stop,Payer,Recipient,Cost,Read<float>(payer,0x70),Read<float>(recipient,0x70),update);
  std::fflush(stderr);
 }
};
// Inspect the player's actual squadron and direct route without sending a
// movement order. A route by itself gives no tactical ability coverage.
void Probe_Fleet_Movement(unsigned updates,bool survey){
 static const bool scout=Scout_Journey()||(engine::development::Background()&&
     engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="1");
 static bool surveyed=false;
 if(scout&&surveyed)return;
 static Transit_Probe transit;
 static const bool crossing=engine::development::Background()&&engine::development::Environment("EAW_FORK_INTIMIDATION")=="travel";
 static const bool enabled=crossing||(engine::development::Background()&&engine::development::Environment("EAW_FORK_MOVE_FLEET")=="1");
 if(scout){
  const auto campaign=engine::development::Environment("EAW_FORK_CAMPAIGN");
  if(enabled!=Scout_Journey()||survey||transit.Enabled||Base_Attack()||
     (engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1")!=Scout_Tactical()||
     engine::development::Environment("EAW_FORK_SPACE_AUTO_RESOLVE")=="1"||
     campaign!=(Base_Title()?"SANDBOX_THE_LINES_ARE_DRAWN_EMPIRE":"SANDBOX_EQUAL_FOOTING_EMPIRE"))
   throw std::runtime_error("Invalid scout survey");
 }else if(survey){
  if(!transit.Enabled||!transit.Paid||enabled)throw std::runtime_error("Invalid paid transit survey");
 }else if(!enabled)return;
 static bool queued=false,departed=false,arrived=false,failed=false;static std::vector<std::uint32_t> unit_ids;static int commanded_owner=-1;static std::uint32_t fleet_id=0,origin_id=0,destination_id=0;static unsigned queued_at=0;
 if(arrived||failed)return;auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)throw std::runtime_error("Fleet diagnostic lost its campaign mode");auto* registry=Read<void*>(mode,0x18);
 auto planet_of=[&](void* object)->void*{for(unsigned depth=0;object&&depth<8;++depth){if(Read<unsigned char>(object,0x335)!=0xff)return object;object=Read<void*>(object,0x2b0);}return nullptr;};
 if(queued){
  if(updates==queued_at+1||updates==queued_at+60){auto* outgoing=events::Outgoing_Field<events::Event_Queue>();auto* scheduled=events::Scheduled_Field<events::Event_Queue>();std::fprintf(stderr,"Fork command queues: update=%u mode=%d outgoing=%d scheduled=%d\n",updates,*engine::modes::Manager_Field<int,0x18>(),outgoing->Count,scheduled->Count);for(auto* e=scheduled->First;e;e=e->Next)std::fprintf(stderr,"Fork scheduled event: type=%d player=%d frame=%d\n",e->Type,e->PlayerID,static_cast<ScheduledEventClass*>(e)->ExecuteFrame);std::fflush(stderr);}
  void* fleet=collision::Find_Object_By_Id(registry,fleet_id);if(fleet&&(Read<unsigned char>(fleet,0x3a0)&2))fleet=nullptr;
  void* parent=fleet?planet_of(fleet):nullptr;void* target=fleet?::gameobject::Fleet_Target(nullptr,fleet):nullptr;const auto parent_id=parent?Read<std::uint32_t>(parent,0x50):0x3fffffu;
  bool all_arrived=!unit_ids.empty(),unit_departed=false;unsigned present=0;
  for(auto id:unit_ids){void* unit=collision::Find_Object_By_Id(registry,id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)){all_arrived=false;continue;}++present;void* planet=planet_of(unit);auto id_now=planet?Read<std::uint32_t>(planet,0x50):0x3fffffu;
   if(id_now!=origin_id)unit_departed=true;if(id_now!=destination_id||Read<int>(unit,0x58)!=commanded_owner)all_arrived=false;
  }
  if(Ion_Escort::Enabled()){
   const char* phase=!departed&&(target||unit_departed)?"departure":departed&&all_arrived&&!target?"arrival":nullptr;
   ion_escort.Verify(registry,fleet,phase,updates);
  }
  if(transit.Return){
   if(!fleet||present!=1||updates>queued_at+600)throw std::runtime_error("Return fleet lost or stalled");
   auto* ship=collision::Find_Object_By_Id(registry,887);
   auto* data=Read<void*>(fleet,0xc0);
   auto* payer=collision::Find_Owner_By_Index(players::Primary_Field<void>(),6);
   if(!data||!ship||!payer||Read<int>(fleet,0x58)!=6||Read<int>(ship,0x58)!=6||Read<void*>(ship,0x2b0)!=fleet||
      Read<int>(data,0x18)!=1||!Read<void**>(data,0x10)||Read<void**>(data,0x10)[0]!=ship||
      (target&&(parent||target!=collision::Find_Object_By_Id(registry,destination_id))))
    throw std::runtime_error("Return fleet identity or destination changed");
   static unsigned last_return_frame=0;
   const auto frame=Read<unsigned>(mode,0x10);
   if(last_return_frame==frame)return;
   last_return_frame=frame;
   std::fprintf(stderr,"Fork return flight: frame=%u update=%u fleet=%u member=887 parent=%u target=%u x=%.9g y=%.9g z=%.9g credits=%.2f\n",
    frame,updates,fleet_id,parent_id,target?Read<unsigned>(target,0x50):0x3fffffu,
    Read<float>(fleet,0x78),Read<float>(fleet,0x7c),Read<float>(fleet,0x80),Read<float>(payer,0x70));
  }
  if(crossing&&target){
   // The fleet does not dock between hyperspace legs. Observe the actual locomotor path.
   auto* movement=Read<const char*>(fleet,0xa8);
   const auto& route=*reinterpret_cast<const game_stl::Vector<std::uint32_t>*>(movement+0xb8);
   const auto index=Read<unsigned>(movement,0x80);
   static unsigned previous=~0u;
   if(previous!=index){
    if(!std::equal(route.First,route.Last,transit.Route.begin(),transit.Route.end())||index+1>=route.size())
     throw std::runtime_error("Changed paid fleet path");
    previous=index;
    std::fprintf(stderr,transit.Return?"Fork return leg: fleet=%u index=%u from=%u to=%u update=%u\n":
      "Fork Bothawui leg: fleet=%u index=%u from=%u to=%u update=%u\n",
      fleet_id,index,route.First[index],route.First[index+1],updates);
    if(route.First[index]==transit.Stop)transit.Observe("crossed",updates);
   }
   static const bool checkpoint=engine::development::Environment("EAW_FORK_PAID_FLIGHT")=="save";
   if(checkpoint&&index==1&&updates>=queued_at+72&&postbattle_ids.empty()){
    if(!departed||fleet_id!=889||unit_ids!=std::vector<unsigned>{887}||transit.Stop!=6||destination_id!=12)
     throw std::runtime_error("Unexpected Bothawui flight before save");
    const unsigned roster[]{transit.Stop,unit_ids.front()};
    Begin_Postbattle_Save(roster,2);
   }
  }
  if(transit.Enabled&&departed&&parent_id==transit.Stop){
   static bool seen=false;
   if(!seen){seen=true;transit.Observe("intermediate",updates);}
  }
  if(!departed&&(target||(fleet&&parent_id!=origin_id)||unit_departed)){departed=true;transit.Observe("departed",updates);std::fprintf(stderr,"Fork fleet departure verified: fleet=%u origin=%u destination=%u parent=%u target_present=%u units_present=%u update=%u\n",fleet_id,origin_id,destination_id,parent_id,unsigned(target!=nullptr),present,updates);std::fflush(stderr);}
  if(Base_Attack()||Scout_Journey())base_encounter.Departed=departed;
  if(departed&&all_arrived&&!target){
   arrived=true;transit.Observe("arrived",updates);
   if(crossing){
    engine::graphics::Request_Development_Stage_Capture();
    if(transit.Return){
     if(parent_id!=destination_id)throw std::runtime_error("Return fleet missed destination");
     const unsigned roster[]{6,887};
     Begin_Postbattle_Save(roster,2);
    }else std::fprintf(stderr,"Fork Bothawui transit complete: available=1\n");
   }
   std::fprintf(stderr,"Fork fleet arrival verified: fleet=%u origin=%u destination=%u units=%llu queued_update=%u arrival_update=%u\n",fleet_id,origin_id,destination_id,static_cast<unsigned long long>(unit_ids.size()),queued_at,updates);std::fflush(stderr);}
  return;
 }
 const auto local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());auto* player=leaf::Current_Pointer(players::Primary_Field<void>());if(!player)throw std::runtime_error("Fleet diagnostic has no local player");
 const bool escort=Ion_Escort::Enabled();
 if(escort&&ion_escort.Sent){
  auto* lead=collision::Find_Object_By_Id(registry,ion_escort.Lead);
  if(!ion_escort.Verify(registry,lead,"merged",updates))return;
 }
 const float zero[3]{};auto* list=static_cast<Object_List*>(leaf::Filter_Objects_KX(registry,-1,-1,-1,zero,0.0f,INT_MAX,-1));
 std::vector<void*> fleets;if(list)for(int i=0;i<list->Count;++i){void* object=list->Data[i];if(!object||(Read<unsigned char>(object,0x3a0)&2)||!Read<void*>(object,0xc0)||Read<unsigned char>(object,0x336)==0xff)continue;fleets.push_back(object);}
 if(Scout_Escort::Enabled()&&!scout_escort.Prepare(registry,local,fleets,updates))return;
 auto* graph=engine::modes::Peek_Galactic_Pathfinder();if(!graph)throw std::runtime_error("Fleet diagnostic has no pathfinder");auto& nodes=*reinterpret_cast<const game_stl::Vector<void*>*>(static_cast<const char*>(graph)+0x40);
 auto planet_owner=[&](void* object){return Read<int>(leaf::Get_Cached_Owner_Value_KR(object),4);};
 auto friendly_planet=[&](void* planet){auto* owner=collision::Find_Owner_By_Index(players::Primary_Field<void>(),planet_owner(planet));return owner&&(owner==player||leaf::Flag_Table_Is_Clear_For_Entry(owner,player));};
 for(auto* node=nodes.First;node!=nodes.Last;++node){auto* planet=Read<void*>(*node,0);auto* type=Read<const char*>(planet,0x298);const auto& name=*reinterpret_cast<const game_stl::String*>(type+0xf8);const auto& links=*reinterpret_cast<const game_stl::Vector<Graph_Edge>*>(static_cast<const char*>(*node)+8);
  const unsigned survey_stop=engine::development::Environment("EAW_FORK_INTIMIDATION").empty()?26:6;
  if(survey&&Read<unsigned>(planet,0x50)==survey_stop){
   for(auto edge=links.First;edge!=links.Last;++edge){
    if(edge->Index>=nodes.size())throw std::runtime_error("Bad transit neighbor");
    auto* neighbor=Read<void*>(nodes.First[edge->Index],0);
    auto* typeData=Read<const char*>(neighbor,0x298);
    std::fprintf(stderr,"Fork transit neighbor: stop=%u id=%u name=%s owner=%d\n",survey_stop,Read<unsigned>(neighbor,0x50),
      reinterpret_cast<const game_stl::String*>(typeData+0xf8)->c_str(),Read<int>(neighbor,0x58));
   }
  }
  std::fprintf(stderr,"Fork fleet planet inventory: id=%u name=%s raw_owner=%d control_owner=%d friendly=%u links=%llu\n",Read<unsigned>(planet,0x50),name.c_str(),Read<int>(planet,0x58),planet_owner(planet),unsigned(friendly_planet(planet)),static_cast<unsigned long long>(links.size()));
 }std::fflush(stderr);
 void* chosen_fleet=nullptr;void* chosen_origin=nullptr;void* chosen_destination=nullptr;float shortest=std::numeric_limits<float>::infinity();bool chosen_gate=false;unsigned local_fleets=0,eligible_routes=0,origin_nodes=0,candidate_links=0,path_failures=0;
 unsigned direct=0,two_legs=0,longer=0,invalid_quotes=0,free_quotes=0;
 unsigned scout_routes=0,scout_source=0x3fffff;
 const char* home=scout?Scout_Escort::Home():nullptr;
 const char* goal=scout?Scout_Escort::Goal():nullptr;
 for(void* fleet:fleets){
  if(transit.Return&&Read<unsigned>(fleet,0x50)!=889)continue;
  if(Read<int>(fleet,0x58)!=local||::gameobject::Fleet_Target(nullptr,fleet))continue;auto* origin=Read<void*>(fleet,0x2b0);if(!origin||Read<unsigned char>(origin,0x335)==0xff)continue;
  auto* contents=Read<const unsigned char*>(fleet,0xc0);if(Read<int>(contents,0x18)<=0)continue;
  unsigned scout_id=0x3fffff;
  if(scout){
   if(std::strcmp(Ion_Escort::Name(Read<void*>(origin,0x298)),home))continue;
   const int count=Read<int>(contents,0x18);
   auto** units=Read<void**>(contents,0x10);
   if(!units||count>1024)throw std::runtime_error("Invalid scout fleet list");
   for(int j=0;j<count;++j){
    auto* ship=units[j];
    if(!ship||Read<void*>(ship,0x2b0)!=fleet||(Read<unsigned char>(ship,0x3a0)&2)||
       Read<int>(ship,0x58)!=local||collision::Find_Object_By_Id(registry,Read<unsigned>(ship,0x50))!=ship)
     throw std::runtime_error("Invalid scout fleet member");
    const auto* kind=Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(ship));
    std::fprintf(stderr,"Fork scout member: origin=%u fleet=%u size=%d ship=%u owner=%d type=%s effective=%s\n",
     Read<unsigned>(origin,0x50),Read<unsigned>(fleet,0x50),count,Read<unsigned>(ship,0x50),local,
     Ion_Escort::Name(Read<void*>(ship,0x298)),kind);
    if(!std::strcmp(kind,"TIE_SCOUT_SQUADRON"))scout_id=Read<unsigned>(ship,0x50);
   }
   if(scout_id==0x3fffff)continue;
  }
  const auto& fleet_name=*reinterpret_cast<const game_stl::String*>(static_cast<const char*>(Read<void*>(fleet,0x298))+0xf8);std::fprintf(stderr,"Fork fleet capability: id=%u type=%s movement=%u fleet=%u location=%p target=%p\n",Read<unsigned>(fleet,0x50),fleet_name.c_str(),unsigned(Read<unsigned char>(fleet,0x333)),unsigned(Read<unsigned char>(fleet,0x336)),Read<void*>(contents,0x40),Read<void*>(contents,0x50));std::fflush(stderr);++local_fleets;std::fprintf(stderr,"Fork fleet origin inventory: fleet=%u origin=%u units=%d\n",Read<unsigned>(fleet,0x50),Read<unsigned>(origin,0x50),Read<int>(contents,0x18));std::fflush(stderr);
  for(auto* node=nodes.First;node!=nodes.Last;++node){if(Read<void*>(*node,0)!=origin)continue;++origin_nodes;auto& links=*reinterpret_cast<const game_stl::Vector<Graph_Edge>*>(static_cast<const char*>(*node)+8);
   // The only adjacent hostile faction at Geonosis is non-playable.
   // Use the native pathfinder to look beyond friendly intermediate systems.
   const bool search_all=transit.Enabled||Interdict_Attack()||Wing_Encounter();
   const auto destinations=search_all?nodes.size():links.size();
   for(std::size_t index=0;index<destinations;++index){
    const auto target=search_all?index:links.First[index].Index;
    if(target>=nodes.size())throw std::runtime_error("Fleet diagnostic found invalid graph edge");
    void* destination=Read<void*>(nodes.First[target],0);
    if(!destination||destination==origin)continue;
    if(scout&&std::strcmp(Ion_Escort::Name(Read<void*>(destination,0x298)),goal))continue;
    ++candidate_links;const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));Search_Request request{player,origin,destination,{1,1,1,1,1,1},{}};request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;request.Flags[1]=gate;request.Flags[2]=gate;
    game_stl::Vector<void*> path{};
    auto candidate=transit;
    bool valid=false;
    try {
     valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&
           path.Last[-1]==destination&&engine::modes::Validate_Galactic_Path(graph,&path);
     if(scout){
      const bool hostile=!friendly_planet(destination)&&planet_owner(destination)!=local;
      const bool own=planet_owner(origin)==local;
      const bool usable=valid&&path.size()==2&&own&&hostile;
      std::fprintf(stderr,"Fork scout route: fleet=%u ship=%u owner=%d origin=%u destination=%u defender=%d own=%u hostile=%u path=%llu valid=%u update=%u\n",
       Read<unsigned>(fleet,0x50),scout_id,local,Read<unsigned>(origin,0x50),Read<unsigned>(destination,0x50),
       planet_owner(destination),unsigned(own),unsigned(hostile),static_cast<unsigned long long>(path.size()),unsigned(valid),updates);
      if(usable){
       ++scout_routes;
       if(Scout_Journey()){
        chosen_fleet=fleet;
        chosen_origin=origin;
        chosen_destination=destination;
        chosen_gate=gate!=0;
        scout_source=scout_id;
       }
      }
     }
     if(valid&&(Interdict_Attack()||Wing_Encounter())){
      for(std::size_t via=1;via+1<path.size();++via)
       if(!friendly_planet(path.First[via])){valid=false;break;}
     }
     if(valid&&transit.Enabled){
      if(path.size()==2)++direct;
      else if(path.size()==3)++two_legs;
      else ++longer;
      valid=candidate.Consider(registry,player,fleet,path,invalid_quotes,free_quotes,crossing);
     }
    }catch(...){game_stl::Free_Storage(&path);throw;}
    game_stl::Free_Storage(&path);
    if(!valid){++path_failures;continue;}
    ++eligible_routes;
    if(scout)continue;
    if(survey||crossing)std::fprintf(stderr,"Fork transit candidate: fleet=%u from=%u via=%u to=%u recipient=%d price=%d\n",
       Read<unsigned>(fleet,0x50),Read<unsigned>(origin,0x50),candidate.Stop,Read<unsigned>(destination,0x50),
       candidate.Recipient,candidate.Cost);
    // The base travel check must stay on the map for the subsequent mouse input.
    if(Base_Attack()){
     auto named=[](void* object,const char* name){
      auto* type=object?Read<const char*>(object,0x298):nullptr;
      return type&&!std::strcmp(reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str(),name);
     };
     const bool gravity=Interdict_Attack();
     const bool turbo=Base_Turbo();
     const bool wing=Wing_Encounter();
     if(!named(origin,wing?(Base_Title()?"SHOLA":"MUUNILINST"):(gravity||turbo)?"GEONOSIS":"ERIADU"))continue;
     if(turbo&&named(destination,"RYLOTH")){
      auto** members=Read<void**>(contents,0x10);
      for(int j=0;j<Read<int>(contents,0x18);++j)
       std::fprintf(stderr,"Fork Turbo route candidate: fleet=%u size=%d ship=%u gunboat=%d owner=%d\n",
                    Read<unsigned>(fleet,0x50),Read<int>(contents,0x18),Read<unsigned>(members[j],0x50),
                    int(named(members[j],"CORELLIAN_GUNBOAT")),Read<int>(members[j],0x58));
     }
     if(escort&&(!named(destination,"DANTOOINE")||local!=0||planet_owner(origin)!=local))continue;
     if(escort&&ion_escort.Sent){
      if(Read<unsigned>(fleet,0x50)!=ion_escort.Lead||Read<unsigned>(origin,0x50)!=ion_escort.Origin||
         Read<unsigned>(destination,0x50)!=ion_escort.Goal||planet_owner(destination)!=1)continue;
     }else{
      if(Read<int>(contents,0x18)!=1)continue;
      auto* ship=*Read<void**>(contents,0x10);
      if(Read<int>(ship,0x58)!=local)continue;
      if(wing){
       auto* type=static_cast<const char*>(leaf::GameObject_Get_Effective_Type_OV(ship));
       if(!type)continue;
       auto* name=reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str();
       std::fprintf(stderr,"Fork wing candidate: fleet=%u ship=%u type=%s effective=%s to=%u owner=%d\n",
        Read<unsigned>(fleet,0x50),Read<unsigned>(ship,0x50),
        reinterpret_cast<const game_stl::String*>(Read<const char*>(ship,0x298)+0xf8)->c_str(),name,
        Read<unsigned>(destination,0x50),planet_owner(destination));
       if(std::strcmp(name,Ion_Encounter()?"Y-WING_SQUADRON":"REBEL_X-WING_SQUADRON"))continue;
      }else if(!named(ship,turbo?"CORELLIAN_GUNBOAT":gravity?"INTERDICTOR_CRUISER":"TARTAN_PATROL_CRUISER"))continue;
      if(friendly_planet(destination))continue;
      if(wing){
       if(planet_owner(destination)!=1)continue;
      }else if(!named(destination,turbo?"RYLOTH":"ALDERAAN"))continue;
      if(gravity){
       auto* defender=collision::Find_Owner_By_Index(players::Primary_Field<void>(),planet_owner(destination));
       if(!defender||!Read<unsigned char>(Read<void*>(defender,0x68),0x20a8))continue;
      }
     }
    }else if((crossing||Base_Title())&&!friendly_planet(destination))continue;
    float distance=0;for(unsigned axis=0;axis<3;++axis){float delta=Read<float>(origin,0x78+4*axis)-Read<float>(destination,0x78+4*axis);distance+=delta*delta;}
    if((gate!=0&&!chosen_gate)||((gate!=0)==chosen_gate&&distance<shortest)){
     shortest=distance;chosen_gate=gate!=0;chosen_fleet=fleet;chosen_origin=origin;chosen_destination=destination;
     transit=candidate;
    }
   }
  }
 }
 if(transit.Enabled)std::fprintf(stderr,"Fork transit search: enabled=%u direct=%u two_legs=%u longer=%u invalid=%u free=%u affordable=%u\n",
    unsigned(Read<unsigned char>(Read<void*>(player,0x68),0x10b)),direct,two_legs,longer,invalid_quotes,free_quotes,eligible_routes);
 std::fprintf(stderr,"Fork fleet discovery: owner=%d fleets=%llu local_stationary=%u origin_nodes=%u candidate_links=%u path_failures=%u eligible_routes=%u update=%u\n",local,static_cast<unsigned long long>(fleets.size()),local_fleets,origin_nodes,candidate_links,path_failures,eligible_routes,updates);std::fflush(stderr);
 if(scout){
  surveyed=!Scout_Journey();
  std::fprintf(stderr,"Fork scout survey: home=%s goal=%s routes=%u update=%u\n",home,goal,scout_routes,updates);
  std::fflush(stderr);
  if(surveyed)return;
  if(scout_routes!=1||candidate_links!=1||eligible_routes!=1||!chosen_fleet)
   throw std::runtime_error("No unambiguous scout route for movement");
 }
 if(survey)return;
 if(transit.Return&&!chosen_fleet)throw std::runtime_error("No eligible return route from Honoghr");
 if(crossing&&!chosen_fleet){
  failed=true;
  std::fprintf(stderr,"Fork Bothawui transit complete: available=0\n");std::fflush(stderr);return;
 }
 if(Base_Attack()&&!chosen_fleet)throw std::runtime_error(Ion_Encounter()?"No legal Y-wing route to Empire":Wing_Encounter()?"No legal X-wing route to Empire":Base_Turbo()?"No legal Geonosis gunboat route to Ryloth":Interdict_Attack()?"No legal Geonosis Interdictor attack":"No legal Eriadu Tartan route to Alderaan");
 if(!chosen_fleet){failed=true;std::fprintf(stderr,"Fork fleet move unavailable: no naturally eligible local route\n");std::fflush(stderr);return;}
 if(escort&&!ion_escort.Sent){
  ion_escort.Merge(chosen_fleet,chosen_origin,chosen_destination,fleets,updates);
  return;
 }
 fleet_id=Read<std::uint32_t>(chosen_fleet,0x50);origin_id=Read<std::uint32_t>(chosen_origin,0x50);destination_id=Read<std::uint32_t>(chosen_destination,0x50);
 commanded_owner=local;auto* data=Read<void*>(chosen_fleet,0xc0);auto* members=Read<void**>(data,0x10);const auto count=Read<int>(data,0x18);
 for(int i=0;i<count;++i){if(!members[i]||planet_of(members[i])!=chosen_origin)throw std::runtime_error("Chosen fleet has a member outside its origin planet");unit_ids.push_back(Read<std::uint32_t>(members[i],0x50));}
 if(unit_ids.empty())throw std::runtime_error("Chosen fleet has no actual units");
 if(Scout_Journey()){
  if(std::count(unit_ids.begin(),unit_ids.end(),scout_source)!=1)
   throw std::runtime_error("Missing selected scout in departing fleet");
  if(Scout_Escort::Enabled()&&(fleet_id!=scout_escort.Lead||origin_id!=scout_escort.Origin||
     scout_source!=scout_escort.Scout||unit_ids.size()!=2||std::count(unit_ids.begin(),unit_ids.end(),scout_escort.Support)!=1))
   throw std::runtime_error("Wrong scout escort departure");
  scout_manifest=unit_ids;
  base_encounter={destination_id,scout_source,updates,false};
 }else if(Base_Attack()){
  base_encounter={destination_id,escort?ion_escort.Sources[0]:unit_ids.front(),updates,false};
  if(Wing_Encounter())
   std::fprintf(stderr,"Fork wing attack: fleet=%u ship=%u owner=%d origin=%u destination=%u update=%u\n",
                fleet_id,base_encounter.Ship,local,origin_id,destination_id,updates);
  else if(Base_Turbo())
   std::fprintf(stderr,"Fork base attack: fleet=%u ship=%u type=CORELLIAN_GUNBOAT owner=%d from=GEONOSIS origin=%u to=RYLOTH destination=%u update=%u\n",
                fleet_id,base_encounter.Ship,local,origin_id,destination_id,updates);
  else if(Interdict_Attack())
   std::fprintf(stderr,"Fork gravity attack: fleet=%u ship=%u owner=%d origin=%u destination=%u update=%u\n",
                fleet_id,base_encounter.Ship,local,origin_id,destination_id,updates);
  else std::fprintf(stderr,"Fork base attack: fleet=%u ship=%u type=TARTAN_PATROL_CRUISER owner=%d from=ERIADU origin=%u to=ALDERAAN destination=%u update=%u\n",
               fleet_id,base_encounter.Ship,local,origin_id,destination_id,updates);
 }
 if(transit.Return&&(commanded_owner!=6||unit_ids!=std::vector<unsigned>{887}))
  throw std::runtime_error("Unexpected returning fleet");
 auto* outgoing=events::Outgoing_Field<events::Event_Queue>();const auto before=outgoing->Count;
 std::fprintf(stderr,"Fork fleet move request: fleet=%u origin=%u destination=%u existing_gate=%u update=%u\n",fleet_id,origin_id,destination_id,unsigned(chosen_gate),updates);std::fflush(stderr);
 transit.Observe("before",updates);
 leaf::Queue_Fleet_Move_XA(nullptr,chosen_fleet,chosen_origin,chosen_destination);
 bool found=false;for(auto* event=outgoing->First;event;event=event->Next)if(event->Type==10&&event->PlayerID==local){const auto& ids=*reinterpret_cast<const game_stl::Vector<std::uint32_t>*>(reinterpret_cast<const char*>(event)+0x48);if(ids.size()>1&&ids.First[0]==origin_id&&ids.Last[-1]==destination_id&&(!transit.Enabled||std::equal(ids.First,ids.Last,transit.Route.begin(),transit.Route.end())))found=true;}
 if(outgoing->Count<=before||!found){failed=true;std::fprintf(stderr,"Fork fleet move rejected: no matching native outgoing move event\n");std::fflush(stderr);return;}
 queued=true;queued_at=updates;std::fprintf(stderr,"Fork fleet move queued: events_added=%d fleet=%u update=%u\n",outgoing->Count-before,fleet_id,updates);std::fflush(stderr);
}
}
}

namespace engine::application {namespace {
void Probe_Planet_Clicks(unsigned updates){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_CLICK_PLANETS")=="1";
 if(!enabled)return;
 // In Alderaan's Demise the opening HUD covers the southern planets. Use the
 // normal bound key before looking for two different, genuinely pickable worlds.
 if(Base_Title()&&(updates==240||updates==250)){
  static float initial_y;
  static int binding;
  auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();
  if(updates==240){
   binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),VK_DOWN);
   if(binding<0x45||binding>0x48)throw std::runtime_error("No bound down arrow for base map");
   initial_y=camera->Start[1];
   SendMessageA(Current().Window,WM_KEYDOWN,VK_DOWN,1);
  }else{
   SendMessageA(Current().Window,WM_KEYUP,VK_DOWN,0xc0000001);
   if(!std::isfinite(camera->Start[1])||camera->Start[1]==initial_y)throw std::runtime_error("Base campaign camera did not pan");
  }
  const bool held=Read<unsigned char>(engine::ui::HUD_Field<void,0>(),0x8e0+binding-0x45)!=0;
  if(held!=(updates==240))throw std::runtime_error("Base campaign arrow binding state mismatch");
  std::fprintf(stderr,"Fork base map pan: key=%u held=%u y=%.4f update=%u\n",unsigned(VK_DOWN),unsigned(held),double(camera->Start[1]),updates);
 }
 if(updates<300)return;
 static unsigned verified=0,clicked_at=0,moved_at=0;static void* pending=nullptr;static void* hover_planet=nullptr;static LPARAM click_point=0;static bool unavailable=false;
 if(verified==2||unavailable)return;
 auto* bar=engine::ui::Peek_Command_Bar();if(!bar)throw std::runtime_error("Planet click probe lost its command bar");
 if(pending){if(updates<=clicked_at)return;if(Read<void*>(bar,0x2150)!=pending)throw std::runtime_error("Planet clicked through window messages did not persist through next update");++verified;std::fprintf(stderr,"Fork planet click verified: ordinal=%u object_id=%u update=%u\n",verified,Read<unsigned>(pending,0x50),updates);std::fflush(stderr);pending=nullptr;if(verified==2){std::fprintf(stderr,"Fork planet clicks complete: verified=2\n");std::fflush(stderr);}return;}
 if(hover_planet){if(updates<=moved_at)return;SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,click_point);SendMessageA(Current().Window,WM_LBUTTONUP,0,click_point);if(Read<void*>(bar,0x2150)!=hover_planet)throw std::runtime_error("Window mouse messages did not select the naturally pickable planet");pending=hover_planet;hover_planet=nullptr;clicked_at=updates;return;}
 if(!Current().Input_Enabled||Read<int>(bar,0x211c)!=1||Read<void*>(bar,0x28e0)||Read<void*>(bar,0x2908)||Read<void*>(bar,0x2930))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* camera=Read<void*>(mode,0x90);auto* selected=Read<void*>(bar,0x2150);auto* records=Read<Planet_Record*>(bar,0xde0);const int count=Read<int>(bar,0xde8);RECT client{};
 if(!GetClientRect(Current().Window,&client))throw std::runtime_error("Planet click probe cannot query its own client dimensions");
 for(int i=0;i<count;++i){auto* planet=records[i].Object;if(!planet||planet==selected)continue;auto* data=Read<const unsigned char*>(planet,0xb8);if(!data||!data[0x2c9])continue;
  float x=0,y=0;const auto* world=reinterpret_cast<const float*>(static_cast<const char*>(planet)+0x78);if(!leaf::Project_World_Point_BW(camera,world,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;
  const int px=static_cast<int>(x*client.right),py=static_cast<int>(y*client.bottom);std::fprintf(stderr,"Fork planet click projection: id=%u x=%d y=%d\n",Read<unsigned>(planet,0x50),px,py);std::fflush(stderr);if(px<2||py<2||px>=client.right-2||py>=client.bottom*7/10)continue;
  float pixel[2]{static_cast<float>(px),static_cast<float>(py)};void* token=nullptr;auto* picked=leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token);std::fprintf(stderr,"Fork planet click picking: expected=%u actual=%u\n",Read<unsigned>(planet,0x50),picked?Read<unsigned>(picked,0x50):0x3fffffu);std::fflush(stderr);if(picked!=planet)continue;
  const LPARAM point=MAKELPARAM(static_cast<short>(px),static_cast<short>(py));std::fprintf(stderr,"Fork planet click request: object_id=%u x=%d y=%d update=%u input_enabled=%u application_active=%u\n",Read<unsigned>(planet,0x50),px,py,updates,unsigned(Current().Input_Enabled),unsigned(Current().Active));std::fflush(stderr);
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));hover_planet=planet;click_point=point;moved_at=updates;return;
 }
 unavailable=true;std::fprintf(stderr,"Fork planet click unavailable: no different selectable visible planet passed actual picking\n");std::fflush(stderr);
}
}}

namespace engine::application {namespace {
struct Fleet_Drag_Probe {
 bool attempted=false,queued=false,departed=false,arrived=false;
 unsigned start=0,origin_id=0,target_id=0,stage=0,target_ready_at=0;
 int commanded_owner=-1;float drag_source[2]{},drag_target[2]{};std::vector<unsigned> units;
};
Fleet_Drag_Probe& Initial_Fleet_Drag(){static Fleet_Drag_Probe state;return state;}
// The opening story separates the scout squadron from the six ships
// in the first orbital slot. Keep exact sizes for both campaign fixtures.
bool Reinforced_Story_Probe(){
 static const bool enabled=engine::story::Background_Story_Updates()&&
  engine::development::Environment("EAW_FORK_REINFORCE_STORY")=="1";
 return enabled;
}
bool Produce_Frontier_Reinforcement(){
 static const bool enabled=Reinforced_Story_Probe()&&
  engine::development::Environment("EAW_FORK_FRONTIER_SAVE_LOAD")=="1";
 return enabled;
}
bool Fleet_Merge_Requested(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_MERGE_FLEETS")=="1";
 return enabled;
}
// Only the background split-save scenario defers the second drag. Nothing
// from the old registry, including the selected row, survives a load here.
struct Split_Checkpoint {
    unsigned Planet{}, Fleet{}, Retained{}, NewFleet{}, Moved{};
    bool InOverview{}, JoinBeforeLoad{}, Joined{}, Resume{};
    int AwayOwner{-1};
};
Split_Checkpoint split_save;
bool Split_Save_Requested(){
    static const bool enabled=Fleet_Merge_Requested()&&engine::development::Environment("EAW_FORK_SPLIT_SAVE")=="1";
    return enabled;
}
bool Cross_Pathfinder_Requested(){
    static const bool enabled=Split_Save_Requested()&&engine::development::Background()&&
        engine::development::Environment("EAW_FORK_PATHFINDER")=="cross";
    return enabled;
}
// Reacquire each object after save/load and again after the round trip.
// A displayed pad alone cannot prove that the scheduled leader change ran.
bool Cross_Pathfinder_State(void* registry,unsigned leader){
    const auto& s=split_save;
    const int special=*engine::config::Game_Constants_Field<int,0x120b0>();
    for(auto id:{s.Moved,s.Retained}){
        auto* unit=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(registry,id));
        const auto* gui=unit?unit->GUIData:nullptr;
        if(!gui||(gui->Field_08==special)!=(id==leader)||bool(gui->Bytes_30[2])!=(id==leader))return false;
    }
    return true;
}
bool Save_Pathfinder_Requested(){
    static const bool enabled=Fleet_Merge_Requested()&&!Split_Save_Requested()&&
        engine::development::Background()&&engine::development::Environment("EAW_FORK_PATHFINDER")=="save";
    return enabled;
}
void Check_Cross_Pathfinder_Return(void* registry,unsigned destination,unsigned updates,const char* phase=nullptr){
    const auto& s=split_save;
    auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
    const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
    const auto& outward=Initial_Fleet_Drag();
    const bool away=phase&&std::strcmp(phase,"returned");
    const unsigned expected=away?outward.target_id:s.Planet;
    // The destination can belong to a different player. Only the fleet and
    // both members must retain the commanding player's ownership on both legs.
    const int planet_owner=away?s.AwayOwner:owner;
    auto* planet=get(expected);auto* fleet=get(s.Fleet);
    if(destination!=expected||!planet||planet_owner<0||Read<int>(planet,0x58)!=planet_owner||
       !outward.arrived||outward.origin_id!=s.Planet||outward.commanded_owner!=owner||!fleet||
       Read<unsigned char>(fleet,0x336)==0xff||Read<int>(fleet,0x58)!=owner||
       Read<void*>(fleet,0x2b0)!=planet||(Read<unsigned>(fleet,0x3a0)&2)||
       ::gameobject::Fleet_Target(nullptr,fleet)||get(s.NewFleet))
        throw std::runtime_error("Pathfinder return lost the merged fleet");
    auto* pack=Read<void*>(fleet,0xc0);
    if(!pack||Read<int>(pack,0x18)!=2||!Read<void**>(pack,0x10))
        throw std::runtime_error("Pathfinder return changed fleet size");
    auto** members=Read<void**>(pack,0x10);
    for(auto id:{s.Moved,s.Retained}){
        auto* unit=get(id);
        if(!unit||Read<int>(unit,0x58)!=owner||Read<void*>(unit,0x2b0)!=fleet||
           (Read<unsigned>(unit,0x3a0)&2)||(members[0]!=unit&&members[1]!=unit))
            throw std::runtime_error("Pathfinder return changed the roster");
    }
    if(phase){
        // The fresh process deliberately never assigns a leader before loading.
        const unsigned leader=std::strcmp(phase,"control")==0?0:s.Retained;
        if(!Cross_Pathfinder_State(registry,leader))
            throw std::runtime_error("Unexpected leader in native campaign checkpoint");
        std::fprintf(stderr,"Fork leader %s: planet=%u fleet=%u retired=%u leader=%u moved=%u owner=%d planet_owner=%d special=%d update=%u\n",
            phase,destination,s.Fleet,s.NewFleet,leader,s.Moved,owner,planet_owner,*engine::config::Game_Constants_Field<int,0x120b0>(),updates);
        std::fflush(stderr);
        return;
    }
    if(!Cross_Pathfinder_State(registry,s.Moved))
        throw std::runtime_error("Pathfinder status lost on return");
    std::fprintf(stderr,"Fork cross returned: planet=%u fleet=%u retired=%u leader=%u other=%u owner=%d special=%d update=%u\n",
        destination,s.Fleet,s.NewFleet,s.Moved,s.Retained,owner,*engine::config::Game_Constants_Field<int,0x120b0>(),updates);
}
bool Opening_Controls_Ready(){
    return !Fleet_Merge_Requested()||Initial_Fleet_Drag().queued||split_save.InOverview;
}
void Observe_Split_Fleets(void* registry,const char* phase,unsigned frame){
    const auto& s=split_save;
    auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
    auto* planet=get(s.Planet);
    const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
    if(!planet||Read<unsigned char>(planet,0x335)==0xff||Read<int>(planet,0x58)!=owner||
       s.Fleet==s.NewFleet||s.Moved==s.Retained)throw std::runtime_error("Invalid split-save identities");
    auto verify=[&](unsigned fleet,unsigned unit){
        auto* group=get(fleet);auto* ship=get(unit);
        if(!group||!ship||Read<unsigned char>(group,0x336)==0xff||
           Read<int>(group,0x58)!=owner||Read<int>(ship,0x58)!=owner||
           ((Read<unsigned>(group,0x3a0)|Read<unsigned>(ship,0x3a0))&2)||
           Read<void*>(group,0x2b0)!=planet||Read<void*>(ship,0x2b0)!=group||
           ::gameobject::Fleet_Target(nullptr,group))throw std::runtime_error("Split ship or fleet changed during save/load");
        auto* members=Read<void*>(group,0xc0);
        if(!members||Read<int>(members,0x18)!=1||!Read<void**>(members,0x10)||
           Read<void**>(members,0x10)[0]!=ship)throw std::runtime_error("Split fleet has a different roster");
    };
    verify(s.Fleet,s.Retained);
    verify(s.NewFleet,s.Moved);
    std::fprintf(stderr,"Fork separate fleets %s: frame=%u planet=%u fleet=%u retained=%u new=%u moved=%u owner=%d\n",
                 phase,frame,s.Planet,s.Fleet,s.Retained,s.NewFleet,s.Moved,owner);
    std::fflush(stderr);
}
void Observe_Split_Slots(void* bar,const char* phase,unsigned updates){
    const auto& s=split_save;
    auto* rows=Read<Planet_Record*>(bar,0xde0);
    for(int i=0;i<Read<int>(bar,0xde8);++i){
        if(!rows[i].Object||Read<unsigned>(rows[i].Object,0x50)!=s.Planet)continue;
        auto* left=Read<void*>(&rows[i],16);auto* right=Read<void*>(&rows[i],24);
        if(!left||!right||Read<unsigned>(left,0x50)!=s.NewFleet||Read<unsigned>(right,0x50)!=s.Fleet)
            throw std::runtime_error("Split fleet slots changed during save/load");
        std::fprintf(stderr,"Fork separate slots %s: planet=%u slot1=%u slot2=%u update=%u\n",
                     phase,s.Planet,s.NewFleet,s.Fleet,updates);
        std::fflush(stderr);return;
    }
    throw std::runtime_error("Missing planet row for split fleets");
}
unsigned Campaign_Ship_Count(bool after_production,bool frontier=false){
 // The two occupied side slots in the opening story contain one unit each.
 if(Fleet_Merge_Requested()&&!after_production&&!frontier)return 2;
 const unsigned initial=engine::story::Background_Story_Updates()?6u:7u;
 return initial+unsigned(after_production)+unsigned(frontier&&Reinforced_Story_Probe());
}
std::vector<unsigned>& Drag_Probe_Units(){return Initial_Fleet_Drag().units;}
bool Include_Fleet_Root_In_Probe(void* unit,void* fleet){
 if(Read<void*>(unit,0x2b0)==fleet)return true;
 if(engine::development::Environment("EAW_FORK_LAND_VICTORY_SAVE_LOAD")!="1"&&engine::development::Environment("EAW_FORK_LAND_VICTORY_RESTORE")!="1")return true;
 // A post-invasion collection can retain a reference to a company already on the surface.
 // Prove actual surface membership before excluding it from the orbital journey only.
 auto* planet=Read<void*>(unit,0x2b0);if(!planet||Read<unsigned char>(planet,0x335)==0xff||Read<void*>(fleet,0x2b0)!=planet)throw std::runtime_error("Victory fleet reference has unverified actual ancestry");
 auto* data=Read<void*>(planet,0xb8);if(!data)throw std::runtime_error("Victory fleet reference has no actual surface collection");
 auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xd8);if(surface->ActiveCount<0||surface->ActiveCount>4096||(surface->ActiveCount&&!surface->Vector))throw std::runtime_error("Invalid actual victory surface collection");
 for(int i=0;i<surface->ActiveCount;++i)if(surface->Vector[i]==unit){std::fprintf(stderr,"Fork victory landed fleet reference verified: id=%u planet=%u actual_parent_is_planet=1 surface_present=1 excluded_from_orbital_journey=1\n",Read<unsigned>(unit,0x50),Read<unsigned>(planet,0x50));std::fflush(stderr);return false;}
 throw std::runtime_error("Victory fleet nonmember is not actually on the planet surface");
}
 // Slot zero represents the actual native tag-zero aggregate, whose row
 // representative can differ from the requested member fleet after boarding.
bool Fleet_Slot_Contains(void* candidate,void* planet,int slot,unsigned requested_fleet){
  if(requested_fleet==0x3fffff||Read<unsigned>(candidate,0x50)==requested_fleet)return true;
  if(slot!=0)return false;
  Object_List group{};engine::modes::Install_Vector_Table(&group,engine::modes::Vector_Kind::Object_Pointers);
  auto release=[&](){if(group.Data){if(group.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,group.Data);else game_stl::Game_Delete(group.Data,0);}};
  bool found=false;try{leaf::Collect_Objects_By_Tag_BU(nullptr,planet,0,&group);for(int i=0;i<group.Count;++i)if(group.Data[i]&&Read<unsigned>(group.Data[i],0x50)==requested_fleet)found=true;}catch(...){release();throw;}release();return found;
}

void Run_Fleet_Drag(unsigned updates,Fleet_Drag_Probe& state,const std::vector<unsigned>* expected=nullptr,unsigned requested_destination=0x3fffff,unsigned requested_fleet=0x3fffff,bool owned_only=false,int empty_slot=-1){
 auto& [attempted,queued,departed,arrived,start,origin_id,target_id,stage,target_ready_at,commanded_owner,drag_source,drag_target,units]=state;
 static const auto jump=engine::development::Background()?engine::development::Environment("EAW_FORK_HYPER_JUMP"):std::string{};
 namespace panel=engine::ui::enhancements;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);
 auto planet_of=[](void* p)->void*{for(unsigned depth=0;p&&depth<8;++depth){if(Read<unsigned char>(p,0x335)!=0xff)return p;p=Read<void*>(p,0x2b0);}return nullptr;};
 if(queued&&!arrived&&(engine::development::Environment("EAW_FORK_LAND_VICTORY_SAVE_LOAD")=="1"||engine::development::Environment("EAW_FORK_LAND_VICTORY_RESTORE")=="1")&&(updates==start+150||updates==start+250)){
  std::fprintf(stderr,"Fork victory journey observation: origin=%u destination=%u elapsed=%u space_queue=%d land_queue=%d pause=%d\n",origin_id,target_id,updates-start,Read<int>(registry,0x478),Read<int>(registry,0x490),*engine::modes::Manager_Field<int,0x2c>());
  for(auto id:units){auto* unit=collision::Find_Object_By_Id(registry,id);auto* parent=unit?Read<void*>(unit,0x2b0):nullptr;auto* planet=unit?planet_of(unit):nullptr;auto* target=parent&&Read<unsigned char>(parent,0x336)!=0xff?::gameobject::Fleet_Target(nullptr,parent):nullptr;std::fprintf(stderr,"Fork victory journey member: id=%u alive=%u owner=%d parent=%u planet=%u fleet_target=%u\n",id,unsigned(unit&&!(Read<unsigned>(unit,0x3a0)&2)),unit?Read<int>(unit,0x58):-1,parent?Read<unsigned>(parent,0x50):0x3fffff,planet?Read<unsigned>(planet,0x50):0x3fffff,target?Read<unsigned>(target,0x50):0x3fffff);}
  std::fflush(stderr);
 }
 static void* lost_hero=nullptr;
 if(!jump.empty() && stage==2) {
  if(updates<target_ready_at+6)return;
  if(jump=="hero") {
   for(auto id:units) {
    auto* ship=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(registry,id));
    if(ship && ::gameobject::Has_Type_Flags_13_14(ship))lost_hero=ship->Type;
   }
   if(!lost_hero)throw std::runtime_error("Missing jump test hero");
  }
  if(!panel::panel.Open || panel::panel.Screen!=panel::Page::Jump || !panel::panel.JumpShown)
   throw std::runtime_error("Hyper jump confirmation did not render");
  auto& offer=panel::panel.Jump;
  if(offer.Origin!=origin_id || offer.Destination!=target_id || offer.Owner!=commanded_owner)
   throw std::runtime_error("Hyper jump confirmation changed target");
  std::fprintf(stderr,"Fork jump prompt loss=%d arrival=%d hero=%d\n",offer.Chances.Loss,offer.Chances.Arrival(),offer.Chances.Hero);
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
  const auto before=outgoing->Count;
  if(jump=="cancel")SendMessageA(Current().Window,WM_KEYDOWN,VK_ESCAPE,0);
  else {
   RECT client{};GetClientRect(Current().Window,&client);
   const panel::Layout layout(float(client.right),float(client.bottom));
   auto box=panel::JumpBox;
   auto point=MAKELPARAM(short(layout.X+(box.X+box.W/2)*layout.Scale),short(layout.Y+(box.Y+box.H/2)*layout.Scale));
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  }
  if(panel::panel.Open || outgoing->Count!=before+(jump=="cancel"?0:1))
   throw std::runtime_error("Unexpected jump command count");
  queued=true;stage=0;return;
 }
 if(queued&&!arrived && jump=="hero" && stage==3){
  if(updates%10)return;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* ship=static_cast<GameObjectClass*>(leaf::Cached_List_Element_At_Entry(registry,i));
   if(!ship || ship->Type!=lost_hero || (ship->Flags3A0&2))continue;
   auto* planet=static_cast<GameObjectClass*>(planet_of(ship));
   if(!planet || ship->OwnerIndex!=commanded_owner || planet->OwnerIndex!=commanded_owner)
    throw std::runtime_error("Hero returned to wrong owner");
   stage=0;arrived=true;
   std::fprintf(stderr,"Fork jump hero returned planet=%s owner=%d update=%u\n",
      reinterpret_cast<game_stl::String*>(static_cast<char*>(planet->Type)+0xf8)->c_str(),commanded_owner,updates);
   std::fflush(stderr);return;
  }
  if(updates>1500)throw std::runtime_error("No hero returned");
  return;
 }
 if(queued&&!arrived&&(jump=="cancel"||jump=="disabled"||jump=="loss"||jump=="hero")){
  if(updates<start+30)return;
  for(auto id:units){
   auto* unit=collision::Find_Object_By_Id(registry,id);
   if(jump=="cancel" || jump=="disabled"){
    auto* planet=planet_of(unit);
    if(!planet||Read<unsigned>(planet,0x50)!=origin_id)throw std::runtime_error("Cancelled fleet moved");
   }else if(unit)throw std::runtime_error("Lost ship still registered");
  }
  if(jump=="hero"){stage=3;return;}
  arrived=true;std::fprintf(stderr,"Fork jump %s verified units=%zu\n",jump.c_str(),units.size());std::fflush(stderr);return;
 }
 if(queued&&!arrived){bool all=!units.empty(),away=false;for(auto id:units){auto* unit=collision::Find_Object_By_Id(registry,id);const bool alive=unit&&(Read<unsigned char>(unit,0x3a0)&2)==0;auto* planet=alive?planet_of(unit):nullptr;unsigned current=planet?Read<unsigned>(planet,0x50):0x3fffff;away|=alive&&current!=origin_id;all&=alive&&current==target_id&&Read<int>(unit,0x58)==commanded_owner;}
  if(away&&!departed){departed=true;std::fprintf(stderr,"Fork fleet drag departure verified: origin=%u destination=%u update=%u\n",origin_id,target_id,updates);std::fflush(stderr);}
  if(departed&&all){arrived=true;std::fprintf(stderr,"Fork fleet drag arrival verified: origin=%u destination=%u units=%llu queued_update=%u update=%u\n",origin_id,target_id,static_cast<unsigned long long>(units.size()),start,updates);std::fflush(stderr);}return;}
 auto move=[&](const float* point){auto packed=MAKELPARAM(static_cast<short>(point[0]),static_cast<short>(point[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,MK_LBUTTON,packed);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(packed));return packed;};
 if(stage){auto* bar=engine::ui::Peek_Command_Bar();if(updates==start+1){float halfway[2]{(drag_source[0]+drag_target[0])/2,(drag_source[1]+drag_target[1])/2};move(halfway);}
  if(updates==start+2)move(drag_target);
  if(!jump.empty() && updates>=start+3){
   auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
   auto target=move(drag_target);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,target);
   for(auto* e=outgoing->First;e;e=e->Next)
    if(e->Type==8 || e->Type==10)throw std::runtime_error("Fleet order issued before confirmation");
   if(jump=="disabled"){
    if(engine::hyper_jump::Enabled() || panel::panel.Open)throw std::runtime_error("Disabled drop offered a jump");
    queued=true;stage=0;return;
   }
   if(!panel::panel.Open)throw std::runtime_error("Planet drop did not stop for confirmation");
   target_ready_at=updates;stage=2;return;
  }
  if(updates>=start+3&&!target_ready_at){
   auto* rows=Read<Planet_Record*>(bar,0xde0);RECT client{};GetClientRect(Current().Window,&client);bool found=false;
   for(int i=0;i<Read<int>(bar,0xde8)&&!found;++i){
    if(!rows[i].Object||Read<unsigned>(rows[i].Object,0x50)!=target_id)continue;
    for(int slot=0;slot<3&&!found;++slot){
     if(empty_slot>=0&&(slot!=empty_slot||Read<void*>(&rows[i],8+8*slot)))continue;
     auto* widget=Read<void*>(&rows[i],0x20+8*slot);if(!widget||Read<int>(widget,0xa8)!=0x1f2)continue;
     // Native TH uses slot76 for present icons and slot77 for empty drop zones.
     for(unsigned bounds_slot:{76u,77u}){
      auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[bounds_slot](widget);
      float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};float x=0,y=0;
      if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))continue;
      float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
      if(updates==start+3||updates==start+15)std::fprintf(stderr,"Fork held destination slot: slot=%d bounds=%u x=%.1f y=%.1f hidden=%u hit=%u update=%u\n",slot,bounds_slot,pixel[0],pixel[1],unsigned(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))),unsigned(hit==widget),updates);
      if(hit!=widget)continue;drag_target[0]=pixel[0];drag_target[1]=pixel[1];move(drag_target);target_ready_at=updates;found=true;break;
     }
    }
   }
   std::fflush(stderr);if(!found&&updates>start+30)throw std::runtime_error("Held fleet never exposed a naturally pickable destination slot");return;
  }
  if(target_ready_at&&updates>=target_ready_at+2){auto target=move(drag_target);auto* outgoing=events::Outgoing_Field<events::Event_Queue>();int before=outgoing->Count;auto* selected=Read<void*>(bar,0x2160);auto* hovered=Read<void*>(bar,0x21a0);std::fprintf(stderr,"Fork fleet drag drop: selected_kind=%d hovered_kind=%d world_target=%u\n",selected?Read<int>(selected,0xa8):-1,hovered?Read<int>(hovered,0xa8):-1,Read<void*>(bar,0x2030)?Read<unsigned>(Read<void*>(bar,0x2030),0x50):0x3fffff);std::fflush(stderr);if(!hovered||Read<int>(hovered,0xa8)!=0x1f2)throw std::runtime_error("Held drag has no actual orbital drop widget");auto row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hovered),0);auto* drop_rows=Read<Planet_Record*>(bar,0xde0);if(row>=static_cast<unsigned>(Read<int>(bar,0xde8))||Read<unsigned>(drop_rows[row].Object,0x50)!=target_id)throw std::runtime_error("Actual orbital drop widget belongs to a different planet");
   if(engine::development::Environment("EAW_FORK_CORVETTE_SPLIT")=="1"){
    for(int slot=0;slot<3;++slot)if(Read<void*>(&drop_rows[row],0x20+8*slot)==hovered){
     auto* group=Read<void*>(&drop_rows[row],8+8*slot);
     std::fprintf(stderr,"Fork corvette hover: planet=%u slot=%d fleet=%u update=%u\n",
       target_id,slot,group?Read<unsigned>(group,0x50):0x3fffffu,updates);
    }
   }
   if(empty_slot>=0){
    if(empty_slot>=3||Read<void*>(&drop_rows[row],0x20+8*empty_slot)!=hovered||Read<void*>(&drop_rows[row],8+8*empty_slot))
     throw std::runtime_error("Requested orbital slot changed before drop");
    std::fprintf(stderr,"Fork fleet empty drop: planet=%u slot=%d update=%u\n",target_id,empty_slot,updates);
   }
   SendMessageA(Current().Window,WM_LBUTTONUP,0,target);
   for(auto* e=outgoing->First;e;e=e->Next){std::fprintf(stderr,"Fork fleet drag command: type=%d player=%d\n",e->Type,e->PlayerID);
    const bool trace_boarding=patrol_overview||engine::development::Environment("EAW_FORK_HOTH_PANEL")=="1"||
        engine::development::Environment("EAW_FORK_CORVETTE_SPLIT")=="1"||
        engine::development::Environment("EAW_FORK_OCCUPIED_BOARDING")=="1"||
      engine::development::Environment("EAW_FORK_EMPTY_BOARDING")=="1";
    if(e->Type==8&&trace_boarding){
     auto* order=static_cast<FleetManagementEventClass*>(e);
     std::fprintf(stderr,"Fork boarding slot: operation=%d planet=%d fleet=%d unit=%d player=%d slot=%d\n",
       order->Operation,order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,e->PlayerID,order->Unknown_0x5c);
    }
    if(e->Type==10&&trace_boarding){
     auto* order=static_cast<MoveThroughObjectsEventClass*>(e);
     for(auto id:order->Object_IDs)std::fprintf(stderr,"Fork boarding path: planet=%d raid=%d player=%d\n",id,order->Field_60,e->PlayerID);
    }
    if(engine::development::Environment("EAW_FORK_LAND_VICTORY_SAVE_LOAD")=="1"||engine::development::Environment("EAW_FORK_LAND_VICTORY_RESTORE")=="1"){
     if(e->Type==8){auto* order=static_cast<FleetManagementEventClass*>(e);std::fprintf(stderr,"Fork victory fleet order: operation=%d fleet=%d unit=%d planet=%d\n",order->Operation,order->Unknown_0x48,order->Unknown_0x4c,order->Unknown_0x50);}
     if(e->Type==10){auto* order=static_cast<MoveThroughObjectsEventClass*>(e);for(auto id:order->Object_IDs)std::fprintf(stderr,"Fork victory move order: object=%d target=%d\n",id,order->Field_60);}
    }
   }
   if(outgoing->Count<=before)throw std::runtime_error("Fleet UI drag produced no native outgoing command");queued=true;stage=0;std::fprintf(stderr,"Fork fleet drag queued: events_added=%d update=%u\n",outgoing->Count-before,updates);std::fflush(stderr);}return;}
 if(attempted)return;attempted=true;
 auto* bar=engine::ui::Peek_Command_Bar();auto* rows=Read<Planet_Record*>(bar,0xde0);int count=Read<int>(bar,0xde8);RECT client{};GetClientRect(Current().Window,&client);
 auto* camera=Read<void*>(bar,0xfc0);const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 void* source_widget=nullptr;void* fleet=nullptr;void* origin=nullptr;int source_slot=-1;float source_point[2]{};
 void* expected_origin=nullptr;if(expected){if(expected->empty())throw std::runtime_error("Restored fleet probe has no expected ships");expected_origin=planet_of(collision::Find_Object_By_Id(registry,expected->front()));if(!expected_origin)throw std::runtime_error("Restored ship has no current planet");}
 for(int i=0;i<count&&!fleet;++i)for(int slot=0;slot<3&&!fleet;++slot){if(expected_origin&&rows[i].Object!=expected_origin)continue;auto* candidate=Read<void*>(&rows[i],8+8*slot);auto* widget=Read<void*>(&rows[i],0x20+8*slot);if(!candidate||!widget||Read<int>(widget,0xa8)!=0x1f2||!Fleet_Slot_Contains(candidate,rows[i].Object,slot,requested_fleet))continue;
  if(Read<int>(candidate,0x58)!=local||Read<unsigned char>(candidate,0x336)==0xff||::gameobject::Fleet_Target(nullptr,candidate)||planet_of(candidate)!=rows[i].Object)continue;
  auto* contents=Read<void*>(candidate,0xc0);if(!contents||Read<int>(contents,0x18)<=0)continue;
  auto row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0),index=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),1);if(row!=static_cast<unsigned>(i)||index!=static_cast<unsigned>(slot))continue;
  auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};float x=0,y=0;if(!leaf::Project_World_Point_BW(camera,world,&x,&y,nullptr))continue;float point[2]{x*client.right,y*client.bottom};if(!std::isfinite(point[0])||!std::isfinite(point[1])||point[0]<2||point[1]<2||point[0]>=client.right-2||point[1]>=client.bottom-2)continue;
  void* hit=nullptr;bool blocked=leaf::Select_Mouse_Widget_XP(bar,point,&hit);std::fprintf(stderr,"Fork fleet drag candidate: fleet=%u planet=%u row=%llu slot=%llu x=%.1f y=%.1f hit=%u blocked=%u\n",Read<unsigned>(candidate,0x50),Read<unsigned>(rows[i].Object,0x50),row,index,point[0],point[1],unsigned(hit==widget),unsigned(blocked));std::fflush(stderr);if(hit!=widget)continue;
  fleet=candidate;origin=rows[i].Object;source_widget=widget;source_slot=slot;source_point[0]=point[0];source_point[1]=point[1];
 }
 if(!fleet){std::fprintf(stderr,"Fork fleet drag unavailable: no actual visible stationary local fleet widget\n");std::fflush(stderr);return;}
 // Jump probes need a pickable blocked world. All other probes require a validated route.
 void* destination=nullptr;float destination_point[2]{};auto* graph=engine::modes::Peek_Galactic_Pathfinder();auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 for(int i=0;i<count;++i){auto* planet=rows[i].Object;if(!planet||planet==origin||(owned_only&&Read<int>(planet,0x58)!=local)||(requested_destination!=0x3fffff&&Read<unsigned>(planet,0x50)!=requested_destination))continue;float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr))continue;float point[2]{x*client.right,y*client.bottom};if(!std::isfinite(point[0])||!std::isfinite(point[1])||point[0]<2||point[1]<2||point[0]>=client.right-2||point[1]>=client.bottom*7/10)continue;void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),point,&token)!=planet)continue;
  const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));Search_Request request{player,origin,planet,{1,1,1,1,1,1},{}};request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;request.Flags[1]=gate;request.Flags[2]=gate;game_stl::Vector<void*> path{};bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&path.Last[-1]==planet&&engine::modes::Validate_Galactic_Path(graph,&path);game_stl::Free_Storage(&path);
  if(jump.empty() ? !valid : (valid || (jump!="disabled" && !engine::hyper_jump::Eligible(fleet,origin,planet))))continue;
  destination=planet;destination_point[0]=point[0];destination_point[1]=point[1];break;
 }
 if(!destination){std::fprintf(stderr,"Fork fleet drag unavailable: no pickable validated destination\n");std::fflush(stderr);return;}
 // Fleet drops target the actual orbital slot beside the planet.
 bool target_widget_found=false;for(int i=0;i<count&&!target_widget_found;++i){if(rows[i].Object!=destination)continue;for(int slot=0;slot<3&&!target_widget_found;++slot){auto* widget=Read<void*>(&rows[i],0x20+8*slot);if(!widget||Read<int>(widget,0xa8)!=0x1f2)continue;auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};float x=0,y=0;if(!leaf::Project_World_Point_BW(camera,world,&x,&y,nullptr))continue;float point[2]{x*client.right,y*client.bottom};if(!std::isfinite(point[0])||!std::isfinite(point[1])||point[0]<2||point[1]<2||point[0]>=client.right-2||point[1]>=client.bottom-2)continue;void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,point,&hit);std::fprintf(stderr,"Fork fleet drag destination before hold: planet=%u slot=%d hit=%u\n",Read<unsigned>(destination,0x50),slot,unsigned(hit==widget));std::fflush(stderr);target_widget_found=true;}}
 if(!target_widget_found){std::fprintf(stderr,"Fork fleet drag unavailable: destination has no naturally hit orbital slot\n");std::fflush(stderr);return;}
 auto remember=[&](void* candidate){if(!candidate||Read<int>(candidate,0x58)!=local||Read<unsigned char>(candidate,0x336)==0xff||::gameobject::Fleet_Target(nullptr,candidate)||planet_of(candidate)!=origin)return;auto* contents=Read<void*>(candidate,0xc0);if(!contents)return;auto* members=Read<void**>(contents,0x10);for(int i=0;i<Read<int>(contents,0x18);++i){if(!members[i]||planet_of(members[i])!=origin)throw std::runtime_error("UI source group contains a member outside its actual origin");if(!Include_Fleet_Root_In_Probe(members[i],candidate))continue;units.push_back(Read<unsigned>(members[i],0x50));}};
 unsigned source_fleets=1;
 if(source_slot==0){Object_List group{};engine::modes::Install_Vector_Table(&group,engine::modes::Vector_Kind::Object_Pointers);auto release=[&](){if(group.Data){if(group.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,group.Data);else game_stl::Game_Delete(group.Data,0);}};try{leaf::Collect_Objects_By_Tag_BU(nullptr,origin,0,&group);source_fleets=group.Count;for(int i=0;i<group.Count;++i)remember(group.Data[i]);}catch(...){release();throw;}release();}else remember(fleet);
 std::sort(units.begin(),units.end());units.erase(std::unique(units.begin(),units.end()),units.end());if(units.empty())throw std::runtime_error("UI source group has no actual tracked ships");if(expected&&units!=*expected)throw std::runtime_error("Restored UI fleet group differs from saved ship identities");std::fprintf(stderr,"Fork fleet drag source group: fleets=%u original_units=%llu slot=%d\n",source_fleets,static_cast<unsigned long long>(units.size()),source_slot);std::fflush(stderr);
 commanded_owner=local;origin_id=Read<unsigned>(origin,0x50);target_id=Read<unsigned>(destination,0x50);start=updates;
 if(&state==&Initial_Fleet_Drag()&&Save_Pathfinder_Requested())
  split_save.AwayOwner=Read<int>(destination,0x58);

 std::fprintf(stderr,"Fork fleet drag request: fleet=%u origin=%u destination=%u update=%u application_active=%u\n",Read<unsigned>(fleet,0x50),origin_id,target_id,updates,unsigned(Current().Active));std::fflush(stderr);
 auto source=move(source_point);SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,source);
 if(Read<void*>(bar,0x2160)!=source_widget)throw std::runtime_error("Fleet button down did not publish the actual source widget");
 drag_source[0]=source_point[0];drag_source[1]=source_point[1];drag_target[0]=destination_point[0];drag_target[1]=destination_point[1];stage=1;
}
// The story opening has two occupied slots beside the orbital aggregate.
// Combine the two fleets, move the result into the vacated slot and fly it out.
// Exercise the normal close-up fleet grid. Reacquire both widget bindings
// and fleet rows after every simulation tick, including after a split.
struct Mission_Transfer {
    unsigned Home=0,Transport=0,Combined=0,Detached=0;
    bool Merged=false;
    unsigned Merge_From=0,Merge_Into=0;
    std::vector<unsigned> Retained,Other;
};
bool Probe_Unit_Transfer(unsigned updates,unsigned planet,unsigned fleet,const std::vector<unsigned>& pair,bool isolate=false,unsigned* detached=nullptr,bool hoth=false,bool survey=false,Mission_Transfer* mission=nullptr) {
    enum class Phase { Aim, Zoom, Pick, Hold, Drop, Check, Leave, Overview, WaitForLoad, Reselect, Done };
    static Phase phase=Phase::Aim;
    static unsigned start=updates,next=0,split=0,ship=0,other=0;
    static int source=-1,target=-1;
    static LPARAM focus=0,drop=0;
    // Optional FoC split-save follow-up. Exercise the pathfinder pad after
    // the original two ships have rejoined and before travelling together.
    static unsigned leader_pass=0,leader=0;
    const bool choosing=leader_pass==1||leader_pass==2;
    if(phase==Phase::Done)return true;
    if(phase==Phase::WaitForLoad){
        if(!split_save.Resume&&(!split_save.JoinBeforeLoad||split_save.Joined))return false;
        if(split_save.Resume&&Cross_Pathfinder_Requested())leader_pass=1;
        start=updates;phase=Phase::Reselect;
    }
    const bool before_load=split_save.JoinBeforeLoad&&!split_save.Joined;
    const bool cross=choosing&&Cross_Pathfinder_Requested();
    const bool frigate=survey&&!pair.empty();
    const char* trace=mission?"droid":frigate?"frigate":hoth?"hoth":detached?"corvette":isolate?"cruiser":before_load?"preload":"panel";
    if(updates-start>200)throw std::runtime_error("Fleet panel transfer timed out");
    if(updates<next)return false;
    auto* bar=engine::ui::Peek_Command_Bar();
    auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto* registry=Read<void*>(mode,0x18);
    auto* row=Read<Planet_Record*>(bar,0xdf0);
    auto id=[](void* obj){return obj?Read<unsigned>(obj,0x50):0x3fffffu;};
    auto get=[&](unsigned value){return collision::Find_Object_By_Id(registry,value);};
    auto move=[](LPARAM p,WPARAM keys){
        SendMessageA(Current().Window,WM_MOUSEMOVE,keys,p);
        leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p));
    };
    RECT area{};GetClientRect(Current().Window,&area);
    if(phase==Phase::Overview){
        if(camera->Mode==0){
            if(Split_Save_Requested()&&!split_save.InOverview){
                Observe_Split_Slots(bar,"opening",updates);
                split_save.InOverview=true;phase=Phase::WaitForLoad;return false;
            }
            if(before_load){
                split_save.Joined=true;
                phase=Phase::WaitForLoad;return false;
            }
            std::fprintf(stderr,"Fork panel overview: planet=%u update=%u\n",planet,updates);
            phase=Phase::Done;
        }
        return false;
    }
    // A defense result can close the selected planet panel.
    if((mission||(survey&&planet==24))&&phase==Phase::Aim&&Read<void*>(bar,0x2150)!=get(planet))
        phase=Phase::Reselect;
    if(phase==Phase::Reselect){
        auto* home=get(planet);float x=0,y=0;
        if(!home||camera->Mode||!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(home)+0x78,&x,&y,nullptr))return false;
        float pixel[]{x*area.right,y*area.bottom};void* token=nullptr;
        if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=home)return false;
        const auto pt=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
        move(pt,0);
        SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,pt);
        SendMessageA(Current().Window,WM_LBUTTONUP,0,pt);
        phase=Phase::Aim;next=updates+3;return false;
    }
    auto* home=get(planet);
    // A loaded overview may have no selected UI row until zoom completes.
    if(!home||Read<void*>(bar,0x2150)!=home||(!isolate&&(!row||row->Object!=home)))
        throw std::runtime_error("Lost selected planet during unit transfer");
    if(phase==Phase::Aim){
        float x=0,y=0;
        if(camera->Mode||!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(home)+0x78,&x,&y,nullptr))return false;
        float pixel[]{x*area.right,y*area.bottom};void* token=nullptr;
        if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=home)return false;
        focus=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
        if(split)Observe_Split_Slots(bar,before_load?"preload":"restored",updates);
        move(focus,0);phase=Phase::Zoom;next=isolate?updates+1:updates;return false;
    }
    if(phase==Phase::Zoom||phase==Phase::Leave){
        const bool entering=phase==Phase::Zoom;
        SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,static_cast<short>(entering?WHEEL_DELTA:-WHEEL_DELTA)),focus);
        next=updates+3;phase=entering?Phase::Pick:Phase::Overview;return false;
    }
    if(camera->Mode!=3||camera->Focus!=home||!row||row->Object!=home)return false;
    auto slot=[&](int k){return Read<void*>(row,8+k*8);};
    auto widget=[](int k){return engine::ui::Named_Binding(k);};
    auto root=[](void* w){return reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0));};
    const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
    auto roster=[&](void* group){
        if(!group||Read<void*>(group,0x2b0)!=row->Object||Read<int>(group,0x58)!=owner||
           ::gameobject::Fleet_Target(nullptr,group)||get(id(group))!=group)
            throw std::runtime_error("Invalid fleet in transfer panel");
        auto* data=Read<void*>(group,0xc0);
        std::vector<unsigned> ids;
        if(!data||Read<int>(data,0x18)<1)throw std::runtime_error("Empty panel fleet");
        for(int i=0;i<Read<int>(data,0x18);++i){
            auto* unit=Read<void**>(data,0x10)[i];
            if(!unit||Read<void*>(unit,0x2b0)!=group||Read<int>(unit,0x58)!=owner||
               (Read<unsigned>(unit,0x3a0)&2)||get(id(unit))!=unit)
                throw std::runtime_error("Invalid unit in transfer panel");
            ids.push_back(id(unit));
        }
        std::sort(ids.begin(),ids.end());return ids;
    };
    if(phase==Phase::Check){
        if(cross){
            auto* pad=widget(engine::ui::Contained_Widget_Bases[2]-1);
            if(!pad||root(pad)!=get(leader)||!Cross_Pathfinder_State(registry,leader))return false;
            if(id(slot(2))!=fleet)throw std::runtime_error("Cross-pane receiving fleet changed");
            if(leader_pass==1){
                if(id(slot(1))!=split||roster(slot(1))!=std::vector<unsigned>{ship}||
                   roster(slot(2))!=std::vector<unsigned>{other})
                    throw std::runtime_error("First leader changed the split");
            }else{
                if(slot(1)||get(split))return false;
                if(roster(slot(2))!=pair)throw std::runtime_error("Cross-pane rejoin lost a member");
                std::fprintf(stderr,"Fork panel rejoin: planet=%u fleet=%u retained=%u from=%u moved=%u owner=%d update=%u\n",
                             planet,fleet,other,split,ship,owner,updates);
            }
            std::fprintf(stderr,"Fork cross verified: pass=%u fleet=%u leader=%u pad=%d special=%d update=%u\n",
                         leader_pass,fleet,leader,target,*engine::config::Game_Constants_Field<int,0x120b0>(),updates);
            std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
            phase=++leader_pass==3?Phase::Leave:Phase::Pick;next=updates+3;return false;
        }
        if(choosing){
            auto* pad=widget(engine::ui::Contained_Widget_Bases[2]-1);
            if(!pad||!get(leader)||slot(1)||id(slot(2))!=fleet||roster(slot(2))!=pair)
                throw std::runtime_error("Pathfinder changed the fleet");
            const int special=*engine::config::Game_Constants_Field<int,0x120b0>();
            for(auto member:pair){
                auto* unit=static_cast<GameObjectClass*>(get(member));
                const auto* gui=unit?unit->GUIData:nullptr;
                if(!gui||(gui->Field_08==special)!=(member==leader)||
                   bool(gui->Bytes_30[2])!=(member==leader)||root(pad)!=get(leader))return false;
            }
            std::fprintf(stderr,"Fork pathfinder verified: pass=%u fleet=%u ship=%u pad=%d special=%d update=%u\n",
                         leader_pass,fleet,leader,target,special,updates);
            engine::graphics::Request_Development_Stage_Capture();
            phase=++leader_pass==3?Phase::Leave:Phase::Pick;next=updates+3;return false;
        }
        if(mission){
            if(!slot(1))return false;
            if(id(slot(0))!=mission->Combined||roster(slot(0))!=mission->Retained||roster(slot(2))!=mission->Other||
               roster(slot(1))!=pair||id(slot(1))==mission->Combined)
                throw std::runtime_error("Droid transfer changed the wrong fleet");
            mission->Detached=id(slot(1));
            std::fprintf(stderr,"Fork droid detached: planet=%u prior=%u fleet=%u ship=%u retained=%zu other=%zu update=%u\n",
                         planet,mission->Combined,mission->Detached,ship,mission->Retained.size(),mission->Other.size(),updates);
            phase=Phase::Leave;next=updates+3;return false;
        }
        if(frigate){
            if(!slot(1))return false;
            if(id(slot(0))!=fleet||slot(2)||roster(slot(0))!=std::vector<unsigned>{66,73,80,272,651,653,41106}||
               roster(slot(1))!=pair||id(slot(1))==fleet)
                throw std::runtime_error("Frigate split changed the remaining ships");
            std::fprintf(stderr,"Fork frigate split: planet=%u retained=%u fleet=%u ship=%u update=%u\n",
                planet,fleet,id(slot(1)),ship,updates);
            std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
            phase=Phase::Leave;next=updates+4;return false;
        }
        if(hoth){
            if(id(slot(0))!=295||id(slot(1))!=271||id(slot(2))!=791||
               roster(slot(0))!=std::vector<unsigned>{279,286,291,296,298,787,831}||
               roster(slot(1))!=std::vector<unsigned>{272,651}||roster(slot(2))!=std::vector<unsigned>{788})
                throw std::runtime_error("Hoth transfer changed unrelated units");
            std::fprintf(stderr,"Fork hoth joined: fleet=271 ship=651 squadron=272 update=%u\n",updates);
            std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
            phase=Phase::Leave;next=updates+4;return false;
        }
        if(isolate){
            if(!slot(1))return false;
            if(detached){
                std::vector<unsigned> retained{66,73,other,653};
                std::sort(retained.begin(),retained.end());
                if(id(slot(0))!=fleet||roster(slot(0))!=retained||roster(slot(1))!=std::vector<unsigned>{ship})
                    throw std::runtime_error("Corvette split displaced a ship or squadron");
                *detached=ship;
                std::fprintf(stderr,"Fork corvette split: planet=%u retained=%u other=%u fleet=%u ship=%u update=%u\n",
                    planet,fleet,other,id(slot(1)),ship,updates);
                std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
                phase=Phase::Leave;next=updates+3;return false;
            }
            if(roster(slot(1))!=pair||id(slot(0))!=780||roster(slot(0))!=std::vector<unsigned>{77,96,115,134})
                throw std::runtime_error("Moving the cruiser changed the transport fleet");
            split=id(slot(1));
            if(split==fleet||get(fleet))throw std::runtime_error("Empty source fleet survived cruiser split");
            std::fprintf(stderr,"Fork cruiser split: planet=%u prior=%u fleet=%u ship=%u retained=780 update=%u\n",planet,fleet,split,ship,updates);
            std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
            phase=Phase::Leave;next=updates+3;return false;
        }
        if(id(slot(2))!=fleet||bool(slot(1))==bool(split))return false;
        if(!split){
            if(roster(slot(2))!=std::vector<unsigned>{other}||roster(slot(1))!=std::vector<unsigned>{ship})
                throw std::runtime_error("Fleet split changed the wrong members");
            split=id(slot(1));
            std::fprintf(stderr,"Fork panel split: planet=%u fleet=%u retained=%u new=%u moved=%u owner=%d update=%u\n",planet,fleet,other,split,ship,owner,updates);
            if(Split_Save_Requested()){
                split_save={planet,fleet,other,split,ship};
                phase=Phase::Leave;
            }else phase=Phase::Pick;
        }else{
            if(roster(slot(2))!=pair)throw std::runtime_error("Rejoining ship did not restore both members");
            std::fprintf(stderr,"Fork %s rejoin: planet=%u fleet=%u retained=%u from=%u moved=%u owner=%d update=%u\n",trace,planet,fleet,other,split,ship,owner,updates);
            const bool save_leader=Save_Pathfinder_Requested();
            if(save_leader)split_save={planet,fleet,other,split,ship};
            if((save_leader&&engine::development::Environment("EAW_FORK_RESTORE_EXISTING")!="1")||
               (!before_load&&Split_Save_Requested()&&engine::development::Background()&&
                engine::development::Environment("EAW_FORK_PATHFINDER")=="1")){
                leader_pass=1;
                phase=Phase::Pick;
            }else phase=Phase::Leave;
        }
        std::fflush(stderr);next=updates+3;return false;
    }
    auto pick=[&](void* w,LPARAM& point){
        if(!w||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w)))return false;
        for(unsigned index:{76u,77u}){
            auto* b=(*reinterpret_cast<void*(***)(void*)>(w))[index](w);
            float world[]{Read<float>(b,8),Read<float>(b,12),Read<float>(b,16)},x=0,y=0;
            if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))continue;
            float pixel[]{x*area.right,y*area.bottom};void* hit=nullptr;
            if(!(pixel[0]>1&&pixel[0]<area.right-1&&pixel[1]>1&&pixel[1]<area.bottom-1))continue;
            leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
            if(hit!=w)continue;
            point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));return true;
        }
        return false;
    };
    const int from=engine::ui::Contained_Widget_Bases[isolate?0:split?1:2],to=engine::ui::Contained_Widget_Bases[split?2:1];
    LPARAM point=0;
    if((hoth||survey)&&phase==Phase::Pick){
        const auto label=survey?(planet==5?"escort":planet==24?"replacement":planet==13?"patrol":"frigate"):"hoth";
        static unsigned opened=updates;
        static bool observed=false;
        if(observed)return false;
        if(updates<opened+12)return false;
        auto* data=Read<void*>(home,0xb8);
        const int groups=Read<int>(data,0xd0);
        std::fprintf(stderr,"Fork %s orbit: groups=%d update=%u\n",label,groups,updates);
        for(int i=0;i<groups;++i){
            auto* group=Read<void**>(data,0xc8)[i];
            // Coruscant may have a visiting shuttle. Do not include it in the player's fleet.
            if(survey&&planet==5&&group&&Read<int>(group,0x58)!=owner)continue;
            for(auto member:roster(group))
                std::fprintf(stderr,"Fork %s member: fleet=%u unit=%u\n",label,id(group),member);
        }
        for(int col=0;col<3;++col){
            const int base=engine::ui::Contained_Widget_Bases[col];
            std::fprintf(stderr,"Fork %s column: index=%d fleet=%u\n",label,col,id(slot(col)));
            for(int i=base;i<base+Owned_Named_Category_Count(base);++i){
                auto* w=widget(i);
                if(!w||!root(w)||!pick(w,point))continue;
                std::fprintf(stderr,"Fork %s icon: column=%d widget=%d unit=%u x=%u y=%u\n",label,
                    col,i,id(root(w)),unsigned(LOWORD(point)),unsigned(HIWORD(point)));
            }
        }
        std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
        if(survey&&!frigate){
            std::fprintf(stderr,"Fork %s inspected: planet=%u update=%u\n",label,planet,updates);
            std::fflush(stderr);phase=Phase::Leave;next=updates+5;return false;
        }
        if(frigate){
            auto expected=std::vector<unsigned>{66,73,80,272,651,653,41106,pair.front()};
            std::sort(expected.begin(),expected.end());
            if(groups!=1||id(slot(0))!=fleet||slot(1)||slot(2)||roster(slot(0))!=expected)
                throw std::runtime_error("Bespin did not consolidate the four fleets");
        }else if(groups!=3||id(slot(0))!=295||id(slot(1))!=271||id(slot(2))!=791||
           roster(slot(0))!=std::vector<unsigned>{279,286,291,296,298,651,787,831}||
           roster(slot(1))!=std::vector<unsigned>{272}||roster(slot(2))!=std::vector<unsigned>{788})
            throw std::runtime_error("Unexpected Hoth consolidation");
        observed=true;
    }
    if(cross&&phase==Phase::Pick){
        const int first=engine::ui::Contained_Widget_Bases[leader_pass==1?2:1];
        const unsigned wanted=leader_pass==1?other:ship;
        if(id(slot(2))!=fleet||id(slot(1))!=split||roster(slot(1))!=std::vector<unsigned>{ship}||
           roster(slot(2))!=std::vector<unsigned>{other})
            throw std::runtime_error("Unexpected split before pathfinder selection");
        for(int k=first;k<first+Owned_Named_Category_Count(first);++k){
            auto* w=widget(k);
            if(!w||root(w)!=get(wanted)||!pick(w,point))continue;
            source=k;leader=wanted;
            std::fprintf(stderr,"Fork %s pick: index=%d ship=%u fleet=%u update=%u\n",
                         leader_pass==1?"cross":"panel",source,leader,leader_pass==1?fleet:split,updates);
            move(point,0);SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
            move(MAKELPARAM(LOWORD(point)+30,HIWORD(point)+24),MK_LBUTTON);
            phase=Phase::Hold;next=updates+3;return false;
        }
        return false;
    }
    if(choosing&&phase==Phase::Pick){
        const int first=engine::ui::Contained_Widget_Bases[2];
        const unsigned wanted=leader_pass==1?ship:other;
        if(slot(1)||id(slot(2))!=fleet||roster(slot(2))!=pair)
            throw std::runtime_error("Unexpected pathfinder roster");
        for(int k=first;k<first+Owned_Named_Category_Count(first);++k){
            auto* w=widget(k);
            if(!w||root(w)!=get(wanted)||!pick(w,point))continue;
            source=k;leader=wanted;
            std::fprintf(stderr,"Fork pathfinder pick: pass=%u ship=%u source=%d update=%u\n",leader_pass,leader,k,updates);
            move(point,0);SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
            move(MAKELPARAM(LOWORD(point)+30,HIWORD(point)+24),MK_LBUTTON);
            phase=Phase::Hold;next=updates+3;return false;
        }
        return false;
    }
    if(phase==Phase::Pick){
        for(int i=from;i<from+Owned_Named_Category_Count(from);++i){
            auto* w=widget(i);
            if(!w||!root(w)||!pick(w,point))continue;
            auto* unit=root(w);
            if(split?unit!=get(ship):(unit!=get(pair.front())&&unit!=get(pair.back())))continue;
            if(mission){
                if(slot(1)||!slot(0)||!slot(2)||Read<void*>(unit,0x2b0)!=slot(0))
                    throw std::runtime_error("Droid carrier is not in the orbital group");
                mission->Combined=id(slot(0));
                mission->Other=roster(slot(2));
                auto& retained=mission->Retained;
                retained=roster(slot(0));
                auto it=std::find(retained.begin(),retained.end(),mission->Transport);
                if(it==retained.end()||retained.size()<2)throw std::runtime_error("No grouped droid transport");
                retained.erase(it);
            }else if(frigate){
                if(Read<void*>(unit,0x2b0)!=slot(0)||Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=158889090u)
                    throw std::runtime_error("Unexpected frigate selection");
            }else if(hoth){
                if(Read<void*>(unit,0x2b0)!=slot(0))throw std::runtime_error("Wrong Hoth stack");
            }else if(detached){
                auto* group=slot(0);
                if(!group||id(group)!=fleet||slot(1)||slot(2)||Read<void*>(unit,0x2b0)!=group||
                   roster(group)!=std::vector<unsigned>{66,73,80,651,653})
                    throw std::runtime_error("Unexpected Bespin fleet before split");
                engine::graphics::Request_Development_Stage_Capture();
            }else if(isolate){
                // Opening the panel issues a native merge for friendly tag-zero
                // fleets. Require the actual merged group before taking one ship.
                auto* group=slot(0);
                std::vector<unsigned> expected{77,96,115,134,pair.front()};
                std::sort(expected.begin(),expected.end());
                if(id(group)!=780||Read<void*>(unit,0x2b0)!=group||get(fleet)||roster(group)!=expected)
                    throw std::runtime_error("Fleet panel did not merge the cruiser and transports");
                std::fprintf(stderr,"Fork cruiser combined: retired=%u fleet=780 members=5 ship=%u update=%u\n",
                    fleet,pair.front(),updates);
                engine::graphics::Request_Development_Stage_Capture();
            }else if(Read<void*>(unit,0x2b0)!=slot(split?1:2))continue;
            source=i;ship=id(unit);other=ship==pair.front()?pair.back():pair.front();
            std::fprintf(stderr,"Fork %s pick: index=%d ship=%u fleet=%u update=%u\n",trace,source,ship,id(Read<void*>(unit,0x2b0)),updates);
            std::fflush(stderr);
            move(point,0);SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
            move(MAKELPARAM(LOWORD(point)+30,HIWORD(point)+24),MK_LBUTTON);
            phase=Phase::Hold;next=updates+3;return false;
        }
        return false;
    }
    const int header=split?0x76:0x75;
    // Empty slots have no icon transform. Project a point halfway
    // between the two populated columns and require a real panel hit.
    auto destination=[&](){
        if(choosing){
            const int pad=engine::ui::Contained_Widget_Bases[2]-1;
            return pick(widget(pad),point)?pad:-1;
        }
        if(split){
            for(int i=to;i<to+Owned_Named_Category_Count(to);++i){
                auto* w=widget(i);
                if(w&&root(w)==get(other)&&pick(w,point))return i;
            }
            return -1;
        }
        if(hoth){
            for(int i=to;i<to+Owned_Named_Category_Count(to);++i){
                auto* w=widget(i);
                if(w&&root(w)==get(272)&&pick(w,point))return i;
            }
            return -1;
        }
        if(isolate){
            if(slot(1))throw std::runtime_error("Expected empty second fleet column");
            // Both other columns are empty. Locate a genuine drop zone
            // using the same hit test as the pointer, without an icon.
            for(int y=area.bottom/8;y<area.bottom/2;y+=16){
                for(int x=area.right/3;x<area.right*2/3;x+=16){
                    float pixel[]{float(x),float(y)};void* hit=nullptr;
                    leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
                    if(!hit)continue;
                    const int k=Read<int>(hit,0xa8);
                    if((k!=header&&(k<to||k>=to+Owned_Named_Category_Count(to)))||hit!=widget(k))continue;
                    point=MAKELPARAM(x,y);return k;
                }
            }
            return -1;
        }
        LPARAM left=0,right=0;
        if(!pick(widget(engine::ui::Contained_Widget_Bases[0]),left)||!pick(widget(source),right))return -1;
        float x=(LOWORD(left)+LOWORD(right))*0.5f,y=HIWORD(right);
        for(int dy:{0,36,72,108,144,-32}){
            float pixel[]{x,y+dy*area.bottom/720.f};void* hit=nullptr;
            leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
            const int k=hit?Read<int>(hit,0xa8):-1;
            std::fprintf(stderr,"Fork grid: x=%.1f y=%.1f kind=%d\n",pixel[0],pixel[1],k);
            if((k!=header&&(k<to||k>=to+Owned_Named_Category_Count(to)))||hit!=widget(k))continue;
            point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));return k;
        }
        return -1;
    };
    int i=target;
    if(phase==Phase::Hold)i=destination();
    else{
        // The source icon may be hidden while hovering an empty cell.
        // Confirm the original drop point still resolves to that cell.
        point=drop;
        float pixel[]{float(LOWORD(drop)),float(HIWORD(drop))};void* hit=nullptr;
        leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
        if(hit!=widget(target)){
            std::fprintf(stderr,"Fork grid changed: target=%d hit=%d\n",target,hit?Read<int>(hit,0xa8):-1);
            throw std::runtime_error("Panel target changed under the pointer");
        }
    }
    if(i>=0){
        auto* w=widget(i);
        move(point,MK_LBUTTON);
        if(phase==Phase::Hold){
            drop=point;target=i;phase=Phase::Drop;next=updates+2;return false;
        }
        auto* held=Read<void*>(bar,0x2160);auto* hover=Read<void*>(bar,0x21a0);
        std::fprintf(stderr,"Fork %s drop: source=%d target=%d held=%d hover=%d update=%u\n",cross?(leader_pass==1?"cross":"panel"):choosing?"pathfinder":trace,source,target,held?Read<int>(held,0xa8):-1,hover?Read<int>(hover,0xa8):-1,updates);
        std::fflush(stderr);
        if(held!=widget(source)||hover!=w||root(held)!=get(choosing?leader:ship))
            throw std::runtime_error("Lost unit drag or panel target");
        if(cross){
            auto* previous=root(w);
            if(previous!=(leader_pass==1?nullptr:get(other))||
               (leader_pass==2&&!Cross_Pathfinder_State(registry,other)))
                throw std::runtime_error("Unexpected leader occupying destination pad");
            std::fprintf(stderr,"Fork cross pad: pass=%u occupant=%u update=%u\n",leader_pass,id(previous),updates);
            std::fflush(stderr);
        }
        auto* queue=events::Outgoing_Field<events::Event_Queue>();
        const int before=queue->Count;
        SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
        if(cross){
            // Observe only this drop's events. The occupied pad must clear
            // before detach/attach and set the new leader last.
            const int special=*engine::config::Game_Constants_Field<int,0x120b0>();
            int seen=0,offset=0;
            for(auto* e=queue->First;e;e=e->Next){
                if(offset++<before)continue;
                if(e->Type!=8&&e->Type!=SetGUIIndexEventClass::kEventType)continue;
                if(e->PlayerID!=owner)throw std::runtime_error("Wrong cross-pane event owner");
                if(leader_pass==2&&(seen==1||seen==2)){
                    if(e->Type!=8)throw std::runtime_error("Missing cross-pane transfer");
                    auto* order=static_cast<FleetManagementEventClass*>(e);
                    std::fprintf(stderr,"Fork panel order: action=%d planet=%d fleet=%d unit=%d slot=%d owner=%d update=%u\n",
                                 order->Operation,order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,order->Unknown_0x5c,e->PlayerID,updates);
                    if(order->Operation!=(seen==1?2:0)||unsigned(order->Unknown_0x50)!=planet||
                       unsigned(order->Unknown_0x48)!=(seen==1?split:fleet)||unsigned(order->Unknown_0x4c)!=ship||order->Unknown_0x5c)
                        throw std::runtime_error("Incorrect cross-pane fleet order");
                }else{
                    if(e->Type!=SetGUIIndexEventClass::kEventType)throw std::runtime_error("Unexpected cross-pane transfer");
                    auto* event=static_cast<SetGUIIndexEventClass*>(e);
                    const bool clearing=leader_pass==2&&!seen;
                    std::fprintf(stderr,"Fork cross event: pass=%u unit=%d index=%d owner=%d update=%u\n",
                                 leader_pass,event->Unknown_0x48,event->Unknown_0x4c,e->PlayerID,updates);
                    if(unsigned(event->Unknown_0x48)!=(clearing?other:leader)||event->Unknown_0x4c!=(clearing?-1:special))
                        throw std::runtime_error("Wrong cross-pane GUI order");
                }
                ++seen;
            }
            if(seen!=(leader_pass==1?1:4))throw std::runtime_error("Wrong cross-pane event count");
            phase=Phase::Check;next=updates+4;return false;
        }
        if(choosing){
            int events_seen=0,offset=0;
            const int special=*engine::config::Game_Constants_Field<int,0x120b0>();
            for(auto* e=queue->First;e;e=e->Next){
                if(offset++<before)continue;
                if(e->Type==8)throw std::runtime_error("Pathfinder queued a transfer");
                if(e->Type!=SetGUIIndexEventClass::kEventType)continue;
                auto* event=static_cast<SetGUIIndexEventClass*>(e);
                const bool clearing=leader_pass==2&&!events_seen;
                if(unsigned(event->Unknown_0x48)!=(clearing?ship:leader)||
                   event->Unknown_0x4c!=(clearing?-1:special))
                    throw std::runtime_error("Wrong pathfinder GUI index order");
                std::fprintf(stderr,"Fork pathfinder event: pass=%u unit=%d index=%d update=%u\n",
                             leader_pass,event->Unknown_0x48,event->Unknown_0x4c,updates);
                ++events_seen;
            }
            if(events_seen!=int(leader_pass))throw std::runtime_error("Missing pathfinder GUI event");
            phase=Phase::Check;next=updates+4;return false;
        }
        int count=0;
        for(auto* e=queue->First;e;e=e->Next)if(e->Type==8){
            auto* order=static_cast<FleetManagementEventClass*>(e);
            std::fprintf(stderr,"Fork %s order: action=%d planet=%d fleet=%d unit=%d slot=%d owner=%d update=%u\n",trace,
                order->Operation,order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,order->Unknown_0x5c,e->PlayerID,updates);
            const auto removal=mission?mission->Combined:(detached||hoth||frigate)?fleet:isolate?780u:split?split:fleet;
            const auto addition=hoth?271u:split?fleet:0x3fffffu;
            if(e->PlayerID!=owner||order->Operation!=(count?0:2)||unsigned(order->Unknown_0x50)!=planet||
               unsigned(order->Unknown_0x4c)!=ship||unsigned(order->Unknown_0x48)!=(count?addition:removal)||
               order->Unknown_0x5c!=(count&&!split&&!hoth?1:0))
                throw std::runtime_error("Incorrect panel fleet order");
            ++count;
        }
        if(queue->Count<before+2||count!=2)throw std::runtime_error("Missing removal or addition order");
        phase=Phase::Check;next=updates+4;return false;
    }
    return false;
}

// The Tatooine survey ends with a three-squadron fleet in slot zero
// and the returning campaign fleet in slot one. Keep the receiving fleet.
struct Escort_Merge {
    unsigned Fleet=0,Ship=0;
    int Source=-1,Target=-1;
    bool Complete=false;
};
void Probe_Fleet_Merge(unsigned updates,bool* wing_merged=nullptr,Mission_Transfer* mission=nullptr,Escort_Merge* escort=nullptr) {
    enum class Step { Pick, Hold, Drop, Wait, Done };
    static Step step=Step::Pick;
    static unsigned started=0,changed=0,planet=0,moving=0,receiving=0;
    static bool relocate=false;
    int source=mission?1:wing_merged?0:relocate?1:2,target=(mission||relocate)?2:1;
    if(escort&&(mission||wing_merged||relocate||escort->Complete||step==Step::Done))
        throw std::runtime_error("Conflicting fleet merge probes");
    static std::vector<unsigned> expected;
    if(step==Step::Done){
        if(!Probe_Unit_Transfer(updates,planet,receiving,expected))return;
        Run_Fleet_Drag(updates,Initial_Fleet_Drag(),&expected,0x3fffff,receiving);
        return;
    }
    if(!started)started=updates;
    if(mission)planet=mission->Home;
    if(updates-started>120)throw std::runtime_error("Fleet slot transfer or merge did not complete");
    if(updates<changed)return;
    auto* bar=engine::ui::Peek_Command_Bar();
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto* registry=Read<void*>(mode,0x18);
    const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
    auto* rows=Read<Planet_Record*>(bar,0xde0);
    auto* selected=Read<void*>(bar,0x2150);
    Planet_Record* row=nullptr;
    for(int i=0;i<Read<int>(bar,0xde8);++i) {
        if(rows[i].Object && (planet ? Read<unsigned>(rows[i].Object,0x50)==planet : rows[i].Object==selected)) {
            row=&rows[i];break;
        }
    }
    if(!row)return;
    // Exercise the actual faction badge picker and mouse-help path before
    // grabbing the orbital slot. Reacquire the row and control each update.
    static int badge=-1;
    static bool hovered=false;
    if(!mission&&!wing_merged&&!escort&&!hovered) {
        for(int field:{0x100,0x108,0x110,0xf0}) {
            if(badge!=-1 && badge!=field)continue;
            auto* control=Read<void*>(row,field);
            if(!control || Read<int>(control,0xa8)!=0x1fd)continue;
            if(badge==field) {
                if(Read<void*>(bar,0x2138)!=control || !Read<unsigned char>(bar,0x20))return;
                auto** icons=Read<void**>(bar,0x10);
                // Build_Popup_Frame_ZA appends the background and frame
                // after the ship icons. Verify both decorations by identity.
                const int count=Read<int>(bar,0x18)-2;
                if(!icons||count<=0||!icons[count]||!icons[count+1]||
                   icons[count]!=Read<void*>(bar,0x30)||icons[count+1]!=Read<void*>(bar,0x38))
                    throw std::runtime_error("Fleet badge did not create a complete help popup");
                for(int i=0;i<count;++i) {
                    auto* item=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(icons[i]),0));
                    if(!item || collision::Find_Object_By_Id(registry,Read<unsigned>(item,0x50))!=item)
                        throw std::runtime_error("Fleet badge has no live ship");
                    std::fprintf(stderr,"Fork fleet help member: id=%u owner=%d\n",Read<unsigned>(item,0x50),Read<int>(item,0x58));
                }
                std::fprintf(stderr,"Fork fleet help complete: planet=%u icons=%d control=509 picker=1 frame=1 update=%u\n",
                             Read<unsigned>(row->Object,0x50),count,updates);
                std::fflush(stderr);
                hovered=true;
                return;
            }
            auto* rect=(*reinterpret_cast<void*(***)(void*)>(control))[76](control);
            float world[]{Read<float>(rect,8),Read<float>(rect,12),Read<float>(rect,16)};
            float x=0,y=0;
            if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))continue;
            RECT bounds{};GetClientRect(Current().Window,&bounds);
            float pixel[]{x*bounds.right,y*bounds.bottom};
            if(!(pixel[0]>2 && pixel[0]<bounds.right-2 && pixel[1]>2 && pixel[1]<bounds.bottom-2))continue;
            void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
            if(hit!=control)continue;
            const auto point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
            badge=field;
            std::fprintf(stderr,"Fork fleet help hover: field=%x x=%.1f y=%.1f update=%u\n",field,pixel[0],pixel[1],updates);
            std::fflush(stderr);
            SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
            leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
            return;
        }
        return;
    }
    auto fleet=[&](int slot){return Read<void*>(row,8+8*slot);};
    auto id=[](void* object){return object?Read<unsigned>(object,0x50):0x3fffffu;};
    if(escort){
        if(owner!=1||id(row->Object)!=5||selected!=row->Object||!Current().Input_Enabled||
           engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
           engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)
            throw std::runtime_error("Escort merge needs Coruscant overview");
        // UI columns can change after load. Bind both visible groups by identity
        // before pressing, then retain their slot indices until the native drop.
        if(!moving){
            source=target=-1;
            for(int i=0;i<3;++i){
                if(id(fleet(i))==escort->Fleet)source=i;
                if(id(fleet(i))==780)target=i;
            }
            if(source<0||target<0||source==target)return;
            escort->Source=source;
            escort->Target=target;
            std::fprintf(stderr,"Fork escort slots: source=%d target=%d ship=%u update=%u\n",
                         source,target,escort->Ship,updates);
        }else{
            source=escort->Source;
            target=escort->Target;
        }
    }
    auto members=[&](void* group,std::vector<unsigned>& ids){
        if(!group || Read<int>(group,0x58)!=owner || Read<void*>(group,0x2b0)!=row->Object ||
           ::gameobject::Fleet_Target(nullptr,group))throw std::runtime_error("Expected a stationary local fleet");
        auto* data=Read<void*>(group,0xc0);
        if(!data || Read<int>(data,0x18)<=0)throw std::runtime_error("Empty fleet in occupied slot");
        auto** units=Read<void**>(data,0x10);
        if(!units)throw std::runtime_error("Missing occupied fleet member list");
        for(int i=0;i<Read<int>(data,0x18);++i){
            auto* unit=units[i];
            if(!unit || Read<void*>(unit,0x2b0)!=group || Read<int>(unit,0x58)!=owner ||
               (Read<unsigned char>(unit,0x3a0)&2) || collision::Find_Object_By_Id(registry,id(unit))!=unit)
                throw std::runtime_error("Invalid member in orbital group");
            ids.push_back(id(unit));
        }
    };
    if(step==Step::Wait){
        if(fleet(source) || id(fleet(target))!=receiving)return;
        std::vector<unsigned> actual;
        members(fleet(target),actual);
        std::sort(actual.begin(),actual.end());
        if(actual!=expected)throw std::runtime_error("Merged fleet changed ship identities");
        if(relocate){
            std::fprintf(stderr,"Fork fleet relocation complete: planet=%u fleet=%u slot=%d members=%zu update=%u\n",
                         planet,receiving,target,actual.size(),updates);
            std::fflush(stderr);step=Step::Done;return;
        }
        for(auto unit:actual)std::fprintf(stderr,"Fork merged ship: id=%u fleet=%u planet=%u owner=%d\n",unit,receiving,planet,owner);
        std::fprintf(stderr,"Fork fleet merge complete: planet=%u from=%u into=%u members=%zu update=%u\n",planet,moving,receiving,actual.size(),updates);
        std::fflush(stderr);
        if(escort){
            if(collision::Find_Object_By_Id(registry,moving))
                throw std::runtime_error("Merged escort group still registered");
            escort->Complete=true;step=Step::Done;return;
        }
        if(mission){
            mission->Merge_From=moving;
            mission->Merge_Into=receiving;
            mission->Merged=true;step=Step::Done;return;
        }
        if(wing_merged){*wing_merged=true;step=Step::Done;return;}
        relocate=true;step=Step::Pick;changed=updates+2;return;
    }
    if(!planet||(mission&&!moving)){
        if(!fleet(source)||!fleet(target))return;
        planet=id(row->Object);
        moving=id(fleet(source));receiving=id(fleet(target));
        std::fprintf(stderr,"Fork fleet merge start: planet=%u from=%u into=%u\n",planet,moving,receiving);
        std::fflush(stderr);
        if(moving==receiving)throw std::runtime_error("Fleet merge needs distinct groups");
        if(wing_merged&&(planet!=24||owner!=0||receiving!=295||fleet(2)))
            throw std::runtime_error("Unexpected Tatooine orbital slots");
        for(int slot:{source,target}){
            const auto before=expected.size();
            members(fleet(slot),expected);
            const auto size=escort?(slot==source?1u:5u):wing_merged?(slot==source?3u:5u):1u;
            if(escort&&slot==source&&(expected.size()!=1||expected.front()!=escort->Ship))
                throw std::runtime_error("Unexpected escort source member");
            if(!mission&&expected.size()!=before+size)throw std::runtime_error("Unexpected opening fleet size");
            for(auto i=before;i<expected.size();++i)
                std::fprintf(stderr,"Fork pre-merge ship: id=%u fleet=%u planet=%u owner=%d\n",expected[i],id(fleet(slot)),planet,owner);
        }
        std::sort(expected.begin(),expected.end());
        if(escort&&(moving!=escort->Fleet||receiving!=780||
           expected!=std::vector<unsigned>{77,96,115,134,139,escort->Ship}))
            throw std::runtime_error("Evacuation members changed before escort drag");
        if(std::adjacent_find(expected.begin(),expected.end())!=expected.end())
            throw std::runtime_error("Duplicate fleet member before merge");
    }
    auto widget=[&](int slot){return Read<void*>(row,0x20+8*slot);};
    auto point=[&](int slot,LPARAM& pixel){
        auto* icon=widget(slot);
        if(!icon || Read<int>(icon,0xa8)!=0x1f2)return false;
        RECT bounds{};GetClientRect(Current().Window,&bounds);
        // Empty orbital drop zones use different bounds than occupied icons.
        auto* pos=(*reinterpret_cast<void*(***)(void*)>(icon))[fleet(slot)?76:77](icon);
        float world[]{Read<float>(pos,8),Read<float>(pos,12),Read<float>(pos,16)};
        float x=0,y=0;
        if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return false;
        float p[]{x*bounds.right,y*bounds.bottom};
        if(!(p[0]>2 && p[0]<bounds.right-2 && p[1]>2 && p[1]<bounds.bottom-2))return false;
        void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,p,&hit);
        if(hit!=icon)return false;
        pixel=MAKELPARAM(static_cast<short>(p[0]),static_cast<short>(p[1]));return true;
    };
    auto move=[](LPARAM p,WPARAM buttons){
        SendMessageA(Current().Window,WM_MOUSEMOVE,buttons,p);
        leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p));
    };
    LPARAM pixel=0;
    if(step==Step::Pick){
        if(id(fleet(source))!=(relocate?receiving:moving) || !point(source,pixel))return;
        move(pixel,0);SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,pixel);
        if(Read<void*>(bar,0x2160)!=widget(source))throw std::runtime_error("Orbital slot selection failed");
        // Cross the native drag threshold before hovering the drop zone.
        move(MAKELPARAM(LOWORD(pixel)+36,HIWORD(pixel)+36),MK_LBUTTON);
        changed=updates+3;step=Step::Hold;return;
    }
    if(!point(target,pixel))return;
    move(pixel,MK_LBUTTON);
    if(step==Step::Hold){step=Step::Drop;changed=updates+2;return;}
    if(Read<void*>(bar,0x2160)!=widget(source)||Read<void*>(bar,0x21a0)!=widget(target))
        throw std::runtime_error("Fleet slot drag lost the intended widgets");
    auto* queue=events::Outgoing_Field<events::Event_Queue>();
    const int before=queue->Count;
    const unsigned from=id(fleet(source)),into=id(fleet(target));
    if(from!=(relocate?receiving:moving) || into!=(relocate?0x3fffffu:receiving))
        throw std::runtime_error("Fleet slots changed during drag");
    SendMessageA(Current().Window,WM_LBUTTONUP,0,pixel);
    int matches=0;
    for(auto* e=queue->First;e;e=e->Next)if(e->Type==8 && e->PlayerID==owner){
        auto* order=static_cast<FleetManagementEventClass*>(e);
        std::fprintf(stderr,"Fork fleet slot order: action=%d planet=%d fleet=%d unit=%d slot=%d update=%u\n",
                     order->Operation,order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,order->Unknown_0x5c,updates);
        if(order->Operation==3 && unsigned(order->Unknown_0x50)==planet && unsigned(order->Unknown_0x4c)==from &&
           unsigned(order->Unknown_0x48)==into && order->Unknown_0x5c==(relocate?target:0))++matches;
    }
    std::fflush(stderr);
    if(queue->Count<=before || matches!=1)throw std::runtime_error("Missing native fleet slot order");
    step=Step::Wait;changed=updates+4;return;
}
void Probe_Fleet_Drag(unsigned updates){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_DRAG_FLEET")=="1";
 if(!enabled||updates<320)return;
 if(Fleet_Merge_Requested()){Probe_Fleet_Merge(updates);return;}
 Run_Fleet_Drag(updates,Initial_Fleet_Drag());
}

}}

#include "game/ui/dialog_input_activity.hpp"
#include "game/ui/gui_manager_runtime.hpp"
namespace engine::application {
void Probe_Fork_Time_Controls(unsigned,unsigned);
void Probe_Fork_Planet_Zoom(unsigned,unsigned);
void Probe_Fork_Production(unsigned,unsigned);
void Probe_Fork_Captured_Production_Selection(unsigned,unsigned);
bool Fork_Captured_Production_Ready();
void Verify_Fork_Captured_Construction(void*,void*,void*,unsigned);
void Probe_Fork_Unit_Production(unsigned,unsigned);
void Probe_Fork_Ground_Transport(unsigned,unsigned);
void Probe_Fork_Ground_Reboard(unsigned,unsigned);
void Probe_Fork_Land_Retry(unsigned,unsigned);
void Probe_Fork_Campaign_Invasion(unsigned,unsigned);
namespace { void Observe_Invasion_Save(unsigned); }
void Probe_Fork_New_Unit_Travel(unsigned,unsigned);
void Probe_Fork_Conflict_Inventory(unsigned,unsigned);
void Probe_Fork_Conflict_Explore(unsigned,unsigned);
void Probe_Fork_Contested_Battle(unsigned,unsigned);
void Probe_Fork_Retreat_Campaign_Travel(void* mode,const char* phase,unsigned updates,unsigned renders,const unsigned* survivors,unsigned survivor_count,const unsigned* destroyed,unsigned destroyed_count){
 if(std::strcmp(phase,"RenderReturned"))return;
 struct State {unsigned Stage=0,Started=0,LastUpdate=0,LastTrace=0,Destination=0x3fffff,AtArrival=0;bool MovingSeen=false;std::vector<unsigned> Survivors,Destroyed;Fleet_Drag_Probe Journey;};static State s;
 if(s.Stage==3||updates==s.LastUpdate)return;s.LastUpdate=updates;
 if(!s.Started){if(!survivors||!survivor_count||survivor_count+destroyed_count>128)throw std::runtime_error("Invalid survivor travel cohort");s.Started=updates;s.Survivors.assign(survivors,survivors+survivor_count);s.Destroyed.assign(destroyed,destroyed+destroyed_count);std::sort(s.Survivors.begin(),s.Survivors.end());std::sort(s.Destroyed.begin(),s.Destroyed.end());}
 // Restored games can take thousands of ticks to cross a long lane.
 // Give time only for observed progress, with a hard limit across both trips.
 static const bool restored=engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 static unsigned last_progress=s.Started,leg=0x3fffff;
 static float best_distance=0;
 if(updates-s.Started>(restored?6000u:900u))
  throw std::runtime_error("Retreat survivor evacuation and onward travel exceeded the total update limit");
 if(restored&&updates-last_progress>900)
  throw std::runtime_error("Retreat survivor travel made no progress for 900 updates");
 std::vector<unsigned> current(survivors,survivors+survivor_count);std::sort(current.begin(),current.end());std::vector<unsigned> losses(destroyed,destroyed+destroyed_count);std::sort(losses.begin(),losses.end());if(current!=s.Survivors||losses!=s.Destroyed)throw std::runtime_error("Retreat travel cohort changed after native cleanup");
 auto* registry=Read<void*>(mode,0x18);auto* bar=engine::ui::Peek_Command_Bar();if(!bar||*engine::modes::Manager_Field<int,0x2c>()||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||!Current().Input_Enabled)return;
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());auto* first=collision::Find_Object_By_Id(registry,s.Survivors.front());auto* fleet=first?Read<void*>(first,0x2b0):nullptr;
 if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||Read<int>(fleet,0x58)!=local||collision::Find_Object_By_Id(registry,Read<unsigned>(fleet,0x50))!=fleet)throw std::runtime_error("Survivors lack their actual live local fleet");
 for(auto id:s.Survivors){auto* unit=collision::Find_Object_By_Id(registry,id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=local||Read<void*>(unit,0x2b0)!=fleet)throw std::runtime_error("Original survivor left its actual fleet");}
 for(auto id:s.Destroyed){auto* unit=collision::Find_Object_By_Id(registry,id);if(unit&&!(Read<unsigned char>(unit,0x3a0)&2))throw std::runtime_error("Retreat casualty resurrected during travel");}
 auto* target=::gameobject::Fleet_Target(nullptr,fleet);auto* origin=Read<void*>(fleet,0x2b0);
 if(updates>=s.LastTrace+60){
  if(target){
   const auto* travel=Read<void*>(fleet,0xa8);
   const auto* data=Read<void*>(fleet,0xc0);
   if(travel&&data){
    const auto destination=Read<unsigned>(target,0x50);
    const float dx=Read<float>(fleet,0x78)-Read<float>(travel,8);
    const float dy=Read<float>(fleet,0x7c)-Read<float>(travel,12);
    const float dz=Read<float>(fleet,0x80)-Read<float>(travel,16);
    const float distance=std::sqrt(dx*dx+dy*dy+dz*dz);
    if(!std::isfinite(distance))throw std::runtime_error("Retreat course is not finite");
    if(leg!=destination||distance<best_distance){
     leg=destination;best_distance=distance;last_progress=updates;
    }
    std::fprintf(stderr,"Fork evacuation course: update=%u mode_frame=%u speed=%.6g position=%.6g,%.6g,%.6g destination=%.6g,%.6g,%.6g velocity=%.6g,%.6g,%.6g rotation=%.6g,%.6g,%.6g heading=%.6g,%.6g,%.6g path_index=%u\n",
        updates,Read<unsigned>(mode,0x10),Read<float>(data,0x68),Read<float>(fleet,0x78),Read<float>(fleet,0x7c),Read<float>(fleet,0x80),
        Read<float>(travel,8),Read<float>(travel,12),Read<float>(travel,16),
        Read<float>(travel,0x14),Read<float>(travel,0x18),Read<float>(travel,0x1c),
        Read<float>(fleet,0x84),Read<float>(fleet,0x88),Read<float>(fleet,0x8c),
        Read<float>(travel,0x38),Read<float>(travel,0x3c),Read<float>(travel,0x40),Read<unsigned>(travel,0x80));
   }
  }
  s.LastTrace=updates;std::fprintf(stderr,"Fork retreat survivor fleet state: phase=%u fleet=%u parent=%u target=%u survivors=%llu casualties=%llu update=%u read_only=1\n",s.Stage,Read<unsigned>(fleet,0x50),origin?Read<unsigned>(origin,0x50):0x3fffffu,target?Read<unsigned>(target,0x50):0x3fffffu,static_cast<unsigned long long>(s.Survivors.size()),static_cast<unsigned long long>(s.Destroyed.size()),updates);std::fflush(stderr);}
 if(s.Stage==0){
  if(target){s.MovingSeen=true;return;}if(!origin||Read<unsigned char>(origin,0x335)==0xff)return;
  auto* data=Read<void*>(fleet,0xc0);if(!data)throw std::runtime_error("Retreat fleet lacks native collection");const int count=Read<int>(data,0x18);auto** units=Read<void**>(data,0x10);if(count<0||count>4096||(count&&!units))throw std::runtime_error("Invalid retreat fleet collection");std::vector<unsigned> actual;
  for(int i=0;i<count;++i){if(!units[i]||collision::Find_Object_By_Id(registry,Read<unsigned>(units[i],0x50))!=units[i])throw std::runtime_error("Retreat fleet contains unregistered member");actual.push_back(Read<unsigned>(units[i],0x50));}std::sort(actual.begin(),actual.end());if(actual!=s.Survivors)throw std::runtime_error("Native retreat fleet differs from exact original survivors");
  if(patrol_overview||Restoring_Byss_Battle()){
   auto* planet=Read<void*>(origin,0xb8);
   const bool combat=engine::development::Environment("EAW_FORK_BYSS")=="save";
   const bool solo=sortie_ship!=0x3fffff;
   if(!planet||Read<int>(origin,0x58)!=local||Read<int>(registry,0x478)||Read<int>(registry,0x490))
    throw std::runtime_error("Invalid Rebel evacuation destination");
   if(solo){
    if(!s.Destroyed.empty()||actual!=std::vector<unsigned>{sortie_ship}||
       Returned_Hero_Roster(registry)!=std::vector<unsigned>{sortie_ship,Read<unsigned>(fleet,0x50),Read<unsigned>(origin,0x50)})
     throw std::runtime_error("Returned ship missing after evacuation");
    Trace_Assault_Galaxy(mode,"hero_evacuated");
    Trace_Hero_Timers(registry,"hero_evacuated");
   }else if(Read<unsigned>(fleet,0x50)!=295||s.Survivors.size()+s.Destroyed.size()!=8||
      (!combat&&!Restoring_Byss_Battle()&&!s.Destroyed.empty()))
    throw std::runtime_error("Invalid Rebel evacuation destination");
   auto** groups=Read<void**>(planet,0xc8);
   const int group_count=Read<int>(planet,0xd0);
   if(!groups||group_count<1||group_count>4096||std::count(groups,groups+group_count,fleet)!=1)
    throw std::runtime_error("Returned fleet is missing from the friendly orbit");
   std::fprintf(stderr,"Fork sortie settled: planet=%u fleet=%u members=%u owner=0 space=0 land=0 moving_seen=%u frame=%u update=%u\n",
     Read<unsigned>(origin,0x50),Read<unsigned>(fleet,0x50),unsigned(s.Survivors.size()),unsigned(s.MovingSeen),Read<unsigned>(mode,0x10),updates);
   std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
   byss_settled=combat;
   if(Restoring_Byss_Battle()&&engine::development::Environment("EAW_FORK_BYSS_RETURN")=="save"){
    if(Read<unsigned>(origin,0x50)!=24||!s.MovingSeen)throw std::runtime_error("Missing Tatooine arrival");
    Begin_Postbattle_Save(refuge_ids,static_cast<unsigned>(std::size(refuge_ids)));
   }
   s.Stage=3;return;
  }
  std::fprintf(stderr,"Fork retreat survivor evacuation settled: planet=%u fleet=%u survivors=%llu casualties=%llu moving_seen=%u native_stationary=1 exact_members=1 update=%u\n",Read<unsigned>(origin,0x50),Read<unsigned>(fleet,0x50),static_cast<unsigned long long>(s.Survivors.size()),static_cast<unsigned long long>(s.Destroyed.size()),unsigned(s.MovingSeen),updates);std::fflush(stderr);last_progress=updates;s.Stage=1;
 }
 if(s.Stage==1){
  if(target)return;if(!Navigate_Retreat_Campaign_Object(origin,updates))return;
  auto* graph=engine::modes::Peek_Galactic_Pathfinder();auto* player=leaf::Current_Pointer(players::Primary_Field<void>());auto* rows=Read<Planet_Record*>(bar,0xde0);const int count=Read<int>(bar,0xde8);if(count<0||count>4096)throw std::runtime_error("Invalid survivor travel planet count");RECT client{};GetClientRect(Current().Window,&client);
  for(int i=0;i<count;++i){auto* planet=rows[i].Object;if(!planet||planet==origin||Read<int>(planet,0x58)!=local)continue;float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;float pixel[2]{x*client.right,y*client.bottom};if(pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom*.7f)continue;void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)continue;
   const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));Search_Request request{player,origin,planet,{1,1,1,1,1,1},{}};request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;request.Flags[1]=gate;request.Flags[2]=gate;game_stl::Vector<void*> path{};const bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&path.Last[-1]==planet&&engine::modes::Validate_Galactic_Path(graph,&path);game_stl::Free_Storage(&path);if(!valid)continue;
   s.Destination=Read<unsigned>(planet,0x50);s.Stage=2;std::fprintf(stderr,"Fork retreat survivor onward destination: origin=%u destination=%u survivors=%llu owned=1 native_path=1 native_picker=1 update=%u\n",Read<unsigned>(origin,0x50),s.Destination,static_cast<unsigned long long>(s.Survivors.size()),updates);std::fflush(stderr);break;
  }
  return;
 }
 if(s.Stage==2){
  Run_Fleet_Drag(updates,s.Journey,&s.Survivors,s.Destination,Read<unsigned>(fleet,0x50));if(s.Journey.attempted&&!s.Journey.stage&&!s.Journey.queued)throw std::runtime_error("Returned survivor fleet lacks a naturally pickable UI journey");if(!s.Journey.arrived)return;if(!s.AtArrival){s.AtArrival=updates;return;}if(updates<s.AtArrival+3||target)return;
  if(!s.Journey.departed||!origin||Read<unsigned>(origin,0x50)!=s.Destination)throw std::runtime_error("Survivor journey lacks actual departure/stationary arrival");
  for(auto id:s.Survivors)std::fprintf(stderr,"Fork retreat survivor travel member: id=%u fleet=%u planet=%u owner=%d registered=1 alive=1\n",id,Read<unsigned>(fleet,0x50),s.Destination,local);
  for(auto id:s.Destroyed)std::fprintf(stderr,"Fork retreat survivor travel casualty: id=%u live=0\n",id);
  if(engine::development::Environment("EAW_FORK_RETREAT_SAVE_LOAD")=="1"){
   retreat_save.Survivors=s.Survivors;
   retreat_save.Casualties=s.Destroyed;
   retreat_save.ReturnPlanet=s.Journey.origin_id;
   retreat_save.Ready=true;
  }
  s.Stage=3;std::fprintf(stderr,"Fork retreat survivor travel complete: survivors=%llu casualties=%llu origin=%u destination=%u ui_drag=1 native_departed=1 native_arrived=1 cohort_match=1 update=%u\n",static_cast<unsigned long long>(s.Survivors.size()),static_cast<unsigned long long>(s.Destroyed.size()),s.Journey.origin_id,s.Destination,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
 }
 (void)renders;
}
void Probe_Patrol_Route(unsigned updates,unsigned renders){
 if(!Probe_Unit_Transfer(updates,13,0,{},true,nullptr,false,true))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* graph=engine::modes::Peek_Galactic_Pathfinder();
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* ship=collision::Find_Object_By_Id(registry,41202);
 auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
 auto* origin=fleet?Read<void*>(fleet,0x2b0):nullptr;
 if(!graph||!player||!bar||!origin||Read<unsigned>(origin,0x50)!=13||Read<int>(fleet,0x58)!=0||
    ::gameobject::Fleet_Target(nullptr,fleet))throw std::runtime_error("Invalid patrol origin");
 patrol_overview=true;
 auto* rows=Read<Planet_Record*>(bar,0xde0);
 RECT client{};GetClientRect(Current().Window,&client);
 for(int i=0;i<Read<int>(bar,0xde8);++i){
  auto* planet=rows[i].Object;
  if(!planet||planet==origin)continue;
  const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));
  Search_Request request{player,origin,planet,{1,1,1,1,1,1},{}};
  request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;
  request.Flags[1]=request.Flags[2]=gate;
  game_stl::Vector<void*> path{};
  const bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&
     path.First[0]==origin&&path.Last[-1]==planet&&engine::modes::Validate_Galactic_Path(graph,&path);
  if(valid){
   float x=0,y=0;
   bool visible=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr);
   float point[]{x*client.right,y*client.bottom};void* token=nullptr;
   const bool pick=visible&&x>0&&x<1&&y>0&&y<0.7f&&leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),point,&token)==planet;
   auto* type=Read<const char*>(planet,0x298);
   auto* data=Read<void*>(planet,0xb8);
   std::fprintf(stderr,"Fork patrol route: fleet=%u id=%u name=%s owner=%d groups=%d pick=%u x=%.3f y=%.3f path=",
    Read<unsigned>(fleet,0x50),Read<unsigned>(planet,0x50),reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str(),
    Read<int>(planet,0x58),Read<int>(data,0xd0),unsigned(pick),x,y);
   for(auto it=path.First;it!=path.Last;++it)std::fprintf(stderr,"%s%u",it==path.First?"":",",Read<unsigned>(*it,0x50));
   std::fprintf(stderr,"\n");
  }
  game_stl::Free_Storage(&path);
 }
 std::fprintf(stderr,"Fork patrol survey complete: update=%u render=%u\n",updates,renders);std::fflush(stderr);
}

// Exercise the player notice on an isolated campaign without issuing an
// ability order, charging credits or changing the planet's corruption state.
static void Probe_Corruption_Notice(unsigned renders) {
 using engine::abilities::Planet_Notice;
 using engine::abilities::Notify_Planet_Order;
 static constexpr Planet_Notice kinds[]={Planet_Notice::Remove_Corruption,Planet_Notice::Corruption,Planet_Notice::Credit_Siphon};
 static constexpr const char* labels[]={"remove","corrupt","siphon"};
 static unsigned index=0,queued=0,shown=0;
 static bool moved=false;
 if(index==std::size(kinds))return;
 if(!moved) {
  // Closing the briefing leaves the simulated pointer over the HUD. Its
  // hover hint uses Light_Loop, which defers priority messages until exit.
  RECT client{};
  if(!GetClientRect(Current().Window,&client))throw std::runtime_error("Missing campaign client rectangle");
  const auto point=MAKELPARAM(client.right/3,client.bottom/3);
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  moved=true;
  return;
 }
 auto* bar=engine::ui::Peek_Command_Bar();
 if(!bar||Read<int>(bar,0x211c)!=1)return;
 auto* queue=static_cast<char*>(bar)+0x2970+0x28;
 const auto count=Read<std::uint64_t>(queue,0x20);
 const auto controls=Read<int>(bar,0x2a28);
 const auto alpha=Read<unsigned char>(bar,0x2a30);
 if(queued) {
  // The UI consumes the queue and fades in on renders, including between
  // simulation updates. Wait for the frame and at least one opaque text line.
  if(count||!Read<unsigned char>(bar,0x26b2)||!(Read<float>(bar,0x2a10)>0)||controls<4||alpha!=255)return;
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork corruption notice shown: kind=%s queued=%u render=%u controls=%d alpha=%u\n",
               labels[index],queued,renders,controls,unsigned(alpha));
  ++index;
  shown=renders;
  queued=0;
  return;
 }
 // Allow the capture to complete before the next priority message replaces this one.
 if(count||(!shown&&Read<unsigned char>(bar,0x26b2))||(shown&&renders<=shown+2))return;
 auto* graph=engine::modes::Peek_Galactic_Pathfinder();
 if(!graph)return;
 const auto& nodes=*reinterpret_cast<const game_stl::Vector<void*>*>(static_cast<const char*>(graph)+0x40);
 const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 for(auto** it=nodes.First;it!=nodes.Last;++it) {
  auto* planet=Read<void*>(*it,0);
  if(!planet||Read<int>(planet,0x58)<0||(Read<int>(planet,0x58)==owner)!=(index==0))continue;
  if(Notify_Planet_Order(kinds[index],owner+1,planet)||Read<std::uint64_t>(queue,0x20))
   throw std::runtime_error("Foreign corruption notice reached player");
  if(!Notify_Planet_Order(kinds[index],owner,planet)||Read<std::uint64_t>(queue,0x20)!=1)
   throw std::runtime_error("Missing local corruption notice");
  const auto size=Read<std::uint64_t>(queue,0x10);
  const auto offset=Read<std::uint64_t>(queue,0x18);
  auto** map=Read<game_stl::WString**>(queue,8);
  const auto* message=map[(size-1)&offset];
  const auto* type=Read<const char*>(planet,0x298);
  const auto* name=reinterpret_cast<const game_stl::WString*>(type+0x140);
  if(!message||message->Size<=name->Size||!std::wcsstr(message->c_str(),name->c_str()))
   throw std::runtime_error("Corruption notice did not contain its planet");
  queued=renders;
  std::fprintf(stderr,"Fork corruption notice queued: kind=%s planet=%u owner=%d chars=%llu foreign=0 render=%u\n",
      labels[index],Read<unsigned>(planet,0x50),owner,message->Size,renders);
  return;
 }
}

static void Probe_Rebel_Raid(unsigned updates,unsigned renders);
static void Load_Origin_Checkpoint(unsigned updates);
static void Probe_Scale_Checkpoint(unsigned updates,unsigned renders);
void Probe_Fork_Campaign_Controls(unsigned updates,unsigned renders){
 static const bool scale_checkpoint=engine::development::Background()&&
     !engine::development::Environment("EAW_FORK_SCALE_CHECKPOINT").empty();
 if(scale_checkpoint){Probe_Scale_Checkpoint(updates,renders);return;}
 static const bool origin_load=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_ORIGIN_CHECKPOINT")=="load";
 if(origin_load){Load_Origin_Checkpoint(updates);return;}
 static const bool raid=engine::development::Background()&&engine::development::Environment("EAW_FORK_REBEL_RAID")=="1";
 if(raid){Probe_Rebel_Raid(updates,renders);return;}
 if(defiler_ready_at){Probe_Defiler_Begin(updates,renders);return;}
 if(replay_battle_autosave){
  replay_battle_autosave=false;
  // Exercise the native autosave loader. It must discover the pending
  // conflict in the loaded galaxy and open its own battle loading dialog.
  leaf::Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
  if(!leaf::Load_Save_Game_ACV(&engine::saves::Metadata(),0,nullptr,"[AutoSave]"))
   throw std::runtime_error("Battle autosave could not be loaded");
  auto& load=engine::ui::Battle_Load();
  if(!engine::ui::Dialog_Activity().Battle_Load&&engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1"&&!engine::development::Environment("EAW_FORK_INVASION_ROOT").empty()){
   Observe_Invasion_Save(updates);
   return;
  }
  if(!engine::ui::Dialog_Activity().Battle_Load||!load.Object)
   throw std::runtime_error("Autosave did not resume a pending battle");
  tactical_campaign=*engine::modes::Manager_Field<void*,0x38>();
  tactical_target=Read<unsigned>(load.Object,0x50);
  const auto paid_ship=engine::development::Environment("EAW_FORK_GUNSHIP_SOURCE");
  if(engine::development::Environment("EAW_FORK_HERO_BATTLE")=="load"||!paid_ship.empty()){
   // The campaign is already suspended over a contested planet. Resolve the
   // local ship from the loaded fleet before assigning any tactical identity.
   Trace_Aura_Campaign(tactical_campaign,"loaded");
   auto* registry=Read<void*>(tactical_campaign,0x18);
   auto* ship=paid_ship.empty()?Returned_Hero_Ship(registry):
       collision::Find_Object_By_Id(registry,static_cast<unsigned>(std::stoul(paid_ship)));
   auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
   if(load.Kind!=2||!fleet||Read<int>(ship,0x58)!=0||Read<int>(fleet,0x58)!=0||Read<void*>(fleet,0x2b0)!=load.Object)
    throw std::runtime_error("Tracked ship missing from loaded orbital battle");
   if(!paid_ship.empty()){
    auto* type=Read<void*>(ship,0x298);
    if(!type||Read<unsigned>(type,0x11c)!=625260385u||engine::development::Environment("EAW_FORK_GUNSHIP_BATTLE")!="1")
     throw std::runtime_error("Expected a gunship at the saved battle");
   }
   hero_battle_ship=Read<unsigned>(ship,0x50);
   hero_battle_opponent=Read<int>(load.Object,0x58);
   Observe_Orbit_Registry(registry,false,Read<unsigned>(tactical_campaign,0x10),tactical_target,hero_battle_opponent);
  }
  if(Byss_Assault()){
   if(tactical_target!=7||load.Kind!=2)throw std::runtime_error("Expected Byss orbital autosave");
   Trace_Assault_Galaxy(tactical_campaign,"loaded");
   Observe_Orbit_Registry(Read<void*>(tactical_campaign,0x18),false,Read<unsigned>(tactical_campaign,0x10),7,1);
  }
  auto* planet_type=Read<void*>(load.Object,0x298);
  if(planet_type)std::fprintf(stderr,"Fork battle location: id=%u type=%s\n",tactical_target,reinterpret_cast<const game_stl::String*>(static_cast<const char*>(planet_type)+0xf8)->c_str());
  tactical_begin_requested=true;
  tactical_requested_at=updates;
  std::fprintf(stderr,"Fork battle autosave resumed: planet=%u kind=%d update=%u\n",tactical_target,load.Kind,updates);
  std::fflush(stderr);
  if(load.Kind!=(engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1"?1:2))
   throw std::runtime_error("Autosave opened a different battle kind");
  return;
 }
 Probe_Fork_Time_Controls(updates,renders);
 Probe_Fork_Planet_Zoom(updates,renders);
 Probe_Fork_Captured_Production_Selection(updates,renders);
 Probe_Fork_Production(updates,renders);
 Probe_Fork_Unit_Production(updates,renders);
 Probe_Fork_Ground_Transport(updates,renders);
 Probe_Fork_Save_Dialog(updates,renders);
 Probe_Fork_Ground_Reboard(updates,renders);
 Probe_Fork_Land_Retry(updates,renders);
 Probe_Fork_Campaign_Invasion(updates,renders);
 Probe_Fork_New_Unit_Travel(updates,renders);
 Probe_Fork_Conflict_Inventory(updates,renders);
 Probe_Fork_Contested_Battle(updates,renders);
 if(tactical_begin_requested)return;
 Probe_Fork_Conflict_Explore(updates,renders);
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_CAMPAIGN_CONTROLS")=="1";
 if(!enabled||updates<450||!Opening_Controls_Ready())return;
 static const bool notice=engine::development::Environment("EAW_FORK_CORRUPTION_NOTICE_TEST")=="1";
 static unsigned stage=0,started=0,rendered=0,binding=0;static float initial[2]{};
 if(notice&&stage==6)Probe_Corruption_Notice(renders);
 auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();auto* hud=engine::ui::HUD_Field<void,0>();
 auto key=[](UINT message,unsigned code){SendMessageA(Current().Window,message,code,message==WM_KEYDOWN?1:0xc0000001);};
 if(stage==0){if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))throw std::runtime_error("Campaign controls started with a modal dialog");
  binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),VK_RIGHT);
  if(binding<0x45||binding>0x48){
   auto* settings=player_profile::Field<Key_Settings>(&PlayerProfileClass::KeySettings)->Storage();
   auto row=[&](int i){return settings->Vector&&i<settings->ActiveCount?settings->Vector[i]:KeySetting{0xffffffff,0xffffffff};};
   const auto a=row(0x45),b=row(0x46),c=row(0x47),d=row(0x48);
   char detail[384];std::snprintf(detail,sizeof(detail),"Campaign controls has no natural right-arrow pan binding: found=%d count=%d modifiers=%u/%u/%u rows69..72=%u:%u,%u:%u,%u:%u,%u:%u",static_cast<int>(binding),settings->ActiveCount,unsigned((GetKeyState(VK_SHIFT)&0x8000)!=0),unsigned((GetKeyState(VK_CONTROL)&0x8000)!=0),unsigned((GetKeyState(VK_MENU)&0x8000)!=0),a.Keycode,a.Modifier,b.Keycode,b.Modifier,c.Keycode,c.Modifier,d.Keycode,d.Modifier);
   throw std::runtime_error(detail);
  }
  RECT client{};GetClientRect(Current().Window,&client);auto point=MAKELPARAM(client.right/2,client.bottom/2);SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  initial[0]=camera->Start[0];initial[1]=camera->Start[1];started=updates;key(WM_KEYDOWN,VK_RIGHT);if(!Read<unsigned char>(hud,0x8e0+binding-0x45))throw std::runtime_error("Native key-down failed to publish the bound pan key");
  stage=1;std::fprintf(stderr,"Fork controls key down: key=39 binding=%u update=%u\n",binding,updates);std::fflush(stderr);return;}
 if(stage==1&&updates>=started+10){key(WM_KEYUP,VK_RIGHT);if(Read<unsigned char>(hud,0x8e0+binding-0x45))throw std::runtime_error("Native key-up left the pan key held");if(camera->Start[0]==initial[0]&&camera->Start[1]==initial[1])throw std::runtime_error("Held pan key did not move the actual campaign camera");
  std::fprintf(stderr,"Fork controls keyboard pan verified: from=%.4f,%.4f to=%.4f,%.4f update=%u\n",initial[0],initial[1],camera->Start[0],camera->Start[1],updates);std::fflush(stderr);
  const auto reverse=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),VK_LEFT);if(reverse<0x45||reverse>0x48)throw std::runtime_error("Campaign controls return has no native left-arrow binding");
  key(WM_KEYDOWN,VK_LEFT);stage=11;started=updates;return;}
 if(stage==11){
  if(updates>started+90){key(WM_KEYUP,VK_LEFT);throw std::runtime_error("Campaign keyboard return exceeded90ordinary updates");}
  if(camera->Start[0]>initial[0]+5.f)return;
  key(WM_KEYUP,VK_LEFT);stage=12;started=updates;return;
 }
 if(stage==12&&updates>=started+3){stage=2;rendered=renders;std::fprintf(stderr,"Fork controls keyboard return verified: initial=%.4f,%.4f actual=%.4f,%.4f native_keys_only=1 update=%u\n",initial[0],initial[1],camera->Start[0],camera->Start[1],updates);std::fflush(stderr);return;}

 static const bool camera_test=engine::development::Environment("EAW_FORK_CAMERA_INPUT_TEST")=="1";
 if(camera_test&&(stage==2||stage==5)) {
  static unsigned pass=0,track_start=0;
  static float first_eye[3]{};
  if(pass<5) {
   auto* settings=player_profile::Field<Key_Settings>(&PlayerProfileClass::KeySettings)->Storage();
   auto* motion=engine::camera::Motion_Field<>();
   auto active=[&](){return Read<unsigned char>(motion,0x34a)&&Read<int>(motion,0x37c)==3;};
   if(!settings->Vector||settings->ActiveCount<=0x4e)throw std::runtime_error("Missing cinematic key");
   const auto code=settings->Vector[0x4e].Keycode;
   if(renders<=rendered+5)return;
   if(pass>=3){
    if(!active())throw std::runtime_error("Group camera stopped during playback");
    if(updates<track_start+3)return;
    float eye[3]{};
    leaf::Get_Transform_Translation_Entry(Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x90),eye);
    for(float value:eye)if(!std::isfinite(value))throw std::runtime_error("Nonfinite camera translation");
    if(updates==track_start+3)std::copy_n(eye,3,first_eye);
    if(updates<track_start+33)return;
    const float travelled=std::hypot(eye[0]-first_eye[0],eye[1]-first_eye[1],eye[2]-first_eye[2]);
    std::fprintf(stderr,"Fork camera playback: ticks=%d distance=%.4f update=%u\n",Read<int>(motion,0x154),travelled,updates);
    if(!(travelled>0)||Read<int>(motion,0x154)<=0)throw std::runtime_error("Camera transform did not advance");
    engine::graphics::Request_Development_Stage_Capture();
   }
   if(pass<2){
    const unsigned arrow=pass?VK_DOWN:VK_UP;
    const int pan=leaf::Find_Key_Binding_BZ(settings,arrow);
    if(pan<0x45||pan>0x48)throw std::runtime_error("Missing vertical pan binding");
    if(stage==2){initial[1]=camera->Start[1];key(WM_KEYDOWN,arrow);stage=5;started=updates;}
    else {
     if(updates<started+6)return;
     key(WM_KEYUP,arrow);
     if(active()||Read<unsigned char>(hud,0x8e0+pan-0x45)||initial[1]==camera->Start[1])throw std::runtime_error("Vertical camera input failed");
     std::fprintf(stderr,"Fork vertical pan: key=%u from=%.3f to=%.3f\n",arrow,initial[1],camera->Start[1]);
     ++pass;stage=2;
    }
   }else if(pass<4){
    if(leaf::Find_Key_Binding_BZ(settings,code)!=0x4e)throw std::runtime_error("Cinematic binding is unavailable");
    std::fprintf(stderr,"Fork camera key: code=%u cycle=%u\n",code,pass-2);std::fflush(stderr);
    track_start=updates;
    const auto before=engine::camera::Random_State();
    key(WM_KEYDOWN,code);key(WM_KEYUP,code);
    const auto positions=Read<int>(motion,0x10),rotations=Read<int>(motion,0x28);
    if(!active()||positions<=0||positions%3||rotations!=2*(positions/3)||engine::camera::Random_State()==before)throw std::runtime_error("Failed to build cinematic tracks");
    std::fprintf(stderr,"Fork camera track: positions=%d rotations=%d render=%u\n",positions,rotations,renders);
    ++pass;
   }else{
    key(WM_KEYDOWN,VK_ESCAPE);key(WM_KEYUP,VK_ESCAPE);
    if(active()||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))throw std::runtime_error("Camera did not restore interactive mode");
    std::fprintf(stderr,"Fork camera input verified: arrows=4 cycles=2 exit=1 render=%u\n",renders);
    ++pass;
   }
   rendered=renders;std::fflush(stderr);return;
  }
 }
 if(stage==2&&renders>rendered+2){key(WM_KEYDOWN,VK_ESCAPE);key(WM_KEYUP,VK_ESCAPE);if(!engine::ui::Dialog_Input_Activity().Game_Options||!engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))throw std::runtime_error("Escape failed to open the actual in-game options dialog");auto* metadata=engine::saves::Peek_Metadata();if(!metadata||!metadata->Captured||metadata->CapturedCount<54||Read<unsigned short>(metadata->Captured,0)!=0x4d42||Read<int>(metadata->Captured,18)!=256||Read<int>(metadata->Captured,22)!=256)throw std::runtime_error("Options did not capture a valid 256x256 own-backbuffer BMP preview");std::fprintf(stderr,"Fork controls save preview verified: width=256 height=256 bytes=%d\n",metadata->CapturedCount);std::fflush(stderr);stage=3;rendered=renders;std::fprintf(stderr,"Fork controls options opened: update=%u render=%u\n",updates,renders);std::fflush(stderr);return;}
 if(stage==3&&renders>=rendered+10){auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Ingame_Options().Dialog));if(!dialog)throw std::runtime_error("Options dialog disappeared before Escape");if(renders==rendered+10||renders==rendered+60)std::fprintf(stderr,"Fork controls options input state: fade=%.4f enabled=%u closed=%u input=%u render=%u\n",dialog->Fade,unsigned(dialog->Enabled),unsigned(dialog->Closed),unsigned(Current().Input_Enabled),renders);if(dialog->Fade!=1.0f||!dialog->Enabled||dialog->Closed){if(renders>rendered+120)throw std::runtime_error("Options dialog never became naturally ready for input");return;}key(WM_KEYDOWN,VK_ESCAPE);key(WM_KEYUP,VK_ESCAPE);stage=4;rendered=renders;return;}
 if(stage==4&&renders>=rendered+2){std::fprintf(stderr,"Fork controls options close state: active=%u dialogs=%llu update=%u render=%u\n",unsigned(engine::ui::Dialog_Input_Activity().Game_Options),Read<unsigned long long>(engine::ui::Primary_GUI_Field<void,0>(),0x98),updates,renders);std::fflush(stderr);if(engine::ui::Dialog_Input_Activity().Game_Options||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())){if(renders>rendered+120)throw std::runtime_error("Escape failed to finish closing the actual in-game options dialog");return;}stage=5;started=updates;return;}
 if(stage==5&&updates>=started+2){stage=6;std::fprintf(stderr,"Fork campaign controls complete: keyboard_pan=1 options_roundtrip=1 resumed_updates=2 application_active=%u\n",unsigned(Current().Active));std::fflush(stderr);}
}
}

#include "game/simulation/frame_synchronizer.hpp"
namespace engine::application {
void Probe_Fork_Time_Controls(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_TIME_CONTROLS")=="1";
 if(!enabled||updates<520||!Opening_Controls_Ready())return;
 static unsigned stage=0,at_render=0,paused_updates=0,started_updates=0,paused_mode=0,started_mode=0;static int initial_pause=0;static LPARAM point=0;
 auto* bar=engine::ui::Peek_Command_Bar();auto* pause=engine::modes::Manager_Field<int,0x2c>();auto* fast=engine::simulation::Synchronizer_Field<unsigned char,0xb0b5>();const auto mode_frame=Read<unsigned>(*engine::modes::Manager_Field<void*,0x38>(),0x10);
 auto move_to=[&](unsigned id){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget)throw std::runtime_error("Time control has no actual widget");auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))throw std::runtime_error("Time widget projection failed");float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);std::fprintf(stderr,"Fork time widget: id=%u x=%.1f y=%.1f actual_hit=%u\n",id,pixel[0],pixel[1],unsigned(hit==widget));std::fflush(stderr);if(hit!=widget)throw std::runtime_error("Actual time widget is not naturally pickable");point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;};
 auto click=[&](){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);at_render=renders;};
 if(stage==0){initial_pause=*pause;if(initial_pause||*fast)throw std::runtime_error("Time controls started outside natural running normal-speed state");move_to(0x26a);stage=1;return;}
 if(stage==1&&renders>at_render){click();stage=2;std::fprintf(stderr,"Fork time pause clicked: update=%u render=%u\n",updates,renders);std::fflush(stderr);return;}
 if(stage==2){if(*pause>initial_pause){paused_updates=updates;paused_mode=mode_frame;at_render=renders;stage=3;return;}if(renders>at_render+120)throw std::runtime_error("Pause button did not pause the real campaign");return;}
 if(stage==3&&renders>=at_render+10){if(mode_frame!=paused_mode||*pause<=initial_pause)throw std::runtime_error("Campaign simulation advanced while the pause control was held");std::fprintf(stderr,"Fork time pause verified: mode_frame=%u pause_count=%d renders_held=%u\n",mode_frame,*pause,renders-at_render);std::fflush(stderr);move_to(0x26a);stage=4;return;}
 if(stage==4&&renders>at_render){click();stage=5;return;}
 if(stage==5){if(*pause==initial_pause&&mode_frame>=paused_mode+2){std::fprintf(stderr,"Fork time resume verified: update=%u pause_count=%d\n",updates,*pause);std::fflush(stderr);move_to(0x26b);stage=6;return;}if(renders>at_render+120)throw std::runtime_error("Pause button did not resume the real campaign");return;}
 if(stage==6&&renders>at_render){click();stage=7;started_updates=updates;started_mode=mode_frame;return;}
 if(stage==7){if(*fast&&mode_frame>=started_mode+3){std::fprintf(stderr,"Fork time fast-forward verified: update=%u flag=%u ui_state=%d\n",updates,unsigned(*fast),Read<int>(bar,0x2968));std::fflush(stderr);move_to(0x26b);stage=8;return;}if(renders>at_render+120)throw std::runtime_error("Fast-forward button did not enable speed mode and advance simulation");return;}
 if(stage==8&&renders>at_render){click();stage=9;started_updates=updates;started_mode=mode_frame;return;}
 if(stage==9){if(!*fast&&*pause==initial_pause&&mode_frame>=started_mode+3){stage=10;std::fprintf(stderr,"Fork campaign time controls complete: pause_resume=1 fast_forward_roundtrip=1 update=%u application_active=%u\n",updates,unsigned(Current().Active));std::fflush(stderr);return;}if(renders>at_render+120)throw std::runtime_error("Fast-forward button did not restore normal speed");}
}
}

namespace engine::application {
void Probe_Fork_Planet_Zoom(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_PLANET_ZOOM")=="1";
 if(!enabled||updates<700)return;
 static unsigned stage=0,started=0;static void* planet=nullptr;static LPARAM point=0;
 auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();auto* bar=engine::ui::Peek_Command_Bar();
 auto wheel=[&](int delta){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,static_cast<short>(delta)),point);started=renders;};
 if(stage==0){if(camera->Mode)throw std::runtime_error("Planet zoom started outside the natural galaxy overview");planet=Read<void*>(bar,0x2150);if(!planet)throw std::runtime_error("Planet zoom has no actual selected planet");auto* mode=*engine::modes::Manager_Field<void*,0x38>();float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr))throw std::runtime_error("Selected planet cannot project for wheel zoom");float pixel[2]{x*client.right,y*client.bottom};void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)throw std::runtime_error("Selected planet is not naturally pickable for zoom");point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=1;started=renders;return;}
 if(stage==1&&renders>started){std::fprintf(stderr,"Fork planet zoom request: planet=%u update=%u render=%u\n",Read<unsigned>(planet,0x50),updates,renders);std::fflush(stderr);wheel(WHEEL_DELTA);stage=2;return;}
 if(stage==2){if(camera->Mode==3&&camera->Focus==planet){stage=3;started=renders;std::fprintf(stderr,"Fork planet zoom focus verified: planet=%u update=%u render=%u\n",Read<unsigned>(planet,0x50),updates,renders);std::fflush(stderr);return;}if(renders>started+300)throw std::runtime_error("Wheel input did not finish the native planet zoom transition");return;}
 if(stage==3&&renders>=started+5){wheel(-WHEEL_DELTA);stage=4;return;}
 if(stage==4){if(camera->Mode==0){stage=5;std::fprintf(stderr,"Fork planet zoom complete: overview_returned=1 planet=%u update=%u render=%u application_active=%u\n",Read<unsigned>(planet,0x50),updates,renders,unsigned(Current().Active));std::fflush(stderr);return;}if(renders>started+300)throw std::runtime_error("Wheel input did not return from planet zoom to overview");}
}
}

#include "game/foundation/type_directory.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/production/construction_record.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/datapack/dp_e/transport_data_pack.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/events/ev_b/production_event.hpp"
namespace engine::application {
// The sale replay starts construction only after the fresh map has resumed.
static bool sale_restored=false;
namespace {
struct Recruitment {
 unsigned Barracks=0,Transport=0;
 std::vector<unsigned> Ids;
 bool Complete=false;
};
Recruitment recruits;
bool recruits_restored=false;
bool Handle_Production_Defense(unsigned updates,unsigned renders,bool* bespin_defended=nullptr);
bool Relieve_Tatooine(unsigned updates,unsigned renders);
bool Replace_Byss_Wing(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_BYSS_RETURN")=="load"&&
   engine::development::Environment("EAW_FORK_REPLACE_WING")=="1";
 return enabled;
}
enum class Queue_Check { Idle, Save, Ready, Running, Hover, Sent, SingleReady, Single, ShipyardReady, RebelReady, StationPanel, StationViewed };
Queue_Check queue_check=Queue_Check::Idle;
// Keep only IDs across the save/load boundary. The first two are the
// newly built fleet and ship, followed by the delivered ground company.
std::vector<unsigned> delivery_ids;
std::vector<unsigned> replacement_squadrons;
void Observe_Shipyard(void* planet,const char* phase,std::vector<unsigned>* built=nullptr,int queue_owner=-1){
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* data=Read<void*>(planet,0xb8);
 auto* orbit=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xc0);
 auto* sets=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(Read<void*>(planet,0xd0))+8);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 const int buyer=Read<int>(player,0x4c);
 if(engine::development::Background()&&!engine::development::Environment("EAW_FORK_EVACUATION_MERGE").empty())
  std::fprintf(stderr,"Fork escort account: phase=%s frame=%u previous=%u due=%u day=%u player=%d credits=%.2f\n",
    phase,Read<unsigned>(mode,0x10),Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),
    Read<unsigned>(mode,0x370),buyer,Read<float>(player,0x70));
 std::fprintf(stderr,"Fork shipyard state: phase=%s frame=%u planet=%u level=%u owner=%d fleets=%d ground=%d space=%d active=%d total=%d limit=%d credits=%.2f\n",
    phase,Read<unsigned>(mode,0x10),Read<unsigned>(planet,0x50),Read<unsigned>(data,0x148),Read<int>(data,0x13c),
    orbit->ActiveCount,sets[0].ActiveCount,sets[1].ActiveCount,leaf::Sum_Player_Production_PC(registry,buyer,0),
    leaf::Sum_Player_Production_PC(registry,buyer,1),leaf::Count_Player_Population_OW(registry,buyer),Read<float>(player,0x70));
 for(int side=0;side<2;++side){
  auto& list=sets[side];
  if(list.ActiveCount==0)continue;
  const bool replacement=Replace_Byss_Wing()&&side==1&&Read<unsigned>(planet,0x50)==24;
  if(list.ActiveCount<1||list.ActiveCount>(replacement?3:1)||!list.Vector)throw std::runtime_error("Unexpected concurrent production count");
  const auto expected_buyer=queue_owner<0?buyer:queue_owner;
  for(int index=0;index<list.ActiveCount;++index){
   auto* item=list.Vector[index];
   if(!item)throw std::runtime_error("Empty construction record");
   if(!item->Type||item->Player!=unsigned(expected_buyer)||item->Building!=Read<int>(planet,0x50)||item->Result)throw std::runtime_error("Changed construction request");
   std::fprintf(stderr,"Fork shipyard order: phase=%s side=%d type=%u player=%u planet=%d flags=%u cost=%.2f time=%.3f remaining=%.6f span=%.6f\n",
     phase,side,Read<unsigned>(item->Type,0x11c),item->Player,item->Building,item->Flags,item->Cost,item->Time,item->Remaining,leaf::Pair_Span_Over_Global_Divisor(item->Clock));
  }
 }
 // Both sides can leave orbit after a station loss. A delivery still requires a fleet.
 if(orbit->ActiveCount<0||orbit->ActiveCount>256||(orbit->ActiveCount&&!orbit->Vector)||(!orbit->ActiveCount&&built))
  throw std::runtime_error("Invalid orbital fleet list");
 auto checked=[&](void* obj,void* parent){
  if(!obj||Read<void*>(obj,0x2b0)!=parent||collision::Find_Object_By_Id(registry,Read<unsigned>(obj,0x50))!=obj)
   throw std::runtime_error("Broken orbital membership");
  return Read<unsigned>(obj,0x50);
 };
 for(int i=0;i<orbit->ActiveCount;++i){
  auto* fleet=orbit->Vector[i];auto id=checked(fleet,planet);
  auto* contents=Read<void*>(fleet,0xc0);
  if(!contents||Read<unsigned char>(fleet,0x336)==0xff)throw std::runtime_error("Missing fleet data");
  auto* units=Read<void**>(contents,0x10);int count=Read<int>(contents,0x18);
  if(!units||count<1||count>4096)throw std::runtime_error("Invalid fleet size");
  std::fprintf(stderr,"Fork shipyard fleet: phase=%s id=%u type=%u owner=%d planet=%u members=%d moving=%d\n",
    phase,id,Read<unsigned>(Read<void*>(fleet,0x298),0x11c),Read<int>(fleet,0x58),Read<unsigned>(planet,0x50),count,int(::gameobject::Fleet_Target(nullptr,fleet)!=nullptr));
  for(int j=0;j<count;++j){
   auto* unit=units[j];auto uid=checked(unit,fleet);
   auto* kind=Read<void*>(unit,0x298);
   if(built&&Replace_Byss_Wing()&&Read<unsigned>(kind,0x11c)==3621533309u){
    if(Read<int>(unit,0x58)!=0||Read<int>(fleet,0x58)!=0||::gameobject::Fleet_Target(nullptr,fleet))
     throw std::runtime_error("Unexpected squadron at Tatooine");
    built->push_back(uid);
   }
   if(built&&Read<int>(unit,0x58)==1&&Read<unsigned>(kind,0x11c)==3228034957u){
    if(count!=1||!built->empty()||Read<int>(fleet,0x58)!=1||::gameobject::Fleet_Target(nullptr,fleet))
     throw std::runtime_error("Expected one stationary cruiser fleet");
    *built={id,uid};
   }
   if(buyer==0&&Read<unsigned char>(unit,0x336)!=0xff){
    auto* squad=Read<void*>(unit,0xc0);
    const int number=squad?Read<int>(squad,0x18):0;
    auto** fighters=squad?Read<void**>(squad,0x10):nullptr;
    if(number<1||number>128||!fighters)throw std::runtime_error("Empty Rebel squadron");
    for(int k=0;k<number;++k){
     auto* fighter=fighters[k];
     const auto fid=checked(fighter,unit);
     std::fprintf(stderr,"Fork rebel fighter: phase=%s fleet=%u squad=%u id=%u type=%u owner=%d\n",
       phase,id,uid,fid,Read<unsigned>(Read<void*>(fighter,0x298),0x11c),Read<int>(fighter,0x58));
    }
   }
   std::fprintf(stderr,"Fork shipyard member: phase=%s fleet=%u id=%u type=%u name=%s owner=%d\n",
      phase,id,uid,Read<unsigned>(kind,0x11c),reinterpret_cast<const game_stl::String*>(static_cast<char*>(kind)+0xf8)->c_str(),Read<int>(unit,0x58));
  }
 }
 std::fflush(stderr);
}
void Observe_Queue(void* planet,const char* phase,int count){
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* queues=Read<void*>(planet,0xd0);
 if(!queues||Read<unsigned>(planet,0x50)!=5||Read<int>(queues,0x30)!=0)
  throw std::runtime_error("Expected only the Coruscant surface production queue");
 auto* list=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(queues)+8);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto active=leaf::Sum_Player_Production_PC(registry,1,0);
 auto total=leaf::Sum_Player_Production_PC(registry,1,1);
 auto limit=leaf::Count_Player_Population_OW(registry,1);
 std::fprintf(stderr,"Fork queue state: phase=%s frame=%u orders=%d active=%d total=%d limit=%d credits=%.2f\n",
    phase,Read<unsigned>(mode,0x10),list->ActiveCount,active,total,limit,Read<float>(player,0x70));
 std::fflush(stderr);
 if(list->ActiveCount!=count||(count&&!list->Vector)||(count==2&&list->Vector[0]==list->Vector[1]))
  throw std::runtime_error("Production queue size or identity changed");
 for(int i=0;i<count;++i){
  auto* item=list->Vector[i];
  if(!item||!item->Type||item->Result)throw std::runtime_error("Invalid pending order");
  auto type=Read<unsigned>(item->Type,0x11c);
  std::fprintf(stderr,"Fork queue item: phase=%s index=%d type=%u player=%u planet=%d flags=%u cost=%.2f time=%.3f remaining=%.6f span=%.6f\n",
    phase,i,type,item->Player,item->Building,item->Flags,item->Cost,item->Time,item->Remaining,leaf::Pair_Span_Over_Global_Divisor(item->Clock));
  std::fflush(stderr);
  if(type!=3629484257u||item->Player!=1||item->Building!=5||item->Cost!=60.f||item->Time!=15.f)
   throw std::runtime_error("Restored infantry order fields changed");
 }
}
std::vector<unsigned> Surface_Companies(void* planet,void* expected_type);
void Inspect_Recruits(void* planet,unsigned barracks,unsigned transport,const char* phase,int orders=0,int space=0,unsigned delivered=0);
void Trace_Hero_Timers(void* registry,const char* phase,unsigned* hero_due,unsigned watched_type){
 // Schedule_Hero_Respawn_ZI appends the container type, frames and player
 // IDs to the destination planet. Report the actual list on every planet.
 unsigned planets=0,entries=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* planet=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!planet||Read<unsigned char>(planet,0x335)==0xff||(Read<unsigned char>(planet,0x3a0)&2))continue;
  auto* pack=Read<void*>(planet,0xb8);
  if(!pack)throw std::runtime_error("Missing planetary respawn data");
  ++planets;
  auto* head=Read<void*>(pack,0x240);
  const auto size=Read<std::uint64_t>(pack,0x248);
  if(!head||size>4096)throw std::runtime_error("Invalid planet respawn list");
  auto* node=Read<void*>(head,0);
  for(std::uint64_t j=0;j<size;++j){
   if(!node||node==head)throw std::runtime_error("Truncated planet respawn list");
   auto* kind=Read<void*>(node,0x18);
   if(!kind)throw std::runtime_error("Missing respawn definition");
   if(hero_due&&Read<unsigned>(kind,0x11c)==watched_type&&Read<int>(node,0x20)==0){
    const int deadline=Read<int>(node,0x10);
    if(*hero_due||deadline<=0)throw std::runtime_error("Duplicate or invalid Rebel hero timer");
    *hero_due=static_cast<unsigned>(deadline);
   }
   std::fprintf(stderr,"Fork haven respawn: phase=%s planet=%u type=%s crc=%u owner=%d killer=%d start=%d due=%d\n",
    phase,Read<unsigned>(planet,0x50),reinterpret_cast<const game_stl::String*>(static_cast<char*>(kind)+0xf8)->c_str(),
    Read<unsigned>(kind,0x11c),Read<int>(node,0x20),Read<int>(node,0x24),Read<int>(node,0x14),Read<int>(node,0x10));
   node=Read<void*>(node,0);++entries;
  }
  if(node!=head)throw std::runtime_error("Unterminated planet respawn list");
 }
 std::fprintf(stderr,"Fork haven timers: phase=%s planets=%u entries=%u\n",phase,planets,entries);
}
void Trace_Haven_State(void* registry,const char* phase,bool after_landing=false){
 auto* site=collision::Find_Object_By_Id(registry,24);
 auto* data=site?Read<void*>(site,0xb8):nullptr;
 if(!data||!Read<void*>(site,0xd0))throw std::runtime_error("Missing Tatooine after Byss");
 // After Tatooine falls the new owner may already have a station in production.
 Observe_Shipyard(site,phase,nullptr,after_landing?Read<int>(site,0x58):-1);
 auto* station=Read<void*>(data,0x140);
 std::fprintf(stderr,"Fork haven planet: phase=%s owner=%d station=%u\n",phase,Read<int>(site,0x58),station?Read<unsigned>(station,0x11c):0);
 Trace_Hero_Timers(registry,phase);
}

// Follow the loaded campaign timer without altering the simulation clock,
// opponents or roster. Use the same UI defense flow as the economy probes.
bool Probe_Hero_Return(unsigned updates,unsigned renders,unsigned watched_type=2029742590u){
 static unsigned started=updates,previous=0,at_render=0;
 static bool done=false;
 if(done)return true;
 if(updates-started>16000)throw std::runtime_error("Hero return observation timed out");
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 const auto frame=Read<unsigned>(mode,0x10);
 // Retain the deadline, never a pointer into a list consumed at respawn.
 static unsigned due=0;
 if(!due){
  Trace_Hero_Timers(registry,"watch",&due,watched_type);
  if(due<=frame)throw std::runtime_error("Expected a pending Rebel hero timer");
  std::fprintf(stderr,"Fork hero watch: frame=%u due=%u update=%u\n",frame,due,updates);
  std::fflush(stderr);
 }
 if(previous!=frame){
  previous=frame;
  const char* phase=frame==due-1?"before_due":frame==due?"due":frame==due+1?"after_due":nullptr;
  if(phase){
   Trace_Assault_Galaxy(mode,phase);
   Trace_Hero_Timers(registry,phase);
  }
  if(frame%900==0){
   std::fprintf(stderr,"Fork hero clock: frame=%u update=%u\n",frame,updates);
   std::fflush(stderr);
  }
 }
 if(Handle_Production_Defense(updates,renders)||frame<due+60)return false;
 if(!at_render){
  Trace_Assault_Galaxy(mode,"hero_settled");
  Trace_Hero_Timers(registry,"hero_settled");
  if(watched_type==droids_type){
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!obj||Read<int>(obj,0x58)!=0||(Read<unsigned char>(obj,0x3a0)&2))continue;
    auto* type=Read<void*>(obj,0x298);
    auto* parent=Read<void*>(obj,0x2b0);
    if(!type)continue;
    auto* name=reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8);
    std::fprintf(stderr,"Fork returning unit: id=%u type=%s parent=%u\n",Read<unsigned>(obj,0x50),name->c_str(),
                 parent?Read<unsigned>(parent,0x50):0x3fffffu);
   }
  }
  engine::graphics::Request_Development_Stage_Capture();
  at_render=renders;
 }else if(renders>at_render+1){
  std::fprintf(stderr,"Fork hero observation complete: frame=%u update=%u\n",frame,updates);
  std::fflush(stderr);done=true;
 }
 return done;
}

// Capture the IDs chosen by this campaign. The last record is the planet
// selected by the normal post-load controls probe.
void* Returned_Hero_Ship(void* registry){
 void* hero=nullptr;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=0)continue;
  auto* type=Read<void*>(unit,0x298);
  if(!type||Read<unsigned>(type,0x11c)!=2029742590u)continue;
  if(hero)throw std::runtime_error("Duplicate returned Rebel ship");
  hero=unit;
 }
 return hero;
}
std::vector<unsigned> Returned_Hero_Roster(void* registry){
 auto* hero=Returned_Hero_Ship(registry);
 auto* fleet=hero?Read<void*>(hero,0x2b0):nullptr;
 auto* planet=fleet?Read<void*>(fleet,0x2b0):nullptr;
 if(!planet||Read<unsigned char>(fleet,0x336)==0xff||Read<unsigned char>(planet,0x335)==0xff||
    Read<int>(fleet,0x58)!=0||Read<int>(planet,0x58)!=0||::gameobject::Fleet_Target(nullptr,fleet))
  throw std::runtime_error("Returned ship has no stationary Rebel fleet");
 return {Read<unsigned>(hero,0x50),Read<unsigned>(fleet,0x50),Read<unsigned>(planet,0x50)};
}

// Frame a reachable friendly world when possible. A new campaign can
// isolate the hero, in which case only the opt-in sortie may attack.
unsigned hero_neighbor=0x3fffff;
bool hero_contested=false;
unsigned Hero_Flight_Neighbor(void* registry,Planet_Record* rows,int count,unsigned ship_id,unsigned origin_id,bool allow_hostile=false){
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* graph=engine::modes::Peek_Galactic_Pathfinder();
 auto* origin=collision::Find_Object_By_Id(registry,origin_id);
 auto* ship=collision::Find_Object_By_Id(registry,ship_id);
 auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
 if(!graph||!player||!origin||!fleet||Read<void*>(fleet,0x2b0)!=origin)
  throw std::runtime_error("Missing hero fleet or galactic pathfinder");
 unsigned nearest=0x3fffff;
 float best=std::numeric_limits<float>::infinity();
 const bool sortie=allow_hostile||engine::development::Environment("EAW_FORK_ISOLATED_HERO")=="1";
 const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));
 for(int i=0;i<count;++i){
  auto* site=rows[i].Object;
  if(!site||site==origin)continue;
  const auto owner=Read<int>(site,0x58);
  const bool hostile=owner!=Read<int>(player,0x4c);
  if(hostile&&(!sortie||owner<0||!collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner)||
               Read<int*>(player,0x370)[owner]!=1))continue;
  Search_Request request{player,origin,site,{1,1,1,1,1,1},{}};
  request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;
  request.Flags[1]=gate;request.Flags[2]=gate;
  game_stl::Vector<void*> path{};
  const bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&
                   path.Last[-1]==site&&engine::modes::Validate_Galactic_Path(graph,&path);
  game_stl::Free_Storage(&path);
  const float dx=Read<float>(site,0x78)-Read<float>(origin,0x78);
  const float dy=Read<float>(site,0x7c)-Read<float>(origin,0x7c);
  std::fprintf(stderr,"Fork hero route: origin=%u destination=%u valid=%u dx=%.1f dy=%.1f\n",
    origin_id,Read<unsigned>(site,0x50),unsigned(valid),double(dx),double(dy));
  const float distance=dx*dx+dy*dy;
  if(valid&&(nearest==0x3fffff||(hostile==hero_contested?distance<best:!hostile))){
   nearest=Read<unsigned>(site,0x50);best=distance;hero_contested=hostile;
  }
 }
 return nearest;
}

// Recheck the pending conflict and the actual hovered widget after the UI
// has had a chance to render the decision. Only a mouse press starts combat.
void Begin_Tracked_Ship_Battle(unsigned updates,unsigned renders,unsigned ship,unsigned destination,unsigned point){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  auto* bar=engine::ui::Peek_Command_Bar();
  auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
  if(!mode||!bar||!button||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Returned fleet lost its campaign decision");
  auto* registry=Read<void*>(mode,0x18);
  auto* head=leaf::Get_Item_470_If_Count_Positive_Entry(registry);
  float pixel[2]{float(LOWORD(point)),float(HIWORD(point))};
  void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(hit!=button||!head||Read<unsigned>(head,0)!=destination||Read<int>(head,4)!=0||Read<int>(head,8)!=hero_battle_opponent)
   throw std::runtime_error("Returned fleet battle decision changed before Begin");
  Observe_Orbit_Registry(registry,false,Read<unsigned>(mode,0x10),destination,hero_battle_opponent);
  hero_battle_ship=ship;
  tactical_begin_requested=true;tactical_campaign=mode;tactical_target=destination;tactical_requested_at=updates;
  tactical_point=point;tactical_button_held=true;tactical_down_tick=GetTickCount();tactical_down_render=renders;
  std::fprintf(stderr,"Fork space tactical begin input issued: planet=%u widget=565 native_picker=1 update=%u\n",tactical_target,updates);
  std::fflush(stderr);
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,tactical_point);
}
void Probe_Hero_Flight(unsigned updates,unsigned renders,unsigned ship,unsigned fleet,unsigned origin){
 static Fleet_Drag_Probe trip;
 static unsigned started=updates,previous=0,arrived=0;
 static bool complete=false;
 static unsigned hover=0,point=0;
 static DWORD hover_tick=0;
 if(complete)return;
 // Leave the prompt visible for the requested capture before pressing Begin.
 if(hover){
  if(updates<hover+4||GetTickCount()-hover_tick<75)return;
  Begin_Tracked_Ship_Battle(updates,renders,ship,trip.target_id,point);
  complete=true;
  return;
 }
 if(updates-started>2400)throw std::runtime_error("Returned ship did not finish travel");
 if(Handle_Production_Defense(updates,renders)||previous==updates)return;
 previous=updates;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 if(!trip.attempted){
  if(Returned_Hero_Roster(registry)!=std::vector<unsigned>{ship,fleet,origin})
   throw std::runtime_error("Returned ship changed fleet before departure");
  Trace_Assault_Galaxy(mode,"hero_origin");
 }
 if(!trip.arrived){
  // Slot zero can represent several fleets. Check the actual dragged
  // group instead of assuming this ship is its only member.
  Run_Fleet_Drag(updates,trip,nullptr,hero_neighbor,fleet,!hero_contested);
  if(!trip.queued&&!trip.stage)throw std::runtime_error("No visible route for the returned fleet");
  if(trip.origin_id!=origin||std::count(trip.units.begin(),trip.units.end(),ship)!=1)
   throw std::runtime_error("Dragged group omitted the returned ship");
  if(!trip.arrived)return;
 }
 if(!arrived){
  arrived=updates;
  Trace_Assault_Galaxy(mode,"hero_arrived");
  Trace_Hero_Timers(registry,"hero_arrived");
  engine::graphics::Request_Development_Stage_Capture();
  return;
 }
 if(hero_contested){
  const bool battle=engine::development::Background()&&engine::development::Environment("EAW_FORK_HERO_BATTLE")=="1"&&
   engine::development::Environment("EAW_FORK_ISOLATED_HERO")=="1"&&engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1";
  if(!Post_Invasion_Decision(registry,trip.target_id,0,updates,&point))return;
  auto* unit=collision::Find_Object_By_Id(registry,ship);
  auto* group=unit?Read<void*>(unit,0x2b0):nullptr;
  if(!group||Read<int>(unit,0x58)!=0||Read<int>(group,0x58)!=0||
     Read<void*>(group,0x2b0)!=collision::Find_Object_By_Id(registry,trip.target_id))
   throw std::runtime_error("Hero missing at contested orbit");
  Trace_Assault_Galaxy(mode,"hero_contested");
  std::fprintf(stderr,"Fork hero flight complete: ship=%u fleet=%u origin=%u destination=%u update=%u contested=1\n",
   ship,Read<unsigned>(group,0x50),origin,trip.target_id,updates);
  std::fflush(stderr);
  if(battle){
   hero_battle_opponent=Read<int>(leaf::Get_Item_470_If_Count_Positive_Entry(registry),8);
   hover=updates;hover_tick=GetTickCount();
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,point);
  }else complete=true;
  return;
 }
 if(updates<arrived+30)return;
 const auto now=Returned_Hero_Roster(registry);
 if(now[0]!=ship||now[2]!=trip.target_id||!Current().Input_Enabled||
    Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1)
  throw std::runtime_error("Hero arrival did not settle");
 Trace_Assault_Galaxy(mode,"hero_docked");
 std::fprintf(stderr,"Fork hero flight complete: ship=%u fleet=%u origin=%u destination=%u update=%u\n",
  ship,now[1],origin,trip.target_id,updates);
 std::fflush(stderr);complete=true;
}
}
// Observe actual UI orders and ordinary simulation state; never change eligibility.
void Probe_Fork_Production(unsigned updates,unsigned renders){
 static const bool captured=engine::development::Environment("EAW_FORK_CAPTURED_PLANET_PRODUCTION")=="1";
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_PRODUCTION")=="1";
 static const bool rebuild=engine::development::Environment("EAW_FORK_REBUILD_BARRACKS")=="1";
 static const bool batch=engine::development::Environment("EAW_FORK_PRODUCTION_PAIR")=="1";
 static const bool checkpoint=batch&&engine::development::Environment("EAW_FORK_QUEUE_SAVE")=="1";
 static const auto station=engine::development::Environment("EAW_FORK_STATION");
 static const bool upgrade=station=="buy";
 static const bool frigate=station=="frigate";
 static const auto haven_mode=engine::development::Environment("EAW_FORK_HAVEN");
 static const bool income_order=enabled&&haven_mode=="vergesso"&&engine::development::Environment("EAW_FORK_DAY_TEN")=="save";
 static const bool haven=enabled&&(haven_mode=="load"||haven_mode=="outpost"||income_order);
 static const bool reconstruct=haven&&haven_mode=="load"&&engine::development::Environment("EAW_FORK_RECONSTRUCT")=="1";
 static const bool replace=enabled&&Replace_Byss_Wing();
 static const bool rebel=enabled&&(haven||replace||!station.empty()||engine::development::Environment("EAW_FORK_REBEL_ORDER")=="1");
 if(queue_check==Queue_Check::Save||(rebel&&queue_check==Queue_Check::Idle))return;
 if(!enabled||(!replace&&!haven&&updates<900)||(captured&&!Fork_Captured_Production_Ready())||(rebuild&&!sale_restored)||(batch&&!recruits_restored))return;
 static const bool finish_build=engine::development::Environment("EAW_FORK_PRODUCTION_COMPLETE")=="1";
 static std::vector<unsigned> existing_buildings;
 static unsigned stage=0,started=0,at_render=0;static int type_id=-1,category=-1,initial_count=0;
 static void* planet=nullptr;static void* type=nullptr;static void* record=nullptr;static LPARAM point=0;static float before=0,charged=0;static bool order_event=false;
 if(stage==7&&queue_check!=Queue_Check::StationPanel)return;
 auto* bar=engine::ui::Peek_Command_Bar();auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto queues=[&](){return static_cast<char*>(Read<void*>(planet,0xd0));};
 auto queue=[&](){return reinterpret_cast<DynamicVectorClass<void*>*>(queues()+8+category*0x18);};
 auto move_to=[&](void* widget)->bool{
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return false;
  auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);
  if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return false;
  float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)return false;
  point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;return true;
 };
 auto matching_event=[&](bool cancel){for(auto* e=events::Outgoing_Field<events::Event_Queue>()->First;e;e=e->Next)if(e->Type==7){auto* p=static_cast<ProductionEventClass*>(e);if(p->Field_0x48==type_id&&p->Field_0x4c==static_cast<int>(Read<unsigned>(planet,0x50))&&bool(p->Flag_0x54)==cancel)return true;}return false;};
 // The first render after construction can still display the 99% queue
 // icon. Compare the actual production buttons after the panel refreshes.
 static const bool recruit=rebuild&&engine::development::Environment("EAW_FORK_RECRUIT")=="1";
 static bool recruiting=false;
 static unsigned walker=0;
 static std::vector<unsigned> companies;
 static void* first_order=nullptr;
 static unsigned next_order=0;
 static std::vector<int> before_choices;
 static unsigned completed_at=0,replacement=0;
 static const bool shipyard=batch&&engine::development::Environment("EAW_FORK_SHIPYARD")=="1";
 static bool at_shipyard=false;
 static void* surface_type=nullptr;
 static unsigned ground_done=0,ship_done=0;
 static bool inspect_panel=false;
 auto open_shipyard=[&](){
   Observe_Shipyard(planet,inspect_panel?"panel":"before");
   started=updates;
   if(Read<unsigned char>(bar,0x21ac)){at_render=renders;stage=22;return;}
   // The dial can own the visible tab even if its child is hidden.
   // Pick the actual tab face in the 1280x720 development viewport.
   RECT client{};GetClientRect(Current().Window,&client);
   float pixel[2]{client.right*259.f/1280.f,client.bottom*630.f/720.f};
   void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   int kind=hit?Read<int>(hit,0xa8):-1;
   std::fprintf(stderr,"Fork shipyard tab: kind=%d event=%d x=%.0f y=%.0f update=%u\n",kind,hit?Read<int>(hit,0xa4):-1,pixel[0],pixel[1],updates);
   std::fflush(stderr);
   if(!hit||(kind!=69&&kind!=71))throw std::runtime_error("Missing orbital production dial");
   point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;
   stage=21;return;
 };
 // Rebuild the three squadrons in the order lost at Byss. Each click
 // goes through the ordinary orbital dial and game production event.
 static constexpr unsigned replacements[]{2693757660u,590745748u,590745748u};
 static unsigned ordered=0;
 if(queue_check==Queue_Check::RebelReady||queue_check==Queue_Check::StationPanel){
  inspect_panel=queue_check==Queue_Check::StationPanel;
  planet=Read<void*>(bar,0x2150);
  if(!rebel||!planet||Read<unsigned>(planet,0x50)!=(income_order?27u:(replace||haven)?24u:5u)||Read<int>(player,0x4c)!=0||
     Read<int>(planet,0x58)!=0||!queues()||Read<int>(queues(),0x18)||Read<int>(queues(),0x30))
   throw std::runtime_error("Expected a free Rebel production panel");
  queue_check=Queue_Check::Running;
  open_shipyard();return;
 }
 if(queue_check==Queue_Check::ShipyardReady){
  if(!shipyard)throw std::runtime_error("Missing shipyard observer");
  planet=Read<void*>(bar,0x2150);category=1;
  if(!planet||Read<unsigned>(planet,0x50)!=5||!queues()||queue()->ActiveCount!=1)
   throw std::runtime_error("Missing restored orbital order");
  auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(queues()+8);
  if(ground->ActiveCount!=1)throw std::runtime_error("Missing simultaneous ground order");
  first_order=ground->Vector[0];record=queue()->Vector[0];
  surface_type=static_cast<engine::production::Construction_Record*>(first_order)->Type;
  type=static_cast<engine::production::Construction_Record*>(record)->Type;
  companies=Surface_Companies(planet,surface_type);
  if(companies.size()!=1)throw std::runtime_error("Surface order completed prematurely");
  stage=4;started=updates;at_shipyard=true;queue_check=Queue_Check::Running;return;
 }
 if((shipyard||rebel)&&stage==21){
  if(renders<=at_render+1)return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  at_render=renders;stage=22;return;
 }
 if((shipyard||rebel)&&stage==22){
  if(updates>started+40)throw std::runtime_error("Orbital production panel did not open");
  if(renders<=at_render+4||!Read<unsigned char>(bar,0x21ac))return;
  const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
  auto* directory=foundation::Type_Directory_Field<void,0>();
  int best=0;unsigned selected=0;
  for(unsigned id=10;id<=last;++id){
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
   const int candidate=static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
   if(candidate<0||candidate>=foundation::Type_Directory_Count(directory))continue;
   auto* def=foundation::Type_Directory_Element_As<void>(directory,candidate);
   if(!def)continue;
   const auto state=Read<int>(widget,0x5f0);
   auto bit=[&](int n){return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(def),n,-1);};
   const int rank=bit(0x61)?3:bit(0x5e)?2:bit(0x5c)?1:0;
   const bool eligible=state!=4&&state!=5&&leaf::Can_Produce_Type_WC(player,def,planet,1,0,nullptr,nullptr);
   std::fprintf(stderr,"Fork shipyard choice: widget=%u type=%d crc=%u name=%s state=%d kind=%d eligible=%d\n",id,candidate,Read<unsigned>(def,0x11c),
     reinterpret_cast<const game_stl::String*>(static_cast<char*>(def)+0xf8)->c_str(),state,rank,int(eligible));
   if(eligible&&rank>best&&(!reconstruct||Read<unsigned>(def,0x11c)==1939839916u)&&(!replace||Read<unsigned>(def,0x11c)==replacements[ordered])&&(!upgrade||Read<unsigned>(def,0x11c)==3935750678u)&&
      (!income_order||Read<unsigned>(def,0x11c)==2693757660u)&&(!frigate||Read<unsigned>(def,0x11c)==158889090u)){
    best=rank;selected=id;type=def;type_id=candidate;
   }
  }
  std::fflush(stderr);
  if(inspect_panel&&frigate)queue_check=Queue_Check::StationViewed;
  if(inspect_panel&&!frigate){
   engine::graphics::Request_Development_Stage_Capture();
   if(haven){
    std::fprintf(stderr,"Fork haven panel: planet=24 level=%u update=%u\n",Read<unsigned>(Read<void*>(planet,0xb8),0x148),updates);
    std::fflush(stderr);
   }
   queue_check=Queue_Check::StationViewed;planet=nullptr;type=nullptr;stage=7;return;
  }
  if(!selected||!move_to(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(selected))))throw std::runtime_error("No eligible orbital production control");
  category=1;initial_count=replace?static_cast<int>(ordered):0;order_event=false;
  if(queue()->ActiveCount!=initial_count)throw std::runtime_error("Unexpected orbital production count");
  if(rebel){
   before=Read<float>(player,0x70);
   std::fprintf(stderr,"Fork rebel quote: widget=%u type=%d cost=%u credits=%.2f update=%u\n",
      selected,type_id,leaf::Get_Type_Cost_VS(type,planet),before,updates);
   engine::graphics::Request_Development_Stage_Capture();
  }
  std::fprintf(stderr,"Fork shipyard selected: type=%d widget=%u kind=%d update=%u\n",type_id,selected,best,updates);
  stage=1;return;
 }
 if(replace&&stage==4){
  if(updates<started+5)return;
  if(queue()->ActiveCount!=initial_count+1||queue()->Vector[initial_count]!=record)
   throw std::runtime_error("Replacement order lost its queue position");
  Observe_Shipyard(planet,"replacement");
  engine::graphics::Request_Development_Stage_Capture();
  ++ordered;started=updates;at_render=renders;
  record=type=nullptr;
  stage=ordered<std::size(replacements)?22:24;
  return;
 }
 if(replace&&stage==24){
  static int count=3;
  static unsigned next=0;
  if(updates>started+2400)throw std::runtime_error("Replacement delivery timed out");
  if(Handle_Production_Defense(updates,renders))return;
  auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);
  if(collision::Find_Object_By_Id(registry,24)!=planet||queue()->ActiveCount>count)
   throw std::runtime_error("Changed Tatooine order or planet");
  if(queue()->ActiveCount!=count||updates>=next){
   const bool delivered=queue()->ActiveCount<count;
   count=queue()->ActiveCount;
   Observe_Shipyard(planet,delivered?"delivery":"progress");
   if(delivered)engine::graphics::Request_Development_Stage_Capture();
   next=updates+90;
   if(!count)completed_at=updates;
  }
  if(count||updates<completed_at+30)return;
  Observe_Shipyard(planet,"assembled",&replacement_squadrons);
  if(replacement_squadrons.size()!=3)throw std::runtime_error("Missing replacement squadrons");
  std::fprintf(stderr,"Fork replacement ready: planet=24 orders=%u update=%u\n",ordered,updates);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  planet=nullptr;stage=7;queue_check=Queue_Check::Save;return;
 }
 static bool relief_sent=false;
 if(reconstruct&&stage==25){
  if(updates>started+1800)throw std::runtime_error("Tatooine relief did not settle");
  if(!Relieve_Tatooine(updates,renders))return;
  if(Read<void*>(bar,0x2150)!=planet)throw std::runtime_error("Tatooine is no longer selected");
  at_shipyard=false;type=record=nullptr;stage=0;queue_check=Queue_Check::RebelReady;return;
 }
 const bool expand=haven_mode=="outpost"&&upgrade;
 if((reconstruct||expand)&&stage==4){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(!mode||collision::Find_Object_By_Id(Read<void*>(mode,0x18),24)!=planet||Read<int>(planet,0x58)!=0)
   throw std::runtime_error("Lost Tatooine during station construction");
  if(updates>started+4000)throw std::runtime_error("Station construction timed out");
  if(Handle_Production_Defense(updates,renders))return;
  if(expand){
   static unsigned due=0,last=0;
   const auto frame=Read<unsigned>(mode,0x10),boundary=Read<unsigned>(mode,0x36c);
   if(frame!=last&&(!due||frame+1==due||boundary!=due)){
    std::fprintf(stderr,"Fork station economy: frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
      frame,Read<unsigned>(mode,0x368),boundary,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
      leaf::Sum_Production_Income_UD(mode,player,0));
    std::fflush(stderr);due=boundary;last=frame;
   }
  }
  static unsigned next=0;
  if(queue()->ActiveCount){
   if(queue()->ActiveCount!=1||queue()->Vector[0]!=record)
    throw std::runtime_error("Tatooine station order changed");
   if(!at_shipyard||updates>=next){
    Observe_Shipyard(planet,at_shipyard?"building":"ordered");
    next=updates+30;at_shipyard=true;
   }
   return;
  }
  auto* pack=Read<void*>(planet,0xb8);
  if(!at_shipyard||Read<unsigned>(pack,0x148)!=(expand?2u:1u)||Read<void*>(pack,0x140)!=type||Read<int>(pack,0x13c)!=0)
  {
   Trace_Assault_Galaxy(mode,"interruption");
   Observe_Orbit_Registry(Read<void*>(mode,0x18),false,Read<unsigned>(mode,0x10),24,1);
   std::fprintf(stderr,"Fork outpost interrupted: level=%u station_owner=%d credits=%.2f frame=%u\n",
    Read<unsigned>(pack,0x148),Read<int>(pack,0x13c),Read<float>(player,0x70),Read<unsigned>(mode,0x10));
   if(expand){
    if(!at_shipyard||Read<unsigned>(pack,0x148)||Read<void*>(pack,0x140)||Read<int>(pack,0x13c)!=-1)
     throw std::runtime_error("Station upgrade ended without delivery or station loss");
    Trace_Haven_State(Read<void*>(mode,0x18),"blockade");
    engine::graphics::Request_Development_Stage_Capture();
    completed_at=updates;record=type=nullptr;stage=27;return;
   }
   if(relief_sent||Read<unsigned>(pack,0x148)!=0||Read<int>(pack,0x13c)!=-1)
    throw std::runtime_error("Unexpected interruption of Tatooine reconstruction");
   auto* enemy=collision::Find_Object_By_Id(Read<void*>(mode,0x18),179);
   auto* fleet=enemy?Read<void*>(enemy,0x2b0):nullptr;
   if(!fleet||Read<int>(fleet,0x58)!=1||Read<void*>(fleet,0x2b0)!=planet)
    throw std::runtime_error("Missing Imperial ship after station cancellation");
   engine::graphics::Request_Development_Stage_Capture();
   relief_sent=true;record=type=nullptr;stage=25;started=updates;return;
  }
  Observe_Shipyard(planet,"delivered");
  if(expand){
   Trace_Assault_Galaxy(mode,"delivered");
   completed_at=updates;record=nullptr;stage=26;return;
  }
  engine::graphics::Request_Development_Stage_Capture();
  record=type=planet=nullptr;queue_check=Queue_Check::Save;stage=7;return;
 }
 if(expand&&(stage==26||stage==27)){
  if(updates>completed_at+900)throw std::runtime_error("Station panel refresh timed out");
  if(Handle_Production_Defense(updates,renders))return;
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  auto* registry=Read<void*>(mode,0x18);
  if(stage==27){
   static unsigned last_frame=0;
   if(last_frame==Read<unsigned>(mode,0x10))return;
   last_frame=Read<unsigned>(mode,0x10);
   bool arrived=true;
   for(unsigned id:{65u,295u}){
    auto* fleet=collision::Find_Object_By_Id(registry,id);
    if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||Read<int>(fleet,0x58)!=0)
     throw std::runtime_error("Missing fleet after Tatooine defense");
    auto* target=::gameobject::Fleet_Target(nullptr,fleet);
    auto* parent=Read<void*>(fleet,0x2b0);
    if(target||!parent)arrived=false;
    std::fprintf(stderr,"Fork outpost retreat: frame=%u fleet=%u parent=%u target=%u\n",
      Read<unsigned>(mode,0x10),id,parent?Read<unsigned>(parent,0x50):0x3fffffu,target?Read<unsigned>(target,0x50):0x3fffffu);
   }
   if(!arrived)return;
  }
  if(updates<completed_at+45)return;
  Trace_Assault_Galaxy(mode,"settled");
  Trace_Haven_State(registry,stage==26?"expanded":"settled");
  auto* directory=foundation::Type_Directory_Field<void,0>();
  for(int i=0;i<foundation::Type_Directory_Count(directory);++i){
   auto* def=foundation::Type_Directory_Element_As<void>(directory,i);
   if(!def||Read<unsigned>(def,0x11c)!=2029742590u)continue;
   std::fprintf(stderr,"Fork hero definition: name=%s named=%u generic=%u tied=%u\n",
    reinterpret_cast<const game_stl::String*>(static_cast<char*>(def)+0xf8)->c_str(),
    unsigned(Read<unsigned char>(def,0x13)),unsigned(Read<unsigned char>(def,0x14)),unsigned(Read<void*>(def,0x2008)!=nullptr));
  }
  planet=type=nullptr;queue_check=Queue_Check::StationPanel;stage=7;return;
 }
 if(frigate&&stage==4){
  if(!at_shipyard){
   Observe_Shipyard(planet,"ordered");started=updates;at_shipyard=true;
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(updates>started+4000)throw std::runtime_error("Frigate construction did not finish");
  static bool sampled=false;
  if(queue()->ActiveCount){
   if(queue()->ActiveCount!=1||queue()->Vector[0]!=record)throw std::runtime_error("Frigate order changed");
   if(updates>=started+30&&!sampled){Observe_Shipyard(planet,"building");sampled=true;}
   return;
  }
  Observe_Shipyard(planet,"delivered");
  engine::graphics::Request_Development_Stage_Capture();
  record=nullptr;completed_at=updates;stage=9;return;
 }
 if(frigate&&stage==9){
  if(updates<completed_at+45)return;
  Observe_Shipyard(planet,"settled");
  planet=type=nullptr;queue_check=Queue_Check::Save;stage=7;return;
 }
 if(rebel&&stage==4){
  if(queue()->ActiveCount!=1||queue()->Vector[0]!=record)throw std::runtime_error("Lost Rebel production before save");
  if(!at_shipyard){
   Observe_Shipyard(planet,"ordered");
   at_shipyard=true;started=updates;
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(updates<started+30)return;
  planet=type=record=nullptr;
  queue_check=Queue_Check::Save;stage=7;return;
 }
 if(shipyard&&stage==4){
  if(updates>started+3600)throw std::runtime_error("Shipyard order did not finish");
  auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(queues()+8);
  if(!at_shipyard){
   Observe_Shipyard(planet,"ordered");engine::graphics::Request_Development_Stage_Capture();
   at_shipyard=true;
   if(engine::development::Environment("EAW_FORK_SHIPYARD_SAVE")=="1"){
    if(ground->ActiveCount!=1||ground->Vector[0]!=first_order||queue()->ActiveCount!=1||queue()->Vector[0]!=record)
     throw std::runtime_error("Both orders must be in progress before saving");
    first_order=record=planet=surface_type=type=nullptr;
    queue_check=Queue_Check::Save;return;
   }
  }
  if(ground->ActiveCount){
   if(ground_done||ground->ActiveCount!=1||ground->Vector[0]!=first_order)throw std::runtime_error("Changed surface order");
  }else if(!ground_done){
   ground_done=updates;
   auto current=Surface_Companies(planet,surface_type);
   if(current.size()!=2||current[0]!=companies[0])throw std::runtime_error("Lost concurrent infantry");
   companies=current;
   Observe_Shipyard(planet,"ground");engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork shipyard infantry: previous=%u delivered=%u update=%u\n",current[0],current[1],updates);
  }
  if(queue()->ActiveCount){
   if(ship_done||queue()->ActiveCount!=1||queue()->Vector[0]!=record)throw std::runtime_error("Changed space order");
  }else if(!ship_done){
   ship_done=updates;Observe_Shipyard(planet,"orbital");engine::graphics::Request_Development_Stage_Capture();
  }
  if(!ground_done||!ship_done||updates<ground_done+30||updates<ship_done+30)return;
  const bool keep=engine::development::Environment("EAW_FORK_CRUISER_SAVE")=="1";
  Observe_Shipyard(planet,"settled",keep?&delivery_ids:nullptr);engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork shipyard complete: ground=%u space=%u update=%u\n",ground_done,ship_done,updates);
  if(keep){
   if(delivery_ids.size()!=2||companies.size()!=2)throw std::runtime_error("Missing shipyard deliveries");
   delivery_ids.push_back(companies.back());
   first_order=record=planet=surface_type=type=nullptr;
   queue_check=Queue_Check::Save;
  }
  std::fflush(stderr);stage=7;return;
 }
 if(queue_check==Queue_Check::SingleReady){
  planet=Read<void*>(bar,0x2150);category=0;
  if(!planet||Read<unsigned>(planet,0x50)!=5||!queues()||queue()->ActiveCount!=1)
   throw std::runtime_error("Expected one order after cancellation");
  record=queue()->Vector[0];
  type=static_cast<engine::production::Construction_Record*>(record)->Type;
  companies=Surface_Companies(planet,type);
  if(companies.size()!=1)throw std::runtime_error("Cancellation produced a company before reload");
  if(shipyard){
   queue_check=Queue_Check::Running;
   surface_type=type;first_order=record;record=nullptr;type=nullptr;
   auto* rows=Read<Planet_Record*>(bar,0xde0);
   for(int i=0;i<Read<int>(bar,0xde8);++i){
    auto* body=rows[i].Object;auto* data=body?Read<void*>(body,0xb8):nullptr;
    if(!data||!Read<unsigned char>(data,0x2c9))continue;
    std::fprintf(stderr,"Fork shipyard planet: id=%u name=%s owner=%d station=%d level=%u\n",Read<unsigned>(body,0x50),
     reinterpret_cast<const game_stl::String*>(static_cast<char*>(Read<void*>(body,0x298))+0xf8)->c_str(),Read<int>(body,0x58),Read<int>(data,0x13c),Read<unsigned>(data,0x148));
   }
   open_shipyard();return;
  }
  started=updates;completed_at=0;queue_check=Queue_Check::Single;return;
 }
 if(queue_check==Queue_Check::Single){
  if(updates>started+480)throw std::runtime_error("Remaining order never completed");
  if(queue()->ActiveCount){
   if(completed_at||queue()->ActiveCount!=1||queue()->Vector[0]!=record)
    throw std::runtime_error("Remaining queue changed unexpectedly");
   return;
  }
  if(!completed_at){completed_at=updates;record=nullptr;}
  if(updates<completed_at+30)return;
  auto current=Surface_Companies(planet,type);
  if(current.size()!=2||current[0]!=companies[0])throw std::runtime_error("Expected a single new company");
  Observe_Queue(planet,"finished",0);
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork cancel complete: previous=%u delivered=%u finished=%u update=%u\n",
               current[0],current[1],completed_at,updates);
  std::fflush(stderr);stage=7;queue_check=Queue_Check::Idle;return;
 }
 if(queue_check==Queue_Check::Hover||queue_check==Queue_Check::Sent){
  if(updates>started+60)throw std::runtime_error("Production cancellation timed out");
  if(queue_check==Queue_Check::Hover){
   if(renders<=at_render+1)return;
   if(queue()->ActiveCount!=2||queue()->Vector[0]!=first_order||queue()->Vector[1]!=record)
    throw std::runtime_error("Queue changed before cancellation");
   charged=Read<float>(player,0x70);
   SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);
   SendMessageA(Current().Window,WM_RBUTTONUP,0,point);
   int events_found=0;
   for(auto* e=events::Outgoing_Field<events::Event_Queue>()->First;e;e=e->Next)if(e->Type==7){
    auto* p=static_cast<ProductionEventClass*>(e);
    if(p->Field_0x48!=type_id||p->Field_0x4c!=5||!p->Flag_0x54||p->Field_0x58!=0||p->Field_0x5c!=0)
     throw std::runtime_error("Cancellation did not target the first surface order");
    ++events_found;
   }
   if(events_found!=1)throw std::runtime_error("Expected one cancellation event");
   std::fprintf(stderr,"Fork cancel queued: type=%d widget=85 planet=5 category=0 index=0 credits=%.2f update=%u\n",type_id,charged,updates);
   std::fflush(stderr);queue_check=Queue_Check::Sent;return;
  }
  if(queue()->ActiveCount==2)return;
  if(queue()->ActiveCount!=1||queue()->Vector[0]!=record)
   throw std::runtime_error("Cancellation displaced the waiting order");
  Observe_Queue(planet,"refunded",1);
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork cancel refund: retained=1 credits=%.2f refund=%.2f update=%u\n",
               Read<float>(player,0x70),Read<float>(player,0x70)-charged,updates);
  std::fflush(stderr);planet=nullptr;type=nullptr;first_order=nullptr;record=nullptr;
  queue_check=Queue_Check::Save;return;
 }
 if(queue_check==Queue_Check::Ready){
  // Resolve both records again in the new mode. No pointer from the
  // writer is an identity in a restored campaign.
  planet=Read<void*>(bar,0x2150);category=0;
  if(!planet||Read<unsigned>(planet,0x50)!=5||!Read<void*>(planet,0xd0)||queue()->ActiveCount!=2)
   throw std::runtime_error("Restored planet does not have both orders");
  first_order=queue()->Vector[0];record=queue()->Vector[1];
  type=static_cast<engine::production::Construction_Record*>(first_order)->Type;
  companies=Surface_Companies(planet,type);
  if(companies.size()!=1)throw std::runtime_error("Unexpected company before queue resumption");
  if(engine::development::Environment("EAW_FORK_CANCEL_SAVE")=="1"){
   // Ground queue slots occupy the second bank. Match the actual type
   // before projecting the head widget and using the normal right click.
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x55));
   if(!widget)throw std::runtime_error("Missing surface queue widget");
   type_id=static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
   auto* directory=foundation::Type_Directory_Field<void,0>();
   if(type_id<0||type_id>=foundation::Type_Directory_Count(directory)||
      foundation::Type_Directory_Element_As<void>(directory,type_id)!=type||!move_to(widget))
    throw std::runtime_error("Head production widget does not match the active order");
   started=updates;queue_check=Queue_Check::Hover;return;
  }
  started=updates;stage=4;queue_check=Queue_Check::Running;return;
 }
 if(rebuild&&(stage==0||stage==8)){
  if(stage==8&&updates<completed_at+30)return;
  if(stage==8){
   auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   auto* object=collision::Find_Object_By_Id(Read<void*>(mode,0x18),replacement);
   if(!object||Read<void*>(object,0x298)!=type||Read<void*>(object,0x2b0)!=planet||
      Read<void*>(bar,0x2150)!=planet||queue()->ActiveCount)
    throw std::runtime_error("Completed barracks or selected planet changed during refresh");
  }
  const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
  for(unsigned id=10;id<=last;++id){
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
   int candidate=static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
   if(candidate<0||candidate>=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0>()))continue;
   if(stage==0){before_choices.push_back(candidate);continue;}
   if(std::find(before_choices.begin(),before_choices.end(),candidate)!=before_choices.end())continue;
   auto* definition=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0>(),candidate);
   const auto state=Read<int>(widget,0x5f0);
   if(!definition||state==4||state==5||!leaf::Can_Produce_Type_WC(player,definition,planet,1,0,nullptr,nullptr)||!move_to(widget))continue;
   std::fprintf(stderr,"Fork rebuild choice: building=%u widget=%u type=%d name=%s queue=0 update=%u\n",
      replacement,id,candidate,reinterpret_cast<const game_stl::String*>(static_cast<char*>(definition)+0xf8)->c_str(),updates);
   if(recruit){
    if(std::strcmp(reinterpret_cast<const game_stl::String*>(static_cast<char*>(definition)+0xf8)->c_str(),"IMPERIAL_STORMTROOPER_SQUAD"))
     throw std::runtime_error("Expected a Stormtrooper squad button after construction");
    type_id=candidate;type=definition;
   }
   stage=9;return;
  }
  if(stage==8){
   if(updates>completed_at+120)throw std::runtime_error("No new eligible button after rebuilding the barracks");
   return;
  }
 }
 if(stage==9){
  if(renders<=at_render+2)return;
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork rebuild refreshed: building=%u update=%u\n",replacement,updates);
  std::fflush(stderr);at_render=renders;stage=recruit?10:7;return;
 }
 auto surface=[&](){return reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8);};
 if(stage==10){
  if(renders<=at_render+3)return;
  category=(Read<unsigned>(type,0xf0c)||leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5f,-1))?0:1;
  if(queue()->ActiveCount||surface()->ActiveCount!=1||!surface()->Vector||!surface()->Vector[0])
   throw std::runtime_error("Recruitment expected one landed walker company and an empty queue");
  walker=Read<unsigned>(surface()->Vector[0],0x50);
  before=Read<float>(player,0x70);order_event=false;record=nullptr;started=updates;recruiting=true;
  std::fprintf(stderr,"Fork recruit start: planet=5 barracks=%u walker=%u type=%d category=%d credits=%.2f update=%u\n",
     replacement,walker,type_id,category,before,updates);
  stage=1;return;
 }
 if(stage==0){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
  planet=Read<void*>(bar,0x2150);if(!planet||!Read<void*>(planet,0xd0))throw std::runtime_error("Production probe has no selected planet queues");
  const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
  for(unsigned id=10;id<=last;++id){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget)continue;const auto candidate=static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));if(candidate<0||candidate>=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0>()))continue;
   const auto state=Read<int>(widget,0x5f0);std::fprintf(stderr,"Fork production candidate: widget=%u type=%d state=%d flags=%u\n",id,candidate,state,unsigned(Read<unsigned char>(widget,0xc0)));std::fflush(stderr);if(state==4||state==5)continue;
   auto* definition=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0>(),candidate);if(finish_build&&!batch&&(!definition||!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(definition),0x5f,-1)))continue;
   if(batch&&(!finish_build||!definition||Read<unsigned>(planet,0x50)!=5||
      std::strcmp(reinterpret_cast<const game_stl::String*>(static_cast<char*>(definition)+0xf8)->c_str(),"IMPERIAL_STORMTROOPER_SQUAD")))continue;
   if(rebuild&&(!finish_build||!definition||Read<unsigned>(planet,0x50)!=5||
      std::strcmp(reinterpret_cast<const game_stl::String*>(static_cast<char*>(definition)+0xf8)->c_str(),"E_GROUND_BARRACKS")))continue;
   if(!definition||!leaf::Can_Produce_Type_WC(player,definition,planet,1,0,nullptr,nullptr))continue;
   const bool space=Read<unsigned>(definition,0xf0c)||leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(definition),0x5f,-1);category=space?0:1;if(queue()->ActiveCount!=0||!move_to(widget))continue;
   if(batch){
    if(checkpoint)Observe_Queue(planet,"before",0);
    companies=Surface_Companies(planet,definition);
    if(companies.size()!=1)throw std::runtime_error("Expected one existing infantry company");
   }
   type=definition;type_id=candidate;initial_count=queue()->ActiveCount;
   if(finish_build){auto* buildings=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0x150);for(int i=0;i<buildings->ActiveCount;++i)if(buildings->Vector[i])existing_buildings.push_back(Read<unsigned>(buildings->Vector[i],0x50));}before=Read<float>(player,0x70);stage=1;started=updates;
   std::fprintf(stderr,"Fork production approach: planet=%u type=%d name=%s widget=%u category=%d credits=%.2f update=%u\n",Read<unsigned>(planet,0x50),type_id,reinterpret_cast<const game_stl::String*>(static_cast<char*>(type)+0xf8)->c_str(),id,category,before,updates);std::fflush(stderr);return;
  }
  throw std::runtime_error("Production probe found no naturally eligible pickable build button with an empty queue");
 }
 if(updates>started+(finish_build?1400u:240u))throw std::runtime_error("Production UI order/cancel failed to finish within its normal-update budget");
 if(stage==1&&renders>at_render+1){
  if(batch){
   // The campaign day can roll over while an earlier order is active.
   before=Read<float>(player,0x70);
   std::fprintf(stderr,"Fork pair balance: prior=%d credits=%.2f update=%u\n",initial_count,before,updates);
  }
  auto* hovered=Read<void*>(bar,0x21a0);std::fprintf(stderr,"Fork production down: hovered_kind=%d hovered_event=%d update=%u\n",hovered?Read<int>(hovered,0xa8):-1,hovered?Read<int>(hovered,0xa4):-1,updates);std::fflush(stderr);SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);order_event=matching_event(false);std::fprintf(stderr,"Fork production down returned: event=%u count=%d update=%u\n",unsigned(order_event),queue()->ActiveCount,updates);std::fflush(stderr);stage=2;at_render=renders;return;}
 if(stage==2&&renders>at_render){SendMessageA(Current().Window,WM_LBUTTONUP,0,point);if(!order_event&&!matching_event(false))throw std::runtime_error("Production UI click did not queue the matching native type7 event");stage=3;std::fprintf(stderr,"Fork production UI order queued: type=%d update=%u\n",type_id,updates);std::fflush(stderr);return;}
 if(stage==3){auto* q=queue();if(q->ActiveCount==initial_count+1){auto* item=static_cast<engine::production::Construction_Record*>(q->Vector[initial_count]);if(item->Type!=type||item->Building!=static_cast<int>(Read<unsigned>(planet,0x50))||item->Player!=static_cast<unsigned>(Read<int>(player,0x4c)))throw std::runtime_error("Production order published a mismatched construction record");record=item;charged=Read<float>(player,0x70);if(!Read<unsigned char>(player,0x62)&&!(charged<before))throw std::runtime_error("Construction did not charge player credits");
  if((batch||rebel)&&before-charged!=item->Cost)throw std::runtime_error("Unexpected production order debit");
  stage=4;at_render=renders;std::fprintf(stderr,"Fork production queue verified: type=%d category=%d count=%d cost=%.2f time=%.2f credits=%.2f update=%u\n",type_id,category,q->ActiveCount,item->Cost,item->Time,charged,updates);std::fflush(stderr);}return;}
 if(stage==4&&batch){
  auto* q=queue();
  if(!first_order){
   if(updates<started+10||renders<=at_render+3)return;
   if(q->ActiveCount!=1||q->Vector[0]!=record)throw std::runtime_error("First construction record disappeared");
   first_order=record;initial_count=1;order_event=false;stage=1;return;
  }
  if(q->ActiveCount==2){
   if(q->Vector[0]!=first_order||q->Vector[1]!=record||record==first_order)
    throw std::runtime_error("Second order displaced or aliased the first");
   if(checkpoint&&queue_check==Queue_Check::Idle&&updates>=started+90){
    Observe_Queue(planet,"pending",2);
    engine::graphics::Request_Development_Stage_Capture();
    planet=nullptr;type=nullptr;first_order=nullptr;record=nullptr;
    queue_check=Queue_Check::Save;
   }
   return;
  }
  if(q->ActiveCount==1){
   if(q->Vector[0]!=record)throw std::runtime_error("Wrong construction record promoted");
   if(next_order)return;
   auto* promoted=static_cast<engine::production::Construction_Record*>(record);
   auto current=Surface_Companies(planet,type);
   if(current.size()!=2||current[0]!=companies[0]||promoted->Remaining<=0||promoted->Remaining>promoted->Time)
    throw std::runtime_error("First company or second countdown missing");
   next_order=updates;companies=current;
   if(queue_check==Queue_Check::Running)Observe_Queue(planet,"promoted",1);
   std::fprintf(stderr,"Fork pair promoted: previous=%u first=%u remaining=%.3f update=%u\n",
       current[0],current[1],promoted->Remaining,updates);
   engine::graphics::Request_Development_Stage_Capture();
   return;
  }
  if(q->ActiveCount||!next_order)throw std::runtime_error("Production pair did not advance in order");
  completed_at=updates;stage=13;return;
 }
 if(stage==13){
  if(updates<completed_at+30)return;
  auto current=Surface_Companies(planet,type);
  if(current.size()!=3||current[0]!=companies[0]||current[1]!=companies[1]||queue()->ActiveCount)
   throw std::runtime_error("Completed company identities or queue changed");
  engine::graphics::Request_Development_Stage_Capture();
  if(queue_check==Queue_Check::Running)Observe_Queue(planet,"finished",0);
  std::fprintf(stderr,"Fork pair complete: previous=%u first=%u second=%u credits=%.2f finished=%u update=%u\n",
    current[0],current[1],current[2],Read<float>(player,0x70),completed_at,updates);
  std::fflush(stderr);stage=7;return;
 }
 if(stage==4&&recruiting){
  if(queue()->ActiveCount)return;
  auto* ground=surface();
  if(ground->ActiveCount!=2||!ground->Vector)
   throw std::runtime_error("Recruitment queue emptied without a second surface company");
  for(int i=0;i<2;++i){
   auto* transport=ground->Vector[i];
   if(!transport)throw std::runtime_error("Null surface transport after production");
   const auto id=Read<unsigned>(transport,0x50);
   if(id==walker)continue;
   if(leaf::GameObject_Get_Effective_Type_OV(transport)!=type)
    throw std::runtime_error("New surface company does not match the order");
   Inspect_Recruits(planet,replacement,id,"produced");
  }
  if(recruits.Ids.empty())throw std::runtime_error("Recruitment did not produce new IDs");
  completed_at=updates;stage=11;return;
 }
 if(stage==11){
  if(updates<completed_at+30)return;
  if(queue()->ActiveCount||Read<void*>(bar,0x2150)!=planet)throw std::runtime_error("Recruitment did not settle");
  std::fprintf(stderr,"Fork recruit complete: barracks=%u root=%u credits=%.2f update=%u\n",
     replacement,recruits.Transport,Read<float>(player,0x70),updates);
  engine::graphics::Request_Development_Stage_Capture();
  stage=12;at_render=renders;return;
 }
 if(stage==12&&renders>at_render+3){recruits.Complete=true;stage=7;return;}
 if(stage==4&&finish_build){
  if(queue()->ActiveCount==initial_count){
   auto* buildings=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0x150);
   for(int i=0;i<buildings->ActiveCount;++i){auto* object=buildings->Vector[i];if(!object||Read<void*>(object,0x298)!=type||(Read<unsigned char>(object,0x3a0)&2)||Read<int>(object,0x58)!=Read<int>(player,0x4c)||Read<void*>(object,0x2b0)!=planet)continue;
    const auto id=Read<unsigned>(object,0x50);if(std::find(existing_buildings.begin(),existing_buildings.end(),id)!=existing_buildings.end())continue;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(collision::Find_Object_By_Id(Read<void*>(mode,0x18),id)!=object)throw std::runtime_error("Completed construction has no matching live registry object");
    if(captured)Verify_Fork_Captured_Construction(planet,object,type,updates);
    if(rebuild){
     auto* registry=Read<void*>(mode,0x18);
     auto* factory=collision::Find_Object_By_Id(registry,76);
     if(id==75||collision::Find_Object_By_Id(registry,75)||existing_buildings!=std::vector<unsigned>{76}||
        !factory||buildings->ActiveCount!=2||std::count(buildings->Vector,buildings->Vector+2,factory)!=1||
        Read<void*>(factory,0x2b0)!=planet||Read<int>(factory,0x58)!=Read<int>(player,0x4c))
      throw std::runtime_error("Rebuilding changed the factory or reused the sold barracks");
     std::fprintf(stderr,"Fork rebuild inventory: sold=75 absent=1 factory=76 new=%u type=%u credits=%.2f update=%u\n",
        id,Read<unsigned>(type,0x11c),Read<float>(player,0x70),updates);
     completed_at=updates;replacement=id;
    }
    stage=rebuild?8:7;std::fprintf(stderr,"Fork production build finished: planet=%u type=%d new_object=%u owner=%d buildings=%d update=%u\n",Read<unsigned>(planet,0x50),type_id,id,Read<int>(object,0x58),buildings->ActiveCount,updates);
    std::fprintf(stderr,"Fork production complete: ui_order=1 native_queue=1 build_finished=1 type=%d update=%u\n",type_id,updates);std::fflush(stderr);return;
   }
   throw std::runtime_error("Construction queue cleared without the expected new live locally owned building at its planet");
  }
  if(updates%200==0){auto* item=static_cast<engine::production::Construction_Record*>(queue()->Vector[0]);std::fprintf(stderr,"Fork production build waiting: type=%d remaining=%.3f update=%u\n",type_id,item->Remaining,updates);std::fflush(stderr);}return;
 }
 if(stage==4&&renders>at_render+10){
  bool present=false;for(int i=0;i<queue()->ActiveCount;++i)present|=queue()->Vector[i]==record;if(!present)throw std::runtime_error("Production record completed or disappeared before cancellation coverage");
  for(unsigned id=0x50;id<=0x59;++id){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(widget&&static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0))==type_id&&move_to(widget)){stage=5;return;}}
  return;
 }
 if(stage==5&&renders>at_render+1){SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);SendMessageA(Current().Window,WM_RBUTTONUP,0,point);if(!matching_event(true))throw std::runtime_error("Queue UI click did not create matching cancellation event");stage=6;std::fprintf(stderr,"Fork production cancel queued: type=%d update=%u\n",type_id,updates);std::fflush(stderr);return;}
 if(stage==6&&queue()->ActiveCount==initial_count){const auto refunded=Read<float>(player,0x70);if(!Read<unsigned char>(player,0x62)&&!(refunded>charged))throw std::runtime_error("Production cancellation did not refund credits");stage=7;std::fprintf(stderr,"Fork production complete: ui_order=1 native_queue=1 ui_cancel=1 refunded=1 type=%d credits=%.2f update=%u\n",type_id,refunded,updates);std::fflush(stderr);}
}
}

#include "game/saves/dialog_state.hpp"
#include "game/saves/path_storage.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/application/startup_settings.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/ui/named_control.hpp"
#include "game/ui/gadget.hpp"
#include "game/datapack/dp_b/flagship_data_pack.hpp"
#include "game/ui/listbox.hpp"
namespace engine::application {
namespace {
int observed_save_write=-1,observed_save_load=-1;
// A moving ship can travel before the first post-load RenderReturned.
// Keep only values from the load boundary, never a borrowed ship pointer.
struct Flight_Load {
 unsigned Id=0x3fffff, Frame=0;
 float Position[3]{};
} flight_load;
struct Ground_Result {bool Complete=false;unsigned Root=0,Planet=0;};
Ground_Result ground_result,ground_reboard_result,capture_result;
struct Produced_Result {bool Complete=false,Arrived=false;unsigned Id=0,Type=0,Origin=0,Destination=0;int Owner=-1;};
Produced_Result produced_result;
// Only arm this one-shot order after fresh postbattle control and roster checks.
bool evacuation_order=false,evacuation_ready=false;
unsigned evacuation_delivery_fleet=0;
bool Evacuation_Tartan_Requested(){
 static const bool requested=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_EVACUATION_TARTAN")=="1";
 return requested;
}
// Only the hidden technology mission supplies these observations. Never
// retain a player or type pointer across a campaign reload.
bool slice_save_ready=false;
unsigned slice_production_crc=0;
void Trace_Technologies(const char* phase){
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* list=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(player)+0x1a8);
 if(list->Count()<0||list->Count()>65536||(list->Count()&&!list->Vector))
  throw std::runtime_error("Invalid campaign technology list");
 std::fprintf(stderr,"Fork technology inventory: phase=%s level=%d maximum=%d credits=%.6f count=%d\n",
   phase,Read<int>(player,0x84),Read<int>(player,0x88),Read<float>(player,0x70),list->Count());
 for(int i=0;i<list->Count();++i){
  auto* type=(*list)[i];
  if(!type)throw std::runtime_error("Null unlocked technology");
  std::fprintf(stderr,"Fork technology entry: phase=%s index=%d crc=%u\n",phase,i,Read<unsigned>(type,0x11c));
 }
 std::fflush(stderr);
}
// Observe the actual production component. A reader has no purchase path.
bool gunship_save_ready=false;
struct Gunship_Trip {
 void* type=nullptr;
 std::vector<unsigned> prior;
 unsigned ship=0,fleet=0,started=0,arrived=0,capture=0;
 bool framed=false,done=false;
 unsigned hover=0,point=0;
 DWORD hover_tick=0;
 Fleet_Drag_Probe drag;
};
bool Observe_Gunship_Trip(Gunship_Trip& trip,unsigned home,unsigned updates,unsigned renders){
 if(trip.done)return false;
 if(trip.hover){
  if(updates<trip.hover+4||renders<=trip.capture+1||GetTickCount()-trip.hover_tick<75)return false;
  Begin_Tracked_Ship_Battle(updates,renders,trip.ship,trip.drag.target_id,trip.point);
  trip.done=true;
  return false;
 }
 if(Handle_Production_Defense(updates,renders))return false;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* planet=collision::Find_Object_By_Id(registry,home);
 if(!planet||!Read<void*>(planet,0xd0))throw std::runtime_error("Lost the production planet");
 auto& queue=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(
     static_cast<char*>(Read<void*>(planet,0xd0))+8)[1];
 auto observe=[&](const char* phase){
  Observe_Shipyard(planet,phase);
  Trace_Assault_Galaxy(mode,phase);
  Trace_Technologies(phase);
  Trace_Hero_Timers(registry,phase);
  engine::graphics::Request_Development_Stage_Capture();
  trip.capture=renders;
 };
 if(!trip.type){
  if(queue.ActiveCount!=1||!queue.Vector[0]||!queue.Vector[0]->Type)
   throw std::runtime_error("Missing resumed ship order");
  trip.type=queue.Vector[0]->Type;
  trip.started=updates;
  auto* units=static_cast<DynamicVectorClass<void*>*>(leaf::Collect_Objects_Of_Type_BQ(registry,trip.type,nullptr));
  for(int i=0;i<units->ActiveCount;++i)trip.prior.push_back(Read<unsigned>(units->Vector[i],0x50));
  engine::graphics::Request_Development_Stage_Capture();
  return false;
 }
 if(updates-trip.started>3000)throw std::runtime_error("Gunship delivery or travel timed out");
 if(queue.ActiveCount){
  if(trip.ship||queue.ActiveCount!=1||!queue.Vector[0]||queue.Vector[0]->Type!=trip.type)
   throw std::runtime_error("Resumed order changed");
  return false;
 }
 if(!trip.ship){
  auto* units=static_cast<DynamicVectorClass<void*>*>(leaf::Collect_Objects_Of_Type_BQ(registry,trip.type,nullptr));
  for(int i=0;i<units->ActiveCount;++i){
   auto* unit=units->Vector[i];
   if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2))continue;
   auto id=Read<unsigned>(unit,0x50);
   auto* fleet=Read<void*>(unit,0x2b0);
   if(!fleet||Read<void*>(fleet,0x2b0)!=planet||std::find(trip.prior.begin(),trip.prior.end(),id)!=trip.prior.end())continue;
   if(trip.ship||collision::Find_Object_By_Id(registry,id)!=unit)throw std::runtime_error("Ambiguous ship delivery");
   trip.ship=id;trip.fleet=Read<unsigned>(fleet,0x50);
  }
  if(!trip.ship)return false;
  observe("delivered");
  std::fprintf(stderr,"Fork gunship delivered: ship=%u fleet=%u origin=%u update=%u\n",trip.ship,trip.fleet,home,updates);
  std::fflush(stderr);
  return true; // Frame both ends using the same arrow bindings as post-load selection.
 }
 if(!trip.framed||renders<=trip.capture+1)return false;
 if(!trip.drag.arrived){
  Run_Fleet_Drag(updates,trip.drag,nullptr,hero_neighbor,trip.fleet,!hero_contested);
  if((!trip.drag.queued&&!trip.drag.stage)||trip.drag.origin_id!=home||
     std::count(trip.drag.units.begin(),trip.drag.units.end(),trip.ship)!=1)
   throw std::runtime_error("No visible route including the new ship");
  if(!trip.drag.arrived)return false;
  trip.arrived=updates;
  observe("arrived");
  return false;
 }
 const bool battle=Read<int>(registry,0x478)>0;
 if(battle){
  if(!Post_Invasion_Decision(registry,trip.drag.target_id,0,updates,&trip.point))return false;
 }else if(updates<trip.arrived+30)return false;
 auto* unit=collision::Find_Object_By_Id(registry,trip.ship);
 auto* group=unit?Read<void*>(unit,0x2b0):nullptr;
 auto* target=collision::Find_Object_By_Id(registry,trip.drag.target_id);
 if(!target||!group||Read<void*>(group,0x2b0)!=target||Read<int>(group,0x58)||Read<int>(unit,0x58)||
    Read<void*>(unit,0x298)!=trip.type||(!battle&&!Current().Input_Enabled))throw std::runtime_error("Gunship did not settle");
 observe("docked");
 // Inspect the actual local group without imposing this probe's single-order
 // shipyard limits on an opponent's production queue.
 auto* contents=Read<void*>(group,0xc0);
 auto** members=contents?Read<void**>(contents,0x10):nullptr;
 const int count=contents?Read<int>(contents,0x18):0;
 if(!members||count<1||count>4096||std::count(members,members+count,unit)!=1||
    collision::Find_Object_By_Id(registry,Read<unsigned>(group,0x50))!=group)
  throw std::runtime_error("Gunship fleet missing its ship");
 std::fprintf(stderr,"Fork gunship orbit: planet=%u owner=%d members=%d battle=%u\n",
              trip.drag.target_id,Read<int>(target,0x58),count,unsigned(battle));
 std::fprintf(stderr,"Fork gunship trip complete: ship=%u fleet=%u origin=%u destination=%u update=%u\n",
              trip.ship,Read<unsigned>(group,0x50),home,trip.drag.target_id,updates);
 if(engine::development::Environment("EAW_FORK_GUNSHIP_BATTLE")=="1"&&
    engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1"){
  if(battle){
   Trace_Aura_Campaign(mode,"suspended");
   hero_battle_opponent=Read<int>(leaf::Get_Item_470_If_Count_Positive_Entry(registry),8);
   trip.hover=updates;trip.hover_tick=GetTickCount();
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,trip.point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,trip.point);
   std::fflush(stderr);
   return false;
  }
  std::fprintf(stderr,"Fork gunship peaceful arrival: planet=%u\n",trip.drag.target_id);
 }
 std::fflush(stderr);trip.done=true;
 return false;
}
bool ground_load_complete=false,conquest_load_complete=false,conflict_inventory_complete=false,frontier_restore_complete=false,battle_resolve_complete=false;
std::vector<unsigned> battle_survivors,battle_destroyed;
unsigned frontier_target=0x3fffff,frontier_initial_known=0;
struct Ground_Record {unsigned Id,Type,Effective,Parent,Planet;int Owner;};
struct Ground_Header {unsigned Magic=0x46534731,Root=0,Planet=0,Count=0;};
static_assert(sizeof(Ground_Record)==24&&sizeof(Ground_Header)==16);
Ground_Header ground_saved;std::vector<Ground_Record> ground_records;
// Retain IDs only. Casualties have no valid pointers after a campaign load.
std::vector<unsigned> garrison_losses;
std::vector<unsigned> garrison_companions;
unsigned boarded_fleet=0x3fffff;
// The writer boards through the planet panel. The fresh reader starts in
// orbit, reacquires both fleets from the registry and issues a new order.
bool Home_Boarding(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_MERGED_RESTORE")=="1"&&
    engine::development::Environment("EAW_FORK_HOME_BOARD")=="1"&&
    engine::development::Environment("EAW_FORK_GROUND_REBOARD")=="1";
 return enabled;
}
bool Empty_Boarding(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_MERGED_RESTORE")=="1"&&
    engine::development::Environment("EAW_FORK_EMPTY_BOARDING")=="1";
 return enabled;
}
bool Returning_From_Corellia(){
 static const bool enabled=Empty_Boarding()&&engine::development::Environment("EAW_FORK_REUNION")=="return";
 return enabled;
}
bool Occupied_Boarding(){
 static const bool enabled=engine::development::Background()&&
    (Home_Boarding()||engine::development::Environment("EAW_FORK_GARRISON_RESTORE")=="1")&&
    engine::development::Environment("EAW_FORK_GROUND_REBOARD")=="1"&&
    engine::development::Environment("EAW_FORK_OCCUPIED_BOARDING")=="1";
 return enabled;
}
bool Inspect_Garrison_Inventory(){
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_GARRISON_INVENTORY")=="1";
 return enabled;
}
// Ground panels show transports only. A ship escort can still be present
// when the drop marker has no object. Read direct members, not fighter children.
void Observe_Garrison_Escort(void* registry,void* planet){
 auto* data=planet?Read<void*>(planet,0xb8):nullptr;
 auto** groups=data?Read<void**>(data,0xc8):nullptr;
 if(!groups||Read<int>(data,0xd0)!=1)throw std::runtime_error("Expected one orbital escort group");
 auto* fleet=groups[0];
 auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
 auto** members=contents?Read<void**>(contents,0x10):nullptr;
 const auto count=contents?Read<int>(contents,0x18):0;
 if(!members||count<1||count>127||Read<void*>(fleet,0x2b0)!=planet||::gameobject::Fleet_Target(nullptr,fleet)||
    Read<int>(fleet,0x58)!=Read<int>(planet,0x58)||collision::Find_Object_By_Id(registry,Read<unsigned>(fleet,0x50))!=fleet)
  throw std::runtime_error("Invalid stationary escort");
 garrison_companions.clear();
 for(int i=0;i<count;++i){
  auto* unit=members[i];
  if(!unit||Read<void*>(unit,0x2b0)!=fleet||Read<int>(unit,0x58)!=Read<int>(fleet,0x58)||
     Read<unsigned char>(unit,0x337)!=0xff||collision::Find_Object_By_Id(registry,Read<unsigned>(unit,0x50))!=unit)
   throw std::runtime_error("Expected a ship escort without orbital transports");
  const auto id=Read<unsigned>(unit,0x50);
  garrison_companions.push_back(id);
  std::fprintf(stderr,"Fork garrison escort: planet=%u fleet=%u root=%u index=%d\n",
      Read<unsigned>(planet,0x50),Read<unsigned>(fleet,0x50),id,i);
 }
}
void Check_Garrison_Losses(void* registry,const char* phase){
 for(const auto id:garrison_losses){
  if(collision::Find_Object_By_Id(registry,id))
   throw std::runtime_error("Lost campaign unit reappeared during garrison travel");
  std::fprintf(stderr,"Fork garrison absent: phase=%s id=%u registered=0\n",phase,id);
 }
}
struct Arrival_Landing {
 unsigned Transport=0,Planet=0,Started=0;
 std::vector<Ground_Record> Company;
 unsigned PickedPoint=0;
} arrival_landing;
// Keep IDs and values only. The stack representative can change on each load.
std::vector<Ground_Record> merged_cargo;
std::vector<unsigned> landing_inventory;
unsigned last_company_fleet=0x3fffff;
std::vector<Ground_Record> Ground_Records(unsigned root){
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);const float zero[3]{};
 auto* all=static_cast<Object_List*>(leaf::Filter_Objects_KX(registry,-1,-1,-1,zero,0.f,INT_MAX,-1));std::vector<Ground_Record> records;
 if(all)for(int i=0;i<all->Count;++i){auto* object=all->Data[i];if(!object||(Read<unsigned char>(object,0x3a0)&2))continue;bool member=false;unsigned planet=0x3fffff;auto* ancestor=object;
  for(unsigned depth=0;ancestor&&depth<16;++depth){member|=Read<unsigned>(ancestor,0x50)==root;if(Read<unsigned char>(ancestor,0x335)!=0xff){planet=Read<unsigned>(ancestor,0x50);break;}ancestor=Read<void*>(ancestor,0x2b0);}
  if(!member)continue;auto* parent=Read<void*>(object,0x2b0);records.push_back({Read<unsigned>(object,0x50),Read<unsigned>(Read<void*>(object,0x298),0x11c),Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(object),0x11c),parent?Read<unsigned>(parent,0x50):0x3fffff,planet,Read<int>(object,0x58)});
 }
 std::sort(records.begin(),records.end(),[](auto a,auto b){return a.Id<b.Id;});return records;
}
// Check both sides of each live transport link. In a home checkpoint the
// surface and orbit share the same ID set so a passenger can only occur once.
void Collect_Passengers(void* registry,void* root,std::vector<unsigned>& ids,const char* phase,const char* location){
 auto* cargo=::gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(root));
 if(!cargo)return;
 if(cargo->Count()<0||cargo->Count()>127||(cargo->Count()&&!cargo->Vector))
  throw std::runtime_error("Invalid merged transport list");
 for(int j=0;j<cargo->Count();++j){
  auto* passenger=leaf::Pointer_Element_At_C8_Entry(nullptr,root,static_cast<unsigned>(j));
  if(!passenger||Read<void*>(passenger,0x2b0)!=root||Read<int>(passenger,0x58)!=Read<int>(root,0x58))
   throw std::runtime_error("Broken merged passenger link");
  const auto id=Read<unsigned>(passenger,0x50);
  if(collision::Find_Object_By_Id(registry,id)!=passenger||(Read<unsigned>(passenger,0x3a0)&2))
   throw std::runtime_error("Missing merged passenger");
  ids.push_back(id);
  if(phase)std::fprintf(stderr,"Fork home passenger: phase=%s location=%s root=%u id=%u\n",
    phase,location,Read<unsigned>(root,0x50),id);
 }
}
std::vector<unsigned> Merged_Passengers(void* registry,void* fleet,const char* phase=nullptr,
                                       const DynamicVectorClass<void*>* surface=nullptr,void* away_company=nullptr){
 auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
 auto** roots=contents?Read<void**>(contents,0x10):nullptr;
 const int count=contents?Read<int>(contents,0x18):0;
 if(fleet?(!roots||count<1||count>127):!surface)throw std::runtime_error("Missing merged fleet members");
 std::vector<unsigned> ids;
 for(int i=0;i<count;++i){
  auto* root=roots[i];
  if(!root||Read<void*>(root,0x2b0)!=fleet)throw std::runtime_error("Broken merged fleet link");
  Collect_Passengers(registry,root,ids,phase,"orbit");
 }
 if(surface)for(int i=0;i<surface->Count();++i)
  Collect_Passengers(registry,(*surface)[i],ids,phase,"surface");
 if(away_company)Collect_Passengers(registry,away_company,ids,phase,"away");
 std::sort(ids.begin(),ids.end());
 if(std::adjacent_find(ids.begin(),ids.end())!=ids.end())throw std::runtime_error("Duplicate merged passenger");
 return ids;
}
// Read both raid predicates without issuing orders or changing the local player.
void Observe_Raid_Fleets(void* registry,const char* phase){
 using engine::config::Game_Constants_Field;
 auto* required=*Game_Constants_Field<game_stl::String*,0x11770>();
 std::fprintf(stderr,"Fork raid rules: phase=%s free=%llu limited=%llu units=%d heroes=%d required=%s resolved=%s\n",
   phase,*Game_Constants_Field<std::uint64_t,0x11738>(),*Game_Constants_Field<std::uint64_t,0x11740>(),
   *Game_Constants_Field<int,0x11748>(),*Game_Constants_Field<int,0x1174c>(),
   Game_Constants_Field<game_stl::String,0x11750>()->c_str(),required?required->c_str():"-");
 auto check=[&](GameObjectClass* object){
  if(!object||!object->Type||(object->Flags3A0&2)||collision::Find_Object_By_Id(registry,object->Unknown50)!=object)
   throw std::runtime_error("Invalid raid survey object");
 };
 auto inspect=[&](GameObjectClass* group,auto& list,bool ground){
  check(group);
  auto* behavior=ground?nullptr:group->Get_Interface(4);
  auto* owner=collision::Find_Owner_By_Index(players::Primary_Field<void>(),group->OwnerIndex);
  auto* faction=owner?Read<game_stl::String*>(owner,0x68):nullptr;
  if((!ground&&!behavior)||!faction||list.Count()<0||list.Count()>list.VectorMax||(list.Count()&&!list.Vector))
   throw std::runtime_error("Invalid raid survey group");
  // Some planets contain rival forces. Only evaluate a complete, single-owner selection.
  if(ground)for(int j=0;j<list.Count();++j){
   auto* unit=static_cast<GameObjectClass*>(list[j]);
   check(unit);
   if(unit->OwnerIndex!=group->OwnerIndex)return;
  }
  for(int j=0;j<list.Count();++j){
   auto* unit=static_cast<GameObjectClass*>(list[j]);
   check(unit);
   const bool transport=Read<unsigned char>(unit,0x337)!=0xff;
   auto* cargo=transport&&unit->TransportData?&unit->TransportData->Objects:nullptr;
   if(transport&&(!cargo||cargo->Count()<0||cargo->Count()>cargo->VectorMax||(cargo->Count()&&!cargo->Vector)))
    throw std::runtime_error("Invalid raid survey cargo");
   auto* first=transport?(cargo->Count()?static_cast<GameObjectClass*>((*cargo)[0]):nullptr):unit;
   if(first)check(first);
   auto* type=first?first->Type:nullptr;
   std::fprintf(stderr,"Fork raid member: group=%d unit=%d owner=%d cargo=%d first=%d type=%u categories=%llu hero=%d excluded=%d\n",
    group->Unknown50,unit->Unknown50,unit->OwnerIndex,cargo?cargo->Count():-1,first?first->Unknown50:-1,
    type?Read<unsigned>(type,0x11c):0,type?Read<std::uint64_t>(type,0x1648):0,
    type&&(Read<unsigned char>(type,0x13)||Read<unsigned char>(type,0x14)),
    transport&&type&&Read<unsigned char>(type,0x2d)==1);
  }
  const int capable=ground?-1:static_cast<int>(leaf::Selection_Matches_Masks_OW(behavior,group));
  std::fprintf(stderr,"Fork raid group: phase=%s kind=%s id=%d owner=%d faction=%s count=%d selection=%d fleet=%d\n",
   phase,ground?"surface":"fleet",group->Unknown50,group->OwnerIndex,faction->c_str(),list.Count(),
   leaf::Selection_Matches_Category_Limits_MJ(behavior,&list),capable);
 };
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* object=static_cast<GameObjectClass*>(leaf::Cached_List_Element_At_Entry(registry,i));
  if(!object||(object->Flags3A0&2))continue;
  if(object->FleetData&&Read<unsigned char>(object,0x336)!=0xff)inspect(object,object->FleetData->Objects,false);
  if(object->PlanetaryData){
   auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(reinterpret_cast<char*>(object->PlanetaryData)+0xd8);
   if(surface->Count())inspect(object,*surface,true);
  }
 }
}
// Rebuild the occupation roster from both the planet and transport vectors.
// The pre-battle observer has no IDs for passengers allocated during cleanup.
void Observe_Occupation(void* registry,const char* phase){
 auto* planet=collision::Find_Object_By_Id(registry,6);
 auto* data=planet?Read<char*>(planet,0xb8):nullptr;
 auto* ground=data?reinterpret_cast<DynamicVectorClass<void*>*>(data+0xd8):nullptr;
 if(!ground||!ground->Vector||ground->ActiveCount<1||ground->ActiveCount>127||Read<int>(planet,0x58)!=1)
  throw std::runtime_error("Missing occupied Dathomir garrison");
 std::vector<unsigned> passengers;
 for(int i=0;i<ground->ActiveCount;++i){
  auto* root=ground->Vector[i];
  if(!root||Read<void*>(root,0x2b0)!=planet||Read<int>(root,0x58)!=1||
     collision::Find_Object_By_Id(registry,Read<unsigned>(root,0x50))!=root||(Read<unsigned>(root,0x3a0)&2))
   throw std::runtime_error("Invalid occupation company");
  const auto id=Read<unsigned>(root,0x50);
  const auto first=passengers.size();
  Collect_Passengers(registry,root,passengers,nullptr,nullptr);
  auto record=[&](void* object,unsigned parent){
   auto* type=Read<void*>(object,0x298);
   if(!type)throw std::runtime_error("Missing occupation type");
   std::fprintf(stderr,"Fork occupation member: phase=%s planet=6 id=%u type=%u owner=%d parent=%u\n",
     phase,Read<unsigned>(object,0x50),Read<unsigned>(type,0x11c),Read<int>(object,0x58),parent);
  };
  record(root,6);
  for(auto j=first;j<passengers.size();++j)record(collision::Find_Object_By_Id(registry,passengers[j]),id);
 }
 std::fprintf(stderr,"Fork occupation roster: phase=%s planet=6 companies=%d passengers=%zu\n",
   phase,ground->ActiveCount,passengers.size());
}

std::vector<unsigned> Surface_Companies(void* planet,void* expected_type){
 auto* data=Read<void*>(planet,0xb8);
 auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xd8);
 if(!ground->Vector||ground->ActiveCount<2||ground->ActiveCount>4)throw std::runtime_error("Invalid Coruscant surface");
 std::vector<unsigned> ids;
 bool walker=false;
 for(int i=0;i<ground->ActiveCount;++i){
  auto* company=ground->Vector[i];
  if(!company||Read<void*>(company,0x2b0)!=planet)throw std::runtime_error("Broken company link");
  auto id=Read<unsigned>(company,0x50);
  if(id==139){walker=true;continue;}
  if(leaf::GameObject_Get_Effective_Type_OV(company)!=expected_type)throw std::runtime_error("Wrong company type");
  auto members=Ground_Records(id);
  if(members.size()!=19)throw std::runtime_error("Incomplete infantry company");
  for(const auto& member:members){
   if(member.Owner!=1||member.Planet!=5||member.Parent!=(member.Id==id?5:id)||
      member.Type!=(member.Id==id?2381035564u:2319295724u))
    throw std::runtime_error("Invalid infantry record");
   std::fprintf(stderr,"Fork pair member: surface=%d root=%u id=%u type=%u parent=%u owner=1 planet=5\n",
      ground->ActiveCount,id,member.Id,member.Type,member.Parent);
  }
  ids.push_back(id);
 }
 std::sort(ids.begin(),ids.end());
 if(!walker||std::adjacent_find(ids.begin(),ids.end())!=ids.end())throw std::runtime_error("Missing walker or duplicate company");
 return ids;
}
void Inspect_Recruits(void* planet,unsigned barracks,unsigned transport,const char* phase,int orders,int space,unsigned delivered){
 auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);
 auto* data=Read<void*>(planet,0xb8);
 auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xd8);
 auto* buildings=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0x150);
 auto check_pair=[&](auto* list,unsigned id,unsigned other){
  auto* object=collision::Find_Object_By_Id(registry,id);
  auto* retained=collision::Find_Object_By_Id(registry,other);
  if(!object||!retained||object==retained||list->ActiveCount!=2||!list->Vector||
     std::count(list->Vector,list->Vector+2,object)!=1||std::count(list->Vector,list->Vector+2,retained)!=1||
     Read<void*>(object,0x2b0)!=planet||Read<void*>(retained,0x2b0)!=planet||
     Read<int>(object,0x58)!=1||Read<int>(retained,0x58)!=1)
   throw std::runtime_error("Changed Coruscant buildings or surface links");
 };
 check_pair(buildings,barracks,76);
 if(delivered){
  auto* prior=collision::Find_Object_By_Id(registry,transport);
  if(!prior||Surface_Companies(planet,leaf::GameObject_Get_Effective_Type_OV(prior))!=std::vector<unsigned>{transport,delivered})
   throw std::runtime_error("Changed infantry after shipyard delivery");
 }else check_pair(ground,transport,139);
 auto* queues=static_cast<char*>(Read<void*>(planet,0xd0));
 if(!queues||Read<int>(queues,0x18)!=orders||Read<int>(queues,0x30)!=space||collision::Find_Object_By_Id(registry,75)||
    collision::Find_Object_By_Id(registry,779))throw std::runtime_error("Unexpected production queue or returned loss");
 auto records=Ground_Records(transport);
 std::fprintf(stderr,"Fork recruit inventory: phase=%s planet=5 barracks=%u factory=76 root=%u walker=139 surface=%d queues=%d records=%llu\n",
   phase,barracks,transport,ground->ActiveCount,orders,static_cast<unsigned long long>(records.size()));
 for(const auto& r:records){
  std::fprintf(stderr,"Fork recruit member: phase=%s id=%u type=%u effective=%u owner=%d parent=%u planet=%u\n",
   phase,r.Id,r.Type,r.Effective,r.Owner,r.Parent,r.Planet);
  if(r.Owner!=1||r.Planet!=5||r.Parent!=(r.Id==transport?5:transport))
   throw std::runtime_error("Recruited unit changed owner or ancestry");
 }
 std::fflush(stderr);
 if(records.size()!=19)throw std::runtime_error("Expected one transport and eighteen Stormtroopers");
 if(!std::strcmp(phase,"produced")){
  recruits.Barracks=barracks;recruits.Transport=transport;recruits.Ids={barracks,transport};
  for(const auto& r:records)if(r.Id!=transport)recruits.Ids.push_back(r.Id);
 }
}
// The invasion event can autosave before its native battle record exists.
// Resume only when the original squad is still aboard the expected fleet.
void Observe_Invasion_Save(unsigned updates){
 const auto root=std::stoul(engine::development::Environment("EAW_FORK_INVASION_ROOT"));
 const auto planet=std::stoul(engine::development::Environment("EAW_FORK_INVASION_PLANET"));
 const auto fleet=std::stoul(engine::development::Environment("EAW_FORK_INVASION_FLEET"));
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
  throw std::runtime_error("Expected the pre-invasion galaxy");
 auto* registry=Read<void*>(mode,0x18);
 auto* target=collision::Find_Object_By_Id(registry,planet);
 auto* parent=collision::Find_Object_By_Id(registry,fleet);
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 auto records=Ground_Records(root);
 auto squad=std::find_if(records.begin(),records.end(),[&](const auto& r){return r.Id==root;});
 if(!target||!parent||local<0||Read<int>(target,0x58)==local||Read<int>(parent,0x58)!=local||
    Read<int>(registry,0x490)||Read<int>(registry,0x478)||records.size()<2||squad==records.end()||
    squad->Owner!=local||squad->Planet!=planet||squad->Parent!=fleet)
  throw std::runtime_error("Pre-invasion save lost the expected squad, fleet or planet");
 ground_reboard_result={true,squad->Id,squad->Planet};
 std::fprintf(stderr,"Fork pre-invasion restored: planet=%lu fleet=%lu root=%lu records=%llu player=%d update=%u\n",
              planet,fleet,root,static_cast<unsigned long long>(records.size()),local,updates);
 std::fflush(stderr);
}
struct Land_Object {Ground_Record State;unsigned Flags,Role;};
static_assert(sizeof(Land_Object)==32);
std::vector<Land_Object> land_before,land_after,land_prior_before;
bool land_retry_victory_complete=false,captured_world_restored=false,captured_production_ready=false;
unsigned captured_journey_destination=0x3fffff;
std::vector<unsigned> land_dead,land_moving,land_journey_roots;
struct Land_Resolution_Observation {bool Seen=false;unsigned Planet=0,Status=0;int Attacker=-1,Defender=-1,Winner=-1;bool Overrun=false;};
Land_Resolution_Observation land_resolution;
unsigned post_invasion_target=0x3fffff;
unsigned orbit_resolved_at=0;
std::vector<unsigned> orbit_losses;
bool land_restore_complete=false;unsigned land_retry_target=0x3fffff;int land_retry_attacker=-1;std::vector<unsigned> land_prior_dead;
bool land_outcome_ready=false;unsigned land_planet=0;int land_owner=-1,land_attacker=-1,land_defender=-1;
Land_Object Land_Object_State(void* object,unsigned role){
 auto* parent=Read<void*>(object,0x2b0);unsigned planet=0x3fffff;auto* ancestor=object;
 for(unsigned depth=0;ancestor&&depth<16;++depth){if(Read<unsigned char>(ancestor,0x335)!=0xff){planet=Read<unsigned>(ancestor,0x50);break;}ancestor=Read<void*>(ancestor,0x2b0);}
 return {{Read<unsigned>(object,0x50),Read<unsigned>(Read<void*>(object,0x298),0x11c),Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(object),0x11c),parent?Read<unsigned>(parent,0x50):0x3fffff,planet,Read<int>(object,0x58)},Read<unsigned>(object,0x3a0),role};
}
void Capture_Land_Before_Ids(void* registry,const std::vector<unsigned>& ids,void* planet,int attacker,int defender,bool extend=false){
 if(!land_before.empty()&&!extend)throw std::runtime_error("Land diagnostic attempted a second battle baseline");
 auto add=[&](unsigned root,unsigned role){for(const auto& record:Ground_Records(root)){auto* object=collision::Find_Object_By_Id(registry,record.Id);if(!object)throw std::runtime_error("Live land baseline record disappeared");auto value=Land_Object_State(object,role);auto it=std::find_if(land_before.begin(),land_before.end(),[&](const auto& v){return v.State.Id==record.Id;});if(it==land_before.end())land_before.push_back(value);else if(it->Role!=role)throw std::runtime_error("Land baseline assigned one object to both participants");}};
 const int count=static_cast<int>(ids.size());if(count<1||count>1024)throw std::runtime_error("Land baseline requires actual queued attacker IDs");
 for(int i=0;i<count;++i){auto* object=collision::Find_Object_By_Id(registry,ids[i]);if(!object||(Read<unsigned>(object,0x3a0)&2))continue;if(Read<int>(object,0x58)!=attacker)throw std::runtime_error("Queued land attacker belongs to another player");add(ids[i],1);}
 auto* data=Read<void*>(planet,0xb8);
 for(unsigned offset:{0xc0u,0xd8u,0x150u}){auto* list=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+offset);if(list->ActiveCount<0||list->ActiveCount>4096)throw std::runtime_error("Invalid land baseline collection count");for(int i=0;i<list->ActiveCount;++i){auto* object=list->Vector[i];if(!object||(Read<unsigned>(object,0x3a0)&2))continue;const int owner=Read<int>(object,0x58);if(offset==0xc0){if(owner!=attacker)continue;auto* contents=Read<void*>(object,0xc0);if(!contents)continue;auto* units=Read<void**>(contents,0x10);const int n=Read<int>(contents,0x18);if(n<0||n>4096)throw std::runtime_error("Invalid land baseline fleet contents");for(int j=0;j<n;++j)if(units[j])add(Read<unsigned>(units[j],0x50),1);}else if(owner==defender)add(Read<unsigned>(object,0x50),2);}}
 std::sort(land_before.begin(),land_before.end(),[](const auto& a,const auto& b){return a.State.Id<b.State.Id;});unsigned attacking=0,defending=0;
 for(const auto& item:land_before){attacking+=item.Role==1;defending+=item.Role==2;std::fprintf(stderr,"Fork land baseline object: id=%u type=%u effective=%u owner=%d parent=%u planet=%u flags=%x role=%u\n",item.State.Id,item.State.Type,item.State.Effective,item.State.Owner,item.State.Parent,item.State.Planet,item.Flags,item.Role);}
 if(!attacking||!defending)throw std::runtime_error("Land baseline must include actual objects from both participants");std::fprintf(stderr,"Fork land baseline complete: queued=%d attacking_records=%u defending_records=%u\n",count,attacking,defending);std::fflush(stderr);
}
void Capture_Land_Before(void* registry,void* pending,void* planet,int attacker,int defender,bool extend=false){
 auto* ids=Read<unsigned*>(pending,0x18);const int count=Read<int>(pending,0x20);if(count<1||count>1024||!ids)throw std::runtime_error("Invalid native queued land IDs");Capture_Land_Before_Ids(registry,std::vector<unsigned>(ids,ids+count),planet,attacker,defender,extend);
}
bool Land_Outcome_Settled(void* registry){
 for(const auto& item:land_before){auto* object=collision::Find_Object_By_Id(registry,item.State.Id);if(!object||(Read<unsigned>(object,0x3a0)&2))continue;auto* ancestor=object;for(unsigned depth=0;ancestor&&depth<16;++depth){if(Read<unsigned char>(ancestor,0x336)!=0xff&&::gameobject::Fleet_Target(nullptr,ancestor))return false;ancestor=Read<void*>(ancestor,0x2b0);}}
 return true;
}
void Capture_Land_Outcome(void* registry,unsigned planet,int attacker,int defender,int owner,unsigned frame,bool victory=false,const char* evidence=nullptr){
 struct Outcome {Land_Object Before,After;unsigned Alive;};static_assert(sizeof(Outcome)==68);
 std::vector<Outcome> outcomes;land_after.clear();land_dead.clear();land_planet=planet;land_owner=owner;land_attacker=attacker;land_defender=defender;unsigned alive[2]{},dead[2]{};
 for(const auto& before:land_before){auto* object=collision::Find_Object_By_Id(registry,before.State.Id);const bool present=object&&!(Read<unsigned>(object,0x3a0)&2);Land_Object after{};after.State.Id=before.State.Id;after.Role=before.Role;after.Flags=object?Read<unsigned>(object,0x3a0):0xffffffffu;if(present)after=Land_Object_State(object,before.Role);outcomes.push_back({before,after,unsigned(present)});if(present)land_after.push_back(after);else land_dead.push_back(before.State.Id);++(present?alive:dead)[before.Role-1];std::fprintf(stderr,"Fork land outcome object: id=%u role=%u alive=%u owner=%d parent=%u planet=%u flags=%x\n",before.State.Id,before.Role,unsigned(present),after.State.Owner,after.State.Parent,after.State.Planet,after.Flags);}
 const auto path=engine::development::Current().Root/(evidence?evidence:victory?"land-victory-outcome-probe-state.bin":engine::development::Environment("EAW_FORK_LAND_RETRY")=="1"?"land-retry-outcome-probe-state.bin":"land-outcome-probe-state.bin");FILE* raw=nullptr;if(_wfopen_s(&raw,path.c_str(),L"wb")||!raw)throw std::runtime_error("Cannot retain actual land outcome");std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);unsigned header[]{0x464c4f31,planet,unsigned(attacker),unsigned(defender),unsigned(owner),frame,unsigned(outcomes.size())};if(std::fwrite(header,sizeof header,1,file.get())!=1||std::fwrite(outcomes.data(),sizeof(Outcome),outcomes.size(),file.get())!=outcomes.size())throw std::runtime_error("Cannot write actual land outcome");if(std::fclose(file.release()))throw std::runtime_error("Cannot close actual land outcome");
 land_outcome_ready=true;
 std::fprintf(stderr,"Fork land outcome complete: planet=%u owner=%d attacker_alive=%u attacker_dead=%u defender_alive=%u defender_dead=%u records=%llu settled=1\n",planet,owner,alive[0],dead[0],alive[1],dead[1],static_cast<unsigned long long>(outcomes.size()));std::fflush(stderr);
}
void Read_Land_Outcome(unsigned expected_frame){
 struct Outcome {Land_Object Before,After;unsigned Alive;};static_assert(sizeof(Outcome)==68);
 const auto path=engine::development::Current().Root/(engine::development::Environment("EAW_FORK_LAND_VICTORY_RESTORE")=="1"?"land-victory-outcome-probe-state.bin":"land-outcome-probe-state.bin");FILE* raw=nullptr;if(_wfopen_s(&raw,path.c_str(),L"rb")||!raw)throw std::runtime_error("Cannot read observed land outcome");std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);unsigned header[7]{};
 if(std::fread(header,sizeof header,1,file.get())!=1||header[0]!=0x464c4f31||header[1]>=0x3fffff||header[2]>=8||header[3]>=8||header[2]==header[3]||(header[4]!=header[2]&&header[4]!=header[3])||header[5]!=expected_frame||!header[6]||header[6]>65536)throw std::runtime_error("Invalid land outcome header/frame");
 land_before.clear();land_after.clear();land_dead.clear();land_moving.clear();land_journey_roots.clear();land_planet=header[1];land_attacker=header[2];land_defender=header[3];land_owner=header[4];unsigned roles=0,previous=0;
 for(unsigned i=0;i<header[6];++i){Outcome item{};if(std::fread(&item,sizeof item,1,file.get())!=1||item.Alive>1||item.Before.Role<1||item.Before.Role>2||item.After.Role!=item.Before.Role||item.After.State.Id!=item.Before.State.Id||(i&&item.Before.State.Id<=previous)||(item.Before.Flags&2)||item.Before.State.Owner!=(item.Before.Role==1?land_attacker:land_defender)||bool(item.After.Flags&2)==bool(item.Alive))throw std::runtime_error("Invalid observed land identity/role/presence record");previous=item.Before.State.Id;roles|=1u<<(item.Before.Role-1);land_before.push_back(item.Before);if(item.Alive){if(item.After.State.Owner!=land_attacker&&item.After.State.Owner!=land_defender)throw std::runtime_error("Invalid saved land survivor owner");land_after.push_back(item.After);}else land_dead.push_back(item.Before.State.Id);}
 unsigned char tail=0;if(std::fread(&tail,1,1,file.get())||std::ferror(file.get())||roles!=3||land_after.empty())throw std::runtime_error("Invalid land outcome tail or participant coverage");if(std::fclose(file.release()))throw std::runtime_error("Cannot close observed land outcome");land_outcome_ready=true;
 std::fprintf(stderr,"Fork imported land outcome: planet=%u owner=%d survivors=%llu destroyed=%llu records=%llu frame=%u\n",land_planet,land_owner,static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),static_cast<unsigned long long>(land_before.size()),expected_frame);std::fflush(stderr);
}
void Verify_Land_Outcome(unsigned destination=0x3fffff){
 auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);auto* planet=collision::Find_Object_By_Id(registry,land_planet);if(!planet||Read<int>(planet,0x58)!=land_owner)throw std::runtime_error("Land battle planet ownership differs from saved outcome");
 for(const auto& saved:land_after){auto* object=collision::Find_Object_By_Id(registry,saved.State.Id);if(!object||(Read<unsigned>(object,0x3a0)&2))throw std::runtime_error("Saved land survivor missing or destroyed");auto actual=Land_Object_State(object,saved.Role).State;auto expected=saved.State;if(destination!=0x3fffff&&std::find(land_moving.begin(),land_moving.end(),expected.Id)!=land_moving.end())expected.Planet=destination;if(std::memcmp(&actual,&expected,sizeof(Ground_Record))){std::fprintf(stderr,"Fork land survivor mismatch: id=%u type=%u/%u effective=%u/%u owner=%d/%d parent=%u/%u planet=%u/%u\n",expected.Id,actual.Type,expected.Type,actual.Effective,expected.Effective,actual.Owner,expected.Owner,actual.Parent,expected.Parent,actual.Planet,expected.Planet);std::fflush(stderr);throw std::runtime_error("Land survivor identity/type/effective/owner/parent/location differs from snapshot");}}
 bool conflict=false;
 for(auto id:land_dead){
  auto* object=collision::Find_Object_By_Id(registry,id);
  if(!object||(Read<unsigned>(object,0x3a0)&2))continue;
  conflict=true;
  auto prior=std::find_if(land_before.begin(),land_before.end(),[&](const auto& item){return item.State.Id==id;});
  if(prior==land_before.end())throw std::runtime_error("Missing casualty baseline");
  auto actual=Land_Object_State(object,prior->Role).State;
  auto* definition=Read<void*>(object,0x298);
  const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<char*>(definition)+0xf8);
  std::fprintf(stderr,"Fork casualty collision: slot=%u current=%u type=%u/%u effective=%u/%u owner=%d/%d parent=%u/%u planet=%u/%u current_name=%s\n",
   id,actual.Id,actual.Type,prior->State.Type,actual.Effective,prior->State.Effective,actual.Owner,prior->State.Owner,
   actual.Parent,prior->State.Parent,actual.Planet,prior->State.Planet,name->c_str());
 }
 if(conflict){std::fflush(stderr);throw std::runtime_error("Destroyed land participant ID in use");}
}
void Track_Land_Journey(unsigned ship){
 land_moving.clear();land_journey_roots.clear();auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);auto* unit=collision::Find_Object_By_Id(registry,ship);auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;if(!fleet||Read<unsigned char>(fleet,0x336)==0xff)throw std::runtime_error("Land persistence onward journey has no actual orbital fleet");
 auto* contents=Read<void*>(fleet,0xc0);auto* roots=contents?Read<void**>(contents,0x10):nullptr;const int count=contents?Read<int>(contents,0x18):0;if(count<1||count>4096||!roots)throw std::runtime_error("Land journey has no actual fleet contents");
 for(int i=0;i<count;++i){auto* root=roots[i];if(!root||(Read<unsigned>(root,0x3a0)&2))throw std::runtime_error("Land journey fleet contains an invalid live root");const auto id=Read<unsigned>(root,0x50);if(std::none_of(land_after.begin(),land_after.end(),[&](const auto& value){return value.Role==1&&value.State.Id==id;}))throw std::runtime_error("Land journey root was not verified in the saved battle outcome");if(Include_Fleet_Root_In_Probe(root,fleet))land_journey_roots.push_back(id);}
 std::sort(land_journey_roots.begin(),land_journey_roots.end());if(std::adjacent_find(land_journey_roots.begin(),land_journey_roots.end())!=land_journey_roots.end())throw std::runtime_error("Duplicate actual land journey fleet root");
 for(const auto& saved:land_after){auto* ancestor=collision::Find_Object_By_Id(registry,saved.State.Id);for(unsigned depth=0;ancestor&&depth<16;++depth){if(ancestor==fleet){land_moving.push_back(saved.State.Id);break;}ancestor=Read<void*>(ancestor,0x2b0);}}
 if(land_moving.empty())throw std::runtime_error("Land persistence journey tracks no surviving objects");
}
void Verify_Captured_Owner(){
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* planet=collision::Find_Object_By_Id(Read<void*>(mode,0x18),ground_saved.Planet);auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
 if(!planet||!player||Read<int>(planet,0x58)!=Read<int>(player,0x4c))throw std::runtime_error("Captured planet ownership did not persist");
}
void Verify_Ground_Save(){
 const auto actual=Ground_Records(ground_saved.Root);if(actual.size()!=ground_records.size()||actual.size()<2)throw std::runtime_error("Loaded ground squad cargo membership differs from saved state");
 for(std::size_t i=0;i<actual.size();++i)if(std::memcmp(&actual[i],&ground_records[i],sizeof(Ground_Record)))throw std::runtime_error("Loaded squad/cargo identity, type, owner or ancestry differs from saved state");
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);auto* planet=collision::Find_Object_By_Id(registry,ground_saved.Planet);auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);if(!planet||!unit)throw std::runtime_error("Restored ground squad or planet missing from registry");
 auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8);bool present=false;for(int i=0;i<surface->ActiveCount;++i)present|=surface->Vector[i]==unit;
 if(!present||Read<void*>(unit,0x2b0)!=planet)throw std::runtime_error("Restored squad is absent from actual planet surface collection");
}
void Ground_Snapshot_File(bool writing,bool frontier=false,bool battle=false){
 const auto path=engine::development::Current().Root/(battle?"battle-ground-probe-state.bin":frontier?"frontier-ground-probe-state.bin":"ground-probe-state.bin");FILE* raw=nullptr;if(_wfopen_s(&raw,path.c_str(),writing?L"wb":L"rb")||!raw)throw std::runtime_error("Cannot open ground squad snapshot");std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);
 if(writing){ground_saved.Count=static_cast<unsigned>(ground_records.size());if(std::fwrite(&ground_saved,sizeof ground_saved,1,file.get())!=1||std::fwrite(ground_records.data(),sizeof(Ground_Record),ground_records.size(),file.get())!=ground_records.size())throw std::runtime_error("Cannot retain ground squad snapshot");}
 else{if(std::fread(&ground_saved,sizeof ground_saved,1,file.get())!=1||ground_saved.Magic!=0x46534731||ground_saved.Count<2||ground_saved.Count>1024)throw std::runtime_error("Invalid ground squad snapshot header");ground_records.resize(ground_saved.Count);unsigned char tail=0;if(std::fread(ground_records.data(),sizeof(Ground_Record),ground_records.size(),file.get())!=ground_records.size()||std::fread(&tail,1,1,file.get())||std::ferror(file.get()))throw std::runtime_error("Invalid ground squad snapshot records");}
 if(std::fclose(file.release()))throw std::runtime_error("Cannot close ground squad snapshot");
}
struct Frontier_Record {unsigned Id;int Owner;};
static_assert(sizeof(Frontier_Record)==8);
std::vector<Frontier_Record> frontier_records;
std::vector<Frontier_Record> Frontier_Records(){
 auto* bar=engine::ui::Peek_Command_Bar();auto* rows=Read<Planet_Record*>(bar,0xde0);std::vector<Frontier_Record> records;
 for(int i=0;i<Read<int>(bar,0xde8);++i)if(rows[i].Object&&Read<unsigned char>(Read<void*>(rows[i].Object,0xb8),0x2c9))records.push_back({Read<unsigned>(rows[i].Object,0x50),Read<int>(rows[i].Object,0x58)});
 std::sort(records.begin(),records.end(),[](auto a,auto b){return a.Id<b.Id;});return records;
}
void Verify_Frontier_Save(){auto actual=Frontier_Records();if(actual.size()!=frontier_records.size()||actual.empty()||std::memcmp(actual.data(),frontier_records.data(),actual.size()*sizeof(Frontier_Record)))throw std::runtime_error("Frontier selectable planet identities/ownership differ from actual save snapshot");}
void Verify_Battle_Units(){
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);
 for(auto id:battle_survivors){auto* unit=collision::Find_Object_By_Id(registry,id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2))throw std::runtime_error("Post-battle survivor missing or destroyed");}
 for(auto id:battle_destroyed){auto* unit=collision::Find_Object_By_Id(registry,id);if(unit&&!(Read<unsigned char>(unit,0x3a0)&2))throw std::runtime_error("Destroyed battle unit resurrected");}
}
void Read_Battle_Outcome(){
 const auto path=engine::development::Current().Root/(engine::development::Environment("EAW_FORK_LAND_VICTORY_RESTORE")=="1"?"land-victory-battle-outcome-probe-state.bin":"battle-outcome-probe-state.bin");FILE* raw=nullptr;
 if(_wfopen_s(&raw,path.c_str(),L"rb")||!raw)throw std::runtime_error("Cannot read actual battle outcome evidence");std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);
 unsigned header[3]{};if(std::fread(header,sizeof header,1,file.get())!=1||header[0]!=0x46534231||!header[1]||header[1]>8||header[2]>8||header[1]+header[2]!=Campaign_Ship_Count(true,true))throw std::runtime_error("Invalid battle outcome header");
 battle_survivors.resize(header[1]);battle_destroyed.resize(header[2]);unsigned char extra=0;
 if(std::fread(battle_survivors.data(),sizeof(unsigned),battle_survivors.size(),file.get())!=battle_survivors.size()||std::fread(battle_destroyed.data(),sizeof(unsigned),battle_destroyed.size(),file.get())!=battle_destroyed.size()||std::fread(&extra,1,1,file.get())||std::ferror(file.get()))throw std::runtime_error("Invalid battle outcome records");
 auto all=battle_survivors;all.insert(all.end(),battle_destroyed.begin(),battle_destroyed.end());std::sort(all.begin(),all.end());if(std::adjacent_find(all.begin(),all.end())!=all.end())throw std::runtime_error("Duplicate battle outcome identity");
 if(std::fclose(file.release()))throw std::runtime_error("Cannot close battle outcome evidence");
}
void Battle_Outcome_File(bool victory=false,bool orbit=false){
 const auto path=engine::development::Current().Root/(orbit?"orbit-battle-outcome-probe-state.bin":victory?"land-victory-battle-outcome-probe-state.bin":"battle-outcome-probe-state.bin");FILE* raw=nullptr;
 if(_wfopen_s(&raw,path.c_str(),L"wb")||!raw)throw std::runtime_error("Cannot retain battle outcome evidence");std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);
 unsigned header[]{0x46534231,static_cast<unsigned>(battle_survivors.size()),static_cast<unsigned>(battle_destroyed.size())};
 if(std::fwrite(header,sizeof header,1,file.get())!=1||std::fwrite(battle_survivors.data(),sizeof(unsigned),battle_survivors.size(),file.get())!=battle_survivors.size()||std::fwrite(battle_destroyed.data(),sizeof(unsigned),battle_destroyed.size(),file.get())!=battle_destroyed.size())throw std::runtime_error("Cannot write battle outcome evidence");
 if(std::fclose(file.release()))throw std::runtime_error("Cannot close battle outcome evidence");
}
void Frontier_Snapshot_File(bool writing,bool battle=false,bool land=false,bool victory=false){
 const auto path=engine::development::Current().Root/(victory?"land-victory-frontier-probe-state.bin":land?"land-frontier-probe-state.bin":battle?"battle-frontier-probe-state.bin":"frontier-probe-state.bin");FILE* raw=nullptr;if(_wfopen_s(&raw,path.c_str(),writing?L"wb":L"rb")||!raw)throw std::runtime_error("Cannot open frontier evidence snapshot");std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);unsigned header[2]{0x46535031,static_cast<unsigned>(frontier_records.size())};
 if(writing){if(std::fwrite(header,sizeof header,1,file.get())!=1||std::fwrite(frontier_records.data(),sizeof(Frontier_Record),frontier_records.size(),file.get())!=frontier_records.size())throw std::runtime_error("Cannot retain frontier snapshot");}
 else{if(std::fread(header,sizeof header,1,file.get())!=1||header[0]!=0x46535031||!header[1]||header[1]>1024)throw std::runtime_error("Invalid frontier snapshot header");frontier_records.resize(header[1]);unsigned char extra=0;if(std::fread(frontier_records.data(),sizeof(Frontier_Record),frontier_records.size(),file.get())!=frontier_records.size()||std::fread(&extra,1,1,file.get())||std::ferror(file.get()))throw std::runtime_error("Invalid frontier snapshot records");}
 if(std::fclose(file.release()))throw std::runtime_error("Cannot close frontier snapshot");
}

}
namespace {
bool captured_continuation=false;
bool origin_post_verified=false;
unsigned origin_processed=0;
}
bool Captured_Continuation_Active(){return captured_continuation;}
bool Fork_Captured_Production_Ready(){return captured_production_ready;}
namespace {
struct Captured_Building {
 unsigned Magic,Frame,Planet,Owner,Id,Type;
};
static_assert(sizeof(Captured_Building)==24);
Captured_Building captured_building{};

void Captured_Building_File(bool writing,unsigned frame){
 const auto path=engine::development::Current().Root/"captured-building.bin";
 FILE* raw=nullptr;
 if(_wfopen_s(&raw,path.c_str(),writing?L"wb":L"rb")||!raw)
  throw std::runtime_error("Cannot open captured construction evidence");
 std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);
 if(writing){
  captured_building.Frame=frame;
  if(std::fwrite(&captured_building,sizeof captured_building,1,file.get())!=1)
   throw std::runtime_error("Cannot write captured construction evidence");
 }else if(std::fread(&captured_building,sizeof captured_building,1,file.get())!=1||
          std::fgetc(file.get())!=EOF||std::ferror(file.get()))
  throw std::runtime_error("Invalid captured construction evidence length");
 if(std::fclose(file.release())||captured_building.Magic!=0x46434231||
    !frame||captured_building.Frame!=frame||captured_building.Planet!=land_planet||
    captured_building.Owner!=unsigned(land_attacker)||captured_building.Id>=0x3fffff)
  throw std::runtime_error("Mismatched captured construction evidence");
}

void Check_Captured_Building(const char* phase,unsigned updates){
 const auto& b=captured_building;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* planet=collision::Find_Object_By_Id(registry,b.Planet);
 auto* building=collision::Find_Object_By_Id(registry,b.Id);
 auto* local=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* data=planet?static_cast<char*>(Read<void*>(planet,0xb8)):nullptr;
 auto* queues=planet?static_cast<char*>(Read<void*>(planet,0xd0)):nullptr;
 auto* type=building?Read<void*>(building,0x298):nullptr;
 if(!data||!queues||!type||!local||Read<int>(local,0x4c)!=land_attacker||
    b.Planet!=land_planet||int(b.Owner)!=land_attacker||land_owner!=land_attacker||
    Read<int>(planet,0x58)!=land_owner||Read<int>(building,0x58)!=land_owner||
    Read<unsigned>(building,0x50)!=b.Id||Read<void*>(building,0x2b0)!=planet||
    Read<unsigned>(type,0x11c)!=b.Type||(Read<unsigned>(building,0x3a0)&2))
  throw std::runtime_error("Captured construction changed identity, type, owner or parent");
 auto* structures=reinterpret_cast<DynamicVectorClass<void*>*>(data+0x150);
 auto* queue=reinterpret_cast<DynamicVectorClass<void*>*>(queues+8);
 if(!structures->Vector||structures->ActiveCount<1||structures->ActiveCount>4096||
    std::count(structures->Vector,structures->Vector+structures->ActiveCount,building)!=1||
    queue->ActiveCount!=0)
  throw std::runtime_error("Captured structure membership or completed production queue changed");
 std::fprintf(stderr,"Fork captured building checked: phase=%s planet=%u owner=%u building=%u type=%u queue=0 frame=%u update=%u\n",
              phase,b.Planet,b.Owner,b.Id,b.Type,Read<unsigned>(mode,0x10),updates);
 std::fflush(stderr);
}
}
void Verify_Fork_Captured_Construction(void* planet,void* object,void* type,unsigned updates){
 if(!captured_world_restored||!captured_production_ready||Read<unsigned>(planet,0x50)!=land_planet||Read<int>(planet,0x58)!=land_attacker||Read<void*>(object,0x2b0)!=planet||Read<int>(object,0x58)!=land_attacker||Read<void*>(object,0x298)!=type)throw std::runtime_error("Captured-world construction lost verified ownership/type/location");
 Verify_Land_Outcome(captured_journey_destination);Verify_Battle_Units();
 if(engine::development::Environment("EAW_FORK_CAPTURED_CHECKPOINT")=="save"){
  if(captured_building.Magic)throw std::runtime_error("Repeated captured construction");
  captured_building={0x46434231,0,land_planet,unsigned(land_owner),Read<unsigned>(object,0x50),Read<unsigned>(type,0x11c)};
  Check_Captured_Building("completed",updates);
 }
 std::fprintf(stderr,"Fork captured planet production complete: planet=%u owner=%d building=%u type=%u captured_owner=1 new_live_building=1 land_outcome_preserved=1 update=%u\n",land_planet,land_attacker,Read<unsigned>(object,0x50),Read<unsigned>(type,0x11c),updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
}
void Probe_Fork_Captured_Production_Selection(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_CAPTURED_PLANET_PRODUCTION")=="1";
 if(!enabled||!captured_world_restored||captured_production_ready)return;
 static unsigned stage=0,started=0,at_render=0,held=0;static LPARAM point=0;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);auto* planet=collision::Find_Object_By_Id(registry,land_planet);auto* bar=engine::ui::Peek_Command_Bar();
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());if(!planet||!bar||!player||Read<int>(planet,0x58)!=land_attacker||Read<int>(player,0x4c)!=land_attacker)throw std::runtime_error("Captured production lacks actual locally owned target");
 if(!started)started=updates;if(updates>started+300){if(held)SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);throw std::runtime_error("Captured planet production selection exceeded ordinary-update budget");}
 if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
 auto move=[&](float x,float y){point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;};
 auto click=[&](){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);at_render=renders;};
 RECT client{};GetClientRect(Current().Window,&client);
 if(stage==0){
  if(held)SendMessageA(Current().Window,WM_KEYDOWN,held,1);
  float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Captured target cannot project for native camera pan");x*=client.right;y*=client.bottom;
  unsigned desired=0;if(y<130)desired=VK_UP;else if(y>client.bottom*.55f)desired=VK_DOWN;else if(x>client.right-120)desired=VK_RIGHT;else if(x<380)desired=VK_LEFT;
  if(desired!=held){if(held)SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);held=0;if(desired){const auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),desired);if(binding<0x45||binding>0x48)throw std::runtime_error("Captured camera pan lacks actual bound arrow key");held=desired;SendMessageA(Current().Window,WM_KEYDOWN,held,1);}}
  if(desired)return;stage=1;at_render=renders;std::fprintf(stderr,"Fork captured production camera positioned: planet=%u x=%.1f y=%.1f keyboard_only=1 update=%u\n",land_planet,x,y,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }
 if(stage==1&&renders>at_render+5){
  float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr))throw std::runtime_error("Captured production target lost projection");x*=client.right;y*=client.bottom;
  constexpr float offsets[]={0.f,-8.f,8.f,-16.f,16.f,-24.f,24.f,-32.f,32.f,-40.f,40.f};unsigned world_hits=0,covered=0;
  for(float dy:offsets)for(float dx:offsets){float pixel[2]{x+dx,y+dy};if(pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom*.7f)continue;void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)continue;++world_hits;void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit){if(covered++<8)std::fprintf(stderr,"Fork captured production point covered: x=%.1f y=%.1f kind=%d\n",pixel[0],pixel[1],Read<int>(hit,0xa8));continue;}std::fprintf(stderr,"Fork captured production exposed point: x=%.1f y=%.1f world_hits=%u covered=%u\n",pixel[0],pixel[1],world_hits,covered);std::fflush(stderr);move(pixel[0],pixel[1]);stage=2;return;}
  std::fprintf(stderr,"Fork captured production point search failed: world_hits=%u covered=%u x=%.1f y=%.1f\n",world_hits,covered,x,y);std::fflush(stderr);
  throw std::runtime_error("Captured production planet has no naturally pickable uncovered mouse point");
 }
 if(stage==2&&renders>at_render+1){if(Read<void*>(bar,0x2030)!=planet)throw std::runtime_error("Captured production hover does not target actual planet");click();stage=3;return;}
 if(stage==3&&renders>at_render+2){if(Read<void*>(bar,0x2150)!=planet)throw std::runtime_error("Captured production mouse click selected another object");stage=4;at_render=renders;std::fprintf(stderr,"Fork captured production planet selected: planet=%u owner=%d real_mouse=1 update=%u\n",land_planet,land_attacker,updates);std::fflush(stderr);return;}
 if(stage==4&&renders>at_render+2){
  if(Read<unsigned char>(bar,0x21ac)==0){captured_production_ready=true;std::fprintf(stderr,"Fork captured production ready: planet=%u structure_mode=0 actual_ownership=1 update=%u\n",land_planet,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;}
  for(unsigned id:{0x46u,0x47u}){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))continue;float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)continue;move(pixel[0],pixel[1]);stage=5;return;}
  throw std::runtime_error("Captured structure production tab is not naturally pickable");
 }
 if(stage==5&&renders>at_render+1){click();stage=6;return;}
 if(stage==6){if(Read<unsigned char>(bar,0x21ac)==0&&renders>at_render+2){stage=4;at_render=renders;return;}if(renders>at_render+150)throw std::runtime_error("Captured structure tab did not select actual mode0");}
}
void Observe_Fork_Land_Resolution(unsigned planet,int attacker,int defender,int winner,unsigned status,bool overrun){
 if(!engine::development::Background()||engine::development::Environment("EAW_FORK_LAND_RETRY")!="1"||planet!=land_retry_target||attacker!=land_retry_attacker)return;
 land_resolution={true,planet,status,attacker,defender,winner,overrun};std::fprintf(stderr,"Fork observed land resolution: planet=%u attacker=%d defender=%d winner=%d status=%x overrun=%u\n",planet,attacker,defender,winner,status,unsigned(overrun));std::fflush(stderr);
}
bool Land_Checkpoint(){
 static const bool land=engine::development::Background()&&engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1";
 return land;
}
auto Checkpoint_Mode(){
 return Land_Checkpoint()?engine::modes::Mode_Kind::Land:engine::modes::Mode_Kind::Space;
}
void Observe_Fork_Save_Load(unsigned result){
 if(!engine::development::Background()||engine::development::Environment("EAW_FORK_LOAD_GAME")!="1")return;
 observed_save_load=result?1:0;
 std::fprintf(stderr,"Fork save load returned: result=%u\n",result);std::fflush(stderr);
 if(result&&Defend_Restore::Enabled()){
  auto** modes=*engine::modes::Manager_Field<void**,0x48>();
  if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||!modes[0]||!modes[1]||
     *static_cast<void***>(modes[0])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data()||
     *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Missing native modes at Defend load");
  defend_restore.Boundary(modes[0],Read<void*>(modes[1],0x18));
 }
 if(result&&Ion_Encounter()){
  auto* restored=*engine::modes::Manager_Field<void*,0x38>();
  if(restored&&*static_cast<void***>(restored)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data())
   Trace_Ion_Load_Boundary(restored);
 }
 if(result&&Transport_Checkpoint_Enabled()){
  auto* restored=*engine::modes::Manager_Field<void*,0x38>();
  if(restored&&*static_cast<void***>(restored)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data()){
   const int player=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
   std::fprintf(stderr,"Fork transport load boundary: frame=%u player=%d\n",Read<unsigned>(restored,0x10),player);
   Trace_Transport_Checkpoint(restored,player,true);
  }
 }
 if(!result||flight_load.Id==0x3fffff)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(Checkpoint_Mode()).data())
  return;
 auto* registry=Read<void*>(mode,0x18);
 auto* unit=registry?collision::Find_Object_By_Id(registry,flight_load.Id):nullptr;
 if(!unit)return;
 flight_load.Frame=Read<unsigned>(mode,0x10);
 std::memcpy(flight_load.Position,static_cast<char*>(unit)+0x78,sizeof flight_load.Position);
 std::fprintf(stderr,"Fork movement load boundary: frame=%u id=%u x=%.6f y=%.6f z=%.6f\n",
     flight_load.Frame,flight_load.Id,flight_load.Position[0],flight_load.Position[1],flight_load.Position[2]);
 if(engine::development::Background()&&engine::development::Environment("EAW_FORK_SCOUT_SLOT")=="load"){
  // Observe all child tables at the load return, before the first mode update.
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* child=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!child||Read<void*>(child,0x2b0)!=unit||(Read<unsigned char>(child,0x3a0)&2))continue;
   auto* table=Read<void*>(child,0x1e8);
   std::fprintf(stderr,"Fork scout boundary: frame=%u team=%u member=%u owner=%d source=%u left=%d total=%d\n",
      flight_load.Frame,flight_load.Id,Read<unsigned>(child,0x50),Read<int>(child,0x58),Read<unsigned>(child,0x54),
      table?Read<int>(table,8+28*4):-1,table?Read<int>(table,0x13c+28*4):-1);
  }
 }
 if(Turbo_Load_Enabled())Trace_Turbo_Checkpoint(mode,unit,"boundary");
 std::fflush(stderr);
}
void Observe_Fork_Save_Write(unsigned result){if(!engine::development::Background()||engine::development::Environment("EAW_FORK_SAVE_GAME")!="1")return;observed_save_write=result?1:0;std::fprintf(stderr,"Fork save file write returned: result=%u\n",result);std::fflush(stderr);}
// A hostile follow-up must reach its own decision. It cannot certify a
// peaceful return to the campaign or start construction on the captured world.
bool Post_Invasion_Decision(void* registry,unsigned planet,int local,unsigned updates,unsigned* picked_point){
 const int count=Read<int>(registry,0x478);
 if(count<0||count>1024)throw std::runtime_error("Invalid follow-up space battle queue");
 if(!count)return false;
 auto* record=leaf::Get_Item_470_If_Count_Positive_Entry(registry);
 if(!record||Read<unsigned>(record,0)!=planet)throw std::runtime_error("Unexpected post-invasion battle target");
 const int attacker=Read<int>(record,4),defender=Read<int>(record,8);
 const int opponent=attacker==local?defender:attacker;
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 if((attacker!=local&&defender!=local)||!player||opponent<0||
    !collision::Find_Owner_By_Index(players::Primary_Field<void>(),opponent)||Read<int*>(player,0x370)[opponent]!=1)
  throw std::runtime_error("Follow-up battle lacks the local player and a hostile opponent");
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
 if(!bar||!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return false;
 float world[4]{};
 (*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);
 float x=0,y=0;
 if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return false;
 RECT client{};GetClientRect(Current().Window,&client);
 float pixel[2]{x*client.right,y*client.bottom};
 if(!std::isfinite(x)||!std::isfinite(y)||pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom-2)return false;
 void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
 if(hit!=widget)return false;
 static LPARAM last=0;static DWORD since=0;
 const auto point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
 if(!since||last!=point){last=point;since=GetTickCount();return false;}
 if(GetTickCount()-since<100)return false;
 if(Kuat_Withdrawal_Enabled()&&engine::development::Environment("EAW_FORK_KUAT_ORBIT")=="1"){
  kuat_orbit.Point=point;kuat_orbit.Hover=updates;
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 }
 if(picked_point)*picked_point=static_cast<unsigned>(point);
 std::fprintf(stderr,"Fork post-invasion battle ready: planet=%u attacker=%d defender=%d queue=%d begin_pickable=1 update=%u\n",planet,attacker,defender,count,updates);
 std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return true;
}
// Wait for a real stationary parent for each ship. A cleared queue alone
// is insufficient while the losing fleet is still on its return route.
static bool Orbit_Fleet_Ready(unsigned updates,bool transit){
 if(updates-orbit_resolved_at>900)throw std::runtime_error("Surviving fleet did not settle after the follow-up");
 auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);
 if((!transit&&!Land_Outcome_Settled(registry))||Read<int>(registry,0x478)||Read<int>(registry,0x490)||
    Read<int>(registry,0x618)!=-1||*engine::modes::Manager_Field<int,0x2c>())return false;
 auto lost=[](unsigned id){return std::find(orbit_losses.begin(),orbit_losses.end(),id)!=orbit_losses.end();};
 auto alive=[&](unsigned id)->void*{
  auto* object=collision::Find_Object_By_Id(registry,id);
  return object&&!(Read<unsigned>(object,0x3a0)&2)?object:nullptr;
 };
 for(auto id:land_dead)if(alive(id))throw std::runtime_error("Original invasion loss reappeared before saving");
 for(const auto& prior:land_after){
  const unsigned id=prior.State.Id;
  auto* object=alive(id);
  if(bool(object)==lost(id))throw std::runtime_error("Participant presence changed during fleet return");
  if(!object)continue;
  const auto now=Land_Object_State(object,prior.Role).State;
  const bool moving=std::find(land_moving.begin(),land_moving.end(),id)!=land_moving.end();
  if((transit&&moving)!=(now.Planet==0x3fffff))return false;
  if(now.Type!=prior.State.Type||now.Effective!=prior.State.Effective||now.Owner!=prior.State.Owner)
   throw std::runtime_error("Returning participant changed type or ownership");
 }
 std::vector<unsigned> navy;
 void* group=nullptr;unsigned destination=0x3fffff;
 for(auto id:battle_survivors){
  if(lost(id))continue;
  auto* ship=alive(id);
  auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
  if(!fleet||Read<unsigned char>(fleet,0x336)==0xff)return false;
  auto* target=::gameobject::Fleet_Target(nullptr,fleet);
  if(transit!=(target!=nullptr))return false;
  auto* planet=transit?target:Read<void*>(fleet,0x2b0);
  if(!planet||Read<unsigned char>(planet,0x335)==0xff)return false;
  if(group&&group!=fleet)throw std::runtime_error("Returned ships split across fleets");
  group=fleet;destination=Read<unsigned>(planet,0x50);navy.push_back(id);
 }
 if(navy.empty())throw std::runtime_error("No surviving ship available for post-battle travel");
 for(auto id:battle_survivors)if(lost(id))battle_destroyed.push_back(id);
 battle_survivors=std::move(navy);
 Verify_Battle_Units();
 std::fprintf(stderr,transit?"Fork follow-up fleet returning: planet=%u ships=%llu ship_losses=%llu elapsed=%u update=%u\n":"Fork follow-up fleet docked: planet=%u ships=%llu ship_losses=%llu elapsed=%u update=%u\n",
  destination,static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),updates-orbit_resolved_at,updates);
 std::fflush(stderr);return true;
}
struct Orbit_Transit {
 unsigned Fleet,Target,Frame;
 float X,Y;
};
static_assert(sizeof(Orbit_Transit)==20);

static Orbit_Transit Observe_Orbit_Transit(unsigned frame){
 auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);
 void* group=nullptr;
 for(auto id:battle_survivors){
  auto* ship=collision::Find_Object_By_Id(registry,id);
  auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
  if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||(group&&group!=fleet))
   throw std::runtime_error("Missing or split travelling fleet");
  group=fleet;
 }
 auto* target=group?::gameobject::Fleet_Target(nullptr,group):nullptr;
 if(!target||Read<unsigned char>(target,0x335)==0xff)
  throw std::runtime_error("Expected an active return order");
 Orbit_Transit result{Read<unsigned>(group,0x50),Read<unsigned>(target,0x50),frame,
                      Read<float>(group,0x78),Read<float>(group,0x7c)};
 if(!std::isfinite(result.X)||!std::isfinite(result.Y)||result.Fleet>=0x3fffff||result.Target>=0x3fffff)
  throw std::runtime_error("Invalid return order");
 return result;
}
static Orbit_Transit Transit_File(unsigned frame,bool write){
 const auto path=engine::development::Current().Root/"orbit-transit.bin";
 FILE* raw=nullptr;
 if(_wfopen_s(&raw,path.c_str(),write?L"wb":L"rb")||!raw)throw std::runtime_error("Cannot open transit evidence");
 std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);
 const auto current=Observe_Orbit_Transit(frame);
 Orbit_Transit saved=current;
 if(write){
  if(std::fwrite(&saved,sizeof saved,1,file.get())!=1)throw std::runtime_error("Cannot write transit evidence");
 }else{
  if(std::fread(&saved,sizeof saved,1,file.get())!=1||std::fgetc(file.get())!=EOF||std::ferror(file.get())||
     saved.Frame!=frame||saved.Fleet!=current.Fleet||saved.Target!=current.Target||
     !std::isfinite(saved.X)||!std::isfinite(saved.Y)||std::hypot(current.X-saved.X,current.Y-saved.Y)>5.f)
   throw std::runtime_error("Restored fleet lost its saved course or position");
 }
 if(std::fclose(file.release()))throw std::runtime_error("Cannot close transit evidence");
 std::fprintf(stderr,"Fork orbital transit %s: fleet=%u target=%u frame=%u x=%.3f y=%.3f\n",
              write?"saved":"restored",current.Fleet,current.Target,frame,double(current.X),double(current.Y));
 std::fflush(stderr);return saved;
}
// The private recovery replay starts with a real autosave, so there is no
// frontier snapshot. Observe the suspended campaign and attachment vectors
// directly. These records are compared in the test, never fed to the game.
static void Trace_Flagship_Checkpoint(void* space,void* galaxy,int player,const char* phase){
 if(!space||!galaxy)throw std::runtime_error("Missing registry at flagship checkpoint");
 for(int i=0,n=Read<int>(space,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(space,i);
  if(!unit||!Read<void*>(unit,0x298)||Read<int>(unit,0x58)!=player||(Read<unsigned>(unit,0x3a0)&2)||Read<void*>(unit,0x2b0))continue;
  const auto source=Read<unsigned>(unit,0x54);
  if(!source||source==0x3fffff)continue;
  auto* original=collision::Find_Object_By_Id(galaxy,source);
  if(!original||Read<int>(original,0x58)!=player||!Read<void*>(original,0x298))continue;
  auto* pack=Read<FlagshipDataPackClass*>(unit,0xf8);
  if(pack&&pack->Objects.ActiveCount){
   auto& children=pack->Objects;
   if(children.ActiveCount<0||children.ActiveCount>children.VectorMax||!children.Vector)
    throw std::runtime_error("Invalid flagship attachment vector");
   for(int j=0;j<children.ActiveCount;++j){
    auto* child=children.Vector[j];
    if(!child||Read<void*>(child,0x2b0)!=unit||Read<int>(child,0x58)!=player||
       !Read<void*>(child,0x298)||collision::Find_Object_By_Id(space,Read<unsigned>(child,0x50))!=child)
     throw std::runtime_error("Flagship child lost its registry entry, owner or parent");
    std::fprintf(stderr,"Fork flagship link: phase=%s parent=%u child=%u source=%u type=%u owner=%d index=%d\n",
       phase,Read<unsigned>(unit,0x50),Read<unsigned>(child,0x50),Read<unsigned>(child,0x54),
       Read<unsigned>(Read<void*>(child,0x298),0x11c),player,j);
   }
  }
  if(!std::strcmp(phase,"saved")&&std::strcmp(reinterpret_cast<const game_stl::String*>(
      static_cast<const char*>(Read<void*>(unit,0x298))+0xf8)->c_str(),"IMPERIAL_LANDING_CRAFT")){
   std::fprintf(stderr,"Fork flagship campaign source: id=%u type=%u owner=%d\n",source,
      Read<unsigned>(Read<void*>(original,0x298),0x11c),player);
  }
 }
 std::fflush(stderr);
}
// Record both actual registries while the galaxy is suspended. The fresh
// process receives no destination and never dispatches a replacement order.
bool Utapau_Checkpoint(){
 static const bool enabled=Land_Checkpoint()&&engine::development::Environment("EAW_FORK_DEFILER_MISSION")=="1";
 return enabled;
}
void Trace_Land_Checkpoint(void* team,unsigned root,const char* phase){
 auto** modes=*engine::modes::Manager_Field<void**,0x48>();
 if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||!modes[0]||!modes[1]||
    modes[0]!=*engine::modes::Manager_Field<void*,0x38>()||
    *static_cast<void***>(modes[0])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()||
    *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
  throw std::runtime_error("Land checkpoint requires land over campaign");
 // A corruption mission supplies a tactical hero and a suspended planet,
 // without an invading campaign company. Check both registries directly.
 if(Utapau_Checkpoint()){
  auto* planet=collision::Find_Object_By_Id(Read<void*>(modes[1],0x18),26);
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  if(!planet||!player||Read<int>(player,0x4c)!=6||Read<int>(team,0x58)!=6||
     collision::Find_Object_By_Id(Read<void*>(modes[0],0x18),Read<unsigned>(team,0x50))!=team)
   throw std::runtime_error("Missing Utapau hero, player or planet");
  auto* type=Read<const char*>(planet,0x298);
  std::fprintf(stderr,"Fork Utapau checkpoint: phase=%s hero=%u planet=%u name=%s type=%u owner=%d frame=%u credits=%.2f\n",
     phase,Read<unsigned>(team,0x50),Read<unsigned>(planet,0x50),reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str(),
     Read<unsigned>(type,0x11c),Read<int>(planet,0x58),Read<unsigned>(modes[1],0x10),Read<float>(player,0x70));
  std::fflush(stderr);
  return;
 }
 for(int layer=0;layer<2;++layer){
  auto* registry=Read<void*>(modes[layer],0x18);
  const auto id=layer?root:Read<unsigned>(team,0x50);
  auto* leader=registry?collision::Find_Object_By_Id(registry,id):nullptr;
  if(!leader||(!layer&&leader!=team))throw std::runtime_error("Land checkpoint lost its root");
  unsigned count=0;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
   auto* parent=Read<void*>(unit,0x2b0);
   auto* ancestor=unit;
   for(int depth=0;ancestor&&ancestor!=leader&&depth<16;++depth)ancestor=Read<void*>(ancestor,0x2b0);
   if(ancestor!=leader)continue;
   auto* type=Read<void*>(unit,0x298);
   if(!type||Read<int>(unit,0x58)!=Read<int>(team,0x58))
    throw std::runtime_error("Land checkpoint lost member type or owner");
   std::fprintf(stderr,"Fork land roster: phase=%s layer=%d root=%u id=%u type=%u owner=%d parent=%u\n",
     phase,layer,id,Read<unsigned>(unit,0x50),Read<unsigned>(type,0x11c),Read<int>(unit,0x58),
     parent?Read<unsigned>(parent,0x50):0x3fffff);
   ++count;
  }
  std::fflush(stderr);
  if(count<2)throw std::runtime_error("Incomplete land checkpoint roster");
 }
}
// Only runs after the private Gateways reader has checked the Utapau reward.
static void Probe_Bothawui(unsigned updates){
 static unsigned started=0,trained=0,actor=0,opened=0,submitted=0,last=0;
 static void* definition=nullptr;
 static bool charged=false,done=false;
 if(done||last==updates)return;
 last=updates;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto find=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto* home=find(28);
 auto* planet=find(6);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 if(!home||!planet||!player||!bar||Read<int>(home,0x58)!=6||Read<int>(planet,0x58)!=0||
    Read<int>(player,0x4c)!=6||!Read<void*>(home,0xd0))throw std::runtime_error("Lost Gateways campaign");
 const auto frame=Read<unsigned>(mode,0x10);
 const auto credits=Read<float>(player,0x70);
 const auto before=queue->Count;
 auto* sets=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(Read<void*>(home,0xd0))+8);
 if(!started){
  if(!find(886)||Read<int>(find(886),0x58)!=6||!find(800)||Read<void*>(find(800),0x2b0)!=home||
     !Read<void*>(planet,0xb8)||Read<int>(Read<void*>(planet,0xb8),0x2f4)!=-1||
     credits!=20200||leaf::Get_Dword_Entry_Or_Zero(player,2)!=1||leaf::Get_Dword_Entry_Or_Zero(player,1))
   throw std::runtime_error("Unexpected Bothawui mission source");
  auto* directory=foundation::Type_Directory_Field<void,0>();
  int id=0;
  for(;id<foundation::Type_Directory_Count(directory);++id){
   auto* type=foundation::Type_Directory_Element_As<void>(directory,id);
   if(type&&!_stricmp(reinterpret_cast<game_stl::String*>(static_cast<char*>(type)+0xf8)->c_str(),"UNDERWORLD_SABOTEUR_TEAM")){
    definition=type;break;
   }
  }
  if(!definition)throw std::runtime_error("Missing Defiler company definition");
  int failure=0;std::uint64_t detail[6]{};
  const bool allowed=leaf::Can_Produce_Type_WC(player,definition,home,1,0,&failure,detail);
  const bool available=leaf::Can_Queue_Production_WK(player,definition,home);
  std::fprintf(stderr,"Fork Bothawui recruit: frame=%u type=%d planet=28 palace=800 hero=886 credits=%.2f allowed=%u available=%u failure=%d queues=%d,%d\n",
    frame,id,credits,unsigned(allowed),unsigned(available),failure,sets[0].ActiveCount,sets[1].ActiveCount);
  std::fflush(stderr);
  if(!allowed||!available||sets[0].ActiveCount||sets[1].ActiveCount)throw std::runtime_error("Defiler production unavailable");
  auto* event=events::Create_Production_Event();
  leaf::Store_Record_0x48_To_0x5c(event,id,28,-1,0,-1,-1);
  if(!leaf::Add_Outgoing_Event_SL(queue,event)||queue->Last!=event||queue->Count!=before+1||event->Type!=7)
   throw std::runtime_error("No scheduled Defiler production order");
  started=updates;
  return;
 }
 if(updates>started+1800)throw std::runtime_error("Bothawui mission timed out");
 if(!trained){
  for(int side=0;side<2;++side)if(sets[side].ActiveCount){
   auto* item=sets[side].Vector[0];
   if(sets[side].ActiveCount!=1||!item||item->Type!=definition||item->Building!=28||item->Player!=6)
    throw std::runtime_error("Wrong Defiler production queue");
   if(charged&&(updates-started)%300==0){
    std::fprintf(stderr,"Fork Bothawui progress: frame=%u remaining=%.3f\n",frame,item->Remaining);std::fflush(stderr);
   }
   if(!charged){
    std::fprintf(stderr,"Fork Bothawui production: frame=%u side=%d cost=%.2f time=%.2f balance=%.2f\n",
       frame,side,item->Cost,item->Time,credits);std::fflush(stderr);
    charged=true;
    engine::graphics::Request_Development_Stage_Capture();
   }
   return;
  }
  if(!charged){
   if(updates>started+20)throw std::runtime_error("Missing Defiler production");
   return;
  }
  // Galactic companies are represented by transports. Match their effective type.
  const float zero[3]{};
  auto* teams=static_cast<DynamicVectorClass<void*>*>(leaf::Filter_Objects_KX(registry,-1,-1,-1,zero,0.f,INT_MAX,-1));
  for(int i=0;teams&&i<teams->ActiveCount;++i){
   auto* team=teams->Vector[i];
   if(!team||Read<int>(team,0x58)!=6||(Read<unsigned char>(team,0x3a0)&2))continue;
   if(leaf::GameObject_Get_Effective_Type_OV(team)!=definition)continue;
   const auto id=Read<unsigned>(team,0x50);
   if(id<88713||find(id)!=team)throw std::runtime_error("Wrong new Defiler identity");
   auto* members=::gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(team));
   if(!members||members->ActiveCount!=1||!members->Vector[0])throw std::runtime_error("Incomplete Defiler company");
   actor=Read<unsigned>(members->Vector[0],0x50);
   std::fprintf(stderr,"Fork Bothawui trained: frame=%u team=%u actor=%u credits=%.2f update=%u\n",frame,id,actor,credits,updates);
   std::fflush(stderr);
   if(!leaf::Queue_Special_Ability_SZ(bar,team,planet)||queue->Count!=before+1||queue->Last->Type!=13)
    throw std::runtime_error("Bothawui Defiler activation rejected");
   trained=updates;return;
  }
  return;
 }
 if(submitted){
  if(updates!=submitted+2&&updates!=submitted+165)return;
  auto* request=engine::modes::Manager_Field<engine::modes::Mode_Request,0xf0>();
  std::fprintf(stderr,"Fork Bothawui request: frame=%u active=%u kind=%d planet=%d attacker=%d choice=%d credits=%.2f map=%s plot=%s\n",
    frame,unsigned(request->Active),request->Kind,request->Planet_Id,request->Attacker,
    *engine::modes::Manager_Field<int,0x1f8>(),credits,request->Map.c_str(),request->Override.c_str());
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
  if(updates==submitted+165){
   done=true;
   if(engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1")defiler_ready_at=updates;
  }
  return;
 }
 if(!Read<unsigned char>(bar,0x2b58)){
  if(opened||updates>trained+30)throw std::runtime_error("No active Bothawui panel");
  return;
 }
 auto* choices=Read<char*>(bar,0x2b30);
 if(!choices||Read<int>(bar,0x2b38)!=3||Read<unsigned>(bar,0x2b40)!=actor||
    Read<unsigned char>(bar,0x2b44)||Read<void*>(bar,0x2b48)!=planet)throw std::runtime_error("Wrong Bothawui choices");
 if(!opened){
  for(int i=0;i<3;++i){
   auto* option=choices+0x68*i;
   bool eligible=leaf::Corruption_Requirements_Met(option,player);
   std::fprintf(stderr,"Fork Bothawui option: slot=%d kind=%d cost=%.2f mission=%d required=%d eligible=%u\n",
    i,Read<int>(option,0),Read<float>(option,4),Read<int>(option,0x24),Read<int>(option,0x28),unsigned(eligible));
   std::fflush(stderr);
   if(eligible!=(i==0))throw std::runtime_error("Unexpected Bothawui prerequisites");
   if(i){
    engine::ui::Named_Callback_140347970(engine::ui::Named_Binding(0x389+i));
    if(queue->Count!=before||!Read<unsigned char>(bar,0x2b58))throw std::runtime_error("Locked Bothawui option accepted");
   }
  }
  opened=updates;
  engine::graphics::Request_Development_Stage_Capture();return;
 }
 if(updates<opened+15)return;
 engine::ui::Named_Callback_140347970(engine::ui::Named_Binding(0x389));
 auto* event=queue->Last;
 if(queue->Count!=before+1||!event||event->Type!=13||Read<unsigned>(event,0x138)!=6||
    Read<unsigned>(event,0x13c)!=6||Read<unsigned>(event,0x140)!=actor||Read<int>(event,0xd0)!=0||
    Read<float>(event,0xd4)!=1000||Read<unsigned char>(bar,0x2b58))throw std::runtime_error("Wrong Intimidation order");
 submitted=updates;
}
static bool Pick_Galactic_Widget(void*,void*,float*);
// Isolated ForkRelief reader. Use the orbit button and the actual ability
// slot so movement, selection and activation all go through player input.
static bool Probe_Paid_Removal(void* mode,unsigned updates,unsigned renders,bool loading,bool& request_save) {
 static unsigned start=updates,pressed=0,hovered=0,dropped=0,due=0,cleared=0;
 static float credits=0;
 static LPARAM source{},target{};
 static bool away=false,arrived=false,visible=false;
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* registry=Read<void*>(mode,0x18);
 auto find=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto* planet=find(5);
 auto* ship=find(829);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 if(!planet||!ship||!bar||!player||Read<int>(player,0x4c)!=0||Read<int>(planet,0x58)!=0)
  throw std::runtime_error("Lost Rebel removal context");
 auto* actor=find(830);
 if(!actor||Read<void*>(actor,0x2b0)!=ship||Read<int>(actor,0x58)!=0)
  throw std::runtime_error("Lost Mothma or her transport");
 auto* pack=Read<void*>(planet,0xb8);
 if(!pack)throw std::runtime_error("Missing Bespin data");
 const unsigned frame=Read<unsigned>(mode,0x10);
 const int corruption=Read<int>(pack,0x2f4);
 const unsigned busy=Read<unsigned char>(pack,0x2e3);
 const float balance=Read<float>(player,0x70);
 if(updates>start+1100)throw std::runtime_error("Paid removal timed out");
 if(loading&&!due){
  due=Read<unsigned>(pack,0x2ec);
  const unsigned base=Read<unsigned>(pack,0x2e8);
  if(!busy||due-base!=90||frame<base||frame>=due||corruption!=1||!Read<void*>(pack,0x300))
   throw std::runtime_error("Invalid loaded removal state");
  std::fprintf(stderr,"Fork removal restored: start=%u due=%u frame=%u balance=%.2f corruption=1 effect=1\n",base,due,frame,balance);
  credits=balance+1350.0f;
 }
 if(dropped||loading){
  void* location=ship;
  for(int i=0;location&&i<8&&Read<unsigned char>(location,0x335)==0xff;++i)location=Read<void*>(location,0x2b0);
  if(!loading&&!away&&location!=find(13)){
   away=true;
   std::fprintf(stderr,"Fork removal departure: frame=%u credits=%.2f\n",frame,balance);
  }
  if(!loading&&!arrived&&location==planet){
   arrived=true;
   std::fprintf(stderr,"Fork removal arrival: frame=%u credits=%.2f\n",frame,balance);
  }
  if(!due&&!busy&&balance!=credits)throw std::runtime_error("Balance changed before arrival payment");
  if(!due&&busy){
   const auto base=Read<unsigned>(pack,0x2e8);
   due=Read<unsigned>(pack,0x2ec);
   std::fprintf(stderr,"Fork removal paid: start=%u due=%u frame=%u balance=%.2f delta=%.2f corruption=%d\n",
     base,due,frame,balance,credits-balance,corruption);
   if(!away||!arrived||due-base!=90||corruption!=1||credits-balance!=1350.0f)throw std::runtime_error("Invalid removal timer or payment");
  }
  if(due&&(balance!=credits-1350.0f||location!=planet))throw std::runtime_error("Removal payment or hero changed");
  if(due&&busy&&(corruption!=1||Read<unsigned>(pack,0x2ec)!=due||Read<unsigned>(pack,0x2e8)!=due-90||
                 !Read<void*>(pack,0x300)||frame>due+1))
   throw std::runtime_error("Removal timer changed or expired without clearing");
  if(!due)return false;
  static unsigned effect_id=0x3fffff;
  if(busy){
   auto* effect=Read<void*>(pack,0x300);
   const auto id=Read<unsigned>(effect,0x50);
   if(find(id)!=effect||(Read<unsigned>(effect,0x3a0)&2)||Read<unsigned char>(pack,0x2e2)||Read<int>(pack,0x2f8)!=-1)
    throw std::runtime_error("Invalid active removal effect or competing order");
   if(effect_id==0x3fffff){
    effect_id=id;
    std::fprintf(stderr,"Fork removal effect: id=%u type=%u registered=1\n",id,Read<unsigned>(Read<void*>(effect,0x298),0x11c));
   }
   if(id!=effect_id)throw std::runtime_error("Changed active removal effect");
  }
  // Observe the real progress label after layout, including its delayed dismissal.
  void* progress=nullptr;
  auto* records=Read<Planet_Record*>(bar,0xde0);
  for(int i=0;i<Read<int>(bar,0xde8);++i)
   if(records[i].Object==planet)progress=Read<void*>(&records[i],0xe8+17*8);
  const bool shown=progress&&!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(progress));
  static bool dismissed=false;
  if(!visible&&busy&&shown&&(loading||(Read<unsigned char>(bar,0x26b2)&&Read<unsigned char>(bar,0x2a30)==255&&Read<int>(bar,0x2a28)>=4))){
   engine::graphics::Request_Development_Stage_Capture();
   visible=true;
   std::fprintf(stderr,"Fork removal %s: frame=%u render=%u\n",loading?"progress":"message",frame,renders);
  }
  if(busy&&visible&&shown&&frame>=due-70)request_save=true;
  if(!busy){
   if(frame<due||corruption!=-1||Read<unsigned char>(pack,0x2e2)||Read<std::uint64_t>(pack,0x2e8)||Read<void*>(pack,0x300))
    throw std::runtime_error("Early or incomplete Bespin cleanup");
   if(!cleared){
    cleared=frame;
    std::fprintf(stderr,"Fork removal cleared: frame=%u due=%u effect=0 timer=0\n",frame,due);
   }
   if(visible&&!dismissed&&progress&&!shown&&frame>=cleared+5){
    dismissed=true;
    std::fprintf(stderr,"Fork removal dismissed: frame=%u render=%u\n",frame,renders);
    engine::graphics::Request_Development_Stage_Capture();
   }
   if(frame>=cleared+30){
    if(find(effect_id))throw std::runtime_error("Removal left its effect registered");
    std::fprintf(stderr,"Fork removal effect released: id=%u registered=0\n",effect_id);
    if(!dismissed||!progress||shown)throw std::runtime_error("Missing removal progress or dismissal");
    std::fprintf(stderr,"Fork removal complete: frame=%u due=%u balance=%.2f corruption=-1 busy=0\n",frame,due,balance);
    std::fflush(stderr);
    return true;
   }
  }
  return false;
 }
 if(updates<start+4)return false;
 if(busy||corruption!=1||Read<unsigned char>(pack,0x2e2)||!Read<void*>(pack,0x300))throw std::runtime_error("Bespin removal is unavailable");
 auto* rows=Read<Planet_Record*>(bar,0xde0);
 RECT client{};GetClientRect(Current().Window,&client);
 auto point=[&](void* widget,LPARAM& pixel){
  float xy[2]{};
  if(!Pick_Galactic_Widget(bar,widget,xy))return false;
  pixel=MAKELPARAM(static_cast<short>(xy[0]),static_cast<short>(xy[1]));
  return true;
 };
 auto move=[](LPARAM p,bool held){
  SendMessageA(Current().Window,WM_MOUSEMOVE,held?MK_LBUTTON:0,p);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p));
 };
 // Clear the orbital transport panel so the selected company boards alone.
 static Fleet_Drag_Probe falcon;
 if(!falcon.arrived){
  static const std::vector<unsigned> crew{788};
  Run_Fleet_Drag(updates,falcon,&crew,5,791,true,1);
  if(!falcon.queued&&updates>start+60)throw std::runtime_error("Falcon departure missing");
  return false;
 }
 static unsigned stage=0,at=0,boarding=updates;
 static LPARAM mouse{};
 auto* home=find(13);
 auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();
 auto advance=[&](){
  ++stage;at=renders;
  std::fprintf(stderr,"Fork removal boarding: stage=%u frame=%u update=%u\n",stage,frame,updates);
 };
 auto click=[&](){
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,mouse);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,mouse);
 };
 auto control=[](unsigned id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));};
 if(stage<13){
  if(updates>boarding+280)throw std::runtime_error("Hoth boarding timed out");
  if(renders<=at+3)return false;
  switch(stage){
   case 0:{
    float x=0,y=0;
    if(!home||!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(home)+0x78,&x,&y,nullptr))
     throw std::runtime_error("Hoth is out of view");
    for(int dy:{0,12,-12,20,-20})for(int dx:{0,12,-12,20,-20}){
     float pixel[2]{x*client.right+dx,y*client.bottom+dy};
     void* hit=nullptr;void* token=nullptr;
     leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
     if(hit||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=home)continue;
     mouse=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
     move(mouse,false);advance();return false;
    }
    throw std::runtime_error("No exposed Hoth surface");
   }
   case 1:click();advance();break;
   case 2:
    if(Read<void*>(bar,0x2150)!=home)throw std::runtime_error("Hoth selection failed");
    SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),mouse);advance();break;
   case 3:
    if(camera->Mode==3&&camera->Focus==home){
     SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),mouse);advance();
    }
    break;
   case 4:
    if(!Read<unsigned char>(bar,0x2a34))break;
    for(unsigned id=0x32f;id<=0x338;++id){
     auto* w=control(id);
     if(!w||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)!=reinterpret_cast<std::uintptr_t>(ship)||!point(w,mouse))continue;
     move(mouse,false);advance();break;
    }
    break;
   case 5:
    SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,mouse);
    if(auto* held=Read<void*>(bar,0x2160);!held||
       leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(held),0)!=reinterpret_cast<std::uintptr_t>(ship))
     throw std::runtime_error("Missing ground hero selection");
    advance();break;
   case 6:
    for(unsigned id=0x2cb;id<=0x2de;++id){
     auto* w=control(id);
     if(!w||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)||!point(w,mouse))continue;
     move(mouse,true);advance();break;
    }
    break;
   case 7:
    engine::graphics::Request_Development_Stage_Capture();
    SendMessageA(Current().Window,WM_LBUTTONUP,0,mouse);advance();break;
   case 8:{
    auto* fleet=Read<void*>(ship,0x2b0);
    if(fleet&&Read<unsigned char>(fleet,0x336)!=0xff&&Read<void*>(fleet,0x2b0)==home)advance();
    break;
   }
   case 9:
    if(point(control(0x2c3),mouse)){move(mouse,false);advance();}
    break;
   case 10:click();advance();break;
   case 11:
    if(!Read<unsigned char>(bar,0x2a34)){
     SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,static_cast<short>(-WHEEL_DELTA)),mouse);advance();
    }
    break;
   case 12:if(!camera->Mode)advance();break;
  }
  return false;
 }
 if(renders<at+8)return false;
 if(!pressed){
  for(int i=0;i<Read<int>(bar,0xde8);++i)if(rows[i].Object==find(13)){
   for(int j=0;j<3;++j){
    auto* fleet=Read<void*>(&rows[i],8+j*8);
    if(!fleet)continue;
    std::fprintf(stderr,"Fork removal source: fleet=%u slot=%d frame=%u\n",Read<unsigned>(fleet,0x50),j,frame);
    auto* widget=Read<void*>(&rows[i],0x20+j*8);
    if(fleet!=Read<void*>(ship,0x2b0)||!point(widget,source))continue;
    move(source,false);
    SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,source);
    if(Read<void*>(bar,0x2160)!=widget)throw std::runtime_error("Mothma orbit selection failed");
    pressed=updates;
    return false;
   }
  }
  if(renders==at+10)engine::graphics::Request_Development_Stage_Capture();
  if(renders>at+50)throw std::runtime_error("Missing Mothma orbit widget");
  return false;
 }
 if(updates==pressed+1)move(MAKELPARAM(LOWORD(source)+40,HIWORD(source)),true);
 if(updates<pressed+3)return false;
 for(int i=0;i<Read<int>(bar,0xde8);++i)if(rows[i].Object==planet){
  auto* button=Read<void*>(&rows[i],0x148);
  if(!hovered){
   if(!point(button,target)||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(button),1)!=8){
     if(updates>pressed+15)throw std::runtime_error("Bespin removal button unavailable");
    return false;
   }
   move(target,true);
   hovered=updates;
   return false;
  }
  if(updates<=hovered+1)return false;
  if(Read<void*>(bar,0x21a0)!=button||Read<int>(button,0xa8)!=0x206)throw std::runtime_error("Wrong removal drop widget");
  engine::graphics::Request_Development_Stage_Capture();
  if(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(button),2)!=reinterpret_cast<std::uintptr_t>(ship))
   throw std::runtime_error("Wrong actor on removal button");
  credits=balance;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,target);
  move(MAKELPARAM(client.right/3,client.bottom/3),false);
  dropped=updates;
  std::fprintf(stderr,"Fork removal drop: frame=%u transport=%u actor=%u planet=%u credits=%.2f\n",
               frame,Read<unsigned>(ship,0x50),Read<unsigned>(actor,0x50),Read<unsigned>(planet,0x50),credits);
  return false;
 }
 throw std::runtime_error("Missing Bespin campaign row");
}

// After a completed removal, issue a new order from the saved map. The
// same drag must work after closing the writer and after a fresh load.
static bool Probe_Clean_Return(void* mode,unsigned updates,bool fresh){
 static Fleet_Drag_Probe journey;
 static const std::vector<unsigned> expected{829u};
 static unsigned first=updates,arrival=0;
 auto* registry=Read<void*>(mode,0x18);
 auto find=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto* planet=find(5);
 auto* home=find(13);
 auto* ship=find(829);
 auto* hero=find(830);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 if(!planet||!home||!ship||!hero||!player||Read<int>(player,0x4c)!=0||
    Read<int>(ship,0x58)!=0||Read<int>(hero,0x58)!=0||Read<void*>(hero,0x2b0)!=ship)
  throw std::runtime_error("Lost transport or passenger after clearing Bespin");
 auto* pack=Read<void*>(planet,0xb8);
 if(!pack||Read<unsigned char>(pack,0x2e2)||Read<unsigned char>(pack,0x2e3)||
    Read<std::uint64_t>(pack,0x2e8)||Read<int>(pack,0x2f4)!=-1||Read<int>(pack,0x2f8)!=-1||
    Read<void*>(pack,0x300)||find(41036)||Read<float>(player,0x70)!=13087.5f)
  throw std::runtime_error("Bespin cleanup or payment did not persist");
 if(updates>first+550)throw std::runtime_error("Return from Bespin timed out");
 if(updates<first+6)return false;
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* rows=Read<Planet_Record*>(bar,0xde0);
 void* progress=nullptr;
 for(int i=0;i<Read<int>(bar,0xde8);++i)
  if(rows[i].Object==planet)progress=Read<void*>(&rows[i],0xe8+17*8);
 if(!progress||!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(progress)))
  throw std::runtime_error("Unexpected progress label on cleared Bespin");
 const unsigned frame=Read<unsigned>(mode,0x10);
 auto* fleet=Read<void*>(ship,0x2b0);
 if(!journey.attempted){
  if(!fleet||Read<void*>(fleet,0x2b0)!=planet||Read<int>(fleet,0x58)!=0)
   throw std::runtime_error("Missing transport fleet at Bespin");
  std::fprintf(stderr,"Fork clean departure ready: fresh=%u frame=%u fleet=%u effect=0 progress=0 balance=13087.50\n",
               unsigned(fresh),frame,Read<unsigned>(fleet,0x50));
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(!journey.arrived){
  Run_Fleet_Drag(updates,journey,&expected,13,journey.attempted?0x3fffffu:Read<unsigned>(fleet,0x50),true,0);
  if(!journey.stage&&!journey.queued)throw std::runtime_error("Missing pickable Bespin return route");
  return false;
 }
 if(!fleet||Read<int>(fleet,0x58)!=0||Read<void*>(fleet,0x2b0)!=home||Read<unsigned char>(fleet,0x336)==0xff)
  throw std::runtime_error("Missing transport fleet in Hoth orbit");
 if(!arrival){
  arrival=frame;
  std::fprintf(stderr,"Fork clean arrival: frame=%u fleet=%u ship=829 passenger=830 planet=13\n",frame,Read<unsigned>(fleet,0x50));
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(frame<arrival+30)return false;
 if(Read<void*>(bar,0x2150)!=home)throw std::runtime_error("Hoth selection lost during return");
 auto company=Ground_Records(829);
 if(company.size()!=2||company.front().Id!=829||company.back().Id!=830||
    company.front().Parent!=Read<unsigned>(fleet,0x50)||company.back().Parent!=829)
  throw std::runtime_error("Unexpected company on return to Hoth");
 arrival_landing={829,13,updates,std::move(company)};
 std::fprintf(stderr,"Fork clean return complete: frame=%u effect=0 progress=0 balance=13087.50\n",frame);
 std::fprintf(stderr,"Fork reunion selected: planet=13 fleet=%u frame=%u update=%u\n",Read<unsigned>(fleet,0x50),frame,updates);
 std::fprintf(stderr,"Fork arrival landing requested: transport=829 planet=13 records=2 update=%u\n",updates);
 std::fflush(stderr);
 return true;
}

// Check the completed structure in a fresh process. Keep only IDs between
// updates because the sale event destroys its target asynchronously.
static void Probe_Mine_Sale(void* mode,unsigned updates,unsigned renders,unsigned building){
 static unsigned first=updates,stage=0,at=0,previous=0,sold=0;
 static float before=0;
 static int refund=0;
 static LPARAM point{};
 static std::vector<unsigned> retained;
 if(stage==8)return;
 if(updates>first+3100)throw std::runtime_error("Hoth sale did not reach day thirteen");
 if(Handle_Production_Defense(updates,renders))return;
 auto* registry=Read<void*>(mode,0x18);
 auto find=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto* home=find(13);
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* pack=home?Read<void*>(home,0xb8):nullptr;
 if(!home||!pack||!bar||!player||Read<int>(home,0x58)!=0||Read<int>(player,0x4c)!=0)
  throw std::runtime_error("Lost Hoth or local player during mine sale");
 auto* sites=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(pack)+0x150);
 auto* mine=find(building);
 const auto frame=Read<unsigned>(mode,0x10);
 const auto balance=Read<float>(player,0x70);
 if(stage<6&&(!mine||Read<void*>(mine,0x2b0)!=home||Read<int>(mine,0x58)!=0||
    Read<unsigned>(Read<void*>(mine,0x298),0x11c)!=1079873996||sites->ActiveCount!=3||
    std::count(sites->Vector,sites->Vector+3,mine)!=1))
  throw std::runtime_error("Missing completed Hoth mine before sale");
 if(previous!=frame){
  if(!previous||frame==14850||frame==14851||frame==16200||frame==16201||frame==16230){
   std::fprintf(stderr,"Fork resale economy: frame=%u previous=%u due=%u day=%u credits=%.2f buildings=%d mine=%u\n",
    frame,Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),Read<unsigned>(mode,0x370),balance,sites->ActiveCount,mine?building:0u);
   if(frame==14850||frame==16200)Trace_Assault_Galaxy(mode,frame==14850?"with_mine":"after_sale");
   if(frame==14851||frame==16201)engine::graphics::Request_Development_Stage_Capture();
  }
  previous=frame;
 }
 if(stage==7){
  if(mine||sites->ActiveCount!=2||(frame<16201&&balance!=before+refund))
   throw std::runtime_error("Sale repeated or building returned");
  for(auto id:retained)if(!find(id)||std::count(sites->Vector,sites->Vector+2,find(id))!=1)
   throw std::runtime_error("Sale lost an unrelated structure");
  if(frame>=16230){
   std::fprintf(stderr,"Fork resale complete: frame=%u removed=%u retained=%u,%u balance=%.2f\n",
    frame,building,retained[0],retained[1],balance);
   std::fflush(stderr);stage=8;
  }
  return;
 }
 if(stage==6){
  if(mine&&updates<sold+60)return;
  std::fprintf(stderr,"Fork resale result: frame=%u target=%u present=%u buildings=%d balance=%.2f\n",
    frame,building,unsigned(mine!=nullptr),sites->ActiveCount,balance);
  std::fflush(stderr);
  if(mine||sites->ActiveCount!=2||balance!=before+refund)
   throw std::runtime_error("Incorrect Hoth mine sale or refund");
  engine::graphics::Request_Development_Stage_Capture();stage=7;return;
 }
 if(frame<14880||renders<=at+3)return;
 if(frame>15180)throw std::runtime_error("Hoth sale control timed out");
 if(!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
 auto move=[&](float* xy){
  point=MAKELPARAM(static_cast<short>(xy[0]),static_cast<short>(xy[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 };
 auto next=[&](){
  ++stage;at=renders;
  std::fprintf(stderr,"Fork resale input: stage=%u frame=%u render=%u\n",stage,frame,renders);
  engine::graphics::Request_Development_Stage_Capture();
 };
 auto click=[&](){
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
 };
 if(stage==0){
  float x=0,y=0;
  RECT client{};GetClientRect(Current().Window,&client);
  if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(home)+0x78,&x,&y,nullptr))
   throw std::runtime_error("Cannot project Hoth for sale");
  for(int dy:{0,12,-12,20,-20})for(int dx:{0,12,-12,20,-20}){
   float xy[2]{x*client.right+dx,y*client.bottom+dy};
   void* hit=nullptr;void* token=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,xy,&hit);
   if(hit||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),xy,&token)!=home)continue;
   move(xy);next();return;
  }
  throw std::runtime_error("No visible Hoth surface for sale");
 }
 if(stage==1){click();next();return;}
 if(Read<void*>(bar,0x2150)!=home)throw std::runtime_error("Sale lost Hoth selection");
 float pixel[2]{};
 auto bound=[&](void* widget){
  return widget&&leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)==reinterpret_cast<std::uintptr_t>(mine)
     &&Pick_Galactic_Widget(bar,widget,pixel);
 };
 if(stage==2){
  // Planet_structure markers are on the focused planet, one wheel step
  // from the overview. A second step would open the garrison layout.
  static bool zoomed=false;
  auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();
  if(!zoomed){
   zoomed=true;at=renders;
   std::fprintf(stderr,"Fork resale focus: mode=%d frame=%u\n",int(camera->Mode),frame);
   if(camera->Mode!=3||camera->Focus!=home)
    SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),point);
   return;
  }
  if(camera->Mode!=3||camera->Focus!=home||Read<unsigned char>(bar,0x2a34))return;
  for(unsigned id=0x6a;id<0x73;++id){
   auto* marker=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!bound(marker))continue;
   const auto paid=Read<float>(mine,0x32c);
   refund=leaf::Round_Float_To_Int(paid/2.f);
   std::fprintf(stderr,"Fork resale marker: widget=%u target=%u paid=%.2f refund=%d\n",id,building,paid,refund);
   if(paid!=375.f)throw std::runtime_error("Mine lost its paid cost");
   for(int i=0;i<3;++i)if(sites->Vector[i]!=mine)retained.push_back(Read<unsigned>(sites->Vector[i],0x50));
   move(pixel);next();return;
  }
  return;
 }
 if(stage==3){
  SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);
  SendMessageA(Current().Window,WM_RBUTTONUP,0,point);
  next();return;
 }
 if(stage==4){
  if(!bound(Read<void*>(bar,0x20d0)))return;
  move(pixel);next();return;
 }
 if(stage==5){
  if(!bound(Read<void*>(bar,0x20d0)))throw std::runtime_error("Stale Hoth sell button");
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
  const auto count=outgoing->Count;
  before=balance;
  click();
  auto* event=outgoing->Last;
  if(outgoing->Count!=count+1||!event||event->Type!=46||event->PlayerID!=0||
     Read<unsigned>(event,0x48)!=building||!event->Unknown_Slot_7())
   throw std::runtime_error("Missing Hoth sell event");
  std::fprintf(stderr,"Fork resale click: frame=%u target=%u event=46 player=0 credits=%.2f\n",frame,building,before);
  sold=updates;next();
 }
}

// Continue the clean-save return through a normal production click and
// both sides of the next two income payments. No simulated transactions.
static void Probe_Hoth_Mine(void* mode,unsigned updates,unsigned renders,bool fresh,bool& request_save,unsigned& completed){
 static void* restored_type=nullptr;
 static unsigned start=updates,stage=0,at=0,previous=0,order=0,finished=0,building=0;
 static int selected=-1;
 static LPARAM point{};
 static float quote=0,initial=0;
 static std::vector<unsigned> prior;
 if(stage==6)return;
 if(updates>start+3400)throw std::runtime_error("Hoth mining order timed out");
 if(Handle_Production_Defense(updates,renders))return;
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* registry=Read<void*>(mode,0x18);
 auto* home=collision::Find_Object_By_Id(registry,13);
 if(!home||!bar||!player||Read<int>(home,0x58)!=0||Read<int>(player,0x4c)!=0)
  throw std::runtime_error("Missing local Hoth production context");
 const auto frame=Read<unsigned>(mode,0x10);
 const auto credits=Read<float>(player,0x70);
 auto* sites=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(home,0xb8))+0x150);
 auto* queue=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(Read<void*>(home,0xd0))+8);
 // A fresh process must follow the deserialized order without clicking Buy.
 if(fresh&&!stage){
  auto* item=queue->ActiveCount==1&&queue->Vector?queue->Vector[0]:nullptr;
  if(!item||!item->Type||Read<unsigned>(item->Type,0x11c)!=1079873996u||item->Player||
     item->Building!=13||item->Time!=30.f||item->Cost!=375.f||item->Result)
   throw std::runtime_error("Missing active Hoth mine after load");
  const float span=leaf::Pair_Span_Over_Global_Divisor(item->Clock);
  if(!(span>0&&span<item->Time)||sites->ActiveCount!=2)
   throw std::runtime_error("Invalid Hoth mine progress after load");
  for(int i=0;i<sites->ActiveCount;++i)prior.push_back(Read<unsigned>(sites->Vector[i],0x50));
  restored_type=item->Type;
  order=frame-static_cast<unsigned>(std::lround((item->Time-span)*30.f));
  std::fprintf(stderr,"Fork mining resumed: frame=%u inferred_start=%u balance=%.2f\n",frame,order,credits);
  engine::graphics::Request_Development_Stage_Capture();
  stage=4;
 }
 const bool advanced=previous!=frame;
 if(advanced){
  const bool opening=!previous;
  previous=frame;
  if(opening||frame==13500||frame==13501||frame==14850||frame==14851||frame==14880){
   std::fprintf(stderr,"Fork mining economy: frame=%u previous=%u due=%u day=%u credits=%.2f buildings=%d queued=%d\n",
     frame,Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),Read<unsigned>(mode,0x370),credits,sites->ActiveCount,queue->ActiveCount);
   if(frame==13500||frame==14850)Trace_Assault_Galaxy(mode,frame==13500?"day10":"day11");
   if(frame==13501||frame==14851)engine::graphics::Request_Development_Stage_Capture();
  }
 }
 auto aim=[&](unsigned id){
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
  float xy[2]{};
  if(!Pick_Galactic_Widget(bar,widget,xy))return false;
  point=MAKELPARAM(static_cast<short>(xy[0]),static_cast<short>(xy[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  at=renders;return true;
 };
 if(stage<4&&(Read<void*>(bar,0x2150)!=home||!Current().Input_Enabled))
  throw std::runtime_error("Hoth production lost the selected planet or input");
 if(!stage){
  if(updates<start+4)return;
  if(queue->ActiveCount)throw std::runtime_error("Unexpected order before mining purchase");
  for(int i=0;i<sites->ActiveCount;++i)prior.push_back(Read<unsigned>(sites->Vector[i],0x50));
  engine::graphics::Request_Development_Stage_Capture();
  if(Read<unsigned char>(bar,0x21ac)){
   if(!aim(0x46)&&!aim(0x47))throw std::runtime_error("Missing ground production tab");
   stage=1;
  }else{at=renders;stage=2;}
  return;
 }
 if(renders<=at+3)return;
 if(stage==1){
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  at=renders;stage=2;return;
 }
 auto* directory=foundation::Type_Directory_Field<void,0>();
 if(stage==2){
  if(Read<unsigned char>(bar,0x21ac)){
   if(updates>start+40)throw std::runtime_error("Ground tab did not activate");
   return;
  }
  const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
  for(unsigned id=10;id<=last;++id){
   auto* w=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!w||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w)))continue;
   const int index=static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0));
   if(index<0||index>=foundation::Type_Directory_Count(directory))continue;
   auto* type=foundation::Type_Directory_Element_As<void>(directory,index);
   if(!type)continue;
   const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<char*>(type)+0xf8)->c_str();
   const int state=Read<int>(w,0x5f0);
   std::fprintf(stderr,"Fork mining option: id=%u index=%d name=%s state=%d\n",id,index,name,state);
   if(std::strcmp(name,"REBEL_GROUND_MINING_FACILITY")||state==4||state==5||
      !leaf::Can_Produce_Type_WC(player,type,home,1,0,nullptr,nullptr)||!aim(id))continue;
   selected=index;initial=credits;quote=static_cast<float>(leaf::Get_Type_Cost_VS(type,home));
   std::fprintf(stderr,"Fork mining quote: frame=%u index=%d crc=%u cost=%.2f balance=%.2f widget=%u\n",
                frame,index,Read<unsigned>(type,0x11c),quote,initial,id);
   engine::graphics::Request_Development_Stage_Capture();stage=3;return;
  }
  throw std::runtime_error("No eligible mining facility control at Hoth");
 }
 auto* type=fresh?restored_type:foundation::Type_Directory_Element_As<void>(directory,selected);
 if(stage==3){
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
  auto* before=outgoing->Last;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  unsigned matches=0;
  for(auto* e=before?before->Next:outgoing->First;e;e=e->Next)if(e->Type==7&&e->PlayerID==0){
   auto* event=static_cast<ProductionEventClass*>(e);
   if(event->Field_0x48==selected&&event->Field_0x4c==13&&!event->Flag_0x54)++matches;
  }
  if(matches!=1)throw std::runtime_error("Missing or duplicate local mining order");
  std::fprintf(stderr,"Fork mining click: frame=%u index=%d player=0 planet=13 event=7 count=1\n",frame,selected);
  stage=4;return;
 }
 if(stage==4){
  if(queue->ActiveCount){
   auto* item=queue->Vector[0];
   if(queue->ActiveCount!=1||!item||item->Player||item->Building!=13||item->Type!=type)
    throw std::runtime_error("Wrong mining queue entry");
   if(!order){
    order=frame;Observe_Shipyard(home,"mine");
    if(item->Cost!=quote||initial-credits!=item->Cost)throw std::runtime_error("Incorrect mining charge");
    engine::graphics::Request_Development_Stage_Capture();
   }
   if(advanced&&frame==13501)Observe_Shipyard(home,"mine_progress");
   if(advanced&&frame>=order+60&&frame<13500)request_save=true;
   return;
  }
  if(!order){
   if(updates>start+90)throw std::runtime_error("Mining order never started");
   return;
  }
  for(int i=0;i<sites->ActiveCount;++i){
   auto* site=sites->Vector[i];const auto id=Read<unsigned>(site,0x50);
   if(std::find(prior.begin(),prior.end(),id)!=prior.end())continue;
   if(building||Read<void*>(site,0x298)!=type||Read<int>(site,0x58)!=0||Read<void*>(site,0x2b0)!=home||
      collision::Find_Object_By_Id(registry,id)!=site)throw std::runtime_error("Unexpected Hoth construction result");
   building=id;
  }
  if(!building||sites->ActiveCount!=static_cast<int>(prior.size())+1)throw std::runtime_error("Missing Hoth mine");
  finished=frame;
  std::fprintf(stderr,"Fork mining built: frame=%u started=%u id=%u crc=%u buildings=%d balance=%.2f\n",
               frame,order,building,Read<unsigned>(type,0x11c),sites->ActiveCount,credits);
  engine::graphics::Request_Development_Stage_Capture();stage=5;return;
 }
 if(stage==5&&frame>=finished+15)completed=building;
 if(stage==5&&frame>=14880){
  if(!collision::Find_Object_By_Id(registry,building)||queue->ActiveCount||finished>=14850)
   throw std::runtime_error("Mining result missing at day twelve");
  std::fprintf(stderr,"Fork mining complete: frame=%u id=%u balance=%.2f\n",frame,building,credits);
  std::fflush(stderr);stage=6;
 }
}

void Trace_Myrkr_Queues(void* registry,unsigned frame,const char* label){
 // Observe the donor's three surface queues. Production event field 0x50
 // carries the AI request ID into Construction_Record::Flags and save column 5.
 using Order=engine::production::Construction_Record;
 constexpr unsigned worlds[]{3,10,19};
 for(unsigned i=0;i<3;++i){
  auto* planet=collision::Find_Object_By_Id(registry,worlds[i]);
  auto* data=planet?Read<void*>(planet,0xd0):nullptr;
  if(!data)throw std::runtime_error("Missing Myrkr replay production component");
  auto* list=reinterpret_cast<DynamicVectorClass<Order*>*>(static_cast<char*>(data)+8);
  const int count=list->ActiveCount;
  if(count<0||count>127||(count&&(!list->Vector||!list->Vector[0])))
   throw std::runtime_error("Invalid production head during Myrkr replay");
  const Order* order=count?list->Vector[0]:nullptr;
  if(!order)continue;
  if(!order->Type||!std::isfinite(order->Remaining))throw std::runtime_error("Invalid Myrkr production item");
  std::fprintf(stderr,"Fork Myrkr %s: frame=%u planet=%u count=%d type=%u player=%u request=%u remaining=%.7f\n",
   label,frame,worlds[i],count,Read<unsigned>(order->Type,0x11c),order->Player,order->Flags,order->Remaining);
 }
}

namespace {
bool Quiet_Campaign_Map(void* mode);
#include "campaign_cohort.inl"
#include "campaign_transit.inl"
}

void Probe_Fork_Save_Dialog(unsigned updates,unsigned renders,bool tactical_write){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_SAVE_DIALOG")=="1";
 static const bool jump_restore=enabled&&engine::development::Environment("EAW_FORK_HYPER_JUMP")=="restore";
 static const bool flagship=enabled&&engine::development::Environment("EAW_FORK_FLAGSHIP_CHECKPOINT")=="1";
 const bool turbo_reader=enabled&&Turbo_Load_Enabled();
 const bool turbo_writer=enabled&&Turbo_Save_Enabled();
 static const bool mixed=enabled&&engine::development::Environment("EAW_FORK_MIXED_FLEET")=="1";
 static const bool mixed_writer=mixed&&engine::development::Environment("EAW_FORK_MIXED_SAVE")=="save";
 static const bool mixed_reader=mixed&&engine::development::Environment("EAW_FORK_MIXED_SAVE")=="load";
 static const bool scout_writer=enabled&&Scout_Escort::Enabled()&&engine::development::Environment("EAW_FORK_SCOUT_SLOT")=="save";
 static const bool base_writer=scout_writer||(enabled&&Base_Attack()&&engine::development::Environment("EAW_FORK_BASE_POWER")=="save");
 static const bool foc_ion=Ion_Encounter()&&!Base_Title();
 static const bool scout_reader=enabled&&engine::development::Environment("EAW_FORK_SCOUT_SLOT")=="load";
 static const bool base_reader=scout_reader||(enabled&&(Base_Title()||foc_ion)&&engine::development::Environment("EAW_FORK_BASE_POWER")=="load");
 const unsigned source_count=scout_reader?2u:foc_ion?3u:1u;
 const bool checkpoint=base_writer||flagship||Land_Checkpoint()||Transport_Checkpoint_Enabled()||turbo_writer||mixed_writer;
 static const bool crossing=enabled&&engine::development::Environment("EAW_FORK_INTIMIDATION")=="travel";
 // A fresh land reader only needs the resumed story map and a clear UI.
 // It never compares an unrelated galaxy's frame with the saved battle frame.
 static const bool reward_reader=enabled&&engine::development::Environment("EAW_FORK_INTIMIDATION")=="reward";
 static const bool paid_writer=crossing&&engine::development::Environment("EAW_FORK_PAID_FLIGHT")=="save";
 static const bool paid_reader=crossing&&engine::development::Environment("EAW_FORK_PAID_FLIGHT")=="load";
 static const bool land_reader=crossing||reward_reader||(Land_Checkpoint()&&
    (engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1"||
     engine::development::Environment("EAW_FORK_BOTHAWUI")=="1"));
 // A sortie also reads an existing save. Wait for the briefing to close
 // and the map to advance before opening the native load dialog.
 static const bool sortie_reader=enabled&&engine::development::Environment("EAW_FORK_STATION")=="patrol-load"&&
    engine::development::Environment("EAW_FORK_PATROL_ROUTE")=="1";
 static const bool siege_reader=enabled&&Restoring_Byss_Battle();
 static const bool aura=enabled&&engine::development::Environment("EAW_FORK_WEAKEN_SAVE")=="1";
 static const bool siege_writer=sortie_reader&&engine::development::Environment("EAW_FORK_BYSS_CHECKPOINT")=="save";
 static const bool refuge_reader=enabled&&engine::development::Environment("EAW_FORK_BYSS_RETURN")=="load";
 static const bool haven_reader=enabled&&engine::development::Environment("EAW_FORK_HAVEN")=="load";
 static const bool outpost_reader=enabled&&engine::development::Environment("EAW_FORK_HAVEN")=="outpost";
 static const bool reconstruct=haven_reader&&engine::development::Environment("EAW_FORK_RECONSTRUCT")=="1";
 static const bool vergesso_reader=enabled&&engine::development::Environment("EAW_FORK_HAVEN")=="vergesso";
 static const bool save_retreat=outpost_reader&&engine::development::Environment("EAW_FORK_SAVE_RETREAT")=="1";
 static const auto day_ten=engine::development::Environment("EAW_FORK_DAY_TEN");
 static const bool income_writer=vergesso_reader&&day_ten=="save";
 static const bool income_reader=vergesso_reader&&day_ten=="load";
 static bool income_written=false;
 const bool income_slot=income_reader||income_written;
 static const auto relief=engine::development::Environment("EAW_FORK_BESPIN_RELIEF");
 static const bool relief_writer=income_reader&&relief=="save";
 static const bool relief_reader=income_reader&&relief=="load";
 static bool relief_written=false;
 // An uninterrupted battle must never authorize losses in the reload branch.
 static bool relief_defended[2]{};
 const bool relief_slot=relief_reader||relief_written;
 static const auto removal_mode=engine::development::Environment("EAW_FORK_PAID_REMOVAL");
 static const bool clean_writer=relief_reader&&removal_mode=="finish";
 static const bool clean_reader=relief_reader&&removal_mode=="return";
 static const bool removal_reader=clean_writer||(relief_reader&&removal_mode=="load");
 static const bool removal_writer=relief_reader&&removal_mode=="save";
 static bool removal_written=false;
 static const bool hoth_mine=clean_reader&&engine::development::Environment("EAW_FORK_HOTH_MINE")=="1";
 static const auto mine_restart=engine::development::Environment("EAW_FORK_MINE_RESTART");
 static const bool built_writer=hoth_mine&&mine_restart=="finish";
 static const bool built_reader=hoth_mine&&mine_restart=="sell";
 static const bool mine_reader=built_writer||(hoth_mine&&mine_restart=="load");
 static const bool mine_writer=hoth_mine&&mine_restart=="save";
 static bool mine_written=false;
 const bool built_slot=built_reader||(built_writer&&mine_written);
 const bool mine_slot=mine_reader||mine_written||built_reader;
 const bool clean_slot=clean_reader||(clean_writer&&removal_written);
 const bool removal_slot=removal_reader||removal_written;
 static bool vergesso_written=false;
 const bool vergesso_slot=vergesso_reader||vergesso_written;
 static bool outpost_written=false;
 const bool outpost_slot=outpost_reader||outpost_written;
 static const bool aftermath_reader=enabled&&engine::development::Environment("EAW_FORK_AURA_CAMPAIGN")=="load";
 static const auto slice_action=engine::development::Environment("EAW_FORK_SLICE_SAVE");
 static const auto gunship_action=engine::development::Environment("EAW_FORK_GUNSHIP");
 static const bool gunship_reader=enabled&&gunship_action=="load";
 static const bool slice_reader=enabled&&slice_action=="load"&&!gunship_reader;
 static bool gunship_written=false;
 static Gunship_Trip gunship;
 const bool gunship_slot=gunship_reader||gunship_written;
 static const bool slice_writer=enabled&&slice_action=="save";
 static bool slice_written=false;
 const bool slice_slot=slice_reader||slice_written;
 const bool map_reader=Defend_Restore::Enabled()||mixed_reader||turbo_reader||gunship_reader||slice_reader||engine::development::Environment("EAW_FORK_TEAM_SLICE")=="1"||aftermath_reader||vergesso_reader||outpost_reader||haven_reader||refuge_reader||siege_reader||land_reader||sortie_reader||(enabled&&engine::development::Environment("EAW_FORK_BYSS")=="load");
 if(!enabled||(map_reader&&!story_map_resumed)||(updates<(base_reader?200u:1000u)&&!map_reader&&!(checkpoint&&tactical_write)))return;
 if(checkpoint&&!tactical_write&&engine::development::Environment("EAW_FORK_TACTICAL_SAVE")=="1")return;
 // A named tactical restore can become a galactic writer after Return to
 // Galactic. Wait for the verified return before changing the active slot.
 static const auto team_action=engine::development::Environment("EAW_FORK_DROID_GARRISON");
 static const bool team_writer=team_action=="save";
 static const bool team_reader=team_action=="load";
 static const bool save_after_result=team_writer||engine::development::Environment("EAW_FORK_POSTBATTLE_SAVE")=="1";
 static const bool resume_tactical=engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 const bool campaign_after_battle=(checkpoint||siege_reader)&&resume_tactical&&save_after_result&&!postbattle_ids.empty();
 const bool haven_slot=vergesso_slot||outpost_reader||haven_reader||(Byss_Assault()&&save_after_result);
 // A solo battle carries its own campaign roster, independent of the siege.
 static bool heart_written=false;
 const bool aftermath=(aftermath_reader&&!heart_written)||(aura&&siege_reader&&campaign_after_battle);
 const bool refuge_slot=refuge_reader||(siege_reader&&campaign_after_battle&&!aftermath);
 // Direct Yavin starts by importing ForkBattleProbe. Switch slots only when
 // the verified return has supplied the original source IDs and the planet.
 static const bool yavin_writer=Yavin_Retreat_Requested()&&
     engine::development::Environment("EAW_FORK_YAVIN_RETURN_SAVE")=="1";
 const bool yavin_return=yavin_writer&&!postbattle_ids.empty();
 const bool postbattle=yavin_return||(save_after_result&&(!resume_tactical||campaign_after_battle));
 static const bool fresh_postbattle=save_after_result&&!resume_tactical&&engine::development::Environment("EAW_FORK_RESTORE_EXISTING")=="1";
 static const bool postbattle_travel=fresh_postbattle&&engine::development::Environment("EAW_FORK_POSTBATTLE_TRAVEL")=="1";
 static const bool read_arrival=fresh_postbattle&&!postbattle_travel&&engine::development::Environment("EAW_FORK_ARRIVAL_RESTORE")=="1";
 static const bool hoth_panel=read_arrival&&engine::development::Background()&&engine::development::Environment("EAW_FORK_HOTH_PANEL")=="1";
 static const bool read_garrison=fresh_postbattle&&!postbattle_travel&&!read_arrival&&engine::development::Environment("EAW_FORK_GARRISON_RESTORE")=="1";
 static const bool corvette=read_garrison&&Inspect_Garrison_Inventory()&&
     engine::development::Environment("EAW_FORK_CORVETTE_SPLIT")=="1";
 static const bool save_arrival=(postbattle_travel||corvette)&&engine::development::Environment("EAW_FORK_ARRIVAL_SAVE")=="1";
 static const bool save_merged=Occupied_Boarding()&&read_garrison&&engine::development::Environment("EAW_FORK_MERGED_SAVE")=="1";
 static const bool read_merged=fresh_postbattle&&!postbattle_travel&&!read_arrival&&!read_garrison&&engine::development::Environment("EAW_FORK_MERGED_RESTORE")=="1";
 static const bool save_landing=read_merged&&Inspect_Garrison_Inventory()&&
     engine::development::Environment("EAW_FORK_GARRISON_SAVE")=="1";
 static const bool save_garrison=save_landing||(read_arrival&&engine::development::Environment("EAW_FORK_GARRISON_SAVE")=="1");
 static const bool save_sale=read_merged&&engine::development::Environment("EAW_FORK_SELL_STRUCTURE")=="1"&&
     engine::development::Environment("EAW_FORK_SALE_SAVE")=="1";
 static const bool read_sale=fresh_postbattle&&!postbattle_travel&&!read_arrival&&!read_garrison&&!read_merged&&
     engine::development::Environment("EAW_FORK_SALE_RESTORE")=="1";
 static const bool read_recruits=fresh_postbattle&&!postbattle_travel&&!read_arrival&&!read_garrison&&!read_merged&&!read_sale&&
     engine::development::Environment("EAW_FORK_RECRUIT_RESTORE")=="1";
 static const bool read_queue=fresh_postbattle&&!postbattle_travel&&!read_arrival&&!read_garrison&&!read_merged&&!read_sale&&!read_recruits&&
     engine::development::Environment("EAW_FORK_QUEUE_RESTORE")=="1";
 static const bool read_cancel=read_queue&&engine::development::Environment("EAW_FORK_CANCEL_RESTORE")=="1";
 static const bool read_shipyard=read_cancel&&engine::development::Environment("EAW_FORK_SHIPYARD_RESTORE")=="1";
 static const bool read_cruiser=read_shipyard&&engine::development::Environment("EAW_FORK_CRUISER_RESTORE")=="1";
 static const bool read_corellia=read_cruiser&&engine::development::Environment("EAW_FORK_CORELLIA_RESTORE")=="1";
 static const bool save_corellia=read_cruiser&&!read_corellia&&engine::development::Environment("EAW_FORK_CORELLIA_SAVE")=="1";
 static const bool settle=read_corellia&&engine::development::Environment("EAW_FORK_PIRACY_SETTLEMENT")=="1";
 static const bool read_flight=read_corellia&&engine::development::Environment("EAW_FORK_FLIGHT_RESTORE")=="1";
 static const bool save_flight=read_corellia&&!read_flight&&engine::development::Environment("EAW_FORK_FLIGHT_SAVE")=="1";
 static const bool read_day=read_flight&&engine::development::Environment("EAW_FORK_DAYSIX_RESTORE")=="1";
 static const bool save_day=read_flight&&settle&&!read_day&&engine::development::Environment("EAW_FORK_DAYSIX_SAVE")=="1";
 static bool daysix_slot=read_day;
 static bool flight_slot=read_flight;
 static bool corellia_slot=read_corellia;
 static bool cruiser_slot=read_cruiser;
 static const bool read_hoth=read_arrival&&engine::development::Background()&&engine::development::Environment("EAW_FORK_HOTH_RESTORE")=="1";
 static bool hoth_slot=read_hoth;
 static const bool order_rebel=read_hoth&&engine::development::Environment("EAW_FORK_REBEL_ORDER")=="1";
 static const bool read_rebel=read_hoth&&engine::development::Environment("EAW_FORK_REBEL_RESTORE")=="1";
 static bool rebel_slot=read_rebel;
 static const bool save_wing=read_rebel&&engine::development::Environment("EAW_FORK_WING_SAVE")=="1";
 static const bool read_wing=read_rebel&&engine::development::Environment("EAW_FORK_WING_RESTORE")=="1";
 static bool wing_slot=read_wing;
 static const auto station_run=engine::development::Environment("EAW_FORK_STATION");
 static const bool buy_upgrade=read_wing&&station_run=="buy";
 static const bool finish_upgrade=read_wing&&station_run=="finish";
 static const bool buy_frigate=read_wing&&station_run=="frigate";
 static const bool patrol=read_wing&&station_run=="patrol";
 static const bool read_patrol=read_wing&&station_run=="patrol-load";
 static const bool byss_reader=read_patrol&&engine::development::Environment("EAW_FORK_BYSS")=="load";
 const bool byss_slot=byss_reader||byss_settled;
 static bool patrol_slot=read_patrol;
 static const bool read_frigate=read_wing&&(station_run=="inspect"||patrol||read_patrol);
 static bool frigate_slot=read_frigate;
 static const bool read_station=read_wing&&(station_run=="load"||buy_frigate||read_frigate);
 static bool upgrade_slot=finish_upgrade,station_slot=read_station;
 static const bool onward=postbattle_travel||read_cruiser||corvette||hoth_panel||patrol;
 static bool shipyard_slot=read_shipyard;
 static bool cancel_slot=read_cancel;
 static bool queue_slot=read_queue;
 static bool recruit_slot=read_recruits||read_queue;
 static bool sale_slot=read_sale;
 // The Coruscant replay starts from ForkMerged and keeps each landing
 // in its own slot. Only IDs and observations survive a load, never orders.
 static const auto home_surface=engine::development::Environment("EAW_FORK_HOME_SURFACE");
 static const bool home_probe=read_merged&&engine::development::Background()&&!home_surface.empty();
 static const bool final_drop=home_probe&&engine::development::Environment("EAW_FORK_HOME_FINAL")=="1";
 static const bool save_home=home_probe&&engine::development::Environment("EAW_FORK_HOME_SAVE")=="1";
 static unsigned home_count=home_probe?static_cast<unsigned>(std::stoul(home_surface)):0;
 static bool home_written=false;
 static const bool solo=home_probe&&Empty_Boarding();
 static const bool home_board=home_probe&&Home_Boarding()&&(solo||Occupied_Boarding());
 static const bool home_depart=home_board&&engine::development::Environment("EAW_FORK_HOME_DEPART")=="1";
 static const bool save_split=home_depart&&engine::development::Environment("EAW_FORK_HOME_AWAY_SAVE")=="1";
 static const bool read_split=home_probe&&engine::development::Environment("EAW_FORK_HOME_AWAY_RESTORE")=="1";
 static const bool reunite=Returning_From_Corellia();
 static const bool read_reunion=solo&&engine::development::Environment("EAW_FORK_REUNION")=="restore";
 const bool reunion_slot=read_reunion||(reunite&&home_written);
 const bool split_slot=!reunion_slot&&(read_split||(save_split&&home_written));
 static const bool read_shore=solo&&read_split&&engine::development::Environment("EAW_FORK_SHORE_RESTORE")=="1";
 static const bool land_away=solo&&read_split&&save_home;
 const bool shore_slot=!reunion_slot&&(read_shore||(land_away&&home_written));
 if((reunite&&(!read_shore||!solo||engine::development::Environment("EAW_FORK_ARRIVAL_LAND")!="77"))||
    (read_reunion&&read_split)||((reunite||read_reunion)&&(home_board||save_home||home_count!=(reunion_slot?3u:2u))))
  throw std::runtime_error("Invalid Corellia return checkpoint");
 if(land_away&&(read_shore||engine::development::Environment("EAW_FORK_ARRIVAL_LAND")!="77"))
  throw std::runtime_error("Invalid Corellia landing request");
 const bool embarked=home_board&&(home_written||home_depart);
 if(solo&&((!home_board&&!read_split&&!read_reunion)||Occupied_Boarding()||final_drop))
  throw std::runtime_error("Incompatible empty-orbit checkpoint");
 if(read_split&&!reunion_slot&&(home_count!=(solo?2u:4u)||home_board||(save_home&&!land_away)))throw std::runtime_error("Invalid split campaign restore");
 if(home_board&&(home_count!=(solo?(embarked?2u:3u):(embarked?4u:5u))||save_home||!engine::development::Environment("EAW_FORK_ARRIVAL_LAND").empty()))
  throw std::runtime_error("Invalid Coruscant boarding checkpoint");
 if(home_probe&&(home_count>5||save_sale||home_surface.size()!=1))throw std::runtime_error("Invalid surface checkpoint");
 static bool merged_slot=read_merged;
 static bool garrison_slot=read_garrison||team_writer;
 static bool arrival_slot=read_arrival;
 static const auto transport_request=engine::development::Environment("EAW_FORK_POSTBATTLE_TRANSPORT");
 static unsigned onward_transport=postbattle_travel&&!transport_request.empty()?static_cast<unsigned>(std::stoul(transport_request)):0x3fffffu;
 static unsigned onward_from=0x3fffff,onward_to=0x3fffff,onward_fleet=0x3fffff;
 if(Campaign_Cohort::Requested()){
  static bool started=false;
  if(!started){
   if(!postbattle||onward||tactical_write||resume_tactical||read_arrival||!postbattle_ids.empty())
    throw std::runtime_error("Conflicting campaign cohort role");
   if((fresh_postbattle&&updates<1250)||!Campaign_Cohort::Start(fresh_postbattle,updates))return;
   started=true;
  }
 }
 if(postbattle&&!fresh_postbattle&&postbattle_ids.empty())return;
 static const bool imported=engine::development::Environment("EAW_FORK_RESTORE_EXISTING")=="1";
 // A continuous mission starts as a reader of ForkPostbattle. After
 // returning to the galaxy, write a separate slot and retain the source.
 static const bool bothawui=fresh_postbattle&&engine::development::Environment("EAW_FORK_BOTHAWUI")=="1";
 static const bool save_mission=bothawui&&engine::development::Environment("EAW_FORK_INTIMIDATION")=="flank";
 static const bool return_writer=paid_reader&&engine::development::Environment("EAW_FORK_RETURN_FLIGHT")=="save";
 static const bool return_reader=paid_reader&&engine::development::Environment("EAW_FORK_RETURN_FLIGHT")=="load";
 static const unsigned return_planet=engine::development::Environment("EAW_FORK_TRANSIT")=="paid"?10u:19u;
 const bool return_slot=return_reader||(return_writer&&!postbattle_ids.empty());
 const bool paid_slot=(paid_reader&&!return_slot)||(paid_writer&&!postbattle_ids.empty());
 const bool reward_slot=(paid_writer&&!paid_slot)||reward_reader||(save_mission&&!postbattle_ids.empty());
 static const auto hero_action=engine::development::Environment("EAW_FORK_HERO_RETURN");
 static const bool heart_reader=haven_reader&&(hero_action=="fly"||hero_action=="sortie"||hero_action=="droids");
 const bool heart_slot=heart_reader||heart_written;
 static const auto escort_mode=engine::development::Environment("EAW_FORK_EVACUATION_MERGE");
 static const bool escort_writer=escort_mode=="save";
 static const bool escort_reader=escort_mode=="load";
 static bool escort_written=false;
 static const auto escort_leg_role=engine::development::Environment("EAW_FORK_ESCORT_LEG");
 static const bool escort_leg=!escort_leg_role.empty();
 static const bool escort_departure=escort_leg_role=="save";
 // Only the first import uses ForkEscort. The arrival readbacks use ForkArrival.
 const bool escort_slot=escort_reader||escort_written||(escort_leg&&!arrival_slot);
 const bool restore_existing=imported&&!escort_written&&!yavin_return&&!gunship_written&&!slice_written&&!heart_written&&!mine_written&&!removal_written&&!relief_written&&!income_written&&!vergesso_written&&!outpost_written&&!byss_settled&&!(patrol&&patrol_slot)&&!(buy_frigate&&frigate_slot)&&!(buy_upgrade&&upgrade_slot)&&!(finish_upgrade&&station_slot)&&!(save_wing&&wing_slot)&&!(order_rebel&&rebel_slot)&&!(hoth_panel&&hoth_slot)&&(!return_slot||return_reader)&&(!paid_slot||paid_reader)&&(!reward_slot||reward_reader||paid_writer)&&!home_written&&!campaign_after_battle&&!(save_arrival&&arrival_slot)&&!(save_garrison&&garrison_slot)&&!(save_merged&&merged_slot)&&!(save_sale&&sale_slot)&&!(read_sale&&recruit_slot)&&!(read_recruits&&queue_slot)&&!(read_queue&&cancel_slot&&!read_cancel)&&!(read_cancel&&shipyard_slot&&!read_shipyard)&&!(read_shipyard&&cruiser_slot&&!read_cruiser)&&!(save_corellia&&corellia_slot)&&!(save_flight&&flight_slot)&&!(save_day&&daysix_slot);
 static const bool write_game=engine::development::Environment("EAW_FORK_SAVE_GAME")=="1";
 static const bool load_game=engine::development::Environment("EAW_FORK_LOAD_GAME")=="1";
 if(escort_leg&&(!enabled||Base_Title()||!Current().Windowed||!fresh_postbattle||!postbattle||
    !load_game||write_game!=escort_departure||postbattle_travel!=escort_departure||save_arrival!=escort_departure||
    read_arrival!=(!escort_departure)||(!escort_departure&&escort_leg_role!="load")||
    (escort_departure?transport_request!="77":!transport_request.empty())||
    !escort_mode.empty()||Evacuation_Tartan_Requested()||crossing||save_garrison||
    engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
    !engine::development::Environment("EAW_FORK_ARRIVAL_LAND").empty()||
    !engine::development::Environment("EAW_FORK_POSTBATTLE_CONTINUE").empty()))
   throw std::runtime_error("Invalid FoC escort travel role");
 static const bool ground_requested=engine::development::Environment("EAW_FORK_GROUND_SAVE_LOAD")=="1";
 const bool ground_save=ground_requested&&!yavin_return;
 if(ground_save&&!restore_existing&&!ground_result.Complete)return;
 struct Snapshot_Header {unsigned Magic,Frame;float Credits;unsigned Count;};static_assert(sizeof(Snapshot_Header)==16);
 struct Saved_Unit {unsigned Id,Type,Planet;int Owner;};static std::vector<Saved_Unit> saved_units;static unsigned saved_frame=0,restored_frame=0;static float saved_credits=0;
 static unsigned stage=0,at_render=0,resumed=0;static LPARAM point=0;
 // Armed only by the validated Myrkr arrival. Keep the pre-landing trace
 // separate and observe each later campaign frame through the save dialog.
 static unsigned myrkr_landing_frame=0;
 if(myrkr_landing_frame){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Lost Myrkr campaign during landing observation");
  const auto frame=Read<unsigned>(mode,0x10);
  if(frame!=myrkr_landing_frame){
   auto* registry=Read<void*>(mode,0x18);
   if(!registry)throw std::runtime_error("Lost Myrkr registry during landing observation");
   Trace_Myrkr_Queues(registry,frame,"landing queue");
   std::fflush(stderr);
   myrkr_landing_frame=frame;
  }
 }
 static const bool inspect_surface=Inspect_Garrison_Inventory();
 if(inspect_surface&&save_garrison&&!garrison_slot&&(stage==29||stage==20)){
  // The day can change between the arrival reload and the ground-panel drop.
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  const auto frame=Read<unsigned>(mode,0x10);
  const auto due=Read<unsigned>(mode,0x36c);
  static unsigned expected=due,last=0;
  static bool paid=false;
  if(!paid&&last!=frame&&(frame+1==expected||due!=expected)){
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
   std::fprintf(stderr,"Fork landing income: frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
    frame,Read<unsigned>(mode,0x368),due,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
    leaf::Sum_Production_Income_UD(mode,player,0));
   last=frame;paid=due!=expected;
  }
 }
 if(bothawui&&!reward_slot&&stage==20){Probe_Bothawui(updates);return;}
 if(crossing&&fresh_postbattle&&!return_slot&&(!paid_slot||return_writer)&&stage==20){Probe_Fleet_Movement(updates);return;}
 static const bool conquest_requested=engine::development::Environment("EAW_FORK_CONQUEST_SAVE_LOAD")=="1";
 static const bool conquest_restore=engine::development::Environment("EAW_FORK_CONQUEST_RESTORE")=="1";
 static const bool frontier_write=engine::development::Environment("EAW_FORK_FRONTIER_SAVE_LOAD")=="1";
 static const bool battle_requested=engine::development::Environment("EAW_FORK_BATTLE_RESTORE")=="1";
 static const bool frontier_requested=engine::development::Environment("EAW_FORK_FRONTIER_RESTORE")=="1"||battle_requested;
 const bool battle_restore=battle_requested&&!yavin_return;
 const bool frontier_restore=frontier_requested&&!yavin_return;
 static bool frontier_cycle=false;static std::vector<unsigned> frontier_ships;
 static const bool battle_write=engine::development::Environment("EAW_FORK_BATTLE_SAVE_LOAD")=="1";static bool battle_cycle=false;
 static const bool land_restore=engine::development::Environment("EAW_FORK_LAND_RESTORE")=="1";
 static const bool land_write=engine::development::Environment("EAW_FORK_LAND_SAVE_LOAD")=="1";static bool land_cycle=land_restore;
 static const bool victory_write=engine::development::Environment("EAW_FORK_LAND_VICTORY_SAVE_LOAD")=="1";
 static const bool victory_restore=engine::development::Environment("EAW_FORK_LAND_VICTORY_RESTORE")=="1";
 static bool victory_cycle=victory_restore;
 static const bool orbit_write=engine::development::Environment("EAW_FORK_ORBIT_SAVE_LOAD")=="1";
 static const bool orbit_restore=engine::development::Environment("EAW_FORK_ORBIT_RESTORE")=="1";
 static bool orbit_cycle=orbit_restore;
 static const auto construction=engine::development::Environment("EAW_FORK_CAPTURED_CHECKPOINT");
 static const bool construction_reader=construction=="load";
 static bool construction_cycle=construction_reader;
 if(!construction.empty()&&(!engine::development::Background()||!land_restore||!battle_restore||
    !load_game||!imported||orbit_restore||orbit_write||victory_restore||victory_write||
    (construction_reader?write_game:construction!="save"||!write_game)))
  throw std::runtime_error("Invalid captured construction checkpoint setup");
 static const bool transit=engine::development::Environment("EAW_FORK_ORBIT_TRANSIT")=="1";
 static Orbit_Transit course{};
 static unsigned transit_loaded=0;
 static bool observed_motion=false;
 static bool conquest_cycle=conquest_restore&&!land_restore;
 static unsigned post_planet=0x3fffff,post_pan_held=0;
 static Fleet_Drag_Probe post_drag;static std::vector<unsigned> post_expected;static unsigned post_started=0;static int load_row=-1;
 if(yavin_return&&!yavin_retreat.SaveStarted){
  // The donor's ground, frontier and battle observations describe the
  // pre-invasion state. Keep its files and use a separate local observer.
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(stage!=20||!mode||mode!=tactical_campaign||Read<void*>(mode,0x18)!=yavin_retreat.Registry||
     !yavin_retreat.Settled||!yavin_retreat.Interactive||tactical_target!=22||!Current().Windowed||
     !write_game||!load_game||!imported||!battle_requested||!conquest_restore||!ground_requested||
     !ground_load_complete||!conquest_load_complete||!frontier_restore_complete||!post_drag.arrived||post_pan_held||
     save_after_result||resume_tactical||land_cycle||battle_cycle||frontier_cycle||!conquest_cycle||
     postbattle_ids.size()!=22||postbattle_ids.back()!=22)
   throw std::runtime_error("Incomplete Yavin return before campaign save");
  for(auto id:postbattle_ids)
   if(id>=0x3fffff||std::count(postbattle_ids.begin(),postbattle_ids.end(),id)!=1)
    throw std::runtime_error("Invalid Yavin source ID in return roster");
  yavin_retreat.SaveStarted=true;
  conquest_cycle=false;stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  post_drag={};post_expected.clear();post_started=0;post_planet=0x3fffff;
  load_row=-1;resumed=0;at_render=renders;
  std::fprintf(stderr,"Fork Yavin return save started: planet=22 units=22 update=%u\n",updates);
  std::fflush(stderr);
 }
 // Read the actual account around the first galactic payment. A second
 // income calculation may refresh modifiers, so never call it here.
 const bool escort_loading=escort_slot&&((stage==17&&observed_save_load==1)||
     (stage>=18&&stage<=29&&stage!=20));
 if((escort_writer&&evacuation_order&&(!escort_written||stage<=8))||escort_loading){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Expected galactic escort account");
  const auto frame=Read<unsigned>(mode,0x10);
  static unsigned previous_sample[2]{};
  auto& last=previous_sample[escort_loading?1:0];
  if(frame>=1349&&frame<=1351&&frame!=last){
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
   if(!player||Read<int>(player,0x4c)!=1)throw std::runtime_error("Missing escort account owner");
   std::fprintf(stderr,"Fork escort payment: phase=%s frame=%u previous=%u due=%u day=%u credits=%.2f\n",
      escort_loading?"reload":"order",frame,Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),
      Read<unsigned>(mode,0x370),Read<float>(player,0x70));
   std::fflush(stderr);last=frame;
  }
 }
 if(stage==20&&escort_writer&&!escort_written&&evacuation_ready){
  if(!evacuation_order||!produced_result.Complete||produced_result.Type!=3228034957u||
     produced_result.Owner!=1||produced_result.Origin!=5||!evacuation_delivery_fleet||
     evacuation_delivery_fleet==780||!postbattle_ids.empty()||saved_units.size()>123)
   throw std::runtime_error("Expected one separately delivered escort");
  // The two groups may survive opening the panel. Drag the new fleet onto
  // the evacuation fleet, then inspect the consolidated panel without splitting it.
  static Escort_Merge merge{evacuation_delivery_fleet,produced_result.Id};
  if(!merge.Complete){Probe_Fleet_Merge(updates,nullptr,nullptr,&merge);return;}
  if(!Probe_Unit_Transfer(updates,5,0,{},true,nullptr,false,true))return;
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  auto* registry=Read<void*>(mode,0x18);
  auto* group=collision::Find_Object_By_Id(registry,780);
  auto* ship=collision::Find_Object_By_Id(registry,produced_result.Id);
  if(!group||!ship||Read<void*>(ship,0x2b0)!=group||collision::Find_Object_By_Id(registry,evacuation_delivery_fleet))
   throw std::runtime_error("Escort fleet changed after native slot merge");
  for(const auto& row:saved_units)postbattle_ids.push_back(row.Id);
  postbattle_ids.insert(postbattle_ids.end(),{evacuation_delivery_fleet,produced_result.Id,780u,5u});
  for(auto id:postbattle_ids)
   if(!id||id>=0x3fffff||std::count(postbattle_ids.begin(),postbattle_ids.end(),id)!=1)
    throw std::runtime_error("Unexpected escort observer identity");
  std::fprintf(stderr,"Fork escort save started: retired=%u ship=%u units=%zu update=%u\n",
    evacuation_delivery_fleet,produced_result.Id,postbattle_ids.size(),updates);
  std::fflush(stderr);
  escort_written=true;stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  return;
 }
 if(stage==20&&slice_writer&&slice_save_ready&&!slice_written){
  if(!team_reader||!garrison_slot||!write_game||!load_game||!postbattle_ids.empty())
   throw std::runtime_error("Invalid technology save setup");
  // The old fleet, carrier and passengers have been removed. Track the
  // surviving home world for the normal load-dialog map selection.
  postbattle_ids.push_back(ground_saved.Planet);
  garrison_slot=false;slice_written=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  return;
 }
 if(stage==20&&gunship_written)return;
 if(stage==20&&gunship_reader){
  if(Observe_Gunship_Trip(gunship,post_planet,updates,renders)){
   stage=22;resumed=updates;at_render=renders;
  }
  return;
 }
 if(stage==20&&slice_reader&&gunship_save_ready){
  if(gunship_action!="save"||!write_game||!load_game||!postbattle_ids.empty()||saved_units.size()!=1||
     saved_units.front().Id!=post_planet)throw std::runtime_error("Invalid gunship save setup");
  postbattle_ids.push_back(post_planet);
  gunship_written=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  return;
 }
 if(stage==20&&slice_reader){
  if(!Probe_Hero_Return(updates,renders,droids_type))return;
  static bool observed=false;
  if(!observed){
   observed=true;
   Trace_Technologies("returned");
   const auto requested=engine::development::Environment("EAW_FORK_SLICE_BUILD");
   if(!requested.empty())slice_production_crc=static_cast<unsigned>(std::stoul(requested));
   std::fprintf(stderr,"Fork research return complete: planet=%u order=%u update=%u\n",
                post_planet,slice_production_crc,updates);
   std::fflush(stderr);
  }
  return;
 }
 if(stage==20&&(haven_reader||aftermath_reader)&&(hero_action=="1"||hero_action=="save")&&!heart_written){
  if(!Probe_Hero_Return(updates,renders)||hero_action!="save")return;
  if(!write_game||!load_game||!postbattle_ids.empty())throw std::runtime_error("Invalid hero save setup");
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  postbattle_ids=Returned_Hero_Roster(Read<void*>(mode,0x18));
  heart_written=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  return;
 }
 if(heart_reader&&stage==20){
  if(saved_units.size()!=3)throw std::runtime_error("Wrong hero snapshot size");
  if(hero_action=="droids"){Probe_Droid_Return(updates,renders,false);return;}
  Probe_Hero_Flight(updates,renders,saved_units[0].Id,saved_units[1].Id,saved_units[2].Id);
  return;
 }
 if(stage==20&&income_writer&&!income_written&&queue_check==Queue_Check::Save){
  if(!write_game||!load_game||!postbattle_ids.empty()||saved_units.size()!=30||saved_units.back().Id!=27)
   throw std::runtime_error("Expected the Vergesso campaign before saving production");
  for(const auto& unit:saved_units)postbattle_ids.push_back(unit.Id);
  income_written=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  std::fprintf(stderr,"Fork income save started: planet=27 units=%zu update=%u\n",postbattle_ids.size(),updates);
  return;
 }
 const bool saving_retreat=save_retreat&&!vergesso_written&&queue_check==Queue_Check::StationViewed;
 if(stage==20&&(saving_retreat||(reconstruct&&!outpost_written&&queue_check==Queue_Check::Save))){
  if(!write_game||!load_game||!postbattle_ids.empty()||saved_units.size()!=27||saved_units.back().Id!=24)
   throw std::runtime_error("Missing Tatooine campaign before station save");
  for(const auto& unit:saved_units)postbattle_ids.push_back(unit.Id);
  if(saving_retreat){
   // Preserve Outpost's casualties and track Naboo, the second fleet and
   // the retreat destination. The last ID drives the post-load map click.
   postbattle_ids.insert(postbattle_ids.end(),{21u,65u,27u});
   vergesso_written=true;
  }else outpost_written=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  std::fprintf(stderr,"Fork %s save started: planet=%u units=%zu update=%u\n",
    saving_retreat?"vergesso":"outpost",saving_retreat?27u:24u,postbattle_ids.size(),updates);
  return;
 }
 if(stage==40&&byss_settled){
  if(!write_game||!load_game||!postbattle_ids.empty()||saved_units.size()!=135||!read_patrol)
   throw std::runtime_error("Missing patrol before Byss save");
  // Keep the prebattle IDs, including any losses. Track both opposing
  // orbit entries and place the evacuation planet last for reselection.
  for(const auto& unit:saved_units)if(unit.Id!=24)postbattle_ids.push_back(unit.Id);
  postbattle_ids.insert(postbattle_ids.end(),{7u,137u,138u,24u});
  if(postbattle_ids.size()!=138)throw std::runtime_error("Invalid Byss roster");
  std::fprintf(stderr,"Fork Byss save started: units=138 update=%u\n",updates);
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  return;
 }
 static bool reward_started=false;
 const bool start_paid_save=(paid_writer&&paid_slot)||(return_writer&&return_slot);
 if(stage==20&&((save_mission&&reward_slot)||start_paid_save)&&!reward_started){
  if(!write_game||!load_game||postbattle_ids.size()!=(start_paid_save?2u:1u)||postbattle_ids[0]!=6)
   throw std::runtime_error("Unexpected continuous mission roster");
  reward_started=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
 }
 if(stage==20&&conquest_requested&&!conquest_cycle&&produced_result.Arrived){conquest_cycle=true;stage=0;observed_save_write=observed_save_load=-1;saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;post_drag={};post_expected.clear();post_started=0;load_row=-1;}
 if(stage==20&&frontier_write&&!frontier_cycle&&capture_result.Complete){
  if(Produce_Frontier_Reinforcement()&&!produced_result.Arrived)return;
  frontier_ships.clear();
  for(auto saved:saved_units)frontier_ships.push_back(saved.Id);
  if(Produce_Frontier_Reinforcement())frontier_ships.push_back(produced_result.Id);
  if(frontier_ships.size()!=Campaign_Ship_Count(true,true))throw std::runtime_error("Frontier persistence lost restored ship identities");
  frontier_cycle=true;stage=0;observed_save_write=observed_save_load=-1;saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;post_drag={};post_expected.clear();post_started=0;load_row=-1;
 }
 static const auto retreat_return=engine::development::Environment("EAW_FORK_RETREAT_RETURN_PLANET");
 const bool fresh_retreat=battle_restore&&!retreat_return.empty();
 if(stage==20&&!battle_cycle&&((battle_write&&battle_resolve_complete)||retreat_save.Ready)){
  if(retreat_save.Ready){
   battle_survivors=retreat_save.Survivors;
   battle_destroyed=retreat_save.Casualties;
  }
  if(battle_survivors.empty()||battle_survivors.size()+battle_destroyed.size()!=Campaign_Ship_Count(true,true))throw std::runtime_error("Battle persistence requires the complete encounter roster");Verify_Battle_Units();
  // A defeated fleet may still be returning from the encounter. A null
  // parent in transit is not a planet that can be selected after loading.
  if(!retreat_save.Ready){
   static unsigned waiting_since=0;
   auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   auto* registry=Read<void*>(mode,0x18);
   void* group=nullptr;
   for(auto id:battle_survivors){
    auto* ship=collision::Find_Object_By_Id(registry,id);
    auto* fleet=Read<void*>(ship,0x2b0);
    auto* planet=fleet?Read<void*>(fleet,0x2b0):nullptr;
    if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||::gameobject::Fleet_Target(nullptr,fleet)||
       !planet||Read<unsigned char>(planet,0x335)==0xff){
     if(!waiting_since){
      waiting_since=updates;
      std::fprintf(stderr,"Fork battle fleet returning: survivor=%u update=%u\n",id,updates);
     }
     static unsigned last_report=0;
     if(updates>=last_report+100){
      last_report=updates;
      auto* target=fleet&&Read<unsigned char>(fleet,0x336)!=0xff?::gameobject::Fleet_Target(nullptr,fleet):nullptr;
      std::fprintf(stderr,"Fork battle return progress: survivor=%u fleet=%u planet=%u target=%u x=%.2f y=%.2f update=%u\n",
          id,fleet?Read<unsigned>(fleet,0x50):0x3fffff,planet?Read<unsigned>(planet,0x50):0x3fffff,
          target?Read<unsigned>(target,0x50):0x3fffff,fleet?Read<float>(fleet,0x78):0.f,fleet?Read<float>(fleet,0x7c):0.f,updates);
      std::fflush(stderr);
     }
     if(updates>waiting_since+900)throw std::runtime_error("Survivors did not reach an orbital slot before saving");
     return;
    }
    if(group&&group!=fleet)throw std::runtime_error("Battle survivors split across orbital fleets");
    group=fleet;
   }
   const auto origin=Read<unsigned>(Read<void*>(group,0x2b0),0x50);
   std::fprintf(stderr,"Fork battle fleet settled: planet=%u survivors=%llu update=%u\n",
       origin,static_cast<unsigned long long>(battle_survivors.size()),updates);
  }
  battle_cycle=true;stage=0;observed_save_write=observed_save_load=-1;saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;post_drag={};post_expected.clear();post_started=0;load_row=-1;
 }
 if(stage==20&&land_write&&!land_cycle&&land_outcome_ready){
  land_cycle=true;conquest_cycle=false;stage=0;observed_save_write=observed_save_load=-1;saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;post_drag={};post_expected.clear();post_started=0;load_row=-1;std::fprintf(stderr,"Fork land persistence cycle started: records=%llu update=%u\n",static_cast<unsigned long long>(land_before.size()),updates);std::fflush(stderr);
 }
 if(stage==20&&victory_write&&!victory_cycle&&land_retry_victory_complete){
  if(!write_game||!land_cycle||land_owner!=land_attacker||land_prior_before.empty())throw std::runtime_error("Victory persistence requires an actual restored and won land battle");
  // Merge diagnostic baselines so earlier casualties remain checked after the new save.
  auto combined=land_prior_before;for(const auto& item:land_before){auto it=std::find_if(combined.begin(),combined.end(),[&](const auto& old){return old.State.Id==item.State.Id;});if(it==combined.end())combined.push_back(item);else if(it->Role!=item.Role)throw std::runtime_error("Victory baseline changed a participant role");}
  std::sort(combined.begin(),combined.end(),[](const auto& a,const auto& b){return a.State.Id<b.State.Id;});land_before=std::move(combined);
  Battle_Outcome_File(true);
  victory_cycle=true;stage=0;observed_save_write=observed_save_load=-1;saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;post_drag={};post_expected.clear();post_started=0;load_row=-1;
  std::fprintf(stderr,"Fork land victory persistence cycle started: records=%llu prior_losses=%llu update=%u\n",static_cast<unsigned long long>(land_before.size()),static_cast<unsigned long long>(land_prior_dead.size()),updates);std::fflush(stderr);
 }
 if(stage==20&&construction=="save"&&!construction_cycle&&captured_building.Magic){
  if(!land_restore_complete||!captured_world_restored||!post_drag.arrived||post_pan_held||
     captured_journey_destination==land_planet||post_drag.target_id!=captured_journey_destination)
   throw std::runtime_error("Missing completed journey before captured construction");
  construction_cycle=true;
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  post_drag={};post_expected.clear();post_started=0;load_row=-1;resumed=0;at_render=renders;
 }
 if(stage==20&&orbit_write&&!orbit_cycle&&orbit_resolved_at){
  if(transit&&updates<orbit_resolved_at+60)return;
  if(!Orbit_Fleet_Ready(updates,transit))return;
  orbit_cycle=true;stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  post_drag={};post_expected.clear();post_started=0;load_row=-1;
 }
 // Only enter from the completed frontier restore. There is no campaign
 // drag or galactic snapshot in this cycle. The UI and native writer are shared.
 const bool resave=Transport_Resave_Enabled()&&tactical_write;
 const bool tactical_restore=resume_tactical&&!campaign_after_battle&&!resave;
 static bool tactical_cycle=resume_tactical;
 if(campaign_after_battle&&tactical_cycle){
  if(stage!=20||!write_game||!load_game)throw std::runtime_error("Incomplete tactical restore before campaign save");
  tactical_cycle=false;stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  flight_load={};load_row=-1;resumed=0;at_render=renders;
  std::fprintf(stderr,"Fork tactical return save started: units=%llu update=%u\n",
       static_cast<unsigned long long>(postbattle_ids.size()),updates);
  std::fflush(stderr);
 }
 struct Tactical_Snapshot {unsigned Planet,Frame,Id,Type;int Owner;float Position[3];};
 static_assert(sizeof(Tactical_Snapshot)==32);
 static Tactical_Snapshot battle{};
 if(resave&&stage==20){
  if(!write_game||!load_game||!tactical_cycle||!tactical_begin_requested||observed_save_load!=1||
     saved_units.size()!=67||battle.Planet!=tactical_target||postbattle)
   throw std::runtime_error("Incomplete transport restore before second tactical save");
  std::fprintf(stderr,"Fork transport resave started: prior_frame=%u update=%u\n",battle.Frame,updates);
  stage=0;at_render=renders;resumed=0;load_row=-1;observed_save_write=-1;
 }
 if(tactical_write&&!tactical_cycle){
  const bool recovery=checkpoint&&stage==0&&tactical_begin_requested&&
      engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1";
  const bool mission=Utapau_Checkpoint()&&defiler_ready_at&&stage==0&&tactical_begin_requested&&tactical_target==26;
  const bool siege=(siege_writer||(aura&&heart_reader&&sortie_ship!=0x3fffff))&&stage==40&&tactical_target==7&&tactical_begin_requested&&patrol_overview;
  const bool base=base_writer&&stage==0&&tactical_begin_requested&&base_encounter.Departed&&
      base_encounter.Ship&&tactical_target==base_encounter.Destination;
  if(!write_game||(!base&&!siege&&!mission&&!recovery&&(stage!=20||!frontier_restore)))
   throw std::runtime_error("Tactical save requires a completed frontier journey or recovered battle");
  tactical_cycle=true;stage=0;observed_save_write=-1;
 }
 // Each later slot is written through a new save dialog. Preserve the
 // imported slot and snapshot, carrying only durable IDs across the load.
 const bool separated=stage==20&&save_split&&!split_slot&&ground_reboard_result.Complete;
 const bool boarded_home=stage==20&&home_board&&!embarked&&ground_reboard_result.Complete;
 // After the drag has arrived, select the return world with the ordinary
 // map picker before using the ground panel again in the same session.
 if(stage==20&&reunite&&!home_written&&ground_reboard_result.Complete&&!arrival_landing.Transport){
  if(ground_reboard_result.Planet!=5||ground_reboard_result.Root!=77||boarded_fleet==0x3fffff)
   throw std::runtime_error("Return journey ended at the wrong world");
  stage=22;resumed=updates;at_render=renders;return;
 }
 const bool landed_home=stage==20&&(save_home||reunite)&&!home_written&&ground_result.Complete;
 const bool returning=stage==20&&save_merged&&!merged_slot&&ground_reboard_result.Complete;
 const bool sold=stage==20&&save_sale&&!sale_slot&&ground_result.Complete;
 const bool trained=stage==20&&read_sale&&!recruit_slot&&recruits.Complete;
 const bool pending=stage==20&&read_recruits&&!queue_slot&&queue_check==Queue_Check::Save;
 const bool cancelled=stage==20&&read_queue&&!cancel_slot&&queue_check==Queue_Check::Save;
 const bool simultaneous=stage==20&&read_cancel&&!shipyard_slot&&queue_check==Queue_Check::Save;
 const bool delivered=stage==20&&read_shipyard&&!cruiser_slot&&queue_check==Queue_Check::Save;
 const bool saving_rebel=stage==20&&order_rebel&&!rebel_slot&&queue_check==Queue_Check::Save;
 const bool saving_upgrade=stage==20&&buy_upgrade&&!upgrade_slot&&queue_check==Queue_Check::Save;
 const bool saving_station=stage==38&&finish_upgrade&&!station_slot;
 const bool saving_frigate=stage==20&&buy_frigate&&!frigate_slot&&queue_check==Queue_Check::Save;
 if(saving_frigate||saving_upgrade||saving_station||(save_wing&&stage==36)||saving_rebel||stage==34||stage==33||stage==30||separated||boarded_home||landed_home||returning||sold||trained||pending||cancelled||simultaneous||delivered||(stage==20&&save_garrison&&!garrison_slot&&ground_result.Complete)){
  const bool surface=stage==20&&!returning&&!sold;
  if(!write_game||!load_game||!postbattle_ids.empty()||saved_units.empty()||
     (stage==30&&(!post_drag.arrived||(patrol?patrol_slot:hoth_panel?hoth_slot:save_corellia?corellia_slot:!save_arrival||arrival_slot))))
   throw std::runtime_error("Invalid campaign save transition");
  if(stage==30&&(corvette||patrol)){
   // Let the next galactic day settle normally before opening the save dialog.
   auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   const auto frame=Read<unsigned>(mode,0x10),due=Read<unsigned>(mode,0x36c);
   static const auto expected=due;
   static unsigned last=0;
   if(updates>resumed+1500)throw std::runtime_error("Ship arrival missed income");
   if(frame!=last&&(frame+1==expected||due!=expected)){
    auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
    std::fprintf(stderr,"Fork %s income: frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
      patrol?"patrol":"corvette",frame,Read<unsigned>(mode,0x368),due,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
      leaf::Sum_Production_Income_UD(mode,player,0));
    last=frame;
   }
   if(due==expected)return;
  }
  if(stage==30&&(updates<resumed+10||renders<=at_render+2))return;
  for(const auto& unit:saved_units)postbattle_ids.push_back(unit.Id);
  if(stage==34){
   if(!save_day||daysix_slot||postbattle_ids.size()!=123||postbattle_ids[21]!=onward_fleet)
    throw std::runtime_error("Invalid day six save transition");
   daysix_slot=true;
   std::fprintf(stderr,"Fork daysix save started: fleet=%u ship=%u units=123 update=%u\n",onward_fleet,postbattle_ids[1],updates);
  }else if(stage==33){
   if(!save_flight||flight_slot||!post_drag.departed||post_drag.arrived||onward_from!=4||onward_to!=5||
      postbattle_ids.size()!=123||postbattle_ids[21]!=onward_fleet||post_drag.units!=std::vector<unsigned>{postbattle_ids[1]})
    throw std::runtime_error("Invalid in-flight save transition");
   flight_slot=true;
   std::fprintf(stderr,"Fork flight save started: fleet=%u ship=%u units=123 update=%u\n",onward_fleet,postbattle_ids[1],updates);
  }else if(patrol&&stage==30){
   auto dest=std::find(postbattle_ids.begin(),postbattle_ids.end(),onward_to);
   if(postbattle_ids.size()!=134||dest==postbattle_ids.end()||onward_from!=5||onward_to!=13||
      std::find(postbattle_ids.begin(),postbattle_ids.end(),onward_fleet)!=postbattle_ids.end()||
      post_expected!=std::vector<unsigned>{onward_transport})
    throw std::runtime_error("Unexpected frigate arrival");
   postbattle_ids.erase(dest);
   postbattle_ids.push_back(onward_fleet);postbattle_ids.push_back(onward_to);
   patrol_slot=true;
   std::fprintf(stderr,"Fork patrol save started: ship=%u fleet=%u units=135 update=%u\n",
     onward_transport,onward_fleet,updates);
  }else if(hoth_panel&&stage==30){
   if(!arrival_slot||onward_from!=13||onward_to!=5||onward_fleet!=271||postbattle_ids.size()!=99)
    throw std::runtime_error("Unexpected Hoth escort checkpoint");
   // Preserve the previous fleet IDs even when opening the panel retired them.
   // Track every Hoth orbital root, the squadron children and the surface companies.
   postbattle_ids.insert(postbattle_ids.end(),{295u,297u,786u,271u,791u,278u,285u,834u,290u,
       296u,298u,787u,272u,788u,279u,286u,831u,291u,273u,274u,275u,276u,277u,301u,308u,829u});
   auto dest=std::find(postbattle_ids.begin(),postbattle_ids.end(),onward_to);
   if(dest==postbattle_ids.end())throw std::runtime_error("Missing Bespin observation");
   postbattle_ids.erase(dest);postbattle_ids.push_back(onward_to);
   hoth_slot=true;
   std::fprintf(stderr,"Fork hoth save started: destination=%u units=%llu update=%u\n",onward_to,
     static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }else if(save_corellia&&stage==30){
   if(postbattle_ids.size()!=122||onward_from!=5||onward_to!=4||post_drag.units!=std::vector<unsigned>{postbattle_ids[1]}||
      std::find(postbattle_ids.begin(),postbattle_ids.end(),onward_fleet)!=postbattle_ids.end())
    throw std::runtime_error("Invalid Corellia arrival roster");
   // Preserve the disbanded group as a loss. Append its replacement to
   // the delivery records, ahead of the original campaign roster.
   postbattle_ids.insert(postbattle_ids.begin()+21,onward_fleet);
   corellia_slot=true;
   std::fprintf(stderr,"Fork corellia save started: planet=4 units=123 fleet=%u update=%u\n",onward_fleet,updates);
  }else if(delivered){
   if(delivery_ids.size()!=3||postbattle_ids.size()!=101)throw std::runtime_error("Incomplete shipyard campaign");
   const auto root=delivery_ids.back();
   for(const auto& unit:Ground_Records(root))if(unit.Id!=root)delivery_ids.push_back(unit.Id);
   if(delivery_ids.size()!=21)throw std::runtime_error("Missing infantry before cruiser save");
   postbattle_ids.insert(postbattle_ids.begin(),delivery_ids.begin(),delivery_ids.end());
   cruiser_slot=true;
   std::fprintf(stderr,"Fork cruiser save started: planet=5 units=122 update=%u\n",updates);
  }else if(saving_frigate){
   if(postbattle_ids.size()!=132||postbattle_ids.back()!=5)throw std::runtime_error("Missing station roster");
   auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);
   auto* site=collision::Find_Object_By_Id(registry,5);
   auto* orbit=Read<void*>(site,0xb8);
   unsigned ship=0,group=0;
   for(int i=0;i<Read<int>(orbit,0xd0);++i){
    auto* fleet=Read<void**>(orbit,0xc8)[i];
    auto* members=Read<void*>(fleet,0xc0);
    for(int j=0;j<Read<int>(members,0x18);++j){
     auto* unit=Read<void**>(members,0x10)[j];
     if(Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=158889090u)continue;
     if(ship||Read<int>(unit,0x58)!=0)throw std::runtime_error("Unexpected second or foreign frigate");
     ship=Read<unsigned>(unit,0x50);group=Read<unsigned>(fleet,0x50);
    }
   }
   if(!ship||std::find(postbattle_ids.begin(),postbattle_ids.end(),ship)!=postbattle_ids.end())
    throw std::runtime_error("No new frigate at Bespin");
   if(std::find(postbattle_ids.begin(),postbattle_ids.end(),group)==postbattle_ids.end())
    postbattle_ids.insert(postbattle_ids.end()-1,group);
   postbattle_ids.insert(postbattle_ids.end()-1,ship);
   std::fprintf(stderr,"Fork frigate save started: ship=%u fleet=%u units=%llu update=%u\n",
     ship,group,static_cast<unsigned long long>(postbattle_ids.size()),updates);
   frigate_slot=true;
  }else if(saving_upgrade||saving_station){
   if(postbattle_ids.size()!=132||postbattle_ids.back()!=5)
    throw std::runtime_error("Missing Bespin roster before station save");
   if(saving_upgrade)upgrade_slot=true;
   else station_slot=true;
   std::fprintf(stderr,"Fork %s save started: planet=5 units=132 update=%u\n",saving_upgrade?"upgrade":"station",updates);
  }else if(save_wing&&stage==36){
   if(wing_slot||postbattle_ids.size()!=125||postbattle_ids.back()!=5)
    throw std::runtime_error("Unexpected completed order snapshot");
   auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   auto* site=collision::Find_Object_By_Id(Read<void*>(mode,0x18),5);
   auto* data=site?Read<void*>(site,0xb8):nullptr;
   auto** groups=data?Read<void**>(data,0xc8):nullptr;
   if(!groups||Read<int>(data,0xd0)!=3)throw std::runtime_error("Missing third Bespin fleet");
   for(int i=0;i<3;++i){
    const auto group=Read<unsigned>(groups[i],0x50);
    if(std::find(postbattle_ids.begin(),postbattle_ids.end(),group)!=postbattle_ids.end())continue;
    for(const auto& unit:Ground_Records(group)){
     if(unit.Planet!=5||unit.Owner!=0||std::find(postbattle_ids.begin(),postbattle_ids.end(),unit.Id)!=postbattle_ids.end())
      throw std::runtime_error("Invalid Rebel delivery identity");
     postbattle_ids.insert(postbattle_ids.end()-1,unit.Id);
    }
   }
   if(postbattle_ids.size()!=132)throw std::runtime_error("Missing delivered squadron or fighters");
   wing_slot=true;
   std::fprintf(stderr,"Fork wing save started: planet=5 units=132 update=%u\n",updates);
  }else if(saving_rebel){
   if(!hoth_slot||postbattle_ids.size()!=125||postbattle_ids.back()!=5)
    throw std::runtime_error("Missing Rebel campaign before production save");
   rebel_slot=true;
   std::fprintf(stderr,"Fork rebel save started: planet=5 units=125 update=%u\n",updates);
  }else if(simultaneous){
   if(!cancel_slot||postbattle_ids.size()!=101)throw std::runtime_error("Missing garrison before shipyard save");
   shipyard_slot=true;
   std::fprintf(stderr,"Fork shipyard save started: planet=5 units=101 update=%u\n",updates);
  }else if(cancelled){
   if(!queue_slot||postbattle_ids.size()!=101)throw std::runtime_error("Missing company after cancellation");
   cancel_slot=true;
   std::fprintf(stderr,"Fork cancel save started: planet=5 units=101 update=%u\n",updates);
  }else if(pending){
   if(!recruit_slot||postbattle_ids.size()!=101)throw std::runtime_error("Missing company before queue save");
   queue_slot=true;
   std::fprintf(stderr,"Fork queue save started: planet=5 units=101 update=%u\n",updates);
  }else if(trained){
   if(!sale_slot||postbattle_ids.size()!=81||recruits.Ids.size()!=20)
    throw std::runtime_error("Invalid recruitment observations before saving");
   postbattle_ids.insert(postbattle_ids.begin(),recruits.Ids.begin(),recruits.Ids.end());
   sale_slot=false;recruit_slot=true;
   std::fprintf(stderr,"Fork recruit save started: barracks=%u root=%u units=101 update=%u\n",recruits.Barracks,recruits.Transport,updates);
  }else if(sold){
   if(!merged_slot||postbattle_ids.size()<5||postbattle_ids.size()>124||postbattle_ids.back()!=ground_result.Planet||
      ground_result.Root!=arrival_landing.Transport||ground_result.Planet!=5)
    throw std::runtime_error("Invalid landing before sale save");
   // Preserve the final four route records. Track both buildings and the
   // lost reserve passenger alongside the original campaign casualties.
   for(unsigned id:{75u,76u,779u}){
    if(std::find(postbattle_ids.begin(),postbattle_ids.end(),id)!=postbattle_ids.end())
     throw std::runtime_error("Duplicate sale observation");
    postbattle_ids.insert(postbattle_ids.end()-4,id);
   }
   merged_slot=false;sale_slot=true;
   std::fprintf(stderr,"Fork sold save started: planet=%u root=%u units=%llu update=%u\n",
      ground_result.Planet,ground_result.Root,static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }else if(returning){
   auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   auto* registry=Read<void*>(mode,0x18);
   auto* carrier=collision::Find_Object_By_Id(registry,ground_reboard_result.Root);
   auto* fleet=carrier?Read<void*>(carrier,0x2b0):nullptr;
   if(!garrison_slot||ground_reboard_result.Root!=ground_saved.Root||postbattle_ids.back()!=ground_saved.Planet||
      !fleet||Read<unsigned char>(fleet,0x336)==0xff||boarded_fleet==0x3fffff||postbattle_ids.size()>124)
    throw std::runtime_error("Cannot identify the merged return fleet");
   if(inspect_surface){
    // Extend the observer with the escort, its fighter children and the
    // companies that stayed behind. Preserve the origin at the tail.
    auto remember=[&](unsigned root){
     for(const auto& row:Ground_Records(root)){
      if(std::find(postbattle_ids.begin(),postbattle_ids.end(),row.Id)!=postbattle_ids.end())continue;
      if(postbattle_ids.size()>=124)throw std::runtime_error("Escort checkpoint exceeds snapshot capacity");
      postbattle_ids.insert(postbattle_ids.end()-1,row.Id);
     }
    };
    for(auto root:garrison_companions)remember(root);
    auto* planet=collision::Find_Object_By_Id(registry,ground_saved.Planet);
    auto* data=planet?Read<void*>(planet,0xb8):nullptr;
    auto** roots=data?Read<void**>(data,0xe0):nullptr;
    if(!roots||Read<int>(data,0xe8)!=3)throw std::runtime_error("Unexpected remaining garrison");
    for(int i=0;i<3;++i)remember(Read<unsigned>(roots[i],0x50));
   }
   for(auto id:Merged_Passengers(registry,fleet)){
    if(std::find(postbattle_ids.begin(),postbattle_ids.end(),id)!=postbattle_ids.end())continue;
    if(postbattle_ids.size()>=124)throw std::runtime_error("Merged observations exceed snapshot capacity");
    postbattle_ids.insert(postbattle_ids.end()-1,id);
    std::fprintf(stderr,"Fork merged additional passenger: id=%u\n",id);
   }
   // Append the retired fleet, surviving fleet and destination after the source
   // planet. Only durable IDs travel with the observer across the two loads.
   for(unsigned id:{boarded_fleet,Read<unsigned>(fleet,0x50),ground_reboard_result.Planet}){
    if(std::find(postbattle_ids.begin(),postbattle_ids.end(),id)!=postbattle_ids.end())
     throw std::runtime_error("Duplicate merged campaign ID");
    postbattle_ids.push_back(id);
   }
   garrison_slot=false;merged_slot=true;
   std::fprintf(stderr,"Fork merged save started: origin=%u destination=%u retired=%u fleet=%u units=%llu update=%u\n",
    ground_saved.Planet,ground_reboard_result.Planet,boarded_fleet,Read<unsigned>(fleet,0x50),
    static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }else if(separated&&solo){
   if(ground_reboard_result.Root!=77||ground_reboard_result.Planet!=4||postbattle_ids.size()!=72||
      postbattle_ids[68]!=4||postbattle_ids[70]!=boarded_fleet||postbattle_ids[71]!=5)
    throw std::runtime_error("Unexpected solo fleet before Corellia save");
   std::swap(postbattle_ids[68],postbattle_ids[71]);
   home_written=true;
   std::fprintf(stderr,"Fork split save started: origin=5 destination=4 fleet=%u retired=780 units=72 update=%u\n",boarded_fleet,updates);
  }else if(separated){
   if(ground_reboard_result.Root!=96||ground_reboard_result.Planet!=4||postbattle_ids.size()!=87||
      postbattle_ids[83]!=4||postbattle_ids[85]!=780||postbattle_ids[86]!=5||boarded_fleet==0x3fffff||
      std::find(postbattle_ids.begin(),postbattle_ids.end(),boarded_fleet)!=postbattle_ids.end())
    throw std::runtime_error("Unexpected Corellia arrival before split save");
   // Retain the previous retired ID, then the new origin, retired fleet, survivor and destination.
   const auto previous_retired=postbattle_ids[84];
   postbattle_ids.resize(83);
   postbattle_ids.insert(postbattle_ids.end(),{previous_retired,5u,boarded_fleet,780u,4u});
   home_written=true;
   std::fprintf(stderr,"Fork split save started: origin=5 destination=4 fleet=780 retired=%u units=88 update=%u\n",boarded_fleet,updates);
  }else if(boarded_home){
   if(ground_reboard_result.Root!=ground_saved.Root||ground_reboard_result.Planet!=5||
      postbattle_ids.back()!=5||boarded_fleet==0x3fffff)
    throw std::runtime_error("Unexpected Coruscant embarkation before save");
   if(solo){
    if(postbattle_ids.size()!=71||postbattle_ids[67]!=4||postbattle_ids[69]!=780||
       std::find(postbattle_ids.begin(),postbattle_ids.end(),boarded_fleet)!=postbattle_ids.end())
     throw std::runtime_error("Empty-orbit fleet reused a previous object");
    // Keep the previous boarding loss, then origin, retired fleet, new fleet, destination.
    std::swap(postbattle_ids[67],postbattle_ids[68]);
    postbattle_ids.insert(postbattle_ids.end()-1,boarded_fleet);
   }
   --home_count;
   home_written=true;
   std::fprintf(stderr,"Fork embark save started: planet=5 root=%u fleet=%u surface=%u units=%llu update=%u\n",
     ground_saved.Root,boarded_fleet,home_count,static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }else if(landed_home&&reunite){
   if(ground_result.Planet!=5||ground_result.Root!=77||last_company_fleet!=boarded_fleet||
      postbattle_ids.size()!=72||postbattle_ids[68]!=5||postbattle_ids[69]!=780||postbattle_ids.back()!=4||
      std::find(postbattle_ids.begin(),postbattle_ids.end(),boarded_fleet)!=postbattle_ids.end())
    throw std::runtime_error("Invalid reunion roster or reused fleet");
   // Retain both historical transports, then origin, old fleet, new fleet and destination.
   const auto previous=postbattle_ids[70];
   postbattle_ids.resize(68);
   postbattle_ids.insert(postbattle_ids.end(),{previous,4u,780u,boarded_fleet,5u});
   ++home_count;home_written=true;
   std::fprintf(stderr,"Fork reunion save started: planet=5 root=77 retired=%u units=73 update=%u\n",boarded_fleet,updates);
  }else if(landed_home&&land_away){
   if(ground_result.Root!=77||ground_result.Planet!=4||postbattle_ids.size()!=72||
      postbattle_ids[70]!=last_company_fleet||postbattle_ids.back()!=4)
    throw std::runtime_error("Unexpected Corellia garrison before save");
   home_written=true;
   std::fprintf(stderr,"Fork shore save started: planet=4 root=77 retired=%u units=72 update=%u\n",last_company_fleet,updates);
  }else if(landed_home){
   if(!merged_slot||home_count>=5||postbattle_ids.back()!=ground_result.Planet||
      ground_result.Root!=arrival_landing.Transport||ground_result.Planet!=arrival_landing.Planet)
    throw std::runtime_error("Unexpected Coruscant landing before save");
   ++home_count;
   home_written=true;
   std::fprintf(stderr,"Fork home save started: planet=%u root=%u surface=%u units=%llu update=%u\n",
     ground_result.Planet,ground_result.Root,home_count,static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }else if(surface){
   if(!(save_landing?merged_slot:arrival_slot)||ground_result.Root!=arrival_landing.Transport||ground_result.Planet!=arrival_landing.Planet)
    throw std::runtime_error("Garrison differs from the landed company");
   if(save_landing){
    if(landing_inventory.empty()||postbattle_ids.back()!=ground_result.Planet)
     throw std::runtime_error("Missing original landing inventory");
    for(auto id:landing_inventory){
     if(std::find(postbattle_ids.begin(),postbattle_ids.end(),id)!=postbattle_ids.end())continue;
     if(postbattle_ids.size()>=127)throw std::runtime_error("Landing exceeds snapshot capacity");
     postbattle_ids.insert(postbattle_ids.end()-1,id);
    }
    merged_slot=false;
   }
   ground_saved={0x46534731,ground_result.Root,ground_result.Planet,0};
   ground_records=Ground_Records(ground_saved.Root);
   Verify_Ground_Save();
   garrison_slot=true;
   std::fprintf(stderr,"Fork garrison save started: planet=%u root=%u units=%llu update=%u\n",
     ground_saved.Planet,ground_saved.Root,static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }else{
   if(postbattle_ids.size()>=127||std::find(postbattle_ids.begin(),postbattle_ids.end(),onward_to)!=postbattle_ids.end())
    throw std::runtime_error("Unexpected arrival roster or destination");
   if(corvette){
    auto* registry=Read<void*>(*engine::modes::Manager_Field<void*,0x38>(),0x18);
    auto* ship=collision::Find_Object_By_Id(registry,onward_transport);
    auto* group=ship?Read<void*>(ship,0x2b0):nullptr;
    if(!group||Read<unsigned char>(group,0x336)==0xff||::gameobject::Fleet_Target(nullptr,group)||
       Read<void*>(group,0x2b0)!=collision::Find_Object_By_Id(registry,onward_to))
     throw std::runtime_error("Missing docked corvette before save");
    auto parent=Read<unsigned>(group,0x50);
    std::fprintf(stderr,"Fork corvette docked: ship=%u parent=%u original=%u planet=%u update=%u\n",
      onward_transport,parent,onward_fleet,onward_to,updates);
    if(parent!=onward_fleet)postbattle_ids.push_back(parent);
    if(!garrison_slot||std::find(postbattle_ids.begin(),postbattle_ids.end(),onward_fleet)!=postbattle_ids.end())
     throw std::runtime_error("Invalid corvette arrival checkpoint");
    postbattle_ids.push_back(onward_fleet);
    garrison_slot=false;
   }
   postbattle_ids.push_back(onward_to);
   arrival_slot=true;
   std::fprintf(stderr,"Fork arrival save started: destination=%u units=%llu update=%u\n",onward_to,
     static_cast<unsigned long long>(postbattle_ids.size()),updates);
  }
  stage=0;observed_save_write=observed_save_load=-1;
  saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
  load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
  std::fflush(stderr);
  return;
 }
 static constexpr const wchar_t* home_titles[]{L"ForkMerged",L"ForkHomeOne",L"ForkHomeTwo",L"ForkHomeThree",L"ForkHomeFour",L"ForkHomeFive"};
 static constexpr const char* home_names[]{"ForkMerged","ForkHomeOne","ForkHomeTwo","ForkHomeThree","ForkHomeFour","ForkHomeFive"};
 const bool survivors=resave||(tactical_restore&&Transport_Checkpoint_Enabled()&&
    engine::development::Environment("EAW_FORK_TRANSPORT_RELOAD")=="1");
 const bool siege_slot=tactical_cycle&&(siege_writer||siege_reader);
 const bool turbo_slot=tactical_cycle&&(turbo_reader||turbo_writer);
 const bool mixed_slot=tactical_cycle&&(mixed_reader||mixed_writer);
 const bool land_clock=tactical_restore&&Land_Checkpoint()&&Land_Clock_Reader();
 const bool defend_reader=tactical_restore&&Defend_Restore::Enabled();
 const wchar_t* save_title=escort_slot?L"ForkEscort":defend_reader?L"Defend1":land_clock?L"ArmTest":mixed_slot?L"ForkMixed":turbo_slot?L"ForkTurbo":gunship_slot?L"ForkGunship":slice_slot?L"ForkResearch":aftermath?L"ForkAftermath":aura&&tactical_cycle?L"ForkAura":heart_slot?L"ForkHeart":built_slot?L"ForkBuilt":mine_slot?L"ForkMine":clean_slot?L"ForkClean":removal_slot?L"ForkRemoval":relief_slot?L"ForkRelief":income_slot?L"ForkIncome":vergesso_slot?L"ForkVergesso":outpost_slot?L"ForkOutpost":haven_slot?L"ForkHaven":refuge_slot?L"ForkRefuge":siege_slot?L"ForkSiege":byss_slot?L"ForkByss":patrol_slot?L"ForkPatrol":frigate_slot?L"ForkFrigate":station_slot?L"ForkStation":upgrade_slot?L"ForkUpgrade":wing_slot?L"ForkWing":rebel_slot?L"ForkOrder":hoth_slot?L"ForkHoth":return_slot?L"ForkReturn":paid_slot?L"ForkTransit":reward_slot?L"ForkBothawui":survivors?L"ForkSurvivors":reunion_slot?L"ForkReunion":shore_slot?L"ForkShore":split_slot?L"ForkAway":embarked?L"ForkEmbarked":home_probe?home_titles[home_count]:daysix_slot?L"ForkDaySix":flight_slot?L"ForkFlight":corellia_slot?L"ForkCorellia":cruiser_slot?L"ForkCruiser":shipyard_slot?L"ForkShipyard":cancel_slot?L"ForkCancel":queue_slot?L"ForkQueue":recruit_slot?L"ForkRecruit":sale_slot?L"ForkSale":merged_slot?L"ForkMerged":garrison_slot?L"ForkGarrison":arrival_slot?L"ForkArrival":postbattle?L"ForkPostbattle":tactical_cycle?L"ForkTacticalProbe":construction_cycle?L"ForkCaptured":orbit_cycle?L"ForkOrbitProbe":victory_cycle?L"ForkLandVictoryProbe":land_cycle?L"ForkLandProbe":(battle_cycle||battle_restore)?L"ForkBattleProbe":(frontier_cycle||frontier_restore)?L"ForkFrontierProbe":conquest_cycle?L"ForkConquestProbe":L"ForkCampaignProbe";
 const char* save_name=escort_slot?"ForkEscort":defend_reader?"Defend1":land_clock?"ArmTest":mixed_slot?"ForkMixed":turbo_slot?"ForkTurbo":gunship_slot?"ForkGunship":slice_slot?"ForkResearch":aftermath?"ForkAftermath":aura&&tactical_cycle?"ForkAura":heart_slot?"ForkHeart":built_slot?"ForkBuilt":mine_slot?"ForkMine":clean_slot?"ForkClean":removal_slot?"ForkRemoval":relief_slot?"ForkRelief":income_slot?"ForkIncome":vergesso_slot?"ForkVergesso":outpost_slot?"ForkOutpost":haven_slot?"ForkHaven":refuge_slot?"ForkRefuge":siege_slot?"ForkSiege":byss_slot?"ForkByss":patrol_slot?"ForkPatrol":frigate_slot?"ForkFrigate":station_slot?"ForkStation":upgrade_slot?"ForkUpgrade":wing_slot?"ForkWing":rebel_slot?"ForkOrder":hoth_slot?"ForkHoth":return_slot?"ForkReturn":paid_slot?"ForkTransit":reward_slot?"ForkBothawui":survivors?"ForkSurvivors":reunion_slot?"ForkReunion":shore_slot?"ForkShore":split_slot?"ForkAway":embarked?"ForkEmbarked":home_probe?home_names[home_count]:daysix_slot?"ForkDaySix":flight_slot?"ForkFlight":corellia_slot?"ForkCorellia":cruiser_slot?"ForkCruiser":shipyard_slot?"ForkShipyard":cancel_slot?"ForkCancel":queue_slot?"ForkQueue":recruit_slot?"ForkRecruit":sale_slot?"ForkSale":merged_slot?"ForkMerged":garrison_slot?"ForkGarrison":arrival_slot?"ForkArrival":postbattle?"ForkPostbattle":tactical_cycle?"ForkTacticalProbe":construction_cycle?"ForkCaptured":orbit_cycle?"ForkOrbitProbe":victory_cycle?"ForkLandVictoryProbe":land_cycle?"ForkLandProbe":(battle_cycle||battle_restore)?"ForkBattleProbe":(frontier_cycle||frontier_restore)?"ForkFrontierProbe":conquest_cycle?"ForkConquestProbe":"ForkCampaignProbe";
 // A cold reader has no in-process record of the writer's first fleet drag.
 // The supplied planet is a requested UI destination, never a game-state edit.
 static const auto continuation=engine::development::Environment("EAW_FORK_CAMPAIGN_CONTINUATION");
 static const unsigned campaign_return=[] {
  const auto text=engine::development::Environment("EAW_FORK_CAMPAIGN_RETURN");
  if(text.empty()&&continuation.empty())return 0x3fffffu;
  unsigned value=0;
  const auto last=text.data()+text.size();
  const auto parsed=std::from_chars(text.data(),last,value);
  if(parsed.ec!=std::errc{}||parsed.ptr!=last||value>=0x3fffffu||
     (!continuation.empty()&&continuation!="save"&&continuation!="load"))
   throw std::runtime_error("Invalid campaign continuation request");
  return value;
 }();
 // The actual outbound fleet drag can visit a legally reachable planet
 // controlled by another faction. Preserve both planets' observed ownership.
 auto continuation_route=[](void* registry,unsigned home,unsigned away){
  const auto local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
  auto describe=[&](unsigned id){
   auto* planet=collision::Find_Object_By_Id(registry,id);
   if(!planet||Read<unsigned char>(planet,0x335)==0xff||(Read<unsigned char>(planet,0x3a0)&2))
    throw std::runtime_error("Missing continuation planet");
   auto* controller=leaf::Get_Cached_Owner_Value_KR(planet);
   const int owner=Read<int>(planet,0x58);
   if(!controller||(id==home&&owner!=local))
    throw std::runtime_error("Invalid continuation control or home owner");
   return std::to_string(id)+","+std::to_string(owner)+","+std::to_string(Read<int>(controller,4));
  };
  return describe(home)+"/"+describe(away);
 };
 static bool continuation_saving=false;
 const bool returning_fleet=campaign_return!=0x3fffffu;
 static const auto transit_role=engine::development::Environment("EAW_FORK_CAMPAIGN_TRANSIT");
 static const bool transit_writer=transit_role=="save",transit_reader=transit_role=="load";
 static const unsigned transit_delay=[](){
  const auto text=engine::development::Environment("EAW_FORK_TRANSIT_DELAY");
  if(!transit_writer&&text.empty())return 0u;
  unsigned parsed=0;
  auto end=text.data()+text.size();
  const auto result=std::from_chars(text.data(),end,parsed);
  if(!transit_writer||result.ec!=std::errc{}||result.ptr!=end||parsed<10||parsed>95)
   throw std::runtime_error("Invalid Origin travel observation delay");
  return parsed;
 }();
 static Origin_Transit::Journey origin_journey;
 if(!transit_role.empty()&&(!returning_fleet||(!transit_writer&&!transit_reader)||Current().Active||
     (transit_writer?continuation!="load":!continuation.empty())||Campaign_Cohort::Requested()))
  throw std::runtime_error("Invalid private Origin transit role");
 if(returning_fleet){
  const auto& session=engine::development::Current();
  if(!session.Installed||!session.ID.starts_with("check-")||!Current().Windowed||Base_Title()||
     !restore_existing||!load_game||write_game!=(continuation=="save"||transit_writer)||!engine::story::Background_Story_Updates()||
     std::strcmp(save_name,"ForkCampaignProbe")||postbattle||ground_save||tactical_cycle||Split_Save_Requested()||
     engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
     engine::development::Environment("EAW_FORK_DRAG_FLEET")=="1"||
     !engine::development::Environment("EAW_FORK_HYPER_JUMP").empty())
   throw std::runtime_error("Campaign return requires an isolated FoC Origin reader");
  if((continuation_saving||continuation=="load")&&!(transit_writer&&continuation_saving)){
   save_title=L"ForkContinuation";
   save_name="ForkContinuation";
  }
  if(continuation_saving&&stage==7&&!transit_writer)return;
  if(stage==20&&continuation=="save"){
   auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||
      observed_save_load!=1||!post_drag.arrived||post_drag.units!=post_expected||post_drag.target_id!=campaign_return)
    throw std::runtime_error("Campaign return did not finish before continuation");
   const auto frame=Read<unsigned>(mode,0x10);
   if(frame<restored_frame)throw std::runtime_error("Campaign frame regressed after return");
   if(frame-restored_frame<300||!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
   if(std::filesystem::exists(session.Root/"userdata"/"Save"/"ForkContinuation.PetroglyphFoC64Save")||
      std::filesystem::exists(session.Root/"continuation-probe-state.bin"))
    throw std::runtime_error("Continuation requires a new private slot");
   continuation_saving=true;
   stage=0;at_render=renders;observed_save_write=-1;
   return;
  }
 }
 if(built_reader&&stage==18){
  if(saved_units.size()!=4)throw std::runtime_error("Missing completed mine snapshot");
  Probe_Mine_Sale(*engine::modes::Manager_Field<void*,0x38>(),updates,renders,saved_units.back().Id);
  return;
 }
 if(hoth_mine&&((stage==20&&ground_result.Complete)||(mine_written&&stage==7)||(mine_reader&&stage==18))){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  bool request_save=false;
  unsigned completed=0;
  Probe_Hoth_Mine(mode,updates,renders,mine_reader,request_save,completed);
  if(!mine_written&&((request_save&&mine_writer)||(completed&&built_writer))){
   if(!write_game||!load_game||!postbattle_ids.empty())throw std::runtime_error("Invalid mine save setup");
   postbattle_ids={829u,830u,13u};
   if(built_writer)postbattle_ids.push_back(completed);
   mine_written=true;
   stage=0;observed_save_write=observed_save_load=-1;
   saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
   load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
   std::fprintf(stderr,"Fork %s save started: frame=%u\n",built_writer?"built":"mine",Read<unsigned>(mode,0x10));
  }
  return;
 }
 if(stage==20||(stage==7&&(!load_game||tactical_cycle)))return;
 auto* gui=engine::ui::Primary_GUI_Field<void,0>();
 auto key=[&](unsigned code){SendMessageA(Current().Window,WM_KEYDOWN,code,1);SendMessageA(Current().Window,WM_KEYUP,code,0xc0000001);at_render=renders;};
 auto ready=[&](int id){auto* d=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,id));return d&&d->Fade==1.f&&d->Enabled&&!d->Closed;};
 auto control=[&](int id,const char* text)->engine::ui::Gadget*{game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,text,std::strlen(text));auto* g=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);if(!g||!g->Active||!g->Enabled)throw std::runtime_error("Load probe control unavailable");return g;};
 auto approach=[&](int id,const char* text){auto* d=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,id));auto* g=control(id,text);RECT client{};GetClientRect(Current().Window,&client);point=MAKELPARAM(static_cast<short>((d->X+g->Geometry[0]+g->Geometry[2]*.5f)*client.right),static_cast<short>((d->Y+g->Geometry[1]+g->Geometry[3]*.5f)*client.bottom));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;};
 auto mode_now=[](){return *engine::modes::Manager_Field<void*,0x38>();};
 auto planet_of=[](void* p)->unsigned{for(unsigned depth=0;p&&depth<8;++depth){if(Read<unsigned char>(p,0x335)!=0xff)return Read<unsigned>(p,0x50);p=Read<void*>(p,0x2b0);}return 0x3fffff;};
 // Include missing source IDs in the snapshot. No live object may
 // appear in an empty slot on reload. The observer never writes game state.
 auto verify_docked=[](void* planet,void* fleet,void* ship,int owner){
  auto* data=planet?static_cast<char*>(Read<void*>(planet,0xb8)):nullptr;
  auto* orbit=data?reinterpret_cast<DynamicVectorClass<void*>*>(data+0xc0):nullptr;
  auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
  if(!orbit||!orbit->Vector||orbit->ActiveCount<1||orbit->ActiveCount>256||
     !contents||Read<int>(fleet,0x58)!=owner||Read<int>(planet,0x58)!=owner||Read<void*>(fleet,0x2b0)!=planet||
     std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet)!=1||::gameobject::Fleet_Target(nullptr,fleet)||
     !ship||Read<int>(ship,0x58)!=owner||Read<void*>(ship,0x2b0)!=fleet||Read<int>(contents,0x18)!=1||
     !Read<void**>(contents,0x10)||Read<void**>(contents,0x10)[0]!=ship)
   throw std::runtime_error("Cruiser did not dock independently");
 };
 // Compare the uninterrupted journey with both loads. Resolve every object
 // in the current registry and never submit movement from a saved course.
 auto paid_sample=[&](const char* phase){
  auto* mode=mode_now();
  auto* registry=Read<void*>(mode,0x18);
  auto* ship=collision::Find_Object_By_Id(registry,887);
  auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
  auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
  auto* payer=collision::Find_Owner_By_Index(players::Primary_Field<void>(),6);
  auto* recipient=collision::Find_Owner_By_Index(players::Primary_Field<void>(),0);
  if(!contents||!payer||!recipient||Read<int>(ship,0x58)!=6||Read<int>(fleet,0x58)!=6||
     (Read<unsigned>(ship,0x3a0)&2)||(Read<unsigned>(fleet,0x3a0)&2)||
     collision::Find_Object_By_Id(registry,Read<unsigned>(fleet,0x50))!=fleet)
   throw std::runtime_error("Lost paid fleet member or account");
  const auto id=Read<unsigned>(fleet,0x50);
  auto* target=::gameobject::Fleet_Target(nullptr,fleet);
  auto* parent=Read<void*>(fleet,0x2b0);
  auto* members=Read<void**>(contents,0x10);
  const int count=Read<int>(contents,0x18);
  if(!members||count<1||count>4096||std::count(members,members+count,ship)!=1)
   throw std::runtime_error("Changed paid fleet membership");
  unsigned leg=0;
  if(target){
   auto* movement=Read<const char*>(fleet,0xa8);
   if(id!=889||count!=1||parent||!movement||target!=collision::Find_Object_By_Id(registry,12))
    throw std::runtime_error("Unexpected paid fleet target");
   const auto& paid_path=*reinterpret_cast<const game_stl::Vector<unsigned>*>(movement+0xb8);
   constexpr unsigned expected[]{10,20,11,16,6,12};
   leg=Read<unsigned>(movement,0x80);
   if(leg>=5||paid_path.size()!=6||!std::equal(paid_path.First,paid_path.Last,expected))
    throw std::runtime_error("Paid fleet route changed during flight");
  }else{
   auto* data=parent?static_cast<char*>(Read<void*>(parent,0xb8)):nullptr;
   auto* orbit=data?reinterpret_cast<DynamicVectorClass<void*>*>(data+0xc0):nullptr;
   if(!orbit||!orbit->Vector||orbit->ActiveCount<1||orbit->ActiveCount>256||
      id!=889||count!=1||parent!=collision::Find_Object_By_Id(registry,return_slot?return_planet:12)||Read<int>(parent,0x58)!=6||
      std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet)!=1)
    throw std::runtime_error("Original member missing from destination orbit");
  }
  std::fprintf(stderr,"Fork paid flight: phase=%s frame=%u update=%u fleet=%u member=887 size=%d target=%u parent=%u leg=%u x=%.9g y=%.9g z=%.9g payer=%.2f recipient=%.2f\n",
   phase,Read<unsigned>(mode,0x10),updates,id,count,target?Read<unsigned>(target,0x50):0x3fffffu,
   parent?Read<unsigned>(parent,0x50):0x3fffffu,leg,Read<float>(fleet,0x78),Read<float>(fleet,0x7c),Read<float>(fleet,0x80),
   Read<float>(payer,0x70),Read<float>(recipient,0x70));
  return !target;
 };
 static bool paid_arrived=false,paid_reloaded=false;
 auto observe_piracy=[&](const char* phase){
  auto* mode=mode_now();
  auto* planet=collision::Find_Object_By_Id(Read<void*>(mode,0x18),4);
  auto* data=planet?Read<void*>(planet,0xb8):nullptr;
  auto* recipient=reimpl::original<void*(*)(void*)>(0x1402948d0)(::players::Primary_Field<void>());
  if(!data||!recipient)throw std::runtime_error("Missing Corellia piracy account");
  const auto pending=Read<float>(data,0x2a4);
  const auto income=leaf::Sum_Production_Income_UD(mode,recipient,0);
  if(pending!=Read<float>(data,0x2a4))throw std::runtime_error("Income preview consumed piracy credits");
  if(save_day||read_day)
   std::fprintf(stderr,"Fork daysix ledger: phase=%s frame=%u pending=%.9g balance=%.9g income=%.9g local=%.9g\n",
    phase,Read<unsigned>(mode,0x10),pending,Read<float>(recipient,0x70),income,
    Read<float>(leaf::Current_Pointer(players::Primary_Field<void>()),0x70));
  std::fprintf(stderr,"Fork piracy account: phase=%s frame=%u due=%u day=%u player=%d pending=%.2f balance=%.2f income=%.2f local=%.2f\n",
    phase,Read<unsigned>(mode,0x10),Read<unsigned>(mode,0x36c),Read<unsigned>(mode,0x370),Read<int>(recipient,0x4c),
    pending,Read<float>(recipient,0x70),income,Read<float>(leaf::Current_Pointer(players::Primary_Field<void>()),0x70));
  std::fflush(stderr);
 };
 // Record the uninterrupted leg after Save, then observe each native
 // update again from Load. Never issue another fleet order on this path.
 auto flight_sample=[&](const char* phase){
  if(saved_units.size()!=123)throw std::runtime_error("Invalid flight roster");
  auto* mode=mode_now();
  auto* registry=Read<void*>(mode,0x18);
  auto* fleet=collision::Find_Object_By_Id(registry,saved_units[21].Id);
  auto* ship=collision::Find_Object_By_Id(registry,saved_units[1].Id);
  auto* home=collision::Find_Object_By_Id(registry,5);
  auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
  if(!home||!ship||!contents||Read<int>(fleet,0x58)!=1||Read<int>(ship,0x58)!=1||
     Read<void*>(ship,0x2b0)!=fleet||Read<int>(contents,0x18)!=1||!Read<void**>(contents,0x10)||
     Read<void**>(contents,0x10)[0]!=ship||collision::Find_Object_By_Id(registry,saved_units[0].Id))
   throw std::runtime_error("Independent cruiser membership changed during flight");
  auto* target=::gameobject::Fleet_Target(nullptr,fleet);
  auto* parent=Read<void*>(fleet,0x2b0);
  if(!target)verify_docked(home,fleet,ship,1);
  else if(target!=home||parent)throw std::runtime_error("Cruiser lost its saved course");
  std::fprintf(stderr,"Fork flight sample: phase=%s frame=%u update=%u fleet=%u ship=%u target=%u parent=%u x=%.9g y=%.9g z=%.9g\n",
    phase,Read<unsigned>(mode,0x10),updates,saved_units[21].Id,saved_units[1].Id,target?Read<unsigned>(target,0x50):0x3fffffu,
    parent?Read<unsigned>(parent,0x50):0x3fffffu,Read<float>(fleet,0x78),Read<float>(fleet,0x7c),Read<float>(fleet,0x80));
  std::fflush(stderr);
  return !target;
 };
 const bool live_leg=flight_slot&&!daysix_slot&&(stage==9||(stage>=4&&stage<=7));
 const bool replay_leg=flight_slot&&!daysix_slot&&((stage>=18&&stage<=19)||(stage>=21&&stage<=24)||stage==29);
 if(paid_slot&&(live_leg||replay_leg))throw std::runtime_error("Conflicting flight probes");
 const bool paid_live=paid_slot&&(stage==9||stage==10||(stage>=4&&stage<=7));
 const bool paid_replay=paid_slot&&((stage>=18&&stage<=19)||(stage>=21&&stage<=24)||stage==29);
 if(paid_live||paid_replay){
  static unsigned live_frame=0,replay_frame=0;
  auto& last=paid_live?live_frame:replay_frame;
  auto& done=paid_live?paid_arrived:paid_reloaded;
  const auto frame=Read<unsigned>(mode_now(),0x10);
  if(!done&&frame!=last&&frame>(paid_live?saved_frame:restored_frame)){
   last=frame;
   done=paid_sample(paid_live?"live":"replay");
   if(done)engine::graphics::Request_Development_Stage_Capture();
   else if(frame>saved_frame+240)throw std::runtime_error("Paid journey stalled");
  }
 }
 if(live_leg||replay_leg){
  static unsigned live_last=0,replay_last=0;
  static bool live_done=false,replay_done=false;
  auto& last=live_leg?live_last:replay_last;
  auto& done=live_leg?live_done:replay_done;
  const auto frame=Read<unsigned>(mode_now(),0x10);
  if(!done&&frame!=last&&frame>(live_leg?saved_frame:restored_frame)){
   last=frame;
   done=flight_sample(live_leg?"live":"replay");
   if(done){
    observe_piracy(live_leg?"original":"docked");
    engine::graphics::Request_Development_Stage_Capture();
   }else if(frame>saved_frame+90)throw std::runtime_error("Flight did not finish after save");
  }
 }
 if(stage==32&&settle){
  auto* mode=mode_now();
  const auto frame=Read<unsigned>(mode,0x10);
  static const auto due=Read<unsigned>(mode,0x36c);
  static unsigned last=0;
  if(frame==last)return;
  last=frame;
  if(frame==due-1)observe_piracy("before");
  if(frame<due+1)return;
  observe_piracy("paid");
  auto* registry=Read<void*>(mode,0x18);
  auto* home=collision::Find_Object_By_Id(registry,5);
  auto* fleet=collision::Find_Object_By_Id(registry,onward_fleet);
  auto* ship=collision::Find_Object_By_Id(registry,saved_units[1].Id);
  verify_docked(home,fleet,ship,flight_slot?1:post_drag.commanded_owner);
  if(collision::Find_Object_By_Id(registry,saved_units[0].Id))throw std::runtime_error("Old cruiser fleet returned");
  Observe_Shipyard(home,"paid");
  Inspect_Recruits(home,saved_units[22].Id,saved_units[23].Id,"paid",0,0,saved_units[2].Id);
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork piracy settlement: fleet=%u ship=%u frame=%u update=%u\n",onward_fleet,saved_units[1].Id,frame,updates);
  std::fflush(stderr);stage=save_day?34:20;return;
 }
 static const bool occupation=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_DATHOMIR_OCCUPATION")=="1";
 auto check_postbattle=[&](const char* phase,bool snapshot){
  auto* mode=mode_now();
  if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Postbattle save expected a galactic mode");
  auto* registry=Read<void*>(mode,0x18);
  if(!registry||Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1||
     engine::ui::Dialog_Activity().Battle_Load||engine::ui::Dialog_Activity().Battle_End)
   throw std::runtime_error("Postbattle campaign still has a pending conflict");
  if(Campaign_Cohort::Requested())Campaign_Cohort::Check(registry,saved_units,phase);
  if(escort_leg){
   const auto site_id=arrival_slot?4u:5u;
   if(saved_units.size()!=(arrival_slot?79u:78u)||saved_units[76].Id!=780||
      saved_units[77].Id!=5||saved_units.back().Id!=site_id)
    throw std::runtime_error("Wrong escort travel observer");
   auto* site=collision::Find_Object_By_Id(registry,site_id);
   auto* group=collision::Find_Object_By_Id(registry,780);
   auto* contents=group?Read<void*>(group,0xc0):nullptr;
   auto* data=site?Read<void*>(site,0xb8):nullptr;
   auto* orbit=data?reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xc0):nullptr;
   if(!orbit||!orbit->Vector||orbit->ActiveCount<1||orbit->ActiveCount>256||
      std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,group)!=1||
      !contents||Read<int>(site,0x58)!=1||Read<int>(group,0x58)!=1||Read<void*>(group,0x2b0)!=site||
      Read<void*>(contents,0x40)!=site||Read<int>(contents,0x18)!=6||::gameobject::Fleet_Target(nullptr,group)||
      collision::Find_Object_By_Id(registry,saved_units[74].Id))
    throw std::runtime_error("Escort travel lost the expected orbit");
   if(arrival_slot&&Merged_Passengers(registry,group,phase).size()!=62)
    throw std::runtime_error("Escort travel passenger count changed");
   std::fprintf(stderr,"Fork escort travel links: phase=%s planet=%u fleet=780 ship=%u retired=%u\n",
     phase,site_id,saved_units[75].Id,saved_units[74].Id);
  }
  if(escort_slot){
   const auto count=saved_units.size();
   if(count<5||saved_units.back().Id!=5||saved_units[count-2].Id!=780)
    throw std::runtime_error("Incomplete escort observer");
   const auto retired=saved_units[count-4].Id,ship_id=saved_units[count-3].Id;
   auto* home=collision::Find_Object_By_Id(registry,5);
   auto* fleet=collision::Find_Object_By_Id(registry,780);
   auto* ship=collision::Find_Object_By_Id(registry,ship_id);
   auto* pack=fleet?Read<void*>(fleet,0xc0):nullptr;
   auto* data=home?Read<void*>(home,0xb8):nullptr;
   auto* type=ship?Read<void*>(ship,0x298):nullptr;
   if(!pack||!data||!type||!Read<void*>(home,0xd0)||Read<int>(home,0x58)!=1||
      Read<int>(fleet,0x58)!=1||Read<void*>(fleet,0x2b0)!=home||Read<void*>(pack,0x40)!=home||
      ::gameobject::Fleet_Target(nullptr,fleet)||collision::Find_Object_By_Id(registry,retired)||
      Read<int>(ship,0x58)!=1||Read<unsigned>(type,0x11c)!=3228034957u||Read<void*>(ship,0x2b0)!=fleet)
    throw std::runtime_error("Escort links changed after merge");
   auto* orbit=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xc0);
   if(!orbit->Vector||orbit->ActiveCount<1||orbit->ActiveCount>256||
      std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet)!=1)
    throw std::runtime_error("Coruscant orbital list lost merged fleet");
   Observe_Shipyard(home,phase);
   const auto cargo=Merged_Passengers(registry,fleet,phase);
   std::fprintf(stderr,"Fork escort links: phase=%s retired=%u ship=%u fleet=780 planet=5 passengers=%zu\n",
     phase,retired,ship_id,cargo.size());
  }
  if(gunship_slot){
   if(saved_units.size()!=1)throw std::runtime_error("Expected a shipyard planet");
   auto* home=collision::Find_Object_By_Id(registry,saved_units.front().Id);
   if(!home||!Read<void*>(home,0xd0)||!Read<void*>(home,0xb8))throw std::runtime_error("Missing shipyard");
   Observe_Shipyard(home,phase);
  }
  if(gunship_slot||slice_slot)Trace_Technologies(phase);
  if(gunship_slot||slice_slot||aftermath||aftermath_reader||team_writer||team_reader){
   Trace_Assault_Galaxy(mode,phase);
   Trace_Hero_Timers(registry,phase);
  }
  if(haven_slot){
   Trace_Assault_Galaxy(mode,phase);
   if(mine_slot){
    auto* home=collision::Find_Object_By_Id(registry,13);
    if(!home||!Read<void*>(home,0xb8)||!Read<void*>(home,0xd0))
     throw std::runtime_error("Missing Hoth construction data");
    Observe_Shipyard(home,phase);
    if(built_slot){
     if(saved_units.size()!=4)throw std::runtime_error("Wrong built mine roster");
     auto* mine=collision::Find_Object_By_Id(registry,saved_units.back().Id);
     if(!mine||Read<void*>(mine,0x2b0)!=home)throw std::runtime_error("Missing completed mine");
     std::fprintf(stderr,"Fork built mine: phase=%s id=%u paid=%.2f buildings=%d\n",phase,saved_units.back().Id,
      Read<float>(mine,0x32c),Read<int>(Read<void*>(home,0xb8),0x160));
    }
   }
   if(heart_slot)Trace_Hero_Timers(registry,phase);
   else Trace_Haven_State(registry,phase,relief_slot);
   if(vergesso_slot){
    auto* destination=collision::Find_Object_By_Id(registry,27);
    if(!destination||!Read<void*>(destination,0xb8)||!Read<void*>(destination,0xd0))
     throw std::runtime_error("Missing Vergesso campaign data");
    Observe_Shipyard(destination,phase);
    if(relief_slot){
     auto* bespin=collision::Find_Object_By_Id(registry,5);
     if(!bespin||!Read<void*>(bespin,0xb8)||!Read<void*>(bespin,0xd0))
      throw std::runtime_error("Missing Bespin campaign data");
     Observe_Shipyard(bespin,phase);
    }
    for(unsigned id:{21u,24u,27u}){
     auto* site=collision::Find_Object_By_Id(registry,id);
     auto* pack=site?Read<void*>(site,0xb8):nullptr;
     if(!pack)throw std::runtime_error("Missing planet after Tatooine retreat");
     auto* station=Read<void*>(pack,0x140);
     std::fprintf(stderr,"Fork retreat world: phase=%s planet=%u owner=%d station=%u level=%u station_owner=%d fleets=%d surface=%d\n",
       phase,id,Read<int>(site,0x58),station?Read<unsigned>(station,0x11c):0u,Read<unsigned>(pack,0x148),
       Read<int>(pack,0x13c),Read<int>(pack,0xd0),Read<int>(pack,0xe8));
    }
   }
  }
  if(refuge_slot||haven_slot){
   auto* byss=collision::Find_Object_By_Id(registry,7);
   auto* data=byss?Read<void*>(byss,0xb8):nullptr;
   if(!data)throw std::runtime_error("Lost Byss after withdrawal");
   auto* station=Read<void*>(data,0x140);
   const unsigned level=Read<unsigned>(data,0x148);
   std::fprintf(stderr,"Fork Byss station: phase=%s planet=7 owner=%d level=%u station_owner=%d type=%u orbits=%d\n",
      phase,Read<int>(byss,0x58),level,Read<int>(data,0x13c),level&&station?Read<unsigned>(station,0x11c):0u,
      Read<int>(data,0xd0));
  }
  if(rebel_slot||refuge_slot){
   auto* site=collision::Find_Object_By_Id(registry,5);
   if(!site||Read<int>(site,0x58)!=0||!Read<void*>(site,0xd0))throw std::runtime_error("Lost Rebel shipyard");
   Observe_Shipyard(site,phase);
  }
  if(occupation)Observe_Occupation(registry,phase);
  if(occupation&&engine::development::Environment("EAW_FORK_RAID_SURVEY")=="1")Observe_Raid_Fleets(registry,phase);
  // The uninterrupted Bothawui probe first loads the Utapau reward.
  const bool intimidation=reward_slot||(!bothawui&&!engine::development::Environment("EAW_FORK_INTIMIDATION").empty());
  if(intimidation||engine::development::Environment("EAW_FORK_UTAPAU_EXTRACT")=="1"){
   const unsigned target=intimidation?6:26;
   auto* planet=collision::Find_Object_By_Id(registry,target);
   auto* data=planet?Read<void*>(planet,0xb8):nullptr;
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
   if(!data||!player||Read<int>(player,0x4c)!=6)throw std::runtime_error("Missing Defiler campaign after battle");
   std::fprintf(stderr,"Fork %s checkpoint: phase=%s frame=%u planet=%u owner=%d player=6 credits=%.2f completed=%d corruption=%d pending=%u,%u\n",
      intimidation?"intimidation":"extract",phase,Read<unsigned>(mode,0x10),target,Read<int>(planet,0x58),Read<float>(player,0x70),
      leaf::Get_Dword_Entry_Or_Zero(player,intimidation?0:2),Read<int>(data,0x2f4),unsigned(Read<unsigned char>(data,0x2e2)),unsigned(Read<unsigned char>(data,0x2e3)));
  }
  if((paid_slot||return_slot)&&paid_sample(phase)!=(return_slot||stage==29))throw std::runtime_error("Wrong paid flight checkpoint");
  const bool at_home=daysix_slot||(flight_slot&&stage==29);
  if(merged_slot||sale_slot||recruit_slot){
   const auto n=saved_units.size();
   if(n<5)throw std::runtime_error("Incomplete merged campaign observations");
   const auto origin=saved_units[n-4].Id,retired=saved_units[n-3].Id,id=saved_units[n-2].Id,dest=saved_units.back().Id;
   auto* fleet=collision::Find_Object_By_Id(registry,id);
   auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
   auto* from=collision::Find_Object_By_Id(registry,origin);
   auto* to=collision::Find_Object_By_Id(registry,dest);
   auto* data=from?Read<void*>(from,0xb8):nullptr;
   auto* target=to?Read<void*>(to,0xb8):nullptr;
   const bool empty=shore_slot||((final_drop||solo)&&home_count==3);
   if(solo){
    if(reunion_slot){
     if(n!=73||origin!=4||dest!=5||retired!=780||id<=saved_units[n-5].Id||
        collision::Find_Object_By_Id(registry,saved_units[n-5].Id)||
        collision::Find_Object_By_Id(registry,saved_units[n-6].Id)||(reunite&&id!=boarded_fleet))
      throw std::runtime_error("Unexpected transport history after reunion");
    }else if(shore_slot){
     if(n!=72||origin!=5||dest!=4||retired!=780||id==780||id==saved_units[n-5].Id||
        collision::Find_Object_By_Id(registry,saved_units[n-5].Id)||(land_away&&id!=last_company_fleet))
      throw std::runtime_error("Unexpected Corellia landing history");
    }else if(empty){
     if(n!=71||origin!=4||dest!=5||id!=780)throw std::runtime_error("Wrong empty-orbit source");
    }else{
     if(n!=72||origin!=(split_slot?5u:4u)||dest!=(split_slot?4u:5u)||retired!=780||
        collision::Find_Object_By_Id(registry,saved_units[n-5].Id)||!contents||Read<int>(contents,0x18)!=1||
        !Read<void**>(contents,0x10)||Read<void**>(contents,0x10)[0]!=collision::Find_Object_By_Id(registry,77))
      throw std::runtime_error("Unexpected solo fleet or retired group");
     if(boarded_fleet!=0x3fffff&&id!=boarded_fleet)throw std::runtime_error("Solo fleet changed identity");
     boarded_fleet=id;
    }
   }
   if(final_drop&&(n!=71||origin!=4||dest!=5||id!=780||home_count<2||home_count>3||home_board||split_slot))
    throw std::runtime_error("Unexpected final company checkpoint");
   if(!data||!target||collision::Find_Object_By_Id(registry,retired)||
      (empty?fleet!=nullptr:(!contents||Read<unsigned char>(fleet,0x336)==0xff||
       Read<void*>(fleet,0x2b0)!=to||::gameobject::Fleet_Target(nullptr,fleet))))
    throw std::runtime_error("Temporary fleet survived or merged fleet is not in orbit");
   auto* orbit=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(target)+0xc0);
   const auto source_surface=Read<int>(data,0xe8),source_orbit=Read<int>(data,0xd0);
   const auto links=orbit->Vector&&orbit->ActiveCount>0&&orbit->ActiveCount<=4096?
       std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet):0;
   // The second Coruscant landing can overlap a rival shuttle's arrival
   // at Corellia. The reader also checks its saved route and cargo.
   const bool visit=home_probe&&(home_count==2||empty)&&origin==4&&dest==5&&source_orbit==1;
   if(visit){
    auto** groups=Read<void**>(data,0xc8);
    auto* group=groups?groups[0]:nullptr;
    auto* pack=group?Read<void*>(group,0xc0):nullptr;
    auto** units=pack?Read<void**>(pack,0x10):nullptr;
    if(!units||Read<int>(pack,0x18)!=1||!units[0]||Read<void*>(group,0x2b0)!=from||
       Read<void*>(pack,0x40)!=from||::gameobject::Fleet_Target(nullptr,group)||
       Read<unsigned char>(group,0x336)==0xff||Read<int>(group,0x58)!=6||Read<int>(units[0],0x58)!=6||
       collision::Find_Object_By_Id(registry,Read<unsigned>(group,0x50))!=group||
       collision::Find_Object_By_Id(registry,Read<unsigned>(units[0],0x50))!=units[0])
     throw std::runtime_error("Unexpected fleet occupying Corellia after landing");
    const auto cargo=Merged_Passengers(registry,group);
    if(cargo.size()!=1)throw std::runtime_error("Unexpected Corellia shuttle cargo");
    std::fprintf(stderr,"Fork Corellia visitor: phase=%s fleet=%u owner=6 ship=%u passenger=%u linked=1 stationary=1\n",
      phase,Read<unsigned>(group,0x50),Read<unsigned>(units[0],0x50),cargo.front());
   }
   if(source_surface!=(inspect_surface?3:split_slot?(solo?2:4):0)||(!visit&&source_orbit!=(corellia_slot&&!flight_slot?1:0)))
    throw std::runtime_error("Merged fleet left an occupied source");
   if((empty?orbit->ActiveCount!=0:links!=1)||(solo&&!empty&&orbit->ActiveCount!=1))
    throw std::runtime_error("Unexpected destination orbit after company transfer");
   const int member_count=contents?Read<int>(contents,0x18):0;
   std::fprintf(stderr,"Fork merged orbit: phase=%s origin=%u surface=%d orbit=%d retired=%u absent=1 fleet=%u destination=%u linked=%d members=%d\n",
     phase,origin,source_surface,source_orbit,retired,id,dest,static_cast<int>(links),member_count);
   if(merged_slot&&!home_probe){
    if(inspect_surface){
     auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xd8);
     Merged_Passengers(registry,fleet,phase,surface);
    }
    const auto passengers=Merged_Passengers(registry,fleet);
    for(auto passenger:passengers)
     if(std::none_of(saved_units.begin(),saved_units.end(),[&](const auto& row){return row.Id==passenger;}))
      throw std::runtime_error("Unobserved passenger in merged fleet");
    std::fprintf(stderr,"Fork merged passengers: phase=%s fleet=%u count=%llu linked=1\n",
      phase,id,static_cast<unsigned long long>(passengers.size()));
   }
   if(home_probe){
    auto* home_planet=split_slot?from:to;
    auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(split_slot?data:target)+0xd8);
    void* away_company=nullptr;
    if(solo&&split_slot){
     auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(target)+0xd8);
     if(ground->ActiveCount!=(shore_slot?1:0))throw std::runtime_error("Unexpected Corellia surface");
     if(shore_slot){
      away_company=ground->Vector?ground->Vector[0]:nullptr;
      if(!away_company||away_company!=collision::Find_Object_By_Id(registry,77)||
         Read<void*>(away_company,0x2b0)!=to||Read<int>(away_company,0x58)!=Read<int>(to,0x58))
       throw std::runtime_error("Broken Corellia surface link");
      std::fprintf(stderr,"Fork shore inventory: phase=%s planet=4 root=77 linked=1 surface=1 orbit=0 retired=%u\n",phase,id);
     }
    }
    if(!solo&&split_slot&&(n!=88||origin!=5||dest!=4||id!=780||orbit->ActiveCount!=1||Read<int>(target,0xe8)!=0||
       Read<int>(contents,0x18)!=7||collision::Find_Object_By_Id(registry,saved_units[n-5].Id)))
     throw std::runtime_error("Unexpected fleet or surface after split campaign reload");
    auto** members=contents?Read<void**>(contents,0x10):nullptr;
    const int count=member_count;
    if(Read<unsigned>(home_planet,0x50)!=5||surface->ActiveCount!=static_cast<int>(home_count)||(home_count&&!surface->Vector)||
       (!empty&&(!members||count<1||count>127)))throw std::runtime_error("Wrong Coruscant surface or orbit");
    for(unsigned i=0;i<home_count;++i){
     auto* unit=surface->Vector[i];
     if(!unit||Read<void*>(unit,0x2b0)!=home_planet||Read<int>(unit,0x58)!=Read<int>(home_planet,0x58)||
        collision::Find_Object_By_Id(registry,Read<unsigned>(unit,0x50))!=unit||
        std::count(surface->Vector,surface->Vector+home_count,unit)!=1||
        (count&&std::find(members,members+count,unit)!=members+count))
      throw std::runtime_error("Detached, duplicate or still orbiting surface unit");
     std::fprintf(stderr,"Fork home member: phase=%s planet=%u root=%u linked=1 orbital=0\n",
       phase,5u,Read<unsigned>(unit,0x50));
    }
    if(solo||(!embarked&&!split_slot))Merged_Passengers(registry,fleet,phase,surface,away_company);
    if(!solo&&embarked&&!split_slot){
     auto* carrier=collision::Find_Object_By_Id(registry,96);
     auto* group=carrier?Read<void*>(carrier,0x2b0):nullptr;
     auto* cargo=group&&Read<unsigned char>(group,0x336)!=0xff?Read<void*>(group,0xc0):nullptr;
     auto** list=cargo?Read<void**>(cargo,0x10):nullptr;
     if(!list||group==fleet||Read<int>(cargo,0x18)!=1||list[0]!=carrier||Read<void*>(group,0x2b0)!=to||
        Read<int>(group,0x58)!=Read<int>(to,0x58)||::gameobject::Fleet_Target(nullptr,group)||
        orbit->ActiveCount!=2||std::count(orbit->Vector,orbit->Vector+2,group)!=1||
        std::find(members,members+count,carrier)!=members+count)
      throw std::runtime_error("Embarked infantry lost its separate orbital group");
     const auto group_id=Read<unsigned>(group,0x50);
     if(boarded_fleet!=0x3fffff&&boarded_fleet!=group_id)throw std::runtime_error("Transport fleet changed identity");
     boarded_fleet=group_id;
     std::fprintf(stderr,"Fork embark orbit: phase=%s planet=%u root=96 fleet=%u members=1 groups=2 linked=1\n",
       phase,dest,group_id);
    }
    if(solo&&split_slot)
     std::fprintf(stderr,"Fork split inventory: phase=%s planet=5 surface=%u orbit=%d destination=4 members=%d\n",phase,home_count,source_orbit,count);
    else std::fprintf(stderr,"Fork home inventory: phase=%s planet=%u surface=%u orbit=%d\n",phase,5u,home_count,count);
   }
   if(recruit_slot){
    const unsigned offset=corellia_slot?22:cruiser_slot?21:0;
    if(n!=101+offset||dest!=5||Read<int>(contents,0x18)!=4)
     throw std::runtime_error("Unexpected campaign after recruitment");
    if(cruiser_slot){
     std::vector<unsigned> built;
     Observe_Shipyard(to,phase,&built);
     if(flight_slot){
      if(origin!=4||built!=(at_home?std::vector<unsigned>{saved_units[21].Id,saved_units[1].Id}:std::vector<unsigned>{})||
         flight_sample(phase)!=at_home)throw std::runtime_error("Unexpected cruiser location across reload");
      observe_piracy(phase);
     }else if(corellia_slot){
      auto* group=collision::Find_Object_By_Id(registry,saved_units[21].Id);
      auto* ship=collision::Find_Object_By_Id(registry,saved_units[1].Id);
      if(!built.empty()||origin!=4||collision::Find_Object_By_Id(registry,saved_units[0].Id))
       throw std::runtime_error("Duplicate cruiser or revived shipyard fleet");
      verify_docked(from,group,ship,1);
      std::fprintf(stderr,"Fork corellia orbit: phase=%s fleet=%u ship=%u retired=%u linked=1 stationary=1\n",
         phase,saved_units[21].Id,saved_units[1].Id,saved_units[0].Id);
     }else if(built!=std::vector<unsigned>{saved_units[0].Id,saved_units[1].Id})
      throw std::runtime_error("Wrong shipyard fleet after delivery");
    }else if(shipyard_slot)Observe_Shipyard(to,phase);
    else if(queue_slot)Observe_Queue(to,phase,cancel_slot?1:2);
    Inspect_Recruits(to,saved_units[offset].Id,saved_units[offset+1].Id,phase,
      cruiser_slot?0:cancel_slot?1:queue_slot?2:0,shipyard_slot&&!cruiser_slot?1:0,cruiser_slot?saved_units[2].Id:0);
   }else if(sale_slot){
    auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(target)+0xd8);
    auto* buildings=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(target)+0x150);
    auto* factory=collision::Find_Object_By_Id(registry,76);
    auto* root=ground->ActiveCount==1&&ground->Vector?ground->Vector[0]:nullptr;
    auto** members=Read<void**>(contents,0x10);
    const auto credits=Read<float>(leaf::Current_Pointer(players::Primary_Field<void>()),0x70);
    if(dest!=5||!factory||buildings->ActiveCount!=1||!buildings->Vector||buildings->Vector[0]!=factory||
       Read<void*>(factory,0x2b0)!=to||collision::Find_Object_By_Id(registry,75)||collision::Find_Object_By_Id(registry,779)||
       !root||Read<void*>(root,0x2b0)!=to||Read<int>(contents,0x18)!=4||!members||std::count(members,members+4,root)||
       credits!=saved_credits)
     throw std::runtime_error("Coruscant sale, credits or garrison changed during reload");
    std::fprintf(stderr,"Fork sold inventory: phase=%s planet=%u root=%u surface=1 factory=76 buildings=1 removed=75 credits=%.2f\n",
      phase,dest,Read<unsigned>(root,0x50),credits);
   }
  }
  if(garrison_slot){
   Verify_Ground_Save();
   auto* planet=collision::Find_Object_By_Id(registry,ground_saved.Planet);
   auto* root=collision::Find_Object_By_Id(registry,ground_saved.Root);
   auto* data=Read<void*>(planet,0xb8);
   auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xd8);
   if(surface->ActiveCount<1||std::count(surface->Vector,surface->Vector+surface->ActiveCount,root)!=1)
    throw std::runtime_error("Restored transport must occur once on the surface");
   std::fprintf(stderr,"Fork garrison surface: phase=%s planet=%u root=%u records=%llu surface=%d linked=1\n",
     phase,ground_saved.Planet,ground_saved.Root,static_cast<unsigned long long>(ground_records.size()),surface->ActiveCount);
   if(inspect_surface){
    for(int i=0;i<surface->ActiveCount;++i){
     auto* unit=surface->Vector[i];
     if(!unit||Read<void*>(unit,0x2b0)!=planet||collision::Find_Object_By_Id(registry,Read<unsigned>(unit,0x50))!=unit)
      throw std::runtime_error("Broken garrison surface link");
     std::fprintf(stderr,"Fork garrison unit: phase=%s index=%d id=%u owner=%d\n",
       phase,i,Read<unsigned>(unit,0x50),Read<int>(unit,0x58));
    }
    Merged_Passengers(registry,nullptr,phase,surface);
   }
  }
  static const bool inspect_cargo=engine::development::Background()&&
      engine::development::Environment("EAW_FORK_RETURN_CARGO")=="1";
  std::vector<unsigned> passenger_ids;
  if(engine::development::Background()&&engine::development::Current().Installed&&
     engine::development::Environment("EAW_FORK_SCOUT_ROUNDTRIP")=="1"){
   if(saved_units.size()<2)throw std::runtime_error("Missing scout postbattle identities");
   const unsigned id=saved_units.back().Id;
   auto* planet=collision::Find_Object_By_Id(registry,id);
   if(!planet||Read<unsigned char>(planet,0x335)==0xff||(Read<unsigned>(planet,0x3a0)&6))
    throw std::runtime_error("Missing scout destination after battle");
   auto* control=leaf::Get_Cached_Owner_Value_KR(planet);
   if(!control)throw std::runtime_error("Missing scout destination control");
   std::fprintf(stderr,"Fork scout destination: phase=%s id=%u owner=%d controller=%d frame=%u\n",
     phase,id,Read<int>(planet,0x58),Read<int>(control,4),Read<unsigned>(mode,0x10));
  }
  std::fprintf(stderr,"Fork postbattle queues: phase=%s space=%d land=%d active=%d\n",
    phase,Read<int>(registry,0x478),Read<int>(registry,0x490),Read<int>(registry,0x618));
  unsigned lost_relief_members=0;
  for(std::size_t position=0;position<saved_units.size();++position){
   auto& saved=saved_units[position];
   auto* unit=collision::Find_Object_By_Id(registry,saved.Id);
   const bool alive=unit&&!(Read<unsigned>(unit,0x3a0)&2);
   if(unit&&!alive)throw std::runtime_error("Postbattle source still pending removal");
   auto* type=alive?Read<void*>(unit,0x298):nullptr;
   if(alive&&!type)throw std::runtime_error("Postbattle object has no type");
   Saved_Unit actual{saved.Id,alive?Read<unsigned>(type,0x11c):0u,alive?planet_of(unit):0x3fffffu,alive?Read<int>(unit,0x58):-1};
   if(snapshot)saved=actual;
   const bool returned=!daysix_slot&&at_home&&(saved.Id==saved_units[1].Id||saved.Id==saved_units[21].Id);
   const auto expected_planet=paid_slot&&stage==29&&saved.Id==887?12u:returned?5u:saved.Planet;
   const bool later_invasion=income_slot&&saved.Id==24&&saved.Owner==0&&actual.Owner==1&&
     (stage==7||stage==29)&&Read<unsigned>(mode,0x10)>12052;
   // Only the final observation can include casualties from the intervening
   // orbital defense. The replay verifier compares the complete loss set.
   // This fixture saves eight dispatched members followed by fleet 749.
   // A completed local defense can also retire the emptied fleet. Require
   // all eight missing first. The verifier checks children and battle times.
   const bool casualty=relief_slot&&(stage==7||stage==29)&&!snapshot&&!unit&&saved.Owner==0&&
     saved.Planet==5&&relief_defended[stage==7?0:1]&&saved_units.size()==17;
   const bool member_loss=casualty&&position<8;
   if(member_loss)++lost_relief_members;
   const bool relief_loss=member_loss||(casualty&&saved.Id==749&&position==8&&
     lost_relief_members==8);
   if(!relief_loss&&(actual.Type!=saved.Type||(!later_invasion&&actual.Owner!=saved.Owner)||actual.Planet!=expected_planet))
    throw std::runtime_error("Postbattle roster changed during reload");
   auto* parent=alive?Read<void*>(unit,0x2b0):nullptr;
   std::fprintf(stderr,"Fork postbattle roster: phase=%s id=%u alive=%u type=%u owner=%d planet=%u parent=%u\n",
    phase,saved.Id,unsigned(alive),actual.Type,actual.Owner,actual.Planet,parent?Read<unsigned>(parent,0x50):0x3fffffu);
   // A retreat can form a new orbital fleet. Check its reverse membership
   // independently of the child's parent pointer and the saved planet ID.
   if(parent&&Read<unsigned char>(parent,0x336)!=0xff){
    const auto id=Read<unsigned>(parent,0x50);
    auto* contents=Read<void*>(parent,0xc0);
    const int count=contents?Read<int>(contents,0x18):0;
    auto** members=contents?Read<void**>(contents,0x10):nullptr;
    const bool linked=members&&count>0&&count<=4096&&std::count(members,members+count,unit)==1;
    auto* orbit=Read<void*>(parent,0x2b0);
    const bool registered=collision::Find_Object_By_Id(registry,id)==parent&&!(Read<unsigned>(parent,0x3a0)&2);
    std::fprintf(stderr,"Fork postbattle fleet: phase=%s unit=%u fleet=%u owner=%d orbit=%u registered=%u linked=%u\n",
     phase,saved.Id,id,Read<int>(parent,0x58),orbit?Read<unsigned>(orbit,0x50):0x3fffffu,unsigned(registered),unsigned(linked));
    if(inspect_cargo&&Read<unsigned char>(unit,0x337)!=0xff){
     // The prebattle snapshot has no IDs for newly created replacements.
     // Walk the live cargo list independently after each load.
     const auto first=passenger_ids.size();
     Collect_Passengers(registry,unit,passenger_ids,nullptr,nullptr);
     for(auto i=first;i<passenger_ids.size();++i){
      auto* passenger=collision::Find_Object_By_Id(registry,passenger_ids[i]);
      auto* kind=Read<void*>(passenger,0x298);
      if(!kind)throw std::runtime_error("Returned passenger has no type");
      std::fprintf(stderr,"Fork returned passenger: phase=%s fleet=%u root=%u id=%u type=%u owner=%d\n",
        phase,id,saved.Id,passenger_ids[i],Read<unsigned>(kind,0x11c),Read<int>(passenger,0x58));
     }
    }
   }
  }
  std::fflush(stderr);
 };
 // Follow the ordinary space queue through the upgrade and any income boundary.
 if(upgrade_slot&&!station_slot&&(stage==29||stage==35)){
  static unsigned previous=0,finished=0,due=0;
  auto* mode=mode_now();
  const auto frame=Read<unsigned>(mode,0x10);
  if(frame!=previous){
   previous=frame;
   auto* site=collision::Find_Object_By_Id(Read<void*>(mode,0x18),5);
   auto* orders=site?Read<void*>(site,0xd0):nullptr;
   if(!orders||Read<int>(orders,0x18)||Read<unsigned>(orders,0x30)>1||frame>restored_frame+5000)
    throw std::runtime_error("Unexpected station queue or duration");
   if(!finished&&!Read<int>(orders,0x30)){
    finished=frame;Observe_Shipyard(site,"upgrade");
    engine::graphics::Request_Development_Stage_Capture();
   }
   const auto next=Read<unsigned>(mode,0x36c);
   if(!due||frame+1==due||next!=due){
    auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
    std::fprintf(stderr,"Fork station economy: frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
      frame,Read<unsigned>(mode,0x368),next,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
      leaf::Sum_Production_Income_UD(mode,player,0));
    std::fflush(stderr);due=next;
   }
   if(stage==35&&finished&&frame>=finished+45){
    check_postbattle("continued",false);
    queue_check=Queue_Check::StationPanel;stage=37;return;
   }
  }
 }
 if(wing_slot&&stage==37){
  if(queue_check!=Queue_Check::StationViewed)return;
  std::fprintf(stderr,"Fork station panel complete: slot=%s frame=%u update=%u\n",
    station_slot?"station":"upgrade",Read<unsigned>(mode_now(),0x10),updates);
  std::fflush(stderr);
  stage=finish_upgrade&&!station_slot?38:20;return;
 }
 // Observe both the first restored updates and continued play. The active
 // construction clock may expire before the map's interaction check.
 if(rebel_slot&&!wing_slot&&(stage==29||stage==35)){
  static unsigned last_frame=0,finished=0;
  static bool paid=false,done=false;
  auto* mode=mode_now();
  const auto frame=Read<unsigned>(mode,0x10);
  if(!done&&frame!=last_frame){
   last_frame=frame;
   auto* site=collision::Find_Object_By_Id(Read<void*>(mode,0x18),5);
   auto* orders=site?Read<void*>(site,0xd0):nullptr;
   if(!orders||Read<int>(orders,0x18)||Read<int>(orders,0x30)>1||frame>6600)
    throw std::runtime_error("Rebel production queue or duration changed");
   if(!Read<int>(orders,0x30)&&!finished){
    finished=frame;Observe_Shipyard(site,"delivery");
    engine::graphics::Request_Development_Stage_Capture();
   }
   const auto due=Read<unsigned>(mode,0x36c);
   if(!paid&&(frame==4049||due!=4050)){
    auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
    std::fprintf(stderr,"Fork rebel income: frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
       frame,Read<unsigned>(mode,0x368),due,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
       leaf::Sum_Production_Income_UD(mode,player,0));
    paid=due!=4050;
   }
   if(stage==35&&paid&&finished&&frame>=finished+45&&frame>=4100){
    Observe_Shipyard(site,"settled");check_postbattle("continued",false);
    std::fprintf(stderr,"Fork rebel production complete: fresh=%u delivered=%u frame=%u update=%u\n",
      unsigned(read_rebel),finished,frame,updates);
    std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();done=true;
    if(save_wing){stage=36;return;}
   }
  }
 }
 if(rebel_slot&&stage==35)return;
 // Another attack can arrive while the save dialog has closed or while
 // the restored map is running. Keep the normal battle controls available.
 static bool repeat_pending=false,repeated=false;
 if(repeat_pending){
  if(renders<=at_render+1)return;
  std::fprintf(stderr,"Fork vergesso repeat requested: update=%u\n",updates);
  repeat_pending=false;repeated=true;key(VK_ESCAPE);stage=11;return;
 }
 if((stage==7&&clean_writer&&removal_written)||(stage==18&&clean_reader)){
  if(Handle_Production_Defense(updates,renders)||engine::ui::Has_Dialogs(gui))return;
  if(Probe_Clean_Return(mode_now(),updates,clean_reader))stage=20;
  return;
 }
 if((stage==29&&relief_reader&&(removal_mode=="1"||removal_writer))||
    (stage==7&&removal_written)||(stage==18&&removal_reader)){
  if(Handle_Production_Defense(updates,renders)||engine::ui::Has_Dialogs(gui))return;
  bool request_save=false;
  const bool complete=Probe_Paid_Removal(mode_now(),updates,renders,removal_reader,request_save);
  if(complete&&!clean_writer)stage=20;
  else if((complete&&clean_writer)||(request_save&&removal_writer&&!removal_written)){
   if(!write_game||!load_game||!postbattle_ids.empty())throw std::runtime_error("Invalid removal save setup");
   postbattle_ids={829u,830u,5u};
   removal_written=true;
   stage=0;observed_save_write=observed_save_load=-1;
   saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
   load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
   std::fprintf(stderr,"Fork %s save started: frame=%u\n",clean_writer?"clean":"removal",Read<unsigned>(mode_now(),0x10));
  }
  return;
 }
 if(relief_slot&&(stage==7||stage==29)){
  if(updates>resumed+2600)throw std::runtime_error("Bespin campaign stopped before day eleven");
  if(Handle_Production_Defense(updates,renders,&relief_defended[stage==7?0:1]))return;
  auto* mode=mode_now();
  const unsigned frame=Read<unsigned>(mode,0x10);
  const bool live=stage==7;
  const char* branch=live?"live":"reload";
  static unsigned observed[2]{};
  auto& last=observed[live?0:1];
  if(last==frame)return;
  std::fprintf(stderr,"Fork relief step: branch=%s frame=%u random=%u next=%u\n",
    branch,frame,engine::simulation::Random_State(),*engine::modes::Manager_Field<unsigned,0x80>());
  if(frame==12934){
   Trace_Assault_Galaxy(mode,live?"defense_live":"defense_reload");
   auto* registry=Read<void*>(mode,0x18);
   Observe_Shipyard(collision::Find_Object_By_Id(registry,5),live?"defense_live":"defense_reload");
  }
  if(frame>=12907&&frame<=12911){
   auto* registry=Read<void*>(mode,0x18);
   auto* planet=collision::Find_Object_By_Id(registry,24);
   auto* data=planet?Read<void*>(planet,0xb8):nullptr;
   if(!data||!Read<void*>(planet,0xd0))throw std::runtime_error("Lost Tatooine construction data");
   auto* station=Read<void*>(data,0x140);
   std::fprintf(stderr,"Fork relief station: branch=%s frame=%u level=%u owner=%d type=%u queued=%d\n",
    branch,frame,Read<unsigned>(data,0x148),Read<int>(data,0x13c),station?Read<unsigned>(station,0x11c):0u,
    Read<int>(Read<void*>(planet,0xd0),0x30));
  }
  if(!last||frame==13000||frame==13499||frame==13500||frame==13501||frame>=13530){
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
   std::fprintf(stderr,"Fork day eleven: branch=%s frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
     branch,frame,Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),Read<unsigned>(mode,0x370),
     Read<float>(player,0x70),leaf::Sum_Production_Income_UD(mode,player,0));
   if(frame==13000||frame==13501){
    Trace_Assault_Galaxy(mode,frame==13000?(live?"mid_live":"mid_reload"):(live?"paid_live":"paid_reload"));
    engine::graphics::Request_Development_Stage_Capture();
   }
   std::fflush(stderr);
  }
  last=frame;
  if(frame<13530)return;
  if(Read<unsigned>(mode,0x370)!=11||Read<unsigned>(mode,0x368)!=13500)
   throw std::runtime_error("Missing day eleven income rollover");
  if(live){
   check_postbattle("uninterrupted",false);
   std::fprintf(stderr,"Fork relief uninterrupted: frame=%u update=%u\n",frame,updates);
   std::fflush(stderr);key(VK_ESCAPE);stage=11;return;
  }
 }
 if(income_slot&&!relief_slot&&(stage==7||stage==29||stage==42)){
  if(updates>resumed+2200)throw std::runtime_error("Day ten campaign stopped advancing");
  if(Handle_Production_Defense(updates,renders))return;
  auto* mode=mode_now();
  auto* registry=Read<void*>(mode,0x18);
  const auto frame=Read<unsigned>(mode,0x10);
  auto site=[&](unsigned id){
   auto* planet=collision::Find_Object_By_Id(registry,id);
   if(!planet||!Read<void*>(planet,0xb8)||!Read<void*>(planet,0xd0))
    throw std::runtime_error("Missing day ten production planet");
   return planet;
  };
  if(stage==42){
   static Fleet_Drag_Probe trip;
   static unsigned last=0;
   if(updates==last||renders<=at_render+3)return;
   last=updates;
   // The tag-zero button commands every fleet in that slot, including
   // newly completed ships. Track the complete selection before mouse down.
   static std::vector<unsigned> ships;
   if(!trip.attempted){
    auto* fleet=collision::Find_Object_By_Id(registry,65);
    auto* data=fleet?Read<void*>(fleet,0xc0):nullptr;
    if(!data||Read<int>(data,0x48)!=0)throw std::runtime_error("Missing day ten fleet group");
    auto* pack=Read<void*>(site(27),0xb8);
    for(int i=0;i<Read<int>(pack,0xd0);++i){
     auto* group=Read<void**>(pack,0xc8)[i];
     auto* manifest=Read<void*>(group,0xc0);
     if(!manifest||Read<int>(manifest,0x48)!=0)continue;
     for(int j=0;j<Read<int>(manifest,0x18);++j){
      auto* unit=Read<void**>(manifest,0x10)[j];
      if(!unit||Read<void*>(unit,0x2b0)!=group||Read<int>(unit,0x58)!=0)
       throw std::runtime_error("Broken day ten fleet membership");
      ships.push_back(Read<unsigned>(unit,0x50));
      std::fprintf(stderr,"Fork income passenger: fleet=%u member=%u\n",Read<unsigned>(group,0x50),ships.back());
     }
    }
    std::sort(ships.begin(),ships.end());
    for(unsigned id:{80u,272u,651u,653u})if(!std::binary_search(ships.begin(),ships.end(),id))
     throw std::runtime_error("Missing retreat survivor from Vergesso group");
   }
   Run_Fleet_Drag(updates,trip,&ships,5,65,true);
   if(trip.attempted&&!trip.stage&&!trip.queued)throw std::runtime_error("No available Vergesso relief route");
   if(!trip.arrived)return;
   Trace_Assault_Galaxy(mode,"returned");
   Observe_Shipyard(site(27),"origin");
   Observe_Shipyard(site(5),"destination");
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork income travel complete: frame=%u update=%u\n",frame,updates);
   std::fflush(stderr);
   if(!relief_writer){stage=20;return;}
   if(!write_game||!load_game||relief_written||!postbattle_ids.empty()||ships.size()!=8)
    throw std::runtime_error("Expected a fresh Bespin arrival before saving");
   // Capture the dispatched group, both remaining fleets and the landing party.
   // Keep the destination last for the ordinary post-load map click.
   postbattle_ids=ships;
   postbattle_ids.insert(postbattle_ids.end(),{749u,84321u,295u,831u,832u,833u,41096u,27u,5u});
   relief_written=true;
   stage=0;observed_save_write=observed_save_load=-1;
   saved_units.clear();saved_frame=restored_frame=0;saved_credits=0;
   load_row=-1;resumed=0;at_render=renders;post_planet=0x3fffff;
   std::fprintf(stderr,"Fork relief save started: frame=%u units=%zu update=%u\n",frame,postbattle_ids.size(),updates);
   return;
  }
  // Compare uninterrupted and reloaded play at the same campaign frames,
  // regardless of how many render calls an options or battle dialog needs.
  const bool live=stage==7;
  static unsigned last_frame[2]{};
  auto& last=last_frame[live?0:1];
  if(last==frame)return;
  const auto due=Read<unsigned>(mode,0x36c);
  const bool paid=due>12150;
  std::fprintf(stderr,"Fork income step: branch=%s frame=%u random=%u next=%u\n",
    live?"live":"reload",frame,engine::simulation::Random_State(),*engine::modes::Manager_Field<unsigned,0x80>());
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  auto* yard=site(27);
  const auto count=Read<int>(Read<void*>(yard,0xd0),0x30);
  static bool income_delivered[2]{};
  auto& done=income_delivered[live?0:1];
  if(!count&&!done){
   Observe_Shipyard(yard,live?"delivery_live":"delivery_reload");
   engine::graphics::Request_Development_Stage_Capture();
   done=true;
  }
  if(frame==12051||frame==12053||frame==12054||frame==12060||frame==12090||frame==12149){
   auto* world=site(24);
   auto* pack=Read<void*>(world,0xb8);
   std::fprintf(stderr,"Fork Tatooine landing: branch=%s frame=%u owner=%d orbit=%d surface=%d queue=%d\n",
     live?"live":"reload",frame,Read<int>(world,0x58),Read<int>(pack,0xd0),Read<int>(pack,0xe8),Read<int>(registry,0x490));
   if(frame==12051||frame==12060)Trace_Assault_Galaxy(mode,live?(frame==12051?"approach":"aftermath"):(frame==12051?"second_approach":"second_aftermath"));
  }
  if(!last||frame==12149||frame==12150||frame==12151||frame>=12180){
   std::fprintf(stderr,"Fork day ten: branch=%s frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f queue=%d random=%u\n",
     live?"live":"reload",frame,Read<unsigned>(mode,0x368),due,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
     leaf::Sum_Production_Income_UD(mode,player,0),count,engine::simulation::Random_State());
   std::fflush(stderr);
  }
  last=frame;
  if(frame<12180)return;
  if(!paid||!done||count)throw std::runtime_error("Missing day ten income or squadron delivery");
  if(live){
   check_postbattle("uninterrupted",false);
   std::fprintf(stderr,"Fork income uninterrupted: frame=%u update=%u\n",frame,updates);
   std::fflush(stderr);key(VK_ESCAPE);stage=11;return;
  }
 }
 if(vergesso_slot&&!income_slot&&(stage==7||stage==29)){
  if(updates>resumed+1000)throw std::runtime_error("Vergesso campaign did not advance after the dialog");
  if(Handle_Production_Defense(updates,renders))return;
  if(stage==29&&Read<unsigned>(mode_now(),0x10)<restored_frame+200)return;
 }
 if(postbattle&&stage==29){
  // In this opt-in FoC arrival replay, let ordinary production and income run
  // before the existing player-input landing. Never adjust the simulation clock.
  static const bool myrkr_day=engine::development::Background()&&
      engine::development::Environment("EAW_FORK_MYRKR_DAY")=="1";
  if(myrkr_day&&!garrison_slot){
   if(Base_Title()||!Current().Windowed||!read_arrival||!save_garrison||!restore_existing||
      !write_game||!load_game||saved_units.size()!=23||saved_units.back().Id!=17||
      engine::development::Environment("EAW_FORK_ARRIVAL_LAND")!="77")
    throw std::runtime_error("Expected a restored FoC company at Myrkr");
   auto* mode=mode_now();
   if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||
      updates>resumed+900)throw std::runtime_error("Myrkr income observation stalled");
   auto* registry=Read<void*>(mode,0x18);
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
   const auto frame=Read<unsigned>(mode,0x10);
   const auto due=Read<unsigned>(mode,0x36c);
   static unsigned target=due,last=0;
   if(!registry||!player||target!=4050||frame>target+65)
    throw std::runtime_error("Unexpected day in Myrkr arrival");
   if(last!=frame){
    if(!last||frame+1==target||frame==target||frame==target+1||frame>=target+60){
     std::fprintf(stderr,"Fork Myrkr income: frame=%u previous=%u due=%u day=%u credits=%.2f update=%u\n",
      frame,Read<unsigned>(mode,0x368),due,Read<unsigned>(mode,0x370),Read<float>(player,0x70),updates);
     if(frame+1==target||frame==target+1)engine::graphics::Request_Development_Stage_Capture();
    }
    Trace_Myrkr_Queues(registry,frame,"queue");
    std::fflush(stderr);
    last=frame;
   }
   if(frame<target+60)return;
   myrkr_landing_frame=frame;
  }
  if((corellia_slot&&!flight_slot)||(final_drop&&home_count==2)||shore_slot||reunion_slot){
   // Observe the payment on either side of the restored galactic day.
   // The preview does not consume pending planetary income.
   static unsigned expected=0;
   static bool paid=false;
   auto* mode=mode_now();
   const auto frame=Read<unsigned>(mode,0x10);
   const auto due=Read<unsigned>(mode,0x36c);
   static bool observing_reunion=false;
   if(!expected||observing_reunion!=reunion_slot){
    expected=due;paid=false;observing_reunion=reunion_slot;
   }
   if(!paid&&(frame+1==expected||due!=expected)){
    static unsigned last=0;
    if(frame!=last){
     auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
     std::fprintf(stderr,"Fork %s income: frame=%u previous=%u due=%u day=%u credits=%.2f income=%.2f\n",
       final_drop?"home":shore_slot?"shore":reunion_slot?"reunion":"corellia",frame,Read<unsigned>(mode,0x368),due,Read<unsigned>(mode,0x370),Read<float>(player,0x70),
       leaf::Sum_Production_Income_UD(mode,player,0));
     std::fflush(stderr);last=frame;paid=due!=expected;
    }
   }
   // An automatic transfer skips the panel and saves earlier in the day.
   // Keep observing normal updates until the payment, with a finite bound.
   if((shore_slot||reunion_slot)&&!paid){
    if(updates>=resumed+(reunion_slot?1500u:400u))throw std::runtime_error("Campaign payment did not arrive after reload");
    return;
   }
  }
  if(updates<resumed+200)return;
  auto* bar=engine::ui::Peek_Command_Bar();
  auto* selected=bar?Read<void*>(bar,0x2150):nullptr;
  const auto frame=Read<unsigned>(mode_now(),0x10);
  if(!selected||Read<unsigned>(selected,0x50)!=post_planet||frame<restored_frame+180||
     !Current().Input_Enabled||*engine::modes::Manager_Field<int,0x2c>()||engine::ui::Has_Dialogs(gui))
   throw std::runtime_error("Reloaded map did not remain interactive");
  if(paid_slot&&!paid_reloaded)throw std::runtime_error("Paid trip incomplete after reload");
  check_postbattle("resumed",false);
  if(!crossing&&fresh_postbattle&&(engine::development::Environment("EAW_FORK_UTAPAU_EXTRACT")=="1"||
     !engine::development::Environment("EAW_FORK_INTIMIDATION").empty())&&
     engine::development::Environment("EAW_FORK_TRANSIT")=="paid")Probe_Fleet_Movement(updates,true);
  std::fprintf(stderr,"Fork postbattle reload complete: fresh=%u frame=%u planet=%u update=%u\n",unsigned(restore_existing),frame,post_planet,updates);
  std::fflush(stderr);
  // A fresh postbattle probe normally stops here. Hand off only after the
  // native load, roster, conflict queues and a real map click have passed.
  if(engine::development::Environment("EAW_FORK_POSTBATTLE_CONTINUE")=="1"){
   if(!engine::development::Background()||!Current().Windowed||Base_Title()||
      !fresh_postbattle||!restore_existing||write_game||postbattle_travel||crossing||
      engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
      engine::development::Environment("EAW_FORK_CAMPAIGN_END")!="1"||
      !engine::development::Environment("EAW_FORK_HEART_CHECKPOINT").empty()||
      saved_units.size()!=22||saved_units.back().Id!=3||saved_units.back().Owner!=6||
      leaf::Current_Pointer_Field_4C(players::Primary_Field<void>())!=1)
    throw std::runtime_error("Unexpected Bothawui postbattle continuation");
   std::fprintf(stderr,"Fork postbattle continuation: saved=%u frame=%u player=1 units=%zu update=%u\n",
     saved_frame,frame,saved_units.size(),updates);
   std::fflush(stderr);
   stage=20;
   captured_continuation=true;
   origin_post_verified=engine::development::Environment("EAW_FORK_ORIGIN_CHECKPOINT")=="write";
   return;
  }
  if(gunship_reader||slice_reader){stage=20;return;}
  if(return_slot){
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork return complete: fresh=%u frame=%u\n",unsigned(return_reader),frame);
   std::fflush(stderr);stage=20;return;
  }
  if(paid_slot){
   std::fprintf(stderr,"Fork paid journey complete: fresh=%u frame=%u\n",unsigned(restore_existing),frame);
   std::fflush(stderr);stage=20;return;
  }
  if(daysix_slot){
   std::fprintf(stderr,"Fork daysix reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_day),frame,updates);
   std::fflush(stderr);
   // Only the fresh reader gives a new order. Use the existing slot,
   // without combining or splitting the fleets through the unit panel.
   stage=read_day?31:20;return;
  }
  if(flight_slot){
   onward_fleet=saved_units[21].Id;
   std::fprintf(stderr,"Fork flight reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_flight),frame,updates);
   std::fflush(stderr);
   stage=settle?32:20;return;
  }
  if(corellia_slot){
   std::fprintf(stderr,"Fork corellia reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_corellia),frame,updates);
   std::fflush(stderr);
   if(!read_corellia){stage=20;return;}
   if(settle||save_flight)observe_piracy("origin");
  }else if(cruiser_slot){
   std::fprintf(stderr,"Fork cruiser reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_cruiser),frame,updates);
   std::fflush(stderr);
   if(!read_cruiser){stage=20;return;}
   engine::graphics::Request_Development_Stage_Capture();
  }else if(shipyard_slot){
   std::fprintf(stderr,"Fork shipyard reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_shipyard),frame,updates);
   std::fflush(stderr);stage=20;recruits_restored=true;queue_check=Queue_Check::ShipyardReady;return;
  }else if(cancel_slot){
   std::fprintf(stderr,"Fork cancel reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_cancel),frame,updates);
   std::fflush(stderr);stage=20;recruits_restored=true;queue_check=Queue_Check::SingleReady;return;
  }else if(queue_slot){
   std::fprintf(stderr,"Fork queue reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_queue),frame,updates);
   std::fflush(stderr);stage=20;recruits_restored=true;queue_check=Queue_Check::Ready;return;
  }else if(recruit_slot){
   recruits_restored=read_recruits;
   std::fprintf(stderr,"Fork recruit reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_recruits),frame,updates);
   std::fflush(stderr);stage=20;return;
  }
  if(sale_slot){
   std::fprintf(stderr,"Fork sold reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_sale),frame,updates);
   std::fflush(stderr);sale_restored=read_sale;stage=20;return;
  }
  if(merged_slot){
   std::fprintf(stderr,"Fork merged reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_merged&&!home_written),frame,updates);
   std::fflush(stderr);
   if(!read_merged||home_written||read_reunion||(read_split&&!land_away&&!reunite)){stage=20;return;}
   if(home_board||reunite){
    ground_saved={0x46534731,solo?77u:96u,reunite?4u:5u,0};
    ground_records=Ground_Records(ground_saved.Root);
    if(ground_records.size()!=19)throw std::runtime_error("Incomplete infantry company before boarding");
    if(!home_depart)Verify_Ground_Save();
    garrison_companions.clear();
    garrison_losses.clear();
    auto* registry=Read<void*>(mode_now(),0x18);
    for(const auto& saved:saved_units){
     if(saved.Owner==-1){garrison_losses.push_back(saved.Id);continue;}
     if(saved.Planet!=ground_saved.Planet||saved.Id==ground_saved.Root)continue;
     auto* unit=collision::Find_Object_By_Id(registry,saved.Id);
     auto* parent=unit?Read<void*>(unit,0x2b0):nullptr;
     if(parent&&Read<unsigned char>(parent,0x336)!=0xff)garrison_companions.push_back(saved.Id);
    }
    if(garrison_companions.size()!=(solo?0u:6u))throw std::runtime_error("Unexpected escort fleet before boarding or travel");
    ground_load_complete=true;
    stage=20;return;
   }
  }
  if(garrison_slot){
   std::fprintf(stderr,"Fork garrison reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_garrison),frame,updates);
   std::fflush(stderr);
   if(corvette){
    if(post_planet!=5||!save_arrival)throw std::runtime_error("Expected Bespin garrison selected");
    stage=31;return;
   }
   if(read_garrison){
    if(Occupied_Boarding()&&inspect_surface){
     auto* registry=Read<void*>(mode_now(),0x18);
     Observe_Garrison_Escort(registry,collision::Find_Object_By_Id(registry,ground_saved.Planet));
    }else if(Occupied_Boarding()){
     auto* registry=Read<void*>(mode_now(),0x18);
     for(const auto& saved:saved_units){
      if(saved.Owner==-1||saved.Planet!=ground_saved.Planet)continue;
      auto* unit=collision::Find_Object_By_Id(registry,saved.Id);
      auto* parent=unit?Read<void*>(unit,0x2b0):nullptr;
      if(parent&&Read<unsigned char>(parent,0x336)!=0xff)garrison_companions.push_back(saved.Id);
     }
     if(garrison_companions.empty())throw std::runtime_error("Reboarding requires occupied orbit");
    }
    garrison_losses.clear();
    for(const auto& saved:saved_units)if(saved.Owner==-1)garrison_losses.push_back(saved.Id);
    ground_load_complete=true;
   }
   stage=20;return;
  }
  if(haven_slot){
   if(vergesso_slot){
    if(relief_slot){
     if(post_planet!=5)throw std::runtime_error("Relief reload did not select Bespin");
     engine::graphics::Request_Development_Stage_Capture();
     std::fprintf(stderr,"Fork relief reload complete: fresh=%u frame=%u update=%u\n",unsigned(relief_reader),frame,updates);
     std::fflush(stderr);stage=20;return;
    }
    if(post_planet!=27)throw std::runtime_error("Retreat reload did not select Vergesso");
    engine::graphics::Request_Development_Stage_Capture();
    if(income_slot){
     std::fprintf(stderr,"Fork income reload complete: fresh=%u frame=%u update=%u\n",unsigned(income_reader),frame,updates);
     std::fflush(stderr);stage=42;at_render=renders;return;
    }
    if(income_writer)queue_check=Queue_Check::RebelReady;
    std::fprintf(stderr,"Fork vergesso reload complete: fresh=%u frame=%u update=%u\n",unsigned(vergesso_reader),frame,updates);
    if(vergesso_reader&&engine::development::Environment("EAW_FORK_REPEAT_VERGESSO")=="1"){
     if(!repeated){repeat_pending=true;at_render=renders;return;}
     std::fprintf(stderr,"Fork vergesso repeat complete: frame=%u update=%u\n",frame,updates);
    }
    std::fflush(stderr);stage=20;return;
   }
   if(heart_reader){
    if(saved_units.size()!=3||post_planet!=saved_units.back().Id)
     throw std::runtime_error("Hero reload selected the wrong planet");
    if(hero_action=="sortie"){
     auto* mode=mode_now();
     const auto ids=Returned_Hero_Roster(Read<void*>(mode,0x18));
     if(ids!=std::vector<unsigned>{saved_units[0].Id,saved_units[1].Id,post_planet})
      throw std::runtime_error("Returned ship changed fleet before departure");
     Trace_Assault_Galaxy(mode,"hero_origin");
     sortie_ship=ids[0];sortie_fleet=ids[1];patrol_overview=true;
     stage=40;return;
    }
    stage=20;return;
   }
   if(post_planet!=24)throw std::runtime_error("Haven reload did not select Tatooine");
   if(outpost_slot){
    if(outpost_reader)queue_check=station_run=="buy"?Queue_Check::RebelReady:Queue_Check::StationPanel;
    std::fprintf(stderr,"Fork outpost reload complete: fresh=%u frame=%u update=%u\n",unsigned(outpost_reader),frame,updates);
    std::fflush(stderr);stage=20;return;
   }
   if(haven_reader)queue_check=reconstruct?Queue_Check::RebelReady:Queue_Check::StationPanel;
   std::fprintf(stderr,"Fork haven reload complete: fresh=%u frame=%u update=%u\n",unsigned(haven_reader),frame,updates);
   std::fflush(stderr);stage=20;return;
  }
  if(refuge_slot){
   if(post_planet!=24)throw std::runtime_error("Missing Tatooine after siege restart");
   std::fprintf(stderr,"Fork refuge reload complete: fresh=%u frame=%u update=%u\n",unsigned(refuge_reader),frame,updates);
   std::fflush(stderr);
   if(Replace_Byss_Wing()){
    stage=Return_To_Byss()?41:20;queue_check=Queue_Check::RebelReady;return;
   }
   // Fleet 295 is already assembled. Use its own Tatooine orbital slot.
   if(Return_To_Byss()){
    patrol_overview=true;
    stage=40;
   }else stage=20;
   return;
  }
  if(byss_slot){
   if(post_planet!=24)throw std::runtime_error("Missing Tatooine after Byss withdrawal");
   std::fprintf(stderr,"Fork Byss reload complete: fresh=%u frame=%u update=%u\n",unsigned(byss_reader),frame,updates);
   std::fflush(stderr);stage=20;return;
  }
  if(patrol_slot){
   if(post_planet!=13)throw std::runtime_error("Hoth was not selected after arrival");
   std::fprintf(stderr,"Fork patrol reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_patrol),frame,updates);
   std::fflush(stderr);stage=read_patrol&&sortie_reader?40:20;return;
  }
  if(frigate_slot){
   std::fprintf(stderr,"Fork frigate reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_frigate),frame,updates);
   std::fflush(stderr);stage=patrol?31:39;return;
  }
  if(station_slot||upgrade_slot){
   std::fprintf(stderr,"Fork %s reload complete: fresh=%u frame=%u update=%u\n",
     station_slot?"station":"upgrade",unsigned(restore_existing),frame,updates);
   std::fflush(stderr);
   if(station_slot){queue_check=Queue_Check::StationPanel;stage=37;}
   else stage=35;
   return;
  }
  if(wing_slot){
   if(buy_upgrade)queue_check=Queue_Check::RebelReady;
   std::fprintf(stderr,"Fork wing reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_wing),frame,updates);
   std::fflush(stderr);stage=20;return;
  }
  if(rebel_slot){
   std::fprintf(stderr,"Fork order reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_rebel),frame,updates);
   std::fflush(stderr);stage=35;return;
  }
  if(hoth_slot){
   if(order_rebel)queue_check=Queue_Check::RebelReady;
   std::fprintf(stderr,"Fork hoth reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_hoth),frame,updates);
   std::fflush(stderr);stage=20;return;
  }
  if(arrival_slot){
   std::fprintf(stderr,"Fork arrival reload complete: fresh=%u frame=%u update=%u\n",unsigned(read_arrival),frame,updates);
   std::fflush(stderr);
  }
  if(read_arrival||read_merged){
   const auto request=engine::development::Environment("EAW_FORK_ARRIVAL_LAND");
   if(!request.empty()){
    const auto id=static_cast<unsigned>(std::stoul(request));
    const auto planet=saved_units.back().Id;
    if(planet!=post_planet||std::none_of(saved_units.begin(),saved_units.end(),
        [&](const Saved_Unit& u){return u.Id==id&&u.Planet==planet;}))
     throw std::runtime_error("Restored landing site or transport not selected");
    auto company=Ground_Records(id);
    if(company.size()<2)throw std::runtime_error("Restored transport has no passengers");
    if(save_landing){
     // Opening the panel can consolidate separate orbital groups. Retain
     // their original IDs, including groups that may subsequently retire.
     auto* site=collision::Find_Object_By_Id(Read<void*>(mode_now(),0x18),planet);
     auto* data=site?Read<void*>(site,0xb8):nullptr;
     if(!data)throw std::runtime_error("Missing landing inventory");
     for(unsigned offset:{0xc8u,0xe0u}){
      auto** roots=Read<void**>(data,offset);
      const auto count=Read<int>(data,offset+8);
      if(count<0||count>127||(count&&!roots))throw std::runtime_error("Invalid landing inventory");
      for(int i=0;i<count;++i){
       if(!roots[i]||Read<void*>(roots[i],0x2b0)!=site)throw std::runtime_error("Invalid landing root");
       for(const auto& row:Ground_Records(Read<unsigned>(roots[i],0x50)))landing_inventory.push_back(row.Id);
      }
     }
    }else if(read_merged){
     auto* registry=Read<void*>(mode_now(),0x18);
     auto* fleet=collision::Find_Object_By_Id(registry,saved_units[saved_units.size()-2].Id);
     auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
     auto** members=contents?Read<void**>(contents,0x10):nullptr;
     const int count=contents?Read<int>(contents,0x18):0;
     if(final_drop||land_away){
      if(!save_home||home_count!=2||id!=77||company.size()!=19||!members||count!=1||
         members[0]!=collision::Find_Object_By_Id(registry,id))
       throw std::runtime_error("Final landing requires a single intact infantry company");
      last_company_fleet=saved_units[saved_units.size()-2].Id;
     }else if(!members||count<2||count>127)throw std::runtime_error("Missing merged landing group");
     for(int i=0;i<count;++i){
      if(!members[i]||Read<void*>(members[i],0x2b0)!=fleet)throw std::runtime_error("Wrong merged landing group");
      auto cargo=Ground_Records(Read<unsigned>(members[i],0x50));
      merged_cargo.insert(merged_cargo.end(),cargo.begin(),cargo.end());
     }
    }
    arrival_landing={id,planet,updates,std::move(company)};
    std::fprintf(stderr,"Fork arrival landing requested: transport=%u planet=%u records=%llu update=%u\n",
      id,planet,static_cast<unsigned long long>(arrival_landing.Company.size()),updates);
    std::fflush(stderr);
   }
  }
  if(hoth_panel){
   if(post_planet!=13)throw std::runtime_error("Expected Hoth after arrival");
   stage=31;return;
  }
  if(escort_slot&&!escort_leg){
   std::fprintf(stderr,"Fork escort reload complete: fresh=%u frame=%u planet=%u update=%u\n",
     unsigned(escort_reader),frame,post_planet,updates);
   std::fflush(stderr);stage=20;return;
  }
  if(Evacuation_Tartan_Requested()){
   const unsigned orbit=read_arrival?4u:5u;
   auto* registry=Read<void*>(mode_now(),0x18);
   auto* fleet=collision::Find_Object_By_Id(registry,780);
   auto* site=collision::Find_Object_By_Id(registry,orbit);
   auto* data=Read<void*>(selected,0xb8);
   if(post_planet!=5||!data||!Read<void*>(selected,0xd0)||Read<int>(selected,0x58)!=1||
      Read<int>(data,0x13c)!=1||Read<unsigned>(data,0x148)!=3||
      leaf::Current_Pointer_Field_4C(players::Primary_Field<void>())!=1||
      !site||Read<int>(site,0x58)!=1||!fleet||Read<unsigned char>(fleet,0x336)==0xff||
      Read<int>(fleet,0x58)!=1||Read<void*>(fleet,0x2b0)!=site||::gameobject::Fleet_Target(nullptr,fleet))
    throw std::runtime_error("Missing Coruscant station or stationary evacuation fleet");
   unsigned roots=0;
   for(unsigned id=77;id<=143;++id){
    const auto it=std::find_if(saved_units.begin(),saved_units.end(),[&](const Saved_Unit& u){return u.Id==id;});
    if(it==saved_units.end())throw std::runtime_error("Missing evacuation record");
    if(it->Owner==-1)continue;
    if(it->Owner!=1||it->Planet!=orbit)throw std::runtime_error("Changed evacuation owner or location");
    if(it->Type!=2381035564u)continue;
    auto* ship=collision::Find_Object_By_Id(registry,id);
    if(!ship||Read<void*>(ship,0x2b0)!=fleet)throw std::runtime_error("Evacuated carrier left fleet");
    ++roots;
   }
   if(!roots||roots>5||Read<int>(data,0xd0)!=(read_arrival?0:1))
    throw std::runtime_error("Unexpected evacuation orbit");
   Observe_Shipyard(selected,"evac_before");
   std::fprintf(stderr,"Fork evacuation escort armed: orbit=%u roots=%u frame=%u update=%u\n",orbit,roots,frame,updates);
   std::fflush(stderr);evacuation_order=true;stage=20;return;
  }
  if(!onward||arrival_slot){stage=20;return;}
  stage=31;
 }
 if(frigate_slot&&stage==39){
  if(!Probe_Unit_Transfer(updates,5,0,{},true,nullptr,false,true))return;
  Observe_Shipyard(collision::Find_Object_By_Id(Read<void*>(mode_now(),0x18),5),"overview");
  std::fprintf(stderr,"Fork frigate overview complete: fresh=%u frame=%u update=%u\n",
     unsigned(read_frigate),Read<unsigned>(mode_now(),0x10),updates);
  std::fflush(stderr);stage=20;return;
 }
 if(refuge_reader&&stage==41){
  if(queue_check!=Queue_Check::Save||Handle_Production_Defense(updates,renders))return;
  if(!Probe_Unit_Transfer(updates,24,0,{},true,nullptr,false,true))return;
  static bool merged=false;
  if(!merged)Probe_Fleet_Merge(updates,&merged);
  if(!merged)return;
  auto* home=collision::Find_Object_By_Id(Read<void*>(mode_now(),0x18),24);
  if(!home)throw std::runtime_error("Missing Tatooine after production");
  Observe_Shipyard(home,"merged");
  patrol_overview=true;stage=40;return;
 }
 if(postbattle&&stage==40){
  if(!patrol_overview)Probe_Patrol_Route(updates,renders);
  return;
 }
 if(postbattle&&stage==31){
  auto* bar=engine::ui::Peek_Command_Bar();
  if(!bar)throw std::runtime_error("Missing command bar for restored journey");
  if(hoth_panel){
   if(!Probe_Unit_Transfer(updates,post_planet,295,{651},true,nullptr,true))return;
   onward_transport=651;
  }
  if(patrol){
   if(saved_units.size()!=134||saved_units.back().Id!=5||saved_units[132].Type!=158889090u)
    throw std::runtime_error("Expected the saved Bespin frigate");
   onward_transport=saved_units[132].Id;
   if(!Probe_Unit_Transfer(updates,5,65,{onward_transport},true,nullptr,false,true))return;
  }
  if(corvette&&!Probe_Unit_Transfer(updates,post_planet,65,{80,651},true,&onward_transport))return;
  if(read_cruiser&&!read_corellia&&!Probe_Unit_Transfer(updates,post_planet,saved_units[0].Id,{saved_units[1].Id},true))return;
  auto* registry=Read<void*>(mode_now(),0x18);
  const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
  void* fleet=nullptr;
  for(const auto& saved:saved_units){
   // A land withdrawal snapshot also covers the invaded planet, reserves
   // and individual passengers. Only the returning craft selects the fleet.
   if(read_cruiser&&saved.Id!=saved_units[1].Id)continue;
   if(onward_transport!=0x3fffff&&saved.Id!=onward_transport)continue;
   if(saved.Owner==-1)continue;
   auto* unit=collision::Find_Object_By_Id(registry,saved.Id);
   auto* parent=unit?Read<void*>(unit,0x2b0):nullptr;
   if(saved.Owner!=owner||!parent||(fleet&&fleet!=parent)||Read<unsigned char>(parent,0x336)==0xff)
    throw std::runtime_error("Postbattle survivors no longer share one local fleet");
   fleet=parent;onward_from=saved.Planet;
  }
  auto* origin=fleet?Read<void*>(fleet,0x2b0):nullptr;
  if(!origin||Read<unsigned>(origin,0x50)!=onward_from||Read<int>(fleet,0x58)!=owner||::gameobject::Fleet_Target(nullptr,fleet))
   throw std::runtime_error("Postbattle survivors are not stationary in orbit");
  onward_fleet=Read<unsigned>(fleet,0x50);
  // Transports and other noncombatants can accompany the tracked survivors.
  // Use the complete restored fleet, then verify each original survivor again.
  auto collect_fleet=[&](void* group){
   if(!group||Read<int>(group,0x58)!=owner||Read<unsigned char>(group,0x336)==0xff||
      Read<void*>(group,0x2b0)!=origin||::gameobject::Fleet_Target(nullptr,group))return;
   auto* contents=Read<void*>(group,0xc0);
   const int count=contents?Read<int>(contents,0x18):0;
   if(count<1||count>4096||!Read<void**>(contents,0x10))throw std::runtime_error("Invalid postbattle fleet contents");
   for(int i=0;i<count;++i){
    auto* unit=Read<void**>(contents,0x10)[i];
    if(!unit||Read<void*>(unit,0x2b0)!=group)throw std::runtime_error("Postbattle fleet member has different parent");
    post_expected.push_back(Read<unsigned>(unit,0x50));
    if(onward_transport!=0x3fffff)
     std::fprintf(stderr,"Fork onward orbital unit: id=%u fleet=%u\n",post_expected.back(),Read<unsigned>(group,0x50));
   }
  };
  bool combined=false;
  if(onward_transport!=0x3fffff){
   // Slot zero is a single UI gesture even when withdrawal created a
   // separate fleet. Snapshot that slot independently of the later drag.
   Object_List group{};
   engine::modes::Install_Vector_Table(&group,engine::modes::Vector_Kind::Object_Pointers);
   auto release=[&](){
    if(!group.Data)return;
    if(group.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,group.Data);
    else game_stl::Game_Delete(group.Data,0);
   };
   try{
    leaf::Collect_Objects_By_Tag_BU(nullptr,origin,0,&group);
    for(int i=0;i<group.Count;++i)if(group.Data[i]==fleet)combined=true;
    if(combined)for(int i=0;i<group.Count;++i)collect_fleet(group.Data[i]);
   }catch(...){release();throw;}
   release();
  }
  if(!combined)collect_fleet(fleet);
  if(hoth_panel&&(onward_fleet!=271||post_expected.size()!=2||
      std::count(post_expected.begin(),post_expected.end(),272u)!=1))
   throw std::runtime_error("Missing Hoth escort");
  if((corvette||patrol)&&post_expected!=std::vector<unsigned>{onward_transport})
   throw std::runtime_error("Split ship is not alone");
  if(read_cruiser&&post_expected!=std::vector<unsigned>{saved_units[1].Id})
   throw std::runtime_error("Restored cruiser is not in its own fleet");
  std::sort(post_expected.begin(),post_expected.end());
  if(post_expected.empty()||std::adjacent_find(post_expected.begin(),post_expected.end())!=post_expected.end()||
     (onward_transport!=0x3fffff&&!std::binary_search(post_expected.begin(),post_expected.end(),onward_transport)))
   throw std::runtime_error("Invalid postbattle orbital group");
  if(escort_leg&&(post_planet!=5||onward_from!=5||onward_fleet!=780||owner!=1||
     post_expected!=std::vector<unsigned>{77,96,115,134,139,saved_units[75].Id}))
   throw std::runtime_error("Expected the complete evacuation convoy");
  const auto count=static_cast<int>(post_expected.size());
  auto* graph=engine::modes::Peek_Galactic_Pathfinder();
  if(!graph)throw std::runtime_error("No postbattle galaxy map");
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  auto* rows=Read<Planet_Record*>(bar,0xde0);
  float best=std::numeric_limits<float>::max();
  for(int i=0;i<Read<int>(bar,0xde8);++i){
   auto* planet=rows[i].Object;
   if(!planet||planet==origin||Read<int>(planet,0x58)!=owner)continue;
   if(escort_leg&&Read<unsigned>(planet,0x50)!=4)continue;
   if(hoth_panel&&Read<unsigned>(planet,0x50)!=5)continue;
   if(patrol&&Read<unsigned>(planet,0x50)!=13)continue;
   if(read_cruiser&&Read<unsigned>(planet,0x50)!=(read_corellia&&!read_day?5u:4u))continue;
   const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));
   Search_Request request{player,origin,planet,{1,1,1,1,1,1},{}};
   request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;
   request.Flags[1]=request.Flags[2]=gate;
   game_stl::Vector<void*> path{};
   const bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()==2&&
    path.First[0]==origin&&path.First[1]==planet&&engine::modes::Validate_Galactic_Path(graph,&path);
   game_stl::Free_Storage(&path);
   if(!valid)continue;
   const float dx=Read<float>(origin,0x78)-Read<float>(planet,0x78);
   const float dy=Read<float>(origin,0x7c)-Read<float>(planet,0x7c);
   if(dx*dx+dy*dy<best){best=dx*dx+dy*dy;onward_to=Read<unsigned>(planet,0x50);}
  }
  std::fprintf(stderr,"Fork onward route: fleet=%u origin=%u destination=%u owner=%d roots=%d update=%u\n",
    onward_fleet,onward_from,onward_to,owner,count,updates);std::fflush(stderr);
  if(onward_to==0x3fffff)throw std::runtime_error("No adjacent owned planet for postbattle fleet");
  stage=26;post_started=updates;at_render=renders;return;
 }
 if(jump_restore && stage==17 && observed_save_load>=0){
  if(!observed_save_load || !mode_now())throw std::runtime_error("Jump save did not load");
  const auto frame=Read<unsigned>(mode_now(),0x10);
  auto* registry=Read<void*>(mode_now(),0x18);
  const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
  constexpr unsigned piett=0x9e58a04b;
  char key_name[32]{};
  engine::hyper_jump::Hero_Flag(key_name,owner,piett);
  auto& flags=::story::Get();
  int pending=-1;
  for(auto* node=flags.Head->Next;node!=flags.Head;node=node->Next)
   if(!std::memcmp(node->Value,key_name,32))std::memcpy(&pending,node->Value+32,4);
  GameObjectClass* hero=nullptr;
  GameObjectClass* target=nullptr;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=static_cast<GameObjectClass*>(leaf::Cached_List_Element_At_Entry(registry,i));
   if(!unit || !unit->Type || (unit->Flags3A0&2))continue;
   if(Read<unsigned>(unit->Type,0x11c)==piett){
    if(hero)throw std::runtime_error("Duplicate hero after load");
    hero=unit;
   }
   if(unit->PlanetaryData && !std::strcmp(reinterpret_cast<game_stl::String*>(static_cast<char*>(unit->Type)+0xf8)->c_str(),"BOTHAWUI"))
    target=unit;
  }
  if(!target)throw std::runtime_error("Missing conquest target in jump save");
  if(!restored_frame){
   if(pending!=1 || hero || target->OwnerIndex==owner)throw std::runtime_error("Missing pending hero before conquest");
   restored_frame=frame;
   std::fprintf(stderr,"Fork jump restored pending hero owner=%d frame=%u\n",owner,frame);
  }
  if(hero){
   if(hero->OwnerIndex!=owner || target->OwnerIndex!=owner || pending!=0 ||
      planet_of(hero)!=unsigned(target->Unknown50) || frame<=restored_frame)
    throw std::runtime_error("Hero returned before conquest or to wrong owner");
   std::fprintf(stderr,"Fork jump restored hero returned planet=BOTHAWUI owner=%d frame=%u\n",owner,frame);
   std::fflush(stderr);stage=20;
  }else if(frame>restored_frame+1600)throw std::runtime_error("Pending hero did not return after load");
  return;
 }
 if(stage!=7&&stage!=25&&stage!=26&&stage!=27&&stage!=28&&stage&&renders>at_render+300){std::fprintf(stderr,"Fork load timeout state: active=%u id=%d confirmation=%u deferred=%u deferred_id=%d deferred_ready=%u\n",unsigned(engine::saves::Load_Dialog().Active),engine::saves::Load_Dialog().Dialog,unsigned(engine::saves::Load_Dialog().Confirmation),unsigned(engine::ui::Deferred_Dialog().Active),engine::ui::Deferred_Dialog().Id,unsigned(engine::ui::Deferred_Dialog_Ready()));auto* options=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Ingame_Options().Dialog));std::fprintf(stderr,"Fork save dialog timeout: stage=%u save_active=%u save_id=%d options_id=%d options_active=%u options_present=%u fade=%.3f enabled=%u dialogs=%llu\n",stage,unsigned(engine::saves::Save_Dialog().Active),engine::saves::Save_Dialog().Dialog,engine::ui::Ingame_Options().Dialog,unsigned(engine::ui::Dialog_Input_Activity().Game_Options),unsigned(options!=nullptr),options?options->Fade:-1.f,options?unsigned(options->Enabled):0,Read<unsigned long long>(gui,0x98));std::fflush(stderr);throw std::runtime_error("Save dialog UI did not complete its next transition");}
 if(stage==0&&!continuation_saving&&(!tactical_cycle||tactical_restore)&&restore_existing&&(!construction_cycle||construction_reader)&&(!orbit_cycle||orbit_restore)&&!frontier_cycle&&!battle_cycle&&(!land_cycle||land_restore)&&(!victory_cycle||victory_restore)){
  if((!base_reader&&!map_reader&&updates<1250)||engine::ui::Has_Dialogs(gui))return;
  // The jump fixture lost every ship, so it has no surviving movement snapshot.
  // Use the ordinary Load dialog and verify the pending hero in the restored world.
  if(jump_restore && load_game && !write_game){key(VK_ESCAPE);stage=11;return;}
  // This slot contains an ability in progress, with no movement expectation.
  if(land_clock||defend_reader){key(VK_ESCAPE);stage=11;at_render=renders;return;}
  if(battle_restore)Read_Battle_Outcome();
  const auto path=engine::development::Current().Root/"save-probe-state.bin";FILE* raw=nullptr;
  if(_wfopen_s(&raw,path.c_str(),L"rb")||!raw)throw std::runtime_error("Imported save snapshot is unavailable");
  std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);Snapshot_Header header{};
  if(std::fread(&header,sizeof header,1,file.get())!=1||header.Magic!=0x46534e31||
     (Land_Checkpoint()&&tactical_restore?(Utapau_Checkpoint()?header.Count!=1:(header.Count<2||header.Count>1024)):postbattle?(refuge_reader?header.Count!=std::size(refuge_ids):byss_reader?header.Count!=138:read_patrol?header.Count!=135:read_frigate?(header.Count!=133&&header.Count!=134):read_wing?header.Count!=132:header.Count==0||header.Count>127):header.Count!=(base_reader&&tactical_restore?source_count:mixed_reader&&tactical_restore?3u:((aura&&siege_reader)||turbo_reader)&&tactical_restore?1u:Transport_Checkpoint_Enabled()&&tactical_restore?67u:(flagship||siege_reader)&&tactical_restore?8u:battle_restore?battle_survivors.size():Campaign_Ship_Count(conquest_cycle||tactical_restore,frontier_restore))))throw std::runtime_error("Invalid imported save snapshot header");
  static_assert(sizeof(Saved_Unit)==16);saved_units.resize(header.Count);unsigned char extra=0;
  if(std::fread(saved_units.data(),sizeof(Saved_Unit),header.Count,file.get())!=header.Count||std::fread(&extra,1,1,file.get())!=0||std::ferror(file.get()))throw std::runtime_error("Invalid imported save snapshot records");
  if(battle_restore){std::vector<unsigned> ids;for(auto unit:saved_units)ids.push_back(unit.Id);std::sort(ids.begin(),ids.end());auto expected_survivors=battle_survivors;std::sort(expected_survivors.begin(),expected_survivors.end());if(ids!=expected_survivors)throw std::runtime_error("Battle ship snapshot differs from actual survivors");}
  saved_frame=header.Frame;saved_credits=header.Credits;
  if(tactical_restore){
   const auto expected=engine::development::Current().Root/"tactical-expected.bin";
   FILE* input=nullptr;
   if(_wfopen_s(&input,expected.c_str(),L"rb")||!input)throw std::runtime_error("Missing tactical save observations");
   std::unique_ptr<FILE,decltype(&std::fclose)> source(input,std::fclose);
   if(std::fread(&battle,sizeof battle,1,input)!=1||std::fgetc(input)!=EOF||std::ferror(input))
    throw std::runtime_error("Invalid tactical save observations");
   if(base_reader||engine::development::Environment("EAW_FORK_TACTICAL_FLIGHT")=="1")flight_load.Id=battle.Id;
   std::fprintf(stderr,"Fork imported save snapshot: tactical_frame=%u id=%u planet=%u ships=%u\n",
       battle.Frame,battle.Id,battle.Planet,header.Count);
   key(VK_ESCAPE);stage=11;return;
  }
  if(land_restore)Read_Land_Outcome(saved_frame);
  if(construction_reader)Captured_Building_File(false,saved_frame);
  if((ground_save&&!land_restore)||read_garrison)Ground_Snapshot_File(false);
  if(frontier_restore)Frontier_Snapshot_File(false);
  if(std::abs(static_cast<long long>(Read<unsigned>(mode_now(),0x10))-saved_frame)<100)return;
  std::fprintf(stderr,"Fork imported save snapshot: saved_frame=%u live_frame=%u credits=%.2f units=%llu\n",saved_frame,Read<unsigned>(mode_now(),0x10),saved_credits,static_cast<unsigned long long>(saved_units.size()));std::fflush(stderr);
  if(Save_Pathfinder_Requested())Check_Cross_Pathfinder_Return(Read<void*>(mode_now(),0x18),Initial_Fleet_Drag().target_id,updates,"control");
  if(Split_Save_Requested()){stage=7;return;}
  key(VK_ESCAPE);stage=11;return;
 }
#include "campaign_overwrite_probe.inl"
 if(stage==0){if(engine::ui::Has_Dialogs(gui))return;key(VK_ESCAPE);stage=1;return;}
 if(stage==1&&ready(engine::ui::Ingame_Options().Dialog)){
  auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Ingame_Options().Dialog));game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_SAVE_GAME",13);
  auto* g=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);
  if(!g||!g->Active||!g->Enabled)throw std::runtime_error("Actual options Save Game control is unavailable");
  RECT client{};GetClientRect(Current().Window,&client);const auto x=(dialog->X+g->Geometry[0]+g->Geometry[2]*.5f)*client.right,y=(dialog->Y+g->Geometry[1]+g->Geometry[3]*.5f)*client.bottom;
  point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=2;at_render=renders;std::fprintf(stderr,"Fork save dialog approach: x=%.1f y=%.1f update=%u\n",x,y,updates);std::fflush(stderr);return;
 }
 if(stage==2&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=3;at_render=renders;return;}
 if(stage==3&&engine::saves::Save_Dialog().Active&&ready(engine::saves::Save_Dialog().Dialog)){
  game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_SAVE_GAME_LIST",18);const auto count=engine::ui::Named_Listbox_Row_Count(gui,engine::saves::Save_Dialog().Dialog,&name);game_stl::Tidy(&name);
  if(count<1||engine::saves::Save_Dialog().New_Slot<0)throw std::runtime_error("Save dialog has no real empty-slot list row");
  std::fprintf(stderr,"Fork save dialog opened: dialog=%d rows=%u new_slot=%d update=%u render=%u\n",engine::saves::Save_Dialog().Dialog,count,engine::saves::Save_Dialog().New_Slot,updates,renders);std::fflush(stderr);
  if(write_game){
   const wchar_t* title=save_title;
   for(auto* ch=title;*ch;++ch)SendMessageA(Current().Window,WM_CHAR,*ch,1);
   game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_SAVE_GAME_NAME_EDIT",23);game_stl::WString edited{};edited.Capacity=7;
   leaf::Get_Gadget_Wide_Name_TY(gui,engine::saves::Save_Dialog().Dialog,reinterpret_cast<const std::string*>(&name),&edited);game_stl::Tidy(&name);
   const bool typed=edited.Size==std::wcslen(title)&&std::wcscmp(edited.c_str(),title)==0;game_stl::Tidy(&edited);if(!typed)throw std::runtime_error("Window character input did not populate the actual save-name edit box");
   auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::saves::Save_Dialog().Dialog));game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_SAVE_GAME_BUTTON",20);auto* g=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);
   if(!g||!g->Active||!g->Enabled)throw std::runtime_error("Actual Save button is unavailable after typing");RECT client{};GetClientRect(Current().Window,&client);
   point=MAKELPARAM(static_cast<short>((dialog->X+g->Geometry[0]+g->Geometry[2]*.5f)*client.right),static_cast<short>((dialog->Y+g->Geometry[1]+g->Geometry[3]*.5f)*client.bottom));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=8;at_render=renders;std::fprintf(stderr,"Fork save name typed: name=%s update=%u\n",save_name,updates);std::fflush(stderr);return;
  }
  key(VK_ESCAPE);stage=4;return;
 }
 if(stage==8&&renders>at_render+1){
  if(tactical_cycle){
   auto* mode=mode_now();
   auto id=Tactical_Save_Unit();
   auto* unit=collision::Find_Object_By_Id(Read<void*>(mode,0x18),id);
   if(!unit||(Read<unsigned char>(unit,0x3a0)&2))throw std::runtime_error("Moved unit missing at tactical save");
   if(base_writer){
    auto** modes=*engine::modes::Manager_Field<void**,0x48>();
    if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||modes[1]!=tactical_campaign||
       (!scout_writer&&!Ion_Encounter()&&(Read<unsigned>(unit,0x54)!=base_encounter.Ship||!leaf::Is_Unit_Ability_Enabled_VU(unit,Base_Turbo()?9:29,1))))
     throw std::runtime_error("Expected active campaign ship over its campaign at save");
    auto* ship=collision::Find_Object_By_Id(Read<void*>(modes[1],0x18),base_encounter.Ship);
    if(!ship||(Read<unsigned char>(ship,0x3a0)&2)||planet_of(ship)!=tactical_target||
       Read<int>(ship,0x58)!=Read<int>(unit,0x58))throw std::runtime_error("Lost campaign ship at base checkpoint");
    saved_units={{base_encounter.Ship,Read<unsigned>(Read<void*>(ship,0x298),0x11c),tactical_target,Read<int>(ship,0x58)}};
    if(foc_ion){
     auto* galaxy=Read<void*>(modes[1],0x18);
     if(!Ion_Escort::Advance()||!ion_escort.Measured||ion_escort.Sources[0]!=base_encounter.Ship)
      throw std::runtime_error("FoC checkpoint requires the measured escort encounter");
     ion_escort.Verify(galaxy,Read<void*>(ship,0x2b0),nullptr,updates);
     for(int j=1;j<3;++j){
      const auto source=ion_escort.Sources[j];
      auto* member=collision::Find_Object_By_Id(galaxy,source);
      if(planet_of(member)!=tactical_target)throw std::runtime_error("FoC escort left battle planet");
      saved_units.push_back({source,Read<unsigned>(Read<void*>(member,0x298),0x11c),tactical_target,0});
     }
    }
    if(scout_writer){
     auto* galaxy=Read<void*>(modes[1],0x18);
     auto* support=collision::Find_Object_By_Id(galaxy,scout_escort.Support);
     auto* fleet=Read<void*>(ship,0x2b0);
     if(!Scout_Escort::Owned(galaxy,support)||!Scout_Escort::Owned(galaxy,fleet)||
        Read<unsigned>(fleet,0x50)!=scout_escort.Lead||Read<void*>(support,0x2b0)!=fleet||
        Read<int>(unit,0x58)!=1||Read<unsigned>(unit,0x54)!=0x3fffff||
        std::strcmp(Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(unit)),"TIE_SCOUT_SQUADRON")||
        !leaf::Has_Unit_Ability_VO(unit,28))
      throw std::runtime_error("Scout save changed fleet or team");
     saved_units.push_back({scout_escort.Support,Read<unsigned>(Read<void*>(support,0x298),0x11c),tactical_target,1});
     std::fprintf(stderr,"Fork scout checkpoint: frame=%u team=%u source=%u support=%u fleet=%u\n",
         Read<unsigned>(mode,0x10),id,base_encounter.Ship,scout_escort.Support,scout_escort.Lead);
    }else if(Ion_Encounter())Trace_Ion_Checkpoint(mode,unit,base_encounter.Ship,"saved");
    else std::fprintf(stderr,"Fork base checkpoint: source=%u actor=%u planet=%u active=1 frame=%u\n",
       base_encounter.Ship,id,tactical_target,Read<unsigned>(mode,0x10));
   }
   Observe_Tactical_Save_Order(unit);
   if(mixed_writer)Trace_Mixed_Clocks(mode,"saved");
   else if(turbo_writer)Trace_Turbo_Checkpoint(mode,unit,"saved");
   else if(aura)Trace_Aura_Checkpoint(mode,unit,false);
   else if(siege_slot)Trace_Byss_Station(unit,"saved",Read<unsigned>(mode,0x10));
   if(Transport_Checkpoint_Enabled())Trace_Transport_Checkpoint(mode,Read<int>(unit,0x58),false);
   if(Land_Checkpoint())Trace_Land_Checkpoint(unit,ground_reboard_result.Root,"saved");
   if(flagship){
    auto** modes=*engine::modes::Manager_Field<void**,0x48>();
    if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||!modes[1]||
       *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
     throw std::runtime_error("Flagship save requires space over campaign");
    Trace_Flagship_Checkpoint(Read<void*>(mode,0x18),Read<void*>(modes[1],0x18),Read<int>(unit,0x58),"saved");
   }
   saved_frame=Read<unsigned>(mode,0x10);
   std::fprintf(stderr,"Fork tactical snapshot: planet=%u frame=%u id=%u type=%u owner=%d x=%.6f y=%.6f z=%.6f\n",
       tactical_target,saved_frame,id,Read<unsigned>(Read<void*>(unit,0x298),0x11c),Read<int>(unit,0x58),
       Read<float>(unit,0x78),Read<float>(unit,0x7c),Read<float>(unit,0x80));
   std::fflush(stderr);
  }else{
  if(ground_save&&!land_cycle){if(battle_cycle)Verify_Ground_Save();else ground_saved={0x46534731,conquest_cycle?capture_result.Root:ground_result.Root,conquest_cycle?capture_result.Planet:ground_result.Planet,0};ground_records=Ground_Records(ground_saved.Root);if(ground_records.size()<2)throw std::runtime_error("Ground save requires an actual landed squad with contained members");Verify_Ground_Save();if(conquest_cycle)Verify_Captured_Owner();std::fprintf(stderr,"Fork ground save snapshot: root=%u planet=%u records=%llu\n",ground_saved.Root,ground_saved.Planet,static_cast<unsigned long long>(ground_records.size()));std::fflush(stderr);}
  if(postbattle){
   saved_frame=Read<unsigned>(mode_now(),0x10);
   auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
   saved_credits=Read<float>(player,0x70);
   saved_units.clear();
   for(auto id:postbattle_ids)saved_units.push_back({id,0,0,-1});
   check_postbattle("saved",true);
   myrkr_landing_frame=0;
   std::fprintf(stderr,"Fork save state snapshot: mode_frame=%u credits=%.2f units=%llu\n",saved_frame,saved_credits,static_cast<unsigned long long>(saved_units.size()));
   std::fflush(stderr);
  }else if(continuation_saving&&transit_writer){
   auto* mode=mode_now();
   auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
   const auto sample=Origin_Transit::Observe(mode,saved_units,post_drag.origin_id);
   if(sample.docked||sample.target!=campaign_return||sample.frame<=restored_frame||!player||
      sample.fleet!=origin_journey.first.fleet||sample.type!=origin_journey.first.type||sample.frame<origin_journey.first.frame)
    throw std::runtime_error("Origin fleet did not retain its active order through Save");
   const auto route=continuation_route(Read<void*>(mode,0x18),sample.home,sample.target);
   if(route!=engine::development::Environment("EAW_FORK_CAMPAIGN_CONTROL"))
    throw std::runtime_error("Origin control changed before Save");
   saved_frame=sample.frame;
   saved_credits=Read<float>(player,0x70);
   for(auto& ship:saved_units){
    auto* unit=collision::Find_Object_By_Id(Read<void*>(mode,0x18),ship.Id);
    ship.Planet=planet_of(unit);
    if(ship.Planet!=0x3fffff)throw std::runtime_error("Origin fleet member still attached during Save");
   }
   origin_journey.first=sample;
   std::fprintf(stderr,"Fork transit control: phase=saved route=%s\n",route.c_str());
   std::fprintf(stderr,"Fork save state snapshot: mode_frame=%u credits=%.2f units=6\n",saved_frame,saved_credits);
   sample.Report("saved");
  }else if(continuation_saving){
   // Re-resolve every durable ID at the actual Save click. The original
   // snapshot stays on disk and no borrowed object survives the dialog.
   auto* mode=mode_now();
   auto* registry=mode?Read<void*>(mode,0x18):nullptr;
   auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
   if(!player||!registry||saved_units.size()!=post_expected.size()||saved_units.empty())
    throw std::runtime_error("Missing continuation cohort");
   saved_frame=Read<unsigned>(mode,0x10);
   if(saved_frame<restored_frame||saved_frame-restored_frame<300)
    throw std::runtime_error("Continuation saved too early");
   saved_credits=Read<float>(player,0x70);
   for(auto& ship:saved_units){
    auto* unit=collision::Find_Object_By_Id(registry,ship.Id);
    auto* type=unit?Read<void*>(unit,0x298):nullptr;
    const auto planet=planet_of(unit);
    if(!type||(Read<unsigned char>(unit,0x3a0)&2)||Read<unsigned>(type,0x11c)!=ship.Type||
       Read<int>(unit,0x58)!=ship.Owner||planet!=campaign_return)
     throw std::runtime_error("Continuation fleet changed before save");
    ship.Planet=planet;
   }
   const auto route=continuation_route(registry,campaign_return,post_drag.origin_id);
   std::fprintf(stderr,"Fork continuation planets: saved=%s\n",route.c_str());
   std::fprintf(stderr,"Fork save state snapshot: mode_frame=%u credits=%.2f units=%llu\n",saved_frame,saved_credits,static_cast<unsigned long long>(saved_units.size()));
   std::fflush(stderr);
  }else if(load_game){saved_frame=Read<unsigned>(mode_now(),0x10);auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());saved_credits=Read<float>(player,0x70);auto* registry=Read<void*>(mode_now(),0x18);saved_units.clear();auto tracked=Split_Save_Requested()?std::vector<unsigned>{split_save.Moved,split_save.Retained}:(battle_cycle||land_cycle)?battle_survivors:frontier_cycle?frontier_ships:Drag_Probe_Units();if(conquest_cycle&&!frontier_cycle&&!battle_cycle)tracked.push_back(produced_result.Id);std::sort(tracked.begin(),tracked.end());tracked.erase(std::unique(tracked.begin(),tracked.end()),tracked.end());for(auto id:tracked){auto* unit=collision::Find_Object_By_Id(registry,id);if(!unit)throw std::runtime_error("Save snapshot lost a tracked ship");saved_units.push_back({id,Read<unsigned>(Read<void*>(unit,0x298),0x11c),planet_of(unit),Read<int>(unit,0x58)});}if(saved_units.size()!=((battle_cycle||land_cycle)?battle_survivors.size():Campaign_Ship_Count(conquest_cycle,frontier_cycle)))throw std::runtime_error("Load probe tracked ship count differs from actual journey");std::fprintf(stderr,"Fork save state snapshot: mode_frame=%u credits=%.2f units=%llu\n",saved_frame,saved_credits,static_cast<unsigned long long>(saved_units.size()));std::fflush(stderr);}
  if(Save_Pathfinder_Requested())Check_Cross_Pathfinder_Return(Read<void*>(mode_now(),0x18),saved_units.at(0).Planet,updates,"saved");
  if(Split_Save_Requested()){
   Observe_Split_Fleets(Read<void*>(mode_now(),0x18),"saved",saved_frame);
   Observe_Split_Slots(engine::ui::Peek_Command_Bar(),"saved",updates);
  }
  if(orbit_cycle&&transit)Transit_File(saved_frame,true);
  if(construction_cycle){
   Verify_Land_Outcome(captured_journey_destination);
   Verify_Battle_Units();
   Check_Captured_Building("saved",updates);
   Captured_Building_File(true,saved_frame);
  }
  if(land_cycle){if(!(orbit_cycle&&transit)&&!Land_Outcome_Settled(Read<void*>(mode_now(),0x18)))throw std::runtime_error("Land save attempted during actual fleet travel");auto* registry=Read<void*>(mode_now(),0x18);Capture_Land_Outcome(registry,land_planet,land_attacker,land_defender,land_owner,saved_frame,victory_cycle,construction_cycle?"captured-outcome-probe-state.bin":orbit_cycle?"orbit-outcome-probe-state.bin":nullptr);Verify_Land_Outcome();frontier_records=Frontier_Records();std::fprintf(stderr,"Fork land save snapshot: survivors=%llu destroyed=%llu planet=%u owner=%d frame=%u update=%u\n",static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),land_planet,land_owner,saved_frame,updates);std::fflush(stderr);}
  if(battle_cycle){Verify_Battle_Units();frontier_records=Frontier_Records();std::fprintf(stderr,"Fork battle save snapshot: survivors=%llu destroyed=%llu selectable=%llu update=%u\n",static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),static_cast<unsigned long long>(frontier_records.size()),updates);std::fflush(stderr);}
  if(frontier_cycle){frontier_records=Frontier_Records();if(frontier_records.size()<=frontier_initial_known)throw std::runtime_error("Frontier save has no actual selection expansion");for(auto record:frontier_records)std::fprintf(stderr,"Fork frontier snapshot planet: id=%u owner=%d\n",record.Id,record.Owner);std::fflush(stderr);}
  }
  // The battle may have autosaved before the manual save dialog opened.
  // Wait for a write caused by this click before handling the result.
  observed_save_write=-1;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=9;at_render=renders;return;}
 if(stage==9&&observed_save_write>=0){
  if(!observed_save_write)throw std::runtime_error("Native save writer returned failure");
  if(engine::ui::Deferred_Dialog().Active&&ready(engine::ui::Deferred_Dialog().Id)){key(VK_ESCAPE);stage=10;return;}
  if(!engine::ui::Deferred_Dialog().Active){stage=10;at_render=renders;}return;
 }
 if(stage==10&&!engine::ui::Deferred_Dialog().Active&&!engine::saves::Save_Dialog().Active&&Read<unsigned long long>(gui,0x98)==1){
  auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);auto filename=std::filesystem::path(directory->c_str())/(std::string(save_name)+"."+engine::application::Startup().Save_Extension);
  if(!engine::development::Within(filename,engine::development::Current().Root/"userdata")||!std::filesystem::is_regular_file(filename)||std::filesystem::file_size(filename)<256)throw std::runtime_error("Native save returned success without a real fork-local save file");
  leaf::Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());bool found=false;const int records=engine::saves::Metadata().Records.ActiveCount;
  for(int i=0;i<records;++i){game_stl::WString title;float bounds[4]{};leaf::Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(),&title,i,bounds);found|=title.Size==std::wcslen(save_title)&&std::wcscmp(title.c_str(),save_title)==0;game_stl::Tidy(&title);}
  if(!found)throw std::runtime_error("Written save was not recovered by native metadata enumeration");
  if(base_writer||(load_game&&!tactical_cycle)){
   const auto snapshot=engine::development::Current().Root/(transit_writer?"origin-transit-probe-state.bin":continuation_saving?"continuation-probe-state.bin":
       escort_slot?"escort-probe-state.bin":yavin_return?"yavin-return-probe-state.bin":gunship_slot?"gunship-probe-state.bin":slice_slot?"research-probe-state.bin":aftermath?"aftermath-probe-state.bin":heart_slot?"heart-probe-state.bin":built_slot?"built-probe-state.bin":mine_slot?"mine-probe-state.bin":clean_slot?"clean-probe-state.bin":removal_slot?"removal-probe-state.bin":relief_slot?"relief-probe-state.bin":income_slot?"income-probe-state.bin":vergesso_slot?"vergesso-probe-state.bin":outpost_slot?"outpost-probe-state.bin":refuge_slot?"refuge-probe-state.bin":byss_slot?"byss-probe-state.bin":patrol_slot?"patrol-probe-state.bin":frigate_slot?"frigate-probe-state.bin":station_slot?"station-probe-state.bin":upgrade_slot?"upgrade-probe-state.bin":wing_slot?"wing-probe-state.bin":rebel_slot?"order-probe-state.bin":hoth_slot?"hoth-probe-state.bin":return_slot?"return-probe-state.bin":paid_slot?"transit-probe-state.bin":reward_slot?"bothawui-probe-state.bin":daysix_slot?"daysix-probe-state.bin":flight_slot?"flight-probe-state.bin":corellia_slot?"corellia-probe-state.bin":cruiser_slot?"cruiser-probe-state.bin":shipyard_slot?"shipyard-probe-state.bin":cancel_slot?"cancel-probe-state.bin":queue_slot?"queue-probe-state.bin":recruit_slot?"recruit-probe-state.bin":sale_slot?"sold-probe-state.bin":merged_slot?"merged-probe-state.bin":garrison_slot?"garrison-probe-state.bin":arrival_slot?"arrival-probe-state.bin":construction_cycle?"captured-save-probe-state.bin":orbit_cycle?"orbit-save-probe-state.bin":victory_cycle?"land-victory-save-probe-state.bin":land_cycle?"land-save-probe-state.bin":battle_cycle?"battle-save-probe-state.bin":frontier_cycle?"frontier-save-probe-state.bin":"save-probe-state.bin");FILE* raw=nullptr;
   if(_wfopen_s(&raw,snapshot.c_str(),L"wb")||!raw)throw std::runtime_error("Cannot retain save state evidence");
   std::unique_ptr<FILE,decltype(&std::fclose)> file(raw,std::fclose);const Snapshot_Header header{0x46534e31,saved_frame,saved_credits,static_cast<unsigned>(saved_units.size())};
   static_assert(sizeof(Saved_Unit)==16);
   if(std::fwrite(&header,sizeof header,1,file.get())!=1||std::fwrite(saved_units.data(),sizeof(Saved_Unit),saved_units.size(),file.get())!=saved_units.size())throw std::runtime_error("Cannot write save state evidence");
   if(std::fclose(file.release()))throw std::runtime_error("Cannot close save state evidence");
  }
  if(garrison_slot||(ground_save&&!land_cycle&&!tactical_cycle))Ground_Snapshot_File(true,frontier_cycle,battle_cycle);
  if(frontier_cycle||battle_cycle||land_cycle)Frontier_Snapshot_File(true,battle_cycle,land_cycle,victory_cycle);
  if((battle_cycle||land_cycle)&&!victory_cycle&&!construction_cycle)Battle_Outcome_File(false,orbit_cycle);
  std::fprintf(stderr,"Fork save file verified: native_result=1 metadata_match=1 bytes=%llu path=%s\n",static_cast<unsigned long long>(std::filesystem::file_size(filename)),filename.string().c_str());std::fflush(stderr);stage=4;at_render=renders;return;
 }
 if(stage==4&&!engine::saves::Save_Dialog().Active&&Read<unsigned long long>(gui,0x98)==1&&ready(engine::ui::Ingame_Options().Dialog)){key(VK_ESCAPE);stage=5;return;}
 if(stage==5&&!engine::ui::Has_Dialogs(gui)){resumed=updates;stage=6;at_render=renders;return;}
 if(stage==6&&tactical_cycle){
  auto frame=Read<unsigned>(mode_now(),0x10);
  if(frame<saved_frame+30)return;
  if(!collision::Find_Object_By_Id(Read<void*>(mode_now(),0x18),Tactical_Save_Unit()))
   throw std::runtime_error("Moved unit missing after tactical save");
  std::fprintf(stderr,"Fork tactical save complete: saved=%u resumed=%u id=%u\n",saved_frame,frame,Tactical_Save_Unit());
  if(Transport_Checkpoint_Enabled())std::fprintf(stderr,"Fork transport checkpoint finished: natural_result=0\n");
 }
 if(stage==6&&updates>=resumed+2){stage=7;std::fprintf(stderr,"Fork save dialog complete: ui_open=1 populated_list=1 escape_close=1 resumed=1 update=%u\n",updates);std::fflush(stderr);}
 if(Campaign_Cohort::Requested()&&stage==7)return;
 if(continuation_saving&&transit_writer&&(stage==7||stage==50)){
  stage=50;
  if(origin_journey.Advance(Origin_Transit::Observe(mode_now(),saved_units,origin_journey.first.home)))stage=20;
  return;
 }
 if(continuation_saving&&stage==7){
  std::fprintf(stderr,"Fork continuation save complete: restored_frame=%u saved_frame=%u planet=%u units=%llu update=%u\n",
               restored_frame,saved_frame,campaign_return,static_cast<unsigned long long>(saved_units.size()),updates);
  std::fflush(stderr);return;
 }
 // Deliberately change live membership through the UI before loading.
 // A stale row left over from before load cannot satisfy the split check.
 if(stage==7&&gunship_written){
  std::fprintf(stderr,"Fork gunship save complete: frame=%u update=%u\n",saved_frame,updates);
  std::fflush(stderr);stage=20;return;
 }
 if(stage==7&&slice_written){
  std::fprintf(stderr,"Fork research save complete: frame=%u update=%u\n",saved_frame,updates);
  std::fflush(stderr);stage=20;return;
 }
 if(stage==7&&team_writer){
  std::fprintf(stderr,"Fork team save complete: frame=%u update=%u\n",saved_frame,updates);
  std::fflush(stderr);stage=20;return;
 }
 if(stage==7&&heart_written){
  std::fprintf(stderr,"Fork hero save complete: frame=%u update=%u\n",saved_frame,updates);
  std::fflush(stderr);stage=20;return;
 }
 if(stage==7&&Split_Save_Requested()){
  if(!split_save.JoinBeforeLoad){split_save.JoinBeforeLoad=true;resumed=updates;}
  if(!split_save.Joined){
   if(updates>resumed+220)throw std::runtime_error("Pre-load rejoin did not finish");
   return;
  }
 }
 if(stage==7&&!income_slot&&load_game&&!tactical_cycle&&(return_slot||(paid_slot?paid_arrived:updates>=1250))){if(engine::ui::Has_Dialogs(gui))return;if(Read<unsigned>(mode_now(),0x10)<saved_frame+100)return;
  if(Split_Save_Requested()){
   auto* registry=Read<void*>(mode_now(),0x18);
   auto* group=collision::Find_Object_By_Id(registry,split_save.Fleet);
   auto* data=group?Read<void*>(group,0xc0):nullptr;
   if(!data||Read<int>(data,0x18)!=2||!Read<void**>(data,0x10))
    throw std::runtime_error("Expected both ships together before load");
   auto** members=Read<void**>(data,0x10);
   for(unsigned id:{split_save.Moved,split_save.Retained}){
    auto* unit=collision::Find_Object_By_Id(registry,id);
    if(!unit||Read<void*>(unit,0x2b0)!=group||(members[0]!=unit&&members[1]!=unit))
     throw std::runtime_error("Pre-load fleet membership changed");
   }
   std::fprintf(stderr,"Fork separate joined: fleet=%u retained=%u moved=%u frame=%u update=%u\n",
                split_save.Fleet,split_save.Retained,split_save.Moved,Read<unsigned>(mode_now(),0x10),updates);
   std::fflush(stderr);
  }
  key(VK_ESCAPE);stage=11;return;}
#include "campaign_load_retry_probe.inl"
 if(stage==11&&ready(engine::ui::Ingame_Options().Dialog)){approach(engine::ui::Ingame_Options().Dialog,"IDC_LOAD_GAME");stage=12;return;}
 if(stage==12&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=13;at_render=renders;return;}
 if(stage==13&&engine::saves::Load_Dialog().Active&&ready(engine::saves::Load_Dialog().Dialog)){
  auto id=engine::saves::Load_Dialog().Dialog;auto* d=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,id));auto* list=reinterpret_cast<engine::ui::Listbox*>(control(id,"IDC_SAVE_GAME_LIST"));
  load_row=-1;for(int i=0;i<static_cast<int>(list->Rows.size());++i){bool match=false;auto* row=list->Rows.First[i];for(auto* c=row->Columns.First;c!=row->Columns.Last;++c)match|=std::wcscmp(c->Text.c_str(),save_title)==0;if(match){if(load_row>=0)throw std::runtime_error("Duplicate native save title");load_row=i;}}
  if(load_row<list->FirstVisible||load_row>=list->FirstVisible+list->VisibleCount||list->RowHeight<=0)throw std::runtime_error("Intended native save row is not naturally visible");
  RECT client{};GetClientRect(Current().Window,&client);point=MAKELPARAM(static_cast<short>((d->X+list->Base.Geometry[0]+list->Base.Geometry[2]*.5f)*client.right),static_cast<short>((d->Y+list->Base.Geometry[1]+list->MarginY+list->RowHeight*(load_row-list->FirstVisible+.5f))*client.bottom));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=14;at_render=renders;std::fprintf(stderr,"Fork load dialog opened: rows=%llu row=%d title=%s title_match=1 update=%u\n",static_cast<unsigned long long>(list->Rows.size()),load_row,save_name,updates);std::fflush(stderr);return;
 }
 if(stage==14&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=15;at_render=renders;return;}
 if(stage==15&&renders>at_render+1){auto* list=reinterpret_cast<engine::ui::Listbox*>(control(engine::saves::Load_Dialog().Dialog,"IDC_SAVE_GAME_LIST"));std::fprintf(stderr,"Fork load row selection: selected=%d valid=%u active=%u text_enabled=%u keyboard=%u press=%u release=%u count=%d point=%d,%d geometry=%.4f,%.4f,%.4f,%.4f margin=%.4f row=%.4f\n",list->Selected,unsigned(list->SelectedEnabled),unsigned(list->Active),unsigned(list->Flagc8),unsigned(list->Base.Flag92),unsigned(list->Flag1a0),unsigned(list->Flag1a1),list->Count,int(static_cast<short>(LOWORD(point))),int(static_cast<short>(HIWORD(point))),list->Base.Geometry[0],list->Base.Geometry[1],list->Base.Geometry[2],list->Base.Geometry[3],list->MarginY,list->RowHeight);std::fflush(stderr);if(!list->Active||!list->SelectedEnabled||list->Selected!=load_row||list->Selected<0||list->Selected>=list->Count)throw std::runtime_error("Load row mouse click did not select an actual row");approach(engine::saves::Load_Dialog().Dialog,"IDC_LOAD_GAME_BUTTON");stage=16;return;}
 if(stage==16&&renders>at_render+1){if(postbattle)observed_save_load=-1;SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=17;at_render=renders;std::fprintf(stderr,"Fork load button clicked: update=%u\n",updates);std::fflush(stderr);return;}
 if(stage==17&&observed_save_load>=0&&tactical_restore){
  auto** modes=*engine::modes::Manager_Field<void**,0x48>();
  if(!observed_save_load||!modes||*engine::modes::Manager_Field<int,0x50>()!=2||
     !modes[0]||!modes[1]||mode_now()!=modes[0]||
     *static_cast<void***>(modes[0])!=engine::modes::Native_Mode_Table(Checkpoint_Mode()).data()||
     *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Tactical load did not restore the expected battle over campaign");
  auto* tactical_registry=Read<void*>(modes[0],0x18);
  auto* galaxy=Read<void*>(modes[1],0x18);
  const float factor=Read<float>(modes[1],0x234);
  const float scale=Read<float>(modes[1],0x230);
  std::fprintf(stderr,"Fork suspended campaign timing: base=%g scaled=%g definition=%g manager=%g\n",
      factor,scale,engine::gameobject::Definition_Scale(),*engine::modes::Manager_Field<float,0x98>());
  if(!std::isfinite(scale)||scale!=engine::modes::Scaled_Time(factor))
   throw std::runtime_error("Restored campaign time scale differs from normal update");
  if(!tactical_registry||!galaxy)throw std::runtime_error("Missing tactical or campaign registry");
  const auto frame=Read<unsigned>(modes[0],0x10);
  auto check_unit=[](void* registry,unsigned id,unsigned type,int owner){
   auto* unit=collision::Find_Object_By_Id(registry,id);
   if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=owner||
      !Read<void*>(unit,0x298)||Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=type)
    throw std::runtime_error("Tactical restore lost unit identity, type or owner");
   return unit;
  };
  if(defend_reader){
   if(!defend_restore.Bound)throw std::runtime_error("No Defend boundary at load return");
   tactical_target=defend_restore.Planet;
   tactical_begin_requested=true;tactical_requested_at=updates;stage=20;return;
  }
  if(land_clock){
   tactical_target=Observe_Land_Clock_Load(modes[0]);
   tactical_begin_requested=true;tactical_requested_at=updates;stage=20;return;
  }
  auto* moved=check_unit(tactical_registry,battle.Id,battle.Type,battle.Owner);
  std::fprintf(stderr,"Fork tactical restored %s: frame=%u id=%u x=%.6f y=%.6f z=%.6f\n",Land_Checkpoint()?"team":"ship",
      frame,battle.Id,Read<float>(moved,0x78),Read<float>(moved,0x7c),Read<float>(moved,0x80));
  std::fflush(stderr);
  if(frame<battle.Frame||frame-battle.Frame>5)throw std::runtime_error("Tactical frame changed during restore");
  const bool moving=flight_load.Id!=0x3fffff;
  if(moving&&(flight_load.Id!=battle.Id||flight_load.Frame!=battle.Frame))
   throw std::runtime_error("Missing the saved movement frame at load return");
  for(unsigned i=0;i<3;++i){
   const float value=moving?flight_load.Position[i]:Read<float>(moved,0x78+i*4);
   const float delta=value-battle.Position[i];
   if(!std::isfinite(delta)||std::abs(delta)>.01f)throw std::runtime_error("Tactical position changed during restore");
  }
  if(base_reader){
   if(saved_units.size()!=source_count||saved_frame!=battle.Frame||saved_units.front().Planet!=battle.Planet||
      saved_units.front().Owner!=battle.Owner||(!scout_reader&&!Ion_Encounter()&&(Read<unsigned>(moved,0x54)!=saved_units.front().Id||
      !leaf::Is_Unit_Ability_Enabled_VU(moved,Base_Turbo()?9:29,1))))
    throw std::runtime_error("Base tactical restore changed the campaign source or active power");
   base_encounter.Ship=saved_units.front().Id;
   base_encounter.Destination=battle.Planet;
   if(foc_ion){
    // Reacquire the loaded fleet without running the campaign merge or approach.
    Ion_Escort restored;
    for(unsigned j=0;j<3;++j){
     const auto& row=saved_units[j];
     if(row.Planet!=battle.Planet||row.Owner!=0)throw std::runtime_error("Invalid FoC escort source");
     restored.Sources[j]=row.Id;
    }
    auto* bomber=check_unit(galaxy,base_encounter.Ship,saved_units.front().Type,0);
    auto* fleet=Read<void*>(bomber,0x2b0);
    if(!Ion_Escort::Live(fleet))throw std::runtime_error("Missing loaded FoC escort fleet");
    restored.Lead=Read<unsigned>(fleet,0x50);
    restored.Verify(galaxy,fleet,"restored",updates);
   }
   if(scout_reader){
    auto* scout=check_unit(galaxy,saved_units[0].Id,saved_units[0].Type,1);
    auto* support=check_unit(galaxy,saved_units[1].Id,saved_units[1].Type,1);
    auto* fleet=Read<void*>(scout,0x2b0);
    if(!Scout_Escort::Owned(galaxy,fleet)||Read<void*>(support,0x2b0)!=fleet||saved_units[1].Planet!=battle.Planet||
       battle.Owner!=1||Read<unsigned>(moved,0x54)!=0x3fffff||
       std::strcmp(Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(scout)),"TIE_SCOUT_SQUADRON")||
       std::strcmp(Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(support)),"ACCLAMATOR_ASSAULT_SHIP")||
       std::strcmp(Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(moved)),"TIE_SCOUT_SQUADRON"))
     throw std::runtime_error("Scout reload changed fleet or team");
    std::fprintf(stderr,"Fork scout restored: frame=%u team=%u source=%u support=%u fleet=%u\n",
        frame,battle.Id,base_encounter.Ship,saved_units[1].Id,Read<unsigned>(fleet,0x50));
   }else if(Ion_Encounter())Trace_Ion_Checkpoint(modes[0],moved,base_encounter.Ship,"restored");
   else std::fprintf(stderr,"Fork base restored: source=%u actor=%u planet=%u active=1 frame=%u\n",
                base_encounter.Ship,battle.Id,battle.Planet,frame);
  }
  // Bind the optional longer observation to this specific loaded land checkpoint.
  // The native order, frame and position were checked at load return above.
  if(engine::development::Environment("EAW_FORK_BOTHAWUI_LAND_CROSSING")=="1"){
   const auto reserve=[](const Saved_Unit& row,unsigned id,unsigned type){
    return row.Id==id&&row.Type==type&&row.Owner==1&&row.Planet==3;
   };
   if(!moving||!Land_Checkpoint()||battle.Planet!=3||battle.Owner!=1||battle.Type!=1957285234u||
      leaf::Current_Pointer_Field_4C(players::Primary_Field<void>())!=1||
      engine::development::Environment("EAW_FORK_BOTHAWUI_LAND_ACTOR")!=std::to_string(battle.Id)||
      engine::development::Environment("EAW_FORK_BOTHAWUI_LAND_FRAME")!=std::to_string(battle.Frame)||
      saved_units.size()!=2||!reserve(saved_units[0],778,944517184u)||!reserve(saved_units[1],779,838619034u))
    throw std::runtime_error("Unexpected Bothawui crossing snapshot");
   auto* root=check_unit(galaxy,778,944517184u,1);
   auto* passenger=check_unit(galaxy,779,838619034u,1);
   auto* fleet=collision::Find_Object_By_Id(galaxy,780);
   if(!fleet||Read<void*>(root,0x2b0)!=fleet||Read<void*>(passenger,0x2b0)!=root||
      Read<int>(fleet,0x58)!=1||planet_of(root)!=3)
    throw std::runtime_error("Bothawui crossing changed reserve links");
  }
  Observe_Restored_Order(moved,battle.Id,frame);
  if(turbo_reader||mixed_reader){
   hero_battle_ship=Read<unsigned>(moved,0x54);
   auto* planet=collision::Find_Object_By_Id(galaxy,battle.Planet);
   if(!planet||saved_units.size()!=(mixed_reader?3u:1u)||hero_battle_ship!=saved_units.front().Id)
    throw std::runtime_error("Missing ship or battle planet on tactical restore");
   hero_battle_opponent=Read<int>(planet,0x58);
   if(mixed_reader)Trace_Mixed_Clocks(modes[0],"restored");
   else Trace_Turbo_Checkpoint(modes[0],moved,"loaded");
   Trace_Aura_Campaign(modes[1],"suspended");
  }
  else if(aura){
   // Only the durable campaign identity crosses the tactical teardown.
   if(saved_units.size()!=1||Read<unsigned>(moved,0x54)!=saved_units.front().Id)
    throw std::runtime_error("Restored tactical hero does not match its campaign source");
   sortie_ship=saved_units.front().Id;
   Trace_Aura_Checkpoint(modes[0],moved,true);
   if(engine::development::Environment("EAW_FORK_AURA_OUTCOME")=="1")
    Trace_Aura_Campaign(modes[1],"suspended");
  }
  else if(siege_reader)Trace_Byss_Station(moved,"loaded",frame);
  if(flagship)Trace_Flagship_Checkpoint(tactical_registry,galaxy,battle.Owner,"loaded");
  // Reacquire the campaign objects from the newly loaded registry. The
  // retreat observer checks these same objects through native battle cleanup.
  std::vector<unsigned> restored_ids;
  for(const auto& ship:saved_units){
   auto* unit=check_unit(galaxy,ship.Id,ship.Type,ship.Owner);
   restored_ids.push_back(ship.Id);
   std::fprintf(stderr,"Fork tactical campaign %s: id=%u type=%u owner=%d planet=%u\n",Land_Checkpoint()?"unit":"ship",
       ship.Id,ship.Type,ship.Owner,planet_of(unit));
   if(planet_of(unit)!=battle.Planet)throw std::runtime_error("Tactical fleet no longer at the battle planet");
  }
  std::fprintf(stderr,"Fork tactical state restored: planet=%u frame=%u actor=%u ships=%llu\n",
      battle.Planet,frame,battle.Id,static_cast<unsigned long long>(saved_units.size()));
  std::fflush(stderr);
  if(Transport_Checkpoint_Enabled())Track_Checkpoint_Companies(restored_ids.data(),static_cast<unsigned>(restored_ids.size()));
  if(Land_Checkpoint())Trace_Land_Checkpoint(moved,saved_units.front().Id,"loaded");
  else Observe_Space_Retreat_Campaign_Cohort(modes[1],restored_ids.data(),static_cast<unsigned>(restored_ids.size()));
  if(Land_Contact_Enabled())Track_Land_Sources(galaxy,battle.Owner,restored_ids.data(),static_cast<unsigned>(restored_ids.size()));
  tactical_target=battle.Planet;
  tactical_begin_requested=true;
  tactical_requested_at=updates;
  stage=20;return;
 }
 if(stage==17&&observed_save_load>=0){
  if(!observed_save_load||!mode_now())throw std::runtime_error("Native load did not restore an active campaign");restored_frame=Read<unsigned>(mode_now(),0x10);if(restored_frame<saved_frame||restored_frame>saved_frame+5)throw std::runtime_error("Loaded campaign frame does not match saved state");auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());if(!player||Read<float>(player,0x70)!=saved_credits)throw std::runtime_error("Loaded player credits do not match saved state");auto* registry=Read<void*>(mode_now(),0x18);
  if(postbattle)check_postbattle("loaded",false);
  else for(auto saved:saved_units){auto* unit=collision::Find_Object_By_Id(registry,saved.Id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=saved.Owner||Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=saved.Type||planet_of(unit)!=saved.Planet)throw std::runtime_error("Loaded ship identity/type/owner/location differs from saved state");}
  if(Save_Pathfinder_Requested())Check_Cross_Pathfinder_Return(registry,saved_units.at(0).Planet,updates,"loaded");
  if(Split_Save_Requested())Observe_Split_Fleets(registry,"loaded",restored_frame);
  if(construction_cycle)Check_Captured_Building("loaded",updates);
  if(land_cycle){Verify_Land_Outcome();std::fprintf(stderr,"Fork land load restored: survivors=%llu destroyed=%llu full_records=1 owner_match=1 parent_match=1 no_resurrection=1 update=%u\n",static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),updates);std::fflush(stderr);}
  if(victory_cycle){if(land_owner!=land_attacker)throw std::runtime_error("Victory load lost captured ownership");std::fprintf(stderr,"Fork land victory load restored: planet=%u owner=%d survivors=%llu destroyed=%llu full_records=1 no_resurrection=1 update=%u\n",land_planet,land_owner,static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),updates);std::fflush(stderr);}
  if(conquest_cycle){Verify_Captured_Owner();std::fprintf(stderr,"Fork conquest load restored: planet=%u ships=%llu\n",ground_saved.Planet,static_cast<unsigned long long>(saved_units.size()));}
  if(ground_save&&!land_cycle){Verify_Ground_Save();std::fprintf(stderr,"Fork ground load restored: root=%u planet=%u records=%llu\n",ground_saved.Root,ground_saved.Planet,static_cast<unsigned long long>(ground_records.size()));std::fflush(stderr);}
  if(frontier_cycle||frontier_restore){Verify_Frontier_Save();std::fprintf(stderr,"Fork frontier load restored: planet=%u selectable=%llu ships=%llu\n",ground_saved.Planet,static_cast<unsigned long long>(frontier_records.size()),static_cast<unsigned long long>(saved_units.size()));std::fflush(stderr);}
  if(battle_cycle||battle_restore){Verify_Battle_Units();Verify_Frontier_Save();std::fprintf(stderr,"Fork battle load restored: survivors=%llu destroyed=%llu selectable=%llu update=%u\n",static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),static_cast<unsigned long long>(frontier_records.size()),updates);std::fflush(stderr);}
  if(transit_reader){
   origin_journey.first=Origin_Transit::Observe(mode_now(),saved_units,campaign_return);
   if(origin_journey.first.docked)throw std::runtime_error("Origin fleet loaded without its order");
   const auto route=continuation_route(registry,origin_journey.first.home,origin_journey.first.target);
   std::fprintf(stderr,"Fork transit control: phase=restored route=%s\n",route.c_str());
   origin_journey.first.Report("restored");
  }
  if(continuation=="load"){
   const auto route=continuation_route(registry,saved_units.at(0).Planet,campaign_return);
   if(route!=engine::development::Environment("EAW_FORK_CAMPAIGN_CONTROL"))
    throw std::runtime_error("Loaded campaign planet control differs from saved state");
   std::fprintf(stderr,"Fork continuation planets: restored=%s\n",route.c_str());
  }
  std::fprintf(stderr,"Fork load state restored: saved_frame=%u restored_frame=%u credits=%.2f units=%llu\n",saved_frame,restored_frame,saved_credits,static_cast<unsigned long long>(saved_units.size()));std::fflush(stderr);stage=18;at_render=renders;return;
 }
 if(stage==18&&transit_reader){
  // No new command is legal until the restored order docks on its own.
  if(!origin_journey.Advance(Origin_Transit::Observe(mode_now(),saved_units,campaign_return)))return;
  for(auto& ship:saved_units)ship.Planet=origin_journey.first.target;
  stage=51;
 }
 if((stage==18||(stage==51&&transit_reader))&&!engine::ui::Has_Dialogs(gui)){
  if(orbit_cycle&&transit){
   course=Transit_File(saved_frame,false);
   Track_Land_Journey(saved_units.front().Id);
   transit_loaded=updates;stage=28;return;
  }
  stage=19;resumed=updates;at_render=renders;return;
 }
 if(stage==28){
  if(updates>transit_loaded+900)throw std::runtime_error("Restored fleet never reached the saved return target");
  auto* registry=Read<void*>(mode_now(),0x18);
  auto* fleet=collision::Find_Object_By_Id(registry,course.Fleet);
  if(!fleet||Read<unsigned char>(fleet,0x336)==0xff)throw std::runtime_error("Returning fleet was lost");
  if(::gameobject::Fleet_Target(nullptr,fleet)){
   const auto now=Observe_Orbit_Transit(saved_frame);
   if(now.Fleet!=course.Fleet||now.Target!=course.Target)throw std::runtime_error("Fleet changed its saved course");
   if(std::hypot(now.X-course.X,now.Y-course.Y)>5.f)observed_motion=true;
   return;
  }
  if(!observed_motion||!Land_Outcome_Settled(registry))throw std::runtime_error("No resumed movement after transit load");
  Verify_Land_Outcome(course.Target);Verify_Battle_Units();
  // Only advance the diagnostic's expected location after observing actual arrival.
  for(auto& saved:land_after)
   if(std::find(land_moving.begin(),land_moving.end(),saved.State.Id)!=land_moving.end())saved.State.Planet=course.Target;
  for(auto& ship:saved_units)ship.Planet=course.Target;
  std::fprintf(stderr,"Fork orbital transit arrived: fleet=%u target=%u elapsed=%u movement=1 records=%llu update=%u\n",
               course.Fleet,course.Target,updates-transit_loaded,static_cast<unsigned long long>(land_moving.size()),updates);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  stage=19;resumed=updates;at_render=renders;return;
 }
 if(stage==19&&updates>=resumed+5&&Read<unsigned>(mode_now(),0x10)>=restored_frame+5){key(VK_ESCAPE);stage=21;return;}
 if(stage==21&&ready(engine::ui::Ingame_Options().Dialog)){key(VK_ESCAPE);stage=22;resumed=updates;return;}
 auto pan_key=[&](unsigned code,bool down){SendMessageA(Current().Window,down?WM_KEYDOWN:WM_KEYUP,code,down?1:0xc0000001);};
 auto change_pan=[&](unsigned desired){
  if(desired==post_pan_held)return;
  if(post_pan_held)pan_key(post_pan_held,false);
  post_pan_held=0;
  if(!desired)return;
  auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),desired);
  if(binding<0x45||binding>0x48)throw std::runtime_error("Post-battle camera has no bound native arrow key");
  pan_key(desired,true);post_pan_held=desired;
 };
 if(stage==22&&!engine::ui::Has_Dialogs(gui)&&updates>=resumed+2){
  auto* bar=engine::ui::Peek_Command_Bar();if(!bar||!Current().Input_Enabled||Read<int>(bar,0x211c)!=1)return;
  auto* camera=Read<void*>(mode_now(),0x90);auto* selected=Read<void*>(bar,0x2150);auto* rows=Read<Planet_Record*>(bar,0xde0);RECT client{};GetClientRect(Current().Window,&client);
  // Ground transfers need the saved destination, even when another world is the
  // first visible row. Move through the bound camera keys before hit testing.
  const bool escort=Evacuation_Tartan_Requested()||escort_reader;
  if(!escort_mode.empty()&&(!escort||(!escort_writer&&!escort_reader)||read_arrival||
      Evacuation_Tartan_Requested()!=escort_writer||write_game!=escort_writer))
   throw std::runtime_error("Invalid escort checkpoint role");
  if(escort&&(Base_Title()||!Current().Windowed||!fresh_postbattle||restore_existing==escort_written||
      !postbattle||!load_game||write_game!=escort_writer||onward||crossing||save_garrison||
      std::strcmp(save_name,escort_slot?"ForkEscort":read_arrival?"ForkArrival":"ForkPostbattle")||
      engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
      !engine::development::Environment("EAW_FORK_ARRIVAL_LAND").empty()||
      !engine::development::Environment("EAW_FORK_POSTBATTLE_CONTINUE").empty()))
   throw std::runtime_error("Expected an isolated fresh FoC evacuation replay");
  const bool ground_transfer=escort_leg||escort||gunship_reader||slice_reader||team_reader||haven_slot||refuge_slot||read_wing||save_wing||hoth_panel||corvette||occupation||recruit_slot||sale_slot||read_merged||Occupied_Boarding()||
      (read_arrival&&!engine::development::Environment("EAW_FORK_ARRIVAL_LAND").empty());
  const auto destination=escort_leg?(arrival_slot?4u:5u):escort?5u:occupation?6u:reunite&&ground_reboard_result.Complete?5u:
      corellia_slot&&!flight_slot?4u:ground_transfer?saved_units.back().Id:0x3fffffu;
  // The restored view can contain only the selected planet. For an
  // arbitrary galaxy, frame the nearest other known world via bound keys
  // before retrying the ordinary widget and planet hit tests.
  static unsigned cohort_target=0x3fffffu;
  const bool cohort=Campaign_Cohort::Requested();
  const bool framing=cohort&&cohort_target!=0x3fffffu;
  if(ground_transfer||framing){
   if(updates>resumed+300){change_pan(0);throw std::runtime_error("Ground transfer camera pan exceeded update budget");}
   auto* target=collision::Find_Object_By_Id(Read<void*>(mode_now(),0x18),framing?cohort_target:destination);
   float x=std::numeric_limits<float>::quiet_NaN(),y=x;
   if(target)leaf::Project_World_Point_BW(camera,static_cast<char*>(target)+0x78,&x,&y,nullptr);
   if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Restored ground transfer planet cannot project");
   x*=client.right;y*=client.bottom;
   float tx=x,ty=y;
   auto& partner=hero_neighbor;
   if(gunship_reader&&gunship.ship&&partner==0x3fffff){
    partner=Hero_Flight_Neighbor(Read<void*>(mode_now(),0x18),rows,Read<int>(bar,0xde8),gunship.ship,destination,true);
    if(partner==0x3fffff){
     std::fprintf(stderr,"Fork gunship route unavailable: origin=%u ship=%u\n",destination,gunship.ship);
     std::fflush(stderr);gunship.done=true;stage=20;return;
    }
   }
   if(heart_reader&&hero_action=="fly"&&partner==0x3fffff){
    partner=Hero_Flight_Neighbor(Read<void*>(mode_now(),0x18),rows,Read<int>(bar,0xde8),saved_units.front().Id,destination);
    if(partner==0x3fffff)throw std::runtime_error("No permitted route for this hero fleet");
    std::fprintf(stderr,"Fork hero framing: origin=%u neighbor=%u update=%u\n",destination,partner,updates);
   }
   if(partner!=0x3fffff||home_depart||(reunite&&!ground_reboard_result.Complete)){
    auto* other=collision::Find_Object_By_Id(Read<void*>(mode_now(),0x18),partner!=0x3fffff?partner:reunite?5u:4u);
    if(!other)throw std::runtime_error("Missing destination on restored campaign");
    tx=ty=std::numeric_limits<float>::quiet_NaN();
    leaf::Project_World_Point_BW(camera,static_cast<char*>(other)+0x78,&tx,&ty,nullptr);
    if(!std::isfinite(tx)||!std::isfinite(ty))throw std::runtime_error("Cannot project the other end of the fleet route");
    tx*=client.right;ty*=client.bottom;
   }
   const unsigned desired=std::min(y,ty)<110?VK_UP:std::max(y,ty)>client.bottom*.62f?VK_DOWN:
       std::max(x,tx)>client.right-145?VK_RIGHT:std::min(x,tx)<300?VK_LEFT:0;
   if(framing&&desired!=post_pan_held)
    std::fprintf(stderr,"Fork campaign pan: target=%u x=%.1f y=%.1f key=%u update=%u\n",cohort_target,x,y,desired,updates);
   if(desired||post_pan_held){
    if(desired==post_pan_held)pan_key(desired,true);
    else change_pan(desired);
    at_render=renders;return;
   }
   if(renders<=at_render+5)return;
   if(gunship_reader&&gunship.ship){gunship.framed=true;stage=20;return;}
  }
  for(int i=0;i<Read<int>(bar,0xde8);++i){auto* planet=rows[i].Object;
   if(!planet||(ground_transfer?Read<unsigned>(planet,0x50)!=destination:planet==selected))continue;
   auto* data=Read<const unsigned char*>(planet,0xb8);if(!data||!data[0x2c9])continue;
   float x=0,y=0;const auto* world=reinterpret_cast<const float*>(static_cast<const char*>(planet)+0x78);if(!leaf::Project_World_Point_BW(camera,world,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;
   int px=static_cast<int>(x*client.right),py=static_cast<int>(y*client.bottom);
   if(px<2||py<2||px>=client.right-2||py>=client.bottom*7/10)continue;
   if(team_reader||escort||escort_leg||cohort){
    // Avoid the garrison marker that can cover the center of the planet.
    bool found=false;
    for(int dy:{0,-12,12,-20,20}){
     for(int dx:{0,-12,12,-20,20}){
      if(cohort&&(px+dx<2||py+dy<2||px+dx>=client.right-2||py+dy>=client.bottom*7/10))continue;
      float p[2]{float(px+dx),float(py+dy)};void* hit=nullptr;void* token=nullptr;
      leaf::Select_Mouse_Widget_XP(bar,p,&hit);
      if(hit||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),p,&token)!=planet)continue;
      px+=dx;py+=dy;found=true;break;
     }
     if(found)break;
    }
    if(!found)continue;
   }
   float pixel[2]{static_cast<float>(px),static_cast<float>(py)};void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)continue;
   post_planet=Read<unsigned>(planet,0x50);point=MAKELPARAM(static_cast<short>(px),static_cast<short>(py));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=23;resumed=updates;at_render=renders;return;
  }
  if(ground_transfer)throw std::runtime_error("Restored ground transfer planet is not naturally pickable");
  if(cohort&&!framing){
   float best=std::numeric_limits<float>::max();
   unsigned known=0;
   for(int i=0;i<Read<int>(bar,0xde8);++i){
    auto* planet=rows[i].Object;
    auto* data=planet?Read<void*>(planet,0xb8):nullptr;
    if(!data||planet==selected||!Read<unsigned char>(data,0x2c9))continue;
    ++known;
    float x=std::numeric_limits<float>::quiet_NaN(),y=x;
    leaf::Project_World_Point_BW(camera,static_cast<char*>(planet)+0x78,&x,&y,nullptr);
    if(!std::isfinite(x)||!std::isfinite(y))continue;
    const float distance=(x-.5f)*(x-.5f)+(y-.38f)*(y-.38f);
    if(distance<best){best=distance;cohort_target=Read<unsigned>(planet,0x50);}
   }
   std::fprintf(stderr,"Fork campaign framing: other_known=%u target=%u update=%u\n",known,cohort_target,updates);
   if(cohort_target!=0x3fffffu){at_render=renders;return;}
  }
  throw std::runtime_error("Loaded campaign has no different naturally pickable planet");
 }
 if(stage==23&&updates>resumed){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=24;resumed=updates;at_render=renders;return;}
 if(stage==24&&updates>resumed){
  auto* bar=engine::ui::Peek_Command_Bar();auto* selected=bar?Read<void*>(bar,0x2150):nullptr;
  if(!selected||Read<unsigned>(selected,0x50)!=post_planet)throw std::runtime_error("Post-load planet mouse selection did not persist");
  if(reunite&&ground_reboard_result.Complete&&!home_written){
   auto company=Ground_Records(77);
   if(post_planet!=5||company.size()!=19||company.front().Id!=77||company.front().Parent!=boarded_fleet||
      company.front().Planet!=5||Read<int>(Read<void*>(selected,0xb8),0xe8)!=2)
    throw std::runtime_error("Missing return transport or walker garrison");
   last_company_fleet=boarded_fleet;
   merged_cargo=company;
   arrival_landing={77,5,updates,std::move(company)};
   std::fprintf(stderr,"Fork reunion selected: planet=5 fleet=%u frame=%u update=%u\n",boarded_fleet,Read<unsigned>(mode_now(),0x10),updates);
   std::fprintf(stderr,"Fork arrival landing requested: transport=77 planet=5 records=19 update=%u\n",updates);
   std::fflush(stderr);stage=20;return;
  }
  std::fprintf(stderr,"Fork post-load controls complete: options_roundtrip=1 planet_click=1 planet=%u update=%u\n",post_planet,updates);std::fflush(stderr);
  if(postbattle){
   engine::graphics::Request_Development_Stage_Capture();
   stage=29;resumed=updates;return;
  }
  if(land_cycle){Verify_Land_Outcome();Track_Land_Journey(saved_units.front().Id);}
  if(Split_Save_Requested())split_save.Resume=true;
  post_drag={};post_expected.clear();for(auto saved:saved_units)post_expected.push_back(saved.Id);std::sort(post_expected.begin(),post_expected.end());if(land_cycle){for(auto id:post_expected)if(!std::binary_search(land_journey_roots.begin(),land_journey_roots.end(),id))throw std::runtime_error("Saved naval survivor missing from actual post-land fleet");post_expected=land_journey_roots;std::fprintf(stderr,"Fork land onward group verified: roots=%llu tracked_records=%llu navy=%llu\n",static_cast<unsigned long long>(post_expected.size()),static_cast<unsigned long long>(land_moving.size()),static_cast<unsigned long long>(saved_units.size()));std::fflush(stderr);}stage=(battle_cycle||battle_restore)?26:25;post_started=updates;at_render=renders;return;
 }
 static const auto invasion_route=engine::development::Environment("EAW_FORK_LAND_DESTINATION");
 static const auto return_route=engine::development::Environment("EAW_FORK_ORBIT_DESTINATION");
 const auto& route_target=construction_cycle?std::to_string(land_planet):orbit_cycle?return_route:invasion_route;
 // The galaxy camera can keep moving after arrow release. Reproject both
 // ends on a later render before starting a drag with the cached UI rows.
 if(stage==27&&onward&&renders>at_render+5)stage=26;
 if(stage==26){
  if(updates>post_started+300){if(post_pan_held)pan_key(post_pan_held,false);throw std::runtime_error("Post-battle source camera pan exceeded update budget");}
  if(post_pan_held)pan_key(post_pan_held,true);
  auto* registry=Read<void*>(mode_now(),0x18);const auto origin_id=onward?onward_from:saved_units.front().Planet;auto* source=collision::Find_Object_By_Id(registry,origin_id);float x=std::numeric_limits<float>::quiet_NaN(),y=x;RECT client{};GetClientRect(Current().Window,&client);
  if(source)leaf::Project_World_Point_BW(Read<void*>(mode_now(),0x90),static_cast<char*>(source)+0x78,&x,&y,nullptr);
  if(!source||!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Saved battle origin cannot project for native keyboard pan");
  x*=client.right;y*=client.bottom;unsigned desired=0;if(y<60)desired=VK_UP;else if(y>client.bottom*.55f)desired=VK_DOWN;else if(x>client.right-100)desired=VK_RIGHT;else if(x<380)desired=VK_LEFT;
  if(onward||(land_restore&&!route_target.empty())){
   auto* target=collision::Find_Object_By_Id(registry,onward?onward_to:std::stoul(route_target));
   // A false return means outside the viewport. The coordinates still give the pan direction.
   float tx=std::numeric_limits<float>::quiet_NaN(),ty=tx;
   if(target)leaf::Project_World_Point_BW(Read<void*>(mode_now(),0x90),static_cast<char*>(target)+0x78,&tx,&ty,nullptr);
   if(!std::isfinite(tx)||!std::isfinite(ty))
    throw std::runtime_error("Requested land journey destination cannot project");
   tx*=client.right;ty*=client.bottom;
   // Leave room for the orbital slots and residual camera movement on both ends.
   if(std::min(y,ty)<110)desired=VK_UP;
   else if(std::max(y,ty)>client.bottom*.62f)desired=VK_DOWN;
   else if(std::max(x,tx)>client.right-145)desired=VK_RIGHT;
   else if(std::min(x,tx)<300)desired=VK_LEFT;
   else desired=0;
   if(desired!=post_pan_held||!desired)
    std::fprintf(stderr,"Fork restored route camera: from=%.1f,%.1f to=%.1f,%.1f key=%u update=%u\n",x,y,tx,ty,desired,updates);
  }
  const bool released=post_pan_held&&!desired;
  change_pan(desired);
  if(!desired){stage=onward&&!released?25:27;at_render=renders;std::fprintf(stderr,"Fork battle source camera positioned: planet=%u x=%.1f y=%.1f keyboard_only=1 update=%u\n",origin_id,x,y,updates);std::fflush(stderr);}return;
 }
 if(stage==27){if(renders<=at_render+5)return;stage=25;at_render=renders;return;}
 if(stage==25){
  // The split checkpoint was taken before departure. Wait for the real
  // panel rejoin and outbound journey before starting the return leg.
  if(Split_Save_Requested()){
   if(updates>resumed+420)throw std::runtime_error("Restored panel rejoin or outbound journey timed out");
   if(!Initial_Fleet_Drag().arrived){post_started=updates;at_render=renders;return;}
  }
  // Once queued, travel advances on simulation updates, independently of render rate.
  if(updates>post_started+300||(!post_drag.queued&&renders>at_render+1800))throw std::runtime_error("Restored fleet UI journey did not complete within ordinary simulation");
  unsigned destination=land_restore?0x3fffff:(battle_cycle||battle_restore)?ground_saved.Planet:Initial_Fleet_Drag().origin_id;
  if(returning_fleet){
   destination=campaign_return;
   auto* registry=Read<void*>(mode_now(),0x18);
   auto* planet=collision::Find_Object_By_Id(registry,destination);
   const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
   if(!planet||Read<unsigned char>(planet,0x335)==0xff||saved_units.empty()||
      (continuation!="load"&&Read<int>(planet,0x58)!=owner))
    throw std::runtime_error("Missing campaign return destination or home ownership");
   if(continuation=="load"&&!post_drag.attempted&&
      continuation_route(registry,saved_units.front().Planet,destination)!=
      engine::development::Environment("EAW_FORK_CAMPAIGN_CONTROL"))
    throw std::runtime_error("Continuation route changed before departure");
   for(const auto& ship:saved_units)
    if(ship.Owner!=owner||ship.Planet!=saved_units.front().Planet||ship.Planet==destination)
     throw std::runtime_error("Campaign return requires one local fleet on a different planet");
  }
  if(land_restore){
   if(!route_target.empty())destination=std::stoul(route_target);
  }
  if((battle_cycle||battle_restore)&&!land_cycle&&destination==saved_units.front().Planet)
   destination=Initial_Fleet_Drag().origin_id;
  unsigned fleet_id=0x3fffff;
  if(retreat_save.Ready||fresh_retreat){
   destination=fresh_retreat?std::stoul(retreat_return):retreat_save.ReturnPlanet;
   if(!post_drag.attempted){
    auto* registry=Read<void*>(mode_now(),0x18);
    auto* planet=collision::Find_Object_By_Id(registry,destination);
    auto* ship=collision::Find_Object_By_Id(registry,post_expected.front());
    auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;
    const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
    if(!planet||Read<unsigned char>(planet,0x335)==0xff||Read<int>(planet,0x58)!=owner||destination==saved_units.front().Planet)
     throw std::runtime_error("Retreat return destination is no longer a distinct owned planet");
    if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||Read<int>(fleet,0x58)!=owner||::gameobject::Fleet_Target(nullptr,fleet))
     throw std::runtime_error("Loaded Retreat survivors lack a stationary local fleet");
    fleet_id=Read<unsigned>(fleet,0x50);
    for(auto id:post_expected){
     auto* member=collision::Find_Object_By_Id(registry,id);
     if(!member||Read<void*>(member,0x2b0)!=fleet)throw std::runtime_error("Retreat survivors split during restore");
    }
   }
  }
  if(onward){destination=onward_to;fleet_id=onward_fleet;}
  if(onward&&!post_drag.attempted){
   auto* bar=engine::ui::Peek_Command_Bar();if(!bar)return;
   auto* rows=Read<Planet_Record*>(bar,0xde0);
   for(int i=0;i<Read<int>(bar,0xde8);++i){
    if(!rows[i].Object||Read<unsigned>(rows[i].Object,0x50)!=onward_from)continue;
    for(int slot=0;slot<3;++slot){
     auto* group=Read<void*>(&rows[i],8+8*slot);
     auto* widget=Read<void*>(&rows[i],0x20+8*slot);
     std::fprintf(stderr,"Fork onward source slot: planet=%u row=%d slot=%d fleet=%u kind=%d update=%u\n",
       onward_from,i,slot,group?Read<unsigned>(group,0x50):0x3fffff,widget?Read<int>(widget,0xa8):-1,updates);
    }
   }
   if(corvette)for(int i=0;i<Read<int>(bar,0xde8);++i){
    if(!rows[i].Object||Read<unsigned>(rows[i].Object,0x50)!=onward_to)continue;
    for(int slot=0;slot<3;++slot){
     auto* group=Read<void*>(&rows[i],8+8*slot);
     std::fprintf(stderr,"Fork corvette destination: planet=%u slot=%d fleet=%u update=%u\n",
       onward_to,slot,group?Read<unsigned>(group,0x50):0x3fffffu,updates);
    }
   }
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(!post_drag.arrived)Run_Fleet_Drag(updates,post_drag,&post_expected,destination,fleet_id,false,read_corellia&&!read_day?1:-1);
  if(transit_writer){
   if(post_drag.arrived)throw std::runtime_error("Missed active Origin order before save");
   if(!post_drag.departed||updates-post_drag.start<transit_delay)return;
   if(!post_drag.queued||post_drag.units!=post_expected||post_drag.origin_id!=saved_units.at(0).Planet||
      post_drag.target_id!=campaign_return||observed_save_load!=1)
    throw std::runtime_error("Origin fleet drag did not submit the requested order");
   if(!Current().Input_Enabled||engine::ui::Has_Dialogs(gui))return;
   const auto& root=engine::development::Current().Root;
   if(std::filesystem::exists(root/"userdata"/"Save"/"ForkCampaignProbe.PetroglyphFoC64Save")||
      std::filesystem::exists(root/"origin-transit-probe-state.bin"))
    throw std::runtime_error("Origin transit requires a new private slot");
   origin_journey.first=Origin_Transit::Observe(mode_now(),saved_units,post_drag.origin_id);
   if(origin_journey.first.docked||origin_journey.first.target!=campaign_return)throw std::runtime_error("Origin order missing before Save");
   continuation_saving=true;
   stage=0;at_render=renders;observed_save_write=-1;
   return;
  }
  if(onward){
   if(post_drag.attempted&&!post_drag.stage&&!post_drag.queued)throw std::runtime_error("Postbattle orbital drag unavailable");
   auto* registry=Read<void*>(mode_now(),0x18);
   static bool transit_seen=false;
   if(patrol&&post_drag.departed&&!post_drag.arrived){
    auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
    auto* moving=get(onward_fleet);
    auto* ship=get(onward_transport);
    if(!moving||!ship||Read<void*>(ship,0x2b0)!=moving||!get(65)||Read<void*>(get(65),0x2b0)!=get(5))
     throw std::runtime_error("Frigate or remaining fleet lost during patrol");
    if(!transit_seen&&::gameobject::Fleet_Target(nullptr,moving)==get(onward_to)){
     std::fprintf(stderr,"Fork patrol transit: fleet=%u ship=%u destination=%u update=%u\n",
         onward_fleet,onward_transport,onward_to,updates);
     transit_seen=true;engine::graphics::Request_Development_Stage_Capture();
    }
   }
   if(hoth_panel&&post_drag.departed&&!post_drag.arrived){
    auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
    auto* moving=get(271);
    if(!moving||!get(651)||!get(272)||Read<void*>(get(651),0x2b0)!=moving||Read<void*>(get(272),0x2b0)!=moving||
       !get(295)||!get(791)||Read<void*>(get(295),0x2b0)!=get(13)||Read<void*>(get(791),0x2b0)!=get(13))
     throw std::runtime_error("Broken Hoth fleet membership during travel");
    if(!transit_seen&&::gameobject::Fleet_Target(nullptr,moving)==get(5)){
     std::fprintf(stderr,"Fork hoth transit: fleet=271 ship=651 squadron=272 destination=5 update=%u\n",updates);
     transit_seen=true;engine::graphics::Request_Development_Stage_Capture();
    }
   }
   if(corvette&&post_drag.departed&&!post_drag.arrived){
    auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
    auto* moving=get(onward_fleet);
    auto* ship=get(onward_transport);
    auto* retained=get(65);
    if(!moving||!ship||!retained||Read<void*>(ship,0x2b0)!=moving||Read<void*>(retained,0x2b0)!=get(5)||
       ::gameobject::Fleet_Target(nullptr,retained))throw std::runtime_error("Broken corvette transit");
    for(auto id:{66u,73u,80u,651u,653u})
     if(id!=onward_transport&&(!get(id)||Read<void*>(get(id),0x2b0)!=retained))
      throw std::runtime_error("Other ship followed the corvette");
    if(!transit_seen&&::gameobject::Fleet_Target(nullptr,moving)==get(onward_to)){
     std::fprintf(stderr,"Fork corvette transit: fleet=%u ship=%u destination=%u retained=65 update=%u\n",
       onward_fleet,onward_transport,onward_to,updates);
     transit_seen=true;engine::graphics::Request_Development_Stage_Capture();
    }
   }
   if(read_cruiser&&post_drag.departed&&!post_drag.arrived){
    auto* home=collision::Find_Object_By_Id(registry,5);
    auto* retained=collision::Find_Object_By_Id(registry,780);
    auto* moving=collision::Find_Object_By_Id(registry,onward_fleet);
    auto* ship=collision::Find_Object_By_Id(registry,saved_units[1].Id);
    auto* cargo=retained?Read<void*>(retained,0xc0):nullptr;
    if(!home||!cargo||Read<void*>(retained,0x2b0)!=home||::gameobject::Fleet_Target(nullptr,retained)||
       Read<int>(cargo,0x18)!=4||!ship||!moving||Read<void*>(ship,0x2b0)!=moving)
     throw std::runtime_error("Cruiser journey displaced a fleet member");
    for(unsigned id:{77u,96u,115u,134u}){
     auto* unit=collision::Find_Object_By_Id(registry,id);
     if(!unit||Read<void*>(unit,0x2b0)!=retained)throw std::runtime_error("Transport departed with cruiser");
    }
    auto* target=::gameobject::Fleet_Target(nullptr,moving);
    if(!transit_seen&&updates>=post_drag.start+20&&target&&target==collision::Find_Object_By_Id(registry,onward_to)){
     std::fprintf(stderr,"Fork cruiser transit: fleet=%u ship=%u destination=%u retained=780 transports=4 update=%u\n",
       onward_fleet,saved_units[1].Id,onward_to,updates);
     std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();transit_seen=true;
     if(save_flight){stage=33;return;}
    }
   }
   if(!post_drag.arrived)return;
   if((hoth_panel||corvette||read_cruiser||patrol)&&!transit_seen)throw std::runtime_error("Missing independent ship movement");
   if(!post_drag.departed||post_drag.origin_id!=onward_from||post_drag.target_id!=onward_to||
      Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1||*engine::modes::Manager_Field<int,0x2c>())
    throw std::runtime_error("Postbattle journey did not return to a free campaign");
   for(const auto& saved:saved_units){
    auto* unit=collision::Find_Object_By_Id(registry,saved.Id);
    const bool alive=unit&&!(Read<unsigned>(unit,0x3a0)&2);
    auto* type=alive?Read<void*>(unit,0x298):nullptr;
    auto* parent=alive?Read<void*>(unit,0x2b0):nullptr;
    const auto parent_id=parent?Read<unsigned>(parent,0x50):0x3fffffu;
    const bool root=std::binary_search(post_expected.begin(),post_expected.end(),saved.Id);
    const bool withdrawal=onward_transport!=0x3fffff;
    const bool passenger=withdrawal&&std::binary_search(post_expected.begin(),post_expected.end(),parent_id);
    if((read_cruiser&&saved.Id==saved_units[0].Id)||(hoth_panel&&saved.Id==41050)||
       (patrol&&(saved.Id==271||saved.Id==41105||saved.Id==saved_units[131].Id))){
     if(unit)throw std::runtime_error("Retired orbital group reappeared");
     std::fprintf(stderr,"Fork onward member: id=%u alive=0 type=0 owner=-1 planet=4194303 parent=4194303\n",saved.Id);
     continue;
    }
    // Withdrawal snapshots can also track the distant invasion site.
    const bool stationary=(read_cruiser&&!root&&saved.Id!=onward_fleet)||
        (withdrawal&&!root&&!passenger&&!(escort_leg&&saved.Id==onward_fleet));
    const auto expected_planet=stationary?saved.Planet:onward_to;
    if(alive!=(saved.Owner!=-1)||(alive&&(!type||Read<unsigned>(type,0x11c)!=saved.Type||
       Read<int>(unit,0x58)!=saved.Owner||planet_of(unit)!=expected_planet||(!read_cruiser&&!withdrawal&&!root))))
     throw std::runtime_error("Postbattle journey changed a survivor or restored a loss");
    if((withdrawal||read_cruiser)&&root&&(!parent||Read<unsigned char>(parent,0x336)==0xff||
       Read<int>(parent,0x58)!=saved.Owner||collision::Find_Object_By_Id(registry,parent_id)!=parent))
     throw std::runtime_error("Arriving transport has no local fleet");
    std::fprintf(stderr,"Fork onward member: id=%u alive=%u type=%u owner=%d planet=%u parent=%u\n",
     saved.Id,unsigned(alive),saved.Type,saved.Owner,alive?planet_of(unit):0x3fffffu,parent_id);
   }
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork onward arrived: fleet=%u origin=%u destination=%u roots=%llu update=%u\n",
     onward_fleet,onward_from,onward_to,static_cast<unsigned long long>(post_drag.units.size()),updates);
   std::fflush(stderr);
   if(read_cruiser){
    auto* from=collision::Find_Object_By_Id(registry,onward_from);
    auto* to=collision::Find_Object_By_Id(registry,onward_to);
    auto* fleet=collision::Find_Object_By_Id(registry,onward_fleet);
    auto* ship=collision::Find_Object_By_Id(registry,saved_units[1].Id);
    verify_docked(to,fleet,ship,post_drag.commanded_owner);
    auto* source_data=from?Read<void*>(from,0xb8):nullptr;
    const bool returning_home=onward_from==4;
    if(!source_data||(returning_home&&(Read<int>(source_data,0xd0)||Read<int>(source_data,0xe8))))
     throw std::runtime_error("Cruiser departure left an unexpected group on Corellia");
    auto* home=returning_home?to:from;
    const auto offset=read_corellia?22:21;
    const char* phase=returning_home?"returned":"arrived";
    Observe_Shipyard(home,phase);
    Inspect_Recruits(home,saved_units[offset].Id,saved_units[offset+1].Id,phase,0,0,saved_units[2].Id);
    if(read_day)observe_piracy(phase);
    if(returning_home)
     std::fprintf(stderr,"Fork corellia vacated: planet=4 surface=0 orbit=0 update=%u\n",updates);
    std::fprintf(stderr,"Fork cruiser docked: fleet=%u ship=%u planet=%u linked=1 stationary=1 update=%u\n",
      onward_fleet,saved_units[1].Id,onward_to,updates);
    std::fflush(stderr);
   }
   if(settle&&!read_day){observe_piracy("docked");stage=32;}
   else if(hoth_panel||patrol||save_arrival||save_corellia){stage=30;resumed=updates;at_render=renders;}
   else stage=20;
   return;
  }
  if(returning_fleet&&post_drag.arrived&&(!post_drag.queued||!post_drag.departed||post_drag.units!=post_expected||
     post_drag.origin_id!=saved_units.front().Planet||post_drag.target_id!=campaign_return))
   throw std::runtime_error("Campaign return did not move the restored fleet");
  if(!post_drag.arrived)return;
  auto* registry=Read<void*>(mode_now(),0x18);for(auto saved:saved_units){auto* unit=collision::Find_Object_By_Id(registry,saved.Id);if(!unit||Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=saved.Type||Read<int>(unit,0x58)!=saved.Owner||planet_of(unit)!=post_drag.target_id)throw std::runtime_error("Restored ship state differs after UI return travel");}
  static const bool followup=engine::development::Environment("EAW_FORK_LAND_ENCOUNTER")=="1";
  if(land_restore&&followup&&!orbit_cycle){
   if(post_drag.target_id!=destination||!post_drag.departed)throw std::runtime_error("Wrong post-invasion route");
   Verify_Land_Outcome(post_drag.target_id);
   if(!Post_Invasion_Decision(registry,destination,post_drag.commanded_owner,updates))return;
   post_invasion_target=destination;
  }else if(land_cycle){Verify_Land_Outcome(post_drag.target_id);if(Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1||*engine::modes::Manager_Field<int,0x2c>()>0)throw std::runtime_error("Land persistence did not return to an unpaused campaign with an empty land queue");std::fprintf(stderr,"Fork land save load complete: survivors=%llu destroyed=%llu moved_records=%llu full_records=1 no_resurrection=1 onward_travel=1 queue_empty=1 campaign_unpaused=1 update=%u\n",static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),static_cast<unsigned long long>(land_moving.size()),updates);std::fflush(stderr);if(land_restore){
   land_restore_complete=true;
   if(land_owner==land_attacker){
    captured_world_restored=true;
    captured_journey_destination=post_drag.target_id;
   }
   std::fprintf(stderr,"Fork land restore complete: survivors=%llu destroyed=%llu moved_records=%llu full_records=1 no_resurrection=1 onward_travel=1 queue_empty=1 campaign_unpaused=1 update=%u\n",static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),static_cast<unsigned long long>(land_moving.size()),updates);std::fflush(stderr);}engine::graphics::Request_Development_Stage_Capture();}
  if(victory_cycle){if(land_owner!=land_attacker)throw std::runtime_error("Victory onward journey lost captured planet");if(victory_restore){captured_world_restored=true;captured_journey_destination=post_drag.target_id;}std::fprintf(stderr,victory_restore?"Fork land victory restore complete: planet=%u owner=%d survivors=%llu destroyed=%llu moved_records=%llu queue_empty=1 campaign_unpaused=1 update=%u\n":"Fork land victory save load complete: planet=%u owner=%d survivors=%llu destroyed=%llu moved_records=%llu queue_empty=1 campaign_unpaused=1 update=%u\n",land_planet,land_owner,static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),static_cast<unsigned long long>(land_moving.size()),updates);std::fflush(stderr);}
  if(orbit_cycle){
   if(post_drag.target_id!=destination||post_drag.origin_id!=saved_units.front().Planet||!post_drag.departed)
    throw std::runtime_error("Returned fleet did not complete the requested onward journey");
   std::fprintf(stderr,"Fork follow-up reload complete: fresh=%u origin=%u destination=%u ships=%llu survivors=%llu losses=%llu update=%u\n",
    unsigned(orbit_restore),post_drag.origin_id,destination,static_cast<unsigned long long>(saved_units.size()),
    static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),updates);
  }
  if(Save_Pathfinder_Requested())Check_Cross_Pathfinder_Return(registry,post_drag.target_id,updates,"returned");
  if(Cross_Pathfinder_Requested())Check_Cross_Pathfinder_Return(registry,post_drag.target_id,updates);
  stage=20;std::fprintf(stderr,"Fork post-load fleet travel complete: origin=%u destination=%u units=%llu update=%u\n",post_drag.origin_id,post_drag.target_id,static_cast<unsigned long long>(post_expected.size()),updates);
  if(ground_save&&!land_cycle){Verify_Ground_Save();ground_load_complete=true;std::fprintf(stderr,"Fork ground save load complete: root=%u planet=%u records=%llu update=%u\n",ground_saved.Root,ground_saved.Planet,static_cast<unsigned long long>(ground_records.size()),updates);}
  if(conquest_cycle){Verify_Captured_Owner();conquest_load_complete=true;std::fprintf(stderr,conquest_restore?"Fork conquest restore complete: planet=%u ships=%llu update=%u\n":"Fork conquest save load complete: planet=%u ships=%llu update=%u\n",ground_saved.Planet,static_cast<unsigned long long>(saved_units.size()),updates);}
  if(frontier_cycle||frontier_restore){Verify_Frontier_Save();if(frontier_restore)frontier_restore_complete=true;std::fprintf(stderr,frontier_restore?"Fork frontier restore complete: planet=%u selectable=%llu ships=%llu update=%u\n":"Fork frontier save load complete: planet=%u selectable=%llu ships=%llu update=%u\n",ground_saved.Planet,static_cast<unsigned long long>(frontier_records.size()),static_cast<unsigned long long>(saved_units.size()),updates);std::fflush(stderr);}
  if(battle_cycle||battle_restore){Verify_Battle_Units();Verify_Frontier_Save();std::fprintf(stderr,"Fork battle save load complete: survivors=%llu destroyed=%llu selectable=%llu onward_travel=1 update=%u\n",static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),static_cast<unsigned long long>(frontier_records.size()),updates);std::fflush(stderr);}
  if(battle_restore){std::fprintf(stderr,"Fork battle restore complete: survivors=%llu destroyed=%llu selectable=%llu onward_travel=1 update=%u\n",static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),static_cast<unsigned long long>(frontier_records.size()),updates);std::fflush(stderr);}
  if(construction_cycle){
   if(!post_drag.departed||post_drag.origin_id!=saved_units.front().Planet||post_drag.target_id!=land_planet)
    throw std::runtime_error("Missing return to captured planet");
   Check_Captured_Building("returned",updates);
   captured_continuation=construction_reader && engine::development::Background() &&
       engine::development::Environment("EAW_FORK_CAPTURED_CONTINUE")=="1";
   std::fprintf(stderr,"Fork captured campaign complete: fresh=%u origin=%u planet=%u ships=%llu survivors=%llu losses=%llu update=%u\n",
                unsigned(construction_reader),post_drag.origin_id,land_planet,static_cast<unsigned long long>(saved_units.size()),
                static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),updates);
   std::fflush(stderr);
  }
  if(retreat_save.Ready||fresh_retreat){
   if(!post_drag.departed||post_drag.origin_id!=saved_units.front().Planet||post_drag.target_id!=destination)
    throw std::runtime_error("Retreat restore did not complete the reverse journey");
   std::fprintf(stderr,"Fork retreat campaign reload complete: fresh=%u survivors=%llu casualties=%llu origin=%u destination=%u identity_match=1 no_resurrection=1 ui_travel=1 update=%u\n",
                unsigned(fresh_retreat),static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),post_drag.origin_id,destination,updates);
  }
  std::fprintf(stderr,"Fork load game complete: state_match=1 resumed=1 update=%u\n",updates);std::fflush(stderr);
 }

}
}

namespace engine::application {
struct Slice_Source {
 unsigned Root=0,Fleet=0,Planet=0,Requested=0,R2=0,C3=0;
};
static void Probe_Team_Slice(unsigned updates,unsigned renders,const Slice_Source& source,int* result=nullptr);

// Collect_Available_Types_TY uses only the object's owner. A technology
// candidate does not establish the presence of a carrier or a legal mission.
static void Observe_Defend_Technology(void* player,void* planet,void* registry,unsigned updates,Slice_Source* source){
 if(Read<int>(planet,0x58)!=Read<int>(player,0x4c))throw std::runtime_error("Defend technology owner changed");
 game_stl::Vector<void*> types{};
 leaf::Collect_Available_Types_TY(nullptr,&types,planet);
 const auto size=types.size();
 for(auto** it=types.First;it!=types.Last;++it)
  std::fprintf(stderr,"Fork defend tech: update=%u name=%s crc=%u required=%d\n",
       updates,Defend_Name(*it),Read<unsigned>(*it,0x11c),Read<int>(*it,0x89c));
 game_stl::Free_Storage(&types);
 unsigned droids=0,hulls=0;
 auto id=[](void* p){return p?Read<unsigned>(p,0x50):0x3fffffu;};
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2))continue;
  auto* type=Read<void*>(unit,0x298);
  if(!type)continue;
  const auto crc=Read<unsigned>(type,0x11c);
  if(crc!=1039301505u&&crc!=339056437u&&crc!=761102125u)continue;
  if(crc==761102125u)++hulls;else ++droids;
  auto* parent=Read<void*>(unit,0x2b0);
  // A cruiser is itself a fleet member. Only the droids have an extra carrier level.
  auto* group=crc==761102125u?parent:(parent?Read<void*>(parent,0x2b0):nullptr);
  auto* site=group?Read<void*>(group,0x2b0):nullptr;
  const bool fleet=group&&Read<unsigned char>(group,0x336)!=0xff;
  const bool stationary=fleet&&site&&Read<unsigned char>(site,0x335)!=0xff&&Read<int>(site,0x58)==0&&
      Read<int>(parent,0x58)==0&&Read<int>(group,0x58)==0&&!::gameobject::Fleet_Target(nullptr,group);
  if(source&&crc!=761102125u){
   if(!stationary||(source->Root&&source->Root!=id(parent)))
    throw std::runtime_error("Defend mission requires one stationary droid transport");
   auto& member=crc==1039301505u?source->R2:source->C3;
   if(member)throw std::runtime_error("Duplicate Defend droid");
   member=id(unit);
   source->Root=id(parent);source->Fleet=id(group);source->Planet=id(site);
  }
  auto kind=[](void* p){return Defend_Name(p?Read<void*>(p,0x298):nullptr);};
  std::fprintf(stderr,"Fork defend unit: update=%u id=%u name=%s crc=%u parent=%u transport=%s group=%u group_type=%s site=%u world=%s stationary=%u\n",
      updates,id(unit),Defend_Name(type),crc,id(parent),kind(parent),id(group),kind(group),id(site),kind(site),unsigned(stationary));
 }
 std::fprintf(stderr,"Fork defend inventory: update=%u maximum=%d technologies=%zu droids=%u hulls=%u\n",
      updates,Read<int>(player,0x88),size,droids,hulls);
}
// Observe a real Rebel production panel. Never submit an order or modify eligibility.
static void Observe_Defend_Production(void* bar,void* player,void* planet,unsigned updates,Slice_Source* source=nullptr){
 auto* data=Read<void*>(planet,0xb8);
 auto* queues=Read<void*>(planet,0xd0);
 auto* owner=leaf::Get_Cached_Owner_Value_KR(planet);
 if(!data||!queues||!owner||!player||Read<int>(player,0x4c)!=0||Read<int>(owner,4)!=0||
    Read<void*>(bar,0x2150)!=planet||Read<unsigned char>(bar,0x21ac)!=1)
  throw std::runtime_error("Defend survey lost local MonCalimari production");
 auto* station=Read<void*>(data,0x140);
 auto* sets=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(queues)+8);
 std::fprintf(stderr,"Fork defend planet: update=%u id=%u name=%s player=%d raw=%d control=%d original=%d orbital=%d station=%s level=%u surface=%u tech=%d credits=%.2f ground_queue=%d space_queue=%d\n",
    updates,Read<unsigned>(planet,0x50),Defend_Name(Read<void*>(planet,0x298)),Read<int>(player,0x4c),
    Read<int>(planet,0x58),Read<int>(owner,4),Read<int>(owner,0xc),Read<int>(data,0x13c),Defend_Name(station),
    Read<unsigned>(data,0x148),Read<unsigned>(data,0x130),Read<int>(player,0x84),Read<float>(player,0x70),
    sets[0].ActiveCount,sets[1].ActiveCount);
 auto* directory=foundation::Type_Directory_Data();
 const int count=foundation::Type_Directory_Count(directory);
 const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
 unsigned visible=0;
 for(unsigned id=10;id<=last;++id){
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
  auto* node=static_cast<leaf_c::ParentSlotNode*>(widget);
  const int index=static_cast<int>(leaf_c::Root_Slot(node,0));
  if(index<0||index>=count)continue;
  auto* type=foundation::Type_Directory_Element(directory,index);
  if(!type)continue;
  ++visible;
  std::fprintf(stderr,"Fork defend widget: update=%u id=%u index=%d name=%s state=%d reason=%llu\n",
      updates,id,index,Defend_Name(type),Read<int>(widget,0x5f0),static_cast<unsigned long long>(leaf_c::Root_Slot(node,2)));
 }
 // Read the same two lists as the Lua lock API and Can_Produce_Type_WC.
 // Report both level fields in their native order, independent of the first rejection.
 for(int i=0;i<count;++i){
  auto* type=foundation::Type_Directory_Element(directory,i);
  if(!type)continue;
  const auto* name=Defend_Name(type);
  if(std::strcmp(name,"CALAMARI_CRUISER")&&std::strcmp(name,"REBEL_STAR_BASE_4")&&
     std::strcmp(name,"REBEL_STAR_BASE_3")&&std::strcmp(name,"REBEL_X-WING_SQUADRON"))continue;
  int failure=0;
  std::uint64_t detail[6]{};
  const bool allowed=leaf::Can_Produce_Type_WC(player,type,planet,1,0,&failure,detail);
  const bool unlocked=statics::Contains_Pointer<0x1b0,0x1b8>(player,type);
  const bool restricted=statics::Contains_Pointer<0x1c8,0x1d0>(player,type);
  std::fprintf(stderr,"Fork defend option: update=%u index=%d name=%s crc=%u tech=%d level130=%u level148=%u upgrade=%u cost=%u initial_lock=%u unlocked=%u restricted=%u allowed=%u failure=%d need=%llu\n",
    updates,i,name,Read<unsigned>(type,0x11c),Read<int>(type,0x89c),Read<unsigned>(type,0xf0c),
    Read<unsigned>(type,0xf10),Read<unsigned>(type,0x8a0),leaf::Get_Type_Cost_VS(type,planet),
    unsigned(Read<unsigned char>(type,0xc1)),unsigned(unlocked),unsigned(restricted),unsigned(allowed),failure,
    static_cast<unsigned long long>(failure>=1&&failure<=3?detail[0]:0));
 }
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 Observe_Defend_Technology(player,planet,Read<void*>(mode,0x18),updates,source);
 std::fprintf(stderr,"Fork defend panel: update=%u visible=%u mode=1\n",updates,visible);
 std::fflush(stderr);
}
// Return to the original production world using only the map camera and a real object pick.
static bool Aim_Defend_Planet(void* mode,void* bar,void* world,unsigned updates,LPARAM& point){
 static unsigned held=0,last=0;
 if(updates==last)return false;
 last=updates;
 const auto key_up=[](unsigned key){SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);};
 if(!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
    engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode){
  if(held){key_up(held);held=0;}
  return false;
 }
 float x=NAN,y=NAN;
 const bool visible=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(world)+0x78,&x,&y,nullptr);
 if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Invalid MonCalimari projection");
 const unsigned key=y<.17f?VK_UP:y>.57f?VK_DOWN:x>.82f?VK_RIGHT:x<.31f?VK_LEFT:0;
 if(key!=held||updates%60==0)
  std::fprintf(stderr,"Fork dock camera: update=%u x=%.5f y=%.5f key=%u visible=%u\n",updates,x,y,key,unsigned(visible));
 if(held&&held!=key){key_up(held);held=0;return false;}
 if(key){SendMessageA(Current().Window,WM_KEYDOWN,key,1);held=key;return false;}
 if(!visible)return false;
 RECT client{};GetClientRect(Current().Window,&client);
 for(int dy:{0,-12,12,-20,20})for(int dx:{0,-12,12,-20,20}){
  float pixel[]{float(int(x*client.right)+dx),float(int(y*client.bottom)+dy)};
  void* widget=nullptr;void* token=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&widget);
  if(widget||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=world)continue;
  point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  return true;
 }
 return false;
}

// Stop at a real pending space decision. Recheck the two trade neighbors after
// production, since defenses, ownership and fog may all have changed by now.
static bool Probe_Defend_Approach(void* mode,void* bar,void* player,unsigned home,
                                  const std::vector<unsigned>& ships,unsigned updates){
 static Fleet_Drag_Probe trip;
 static unsigned started=updates,held=0,target=0,settled=0;
 static int opponent=-1;
 auto* registry=Read<void*>(mode,0x18);
 auto object=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto* origin=object(home);
 if(!origin||ships.size()!=2||Read<int>(player,0x4c)!=0||Read<int>(origin,0x58)!=0||
    std::strcmp(Defend_Name(Read<void*>(origin,0x298)),"MONCALIMARI"))
  throw std::runtime_error("Defend approach lost home or pair");
 auto release=[](){if(held)SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);held=0;};
 if(updates>started+950){release();throw std::runtime_error("Defend approach timed out before the battle decision");}
 auto hostile=[&](int owner){
  return owner>0&&collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner)&&Read<int*>(player,0x370)[owner]==1;
 };
 auto group=[&](unsigned id,void* expected){
  auto* unit=object(id);
  auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;
  if(!unit||(Read<unsigned>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=0||
     Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=761102125u||
     !fleet||Read<unsigned char>(fleet,0x336)==0xff||Read<int>(fleet,0x58)!=0||
     object(Read<unsigned>(fleet,0x50))!=fleet||Read<void*>(fleet,0x2b0)!=expected||
     (expected==origin&&::gameobject::Fleet_Target(nullptr,fleet)))
   throw std::runtime_error("Defend approach cruiser changed owner, type or location");
  return fleet;
 };
 auto observe=[&](const char* phase,void* world){
  for(auto ship:ships){
   auto* fleet=group(ship,world);
   std::fprintf(stderr,"Fork approach cruiser: phase=%s unit=%u fleet=%u planet=%u owner=0 crc=761102125 update=%u\n",
                phase,ship,Read<unsigned>(fleet,0x50),Read<unsigned>(world,0x50),updates);
  }
 };
 if(!trip.attempted){
  if(!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
     engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode){release();return false;}
  if(!target){
   Trace_Assault_Galaxy(mode,"paired");
   observe("source",origin);
   auto* rows=Read<Planet_Record*>(bar,0xde0);
   auto* graph=engine::modes::Peek_Galactic_Pathfinder();
   if(!graph)throw std::runtime_error("Missing galactic pathfinder");
   // Alderaan's Demise starts with a friendly Shola and no Yavin.
   // Survey the pirate system from the current game, including intermediate
   // stops. Only cross friendly systems on the way to the encounter.
   const bool base=Base_Title();
   const char* destinations[]={base?"NALHUTTA":"SHOLA",base?nullptr:"YAVIN"};
   for(const char* name:destinations){
    if(!name)break;
    void* world=nullptr;
    for(int i=0;i<Read<int>(bar,0xde8);++i){
     auto* candidate=rows[i].Object;
     if(candidate&&!std::strcmp(Defend_Name(Read<void*>(candidate,0x298)),name))world=candidate;
    }
    if(!world)throw std::runtime_error("Missing Defend destination");
    const int owner=Read<int>(world,0x58);
    auto* pack=Read<void*>(world,0xb8);
    const bool known=pack&&Read<unsigned char>(pack,0x2c9);
    unsigned routes=0;
    if(known)for(auto ship:ships){
     const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(group(ship,origin)));
     Search_Request request{player,origin,world,{1,1,1,1,1,1},{}};
     request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;
     request.Flags[1]=request.Flags[2]=gate;
     game_stl::Vector<void*> path{};
     bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>=2&&
        path.First[0]==origin&&path.Last[-1]==world&&engine::modes::Validate_Galactic_Path(graph,&path);
     if(base){
      if(valid)for(auto** step=path.First;step!=path.Last;++step){
       if(!*step||object(Read<unsigned>(*step,0x50))!=*step||
          std::find(path.First,step,*step)!=step||(step+1!=path.Last&&Read<int>(*step,0x58)!=0)){
        valid=false;break;
       }
      }
      std::fprintf(stderr,"Fork approach path: unit=%u fleet=%u valid=%u update=%u worlds=",
                   ship,Read<unsigned>(group(ship,origin),0x50),unsigned(valid),updates);
      if(valid)for(auto** step=path.First;step!=path.Last;++step)
       std::fprintf(stderr,"%s%u",step==path.First?"":",",Read<unsigned>(*step,0x50));
      std::fprintf(stderr,"\n");
     }
     if(valid&&(base||path.size()==2))++routes;
     game_stl::Free_Storage(&path);
    }
    const auto id=Read<unsigned>(world,0x50);
    if(base)std::fprintf(stderr,"Fork approach destination: name=%s planet=%u owner=%d hostile=%u known=%u routes=%u update=%u\n",
                         name,id,owner,unsigned(hostile(owner)),unsigned(known),routes,updates);
    else std::fprintf(stderr,"Fork approach neighbor: name=%s planet=%u owner=%d hostile=%u known=%u direct=%u update=%u\n",
                      name,id,owner,unsigned(hostile(owner)),unsigned(known),routes,updates);
    if(!target&&routes==2&&hostile(owner)){target=id;opponent=owner;}
   }
   std::fflush(stderr);
   if(!target)throw std::runtime_error("No known hostile Defend route for both cruisers");
  }
  auto* world=object(target);
  if(!world||Read<int>(world,0x58)!=opponent||!hostile(opponent)||!Read<unsigned char>(Read<void*>(world,0xb8),0x2c9)){
   release();throw std::runtime_error("Defend route changed during camera motion");
  }
  float x=0,y=0,tx=0,ty=0;
  auto project=[&](void* planet,float& u,float& v){
   leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&u,&v,nullptr);
   if(!std::isfinite(u)||!std::isfinite(v))throw std::runtime_error("Invalid Defend route projection");
  };
  project(origin,x,y);project(world,tx,ty);
  const unsigned key=std::max(y,ty)>.62f?VK_DOWN:std::min(y,ty)<.12f?VK_UP:
                     std::max(x,tx)>.85f?VK_RIGHT:std::min(x,tx)<.17f?VK_LEFT:0;
  if(held!=key||updates%60==0)
   std::fprintf(stderr,"Fork approach camera: origin=%.4f,%.4f target=%.4f,%.4f key=%u update=%u\n",x,y,tx,ty,key,updates);
  if(held&&held!=key){release();settled=updates;return false;}
  if(key){SendMessageA(Current().Window,WM_KEYDOWN,key,1);held=key;return false;}
  if(updates<settled+4)return false;
  const auto lead=Read<unsigned>(group(ships.front(),origin),0x50);
  group(ships.back(),origin);
  Run_Fleet_Drag(updates,trip,nullptr,target,lead);
  if(!trip.stage||trip.origin_id!=home||trip.target_id!=target||trip.commanded_owner!=0||
     !std::includes(trip.units.begin(),trip.units.end(),ships.begin(),ships.end()))
   throw std::runtime_error("Defend orbital widget did not contain both cruisers");
  for(auto id:trip.units)std::fprintf(stderr,"Fork approach root: unit=%u update=%u\n",id,updates);
  std::fflush(stderr);
  return false;
 }
 Run_Fleet_Drag(updates,trip);
 if(!trip.departed||!trip.arrived)return false;
 auto* head=leaf::Get_Item_470_If_Count_Positive_Entry(registry);
 if(!head||Read<int>(registry,0x478)!=1||Read<int>(registry,0x490)||Read<unsigned>(head,0)!=target||
    Read<int>(head,4)!=0||Read<int>(head,8)!=opponent||!hostile(opponent))return false;
 auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
 if(!button||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(button)))return false;
 float pos[4]{},x=0,y=0;
 (*reinterpret_cast<void*(***)(void*,void*)>(button))[10](button,pos);
 if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),pos,&x,&y,nullptr)||
    !(x>0&&x<1&&y>0&&y<1))return false;
 RECT client{};GetClientRect(Current().Window,&client);
 float pixel[]{std::floor(x*client.right),std::floor(y*client.bottom)};
 void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
 if(hit!=button)return false;
 auto* world=object(target);
 if(!world||Read<int>(world,0x58)!=opponent)throw std::runtime_error("Defend encounter owner changed");
 Trace_Assault_Galaxy(mode,"approached");
 observe("arrival",world);
 if(Defend_Tactical())defend_encounter={target,updates,opponent,ships,trip.units};
 std::fprintf(stderr,"Fork approach decision: planet=%u attacker=0 defender=%d roots=%llu widget=565 x=%d y=%d update=%u\n",
              target,opponent,static_cast<unsigned long long>(trip.units.size()),int(pixel[0]),int(pixel[1]),updates);
 std::fflush(stderr);
 engine::graphics::Request_Development_Stage_Capture();
 return true;
}

#include "defend_mine.inl"

void Probe_Fork_Unit_Production(unsigned updates,unsigned renders){
 static const bool enabled=Produce_Frontier_Reinforcement()||(engine::development::Background()&&engine::development::Environment("EAW_FORK_UNIT_PRODUCTION")=="1");
 static const bool post_conquest=Produce_Frontier_Reinforcement()||engine::development::Environment("EAW_FORK_POST_CONQUEST_PRODUCTION")=="1";
 const bool defend=Defend_Survey();
 if(Evacuation_Tartan_Requested()){
  if(defend||enabled||post_conquest||slice_production_crc||
     engine::development::Environment("EAW_FORK_UNIT_CAPACITY_GUARD")=="1"||
     engine::development::Environment("EAW_FORK_PRODUCTION")=="1"||
     engine::development::Environment("EAW_FORK_NEW_UNIT_TRAVEL")=="1")
   throw std::runtime_error("Conflicting evacuation production probes");
  if(!evacuation_order)return;
 }else if(defend?updates<130:((!enabled&&!slice_production_crc)||updates<900||(post_conquest&&!capture_result.Complete)))return;
 static unsigned stage=0,started=0,at_render=0,planet_id=0,new_id=0,finished_at=0;
 static int type_id=-1,category=-1,owner=-1;static void* definition=nullptr;static void* planet=nullptr;static LPARAM point=0;static float credits=0;
 static const bool capacity_guard=engine::development::Environment("EAW_FORK_UNIT_CAPACITY_GUARD")=="1";
 static bool order_event=false;static std::vector<unsigned> prior;
 if(stage==12)return;
 if(stage==11){
  if(renders>at_render+1){
   if(evacuation_order)evacuation_ready=true;
   if(evacuation_order)std::fprintf(stderr,"Fork evacuation escort complete: object=%u update=%u\n",new_id,updates);
   else std::fprintf(stderr,"Fork research delivery complete: object=%u update=%u\n",new_id,updates);
   std::fflush(stderr);stage=12;
  }
  return;
 }
 if(evacuation_order){
  auto* current=*engine::modes::Manager_Field<void*,0x38>();
  auto* panel=engine::ui::Peek_Command_Bar();
  if(!current||*static_cast<void***>(current)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||
     !panel||!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
     !leaf::Current_Pointer(players::Primary_Field<void>())||
     (stage&&Read<void*>(panel,0x2150)!=planet))
   throw std::runtime_error("Evacuation order lost campaign controls");
 }
 if(slice_production_crc&&Handle_Production_Defense(updates,renders))return;
 auto* bar=engine::ui::Peek_Command_Bar();auto* player=leaf::Current_Pointer(players::Primary_Field<void>());auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);
 auto planet_of=[](void* p)->unsigned{for(unsigned depth=0;p&&depth<8;++depth){if(Read<unsigned char>(p,0x335)!=0xff)return Read<unsigned>(p,0x50);p=Read<void*>(p,0x2b0);}return 0x3fffff;};
 auto move_to=[&](unsigned id)->bool{
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget)return false;
  const bool hidden=leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget));std::fprintf(stderr,"Fork unit widget: id=%u kind=%d flags=%u hidden=%u mode=%u\n",id,Read<int>(widget,0xa8),unsigned(Read<unsigned char>(widget,0xc0)),unsigned(hidden),unsigned(Read<unsigned char>(bar,0x21ac)));std::fflush(stderr);if(hidden)return false;
  auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);if(!bounds)return false;RECT client{};GetClientRect(Current().Window,&client);
  // Recovered Pick_Box_XP: center+8, extents+14, scale+30. These are
  // candidate input positions only; the real scene picker must hit this widget.
  const float centre[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)};const float scale=Read<float>(bounds,0x30);
  const float extent[2]{Read<float>(bounds,0x14)*scale,Read<float>(bounds,0x18)*scale};
  constexpr float offsets[]{0.f,-.3f,.3f,-.6f,.6f,-.9f,.9f};
  for(float dy:offsets)for(float dx:offsets){float world[3]{centre[0]+dx*extent[0],centre[1]+dy*extent[1],centre[2]};float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;float pixel[2]{x*client.right,y*client.bottom};if(pixel[0]<1||pixel[1]<1||pixel[0]>=client.right-1||pixel[1]>=client.bottom-1)continue;void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)continue;
   point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;std::fprintf(stderr,"Fork unit widget picking: id=%u x=%.3f y=%.3f hit=1\n",id,pixel[0],pixel[1]);std::fflush(stderr);return true;
  }
  std::fprintf(stderr,"Fork unit widget has no naturally matching hit: id=%u centre=%.3f,%.3f,%.3f extent=%.3f,%.3f\n",id,centre[0],centre[1],centre[2],extent[0],extent[1]);std::fflush(stderr);return false;
 };
 if(defend){
  static Slice_Source source;
  static const bool mission=engine::development::Environment("EAW_FORK_DEFEND_SLICE")=="1";
  if(!bar||!player||slice_production_crc||enabled||post_conquest)
   throw std::runtime_error("Incompatible Defend survey state");
  static const bool dock=engine::development::Environment("EAW_FORK_DEFEND_DOCK")=="1";
  static unsigned target_level=3;
  if(stage==13){
   int result=-1;
   Probe_Team_Slice(updates,renders,source,&result);
   if(result<0)return;
   if(!dock){stage=12;return;}
   if(result!=1){
    std::fprintf(stderr,"Fork dock unavailable: unlocked=%d update=%u\n",result,updates);
    std::fflush(stderr);stage=12;return;
   }
   started=updates;stage=14;return;
  }
  static std::vector<unsigned> delivered;
  if(stage==19){
   if(updates<=started)return;
   if(Probe_Defend_Approach(mode,bar,player,planet_id,delivered,updates))stage=12;
   return;
  }
  if(stage>=14&&stage<=18){
   if(updates>started+400)throw std::runtime_error("Defend return to MonCalimari timed out");
   planet=collision::Find_Object_By_Id(registry,planet_id);
   if(!planet||Read<int>(planet,0x58)!=0||std::strcmp(Defend_Name(Read<void*>(planet,0x298)),"MONCALIMARI"))
    throw std::runtime_error("Defend production planet changed");
   if(stage==14){
    if(updates<=started||!Aim_Defend_Planet(mode,bar,planet,updates,point))return;
    at_render=renders;stage=15;return;
   }
   if(stage==15){
    if(renders<=at_render+1)return;
    float pixel[]{float(LOWORD(point)),float(HIWORD(point))};void* hit=nullptr;void* token=nullptr;
    leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
    if(hit||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet){stage=14;return;}
    SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
    SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
    std::fprintf(stderr,"Fork dock click: planet=%u x=%u y=%u update=%u\n",planet_id,unsigned(LOWORD(point)),unsigned(HIWORD(point)),updates);
    at_render=renders;stage=16;return;
   }
   if(stage==16){
    if(renders<=at_render+4||Read<void*>(bar,0x2150)!=planet)return;
    const auto tab=Read<unsigned char>(bar,0x21ac);
    std::fprintf(stderr,"Fork dock selected: planet=%u mode=%u update=%u\n",planet_id,unsigned(tab),updates);
    if(tab!=1&&!move_to(0x45)&&!move_to(0x47))throw std::runtime_error("Defend return tab unavailable");
    at_render=renders;stage=tab==1?18:17;return;
   }
   if(stage==17){
    if(renders<=at_render+1)return;
    SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
    SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
    at_render=renders;stage=18;return;
   }
   if(renders<=at_render+6||Read<unsigned char>(bar,0x21ac)!=1)return;
   Observe_Defend_Production(bar,player,planet,updates);
   engine::graphics::Request_Development_Stage_Capture();
   target_level=4;stage=4;started=updates;return;
  }
  if(stage==10){
   // Leave slots 1 and 2 to the regular merge and transfer paths. The
   // story transport must leave the aggregate through the real unit grid.
   static Mission_Transfer transfer;
   transfer.Home=source.Planet;transfer.Transport=source.Root;
   if(!transfer.Merged){Probe_Fleet_Merge(updates,nullptr,&transfer);return;}
   if(!Probe_Unit_Transfer(updates,source.Planet,source.Fleet,{source.Root},true,nullptr,false,false,&transfer))return;
   auto* carrier=collision::Find_Object_By_Id(registry,source.Root);
   for(auto id:{source.R2,source.C3}){
    auto* passenger=collision::Find_Object_By_Id(registry,id);
    if(!carrier||!passenger||Read<void*>(passenger,0x2b0)!=carrier)
     throw std::runtime_error("Droid mission lost a passenger");
   }
   source.Fleet=transfer.Detached;stage=13;return;
  }
  if(stage==0){
   planet=Read<void*>(bar,0x2150);
   if(!planet||std::strcmp(Defend_Name(Read<void*>(planet,0x298)),"MONCALIMARI"))return;
   if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
   if(Base_Title()&&Defend_Tactical()){
    static Defend_Mine mine;
    if(!mine.Advance(mode,bar,player,planet,updates,renders,point,move_to))return;
   }
   const auto tab=Read<unsigned char>(bar,0x21ac);
   std::fprintf(stderr,"Fork defend tab: update=%u planet=%u mode=%u\n",updates,Read<unsigned>(planet,0x50),unsigned(tab));
   started=updates;
   if(tab==1){stage=2;at_render=renders;return;}
   if(!move_to(0x45)&&!move_to(0x47))throw std::runtime_error("Defend orbital tab unavailable");
   stage=1;return;
  }
  if(stage==1&&renders>at_render+1){
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   at_render=renders;stage=2;return;
  }
  if(stage==2&&renders>at_render+4&&updates>=started+4&&Read<unsigned char>(bar,0x21ac)==1){
   Observe_Defend_Production(bar,player,planet,updates);
   stage=3;started=updates;return;
  }
  if(stage==3&&updates>=started+60){
   Observe_Defend_Production(bar,player,planet,updates,mission?&source:nullptr);
   std::fprintf(stderr,"Fork defend complete: planet=%u update=%u\n",Read<unsigned>(planet,0x50),updates);
   std::fflush(stderr);
   if(mission){
    if(Base_Title()||engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_HEART_OF_THE_MAW_REBEL"||
       !source.R2||!source.C3||engine::development::Environment("EAW_FORK_DEFEND_UPGRADE")=="1")
     throw std::runtime_error("Missing Defend story team or wrong campaign");
    planet_id=Read<unsigned>(planet,0x50);
    source.Requested=761102125u;
    stage=10;return;
   }
   if(engine::development::Environment("EAW_FORK_DEFEND_UPGRADE")!="1"){stage=12;return;}
   if(!Base_Title()||engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ALDERAANS_DEMISE_REBEL")
    throw std::runtime_error("Unexpected Defend station campaign");
   stage=4;started=updates;return;
  }
  if(stage<4)return;
  auto* pack=Read<void*>(planet,0xb8);
  auto* sets=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(Read<void*>(planet,0xd0))+8);
  auto& space=sets[1];
  const auto frame=Read<unsigned>(mode,0x10);
  static unsigned button=0,price=0,last_frame=0,queued=0;
  static const bool yard=engine::development::Environment("EAW_FORK_DEFEND_YARD")=="1";
  static engine::production::Construction_Record* item=nullptr;
  static const bool build_pair=engine::development::Environment("EAW_FORK_DEFEND_PAIR")=="1";
  if(build_pair){
   static unsigned prior_frame=0,advanced=0,traced=0;
   if(prior_frame!=frame){prior_frame=frame;advanced=updates;}
   if(updates>advanced+900)throw std::runtime_error("Defend campaign stopped advancing");
   if(updates==advanced+120&&updates!=traced){
    traced=updates;
    std::fprintf(stderr,"Fork production paused: frame=%u update=%u mode_pause=%d space=%d land=%d state=%d dialogs=%u input=%u\n",
       frame,updates,*engine::modes::Manager_Field<int,0x2c>(),Read<int>(registry,0x478),Read<int>(registry,0x490),
       Read<int>(registry,0x618),unsigned(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())),unsigned(Current().Input_Enabled));
    engine::graphics::Request_Development_Stage_Capture();
   }
   if(Handle_Production_Defense(updates,renders))return;
  }
  if(Read<void*>(bar,0x2150)!=planet||Read<int>(pack,0x13c)!=0||Read<int>(planet,0x58)!=0||sets[0].ActiveCount||
     Read<int>(player,0x4c)!=0||Read<unsigned char>(bar,0x21ac)!=1)
   throw std::runtime_error("Defend station lost orbital context");
  static bool hull=false;
  auto hulls=[&](){
   std::vector<unsigned> result;
   auto* units=static_cast<DynamicVectorClass<void*>*>(leaf::Collect_Objects_Of_Type_BQ(registry,definition,nullptr));
   for(int i=0;i<units->ActiveCount;++i){
    auto* unit=units->Vector[i];
    if(!unit||Read<void*>(unit,0x298)!=definition||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=0)continue;
    const auto id=Read<unsigned>(unit,0x50);
    auto* group=Read<void*>(unit,0x2b0);
    if(collision::Find_Object_By_Id(registry,id)!=unit||!group||Read<unsigned char>(group,0x336)==0xff||
       Read<int>(group,0x58)!=0||Read<void*>(group,0x2b0)!=planet||::gameobject::Fleet_Target(nullptr,group))
     throw std::runtime_error("Defend cruiser has no stationary local fleet");
    result.push_back(id);
   }
   std::sort(result.begin(),result.end());
   return result;
  };
  const char* kind=hull?"hull":"station";
  if(stage==4){
   if(updates<=started)return;
   if(space.ActiveCount||Read<unsigned>(pack,0x148)!=(hull?4:target_level-1))throw std::runtime_error("Wrong initial Defend station");
   button=last_frame=0;order_event=false;
   const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
   auto* directory=foundation::Type_Directory_Data();
   for(unsigned id=10;id<=last;++id){
    auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
    if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
    const int index=int(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
    if(index<0||index>=foundation::Type_Directory_Count(directory))continue;
    auto* type=foundation::Type_Directory_Element(directory,index);
    if(std::strcmp(Defend_Name(type),hull?"CALAMARI_CRUISER":target_level==3?"REBEL_STAR_BASE_3":"REBEL_STAR_BASE_4"))continue;
    if(button)throw std::runtime_error("Duplicate Defend order widget");
    const auto cost=leaf::Get_Type_Cost_VS(type,planet);
    const float balance=Read<float>(player,0x70);
    const int state=Read<int>(widget,0x5f0);
    const bool eligible=leaf::Can_Produce_Type_WC(player,type,planet,1,0,nullptr,nullptr);
    if(hull){
     static unsigned previous=0;
     if(updates==previous)return;
     previous=updates;
     if(updates==started+1||updates%60==0||(eligible&&state==1&&balance>=cost)){
      std::fprintf(stderr,"Fork cruiser offer: ordinal=%zu update=%u frame=%u price=%u credits=%.6f state=%d allowed=%u\n",
                   delivered.size()+1,updates,frame,cost,balance,state,unsigned(eligible));
      if(yard){
       // Can_Produce_Type_WC checks the price but the HUD separately gates
       // population in Update_Object_Button_WO. Observe both at this offer.
       const auto reason=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),2);
       const auto used=leaf::Sum_Player_Production_PC(registry,0,0);
       const auto total=leaf::Sum_Player_Production_PC(registry,0,1);
       const auto limit=leaf::Count_Player_Population_OW(registry,0);
       const auto required=leaf::Field_Pair_By_Index(type,0);
       const bool fits=leaf::Population_Has_Capacity_PL(registry,type,0,1);
       std::fprintf(stderr,"Fork cruiser capacity: ordinal=%zu update=%u frame=%u planet=%u button=%u reason=%llu used=%d total=%d limit=%d required=%d fits=%u\n",
                    delivered.size()+1,updates,frame,planet_id,id,static_cast<unsigned long long>(reason),
                    used,total,limit,required,unsigned(fits));
       static unsigned captured=0;
       if(state==4&&eligible&&balance>=cost&&captured!=delivered.size()+1){
        captured=unsigned(delivered.size()+1);
        engine::graphics::Request_Development_Stage_Capture();
       }
      }
      std::fflush(stderr);
     }
     if(!eligible||state!=1||balance<cost){
      // The two base-game upgrades use most of the starting balance.
      // After orbital losses, the second hull can take 17 or more payouts.
      const unsigned income_window=yard?(delivered.empty()?16200u:27000u):6000u;
      if(updates>started+income_window)throw std::runtime_error("Cruiser remained unavailable through the income window");
      return;
     }
     if(Read<unsigned>(type,0x11c)!=761102125u||!statics::Contains_Pointer<0x1b0,0x1b8>(player,type))
      throw std::runtime_error("Defend cruiser is not unlocked");
    }else if(!eligible||state!=1)throw std::runtime_error("Defend station upgrade unavailable");
    button=id;type_id=index;definition=type;
   }
   if(!button||!move_to(button))throw std::runtime_error("Defend station widget not pickable");
   if(hull){
    if(hulls()!=delivered)throw std::runtime_error("Defend fleet changed before production");
    Observe_Defend_Production(bar,player,planet,updates);
    started=updates;
   }
   planet_id=Read<unsigned>(planet,0x50);
   price=leaf::Get_Type_Cost_VS(definition,planet);credits=Read<float>(player,0x70);
   std::fprintf(stderr,"Fork %s quote: frame=%u planet=%u button=%u type=%d cost=%u credits=%.2f\n",kind,
       frame,planet_id,button,type_id,price,credits);
   stage=5;return;
  }
  if(stage==5||stage==6){
   if(renders<=at_render+1)return;
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(button));
   float pixel[]{float(LOWORD(point)),float(HIWORD(point))};void* hit=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   if(!widget||hit!=widget||int(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0))!=type_id)
    throw std::runtime_error("Defend station button changed");
   const bool down=stage==5;
   SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,point);
   unsigned matches=0;
   for(auto* e=events::Outgoing_Field<events::Event_Queue>()->First;e;e=e->Next)if(e->Type==7){
    auto* order=static_cast<ProductionEventClass*>(e);
    if(order->Field_0x48==type_id&&order->Field_0x4c==int(planet_id)&&!order->Flag_0x54)++matches;
   }
   std::fprintf(stderr,"Fork %s input: frame=%u render=%u down=%u button=%u x=%u y=%u matches=%u\n",kind,
       frame,renders,unsigned(down),button,unsigned(LOWORD(point)),unsigned(HIWORD(point)),matches);
   order_event|=matches==1;
   if(matches>1||(!down&&!order_event))throw std::runtime_error("Expected station production event");
   at_render=renders;++stage;return;
  }
  if(stage==7){
   if(!space.ActiveCount){
    if(updates>started+60)throw std::runtime_error("Defend station order did not enter the queue");
    return;
   }
   if(space.ActiveCount!=1||!space.Vector||!space.Vector[0])throw std::runtime_error("Unexpected station queue");
   item=space.Vector[0];queued=frame;
   std::fprintf(stderr,"Fork %s debit: frame=%u planet=%u credits=%.2f\n",kind,frame,planet_id,Read<float>(player,0x70));
   stage=8;
  }
  if(stage==8){
   if(space.ActiveCount){
    if(space.ActiveCount!=1||!space.Vector||space.Vector[0]!=item||item->Type!=definition||item->Player!=0||
       item->Building!=int(planet_id)||item->Result)throw std::runtime_error("Changed station construction record");
    const float span=leaf::Pair_Span_Over_Global_Divisor(item->Clock);
    if(!last_frame||frame>=last_frame+30||(frame>last_frame&&span==0.f)){
     if(build_pair&&!last_frame)
      std::fprintf(stderr,"Fork production clock: kind=%s frame=%u base=%u ticks=%u rate=%d\n",
                   kind,frame,item->Clock[0],item->Clock[1],*engine::simulation::Synchronizer_Field<int,0x20>());
     std::fprintf(stderr,"Fork %s construction: frame=%u planet=%u crc=%u player=%u cost=%.2f time=%.6f remaining=%.6f span=%.6f\n",kind,
          frame,planet_id,Read<unsigned>(item->Type,0x11c),item->Player,item->Cost,item->Time,item->Remaining,span);
     std::fflush(stderr);last_frame=frame;
    }
    return;
   }
   item=nullptr;
   if(hull){
    const auto now=hulls();
    if(now.size()!=delivered.size()+1||!std::includes(now.begin(),now.end(),delivered.begin(),delivered.end()))
     throw std::runtime_error("Defend queue ended without one new cruiser");
    const auto id=*std::find_if(now.begin(),now.end(),[&](unsigned value){
     return !std::binary_search(delivered.begin(),delivered.end(),value);
    });
    auto* group=Read<void*>(collision::Find_Object_By_Id(registry,id),0x2b0);
    delivered=now;
    std::fprintf(stderr,"Fork hull delivered: frame=%u planet=%u owner=0 unit=%u fleet=%u credits=%.2f\n",
                 frame,planet_id,id,Read<unsigned>(group,0x50),Read<float>(player,0x70));
    stage=9;started=updates;return;
   }
   if(!last_frame||frame<=queued||Read<void*>(pack,0x140)!=definition||Read<unsigned>(pack,0x148)!=target_level)
    throw std::runtime_error("Defend station construction interrupted");
   std::fprintf(stderr,"Fork station delivered: frame=%u planet=%u level=%u owner=0 credits=%.2f\n",
        frame,planet_id,target_level,Read<float>(player,0x70));
   stage=9;started=updates;return;
  }
  if(stage==9&&updates>=started+10){
   Observe_Defend_Production(bar,player,planet,updates);
   std::fprintf(stderr,"Fork %s complete: frame=%u planet=%u update=%u\n",kind,frame,planet_id,updates);
   if(dock||build_pair)engine::graphics::Request_Development_Stage_Capture();
   if(yard&&target_level==3){
    target_level=4;stage=4;started=updates;
    std::fflush(stderr);return;
   }
   if(yard&&!hull)std::fprintf(stderr,"Fork yard complete: frame=%u planet=%u update=%u\n",frame,planet_id,updates);
   if(build_pair){
    if(dock==yard||bool(Base_Title())!=yard)throw std::runtime_error("Unexpected Defend pair recipe");
    if(hull&&hulls()!=delivered)throw std::runtime_error("Cruiser delivery changed");
    if(delivered.size()==2){
     std::fprintf(stderr,"Fork pair complete: planet=%u first=%u second=%u update=%u\n",
                  planet_id,delivered.front(),delivered.back(),updates);
     started=updates;stage=engine::development::Environment("EAW_FORK_DEFEND_APPROACH")=="1"?19:12;
    }else{
     hull=true;stage=4;started=updates;
    }
   }else stage=12;
   std::fflush(stderr);
  }
  return;
 }
 auto queue=[&](){return reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xd0))+8+category*0x18);};
 auto matches=[&](){for(auto* event=events::Outgoing_Field<events::Event_Queue>()->First;event;event=event->Next)if(event->Type==7){auto* order=static_cast<ProductionEventClass*>(event);if(order->Field_0x48==type_id&&order->Field_0x4c==static_cast<int>(planet_id)&&!order->Flag_0x54)return true;}return false;};
 if(stage&&updates>started+2400)throw std::runtime_error("Unit production exceeded its normal simulation budget");
 if(stage==20&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=21;at_render=renders;return;}
 if(stage==21&&renders>at_render+2){auto* selected=Read<void*>(bar,0x2150);if(!selected||Read<unsigned>(selected,0x50)!=Initial_Fleet_Drag().origin_id)throw std::runtime_error("Post-conquest production planet selection failed");stage=0;return;}
 if(stage==0&&post_conquest){
  auto* selected=Read<void*>(bar,0x2150);auto* origin=collision::Find_Object_By_Id(registry,Initial_Fleet_Drag().origin_id);
  if(!origin||Read<int>(origin,0x58)!=Read<int>(player,0x4c))throw std::runtime_error("Post-conquest production origin is not owned");
  if(selected!=origin){
   if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
   RECT client{};GetClientRect(Current().Window,&client);float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(origin)+0x78,&x,&y,nullptr))throw std::runtime_error("Post-conquest production origin cannot project");float pixel[2]{x*client.right,y*client.bottom};void* token=nullptr;
   if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=origin)throw std::runtime_error("Post-conquest production origin is not naturally pickable");
   point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=20;started=updates;at_render=renders;return;
  }
 }
 if(stage==0){if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;planet=Read<void*>(bar,0x2150);if(!planet||!Read<void*>(planet,0xd0))throw std::runtime_error("Unit production has no actual planet queues");planet_id=Read<unsigned>(planet,0x50);owner=Read<int>(player,0x4c);started=updates;
  if(evacuation_order){
   auto* queues=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xd0))+8);
   if(owner!=1||planet_id!=5||Read<int>(planet,0x58)!=owner||queues[0].ActiveCount||queues[1].ActiveCount)
    throw std::runtime_error("Expected idle Coruscant queues");
  }
  if((slice_production_crc||evacuation_order)&&Read<unsigned char>(bar,0x21ac)==1){stage=3;return;}
  if(!move_to(0x45)&&!move_to(0x47))throw std::runtime_error("Unit production tab is not naturally pickable");stage=1;return;}
 if(stage==1&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=2;at_render=renders;return;}
 if(stage==2){if(Read<unsigned char>(bar,0x21ac)==1&&renders>at_render+2){std::fprintf(stderr,"Fork unit production tab selected: mode=1 planet=%u update=%u\n",planet_id,updates);std::fflush(stderr);stage=3;}else if(renders>at_render+150)throw std::runtime_error("Production tab click did not change the actual mode");return;}
 if(stage==3){
  const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
  for(unsigned id=10;id<=last;++id){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget)continue;const auto candidate=static_cast<int>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));if(candidate<0||candidate>=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0>()))continue;auto* type=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0>(),candidate);if(!type)continue;
   const auto state=Read<int>(widget,0x5f0);const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<char*>(type)+0xf8);int failure=0;std::uint64_t detail[6]{};const bool allowed=leaf::Can_Produce_Type_WC(player,type,planet,1,0,&failure,detail);std::fprintf(stderr,"Fork unit production candidate: type=%d name=%s state=%d allowed=%u failure=%d detail=%llu reason=%llu mobile=%u\n",candidate,name->c_str(),state,unsigned(allowed),failure,static_cast<unsigned long long>(detail[0]),static_cast<unsigned long long>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),2)),unsigned(Read<unsigned char>(type,0x4c)||Read<unsigned char>(type,0x4d)));std::fflush(stderr);if(capacity_guard){if(state!=4||!allowed||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),2)!=1)continue;}else if(state==4||state==5||!allowed||(!Read<unsigned char>(type,0x4c)&&!Read<unsigned char>(type,0x4d)))continue;
   if(evacuation_order&&(Read<unsigned>(type,0x11c)!=3228034957u||std::strcmp(name->c_str(),"TARTAN_PATROL_CRUISER")))continue;
   if(slice_production_crc&&Read<unsigned>(type,0x11c)!=slice_production_crc)continue;
   if(Reinforced_Story_Probe()&&std::strcmp(name->c_str(),"TARTAN_PATROL_CRUISER")!=0)continue;
   category=(Read<unsigned>(type,0xf0c)||leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5f,-1))?0:1;if(queue()->ActiveCount||!move_to(id))continue;definition=type;type_id=candidate;credits=Read<float>(player,0x70);
   auto* old=static_cast<DynamicVectorClass<void*>*>(leaf::Collect_Objects_Of_Type_BQ(registry,definition,nullptr));for(int i=0;i<old->ActiveCount;++i)if(old->Vector[i])prior.push_back(Read<unsigned>(old->Vector[i],0x50));
   if(evacuation_order){
    if(category!=1||matches())throw std::runtime_error("Expected a new orbital order");
    engine::graphics::Request_Development_Stage_Capture();
   }
   if(slice_production_crc){
    engine::graphics::Request_Development_Stage_Capture();
    std::fprintf(stderr,"Fork research production: crc=%u planet=%u widget=%u owner=%d credits=%.6f update=%u\n",
                 slice_production_crc,planet_id,id,owner,credits,updates);
   }
   stage=4;std::fprintf(stderr,"Fork unit production approach: type=%d name=%s category=%d credits=%.2f prior=%llu\n",type_id,name->c_str(),category,credits,static_cast<unsigned long long>(prior.size()));std::fflush(stderr);return;
  }
  if(slice_production_crc){
   std::fprintf(stderr,"Fork research production unavailable: crc=%u planet=%u update=%u\n",slice_production_crc,planet_id,updates);
   std::fflush(stderr);stage=12;return;
  }
  throw std::runtime_error("No naturally eligible pickable mobile-unit production button");
 }
 if(stage==4&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);order_event=matches();stage=5;at_render=renders;return;}
 if(stage==5&&renders>at_render){SendMessageA(Current().Window,WM_LBUTTONUP,0,point);if(capacity_guard){if(order_event||matches())throw std::runtime_error("Population-disabled button emitted a production event");}else if(!order_event&&!matches())throw std::runtime_error("Unit production click did not queue the real matching type7 event");stage=6;return;}
 if(stage==6&&capacity_guard){if(queue()->ActiveCount||Read<float>(player,0x70)!=credits||matches())throw std::runtime_error("Population-disabled click changed queue or credits");finished_at=updates;stage=8;return;}
 if(stage==6){if(queue()->ActiveCount==1){auto* item=static_cast<engine::production::Construction_Record*>(queue()->Vector[0]);if(item->Type!=definition||item->Building!=static_cast<int>(planet_id)||item->Player!=static_cast<unsigned>(owner))throw std::runtime_error("Unit production record differs from the actual order");const auto charged=Read<float>(player,0x70);if(!Read<unsigned char>(player,0x62)&&!(charged<credits))throw std::runtime_error("Unit production did not charge player credits");
  if(evacuation_order){
   if(!(item->Cost>0&&item->Time>0&&std::abs((credits-charged)-item->Cost)<0.01f))
    throw std::runtime_error("Evacuation order debit differs from actual cost");
   Observe_Shipyard(planet,"evac_ordered");
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(slice_production_crc){
   Observe_Shipyard(planet,"research_order");
   if(engine::development::Environment("EAW_FORK_GUNSHIP")=="save")finished_at=updates+90;
   engine::graphics::Request_Development_Stage_Capture();
  }
  std::fprintf(stderr,"Fork unit production queue verified: type=%d cost=%.2f time=%.2f credits=%.2f update=%u\n",type_id,item->Cost,item->Time,charged,updates);std::fflush(stderr);stage=7;}return;}
 if(stage==7&&slice_production_crc&&finished_at&&engine::development::Environment("EAW_FORK_GUNSHIP")=="save"){
  if(queue()->ActiveCount!=1)throw std::runtime_error("No pending order to save");
  if(updates>=finished_at){gunship_save_ready=true;stage=12;}
  return;
 }
 if(stage==7){if(queue()->ActiveCount)return;if(!finished_at)finished_at=updates;auto* units=static_cast<DynamicVectorClass<void*>*>(leaf::Collect_Objects_Of_Type_BQ(registry,definition,nullptr));for(int i=0;i<units->ActiveCount;++i){auto* unit=units->Vector[i];if(!unit||Read<void*>(unit,0x298)!=definition||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=owner||planet_of(unit)!=planet_id)continue;const auto id=Read<unsigned>(unit,0x50);if(std::find(prior.begin(),prior.end(),id)!=prior.end())continue;if(collision::Find_Object_By_Id(registry,id)!=unit)throw std::runtime_error("Produced unit has no live registry identity");new_id=id;finished_at=updates;stage=8;std::fprintf(stderr,"Fork unit production created: type=%d new_object=%u owner=%d planet=%u update=%u\n",type_id,id,owner,planet_id,updates);std::fflush(stderr);return;}if(updates>finished_at+120)throw std::runtime_error("Unit queue cleared without the expected new live owned unit");return;}
 if(stage==8&&updates>=finished_at+5){if(!move_to(0x46)&&!move_to(0x47))throw std::runtime_error("Production return tab is not naturally pickable");stage=9;return;}
 if(stage==9&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=10;at_render=renders;return;}
 if(stage==10&&capacity_guard&&Read<unsigned char>(bar,0x21ac)==0&&renders>at_render+2){if(queue()->ActiveCount||Read<float>(player,0x70)!=credits||matches())throw std::runtime_error("Population-disabled order changed state after tab return");stage=12;std::fprintf(stderr,"Fork unit production capacity guard complete: ui_tabs=1 disabled_click=1 no_order=1 unchanged_credits=1 type=%d update=%u\n",type_id,updates);std::fflush(stderr);return;}
 if(stage==10){if(Read<unsigned char>(bar,0x21ac)==0&&renders>at_render+2){auto* unit=collision::Find_Object_By_Id(registry,new_id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<void*>(unit,0x298)!=definition||Read<int>(unit,0x58)!=owner||planet_of(unit)!=planet_id)throw std::runtime_error("Produced unit did not persist through normal updates and tab return");
   if(evacuation_order){
    auto* fleet=Read<void*>(unit,0x2b0);
    if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||Read<void*>(fleet,0x2b0)!=planet||
       Read<int>(fleet,0x58)!=owner||::gameobject::Fleet_Target(nullptr,fleet)||queue()->ActiveCount)
     throw std::runtime_error("New escort did not settle in friendly orbit");
    evacuation_delivery_fleet=Read<unsigned>(fleet,0x50);
    Observe_Shipyard(planet,"evac_delivered");
    std::fprintf(stderr,"Fork evacuation escort delivered: planet=5 ship=%u fleet=%u frame=%u update=%u\n",
       new_id,Read<unsigned>(fleet,0x50),Read<unsigned>(mode,0x10),updates);
    engine::graphics::Request_Development_Stage_Capture();
   }
   if(slice_production_crc){
    Observe_Shipyard(planet,"manufactured");
    Trace_Assault_Galaxy(mode,"manufactured");
    Trace_Technologies("manufactured");
    Trace_Hero_Timers(registry,"manufactured");
    engine::graphics::Request_Development_Stage_Capture();
   }
   stage=(slice_production_crc||evacuation_order)?11:12;at_render=renders;produced_result={true,false,new_id,Read<unsigned>(definition,0x11c),planet_id,0,owner};
   std::fprintf(stderr,"Fork unit production complete: ui_tabs=1 native_queue=1 new_unit=1 persisted=1 type=%d object=%u update=%u\n",type_id,new_id,updates);std::fflush(stderr);}else if(renders>at_render+150)throw std::runtime_error("Production return tab did not restore its actual mode");}
}
}

namespace engine::application {
// Use the actual passenger pair to locate their common carrier. The planet
// that owns a return timer may have changed hands by the time it expires.
void Probe_Droid_Return(unsigned updates,unsigned renders,bool after_battle){
 if(!Probe_Hero_Return(updates,renders,droids_type))return;
 static const bool land=engine::development::Environment("EAW_FORK_DROID_LANDING")=="1";
 if(!land)return;
 static unsigned started=updates,held=0,hover=0,clicked=0,finished=0;
 static LPARAM point=0;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 if(finished){
  if(finished!=~0u&&renders>finished+1){
   std::fprintf(stderr,"Fork droid controls complete: transport=%u planet=%u update=%u\n",
                ground_result.Root,ground_result.Planet,updates);
   std::fflush(stderr);finished=~0u;
   if(after_battle&&engine::development::Environment("EAW_FORK_DROID_GARRISON")=="save"){
    // The battle reader dispatches the ordinary save dialog on subsequent
    // renders once the tracked roster is published. Keep the planet last.
    ground_saved={0x46534731,ground_result.Root,ground_result.Planet,0};
    ground_records=Ground_Records(ground_saved.Root);
    Verify_Ground_Save();
    if(ground_records.size()!=3||arrival_landing.Company.size()!=3)
     throw std::runtime_error("Expected one grounded transport carrying the returned pair");
    unsigned ids[]{ground_records[0].Id,ground_records[1].Id,ground_records[2].Id,ground_saved.Planet};
    Begin_Postbattle_Save(ids,4);
   }
  }
  return;
 }
 if(arrival_landing.Transport){
  if(!ground_result.Complete){
   // The ordinary campaign diagnostics already call this after the save
   // dialog. A resumed tactical reader owns its own render callback.
   if(after_battle)Probe_Fork_Ground_Transport(updates,renders);
   return;
  }
  auto* carrier=collision::Find_Object_By_Id(registry,ground_result.Root);
  if(!carrier)throw std::runtime_error("Landed droid carrier disappeared");
  std::vector<unsigned> passengers;
  Collect_Passengers(registry,carrier,passengers,"droid_ground","surface");
  Trace_Assault_Galaxy(mode,"droid_ground");
  Trace_Hero_Timers(registry,"droid_ground");
  engine::graphics::Request_Development_Stage_Capture();
  finished=renders;return;
 }
 if(Handle_Production_Defense(updates,renders))return;
 if(updates>started+450)throw std::runtime_error("Droid landing could not select its planet");
 void* carrier=nullptr;
 unsigned count=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2))continue;
  auto* type=Read<void*>(unit,0x298);
  if(!type)continue;
  const auto crc=Read<unsigned>(type,0x11c);
  if(crc!=1039301505u&&crc!=339056437u)continue; // DROID_R2D2, DROID_C3P0
  auto* root=Read<void*>(unit,0x2b0);
  if(!root||(carrier&&carrier!=root))throw std::runtime_error("Droids no longer share a transport");
  carrier=root;++count;
 }
 auto* fleet=carrier?Read<void*>(carrier,0x2b0):nullptr;
 auto* site=fleet?Read<void*>(fleet,0x2b0):nullptr;
 if(count!=2||!site||Read<unsigned char>(site,0x335)==0xff||Read<unsigned char>(fleet,0x336)==0xff||
    Read<int>(site,0x58)!=0||Read<int>(fleet,0x58)!=0||Read<int>(carrier,0x58)!=0||::gameobject::Fleet_Target(nullptr,fleet))
  throw std::runtime_error("Droid return is not a stationary local orbital transport");
 auto* bar=engine::ui::Peek_Command_Bar();
 if(!bar||!Current().Input_Enabled||Read<int>(bar,0x211c)!=1)return;
 if(clicked){
  if(updates<=clicked)return;
  if(Read<void*>(bar,0x2150)!=site)throw std::runtime_error("Droid planet selection failed");
  const unsigned root=Read<unsigned>(carrier,0x50),planet=Read<unsigned>(site,0x50);
  std::vector<unsigned> passengers;
  Collect_Passengers(registry,carrier,passengers,"droid_orbit","orbit");
  arrival_landing={root,planet,updates,Ground_Records(root),static_cast<unsigned>(point)};
  std::fprintf(stderr,"Fork droid landing selected: planet=%u fleet=%u transport=%u update=%u\n",
               planet,Read<unsigned>(fleet,0x50),root,updates);
  std::fflush(stderr);return;
 }
 if(hover){
  if(updates<=hover)return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  clicked=updates;return;
 }
 RECT client{};GetClientRect(Current().Window,&client);
 float x=0,y=0;
 const bool visible=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(site)+0x78,&x,&y,nullptr);
 if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Invalid droid planet projection");
 x*=client.right;y*=client.bottom;
 const unsigned key=y<110?VK_UP:y>client.bottom*.62f?VK_DOWN:x>client.right-145?VK_RIGHT:x<300?VK_LEFT:0;
 if(held&&key!=held){SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);held=0;return;}
 if(key){SendMessageA(Current().Window,WM_KEYDOWN,key,1);held=key;return;}
 if(!visible)return;
 // The garrison icon can cover the planet center. Only click an exposed
 // part of the same planet and keep that pixel for the wheel gesture.
 for(int dy:{0,-12,12,-20,20})for(int dx:{0,-12,12,-20,20}){
  float pixel[2]{float(int(x)+dx),float(int(y)+dy)};
  void* token=nullptr;void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(hit||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=site)continue;
  point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  std::fprintf(stderr,"Fork droid planet pick: planet=%u x=%u y=%u update=%u\n",
               Read<unsigned>(site,0x50),unsigned(LOWORD(point)),unsigned(HIWORD(point)),updates);
  hover=updates;return;
 }
}
void Probe_Fork_Ground_Transport(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_GROUND_TRANSPORT")=="1";
 const bool landing=arrival_landing.Transport!=0;
 static const bool automatic=engine::development::Background()&&engine::development::Environment("EAW_FORK_AUTO_LAND")=="1";
 const bool homecoming=landing&&arrival_landing.Transport==829&&arrival_landing.Planet==13;
 if((!enabled&&!landing)||(!homecoming&&updates<900))return;
 static unsigned stage=0,started=0,at_render=0,unit_id=0,planet_id=0,type_hash=0,boarded=0;static int owner=-1;
 static int surface_before=-1;
 static Fleet_Drag_Probe return_fleet;static unsigned transport_fleet=0x3fffff;
 static void* source=nullptr;static unsigned landing_slot=0;static LPARAM point=0;static float source_pixel[2]{};static bool queued=false;
 if(stage==10)return;
 auto* bar=engine::ui::Peek_Command_Bar();auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);
 auto move=[&](const float* pixel,WPARAM held){point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,held,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;};
 auto pick=[&](void* widget,float* pixel)->bool{
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return false;
  RECT client{};GetClientRect(Current().Window,&client);for(unsigned bounds_slot:{76u,77u}){auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[bounds_slot](widget);if(!bounds)continue;
  const float scale=Read<float>(bounds,0x30);constexpr float offsets[]{0.f,-.3f,.3f,-.6f,.6f,-.9f,.9f};
  for(float dy:offsets)for(float dx:offsets){float world[3]{Read<float>(bounds,8)+dx*Read<float>(bounds,0x14)*scale,Read<float>(bounds,12)+dy*Read<float>(bounds,0x18)*scale,Read<float>(bounds,16)};float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;pixel[0]=x*client.right;pixel[1]=y*client.bottom;if(pixel[0]<1||pixel[1]<1||pixel[0]>=client.right-1||pixel[1]>=client.bottom-1)continue;void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit==widget){std::fprintf(stderr,"Fork ground widget picked: id=%d bounds=%u x=%.3f y=%.3f\n",Read<int>(widget,0xa8),bounds_slot,pixel[0],pixel[1]);std::fflush(stderr);return true;}}}return false;
 };
 // The input fix keeps the initial ship drag from accidentally embarking
 // ground units. Prepare transports explicitly through the normal galaxy UI.
 static bool preparing_transport=false;
 auto prepare_transport=[&](){
  static unsigned step=0,began=0,at=0;static void* widget=nullptr;static std::vector<unsigned> roots;
  auto* home=collision::Find_Object_By_Id(registry,Initial_Fleet_Drag().origin_id);auto* destination=collision::Find_Object_By_Id(registry,Initial_Fleet_Drag().target_id);
  if(!home||!destination)throw std::runtime_error("Transport preparation lost its actual planets");
  if(step&&updates>began+400)throw std::runtime_error("Transport preparation exceeded normal update budget");
  if(step==0){
   if(camera->Mode||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
   auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(home,0xb8))+0xd8);
   if(!surface->ActiveCount)throw std::runtime_error("Transport preparation has neither transports nor surface troops");
   for(int i=0;i<surface->ActiveCount;++i)roots.push_back(Read<unsigned>(surface->Vector[i],0x50));
   auto* rows=Read<Planet_Record*>(bar,0xde0);for(int i=0;i<Read<int>(bar,0xde8);++i)if(rows[i].Object==home)for(int slot=0;slot<19;++slot){auto* w=Read<void*>(&rows[i],0xe8+slot*8);if(!w||Read<int>(w,0xa8)!=0x202||!pick(w,source_pixel))continue;widget=w;move(source_pixel,0);began=updates;at=renders;step=1;return;}
   throw std::runtime_error("Transport preparation has no pickable ground aggregate");
  }
  if(step==1&&renders>at+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);if(Read<void*>(bar,0x2160)!=widget)throw std::runtime_error("Transport preparation did not select ground aggregate");float offset[2]{source_pixel[0]+20.f,source_pixel[1]+20.f};move(offset,MK_LBUTTON);at=renders;step=2;return;}
  if(step==2&&renders>at+2){RECT client{};GetClientRect(Current().Window,&client);float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(destination)+0x78,&x,&y,nullptr))throw std::runtime_error("Transport destination cannot project");constexpr float offsets[]{0.f,-8.f,8.f,-16.f,16.f,-24.f,24.f,-32.f,32.f};for(float dy:offsets)for(float dx:offsets){float pixel[2]{x*client.right+dx,y*client.bottom+dy};void* hit=nullptr;void* token=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=destination)continue;move(pixel,MK_LBUTTON);at=renders;step=3;return;}throw std::runtime_error("Transport destination has no exposed planet mesh");}
  if(step==3&&renders>at+2){if(Read<void*>(bar,0x21a0)||Read<void*>(bar,0x2030)!=destination)throw std::runtime_error("Transport preparation lost actual destination hover");auto* queue=events::Outgoing_Field<events::Event_Queue>();auto* before=queue->Last;SendMessageA(Current().Window,WM_LBUTTONUP,0,point);if(queue->Last==before)throw std::runtime_error("Transport preparation emitted no actual order");step=4;return;}
  if(step==4){void* fleet=nullptr;for(auto id:roots){auto* unit=collision::Find_Object_By_Id(registry,id);auto* parent=unit?Read<void*>(unit,0x2b0):nullptr;if(!parent||Read<unsigned char>(parent,0x336)==0xff||::gameobject::Fleet_Target(nullptr,parent)||Read<void*>(parent,0x2b0)!=destination)return;if(fleet&&fleet!=parent)throw std::runtime_error("Prepared ground roots did not share actual transport fleet");fleet=parent;}auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(home,0xb8))+0xd8);if(surface->ActiveCount)throw std::runtime_error("Prepared troops remained on source surface");transport_fleet=Read<unsigned>(fleet,0x50);step=5;preparing_transport=false;std::fprintf(stderr,"Fork ground transport prepared: origin=%u destination=%u roots=%llu fleet=%u actual_ui_embark_travel=1 update=%u\n",Initial_Fleet_Drag().origin_id,Initial_Fleet_Drag().target_id,static_cast<unsigned long long>(roots.size()),transport_fleet,updates);std::fflush(stderr);}
 };
 if(preparing_transport){prepare_transport();return;}
 if(!landing&&!return_fleet.arrived){
  if(transport_fleet==0x3fffff){const auto local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());const float zero[3]{};auto* objects=static_cast<Object_List*>(leaf::Filter_Objects_KX(registry,-1,-1,-1,zero,0.f,INT_MAX,-1));
   if(objects)for(int i=0;i<objects->Count;++i){auto* unit=objects->Data[i];if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&2)||Read<unsigned char>(unit,0x337)==0xff)continue;auto* fleet=Read<void*>(unit,0x2b0);if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||::gameobject::Fleet_Target(nullptr,fleet))continue;auto* planet=Read<void*>(fleet,0x2b0);if(!planet||Read<unsigned char>(planet,0x335)==0xff)continue;transport_fleet=Read<unsigned>(fleet,0x50);if(Read<unsigned>(planet,0x50)==Initial_Fleet_Drag().origin_id){return_fleet.arrived=true;std::fprintf(stderr,"Fork ground transport already home: fleet=%u planet=%u update=%u\n",transport_fleet,Initial_Fleet_Drag().origin_id,updates);std::fflush(stderr);}break;}
   if(transport_fleet==0x3fffff){preparing_transport=true;prepare_transport();return;}
   std::fprintf(stderr,"Fork ground transport return fleet: id=%u destination=%u update=%u\n",transport_fleet,Initial_Fleet_Drag().origin_id,updates);std::fflush(stderr);
  }
  if(!return_fleet.arrived){Run_Fleet_Drag(updates,return_fleet,nullptr,Initial_Fleet_Drag().origin_id,transport_fleet);return;}
 }
 if(landing&&updates>arrival_landing.Started+450)throw std::runtime_error("Restored transport landing timed out");
 if(stage&&updates>started+400)throw std::runtime_error("Ground transport exceeded its normal-update budget");
 if(stage==0){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||camera->Mode)return;
  auto* planet=Read<void*>(bar,0x2150);if(!planet)throw std::runtime_error("Ground transport has no selected planet");planet_id=Read<unsigned>(planet,0x50);owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());if(Read<int>(planet,0x58)!=owner)throw std::runtime_error("Ground transport selected planet is not owned");
  if(landing&&planet_id!=arrival_landing.Planet)throw std::runtime_error("Landing selection changed");
  if(automatic){
   // Exercise the same friendly fleet behavior used at the end of a move.
   // This separate probe has no panel gesture or outgoing player command.
   if(!landing||planet_id!=4||arrival_landing.Transport!=77||last_company_fleet==0x3fffff||
      arrival_landing.Company.size()!=19||owner!=1)
    throw std::runtime_error("Automatic landing requires the single Corellia transport");
   auto* fleet=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(registry,last_company_fleet));
   auto* unit=collision::Find_Object_By_Id(registry,arrival_landing.Transport);
   auto* data=Read<void*>(planet,0xb8);
   surface_before=data?Read<int>(data,0xe8):-1;
   if(!fleet||!fleet->FleetData||!unit||Read<void*>(unit,0x2b0)!=fleet||Read<int>(unit,0x58)!=owner||
      fleet->Unknown2B0!=planet||fleet->OwnerIndex!=owner||surface_before!=0||Read<int>(data,0xd0)!=1||
      ::gameobject::Fleet_Target(nullptr,fleet)||*engine::modes::Manager_Field<int,0x2c>())
    throw std::runtime_error("Invalid automatic landing source");
   auto* behavior=fleet->Get_Interface(4);
   unit_id=arrival_landing.Transport;
   type_hash=Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(unit),0x11c);
   std::fprintf(stderr,"Fork automatic landing requested: planet=%u fleet=%u root=%u surface=%d update=%u\n",
                planet_id,last_company_fleet,unit_id,surface_before,updates);
   if(!behavior||!leaf::Dispatch_Planet_Fleet_Events_QT(behavior,fleet)||Read<void*>(unit,0x2b0)!=planet)
    throw std::runtime_error("Fleet behavior did not land the company");
   started=boarded=updates;
   stage=17;
   return;
  }
  if(arrival_landing.PickedPoint){
   float pixel[2]{float(LOWORD(arrival_landing.PickedPoint)),float(HIWORD(arrival_landing.PickedPoint))};
   void* token=nullptr;
   if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)
    throw std::runtime_error("Landing lost the selected planet before zoom");
   move(pixel,0);started=updates;stage=1;return;
  }
  RECT client{};GetClientRect(Current().Window,&client);float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr))throw std::runtime_error("Ground transport planet cannot project");float pixel[2]{x*client.right,y*client.bottom};void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)throw std::runtime_error("Ground transport planet is not naturally pickable");move(pixel,0);started=updates;stage=1;return;
 }
 if(stage==1&&renders>at_render+1){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),point);stage=2;at_render=renders;return;}
 if(stage==2){if(camera->Mode==3&&camera->Focus&&Read<unsigned>(camera->Focus,0x50)==planet_id&&renders>at_render+5){stage=11;at_render=renders;engine::graphics::Request_Development_Stage_Capture();std::fprintf(stderr,"Fork ground transport planet focused: planet=%u update=%u\n",planet_id,updates);std::fflush(stderr);}return;}
 // A second ordinary wheel-in invokes Refresh_Campaign_Selection_AAO's
 // native mode3 -> Open_Planet_Ground_Panel_XL path, including every guard.
 if(stage==11&&renders>at_render+3){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),point);stage=13;at_render=renders;return;}
 if(stage==13&&Read<unsigned char>(bar,0x2a34)&&renders>at_render+5){stage=3;at_render=renders;engine::graphics::Request_Development_Stage_Capture();std::fprintf(stderr,"Fork ground transport panel opened: native_modal=1 update=%u\n",updates);std::fflush(stderr);return;}
 if(stage==3&&renders>at_render+5){
  auto* selected=Read<void*>(bar,0x2150);auto* data=selected?Read<void*>(selected,0xb8):nullptr;surface_before=data?Read<int>(data,0xe8):-1;
  std::fprintf(stderr,"Fork ground planet inventory: planet=%u fleets=%d surface=%d buildings=%d\n",planet_id,data?Read<int>(data,0xd0):-1,data?Read<int>(data,0xe8):-1,data?Read<int>(data,0x160):-1);
  const float zero[3]{};auto* all=static_cast<Object_List*>(leaf::Filter_Objects_KX(registry,-1,-1,-1,zero,0.f,INT_MAX,-1));
  if(all)for(int i=0;i<all->Count;++i){auto* object=all->Data[i];if(!object||Read<int>(object,0x58)!=owner||(Read<unsigned char>(object,0x3a0)&2))continue;auto* type=Read<void*>(object,0x298);auto* parent=Read<void*>(object,0x2b0);const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<char*>(type)+0xf8);std::fprintf(stderr,"Fork ground owned object: id=%u name=%s parent=%u flags335_338=%u,%u,%u,%u\n",Read<unsigned>(object,0x50),name->c_str(),parent?Read<unsigned>(parent,0x50):0x3fffff,unsigned(Read<unsigned char>(object,0x335)),unsigned(Read<unsigned char>(object,0x336)),unsigned(Read<unsigned char>(object,0x337)),unsigned(Read<unsigned char>(object,0x338)));}
  std::fflush(stderr);
  for(unsigned id=0x2cb;id<=0x2de;++id){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget)continue;auto raw=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0);auto* object=reinterpret_cast<void*>(raw);const bool hidden=leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget));std::fprintf(stderr,"Fork ground transport widget: id=%u hidden=%u flags=%u object=%p\n",id,unsigned(hidden),unsigned(Read<unsigned char>(widget,0xc0)),object);std::fflush(stderr);if(hidden||!object||raw==~std::uintptr_t{0}||(Read<unsigned char>(widget,0xc0)&4))continue;
   const auto candidate=Read<unsigned>(object,0x50);
   if(collision::Find_Object_By_Id(registry,candidate)!=object||Read<int>(object,0x58)!=owner||(Read<unsigned char>(object,0x3a0)&2)||Read<unsigned char>(object,0x337)==0xff)continue;auto* parent=Read<void*>(object,0x2b0);if(!parent||Read<unsigned char>(parent,0x336)==0xff)continue;bool local=false;for(unsigned depth=0;parent&&depth<8;++depth){if(Read<unsigned char>(parent,0x335)!=0xff){local=Read<unsigned>(parent,0x50)==planet_id;break;}parent=Read<void*>(parent,0x2b0);}if(!local)continue;
   // The ground panel groups transports by the same display type used in
   // leaf_aag. Only the representative of each stack has a pickable icon.
   if(landing&&candidate!=arrival_landing.Transport){
    if(engine::development::Environment("EAW_FORK_LAND_STACK")!="1")continue;
    auto* requested=collision::Find_Object_By_Id(registry,arrival_landing.Transport);
    if(!requested||Read<void*>(requested,0x2b0)!=Read<void*>(object,0x2b0))continue;
    auto* key=leaf::Tail_To_1403973b0_If_Nonnull(bar,requested);
    if(!key||key!=leaf::Tail_To_1403973b0_If_Nonnull(bar,object))continue;
    auto company=Ground_Records(candidate);
    if(company.size()!=arrival_landing.Company.size())throw std::runtime_error("Stack representative differs in size");
    std::fprintf(stderr,"Fork arrival stack representative: requested=%u actual=%u widget=%u records=%llu update=%u\n",
       arrival_landing.Transport,candidate,id,static_cast<unsigned long long>(company.size()),updates);
    arrival_landing.Transport=candidate;
    arrival_landing.Company=std::move(company);
   }
   if(!pick(widget,source_pixel))continue;
   if(!landing_inventory.empty()){
    // Inspect the group that actually owns the icon after the panel opens.
    auto* fleet=Read<void*>(object,0x2b0);
    if(!fleet||Read<void*>(fleet,0x2b0)!=selected||::gameobject::Fleet_Target(nullptr,fleet))
     throw std::runtime_error("Landing transport is not stationary in orbit");
    const auto group=Read<unsigned>(fleet,0x50);
    for(const auto& row:Ground_Records(group))if(row.Id!=group)merged_cargo.push_back(row);
    if(merged_cargo.size()<=arrival_landing.Company.size())throw std::runtime_error("Missing landing escort");
    std::fprintf(stderr,"Fork landing group: planet=%u previous=%u current=%u records=%llu\n",
       planet_id,arrival_landing.Company.front().Parent,group,static_cast<unsigned long long>(merged_cargo.size()));
    arrival_landing.Company.front().Parent=group;
   }
   source=widget;unit_id=candidate;type_hash=Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(object),0x11c);move(source_pixel,0);stage=4;std::fprintf(stderr,"Fork ground transport source: widget=%u object=%u planet=%u update=%u\n",id,unit_id,planet_id,updates);std::fflush(stderr);return;
  }
  throw std::runtime_error("Ground landing found no naturally pickable live owned orbital squad");
 }
 if(stage==4&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);if(Read<void*>(bar,0x2160)!=source)throw std::runtime_error("Ground transport down did not select its actual squad widget");stage=5;at_render=renders;engine::graphics::Request_Development_Stage_Capture();return;}
 if(stage==5&&renders>at_render+1){
  // A story reward can leave troops on the surface. Dropping on an
  // occupied marker exchanges units instead of increasing the garrison.
  for(unsigned id=0x32f;id<=0x338;++id){
   auto* target=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!target||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(target),0))continue;
   float pixel[2]{};if(!pick(target,pixel))continue;
   landing_slot=id;
   std::fprintf(stderr,"Fork ground transport orbital target: widget=%u root=%llu flags=%u update=%u\n",id,static_cast<unsigned long long>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(target),0)),unsigned(Read<unsigned char>(target,0xc0)),updates);std::fflush(stderr);move(pixel,MK_LBUTTON);stage=6;return;}
  if(renders>at_render+150)throw std::runtime_error("Ground landing has no naturally pickable surface target");return;
 }
 if(stage==6&&renders>at_render+2){
  auto* target=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(landing_slot));
  float pixel[2]{float(LOWORD(point)),float(HIWORD(point))};void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(!target||hit!=target||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(target),0))
   throw std::runtime_error("Ground landing lost its empty surface marker before release");
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();auto* before=outgoing->Last;SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  if(last_company_fleet!=0x3fffff||engine::development::Environment("EAW_FORK_DROID_LANDING")=="1")for(auto* e=before?before->Next:outgoing->First;e;e=e->Next){
   if(e->Type!=8)continue;
   auto* order=static_cast<FleetManagementEventClass*>(e);
   std::fprintf(stderr,"Fork landing order: player=%d operation=%d planet=%d fleet=%d unit=%d update=%u\n",
     e->PlayerID,order->Operation,order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,updates);
  }
  for(auto* e=outgoing->First;e;e=e->Next)std::fprintf(stderr,"Fork ground transport outgoing event: type=%d player=%d update=%u\n",e->Type,e->PlayerID,updates);
  queued=outgoing->Last!=before;if(!queued)throw std::runtime_error("Ground transport drop emitted no native outgoing event");stage=7;return;
 }
 if(stage==7){
  auto* unit=collision::Find_Object_By_Id(registry,unit_id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=owner||Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(unit),0x11c)!=type_hash)throw std::runtime_error("Ground transport lost the original live owned squad");auto* parent=Read<void*>(unit,0x2b0);if(!parent)return;
  bool fleet=false,local=false;for(unsigned depth=0;parent&&depth<8;++depth){fleet|=Read<unsigned char>(parent,0x336)!=0xff;if(Read<unsigned char>(parent,0x335)!=0xff){local=Read<unsigned>(parent,0x50)==planet_id;break;}parent=Read<void*>(parent,0x2b0);}if(fleet||!local)return;auto* planet=collision::Find_Object_By_Id(registry,planet_id);auto* surface=planet?reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8):nullptr;bool present=false;if(surface)for(int i=0;i<surface->ActiveCount;++i)present|=surface->Vector[i]==unit;if(!present||surface->ActiveCount!=surface_before+1)return;boarded=updates;stage=8;std::fprintf(stderr,"Fork ground transport landed: object=%u planet=%u update=%u\n",unit_id,planet_id,updates);std::fflush(stderr);return;
 }
 if(landing&&stage==8&&updates>boarded+5){
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork arrival surface ready: object=%u planet=%u before=%d update=%u\n",unit_id,planet_id,surface_before,updates);
  std::fflush(stderr);at_render=renders;stage=16;return;
 }
 // Only in the opt-in, private merged-slot replay. Use real marker hit
 // testing and input, and retain IDs across the asynchronous sell order.
 static const bool sell=engine::development::Background()&&engine::development::Environment("EAW_FORK_SELL_STRUCTURE")=="1";
 static unsigned sale_id=0;
 static int refund=0,structures=0;
 static float before_sale=0;
 if(sell&&landing&&!merged_cargo.empty()&&stage==15&&!sale_id&&!Read<unsigned char>(bar,0x2a34)&&renders>at_render+3){
  auto* planet=collision::Find_Object_By_Id(registry,planet_id);
  auto* data=planet?Read<void*>(planet,0xb8):nullptr;
  structures=data?Read<int>(data,0x160):0;
  if(structures<1)throw std::runtime_error("Sale needs an existing structure");
  // Planet_structure_00 through 08 expose the sale callback. The base layout build pads only accept drags.
  for(unsigned id=0x6a;id<0x73;++id){
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
   auto raw=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0);
   if(!raw||raw==~std::uintptr_t{0})continue;
   auto* object=reinterpret_cast<void*>(raw);
   // Limit this exercise to the retained Coruscant barracks.
   if(object!=collision::Find_Object_By_Id(registry,75)||Read<void*>(object,0x2b0)!=planet||
      Read<int>(object,0x58)!=owner||(Read<unsigned char>(object,0x3a0)&2))continue;
   auto* type=leaf::GameObject_Get_Effective_Type_OV(object);
   if(std::strcmp(reinterpret_cast<game_stl::String*>(static_cast<char*>(type)+0xf8)->c_str(),"E_GROUND_BARRACKS"))continue;
   float pixel[2]{};if(!pick(widget,pixel))continue;
   const float paid=Read<float>(object,0x32c);
   refund=paid>1.f?leaf::Round_Float_To_Int(paid/2.f):paid>0.f?0:int(leaf::Get_Type_Cost_VS(type,nullptr))/2;
   if(refund<=0)throw std::runtime_error("Expected a refundable building");
   sale_id=Read<unsigned>(object,0x50);
   std::fprintf(stderr,"Fork sale marker: widget=%u id=%u planet=%u buildings=%d refund=%d update=%u\n",
                id,sale_id,planet_id,structures,refund,updates);std::fflush(stderr);
   move(pixel,0);stage=18;return;
  }
  throw std::runtime_error("Missing pickable Coruscant barracks marker");
 }
 if(stage==18&&renders>at_render+2){
  SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);
  std::fprintf(stderr,"Fork structure context: button=%p camera=%d update=%u\n",Read<void*>(bar,0x20d0),int(camera->Mode),updates);
  std::fflush(stderr);
  SendMessageA(Current().Window,WM_RBUTTONUP,0,point);
  engine::graphics::Request_Development_Stage_Capture();
  at_render=renders;stage=19;return;
 }
 if(stage==19&&renders>at_render+3){
  auto* button=Read<void*>(bar,0x20d0);
  float pixel[2]{};
  std::fprintf(stderr,"Fork structure context after release: button=%p flags=%u update=%u\n",
   button,button?unsigned(Read<unsigned char>(button,0xc0)):0,updates);
  std::fflush(stderr);
  if(!button||!collision::Find_Object_By_Id(registry,sale_id)||
     leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(button),0)!=reinterpret_cast<std::uintptr_t>(collision::Find_Object_By_Id(registry,sale_id))||
     (Read<unsigned char>(button,0xc0)&4)||!pick(button,pixel))
   throw std::runtime_error("Sell button unavailable for the selected building");
  engine::graphics::Request_Development_Stage_Capture();
  move(pixel,0);stage=20;return;
 }
 if(stage==20&&renders>at_render+2){
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  before_sale=Read<float>(player,0x70);
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
  auto count=outgoing->Count;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  auto* event=outgoing->Last;
  if(outgoing->Count!=count+1||!event||event->Type!=46||event->PlayerID!=owner||
     Read<unsigned>(event,0x48)!=sale_id||!event->Unknown_Slot_7())
   throw std::runtime_error("Sell click did not queue the intended building");
  std::fprintf(stderr,"Fork sale order: type=46 player=%d target=%u credits=%.2f update=%u\n",owner,sale_id,before_sale,updates);
  std::fflush(stderr);at_render=renders;stage=21;return;
 }
 if(stage==21&&!collision::Find_Object_By_Id(registry,sale_id)){
  auto* planet=collision::Find_Object_By_Id(registry,planet_id);
  auto* data=planet?Read<void*>(planet,0xb8):nullptr;
  if(!data||Read<int>(data,0x160)!=structures-1)throw std::runtime_error("Sale building count mismatch");
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  const float balance=Read<float>(player,0x70);
  if(balance!=before_sale+refund)throw std::runtime_error("Sale refund mismatch");
  std::fprintf(stderr,"Fork sale verified: target=%u buildings=%d refund=%d credits=%.2f update=%u\n",
                sale_id,structures-1,refund,balance,updates);std::fflush(stderr);
  // Let the production and fleet panels repopulate before recording the result.
  boarded=updates;stage=22;return;
 }
 if(stage==22&&updates>=boarded+30){
  auto* planet=collision::Find_Object_By_Id(registry,planet_id);
  auto* factory=collision::Find_Object_By_Id(registry,76);
  if(collision::Find_Object_By_Id(registry,sale_id)||!planet||!factory||Read<void*>(factory,0x2b0)!=planet||
     Read<int>(Read<void*>(planet,0xb8),0x160)!=structures-1||Read<int>(factory,0x58)!=owner||
     Read<float>(leaf::Current_Pointer(players::Primary_Field<void>()),0x70)!=before_sale+refund)
   throw std::runtime_error("Coruscant inventory changed during sale refresh");
  std::fprintf(stderr,"Fork structure refresh: removed=%u retained=76 buildings=%d update=%u\n",sale_id,structures-1,updates);
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();stage=15;at_render=renders;return;
 }
 if((stage==8&&updates>boarded+5)||(stage==16&&renders>at_render+3)){float pixel[2]{};auto* control=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x2c3));if(!pick(control,pixel))throw std::runtime_error("Ground transport panel close control is not naturally pickable");move(pixel,0);stage=14;return;}
 if(stage==14&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=15;at_render=renders;return;}
 if(stage==15&&!Read<unsigned char>(bar,0x2a34)&&renders>at_render+3){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,static_cast<short>(-WHEEL_DELTA)),point);stage=9;at_render=renders;return;}
 if(landing&&stage==9&&camera->Mode==0){
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork arrival overview: object=%u planet=%u update=%u\n",unit_id,planet_id,updates);
  std::fflush(stderr);boarded=updates;stage=17;return;
 }
 if(homecoming&&stage==17&&camera->Mode==0){
  // Another faction can attack while the player is back on the map.
  // Let the result dialog release input and count actual campaign ticks.
  const unsigned frame=Read<unsigned>(mode,0x10);
  static unsigned overview=frame,last_busy=frame;
  static bool waiting=false;
  const bool busy=!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
    *engine::modes::Manager_Field<int,0x2c>()||Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1;
  if(busy!=waiting){
   waiting=busy;
   std::fprintf(stderr,"Fork landing activity: frame=%u input=%u dialogs=%u pause=%d space=%d land=%d active=%d update=%u\n",
    frame,unsigned(Current().Input_Enabled),unsigned(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())),
    *engine::modes::Manager_Field<int,0x2c>(),Read<int>(registry,0x478),Read<int>(registry,0x490),Read<int>(registry,0x618),updates);
  }
  if(Handle_Production_Defense(updates,renders)||busy){last_busy=frame;return;}
  if(frame<overview+60||frame<last_busy+3)return;
 }
 if(landing&&stage==17&&camera->Mode==0&&!landing_inventory.empty()){
  // Observe the command bar's normal fade after leaving the surface panel.
  // Do not clear hover state or hide the tooltip on behalf of the player.
  static const bool move_pointer=engine::development::Environment("EAW_FORK_LANDING_POINTER")=="1";
  static unsigned sampled=0;
  static bool observed=false,captured=false;
  auto observe=[&](const char* phase){
   std::fprintf(stderr,"Fork landing tooltip: phase=%s entry=%u active=%u opacity=%.3f in=%u out=%u delay=%.3f update=%u\n",
    phase,unsigned(Read<void*>(bar,0x590)!=nullptr),unsigned(Read<unsigned char>(bar,0x26b3)),Read<float>(bar,0x5c0),
    unsigned(Read<unsigned char>(bar,0x5c4)),unsigned(Read<unsigned char>(bar,0x5c5)),Read<float>(bar,0x5cc),updates);
   std::fflush(stderr);
  };
  if(!sampled&&updates>=boarded+6&&!move_pointer){
   observe("before");
   std::fprintf(stderr,"Fork landing stationary: update=%u\n",updates);
   sampled=updates;
  }
  if(!sampled&&updates>=boarded+6){
   RECT area{};GetClientRect(Current().Window,&area);
   for(int y=area.bottom/4;y<area.bottom/2&&!sampled;y+=24){
    for(int x=area.right/3;x<area.right*2/3;x+=24){
     float pixel[]{float(x),float(y)};void* hit=nullptr;void* token=nullptr;
     if(leaf::Select_Mouse_Widget_XP(bar,pixel,&hit)||hit||
        leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token))continue;
     observe("before");
     move(pixel,0);sampled=updates;
     std::fprintf(stderr,"Fork landing pointer: x=%d y=%d widget=0 object=0 update=%u\n",x,y,updates);
     break;
    }
   }
   if(!sampled)throw std::runtime_error("No clear galaxy region for pointer check");
  }
  if(sampled&&!observed&&updates>sampled){
   observed=true;
   observe(move_pointer?"moved":"still");
  }
  if(observed&&!captured&&updates>=boarded+50){
   captured=true;
   observe("settled");
   engine::graphics::Request_Development_Stage_Capture();
  }
 }
 if((stage==9||(stage==17&&updates>=boarded+60))&&camera->Mode==0){
  auto* unit=collision::Find_Object_By_Id(registry,unit_id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=owner||Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(unit),0x11c)!=type_hash)throw std::runtime_error("Ground transport squad did not persist after overview return");auto* planet=collision::Find_Object_By_Id(registry,planet_id);auto* surface=planet?reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8):nullptr;bool present=false;if(surface)for(int i=0;i<surface->ActiveCount;++i)present|=surface->Vector[i]==unit;if(!present||surface->ActiveCount!=surface_before+1)throw std::runtime_error("Landed squad did not persist in its actual surface collection");
  if(landing){
   if(!Current().Input_Enabled||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
      *engine::modes::Manager_Field<int,0x2c>()||Read<int>(registry,0x478)||Read<int>(registry,0x490)||
      Read<int>(registry,0x618)!=-1||Read<int>(planet,0x58)!=owner)
    throw std::runtime_error("Campaign unavailable after landing");
   const auto current=Ground_Records(unit_id);
   if(current.size()!=arrival_landing.Company.size())throw std::runtime_error("Landing changed passenger count");
   for(size_t i=0;i<current.size();++i){
    const auto& before=arrival_landing.Company[i];
    const auto& after=current[i];
    if(after.Id!=before.Id||after.Owner!=owner||after.Owner!=before.Owner||after.Type!=before.Type||
       after.Effective!=before.Effective||after.Planet!=planet_id||before.Planet!=planet_id||
       after.Parent!=(after.Id==unit_id?planet_id:before.Parent))
     throw std::runtime_error("Landing changed a company record");
    std::fprintf(stderr,"Fork arrival landed member: id=%u type=%u effective=%u owner=%d parent=%u planet=%u\n",
      after.Id,after.Type,after.Effective,after.Owner,after.Parent,after.Planet);
   }
   if(!merged_cargo.empty()){
    const auto fleet_id=arrival_landing.Company.front().Parent;
    auto* fleet=collision::Find_Object_By_Id(registry,fleet_id);
    auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;
    const int count=contents?Read<int>(contents,0x18):0;
    auto** members=contents?Read<void**>(contents,0x10):nullptr;
    if(last_company_fleet!=0x3fffff){
     const auto groups=Read<int>(Read<void*>(planet,0xb8),0xd0);
     std::fprintf(stderr,"Fork final landing: planet=%u fleet=%u registered=%u groups=%d members=%d root=%u update=%u\n",
       planet_id,fleet_id,unsigned(fleet!=nullptr),groups,count,unit_id,updates);
     if(fleet||groups||unit_id!=77||fleet_id!=last_company_fleet||merged_cargo.size()!=19)
      throw std::runtime_error("Final landing left a fleet in the registry or orbit");
    }else if(!members||count<1||count>127||Read<void*>(fleet,0x2b0)!=planet||::gameobject::Fleet_Target(nullptr,fleet)||
       Read<int>(fleet,0x58)!=owner||std::count(members,members+count,unit)!=0)
     throw std::runtime_error("Landing left a stale orbital membership");
    int remaining=0;
    for(const auto& record:merged_cargo){
     auto* object=collision::Find_Object_By_Id(registry,record.Id);
     auto* parent=object?Read<void*>(object,0x2b0):nullptr;
     const auto expected=record.Id==unit_id?planet_id:record.Parent;
     if(!object||!parent||(Read<unsigned>(object,0x3a0)&2)||Read<unsigned>(parent,0x50)!=expected||
        Read<int>(object,0x58)!=owner||Read<unsigned>(Read<void*>(object,0x298),0x11c)!=record.Type||
        Read<unsigned>(leaf::GameObject_Get_Effective_Type_OV(object),0x11c)!=record.Effective)
      throw std::runtime_error("Landing changed another company or passenger");
     if(parent==fleet){
      if(std::count(members,members+count,object)!=1)throw std::runtime_error("Missing orbital companion");
      ++remaining;
     }
     std::fprintf(stderr,"Fork merged landing member: id=%u type=%u owner=%d parent=%u\n",record.Id,record.Type,owner,expected);
    }
    if(remaining!=count)throw std::runtime_error("Unexpected company after landing");
    std::fprintf(stderr,"Fork merged landing orbit: planet=%u fleet=%u members=%d landed=%u surface=%d update=%u\n",
      planet_id,fleet_id,count,unit_id,surface->ActiveCount,updates);
   }
   if(homecoming){
    const unsigned former=arrival_landing.Company.front().Parent;
    auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
    auto* bespin=collision::Find_Object_By_Id(registry,5);
    auto* pack=bespin?Read<void*>(bespin,0xb8):nullptr;
    if(!player||Read<float>(player,0x70)!=13087.5f||unit_id!=829||current.size()!=2||current.back().Id!=830||
       collision::Find_Object_By_Id(registry,former)||Read<int>(Read<void*>(planet,0xb8),0xd0)||
       !pack||Read<int>(pack,0x2f4)!=-1||Read<void*>(pack,0x300)||collision::Find_Object_By_Id(registry,41036))
     throw std::runtime_error("Hoth landing left invalid orbit, passenger or payment state");
    std::fprintf(stderr,"Fork clean landing: frame=%u fleet=%u retired=1 groups=0 effect=0 balance=13087.50\n",
                 Read<unsigned>(mode,0x10),former);
   }
   std::fprintf(stderr,"Fork arrival garrison: planet=%u owner=%d surface=%d input=1 paused=0 queues=0 update=%u\n",
      planet_id,owner,surface->ActiveCount,updates);
  }
  stage=10;ground_result={true,unit_id,planet_id};
  if(automatic)std::fprintf(stderr,"Fork automatic landing complete: planet=%u root=%u update=%u\n",planet_id,unit_id,updates);
  else std::fprintf(stderr,"Fork ground transport complete: ui_drag=1 native_event=1 original_squad_alive=1 surface_ancestry=1 overview_returned=1 object=%u update=%u\n",unit_id,updates);
  std::fflush(stderr);
 }
}
}

namespace engine::application {
static bool Pick_Galactic_Widget(void* bar,void* widget,float* pixel){
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return false;
  RECT client{};GetClientRect(Current().Window,&client);for(unsigned bounds_slot:{76u,77u}){auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[bounds_slot](widget);if(!bounds)continue;
  const float scale=Read<float>(bounds,0x30);constexpr float offsets[]{0.f,-.3f,.3f,-.6f,.6f,-.9f,.9f};
  for(float dy:offsets)for(float dx:offsets){float world[3]{Read<float>(bounds,8)+dx*Read<float>(bounds,0x14)*scale,Read<float>(bounds,12)+dy*Read<float>(bounds,0x18)*scale,Read<float>(bounds,16)};float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;pixel[0]=x*client.right;pixel[1]=y*client.bottom;if(pixel[0]<1||pixel[1]<1||pixel[0]>=client.right-1||pixel[1]>=client.bottom-1)continue;void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit==widget){std::fprintf(stderr,"Fork ground widget picked: id=%d bounds=%u x=%.3f y=%.3f\n",Read<int>(widget,0xa8),bounds_slot,pixel[0],pixel[1]);std::fflush(stderr);return true;}}}return false;
 }
// Run both drags through the command bar. Selection, allocation of the new
// fleet, route choice and the battle trigger all belong to the campaign.
static void Probe_Rebel_Raid(unsigned updates,unsigned renders){
 static unsigned step=0,at_render=0,started=0,home=0,target=0,fleet_id=0;
 static unsigned last_frame=~0u;
 static std::vector<unsigned> companies;
 static void* source=nullptr;
 static void* drop=nullptr;
 static LPARAM point=0;
 static float pixel[2]{};
 if(step==9||updates<300)return;
 static const bool restoring=engine::development::Environment("EAW_FORK_REBEL_RESTORE")=="1";
 if(restoring&&!step){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
  leaf::Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
  if(!leaf::Load_Save_Game_ACV(&engine::saves::Metadata(),0,nullptr,"Raid"))
   throw std::runtime_error("Rebel raid load failed");
  started=updates;step=10;return;
 }
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=mode?Read<void*>(mode,0x18):nullptr;
 auto* bar=engine::ui::Peek_Command_Bar();
 if(!bar||!registry)throw std::runtime_error("Raid lost campaign");
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 if(local!=0)throw std::runtime_error("Expected Rebel campaign");
 auto* rows=Read<Planet_Record*>(bar,0xde0);
 const int count=Read<int>(bar,0xde8);
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 if(!rows||count<=0||!player)return;
 auto object=[&](unsigned id){return static_cast<GameObjectClass*>(collision::Find_Object_By_Id(registry,id));};
 auto id=[](void* p){return p?Read<unsigned>(p,0x50):0x3fffffu;};
 if(step==10){
  if(updates<=started)return;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=static_cast<GameObjectClass*>(leaf::Cached_List_Element_At_Entry(registry,i));
   if(!unit||unit->OwnerIndex!=local||(unit->Flags3A0&2)||!unit->FleetData||!unit->FleetData->Saved_80)continue;
   if(fleet_id)throw std::runtime_error("Multiple restored Rebel raids");
   fleet_id=id(unit);target=id(reinterpret_cast<void*>(unit->FleetData->Saved_80));
   auto& members=unit->FleetData->Objects;
   for(int j=0;j<members.Count();++j){
    if(!members[j]||members[j]->Unknown2B0!=unit)throw std::runtime_error("Broken restored raid membership");
    companies.push_back(id(members[j]));
    std::fprintf(stderr,"Fork rebel restored: unit=%u fleet=%u target=%u update=%u\n",companies.back(),fleet_id,target,updates);
   }
  }
  if(!fleet_id||companies.empty())throw std::runtime_error("Missing loaded Rebel raid");
  step=8;
 }
 auto move=[&](WPARAM held){
  point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,held,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;
 };
 if(step&&updates>started+800)throw std::runtime_error("Raid did not reach battle");
 if(step==0){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
     engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
  for(int i=0;i<count;++i){
   auto* planet=rows[i].Object;
   if(!planet||Read<int>(planet,0x58)!=local||!Read<void*>(planet,0xb8))continue;
   auto* ground=reinterpret_cast<DynamicVectorClass<void*>*>(Read<char*>(planet,0xb8)+0xd8);
   if(!ground->Count()||!leaf::Selection_Matches_Category_Limits_MJ(nullptr,ground))continue;
   for(int j=0;j<19;++j){
    auto* widget=Read<void*>(&rows[i],0xe8+8*j);
    if(!widget||Read<int>(widget,0xa8)!=0x202||!Pick_Galactic_Widget(bar,widget,pixel))continue;
    for(int k=0;k<ground->Count();++k)companies.push_back(id((*ground)[k]));
    source=widget;home=id(planet);started=updates;step=1;move(0);
    std::fprintf(stderr,"Fork rebel surface: planet=%u owner=%d count=%zu update=%u\n",home,local,companies.size(),updates);
    return;
   }
  }
  throw std::runtime_error("No selectable Rebel ground force");
 }
 if(renders<at_render+4)return;
 if(step==1||step==5){
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  if(Read<void*>(bar,0x2160)!=source)throw std::runtime_error("Raid drag did not select source");
  pixel[0]+=20;pixel[1]+=20;move(MK_LBUTTON);++step;return;
 }
 if(step==2||step==6){
  // Only a visible raid button qualifies. Use ordinary held arrow keys to
  // bring an off-screen button into view while retaining the drag.
  static unsigned held=0,pan_start=0;
  auto pan=[&](unsigned desired){
   if(held&&held!=desired)SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);
   held=desired;
   if(held)SendMessageA(Current().Window,WM_KEYDOWN,held,1);
  };
  if(step==6){
   if(!target){
    for(int i=0;i<count;++i){
     auto* widget=Read<void*>(&rows[i],0x148);
     if(!widget||!rows[i].Object||Read<int>(widget,0xa8)!=0x206||
        leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))||
        leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),1)!=0)continue;
     target=id(rows[i].Object);pan_start=updates;break;
    }
   }
   if(target){
    if(updates>pan_start+350){pan(0);throw std::runtime_error("Rebel raid camera pan stalled");}
    auto* planet=object(target);
    float x=NAN,y=NAN;
    if(planet)leaf::Project_World_Point_BW(Read<void*>(mode,0x90),reinterpret_cast<char*>(planet)+0x78,&x,&y,nullptr);
    if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Cannot project raid planet");
    unsigned desired=y<.2f?VK_UP:y>.56f?VK_DOWN:x>.8f?VK_RIGHT:x<.3f?VK_LEFT:0;
    if(held!=desired)std::fprintf(stderr,"Fork rebel pan: target=%u x=%.4f y=%.4f key=%u update=%u\n",target,x,y,desired,updates);
    if(desired||held){pan(desired);at_render=renders;return;}
   }
  }
  for(int i=0;i<count;++i){
   if(!rows[i].Object)continue;
   if(step==2){
    if(id(rows[i].Object)!=home)continue;
    for(int slot=1;slot<=2;++slot){
     auto* widget=Read<void*>(&rows[i],0x20+slot*8);
     if(Read<void*>(&rows[i],8+slot*8)||!Pick_Galactic_Widget(bar,widget,pixel))continue;
     drop=widget;break;
    }
   }else{
    auto* widget=Read<void*>(&rows[i],0x148);
    if(id(rows[i].Object)!=target||!widget||Read<int>(widget,0xa8)!=0x206||
       leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),1)!=0||
       !Pick_Galactic_Widget(bar,widget,pixel))continue;
    drop=widget;target=id(rows[i].Object);
   }
   if(!drop)continue;
   std::fprintf(stderr,"Fork rebel drop: step=%u planet=%u kind=%d slot=%llu update=%u\n",step,
    id(rows[i].Object),Read<int>(drop,0xa8),static_cast<unsigned long long>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(drop),1)),updates);
   move(MK_LBUTTON);engine::graphics::Request_Development_Stage_Capture();++step;return;
  }
  if(renders==at_render+40&&step==6){
   for(int i=0;i<count;++i){
    auto* widget=Read<void*>(&rows[i],0x148);
    if(!widget||!rows[i].Object)continue;
    std::fprintf(stderr,"Fork rebel candidate: planet=%u kind=%d hidden=%u slot=%llu\n",id(rows[i].Object),
      Read<int>(widget,0xa8),unsigned(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))),
      static_cast<unsigned long long>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),1)));
   }
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(renders>at_render+60)throw std::runtime_error(step==2?"No empty orbit for Rebel companies":"No available raid action");
  return;
 }
 if(step==3||step==7){
  if(Read<void*>(bar,0x21a0)!=drop)throw std::runtime_error("Raid drag missed drop widget");
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  auto* last=queue->Last;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  for(auto* e=last?last->Next:queue->First;e;e=e->Next){
   std::fprintf(stderr,"Fork rebel event: step=%u type=%d player=%d update=%u\n",step,e->Type,e->PlayerID,updates);
   if(e->Type==10){
    auto* order=static_cast<MoveThroughObjectsEventClass*>(e);
    std::fprintf(stderr,"Fork rebel route: destination=%d count=%zu\n",order->Field_60,order->Object_IDs.size());
    for(auto key:order->Object_IDs)std::fprintf(stderr,"Fork rebel waypoint: id=%d\n",key);
   }
  }
  std::fflush(stderr);drop=nullptr;at_render=renders;++step;return;
 }
 if(step==4){
  auto* unit=object(companies.front());
  auto* fleet=unit?unit->Unknown2B0:nullptr;
  if(!fleet||!fleet->FleetData||id(fleet->Unknown2B0)!=home||fleet->FleetData->Objects.Count()!=int(companies.size()))return;
  for(auto key:companies)if(!object(key)||object(key)->Unknown2B0!=fleet)return;
  if(!leaf::Selection_Matches_Masks_OW(fleet->Get_Interface(4),fleet))throw std::runtime_error("Embarked fleet cannot raid");
  for(int i=0;i<count;++i)if(rows[i].Object==fleet->Unknown2B0)for(int slot=1;slot<=2;++slot){
   auto* widget=Read<void*>(&rows[i],0x20+slot*8);
   if(Read<void*>(&rows[i],8+slot*8)!=fleet||!Pick_Galactic_Widget(bar,widget,pixel))continue;
   fleet_id=id(fleet);
   for(auto key:companies)std::fprintf(stderr,"Fork rebel aboard: unit=%u fleet=%u home=%u update=%u\n",key,fleet_id,home,updates);
   source=widget;move(0);step=5;return;
  }
  return;
 }
 if(step==11){
  if(updates<started+4)return;
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
  void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(!widget||hit!=widget||Read<int>(registry,0x490)!=1)throw std::runtime_error("Raid decision moved");
  tactical_target=target;tactical_campaign=mode;tactical_requested_at=updates;
  tactical_begin_requested=true;tactical_button_held=true;tactical_point=point;
  tactical_down_render=renders;tactical_down_tick=GetTickCount();
  std::fprintf(stderr,"Fork land tactical begin input issued: planet=%u widget=565 native_picker=1 update=%u\n",target,updates);
  std::fflush(stderr);
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  return;
 }
 if(step==8){
  auto frame=Read<unsigned>(mode,0x10);
  // The strategic clock pauses for the player's decision. Poll the actual
  // land queue and native hit test even while the frame number is frozen.
  if(Read<int>(registry,0x490)==1){
   auto* pending=Read<void*>(registry,0x488);
   if(!pending||Read<unsigned>(pending,0)!=target||Read<int>(pending,4)!=local||
      Read<int>(pending,8)!=6||Read<int>(registry,0x478))throw std::runtime_error("Unexpected raid conflict");
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
   if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return;
   float world[4]{};
   (*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);
   float x=0,y=0;
   RECT client{};GetClientRect(Current().Window,&client);
   if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr)||
      !(x>0&&x<1&&y>0&&y<1))return;
   float decision_pixel[2]{x*client.right,y*client.bottom};
   void* hit=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,decision_pixel,&hit);
   if(hit!=widget)return;
   static unsigned first=0;
   if(!first)first=updates;
   if(updates<first+10)return;
   std::fprintf(stderr,"Fork rebel battle: planet=%u attacker=%d defender=%d frame=%u land=1 space=0 widget=565 update=%u\n",
      Read<unsigned>(pending,0),Read<int>(pending,4),Read<int>(pending,8),frame,updates);
   std::fflush(stderr);
   engine::graphics::Request_Development_Stage_Capture();
   if(restoring&&engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1"){
    pixel[0]=decision_pixel[0];pixel[1]=decision_pixel[1];
    move(0);step=11;started=updates;return;
   }
   step=9;return;
  }
  if(last_frame==frame)return;
  last_frame=frame;
  auto* fleet=object(fleet_id);
  auto* data=fleet?fleet->FleetData:nullptr;
  auto* raid=data?reinterpret_cast<void*>(data->Saved_80):nullptr;
  auto* next=data?::gameobject::Fleet_Target(nullptr,fleet):nullptr;
  std::fprintf(stderr,"Fork rebel flight: frame=%u fleet=%u parent=%u next=%u raid=%u target=%u space=%d land=%d update=%u\n",
   frame,fleet_id,id(fleet?fleet->Unknown2B0:nullptr),id(next),id(raid),target,Read<int>(registry,0x478),Read<int>(registry,0x490),updates);
  static unsigned moving=0;
  if(!restoring&&next&&raid&&id(raid)==target&&++moving==4){
   game_stl::WString title{};
   title.Capacity=7;title.Size=4;
   std::memcpy(title.Buffer,L"Raid",5*sizeof(wchar_t));
   auto& metadata=engine::saves::Metadata();
   leaf::Enumerate_Save_Metadata_XQ(&metadata);
   if(!leaf::Save_Game_ABH(&metadata,nullptr,&title))throw std::runtime_error("Raid save failed");
   std::fprintf(stderr,"Fork rebel saved: frame=%u fleet=%u raid=%u update=%u\n",frame,fleet_id,target,updates);
   engine::graphics::Request_Development_Stage_Capture();
  }
 }
}
// Follow the reboarded fleet through the normal galactic ability drop.
// The visible button and its three native slots determine eligibility.
static void Probe_Team_Slice(unsigned updates,unsigned renders,const Slice_Source& source,int* result){
 const auto fleet_id=source.Fleet;
 static unsigned step=0,started=updates,at=0,tick=0,target=0,held=0;
 static LPARAM point=0;
 if(step==6)return;
 if(step==10){
  if(Probe_Hero_Return(updates,renders,droids_type))step=6;
  return;
 }
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* rows=Read<Planet_Record*>(bar,0xde0);
 const int count=Read<int>(bar,0xde8);
 const unsigned frame=Read<unsigned>(mode,0x10);
 auto object=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto* ship=object(source.Root);
 auto* fleet=object(fleet_id);
 auto move=[&](float* pixel,WPARAM buttons){
  point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
  SendMessageA(Current().Window,WM_MOUSEMOVE,buttons,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  at=renders;tick=updates;
 };
 auto pan=[&](unsigned key){
  if(held&&held!=key)SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);
  held=key;
  if(held)SendMessageA(Current().Window,WM_KEYDOWN,held,1);
 };
 if(updates>started+1250){pan(0);throw std::runtime_error("Slicing mission exceeded observation window");}
 if(renders<=at+3||updates<=tick)return;
 if(step==0){
  if(!ship||!fleet||Read<void*>(ship,0x2b0)!=fleet)throw std::runtime_error("Missing reboarded transport");
  if(source.Requested){
   auto* home=object(source.Planet);
   if(!home||Read<void*>(fleet,0x2b0)!=home||::gameobject::Fleet_Target(nullptr,fleet)){
    pan(0);throw std::runtime_error("Defend mission source moved");
   }
   float x=NAN,y=NAN;
   const bool visible=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(home)+0x78,&x,&y,nullptr);
   if(!std::isfinite(x)||!std::isfinite(y)){pan(0);throw std::runtime_error("Invalid Defend source projection");}
   const unsigned key=y<.2f?VK_UP:y>.54f?VK_DOWN:x>.8f?VK_RIGHT:x<.32f?VK_LEFT:0;
   if(updates==started||key!=held||updates%60==0)
    std::fprintf(stderr,"Fork slice camera: home=%u x=%.4f y=%.4f visible=%u key=%u update=%u\n",
                 source.Planet,x,y,unsigned(visible),key,updates);
   if(held||key){pan(key!=held&&held?0:key);at=renders;tick=updates;return;}
   if(!visible)return;
  }
  game_stl::Vector<void*> types{};
  leaf::Collect_Available_Types_TY(nullptr,&types,ship);
  std::fprintf(stderr,"Fork slice options: root=%u fleet=%u level=%d maximum=%d credits=%.2f count=%zu frame=%u\n",
               source.Root,fleet_id,Read<int>(player,0x84),Read<int>(player,0x88),Read<float>(player,0x70),types.size(),frame);
  for(auto** i=types.First;i!=types.Last;++i)
   std::fprintf(stderr,"Fork slice available: type=%s crc=%u\n",
     reinterpret_cast<const game_stl::String*>(static_cast<const char*>(*i)+0xf8)->c_str(),Read<unsigned>(*i,0x11c));
  const bool empty=types.First==types.Last;
  game_stl::Free_Storage(&types);
  std::fflush(stderr);
  if(empty){std::fprintf(stderr,"Fork slice unavailable: no_technologies=1 frame=%u\n",frame);std::fflush(stderr);step=6;return;}
  for(int i=0;i<count;++i)if(rows[i].Object==object(source.Planet))for(int j=0;j<3;++j){
   auto* slot=Read<void*>(&rows[i],8+j*8);
   auto* widget=Read<void*>(&rows[i],0x20+j*8);
   if(source.Requested)
    std::fprintf(stderr,"Fork slice slot: index=%d fleet=%u match=%u widget=%d hidden=%u\n",j,
      slot?Read<unsigned>(slot,0x50):0x3fffffu,unsigned(slot==fleet),widget?Read<int>(widget,0xa8):-1,
      unsigned(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))));
   if(source.Requested){
    if(!slot||!widget||Read<int>(slot,0x58)!=Read<int>(player,0x4c)||Read<int>(widget,0xa8)!=0x1f2||
       !Fleet_Slot_Contains(slot,rows[i].Object,j,fleet_id))continue;
    std::fprintf(stderr,"Fork slice membership: planet=%u slot=%d representative=%u fleet=%u root=%u\n",
                 source.Planet,j,Read<unsigned>(slot,0x50),fleet_id,source.Root);
   }else if(slot!=fleet)continue;
   float p[2]{};
   if(!widget||!Pick_Galactic_Widget(bar,widget,p))continue;
   move(p,0);
   std::fprintf(stderr,"Fork slice source: planet=%u fleet=%u slot=%d update=%u\n",source.Planet,fleet_id,j,updates);
   step=1;return;
  }
  throw std::runtime_error("No visible team fleet");
 }
 if(step==1){
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  auto* src=Read<leaf_c::ParentSlotNode*>(bar,0x2160);
  if(!src||Read<int>(src,0xa8)!=0x1f2)throw std::runtime_error("Missed team fleet");
  float p[2]{float(LOWORD(point))+32,float(HIWORD(point))+15};
  move(p,MK_LBUTTON);step=2;return;
 }
 if(step==2||step==3){
  for(int i=0;i<count;++i){
   auto* planet=rows[i].Object;
   auto* w=Read<leaf_c::ParentSlotNode*>(&rows[i],0x148);
   if(!planet||!w||Read<int>(w,0xa8)!=0x206||leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(w)))continue;
   const auto id=Read<unsigned>(planet,0x50);
   auto kind=leaf_c::Root_Slot(w,1);
   auto actor=leaf_c::Root_Slot(w,2);
   if(!target)std::fprintf(stderr,"Fork slice candidate: planet=%u owner=%d kind=%llu carrier=%u\n",
           id,Read<int>(planet,0x58),static_cast<unsigned long long>(kind),unsigned(actor==reinterpret_cast<std::uintptr_t>(ship)));
   if(kind!=1||!ship||actor!=reinterpret_cast<std::uintptr_t>(ship)||Read<int>(planet,0x58)==0||
      (target&&id!=target))continue;
   if(!target)target=id;
   if(step==2){
    float x=NAN,y=NAN;
    leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr);
    if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Invalid slice target projection");
    unsigned key=y<.2f?VK_UP:y>.56f?VK_DOWN:x>.8f?VK_RIGHT:x<.3f?VK_LEFT:0;
    if(key||held){pan(key);tick=updates;at=renders;return;}
    float p[2]{};
    if(!Pick_Galactic_Widget(bar,w,p))return;
    move(p,MK_LBUTTON);step=3;return;
   }
   if(Read<void*>(bar,0x21a0)!=w||!Read<void*>(bar,0x2160))throw std::runtime_error("Lost slice hover");
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork slice drop: planet=%u owner=%d root=%u frame=%u update=%u\n",
                id,Read<int>(planet,0x58),source.Root,frame,updates);
   std::fflush(stderr);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   float clear[2]{410,210};move(clear,0);step=4;return;
  }
  if(updates>tick+15){pan(0);throw std::runtime_error("No matching visible slice target");}
  return;
 }
 if(step==4){
  if(Read<void*>(bar,0x28e0)){
   if(Read<void*>(bar,0x28e0)!=object(target))throw std::runtime_error("Unexpected slice dialog target");
   std::fprintf(stderr,"Fork slice dialog: planet=%u actor=%u frame=%u update=%u\n",target,Read<unsigned>(bar,0x28dc),frame,updates);
   engine::graphics::Request_Development_Stage_Capture();std::fflush(stderr);step=5;at=renders;return;
  }
  static bool first=true;
  if(updates!=tick&&(first||updates%60==0)){
   first=false;
   auto* parent=ship?Read<void*>(ship,0x2b0):nullptr;
   auto* location=parent?Read<void*>(parent,0x2b0):nullptr;
   std::fprintf(stderr,"Fork slice transit: parent=%u location=%u frame=%u update=%u\n",parent?Read<unsigned>(parent,0x50):0x3fffff,
                location?Read<unsigned>(location,0x50):0x3fffff,frame,updates);
   tick=updates;
  }
  return;
 }
 struct Choice {void* Type;float Cost,Chance;};
 static unsigned index=0,actor=0,chosen=0,committed=0;
 static void* technology=nullptr; // Type definitions outlive this campaign.
 auto unlocked=[&](){
  auto* list=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(player)+0x1a8);
  if(list->ActiveCount<0||list->ActiveCount>65536||(list->ActiveCount&&!list->Vector))
   throw std::runtime_error("Invalid unlocked technology inventory");
  return list->ActiveCount?int(std::count(list->Vector,list->Vector+list->ActiveCount,technology)):0;
 };
 if(step==5&&renders>at+12){
  auto& choices=*reinterpret_cast<const game_stl::Vector<Choice>*>(static_cast<const char*>(bar)+0x28c0);
  actor=Read<unsigned>(bar,0x28dc);
  if(source.Requested&&actor!=source.R2&&actor!=source.C3)
   throw std::runtime_error("Unexpected Defend mission actor");
  if(choices.size()>12||!object(actor))throw std::runtime_error("Invalid slice panel");
  float p[2]{};
  for(unsigned i=0;i<choices.size();++i){
   const auto& row=choices.First[i];
   if(!row.Type)continue;
   const unsigned crc=Read<unsigned>(row.Type,0x11c);
   std::fprintf(stderr,"Fork slice item: index=%u crc=%u cost=%.6f chance=%.6f\n",i,crc,row.Cost,row.Chance);
   auto* icon=static_cast<leaf_c::ParentSlotNode*>(engine::ui::Named_Binding(0x246+i));
   if((!source.Requested||crc==source.Requested)&&!technology&&icon&&row.Cost<=Read<float>(player,0x70)&&row.Chance>0&&leaf_c::Root_Slot(icon,1)==i&&
      Pick_Galactic_Widget(bar,icon,p)){
    technology=row.Type;chosen=crc;index=i;
   }
  }
  std::fflush(stderr);
  if(!technology||unlocked())throw std::runtime_error("No selectable locked technology");
  move(p,0);step=7;return;
 }
 if(step==7){
  auto* icon=engine::ui::Named_Binding(0x246+index);
  if(Read<void*>(bar,0x21a0)!=icon)throw std::runtime_error("Missed slice icon");
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  auto* before=queue->Last;
  std::fprintf(stderr,"Fork slice choose: index=%u crc=%u actor=%u planet=%u credits=%.6f level=%d frame=%u update=%u\n",
    index,chosen,actor,target,Read<float>(player,0x70),Read<int>(player,0x84),frame,updates);
  std::fflush(stderr);
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  unsigned sent=0;
  for(auto* e=before?before->Next:queue->First;e;e=e->Next){
   if(e->Type!=13)continue;
   if(e->PlayerID!=0||Read<unsigned>(e,0x138)!=2||Read<void*>(e,0x48)!=technology||
      Read<unsigned>(e,0x13c)!=target||Read<unsigned>(e,0x140)!=actor)
    throw std::runtime_error("Slice command differs from player choice");
   ++sent;
   std::fprintf(stderr,"Fork slice event: player=0 kind=2 crc=%u actor=%u planet=%u cost=%.6f chance=%.6f effort=%.6f advance=%u\n",
     chosen,actor,target,Read<float>(e,0x50),Read<float>(e,0x54),Read<float>(e,0x144),unsigned(Read<unsigned char>(e,0x150)));
  }
  std::fflush(stderr);
  if(sent!=1||Read<void*>(bar,0x28e0))throw std::runtime_error("Slice did not issue one command and close");
  committed=updates;tick=updates;step=8;return;
 }
 if(step==8&&updates>committed){
  if(object(actor)&&updates<committed+15)return;
  std::fprintf(stderr,"Fork slice result: crc=%u unlocked=%d credits=%.6f level=%d frame=%u update=%u\n",
    chosen,unlocked(),Read<float>(player,0x70),Read<int>(player,0x84),frame,updates);
  Trace_Hero_Timers(registry,"slice_result");
  engine::graphics::Request_Development_Stage_Capture();std::fflush(stderr);
  step=9;at=renders;tick=updates;return;
 }
 if(step==9&&updates>=committed+60){
  Trace_Assault_Galaxy(mode,"sliced");
  Trace_Hero_Timers(registry,"sliced");
  std::fprintf(stderr,"Fork slice observed: planet=%u frame=%u update=%u unlocked=%d credits=%.6f level=%d input=%u\n",
    target,frame,updates,unlocked(),Read<float>(player,0x70),Read<int>(player,0x84),unsigned(Current().Input_Enabled));
  std::fflush(stderr);
  if(source.Requested){if(result)*result=unlocked();step=6;return;}
  slice_save_ready=true;
  step=engine::development::Environment("EAW_FORK_SLICE_RETURN")=="1"?10:6;
 }
}
void Probe_Fork_Ground_Reboard(unsigned updates,unsigned renders){
 static const bool reunion=Returning_From_Corellia();
 static const bool home=Home_Boarding()||reunion;
 static const bool team=engine::development::Environment("EAW_FORK_DROID_GARRISON")=="load";
 static const bool solo=home&&Empty_Boarding();
 static const bool escort=Occupied_Boarding()&&Inspect_Garrison_Inventory();
 static const bool depart=home&&engine::development::Environment("EAW_FORK_HOME_DEPART")=="1";
 static const bool garrison=home||(engine::development::Background()&&engine::development::Environment("EAW_FORK_GARRISON_RESTORE")=="1");
 static const bool defended=engine::development::Environment("EAW_FORK_GROUND_BATTLE")=="1";
 // The older galaxy drag probes still exercise the aggregate marker
 // when there is no existing orbital transport to drop onto.
 static const bool same_planet=engine::development::Environment("EAW_FORK_SAME_PLANET_BOARDING")=="1"||defended||
     (engine::story::Background_Story_Updates()&&engine::development::Environment("EAW_FORK_GROUND_REBOARD")=="1");
 static const bool frontier=engine::development::Environment("EAW_FORK_FRONTIER_CONQUEST")=="1"||defended;
 static const bool enabled=engine::development::Background()&&(engine::development::Environment("EAW_FORK_GROUND_REBOARD")=="1"||frontier);
 if(!enabled||!ground_load_complete||(frontier&&(!conquest_load_complete||!conflict_inventory_complete)))return;
 static unsigned stage=0,started=0,at_render=0,transport_fleet=0x3fffff;static LPARAM point=0;
 static void* source=nullptr;static float source_pixel[2]{};static Fleet_Drag_Probe journey;
 if(stage==15){
  static const bool slice=team&&engine::development::Environment("EAW_FORK_TEAM_SLICE")=="1";
  if(slice)Probe_Team_Slice(updates,renders,{ground_saved.Root,transport_fleet,ground_saved.Planet});
  return;
 }
 if(stage==0&&depart){transport_fleet=boarded_fleet;started=updates;stage=13;}
 auto* bar=engine::ui::Peek_Command_Bar();auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);
 auto* planet=collision::Find_Object_By_Id(registry,ground_saved.Planet);
 if(!bar||!planet)throw std::runtime_error("Ground reboarding lost command bar or saved planet");
 // Return the recorded restored fleet by ordinary UI travel so the captured
 // planet has a real orbital fleet to board into. Defended saves track survivors.
 if(frontier){
  static bool ready=false;static unsigned supply_started=0;static std::vector<unsigned> supply_units;static Fleet_Drag_Probe supply;
  if(!ready){
   if(!supply_started){
    const auto& supply_cohort=defended?battle_survivors:Drag_Probe_Units();
    if(supply_cohort.empty())throw std::runtime_error("Frontier return has no recorded ship cohort");
    if(defended)Verify_Battle_Units();
    auto* ship=collision::Find_Object_By_Id(registry,supply_cohort.front());
    if(!ship||(Read<unsigned char>(ship,0x3a0)&2)||Read<int>(ship,0x58)!=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>()))throw std::runtime_error("Frontier return source is not its recorded live local ship");
    const unsigned prior_first=Drag_Probe_Units().empty()?0x3fffffu:Drag_Probe_Units().front();
    std::fprintf(stderr,"Fork orbital supply source: ship=%u prior_first=%u prior_first_destroyed=%u actual_survivor=%u survivor_records=%llu casualty_records=%llu native_registry=1 update=%u\n",Read<unsigned>(ship,0x50),prior_first,unsigned(std::find(battle_destroyed.begin(),battle_destroyed.end(),prior_first)!=battle_destroyed.end()),unsigned(defended),static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),updates);std::fflush(stderr);
    auto* fleet=Read<void*>(ship,0x2b0);auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;if(!contents)throw std::runtime_error("Frontier return lost restored fleet");auto* units=Read<void**>(contents,0x10);for(int i=0;i<Read<int>(contents,0x18);++i)supply_units.push_back(Read<unsigned>(units[i],0x50));std::sort(supply_units.begin(),supply_units.end());if(supply_units.size()!=(defended?battle_survivors.size():Campaign_Ship_Count(true)))throw std::runtime_error("Frontier return differs from actual restored ship count");if(defended&&supply_units!=battle_survivors)throw std::runtime_error("Ground battle supply fleet differs from saved survivors");supply_started=updates;if(defended&&Read<void*>(fleet,0x2b0)==planet&&!::gameobject::Fleet_Target(nullptr,fleet)){for(auto id:supply_units){auto* unit=collision::Find_Object_By_Id(registry,id);if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<void*>(unit,0x2b0)!=fleet)throw std::runtime_error("Ground battle orbital survivors are not actually present");}Verify_Ground_Save();ready=true;std::fprintf(stderr,"Fork ground battle orbital supply: planet=%u ships=%llu already_present=1 update=%u\n",ground_saved.Planet,static_cast<unsigned long long>(supply_units.size()),updates);std::fflush(stderr);return;}}
   if(updates>supply_started+400)throw std::runtime_error("Frontier orbital fleet return exceeded update budget");
   Run_Fleet_Drag(updates,supply,&supply_units,ground_saved.Planet);
   if(!supply.arrived)return;
   Verify_Ground_Save();ready=true;std::fprintf(stderr,"Fork frontier orbital return complete: destination=%u ships=%llu surface_unchanged=1 update=%u\n",ground_saved.Planet,static_cast<unsigned long long>(supply_units.size()),updates);std::fflush(stderr);return;
  }
 }
 static unsigned reported_stage=~0u;if(reported_stage!=stage){reported_stage=stage;auto* selected=Read<void*>(bar,0x2150);std::fprintf(stderr,"Fork ground reboard stage: stage=%u planet=%u root=%u selected=%u camera_mode=%u focus=%u panel=%u update=%u render=%u\n",stage,ground_saved.Planet,ground_saved.Root,selected?Read<unsigned>(selected,0x50):0x3fffff,unsigned(camera->Mode),camera->Focus==planet?ground_saved.Planet:(camera->Focus==selected&&selected?Read<unsigned>(selected,0x50):0x3fffff),unsigned(Read<unsigned char>(bar,0x2a34)),updates,renders);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}

 auto move=[&](const float* pixel,WPARAM held){point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,held,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;};
 auto pick=[&](void* w,float* p){return Pick_Galactic_Widget(bar,w,p);};

 auto verify=[&](unsigned destination){
  const auto actual=Ground_Records(ground_saved.Root);
  if(actual.size()!=ground_records.size())throw std::runtime_error("Reboarded squad cargo membership changed");
  for(std::size_t i=0;i<actual.size();++i){const auto& a=actual[i];const auto& b=ground_records[i];
   if(a.Id!=b.Id||a.Effective!=b.Effective||a.Owner!=b.Owner||a.Planet!=destination||(a.Id!=ground_saved.Root&&(a.Type!=b.Type||a.Parent!=b.Parent)))throw std::runtime_error("Reboarded squad/cargo identity, owner, type or ancestry differs");
  }
  auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;
  if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||::gameobject::Fleet_Target(nullptr,fleet))throw std::runtime_error("Reboarded squad lacks its live stationary transport fleet");
  auto* parent=Read<void*>(fleet,0x2b0);if(!parent||Read<unsigned>(parent,0x50)!=destination)throw std::runtime_error("Reboarded fleet is outside expected planet");
  auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8);
  for(int i=0;i<surface->ActiveCount;++i)if(surface->Vector[i]==unit)throw std::runtime_error("Reboarded squad still belongs to planet surface");
 };
 // Inspect both directions of each fleet link, including companies outside
 // the dragged slot. Compare their passengers with the loaded save in the runner.
 static std::vector<unsigned> moving;
 auto observe_companies=[&](const char* phase){
  if(!Occupied_Boarding()&&!solo&&!team)return;
  auto roots=garrison_companions;
  roots.push_back(ground_saved.Root);std::sort(roots.begin(),roots.end());
  for(auto root:roots){
   auto* unit=collision::Find_Object_By_Id(registry,root);
   auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;
   auto* contents=fleet&&Read<unsigned char>(fleet,0x336)!=0xff?Read<void*>(fleet,0xc0):nullptr;
   const int size=contents?Read<int>(contents,0x18):0;
   auto** members=contents?Read<void**>(contents,0x10):nullptr;
   if(!members||size<1||size>4096||std::count(members,members+size,unit)!=1||
      collision::Find_Object_By_Id(registry,Read<unsigned>(fleet,0x50))!=fleet||
      Read<int>(unit,0x58)!=Read<int>(fleet,0x58)||::gameobject::Fleet_Target(nullptr,fleet))
    throw std::runtime_error("Reboarding lost a stationary company or its fleet link");
   const auto id=Read<unsigned>(fleet,0x50);
   // The restored planet's aggregate icon includes the newly boarded
   // fleet as well as all the original orbital companies. Check that exact
   // set against the native drag selection before pressing the button.
   if(!journey.arrived)moving.push_back(root);
   std::fprintf(stderr,"Fork boarding fleet: phase=%s root=%u fleet=%u count=%d linked=1\n",phase,root,id,size);
   for(const auto& row:Ground_Records(root))
    std::fprintf(stderr,"Fork boarding member: phase=%s root=%u id=%u type=%u effective=%u owner=%d parent=%u planet=%u\n",
       phase,root,row.Id,row.Type,row.Effective,row.Owner,row.Parent,row.Planet);
  }
  std::fflush(stderr);
 };
 if(stage&&updates>started+700)throw std::runtime_error("Ground reboarding exceeded normal-update budget");
 if(stage==0){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||camera->Mode)return;
  Verify_Ground_Save();RECT client{};GetClientRect(Current().Window,&client);float x=0,y=0;
  if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr))throw std::runtime_error("Reboarding planet cannot project");
  float pixel[2]{};bool exposed=false;constexpr float offsets[]{0.f,-12.f,12.f,-20.f,20.f,-28.f,28.f};
  for(float dy:offsets){for(float dx:offsets){pixel[0]=x*client.right+dx;pixel[1]=y*client.bottom+dy;if(pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom-2)continue;void* token=nullptr;void* widget=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&widget);bool row_match=false;if(widget){const int kind=Read<int>(widget,0xa8);const auto row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0);auto* rows=Read<Planet_Record*>(bar,0xde0);row_match=((kind-0x1f2)&0xffffffee)==0&&kind!=0x203&&row<static_cast<unsigned>(Read<int>(bar,0xde8))&&rows[row].Object==planet;}if((widget&&!row_match)||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)continue;exposed=true;break;}if(exposed)break;}
  if(!exposed)throw std::runtime_error("Reboarding planet has no naturally exposed surface outside fleet markers");
  move(pixel,0);started=updates;stage=1;return;
 }
 if(stage==1&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);if(frontier){for(auto* event=events::Outgoing_Field<events::Event_Queue>()->First;event;event=event->Next)if(event->Type==8){auto* e=static_cast<FleetManagementEventClass*>(event);std::fprintf(stderr,"Fork frontier initial click order: operation=%d planet=%d fleet=%d unit=%d destination=%d update=%u\n",e->Operation,e->Unknown_0x48,e->Unknown_0x4c,e->Unknown_0x50,e->Unknown_0x54,updates);}std::fflush(stderr);}stage=2;at_render=renders;return;}
 if(stage==2&&renders>at_render+2){if(frontier)Verify_Ground_Save();if(Read<void*>(bar,0x2150)!=planet)throw std::runtime_error("Reboarding planet selection failed");auto* world=Read<void*>(bar,0x2030);auto* component=Read<void*>(bar,0x21a0);bool fallback=false;if(component){const int kind=Read<int>(component,0xa8);const auto row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),0);auto* rows=Read<Planet_Record*>(bar,0xde0);fallback=((kind-0x1f2)&0xffffffee)==0&&kind!=0x203&&row<static_cast<unsigned>(Read<int>(bar,0xde8))&&rows[row].Object==planet;}if(world!=planet&&!fallback)return;std::fprintf(stderr,"Fork reboard wheel target: planet=%u world_match=%u widget_priority=%u component_kind=%d update=%u\n",ground_saved.Planet,unsigned(world==planet),unsigned(fallback),component?Read<int>(component,0xa8):-1,updates);std::fflush(stderr);SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),point);stage=3;at_render=renders;return;}
 if(stage==3&&camera->Mode==3&&camera->Focus==planet&&renders>at_render+5){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),point);stage=4;at_render=renders;return;}
 if(stage==4&&Read<unsigned char>(bar,0x2a34)&&renders>at_render+5){
  auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);
  for(unsigned id=0x32f;id<=0x338;++id){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!widget||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)!=reinterpret_cast<std::uintptr_t>(unit)||!pick(widget,source_pixel))continue;
   if(garrison)engine::graphics::Request_Development_Stage_Capture();
   source=widget;move(source_pixel,0);stage=5;std::fprintf(stderr,"Fork ground reboard source: widget=%u object=%u update=%u\n",id,ground_saved.Root,updates);std::fflush(stderr);return;
  }
  static bool marker_state_logged=false;if(!marker_state_logged&&renders>at_render+60){marker_state_logged=true;auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8);std::fprintf(stderr,"Fork reboard marker state: surface=%d remaining_markers=%d previous_surface=%d owner=%d update=%u\n",surface->ActiveCount,Read<int>(bar,0x2aa8),Read<int>(bar,0x2ad8),Read<int>(planet,0x58),updates);for(unsigned id=0x32f;id<=0x338;++id){auto* w=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));auto* object=w?reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)):nullptr;std::fprintf(stderr,"Fork reboard marker row: id=%u object=%u hidden=%u\n",id,object?Read<unsigned>(object,0x50):0x3fffff,w?unsigned(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))):1u);}std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
  if(renders>at_render+150)throw std::runtime_error("Reboarding found no actual saved squad surface widget");return;
 }
 if(stage==5&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);if(Read<void*>(bar,0x2160)!=source)throw std::runtime_error("Reboarding did not select actual surface squad");stage=6;at_render=renders;return;}
 static bool cancelled=false;
 if(stage==25&&renders>at_render+4){
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x2cb));
  if(!widget||Read<void*>(bar,0x2160)||!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))||
     leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)||Read<int>(Read<void*>(planet,0xb8),0xd0)!=0)
   throw std::runtime_error("Empty orbital marker remained after cancellation");
  Verify_Ground_Save();
  std::fprintf(stderr,"Fork empty boarding cancelled: widget=715 hidden=1 groups=0 update=%u\n",updates);
  cancelled=true;stage=5;at_render=renders;return;
 }
 if(stage==6&&renders>at_render+1){
  for(unsigned id=0x2cb;id<=0x2de;++id){
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
   if(!home&&!escort&&!team&&(frontier||same_planet)&&widget&&!leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0))continue;
   float pixel[2]{};if(!pick(widget,pixel))continue;
   if(solo&&!cancelled){
    // Release on the source. The marker must disappear without a fleet order.
    auto* outgoing=events::Outgoing_Field<events::Event_Queue>();auto* before=outgoing->Last;
    SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
    for(auto* e=before?before->Next:outgoing->First;e;e=e->Next)
     if(e->Type==8||e->Type==10)throw std::runtime_error("Cancelled boarding issued a fleet order");
    stage=25;at_render=renders;return;
   }
   move(pixel,MK_LBUTTON);stage=7;return;
  }
  if(home&&renders>at_render+150)throw std::runtime_error("No visible orbital transport target at the selected world");
  if(!home&&!escort&&!team&&(frontier||same_planet)&&renders>at_render+10){SendMessageA(Current().Window,WM_LBUTTONUP,0,point);Verify_Ground_Save();stage=16;at_render=renders;return;}
  if(renders>at_render+150)throw std::runtime_error("Reboarding found no naturally visible orbital drop widget");return;
 }
 if(stage==7&&renders>at_render+2){
  if(solo){
   auto* hovered=Read<void*>(bar,0x21a0);
   if(!hovered||Read<void*>(bar,0x2160)!=source||Read<unsigned>(hovered,0xa8)!=0x2cb||
      leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hovered),0)||
      Read<int>(Read<void*>(planet,0xb8),0xd0)!=0)throw std::runtime_error("Lost empty orbital drop target");
   std::fprintf(stderr,"Fork empty boarding target: widget=715 planet=%u root=77 groups=0 update=%u\n",ground_saved.Planet,updates);
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(team){
   auto* hovered=Read<void*>(bar,0x21a0);
   if(!hovered||Read<void*>(bar,0x2160)!=source||Read<unsigned>(hovered,0xa8)<0x2cb||
      Read<unsigned>(hovered,0xa8)>0x2de||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hovered),0))
    throw std::runtime_error("Droid boarding lost its empty orbital slot");
   std::fprintf(stderr,"Fork team orbit target: widget=%u root=%u planet=%u update=%u\n",
                Read<unsigned>(hovered,0xa8),ground_saved.Root,ground_saved.Planet,updates);
  }
  if(escort){
   auto* hovered=Read<void*>(bar,0x21a0);
   if(!hovered||Read<void*>(bar,0x2160)!=source||Read<unsigned>(hovered,0xa8)!=0x2cb||
      leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hovered),0)||
      Read<int>(Read<void*>(planet,0xb8),0xd0)!=1)
    throw std::runtime_error("Missing orbital drop marker beside ship escort");
   std::fprintf(stderr,"Fork escort boarding target: widget=715 planet=%u root=%u update=%u\n",
      ground_saved.Planet,ground_saved.Root,updates);
   engine::graphics::Request_Development_Stage_Capture();
  }else if(Occupied_Boarding()){
   auto* hovered=Read<void*>(bar,0x21a0);
   if(!hovered||Read<void*>(bar,0x2160)!=source)throw std::runtime_error("Lost occupied orbital hover");
   auto kind=Read<unsigned>(hovered,0xa8);
   auto raw=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hovered),0);
   if(kind<0x2cb||kind>0x2de||!raw||raw==~std::uintptr_t{0})throw std::runtime_error("Empty orbital target");
   auto* other=reinterpret_cast<void*>(raw);
   auto* fleet=Read<void*>(other,0x2b0);
   if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||Read<void*>(fleet,0x2b0)!=planet)
    throw std::runtime_error("Orbital target belongs to another world");
   std::fprintf(stderr,"Fork boarding target: widget=%u object=%u fleet=%u planet=%u update=%u\n",
     kind,Read<unsigned>(other,0x50),Read<unsigned>(fleet,0x50),ground_saved.Planet,updates);
  }
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();auto* before=outgoing->Last;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
  if(outgoing->Last==before)throw std::runtime_error("Reboarding emitted no native command");
  if(Occupied_Boarding()||solo||team)for(auto* e=before?before->Next:outgoing->First;e;e=e->Next){
   if(e->Type!=8)continue;
   auto* order=static_cast<FleetManagementEventClass*>(e);
   std::fprintf(stderr,"Fork boarding order: player=%d operation=%d planet=%d fleet=%d unit=%d update=%u\n",
     e->PlayerID,order->Operation,order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,updates);
  }
  std::fflush(stderr);stage=8;return;
 }
 if(stage==8){
  auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;
  if(!fleet||Read<unsigned char>(fleet,0x336)==0xff||::gameobject::Fleet_Target(nullptr,fleet))return;
  transport_fleet=Read<unsigned>(fleet,0x50);verify(ground_saved.Planet);stage=9;at_render=renders;
  std::fprintf(stderr,"Fork ground reboard orbital: root=%u fleet=%u records=%llu update=%u\n",ground_saved.Root,transport_fleet,static_cast<unsigned long long>(ground_records.size()),updates);std::fflush(stderr);return;
 }
 if(stage==9&&renders>at_render+5){verify(ground_saved.Planet);float pixel[2]{};if(!pick(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x2c3)),pixel))throw std::runtime_error("Reboarding panel close is not naturally pickable");move(pixel,0);stage=10;return;}
 if(stage==10&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=11;at_render=renders;return;}
 if(stage==11&&!Read<unsigned char>(bar,0x2a34)&&renders>at_render+3){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,static_cast<short>(-WHEEL_DELTA)),point);stage=12;at_render=renders;return;}
 if(stage==12&&camera->Mode==0){verify(ground_saved.Planet);stage=13;return;}
 if(stage==13){
  if(garrison){
   static unsigned ready=0;
   if(!ready){
    ready=updates;
    verify(ground_saved.Planet);
    engine::graphics::Request_Development_Stage_Capture();
    if(Occupied_Boarding()||solo)boarded_fleet=transport_fleet;
    observe_companies("boarded");
    Check_Garrison_Losses(registry,"boarded");
    std::fprintf(stderr,"Fork garrison reboarded: planet=%u root=%u fleet=%u records=%llu update=%u\n",
       ground_saved.Planet,ground_saved.Root,transport_fleet,static_cast<unsigned long long>(ground_records.size()),updates);
    std::fflush(stderr);
   }
   if(updates<ready+10)return;
   if(team){
    verify(ground_saved.Planet);
    auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);
    auto* fleet=Read<void*>(unit,0x2b0);
    auto* data=Read<void*>(planet,0xb8);
    auto* orbit=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xc0);
    if(!orbit->Vector||orbit->ActiveCount<1||orbit->ActiveCount>4096||
       std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet)!=1||Read<unsigned>(fleet,0x50)!=transport_fleet)
     throw std::runtime_error("Missing orbital link to reboarded team");
    std::vector<unsigned> cargo;
    Collect_Passengers(registry,unit,cargo,"team_boarded","orbit");
    Trace_Assault_Galaxy(mode,"team_boarded");
    Trace_Hero_Timers(registry,"team_boarded");
    std::fprintf(stderr,"Fork team boarding complete: root=%u fleet=%u planet=%u surface=%d update=%u\n",
                 ground_saved.Root,transport_fleet,ground_saved.Planet,Read<int>(data,0xe8),updates);
    std::fflush(stderr);stage=15;return;
   }
   if(home&&!depart&&!reunion){
    verify(ground_saved.Planet);
    ground_reboard_result={true,ground_saved.Root,ground_saved.Planet};
    stage=15;return;
   }
   if(!Occupied_Boarding()&&moving.empty())moving.push_back(ground_saved.Root);
   Run_Fleet_Drag(updates,journey,&moving,reunion?5u:depart?4u:0x3fffffu,transport_fleet,true);
   if(journey.attempted&&!journey.stage&&!journey.queued)
    throw std::runtime_error("No exposed friendly route for the reboarded company");
  }else Run_Fleet_Drag(updates,journey,nullptr,frontier?frontier_target:Initial_Fleet_Drag().target_id,transport_fleet);
  if(!journey.arrived)return;
  if(std::find(journey.units.begin(),journey.units.end(),ground_saved.Root)==journey.units.end())throw std::runtime_error("Actual transported group omitted the reboarded squad");
  verify(journey.target_id);stage=14;at_render=renders;return;
 }
 // An empty transport list has no icon target. The galaxy handler also
 // accepts a ground aggregate dropped on an exposed destination planet mesh.
 if(stage==16&&renders>at_render+2){Verify_Ground_Save();float pixel[2]{};if(!pick(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x2c3)),pixel))throw std::runtime_error("Frontier panel back button is not pickable");move(pixel,0);stage=17;return;}
 if(stage==17&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=18;at_render=renders;return;}
 if(stage==18&&!Read<unsigned char>(bar,0x2a34)&&renders>at_render+3){SendMessageA(Current().Window,WM_MOUSEWHEEL,MAKEWPARAM(0,static_cast<short>(-WHEEL_DELTA)),point);stage=19;at_render=renders;return;}
 if(stage==19&&camera->Mode==0){Verify_Ground_Save();auto* rows=Read<Planet_Record*>(bar,0xde0);for(int i=0;i<Read<int>(bar,0xde8);++i)if(rows[i].Object==planet)for(int slot=0;slot<19;++slot){auto* w=Read<void*>(&rows[i],0xe8+slot*8);if(!w||Read<int>(w,0xa8)!=0x202||!pick(w,source_pixel))continue;source=w;move(source_pixel,0);stage=20;return;}throw std::runtime_error("Frontier ground aggregate has no native pickable source");}
 if(stage==20&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);if(Read<void*>(bar,0x2160)!=source)throw std::runtime_error("Frontier aggregate down selected a different widget");float offset[2]{source_pixel[0]+20.f,source_pixel[1]+20.f};move(offset,MK_LBUTTON);stage=21;return;}
 if(stage==21&&renders>at_render+2){
  if(same_planet){auto* rows=Read<Planet_Record*>(bar,0xde0);for(int i=0;i<Read<int>(bar,0xde8);++i)if(rows[i].Object==planet)for(int slot=0;slot<3;++slot){auto* w=Read<void*>(&rows[i],0x20+slot*8);float pixel[2]{};if(!w||Read<int>(w,0xa8)!=0x1f2||!pick(w,pixel))continue;move(pixel,MK_LBUTTON);stage=22;return;}throw std::runtime_error("Same-planet boarding has no naturally pickable orbital slot");}
  auto* target=collision::Find_Object_By_Id(registry,frontier_target);RECT client{};GetClientRect(Current().Window,&client);float x=0,y=0;
  if(!target||!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(target)+0x78,&x,&y,nullptr))throw std::runtime_error("Frontier destination cannot project");
  constexpr float offsets[]{0.f,-8.f,8.f,-16.f,16.f,-24.f,24.f,-32.f,32.f};
  for(float dy:offsets)for(float dx:offsets){float pixel[2]{x*client.right+dx,y*client.bottom+dy};if(pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom-2)continue;void* widget=nullptr;void* token=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&widget);if(widget||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=target)continue;move(pixel,MK_LBUTTON);stage=22;return;}
  throw std::runtime_error("Frontier destination has no exposed mesh outside widgets");
 }
 if(stage==22&&renders>at_render+2){
  auto* target=collision::Find_Object_By_Id(registry,frontier_target);auto* hovered=Read<void*>(bar,0x21a0);
  if(same_planet){auto* rows=Read<Planet_Record*>(bar,0xde0);auto row=hovered?leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hovered),0):~0ull;if(!hovered||Read<int>(hovered,0xa8)!=0x1f2||row>=static_cast<unsigned>(Read<int>(bar,0xde8))||rows[row].Object!=planet)throw std::runtime_error("Same-planet boarding lost eligible orbital hover");}
  else if(hovered||Read<void*>(bar,0x2030)!=target)throw std::runtime_error("Frontier held drag lost actual world target");
  auto* outgoing=events::Outgoing_Field<events::Event_Queue>();auto* before=outgoing->Last;SendMessageA(Current().Window,WM_LBUTTONUP,0,point);if(outgoing->Last==before)throw std::runtime_error("Frontier ground drop emitted no native command");stage=23;at_render=renders;std::fprintf(stderr,"Fork frontier embark queued: origin=%u destination=%u root=%u same_planet=%u ui_drag=1 update=%u\n",ground_saved.Planet,same_planet?ground_saved.Planet:frontier_target,ground_saved.Root,unsigned(same_planet),updates);std::fflush(stderr);return;
 }
 if(stage==23){auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;if(!fleet||Read<unsigned char>(fleet,0x336)==0xff)return;static bool embarked=false;if(!embarked){auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8);for(int i=0;i<surface->ActiveCount;++i)if(surface->Vector[i]==unit)return;embarked=true;std::fprintf(stderr,"Fork frontier embarked: root=%u fleet=%u surface_removed=1 update=%u\n",ground_saved.Root,Read<unsigned>(fleet,0x50),updates);std::fflush(stderr);}if(::gameobject::Fleet_Target(nullptr,fleet))return;auto* parent=Read<void*>(fleet,0x2b0);if(!parent||Read<unsigned>(parent,0x50)!=(same_planet?ground_saved.Planet:frontier_target))return;if(same_planet){verify(ground_saved.Planet);transport_fleet=Read<unsigned>(fleet,0x50);std::fprintf(stderr,"Fork same planet boarding complete: planet=%u root=%u records=%llu fleet=%u surface_removed=1 native_events=1 ui_drag=1 update=%u\n",ground_saved.Planet,ground_saved.Root,static_cast<unsigned long long>(ground_records.size()),transport_fleet,updates);std::fflush(stderr);stage=13;return;}verify(frontier_target);journey.target_id=frontier_target;stage=14;at_render=renders;return;}
 if(stage==14&&renders>at_render+10){
  verify(journey.target_id);
  if(garrison){
   auto* target=collision::Find_Object_By_Id(registry,journey.target_id);
   auto* unit=collision::Find_Object_By_Id(registry,ground_saved.Root);
   auto* fleet=Read<void*>(unit,0x2b0);
   auto* contents=Read<void*>(fleet,0xc0);
   const auto fleet_id=Read<unsigned>(fleet,0x50);
   const auto local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
   if(!target||Read<int>(target,0x58)!=local||Read<int>(fleet,0x58)!=local||
      collision::Find_Object_By_Id(registry,fleet_id)!=fleet||!contents||
      Read<int>(contents,0x18)<1||Read<int>(contents,0x18)>4096||!Read<void**>(contents,0x10)||
      !Current().Input_Enabled||*engine::modes::Manager_Field<int,0x2c>()||
      Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1)
    throw std::runtime_error("Invalid fleet or campaign after garrison travel");
   auto** members=Read<void**>(contents,0x10);
   if(std::count(members,members+Read<int>(contents,0x18),unit)!=1)
    throw std::runtime_error("Reboarded transport absent from the arriving fleet");
   for(const auto& row:Ground_Records(ground_saved.Root))
    std::fprintf(stderr,"Fork garrison traveler: id=%u type=%u effective=%u owner=%d parent=%u planet=%u\n",
      row.Id,row.Type,row.Effective,row.Owner,row.Parent,row.Planet);
   if(reunion){
    auto* data=Read<void*>(planet,0xb8);
    auto* home_data=Read<void*>(target,0xb8);
    if(journey.target_id!=5||ground_saved.Planet!=4||fleet_id!=boarded_fleet||
       Read<int>(data,0xe8)||Read<int>(data,0xd0)||Read<int>(home_data,0xe8)!=2||
       Read<int>(home_data,0xd0)!=1||Read<int>(contents,0x18)!=1)
     throw std::runtime_error("Return flight changed the garrison or left a second fleet");
    for(int i=0;i<2;++i){
     auto* walker=Read<void**>(home_data,0xe0)[i];
     if(!walker||Read<void*>(walker,0x2b0)!=target||Read<unsigned>(walker,0x50)!=(i?134u:139u))
      throw std::runtime_error("Walker company lost its home planet");
     for(const auto& row:Ground_Records(Read<unsigned>(walker,0x50)))
      std::fprintf(stderr,"Fork embark retained: id=%u type=%u owner=%d parent=%u planet=%u\n",
         row.Id,row.Type,row.Owner,row.Parent,row.Planet);
    }
    std::fprintf(stderr,"Fork solo departure: planet=4 surface=0 orbit=0 fleet=%u\n",boarded_fleet);
   }else if(depart){
    auto* data=Read<void*>(planet,0xb8);
    auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(data)+0xd8);
    const int retained=solo?2:4;
    if(surface->ActiveCount!=retained||!surface->Vector||Read<int>(data,0xd0)!=0||
       (solo?fleet_id!=boarded_fleet:collision::Find_Object_By_Id(registry,boarded_fleet)!=nullptr))
     throw std::runtime_error("Coruscant garrison or retired fleet changed after departure");
    for(int i=0;i<retained;++i){
     auto* company=surface->Vector[i];
     if(!company||Read<void*>(company,0x2b0)!=planet)throw std::runtime_error("Detached company after departure");
     for(const auto& row:Ground_Records(Read<unsigned>(company,0x50)))
      std::fprintf(stderr,"Fork embark retained: id=%u type=%u owner=%d parent=%u planet=%u\n",
        row.Id,row.Type,row.Owner,row.Parent,row.Planet);
    }
    if(solo)std::fprintf(stderr,"Fork solo departure: planet=5 surface=2 orbit=0 fleet=%u\n",boarded_fleet);
    else std::fprintf(stderr,"Fork embark departure: planet=5 surface=4 orbit=0 retired=%u absent=1\n",boarded_fleet);
   }
   observe_companies("arrived");
   Check_Garrison_Losses(registry,"arrived");
   std::fprintf(stderr,"Fork garrison arrived: planet=%u fleet=%u owner=%d linked=1 input=1 queues=0 update=%u\n",
     journey.target_id,fleet_id,local,updates);
   engine::graphics::Request_Development_Stage_Capture();
   at_render=renders;stage=24;return;
  }
  stage=24;
 }
 if(stage==24&&(!garrison||renders>at_render+4)){verify(journey.target_id);stage=15;ground_reboard_result={true,ground_saved.Root,journey.target_id};std::fprintf(stderr,"Fork ground reboard complete: root=%u records=%llu destination=%u ui_drag=1 native_events=1 surface_removed=1 fleet_journey=1 update=%u\n",ground_saved.Root,static_cast<unsigned long long>(ground_records.size()),journey.target_id,updates);std::fflush(stderr);}
}
}

namespace engine::application {
namespace {
struct Retry_Orbit_Probe {
 unsigned Phase=0,Started=0,Completed=0,Render=0;DWORD Tick=0;LPARAM Point=0,Stable=0;
 bool Processed=false,Report=false,Continued=false;
 bool YavinApproach=false;
 bool LocalAttack=false;
 int FirstOwner=-1,SecondOwner=-1;
 std::vector<Land_Object> Before;std::vector<unsigned> Moving;
};
bool Advance_Retry_Orbit(Retry_Orbit_Probe& probe,void* /*mode*/,void* registry,unsigned planet,int local,unsigned updates,unsigned renders,bool defense=false,bool land=false){
 const char* label=probe.YavinApproach?"Yavin approach":probe.LocalAttack?"orbital attack":land?"ground defense":defense?"orbital defense":"land retry orbital";
 const int count=Read<int>(registry,land?0x490:0x478),state=Read<int>(registry,0x618);
 if(count<0||count>1024)throw std::runtime_error("Repeat orbital battle has an invalid native queue count");
 const bool active_result=land?engine::ui::Land_Auto_Resolve().Active:engine::ui::Space_Auto_Resolve().Active;
 auto head=[&](){return count>0?Read<unsigned char*>(registry,land?0x488:0x470):nullptr;};
 if(!probe.Phase){
  auto* record=head();
  if(!record||Read<unsigned>(record,0)!=planet)throw std::runtime_error("Unexpected planet at head of orbital battle queue");
  const int attacker=Read<int>(record,4),defender=Read<int>(record,8);if(attacker!=local&&defender!=local)throw std::runtime_error("Repeat orbital dialog head does not include the actual player");
  const int other=attacker==local?defender:attacker;auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  if(!collision::Find_Owner_By_Index(players::Primary_Field<void>(),other)||Read<int*>(player,0x370)[other]!=1)throw std::runtime_error("Repeat orbital battle is not an actual hostile encounter");
  std::fprintf(stderr,"Fork %s ready: planet=%u attacker=%d defender=%d queue=%d update=%u\n",label,planet,attacker,defender,count,updates);
  if(probe.YavinApproach){
   if(land||defense||planet!=22||local!=1||count!=1||Read<int>(registry,0x490))
    throw std::runtime_error("Ambiguous Yavin approach");
  }else if(defense){
   if(probe.LocalAttack){
    if(land||attacker!=local||defender==local)throw std::runtime_error("Unexpected campaign attack participants");
   }else if(defender!=local)throw std::runtime_error("Unexpected attacker during replacement production");
  }else{
   // Freeze the actual arriving participant identities before any resolve input.
   Verify_Land_Outcome(planet);probe.Moving=land_moving;
   for(const auto& saved:land_after){auto* object=collision::Find_Object_By_Id(registry,saved.State.Id);auto actual=Land_Object_State(object,saved.Role);probe.Before.push_back(actual);
    std::fprintf(stderr,"Fork land retry orbital baseline: id=%u type=%u effective=%u role=%u owner=%d parent=%u planet=%u moving=%u\n",actual.State.Id,actual.State.Type,actual.State.Effective,actual.Role,actual.State.Owner,actual.State.Parent,actual.State.Planet,unsigned(std::find(probe.Moving.begin(),probe.Moving.end(),actual.State.Id)!=probe.Moving.end()));}
  }
  probe.FirstOwner=attacker;
  probe.SecondOwner=defender;
  probe.Started=updates;probe.Phase=1;engine::graphics::Request_Development_Stage_Capture();std::fflush(stderr);
 }
 if(updates-probe.Started>900)throw std::runtime_error("Repeat orbital prerequisite exceeded its own900ordinary-update budget");
 if(probe.Phase<=2){auto* active=head();if(!active||Read<unsigned>(active,0)!=planet||
     Read<int>(active,4)!=probe.FirstOwner||Read<int>(active,8)!=probe.SecondOwner)
   throw std::runtime_error("Repeat active orbital head changed before actual UI dispatch");}
 auto* bar=engine::ui::Peek_Command_Bar();if(!bar)throw std::runtime_error("Repeat orbital prerequisite lost the command bar");
 if(probe.Phase==1){
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x236));if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return false;
  float world[4]{},x=0,y=0;(*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);RECT client{};GetClientRect(Current().Window,&client);
  if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return false;
  float pixel[2]{x*client.right,y*client.bottom};if(!std::isfinite(pixel[0])||!std::isfinite(pixel[1])||pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom-2)return false;
  void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)return false;
  const LPARAM point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
  if(!probe.Tick||point!=probe.Stable){probe.Stable=point;probe.Tick=GetTickCount();probe.Render=renders;return false;}
  // A slow render can consume the wall-clock delay while the battle
  // presentation is still moving. Allow its updates to finish as well.
  if(GetTickCount()-probe.Tick<100||renders<=probe.Render+2||((defense||probe.YavinApproach)&&updates<probe.Started+12))return false;
  probe.Point=point;SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));probe.Phase=2;probe.Render=renders;return false;
 }
 if(probe.Phase==2){if(renders<=probe.Render+2)return false;
  if(defense||probe.YavinApproach){
   auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x236));
   float pixel[2]{float(LOWORD(probe.Point)),float(HIWORD(probe.Point))};
   void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   if(!button||hit!=button||Read<void*>(bar,0x21a0)!=button||
      leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(button))){
    probe.Phase=1;probe.Tick=0;return false;
   }
  }
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,probe.Point);SendMessageA(Current().Window,WM_LBUTTONUP,0,probe.Point);probe.Phase=3;probe.Render=renders;
  std::fprintf(stderr,"Fork %s auto resolve clicked: planet=%u widget=566 native_picker=1 update=%u\n",label,planet,updates);std::fflush(stderr);return false;
 }
 if(probe.Phase==3){
  if(!probe.Processed&&(state==6||state==7||active_result||engine::ui::Dialog_Activity().Battle_End)){probe.Processed=true;std::fprintf(stderr,"Fork %s processing: planet=%u state=%d active=%u result=%u update=%u\n",label,planet,state,unsigned(active_result),unsigned(engine::ui::Dialog_Activity().Battle_End),updates);std::fflush(stderr);}
  if(!engine::ui::Dialog_Activity().Battle_End)return false;
  auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Battle_End().Dialog));if(!dialog||dialog->Fade!=1.f||!dialog->Enabled||dialog->Closed)return false;
  game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_CONTINUE_BUTTON",19);auto* gadget=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);
  if(!gadget||!gadget->Active||!gadget->Enabled||!gadget->Text.Size)return false;
  RECT client{};GetClientRect(Current().Window,&client);probe.Point=MAKELPARAM(static_cast<short>((dialog->X+gadget->Geometry[0]+gadget->Geometry[2]*.5f)*client.right),static_cast<short>((dialog->Y+gadget->Geometry[1]+gadget->Geometry[3]*.5f)*client.bottom));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,probe.Point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(probe.Point));probe.Report=true;probe.Phase=4;probe.Render=renders;
  std::fprintf(stderr,"Fork %s result ready: planet=%u dialog=%d update=%u\n",label,planet,dialog->Id,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return false;
 }
 if(probe.Phase==4){if(renders<=probe.Render+2)return false;SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,probe.Point);SendMessageA(Current().Window,WM_LBUTTONUP,0,probe.Point);probe.Continued=true;probe.Phase=5;
  std::fprintf(stderr,"Fork %s continue clicked: planet=%u update=%u\n",label,planet,updates);std::fflush(stderr);return false;
 }
 if(probe.Phase==5&&probe.Processed&&probe.Report&&probe.Continued&&count==0&&state==-1&&!active_result&&!engine::ui::Dialog_Activity().Battle_End&&*engine::modes::Manager_Field<int,0x2c>()==0){
  probe.Completed=updates;probe.Phase=6;std::fprintf(stderr,"Fork %s complete: planet=%u processed=1 report=1 continued=1 queue_empty=1 state=-1 pause=0 elapsed=%u update=%u\n",label,planet,updates-probe.Started,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return true;
 }
 return probe.Phase==6;
}
bool Relieve_Tatooine(unsigned updates,unsigned /*renders*/){
 static Fleet_Drag_Probe trip;
 static const std::vector<unsigned> group{66,73,80,272,651,653,41106};
 static unsigned last=0;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 if(!trip.arrived){
  if(updates==last)return false;
  last=updates;
  Run_Fleet_Drag(updates,trip,&group,24,65,true);
  if(trip.attempted&&!trip.queued&&!trip.stage)throw std::runtime_error("Bespin relief route unavailable");
  if(!trip.arrived)return false;
 }
 // The raider can leave before reinforcements arrive. Only retry on a
 // clear, owned orbit, never consume a pending decision at another planet.
 auto* site=collision::Find_Object_By_Id(registry,24);
 if(!site||Read<int>(site,0x58)!=0)throw std::runtime_error("Lost Tatooine during relief");
 auto* pack=Read<void*>(site,0xb8);
 if(!pack||Read<int>(pack,0xd0)!=2||Read<int>(registry,0x478)||Read<int>(registry,0x490))return false;
 for(int i=0;i<2;++i){
  auto* resident=Read<void**>(pack,0xc8)[i];
  if(!resident||Read<int>(resident,0x58)!=0||::gameobject::Fleet_Target(nullptr,resident))return false;
 }
 Trace_Assault_Galaxy(mode,"relief");
 Observe_Shipyard(site,"relief");
 return true;
}
// Keep production under observation while the player resolves an incoming
// attack. Only use the UI for a real hostile battle against the local player.
bool Handle_Production_Defense(unsigned updates,unsigned renders,bool* bespin_defended){
 static Retry_Orbit_Probe probe;
 static unsigned planet=0;
 static int attacker=-1;
 static bool land=false,undefended=false;
 static const bool sustained=engine::development::Background() &&
     engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1";
 static int previous_count=0;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 if(!probe.Phase){
  auto* head=leaf::Get_Item_470_If_Count_Positive_Entry(registry);
  land=!head&&Read<int>(registry,0x490)>0;
  if(land)head=Read<void*>(registry,0x488);
  if(head){
   // After a defense the returning fleet can become the attacker. Only
   // the sustained campaign driver accepts that role, never an AI-only
   // encounter, production replacement or a new ground invasion.
   const int player=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
   if(Read<int>(head,8)!=player){
    if(!sustained||land||Read<int>(head,4)!=player)return false;
    probe.LocalAttack=true;
   }
  }
  if(!head){
   if(*engine::modes::Manager_Field<int,0x2c>()>0){
    static unsigned last=0;
    if(!last||updates>last+150){
     last=updates;
     std::fprintf(stderr,"Fork replacement paused: frame=%u space=%d ground=%d state=%d update=%u\n",
       Read<unsigned>(mode,0x10),Read<int>(registry,0x478),Read<int>(registry,0x490),Read<int>(registry,0x618),updates);
     std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
    }
    return true;
   }
   return false;
  }
  planet=Read<unsigned>(head,0);
  attacker=Read<int>(head,4);
  previous_count=Read<int>(registry,land?0x490:0x478);
  auto* site=collision::Find_Object_By_Id(registry,planet);
  auto* pack=site?Read<void*>(site,0xb8):nullptr;
  undefended=land&&pack&&Read<int>(pack,0xe8)==0&&Read<int>(site,0x58)==Read<int>(head,8);
  std::fprintf(stderr,"Fork replacement interrupted: planet=%u frame=%u update=%u random=%u\n",
    planet,Read<unsigned>(mode,0x10),updates,engine::simulation::Random_State());
  std::fflush(stderr);
 }
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 // The next conflict may already be holding the pause. Reacquire its
 // own controls on a later render, never using the previous pointer or click.
 if((sustained||Captured_Continuation_Active()) && ((probe.Phase==5 && probe.Processed && probe.Report && probe.Continued) ||
                  (probe.Phase==1 && undefended)) && !engine::ui::Dialog_Activity().Battle_End &&
    !engine::ui::Space_Auto_Resolve().Active && !engine::ui::Land_Auto_Resolve().Active) {
  const int count=Read<int>(registry,land?0x490:0x478);
  const int other=Read<int>(registry,land?0x478:0x490);
  auto* next=count>0?Read<void*>(registry,land?0x488:0x470):nullptr;
  if ((count==0 && other>0) || (next && (count<previous_count || Read<unsigned>(next,0)!=planet ||
                                         Read<int>(next,4)!=attacker || Read<int>(next,8)!=probe.SecondOwner))) {
   std::fprintf(stderr,"Fork ending queue advanced: planet=%u land=%u remaining=%d other=%d update=%u\n",
                planet,unsigned(land),count,other,updates);
   std::fflush(stderr);
   if(origin_post_verified&&probe.Phase==5&&probe.Processed&&probe.Report&&probe.Continued)
    ++origin_processed;
   probe={};
   return true;
  }
 }
 // A landing on an empty surface can leave the queue without a dialog.
 // Record its disposition and never dispatch a click from a stale entry.
 if(undefended&&probe.Phase==1&&Read<int>(registry,0x490)==0){
  auto* site=collision::Find_Object_By_Id(registry,planet);
  const int owner=site?Read<int>(site,0x58):-1;
  std::fprintf(stderr,"Fork undefended landing: frame=%u planet=%u attacker=%d owner=%d state=%d pause=%d update=%u\n",
    Read<unsigned>(mode,0x10),planet,attacker,owner,Read<int>(registry,0x618),*engine::modes::Manager_Field<int,0x2c>(),updates);
  std::fflush(stderr);
  if(!site||(owner!=attacker&&owner!=local)||Read<int>(registry,0x618)!=-1||engine::ui::Land_Auto_Resolve().Active||
     engine::ui::Dialog_Activity().Battle_End||*engine::modes::Manager_Field<int,0x2c>())
   throw std::runtime_error("Unexpected state after undefended landing");
  engine::graphics::Request_Development_Stage_Capture();
  probe={};return false;
 }
 if(Advance_Retry_Orbit(probe,mode,registry,planet,local,updates,renders,true,land)){
  if(origin_post_verified)++origin_processed;
  auto* site=collision::Find_Object_By_Id(registry,planet);
  if(bespin_defended&&planet==5&&!land&&site&&Read<int>(site,0x58)==local)*bespin_defended=true;
  std::fprintf(stderr,probe.LocalAttack?
    "Fork attack returned: planet=%u land=%u owner=%d frame=%u update=%u random=%u\n":
    "Fork defense returned: planet=%u land=%u owner=%d frame=%u update=%u random=%u\n",
    planet,unsigned(land),site?Read<int>(site,0x58):-1,Read<unsigned>(mode,0x10),updates,engine::simulation::Random_State());
  std::fflush(stderr);probe={};
 }
 return true;
}
}
void Probe_Origin_Reinforcement(void* mode,unsigned updates,unsigned renders,unsigned source);
#include "campaign_end_probe.inl"
#include "scale_campaign.inl"
bool Probe_Assault_Defense(unsigned updates,unsigned renders){
 if(!Byss_Assault())return false;
 return Handle_Production_Defense(updates,renders);
}
static void Resolve_Post_Invasion_Battle(unsigned updates,unsigned renders){
 static Retry_Orbit_Probe orbit;
 static bool complete=false;
 if(complete||post_invasion_target==0x3fffff)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 if(!Advance_Retry_Orbit(orbit,mode,registry,post_invasion_target,local,updates,renders))return;
 // Give the battle queue a chance to process removals and return orders.
 if(updates<orbit.Completed+10)return;
 if(updates>orbit.Completed+900)throw std::runtime_error("Post-invasion campaign did not settle");
 if(Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1||
    *engine::modes::Manager_Field<int,0x2c>()||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
 auto* home=collision::Find_Object_By_Id(registry,land_planet);
 if(!home||Read<int>(home,0x58)!=land_owner)throw std::runtime_error("Invasion ownership changed during follow-up");
 for(auto id:land_dead){
  auto* object=collision::Find_Object_By_Id(registry,id);
  if(object&&!(Read<unsigned>(object,0x3a0)&2))throw std::runtime_error("Follow-up resurrected a prior loss");
 }
 unsigned losses=0,arrivals=0;
 for(const auto& saved:orbit.Before){
  const auto id=saved.State.Id;
  const bool moved=std::find(orbit.Moving.begin(),orbit.Moving.end(),id)!=orbit.Moving.end();
  if(moved){
   if(saved.Role!=1||saved.State.Planet!=post_invasion_target||saved.State.Owner!=local)
    throw std::runtime_error("Unexpected follow-up battle participant");
   ++arrivals;
  }
  auto* object=collision::Find_Object_By_Id(registry,id);
  const bool alive=object&&!(Read<unsigned>(object,0x3a0)&2);
  if(!alive){
   if(!moved)throw std::runtime_error("Uninvolved land participant lost during follow-up");
   orbit_losses.push_back(id);
   ++losses;
  }else{
   auto actual=Land_Object_State(object,saved.Role);
   if(actual.State.Id!=id||actual.State.Type!=saved.State.Type||actual.State.Effective!=saved.State.Effective||
      actual.State.Owner!=saved.State.Owner||(!moved&&std::memcmp(&actual.State,&saved.State,sizeof(Ground_Record))))
    throw std::runtime_error("Follow-up changed survivor identity or a stationary participant");
  }
  std::fprintf(stderr,"Fork post-invasion record: id=%u moved=%u alive=%u\n",id,unsigned(moved),unsigned(alive));
 }
 if(!arrivals||arrivals!=orbit.Moving.size()||orbit.Before.size()!=land_after.size())
  throw std::runtime_error("Follow-up lost track of arriving fleet");
 std::fprintf(stderr,"Fork post-invasion resolution complete: planet=%u home=%u owner=%d arrived=%u survivors=%u losses=%u prior_dead=%llu queue_empty=1 campaign_unpaused=1 update=%u\n",
  post_invasion_target,land_planet,land_owner,arrivals,arrivals-losses,losses,static_cast<unsigned long long>(land_dead.size()),updates);
 std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();complete=true;
 orbit_resolved_at=updates;
}
void Probe_Fork_Land_Retry(unsigned updates,unsigned renders){
 static const bool followup=engine::development::Background()&&engine::development::Environment("EAW_FORK_LAND_ENCOUNTER_RESOLVE")=="1";
 if(followup){Resolve_Post_Invasion_Battle(updates,renders);return;}
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_LAND_RETRY")=="1";
 static unsigned stage=0,started=0,at_render=0,root=0,fleet_id=0;static std::vector<unsigned> required;static Fleet_Drag_Probe journey;static Retry_Orbit_Probe orbit;
 if(!enabled||!land_restore_complete||stage==4)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);auto* player=leaf::Current_Pointer(players::Primary_Field<void>());const int local=Read<int>(player,0x4c);
 // The existing500travel updates remain; only an actually observed orbital
 // prerequisite has its own explicit900update budget. No game clock is changed.
 const unsigned orbital_elapsed=orbit.Started?(orbit.Completed?orbit.Completed:updates)-orbit.Started:0;
 if(stage&&updates-started>500+orbital_elapsed)throw std::runtime_error("Repeat land transport exceeded ordinary-update budget");
 if(stage==0){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
  auto* ship=collision::Find_Object_By_Id(registry,battle_survivors.front());auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;auto* origin=fleet?Read<void*>(fleet,0x2b0):nullptr;auto* target=collision::Find_Object_By_Id(registry,land_planet);
  if(!fleet||!origin||!target||target==origin||Read<unsigned char>(fleet,0x336)==0xff||::gameobject::Fleet_Target(nullptr,fleet))throw std::runtime_error("Repeat invasion has no actual stationary restored fleet");
  auto* data=Read<void*>(target,0xb8);const int owner=Read<int>(target,0x58);if(!Read<unsigned char>(data,0x2c9)||!collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner)||Read<int*>(player,0x370)[owner]!=1)throw std::runtime_error("Repeat target is not naturally known and hostile");
  const int surface=Read<int>(data,0xe8),buildings=Read<int>(data,0x160);if(surface<0||buildings<0||surface+buildings<1)throw std::runtime_error("Repeat target has no actual surface defense or building");
  required=land_journey_roots;for(auto id:required){auto* unit=collision::Find_Object_By_Id(registry,id);if(!unit||Read<int>(unit,0x58)!=local||Read<void*>(unit,0x2b0)!=fleet)throw std::runtime_error("Repeat fleet differs from restored surviving roots");if(!root&&Read<unsigned char>(unit,0x337)!=0xff&&Ground_Records(id).size()>1)root=id;}
  if(!root)throw std::runtime_error("Repeat fleet carries no actual surviving ground squad");fleet_id=Read<unsigned>(fleet,0x50);land_retry_target=land_planet;land_retry_attacker=local;started=updates;at_render=renders;stage=1;
  std::fprintf(stderr,"Fork land retry inventory: origin=%u target=%u owner=%d surface=%d buildings=%d ground_base=%d fleet=%u roots=%llu squad=%u update=%u\n",Read<unsigned>(origin,0x50),land_retry_target,owner,surface,buildings,Read<int>(data,0x130),fleet_id,static_cast<unsigned long long>(required.size()),root,updates);std::fflush(stderr);return;
 }
 if(stage==1){if(renders<=at_render+12)return;Run_Fleet_Drag(updates,journey,nullptr,land_retry_target,fleet_id);if(journey.queued){for(auto id:required)if(std::find(journey.units.begin(),journey.units.end(),id)==journey.units.end())throw std::runtime_error("Actual repeat UI group omitted a restored fleet root");stage=2;}return;}
 if(stage==2){Run_Fleet_Drag(updates,journey,nullptr,land_retry_target,fleet_id);if(!journey.arrived)return;if(Read<int>(registry,0x478)||(orbit.Phase&&orbit.Phase!=6)){if(!Advance_Retry_Orbit(orbit,mode,registry,land_retry_target,local,updates,renders))return;}if(Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1||*engine::modes::Manager_Field<int,0x2c>()>0)return;
  if(orbit.Phase==6){
   // Reconcile only this observed battle, preserving prior land losses and
   // requiring unchanged identity/owner/ancestry for every surviving object.
   for(auto id:land_dead){auto* object=collision::Find_Object_By_Id(registry,id);if(object&&!(Read<unsigned>(object,0x3a0)&2))throw std::runtime_error("Prior land loss resurrected during orbital battle");}
   unsigned losses=0;
   for(const auto& saved:orbit.Before){auto* object=collision::Find_Object_By_Id(registry,saved.State.Id);const bool alive=object&&!(Read<unsigned>(object,0x3a0)&2);Land_Object actual{};
    const bool moving=std::find(orbit.Moving.begin(),orbit.Moving.end(),saved.State.Id)!=orbit.Moving.end();
    if(alive){actual=Land_Object_State(object,saved.Role);if(std::memcmp(&actual.State,&saved.State,sizeof(Ground_Record)))throw std::runtime_error("Orbital survivor identity/type/owner/ancestry changed");}
    else {if(saved.Role!=1||!moving||saved.State.Planet!=land_retry_target)throw std::runtime_error("Orbital casualty was not an actual arriving attacker");++losses;}
    std::fprintf(stderr,"Fork land retry orbital participant: id=%u type=%u effective=%u role=%u alive=%u owner=%d parent=%u planet=%u\n",saved.State.Id,saved.State.Type,saved.State.Effective,saved.Role,unsigned(alive),alive?actual.State.Owner:-1,alive?actual.State.Parent:0x3fffff,alive?actual.State.Planet:0x3fffff);
   }
   Capture_Land_Outcome(registry,land_planet,land_attacker,land_defender,land_owner,Read<unsigned>(mode,0x10),false,"land-orbital-outcome-probe-state.bin");Verify_Land_Outcome();
   // The naval diagnostic also follows actual losses; the imported evidence
   // remains untouched until a new victory save writes its own snapshot.
   std::vector<unsigned> navy;
   for(auto id:battle_survivors){auto* object=collision::Find_Object_By_Id(registry,id);if(object&&!(Read<unsigned>(object,0x3a0)&2))navy.push_back(id);else {if(std::find(land_dead.begin(),land_dead.end(),id)==land_dead.end())throw std::runtime_error("Orbital naval loss lacks a tracked casualty identity");battle_destroyed.push_back(id);}}
   if(navy.empty())throw std::runtime_error("Repeat invasion lost every tracked naval escort");battle_survivors=std::move(navy);Verify_Battle_Units();
   auto* squad=collision::Find_Object_By_Id(registry,root);if(!squad||(Read<unsigned>(squad,0x3a0)&2))throw std::runtime_error("Actual orbital battle destroyed the repeat invasion squad");
   std::fprintf(stderr,"Fork land retry orbital outcome verified: records=%llu survivors=%llu destroyed=%llu new_losses=%u prior_losses_preserved=1 surface_unchanged=1 full_identity=1\n",static_cast<unsigned long long>(land_before.size()),static_cast<unsigned long long>(land_after.size()),static_cast<unsigned long long>(land_dead.size()),losses);std::fflush(stderr);
  }else Verify_Land_Outcome(land_retry_target);
  land_prior_dead=land_dead;land_prior_before=land_before;land_before.clear();land_after.clear();land_dead.clear();land_moving.clear();land_journey_roots.clear();land_outcome_ready=false;land_resolution={};stage=3;at_render=renders;return;
 }
 if(stage==3&&renders>at_render+12){auto* unit=collision::Find_Object_By_Id(registry,root);auto* fleet=unit?Read<void*>(unit,0x2b0):nullptr;auto* planet=fleet?Read<void*>(fleet,0x2b0):nullptr;if(!planet||Read<unsigned>(planet,0x50)!=land_retry_target)throw std::runtime_error("Repeat squad did not arrive with its real transport fleet");ground_reboard_result={true,root,land_retry_target};stage=4;std::fprintf(stderr,"Fork land retry transport complete: target=%u squad=%u roots=%llu ui_drag=1 update=%u\n",land_retry_target,root,static_cast<unsigned long long>(journey.units.size()),updates);std::fflush(stderr);}
}
// A hostile fleet can reach Yavin while the transports are returning.
// Hold the ground drag until the actual orbital decision is settled. Never
// dispatch an invasion into a paused campaign or dismiss an unrelated battle.
static bool Yavin_Approach_Clear(void* mode,void* registry,void* planet,int local,unsigned updates,unsigned renders){
 static Retry_Orbit_Probe orbit;
 static unsigned started=0,prior_frame=0;
 if(local!=1||Read<unsigned>(planet,0x50)!=22||Read<int>(planet,0x58)!=0||ground_reboard_result.Root!=778)
  throw std::runtime_error("Unexpected Yavin approach participants");
 const auto frame=Read<unsigned>(mode,0x10);
 const int space=Read<int>(registry,0x478),land=Read<int>(registry,0x490),state=Read<int>(registry,0x618);
 const int pause=*engine::modes::Manager_Field<int,0x2c>();
 if(!started){
  started=updates;prior_frame=frame;
  auto* data=Read<void*>(planet,0xb8);
  const int count=Read<int>(data,0xd0);
  auto** fleets=Read<void**>(data,0xc8);
  if(count<1||count>256||!fleets)throw std::runtime_error("Invalid Yavin fleet list");
  std::fprintf(stderr,"Fork Yavin approach: frame=%u space=%d land=%d state=%d pause=%d fleets=%d update=%u\n",
      frame,space,land,state,pause,count,updates);
  for(int i=0;i<count;++i){
   auto* fleet=fleets[i];
   if(!fleet)throw std::runtime_error("Missing Yavin fleet");
   std::fprintf(stderr,"Fork Yavin fleet: id=%u owner=%d update=%u\n",Read<unsigned>(fleet,0x50),Read<int>(fleet,0x58),updates);
  }
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
 }
 if(updates-started>1100||land||space<0||space>1)
  throw std::runtime_error("Yavin approach did not settle before landing");
 if(space||orbit.Phase){
  if(orbit.Phase!=6){
   orbit.YavinApproach=true;
   if(!Advance_Retry_Orbit(orbit,mode,registry,22,local,updates,renders))return false;
   prior_frame=frame;
  }
  if(space||updates<orbit.Completed+10)return false;
 }
 if(frame<=prior_frame||pause||state!=-1||!Current().Input_Enabled||
    engine::ui::Dialog_Activity().Battle_End||engine::ui::Space_Auto_Resolve().Active||
    engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return false;
 auto* root=collision::Find_Object_By_Id(registry,778);
 auto* fleet=root?Read<void*>(root,0x2b0):nullptr;
 if(!fleet||Read<unsigned>(fleet,0x50)!=67||Read<int>(fleet,0x58)!=local||Read<int>(root,0x58)!=local||
    Read<void*>(fleet,0x2b0)!=planet||::gameobject::Fleet_Target(nullptr,fleet)||
    (Read<unsigned char>(root,0x3a0)&2))
  throw std::runtime_error("Yavin transport unavailable after arrival");
 return true;
}

void Probe_Fork_Campaign_Invasion(unsigned updates,unsigned renders){
 static const bool retry=engine::development::Environment("EAW_FORK_LAND_RETRY")=="1";
 static const bool auto_resolve=engine::development::Background()&&(engine::development::Environment("EAW_FORK_LAND_AUTO_RESOLVE")=="1"||retry);
 static bool processed=false,report_seen=false,report_clicked=false;
 static const bool defended=engine::development::Environment("EAW_FORK_GROUND_BATTLE")=="1"||retry;
 static const bool frontier=engine::development::Environment("EAW_FORK_FRONTIER_CONQUEST")=="1";
 static const bool enabled=engine::development::Background()&&(engine::development::Environment("EAW_FORK_CAMPAIGN_INVASION")=="1"||frontier||defended);
 if(!enabled||!ground_reboard_result.Complete)return;
 static unsigned stage=0,started=0,at_render=0,queued_at=0,finished=0,landing_root=0;static std::vector<Ground_Record> landing_records;static int original_owner=-1;
 static LPARAM point=0;static unsigned decision_update=0;static DWORD decision_tick=0;static float source_pixel[2]{},target_pixel[2]{};static void* source=nullptr;static void* campaign_mode=nullptr;
 static const bool land_tactical=engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1";
 if(stage==11||(stage==6&&!auto_resolve&&!land_tactical))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(campaign_mode&&mode!=campaign_mode)throw std::runtime_error("Invasion transitioned to another mode; conquest is not yet verified");
 auto* bar=engine::ui::Peek_Command_Bar();auto* registry=Read<void*>(mode,0x18);auto* planet=collision::Find_Object_By_Id(registry,ground_reboard_result.Planet);
 if(!bar||!planet)throw std::runtime_error("Invasion lost command bar or target planet");
 auto* rows=Read<Planet_Record*>(bar,0xde0);const int count=Read<int>(bar,0xde8);int row=-1;
 for(int i=0;i<count;++i)if(rows[i].Object==planet){row=i;break;}
 if(row<0)throw std::runtime_error("Invasion target lacks actual campaign row");
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 auto move=[&](const float* pixel,WPARAM held){point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,held,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));at_render=renders;};
 auto pick=[&](void* widget,float* pixel)->bool{
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return false;
  RECT client{};GetClientRect(Current().Window,&client);for(unsigned bounds_slot:{76u,77u}){auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[bounds_slot](widget);if(!bounds)continue;
  const float scale=Read<float>(bounds,0x30);constexpr float offsets[]{0.f,-.3f,.3f,-.6f,.6f,-.9f,.9f};
  for(float dy:offsets)for(float dx:offsets){float world[3]{Read<float>(bounds,8)+dx*Read<float>(bounds,0x14)*scale,Read<float>(bounds,12)+dy*Read<float>(bounds,0x18)*scale,Read<float>(bounds,16)};float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;pixel[0]=x*client.right;pixel[1]=y*client.bottom;if(pixel[0]<1||pixel[1]<1||pixel[0]>=client.right-1||pixel[1]>=client.bottom-1)continue;void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit==widget){std::fprintf(stderr,"Fork ground widget picked: id=%d bounds=%u x=%.3f y=%.3f\n",Read<int>(widget,0xa8),bounds_slot,pixel[0],pixel[1]);std::fflush(stderr);return true;}}}return false;
 };


 if(stage==10){
  if(updates>finished+400)throw std::runtime_error("Actual land retreat did not settle within normal updates");
  if(updates<finished+40||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||!Land_Outcome_Settled(registry))return;
  if(Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1||*engine::modes::Manager_Field<int,0x2c>()>0)throw std::runtime_error("Land result did not remain cleared and unpaused");
  if(retry){if(!land_resolution.Seen||land_resolution.Planet!=ground_reboard_result.Planet||land_resolution.Attacker!=local||land_resolution.Defender!=original_owner)throw std::runtime_error("Repeat land completion lacks a real native solver result");for(auto id:land_prior_dead){auto* unit=collision::Find_Object_By_Id(registry,id);if(unit&&!(Read<unsigned>(unit,0x3a0)&2))throw std::runtime_error("Prior battle loss resurrected during repeat invasion");}}
  const int owner=Read<int>(planet,0x58);Capture_Land_Outcome(registry,ground_reboard_result.Planet,local,original_owner,owner,Read<unsigned>(mode,0x10));stage=11;
  if(retry){if(owner!=(land_resolution.Winner==local?local:original_owner))throw std::runtime_error("Repeat native winner does not match resulting planet owner");std::fprintf(stderr,"Fork land retry complete: planet=%u prior_owner=%d owner=%d winner=%d won=%u contested=1 overrun=%u update=%u\n",ground_reboard_result.Planet,original_owner,owner,land_resolution.Winner,unsigned(owner==local&&land_resolution.Winner==local),unsigned(land_resolution.Overrun),updates);std::fflush(stderr);}
  if(retry&&owner==local&&land_resolution.Winner==local)land_retry_victory_complete=true;
  std::fprintf(stderr,"Fork land auto resolve complete: planet=%u owner=%d prior_owner=%d queue_empty=1 state=-1 pause=0 settled=1 update=%u\n",ground_reboard_result.Planet,owner,original_owner,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }
 if(stage>=6){
  if(updates>started+900)throw std::runtime_error("Land battle result exceeded normal-update budget");
 if(stage==6){
  if(renders<=at_render+12)return;
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(land_tactical?0x235:0x236));
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return;
  float world[4]{};(*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);
  if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return;
  float pixel[2]{x*client.right,y*client.bottom};
  // The animated decision bar must settle inside the client before native picking.
  static LPARAM stable_point=0;static DWORD stable_tick=0;static unsigned stable_update=0;
  if(!std::isfinite(pixel[0])||!std::isfinite(pixel[1])||pixel[0]<2.f||pixel[1]<2.f||pixel[0]>=client.right-2.f||pixel[1]>=client.bottom-2.f){stable_tick=0;return;}
  const LPARAM candidate=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
  if(!stable_tick||candidate!=stable_point){stable_point=candidate;stable_tick=GetTickCount();stable_update=updates;return;}
  if(GetTickCount()-stable_tick<100||updates<stable_update+2)return;
  void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)return;
  std::fprintf(stderr,"Fork land decision stable: x=%.3f y=%.3f stable_ms=%lu stable_updates=%u native_picker=1 update=%u\n",pixel[0],pixel[1],static_cast<unsigned long>(GetTickCount()-stable_tick),updates-stable_update,updates);std::fflush(stderr);
  point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stage=7;at_render=renders;decision_update=updates;decision_tick=GetTickCount();return;
 }
 if(stage==7){if(renders<=at_render+1||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  if(land_tactical){
   tactical_target=ground_reboard_result.Planet;
   tactical_campaign=mode;
   tactical_requested_at=updates;
   tactical_begin_requested=true;
   tactical_button_held=true;tactical_point=point;tactical_down_render=renders;tactical_down_tick=GetTickCount();
   std::fprintf(stderr,"Fork land tactical begin input issued: planet=%u widget=565 native_picker=1 update=%u\n",tactical_target,updates);
   std::fflush(stderr);
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
   return;
  }
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);stage=12;at_render=renders;decision_update=updates;decision_tick=GetTickCount();return;
 }
 if(stage==12){
  if(renders<=at_render+2||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);stage=8;started=updates;at_render=renders;
  std::fprintf(stderr,"Fork land auto resolve clicked: planet=%u widget=566 native_picker=1 update=%u\n",ground_reboard_result.Planet,updates);std::fflush(stderr);return;
 }
 if(stage==9){
  if(renders<=at_render+2||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);stage=13;at_render=renders;decision_update=updates;decision_tick=GetTickCount();return;
 }
 if(stage==13){
  if(renders<=at_render+2||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);report_clicked=true;stage=8;at_render=renders;
  std::fprintf(stderr,"Fork land result continue clicked: dialog=%d update=%u\n",engine::ui::Battle_End().Dialog,updates);std::fflush(stderr);return;
 }
 if(stage==8){
  const int state=Read<int>(registry,0x618),battles=Read<int>(registry,0x490);
  if(!processed&&(state==6||state==7||engine::ui::Land_Auto_Resolve().Active||engine::ui::Dialog_Activity().Battle_End)){processed=true;std::fprintf(stderr,"Fork land auto resolve processing: planet=%u state=%d active=%u result_active=%u update=%u\n",ground_reboard_result.Planet,state,unsigned(engine::ui::Land_Auto_Resolve().Active),unsigned(engine::ui::Dialog_Activity().Battle_End),updates);std::fflush(stderr);}
  if(engine::ui::Dialog_Activity().Battle_End){
   if(report_clicked)return;
   auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Battle_End().Dialog));
   if(!dialog||dialog->Fade!=1.f||!dialog->Enabled||dialog->Closed)return;
   game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_CONTINUE_BUTTON",19);
   auto* gadget=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);
   if(!gadget||!gadget->Active||!gadget->Enabled||!gadget->Text.Size)return;
   RECT client{};GetClientRect(Current().Window,&client);
   point=MAKELPARAM(static_cast<short>((dialog->X+gadget->Geometry[0]+gadget->Geometry[2]*.5f)*client.right),static_cast<short>((dialog->Y+gadget->Geometry[1]+gadget->Geometry[3]*.5f)*client.bottom));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));report_seen=true;stage=9;at_render=renders;decision_update=updates;decision_tick=GetTickCount();
   std::fprintf(stderr,"Fork land result ready: dialog=%d enabled_continue=1 update=%u\n",dialog->Id,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }

  if(!processed||!report_seen||!report_clicked||battles!=0||engine::ui::Land_Auto_Resolve().Active||state!=-1||*engine::modes::Manager_Field<int,0x2c>()>0)return;
  unsigned surviving=0;for(const auto& before:landing_records){auto* unit=collision::Find_Object_By_Id(registry,before.Id);const bool alive=unit&&!(Read<unsigned char>(unit,0x3a0)&2);if(alive){if(Read<int>(unit,0x58)!=local)throw std::runtime_error("Surviving invasion troop changed owner");++surviving;}std::fprintf(stderr,"Fork land battle troop outcome: id=%u alive=%u\n",before.Id,unsigned(alive));}
  const int owner=Read<int>(planet,0x58);if(owner!=local&&owner!=original_owner)throw std::runtime_error("Land battle target owner is neither actual participant");stage=10;finished=updates;std::fprintf(stderr,"Fork land battle returned: planet=%u owner=%d prior_owner=%d surviving_records=%u tracked=%llu queue_empty=1 state=%d pause=%d update=%u\n",ground_reboard_result.Planet,owner,original_owner,surviving,static_cast<unsigned long long>(landing_records.size()),state,*engine::modes::Manager_Field<int,0x2c>(),updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }
 return;
 }
 if(stage&&updates>started+700)throw std::runtime_error("Invasion did not reach verified planet ownership within normal-update budget");
 if(stage==0&&Yavin_Retreat_Requested()&&!Yavin_Approach_Clear(mode,registry,planet,local,updates,renders))return;
 if(stage==0){
  if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
  static const bool restored_invasion=land_tactical&&engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1";
  if(restored_invasion){
   static unsigned held=0,settled=0;
   if(updates<50)return;
   RECT client{};GetClientRect(Current().Window,&client);
   float px=0,py=0;
   leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&px,&py,nullptr);
   px*=client.right;py*=client.bottom;
   const unsigned desired=py<125?VK_UP:py>client.bottom*.62f?VK_DOWN:px<310?VK_LEFT:px>client.right-145?VK_RIGHT:0;
   if(held&&(desired!=held||updates>450)){
    SendMessageA(Current().Window,WM_KEYUP,held,0xc0000001);held=0;
   }
   if(updates>450||!std::isfinite(px)||!std::isfinite(py))throw std::runtime_error("Restored invasion camera did not settle");
   if(desired){
    if(!held){
     const auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),desired);
     if(binding<0x45||binding>0x48)throw std::runtime_error("Invasion camera lacks arrow binding");
    }
    held=desired;settled=0;SendMessageA(Current().Window,WM_KEYDOWN,held,1);return;
   }
   if(!settled)settled=updates;
   if(updates<settled+6)return;
   std::fprintf(stderr,"Fork invasion camera: planet=%u x=%.2f y=%.2f update=%u\n",ground_reboard_result.Planet,px,py,updates);
  }
  original_owner=Read<int>(planet,0x58);campaign_mode=mode;started=updates;
  auto* data=Read<void*>(planet,0xb8);auto* type=Read<void*>(planet,0x298);auto* name=reinterpret_cast<const game_stl::String*>(static_cast<char*>(type)+0xf8);
  std::fprintf(stderr,"Fork invasion target: planet=%u name=%s owner=%d local=%d surface=%d fleets=%d buildings=%d update=%u\n",ground_reboard_result.Planet,name->c_str(),original_owner,local,Read<int>(data,0xe8),Read<int>(data,0xd0),Read<int>(data,0x160),updates);std::fflush(stderr);
  if(original_owner==local)throw std::runtime_error("Invasion requires a genuinely unowned target");
  auto* root=collision::Find_Object_By_Id(registry,ground_reboard_result.Root);auto* fleet=root?Read<void*>(root,0x2b0):nullptr;
  for(int slot=0;slot<3;++slot){auto* candidate=Read<void*>(&rows[row],8+slot*8);auto* widget=Read<void*>(&rows[row],0x20+slot*8);
   if(!candidate||!widget||Read<int>(candidate,0x58)!=local||(candidate!=fleet&&slot!=0)||!pick(widget,source_pixel))continue;
   if(Read<int>(widget,0xa8)!=0x1f2||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)!=static_cast<unsigned>(row)||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),1)!=static_cast<unsigned>(slot))continue;
   source=widget;move(source_pixel,0);stage=1;std::fprintf(stderr,"Fork invasion source: row=%d slot=%d fleet=%u root=%u update=%u\n",row,slot,Read<unsigned>(candidate,0x50),ground_reboard_result.Root,updates);std::fflush(stderr);return;
  }
  throw std::runtime_error("Invasion has no naturally pickable owned fleet source");
 }
 if(stage==1&&renders>at_render+1){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);if(Read<void*>(bar,0x2160)!=source)throw std::runtime_error("Invasion down did not select actual fleet widget");float offset[2]{source_pixel[0]+20.f,source_pixel[1]+20.f};move(offset,MK_LBUTTON);stage=2;return;}
 if(stage==2&&renders>at_render+2){
  for(int i=0;i<19;++i){auto* widget=Read<void*>(&rows[row],0xe8+i*8);if(!widget||Read<int>(widget,0xa8)!=0x202)continue;
   const auto hidden=leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget));std::fprintf(stderr,"Fork invasion ground target: row=%d index=%d hidden=%u flags=%u update=%u\n",row,i,unsigned(hidden),unsigned(Read<unsigned char>(widget,0xc0)),updates);std::fflush(stderr);
   if(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)!=static_cast<unsigned>(row)||!pick(widget,target_pixel))continue;
   move(target_pixel,MK_LBUTTON);stage=3;return;
  }
  if(renders>at_render+150)throw std::runtime_error("Invasion has no naturally pickable ground-forces target");return;
 }
 if(stage==3&&renders>at_render+2){
  auto* hovered=Read<void*>(bar,0x21a0);if(!hovered||Read<int>(hovered,0xa8)!=0x202)throw std::runtime_error("Invasion hover is not actual ground-forces widget");
  SendMessageA(Current().Window,WM_LBUTTONUP,0,point);std::vector<unsigned> detach,land,invade;
  for(auto* e=events::Outgoing_Field<events::Event_Queue>()->First;e;e=e->Next){
   std::fprintf(stderr,"Fork invasion outgoing: type=%d player=%d update=%u\n",e->Type,e->PlayerID,updates);
   if(e->PlayerID!=local)continue;
   if(e->Type==9){auto* invasion=static_cast<InvadeEventClass*>(e);if(static_cast<unsigned>(invasion->Mask_248)==ground_reboard_result.Planet)for(int i=0;i<invasion->Field_244&&i<127;++i)invade.push_back(static_cast<unsigned>(invasion->Entries_48[i]));}
   if(e->Type==8){auto* order=static_cast<FleetManagementEventClass*>(e);std::fprintf(stderr,"Fork invasion landing order: planet=%d fleet=%d unit=%d operation=%d\n",order->Unknown_0x50,order->Unknown_0x48,order->Unknown_0x4c,order->Operation);if(static_cast<unsigned>(order->Unknown_0x50)!=ground_reboard_result.Planet)continue;if(order->Operation==2)detach.push_back(static_cast<unsigned>(order->Unknown_0x4c));if(order->Operation==5)land.push_back(static_cast<unsigned>(order->Unknown_0x4c));}
  }
  for(auto id:land)if(std::find(detach.begin(),detach.end(),id)!=detach.end())invade.push_back(id);
  for(auto id:invade){auto* unit=collision::Find_Object_By_Id(registry,id);if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&2)||Read<unsigned char>(unit,0x337)==0xff)continue;auto records=Ground_Records(id);if(records.size()<2||records[0].Planet!=ground_reboard_result.Planet)continue;if(!landing_root||id==ground_reboard_result.Root){landing_root=id;landing_records=std::move(records);}}
  std::fflush(stderr);if(!landing_root)throw std::runtime_error("Invasion emitted no matching native battle or detach/land order for an actual owned squad");
  std::fprintf(stderr,"Fork invasion tracked squad: root=%u records=%llu saved_root=%u update=%u\n",landing_root,static_cast<unsigned long long>(landing_records.size()),ground_reboard_result.Root,updates);std::fflush(stderr);
  if(retry)Capture_Land_Before_Ids(registry,invade,planet,local,original_owner);
  queued_at=updates;stage=4;return;
 }
 if(stage==4&&retry&&land_resolution.Seen){
  if(land_resolution.Winner!=local&&land_resolution.Winner!=original_owner)throw std::runtime_error("Repeat native land winner is not a participant");
  if(land_resolution.Overrun&&Read<int>(registry,0x490)==0&&Read<int>(registry,0x618)==-1){stage=10;finished=updates;std::fprintf(stderr,"Fork land retry automatic overrun observed: winner=%d update=%u\n",land_resolution.Winner,updates);std::fflush(stderr);return;}
  if(engine::ui::Dialog_Activity().Battle_End){processed=true;stage=8;started=updates;at_render=renders;return;}
 }
 if(stage==4&&defended){
  const int battles=Read<int>(registry,0x490);auto* pending=Read<unsigned char*>(registry,0x488);if(battles<0||battles>1024)throw std::runtime_error("Invalid native land battle queue count");
  for(int i=0;pending&&i<battles;++i){auto* record=pending+i*0x58;const int attacker=Read<int>(record,4),defender=Read<int>(record,8);if(Read<unsigned>(record,0)!=ground_reboard_result.Planet||attacker!=local||defender!=original_owner)continue;
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());if(Read<int*>(player,0x370)[defender]!=1)throw std::runtime_error("Ground battle queue does not retain the actual hostile defender");
   for(unsigned id:{0x235u,0x2b0u}){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
    float world[4]{};(*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))continue;float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)continue;
    if(Yavin_Retreat_Requested()){
     if(Base_Title()||!Current().Windowed||!land_tactical||auto_resolve||retry||!Land_Contact_Enabled()||
        yavin_retreat.Registry||ground_reboard_result.Planet!=22||attacker!=1||defender!=0||
        Read<int>(planet,0x58)!=defender||battles!=1||id!=0x235u)
      throw std::runtime_error("Unexpected direct Yavin battle decision");
     for(const char* flag:{"EAW_FORK_BATTLE_RESTORE","EAW_FORK_REINFORCE_STORY","EAW_FORK_RESTORE_EXISTING",
                           "EAW_FORK_LAND_ORDERS","EAW_FORK_LAND_RETREAT","EAW_FORK_BATTLE_FINISH"})
      if(engine::development::Environment(flag)!="1")
       throw std::runtime_error("Missing direct Yavin campaign or withdrawal option");
     for(const char* flag:{"EAW_FORK_TACTICAL_SAVE","EAW_FORK_TACTICAL_RESTORE","EAW_FORK_BATTLE_AUTOSAVE",
                           "EAW_FORK_POSTBATTLE_SAVE","EAW_FORK_LAND_RETREAT_AFTER_LOSS","EAW_FORK_LAND_REINFORCEMENT",
                           "EAW_FORK_MINIMAP_TEST","EAW_FORK_BEACON_APPROACH","EAW_FORK_LAND_RESUPPLY"})
      if(engine::development::Environment(flag)=="1")
       throw std::runtime_error("Conflicting direct Yavin diagnostic");
     auto* queued=Read<unsigned*>(record,0x18);
     const int queued_count=Read<int>(record,0x20);
     if(!queued||queued_count<1||queued_count>127||landing_root!=ground_reboard_result.Root||landing_root!=778||
        std::find(queued,queued+queued_count,landing_root)==queued+queued_count||landing_records.size()!=2)
      throw std::runtime_error("Yavin invasion lacks the tracked reserve");
     const unsigned ids[]{landing_records[0].Id,landing_records[1].Id};
     if(ids[0]!=landing_root||ids[1]!=779||landing_records[0].Parent!=67||landing_records[1].Parent!=landing_root)
      throw std::runtime_error("Wrong Yavin reserve identities");
     for(const auto& saved:landing_records){
      auto* unit=collision::Find_Object_By_Id(registry,saved.Id);
      auto* parent=collision::Find_Object_By_Id(registry,saved.Parent);
      if(!unit||!parent||(Read<unsigned>(unit,0x3a0)&2)||saved.Owner!=attacker||Read<int>(unit,0x58)!=attacker||
         saved.Planet!=ground_reboard_result.Planet||
         Read<void*>(unit,0x2b0)!=parent)
       throw std::runtime_error("Yavin reserve ownership or parent changed before entry");
     }
     Track_Land_Sources(registry,attacker,ids,2);
     yavin_retreat.Registry=registry;
     std::fprintf(stderr,"Fork Yavin retreat armed: planet=%u attacker=%d defender=%d root=%u companion=%u queue=%d update=%u\n",
                  ground_reboard_result.Planet,attacker,defender,ids[0],ids[1],battles,updates);
     std::fflush(stderr);
    }
    if(auto_resolve)Capture_Land_Before(registry,record,planet,attacker,defender,retry);
    stage=6;started=updates;at_render=renders;std::fprintf(stderr,"Fork ground battle ready: planet=%u attacker=%d defender=%d root=%u records=%llu queue=%d native_pending_record=1 ui_pickable=1 widget=%u update=%u\n",ground_reboard_result.Planet,attacker,defender,landing_root,static_cast<unsigned long long>(landing_records.size()),battles,id,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
   }
  }
  if(Read<int>(planet,0x58)==local)throw std::runtime_error("Defended invasion captured target without the required native battle decision");return;
 }
 if(stage==4){
  if(updates==queued_at+10||updates==queued_at+60||updates==queued_at+180){std::fprintf(stderr,"Fork invasion progress: planet=%u owner=%d original_owner=%d modal=%u update=%u\n",ground_reboard_result.Planet,Read<int>(planet,0x58),original_owner,unsigned(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())),updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
  if(Read<int>(planet,0x58)!=local)return;
  const auto actual=Ground_Records(landing_root);if(actual.size()!=landing_records.size())throw std::runtime_error("Captured squad cargo membership changed");
  for(std::size_t i=0;i<actual.size();++i){const auto& a=actual[i];const auto& b=landing_records[i];if(a.Id!=b.Id||a.Owner!=b.Owner||a.Effective!=b.Effective||a.Planet!=ground_reboard_result.Planet||(a.Id!=landing_root&&(a.Type!=b.Type||a.Parent!=b.Parent)))throw std::runtime_error("Captured squad or cargo identity/type/owner/ancestry mismatch");}
  auto* root=collision::Find_Object_By_Id(registry,landing_root);auto* surface=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(Read<void*>(planet,0xb8))+0xd8);bool present=false;for(int i=0;i<surface->ActiveCount;++i)present|=surface->Vector[i]==root;if(!present||Read<void*>(root,0x2b0)!=planet)return;
  finished=updates;stage=5;return;
 }
 if(stage==5&&updates>finished+20){if(Read<int>(planet,0x58)!=local)throw std::runtime_error("Captured planet owner did not persist");stage=6;capture_result={true,landing_root,ground_reboard_result.Planet};std::fprintf(stderr,"Fork campaign invasion complete: planet=%u prior_owner=%d owner=%d tracked_squad=%u records=%llu surface_present=1 update=%u\n",ground_reboard_result.Planet,original_owner,local,landing_root,static_cast<unsigned long long>(landing_records.size()),updates);if(frontier){unsigned known=0;for(int i=0;i<count;++i)if(rows[i].Object&&Read<unsigned char>(Read<void*>(rows[i].Object,0xb8),0x2c9))++known;std::fprintf(stderr,"Fork frontier conquest complete: planet=%u prior_owner=%d owner=%d root=%u records=%llu initially_selectable=%u now_selectable=%u update=%u\n",ground_reboard_result.Planet,original_owner,local,landing_root,static_cast<unsigned long long>(landing_records.size()),frontier_initial_known,known,updates);}std::fflush(stderr);}
}
}

namespace engine::application {
void Probe_Fork_New_Unit_Travel(unsigned updates,unsigned renders){
 static const bool enabled=Produce_Frontier_Reinforcement()||(engine::development::Background()&&engine::development::Environment("EAW_FORK_NEW_UNIT_TRAVEL")=="1");
 if(!enabled||!produced_result.Complete||produced_result.Arrived)return;
 static Fleet_Drag_Probe journey;static std::vector<unsigned> expected;static unsigned started=0,arrived_render=0;
 if(!started){started=updates;expected={produced_result.Id};}
 if(updates>started+400)throw std::runtime_error("New cruiser UI journey exceeded its normal-update budget");
 Run_Fleet_Drag(updates,journey,&expected,capture_result.Planet);
 if(!journey.arrived)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);
 for(auto id:expected){
  auto* unit=collision::Find_Object_By_Id(registry,id);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=produced_result.Owner||
     Read<unsigned>(Read<void*>(unit,0x298),0x11c)!=produced_result.Type)
   throw std::runtime_error("New cruiser identity/type/owner changed during actual travel");
 }
 if(!arrived_render){arrived_render=renders;return;}
 if(renders<=arrived_render+5)return;
 produced_result.Arrived=true;produced_result.Destination=journey.target_id;
 std::fprintf(stderr,"Fork new unit travel complete: object=%u origin=%u destination=%u type=%u owner=%d ui_drag=1 update=%u\n",produced_result.Id,journey.origin_id,journey.target_id,produced_result.Type,produced_result.Owner,updates);std::fflush(stderr);
}
}

namespace engine::application {
void Probe_Fork_Conflict_Inventory(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_CONFLICT_INVENTORY")=="1";
 static const bool defended=engine::development::Environment("EAW_FORK_GROUND_BATTLE")=="1";
 static bool complete=false;if(!enabled||complete||!conquest_load_complete)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);auto* bar=engine::ui::Peek_Command_Bar();auto* player=leaf::Current_Pointer(players::Primary_Field<void>());auto* rows=Read<Planet_Record*>(bar,0xde0);auto* graph=engine::modes::Peek_Galactic_Pathfinder();
 if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
 // A defeated fleet can be restored at home, leaving the defended
 // planets outside the view. Pan only the hidden land diagnostic, then
 // re-evaluate visibility, route and actual orbital rows before selecting.
 static unsigned pan_planet=0x3fffff,pan_started=0,held=0,settled=0;
 auto key=[](unsigned code,bool down){
  SendMessageA(Current().Window,down?WM_KEYDOWN:WM_KEYUP,code,down?1:0xc0000001);
 };
 if(pan_planet!=0x3fffff){
  auto release=[&](){if(held)key(held,false);held=0;};
  if(updates>pan_started+300){release();throw std::runtime_error("Ground destination camera pan timed out");}
  if((GetKeyState(VK_SHIFT)|GetKeyState(VK_CONTROL)|GetKeyState(VK_MENU))&0x8000){release();return;}
  auto* target=collision::Find_Object_By_Id(registry,pan_planet);
  float x=std::numeric_limits<float>::quiet_NaN(),y=x;
  if(target)leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(target)+0x78,&x,&y,nullptr);
  if(!std::isfinite(x)||!std::isfinite(y)){release();throw std::runtime_error("Ground destination no longer projects");}
  RECT client{};GetClientRect(Current().Window,&client);
  x*=client.right;y*=client.bottom;
  const unsigned desired=y<60?VK_UP:y>client.bottom*.55f?VK_DOWN:x<380?VK_LEFT:x>client.right-100?VK_RIGHT:0;
  if(held!=desired)release();
  if(desired){
   if(!held){
    const auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),desired);
    if(binding<0x45||binding>0x48)throw std::runtime_error("Ground camera pan lacks a bound arrow key");
   }
   held=desired;key(held,true);settled=0;return;
  }
  if(!settled)settled=renders;
  if(renders<settled+6)return;
  std::fprintf(stderr,"Fork ground destination camera positioned: planet=%u x=%.1f y=%.1f keyboard_only=1 update=%u\n",pan_planet,x,y,updates);
 }
 unsigned candidate=0x3fffff;
 float pan_distance=std::numeric_limits<float>::infinity();
 const auto& inventory_units=battle_survivors.empty()?Drag_Probe_Units():battle_survivors;
 if(inventory_units.empty())throw std::runtime_error("Conflict inventory has no recorded source ship");
 if(!battle_survivors.empty())Verify_Battle_Units();
 auto* ship=collision::Find_Object_By_Id(registry,inventory_units.front());
 if(!ship||(Read<unsigned char>(ship,0x3a0)&2)||Read<int>(ship,0x58)!=Read<int>(player,0x4c))throw std::runtime_error("Conflict inventory source is not its recorded live local ship");
 auto* fleet=Read<void*>(ship,0x2b0);auto* origin=fleet?Read<void*>(fleet,0x2b0):nullptr;

 if(!fleet||!origin||Read<unsigned char>(fleet,0x336)==0xff||Read<unsigned char>(origin,0x335)==0xff)throw std::runtime_error("Conflict inventory has no genuine stationary source fleet");
 const unsigned prior_first=Drag_Probe_Units().empty()?0x3fffffu:Drag_Probe_Units().front();
 std::fprintf(stderr,"Fork conflict inventory source: ship=%u prior_first=%u prior_first_destroyed=%u actual_survivor=%u survivor_records=%llu casualty_records=%llu stationary=1 native_registry=1 update=%u\n",Read<unsigned>(ship,0x50),prior_first,unsigned(std::find(battle_destroyed.begin(),battle_destroyed.end(),prior_first)!=battle_destroyed.end()),unsigned(!battle_survivors.empty()),static_cast<unsigned long long>(battle_survivors.size()),static_cast<unsigned long long>(battle_destroyed.size()),updates);std::fflush(stderr);

 unsigned visible=0,contested=0;int frontier_score=-1;
 RECT client{};GetClientRect(Current().Window,&client);
 for(int i=0;i<Read<int>(bar,0xde8);++i){auto* planet=rows[i].Object;if(!planet)continue;auto* data=Read<unsigned char*>(planet,0xb8);if(!data||!data[0x2c9])continue;
  const auto id=Read<unsigned>(planet,0x50);float x=0,y=0;bool projected=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr)&&std::isfinite(x)&&std::isfinite(y);float pixel[2]{x*client.right,y*client.bottom};void* token=nullptr;bool pick=projected&&pixel[0]>=2&&pixel[1]>=2&&pixel[0]<client.right-2&&pixel[1]<client.bottom*7/10&&leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)==planet;
  const int owner=Read<int>(planet,0x58);auto* other=collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner);const int relation=other?Read<int*>(player,0x370)[owner]:-1;
  const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));Search_Request request{player,origin,planet,{1,1,1,1,1,1},{}};request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;request.Flags[1]=gate;request.Flags[2]=gate;game_stl::Vector<void*> path{};bool route=planet!=origin&&leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&path.Last[-1]==planet&&engine::modes::Validate_Galactic_Path(graph,&path);game_stl::Free_Storage(&path);
  unsigned fleets=0,hostile_fleets=0;
  std::vector<void*> seen;
  // RN's visibility query requires a planetary pack and cannot accept fleets.
  // Inspect only the actual native command-bar fleet rows exposed to the player.
  for(int slot=0;slot<3;++slot){auto* object=Read<void*>(&rows[i],8+8*slot);auto* widget=Read<void*>(&rows[i],0x20+8*slot);if(!object||!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))||Read<int>(widget,0xa8)!=0x1f2||(Read<unsigned char>(object,0x3a0)&2)||Read<unsigned char>(object,0x336)==0xff||Read<void*>(object,0x2b0)!=planet||std::find(seen.begin(),seen.end(),object)!=seen.end())continue;seen.push_back(object);
   ++fleets;int faction=Read<int>(object,0x58);auto* f=collision::Find_Owner_By_Index(players::Primary_Field<void>(),faction);int rel=f?Read<int*>(player,0x370)[faction]:-1;hostile_fleets+=rel==1;
   auto* contents=Read<void*>(object,0xc0);std::fprintf(stderr,"Fork conflict visible fleet: planet=%u fleet=%u owner=%d relation=%d members=%d\n",id,Read<unsigned>(object,0x50),faction,rel,contents?Read<int>(contents,0x18):0);
  }
  if(defended&&route&&relation==1&&Read<int>(data,0xe8)>0){
   const int station=Read<int>(data,0x148);
   std::fprintf(stderr,"Fork ground destination inspected: planet=%u station=%d hostile_fleets=%u pick=%u\n",id,station,hostile_fleets,unsigned(pick));
   if(!hostile_fleets&&station<=0&&frontier_target==0x3fffff){
    if(pick){
     frontier_target=id;
     std::fprintf(stderr,"Fork ground battle destination: planet=%u owner=%d surface=%d route=1 pick=1 update=%u\n",id,owner,Read<int>(data,0xe8),updates);std::fflush(stderr);
    }else if(pan_planet==0x3fffff&&std::isfinite(pixel[0])&&std::isfinite(pixel[1])){
     const float distance=std::abs(pixel[0]-std::clamp(pixel[0],380.f,client.right-100.f))+
                          std::abs(pixel[1]-std::clamp(pixel[1],60.f,client.bottom*.55f));
     if(distance>0&&distance<pan_distance){candidate=id;pan_distance=distance;}
    }
   }
  }
  if(!defended&&pick&&route&&relation==2){unsigned unknown=0;const auto& nodes=*reinterpret_cast<const game_stl::Vector<void*>*>(static_cast<const char*>(graph)+0x40);for(auto* n=nodes.First;n!=nodes.Last;++n)if(Read<void*>(*n,0)==planet){const auto& edges=*reinterpret_cast<const game_stl::Vector<Graph_Edge>*>(static_cast<const char*>(*n)+8);for(auto* e=edges.First;e!=edges.Last;++e)if(e->Index<nodes.size()){auto* next=Read<void*>(nodes.First[e->Index],0);if(next&&!Read<unsigned char>(Read<void*>(next,0xb8),0x2c9))++unknown;}}if(static_cast<int>(unknown)>frontier_score){frontier_score=static_cast<int>(unknown);frontier_target=id;}}
  ++visible;if(pick&&route&&hostile_fleets)++contested;
  std::fprintf(stderr,"Fork conflict planet: id=%u owner=%d relation=%d pick=%u route=%u fleets=%u hostile_fleets=%u surface=%d x=%.1f y=%.1f\n",id,owner,relation,unsigned(pick),unsigned(route),fleets,hostile_fleets,Read<int>(data,0xe8),pixel[0],pixel[1]);
 }
 if(defended&&frontier_target==0x3fffff&&candidate!=0x3fffff){
  pan_planet=candidate;pan_started=updates;return;
 }
 frontier_initial_known=visible;if((engine::development::Environment("EAW_FORK_FRONTIER_CONQUEST")=="1"||defended)&&frontier_target==0x3fffff)throw std::runtime_error("No naturally selectable validated frontier destination");
 complete=conflict_inventory_complete=true;std::fprintf(stderr,"Fork conflict inventory complete: source=%u planets=%u pickable_contested_routes=%u update=%u\n",Read<unsigned>(origin,0x50),visible,contested,updates);std::fflush(stderr);
}
}

namespace engine::application {
void Probe_Fork_Conflict_Explore(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_CONFLICT_EXPLORE")=="1";
 static unsigned stage=0,trips=0,started=0,arrived_render=0,initial_known=0;static std::vector<unsigned> expected,visited;static Fleet_Drag_Probe journey;
 if(!enabled||!conflict_inventory_complete||stage==3)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* registry=Read<void*>(mode,0x18);auto* bar=engine::ui::Peek_Command_Bar();auto* rows=Read<Planet_Record*>(bar,0xde0);auto* player=leaf::Current_Pointer(players::Primary_Field<void>());auto* graph=engine::modes::Peek_Galactic_Pathfinder();
 auto known=[&](){unsigned n=0;for(int i=0;i<Read<int>(bar,0xde8);++i){auto* p=rows[i].Object;if(p&&Read<unsigned char>(Read<void*>(p,0xb8),0x2c9))++n;}return n;};
 if(stage==0){auto* ship=collision::Find_Object_By_Id(registry,Drag_Probe_Units().front());auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;if(!contents)throw std::runtime_error("Exploration lost its restored native fleet");auto* units=Read<void**>(contents,0x10);for(int i=0;i<Read<int>(contents,0x18);++i)expected.push_back(Read<unsigned>(units[i],0x50));std::sort(expected.begin(),expected.end());if(expected.size()!=Campaign_Ship_Count(true,true))throw std::runtime_error("Exploration requires the complete restored fleet");initial_known=known();started=updates;stage=1;}
 if(updates>started+1800)throw std::runtime_error("Ordinary UI exploration exceeded its bounded simulation budget");
 if(stage==2){Run_Fleet_Drag(updates,journey,&expected,journey.target_id);if(!journey.arrived)return;if(!arrived_render){arrived_render=renders;return;}if(renders<arrived_render+10)return;++trips;visited.push_back(journey.target_id);std::fprintf(stderr,"Fork conflict exploration arrival: trip=%u origin=%u destination=%u ships=%llu selectable=%u update=%u\n",trips,journey.origin_id,journey.target_id,static_cast<unsigned long long>(expected.size()),known(),updates);std::fflush(stderr);journey={};arrived_render=0;stage=1;}
 if(stage!=1||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode)return;
 auto* ship=collision::Find_Object_By_Id(registry,expected.front());auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;auto* origin=fleet?Read<void*>(fleet,0x2b0):nullptr;if(!origin||::gameobject::Fleet_Target(nullptr,fleet))return;
 if(visited.empty())visited.push_back(Read<unsigned>(origin,0x50));
 RECT client{};GetClientRect(Current().Window,&client);unsigned target=0x3fffff,frontier_count=0,hostile_target=0x3fffff;int best=-1;
 const auto& nodes=*reinterpret_cast<const game_stl::Vector<void*>*>(static_cast<const char*>(graph)+0x40);
 for(int i=0;i<Read<int>(bar,0xde8);++i){auto* planet=rows[i].Object;if(!planet||planet==origin||!Read<unsigned char>(Read<void*>(planet,0xb8),0x2c9))continue;const unsigned id=Read<unsigned>(planet,0x50);if(std::find(visited.begin(),visited.end(),id)!=visited.end())continue;
  float x=0,y=0;if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr)||!std::isfinite(x)||!std::isfinite(y))continue;float pixel[2]{x*client.right,y*client.bottom};void* token=nullptr;if(pixel[0]<2||pixel[1]<2||pixel[0]>=client.right-2||pixel[1]>=client.bottom*7/10||leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token)!=planet)continue;
  const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));Search_Request request{player,origin,planet,{1,1,1,1,1,1},{}};request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;request.Flags[1]=gate;request.Flags[2]=gate;game_stl::Vector<void*> path{};const bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&path.Last[-1]==planet&&engine::modes::Validate_Galactic_Path(graph,&path);game_stl::Free_Storage(&path);if(!valid)continue;
  unsigned frontier=0;for(auto* n=nodes.First;n!=nodes.Last;++n)if(Read<void*>(*n,0)==planet){const auto& edges=*reinterpret_cast<const game_stl::Vector<Graph_Edge>*>(static_cast<const char*>(*n)+8);for(auto* e=edges.First;e!=edges.Last;++e)if(e->Index<nodes.size()){auto* next=Read<void*>(nodes.First[e->Index],0);if(next&&!Read<unsigned char>(Read<void*>(next,0xb8),0x2c9))++frontier;}}
  int owner=Read<int>(planet,0x58);auto* other=collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner);int relation=other?Read<int*>(player,0x370)[owner]:-1;
  if(relation==1){for(int slot=0;slot<3;++slot){auto* f=Read<void*>(&rows[i],8+8*slot);auto* w=Read<void*>(&rows[i],0x20+8*slot);if(f&&w&&!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))&&Read<int>(w,0xa8)==0x1f2&&Read<int>(f,0x58)==owner)hostile_target=id;}continue;}
  const int score=static_cast<int>(frontier)*10+(relation==2?1:0);if(score>best){best=score;target=id;frontier_count=frontier;}
 }
 if(hostile_target!=0x3fffff||trips>=3||target==0x3fffff){if(!trips)throw std::runtime_error("No unvisited naturally pickable exploration route");stage=3;std::fprintf(stderr,"Fork conflict exploration complete: trips=%u ships=%llu initially_selectable=%u now_selectable=%u hostile_destination=%u update=%u\n",trips,static_cast<unsigned long long>(expected.size()),initial_known,known(),hostile_target,updates);std::fflush(stderr);return;}
 std::fprintf(stderr,"Fork conflict exploration request: origin=%u destination=%u unknown_neighbors=%u update=%u\n",Read<unsigned>(origin,0x50),target,frontier_count,updates);std::fflush(stderr);journey={};journey.target_id=target;stage=2;Run_Fleet_Drag(updates,journey,&expected,target);
}
}

namespace engine::application {
void Probe_Fork_Contested_Battle(unsigned updates,unsigned renders){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_CONTESTED_BATTLE")=="1";
 static const bool auto_resolve=engine::development::Background()&&engine::development::Environment("EAW_FORK_SPACE_AUTO_RESOLVE")=="1";
 static const bool tactical=engine::development::Background()&&engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1";
 static LPARAM decision_point=0;static bool processed=false,report_seen=false,report_clicked=false;
 static unsigned stage=0,started=0,at_render=0,decision_update=0,target_id=0x3fffff,held=0;static DWORD decision_tick=0;static std::vector<unsigned> expected;static Fleet_Drag_Probe journey;static void* campaign=nullptr;
 if(Defend_Tactical()){
  if(!defend_encounter.Decision)return;
  if(!tactical||auto_resolve||enabled)throw std::runtime_error("Incompatible Defend encounter");
  if(!stage){
   // The approach already verified the pending battle and pickable control.
   // Resume at the shared stabilization, hover, press and release sequence.
   campaign=*engine::modes::Manager_Field<void*,0x38>();
   target_id=defend_encounter.Target;expected=defend_encounter.Roots;
   started=defend_encounter.Decision;at_render=renders;stage=4;
  }
 }else if(Base_Attack()||Scout_Journey()){
  // Travel already used the native queue. Reuse the pending conflict check,
  // visible Begin button and battle loader without running a second drag.
  if(!base_encounter.Queued)return;
  if(!stage){
   campaign=*engine::modes::Manager_Field<void*,0x38>();
   if(Scout_Journey())expected=scout_manifest;
   else if(Ion_Escort::Enabled())expected.assign(ion_escort.Sources,ion_escort.Sources+3);
   else expected={base_encounter.Ship};
   target_id=base_encounter.Destination;
   started=base_encounter.Queued;stage=3;
  }
  journey.departed=base_encounter.Departed;
 }else if(!patrol_overview&&(!enabled||!frontier_restore_complete||!conflict_inventory_complete))return;
 if(stage==7||stage==10||(stage==4&&!auto_resolve&&!tactical))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(campaign&&mode!=campaign)throw std::runtime_error("Contested diagnostic entered another mode before battle decision verification");
 auto* registry=Read<void*>(mode,0x18);auto* bar=engine::ui::Peek_Command_Bar();auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();auto* player=leaf::Current_Pointer(players::Primary_Field<void>());const int local=Read<int>(player,0x4c);
 auto key=[&](unsigned code,bool down){SendMessageA(Current().Window,down?WM_KEYDOWN:WM_KEYUP,code,down?1:0xc0000001);};
 auto project=[&](void* planet,float* pixel){RECT client{};GetClientRect(Current().Window,&client);float x=std::numeric_limits<float>::quiet_NaN(),y=x;if(!planet)return false;leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr);pixel[0]=x*client.right;pixel[1]=y*client.bottom;return std::isfinite(pixel[0])&&std::isfinite(pixel[1]);};
 if(stage&&updates>started+900){if(held)key(held,false);throw std::runtime_error("Contested fleet journey exceeded normal update budget without a battle decision");}
 if(stage==4){
  if(renders<=at_render+12)return;
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(tactical?0x235:0x236));
  if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))return;
  float world[4]{};(*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);
  if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return;
  float point[2]{x*client.right,y*client.bottom};
  {
   // Both battle decisions slide down from outside the client. A projected mesh
   // hit alone can name a button whose center is clipped or still moving.
   static LPARAM stable_point=0;static DWORD stable_tick=0;static unsigned stable_update=0;
   if(point[0]<2.0f||point[1]<2.0f||point[0]>=client.right-2.0f||point[1]>=client.bottom-2.0f){stable_tick=0;return;}
   const LPARAM candidate=MAKELPARAM(static_cast<short>(point[0]),static_cast<short>(point[1]));
   if(!stable_tick||candidate!=stable_point){stable_point=candidate;stable_tick=GetTickCount();stable_update=updates;return;}
   if(GetTickCount()-stable_tick<100||updates<stable_update+2)return;
  }
  void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,point,&hit);if(hit!=widget)return;
  decision_point=MAKELPARAM(static_cast<short>(point[0]),static_cast<short>(point[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,decision_point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(decision_point));stage=5;at_render=renders;decision_update=updates;decision_tick=GetTickCount();return;
 }
 if(stage==5){if(renders<=at_render+1||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  if(tactical){
   if(Defend_Tactical()){
    auto* head=leaf::Get_Item_470_If_Count_Positive_Entry(registry);
    auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
    float pixel[]{float(LOWORD(decision_point)),float(HIWORD(decision_point))};
    void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
    if(!head||Read<int>(registry,0x478)!=1||Read<int>(registry,0x490)||Read<unsigned>(head,0)!=target_id||
       local!=0||Read<int>(head,4)!=local||Read<int>(head,8)!=defend_encounter.Opponent||
       !button||hit!=button||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(button)))
     throw std::runtime_error("Defend Begin lost its pending battle or hovered control");
    std::fprintf(stderr,"Fork cruiser begin: planet=%u defender=%d x=%u y=%u hover=%u update=%u\n",
                 target_id,defend_encounter.Opponent,unsigned(LOWORD(decision_point)),unsigned(HIWORD(decision_point)),
                 decision_update,updates);
   }
   if(patrol_overview)Observe_Orbit_Registry(registry,false,Read<unsigned>(mode,0x10),target_id,1);
   Observe_Space_Retreat_Campaign_Cohort(campaign,expected.data(),static_cast<unsigned>(expected.size()));stage=10;tactical_begin_requested=true;tactical_campaign=campaign;tactical_target=target_id;tactical_requested_at=updates;
   std::fprintf(stderr,"Fork space tactical begin input issued: planet=%u widget=565 native_picker=1 update=%u\n",target_id,updates);std::fflush(stderr);
   tactical_button_held=true;tactical_down_tick=GetTickCount();tactical_down_render=renders;tactical_point=decision_point;
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,decision_point);return;
  }
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,decision_point);stage=11;at_render=renders;decision_update=updates;decision_tick=GetTickCount();
  std::fprintf(stderr,"Fork space auto resolve input down: planet=%u widget=566 native_picker=1 update=%u\n",target_id,updates);std::fflush(stderr);return;
 }
 if(stage==11){
  if(renders<=at_render+2||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,decision_point);stage=6;started=updates;at_render=renders;
  std::fprintf(stderr,"Fork space auto resolve clicked: planet=%u widget=566 native_picker=1 update=%u\n",target_id,updates);std::fflush(stderr);return;
 }
 if(stage==8){
  if(renders<=at_render+2||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,decision_point);stage=12;at_render=renders;decision_update=updates;decision_tick=GetTickCount();return;
 }
 if(stage==12){
  if(renders<=at_render+2||updates<=decision_update||GetTickCount()-decision_tick<75)return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,decision_point);report_clicked=true;stage=6;at_render=renders;
  std::fprintf(stderr,"Fork battle result continue clicked: dialog=%d update=%u\n",engine::ui::Battle_End().Dialog,updates);std::fflush(stderr);return;
 }
 if(stage==6){
  const int state=Read<int>(registry,0x618),count=Read<int>(registry,0x478);
  if(!processed&&(state==6||state==7||engine::ui::Space_Auto_Resolve().Active||engine::ui::Dialog_Activity().Battle_End)){processed=true;std::fprintf(stderr,"Fork space auto resolve processing: planet=%u state=%d active=%u result_active=%u update=%u\n",target_id,state,unsigned(engine::ui::Space_Auto_Resolve().Active),unsigned(engine::ui::Dialog_Activity().Battle_End),updates);std::fflush(stderr);}
  if(engine::ui::Dialog_Activity().Battle_End){
   if(report_clicked)return;
   auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Battle_End().Dialog));
   if(!dialog||dialog->Fade!=1.f||!dialog->Enabled||dialog->Closed)return;
   game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_CONTINUE_BUTTON",19);
   auto* gadget=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);
   if(!gadget||!gadget->Active||!gadget->Enabled||!gadget->Text.Size)return;
   RECT client{};GetClientRect(Current().Window,&client);
   decision_point=MAKELPARAM(static_cast<short>((dialog->X+gadget->Geometry[0]+gadget->Geometry[2]*.5f)*client.right),static_cast<short>((dialog->Y+gadget->Geometry[1]+gadget->Geometry[3]*.5f)*client.bottom));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,decision_point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(decision_point));report_seen=true;stage=8;at_render=renders;decision_update=updates;decision_tick=GetTickCount();
   std::fprintf(stderr,"Fork battle result ready: dialog=%d enabled_continue=1 update=%u\n",dialog->Id,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }

  if(!processed||!report_seen||!report_clicked||count!=0||state!=-1||*engine::modes::Manager_Field<int,0x2c>()>0)return;
  unsigned surviving=0;battle_survivors.clear();battle_destroyed.clear();for(auto id:expected){auto* unit=collision::Find_Object_By_Id(registry,id);if(unit&&!(Read<unsigned char>(unit,0x3a0)&2)){++surviving;battle_survivors.push_back(id);}else battle_destroyed.push_back(id);}battle_resolve_complete=true;
  stage=7;std::fprintf(stderr,"Fork space auto resolve complete: planet=%u survivors=%u tracked=%llu queue_empty=1 state=%d pause=%d update=%u\n",target_id,surviving,static_cast<unsigned long long>(expected.size()),state,*engine::modes::Manager_Field<int,0x2c>(),updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }
 if(stage==0){
  if(camera->Mode||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
  auto* ship=collision::Find_Object_By_Id(registry,sortie_ship!=0x3fffff?sortie_ship:patrol_overview?41202u:Drag_Probe_Units().front());auto* fleet=ship?Read<void*>(ship,0x2b0):nullptr;auto* origin=fleet?Read<void*>(fleet,0x2b0):nullptr;auto* contents=fleet?Read<void*>(fleet,0xc0):nullptr;if(!origin||!contents||::gameobject::Fleet_Target(nullptr,fleet))throw std::runtime_error("Contested journey lost restored stationary fleet");
  auto* units=Read<void**>(contents,0x10);for(int i=0;i<Read<int>(contents,0x18);++i)expected.push_back(Read<unsigned>(units[i],0x50));std::sort(expected.begin(),expected.end());
  if(sortie_ship!=0x3fffff){
   if(!tactical||local!=0||Read<unsigned>(fleet,0x50)!=sortie_fleet||expected!=std::vector<unsigned>{sortie_ship})
    throw std::runtime_error("Expected a solo hero departure");
  }else if(patrol_overview){
   const bool revisit=Return_To_Byss();
   auto group=revisit?std::vector<unsigned>{296,298,787,831,41202}:
                            std::vector<unsigned>{279,286,291,296,298,787,831,41202};
   if(revisit&&Replace_Byss_Wing()){
    group.insert(group.end(),replacement_squadrons.begin(),replacement_squadrons.end());
    std::sort(group.begin(),group.end());
   }
   if(!tactical||local!=0||Read<unsigned>(fleet,0x50)!=295||Read<unsigned>(origin,0x50)!=(revisit?24u:13u)||
      expected!=group)throw std::runtime_error("Unexpected Rebel attack group at departure");
  }else if(expected.size()!=Campaign_Ship_Count(true,true))throw std::runtime_error("Contested journey requires all restored ships");
  auto* rows=Read<Planet_Record*>(bar,0xde0);auto* graph=engine::modes::Peek_Galactic_Pathfinder();
  for(int i=0;i<Read<int>(bar,0xde8);++i){auto* target=rows[i].Object;if(!target||(patrol_overview&&Read<unsigned>(target,0x50)!=7)||!Read<unsigned char>(Read<void*>(target,0xb8),0x2c9))continue;const int owner=Read<int>(target,0x58);if(!collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner)||Read<int*>(player,0x370)[owner]!=1)continue;
   const auto gate=static_cast<unsigned char>(leaf::Get_Object_Gate(fleet));Search_Request request{player,origin,target,{1,1,1,1,1,1},{}};request.Flags[0]=Read<unsigned char>(Read<void*>(player,0x68),0x108)!=0||gate!=0;request.Flags[1]=gate;request.Flags[2]=gate;game_stl::Vector<void*> path{};const bool valid=leaf::Find_Object_Path_WS(graph,&request,&path)&&path.size()>1&&path.First[0]==origin&&path.Last[-1]==target&&engine::modes::Validate_Galactic_Path(graph,&path);game_stl::Free_Storage(&path);if(!valid)continue;
   target_id=Read<unsigned>(target,0x50);started=updates;stage=1;campaign=mode;auto* type=Read<void*>(target,0x298);std::fprintf(stderr,"Fork contested destination: planet=%u name=%s owner=%d local=%d validated_path=1 ships=%llu update=%u\n",target_id,reinterpret_cast<const game_stl::String*>(static_cast<char*>(type)+0xf8)->c_str(),owner,local,static_cast<unsigned long long>(expected.size()),updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
  }
  throw std::runtime_error("Expanded campaign has no naturally known hostile destination with a valid path");
 }
 auto* target=collision::Find_Object_By_Id(registry,target_id);
 if(stage==1){
  // Native binding lookup observes physical modifiers on this shared desktop.
  // Wait for their release without changing the key-state policy or bindings.
  static bool modifiers_waiting=false;
  const bool modifiers=(GetKeyState(VK_SHIFT)&0x8000)||(GetKeyState(VK_CONTROL)&0x8000)||(GetKeyState(VK_MENU)&0x8000);
  if(modifiers){if(held){key(held,false);held=0;}if(!modifiers_waiting){modifiers_waiting=true;std::fprintf(stderr,"Fork contested pan waiting: physical_modifier=1 update=%u\n",updates);std::fflush(stderr);}return;}
  if(modifiers_waiting){modifiers_waiting=false;std::fprintf(stderr,"Fork contested pan resumed: physical_modifiers_clear=1 update=%u\n",updates);std::fflush(stderr);}
  // Synthetic window events do not alter physical GetKeyState; issue normal
  // repeated key messages rather than changing the engine key-state policy.
  if(held)key(held,true);
  float pixel[2]{};if(!project(target,pixel))throw std::runtime_error("Contested planet cannot project");RECT client{};GetClientRect(Current().Window,&client);unsigned desired=0;if((updates-started)%20==0){auto binding=held?leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),held):0;auto* hud=engine::ui::HUD_Field<void,0>();std::fprintf(stderr,"Fork contested pan observation: x=%.1f y=%.1f camera=%.3f,%.3f held=%u native_key=%u update=%u\n",pixel[0],pixel[1],camera->Start[0],camera->Start[1],held,binding>=0x45&&binding<=0x48?unsigned(Read<unsigned char>(hud,0x8e0+binding-0x45)):0,updates);std::fflush(stderr);}if(pixel[1]<60)desired=VK_UP;else if(pixel[1]>client.bottom*0.55f)desired=VK_DOWN;else if(pixel[0]>client.right-100)desired=VK_RIGHT;else if(pixel[0]<380)desired=VK_LEFT;
  if(desired!=held){if(held)key(held,false);held=0;if(desired){auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),desired);if(binding<0x45||binding>0x48)throw std::runtime_error("Contested camera pan has no actual native arrow-key binding");key(desired,true);held=desired;}else{stage=2;at_render=renders;std::fprintf(stderr,"Fork contested camera positioned: planet=%u x=%.1f y=%.1f keyboard_only=1 update=%u\n",target_id,pixel[0],pixel[1],updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}}else if(!desired){stage=2;at_render=renders;}return;
 }
 if(stage==2&&renders>at_render+5){Run_Fleet_Drag(updates,journey,&expected,target_id,sortie_fleet);if(journey.queued){stage=3;std::fprintf(stderr,"Fork contested fleet order queued: origin=%u destination=%u ships=%llu ui_drag=1 update=%u\n",journey.origin_id,target_id,static_cast<unsigned long long>(expected.size()),updates);std::fflush(stderr);}return;}
 if(stage==3){
  if(!Base_Attack()&&!Scout_Journey())Run_Fleet_Drag(updates,journey,&expected,target_id,sortie_fleet);
  const int count=Read<int>(registry,0x478);auto* queue=Read<unsigned char*>(registry,0x470);if(count<0||count>1024)throw std::runtime_error("Invalid native space battle count");
  if(count>0&&(updates%100)==0){
   std::fprintf(stderr,"Fork contested pending observation: count=%d queue_planet=%u departed=%u state=%d selected=%p pause=%d update=%u\n",count,queue?Read<unsigned>(queue,0):0,unsigned(journey.departed),Read<int>(registry,0x618),*engine::modes::Manager_Field<void*,0x1d0>(),*engine::modes::Manager_Field<int,0x2c>(),updates);
   std::fprintf(stderr,"Fork contested render guards: mode=%d hidden=%u modal=%d enabled=%u\n",Read<int>(bar,0x211c),Read<unsigned char>(bar,0x2699),Read<int>(bar,0x26a0),Read<unsigned char>(bar,0x26a4));
   for(unsigned id:{0x233u,0x2aeu}){auto* shell=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!shell)continue;auto* metadata=Read<void*>(shell,0x80);auto* model=Read<void*>(shell,0xc8);std::fprintf(stderr,"Fork contested shell observation: id=%u hidden_chain=%u flags=%u hidden=%u model=%p metadata=%p transform=%u visibility=%u scene=%u\n",id,unsigned(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(shell))),Read<unsigned char>(shell,0xc0),Read<unsigned char>(shell,0xd0),model,metadata,metadata?Read<unsigned char>(metadata,0x3e1):0,metadata?Read<unsigned char>(metadata,0x3e2):0,metadata?Read<unsigned char>(metadata,0x3e3):0);if(model)std::fprintf(stderr,"Fork contested model observation: shell=%u name=%s flags=%u render=%p animation_table=%p animation=%p frame=%.3f speed=%.3f time=%.3f mode=%u\n",id,metadata?reinterpret_cast<const game_stl::String*>(static_cast<char*>(metadata)+0x150)->c_str():"",Read<unsigned char>(model,0x8c),Read<void*>(model,0x48),Read<void*>(model,0xb0),Read<void*>(model,0xb8),Read<float>(model,0xd0),Read<float>(model,0xd4),Read<float>(model,0x148),Read<unsigned>(model,0xc8));if(model){auto* render=Read<void*>(model,0x48);auto* animation=Read<void*>(model,0xb8);if(render)std::fprintf(stderr,"Fork contested hierarchy observation: shell=%u render_flags=%u render_flags2=%u animation_mode=%u render_animation=%p frame=%.3f skeleton=%u animation_bones=%u scene_flags=%u\n",id,Read<unsigned char>(render,0x30),Read<unsigned char>(render,0x31),Read<unsigned>(render,0x170),Read<void*>(render,0x178),Read<float>(render,0x180),engine::graphics::Skeleton_Count(Read<void*>(render,0xe8)),animation?(*reinterpret_cast<unsigned(***)(void*)>(animation))[8](animation):0,metadata?Read<unsigned char>(metadata,0x3e5):0);if(render&&animation){float sample[12]{};(*reinterpret_cast<void(***)(void*,int,float,void*)>(animation))[12](animation,0,Read<float>(model,0xd0),sample);auto* skeleton=Read<void*>(render,0xe8);auto* matrices=Read<float*>(skeleton,0x28);std::fprintf(stderr,"Fork contested root sample: shell=%u sample=%.3f,%.3f,%.3f world_root=%.3f,%.3f,%.3f world_bone1=%.3f,%.3f,%.3f flags1=%u\n",id,sample[3],sample[7],sample[11],matrices[3],matrices[7],matrices[11],matrices[15],matrices[19],matrices[23],Read<unsigned char*>(skeleton,0x10)[1]);}}}
   for(unsigned id:{0x235u,0x236u,0x2b0u}){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget)continue;std::fprintf(stderr,"Fork contested widget flags: id=%u hidden_chain=%u flags=%u\n",id,unsigned(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))),Read<unsigned char>(widget,0xc0));std::fprintf(stderr,"Fork contested button binding: id=%u state=%d bone=%d parent=%p image_flags=%u image_flags2=%u\n",id,Read<int>(widget,0x5f0),Read<int>(widget,0xa0),Read<void*>(widget,0x88),Read<unsigned char>(widget,0x284),Read<unsigned char>(widget,0x285));float position[4]{};(*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,position);std::fprintf(stderr,"Fork contested button position: id=%u x=%.3f y=%.3f z=%.3f\n",id,position[0],position[1],position[2]);for(unsigned offset:{0xfc0u,0xfd0u}){float ax=0,ay=0;const auto ok=leaf::Project_World_Point_BW(Read<void*>(bar,offset),position,&ax,&ay,nullptr);RECT client{};GetClientRect(Current().Window,&client);float point[2]{ax*client.right,ay*client.bottom};void* hit=nullptr;if(ok)leaf::Select_Mouse_Widget_XP(bar,point,&hit);std::fprintf(stderr,"Fork contested camera probe: id=%u camera=%x projected=%u x=%.1f y=%.1f hit=%d\n",id,offset,unsigned(ok),point[0],point[1],hit?Read<int>(hit,0xa8):-1);}auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);if(!bounds)continue;float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)},x=0,y=0;const auto projected=leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr);RECT client{};GetClientRect(Current().Window,&client);float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;if(projected)leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);std::fprintf(stderr,"Fork contested widget observation: id=%u hidden_chain=%u projected=%u x=%.1f y=%.1f hit=%d flags=%u\n",id,unsigned(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))),unsigned(projected),pixel[0],pixel[1],hit?Read<int>(hit,0xa8):-1,Read<unsigned char>(widget,0xc0));}
   static bool captured=false;if(!captured){captured=true;engine::graphics::Request_Development_Stage_Capture();}std::fflush(stderr);
  }
  for(int i=0;queue&&i<count;++i){auto* record=queue+i*0x58;const int attacker=Read<int>(record,4),defender=Read<int>(record,8);if(Read<unsigned>(record,0)!=target_id||(attacker!=local&&defender!=local))continue;const int other=attacker==local?defender:attacker;if(!collision::Find_Owner_By_Index(players::Primary_Field<void>(),other)||Read<int*>(player,0x370)[other]!=1)throw std::runtime_error("Contested battle participants do not include a native hostile player");if(!journey.departed)return;
   for(unsigned id:{0x235u,0x2b0u}){auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;// Decision buttons expose their bone position through slot10. Slot76
   // is their text quad, whose center is not the model's picking location.
   float world[4]{};(*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);float x=0,y=0;RECT client{};GetClientRect(Current().Window,&client);if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))continue;float pixel[2]{x*client.right,y*client.bottom};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);if(hit!=widget)continue;
    if(Interdict_Attack()){
     if(attacker!=local||defender<0)throw std::runtime_error("Invalid gravity encounter roles");
     base_encounter.Defender=defender;
    }
    stage=4;at_render=renders;started=updates;std::fprintf(stderr,"Fork contested battle ready: planet=%u attacker=%d defender=%d ships=%llu battle_count=%d attack_widget=%u native_pending_record=1 ui_pickable=1 update=%u\n",target_id,attacker,defender,static_cast<unsigned long long>(expected.size()),count,id,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
   }
  }
 }
}
}
