#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/application/background_pointer.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/saves/space_visibility.hpp"
#include "game/modes/movement_system.hpp"
#include "game/render/cull_tree.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "regression_input.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/simulation/random_state.hpp"
#include "menu_probe.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/perception.hpp"
#include "game/config/production.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/visibility/grid.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include <unordered_map>
#include <vector>
#include "game/events/ev_b/move_to_ray_facing_event.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/events/ev_a/move_to_ray_event.hpp"
#include "movement_probe.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/events/ev_c/reinforce_event.hpp"
#include "game/events/ev_c/move_to_position_event.hpp"
#include "game/events/ev_a/select_event.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include <algorithm>
#include <array>
#include <set>
#include "core/hook.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/ui/named_control.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/gadget.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/events/ev_b/stop_movement_event.hpp"
#include "game/events/ev_b/control_group_event.hpp"
#include "game/events/ev_d/select_all_event.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/events/queue.hpp"
#include "game/events/ev_b/tactical_special_ability_with_dummy_target_event.hpp"
#include "game/events/ev_a/tactical_special_ability_event.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/profile/player_profile.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/statics/msvc_stl.hpp"
#include <limits>
#include <charconv>
#include "tactical_controls.hpp"
#include "content_title.hpp"
#include "campaign_commands.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "runtime.hpp"
#include "development_session.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/modal_state.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/render/frame_diagnostic_capture.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/ability/force_telekinesis_runtime.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/collision/collision_common.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>
namespace engine::application {
static void Trace_Ion_Stack() noexcept;
static bool Kuat_Combined(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_KUAT_COMBINED")=="1";
 return enabled;
}
bool Kuat_Drop_Enabled(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_KUAT_DROP")=="1";
 return enabled||Kuat_Combined();
}
bool Byss_Assault(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1"&&
    engine::development::Environment("EAW_FORK_BYSS_ASSAULT")=="1";
 return enabled;
}
bool Restoring_Byss_Battle(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1"&&
    engine::development::Environment("EAW_FORK_BYSS_CHECKPOINT")=="load";
 return enabled;
}
bool Kuat_Withdrawal_Enabled(){
 static const bool enabled=Kuat_Drop_Enabled()&&engine::development::Environment("EAW_FORK_LAND_RETREAT")=="1";
 return enabled;
}
namespace {
template<class T>T Read(const void* p,unsigned offset){T v;std::memcpy(&v,static_cast<const char*>(p)+offset,sizeof v);return v;}
template<class F>F Slot(void* p,unsigned index){return reinterpret_cast<F>((*static_cast<void***>(p))[index]);}
bool Modifiers(){return (GetKeyState(VK_SHIFT)&0x8000)||(GetKeyState(VK_CONTROL)&0x8000)||(GetKeyState(VK_MENU)&0x8000);}
struct Orders_Probe {unsigned Phase=0,Render=0,Started=0,Issued=0,LastTrace=0,IdleSince=0,Id=0x3fffff;DWORD Tick=0;void* Unit=nullptr;LPARAM Point=0;float Start[3]{},Target[3]{},Distance=0;bool Orders=false,Captured=false,MotionCaptured=false;};
float Distance2(const float* a,const float* b){const float x=a[0]-b[0],y=a[1]-b[1];return x*x+y*y;}
bool Attack_Enabled(){static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_SPACE_TACTICAL_ATTACK")=="1";return enabled;}
bool Fire_Enabled(){static const bool enabled=engine::development::Environment("EAW_FORK_SPACE_TACTICAL_FIRE")=="1";return Attack_Enabled()&&enabled;}
bool Damage_Enabled(){static const bool enabled=engine::development::Environment("EAW_FORK_SPACE_TACTICAL_DAMAGE")=="1";return Fire_Enabled()&&enabled;}
bool Scout_Enabled(){static const bool enabled=engine::development::Environment("EAW_FORK_SPACE_TACTICAL_SCOUT")=="1";return Attack_Enabled()&&enabled;}
// A separate saved-battle check attributes any hit in the opening volley.
// The existing first-projectile fixture still requires its exact first shot.
bool Transport_Restore(){
 static const bool restore=Transport_Checkpoint_Enabled()&&engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 return restore;
}
// The second save uses the normal options dialog in an already resumed battle.
enum class TransportResave { Off, Stable, Loss };
TransportResave Resave_Mode(){
 static const auto mode=[](){
  if(!Transport_Restore())return TransportResave::Off;
  const auto setting=engine::development::Environment("EAW_FORK_TRANSPORT_RESAVE");
  if(setting=="loss")return TransportResave::Loss;
  if(setting=="stable")return TransportResave::Stable;
  return TransportResave::Off;
 }();
 return mode;
}
bool Flagship_Restore_Enabled(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_FLAGSHIP_CHECKPOINT")=="1"&&
    engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")=="1";
 return enabled;
}
bool Byss_Attack(){
 static const bool requested=engine::development::Environment("EAW_FORK_PATROL_ROUTE")=="1";
 return (requested||Byss_Assault())&&Scout_Enabled();
}
bool Byss_Formation(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_BYSS_FORMATION")=="1";
 return enabled&&Byss_Attack();
}
bool Volley_Enabled(){
 static const bool requested=engine::development::Background()&&
    (engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1"||Flagship_Restore_Enabled()||Byss_Attack())&&
    engine::development::Environment("EAW_FORK_BATTLE_VOLLEY")=="1";
 return requested&&Fire_Enabled();
}
struct Attack_Probe {
 unsigned VolleyIds[64]{},VolleyCount=0;
 bool VolleyHit=false;
 unsigned Phase=0,Started=0,Render=0,LastTrace=0,Held=0,PanUpdate=0,ActorId=0,TargetId=0,QueryReports=0,EventReports=0;
 int Player=-1;DWORD Tick=0;void* Actor=nullptr;void* Target=nullptr;void* Registry=nullptr;LPARAM Point=0;
 bool Armed=false,Released=false,Entered=false,Returned=false,Accepted=false,MouseDown=false;
 unsigned ReleaseWaits=0,ActorSample=0,ActorFlags=0;
 float ActorHealth=0;
 bool DamageSeen=false;unsigned DamageStarted=0,DamageCandidates=0,DamageOtherHits=0,DamageLastTrace=0,CollisionTraces=0,ExpiryTraces=0,RawDamageTraces=0,ProjectileId=0x3fffff;const void* Projectile=nullptr;
 bool FireSeen=false,FireInventory=false;unsigned FireReports=0,FireStarted=0,ProducerCount=0,ProducerIds[16]{};
 unsigned ScoutStarted=0,ScoutEnded=0,ScoutId=0;void* ScoutTarget=nullptr;
 unsigned ScoutAnchorId=0x3fffff;void* ScoutAnchor=nullptr;
 unsigned PanSample=0,PanSampleStarted=0,PanWaitUntil=0;float PanSamplePoint[2]{},PanMotion[4][2]{};
 float ScoutOrigin[3]{},ScoutPoint[3]{},ScoutDistance=0;
 bool FormationSample=false,StationLeg=false;
 bool Behind=false,ScoutSent=false,ScoutOrders=false,ScoutProgress=false,ScoutNotNeeded=false;
};
Attack_Probe& Attack_State(){static Attack_Probe state;return state;}
bool Land_Retreat_Enabled(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_LAND_RETREAT")=="1";
 return (enabled&&Land_Contact_Enabled())||Kuat_Withdrawal_Enabled();
}
bool Withdraw_After_Loss(){
 static const bool enabled=Land_Retreat_Enabled()&&engine::development::Environment("EAW_FORK_LAND_RETREAT_AFTER_LOSS")=="1";
 return enabled;
}
bool Battle_Finish_Enabled();
bool Partial_Withdrawal_Enabled(){
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_TRANSPORT_RETREAT")=="partial";
 return enabled&&Battle_Finish_Enabled();
}
enum class DamageWithdrawal { Off, FirstHit, Intermediate, HalfHull };
DamageWithdrawal Damage_Withdrawal_Mode(){
 static const auto mode=[](){
  if(!Transport_Restore()||engine::development::Environment("EAW_FORK_TRANSPORT_RELOAD")!="1")
   return DamageWithdrawal::Off;
  const auto setting=engine::development::Environment("EAW_FORK_TRANSPORT_RETREAT");
  if(setting=="damage")return DamageWithdrawal::FirstHit;
  if(setting=="intermediate")return DamageWithdrawal::Intermediate;
  if(setting=="half")return DamageWithdrawal::HalfHull;
  return DamageWithdrawal::Off;
 }();
 return mode;
}
bool Tracking_Retreat_Losses(){
 const auto mode=Damage_Withdrawal_Mode();
 return mode==DamageWithdrawal::Intermediate||mode==DamageWithdrawal::HalfHull;
}
bool Transport_Retreat_Enabled(){
 static const bool enabled=engine::development::Background()&&
     (engine::development::Environment("EAW_FORK_TRANSPORT_RETREAT")=="1"||
      engine::development::Environment("EAW_FORK_TRANSPORT_RETREAT")=="early");
 return Partial_Withdrawal_Enabled()||Damage_Withdrawal_Mode()!=DamageWithdrawal::Off||(enabled&&Battle_Finish_Enabled());
}
bool Aura_Checkpoint(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_WEAKEN_SAVE")=="1";
 return enabled;
}
bool Restored_Hero(){
 return Restoring_Byss_Battle()&&Aura_Checkpoint();
}
bool Patrol_Sortie(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_PATROL_ROUTE")=="1";
 return enabled;
}
bool Retreat_Enabled(){static const bool enabled=engine::development::Environment("EAW_FORK_SPACE_TACTICAL_RETREAT")=="1";return ((Damage_Enabled()||Patrol_Sortie()||Restoring_Byss_Battle())&&enabled)||Transport_Retreat_Enabled();}
struct Retreat_Probe {unsigned Phase=0,Started=0,Render=0,Update=0,Frame=0,LastTrace=0,UiTrace=0,PickTrace=0;DWORD Tick=0;LPARAM Point=0;void* Planet=nullptr;const void* Coordinator=nullptr;bool Event=false,NativeCompleted=false,Interrupted=false;Attack_Probe Navigation;void* PanPlanet=nullptr;unsigned PanStopped=0,TravelStopped=0;};
Retreat_Probe& Retreat_State(){static Retreat_Probe state;return state;}
// Private campaign journey. Wait for a real result, optionally requesting a normal retreat.
bool Scout_Roundtrip(){
 using engine::development::Environment;
 static const bool requested=engine::development::Background()&&
   Environment("EAW_FORK_SCOUT_ROUNDTRIP")=="1"&&Environment("EAW_FORK_SCOUT_SURVEY")=="tactical"&&
   Environment("EAW_FORK_CAMPAIGN")=="SANDBOX_EQUAL_FOOTING_EMPIRE"&&
   Environment("EAW_FORK_SPACE_TACTICAL")=="1"&&Environment("EAW_FORK_POSTBATTLE_SAVE")=="1"&&
   Environment("EAW_FORK_RESTORE_EXISTING").empty()&&Environment("EAW_FORK_SPACE_AUTO_RESOLVE").empty()&&
   Environment("EAW_FORK_SPACE_TACTICAL_ORDERS").empty()&&Environment("EAW_FORK_BATTLE_VOLLEY").empty()&&
   Environment("EAW_FORK_SPACE_TACTICAL_RETREAT").empty();
 return requested&&engine::development::Current().Installed&&Current().Windowed&&!Base_Title()&&
   !Attack_Enabled()&&!Retreat_Enabled();
}
bool Scout_Withdrawal(){
 static const bool requested=engine::development::Environment("EAW_FORK_SCOUT_WITHDRAW")=="1";
 return requested&&Scout_Roundtrip();
}
bool Campaign_Cohort_Enabled(){
 static const bool enabled=engine::development::Environment("EAW_FORK_RETREAT_COHORT_TRACE")=="1";
 return (Retreat_Enabled()&&enabled)||Scout_Roundtrip();
}
struct Campaign_Cohort_Row {unsigned Id=0,Type=0,Flags=0;int Owner=-1;const void* Object=nullptr;bool PendingDeath=false,NativeRemoved=false,SquadronRemoved=false;};
struct Campaign_Cohort_Probe {void* Mode=nullptr;void* Registry=nullptr;unsigned Count=0;bool Captured=false,BeforeFinish=false,AfterFinish=false;Campaign_Cohort_Row Rows[128]{};};
Campaign_Cohort_Probe& Campaign_Cohort_State(){static Campaign_Cohort_Probe state;return state;}
void Trace_Campaign_Cohort(const char* stage,void* registry) noexcept {
 if(!Campaign_Cohort_Enabled())return;auto& c=Campaign_Cohort_State();if(!c.Captured||registry!=c.Registry)return;
 const auto& retreat=Retreat_State();
 std::fprintf(stderr,"Fork retreat campaign cohort batch: stage=%s records=%u event=%u native_completed=%u before_finish=%u after_finish=%u read_only=1 no_success=1\n",stage,c.Count,unsigned(retreat.Event),unsigned(retreat.NativeCompleted),unsigned(c.BeforeFinish),unsigned(c.AfterFinish));
 for(unsigned i=0;i<c.Count;++i){auto& row=c.Rows[i];auto* object=collision::Find_Object_By_Id(registry,row.Id);auto* type=object?Read<void*>(object,0x298):nullptr;auto* parent=object?Read<void*>(object,0x2b0):nullptr;const unsigned flags=object?Read<unsigned>(object,0x3a0):0;
  if(!std::strcmp(stage,"before_finish"))row.PendingDeath=object==row.Object&&type&&Read<unsigned>(type,0x11c)==row.Type&&Read<int>(object,0x58)==row.Owner&&(flags&6)==4;
  if(!std::strcmp(stage,"after_finish"))row.NativeRemoved=row.PendingDeath&&(!object||(flags&2));
  std::fprintf(stderr,"Fork retreat campaign cohort record: stage=%s id=%u registered=%u same_object=%u type=%u expected_type=%u owner=%d expected_owner=%d flags=%x pending_death=%u parent=%u read_only=1 no_success=1\n",stage,row.Id,unsigned(object!=nullptr),unsigned(object==row.Object),type?Read<unsigned>(type,0x11c):0,row.Type,object?Read<int>(object,0x58):-1,row.Owner,flags,unsigned(object&&(flags&4)),parent?Read<unsigned>(parent,0x50):0x3fffffu);
 }
 std::fflush(stderr);
}
bool First_Projectile_Trace_Eligible(const void* projectile) noexcept {
 if(!Damage_Enabled()||!projectile)return false;const auto& state=Attack_State();
 if(!state.FireSeen||state.DamageSeen||projectile!=state.Projectile||!state.Registry)return false;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode||Read<void*>(mode,0x18)!=state.Registry)return false;
 return Read<unsigned>(projectile,0x50)==state.ProjectileId&&collision::Find_Object_By_Id(state.Registry,state.ProjectileId)==projectile;
}
bool Matches_Attack(const AttackEventClass& event,const Attack_Probe& state) noexcept {
 if(!state.Armed||state.Phase==4||event.PlayerID!=state.Player||static_cast<unsigned>(event.Target_ID)!=state.TargetId||event.Target_Count<0||event.Target_Count>0x7f)return false;
 if(event.Target_Count){for(int i=0;i<event.Target_Count;++i)if(static_cast<unsigned>(event.Target_List[i])==state.ActorId)return true;return false;}
 // The real UI passes a null command-object vector. Count0 means the native
 // player's selected membership list, exactly as Execute_Attack_Event_ZL uses.
 if(!state.Registry||!state.Actor)return false;
 const auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(state.Registry),event.PlayerID);
 const auto* head=reinterpret_cast<const char*>(list)+8;auto* node=Read<const void*>(head,8);const int count=Read<int>(list,0x30);
 for(int i=0;node&&node!=head&&i<count;++i){if(Read<const void*>(node,0x18)==static_cast<const char*>(state.Actor)+0x18)return true;node=Read<const void*>(node,8);}
 return false;
}
// Report the definitions that survived the actual mount, XML load and inheritance.
// No gameplay commands or eligibility queries are needed to enumerate them.
static void Trace_Suite_Definitions(){
 static bool done=false;
 if(done||!engine::development::Background()||engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1")return;
 auto* directory=foundation::Type_Directory_Data();
 const int count=foundation::Type_Directory_Count(directory);
 unsigned records=0;
 for(int i=0;i<count;++i){
  auto* type=foundation::Type_Directory_Element_As<char>(directory,i);
  if(!type)continue;
  const auto* name=reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str();
  const auto* end=Read<void**>(type,0x1ab8);
  for(auto** it=Read<void**>(type,0x1ab0);it!=end;++it){
   if(!*it)continue;
   std::fprintf(stderr,"Fork suite definition: type=%s ability=%d recharge=%.9g duration=%.9g\n",
                name,Read<int>(*it,0x18),Read<float>(*it,0x24),Read<float>(*it,0x28));
   ++records;
  }
 }
 std::fprintf(stderr,"Fork suite definitions complete: types=%d records=%u\n",count,records);
 std::fflush(stderr);done=true;
}
const char* Attack_Type_Name(const void* object){
 auto* type=Read<const void*>(object,0x298);return type?reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8)->c_str():"<null>";
}
// Capture positions of the actual movable roots, including fighter teams.
// Resolve IDs again in each sample. No selection or order is changed here.
void Formation_Positions(void* mode,const char* phase,unsigned updates){
 if(!Byss_Formation())return;
 auto* registry=Read<void*>(mode,0x18);
 auto* movement=Slot<void*(*)(void*)>(mode,69)(mode);
 if(!registry||!movement)throw std::runtime_error("Missing Byss formation registry");
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<void*>(unit,0x2b0)||(Read<unsigned>(unit,0x3a0)&2))continue;
  const int owner=Read<int>(unit,0x58);
  if(owner==0){
   if(!leaf::Can_Move_Object_PU(movement,unit))continue;
  }else if(owner!=1||std::strcmp(Attack_Type_Name(unit),"TARTAN_PATROL_CRUISER"))continue;
  std::fprintf(stderr,"Fork formation position: phase=%s update=%u id=%u source=%u owner=%d type=%s x=%.2f y=%.2f orders=%u blocked=%u\n",
    phase,updates,Read<unsigned>(unit,0x50),Read<unsigned>(unit,0x54),owner,Attack_Type_Name(unit),
    Read<float>(unit,0x78),Read<float>(unit,0x7c),unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(unit)),
    unsigned(owner==1&&leaf::Check_Mode_Grid_Points_PC(mode,0,unit,0)));
 }
}
// Read-only optional fire diagnostics; family membership never substitutes for
// the existing exact accepted-shooter projectile success contract.
bool Player_Actor_Ancestor(const void* object,const Attack_Probe& state){
 for(unsigned depth=0;object&&depth<16;++depth){
  if(Read<int>(object,0x58)!=state.Player||collision::Find_Object_By_Id(state.Registry,Read<unsigned>(object,0x50))!=object)return false;
  if(object==state.Actor)return true;object=Read<const void*>(object,0x2b0);
 }
 return false;
}
void Report_Player_Weapons(Attack_Probe& state,unsigned updates){
 const int count=Read<int>(state.Registry,0x68);if(count<0||count>65536)throw std::runtime_error("Invalid player weapon inventory count");unsigned logged=0,total=0;
 for(int i=0;i<count;++i){auto* object=leaf::Cached_List_Element_At_Entry(state.Registry,i);if(!object||(Read<unsigned char>(object,0x3a0)&2)||!Player_Actor_Ancestor(object,state))continue;++total;if(logged>=32)continue;++logged;
  auto* type=Read<const void*>(object,0x298);auto* firing=Read<const void*>(object,0xf0);auto* target=firing?Read<const void*>(firing,8):nullptr;auto* parent=Read<const void*>(object,0x2b0);
  std::fprintf(stderr,"Fork player weapon inventory: selected=%u id=%u type=%s owner=%d parent=%u weapons=%d bones=%d firing_target=%u health=%.3f update=%u read_only=1\n",state.ActorId,Read<unsigned>(object,0x50),Attack_Type_Name(object),Read<int>(object,0x58),parent?Read<unsigned>(parent,0x50):0x3fffff,type?Read<int>(type,0xc48):0,firing?int(Read<signed char>(firing,0xa0)):0,target?Read<unsigned>(target,0x50):0x3fffff,double(Read<float>(object,0x5c)),updates);
 }
 auto* hardpoints=Read<const void*>(state.Actor,0x2d0);if(hardpoints){const int hardpoint_count=Read<int>(hardpoints,0x10);if(hardpoint_count<0||hardpoint_count>65536)throw std::runtime_error("Invalid player hardpoint inventory count");auto* entries=Read<const void* const*>(hardpoints,8);
  for(int i=0;i<hardpoint_count&&i<16;++i){auto* point=entries[i];if(!point)continue;auto* definition=Read<const void*>(point,0x20);auto* owner=Read<const void*>(point,0x10);const unsigned kind=definition?Read<unsigned>(definition,0x48):0;
   // Nonweapon hardpoints do not carry the weapon subclass target fields.
   if(kind-5u>5){std::fprintf(stderr,"Fork player hardpoint nonweapon: selected=%u index=%d source_match=%u health=%.3f kind=%u read_only=1\n",state.ActorId,i,unsigned(owner==state.Actor),double(Read<float>(point,0x28)),kind);continue;}
   auto* target=Read<const void*>(point,0xa8);
   std::fprintf(stderr,"Fork player hardpoint inventory: selected=%u index=%d source_match=%u health=%.3f kind=%u projectile_type=%s delay=%u burst=%u bone=%d target=%u read_only=1\n",state.ActorId,i,unsigned(owner==state.Actor),double(Read<float>(point,0x28)),definition?Read<unsigned>(definition,0x48):0,definition&&Read<const void*>(definition,0x210)?reinterpret_cast<const game_stl::String*>(static_cast<const char*>(Read<const void*>(definition,0x210))+0xf8)->c_str():"<none>",Read<unsigned>(point,0x58),Read<unsigned>(point,0x5c),Read<int>(point,0x94),target?Read<unsigned>(target,0x50):0x3fffff);
  }
 }
 std::fprintf(stderr,"Fork player weapon inventory complete: selected=%u family=%u logged=%u limit=32 read_only=1 update=%u\n",state.ActorId,total,logged,updates);std::fflush(stderr);
}
// A fixed anchor must be an actual targetable rendered hostile object.
// Current command ineligibility is not evidence of intrinsic immobility.
// Diagnostic-only. Retain IDs across the dialog, never object pointers.
static unsigned ion_hit_frame=0,ion_hit_target=0,ion_save_team=0x3fffff,ion_loaded_team=0x3fffff;
static bool ion_early_observed=false;

// Hidden FoC reader only. Keep IDs, never native objects, across updates.
struct IonFlight {
 unsigned Team=0x3fffff,Target=0x3fffff,Shots[3]{},Count=0,Lost=0;
 void Launch(const void* team,const void* actor,const void* target,const void* projectile,const void* data){
  if(Team==0x3fffff||Lost||Count>=3||Team!=Read<unsigned>(team,0x50)||
     Target!=Read<unsigned>(target,0x50)||Read<const void*>(data,8)!=target||
     Read<unsigned>(data,0x58)!=Read<unsigned>(actor,0x50)||
     std::strcmp(Attack_Type_Name(projectile),"PROJ_ION_CANNON_MEDIUM_LASER_BLUE"))return;
  Shots[Count++]=Read<unsigned>(projectile,0x50);
 }
 bool Observe(void* registry,unsigned frame){
  if(!Lost)Lost=frame;
  auto* target=collision::Find_Object_By_Id(registry,Target);
  const bool present=target&&!(Read<unsigned char>(target,0x3a0)&2);
  unsigned live=0;
  for(unsigned i=0;i<Count;++i){
   auto* shot=collision::Find_Object_By_Id(registry,Shots[i]);
   if(shot&&!(Read<unsigned char>(shot,0x3a0)&2)&&
      !std::strcmp(Attack_Type_Name(shot),"PROJ_ION_CANNON_MEDIUM_LASER_BLUE"))live|=1u<<i;
  }
  std::fprintf(stderr,"Fork ion flight: frame=%u team=%u target=%u present=%u shots=%u,%u,%u live=%u\n",
   frame,Team,Target,unsigned(present),Shots[0],Shots[1],Shots[2],live);
  std::fflush(stderr);
  return present&&live&&frame-Lost<60;
 }
};
static IonFlight ion_flight;

// Track the actual ion projectiles independently of the reader's loss window.
// IDs survive between samples. No references to actors or targets are retained.
struct IonTrajectory {
 unsigned Id=0,Shooter=0,Target=0,Queries=0;
};
static IonTrajectory ion_paths[16]{};
static unsigned ion_path_count=0;
static void Record_Ion_Path(const void* actor,const void* target,const void* projectile,const void* data) noexcept {
 if(std::strcmp(Attack_Type_Name(projectile),"PROJ_ION_CANNON_MEDIUM_LASER_BLUE")||
    Read<const void*>(data,8)!=target||Read<unsigned>(data,0x58)!=Read<unsigned>(actor,0x50))return;
 if(ion_path_count==std::size(ion_paths)){
  std::fprintf(stderr,"Fork ion trajectory overflow\n");
  return;
 }
 ion_paths[ion_path_count++]={Read<unsigned>(projectile,0x50),Read<unsigned>(actor,0x50),Read<unsigned>(target,0x50),0};
}
static IonTrajectory* Find_Ion_Path(const void* projectile) noexcept {
 if(!ion_path_count||!projectile)return nullptr;
 const auto id=Read<unsigned>(projectile,0x50);
 for(unsigned i=ion_path_count;i>0;--i){
  auto& path=ion_paths[i-1];
  if(path.Id!=id)continue;
  const auto* data=Read<const void*>(projectile,0xe8);
  if(!data||Read<unsigned>(data,0x58)!=path.Shooter||
     std::strcmp(Attack_Type_Name(projectile),"PROJ_ION_CANNON_MEDIUM_LASER_BLUE"))return nullptr;
  return &path;
 }
 return nullptr;
}
static bool Ion_Probe(){
 static const auto profile=engine::development::Environment("EAW_FORK_ION");
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
    (profile=="1"||profile=="foc");
 return enabled;
}
// Limit the stack trace to the hardpoint observation window.
// Never read Random_State from this callback. Several draws can share one access.
static unsigned ion_random_accesses=0;
static void Trace_Ion_Random_Access(std::uint32_t state,std::uint32_t actor) noexcept {
 if(ion_random_accesses>=space_trace::Random_Access_Limit){engine::simulation::random_observer=nullptr;return;}
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 std::fprintf(stderr,"Fork ion stream: index=%u frame=%u updater=%u state=%u rvas=",
  ++ion_random_accesses,mode?Read<unsigned>(mode,0x10):0xffffffffu,actor,state);
 Trace_Ion_Stack();
}
// A single private ion save pair. Walk the ring without touching the
// registry's cached iterator. Preserve engine order and never retain pointers.
static constexpr unsigned Formation_Limit=16384;
static thread_local unsigned formation_count=0;
struct Ion_Restore_Trace {
 unsigned First=0,Last=0;
 bool Active=false;
 std::array<unsigned,2048> Tracked{};
 bool Window(void* mode){
  if(!Active||!mode)return false;
  if(Read<unsigned>(mode,0x10)-First>120||ion_flight.Lost){
   Active=false;
   space_trace::active=false;
   space_trace::hardpoints=false;
   engine::simulation::random_observer=nullptr;
  }
  return Active;
 }
 void Sample(void* mode,const char* phase){
  const unsigned frame=Read<unsigned>(mode,0x10);
  const bool boundary=phase!=nullptr;
  if(boundary){First=frame;Active=true;}
  if(!Window(mode)||(!boundary&&frame==Last))return;
  Last=frame;
  engine::simulation::random_observer=nullptr;
  space_trace::active=frame-First<space_trace::Visibility_Updates;
  if(boundary){
   space_trace::reveals=space_trace::queries=0;
   std::fprintf(stderr,"Fork ion visibility window: frame=%u updates=%u limit=%u\n",
                frame,space_trace::Visibility_Updates,space_trace::Reveal_Limit);
  }else if(frame-First==space_trace::Visibility_Updates){
   std::fprintf(stderr,"Fork ion visibility end: frame=%u reveals=%u queries=%u\n",
                frame,space_trace::reveals,space_trace::queries);
  }
  space_trace::hardpoints=frame-First<space_trace::Hardpoint_Updates;
  if(boundary)std::fprintf(stderr,"Fork ion stream window: frame=%u updates=%u limit=%u\n",frame,space_trace::Hardpoint_Updates,space_trace::Random_Access_Limit);
  if(boundary)std::fprintf(stderr,"Fork ion lookup window: frame=%u updates=%u\n",frame,space_trace::Hardpoint_Updates);
  if(boundary)std::fprintf(stderr,"Fork ion firing window: frame=%u updates=%u\n",frame,space_trace::Hardpoint_Updates);
  if(boundary)std::fprintf(stderr,"Fork ion hardpoint window: frame=%u updates=%u\n",frame,space_trace::Hardpoint_Updates);
  if(space_trace::hardpoints)space_trace::frame=frame;
  if(boundary){
   ion_random_accesses=0;
   formation_count=0;
   engine::saves::Space_Visibility::View view{};
   engine::saves::Space_Visibility live;
   if(engine::saves::View_Space_Visibility(mode,view) && live.Capture(view)){
    space_trace::Observe_Thresholds(phase,view);
    live.Trace(phase,frame);
   }
   // Full-space boundary, before the first coordinator update. Read the
   // movement system directly, including coordinators without attack orders.
   const auto* system=Read<const engine::modes::Movement_System*>(mode,0x380);
   if(system && system->Kind==2 && system->Coordinators.size()<=65536){
    std::fprintf(stderr,"Fork ion schedules: phase=%s frame=%u next=%u ids=",phase,frame,system->State);
    for(auto** item=system->Coordinators.First;item!=system->Coordinators.Last;++item)
     std::fprintf(stderr,"%u,",*item?Read<unsigned>(*item,0xac):0xffffffffu);
    std::fputc('\n',stderr);
   }
   std::fprintf(stderr,"Fork ion formation window: frame=%u updates=%u limit=%u\n",
                frame,space_trace::Hardpoint_Updates,Formation_Limit);
  }else if(frame-First==space_trace::Hardpoint_Updates){
   std::fprintf(stderr,"Fork ion formation end: frame=%u rows=%u\n",frame,formation_count);
  }
  std::fprintf(stderr,"Fork ion random: phase=%s frame=%u state=%u\n",
   boundary?phase:"update",frame,engine::simulation::Random_State());
  if(frame-First<=space_trace::Hardpoint_Updates)space_trace::Observe_Player_Trees(mode,boundary?phase:"update");
  if(space_trace::hardpoints&&ion_random_accesses<space_trace::Random_Access_Limit)
   engine::simulation::random_observer=Trace_Ion_Random_Access;
  if(!boundary&&frame>First+10&&(frame-First)%5)return;
  auto* registry=Read<void*>(mode,0x18);
  if(!registry)return;
  auto* head=static_cast<char*>(registry)+0x40;
  const unsigned count=Read<unsigned>(registry,0x68);
  if(count>4096)return;
  auto* node=Read<const void*>(head,8);
  std::vector<const void*> objects;
  std::unordered_map<const void*,unsigned> ids;
  for(unsigned i=0;i<count&&node&&node!=head;++i,node=Read<const void*>(node,8)){
   auto* member=Read<const char*>(node,0x18);
   if(!member)return;
   auto* o=member-0x18;
   objects.push_back(o);
   ids.emplace(o,Read<unsigned>(o,0x50));
  }
  if(node!=head||objects.size()!=count)return;
  if(boundary){
   std::fprintf(stderr,"Fork ion registry: phase=%s frame=%u count=%u ids=",phase,frame,count);
   for(auto* o:objects)std::fprintf(stderr,"%u,",ids.at(o));
   std::fprintf(stderr,"\n");
   // Snapshot the live list before attack targeting can clear +0x6d.
   // Compare the owner pointer only. Never follow a serialized reference.
   unsigned weapons=0;
   for(auto* o:objects){
    const auto* list=Read<const void*>(o,0x2d0);
    if(!list)continue;
    const int length=Read<int>(list,0x10);
    const auto* data=Read<const void* const*>(list,8);
    if(length<0||length>65536||(length&&!data))throw std::runtime_error("Invalid ion hardpoint list");
    for(int i=0;i<length;++i){
     const auto* point=data[i];
     const auto* type=point?Read<const void*>(point,0x20):nullptr;
     if(!type||Read<unsigned>(type,0x48)-5u>5)continue;
     std::fprintf(stderr,"Fork ion firing boundary: frame=%u actor=%u slot=%d index=%d owner_match=%u firing=%u\n",
        frame,ids.at(o),Read<int>(point,0x18),i,unsigned(Read<const void*>(point,0x10)==o),
        unsigned(Read<std::uint8_t>(point,0x6d)));
     ++weapons;
    }
   }
   std::fprintf(stderr,"Fork ion firing inventory: phase=%s frame=%u count=%u\n",phase,frame,weapons);
   for(auto* o:objects)std::fprintf(stderr,"Fork ion identity: actor=%u type=%s owner=%d source=%u\n",
    ids.at(o),Attack_Type_Name(o),Read<int>(o,0x58),Read<unsigned>(o,0x54));
  }
  for(auto* o:objects){
   const char* name=Attack_Type_Name(o);
   if(boundary){
    const int size=Read<std::int8_t>(o,0x288);
    const auto* entries=Read<const void* const*>(o,0x278);
    std::fprintf(stderr,"Fork ion behaviors: frame=%u actor=%u count=%d priority=%d hashes=",
                 frame,ids.at(o),size,Read<int>(o,0x290));
    for(int i=0;i<size;++i)std::fprintf(stderr,"%u,",Read<unsigned>(entries[i],0x38));
    std::fprintf(stderr,"\n");
    if(const auto* pack=Read<const void*>(o,0xf0)){
     std::fprintf(stderr,"Fork ion muzzle: frame=%u actor=%u next=%d count=%d\n",
      frame,ids.at(o),Read<int>(pack,0xf0),int(Read<std::int8_t>(pack,0xa0)));
     const auto aimed=ids.find(Read<const void*>(pack,8));
     std::fprintf(stderr,"Fork ion targeting: frame=%u actor=%u target=%u flag=%u\n",
      frame,ids.at(o),aimed==ids.end()?0x3fffffu:aimed->second,unsigned(Read<std::uint8_t>(pack,0xf4)));
    }
   }
   if(boundary||frame-First<=3){
    const auto* model=Read<const void*>(o,0x2a0);
    const auto* idle=Read<const void*>(o,0xd8);
    if(model&&Read<int>(model,0xc4)!=-1)
     std::fprintf(stderr,"Fork ion model: frame=%u actor=%u group=%d mode=%d index=%d key=%.9g speed=%.9g time=%.9g next=%u\n",
      frame,ids.at(o),Read<int>(model,0xc4),Read<int>(model,0xc8),Read<int>(model,0xcc),
      Read<float>(model,0xd0),Read<float>(model,0xd4),Read<float>(model,0x148),idle?Read<unsigned>(idle,8):0xffffffffu);
   }
   if(std::strcmp(name,"TIE_FIGHTER")&&std::strcmp(name,"TIE_BOMBER")&&std::strcmp(name,"Y-WING")&&std::strcmp(name,"X-WING")&&std::strcmp(name,"NEBULON_B_FRIGATE")&&
      std::strcmp(name,"TARTAN_PATROL_CRUISER")&&std::strcmp(name,"ACCLAMATOR_ASSAULT_SHIP")&&
      std::strcmp(name,"STAR_DESTROYER"))continue;
   const auto* combat=Read<const void*>(o,0xf0);
   auto aim=ids.find(combat?Read<const void*>(combat,8):nullptr);
   std::fprintf(stderr,"Fork ion pose: frame=%u actor=%u type=%s aim=%u pos=%.9g,%.9g,%.9g orient=%.9g,%.9g,%.9g velocity=%.9g,%.9g,%.9g\n",
    frame,ids.at(o),name,aim==ids.end()?0x3fffff:aim->second,
    Read<float>(o,0x78),Read<float>(o,0x7c),Read<float>(o,0x80),
    Read<float>(o,0x84),Read<float>(o,0x88),Read<float>(o,0x8c),
    Read<float>(o,0x9c),Read<float>(o,0xa0),Read<float>(o,0xa4));
  }
  std::fflush(stderr);
 }
};
static Ion_Restore_Trace ion_restore;

static bool Wing_Probe(){
 if(Ion_Probe())return true;
 static const auto profile=engine::development::Environment("EAW_FORK_BASE_SPOILER");
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
    (profile=="1"||profile=="foc");
 return enabled;
}
static bool Base_Turbo_Probe(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
    engine::development::Environment("EAW_FORK_BASE_TURBO")=="1";
 return enabled;
}
bool Power_Probe(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
    engine::development::Environment("EAW_FORK_POWER_TEST")=="1";
 return enabled;
}
struct Power_Pair {
 unsigned Actor=0,Twin=0,Step=0,Next=0,Shots=0,Controls=0,Cast=0;
 float X=0,Y=0;
} paired;
bool Fixed_Scout_Anchor(void* object){
 if(!object||(Read<unsigned char>(object,0x3a0)&0x42))return false;
 auto* type=Read<void*>(object,0x298);if(!type||Read<unsigned char>(type,0x41)!=1||!Read<void*>(object,0x2a0))return false;
 auto* ancestor=object;
 for(unsigned depth=0;ancestor&&depth<16;++depth){if(Slot<void*(*)(void*,int)>(ancestor,2)(ancestor,1)||Slot<void*(*)(void*,int)>(ancestor,2)(ancestor,0x2a))return false;ancestor=Read<void*>(ancestor,0x2b0);}
 return ancestor==nullptr;
}
void* Attack_Mouse_Pick(void* hud,const float* point){
 void* token=nullptr;void* object=leaf::Pick_Object_At_Point_SO(hud,point,&token);
 if(void* reticle=leaf::Hit_Test_Reticle_PO(hud,point))return Read<void*>(reticle,0x10);
 return object;
}
unsigned Attack_Cursor(void* scene,void* hud,void* object,const float* point,void** widget,float* world_out=nullptr){
 *widget=nullptr;leaf::Select_Mouse_Widget_XP(engine::ui::Command_Bar_At<void,0x140b27f60>(),point,widget);if(*widget)return 0xffffffff;
 float origin[4]{},direction[4]{},world[4]{};
 if(!leaf::Camera_Pixel_Ray_RY(scene,static_cast<int>(point[0]),static_cast<int>(point[1]),origin,direction))return 0xfffffffe;
 const float z=origin[2]+direction[2]*10000.f;
 world[0]=((origin[0]+direction[0]*10000.f)-origin[0])/(z-origin[2])*(0.f-origin[2])+origin[0];
 world[1]=((origin[1]+direction[1]*10000.f)-origin[1])/(z-origin[2])*(0.f-origin[2])+origin[1];
 if(!std::isfinite(world[0])||!std::isfinite(world[1]))return 0xfffffffe;
 if(world_out)std::memcpy(world_out,world,12);
 return static_cast<unsigned>(leaf::Determine_Interaction_Cursor_ZR(hud,object,world,point,Read<void*>(hud,0x820),nullptr));
}
// Read-only inventory for the explicit scouting scenario. Can_Move is current
// command eligibility; locomotor presence and parentage are recorded separately.
void Report_Scout_Inventory(void* mode,void* registry,void* scene,void* hud,void* actor,unsigned updates){
 const int local=Read<int>(actor,0x58),count=Read<int>(registry,0x68);
 if(count<0||count>65536)throw std::runtime_error("Invalid scouting inventory registry count");
 auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),local));
 auto* movement=Slot<void*(*)(void*)>(mode,69)(mode);
 if(!player||!movement)throw std::runtime_error("Scouting inventory lacks native player or movement controller");
 RECT client{};GetClientRect(Current().Window,&client);unsigned hostile=0,logged=0;
 for(int i=0;i<count;++i){auto* object=leaf::Cached_List_Element_At_Entry(registry,i);if(!object||object==actor||(Read<unsigned char>(object,0x3a0)&2))continue;
  const int owner=Read<int>(object,0x58);if(owner<0||owner==local||!leaf_f::Get_Flag_Is_One(player,owner))continue;++hostile;if(logged>=64)continue;++logged;
  auto* parent=Read<void*>(object,0x2b0);auto* loco=Slot<void*(*)(void*,int)>(object,2)(object,1);auto* parent_loco=parent?Slot<void*(*)(void*,int)>(parent,2)(parent,1):nullptr;
  const bool eligible=leaf::Can_Move_Object_PU(movement,object);const auto* world=reinterpret_cast<const float*>(static_cast<char*>(object)+0x78);
  float x=0,y=0;const bool projected=leaf::Project_World_Point_BW(scene,world,&x,&y,nullptr);float pixel[2]{x*client.right,y*client.bottom};
  const bool inside=projected&&std::isfinite(pixel[0])&&std::isfinite(pixel[1])&&pixel[0]>=2&&pixel[1]>=2&&pixel[0]<client.right-2&&pixel[1]<client.bottom-2;
  const bool order_exposed=inside&&pixel[0]>=230&&pixel[0]<client.right-20&&pixel[1]>=80&&pixel[1]<client.bottom*.7f;
  const bool attack_exposed=inside&&pixel[0]>=380&&pixel[0]<client.right-40&&pixel[1]>=110&&pixel[1]<client.bottom*.6f;
  void* picked=nullptr;void* widget=nullptr;unsigned cursor=0xffffffff;
  if(inside){pixel[0]=float(static_cast<short>(pixel[0]));pixel[1]=float(static_cast<short>(pixel[1]));picked=Attack_Mouse_Pick(hud,pixel);cursor=Attack_Cursor(scene,hud,picked,pixel,&widget);}
  std::fprintf(stderr,"Fork scout inventory object: actor=%u id=%u type=%s owner=%d parent=%u parent_type=%s locomotor=%u parent_locomotor=%u move_eligible=%u distance=%.1f world=%.1f,%.1f,%.1f projected=%u inside=%u order_exposed=%u attack_exposed=%u pixel=%.1f,%.1f picked=%u cursor=%u widget=%p update=%u\n",Read<unsigned>(actor,0x50),Read<unsigned>(object,0x50),Attack_Type_Name(object),owner,parent?Read<unsigned>(parent,0x50):0x3fffff,parent?Attack_Type_Name(parent):"<none>",unsigned(loco!=nullptr),unsigned(parent_loco!=nullptr),unsigned(eligible),double(std::sqrt(Distance2(reinterpret_cast<const float*>(static_cast<char*>(actor)+0x78),world))),double(world[0]),double(world[1]),double(world[2]),unsigned(projected),unsigned(inside),unsigned(order_exposed),unsigned(attack_exposed),double(pixel[0]),double(pixel[1]),picked?Read<unsigned>(picked,0x50):0x3fffff,cursor,widget,updates);
  auto* inventory_type=Read<void*>(object,0x298);std::fprintf(stderr,"Fork scout inventory lifecycle: id=%u constructing=%u targetable=%u model=%u fixed_eligible=%u\n",Read<unsigned>(object,0x50),unsigned(Slot<void*(*)(void*,int)>(object,2)(object,0x2a)!=nullptr),inventory_type?unsigned(Read<unsigned char>(inventory_type,0x41)):0,unsigned(Read<void*>(object,0x2a0)!=nullptr),unsigned(Fixed_Scout_Anchor(object)));
 }
 std::fprintf(stderr,"Fork scout inventory complete: actor=%u cached=%d hostiles=%u logged=%u limit=64 read_only=1 update=%u\n",Read<unsigned>(actor,0x50),count,hostile,logged,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
}
void Pan_Attack_Camera(Attack_Probe& state,unsigned key){
 if(key!=state.Held){
  if(state.Held)SendMessageA(Current().Window,WM_KEYUP,state.Held,0xc0000001);
  state.Held=0;
  if(key){const auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key);if(binding<0x45||binding>0x48)throw std::runtime_error("Tactical attack camera lacks native arrow binding");state.Held=key;SendMessageA(Current().Window,WM_KEYDOWN,key,1);}
 }
}
// Learn the actual screen motion of native bound arrow inputs. Calibration
// uses ordinary updates inside the existing acquisition budget, never camera writes.
unsigned Scout_Pan_Key(Attack_Probe& state,const float* pixel,const RECT& client,unsigned updates,bool center=false){
 constexpr unsigned keys[]{VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT};
 if(!state.PanSample&&!state.PanSampleStarted){std::fprintf(stderr,"Fork scout camera usable region: left=400 right=%.1f top=130 bottom=%.1f margin=20 native_keys_only=1 update=%u\n",double(client.right-60),double(client.bottom*.6f-20.f),updates);std::fflush(stderr);}
 if(state.PanSample<4){
  if(updates<state.PanWaitUntil)return 0;const unsigned key=keys[state.PanSample];
  if(!state.PanSampleStarted||state.Held!=key){state.PanSampleStarted=updates;std::memcpy(state.PanSamplePoint,pixel,8);return key;}
  if(updates<state.PanSampleStarted+8)return key;
  const float elapsed=float(updates-state.PanSampleStarted);state.PanMotion[state.PanSample][0]=(pixel[0]-state.PanSamplePoint[0])/elapsed;state.PanMotion[state.PanSample][1]=(pixel[1]-state.PanSamplePoint[1])/elapsed;
  std::fprintf(stderr,"Fork scout camera key measured: key=%u dx=%.3f dy=%.3f ordinary_updates=%u update=%u\n",key,double(state.PanMotion[state.PanSample][0]),double(state.PanMotion[state.PanSample][1]),updates-state.PanSampleStarted,updates);std::fflush(stderr);
  ++state.PanSample;state.PanSampleStarted=0;state.PanWaitUntil=updates+2;return 0;
 }
 // Seek the nearest point inside the actual exposed region with20px margin;
 // a screen-center goal needlessly spends the unchanged acquisition budget.
 const float goal[2]{
     center ? std::clamp(pixel[0],client.right*.48f,client.right*.55f) : std::clamp(pixel[0],400.f,float(client.right)-60.f),
     center ? std::clamp(pixel[1],client.bottom*.36f,client.bottom*.44f) : std::clamp(pixel[1],130.f,client.bottom*.6f-20.f)};
 const float error[2]{goal[0]-pixel[0],goal[1]-pixel[1]};float best=0;unsigned result=0;
 for(unsigned i=0;i<4;++i){const float* motion=state.PanMotion[i];const float length=std::sqrt(motion[0]*motion[0]+motion[1]*motion[1]);if(!std::isfinite(length)||length<.01f)continue;const float score=(error[0]*motion[0]+error[1]*motion[1])/length;if(score>best){best=score;result=keys[i];}}
 return result;
}
} // namespace
// Observe the primary combatants' spatial indices without running a query.
// Path 1 is the root. Append a zero bit for left and a one bit for right.
static void Trace_Player_Tree(const graphics::Cull_Tree& tree,unsigned player) noexcept {
 const auto box=[](const float* b){
  std::fprintf(stderr," box=%.9g,%.9g,%.9g,%.9g,%.9g,%.9g\n",b[0],b[1],b[2],b[3],b[4],b[5]);
 };
 using Node=graphics::Cull_Query_Node;
 unsigned visited=0,entries=0;
 const auto walk=[&](auto& recurse,const Node* node,const Node* parent,unsigned path,unsigned depth)->bool {
  if(!node||depth>17||++visited>8191||node->Parent!=parent||
     (node->Left==nullptr)!=(node->Right==nullptr))return false;
  const auto count=node->Entries.size();
  if(count>tree.Count-entries)return false;
  std::fprintf(stderr,"Fork ion tree node: path=%u children=%u size=%u",path,unsigned(node->Left!=nullptr),unsigned(count));
  box(node->Bounds);
  for(unsigned i=0;i<count;++i){
   const auto* entry=node->Entries.First[i];
   if(!entry||entry->System!=&tree||entry->Node!=node||entry->Index!=i||!entry->Object)return false;
   const auto* actor=static_cast<const char*>(entry->Object)-0x28;
   std::fprintf(stderr,"Fork ion tree entry: path=%u index=%u actor=%u owner=%d",path,i,
                space_trace::Id(actor),Read<int>(actor,0x58));
   box(entry->Bounds);
   ++entries;
  }
  return !node->Left||(recurse(recurse,node->Left,node,path*2,depth+1)&&
                       recurse(recurse,node->Right,node,path*2+1,depth+1));
 };
 std::fprintf(stderr,"Fork ion tree start: player=%u count=%u depth=%d dirty=%u moves=%u threshold=%.9g time=%.9g\n",
              player,tree.Count,tree.Depth,unsigned(tree.Dirty),tree.Relocations,tree.Threshold,tree.Time);
 const bool valid=tree.Count<=4096&&walk(walk,tree.Root,nullptr,1,0)&&entries==tree.Count;
 std::fprintf(stderr,"Fork ion tree end: player=%u nodes=%u entries=%u valid=%u\n",
              player,visited,entries,unsigned(valid));
}

bool space_trace::Observing_Visibility() noexcept { return Ion_Probe(); }

void space_trace::Observe_Player_Trees(const void* mode,const char* phase) noexcept {
 if(!mode)return;
 static const bool scout=engine::development::Background() &&
     engine::development::Environment("EAW_FORK_SCOUT_SLOT")=="load";
 const bool boundary=std::strcmp(phase,"load_return")==0;
 if(boundary && !scout)return;
 if(!boundary && !Ion_Probe() && !(scout && !std::strcmp(phase,"attached")))return;
 auto* registry=Read<void*>(mode,0x18);
 if(!registry||Read<int>(registry,0x18)!=::players::kPlayerCapacity)return;
 const auto* trees=Read<const graphics::Cull_Tree*>(registry,0xd0);
 if(!trees)return;
 std::fprintf(stderr,"Fork ion tree sample: phase=%s frame=%u sync=%u\n",phase,Read<unsigned>(mode,0x10),
              *engine::simulation::Synchronizer_Field<unsigned,0>());
 for(unsigned player=0;player<2;++player)Trace_Player_Tree(trees[player],player);
 if(scout) {
  for(int i=0,n=Read<int>(registry,0x68);i<n&&i<4096;++i) {
   auto* actor=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!actor)continue;
   auto* type=Read<void*>(actor,0x298);
   if(!type)continue;
   auto* capture=Read<void*>(actor,0x1e0);
   const unsigned flags=Read<unsigned char>(actor,0x3a0);
   std::fprintf(stderr,"Fork scout spatial: phase=%s actor=%u owner=%d type=%u flags=%u eligible=%u capture=%d\n",
      phase,space_trace::Id(actor),Read<int>(actor,0x58),Read<unsigned>(type,0x11c),flags,
      unsigned(Read<unsigned char>(type,(flags&0x40)?0x42:0x41)),capture?Read<int>(capture,8):-1);
  }
 }
}

void Observe_Space_Retreat_Campaign_Cohort(void* mode,const unsigned* ids,unsigned count){
 if(!Campaign_Cohort_Enabled())return;auto& c=Campaign_Cohort_State();if(c.Captured)return;
 if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||!ids||!count||count>128)throw std::runtime_error("Invalid actual campaign Retreat cohort");
 auto* registry=Read<void*>(mode,0x18);const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());if(!registry)throw std::runtime_error("Retreat cohort lacks campaign registry");
 for(unsigned i=0;i<count;++i){for(unsigned j=0;j<i;++j)if(ids[i]==ids[j])throw std::runtime_error("Duplicate campaign Retreat cohort ID");auto* object=collision::Find_Object_By_Id(registry,ids[i]);auto* type=object?Read<void*>(object,0x298):nullptr;
  if(!object||!type||(Read<unsigned char>(object,0x3a0)&2)||Read<int>(object,0x58)!=local)throw std::runtime_error("Retreat baseline lacks its actual live local ship");
  c.Rows[i]={ids[i],Read<unsigned>(type,0x11c),Read<unsigned>(object,0x3a0),local,object};
 }
 c.Mode=mode;c.Registry=registry;c.Count=count;c.Captured=true;Trace_Campaign_Cohort("baseline",registry);
}
namespace {
struct Land_Sources {
 void* Registry=nullptr;
 int Player=-1;
 static constexpr unsigned InfantryCount=21,CombinedCount=26,ResuppliedCount=31;
 static constexpr unsigned RaidCount=33; // fleet, two carriers and their passengers
 unsigned Ids[RaidCount]{},Count=0;
 unsigned WalkerSource=0x3fffff,SecondSource=0x3fffff;
 bool LocalDamage=false;
 // Tactical IDs differ from passenger IDs. Only the source transport
 // connects those cohorts. Never retain object pointers across cleanup.
 struct Participant { unsigned Id,Source,Parent,Projectile; };
 Participant Force[24]{};
 unsigned ForceCount=0;
 bool Has_Dead_Soldier(void* registry) const {
  for(unsigned i=0;i<ForceCount;++i){
   const auto& m=Force[i];
   if(!m.Projectile||m.Parent==0x3fffff)continue;
   auto* unit=collision::Find_Object_By_Id(registry,m.Id);
   if(!unit||(Read<unsigned char>(unit,0x3a0)&2))return true;
  }
  return false;
 }
 void Observe_Force(void* mode,const char* phase) const {
  if(!Withdraw_After_Loss()||!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data())return;
  auto* registry=Read<void*>(mode,0x18);
  if(!registry)return;
  for(unsigned i=0;i<ForceCount;++i){
   const auto& m=Force[i];
   auto* unit=collision::Find_Object_By_Id(registry,m.Id);
   std::fprintf(stderr,"Fork land withdrawal member: phase=%s id=%u source=%u parent=%u found=%u pending=%u projectile=%u\n",
       phase,m.Id,m.Source,m.Parent,unsigned(unit!=nullptr),unsigned(unit&&(Read<unsigned char>(unit,0x3a0)&2)),m.Projectile);
  }
  std::fflush(stderr);
 }
 void Raid(){
  auto* galaxy=leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0>(),0);
  if(!galaxy||*static_cast<void***>(galaxy)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Kuat withdrawal lacks a suspended campaign");
  Registry=Read<void*>(galaxy,0x18);
  Player=0;
  if(!Registry||Count)throw std::runtime_error("Unexpected Kuat campaign registry");
  // The pinned battle save records these IDs even when a root has left orbit.
  Ids[Count++]=887;
  for(unsigned id=468;id<=499;++id)Ids[Count++]=id;
  Trace(Registry,"loaded");
 }
 unsigned Expected() const {return SecondSource!=0x3fffff?ResuppliedCount:WalkerSource==0x3fffff?InfantryCount:CombinedCount;}
 // Each deployed company keeps its own transport and passengers in the
 // campaign. The two checkpoint IDs are unrelated reserves.
 void Company(unsigned source,const char* member,unsigned expected){
  auto* battle=Read<void*>(Registry,0x488);
  if(!battle)throw std::runtime_error("Missing invasion queue");
  auto* units=Read<unsigned*>(battle,0x18);
  const int size=Read<int>(battle,0x20);
  if(size<1||size>127||!units||std::find(units,units+size,source)==units+size||
     std::find(Ids,Ids+Count,source)!=Ids+Count)
   throw std::runtime_error("Expected distinct deployed transport in invasion queue");
  auto* craft=collision::Find_Object_By_Id(Registry,source);
  if(!craft||Read<int>(craft,0x58)!=Player||std::strcmp(Attack_Type_Name(craft),"IMPERIAL_LANDING_CRAFT"))
   throw std::runtime_error("Unexpected deployed transport");
  Ids[Count++]=source;
  const unsigned start=Count;
  for(int i=0,n=Read<int>(Registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(Registry,i);
   if(!unit||Read<void*>(unit,0x2b0)!=craft)continue;
   if(Count>=ResuppliedCount||Read<int>(unit,0x58)!=Player||std::strcmp(Attack_Type_Name(unit),member))
    throw std::runtime_error("Unexpected campaign passenger");
   Ids[Count++]=Read<unsigned>(unit,0x50);
  }
  if(Count-start!=expected)throw std::runtime_error("Missing campaign passengers");
  std::sort(Ids+start,Ids+Count);
 }
 void Deployment(unsigned source){
  if(!Registry||Count!=2||source==0x3fffff||Read<int>(Registry,0x490)!=1)
   throw std::runtime_error("Missing campaign for deployed land company");
  Company(source,"SQUAD_STORMTROOPER",18);
  std::fprintf(stderr,"Fork land deployment: source=%u soldiers=18 queued=1\n",source);
  if(WalkerSource!=0x3fffff){
   Company(WalkerSource,"AT_ST_WALKER",4);
   std::fprintf(stderr,"Fork land reinforcement deployment: source=%u walkers=4 queued=1\n",WalkerSource);
  }
  Trace(Registry,"loaded");
 }
 void Resupply(unsigned source){
  if(Count!=CombinedCount||Read<int>(Registry,0x490)!=1)throw std::runtime_error("Missing initial land companies");
  Company(source,"AT_ST_WALKER",4);
  SecondSource=source;
  std::fprintf(stderr,"Fork land resupply deployment: source=%u walkers=4 queued=1\n",source);
  Trace(Registry,"queued",CombinedCount);
 }
 void Trace(void* registry,const char* phase,unsigned start=0) const {
  if(!Registry||Registry!=registry)return;
  for(unsigned i=start;i<Count;++i){
   const auto id=Ids[i];
   auto* obj=collision::Find_Object_By_Id(registry,id);
   auto* parent=obj?Read<void*>(obj,0x2b0):nullptr;
   auto* type=obj?Read<void*>(obj,0x298):nullptr;
   std::fprintf(stderr,"Fork land source: phase=%s id=%u found=%u pending=%u type=%u owner=%d parent=%u\n",
    phase,id,unsigned(obj!=nullptr),unsigned(obj&&(Read<unsigned char>(obj,0x3a0)&2)),
    type?Read<unsigned>(type,0x11c):0,obj?Read<int>(obj,0x58):-1,parent?Read<unsigned>(parent,0x50):0x3fffff);
  }
  std::fflush(stderr);
 }
} land_sources;
}
// A campaign squadron can be retired after Finish_Battle, when the last
// member detaches. Observe the original marked container leaving the registry.
void Observe_Retreat_Removal(void* registry,const void* object) noexcept {
 auto& c=Campaign_Cohort_State();
 if(!c.AfterFinish||registry!=c.Registry||!Restoring_Byss_Battle()||Retreat_State().Phase>=10)return;
 for(unsigned i=0;i<c.Count;++i){
  auto& row=c.Rows[i];
  if(row.Object!=object||row.Id!=Read<unsigned>(object,0x50))continue;
  const auto flags=Read<unsigned>(object,0x3a0);
  auto* type=Read<void*>(object,0x298);
  auto* data=Read<void*>(object,0xc0);
  const int count=data?Read<int>(data,0x18):-1;
  const int owner=Read<int>(object,0x58);
  const unsigned crc=type?Read<unsigned>(type,0x11c):0;
  row.SquadronRemoved=crc==row.Type&&crc==3621533309u&&owner==row.Owner&&(flags&2)&&count==0;
  std::fprintf(stderr,"Fork retreat unregister: id=%u type=%u owner=%d flags=%x members=%d after_finish=1 original=1\n",
    row.Id,crc,owner,flags,count);
  std::fflush(stderr);
 }
}
void Observe_Tactical_Campaign_Finish(void* registry,int kind,bool returned) noexcept {
 if(kind==1&&(Land_Contact_Enabled()||Kuat_Withdrawal_Enabled()))land_sources.Trace(registry,returned?"after":"before");
 if(!Campaign_Cohort_Enabled()||kind!=2)return;auto& c=Campaign_Cohort_State();const auto& retreat=Retreat_State();
 if(!c.Captured||registry!=c.Registry||(!Scout_Roundtrip()&&(!retreat.Event||!retreat.NativeCompleted)))return;
 bool& seen=returned?c.AfterFinish:c.BeforeFinish;if(seen)return;seen=true;Trace_Campaign_Cohort(returned?"after_finish":"before_finish",registry);
}
void Observe_Space_Player_Retreat(int player,const void* coordinator) noexcept {
 // RetreatEventClass dispatches both tactical modes here after slot 14.
 if(Land_Contact_Enabled()||Kuat_Withdrawal_Enabled()){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode&&coordinator&&*static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()&&
     Read<const void*>(mode,0x30)==coordinator&&Read<int>(coordinator,0x1c)==player){
   if(Land_Retreat_Enabled()&&player==land_sources.Player){
    auto& p=Retreat_State();
    p.Event=true;p.Coordinator=coordinator;
    land_sources.Observe_Force(mode,"accepted");
    engine::graphics::Request_Development_Stage_Capture();
   }
   std::fprintf(stderr,"Fork land retreat accepted: player=%d state=%d units=%d frame=%u\n",
      player,Read<int>(coordinator,0x18),Read<int>(coordinator,0x40),Read<unsigned>(mode,0x10));
   std::fflush(stderr);
  }
  return;
 }
 if(!Retreat_Enabled()&&!Scout_Withdrawal())return;
 auto& p=Retreat_State();
 const auto owner=Scout_Withdrawal()?Campaign_Cohort_State().Rows[0].Owner:Attack_State().Player;
 if(p.Phase<2||player!=owner||!coordinator||Read<int>(coordinator,0x1c)!=player)return;
 if(!p.Event){p.Event=true;p.Coordinator=coordinator;std::fprintf(stderr,"Fork space retreat event accepted: player=%d native_owner_match=1 state=%d\n",player,Read<int>(coordinator,0x18));std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
}
void Observe_Land_Retreat_Completion(const void* coordinator,int player,int frame,int count) noexcept {
 if(!Land_Contact_Enabled()&&!Kuat_Withdrawal_Enabled())return;
 auto& p=Retreat_State();
 const bool matched=p.Event&&coordinator==p.Coordinator&&player==land_sources.Player;
 if(matched){
  p.NativeCompleted=true;
  land_sources.Observe_Force(*engine::modes::Manager_Field<void*,0x38>(),"complete");
 }
 std::fprintf(stderr,"Fork land retreat complete: player=%d frame=%d units=%d matched=%u cleanup_returned=1\n",
              player,frame,count,unsigned(matched));
 std::fflush(stderr);
}
void Observe_Retreat_Detach(const void* coordinator,int player,int unit,int source,int before,int after) noexcept {
 const auto& p=Retreat_State();
 if(!p.Event||p.NativeCompleted||coordinator!=p.Coordinator||player!=Attack_State().Player||
    !Tracking_Retreat_Losses())return;
 std::fprintf(stderr,"Fork retreat detach: player=%d unit=%d source=%d before=%d after=%d cancel_returned=%d owner=%d state=%d countdown=%d\n",
   player,unit,source,before,after,int(after<1),Read<int>(coordinator,0x1c),Read<int>(coordinator,0x18),Read<int>(coordinator,0x24));
 std::fflush(stderr);
}
void Observe_Retreat_Recheck(const void* coordinator,int player,int reason,int remaining,int members) noexcept {
 if(!Tracking_Retreat_Losses())return;
 auto& p=Retreat_State();
 if(!p.Event||coordinator!=p.Coordinator||player!=Attack_State().Player)return;
 std::fprintf(stderr,"Fork retreat eligibility changed: player=%d reason=%d countdown=%d members=%d owner_after=%d state_after=%d\n",
   player,reason,remaining,members,Read<int>(coordinator,0x1c),Read<int>(coordinator,0x18));
 std::fflush(stderr);
}
void Observe_Space_Player_Retreat_Completion(const void* coordinator) noexcept {
 if(!Retreat_Enabled()&&!Scout_Withdrawal())return;
 auto& p=Retreat_State();
 const auto& attack=Attack_State();
 const bool scout=Scout_Withdrawal();
 const auto owner=scout?Campaign_Cohort_State().Rows[0].Owner:attack.Player;
 if(!p.Event||p.NativeCompleted||coordinator!=p.Coordinator||Read<int>(coordinator,0x18)!=3||Read<int>(coordinator,0x1c)!=owner)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode||Read<const void*>(mode,0x30)!=coordinator)return;
 auto* registry=Read<void*>(mode,0x18);
 if(!registry||(scout?*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data():
     registry!=attack.Registry))return;
 const int count=Read<int>(coordinator,0x40);auto** objects=Read<void**>(coordinator,0x38);if(count<=0||count>65536||!objects)return;
 unsigned live=0;
 for(int i=0;i<count;++i){
  auto* object=objects[i];
  if(!object||collision::Find_Object_By_Id(registry,Read<unsigned>(object,0x50))!=object||
     Read<int>(object,0x58)!=owner||(Read<unsigned char>(object,0x3a0)&2))continue;
  ++live;
  if(Tracking_Retreat_Losses())
   std::fprintf(stderr,"Fork retreat survivor: player=%d unit=%u source=%u\n",attack.Player,
                Read<unsigned>(object,0x50),Read<unsigned>(object,0x54));
 }
 if(Campaign_Cohort_Enabled()&&Campaign_Cohort_State().Captured){const auto& c=Campaign_Cohort_State();unsigned reports=0;
  for(int i=0;i<count&&reports<64;++i){auto* object=objects[i];if(!object||collision::Find_Object_By_Id(registry,Read<unsigned>(object,0x50))!=object)continue;++reports;
   const unsigned source=Read<unsigned>(object,0x54);void* native_source=source!=0x3fffff?reimpl::original<void*(*)(void*,void*,unsigned)>(0x14028aa50)(engine::modes::Manager_Field<void,0>(),mode,source):nullptr;auto* campaign_source=source!=0x3fffff?collision::Find_Object_By_Id(c.Registry,source):nullptr;bool tracked=false;for(unsigned j=0;j<c.Count;++j)tracked|=c.Rows[j].Id==source;
   std::fprintf(stderr,"Fork retreat tactical source record: id=%u source=%u owner=%d flags=%x tracked=%u native_parent_found=%u campaign_source_found=%u parent_matches_campaign=%u read_only=1 no_success=1\n",Read<unsigned>(object,0x50),source,Read<int>(object,0x58),Read<unsigned>(object,0x3a0),unsigned(tracked),unsigned(native_source!=nullptr),unsigned(campaign_source!=nullptr),unsigned(native_source&&native_source==campaign_source));
  }
  std::fflush(stderr);
 }
 if(!live)return;p.NativeCompleted=true;
 std::fprintf(stderr,"Fork space retreat native complete: player=%d state=3 live_retreat_members=%u coordinator_match=1 completion_returned=1 cleanup_returned=1\n",owner,live);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
}
bool Navigate_Retreat_Campaign_Object(void* object,unsigned updates){
 auto& p=Retreat_State();if(!Campaign_Cohort_Enabled()||p.Phase!=10||!object)return false;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode||mode!=Campaign_Cohort_State().Mode)return false;
 if(Modifiers())return false;RECT client{};GetClientRect(Current().Window,&client);float x=0,y=0;
 leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(object)+0x78,&x,&y,nullptr);if(!std::isfinite(x)||!std::isfinite(y))return false;
 const float pixel[2]{x*client.right,y*client.bottom};const unsigned key=Scout_Pan_Key(p.Navigation,pixel,client,updates);
 if(key){p.TravelStopped=0;Pan_Attack_Camera(p.Navigation,key);return false;}
 if(p.Navigation.Held){Pan_Attack_Camera(p.Navigation,0);p.TravelStopped=updates;return false;}
 if(!p.TravelStopped){p.TravelStopped=updates;return false;}
 return updates>=p.TravelStopped+3;
}
namespace {
// Delay only the diagnostic's first UI action. The native battle continues
// normally, including losses, AI decisions and any early end of the battle.
bool Observe_Sustained_Battle(void* mode,const char* stage,unsigned updates,unsigned renders) {
    static const bool requested=engine::development::Background() &&
        engine::development::Environment("EAW_FORK_SUSTAINED_BATTLE")=="1";
    static bool finished=false;
    if(!requested || finished) return true;
    const auto* table=*static_cast<void***>(mode);
    if(table!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data() ||
       Read<void*>(mode,0x18)!=Attack_State().Registry)
        throw std::runtime_error("Space battle ended before the sustained battle check completed");
    if(std::strcmp(stage,"UpdateReturned")) return false;

    const unsigned frame=Read<unsigned>(mode,0x10);
    static const unsigned first_frame=frame, first_update=updates, first_render=renders;
    static unsigned previous=frame, milestone=0;
    if(frame<previous || frame-previous>1)
        throw std::runtime_error("Unexpected frame change during sustained battle");
    previous=frame;
    const unsigned elapsed=frame-first_frame;
    if(updates-first_update>2400)
        throw std::runtime_error("Sustained battle stopped advancing");
    if(elapsed==milestone) {
        std::fprintf(stderr,"Fork sustained battle: elapsed=%u mode_frame=%u updates=%u renders=%u\n",
                     elapsed,frame,updates,renders);
        std::fflush(stderr);
        milestone+=300;
        if(elapsed==900 || elapsed==1800) engine::graphics::Request_Development_Stage_Capture();
    }
    if(elapsed<1800) return false;
    if(renders<=first_render)
        throw std::runtime_error("Sustained battle had no completed renders");
    finished=true;
    return true;
}
}
namespace {
struct BattleRoster {
 unsigned ids[127]{},count=0;
 void Track_Id(unsigned source){
  if(source==0x3fffff||!source||std::find(ids,ids+count,source)!=ids+count)return;
  if(count==127)throw std::runtime_error("Too many source ships in battle replay");
  ids[count++]=source;
 }
 void Track(void* object){Track_Id(Read<unsigned>(object,0x54));}
 // Tactical passengers may have no parent-mode ID. Follow the real carrier
 // into the suspended campaign and retain its original passenger IDs.
 void Track_Companies(void* const* craft,unsigned size,int player){
  auto* galaxy=leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0>(),0);
  if(!galaxy||*static_cast<void***>(galaxy)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Transport replay lacks a suspended campaign");
  auto* registry=Read<void*>(galaxy,0x18);
  if(!registry||!size||size>5)throw std::runtime_error("Unexpected transport roster");
  for(unsigned j=0;j<size;++j){
   const auto source=Read<unsigned>(craft[j],0x54);
   auto* carrier=collision::Find_Object_By_Id(registry,source);
   if(!carrier||Read<int>(carrier,0x58)!=player||std::strcmp(Attack_Type_Name(carrier),"IMPERIAL_LANDING_CRAFT"))
    throw std::runtime_error("Missing campaign transport");
   Track_Id(source);
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
    if(unit&&Read<void*>(unit,0x2b0)==carrier)Track_Id(Read<unsigned>(unit,0x50));
   }
  }
 }
 bool Evacuated(void* registry,int player,unsigned battle,unsigned updates) const{
  // Evacuation may still be in progress after control returns to the map.
  // Save only once the native route has ended at another planet.
  void* fleet=nullptr;
  unsigned carriers=0;
  for(unsigned i=0;i<count;++i){
   auto* unit=collision::Find_Object_By_Id(registry,ids[i]);
   if(!unit||(Read<unsigned>(unit,0x3a0)&2)||std::strcmp(Attack_Type_Name(unit),"IMPERIAL_LANDING_CRAFT"))continue;
   auto* parent=Read<void*>(unit,0x2b0);
   if(!parent||Read<unsigned char>(parent,0x336)==0xff||Read<int>(parent,0x58)!=player||
      (fleet&&parent!=fleet)||collision::Find_Object_By_Id(registry,Read<unsigned>(parent,0x50))!=parent)
    throw std::runtime_error("Withdrawal lacks a common registered fleet");
   fleet=parent;
   ++carriers;
  }
  if(!fleet)throw std::runtime_error("No transport completed the withdrawal");
  auto* planet=Read<void*>(fleet,0x2b0);
  if(::gameobject::Fleet_Target(nullptr,fleet)||!planet||Read<unsigned char>(planet,0x335)==0xff||
     Read<unsigned>(planet,0x50)==battle)return false;
  std::fprintf(stderr,"Fork transports evacuated: fleet=%u craft=%u planet=%u owner=%d update=%u\n",
    Read<unsigned>(fleet,0x50),carriers,Read<unsigned>(planet,0x50),Read<int>(planet,0x58),updates);
  return true;
 }
 unsigned Survivors(void* registry,int player,unsigned planet_id) const{
  unsigned survivors=0;
  for(unsigned i=0;i<count;++i){
   auto* object=collision::Find_Object_By_Id(registry,ids[i]);
   if(!object||(Read<unsigned>(object,0x3a0)&2))continue;
   if(Read<int>(object,0x58)!=player)throw std::runtime_error("Battle survivor changed owner");
   auto* parent=Read<void*>(object,0x2b0);
   for(int depth=0;parent&&depth<8;++depth){
    if(Read<unsigned char>(parent,0x335)!=0xff){
     if(Read<unsigned>(parent,0x50)==planet_id){
      ++survivors;
      std::fprintf(stderr,"Fork battle survivor: source=%u planet=%u owner=%d\n",ids[i],planet_id,player);
     }
     break;
    }
    parent=Read<void*>(parent,0x2b0);
   }
  }
  return survivors;
 }
};
BattleRoster& Battle_Roster(){static BattleRoster roster;return roster;}
bool Battle_Finish_Enabled(){
 static const bool requested=Volley_Enabled()&&engine::development::Environment("EAW_FORK_BATTLE_FINISH")=="1";
 return requested||Transport_Restore();
}

// Only the hidden replay opens a sampling interval. Retain object IDs, never
// unit pointers across updates. The dispatch hook is synchronous with Execute.
struct FleetTrace {
 const AttackEventClass* Pending=nullptr;
 int Accepted=-1; // No callback is distinct from a rejected attack.
 unsigned Target=0,Shots=0,Hits=0;
 void Sample(const void* enemy,unsigned updates,unsigned count){
  const unsigned id=Read<unsigned>(enemy,0x50);
  const auto* combat=Read<const void*>(enemy,0xf0);
  const float shield=combat&&Read<signed char>(enemy,0x342)!=-1?Read<float>(combat,0xfc):0.f;
  std::fprintf(stderr,"Fork fleet sample: update=%u target=%u ships=%u x=%.2f y=%.2f hull=%.3f shield=%.3f prior=%u shots=%u damage_events=%u\n",
    updates,id,count,Read<float>(enemy,0x78),Read<float>(enemy,0x7c),Read<float>(enemy,0x5c),shield,Target,Shots,Hits);
  Target=id;Shots=Hits=0;
 }
 void Ship(const void* object,const void* enemy,unsigned updates,int accepted) const {
  const float dx=Read<float>(object,0x78)-Read<float>(enemy,0x78);
  const float dy=Read<float>(object,0x7c)-Read<float>(enemy,0x7c);
  const auto* combat=Read<const void*>(object,0xf0);
  std::fprintf(stderr,"Fork fleet ship: update=%u target=%u id=%u type=%s x=%.2f y=%.2f distance=%.2f active=%u tracking=%u accepted=%d\n",
   updates,Target,Read<unsigned>(object,0x50),Attack_Type_Name(object),Read<float>(object,0x78),
   Read<float>(object,0x7c),std::sqrt(dx*dx+dy*dy),
   unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(const_cast<void*>(object))),
   unsigned(combat&&Read<const void*>(combat,8)==enemy),accepted);
 }
};
FleetTrace fleet_trace;
unsigned opponent_sample=0;

// Only the Bothawui withdrawal scenario requests a player action. A brief
// gap between attack orders or a changing roster must restart the wait.
struct TransportWait {
 struct Sample {unsigned Id;float X,Y,Hull;};
 Sample Previous[5]{};
 float InitialHull[5]{};
 unsigned Since=0,Count=0;
 bool Requested=false;
 bool Ready(void* const* craft,unsigned count,unsigned updates){
  if(count!=Count){Count=count;Since=0;}
  if(!count||count>5)return false;
  const auto mode=Damage_Withdrawal_Mode();
  const float threshold=mode==DamageWithdrawal::Intermediate?0.85f:0.5f;
  bool same=Since!=0,damaged=false,crossed=false;
  for(unsigned i=0;i<count;++i){
   const auto* unit=craft[i];
   const Sample now{Read<unsigned>(unit,0x50),Read<float>(unit,0x78),Read<float>(unit,0x7c),Read<float>(unit,0x5c)};
   auto& last=Previous[i];
   if(now.Id!=last.Id||now.X!=last.X||now.Y!=last.Y||now.Hull>last.Hull)same=false;
   if(now.Hull<last.Hull)damaged=true;
   if(now.Hull>0 && now.Hull<=InitialHull[i]*threshold)crossed=true;
   last=now;
  }
  // Keep the first observation as the baseline across successive hits.
  // A different group or movement starts a new observation interval.
  if(!same){
   Since=updates;
   for(unsigned i=0;i<count;++i)InitialHull[i]=Previous[i].Hull;
   return false;
  }
  if(Tracking_Retreat_Losses())return crossed;
  if(mode==DamageWithdrawal::FirstHit)return damaged;
  if(damaged)Since=updates;
  static const unsigned delay=((Transport_Checkpoint_Enabled()&&!Transport_Restore())||Transport_Resave_Enabled()||Partial_Withdrawal_Enabled()||
      engine::development::Environment("EAW_FORK_TRANSPORT_RETREAT")=="early")?360u:1200u;
  return updates-Since>=delay;
 }
};
TransportWait transport_wait;
unsigned checkpoint_craft=0x3fffff;
unsigned loaded_craft_count=0;

// Sample both viewpoints at the same replay tick. The order script still
// ranks only the contacts exposed to the local player. All pointers expire
// before the next simulation update.
struct Transport_Opponents {
 struct Contact {void* Object; bool Station,Hidden;};
 std::vector<Contact> Contacts;

 void Report(void* mode,void* registry,unsigned updates,unsigned ships,void* const* craft,unsigned count) const {
  std::set<int> owners;
  std::unordered_map<const void*,unsigned> ids;
  // A combat target can be a subordinate object or pending deletion. Resolve
  // it by pointer equality rather than dereferencing an unverified pointer.
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(unit&&!(Read<unsigned>(unit,0x3a0)&2))ids.emplace(unit,Read<unsigned>(unit,0x50));
  }
  for(const auto& contact:Contacts){
   auto* unit=contact.Object;
   const auto owner=Read<int>(unit,0x58);
   owners.insert(owner);
   auto* combat=Read<const void*>(unit,0xf0);
   auto* target=combat?Read<const void*>(combat,8):nullptr;
   const auto it=ids.find(target);
   std::fprintf(stderr,"Fork opposing unit: update=%u id=%u owner=%d type=%s station=%u hidden=%u x=%.2f y=%.2f active=%u tracking=%u target=%u\n",
     updates,Read<unsigned>(unit,0x50),owner,Attack_Type_Name(unit),unsigned(contact.Station),unsigned(contact.Hidden),
     Read<float>(unit,0x78),Read<float>(unit,0x7c),unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(unit)),
     unsigned(target!=nullptr),it==ids.end()?0x3fffffu:it->second);
  }
  for(int owner:owners){
   auto* opponent=collision::Find_Owner_By_Index(players::Primary_Field<void>(),owner);
   if(!opponent)throw std::runtime_error("Missing space opponent during visibility observation");
   for(unsigned i=0;i<count;++i){
    auto* unit=craft[i];
    // force=1 asks about the grid even when AI fog checks are disabled.
    const bool hidden=leaf::Check_Mode_Grid_Points_PC(mode,owner,unit,0);
    const bool grid=leaf::Check_Mode_Grid_Points_PC(mode,owner,unit,1);
    std::fprintf(stderr,"Fork opposing view: update=%u owner=%d human=%u craft=%u x=%.2f y=%.2f hidden=%u grid=%u\n",
      updates,owner,unsigned(Read<unsigned char>(opponent,0x62)!=0),Read<unsigned>(unit,0x50),
      Read<float>(unit,0x78),Read<float>(unit,0x7c),unsigned(hidden),unsigned(grid));
   }
  }
  std::fprintf(stderr,"Fork opposing sample: update=%u ships=%u craft=%u contacts=%zu owners=%zu fog=%u ai_fog=%u\n",
    updates,ships,count,Contacts.size(),owners.size(),unsigned(engine::visibility::Fog_Of_War_Enabled()!=0),
    unsigned(engine::config::AI_Uses_Fog_Of_War(2)!=0));
 }
};

// Exercise a mixed withdrawal by moving one landing craft away from the
// other four. Keep only IDs between samples. Combat owns the outcome.
struct TransportRun {
 unsigned Id=0,Source=0;
 void Observe(void* registry,void* const* craft,unsigned size,int player,unsigned station,unsigned updates){
  if(!Id){
   auto* destination=collision::Find_Object_By_Id(registry,station);
   if(size!=5||!destination)throw std::runtime_error("Missing Bothawui transport or station");
   auto* unit=*std::min_element(craft,craft+size,[](void* a,void* b){return Read<unsigned>(a,0x54)<Read<unsigned>(b,0x54);});
   Id=Read<unsigned>(unit,0x50);
   Source=Read<unsigned>(unit,0x54);
   SelectEventClass selection;
   selection.PlayerID=player;
   selection.Entries_48[0]=Id;
   selection.Field_244=1;
   selection.Execute();
   const auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),player);
   if(!list||Read<int>(list,0x30)!=1||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(unit)))
    throw std::runtime_error("Could not select a single landing craft");
   MoveToPositionEventClass move;
   move.PlayerID=player;
   move.PosX=Read<float>(destination,0x78);
   move.PosY=Read<float>(destination,0x7c);
   move.PosZ=0;
   move.Execute();
   std::fprintf(stderr,"Fork transport order: update=%u player=%d id=%u source=%u station=%u target=%.3f,%.3f\n",
     updates,player,Id,Source,station,move.PosX,move.PosY);
  }
  for(unsigned i=0;i<size;++i){
   auto* unit=craft[i];
   if(Read<unsigned>(unit,0x50)!=Id)continue;
   std::fprintf(stderr,"Fork transport progress: update=%u id=%u source=%u x=%.3f y=%.3f hull=%.3f\n",
     updates,Id,Read<unsigned>(unit,0x54),Read<float>(unit,0x78),Read<float>(unit,0x7c),Read<float>(unit,0x5c));
  }
 }
};
TransportRun transport_run;

}

// In this scenario the initial target is a cruiser, not the fixed station.
// Wait for registry removal, then use the surviving UI selection to approach
// the original station. The normal HUD still decides the cursor and order.
unsigned damaged_station=0x3fffff;
bool Save_Byss_Station(){
 static const bool requested=engine::development::Environment("EAW_FORK_BYSS_CHECKPOINT")=="save";
 return requested&&Byss_Formation();
}
bool Byss_Station_Order(){
 static const bool requested=engine::development::Environment("EAW_FORK_BYSS_STATION")=="1";
 return requested&&Byss_Formation()&&Battle_Finish_Enabled();
}
bool Station_Order_Accepted(const Attack_Probe& state){
 return state.StationLeg&&state.Phase==4&&state.Accepted&&state.Returned;
}
void Observe_Cruiser_Removal(void* mode,Attack_Probe& attack,unsigned updates){
 auto* registry=Read<void*>(mode,0x18);
 if(!registry||registry!=attack.Registry)throw std::runtime_error("Byss battle registry changed");
 auto* target=collision::Find_Object_By_Id(registry,attack.TargetId);
 if(target){
  if(target!=attack.Target||Read<unsigned>(target,0x54)!=138||Read<int>(target,0x58)!=1)
   throw std::runtime_error("Expected the original Byss defender");
  static unsigned next=0;
  if(updates>=next){
   next=updates+60;
   Formation_Positions(mode,"battle",updates);
   std::fprintf(stderr,"Fork formation target: id=%u source=138 hull=%.3f update=%u\n",
       attack.TargetId,Read<float>(target,0x5c),updates);
  }
  return;
 }
 auto* station=collision::Find_Object_By_Id(registry,attack.ScoutAnchorId);
 if(!station||station!=attack.ScoutAnchor||Read<int>(station,0x58)!=1||
    std::strcmp(Attack_Type_Name(station),"EMPIRE_STAR_BASE_2"))
  throw std::runtime_error("Lost the station during Byss interception");
 // Use a selected ship as an observer. Never reselect missing members.
 void* observer=nullptr;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<int>(unit,0x58)!=attack.Player||Read<void*>(unit,0x2b0)||
     (Read<unsigned>(unit,0x3a0)&2)||!Read<void*>(unit,0xf0)||
     !::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(unit)))continue;
  const unsigned source=Read<unsigned>(unit,0x54);
  if(source==296||source==298||source==41202)observer=unit;
  if(source==787){observer=unit;break;}
 }
 if(!observer)throw std::runtime_error("No selected ship remains after Byss interception");
 std::fprintf(stderr,"Fork formation target gone: id=%u registered=0 update=%u\n",attack.TargetId,updates);
 Attack_Probe next{};
 next.StationLeg=true;
 next.ScoutAnchor=station;next.ScoutAnchorId=attack.ScoutAnchorId;
 next.Actor=observer;next.ActorId=Read<unsigned>(observer,0x50);
 next.Registry=registry;next.Player=attack.Player;next.Started=updates;
 attack=next;
 auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),attack.Player);
 std::fprintf(stderr,"Fork station approach: actor=%u source=%u station=%u selection=%d blocked=%u update=%u\n",
   attack.ActorId,Read<unsigned>(observer,0x54),attack.ScoutAnchorId,list?Read<int>(list,0x30):0,
   unsigned(leaf::Check_Mode_Grid_Points_PC(mode,attack.Player,station,0)),updates);
 engine::graphics::Request_Development_Stage_Capture();
}
// Optional second player order on the restored, stock Bothawui run only.
// Keep the actual selection restored by the existing Stop/control-group test.
// Match campaign origins 68 and 828. Read both tactical IDs from the live registry.
struct Bothawui_Contact {
 enum Step {Off,Aim,Hover,Down,Queued,Confirmed} Phase=Off;
 unsigned Actor=0,Target=0,Started=0,Render=0,LastTrace=0,Stopped=0;
 bool Entered=false,Accepted=false,Returned=false;
 Attack_Probe Camera{};
 DWORD Tick=0;
 LPARAM Point=0;
 static bool Enabled(){
  static const bool enabled=engine::development::Background()&&
      engine::development::Environment("EAW_FORK_BOTHAWUI_CRUSADER")=="1";
  return enabled;
 }
 static bool Crusader(void* unit){
  return unit&&Read<int>(unit,0x58)==6&&Read<unsigned>(unit,0x54)==828&&
      !(Read<unsigned>(unit,0x3a0)&2)&&!Read<void*>(unit,0x2b0)&&
      !std::strcmp(Attack_Type_Name(unit),"CRUSADER_GUNSHIP");
 }
 bool Matches(const AttackEventClass& event) const noexcept {
  return Phase==Queued&&event.PlayerID==1&&event.Target_Count==0&&unsigned(event.Target_ID)==Target;
 }
 void Begin(void* registry,void* enemy,unsigned escorts,unsigned updates){
  const auto& a=Attack_State();
  auto* station=collision::Find_Object_By_Id(registry,a.TargetId);
  if(Base_Title()||!Current().Windowed||!Flagship_Restore_Enabled()||!Scout_Enabled()||!Volley_Enabled()||
     !a.VolleyHit||!a.FireSeen||!a.Entered||!a.Returned||!a.Accepted||a.Player!=1||a.StationLeg||Byss_Attack()||
     Transport_Restore()||Transport_Retreat_Enabled()||Transport_Checkpoint_Enabled()||
     engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
     engine::development::Environment("EAW_FORK_STOP_TEST")!="1"||
     engine::development::Environment("EAW_FORK_POSTBATTLE_SAVE")!="1"||
     !station||station!=a.Target||Read<int>(station,0x58)!=6||
     std::strcmp(Attack_Type_Name(station),"UNDERWORLD_STAR_BASE_2"))
   throw std::runtime_error("Unexpected Bothawui follow-up context");
  // Reuse the measured arrow directions on this same view when available.
  if(a.PanSample==4){std::memcpy(Camera.PanMotion,a.PanMotion,sizeof Camera.PanMotion);Camera.PanSample=4;}
  Actor=a.ActorId;Target=Read<unsigned>(enemy,0x50);Started=updates;Phase=Aim;
  std::fprintf(stderr,"Fork Crusader sighted: actor=%u target=%u source=828 owner=6 station=%u escorts=%u visible=1 update=%u\n",
               Actor,Target,a.TargetId,escorts,updates);
 }
 void Cancel(){
  Pan_Attack_Camera(Camera,0);
  if(Phase==Down)SendMessageA(Current().Window,WM_RBUTTONUP,0,Point);
  Phase=Off;
 }
 void Advance(void* mode,const char* stage,unsigned updates,unsigned renders){
  auto* registry=Read<void*>(mode,0x18);
  if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data()||
     registry!=Attack_State().Registry||engine::ui::Dialog_Activity().Battle_End||updates-Started>360)
   throw std::runtime_error("Lost Bothawui follow-up window");
  auto* ship=collision::Find_Object_By_Id(registry,Actor);
  auto* enemy=collision::Find_Object_By_Id(registry,Target);
  auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),1));
  auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),1);
  auto* node=list?Read<void*>(list,0x10):nullptr;
  const auto* head=list?reinterpret_cast<const char*>(list)+8:nullptr;
  if(!ship||ship!=Attack_State().Actor||Read<unsigned>(ship,0x54)!=68||Read<int>(ship,0x58)!=1||
     (Read<unsigned>(ship,0x3a0)&2)||Read<void*>(ship,0x2b0)||
     std::strcmp(Attack_Type_Name(ship),"TARTAN_PATROL_CRUISER")||!node||node==head||Read<int>(list,0x30)!=1||
     Read<void*>(node,0x18)!=static_cast<char*>(ship)+0x18||
     !::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(ship))||
     !Crusader(enemy)||!player||!leaf_f::Get_Flag_Is_One(player,6)||leaf::Check_Mode_Grid_Points_PC(mode,1,enemy,0))
   throw std::runtime_error("Missing selected Tartan or visible hostile Crusader");
  if(Phase==Queued){
   if(Entered&&Accepted&&Returned&&leaf::GameObjectClass_Has_Active_Orders_OI(ship)){
    Phase=Confirmed;
    std::fprintf(stderr,"Fork Crusader accepted: actor=%u target=%u dispatch=1 returned=1 accepted=1 active=1 update=%u\n",
                 Actor,Target,updates);
    std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
   }
   return;
  }
  if(std::strcmp(stage,"RenderReturned"))return;
  const bool trace=!LastTrace||updates-LastTrace>=30;
  if(trace){
   LastTrace=updates;
   std::fprintf(stderr,"Fork gunship input: phase=%u enabled=%u modified=%u fast=%u update=%u render=%u\n",
     unsigned(Phase),unsigned(Current().Input_Enabled),unsigned(Modifiers()),
     unsigned(*engine::simulation::Synchronizer_Field<unsigned char,0xb0b5>()),updates,renders);
   std::fflush(stderr);
  }
  if(!Current().Input_Enabled||Modifiers()){Pan_Attack_Camera(Camera,0);return;}
  auto* scene=Read<void*>(mode,0x90);
  auto* hud=engine::ui::HUD_Field<void,0>();
  if(!scene||!hud||!engine::ui::Peek_Command_Bar())throw std::runtime_error("Missing Bothawui HUD");
  auto pick=[&](float x,float y){
   float p[]{x,y};void* widget=nullptr;
   auto* hit=Attack_Mouse_Pick(hud,p);
   const auto cursor=hit==enemy?Attack_Cursor(scene,hud,enemy,p,&widget):0u;
   if(trace)std::fprintf(stderr,"Fork gunship pick: pixel=%.0f,%.0f picked=%u cursor=%u widget=%u update=%u\n",
     x,y,hit?Read<unsigned>(hit,0x50):0x3fffffu,cursor,unsigned(widget!=nullptr),updates);
   return hit==enemy&&!widget&&(cursor==5||cursor==0x22);
  };
  if(Phase==Aim){
   RECT client{};GetClientRect(Current().Window,&client);
   float x=0,y=0;bool behind=false;
   const bool inside=leaf::Project_World_Point_BW(scene,static_cast<char*>(enemy)+0x78,&x,&y,&behind);
   float p[]{(behind?1.f-x:x)*client.right,(behind?1.f-y:y)*client.bottom};
   if(!std::isfinite(p[0])||!std::isfinite(p[1]))throw std::runtime_error("Invalid Crusader projection");
   const bool exposed=inside&&!behind&&p[0]>=400&&p[0]<client.right-60&&p[1]>=130&&p[1]<client.bottom*.6f-20;
   const unsigned key=exposed?0:Scout_Pan_Key(Camera,p,client,updates,true);
   if(trace)std::fprintf(stderr,"Fork gunship pan: x=%.2f y=%.2f inside=%u behind=%u key=%u update=%u\n",
     p[0],p[1],unsigned(inside),unsigned(behind),key,updates);
   const auto held=Camera.Held;
   Pan_Attack_Camera(Camera,key);
   if(!exposed||key){Stopped=0;return;}
   if(held||!Stopped){Stopped=updates;return;}
   if(updates<Stopped+3)return;
   // Check the hull in two dimensions. Held mouse coordinates remain fixed.
   constexpr int offsets[][2]{{0,0},{-8,0},{8,0},{0,-8},{0,8},{-6,-6},{6,-6},{-6,6},{6,6}};
   for(const auto& offset:offsets){
    const int px=int(p[0])+offset[0],py=int(p[1])+offset[1];
    if(!pick(float(px),float(py)))continue;
    Point=MAKELPARAM(px,py);
    SendMessageA(Current().Window,WM_MOUSEMOVE,0,Point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(Point));
    Phase=Hover;Render=renders;Tick=GetTickCount();
    std::fprintf(stderr,"Fork gunship hover: target=%u pixel=%d,%d update=%u\n",Target,px,py,updates);
    break;
   }
   return;
  }
  if(renders<=Render+2||GetTickCount()-Tick<(Phase==Hover?100u:75u))return;
  if(!pick(float(LOWORD(Point)),float(HIWORD(Point)))){
   if(Phase==Hover)Phase=Aim;
   return;
  }
  if(Phase==Hover){
   SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,Point);
   Phase=Down;Render=renders;Tick=GetTickCount();return;
  }
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  SendMessageA(Current().Window,WM_RBUTTONUP,0,Point);
  Phase=Queued;
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=AttackEventClass::kEventType||
     !Matches(*static_cast<AttackEventClass*>(event)))
   throw std::runtime_error("Crusader click did not enqueue one local selection attack");
  std::fprintf(stderr,"Fork Crusader click: actor=%u source=68 target=%u player=1 selected=1 pick=1 visible=1 pixel=%u,%u type=6 count=0 update=%u\n",
               Actor,Target,unsigned(LOWORD(Point)),unsigned(HIWORD(Point)),updates);
  std::fflush(stderr);
 }
};
static Bothawui_Contact crusader;

// Private battle replay. Use ordinary attack events for follow-up orders,
// leaving landing craft in place except in the partial replay. The simulation owns
// all damage, victory checks and changes to the campaign.
static bool Probe_Battle_Finish(void* mode,const char* stage,unsigned updates,unsigned renders){
 auto& attack=Attack_State();
 if(!Battle_Finish_Enabled())return false;
 if(Byss_Station_Order()&&!attack.StationLeg&&attack.VolleyHit){
  if(!std::strcmp(stage,"UpdateReturned")&&!engine::ui::Dialog_Activity().Battle_End)
   Observe_Cruiser_Removal(mode,attack,updates);
  return true;
 }
 if(!attack.VolleyHit&&!Station_Order_Accepted(attack)&&!Transport_Restore())return false;
 if(checkpoint_craft!=0x3fffff)return true;
 if(transport_wait.Requested)return true;
 if(crusader.Phase!=Bothawui_Contact::Off&&crusader.Phase!=Bothawui_Contact::Confirmed){
  try{crusader.Advance(mode,stage,updates,renders);}
  catch(...){crusader.Cancel();throw;}
  if(crusader.Phase!=Bothawui_Contact::Confirmed)return true;
 }
 if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data()||
    engine::ui::Dialog_Activity().Battle_End||std::strcmp(stage,"UpdateReturned"))return true;
 static unsigned last=0,previous=0,issued=0,part=0;
 // A moving ship can leave the cursor during the two button waits at fast
 // speed. In the optional follow-up, defer the usual speed-button callback
 // until the real mouse order has been accepted. The simulation owns time.
 static bool accelerated=false;
 const bool focus_speed=Bothawui_Contact::Enabled();
 if((focus_speed?!accelerated&&crusader.Phase==Bothawui_Contact::Confirmed:!last)&&
    !Transport_Restore()&&!Save_Byss_Station()&&engine::ui::Peek_Command_Bar()){
  accelerated=true;
  // Same press callback as b_fast_forward_t. It checks current UI state
  // and single-player eligibility. A declined request keeps normal speed.
  engine::ui::Named_Callback_1403477d0(nullptr);
  std::fprintf(stderr,"Fork battle fast forward: active=%u\n",unsigned(*engine::simulation::Synchronizer_Field<unsigned char,0xb0b5>()));
 }
 // Keep the fleet together until the station can no longer replace
 // fighters or regenerate its shields. A lone survivor after the corvette
 // engagement may never get through a recharged shield.
 static bool station_priority=true;
 if(last&&updates<last+120)return true;
 last=updates;
 auto* registry=Read<void*>(mode,0x18);
 auto* movement=Slot<void*(*)(void*)>(mode,69)(mode);
 auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),attack.Player));
 if(!movement||!player||registry!=attack.Registry)throw std::runtime_error("Battle replay lost its space registry");
 unsigned ships[127]{},count=0,target=0,priority=0,transports=0,visible=0;
 const bool focus=Bothawui_Contact::Enabled()&&issued&&attack.VolleyHit;
 void* gunship=nullptr;
 unsigned escorts=0;
 static const bool trace_opponents=engine::development::Environment("EAW_FORK_TRANSPORT_OBSERVE")=="1";
 Transport_Opponents opponents;
 void* craft[127]{};
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* object=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!object||(Read<unsigned>(object,0x3a0)&2)||Read<void*>(object,0x2b0))continue;
  const int owner=Read<int>(object,0x58);
  const auto id=Read<unsigned>(object,0x50);
  if(owner==attack.Player){
   if(!leaf::Can_Move_Object_PU(movement,object))continue;
   if(!std::strcmp(Attack_Type_Name(object),"IMPERIAL_LANDING_CRAFT")){
    if(transports>=127)throw std::runtime_error("Too many landing craft to observe");
    craft[transports++]=object;continue;
   }
   if(count>=127)throw std::runtime_error("Too many ships for tactical order");
   Battle_Roster().Track(object);
   if(focus){
    const unsigned source=Read<unsigned>(object,0x54);
    if(source==64||source==66||source==70||source==72||source==74)++escorts;
   }
   ships[count++]=id;
  }else if(owner>=0&&leaf_f::Get_Flag_Is_One(player,owner)){
   const bool station=id==(Byss_Formation()?attack.ScoutAnchorId:attack.TargetId);
   if(!station&&!leaf::Can_Move_Object_PU(movement,object))continue;
   const bool hidden=leaf::Check_Mode_Grid_Points_PC(mode,attack.Player,object,0);
   if(trace_opponents)opponents.Contacts.push_back({object,station,hidden});
   if(hidden)continue;
   ++visible;
   if(focus&&Bothawui_Contact::Crusader(object)){
    if(gunship)throw std::runtime_error("Ambiguous live Crusader source");
    gunship=object;
   }
   const bool priority_contact=object==gunship&&crusader.Phase==Bothawui_Contact::Confirmed&&id==crusader.Target;
   const unsigned rank=priority_contact?5:station?(station_priority?4:2):!std::strcmp(Attack_Type_Name(object),"CORELLIAN_CORVETTE")?3:1;
   if(rank>priority||(rank==priority&&id==previous)){target=id;priority=rank;}
  }
 }
 // Preserve the opening station order and normal visibility test. Only a
 // confirmed player attack can change subsequent combat-ship priorities.
 if(gunship&&escorts&&crusader.Phase==Bothawui_Contact::Off&&previous==attack.TargetId&&
    std::find(ships,ships+count,attack.ActorId)!=ships+count)
  crusader.Begin(registry,gunship,escorts,updates);
 if(trace_opponents){
  opponent_sample=transports?updates:0;
  if(transports)opponents.Report(mode,registry,updates,count,craft,transports);
 }
 static const bool audit_loss=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_TRANSPORT_LOSS")=="1";
 if(Transport_Restore()&&count)throw std::runtime_error("Unexpected combat ship after transport-only load");
 if((Transport_Retreat_Enabled()||audit_loss)&&!issued&&!Transport_Restore())Battle_Roster().Track_Companies(craft,transports,attack.Player);
 if(Partial_Withdrawal_Enabled())transport_run.Observe(registry,craft,transports,attack.Player,attack.TargetId,updates);
 const bool saving=Transport_Checkpoint_Enabled()&&(!Transport_Restore()||Transport_Resave_Enabled());
 if(Byss_Formation())Formation_Positions(mode,"battle",updates);
 const bool request=(saving||Transport_Retreat_Enabled())&&transport_wait.Ready(craft,!count&&target?transports:0,updates);
 if(!target||!count){
  for(unsigned i=0;i<transports;++i){
   const auto* unit=craft[i];
   auto* type=Read<void*>(unit,0x298);
   const auto flags=Read<unsigned char>(unit,0x3a0);
   std::fprintf(stderr,"Fork transport sample: update=%u id=%u source=%u owner=%d hull=%.3f x=%.2f y=%.2f mode_flag=%u flags=%u target=%u\n",
      updates,Read<unsigned>(unit,0x50),Read<unsigned>(unit,0x54),attack.Player,Read<float>(unit,0x5c),
      Read<float>(unit,0x78),Read<float>(unit,0x7c),unsigned(leaf::Type_Mode_Flag_O(type,-1)),unsigned(flags),target);
  }
  // While only transports remain, the native victory scan can name a
  // passenger instead of the craft. Observe actual containment in this
  // update without assuming adjacent object IDs or retaining pointers.
  if(!count&&transports){
   if(auto* contact=target?collision::Find_Object_By_Id(registry,target):nullptr)
    std::fprintf(stderr,"Fork transport contact: update=%u id=%u type=%s x=%.2f y=%.2f hull=%.3f\n",
     updates,target,Attack_Type_Name(contact),Read<float>(contact,0x78),Read<float>(contact,0x7c),Read<float>(contact,0x5c));
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* child=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!child||(Read<unsigned>(child,0x3a0)&2))continue;
    auto* parent=Read<void*>(child,0x2b0);
    if(!parent||std::find(craft,craft+transports,parent)==craft+transports)continue;
    std::fprintf(stderr,"Fork transport passenger: update=%u id=%u source=%u parent=%u owner=%d type=%s hull=%.3f\n",
      updates,Read<unsigned>(child,0x50),Read<unsigned>(child,0x54),Read<unsigned>(parent,0x50),
      Read<int>(child,0x58),Attack_Type_Name(child),Read<float>(child,0x5c));
   }
  }
  std::fprintf(stderr,"Fork fleet waiting: update=%u ships=%u transports=%u targets=%u\n",
    updates,count,transports,visible);
  static const bool first_contact=engine::development::Environment("EAW_FORK_TRANSPORT_ONSET")=="1";
  // The ordinary wait can finish while every craft is still alive. In
  // loss mode wait for a real reduction in the observed deployment.
  const bool contact=!count&&transports&&target;
  const bool save_now=Resave_Mode()==TransportResave::Loss ? contact&&transports<loaded_craft_count :
      request||(first_contact&&contact&&!Transport_Restore());
  if(saving&&save_now){
   const auto best=std::max_element(craft,craft+transports,[](auto* a,auto* b){return Read<float>(a,0x5c)<Read<float>(b,0x5c);});
   checkpoint_craft=Read<unsigned>(*best,0x50);
   opponent_sample=0;
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork transport checkpoint requested: since=%u update=%u id=%u target=%u\n",
     transport_wait.Since,updates,checkpoint_craft,target);
  }else if(request&&!saving){
   std::fprintf(stderr,"Fork transport retreat requested: since=%u update=%u player=%d craft=%u target=%u\n",
     transport_wait.Since,updates,attack.Player,transports,target);
   opponent_sample=0;
   transport_wait.Requested=true;
   Retreat_State().Started=updates;
  }
  std::fflush(stderr);
  return true;
 }
 auto* enemy=collision::Find_Object_By_Id(registry,target);
 if(!enemy)return true;
 unsigned component=0;
 if(target==attack.TargetId){
  auto* list=Read<void*>(enemy,0x2d0);unsigned best=0;
  if(list&&(Read<int>(list,0x10)<0||Read<int>(list,0x10)>65536))throw std::runtime_error("Invalid station component count");
  for(int i=0;list&&i<Read<int>(list,0x10);++i){
   auto* point=Read<void**>(list,8)[i];
   if(!point||Read<float>(point,0x28)<=0)continue;
   auto* type=Read<void*>(point,0x20);if(!type||!Read<unsigned char>(type,0x4d))continue;
   const char* name=static_cast<const game_stl::String*>(type)->c_str();
   const unsigned score=std::strstr(name,"FIGHTER_BAY")?5:std::strstr(name,"SHIELD")?4:std::strstr(name,"_PRT")?3:2;
   if(attack.StationLeg)std::fprintf(stderr,"Fork station component: update=%u target=%u index=%d name=%s health=%.3f\n",
     updates,target,i,name,Read<float>(point,0x28));
   if(score>best){component=Read<unsigned>(type,0x20);best=score;}
  }
  station_priority=best>=4;
 }
 // Sample before dispatch as well as between orders. Identical hull
 // readings can hide shield regeneration or damage to components.
 fleet_trace.Sample(enemy,updates,count);
 // Observe the box-selected fleet without issuing any synthetic follow-up.
 if(Byss_Formation()||(target==previous&&part==component&&updates-issued<1800)){
  for(unsigned i=0;i<count;++i)
   if(auto* ship=collision::Find_Object_By_Id(registry,ships[i]))fleet_trace.Ship(ship,enemy,updates,-2);
  return true;
 }
 part=component;
 std::fprintf(stderr,"Fork target: id=%u name=%s hp=%g component=%u\n",target,Attack_Type_Name(enemy),Read<float>(enemy,0x5c),component);
 previous=target;issued=updates;
 std::fprintf(stderr,"Fork fleet order: player=%d target=%u ships=%u update=%u\n",attack.Player,target,count,updates);
 std::fflush(stderr);
 for(unsigned i=0;i<count;++i){
  AttackEventClass order;
  order.PlayerID=attack.Player;
  order.Target_ID=target;
  order.Target_Param=component;
  order.Target_Count=1;
  order.Target_List[0]=ships[i];
  fleet_trace.Pending=&order;
  fleet_trace.Accepted=-1;
  order.Execute();
  fleet_trace.Pending=nullptr;
  if(auto* ship=collision::Find_Object_By_Id(registry,ships[i]))
   fleet_trace.Ship(ship,enemy,updates,fleet_trace.Accepted);
 }
 return true;
}
void Track_Land_Sources(void* registry,int owner,const unsigned* ids,unsigned count){
 if(!registry||count!=2||ids[0]==ids[1])throw std::runtime_error("Invalid land source records");
 land_sources={registry,owner,{ids[0],ids[1]},count};
}
namespace {
struct Mission_Campaign {
 unsigned Target=26;
 const char* Name="UTAPAU";
 int Choice=2;
 void* Mode=nullptr;
 void* Registry=nullptr;
 void* Planet=nullptr;
 unsigned ReturnUpdate=0;

 void Trace(void* mode,const char* phase){
  auto* registry=Read<void*>(mode,0x18);
  auto* planet=registry?collision::Find_Object_By_Id(registry,Target):nullptr;
  auto* data=planet?Read<void*>(planet,0xb8):nullptr;
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  if(!data||!player||Read<int>(player,0x4c)!=6||std::strcmp(Attack_Type_Name(planet),Name))
   throw std::runtime_error("Missing mission campaign state");
  if(!Mode){Mode=mode;Registry=registry;Planet=planet;}
  if(mode!=Mode||registry!=Registry||planet!=Planet)throw std::runtime_error("Mission returned to a different campaign");
  std::fprintf(stderr,"Fork %s campaign: phase=%s frame=%u planet=%u owner=%d player=6 credits=%.2f completed=%d corruption=%d pending=%u,%u input=%u pause=%d\n",
    Target==26?"compound":"Bothawui",phase,Read<unsigned>(mode,0x10),Target,Read<int>(planet,0x58),Read<float>(player,0x70),
    leaf::Get_Dword_Entry_Or_Zero(player,Choice),Read<int>(data,0x2f4),unsigned(Read<unsigned char>(data,0x2e2)),
    unsigned(Read<unsigned char>(data,0x2e3)),unsigned(Current().Input_Enabled),*engine::modes::Manager_Field<int,0x2c>());
  std::fflush(stderr);
 }
};
Mission_Campaign utapau;
Mission_Campaign bothawui_campaign{6,"BOTHAWUI",0};
}
// A campaign reload creates a fresh registry. Sample live identities on
// both sides of the battle, including passengers and fighter children.
void Trace_Assault_Galaxy(void* mode,const char* phase){
 if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
  throw std::runtime_error("Byss assault requires a campaign");
 auto* registry=Read<void*>(mode,0x18);
 if(!registry)throw std::runtime_error("Missing Byss campaign registry");
 unsigned count=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
  auto* type=Read<void*>(unit,0x298);
  if(!type)continue;
  auto* parent=Read<void*>(unit,0x2b0);
  std::fprintf(stderr,"Fork assault member: phase=%s id=%u crc=%u owner=%d parent=%u\n",
    phase,Read<unsigned>(unit,0x50),Read<unsigned>(type,0x11c),Read<int>(unit,0x58),
    parent?Read<unsigned>(parent,0x50):0x3fffffu);
  ++count;
 }
 std::fprintf(stderr,"Fork assault registry: phase=%s frame=%u count=%u\n",phase,Read<unsigned>(mode,0x10),count);
}
void Probe_Tactical_Return(void* mode,const char* stage,unsigned updates,unsigned renders,unsigned planet_id,bool compound){
 auto& mission=planet_id==6?bothawui_campaign:utapau;
 const bool land=compound||Land_Contact_Enabled()||Kuat_Withdrawal_Enabled();
 // A passive tactical reader may reach the results screen without firing
 // a test volley. It must never enter the scripted attack or retreat path.
 static const bool outcome=(Restored_Hero()||Hero_Battle_Source()!=0x3fffff)&&
    engine::development::Environment("EAW_FORK_AURA_OUTCOME")=="1";
 const bool scout=!land&&Scout_Roundtrip();
 const bool finish=land||Battle_Finish_Enabled()||outcome||scout;
 auto& p=Retreat_State();
 const bool scout_withdraw=scout&&Scout_Withdrawal();
 const bool withdraw=land?Land_Retreat_Enabled():(transport_wait.Requested||scout_withdraw);
 if(finish){
  if(!land&&!outcome&&!scout&&!Attack_State().VolleyHit&&!Station_Order_Accepted(Attack_State())&&!Transport_Restore())return;
  if(scout_withdraw&&!p.Started){
   if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data()||
      Read<unsigned>(mode,0x10)<360||!Current().Input_Enabled||engine::ui::Input_Disable_Count()||
      engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
   const auto& c=Campaign_Cohort_State();
   if(!c.Captured||c.Count!=1||c.Rows[0].Owner!=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>()))
    throw std::runtime_error("Missing scout retreat owner");
   p.Started=updates;
  }
  if(withdraw&&!p.Started)return;
  // The scripted mission can resume the suspended galaxy without a results dialog.
  if(compound&&*static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()&&!mission.ReturnUpdate){
   mission.ReturnUpdate=updates;
   mission.Trace(mode,"return");
  }
  if(compound&&mission.ReturnUpdate&&!p.Phase&&!engine::ui::Dialog_Activity().Battle_End){
   if(updates<mission.ReturnUpdate+12||!Current().Input_Enabled||*engine::modes::Manager_Field<int,0x2c>())return;
   std::fprintf(stderr,"Fork compound direct return: update=%u\n",updates);
   p.Phase=6;
  }
  if(!withdraw&&!p.Phase){
   if(!engine::ui::Dialog_Activity().Battle_End)return;
   if(scout&&(engine::ui::Battle_End().Forced||
      mode!=Campaign_Cohort_State().Mode||!Campaign_Cohort_State().AfterFinish||
      engine::ui::Battle_End().Mode!=*engine::modes::Manager_Field<int,0x18>()))
    throw std::runtime_error("Unexpected scout result context");
   opponent_sample=0;
   if(engine::ui::Battle_End().Results)throw std::runtime_error("Unexpected auto-resolve result");
   if(engine::ui::Peek_Command_Bar())engine::ui::Named_Callback_1403477e0(nullptr);
   fleet_trace={};
   p.Phase=3;
  }
  if(p.Phase==10){
   if(outcome){
    if(std::strcmp(stage,"UpdateReturned"))return;
    if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
     throw std::runtime_error("Lost campaign after battle results");
    auto* registry=Read<void*>(mode,0x18);
    auto* bar=engine::ui::Peek_Command_Bar();
    const auto frame=Read<unsigned>(mode,0x10);
    if(updates>p.Update+600)throw std::runtime_error("Campaign controls did not settle");
    if(frame<p.Frame+15||!bar||Read<void*>(bar,0x2150)!=p.Planet||!Current().Input_Enabled||
       *engine::modes::Manager_Field<int,0x2c>()||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())||
       Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1)return;
    Trace_Aura_Campaign(mode,"settled");
    engine::graphics::Request_Development_Stage_Capture();
    std::fprintf(stderr,"Fork aura outcome complete: frame=%u baseline=%u selected=%u input=1 pause=0 pending=0,0 update=%u\n",
        frame,p.Frame,Read<unsigned>(p.Planet,0x50),updates);
    std::fflush(stderr);p.Phase=14;
    if(engine::development::Environment("EAW_FORK_POSTBATTLE_SAVE")=="1"&&
       engine::development::Environment("EAW_FORK_GUNSHIP_BATTLE")!="1")
     Begin_Postbattle_Save(&planet_id,1);
    return;
   }
   if(Byss_Assault()){
    if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
     throw std::runtime_error("Byss return lost the campaign");
    auto* registry=Read<void*>(mode,0x18);
    const unsigned frame=Read<unsigned>(mode,0x10);
    if(!p.LastTrace||updates>=p.LastTrace+120){
     p.LastTrace=updates;
     auto* bar=engine::ui::Peek_Command_Bar();
     const bool selected=bar&&Read<void*>(bar,0x2150)==p.Planet;
     std::fprintf(stderr,"Fork assault return: frame=%u input=%u selected=%u pause=%d space=%d ground=%d state=%d dialogs=%llu update=%u\n",
       frame,unsigned(Current().Input_Enabled),unsigned(selected),*engine::modes::Manager_Field<int,0x2c>(),
       Read<int>(registry,0x478),Read<int>(registry,0x490),Read<int>(registry,0x618),
       static_cast<unsigned long long>(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()),updates);
     engine::graphics::Request_Development_Stage_Capture();
    }
    static bool sampled=false;
    if(!sampled&&frame>=p.Frame+15){
     sampled=true;
     Trace_Assault_Galaxy(mode,"cleanup");
    }
    if(updates>p.Update+1200)throw std::runtime_error("Byss campaign did not resume after results");
    if(!std::strcmp(stage,"RenderReturned"))Probe_Assault_Defense(updates,renders);
    if(Read<int>(registry,0x490)||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
   }
   if(Kuat_Withdrawal_Enabled()&&!std::strcmp(stage,"UpdateReturned")){
    if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
     throw std::runtime_error("Kuat return lost the galactic mode");
    auto* registry=Read<void*>(mode,0x18);
    if(registry!=land_sources.Registry)throw std::runtime_error("Kuat campaign changed registry");
    const unsigned frame=Read<unsigned>(mode,0x10);
    const int pause=*engine::modes::Manager_Field<int,0x2c>();
    auto* bar=engine::ui::Peek_Command_Bar();
    const bool selected=bar&&Read<void*>(bar,0x2150)==p.Planet;
    const int space=Read<int>(registry,0x478),ground=Read<int>(registry,0x490);
    auto* head=space?leaf::Get_Item_470_If_Count_Positive_Entry(registry):nullptr;
    const unsigned planet=head?Read<unsigned>(head,0):0x3fffff;
    static bool interactive=false;
    if(!interactive&&frame>=p.Frame+30&&!pause&&selected&&Current().Input_Enabled&&!space&&!ground){
     interactive=true;
     land_sources.Trace(registry,"interactive");
     std::fprintf(stderr,"Fork kuat interactive: frame=%u selected=%u input=1 paused=0 update=%u\n",
        frame,Read<unsigned>(p.Planet,0x50),updates);
     std::fflush(stderr);
    }
    if(updates>=p.Update+200&&updates>=p.LastTrace+120){
     p.LastTrace=updates;
     std::fprintf(stderr,"Fork kuat return: frame=%u input=%u selected=%u pause=%d space=%d planet=%u land=%d state=%d dialogs=%llu update=%u\n",
       frame,unsigned(Current().Input_Enabled),unsigned(selected),pause,space,planet,ground,Read<int>(registry,0x618),
       static_cast<unsigned long long>(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()),updates);
     std::fflush(stderr);
     engine::graphics::Request_Development_Stage_Capture();
    }
    if(updates>p.Update+900)throw std::runtime_error("Kuat return did not settle");
    if(interactive&&head&&Post_Invasion_Decision(registry,planet,land_sources.Player,updates)){
     land_sources.Trace(registry,"campaign");
     std::fprintf(stderr,"Fork kuat followup: origin=%u planet=%u frame=%u update=%u\n",planet_id,planet,frame,updates);
     std::fflush(stderr);p.Phase=14;
     return;
    }
   }
   if(updates>=p.Update+200&&!std::strcmp(stage,"UpdateReturned")){
    auto* registry=Read<void*>(mode,0x18);
    auto* bar=engine::ui::Peek_Command_Bar();
    if(*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
     throw std::runtime_error("New battle started before campaign confirmation");
    if(!bar||Read<void*>(bar,0x2150)!=p.Planet||!Current().Input_Enabled||*engine::modes::Manager_Field<int,0x2c>()||
       engine::ui::Dialog_Activity().Battle_End||engine::ui::Dialog_Activity().Battle_Load||
       Read<unsigned>(mode,0x10)<p.Frame+180||Read<int>(registry,0x478)!=0||(land&&Read<int>(registry,0x490)!=0)||Read<int>(registry,0x618)!=-1)return;
    if(scout){
     const auto& c=Campaign_Cohort_State();
     if(!c.Captured||!c.BeforeFinish||!c.AfterFinish||mode!=c.Mode||registry!=c.Registry||
        !c.Count||c.Count>126||p.Event!=scout_withdraw||p.NativeCompleted!=scout_withdraw||
        Read<int>(registry,0x490))
      throw std::runtime_error("Missing native scout campaign cleanup");
     auto* planet=collision::Find_Object_By_Id(registry,planet_id);
     if(!planet||Read<unsigned char>(planet,0x335)==0xff||(Read<unsigned>(planet,0x3a0)&6))
      throw std::runtime_error("Scout battle lost its destination");
     unsigned ids[127]{},absent=0;
     for(unsigned i=0;i<c.Count;++i){
      const auto& row=c.Rows[i];
      ids[i]=row.Id;
      auto* object=collision::Find_Object_By_Id(registry,row.Id);
      if(!object){++absent;continue;}
      auto* type=Read<void*>(object,0x298);
      if(object!=row.Object||!type||Read<unsigned>(type,0x11c)!=row.Type||
         Read<int>(object,0x58)!=row.Owner||(Read<unsigned>(object,0x3a0)&6))
       throw std::runtime_error("Scout cohort changed identity or is pending removal");
     }
     ids[c.Count]=planet_id;
     Trace_Campaign_Cohort("settled",registry);
     Begin_Postbattle_Save(ids,c.Count+1);
     p.Phase=14;
     std::fprintf(stderr,"Fork scout return: planet=%u elapsed=%u count=%u absent=%u update=%u\n",
       planet_id,Read<unsigned>(mode,0x10)-p.Frame,c.Count,absent,updates);
     std::fflush(stderr);
     return;
    }
    if(transport_wait.Requested&&!p.Interrupted&&!Battle_Roster().Evacuated(registry,Attack_State().Player,planet_id,updates)){
     if(updates-p.Update>2400)throw std::runtime_error("Transport evacuation did not reach orbit");
     return;
    }
    if(compound){
     mission.Trace(mode,"interactive");
     std::fprintf(stderr,"Fork compound end: planet=%u elapsed=%u updates=%u selected=%u\n",
       planet_id,Read<unsigned>(mode,0x10)-p.Frame,updates,Read<unsigned>(p.Planet,0x50));
     std::fflush(stderr);p.Phase=14;
     if(engine::development::Environment("EAW_FORK_POSTBATTLE_SAVE")=="1")
      Begin_Postbattle_Save(&planet_id,1);
     return;
    }
    if(land){
     if(registry!=land_sources.Registry)throw std::runtime_error("Land battle returned to another campaign");
     auto* origin=collision::Find_Object_By_Id(registry,planet_id);
     if(!origin)throw std::runtime_error("Land battle lost the invaded planet");
     land_sources.Trace(registry,"campaign");
     std::fprintf(stderr,"Fork land campaign: planet=%u owner=%d player=%d mode=GalacticMode input=1 paused=0 update=%u\n",
       planet_id,Read<int>(origin,0x58),land_sources.Player,updates);
    }
    if(Byss_Assault())Trace_Assault_Galaxy(mode,"returned");
    std::fprintf(stderr,"Fork return verified: planet=%u elapsed=%u updates=%u survivors=%u\n",Read<unsigned>(p.Planet,0x50),Read<unsigned>(mode,0x10)-p.Frame,updates,Battle_Roster().Survivors(registry,land?land_sources.Player:Attack_State().Player,planet_id));
    if(Transport_Checkpoint_Enabled()&&(!Transport_Restore()||Transport_Resave_Enabled()))
     std::fprintf(stderr,"Fork transport checkpoint finished: natural_result=1\n");
    std::fflush(stderr);p.Phase=14;
    const bool yavin_save=land&&engine::development::Background()&&
        engine::development::Environment("EAW_FORK_YAVIN_LAND_RETREAT")=="1"&&
        engine::development::Environment("EAW_FORK_YAVIN_RETURN_SAVE")=="1";
    if(yavin_save&&(planet_id!=22||land_sources.Player!=1||land_sources.Count!=Land_Sources::InfantryCount))
     throw std::runtime_error("Incomplete Yavin deployment before return save");
    if(yavin_save||engine::development::Environment("EAW_FORK_POSTBATTLE_SAVE")=="1"){
     if(land){
      // Preserve absent IDs too. The planet itself records the occupation.
      unsigned ids[Land_Sources::RaidCount+1]{};
      if(land_sources.Count!=(Kuat_Combined()?Land_Sources::RaidCount:land_sources.Expected()))throw std::runtime_error("Incomplete land deployment before campaign save");
      std::copy_n(land_sources.Ids,land_sources.Count,ids);
      ids[land_sources.Count]=planet_id;
      Begin_Postbattle_Save(ids,land_sources.Count+1);
     }else if(Byss_Assault()){
      // Track both the lost ships and the surviving transport. Keep the
      // destination last for the normal post-load planet click.
      constexpr unsigned ids[]{7,17,137,138,296,298,787,41202,84230,84231,84232,84233,84234,84235,
                               84248,84249,84250,84251,84323,84324,84325,84326,831,832,833,295,24};
      Begin_Postbattle_Save(ids,static_cast<unsigned>(std::size(ids)));
     }else Begin_Postbattle_Save(Battle_Roster().ids,Battle_Roster().count);
    }
   }
   return;
  }
  if(p.Phase==14){
   static const bool droids=engine::development::Environment("EAW_FORK_DROID_LANDING")=="1";
   if(outcome&&droids&&!std::strcmp(stage,"RenderReturned"))Probe_Droid_Return(updates,renders,true);
   return;
  }
 }else{
  if(!Retreat_Enabled())return;
  if(Restoring_Byss_Battle()){
   // The siege starts from the enemy station. ForkAura follows the single
   // deployed hero through the new player's order before requesting retreat.
   const bool hero=Restored_Hero();
   if(hero&&Arrived_Space_Unit()==0x3fffff)return;
   if(!p.Started){
    auto& attack=Attack_State();
    const auto& cohort=Campaign_Cohort_State();
    if(planet_id!=7||!cohort.Captured||cohort.Count!=(hero?1u:8u)||
       *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data())
     throw std::runtime_error("Byss withdrawal requires the restored battle and campaign fleet");
    attack.Player=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
    attack.Registry=Read<void*>(mode,0x18);
    if(attack.Player!=0||!attack.Registry)throw std::runtime_error("Missing restored Rebel player or registry");
    if(hero){
     auto* unit=collision::Find_Object_By_Id(attack.Registry,Arrived_Space_Unit());
     if(!unit||Read<unsigned>(unit,0x54)!=cohort.Rows[0].Id||Read<int>(unit,0x58)!=attack.Player)
      throw std::runtime_error("Restored ship unavailable for withdrawal");
    }
   }
  }else if(Patrol_Sortie()){
   if(Arrived_Space_Unit()==0x3fffff||(Byss_Attack()&&!Attack_State().VolleyHit))return;
   if(!p.Started){
    auto& attack=Attack_State();
    attack.Player=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
    attack.Registry=Read<void*>(mode,0x18);
    if(Byss_Formation()){
     // Wait for the original defender to leave play. A reinforcement with
     // the same type, or a momentary loss of visibility, is not a kill.
     if(std::strcmp(stage,"UpdateReturned"))return;
     auto* target=collision::Find_Object_By_Id(attack.Registry,attack.TargetId);
     if(target){
      if(target!=attack.Target||Read<unsigned>(target,0x54)!=138||Read<int>(target,0x58)!=1||
         std::strcmp(Attack_Type_Name(target),"TARTAN_PATROL_CRUISER"))
       throw std::runtime_error("Formation did not engage the original Byss cruiser");
      if(!(Read<unsigned>(target,0x3a0)&2)){
       static unsigned next=0;
       if(updates>=next){
        next=updates+60;
        Formation_Positions(mode,"battle",updates);
        std::fprintf(stderr,"Fork formation target: id=%u source=138 hull=%.3f update=%u\n",
          attack.TargetId,Read<float>(target,0x5c),updates);
       }
       return;
      }
     }
     std::fprintf(stderr,"Fork formation target gone: id=%u registered=%u update=%u\n",
         attack.TargetId,unsigned(target!=nullptr),updates);
     engine::graphics::Request_Development_Stage_Capture();
    }
    if(attack.Player!=0||!collision::Find_Object_By_Id(attack.Registry,Arrived_Space_Unit()))
     throw std::runtime_error("Lost Rebel ship after tactical orders");
   }
  }else if(!Attack_State().DamageSeen)return;
  if(!Observe_Sustained_Battle(mode,stage,updates,renders))return;
 }
 if(p.Phase==10){
  static const bool travel=engine::development::Environment("EAW_FORK_RETREAT_COHORT_TRAVEL")=="1";
  if(travel&&Campaign_Cohort_Enabled()){
   const auto& c=Campaign_Cohort_State();auto* registry=Read<void*>(mode,0x18);if(mode!=c.Mode||registry!=c.Registry||!c.BeforeFinish||!c.AfterFinish)throw std::runtime_error("Retreat survivor travel lacks actual campaign cleanup context");
   unsigned alive[128]{},dead[128]{},alive_count=0,dead_count=0;
   for(unsigned i=0;i<c.Count;++i){const auto& row=c.Rows[i];auto* object=collision::Find_Object_By_Id(registry,row.Id);auto* type=object?Read<void*>(object,0x298):nullptr;
    if(object&&!(Read<unsigned char>(object,0x3a0)&2)){if(object!=row.Object||!type||Read<unsigned>(type,0x11c)!=row.Type||Read<int>(object,0x58)!=row.Owner)throw std::runtime_error("Retreat survivor identity/type/ownership changed");alive[alive_count++]=row.Id;}
    else {if(!(row.PendingDeath&&row.NativeRemoved)&&!(row.SquadronRemoved&&!object))throw std::runtime_error("Retreat missing original ship lacks native casualty evidence");dead[dead_count++]=row.Id;}
   }
   Probe_Fork_Retreat_Campaign_Travel(mode,stage,updates,renders,alive,alive_count,dead,dead_count);
  }
  return;
 }
 if(!p.Started)p.Started=updates;if(updates-p.Started>((finish||Patrol_Sortie()||Restoring_Byss_Battle())?3200u:900u))throw std::runtime_error("Timed out returning to an interactive campaign");
 if(std::strcmp(stage,"RenderReturned"))return;
 auto* bar=engine::ui::Peek_Command_Bar();if(!bar)return;
 const auto* table=*static_cast<void***>(mode);const bool space=table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data();
 if(p.Phase>=4&&updates>=p.UiTrace+60){p.UiTrace=updates;
  std::fprintf(stderr,"Fork retreat results state trace: phase=%u space=%u galactic=%u battle_end=%u battle_load=%u pause=%d input=%u dialogs=%llu point=%d,%d update=%u read_only=1 no_success=1\n",p.Phase,unsigned(space),unsigned(table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()),unsigned(engine::ui::Dialog_Activity().Battle_End),unsigned(engine::ui::Dialog_Activity().Battle_Load),*engine::modes::Manager_Field<int,0x2c>(),unsigned(Current().Input_Enabled),static_cast<unsigned long long>(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()),int(static_cast<short>(LOWORD(p.Point))),int(static_cast<short>(HIWORD(p.Point))),updates);std::fflush(stderr);
 }
 auto hover=[&](float x,float y){RECT c{};GetClientRect(Current().Window,&c);if(!std::isfinite(x)||!std::isfinite(y)||x<1||y<1||x>=c.right-1||y>=c.bottom-1)throw std::runtime_error("Retreat UI center outside actual client");p.Point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));SendMessageA(Current().Window,WM_MOUSEMOVE,0,p.Point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p.Point));p.Render=renders;p.Update=updates;p.Tick=GetTickCount();};
 auto waited=[&](){return renders>p.Render+2&&updates>p.Update&&GetTickCount()-p.Tick>=75;};
 auto press=[&](){SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,p.Point);p.Render=renders;p.Update=updates;p.Tick=GetTickCount();};
 const char* theater=land?"land":"space";
 if(p.Phase==0){
  if(Modifiers()||(!space&&!(withdraw&&table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data())))return;
  // The widget can be pickable during the opening retreat cooldown.
  // On Yavin the group can be moving well before the retreat cooldown
  // expires. Use the same read-only status query as the land command bar.
  static const bool yavin=engine::development::Background()&&
      engine::development::Environment("EAW_FORK_YAVIN_LAND_RETREAT")=="1";
  if((yavin&&land&&withdraw)||scout_withdraw){
   auto* coordinator=Read<void*>(mode,0x30);
   if(!coordinator)throw std::runtime_error("Missing tactical retreat coordinator");
   const bool allowed=Read<unsigned char>(bar,0x20b0)!=0;
   const int owner=scout_withdraw?Campaign_Cohort_State().Rows[0].Owner:land_sources.Player;
   const auto status=Slot<unsigned(*)(void*,int)>(coordinator,9)(coordinator,owner);
   static unsigned previous=~0u,next_trace=0;
   static bool previous_allowed=false;
   if(status!=previous||allowed!=previous_allowed||updates>=next_trace){
    std::fprintf(stderr,"Fork %s withdrawal eligibility: frame=%u allowed=%u status=%u delay=%d state=%d owner=%d disabled=%u update=%u\n",scout_withdraw?"scout":"Yavin",
        Read<unsigned>(mode,0x10),unsigned(allowed),status,Read<int>(coordinator,0x28),Read<int>(coordinator,0x18),
        Read<int>(coordinator,0x1c),unsigned(Read<unsigned char>(coordinator,0x7e)),updates);
    std::fflush(stderr);previous=status;previous_allowed=allowed;next_trace=updates+150;
   }
   if(!allowed||status)return;
   if(scout_withdraw&&(Read<int>(coordinator,0x28)>0||Read<int>(coordinator,0x18)!=0||
      Read<int>(coordinator,0x1c)!=-1||Read<unsigned char>(coordinator,0x7e)))return;
  }
  // Request_Retreat_YB also requires the command bar's current permission.
  if(Patrol_Sortie()||Restoring_Byss_Battle()){
   const bool allowed=Read<unsigned char>(bar,0x20b0)!=0;
   static unsigned next_trace=0;
   if(allowed||updates>=next_trace){
    std::fprintf(stderr,"Fork sortie retreat eligibility: frame=%u allowed=%u update=%u\n",
      Read<unsigned>(mode,0x10),unsigned(allowed),updates);
    std::fflush(stderr);next_trace=updates+150;
   }
   if(!allowed)return;
  }
  auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xe8));if(!widget)return;
  if(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))||(Read<unsigned>(widget,0xc0)&0x10))return;
  auto* bounds=Slot<void*(*)(void*)>(widget,76)(widget);if(!bounds)return;float world[3]{Read<float>(bounds,8),Read<float>(bounds,12),Read<float>(bounds,16)},x=0,y=0;RECT c{};GetClientRect(Current().Window,&c);
  if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr))return;float pixel[2]{float(static_cast<short>(x*c.right)),float(static_cast<short>(y*c.bottom))};void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  std::fprintf(stderr,"Fork %s retreat widget: actual_hit=%u pixel=%.1f,%.1f update=%u\n",theater,unsigned(hit==widget),double(pixel[0]),double(pixel[1]),updates);std::fflush(stderr);if(hit!=widget)return;
  if(withdraw)engine::graphics::Request_Development_Stage_Capture();
  hover(pixel[0],pixel[1]);p.Phase=1;return;
 }
 if(p.Phase==1&&waited()){p.Phase=2;press();std::fprintf(stderr,"Fork %s retreat input down: update=%u native_picker=1\n",theater,updates);std::fflush(stderr);return;}
 if(p.Phase==2&&waited()){p.Phase=3;SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);std::fprintf(stderr,"Fork %s retreat input released: update=%u mouse_only=1\n",theater,updates);std::fflush(stderr);return;}
 if(p.Phase==12&&waited()){press();p.Phase=13;return;}
 if(p.Phase==13&&waited()){SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);p.Phase=3;std::fprintf(stderr,"Fork %s retreat confirmation released: update=%u mouse_only=1\n",theater,updates);std::fflush(stderr);return;}
 if(p.Phase==3){
  // A late request can be accepted and then cancelled during the countdown.
  // Observe the same coordinator before any results dialog or mode teardown.
  if(Kuat_Combined()&&p.Event&&!p.NativeCompleted&&!p.Interrupted&&
     table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()&&
     p.Coordinator&&Read<const void*>(mode,0x30)==p.Coordinator){
   // The retreat vector can contain both team actors and individual members.
   // Compare addresses with the live registry before inspecting their type.
   static int previous=-1;
   const int count=Read<int>(p.Coordinator,0x40);
   if(count!=previous){
    previous=count;
    auto** items=Read<void**>(p.Coordinator,0x38);
    if(count<0||count>128||(count&&!items))throw std::runtime_error("Unexpected raid retreat list");
    auto* registry=Read<void*>(mode,0x18);
    int soldiers=0,teams=0;
    for(int i=0,n=Read<int>(registry,0x68);count&&i<n;++i){
     auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
     if(!unit||std::find(items,items+count,unit)==items+count||Read<int>(unit,0x58)!=land_sources.Player)continue;
     const char* type=Attack_Type_Name(unit);
     soldiers+=!std::strcmp(type,"SQUAD_REBEL_TROOPER");
     teams+=!std::strcmp(type,"REBEL_TROOPER_TEAM");
    }
    std::fprintf(stderr,"Fork kuat retreat roster: frame=%u total=%d teams=%d soldiers=%d\n",
       Read<unsigned>(mode,0x10),count,teams,soldiers);
    std::fflush(stderr);
   }
  }
  if(Kuat_Combined()&&withdraw&&p.Event&&!p.NativeCompleted&&!p.Interrupted&&
     table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()&&
     !engine::ui::Dialog_Activity().Battle_End&&p.Coordinator&&Read<const void*>(mode,0x30)==p.Coordinator&&
     Read<int>(p.Coordinator,0x18)==0&&Read<int>(p.Coordinator,0x1c)==-1){
   p.Interrupted=true;
   std::fprintf(stderr,"Fork kuat retreat interrupted: frame=%u state=0 owner=-1 coordinator_match=1 update=%u\n",
     Read<unsigned>(mode,0x10),updates);
   std::fflush(stderr);
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(space&&transport_wait.Requested&&Tracking_Retreat_Losses()&&
     p.Event&&!p.NativeCompleted&&!p.Interrupted&&!engine::ui::Dialog_Activity().Battle_End&&
     p.Coordinator&&Read<const void*>(mode,0x30)==p.Coordinator&&Read<void*>(mode,0x18)==Attack_State().Registry&&
     Read<int>(p.Coordinator,0x18)==0&&Read<int>(p.Coordinator,0x1c)==-1){
   p.Interrupted=true;
   std::fprintf(stderr,"Fork transport retreat interrupted: player=%d update=%u owner=-1 state=0 coordinator_match=1 battle_end=0\n",
     Attack_State().Player,updates);
   std::fflush(stderr);
   engine::graphics::Request_Development_Stage_Capture();
  }
  if((space||(withdraw&&table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()))&&p.Event&&updates>=p.LastTrace+60){p.LastTrace=updates;auto* coordinator=Read<void*>(mode,0x30);if(coordinator){std::fprintf(stderr,"Fork %s retreat progress: native_owner=%d state=%d update=%u read_only=1\n",theater,Read<int>(coordinator,0x1c),Read<int>(coordinator,0x18),updates);std::fflush(stderr);}}
  if((!finish||withdraw)&&engine::ui::Retreat_Dialog().Active){
   auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Retreat_Dialog().Dialog));if(!dialog||dialog->Fade!=1.f||!dialog->Enabled||dialog->Closed)return;
   game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_RETREAT",11);auto* button=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);if(!button||!button->Active||!button->Enabled||!button->Text.Size)return;
   RECT c{};GetClientRect(Current().Window,&c);hover((dialog->X+button->Geometry[0]+button->Geometry[2]*.5f)*c.right,(dialog->Y+button->Geometry[1]+button->Geometry[3]*.5f)*c.bottom);p.Phase=12;if(withdraw)engine::graphics::Request_Development_Stage_Capture();std::fprintf(stderr,"Fork %s retreat confirmation ready: dialog=%d update=%u\n",theater,dialog->Id,updates);std::fflush(stderr);return;
  }
  if(!engine::ui::Dialog_Activity().Battle_End)return;
  if(withdraw){
   if(!p.Event||p.NativeCompleted==p.Interrupted)throw std::runtime_error("Battle result without a unique retreat outcome");
   if(engine::ui::Battle_End().Results)throw std::runtime_error("Unexpected auto-resolve result");
   if(!p.UiTrace){engine::ui::Named_Callback_1403477e0(nullptr);p.UiTrace=updates;}
  }
  auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,engine::ui::Battle_End().Dialog));if(!dialog||dialog->Fade!=1.f||!dialog->Enabled||dialog->Closed)return;
  game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_CONTINUE_BUTTON",19);auto* button=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,dialog->Id,reinterpret_cast<const std::string*>(&name)));game_stl::Tidy(&name);if(!button||!button->Active||!button->Enabled||!button->Text.Size)return;
  RECT c{};GetClientRect(Current().Window,&c);hover((dialog->X+button->Geometry[0]+button->Geometry[2]*.5f)*c.right,(dialog->Y+button->Geometry[1]+button->Geometry[3]*.5f)*c.bottom);p.Phase=4;if(finish){engine::graphics::Request_Development_Stage_Capture();std::fprintf(stderr,"Fork battle result ready: update=%u\n",updates);}else std::fprintf(stderr,"Fork space retreat result ready: event_accepted=%u update=%u\n",unsigned(p.Event),updates);std::fflush(stderr);return;
 }
 if(p.Phase==4&&waited()){press();p.Phase=5;return;}
 if(p.Phase==5&&waited()){SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);p.Phase=6;std::fprintf(stderr,finish?"Fork battle continue released: update=%u\n":"Fork space retreat continue released: update=%u\n",updates);std::fflush(stderr);return;}
 if(p.Phase<6||space||(land&&table==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()))return;
 if(table!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())throw std::runtime_error("Retreat returned to unexpected native mode");
 if(engine::ui::Dialog_Activity().Battle_End||engine::ui::Dialog_Activity().Battle_Load||*engine::modes::Manager_Field<int,0x2c>()||!Current().Input_Enabled)return;
 if(p.Phase==6){Trace_Campaign_Cohort("return_ready",Read<void*>(mode,0x18));p.Frame=Read<unsigned>(mode,0x10);RECT c{};GetClientRect(Current().Window,&c);hover(c.right*.5f,c.bottom*.35f);p.Phase=7;engine::graphics::Request_Development_Stage_Capture();return;}
 if(p.Phase==7){
  const bool trace_pick=updates>=p.PickTrace+60;if(trace_pick){p.PickTrace=updates;std::fprintf(stderr,"Fork retreat campaign selection guards: frame=%u baseline=%u bar_state=%d busy=%u,%u,%u records=%d update=%u read_only=1 no_success=1\n",Read<unsigned>(mode,0x10),p.Frame,Read<int>(bar,0x211c),unsigned(Read<void*>(bar,0x28e0)!=nullptr),unsigned(Read<void*>(bar,0x2908)!=nullptr),unsigned(Read<void*>(bar,0x2930)!=nullptr),Read<int>(bar,0xde8),updates);std::fflush(stderr);}
  if(trace_pick){auto* camera=engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>();if(camera)std::fprintf(stderr,"Fork retreat galaxy camera trace: mode=%u start=%.3f,%.3f,%.3f target=%.3f,%.3f,%.3f camera_matches=%u update=%u read_only=1 no_success=1\n",camera->Mode,double(camera->Start[0]),double(camera->Start[1]),double(camera->Start[2]),double(camera->Target[0]),double(camera->Target[1]),double(camera->Target[2]),unsigned(camera->Camera==Read<void*>(mode,0x90)),updates);std::fflush(stderr);if(Read<unsigned>(mode,0x10)>=p.Frame+30)engine::graphics::Request_Development_Stage_Capture();}
  if(Read<unsigned>(mode,0x10)<p.Frame+3||Read<int>(bar,0x211c)!=1||Read<void*>(bar,0x28e0)||Read<void*>(bar,0x2908)||Read<void*>(bar,0x2930))return;
  const int count=Read<int>(bar,0xde8);if(count<0||count>4096)throw std::runtime_error("Invalid returned campaign planet count");auto* records=Read<char*>(bar,0xde0);RECT c{};GetClientRect(Current().Window,&c);
  unsigned eligible=0,projected=0,inside=0;
  for(int i=0;i<count;++i){
   auto* planet=Read<void*>(records,i*0x188);if(!planet||planet==Read<void*>(bar,0x2150))continue;auto* data=Read<unsigned char*>(planet,0xb8);if(!data||!data[0x2c9])continue;++eligible;
   float x=0,y=0;const bool on_screen=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(planet)+0x78,&x,&y,nullptr);
   if(trace_pick&&eligible<=4)std::fprintf(stderr,"Fork retreat galaxy projection trace: planet=%u world=%.3f,%.3f,%.3f normalized=%.3f,%.3f on_screen=%u update=%u read_only=1 no_success=1\n",Read<unsigned>(planet,0x50),double(Read<float>(planet,0x78)),double(Read<float>(planet,0x7c)),double(Read<float>(planet,0x80)),double(x),double(y),unsigned(on_screen),updates);
   if(!p.PanPlanet&&std::isfinite(x)&&std::isfinite(y))p.PanPlanet=planet;
   if(!on_screen||!std::isfinite(x)||!std::isfinite(y))continue;++projected;
   float pixel[2]{float(static_cast<int>(x*c.right)),float(static_cast<int>(y*c.bottom))};if(pixel[0]<2||pixel[1]<2||pixel[0]>=c.right-2||pixel[1]>=c.bottom*.7f)continue;++inside;
   void* token=nullptr;auto* picked=leaf::Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),pixel,&token);
   if(trace_pick&&inside<=4)std::fprintf(stderr,"Fork retreat campaign pick trace: planet=%u pixel=%.1f,%.1f same_pick=%u update=%u read_only=1 no_success=1\n",Read<unsigned>(planet,0x50),double(pixel[0]),double(pixel[1]),unsigned(picked==planet),updates);
   if(picked!=planet)continue;
   if(p.Navigation.Held){Pan_Attack_Camera(p.Navigation,0);p.PanStopped=updates;return;}
   if(p.PanStopped&&updates<p.PanStopped+3)return;
   p.Planet=planet;hover(pixel[0],pixel[1]);p.Phase=8;return;
  }
  if(trace_pick){std::fprintf(stderr,"Fork retreat campaign candidates trace: eligible=%u projected=%u inside=%u update=%u read_only=1 no_success=1\n",eligible,projected,inside,updates);std::fflush(stderr);}
  if(p.PanPlanet){
   if(collision::Find_Object_By_Id(Read<void*>(mode,0x18),Read<unsigned>(p.PanPlanet,0x50))!=p.PanPlanet)throw std::runtime_error("Returned galaxy navigation lost its registered planet");
   float x=0,y=0;leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(p.PanPlanet)+0x78,&x,&y,nullptr);
   if(std::isfinite(x)&&std::isfinite(y)){
    if(!p.Navigation.Started){p.Navigation.Started=updates;std::fprintf(stderr,"Fork retreat galaxy navigation started: planet=%u native_arrow_bindings=1 ordinary_updates=1 update=%u\n",Read<unsigned>(p.PanPlanet,0x50),updates);std::fflush(stderr);}
    const float pixel[2]{x*c.right,y*c.bottom};Pan_Attack_Camera(p.Navigation,Scout_Pan_Key(p.Navigation,pixel,c,updates));
   }
  }
  return;
 }
 if(p.Phase==8&&waited()){press();p.Phase=9;return;}
 if(p.Phase==9&&waited()){SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);p.Phase=11;p.Update=updates;return;}
 if(p.Phase==11&&updates>p.Update+2){if((!finish&&(!p.Event||!p.NativeCompleted))||Read<void*>(bar,0x2150)!=p.Planet)throw std::runtime_error("Retreat return lacks native completion/cleanup or persistent real planet selection");Trace_Campaign_Cohort("return_click",Read<void*>(mode,0x18));p.Phase=10;if(finish)std::fprintf(stderr,"Fork postbattle planet selected: id=%u update=%u\n",Read<unsigned>(p.Planet,0x50),updates);else std::fprintf(stderr,"Fork space retreat complete: event_accepted=1 native_completed=1 result_continue=1 native_mode=GalacticMode pause=0 advanced_frames=3 planet_click=1 update=%u\n",updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
}
namespace {
void Probe_Attack_Body(void* mode,const char* stage,unsigned updates,unsigned renders,void* actor,unsigned actor_id){
 auto& state=Attack_State();if(state.Phase==4){
  if(Damage_Enabled()&&state.FireSeen&&!state.DamageSeen){
   if(!state.DamageStarted)state.DamageStarted=updates;
   if(updates-state.DamageStarted>900)throw std::runtime_error("Attributed player damage was not observed within its own900ordinary-update phase");
   if(Read<void*>(mode,0x18)!=state.Registry||collision::Find_Object_By_Id(state.Registry,state.TargetId)!=state.Target)throw std::runtime_error("Accepted target removed before attributed player damage");
   if(!std::strcmp(stage,"RenderReturned")&&updates>=state.DamageLastTrace+60){
    state.DamageLastTrace=updates;const bool live=collision::Find_Object_By_Id(state.Registry,state.ProjectileId)==state.Projectile;
    float distance=-1.f;float z=0.f;if(live){const auto* from=reinterpret_cast<const float*>(static_cast<const char*>(state.Projectile)+0x78);const auto* to=reinterpret_cast<const float*>(static_cast<const char*>(state.Target)+0x78);distance=std::sqrt(Distance2(from,to));z=from[2]-to[2];}
    std::fprintf(stderr,"Fork first player projectile trace: projectile=%u registered_now=%u distance2d=%.6g dz=%.6g elapsed=%u update=%u read_only=1 proof_unchanged=1\n",state.ProjectileId,unsigned(live),double(distance),double(z),updates-state.DamageStarted,updates);std::fflush(stderr);
   }
  }
  if(Fire_Enabled()&&!state.FireSeen){
   if(Read<void*>(mode,0x18)!=state.Registry)throw std::runtime_error("Tactical fire observation changed its actual mode registry");
   auto* actual_actor=collision::Find_Object_By_Id(state.Registry,state.ActorId);auto* actual_target=collision::Find_Object_By_Id(state.Registry,state.TargetId);
   if(actual_actor!=state.Actor||(Read<unsigned char>(actual_actor,0x3a0)&2))throw std::runtime_error("Actual player actor was removed before projectile observation");
   if(actual_target!=state.Target||(Read<unsigned char>(actual_target,0x3a0)&2))throw std::runtime_error("Accepted attack target was removed before projectile observation");
   if(updates-state.FireStarted>900)throw std::runtime_error("Player projectile was not observed within its own900ordinary-update phase");
  }
  if(Fire_Enabled()&&!state.FireInventory&&!std::strcmp(stage,"RenderReturned")){state.FireInventory=true;Report_Player_Weapons(state,updates);}
  if(Fire_Enabled()&&!state.FireSeen&&!std::strcmp(stage,"RenderReturned")&&updates>=state.LastTrace+60){
   state.LastTrace=updates;auto* firing=Read<void*>(state.Actor,0xf0);auto* target=firing?Read<void*>(firing,8):nullptr;auto* type=Read<void*>(state.Actor,0x298);
   const bool alive=collision::Find_Object_By_Id(state.Registry,state.TargetId)==state.Target&&!(Read<unsigned char>(state.Target,0x3a0)&2);
   std::fprintf(stderr,"Fork space player fire progress: actor=%u expected_target=%u target_alive=%u firing_target=%u delay=%u remaining=%d bones=%d weapons=%d native_orders=%u distance=%.1f health=%.3f shield=%.3f fire_updates=%u update=%u\n",state.ActorId,state.TargetId,unsigned(alive),target?Read<unsigned>(target,0x50):0x3fffff,firing?Read<unsigned>(firing,0x24):0,firing?Read<int>(firing,0x28):0,firing?int(Read<signed char>(firing,0xa0)):0,type?Read<int>(type,0xc48):0,unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(state.Actor)),alive?double(std::sqrt(Distance2(reinterpret_cast<const float*>(static_cast<char*>(state.Actor)+0x78),reinterpret_cast<const float*>(static_cast<char*>(state.Target)+0x78)))):-1.0,double(Read<float>(state.Actor,0x5c)),firing&&Read<signed char>(state.Actor,0x342)!=-1?double(Read<float>(firing,0xfc)):0.0,updates-state.FireStarted,updates);std::fflush(stderr);
  }
  return;
 }
 if(!state.Started){state.Started=updates;state.Actor=actor;state.ActorId=actor_id;state.Player=Read<int>(actor,0x58);}
 // Scouting is an explicit additional scenario, with its own 900 updates.
 // Only its actual elapsed updates are excluded from the unchanged attack budget.
 const unsigned scout_elapsed=state.ScoutStarted?(state.ScoutEnded?state.ScoutEnded:updates)-state.ScoutStarted:0;
 if(state.ScoutStarted&&!state.ScoutEnded&&scout_elapsed>(Byss_Attack()?3000u:900u))
  throw std::runtime_error("Tactical scouting did not reveal its target within the travel budget");
 if(updates-state.Started>900+scout_elapsed)throw std::runtime_error("Tactical player attack did not complete within 900 non-scout updates");
 auto* registry=Read<void*>(mode,0x18);state.Registry=registry;
 auto* registered=collision::Find_Object_By_Id(registry,state.ActorId);
 if(registered!=state.Actor){
  // Never read the old pointer after registry removal or ID reuse.
  std::fprintf(stderr,"Fork attack actor unavailable: actor=%u id_reused=%u last_update=%u last_health=%.3f last_flags=%x phase=%u update=%u\n",
               state.ActorId,unsigned(registered!=nullptr),state.ActorSample,double(state.ActorHealth),state.ActorFlags,state.Phase,updates);
  std::fflush(stderr);
  throw std::runtime_error("Tactical attack actor disappeared");
 }
 const auto flags=Read<unsigned>(registered,0x3a0);
 const auto health=Read<float>(registered,0x5c);
 if(!state.ActorSample||flags!=state.ActorFlags||health!=state.ActorHealth){
  std::fprintf(stderr,"Fork attack actor observation: actor=%u health=%.3f flags=%x phase=%u update=%u read_only=1\n",
               state.ActorId,double(health),flags,state.Phase,updates);
 }
 state.ActorSample=updates;state.ActorFlags=flags;state.ActorHealth=health;
 if(state.Target&&collision::Find_Object_By_Id(registry,state.TargetId)!=state.Target)throw std::runtime_error("Tactical attack target disappeared before acceptance observation");
 if(state.ScoutTarget&&!state.ScoutEnded&&collision::Find_Object_By_Id(registry,state.ScoutId)!=state.ScoutTarget)throw std::runtime_error("Tactical scouting target disappeared before visibility verification");
 if(state.ScoutSent&&!state.ScoutEnded)state.ScoutOrders|=leaf::GameObjectClass_Has_Active_Orders_OI(state.Actor);
 if(std::strcmp(stage,"RenderReturned"))return;
 if(Modifiers()&&(state.Phase==0||state.Phase==1||state.Phase==5))return;
 auto* record=Read<void*>(state.Actor,0xf0);if(!record)throw std::runtime_error("Tactical attack actor has no native combat record");
 const bool selected=::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(state.Actor));
 if(!selected)throw std::runtime_error("Tactical attack actor lost actual selection");
 auto* scene=Read<void*>(mode,0x90);auto* hud=engine::ui::HUD_Field<void,0>();
 auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),state.Player));if(!player)throw std::runtime_error("Tactical attack lacks native player");
 RECT client{};GetClientRect(Current().Window,&client);
 auto project=[&](void* object,float (&pixel)[2]){
  float x=0,y=0;bool behind=false;
  const bool inside=leaf::Project_World_Point_BW(scene,static_cast<char*>(object)+0x78,&x,&y,&behind);
  // The native HUD hides positive view-Z points. Across the eye plane
  // perspective division flips both axes. Reverse the steering vector
  // there, and allow picking only after the object is back in view.
  pixel[0]=(behind?1.f-x:x)*client.right;
  pixel[1]=(behind?1.f-y:y)*client.bottom;
  if(behind&&!state.Behind){
   std::fprintf(stderr,"Fork scout camera behind: id=%u x=%.1f y=%.1f update=%u\n",
    Read<unsigned>(object,0x50),x*client.right,y*client.bottom,updates);
   std::fflush(stderr);
  }
  state.Behind=behind;
  return !behind&&inside&&std::isfinite(pixel[0])&&std::isfinite(pixel[1]);
 };
 auto exposed=[&](const float* p){return p[0]>=380&&p[0]<client.right-40&&p[1]>=110&&p[1]<client.bottom*.6f;};
 auto waited=[&](unsigned ms){return renders>state.Render+2&&GetTickCount()-state.Tick>=ms;};
 auto visible_cruiser=[&]()->void*{
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* ship=leaf::Cached_List_Element_At_Entry(registry,i);
   if(ship&&Read<unsigned>(ship,0x54)==138&&Read<int>(ship,0x58)==1&&
      !(Read<unsigned>(ship,0x3a0)&2)&&!std::strcmp(Attack_Type_Name(ship),"TARTAN_PATROL_CRUISER")&&
      !leaf::Check_Mode_Grid_Points_PC(mode,state.Player,ship,0))return ship;
  }
  return nullptr;
 };
 if(state.Phase==7){
  const auto* position=reinterpret_cast<const float*>(static_cast<char*>(state.Actor)+0x78);
  const float moved=Distance2(position,state.ScoutOrigin),remaining=Distance2(position,state.ScoutPoint);
  state.ScoutProgress|=state.ScoutOrders&&moved>25.f&&remaining<state.ScoutDistance-100.f;
  const bool blocked=leaf::Check_Mode_Grid_Points_PC(mode,state.Player,state.ScoutTarget,0)!=0;
  if(updates>=state.LastTrace+60){state.LastTrace=updates;std::fprintf(stderr,"Fork space player scout progress: actor=%u target=%u native_orders=%u moved=%.1f remaining=%.1f grid_blocked=%u scout_updates=%u update=%u\n",state.ActorId,state.ScoutId,unsigned(state.ScoutOrders),double(std::sqrt(moved)),double(std::sqrt(remaining)),unsigned(blocked),updates-state.ScoutStarted,updates);std::fprintf(stderr,"Fork space player scout target distance: target=%u distance=%.1f update=%u\n",state.ScoutId,double(std::sqrt(Distance2(position,reinterpret_cast<const float*>(static_cast<char*>(state.ScoutTarget)+0x78)))),updates);std::fflush(stderr);}
  if(Byss_Formation()&&updates>=state.ScoutStarted+120&&!state.FormationSample){
   Formation_Positions(mode,"moving",updates);state.FormationSample=true;
  }
  if(Byss_Attack()&&state.ScoutProgress){
   if(auto* ship=visible_cruiser()){
    std::fprintf(stderr,"Fork Byss contact: id=%u source=138 grid_blocked=0 moved=%.1f update=%u\n",Read<unsigned>(ship,0x50),std::sqrt(moved),updates);
    state.ScoutEnded=updates;state.Phase=0;return;
   }
  }
  if(state.ScoutProgress&&!blocked){state.ScoutEnded=updates;state.Phase=0;std::fprintf(stderr,"Fork space player scout complete: actor=%u target=%u native_orders=1 moved=%.1f distance_before=%.1f distance_after=%.1f grid_before=1 grid_after=0 mouse_only=1 scout_updates=%u update=%u\n",state.ActorId,state.ScoutId,double(std::sqrt(moved)),double(std::sqrt(state.ScoutDistance)),double(std::sqrt(remaining)),updates-state.ScoutStarted,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
  return;
 }
 if(state.Phase==0){
  if(state.Held&&updates!=state.PanUpdate){state.PanUpdate=updates;SendMessageA(Current().Window,WM_KEYDOWN,state.Held,1);}
  // Scout toward the station. Prefer an exposed defending ship when the
  // local visibility grid actually reveals one.
  auto* cruiser=Byss_Attack()?visible_cruiser():nullptr;
  const bool fixed_scout=Scout_Enabled()&&!cruiser;
  if(fixed_scout){auto* actual=collision::Find_Object_By_Id(registry,state.ScoutAnchorId);if(!state.ScoutAnchor||actual!=state.ScoutAnchor||!Fixed_Scout_Anchor(actual)){
   auto* type=actual?Read<void*>(actual,0x298):nullptr;auto* parent=actual?Read<void*>(actual,0x2b0):nullptr;
   std::fprintf(stderr,"Fork scout anchor rejected: id=%u exists=%u same_pointer=%u type=%s owner=%d flags=%02x targetable=%u model=%u locomotor=%u constructing=%u parent=%u\n",state.ScoutAnchorId,unsigned(actual!=nullptr),unsigned(actual==state.ScoutAnchor),actual?Attack_Type_Name(actual):"<missing>",actual?Read<int>(actual,0x58):-1,actual?unsigned(Read<unsigned char>(actual,0x3a0)):0,type?unsigned(Read<unsigned char>(type,0x41)):0,unsigned(actual&&Read<void*>(actual,0x2a0)),unsigned(actual&&Slot<void*(*)(void*,int)>(actual,2)(actual,1)),unsigned(actual&&Slot<void*(*)(void*,int)>(actual,2)(actual,0x2a)),parent?Read<unsigned>(parent,0x50):0x3fffff);std::fflush(stderr);
   throw std::runtime_error("Actual fixed scouting anchor no longer satisfies its recorded contract");
  }}
  unsigned hostile=0,pickable=0;void* pan=nullptr;float best=std::numeric_limits<float>::infinity(),pan_pixel[2]{};
  for(int i=0,count=Read<int>(registry,0x68);i<count;++i){auto* object=leaf::Cached_List_Element_At_Entry(registry,i);if(!object||object==state.Actor||(Read<unsigned char>(object,0x3a0)&2))continue;
   const int owner=Read<int>(object,0x58);if(owner<0||owner==state.Player||!leaf_f::Get_Flag_Is_One(player,owner))continue;
   if(fixed_scout&&object!=state.ScoutAnchor)continue;
   if(cruiser&&object!=cruiser)continue;
   ++hostile;
   if(Read<void*>(record,0x148)==object)continue;
   float pixel[2]{};const bool inside=project(object,pixel);if(!std::isfinite(pixel[0])||!std::isfinite(pixel[1]))continue;
   const float distance=Distance2(reinterpret_cast<const float*>(static_cast<char*>(state.Actor)+0x78),reinterpret_cast<const float*>(static_cast<char*>(object)+0x78));
   if(distance<best){best=distance;pan=object;std::memcpy(pan_pixel,pixel,sizeof pixel);}
   if(!inside)continue;
   constexpr float offsets[5][2]{{0,0},{-8,0},{8,0},{0,-8},{0,8}};
   for(const auto& offset:offsets){float point[2]{float(static_cast<short>(pixel[0]+offset[0])),float(static_cast<short>(pixel[1]+offset[1]))};if(!exposed(point))continue;
    void* picked=Attack_Mouse_Pick(hud,point);if(!picked)continue;const int picked_owner=Read<int>(picked,0x58);if(picked_owner<0||picked_owner==state.Player||!leaf_f::Get_Flag_Is_One(player,picked_owner))continue;
    if(collision::Find_Object_By_Id(registry,Read<unsigned>(picked,0x50))!=picked)continue;
    if(fixed_scout&&picked!=state.ScoutAnchor)continue;
    if(Byss_Attack()&&!fixed_scout&&picked!=object)continue;
    ++pickable;void* widget=nullptr;const unsigned cursor=Attack_Cursor(scene,hud,picked,point,&widget);
    if(state.QueryReports<16){
     ++state.QueryReports;auto* type=Read<void*>(picked,0x298);auto* model=Read<void*>(picked,0x2a0);auto* render=model?Read<void*>(model,0x48):nullptr;auto* other=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),picked_owner));auto* selection_entry=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),state.Player);
     std::fprintf(stderr,"Fork space player attack cursor: raw=%u picked=%u type=%s cursor=%u widget=%p x=%.1f y=%.1f update=%u owner=%d reverse_enemy=%u type_allied=%u targetable=%u flags=%02x model=%p model_blocked=%u timeout_active=%u forced_move=%u selection_count=%d model_child=%p model_flag=%02x grid_blocked=%u distance=%.1f\n",Read<unsigned>(object,0x50),Read<unsigned>(picked,0x50),Attack_Type_Name(picked),cursor,widget,point[0],point[1],updates,picked_owner,unsigned(other&&leaf_f::Get_Flag_Is_One(other,state.Player)),type?unsigned(Read<unsigned char>(type,0x27)):0,type?unsigned(Read<unsigned char>(type,0x41)):0,unsigned(Read<unsigned char>(picked,0x3a0)),model,unsigned(!render||(Read<unsigned char>(render,0x30)&1)),unsigned(leaf::Timeout_Check_Field_2BC_Entry(picked)),unsigned(*engine::ui::Command_Bar_At<unsigned char,0x140b29fc2>()),Read<int>(selection_entry,0x30),render,render?unsigned(Read<unsigned char>(render,0x30)):0,unsigned(leaf::Check_Mode_Grid_Points_PC(mode,state.Player,picked,0)),double(std::sqrt(Distance2(reinterpret_cast<const float*>(static_cast<char*>(state.Actor)+0x78),reinterpret_cast<const float*>(static_cast<char*>(picked)+0x78)))));std::fflush(stderr);
     if(state.QueryReports==1)engine::graphics::Request_Development_Stage_Capture();
    }
    if(cursor!=5&&cursor!=0x22){
     if(Scout_Enabled()&&!state.ScoutSent&&!state.ScoutNotNeeded&&cursor==4&&!widget&&leaf::Check_Mode_Grid_Points_PC(mode,state.Player,picked,0)){
      Pan_Attack_Camera(state,0);state.ScoutTarget=picked;state.ScoutId=Read<unsigned>(picked,0x50);if(!state.ScoutStarted)state.ScoutStarted=updates;
      state.Point=MAKELPARAM(static_cast<short>(point[0]),static_cast<short>(point[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));state.Phase=5;state.Render=renders;state.Tick=GetTickCount();
      std::fprintf(stderr,"Fork space player scout candidate: actor=%u target=%u type=%s native_cursor=4 grid_blocked=1 uncovered=1 x=%.1f y=%.1f update=%u\n",state.ActorId,state.ScoutId,Attack_Type_Name(picked),point[0],point[1],updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
     }
     continue;
    }
    if(Scout_Enabled()&&!state.ScoutSent&&!state.ScoutNotNeeded){
     if(leaf::Check_Mode_Grid_Points_PC(mode,state.Player,picked,0))continue;
     state.ScoutNotNeeded=true;std::fprintf(stderr,"Fork space player scout not needed: actor=%u target=%u native_attack_cursor=%u grid_blocked=0 physical_scout=0 update=%u\n",state.ActorId,Read<unsigned>(picked,0x50),cursor,updates);std::fflush(stderr);
    }
    Pan_Attack_Camera(state,0);state.Target=picked;state.TargetId=Read<unsigned>(picked,0x50);state.Point=MAKELPARAM(static_cast<short>(point[0]),static_cast<short>(point[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));state.Phase=1;state.Render=renders;state.Tick=GetTickCount();
    std::fprintf(stderr,"Fork space player attack candidate: actor=%u target=%u owner=%d type=%s cursor=%u uncovered=1 native_hostile=1 native_pick=1 x=%.1f y=%.1f update=%u\n",state.ActorId,state.TargetId,picked_owner,Attack_Type_Name(picked),cursor,point[0],point[1],updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
   }
  }
  unsigned desired=0;if(pan){if(fixed_scout)desired=Scout_Pan_Key(state,pan_pixel,client,updates);else if(pan_pixel[1]<150)desired=VK_UP;else if(pan_pixel[1]>client.bottom*.5f)desired=VK_DOWN;else if(pan_pixel[0]<400)desired=VK_LEFT;else if(pan_pixel[0]>client.right-150)desired=VK_RIGHT;}Pan_Attack_Camera(state,desired);
  if(updates>=state.LastTrace+60){state.LastTrace=updates;std::fprintf(stderr,"Fork space player attack search: actor=%u hostiles=%u pickable=%u pan=%u x=%.1f y=%.1f held=%u keyboard_only=1 update=%u\n",state.ActorId,hostile,pickable,pan?Read<unsigned>(pan,0x50):0,pan_pixel[0],pan_pixel[1],state.Held,updates);std::fflush(stderr);}return;
 }
 if(state.Phase==5){
  if(!waited(100))return;
  float point[2]{float(static_cast<short>(LOWORD(state.Point))),float(static_cast<short>(HIWORD(state.Point)))};void* widget=nullptr;
  void* picked=Attack_Mouse_Pick(hud,point);const unsigned cursor=Attack_Cursor(scene,hud,picked,point,&widget);
  if(picked!=state.ScoutTarget||cursor!=4||!leaf::Check_Mode_Grid_Points_PC(mode,state.Player,picked,0)){state.ScoutTarget=nullptr;state.Phase=0;return;}
  if(leaf::GameObjectClass_Has_Active_Orders_OI(state.Actor)){
   // Previous shared attack may still be completing on this update.
   if(state.StationLeg)return;
   throw std::runtime_error("Scouting actor received orders before its real mouse command");
  }
  std::memcpy(state.ScoutOrigin,static_cast<char*>(state.Actor)+0x78,12);state.ScoutSent=true;state.MouseDown=true;
  SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,state.Point);state.Phase=6;state.Render=renders;state.Tick=GetTickCount();return;
 }
 if(state.Phase==6){
  if(!waited(75))return;
  float point[2]{float(static_cast<short>(LOWORD(state.Point))),float(static_cast<short>(HIWORD(state.Point)))};void* widget=nullptr;
  void* picked=Attack_Mouse_Pick(hud,point);const unsigned cursor=Attack_Cursor(scene,hud,picked,point,&widget,state.ScoutPoint);
  SendMessageA(Current().Window,WM_RBUTTONUP,0,state.Point);state.MouseDown=false;
  if(cursor!=4)throw std::runtime_error("Scouting release no longer has the actual movement cursor");
  Formation_Positions(mode,"start",updates);
  state.ScoutDistance=Distance2(state.ScoutOrigin,state.ScoutPoint);state.Phase=7;
  std::fprintf(stderr,"Fork space player scout input released: actor=%u target=%u native_cursor=4 ray_world=%.1f,%.1f mouse_only=1 update=%u\n",state.ActorId,state.ScoutId,state.ScoutPoint[0],state.ScoutPoint[1],updates);std::fflush(stderr);return;
 }
 if(state.Phase==1){
  if(!waited(100))return;float point[2]{float(static_cast<short>(LOWORD(state.Point))),float(static_cast<short>(HIWORD(state.Point)))};void* widget=nullptr;
  void* picked=Attack_Mouse_Pick(hud,point);const unsigned cursor=Attack_Cursor(scene,hud,picked,point,&widget);
  if(picked!=state.Target||(cursor!=5&&cursor!=0x22)||Read<void*>(record,0x148)==state.Target){state.Target=nullptr;state.Phase=0;return;}
  Formation_Positions(mode,"attack",updates);
  state.Armed=true;state.MouseDown=true;SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,state.Point);state.Phase=2;state.Render=renders;state.Tick=GetTickCount();return;
 }
 if(state.Phase==2){
  if(!waited(75)||Modifiers())return;
  // The UI picks again on button-up. A moving object can cross the stationary
  // cursor during the hold. Wait within the original attack budget, keeping
  // the same pixel, actor and target. Only the actual dispatch proves success.
  float point[2]{float(static_cast<short>(LOWORD(state.Point))),float(static_cast<short>(HIWORD(state.Point)))};
  void* picked=Attack_Mouse_Pick(hud,point);
  void* widget=nullptr;
  const unsigned cursor=Attack_Cursor(scene,hud,picked,point,&widget);
  if(picked!=state.Target||(cursor!=5&&cursor!=0x22)){
   if(state.ReleaseWaits++<4)
    std::fprintf(stderr,"Fork attack release waiting: actor=%u target=%u picked=%u cursor=%u update=%u\n",
                 state.ActorId,state.TargetId,picked?Read<unsigned>(picked,0x50):0x3fffffu,cursor,updates);
   return;
  }
  SendMessageA(Current().Window,WM_RBUTTONUP,0,state.Point);
  state.MouseDown=false;state.Released=true;state.Phase=3;
  std::fprintf(stderr,"Fork space player attack input released: actor=%u target=%u update=%u release_pick=%u deferred=%u\n",
               state.ActorId,state.TargetId,updates,state.TargetId,state.ReleaseWaits);
  std::fflush(stderr);return;
 }
 if(state.Phase==3){
  const bool active=leaf::GameObjectClass_Has_Active_Orders_OI(state.Actor);const bool target=Read<void*>(record,0x148)==state.Target;
  if(state.Entered&&state.Returned&&state.Released&&state.Accepted&&active){state.FireStarted=Fire_Enabled()?updates:0;state.Phase=4;if(Fire_Enabled())std::fprintf(stderr,"Fork space player fire observation started: actor=%u target=%u budget=900 update=%u\n",state.ActorId,state.TargetId,updates);std::fprintf(stderr,"Fork space player attack complete: actor=%u target=%u matched_event=1 dispatch_returned=1 native_accept=1 native_orders=1 mouse_only=1 update=%u\n",state.ActorId,state.TargetId,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;}
  if(updates>=state.LastTrace+60){state.LastTrace=updates;std::fprintf(stderr,"Fork space player attack progress: actor=%u target=%u event=%u returned=%u weapon_target=%u native_orders=%u update=%u\n",state.ActorId,state.TargetId,unsigned(state.Entered),unsigned(state.Returned),unsigned(target),unsigned(active),updates);std::fflush(stderr);}
 }
}
void Probe_Attack(void* mode,const char* stage,unsigned updates,unsigned renders,void* actor,unsigned actor_id){
 try{Probe_Attack_Body(mode,stage,updates,renders,actor,actor_id);}
 catch(...){auto& state=Attack_State();state.Armed=false;Pan_Attack_Camera(state,0);if(state.MouseDown){SendMessageA(Current().Window,WM_RBUTTONUP,0,state.Point);state.MouseDown=false;}throw;}
}

}
// Record actual Lua calls between samples. The script name and task force
// member list match the Lua warning and task force layouts respectively.
void Observe_Space_Plan(const void* script,const void* force,const char* action,const void* target,const float* position) noexcept {
 if(!opponent_sample||!force||!script)return;
 const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<const char*>(script)+0x68);
 const auto& units=*reinterpret_cast<const game_stl::Vector<void*>*>(static_cast<const char*>(force)+0x78);
 for(auto it=units.First;it!=units.Last;++it){
  auto* member=*it?Read<void*>(*it,0x60):nullptr;
  if(!member)continue;
  std::fprintf(stderr,"Fork space plan: after=%u action=%s member=%u owner=%d target=%u position=%u x=%.2f y=%.2f script=%s\n",
   opponent_sample,action,Read<unsigned>(member,0x50),Read<int>(member,0x58),target?Read<unsigned>(target,0x50):0x3fffff,
   unsigned(position!=nullptr),position?position[0]:0.f,position?position[1]:0.f,name->c_str());
 }
}
bool Observing_Space_Queries() noexcept {return opponent_sample!=0;}
void Observe_Nearest_Query(const void* script,int player,unsigned candidates,const unsigned* rejected,unsigned blocked,const void* result) noexcept {
 if(!opponent_sample||!script)return;
 const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<const char*>(script)+0x68);
 std::fprintf(stderr,"Fork nearest query: after=%u player=%d candidates=%u blocked=%u result=%u script=%s rejected=",
  opponent_sample,player,candidates,blocked,result?Read<unsigned>(result,0x50):0x3fffff,name->c_str());
 for(unsigned i=0;i<blocked;++i)std::fprintf(stderr,"%s%u",i?",":"",rejected[i]);
 std::fputc('\n',stderr);
}
void Observe_Space_Player_Attack_Dispatch(const AttackEventClass& event,bool returned) noexcept {
 if(crusader.Matches(event)){
  if(returned)crusader.Returned=true;else crusader.Entered=true;
  std::fprintf(stderr,"Fork Crusader dispatch: target=%d player=%d frame=%d returned=%u\n",
               event.Target_ID,event.PlayerID,event.ExecuteFrame,unsigned(returned));
 }
 if(!Attack_Enabled())return;auto& state=Attack_State();const bool matched=Matches_Attack(event,state);
 if(state.Armed&&state.Phase!=4&&state.EventReports<16){++state.EventReports;std::fprintf(stderr,"Fork space player attack event observation: expected_actor=%u expected_target=%u sender=%d target=%d count=%d returned=%u matched=%u\n",state.ActorId,state.TargetId,event.PlayerID,event.Target_ID,event.Target_Count,unsigned(returned),unsigned(matched));std::fflush(stderr);}
 if(!matched)return;
 if(returned)state.Returned=true;else state.Entered=true;
 std::fprintf(stderr,"Fork space player attack dispatch: actor=%u target=%u player=%d count=%d frame=%d returned=%u matched=1\n",state.ActorId,state.TargetId,event.PlayerID,event.Target_Count,event.ExecuteFrame,unsigned(returned));std::fflush(stderr);
}
// Set only after the private land probe has checked the queued HUD order.
// Keep no object pointers between updates. A queued ability, a native attack
// result and the combatant's current target are separate observations.
static unsigned barrage_writer_actor=0x3fffff;
static void Trace_Barrage_Aim(const char* phase,const void* mode,const void* actor,unsigned id,
                              unsigned requested=0x3fffff,int accepted=-1) noexcept {
 if(!mode)return;
 auto* registry=Read<void*>(mode,0x18);
 const auto* combat=actor?Read<const void*>(actor,0xf0):nullptr;
 const auto* aim=combat?Read<const void*>(combat,8):nullptr;
 const auto* pack=actor?Read<const void*>(actor,0x178):nullptr;
 const unsigned bound=pack?Read<unsigned>(pack,8):0x3fffffu;
 // Resolve by pointer equality first. Do not follow an unregistered aim.
 const void* resolved=nullptr;
 if(aim&&registry){
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(unit==aim){resolved=unit;break;}
  }
 }
 std::fprintf(stderr,"Arena Barrage aim: phase=%s frame=%u actor=%u present=%u deleted=%u hp=%.9g bound=%u flag=%u combat=%u linked=%u aim=%u kind=%s owner=%d requested=%u accepted=%d\n",
  phase,Read<unsigned>(mode,0x10),id,unsigned(actor!=nullptr),actor?unsigned((Read<unsigned char>(actor,0x3a0)&2)!=0):0u,
  actor?Read<float>(actor,0x5c):0.f,bound,pack?unsigned(Read<unsigned char>(pack,0xc)):0u,unsigned(combat!=nullptr),
  unsigned(aim!=nullptr),resolved?Read<unsigned>(resolved,0x50):0x3fffffu,resolved?Attack_Type_Name(resolved):"none",
  resolved?Read<int>(resolved,0x58):-1,requested,accepted);
}
void Observe_Barrage_Eligibility(const void* actor,unsigned update,const void* target) noexcept {
 if(barrage_writer_actor==0x3fffff||!actor||Read<unsigned>(actor,0x50)!=barrage_writer_actor||!target)return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 // Object_Action_Allowed_Check tests these type fields first for non-team targets.
 // Capture its inputs before dispatch without calling the predicate or testing membership again.
 const auto* type=Read<const void*>(target,0x298);
 std::fprintf(stderr,"Arena Barrage eligibility: frame=%u update=%u actor=%u target=%u marker=%u collidable=%d valid=%d\n",
  Read<unsigned>(mode,0x10),update,barrage_writer_actor,Read<unsigned>(target,0x50),
  unsigned(Read<unsigned char>(target,0x348)),type?int(Read<unsigned char>(type,0x41)):-1,
  type?int(Read<unsigned char>(type,0x6b)):-1);
}
void Observe_Barrage_Selection(const void* actor,unsigned update,const void* previous,const void* queued,
                               const char* result,int index) noexcept {
 if(barrage_writer_actor==0x3fffff||!actor||Read<unsigned>(actor,0x50)!=barrage_writer_actor)return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 auto* registry=Read<void*>(mode,0x18);
 const auto* combat=Read<const void*>(actor,0xf0);
 const auto* current=combat?Read<const void*>(combat,8):nullptr;
 // Resolve by identity after the native calls. No queue lookup or range check is repeated.
 unsigned before=0x3fffff,candidate=0x3fffff,after=0x3fffff;
 float x=0,y=0;
 if(registry)for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit)continue;
  if(unit==previous)before=Read<unsigned>(unit,0x50);
  if(unit==current)after=Read<unsigned>(unit,0x50);
  if(unit==queued){candidate=Read<unsigned>(unit,0x50);x=Read<float>(unit,0x78);y=Read<float>(unit,0x7c);}
 }
 std::fprintf(stderr,"Arena Barrage selection: frame=%u update=%u actor=%u before=%u queued=%u index=%d result=%s after=%u linked=%u%u%u actor_xy=%.9g,%.9g queued_xy=%.9g,%.9g\n",
  Read<unsigned>(mode,0x10),update,barrage_writer_actor,before,candidate,index,result,after,
  unsigned(previous!=nullptr),unsigned(queued!=nullptr),unsigned(current!=nullptr),
  Read<float>(actor,0x78),Read<float>(actor,0x7c),x,y);
}
void Observe_Space_Player_Attack_Result(const AttackEventClass& event,const void* actor,bool accepted) noexcept {
 if(crusader.Matches(event)&&actor&&Read<unsigned>(actor,0x50)==crusader.Actor){
  crusader.Accepted|=accepted;
  std::fprintf(stderr,"Fork Crusader result: actor=%u target=%d accepted=%u\n",crusader.Actor,event.Target_ID,unsigned(accepted));
 }
 if(barrage_writer_actor!=0x3fffff&&actor&&Read<unsigned>(actor,0x50)==barrage_writer_actor)
  Trace_Barrage_Aim("attack",*engine::modes::Manager_Field<void*,0x38>(),actor,barrage_writer_actor,unsigned(event.Target_ID),int(accepted));
 if(Land_Contact_Enabled()&&actor){
  std::fprintf(stderr,"Fork land contact result: player=%d actor=%u target=%d accepted=%u selection=%u\n",
   event.PlayerID,Read<unsigned>(actor,0x50),event.Target_ID,unsigned(accepted),unsigned(event.Target_Count==0));
  std::fflush(stderr);
 }
 if(fleet_trace.Pending==&event && actor && event.Target_Count==1 &&
    Read<int>(actor,0x50)==event.Target_List[0])fleet_trace.Accepted=int(accepted);
 if(!Attack_Enabled())return;
 auto& state=Attack_State();
 if(Byss_Formation()&&actor&&Matches_Attack(event,state))
  std::fprintf(stderr,"Fork formation attack: actor=%u type=%s target=%d player=%d accepted=%u selection=%u\n",
    Read<unsigned>(actor,0x50),Attack_Type_Name(actor),event.Target_ID,event.PlayerID,unsigned(accepted),unsigned(event.Target_Count==0));
 if(actor!=state.Actor||!Matches_Attack(event,state))return;
 state.Accepted|=accepted;
 std::fprintf(stderr,"Fork space player attack native result: actor=%u target=%u accepted=%u selection_list=%u\n",state.ActorId,state.TargetId,unsigned(accepted),unsigned(event.Target_Count==0));std::fflush(stderr);
}
namespace {
// Observe both sides of an alliance transition. A hit can follow its
// launch by several updates even after the script suspends AI decisions.
void Trace_Mission_Contact(const char* phase,const void* target,const void* source,float before,float after){
 static const bool enabled=engine::development::Background()&&
   !engine::development::Environment("EAW_FORK_INTIMIDATION").empty()&&
   engine::development::Environment("EAW_FORK_BOTHAWUI")=="1";
 if(!enabled||!target||!source)return;
 const auto id=Read<unsigned>(target,0x50);
 if(id!=88776&&id!=46691)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data())return;
 auto* data=Read<const void*>(source,0xe8);
 auto* victory=Read<void*>(mode,0x28);
 auto* modal=engine::ui::Modal_State();
 auto* owners=players::Primary_Field<void>();
 auto* local=collision::Find_Owner_By_Index(owners,6);
 auto* rebel=collision::Find_Owner_By_Index(owners,0);
 if(!local||!rebel||!modal)return;
 std::fprintf(stderr,"Fork mission contact: phase=%s frame=%u target=%u source=%u type=%s shooter=%u owner=%d before=%.2f after=%.2f allied=%u,%u suspended=%u countdown=%u\n",
  phase,Read<unsigned>(mode,0x10),id,Read<unsigned>(source,0x50),Attack_Type_Name(source),
  data?Read<unsigned>(data,0x58):Read<unsigned>(source,0x50),Read<int>(source,0x58),before,after,
  unsigned(leaf::Flag_Table_Is_Clear_For_Entry(local,rebel)),unsigned(leaf::Flag_Table_Is_Clear_For_Entry(rebel,local)),
  unsigned(Read<unsigned char>(modal,0x82)),unsigned(victory&&Read<unsigned char>(victory,0x20)));
}
}
void Observe_Power_Shot(void* actor,void* target,void* projectile,const void* weapon,unsigned source,
                        unsigned checksum,unsigned burst,unsigned delay){
 if(!Power_Probe()||Read<int>(actor,0x58)!=1||std::strcmp(Attack_Type_Name(actor),"TARTAN_PATROL_CRUISER"))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* registry=Read<void*>(mode,0x18);
 const unsigned id=Read<unsigned>(projectile,0x50),enemy=Read<unsigned>(target,0x50);
 if(collision::Find_Object_By_Id(registry,id)!=projectile||collision::Find_Object_By_Id(registry,source)!=actor||
    collision::Find_Object_By_Id(registry,enemy)!=target)throw std::runtime_error("Unregistered Tartan shot");
 // Distinct mounts can share the definition checksum and bone (-1).
 // Assign a local ordinal to the live firing instance, never log pointers.
 static std::unordered_map<const void*,unsigned> mounts;
 const auto mount=mounts.emplace(weapon,static_cast<unsigned>(mounts.size()+1)).first->second;
 if(source==paired.Actor)++paired.Shots;
 if(source==paired.Twin)++paired.Controls;
 std::fprintf(stderr,"Fork power shot: frame=%u actor=%u source=%u target=%u owner=%d projectile=%u type=%s checksum=%u mount=%u burst=%u delay=%u active=%u\n",
    Read<unsigned>(mode,0x10),source,Read<unsigned>(actor,0x54),enemy,Read<int>(target,0x58),id,Attack_Type_Name(projectile),
    checksum,mount,burst,delay,unsigned(leaf::Is_Unit_Ability_Enabled_VU(actor,29,1)!=0));
}
static void Trace_Ion_Stack() noexcept {
 void* frames[24]{};
 const unsigned count=CaptureStackBackTrace(1,24,frames,nullptr);
 const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
 const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
 const auto* image=reinterpret_cast<const IMAGE_NT_HEADERS*>(base+dos->e_lfanew);
 const auto size=image->OptionalHeader.SizeOfImage;
 for(unsigned j=0;j<count;++j){
  const auto offset=reinterpret_cast<std::uintptr_t>(frames[j])-base;
  if(offset<size)std::fprintf(stderr,"%x,",static_cast<unsigned>(offset));
 }
 std::fputc('\n',stderr);std::fflush(stderr);
}
// Only inspect live attack destinations. Other kinds may reuse +0x30 for
// unrelated data. Never follow the auxiliary pointer or retain it across ticks.
static int Formation_Slot(const void* target,const void* auxiliary) noexcept {
 if(!auxiliary)return -1;
 const auto* list=target?Read<const void*>(target,0x2d0):nullptr;
 if(!list)return -2;
 const int count=Read<int>(list,0x10);
 const auto* data=Read<const void* const*>(list,8);
 if(data&&count<=65536)
  for(int i=0;i<count;++i)if(data[i]==auxiliary)return i;
 return -2;
}
void space_trace::Observe_Formation(const void* queue,const char* event,int index,unsigned actor,
                                    const void* coordinator,unsigned sync,unsigned period) noexcept {
 if(!hardpoints)return;
 if(++formation_count>Formation_Limit){
  if(formation_count==Formation_Limit+1)std::fprintf(stderr,"Fork ion formation overflow\n");
  return;
 }
 // Layout checked in queued_target_cf.cpp and leaf_abi.cpp. An invalid
 // span leaves a serial gap, so the offline comparison rejects that run.
 if(!queue)return;
 const auto first=Read<std::uintptr_t>(queue,0x10),last=Read<std::uintptr_t>(queue,0x18);
 const auto begin=Read<std::uintptr_t>(queue,0xf8),end=Read<std::uintptr_t>(queue,0x100);
 if(last-first>256*8||(last-first)%8||end-begin>256*0x68||(end-begin)%0x68)return;
 std::fprintf(stderr,"Fork ion formation row: n=%u frame=%u event=%s actor=%u index=%d owners=",
              formation_count,frame,event,actor,index);
 for(auto p=first;p!=last;p+=8)std::fprintf(stderr,"%u,",Id(Read<const void*>(reinterpret_cast<const void*>(p),0)));
 std::fprintf(stderr," orders=");
 for(auto p=begin;p!=end;p+=0x68){
  const auto* entry=reinterpret_cast<const void*>(p);
  const auto kind=Read<unsigned>(entry,0x24);
  const auto* target=kind==3?Read<const void*>(entry,0x28):nullptr;
  std::fprintf(stderr,"%u/%u/%d,",kind,Id(target),kind==3?Formation_Slot(target,Read<const void*>(entry,0x30)):-1);
 }
 std::fprintf(stderr," schedule=");
 if(coordinator){
  const auto* target=Read<const void*>(coordinator,0x68);
  std::fprintf(stderr,"%u/%u/%u/%u/%u/%d",sync,period,Read<unsigned>(coordinator,0xac),
               Read<unsigned>(coordinator,0xb0),Id(target),Formation_Slot(target,Read<const void*>(coordinator,0x70)));
 }
 std::fprintf(stderr," rvas=");
 if(!coordinator&&std::strcmp(event,"lookup"))Trace_Ion_Stack();
 else std::fputc('\n',stderr);
}
void space_trace::Observe_Firing_Reset(const void* point,bool same_target,unsigned before,bool loading) noexcept {
 if(!Ion_Probe()||!point)return;
 if(active&&!loading){
  // Only normal updates have a live owner. Verify the reverse link too.
  const auto* owner=Read<const void*>(point,0x10);
  std::fprintf(stderr,"Fork ion firing transition: frame=%u actor=%u slot=%d index=%d same=%u before=%u after=%u rvas=",
     frame,Id(owner),Read<int>(point,0x18),Formation_Slot(owner,point),unsigned(same_target),
     before,unsigned(Read<std::uint8_t>(point,0x6d)));
  Trace_Ion_Stack();
  return;
 }
 // During reference fixups the old target may still be a saved handle.
 // Compare addresses only and never resolve or dereference that handle.
 std::fprintf(stderr,"Fork ion firing reset: active=%u slot=%d same=%u rvas=",
   unsigned(active),Read<int>(point,0x18),unsigned(same_target));
 Trace_Ion_Stack();
}
void Observe_Ion_Owner_Animation(const void* object,unsigned requested,const char* phase) noexcept {
 if(!Ion_Probe()||!object)return;
 const auto* model=Read<const void*>(object,0x2a0);
 if(!model)return;
 std::fprintf(stderr,"Fork ion owner animation: phase=%s actor=%u requested=%u group=%d mode=%d index=%d key=%.9g speed=%.9g time=%.9g resource=%u rvas=",
    phase,Read<unsigned>(object,0x50),requested,Read<int>(model,0xc4),Read<int>(model,0xc8),Read<int>(model,0xcc),
    Read<float>(model,0xd0),Read<float>(model,0xd4),Read<float>(model,0x148),unsigned(Read<const void*>(model,0xb8)!=nullptr));
 Trace_Ion_Stack();
}
// Identify objects allocated by the loader independently of registry order.
void Observe_Ion_Load_Creation(const void* object) noexcept {
 if(!Ion_Probe()||!object)return;
 std::fprintf(stderr,"Fork ion load creation: actor=%u type=%s owner=%d random=%u rvas=",
   Read<unsigned>(object,0x50),Attack_Type_Name(object),Read<int>(object,0x58),
   engine::simulation::Random_State());
 Trace_Ion_Stack();
}
// Observe the shared targeting slot after assignment and at consumption.
// The mode is a keyed ability identifier, distinct from the catalog number.
void Observe_Ion_Pending(const char* phase,const void* actor,const void* record) noexcept {
 if(!Ion_Probe()||!actor||!record||Read<int>(actor,0x58)!=0||
    std::strcmp(Attack_Type_Name(actor),"Y_WING_SQUADRON_CONTAINER"))return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 const auto* target=Read<const void*>(record,0x148);
 std::fprintf(stderr,"Fork ion pending record: phase=%s frame=%u actor=%u target=%u mode=%d index=%d rvas=",
  phase,Read<unsigned>(mode,0x10),Read<unsigned>(actor,0x50),target?Read<unsigned>(target,0x50):0,
  Read<int>(record,0x150),Read<int>(record,0x154));
 Trace_Ion_Stack();
}
// Record only native contact, renewal and timer clear. A timer clear
// need not coincide with the physical boundary of the nebula.
void Observe_Ion_Nebula(const void* member,const void* obstacle,int tick,int previous) noexcept {
 if(!Ion_Probe()||Read<int>(member,0x58)!=0||std::strcmp(Attack_Type_Name(member),"Y-WING"))return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 std::fprintf(stderr,"Fork ion nebula: frame=%u tick=%d actor=%u previous=%d obstacle=%u x=%.5f y=%.5f ox=%.5f oy=%.5f\n",
  Read<unsigned>(mode,0x10),tick,Read<unsigned>(member,0x50),previous,obstacle?Read<unsigned>(obstacle,0x50):0,
  Read<float>(member,0x78),Read<float>(member,0x7c),obstacle?Read<float>(obstacle,0x78):0.f,obstacle?Read<float>(obstacle,0x7c):0.f);
}
void Observe_Ion_Refresh(const void* team,const void* target,const char* step,
                         const void* subject,const char* reason) noexcept {
 if(!Ion_Probe()||!team||Read<int>(team,0x58)!=0||
    std::strcmp(Attack_Type_Name(team),"Y_WING_SQUADRON_CONTAINER"))return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 std::fprintf(stderr,"Fork ion refresh: frame=%u team=%u target=%u step=%s subject=%u reason=%s\n",
  Read<unsigned>(mode,0x10),Read<unsigned>(team,0x50),target?Read<unsigned>(target,0x50):0,
  step,subject?Read<unsigned>(subject,0x50):0,reason?reason:"unknown");
}
// Sample actual starts and removals without calling eligibility or random
// selection a second time. Interpret offsets only with this build's PDB.
void Observe_Ion_Transition(const char* phase,const void* actor,int members,int removed) noexcept {
 if(!Ion_Probe()||!actor||Read<int>(actor,0x58)!=0)return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 std::fprintf(stderr,"Fork ion transition: phase=%s frame=%u actor=%u source=%u members=%d removed=%d rvas=",
  phase,Read<unsigned>(mode,0x10),Read<unsigned>(actor,0x50),Read<unsigned>(actor,0x54),members,removed);
 Trace_Ion_Stack();
 if(std::strcmp(phase,"begin")||std::strcmp(Attack_Type_Name(actor),"Y_WING_SQUADRON_CONTAINER"))return;
 // Begin_Special_Ability_ZT has started all children. A close shot can
 // precede the first periodic sample. Read the actual flags (Unit_VU)
 // without invoking eligibility or dispatch again.
 const auto* state=Read<const void*>(actor,0x100);
 const auto* target=state?Read<const void*>(state,0x270):nullptr;
 const auto* list=Read<const void*>(actor,0x110);
 const int count=list?Read<int>(list,0x18):0;
 if(!target||count<1||count>3)return;
 const auto* children=Read<const void* const*>(list,0x10);
 if(!children)return;
 const auto active=[](const void* object){
  constexpr unsigned slot=0x3d0+41*0x10;
  return unsigned(Read<const void*>(object,slot)&&Read<unsigned char>(object,slot+8)==1);
 };
 const unsigned frame=Read<unsigned>(mode,0x10),team=Read<unsigned>(actor,0x50);
 std::fprintf(stderr,"Fork ion activation: frame=%u team=%u target=%u active=%u members=%d\n",
  frame,team,Read<unsigned>(target,0x50),active(actor),count);
 for(int i=0;i<count;++i){
  const auto* child=children[i];
  if(!child||Read<const void*>(child,0x2b0)!=actor||Read<int>(child,0x58)!=0||
     (Read<unsigned char>(child,0x3a0)&2))continue;
  std::fprintf(stderr,"Fork ion activated member: frame=%u team=%u actor=%u source=%u active=%u\n",
   frame,team,Read<unsigned>(child,0x50),Read<unsigned>(child,0x54),active(child));
 }
}
// Initialized only at a verified private land load. Retain IDs, never
// object pointers, across updates where units or projectiles can disappear.
struct Barrage_Restart {
 unsigned Actor=0x3fffff,Target=0x3fffff,Start=0,Last=0,Lost=0;
 bool Running=false;
};
static Barrage_Restart barrage_restart;
// Active only during the private FoC heavy tank encounter. Keep native
// object IDs in the log so impacts can be joined to their original launches.
static thread_local bool rocket_trace=false;
static thread_local unsigned rocket_subject=0x3fffff;
static void Trace_Rocket_Shot(const void* actor,const void* projectile,const void* target,
                              float before=0,float after=0) noexcept {
 if(!projectile||Read<int>(projectile,0x58)!=0)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 const auto* data=Read<const void*>(projectile,0xe8);
 if(!mode||!data)return;
 const unsigned shooter=Read<unsigned>(data,0x58);
 if(shooter!=rocket_subject)return;
 if(actor&&(std::strcmp(Attack_Type_Name(actor),"T4B_TANK")||Read<int>(actor,0x58)!=0))return;
 std::fprintf(stderr,"Arena Rocket shot: step=%s frame=%u actor=%u shooter=%u id=%u type=%s target=%u owner=%d aimed=%u active=%d hp=%.9g,%.9g\n",
  actor?"launch":"damage",Read<unsigned>(mode,0x10),actor?Read<unsigned>(actor,0x50):0x3fffffu,
  shooter,Read<unsigned>(projectile,0x50),Attack_Type_Name(projectile),target?Read<unsigned>(target,0x50):0x3fffffu,
  target?Read<int>(target,0x58):-1,unsigned(target&&Read<const void*>(data,8)==target),
  actor?int(leaf::Is_Unit_Ability_Enabled_VU(const_cast<void*>(actor),11,1)):-1,before,after);
}
static bool Barrage_Trace(const void* projectile){
 static const bool writer=engine::development::Background()&&engine::development::Environment("EAW_FORK_ARENA_BARRAGE")=="1";
 return (writer||barrage_restart.Running)&&projectile&&!std::strcmp(Attack_Type_Name(projectile),"AT_ST_BARRAGE");
}
static void Trace_Barrage(const char* step,const void* projectile,const void* subject,const float* position,
                          unsigned object,unsigned terrain,float before,float after){
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 const auto* data=Read<const void*>(projectile,0xe8);
 if(!mode||!data)return;
 const auto* p=position?position:reinterpret_cast<const float*>(static_cast<const char*>(projectile)+0x78);
 std::fprintf(stderr,"Arena Barrage projectile: step=%s frame=%u id=%u shooter=%u type=%s owner=%d subject=%u kind=%s player=%d object=%u terrain=%u x=%.6g y=%.6g z=%.6g hp=%.6g,%.6g\n",
   step,Read<unsigned>(mode,0x10),Read<unsigned>(projectile,0x50),Read<unsigned>(data,0x58),Attack_Type_Name(projectile),
   Read<int>(projectile,0x58),subject?Read<unsigned>(subject,0x50):0x3fffff,subject?Attack_Type_Name(subject):"none",
   subject?Read<int>(subject,0x58):-1,object,terrain,p[0],p[1],p[2],before,after);
}

static bool Sustained_Scale_Trace(){
 static const bool enabled=engine::development::Background()&&
  engine::development::Environment("EAW_FORK_SCALE_TIMING")=="1"&&
  (engine::development::Environment("EAW_FORK_CAMPAIGN")=="FORK_FOC_SUSTAINED_SPACE"||
   engine::development::Environment("EAW_FORK_CAMPAIGN")=="FORK_FOC_SUSTAINED_GROUND");
 return enabled;
}

// Called only after native direct-weapon or hardpoint projectile creation and
// native target notification returned normally. No game fields are written.
void Observe_Space_Player_Projectile(const void* actor,const void* target,const void* projectile) noexcept {
 if(Sustained_Scale_Trace()&&actor&&target&&projectile){
  const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Scale shot: frame=%u id=%u actor=%u owner=%d target=%u enemy=%d\n",
   Read<unsigned>(mode,0x10),Read<unsigned>(projectile,0x50),Read<unsigned>(actor,0x50),
   Read<int>(actor,0x58),Read<unsigned>(target,0x50),Read<int>(target,0x58));
 }
 if(barrage_writer_actor!=0x3fffff&&actor&&Read<unsigned>(actor,0x50)==barrage_writer_actor)
  Trace_Barrage_Aim("launch",*engine::modes::Manager_Field<void*,0x38>(),actor,barrage_writer_actor,target?Read<unsigned>(target,0x50):0x3fffffu);
 if(rocket_trace&&actor)Trace_Rocket_Shot(actor,projectile,target);
 if(Barrage_Trace(projectile))Trace_Barrage("launch",projectile,target,nullptr,0,0,0,0);
 Trace_Mission_Contact("launch",target,projectile,0,0);
 if(ion_restore.Active&&actor&&projectile){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(ion_restore.Window(mode)){
   const auto id=Read<unsigned>(projectile,0x50);
   ion_restore.Tracked[id%ion_restore.Tracked.size()]=id;
   std::fprintf(stderr,"Fork ion spawn: frame=%u actor=%u target=%u projectile=%u type=%s pos=%.9g,%.9g,%.9g\n",
    Read<unsigned>(mode,0x10),Read<unsigned>(actor,0x50),target?Read<unsigned>(target,0x50):0x3fffff,
    id,Attack_Type_Name(projectile),Read<float>(projectile,0x78),Read<float>(projectile,0x7c),Read<float>(projectile,0x80));
  }
 }
 if(Ion_Probe()&&actor&&target&&projectile&&Read<int>(actor,0x58)==0&&!std::strcmp(Attack_Type_Name(actor),"Y-WING")){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  const auto* team=Read<const void*>(actor,0x2b0);
  const auto* data=Read<const void*>(projectile,0xe8);
  if(mode&&team&&data){
   ion_flight.Launch(team,actor,target,projectile,data);
   Record_Ion_Path(actor,target,projectile,data);
  }
  if(mode&&team&&data)std::fprintf(stderr,"Fork ion launch: frame=%u team=%u actor=%u shooter=%u projectile=%u type=%s target=%u aimed=%u\n",
   Read<unsigned>(mode,0x10),Read<unsigned>(team,0x50),Read<unsigned>(actor,0x50),Read<unsigned>(data,0x58),
   Read<unsigned>(projectile,0x50),Attack_Type_Name(projectile),Read<unsigned>(target,0x50),unsigned(Read<const void*>(data,8)==target));
 }
 if(Land_Contact_Enabled()&&actor&&target&&projectile){
  const auto* data=Read<const void*>(projectile,0xe8);
  if(data&&Read<unsigned>(data,0x58)==Read<unsigned>(actor,0x50)){
   std::fprintf(stderr,"Fork land shot: projectile=%u shooter=%u player=%d target=%u owner=%d\n",
    Read<unsigned>(projectile,0x50),Read<unsigned>(actor,0x50),Read<int>(actor,0x58),
    Read<unsigned>(target,0x50),Read<int>(target,0x58));
   std::fflush(stderr);
  }
 }
 if(!Fire_Enabled()||!actor||!target||!projectile)return;auto& state=Attack_State();
 if(fleet_trace.Target && Read<unsigned>(target,0x50)==fleet_trace.Target &&
    Read<int>(actor,0x58)==state.Player)++fleet_trace.Shots;
 const bool watch_volley=Volley_Enabled()&&!state.VolleyHit&&state.VolleyCount<64;
 if(state.DamageSeen||(state.FireSeen&&!watch_volley&&(!Damage_Enabled()||state.DamageCandidates>=64))||!state.Armed||!state.Entered||!state.Returned||!state.Accepted||!state.Released)return;
 if(actor!=state.Actor){
  if(Player_Actor_Ancestor(actor,state)&&state.ProducerCount<16){const unsigned shooter=Read<unsigned>(actor,0x50);bool seen=false;for(unsigned i=0;i<state.ProducerCount;++i)seen|=state.ProducerIds[i]==shooter;
   if(!seen){state.ProducerIds[state.ProducerCount++]=shooter;auto* parent=Read<const void*>(actor,0x2b0);auto* data=Read<const void*>(projectile,0xe8);
    std::fprintf(stderr,"Fork player child projectile diagnostic: selected=%u shooter=%u type=%s parent=%u target=%u projectile=%u native_shooter=%u exact_actor=0 proof_unchanged=1\n",state.ActorId,shooter,Attack_Type_Name(actor),parent?Read<unsigned>(parent,0x50):0x3fffff,Read<unsigned>(target,0x50),Read<unsigned>(projectile,0x50),data?Read<unsigned>(data,0x58):0x3fffff);std::fflush(stderr);
   }
  }
  return;
 }
 auto* data=Read<const void*>(projectile,0xe8);const unsigned native_shooter=data?Read<unsigned>(data,0x58):0x3fffff;
 const unsigned id=Read<unsigned>(projectile,0x50);const bool target_match=target==state.Target&&data&&Read<const void*>(data,8)==target;
 const bool registered=state.Registry&&id!=0x3fffff&&collision::Find_Object_By_Id(state.Registry,id)==projectile&&!(Read<unsigned char>(projectile,0x3a0)&2);
 if(!target_match||native_shooter!=state.ActorId||!registered){
  if(state.FireReports++<4){std::fprintf(stderr,"Fork space player fire unmatched: actor=%u expected_target=%u actual_target=%u projectile=%u native_shooter=%u target_match=%u registered=%u\n",state.ActorId,state.TargetId,Read<unsigned>(target,0x50),id,native_shooter,unsigned(target_match),unsigned(registered));std::fflush(stderr);}return;
 }
 if(watch_volley)state.VolleyIds[state.VolleyCount++]=id;
 // Later shots are bounded diagnostics only; the original first-shot proof stays fixed.
 if(Damage_Enabled()&&state.DamageCandidates<64){++state.DamageCandidates;std::fprintf(stderr,"Fork player damage candidate trace: actor=%u target=%u projectile=%u native_shooter=%u registered=1 source_match=1 target_match=1 notify_returned=1 first=%u ordinal=%u read_only=1 no_success=1\n",state.ActorId,state.TargetId,id,native_shooter,unsigned(!state.FireSeen),state.DamageCandidates);std::fflush(stderr);}
 if(state.FireSeen)return;
 state.FireSeen=true;state.Projectile=projectile;state.ProjectileId=id;
 std::fprintf(stderr,"Fork space player fire complete: actor=%u target=%u projectile=%u native_shooter=%u registered=1 source_match=1 target_match=1 notify_returned=1\n",state.ActorId,state.TargetId,id,native_shooter);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
}
// Only the already proven exact projectile may satisfy this separate gate.
void Observe_Space_Player_Projectile_Collision(const void* projectile,const void* hit_object,const void* component,const float* next,unsigned object_hit,unsigned terrain_hit) noexcept {
 if((object_hit||terrain_hit)&&Barrage_Trace(projectile))
  Trace_Barrage("collision",projectile,object_hit==1?hit_object:nullptr,next,object_hit,terrain_hit,0,0);
 if(auto* path=Find_Ion_Path(projectile);path&&next){
  const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  ++path->Queries;
  if(mode&&(path->Queries==1||object_hit==1||terrain_hit==1)){
   std::fprintf(stderr,"Fork ion collision: frame=%u projectile=%u shooter=%u target=%u queries=%u object=%u terrain=%u hit=%u component=%u pos=%.9g,%.9g,%.9g next=%.9g,%.9g,%.9g\n",
    Read<unsigned>(mode,0x10),path->Id,path->Shooter,path->Target,path->Queries,object_hit,terrain_hit,
    object_hit==1&&hit_object?Read<unsigned>(hit_object,0x50):0x3fffff,unsigned(object_hit==1&&component!=nullptr),
    Read<float>(projectile,0x78),Read<float>(projectile,0x7c),Read<float>(projectile,0x80),next[0],next[1],next[2]);
  }
 }
 if(ion_restore.Active&&projectile&&next){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  const unsigned id=Read<unsigned>(projectile,0x50);
  auto& tracked=ion_restore.Tracked[id%ion_restore.Tracked.size()];
  if((tracked==id||object_hit==1||terrain_hit==1)&&ion_restore.Window(mode)){
   std::fprintf(stderr,"Fork ion path: frame=%u projectile=%u initial=%u hit=%u terrain=%u pos=%.9g,%.9g,%.9g next=%.9g,%.9g,%.9g\n",
    Read<unsigned>(mode,0x10),id,unsigned(tracked==id),object_hit==1&&hit_object?Read<unsigned>(hit_object,0x50):0x3fffff,
    terrain_hit,Read<float>(projectile,0x78),Read<float>(projectile,0x7c),Read<float>(projectile,0x80),next[0],next[1],next[2]);
   if(tracked==id)tracked=0;
  }
 }
 if(!First_Projectile_Trace_Eligible(projectile)||!next)return;auto& state=Attack_State();if(state.CollisionTraces>=64)return;++state.CollisionTraces;
 const auto* data=Read<const void*>(projectile,0xe8);auto* type=Read<void*>(projectile,0x298);const unsigned actual=object_hit==1&&hit_object?Read<unsigned>(hit_object,0x50):0x3fffff;
 std::fprintf(stderr,"Fork first projectile collision trace: projectile=%u type=%s motion=%u object_hit=%u terrain_hit=%u actual=%u intended=%u same_target=%u component=%u data_target_match=%u current=%.6g,%.6g,%.6g next=%.6g,%.6g,%.6g ordinal=%u read_only=1 no_success=1\n",state.ProjectileId,Attack_Type_Name(const_cast<void*>(projectile)),type?Read<unsigned>(type,0x1fe8):0xffffffffu,object_hit,terrain_hit,actual,state.TargetId,unsigned(hit_object==state.Target),unsigned(component!=nullptr),unsigned(data&&Read<const void*>(data,8)==state.Target),double(Read<float>(projectile,0x78)),double(Read<float>(projectile,0x7c)),double(Read<float>(projectile,0x80)),double(next[0]),double(next[1]),double(next[2]),state.CollisionTraces);std::fflush(stderr);
}
// One area command on this squadron can create an object for every fighter.
static std::array<unsigned,3> ping_projectiles{};
static unsigned ping_count=0;
static unsigned ping_save_team=0x3fffff;
static bool Ping_Test(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="ping";
 return enabled;
}
void Observe_Scout_Reveal(const void* mode,int player,const void* script,const char* stage) noexcept {
 if(!Ping_Test()||!mode||mode!=*engine::modes::Manager_Field<void*,0x38>())return;
 const auto count=Read<int>(mode,0x190);
 auto** grids=Read<engine::visibility::Grid**>(mode,0x198);
 auto* grid=grids&&player>=0&&player<count?grids[player]:nullptr;
 const auto* name=script?reinterpret_cast<const game_stl::String*>(static_cast<const char*>(script)+0x68)->c_str():"none";
 std::fprintf(stderr,"Fork scout reveal: frame=%u player=%d stage=%s script=%s flag=%d timestamp=%d stack=",
     Read<unsigned>(mode,0x10),player,stage,name,grid?int(grid->Flag50):-1,grid?grid->Timestamp:-1);
 Trace_Ion_Stack();
}
void Observe_Ping_Command(const void* actor,const float* position) noexcept {
 if(!Ping_Test())return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(mode&&actor&&position)std::fprintf(stderr,"Fork ping command: frame=%u actor=%u owner=%d world=%.9g,%.9g,%.9g\n",
    Read<unsigned>(mode,0x10),Read<unsigned>(actor,0x50),Read<int>(actor,0x58),position[0],position[1],position[2]);
}
void Observe_Ping_Spawn(const void* actor,const void* object,int source) noexcept {
 if(!Ping_Test())return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode||!actor||!object)return;
 const unsigned ping_projectile=Read<unsigned>(object,0x50);
 if(ping_count<ping_projectiles.size())ping_projectiles[ping_count++]=ping_projectile;
 std::fprintf(stderr,"Fork ping spawn: frame=%u actor=%u id=%u owner=%d type=%s source=%d registered=%u pos=%.9g,%.9g,%.9g\n",
    Read<unsigned>(mode,0x10),Read<unsigned>(actor,0x50),ping_projectile,Read<int>(object,0x58),Attack_Type_Name(object),source,
    unsigned(collision::Find_Object_By_Id(Read<void*>(mode,0x18),ping_projectile)==object),
    Read<float>(object,0x78),Read<float>(object,0x7c),Read<float>(object,0x80));
}
void Observe_Space_Player_Projectile_Expiry(const void* projectile,const float* position,unsigned forced,unsigned elapsed,bool trigger,bool range_finished,float elapsed_value,float duration) noexcept {
 if(Barrage_Trace(projectile)){
  if(trigger)Trace_Barrage("expiry",projectile,nullptr,position,0,0,0,0);
  if(barrage_restart.Running){
   const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
   if(mode)std::fprintf(stderr,"Arena Barrage finish: frame=%u id=%u forced=%u trigger=%u range=%u age=%.9g duration=%.9g\n",
     Read<unsigned>(mode,0x10),Read<unsigned>(projectile,0x50),forced,unsigned(trigger),unsigned(range_finished),elapsed_value,duration);
  }
 }
 if(ping_count&&projectile){
  const unsigned ping_projectile=Read<unsigned>(projectile,0x50);
  if(std::find(ping_projectiles.begin(),ping_projectiles.begin()+ping_count,ping_projectile)!=ping_projectiles.begin()+ping_count){
  const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Fork ping expiry: frame=%u id=%u forced=%u elapsed=%u trigger=%u range=%u age=%.9g duration=%.9g\n",
     Read<unsigned>(mode,0x10),ping_projectile,forced,elapsed,unsigned(trigger),unsigned(range_finished),elapsed_value,duration);
  }
 }
 if(auto* path=Find_Ion_Path(projectile);path&&position){
  const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Fork ion expiry: frame=%u projectile=%u shooter=%u target=%u queries=%u forced=%u elapsed=%u trigger=%u range=%u age=%.9g duration=%.9g pos=%.9g,%.9g,%.9g\n",
   Read<unsigned>(mode,0x10),path->Id,path->Shooter,path->Target,path->Queries,forced,elapsed,unsigned(trigger),unsigned(range_finished),
   elapsed_value,duration,position[0],position[1],position[2]);
 }
 if(!First_Projectile_Trace_Eligible(projectile)||!position)return;auto& state=Attack_State();if(state.ExpiryTraces>=8)return;++state.ExpiryTraces;
 std::fprintf(stderr,"Fork first projectile expiry trace: projectile=%u type=%s forced=%u elapsed_argument=%u native_trigger=%u native_range_finished=%u elapsed_value=%.6g duration=%.6g position=%.6g,%.6g,%.6g read_only=1 no_success=1\n",state.ProjectileId,Attack_Type_Name(const_cast<void*>(projectile)),forced,elapsed,unsigned(trigger),unsigned(range_finished),double(elapsed_value),double(duration),double(position[0]),double(position[1]),double(position[2]));std::fflush(stderr);
}
// A negative refresh is separate from projectile damage and cannot count as a hit.
void Observe_Ion_Shield_Refresh(const void* object,float rate,float factor,float delta,float before,float after) noexcept {
 if(!Ion_Probe()||!object||Read<int>(object,0x58)!=1||
    std::strcmp(Attack_Type_Name(object),"TARTAN_PATROL_CRUISER"))return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(mode)std::fprintf(stderr,"Fork ion shield refresh: frame=%u actor=%u rate=%.9g factor=%.9g delta=%.9g before=%.9g after=%.9g\n",
    Read<unsigned>(mode,0x10),Read<unsigned>(object,0x50),rate,factor,delta,before,after);
}
// Record the native curve result once, including hits on the first update
// between load return and the restored team checkpoint.
void Observe_Ion_Damage_Route(const void* projectile,const void* victim,const char* step,unsigned cause,float amount) noexcept {
 const auto* path=Find_Ion_Path(projectile);
 if(!path||!victim)return;
 const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 std::fprintf(stderr,"Fork ion damage route: frame=%u projectile=%u shooter=%u owner=%d target=%u victim=%u step=%s cause=%u amount=%.9g\n",
  Read<unsigned>(mode,0x10),path->Id,path->Shooter,Read<int>(projectile,0x58),path->Target,
  Read<unsigned>(victim,0x50),step,cause,amount);
}
void Observe_Ion_Damage_Timing(const void* target,const void* source,int previous,int tick,int elapsed,float seconds,float factor,float damage) noexcept {
 if(!Ion_Probe()||!source||std::strcmp(Attack_Type_Name(target),"Y-WING"))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 std::fprintf(stderr,"Fork ion firepower: frame=%u member=%u projectile=%u previous=%d tick=%d elapsed=%d seconds=%.8g factor=%.8g damage=%.8g\n",
  Read<unsigned>(mode,0x10),Read<unsigned>(target,0x50),Read<unsigned>(source,0x50),previous,tick,elapsed,seconds,factor,damage);
}

static void Observe_Defend_Hit(const void* target) noexcept;
// Take_Damage supplies raw before/after values around its actual native writes.
void Observe_Space_Player_Damage(const void* target,const void* projectile,float hull_before,float hull_after,float shield_before,float shield_after,float hardpoint_before,float hardpoint_after,bool hardpoint_observed) noexcept {
 if(Sustained_Scale_Trace()&&target&&projectile&&(hull_after<hull_before||shield_after<shield_before||
    (hardpoint_observed&&hardpoint_after<hardpoint_before))){
  const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Scale damage: frame=%u id=%u victim=%u owner=%d hull=%.9g shield=%.9g component=%.9g\n",
   Read<unsigned>(mode,0x10),Read<unsigned>(projectile,0x50),Read<unsigned>(target,0x50),Read<int>(target,0x58),
   hull_before-hull_after,shield_before-shield_after,hardpoint_observed?hardpoint_before-hardpoint_after:0.f);
 }
 const unsigned watched=barrage_restart.Running?barrage_restart.Actor:barrage_writer_actor;
 if(watched!=0x3fffff&&target&&Read<unsigned>(target,0x50)==watched&&hull_after<hull_before){
  const auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Arena Barrage incoming: frame=%u actor=%u source=%u type=%s hp=%.9g,%.9g\n",
   Read<unsigned>(mode,0x10),watched,projectile?Read<unsigned>(projectile,0x50):0x3fffffu,
   projectile?Attack_Type_Name(projectile):"none",hull_before,hull_after);
 }
 if(Tracking_Defend_Cruiser(target)&&(shield_after!=shield_before||hull_after!=hull_before)){
  if(shield_after<shield_before)Observe_Defend_Hit(target);
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Fork cycle damage: frame=%u id=%u projectile=%u shield=%.9g,%.9g hull=%.9g,%.9g\n",
       Read<unsigned>(mode,0x10),Read<unsigned>(target,0x50),projectile?Read<unsigned>(projectile,0x50):0x3fffffu,
       shield_before,shield_after,hull_before,hull_after);
 }
 if(Ion_Probe()&&target&&Read<int>(target,0x58)==0&&hull_after<hull_before&&
    !std::strcmp(Attack_Type_Name(target),"Y-WING")){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  const auto* data=projectile?Read<const void*>(projectile,0xe8):nullptr;
  if(mode)std::fprintf(stderr,"Fork ion incoming: frame=%u member=%u shooter=%u projectile=%u type=%s aimed=%u hull=%.4f,%.4f\n",
   Read<unsigned>(mode,0x10),Read<unsigned>(target,0x50),data?Read<unsigned>(data,0x58):0,
   projectile?Read<unsigned>(projectile,0x50):0,projectile?Attack_Type_Name(projectile):"none",
   unsigned(data&&Read<const void*>(data,8)==target),hull_before,hull_after);
 }
 if(Ion_Probe()&&target&&Read<int>(target,0x58)==1&&shield_after<shield_before){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode)std::fprintf(stderr,"Fork ion shield damage: frame=%u target=%u source=%u type=%s shield=%.4f,%.4f\n",
   Read<unsigned>(mode,0x10),Read<unsigned>(target,0x50),projectile?Read<unsigned>(projectile,0x50):0,
   projectile?Attack_Type_Name(projectile):"none",shield_before,shield_after);
 }
 if(Ion_Probe()&&projectile&&target&&Read<int>(projectile,0x58)==0){
  const auto* data=Read<const void*>(projectile,0xe8);
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(data&&mode&&Read<const void*>(data,8)==target&&shield_after<shield_before&&
     !std::strcmp(Attack_Type_Name(projectile),"PROJ_ION_CANNON_MEDIUM_LASER_BLUE")){
   ion_hit_target=Read<unsigned>(target,0x50);
   ion_hit_frame=Read<unsigned>(mode,0x10);
  }
  if(data&&mode)std::fprintf(stderr,"Fork ion impact: frame=%u shooter=%u projectile=%u type=%s target=%u aimed=%u shield=%.4f,%.4f hull=%.4f,%.4f\n",
   Read<unsigned>(mode,0x10),Read<unsigned>(data,0x58),Read<unsigned>(projectile,0x50),Attack_Type_Name(projectile),Read<unsigned>(target,0x50),
   unsigned(Read<const void*>(data,8)==target),shield_before,shield_after,hull_before,hull_after);
 }
 if(rocket_trace&&target&&hull_before>hull_after)Trace_Rocket_Shot(nullptr,projectile,target,hull_before,hull_after);
 if(target&&hull_before>hull_after&&Barrage_Trace(projectile))
  Trace_Barrage("damage",projectile,target,nullptr,0,0,hull_before,hull_after);
 if(hull_before>hull_after)Trace_Mission_Contact("hit",target,projectile,hull_before,hull_after);
 if(Land_Contact_Enabled()&&target&&projectile&&hull_before>hull_after){
  const auto* data=Read<const void*>(projectile,0xe8);
  if(data){
   if(Read<int>(projectile,0x58)==land_sources.Player||Read<int>(target,0x58)==land_sources.Player)
    land_sources.LocalDamage=true;
   if(Withdraw_After_Loss()&&hull_before>0&&hull_after<=0&&Read<int>(target,0x58)==land_sources.Player&&
      Read<int>(projectile,0x58)!=land_sources.Player){
    for(unsigned i=0;i<land_sources.ForceCount;++i){
     auto& m=land_sources.Force[i];
     if(m.Id==Read<unsigned>(target,0x50)&&!m.Projectile)m.Projectile=Read<unsigned>(projectile,0x50);
    }
   }
   std::fprintf(stderr,"Fork land hit: projectile=%u shooter=%u player=%d target=%u owner=%d before=%.3f after=%.3f\n",
    Read<unsigned>(projectile,0x50),Read<unsigned>(data,0x58),Read<int>(projectile,0x58),
    Read<unsigned>(target,0x50),Read<int>(target,0x58),hull_before,hull_after);
   std::fflush(stderr);
  }
 }
 if((!Damage_Enabled()&&!Volley_Enabled())||!target||!projectile)return;auto& state=Attack_State();
 if(Byss_Formation()&&target==state.Target&&state.TargetId==Read<unsigned>(target,0x50)&&
    Read<unsigned>(target,0x54)==138&&hull_before>0.f&&hull_after<=0.f){
  auto* data=Read<const void*>(projectile,0xe8);
  std::fprintf(stderr,"Fork formation lethal damage: id=%u source=138 projectile=%u shooter=%u owner=%d hull=%.4f,%.4f\n",
    state.TargetId,Read<unsigned>(projectile,0x50),data?Read<unsigned>(data,0x58):0x3fffffu,
    Read<int>(projectile,0x58),hull_before,hull_after);
 }
 if(state.StationLeg&&state.Accepted&&state.Returned&&target==state.Target&&
    Read<unsigned>(target,0x50)==state.ScoutAnchorId&&
    (hull_after<hull_before||shield_after<shield_before||(hardpoint_observed&&hardpoint_after<hardpoint_before))){
  auto* data=Read<const void*>(projectile,0xe8);
  const unsigned shot=Read<unsigned>(projectile,0x50);
  if(data&&Read<int>(projectile,0x58)==state.Player&&Read<const void*>(data,8)==target&&
     collision::Find_Object_By_Id(state.Registry,shot)==projectile){
   static unsigned hits=0;
   if(++hits<=6||hits%100==0||hull_after<hull_before||(hardpoint_observed&&hardpoint_after<hardpoint_before))
    std::fprintf(stderr,"Fork station impact: target=%u projectile=%u shooter=%u hits=%u hull=%.4f,%.4f shield=%.4f,%.4f component=%u health=%.4f,%.4f\n",
      state.TargetId,shot,Read<unsigned>(data,0x58),hits,hull_before,hull_after,shield_before,shield_after,
      unsigned(hardpoint_observed),hardpoint_before,hardpoint_after);
   if(hits==1)engine::graphics::Request_Development_Stage_Capture();
   if(Save_Byss_Station()&&hardpoint_observed&&hardpoint_before>hardpoint_after&&hardpoint_after>0.f)
    damaged_station=state.TargetId;
  }
 }
 if(fleet_trace.Target && Read<unsigned>(target,0x50)==fleet_trace.Target &&
    (hull_after<hull_before||shield_after<shield_before||(hardpoint_observed&&hardpoint_after<hardpoint_before)))
  ++fleet_trace.Hits;
 if(!state.DamageSeen&&state.Armed&&state.Registry&&state.RawDamageTraces<32){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode&&Read<void*>(mode,0x18)==state.Registry){
   const unsigned source_id=Read<unsigned>(projectile,0x50);const bool source_registered=collision::Find_Object_By_Id(state.Registry,source_id)==projectile;
   auto* source_data=source_registered?Read<const void*>(projectile,0xe8):nullptr;const unsigned shooter=source_data?Read<unsigned>(source_data,0x58):0x3fffff;
   const bool first=state.FireSeen&&projectile==state.Projectile&&source_id==state.ProjectileId;
   if(first||(target==state.Target&&source_data&&shooter==state.ActorId)){
    ++state.RawDamageTraces;std::fprintf(stderr,"Fork raw player damage trace: actor=%u intended=%u actual=%u projectile=%u native_shooter=%u first=%u fire_seen=%u source_registered=%u data_target_match=%u hull=%.6g,%.6g shield=%.6g,%.6g hardpoint_observed=%u hardpoint=%.6g,%.6g ordinal=%u read_only=1 no_success=1\n",state.ActorId,state.TargetId,Read<unsigned>(target,0x50),source_id,shooter,unsigned(first),unsigned(state.FireSeen),unsigned(source_registered),unsigned(source_data&&Read<const void*>(source_data,8)==state.Target),double(hull_before),double(hull_after),double(shield_before),double(shield_after),unsigned(hardpoint_observed),double(hardpoint_before),double(hardpoint_after),state.RawDamageTraces);std::fflush(stderr);
   }
  }
 }
 if(state.DamageSeen||!state.FireSeen||target!=state.Target||!state.Registry)return;
 const unsigned actual_id=Read<unsigned>(projectile,0x50);
 if(collision::Find_Object_By_Id(state.Registry,state.TargetId)!=target||collision::Find_Object_By_Id(state.Registry,actual_id)!=projectile)return;
 auto* data=Read<const void*>(projectile,0xe8);if(!data||Read<unsigned>(data,0x58)!=state.ActorId||Read<const void*>(data,8)!=target)return;
 auto decrease=[](float before,float after){return std::isfinite(before)&&std::isfinite(after)&&before>after;};
 if(!decrease(hull_before,hull_after)&&!decrease(shield_before,shield_after)&&!(hardpoint_observed&&decrease(hardpoint_before,hardpoint_after)))return;
 if(Volley_Enabled()&&!state.VolleyHit){
  for(unsigned i=0;i<state.VolleyCount;++i)if(state.VolleyIds[i]==actual_id){
   state.VolleyHit=true;
   std::fprintf(stderr,"Fork battle volley hit: actor=%u target=%u projectile=%u ordinal=%u hull=%.6g,%.6g shield=%.6g,%.6g hardpoint=%.6g,%.6g hardpoint_observed=%u\n",
     state.ActorId,state.TargetId,actual_id,i+1,double(hull_before),double(hull_after),double(shield_before),double(shield_after),
     double(hardpoint_before),double(hardpoint_after),unsigned(hardpoint_observed));
   std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();break;
  }
 }
 if(!Damage_Enabled())return;
 if(projectile!=state.Projectile||actual_id!=state.ProjectileId){
  if(state.DamageOtherHits++<16){std::fprintf(stderr,"Fork later player damage trace: actor=%u target=%u projectile=%u native_shooter=%u registered=1 source_match=1 target_match=1 damage_decreased=1 first_projectile=%u hull=%.6g,%.6g shield=%.6g,%.6g hardpoint_observed=%u hardpoint=%.6g,%.6g read_only=1 no_success=1\n",state.ActorId,state.TargetId,actual_id,Read<unsigned>(data,0x58),state.ProjectileId,double(hull_before),double(hull_after),double(shield_before),double(shield_after),unsigned(hardpoint_observed),double(hardpoint_before),double(hardpoint_after));std::fflush(stderr);}return;
 }
 state.DamageSeen=true;
 std::fprintf(stderr,"Fork space player damage complete: actor=%u target=%u projectile=%u native_shooter=%u registered=1 source_match=1 target_match=1 damage_decreased=1 hull=%.6g,%.6g shield=%.6g,%.6g hardpoint_observed=%u hardpoint=%.6g,%.6g\n",state.ActorId,state.TargetId,state.ProjectileId,Read<unsigned>(data,0x58),double(hull_before),double(hull_after),double(shield_before),double(shield_after),unsigned(hardpoint_observed),double(hardpoint_before),double(hardpoint_after));std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
}
namespace {
// Return to another idle cruiser through the same bound arrow keys used for
// scouting. Keep only its ID across frames. The original scout may be gone.
Attack_Probe& Fleet_Navigation() {
    static Attack_Probe navigation;
    return navigation;
}
bool Fleet_View_Ready(void* mode,unsigned updates,bool restored,unsigned required,bool combat,bool gravity,bool track_only=false,const char* required_type=nullptr) {
    auto& navigation=Fleet_Navigation();
    static unsigned target=0x3fffff, stopped=0;
    static bool ready=false;
    if(ready) return true;
    // While following a recharging squadron its lead member may change.
    // Keep the calibrated keys, but center on the current survivor.
    if(required!=0x3fffff && target!=0x3fffff && required!=target){
        Pan_Attack_Camera(navigation,0);
        target=0x3fffff;
        stopped=0;
    }
    if(Modifiers()) {Pan_Attack_Camera(navigation,0);return false;}
    auto* registry=Read<void*>(mode,0x18);
    const auto& attack=Attack_State();
    if(!restored&&registry!=attack.Registry) throw std::runtime_error("Battle changed during fleet navigation");
    const int player=restored?leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>()):attack.Player;
    if(target==0x3fffff) {
        auto* movement=Slot<void*(*)(void*)>(mode,69)(mode);
        if(!movement) return false;
        for(int i=0,count=Read<int>(registry,0x68);i<count;++i) {
            auto* candidate=leaf::Cached_List_Element_At_Entry(registry,i);
            if(!candidate || Read<int>(candidate,0x58)!=player ||
               (required!=0x3fffff && Read<unsigned>(candidate,0x50)!=required) ||
               (restored&&required==0x3fffff&&::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(candidate))) ||
               Read<unsigned>(candidate,0x50)==attack.ActorId || (Read<unsigned char>(candidate,0x3a0)&2) ||
               (!combat&&(!leaf::Can_Move_Object_PU(movement,candidate)||leaf::GameObjectClass_Has_Active_Orders_OI(candidate))) ||
               std::strcmp(Attack_Type_Name(candidate),required_type?required_type:Ion_Probe()?"Y-WING":Wing_Probe()?"X-WING":gravity?"INTERDICTOR_CRUISER":(Base_Turbo_Probe()||Turbo_Load_Enabled())?"CORELLIAN_GUNBOAT":"TARTAN_PATROL_CRUISER")) continue;
            target=Read<unsigned>(candidate,0x50);
            std::fprintf(stderr,"Fork fleet camera begin: first=%u anchor=%u owner=%d update=%u\n",
                         attack.ActorId,target,player,updates);
            std::fflush(stderr);
            break;
        }
        if(target==0x3fffff) return false;
    }
    auto* ship=collision::Find_Object_By_Id(registry,target);
    if(!ship || (Read<unsigned char>(ship,0x3a0)&2)) {
        Pan_Attack_Camera(navigation,0);
        throw std::runtime_error("Fleet camera lost its cruiser");
    }
    // The camera looks down negative view Z. Behind it the perspective
    // divide reverses screen directions. A held key is timed by renders,
    // so replaying a fixed number of simulation ticks can miss the fleet.
    RECT client{};
    GetClientRect(Current().Window,&client);
    float x=0,y=0;
    bool behind=false;
    leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(ship)+0x78,&x,&y,&behind);
    static bool returning=false;
    if(behind && !returning) {
        returning=true;
        stopped=0;
        std::fprintf(stderr,"Fork fleet camera behind: anchor=%u x=%.2f y=%.2f key=%u update=%u\n",
                     target,double(x*client.right),double(y*client.bottom),unsigned(VK_DOWN),updates);
        std::fflush(stderr);
    }
    if(returning) {
        // Continue past the near plane before measuring motion. The first
        // forward-facing projection may still be arbitrarily far below the HUD.
        if(behind || !std::isfinite(y) || y>1.1f) {
            Pan_Attack_Camera(navigation,VK_DOWN);
            return false;
        }
        Pan_Attack_Camera(navigation,0);
        navigation.PanSample=0;
        navigation.PanSampleStarted=0;
        navigation.PanWaitUntil=updates+4;
        returning=false;
        std::fprintf(stderr,"Fork fleet camera forward: anchor=%u x=%.2f y=%.2f update=%u\n",
                     target,double(x*client.right),double(y*client.bottom),updates);
        std::fflush(stderr);
        return false;
    }
    if(!std::isfinite(x)||!std::isfinite(y)) throw std::runtime_error("Invalid fleet projection");
    const float pixel[]{x*client.right,y*client.bottom};
    // Reuse the calibration but aim near the center, leaving space for a move.
    unsigned key=Scout_Pan_Key(navigation,pixel,client,updates,true);
    // The restored arena camera can start behind the ship. Near the projection
    // plane a vertical pan also moves X, invalidating the first calibration.
    static const bool arena_reader=engine::development::Background()&&
        engine::development::Environment("EAW_FORK_ARENA_READER")=="1";
    const bool outside=pixel[0]<400 || pixel[0]>client.right-60 || pixel[1]<130 || pixel[1]>client.bottom*.6f-20;
    if(arena_reader&&navigation.PanSample==4){
        static unsigned measured=0,anchor=0,held=0;
        static float previous[2]{};
        static bool recentered=false;
        // On a moving anchor the two horizontal calibration samples can
        // point the same way. Use the existing fixed arena orientation
        // immediately instead of waiting for a stalled or offscreen pan.
        static const bool idle_reader=engine::development::Environment("EAW_FORK_ARENA_IDLE")=="1";
        if(idle_reader&&!recentered&&navigation.PanMotion[2][0]*navigation.PanMotion[3][0]>=0.f){
            recentered=true;
            std::fprintf(stderr,"Arena idle camera: anchor=%u left=%.6f right=%.6f update=%u\n",
                         target,navigation.PanMotion[2][0],navigation.PanMotion[3][0],updates);
        }
        // A moving cruiser can invalidate the initial key measurements. If the
        // calibrated pan settles outside the HUD play area, resume with the
        // same fixed-orientation controls used after a stalled arena pan.
        if(!recentered&&!key&&!navigation.Held&&outside&&stopped&&updates-stopped>=4&&
           engine::development::Environment("EAW_FORK_DEFEND_CONTACT")=="1"){
            std::fprintf(stderr,"Arena camera offscreen: anchor=%u x=%.2f y=%.2f update=%u\n",
                         target,double(pixel[0]),double(pixel[1]),updates);
            recentered=true;
            stopped=0;
        }
        if(recentered){
            // The arena uses a fixed camera orientation. Center horizontally
            // first so the next vertical measurement has little perspective drift.
            key=pixel[0]>client.right*.55f?VK_RIGHT:pixel[0]<client.right*.48f?VK_LEFT:
                pixel[1]<client.bottom*.36f?VK_UP:pixel[1]>client.bottom*.44f?VK_DOWN:0;
        }
        if(anchor!=target||held!=key||updates>=measured+24){
            if(anchor==target&&held==key&&key&&std::abs(pixel[0]-previous[0])<1.f&&
               std::abs(pixel[1]-previous[1])<1.f){
                Pan_Attack_Camera(navigation,0);
                navigation.PanSample=navigation.PanSampleStarted=0;
                navigation.PanWaitUntil=updates+4;
                recentered=true;held=0;stopped=0;
                std::fprintf(stderr,"Arena camera recalibration: anchor=%u update=%u\n",target,updates);
                return false;
            }
            measured=updates;anchor=target;held=key;
            previous[0]=pixel[0];previous[1]=pixel[1];
        }
    }
    if(updates%120==0) {
        std::fprintf(stderr,"Fork fleet camera pan: anchor=%u x=%.2f y=%.2f key=%u update=%u\n",
                     target,double(pixel[0]),double(pixel[1]),key,updates);
        std::fflush(stderr);
    }
    if(key || navigation.Held) {Pan_Attack_Camera(navigation,key);stopped=0;return false;}
    if(navigation.PanSample<4) return false;
    if(!stopped) stopped=updates;
    if(track_only||updates-stopped<4) return false;
    if(outside)throw std::runtime_error("Fleet remains offscreen after panning");
    std::fprintf(stderr,"Fork fleet camera ready: anchor=%u x=%.2f y=%.2f update=%u\n",
                 target,double(pixel[0]),double(pixel[1]),updates);
    std::fflush(stderr);
    ready=true;
    return true;
}
}
namespace {
// Exercise the bound Stop key while the selected ship is moving. A successful
// enqueue alone cannot prove that the command reached the simulation.
struct StopProbe {
 unsigned Phase=0, Sent=0, Idle=0;
 // Use the hotkey handlers directly for modified commands. Do not change
 // keyboard state on the desktop. Check the simulation list after dispatch.
 bool Group(Orders_Probe& order,unsigned updates){
  if(updates<Sent+6)return true;
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  auto* registry=Read<leaf_c::Entry72Owner*>(mode,0x18);
  const int player=Read<int>(order.Unit,0x58);
  const auto* list=leaf_c::Entry72_At(registry,player);
  const int selected=Read<int>(list,0x30);
  const auto* head=reinterpret_cast<const char*>(list)+8;
  const auto* node=Read<const void*>(head,8);
  bool contains=false;
  for(int i=0;i<selected&&node&&node!=head;++i,node=Read<const void*>(node,8)){
   if(Read<const void*>(node,0x18)==static_cast<const char*>(order.Unit)+0x18)contains=true;
  }
  const unsigned group=Read<unsigned char>(order.Unit,0x331);
  std::fprintf(stderr,"Fork group state: step=%u actor=%u group=%u selected=%d contains=%u update=%u\n",
               Phase-4,order.Id,group,selected,unsigned(contains),updates);
  std::fflush(stderr);
  if(!contains || (Phase>4&&group!=1) || ((Phase==6||Phase==7)?selected<2:selected!=1))
   throw std::runtime_error("Unexpected tactical selection during group commands");
  if(Phase==8){
   engine::graphics::Request_Development_Stage_Capture();
   Phase=9;order.Started=updates;order.Phase=4;order.Orders=false;order.MotionCaptured=false;
   return true;
  }
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const auto count=queue->Count;
  int expected=ControlGroupEventClass::kEventType;
  if(Phase==5){
   expected=SelectAllEventClass::kEventType;
   if(!leaf::Select_All_Command_XN())throw std::runtime_error("Select All found no eligible ships");
  }else if(Phase==6){
   expected=StopMovementEventClass::kEventType;
   leaf::Queue_Selection_And_Play_Sound_YC();
  }else leaf::Select_Control_Group_TL(engine::ui::HUD_Field<void,0>(),1,Phase==4,0);
  auto* event=queue->Last;
  if(queue->Count!=count+1||!event||event->Type!=expected||event->PlayerID!=player||!event->Unknown_Slot_7())
   throw std::runtime_error("Missing scheduled selection command");
  Sent=updates;++Phase;
  return true;
 }
 float Position[2]{};
 bool Run(Orders_Probe& order,unsigned updates){
  if(Phase==9)return false;
  if(Modifiers())return true;
  if(Phase>=4)return Group(order,updates);
  auto* unit=static_cast<GameObjectClass*>(order.Unit);
  const auto* pos=reinterpret_cast<const float*>(static_cast<char*>(order.Unit)+0x78);
  const bool moving=leaf::GameObjectClass_Has_Active_Orders_OI(unit);
  const float remaining=std::sqrt(Distance2(pos,order.Target));
  if(!::gameobject::Has_Selection_Flag(unit)||remaining<100.f)
   throw std::runtime_error("Stop probe lost selection or reached its destination");
  if(Phase==0){
   if(!moving||Distance2(pos,order.Start)<40.f*40.f)return true;
  }else{
   if(updates<=Sent+5||moving){Idle=0;return true;}
   if(!Idle||Distance2(pos,Position)>1.f){
    Idle=updates;std::memcpy(Position,pos,sizeof Position);return true;
   }
   if(updates<Idle+6)return true;
   std::fprintf(stderr,"Fork stop idle: step=%u id=%u remaining=%.2f update=%u\n",Phase,order.Id,remaining,updates);
   if(Phase==3){
    Phase=4;return Group(order,updates);
   }
  }
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const auto count=queue->Count;
  unsigned key=0;
  if(Phase==0){
   auto* settings=player_profile::Field<void>(&PlayerProfileClass::KeySettings);
   for(key=1;key<256;++key)if(leaf::Find_Key_Binding_BZ(settings,key)==0x10)break;
   if(key==256)throw std::runtime_error("No unmodified tactical Stop binding");
   std::fprintf(stderr,"Fork stop hotkey: key=%u id=%u moving=1 remaining=%.2f update=%u\n",key,order.Id,remaining,updates);
   std::fflush(stderr);
   SendMessageA(Current().Window,WM_KEYDOWN,key,1);
   SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);
  }else if(Phase==1){
   key=VK_F5;SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);
  }else leaf::Queue_Selection_And_Play_Sound_YC();
  auto* event=queue->Last;
  if(queue->Count!=count+1||!event||event->Type!=StopMovementEventClass::kEventType||
     event->PlayerID!=Read<int>(unit,0x58)||!event->Unknown_Slot_7())
   throw std::runtime_error("Stop did not queue a scheduled event for the current player");
  Sent=updates;Idle=0;++Phase;
  std::fprintf(stderr,"Fork stop queued: step=%u key=%u type=%d player=%d update=%u\n",Phase,key,event->Type,event->PlayerID,updates);
  std::fflush(stderr);
  return true;
 }
};
Orders_Probe first_orders,land_orders;

// The retained Bothawui orders check has a clear cursor over an obstructed
// footprint. Follow the planned path, then require a separate unobstructed move.
void Trace_Flight_View(const char* phase,void* unit);
struct ClearanceProbe {
 const void* Unit=nullptr;
 unsigned Leg=0;
 float Last[2]{};
 bool HasPath=false;

 void Queued(const Orders_Probe& state,const events::Event_Queue& queue,int before,unsigned updates,bool facing){
  const auto* event=queue.Last;
  const int type=facing?MoveToRayFacingEventClass::kEventType:MoveToRayEventClass::kEventType;
  if(queue.Count!=before+1||!event||event->Type!=type||event->PlayerID!=Read<int>(state.Unit,0x58))
   throw std::runtime_error("Expected one player ray order");
  float x,y;
  if(facing){
   const auto* move=static_cast<const MoveToRayFacingEventClass*>(event);
   x=move->Field_0x54;y=move->Field_0x58;
  }else{
   const auto* move=static_cast<const MoveToRayEventClass*>(event);
   x=move->Float_54;y=move->Float_58;
  }
  Unit=state.Unit;
  HasPath=false;
  std::fprintf(stderr,"Fork clearance queued: leg=%u actor=%u player=%d type=%d projected=%.3f,%.3f target=%.3f,%.3f update=%u\n",
               ++Leg,state.Id,event->PlayerID,event->Type,state.Target[0],state.Target[1],x,y,updates);
  std::fflush(stderr);
 }

 bool Check(Orders_Probe& state,const float* position,bool active,unsigned updates,bool solo){
  if(!Unit||active)return false;
  if(!HasPath)throw std::runtime_error("No path recorded for the clearance order");
  if(!state.IdleSince){state.IdleSince=updates;state.Tick=GetTickCount();}
  if(updates<state.IdleSince+2||GetTickCount()-state.Tick<100)return true;
  const float endpoint=Distance2(position,Last);
  std::fprintf(stderr,"Fork clearance heading: leg=%u actor=%u angle=%.5f\n",Leg,state.Id,Read<float>(state.Unit,0x8c));
  std::fprintf(stderr,"Fork clearance idle: leg=%u actor=%u position=%.3f,%.3f endpoint=%.3f requested=%.3f update=%u\n",
               Leg,state.Id,position[0],position[1],std::sqrt(endpoint),std::sqrt(Distance2(position,state.Target)),updates);
  std::fflush(stderr);
  if(!(endpoint<=625.f))throw std::runtime_error("Cruiser missed the planned endpoint");
  Unit=nullptr;
  if(solo||Leg==2)return false; // The ordinary 25-unit check still uses the clicked target.
  Trace_Flight_View("writer_idle",state.Unit);
  engine::graphics::Request_Development_Stage_Capture();
  state.Phase=4;state.IdleSince=0;state.Orders=false;state.MotionCaptured=false;
  return true;
 }
};
ClearanceProbe clearance;
}
void Observe_Space_Stop(const void* object,const float* start,float heading,const float* goal,
                        unsigned used,unsigned limit,bool aligned,bool found,const Space_Stop_Trial& trial){
 if(!clearance.Unit||clearance.Unit!=object)return;
 std::fprintf(stderr,"Fork space stop: leg=%u start=%.3f,%.3f heading=%.6f goal=%.3f,%.3f used=%u limit=%u aligned=%u speed=%.4f cruise=%.4f candidates=%u clear=%u queued=%u predecessor=%d found=%u\n",
              clearance.Leg,start[0],start[1],heading,goal[0],goal[1],used,limit,unsigned(aligned),
              trial.InitialSpeed,trial.CruiseSpeed,trial.Candidates,trial.Cleared,trial.Queued,trial.Predecessor,unsigned(found));
 std::fflush(stderr);
}
void Observe_Space_Path(const void* object,const float* goal,const float* last,unsigned keys,unsigned attempt,float distance_factor){
 if(!clearance.Unit||clearance.Unit!=object)return;
 const auto a=pathfinding::Quantize_Space_Search_Cell(goal,0);
 const auto b=pathfinding::Quantize_Space_Search_Cell(last,0);
 std::copy_n(last,2,clearance.Last);
 clearance.HasPath=true;
 std::fprintf(stderr,"Fork space path: leg=%u goal=%.3f,%.3f last=%.3f,%.3f keys=%u attempt=%u cell=%d,%d end_cell=%d,%d distance_factor=%.3f\n",
              clearance.Leg,goal[0],goal[1],last[0],last[1],keys,attempt,a.X,a.Y,b.X,b.Y,distance_factor);
 std::fflush(stderr);
}
void Observe_Space_Destination(const void* object,const float* center,const float* result,
                                unsigned ring,float radius,unsigned mask,unsigned blocked){
 if(!clearance.Unit||clearance.Unit!=object)return;
 std::fprintf(stderr,"Fork space destination: leg=%u center=%.3f,%.3f assigned=%.3f,%.3f ring=%u radius=%.3f mask=%u blocked=%u\n",
              clearance.Leg,center[0],center[1],result[0],result[1],ring,radius,mask,blocked);
 std::fflush(stderr);
}
unsigned Arrived_Space_Unit() noexcept {
 return first_orders.Phase==8 ? first_orders.Id : 0x3fffff;
}
namespace {
bool Flight_Probe() {
 static const bool enabled=engine::development::Background() &&
     engine::development::Environment("EAW_FORK_TACTICAL_FLIGHT")=="1";
 return enabled;
}

bool Flight_Trace(){
 static const bool enabled=Flight_Probe()&&engine::development::Environment("EAW_FORK_FLIGHT_TRACE")=="1";
 return enabled;
}
// Report the controller and the actual projection separately. A successful
// world-space arrival alone cannot tell us whether the view survived a load.
void Trace_Flight_View(const char* phase,void* unit){
 if(!Flight_Trace())return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto* controller=Slot<void*(*)(void*)>(mode,61)(mode);
 auto* scene=Read<void*>(mode,0x90);
 float x=0,y=0;
 bool behind=false;
 if(!controller||!scene)throw std::runtime_error("Tactical checkpoint lost the camera");
 leaf::Project_World_Point_BW(scene,static_cast<char*>(unit)+0x78,&x,&y,&behind);
 if(behind||!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Invalid tactical projection");
 const auto* settings=engine::camera::Tactical_Settings(engine::camera::Tactical_Kind::Space);
 std::fprintf(stderr,"Fork flight view: phase=%s frame=%u id=%u center=%.6f,%.6f pitch=%.6f yaw=%.6f distance=%.6f fov=%.6f locked=%u pixel=%.3f,%.3f limits=%.3f,%.3f,%.3f\n",
              phase,Read<unsigned>(mode,0x10),Read<unsigned>(unit,0x50),Read<float>(controller,0x18),
              Read<float>(controller,0x1c),Read<float>(controller,0x10),Read<float>(controller,0x14),
              Read<float>(controller,0x30),Read<float>(controller,0x44),unsigned(Read<unsigned char>(controller,0x10e)),
              x*1280.f,y*720.f,settings->DistanceMin,settings->DistanceDefault,settings->DistanceMax);
}
// Use the native mode frame so pauses and extra renders do not move the
// comparison point. Only the verifier compares the two processes' samples.
void Trace_Flight_Pose(void* unit,unsigned id,unsigned frame,bool active){
 if(!Flight_Trace())return;
 static unsigned last=0;
 if(last==frame)return;
 last=frame;
 std::fprintf(stderr,"Fork flight pose: id=%u frame=%u active=%u x=%.6f y=%.6f z=%.6f angle=%.6f\n",
              id,frame,unsigned(active),Read<float>(unit,0x78),Read<float>(unit,0x7c),
              Read<float>(unit,0x80),Read<float>(unit,0x8c));
}
// Never reconstruct an order from the evidence file. Hold all new input
// until the loaded unit settles. Only its ID survives for the next click.
unsigned settled_cruiser=0x3fffff;
struct Restored_Order {
 unsigned Id=0x3fffff, Frame=0, Idle=0, Sample=0;
 unsigned Limit=900;
} flight;

Orders_Probe& Checkpoint_Order() {
 static const bool land=engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1";
 return land?land_orders:first_orders;
}
}
bool Turbo_Save_Enabled(){
 static const bool enabled=Flight_Trace()&&engine::development::Environment("EAW_FORK_TURBO_SAVE")=="save";
 return enabled;
}

bool Turbo_Load_Enabled(){
 static const bool enabled=Flight_Trace()&&engine::development::Environment("EAW_FORK_TURBO_SAVE")=="load";
 return enabled;
}

bool Await_Restored_Order(void* mode) {
 if(flight.Id==0x3fffff)return false;
 const unsigned frame=Read<unsigned>(mode,0x10);
 if(frame<flight.Frame||frame-flight.Frame>(Turbo_Load_Enabled()?1800u:flight.Limit))
  throw std::runtime_error("Loaded movement did not settle before the tactical deadline");
 auto* unit=collision::Find_Object_By_Id(Read<void*>(mode,0x18),flight.Id);
 if(!unit||(Read<unsigned char>(unit,0x3a0)&2))
  throw std::runtime_error("Loaded moving unit disappeared");
 const bool active=leaf::GameObjectClass_Has_Active_Orders_OI(unit);
 Trace_Flight_Pose(unit,flight.Id,frame,active);
 if(active)flight.Idle=0;
 else if(!flight.Idle)flight.Idle=frame;
 const bool settled=!active && frame-flight.Idle>=2;
 if(settled || (active && frame>=flight.Sample+30)){
  flight.Sample=frame;
  std::fprintf(stderr,"Fork restored movement %s: id=%u frame=%u active=%u x=%.6f y=%.6f\n",
      settled?"settled":"sample",flight.Id,frame,unsigned(active),Read<float>(unit,0x78),Read<float>(unit,0x7c));
  std::fflush(stderr);
 }
 if(!settled)return true;
 if(Flight_Trace() || (Flagship_Restore_Enabled() && !Scout_Enabled() &&
    !std::strcmp(Attack_Type_Name(unit),"TARTAN_PATROL_CRUISER"))){
  Trace_Flight_View("restored_idle",unit);
  settled_cruiser=flight.Id;
 }
 flight={};
 engine::graphics::Request_Development_Stage_Capture();
 return false;
}

bool Transport_Checkpoint_Enabled(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_TRANSPORT_CHECKPOINT")=="1";
 return enabled;
}

bool Transport_Resave_Enabled(){return Resave_Mode()!=TransportResave::Off;}

// Reacquire every pointer in the current mode. Only the craft identities,
// containment and health cross the process boundary as observations.
void Trace_Transport_Checkpoint(void* mode,int player,bool loaded){
 auto* registry=Read<void*>(mode,0x18);
 auto* movement=Slot<void*(*)(void*)>(mode,69)(mode);
 if(!movement||!registry||player!=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>()))
  throw std::runtime_error("Missing local player at transport checkpoint");
 void* craft[5]{};
 unsigned count=0,passengers=0,station=0x3fffff;
 const auto* phase=loaded?"loaded":"saved";
 const int n=Read<int>(registry,0x68);
 for(int i=0;i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned>(unit,0x3a0)&2)||Read<void*>(unit,0x2b0))continue;
  const auto id=Read<unsigned>(unit,0x50);
  if(Read<int>(unit,0x58)!=player){
   if(!std::strcmp(Attack_Type_Name(unit),"UNDERWORLD_STAR_BASE_2"))station=id;
   continue;
  }
  if(!leaf::Can_Move_Object_PU(movement,unit))continue;
  if(count==5||std::strcmp(Attack_Type_Name(unit),"IMPERIAL_LANDING_CRAFT"))
   throw std::runtime_error("Expected only landing craft at transport checkpoint");
  craft[count++]=unit;
  std::fprintf(stderr,"Fork checkpoint craft: phase=%s id=%u source=%u hull=%.6f x=%.6f y=%.6f z=%.6f\n",
   phase,id,Read<unsigned>(unit,0x54),Read<float>(unit,0x5c),Read<float>(unit,0x78),Read<float>(unit,0x7c),Read<float>(unit,0x80));
 }
 for(int i=0;i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned>(unit,0x3a0)&2))continue;
  auto* parent=Read<void*>(unit,0x2b0);
  if(!parent||std::find(craft,craft+count,parent)==craft+count)continue;
  ++passengers;
  std::fprintf(stderr,"Fork checkpoint passenger: phase=%s id=%u parent=%u owner=%d type=%s hull=%.6f\n",
   phase,Read<unsigned>(unit,0x50),Read<unsigned>(parent,0x50),Read<int>(unit,0x58),Attack_Type_Name(unit),Read<float>(unit,0x5c));
 }
 if(!count||!passengers)throw std::runtime_error("Empty transport checkpoint");
 if(loaded){
  loaded_craft_count=count;
  auto& observer=Attack_State();
  observer.Player=player;
  observer.Registry=registry;
  observer.TargetId=station;
  // Lost companies stay in the suspended galaxy until battle cleanup.
  // Keep their IDs in the postbattle observer to detect resurrection.
  Battle_Roster().Track_Companies(craft,count,player);
 }
 std::fprintf(stderr,"Fork checkpoint fleet: phase=%s craft=%u passengers=%u station=%u\n",phase,count,passengers,station);
 std::fflush(stderr);
}

void Track_Checkpoint_Companies(const unsigned* ids,unsigned count){
 if(!Transport_Restore())return;
 auto& roster=Battle_Roster();
 for(unsigned i=0;i<count;++i)roster.Track_Id(ids[i]);
 if(roster.count!=count)throw std::runtime_error("Inconsistent suspended company roster");
}

void Trace_Byss_Station(void* station,const char* phase,unsigned frame){
 if(!station||std::strcmp(Attack_Type_Name(station),"EMPIRE_STAR_BASE_2")||Read<int>(station,0x58)!=1)
  throw std::runtime_error("Expected the defending Byss station");
 auto* list=Read<void*>(station,0x2d0);
 auto* combat=Read<void*>(station,0xf0);
 if(!combat||!list||Read<int>(list,0x10)<1||Read<int>(list,0x10)>256||!Read<void**>(list,8))
  throw std::runtime_error("Invalid saved Byss hardpoints");
 std::fprintf(stderr,"Fork siege state: phase=%s frame=%u id=%u hull=%.6f shield=%.6f\n",phase,frame,
   Read<unsigned>(station,0x50),Read<float>(station,0x5c),Read<float>(combat,0xfc));
 for(int i=0;i<Read<int>(list,0x10);++i){
  auto* point=Read<void**>(list,8)[i];
  auto* type=point?Read<void*>(point,0x20):nullptr;
  if(type&&Read<unsigned char>(type,0x4d))
   std::fprintf(stderr,"Fork siege hardpoint: phase=%s index=%d name=%s health=%.6f\n",
    phase,i,static_cast<const game_stl::String*>(type)->c_str(),Read<float>(point,0x28));
 }
 std::fflush(stderr);
}
namespace {
unsigned aura_actor=0x3fffff,restored_hero_id=0x3fffff;
}
unsigned Tactical_Save_Unit() {
 if(Ping_Test())return ping_save_team;
 if(Ion_Probe())return ion_save_team;
 static const bool base_writer=Power_Probe()&&engine::development::Environment("EAW_FORK_BASE_POWER")=="save";
 if(base_writer){
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  return paired.Cast&&Read<unsigned>(mode,0x10)>=paired.Cast+45?paired.Actor:0x3fffff;
 }
 if(Aura_Checkpoint())return aura_actor;
 if(Save_Byss_Station())return damaged_station;
 if(Transport_Checkpoint_Enabled())return checkpoint_craft;
 if(Flight_Probe() && Checkpoint_Order().Phase==7){
  const auto& order=Checkpoint_Order();
  // Sample well into the path, after the approach has started turning.
  // Keep the original early checkpoint for other donors and land.
  if(Flight_Trace()&&clearance.Leg==1){
   static bool ready=false;
   const auto* position=reinterpret_cast<const float*>(static_cast<char*>(order.Unit)+0x78);
   if(!ready && Distance2(position,order.Start)<order.Distance*((Turbo_Save_Enabled()||Power_Probe())?0.025f:0.4f))return 0x3fffff;
   ready=true;
  }
  return order.Id;
 }
 return Arrived_Space_Unit();
}

void Observe_Tactical_Save_Order(void* unit) {
 if(!Flight_Probe())return;
 const auto& order=Checkpoint_Order();
 if(order.Phase!=7||unit!=order.Unit||!leaf::GameObjectClass_Has_Active_Orders_OI(unit))
  throw std::runtime_error("Expected an active mouse order at the tactical checkpoint");
 Trace_Flight_View("saved",unit);
 std::fprintf(stderr,"Fork moving checkpoint: id=%u active=1 target=%.6f,%.6f\n",
     order.Id,order.Target[0],order.Target[1]);
 std::fflush(stderr);
}

void Observe_Restored_Order(void* unit,unsigned id,unsigned frame) {
 if(!Flight_Probe())return;
 if(!leaf::GameObjectClass_Has_Active_Orders_OI(unit))
  throw std::runtime_error("Loaded tactical unit lost its pending movement");
 flight={id,frame,0,frame,900u};
 // A reviewed writer can take more than 900 native frames to finish the crossing.
 // Never reissue the order or extend the observation beyond the fixed replay cap.
 const auto crossing=engine::development::Environment("EAW_FORK_BOTHAWUI_LAND_CROSSING");
 if(!crossing.empty()){
  const auto env=[](const char* name){return engine::development::Environment(name);};
  const auto number=[&](const char* name){
   const auto value=env(name);
   unsigned result=0;
   const auto parsed=std::from_chars(value.data(),value.data()+value.size(),result);
   if(parsed.ec!=std::errc{}||parsed.ptr!=value.data()+value.size()||!result||value.front()=='0')
    throw std::runtime_error("Invalid Bothawui crossing number");
   return result;
  };
  const auto saved=number("EAW_FORK_BOTHAWUI_LAND_FRAME");
  const auto elapsed=number("EAW_FORK_BOTHAWUI_LAND_ELAPSED");
  if(crossing!="1"||Base_Title()||!Current().Windowed||Flight_Trace()||Turbo_Load_Enabled()||
     !Land_Contact_Enabled()||!Land_Retreat_Enabled()||env("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
     env("EAW_FORK_CAMPAIGN_FRAMES")!="0"||env("EAW_FORK_CAPTURE_FRAME")!="500"||
     id!=number("EAW_FORK_BOTHAWUI_LAND_ACTOR")||id>=0x3fffff||id==93767||
     Read<unsigned>(unit,0x50)!=id||Read<int>(unit,0x58)!=1||std::strcmp(Attack_Type_Name(unit),"STORMTROOPER_TEAM")||
     frame<saved||frame-saved>5||frame>(std::numeric_limits<unsigned>::max)()-1200u||elapsed<=900||elapsed>1200)
   throw std::runtime_error("Unexpected Bothawui crossing");
  for(const char* flag:{"EAW_FORK_MANUAL_CAMPAIGN","EAW_FORK_AUDIO_UPDATES","EAW_FORK_MOUSE_INPUT",
      "EAW_FORK_STORY_UPDATES","EAW_FORK_SAVE_DIALOG","EAW_FORK_POSTBATTLE_SAVE","EAW_FORK_SAVE_GAME",
      "EAW_FORK_MINIMAP_TEST","EAW_FORK_BATTLE_FINISH","EAW_FORK_TACTICAL_RESTORE","EAW_FORK_RESTORE_EXISTING",
      "EAW_FORK_LOAD_GAME","EAW_FORK_LAND_TACTICAL"})
   if(env(flag)!="1")throw std::runtime_error("Incomplete Bothawui crossing reader");
  for(const char* flag:{"EAW_FORK_BOTHAWUI_LAND_REPLAY","EAW_FORK_LAND_REINFORCEMENT","EAW_FORK_YAVIN_LAND_RETREAT",
      "EAW_FORK_LAND_RETREAT_AFTER_LOSS","EAW_FORK_LAND_RESUPPLY","EAW_FORK_TACTICAL_SAVE","EAW_FORK_BATTLE_AUTOSAVE",
      "EAW_FORK_TURBO_SAVE","EAW_FORK_ABILITY_SUITE","EAW_FORK_LAND_FOLLOWUP","EAW_FORK_FLIGHT_TRACE",
      "EAW_FORK_LAND_WAYPOINTS","EAW_FORK_LAND_ORDERS","EAW_FORK_GROUND_BATTLE","EAW_FORK_DEFEND_TACTICAL"})
   if(!env(flag).empty())throw std::runtime_error("Mixed Bothawui crossing probes");
  flight.Limit=1200;
  std::fprintf(stderr,"Fork Bothawui crossing: actor=%u saved=%u elapsed=%u loaded=%u limit=1200\n",id,saved,elapsed,frame);
  std::fprintf(stderr,"Fork Bothawui land observation: actor=%u frame=%u limit=%u\n",id,frame,flight.Limit);
 }
 // The retained Bothawui order took 1169 mode frames after the save.
 // Allow one more 30-frame sample on this hidden land replay only.
 if(engine::development::Environment("EAW_FORK_BOTHAWUI_LAND_REPLAY")=="1"){
  if(Base_Title()||!Current().Windowed||Flight_Trace()||!Land_Contact_Enabled()||!Land_Retreat_Enabled()||
     engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
     engine::development::Environment("EAW_FORK_LAND_TACTICAL")!="1"||
     engine::development::Environment("EAW_FORK_TACTICAL_RESTORE")!="1"||
     engine::development::Environment("EAW_FORK_POSTBATTLE_SAVE")!="1"||
     engine::development::Environment("EAW_FORK_LAND_REINFORCEMENT")=="1"||
     engine::development::Environment("EAW_FORK_YAVIN_LAND_RETREAT")=="1"||
     id!=93767||frame<163||frame>168||Read<int>(unit,0x58)!=1||
     std::strcmp(Attack_Type_Name(unit),"STORMTROOPER_TEAM"))
   throw std::runtime_error("Unexpected Bothawui land replay");
  flight.Limit=1200;
  std::fprintf(stderr,"Fork Bothawui land observation: actor=%u frame=%u limit=%u\n",id,frame,flight.Limit);
 }
 Trace_Flight_View("loaded",unit);
 std::fprintf(stderr,"Fork restored movement begin: id=%u frame=%u active=1\n",id,frame);
 std::fflush(stderr);
}

// Hidden post-load replay. Resolve the actual widget through the command
// bar picker, then drag it onto terrain beside an owned reinforcement point.
bool Land_Reinforcement_Ready(unsigned updates){
 return land_orders.Phase==8&&updates>land_orders.IdleSince+6;
}
namespace {
// Follow the same persistent ID array and selected HUD index as
// Issue_Cursor_Target_Event_YK. Read the existing QP list without inserting
// a player or creating any vector entries. Nothing here survives a frame.
unsigned Origin_Reserve_At(void* mode,int index){
 auto* session=leaf::Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0>(),mode);
 if(!session)throw std::runtime_error("Missing Origin reinforcement map");
 auto* head=Read<void*>(session,0x48);
 const auto count=Read<std::size_t>(session,0x50);
 if(!head||!count||count>127)throw std::runtime_error("Invalid Origin reserve list");
 auto* node=Read<void*>(head,0);
 for(std::size_t i=0;i<count&&node&&node!=head;++i,node=Read<void*>(node,0)){
  if(Read<int>(node,0x10)!=1)continue;
  const auto* ids=Read<unsigned*>(node,0x20);
  const int size=Read<int>(node,0x28);
  if(!ids||size>127||index<0||index>=size)throw std::runtime_error("Invalid Origin reinforcement index");
  return ids[index];
 }
 throw std::runtime_error("Missing Origin player reserves");
}

void Check_Origin_Company(void* mode,unsigned initial,unsigned source,bool landed){
 auto** modes=*engine::modes::Manager_Field<void**,0x48>();
 auto* galaxy=modes&&*engine::modes::Manager_Field<int,0x50>()==2&&modes[0]==mode?modes[1]:nullptr;
 if(!galaxy||*static_cast<void***>(galaxy)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||
    source==initial||(source!=134&&source!=139))
  throw std::runtime_error("Wrong Origin reinforcement source");
 auto* registry=Read<void*>(galaxy,0x18);
 auto* battle=registry?Read<void*>(registry,0x488):nullptr;
 if(!battle||Read<int>(registry,0x490)!=1||Read<unsigned>(battle,0)!=3||
    Read<int>(battle,4)!=1||Read<int>(battle,8)!=6)
  throw std::runtime_error("Missing Bothawui invasion");
 const auto* ids=Read<unsigned*>(battle,0x18);
 const int n=Read<int>(battle,0x20);
 if(!ids||n<2||n>127||std::count(ids,ids+n,initial)!=1||std::count(ids,ids+n,source)!=1)
  throw std::runtime_error("Origin company absent from invasion");
 auto* craft=collision::Find_Object_By_Id(registry,source);
 if(!craft||Read<int>(craft,0x58)!=1||(Read<unsigned>(craft,0x3a0)&2)||
    std::strcmp(Attack_Type_Name(craft),"IMPERIAL_LANDING_CRAFT"))
  throw std::runtime_error("Missing Origin landing craft");
 auto* planet=collision::Find_Object_By_Id(registry,3);
 auto* data=planet?Read<void*>(planet,0xb8):nullptr;
 auto** surface=data?Read<void**>(data,0xe0):nullptr;
 auto* parent=landed?planet:collision::Find_Object_By_Id(registry,780);
 const int size=landed?8:7;
 if(!surface||Read<int>(data,0xe8)!=size||!parent||Read<void*>(craft,0x2b0)!=parent||
    std::count(surface,surface+size,craft)!=int(landed))
  throw std::runtime_error("Origin reserve surface transfer mismatch");
 auto* cargo=::gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(craft));
 if(!cargo||!cargo->Vector||cargo->Count()!=4)throw std::runtime_error("Missing Origin walker company");
 for(int i=0;i<4;++i){
  auto* unit=(*cargo)[i];
  if(!unit||unit!=collision::Find_Object_By_Id(registry,source+i+1)||Read<void*>(unit,0x2b0)!=craft||
     Read<int>(unit,0x58)!=1||(Read<unsigned>(unit,0x3a0)&2)||std::strcmp(Attack_Type_Name(unit),"AT_ST_WALKER"))
   throw std::runtime_error("Changed Origin walker passenger");
 }
 if(landed)return;
 auto* land=Read<void*>(mode,0x18);
 for(int i=0,total=Read<int>(land,0x68);i<total;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(land,i);
  if(unit&&Read<unsigned>(unit,0x54)==source&&Read<int>(unit,0x58)==1&&!(Read<unsigned>(unit,0x3a0)&2))
   throw std::runtime_error("Origin reserve already deployed");
 }
}

bool Origin_Beacon(void* unit){
 if(!unit||Read<int>(unit,0x58)!=1||(Read<unsigned>(unit,0x3a0)&2))return false;
 const auto* name=Attack_Type_Name(unit);
 return !std::strcmp(name,"REINFORCEMENT_POINT_PLUS2_CAP")||!std::strcmp(name,"REINFORCEMENT_POINT_PLUS3_CAP")||
        !std::strcmp(name,"REINFORCEMENT_POINT_PLUS4_CAP");
}

struct Company_Drop {
 Orders_Probe p;
 unsigned slot=0,craft=0x3fffff,lastTransit=~0u;
 unsigned Initial=0,Beacon=0,Reserve=0;
 int ReserveIndex=-1;
 int used=0,limit=0;
 void Run(void* mode,unsigned updates,unsigned renders,bool second);
};
void Company_Drop::Run(void* mode,unsigned updates,unsigned renders,bool second){
 const bool kuat=Kuat_Drop_Enabled();
 if(p.Phase==12){if(!second&&updates>p.LastTrace)Probe_Land_Orders(mode,updates,renders,p.Id);return;}
 if(p.Phase==8)return;
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* registry=Read<void*>(mode,0x18);
 const int local=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
 if(!bar||!registry||!Current().Input_Enabled)throw std::runtime_error("Lost land reinforcement UI");
 auto population=[&]{
  const float sum=leaf::Group_Float_Sum_JL(registry,local);
  const auto threshold=engine::config::Current_Production_Configuration().Allow_Reinforcement_Percentage_Normalized;
  std::fprintf(stderr,"Fork kuat population: sum=%.9f threshold=%.9f update=%u\n",sum,threshold,updates);
  return sum;
 };
 if(p.Started&&updates>p.Started+1600)throw std::runtime_error("Reinforcement did not arrive");
 if(p.Phase&&(renders<=p.Render+2||GetTickCount()-p.Tick<100))return;
 RECT client{};GetClientRect(Current().Window,&client);
 auto step=[&](unsigned phase){p.Phase=phase;p.Tick=GetTickCount();p.Render=renders;};
 auto move=[&](int x,int y,bool held,unsigned phase){
  p.Point=MAKELPARAM(x,y);
  SendMessageA(Current().Window,WM_MOUSEMOVE,held?MK_LBUTTON:0,p.Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p.Point));
  step(phase);
 };
 auto widget=[](unsigned id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));};
 auto exposed=[](void* w){return w&&!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))&&!(Read<unsigned char>(w,0xc0)&4);};
 auto hover=[&](unsigned id,unsigned phase){
  auto* w=widget(id);
  if(!exposed(w))return false;
  for(auto index:{76,77}){
   auto* bounds=Slot<void*(*)(void*)>(w,index)(w);
   if(!bounds)continue;
   float x=0,y=0;
   if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
   float point[]{std::round(x*client.right),std::round(y*client.bottom)};
   void* picked=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,point,&picked);
   if(picked!=w)continue;
   std::fprintf(stderr,"Fork reinforcement pick: widget=%u x=%.0f y=%.0f update=%u\n",id,point[0],point[1],updates);
   std::fflush(stderr);move(int(point[0]),int(point[1]),false,phase);return true;
  }
  return false;
 };
 if(!p.Phase){
  if(Modifiers())return;
  if(Kuat_Withdrawal_Enabled())land_sources.Raid();
  if(kuat&&population()!=1.f)throw std::runtime_error("Unexpected initial Kuat population");
  used=leaf::Rounded_Group_Float_Sum_JL(registry,local);
  limit=leaf::Player_Population_Limit_PB(registry,local);
  std::fprintf(stderr,"Fork reinforcement begin: frame=%u used=%d limit=%d update=%u\n",Read<unsigned>(mode,0x10),used,limit,updates);
  std::fflush(stderr);
  p.Started=updates;
  if(Initial&&(used<1||limit<=used))throw std::runtime_error("No Origin reinforcement capacity");
  if(!hover(0xe7,1))throw std::runtime_error("Reinforcement button unavailable");
  return;
 }
 if(p.Phase==1||p.Phase==3){
  if(Modifiers())return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,p.Point);
  step(p.Phase+1);return;
 }
 if(p.Phase==2){
  SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);
  step(7);return;
 }
 if(p.Phase==7){
  if(!exposed(widget(0x218)))throw std::runtime_error("Reinforcement panel did not open");
  engine::graphics::Request_Development_Stage_Capture();
  for(unsigned id=0x21a;id<0x22e;++id){
   auto* w=widget(id);
   if(!exposed(w))continue;
   auto* type=reinterpret_cast<const char*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0));
   if(!type)continue;
   auto* name=reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str();
   std::fprintf(stderr,"Fork reinforcement slot: widget=%u type=%s update=%u\n",id,name,updates);
   if(!std::strcmp(name,kuat?"REBEL_INFANTRY_SQUAD":"IMPERIAL_HEAVY_SCOUT_SQUAD"))slot=id;
  }
  std::fflush(stderr);
  if(!slot||!hover(slot,3))throw std::runtime_error("No pickable reserve");
  return;
 }
 if(p.Phase==4){
  if(Read<void*>(bar,0x2160)!=widget(slot))throw std::runtime_error("No reinforcement drag");
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&2)||
      (Initial?!Origin_Beacon(unit):std::strcmp(Attack_Type_Name(unit),"REINFORCEMENT_POINT_PLUS3_CAP")!=0))continue;
   float world[]{Read<float>(unit,0x78)-64.f,Read<float>(unit,0x7c)+44.f,Read<float>(unit,0x80)};
   float x=0,y=0;
   if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),world,&x,&y,nullptr))continue;
   if(!(x>.18f&&x<.95f&&y>.05f&&y<.75f)){
    if(Initial)continue;
    throw std::runtime_error("Reinforcement point off screen");
   }
   if(Initial){
    Beacon=Read<unsigned>(unit,0x50);
    std::fprintf(stderr,"Fork Origin beacon: id=%u owner=1 type=%s update=%u\n",Beacon,Attack_Type_Name(unit),updates);
   }
   move(int(x*client.right),int(y*client.bottom),true,5);
   std::fprintf(stderr,"Fork reinforcement drag: player=%d widget=%u beacon=%u x=%d y=%d update=%u\n",
    local,slot,Read<unsigned>(unit,0x50),int(x*client.right),int(y*client.bottom),updates);
   std::fflush(stderr);return;
  }
  throw std::runtime_error("No visible reinforcement point");
 }
 if(p.Phase==5){
  // Let the regular mouse update project the drag onto the terrain before
  // capturing its formation. The next press/release is still subject to the
  // native collision, fog, population, and placement checks.
  auto* hud=engine::ui::HUD_Field<void,0>();
  if(!hud||!Read<void*>(hud,0x820)||!Read<unsigned char>(hud,0x848))return;
  auto* first=Read<void**>(hud,0x830);
  auto* last=Read<void**>(hud,0x838);
  if(!first||!last||last<=first||last-first!=(kuat?15:4)||std::find(first,last,nullptr)!=last)
   throw std::runtime_error("Missing reinforcement preview models");
  if(Initial){
   ReserveIndex=Read<int>(hud,0x818);
   Reserve=Origin_Reserve_At(mode,ReserveIndex);
   Check_Origin_Company(mode,Initial,Reserve,false);
   std::fprintf(stderr,"Fork Origin reserve: initial=%u source=%u queued=1 passengers=4 deployed=0 update=%u\n",
      Initial,Reserve,updates);
  }
  std::fprintf(stderr,"Fork reinforcement preview: widget=%u valid=1 models=%lld update=%u\n",slot,static_cast<long long>(last-first),updates);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();step(13);return;
 }
 if(p.Phase==13){
  if(Initial){
   auto* hud=engine::ui::HUD_Field<void,0>();
   if(!hud||!Read<void*>(hud,0x820)||!Read<unsigned char>(hud,0x848)||Read<int>(hud,0x818)!=ReserveIndex||
      Origin_Reserve_At(mode,ReserveIndex)!=Reserve||Read<void*>(bar,0x2160)!=widget(slot)||
      !Origin_Beacon(collision::Find_Object_By_Id(registry,Beacon))||
      leaf::Rounded_Group_Float_Sum_JL(registry,local)!=used||leaf::Player_Population_Limit_PB(registry,local)!=limit)
    throw std::runtime_error("Origin drop conditions changed");
   Check_Origin_Company(mode,Initial,Reserve,false);
  }
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=ReinforceEventClass::kEventType||event->PlayerID!=local)
   throw std::runtime_error("Drop did not queue reinforcement event");
  auto* order=static_cast<ReinforceEventClass*>(event);
  p.Id=order->Unknown_0x48;
  if(Initial&&p.Id!=Reserve)throw std::runtime_error("Origin event source differs from preview");
  if(kuat&&p.Id!=484)throw std::runtime_error("Kuat reinforcement is not the orbital company");
  if(second){
   land_sources.Resupply(p.Id);
   auto& roster=Battle_Roster();
   roster.count=land_sources.Count-2;
   std::copy_n(land_sources.Ids+2,roster.count,roster.ids);
  }else if(Land_Contact_Enabled())land_sources.WalkerSource=p.Id;
  p.Target[0]=order->Unknown_0x4c;p.Target[1]=order->Unknown_0x50;p.Target[2]=order->Unknown_0x54;
  std::fprintf(stderr,"Fork reinforcement drop: player=%d type=%d source=%u target=%.2f,%.2f,%.2f update=%u\n",
    local,event->Type,p.Id,order->Unknown_0x4c,order->Unknown_0x50,order->Unknown_0x54,updates);
  std::fflush(stderr);p.LastTrace=updates;step(6);return;
 }
 if(p.Phase==9){
  if(Modifiers())return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,p.Point);step(10);return;
 }
 if(p.Phase==10){
  SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);step(11);return;
 }
 if(p.Phase==11){
  if(exposed(widget(0x218)))throw std::runtime_error("Reinforcement panel remained open");
  if(kuat)engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork reinforcement closed: source=%u update=%u\n",p.Id,updates);
  std::fflush(stderr);p.LastTrace=updates;step(12);return;
 }
 if(updates<p.LastTrace+(Initial?6u:kuat?15u:60u))return;
 std::array<unsigned,4> walkerIds{};
 p.LastTrace=updates;
 unsigned count=0;
 std::vector<void*> troops,teams;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&2)||Read<unsigned>(unit,0x54)!=p.Id)continue;
  const auto id=Read<unsigned>(unit,0x50);
  const auto* name=Attack_Type_Name(unit);
  const auto* xyz=reinterpret_cast<const float*>(static_cast<const char*>(unit)+0x78);
  if(kuat){
   if(!std::strcmp(name,"SQUAD_REBEL_TROOPER")){
    troops.push_back(unit);
    auto* team=Read<void*>(unit,0x2b0);
    if(team&&Read<int>(team,0x58)==local&&!std::strcmp(Attack_Type_Name(team),"REBEL_TROOPER_TEAM")&&
       !(Read<unsigned char>(team,0x3a0)&2)&&std::find(teams.begin(),teams.end(),team)==teams.end())teams.push_back(team);
   }
  }
  if(!std::strcmp(name,kuat?"GALLOFREE_TRANSPORT_LANDING":"IMPERIAL_LANDING_CRAFT_LANDING")){
   if(craft==0x3fffff){
    craft=id;
    std::fprintf(stderr,"Fork reinforcement landing: id=%u source=%u world=%.2f,%.2f,%.2f update=%u\n",id,p.Id,xyz[0],xyz[1],xyz[2],updates);
   }
   if(craft!=id||!(Distance2(xyz,p.Target)<1.f))throw std::runtime_error("Unexpected landing craft or position");
  }else if(!std::strcmp(name,"AT_ST_WALKER")&&!Read<void*>(unit,0x2b0)){
   if(Initial){
    if(count>=walkerIds.size()||collision::Find_Object_By_Id(registry,id)!=unit||
       std::find(walkerIds.begin(),walkerIds.begin()+count,id)!=walkerIds.begin()+count)
     throw std::runtime_error("Invalid Origin walker identity");
    walkerIds[count]=id;
   }
   ++count;
   std::fprintf(stderr,"Fork reinforcement walker: id=%u source=%u player=%d world=%.2f,%.2f,%.2f update=%u\n",
    id,p.Id,local,xyz[0],xyz[1],xyz[2],updates);
  }
 }
 std::fflush(stderr);
 if(kuat){
  const bool present=craft!=0x3fffff&&collision::Find_Object_By_Id(registry,craft);
  const unsigned state=unsigned(troops.size())+32*unsigned(teams.size())+unsigned(present)*1024;
  if(lastTransit!=state){
   lastTransit=state;
   population();
   std::fprintf(stderr,"Fork kuat transit: craft=%u present=%u teams=%zu troops=%zu used=%d update=%u\n",
     craft,unsigned(present),teams.size(),troops.size(),leaf::Rounded_Group_Float_Sum_JL(registry,local),updates);
   engine::graphics::Request_Development_Stage_Capture();
  }
 }
 if(craft==0x3fffff)return;
 if(collision::Find_Object_By_Id(registry,craft)){
  if(count&&!p.Captured){
   p.Captured=true;
   engine::graphics::Request_Development_Stage_Capture();
  }
  return;
 }
 if(kuat){
  if(troops.size()!=15||teams.size()!=3)return;
  for(auto* team:teams){
   unsigned members=0;
   for(auto* trooper:troops)if(Read<void*>(trooper,0x2b0)==team){
    ++members;
    std::fprintf(stderr,"Fork kuat reinforcement: source=%u team=%u member=%u update=%u\n",p.Id,
        Read<unsigned>(team,0x50),Read<unsigned>(trooper,0x50),updates);
   }
   if(members!=5)throw std::runtime_error("Incomplete Kuat reinforcement team");
  }
 }else if(count!=4)return;
 const int current=leaf::Rounded_Group_Float_Sum_JL(registry,local);
 // Thirty single-precision shares of 1/15 sum just above two. The supplied
 // zero threshold counts the fraction. Keep the game's population rule intact.
 if(kuat){
  const float sum=leaf::Group_Float_Sum_JL(registry,local);
  if(!(sum>2.f&&sum<2.00001f)||used!=1||current!=3)throw std::runtime_error("Unexpected Kuat population");
 }
 if((!kuat&&((!second&&current!=used+1)||current>used+1))||current<1||
    leaf::Player_Population_Limit_PB(registry,local)!=limit||current>limit)
  throw std::runtime_error("Unexpected population after deployment");
 if(Initial){
  if(Origin_Reserve_At(mode,ReserveIndex)!=0x3fffff)throw std::runtime_error("Origin reserve still available");
  Check_Origin_Company(mode,Initial,p.Id,true);
  std::fprintf(stderr,"Fork Origin transferred: source=%u planet=3 surface=8 consumed=1 update=%u\n",p.Id,updates);
 }
 if(second)land_sources.Trace(land_sources.Registry,"loaded",Land_Sources::CombinedCount);
 if(kuat)std::fprintf(stderr,"Fork kuat deployed: source=%u craft=%u used=%d limit=%d update=%u\n",p.Id,craft,current,limit,updates);
 else std::fprintf(stderr,"Fork reinforcement arrived: source=%u craft=%u walkers=%u used=%d limit=%d update=%u\n",p.Id,craft,count,current,limit,updates);
 std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
 if(!hover(0x219,9))throw std::runtime_error("No reinforcement close button");
}

} // namespace
// Called only from the verified Origin land deployment, once per returned
// render. This probe ends when the panel closes. Orders require a new action.
void Probe_Origin_Reinforcement(void* mode,unsigned updates,unsigned renders,unsigned source){
 static const bool enabled=[]{
  const auto get=[](const char* key){return engine::development::Environment(key);};
  if(!engine::development::Background()||get("EAW_FORK_ORIGIN_REINFORCE").empty())return false;
  if(get("EAW_FORK_ORIGIN_REINFORCE")!="1"||Base_Title()||get("EAW_FORK_ORIGIN_LANDING")!="1"||
     get("EAW_FORK_ORIGIN_DEPLOY")!="1"||get("EAW_FORK_LAND_TACTICAL")!="1"||
     get("EAW_FORK_ORIGIN_CHECKPOINT")!="load"||get("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"||
     Kuat_Drop_Enabled()||Land_Contact_Enabled()||!get("EAW_FORK_LAND_REINFORCEMENT").empty()||
     !get("EAW_FORK_LAND_RESUPPLY").empty())
   throw std::runtime_error("Invalid Origin reinforcement role");
  return true;
 }();
 static Company_Drop drop;
 if(!enabled||drop.p.Phase==12)return;
 if(!mode||!source||source==0x3fffff||(drop.Initial&&source!=drop.Initial)||
    *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()||
    !Current().Windowed||Current().Active||engine::ui::Dialog_Activity().Battle_End||
    engine::ui::Dialog_Activity().Battle_Load||!Read<void*>(mode,0x90)||
    leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>())!=1)
  throw std::runtime_error("Lost Origin deployment context");
 drop.Initial=source;
 drop.Run(mode,updates,renders,false);
 if(drop.p.Phase==12){
  std::fprintf(stderr,"Fork Origin reinforced: initial=%u source=%u craft=%u walkers=4 frame=%u update=%u\n",
    source,drop.p.Id,drop.craft,Read<unsigned>(mode,0x10),updates);
  std::fflush(stderr);
 }
}

// Sample after simulation updates even when the camera and deployment panel
// are elsewhere. The capture animation's candidate is not the current owner.
static bool Beacon_Approach_Enabled(){
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_BEACON_APPROACH")=="1";
 return enabled;
}
void Observe_Landing_Zone(void* mode,unsigned updates){
 static const bool enabled=Beacon_Approach_Enabled()||(engine::development::Background()&&
     engine::development::Environment("EAW_FORK_LAND_RESUPPLY")=="1");
 if(!enabled)return;
 const auto frame=Read<unsigned>(mode,0x10);
 static unsigned previous=~0u;
 if(frame==previous)return;
 previous=frame;
 auto* registry=Read<void*>(mode,0x18);
 auto* beacon=collision::Find_Object_By_Id(registry,42460);
 auto* capture=beacon?Read<void*>(beacon,0x1e0):nullptr;
 const int local=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
 if(!beacon||local!=1||(Read<unsigned char>(beacon,0x3a0)&2)||
    std::strcmp(Attack_Type_Name(beacon),"REINFORCEMENT_POINT_PLUS3_CAP"))
  throw std::runtime_error("Missing Dathomir landing beacon");
 const auto owner=Read<int>(beacon,0x58);
 const auto claimant=capture?Read<int>(capture,8):-1;
 const auto progress=capture?Read<float>(capture,12):0.f;
 const int used=leaf::Rounded_Group_Float_Sum_JL(registry,local);
 const int limit=leaf::Player_Population_Limit_PB(registry,local);
 std::fprintf(stderr,"Fork landing zone: frame=%u update=%u beacon=42460 owner=%d capture=%u claimant=%d progress=%.9g used=%d limit=%d\n",
     frame,updates,owner,unsigned(capture!=nullptr),claimant,progress,used,limit);
}

void Probe_Land_Reinforcement(void* mode,unsigned updates,unsigned renders){
 static Company_Drop first;
 if(Kuat_Withdrawal_Enabled()&&land_orders.Phase==8){
  auto& retreat=Retreat_State();
  if(!retreat.Started&&updates>land_orders.IdleSince+6){
   auto* coordinator=Read<void*>(mode,0x30);
   if(!coordinator)throw std::runtime_error("Missing Kuat retreat coordinator");
   // Slot 9 is the same status query used by the game's retreat control.
   const auto status=Slot<unsigned(*)(void*,int)>(coordinator,9)(coordinator,land_sources.Player);
   static unsigned previous=~0u;
   if(status!=previous){
    std::fprintf(stderr,"Fork kuat withdrawal eligibility: status=%u delay=%d frame=%u update=%u\n",
      status,Read<int>(coordinator,0x28),Read<unsigned>(mode,0x10),updates);
    std::fflush(stderr);previous=status;
   }
   if(status){
    if(updates>land_orders.IdleSince+1200)throw std::runtime_error("Kuat retreat remained unavailable");
    return;
   }
   auto& roster=Battle_Roster();
   for(unsigned i=1;i<land_sources.Count;++i)roster.Track_Id(land_sources.Ids[i]);
   land_sources.Trace(land_sources.Registry,"deployed");
   retreat.Started=updates;
   std::fprintf(stderr,"Fork kuat withdrawal requested: update=%u\n",updates);
   std::fflush(stderr);
  }
  return;
 }
 if(Kuat_Combined()){
  if(!land_sources.Registry){
   land_sources.Raid();
   auto* registry=Read<void*>(mode,0x18);
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2)||
       std::strcmp(Attack_Type_Name(unit),"SQUAD_REBEL_TROOPER"))continue;
    auto* team=Read<void*>(unit,0x2b0);
    if(!team||Read<int>(team,0x58)!=0||std::strcmp(Attack_Type_Name(team),"REBEL_TROOPER_TEAM"))
     throw std::runtime_error("Missing Rebel raid team");
    std::fprintf(stderr,"Fork kuat assault: source=%u team=%u member=%u update=%u\n",
      Read<unsigned>(unit,0x54),Read<unsigned>(team,0x50),Read<unsigned>(unit,0x50),updates);
   }
   std::fflush(stderr);
  }
  Probe_Land_Orders(mode,updates,renders,484);
  return;
 }
 first.Run(mode,updates,renders,false);
}

bool Land_Contact_Enabled(){
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_LAND_CONTACT")=="1";
 return enabled;
}
namespace {
// This replay uses local scheduled commands. The story script owns the objectives,
// proximity callbacks and result. Never keep a tactical object pointer across frames.
void Publish_Mission_Command(EventClass* event){
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 event->PlayerID=6;
 const int count=queue->Count;
 if(!leaf::Add_Outgoing_Event_SL(queue,event)||queue->Last!=event||queue->Count!=count+1)
  throw std::runtime_error("Mission command rejected");
}

// Mission positioning uses its existing orders. Only real HUD clicks can
// issue the ability. Reacquire the hero and its intended target every frame.
struct Land_Timer {
 int Remaining,Total,Direction;
 Land_Timer(void* actor,int ability){
  auto* behavior=Slot<void*(*)(void*,int)>(actor,2)(actor,0x46);
  auto* owner=behavior?Read<void*>(behavior,0x28):nullptr;
  auto* table=owner?Read<void*>(owner,0x1e8):nullptr;
  if(!table)throw std::runtime_error("Missing land ability timer");
  Remaining=Read<int>(table,8+4*ability);
  Total=Read<int>(table,0x13c+4*ability);
  Direction=Read<unsigned char>(table,0x270+ability);
 }
 void Log(const char* phase,unsigned frame,unsigned hero,int ability)const{
  std::fprintf(stderr,"Fork suite clock: phase=%s frame=%u actor=%u ability=%d remaining=%d total=%d direction=%d\n",
               phase,frame,hero,ability,Remaining,Total,Direction);
 }
};

void Land_Clock_Snapshot(void* mode,unsigned hero,unsigned subject,int ability,const char* phase){
 auto** modes=*engine::modes::Manager_Field<void**,0x48>();
 if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||!modes[1]||
    *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
  throw std::runtime_error("Missing suspended campaign");
 const bool bribe=ability==59;
 const auto planet=bribe?6u:26u;
 auto* galaxy=Read<void*>(modes[1],0x18);
 auto* world=galaxy?collision::Find_Object_By_Id(galaxy,planet):nullptr;
 auto check=[&](unsigned id,const char* type){
  auto* obj=collision::Find_Object_By_Id(Read<void*>(mode,0x18),id);
  if(!obj||Read<unsigned char>(obj,0x3a0)&2||Read<int>(obj,0x58)!=6||std::strcmp(Attack_Type_Name(obj),type))
   throw std::runtime_error("Land ability participant missing or changed");
  return obj;
 };
 auto* actor=check(hero,bribe?"TYBER_ZANN":"SILRI");
 auto* target=subject?check(subject,bribe?"T2B_TANK":"CUDDLES_THE_RANCOR"):nullptr;
 if(!target&&bribe)throw std::runtime_error("Missing bribe subject");
 auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
 auto* data=Read<void*>(actor,0x100);
 if(!world||!player||Read<int>(player,0x4c)!=6||std::strcmp(Attack_Type_Name(world),bribe?"BOTHAWUI":"UTAPAU")||
    (!bribe&&(!data||Read<unsigned>(data,0x39c)!=(subject?subject:0x3fffff)||Read<int>(data,0x3a0)!=0)))
  throw std::runtime_error("Land ability planet, player or companion changed");
 auto type=[](void* obj){return Read<unsigned>(Read<void*>(obj,0x298),0x11c);};
 const auto frame=Read<unsigned>(mode,0x10);
 Land_Timer(actor,ability).Log(phase,frame,hero,ability);
 std::fprintf(stderr,"Fork suite snapshot: phase=%s frame=%u actor=%u type=%u subject=%u kind=%u owner=6 credits=%.2f planet=%u campaign=%u\n",
              phase,frame,hero,type(actor),subject,target?type(target):0,Read<float>(player,0x70),planet,Read<unsigned>(modes[1],0x10));
 std::fflush(stderr);
}

struct Land_Ability_Probe {
 Regression_Input Trace;
 Regression_Gesture Replay;
 void* Button=nullptr;
 LPARAM ButtonPoint=0;
 unsigned Effect=0,Subject=0,Approach=0,Order=0;
 bool Charging=false;
 bool Selected=false;
 Attack_Probe Camera;
 unsigned Start=0,Last=0,Stage=0,Target=0,Attempt=0;
 LPARAM Point=0;
 bool Done=false;
 void Finish(unsigned frame,const char* reason){
  Pan_Attack_Camera(Camera,0);
  std::fprintf(stderr,"Fork suite land complete: frame=%u stage=%u reason=%s\n",frame,Stage,reason);
  std::fflush(stderr);
  engine::graphics::Request_Development_Stage_Capture();
  Done=true;
 }
 void Run(void* mode,void* registry,unsigned frame,unsigned hero,bool bribe){
  if(Done||frame==Last)return;
  Last=frame;
  const int ability=bribe?59:73;
  auto get=[&](unsigned id)->void*{
   auto* obj=collision::Find_Object_By_Id(registry,id);
   return obj&&!(Read<unsigned char>(obj,0x3a0)&2)?obj:nullptr;
  };
  auto* actor=get(hero);
  if(!actor||Read<int>(actor,0x58)!=6||std::strcmp(Attack_Type_Name(actor),bribe?"TYBER_ZANN":"SILRI"))
   return Finish(frame,"hero-unavailable");
  static const auto clock=engine::development::Environment("EAW_FORK_LAND_CLOCK");
  const bool writer=clock=="save";
  if(!clock.empty()&&Stage>=7&&!Charging){
   Land_Timer timer(actor,ability);
   if(timer.Remaining>0){timer.Log("started",frame,hero,ability);Charging=true;}
  }
  if(!Start){
   Start=frame;
   engine::ui::Named_Callback_1403477d0(nullptr);
   if(bribe){
    auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
    move->PosX=1580.f;move->PosY=1100.f;move->PosZ=0.f;
    Publish_Mission_Command(move);
   }
   return;
  }
  const unsigned budget=Stage>=8?5100u:1800u;
  if(frame>Start+budget)return Finish(frame,Stage==13?"companion-survived":
    (clock=="load"&&bribe&&!Stage?"no-visible-tank":"deadline"));
  if(Attempt&&frame<Attempt+4)return;
  const auto* pos=static_cast<const char*>(actor)+0x78;
  auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
  auto* scene=Read<void*>(mode,0x90);
  auto* hud=engine::ui::HUD_Field<void,0>();
  auto project=[&](const void* world,float* pixel){
   float x=0,y=0;
   leaf::Project_World_Point_BW(scene,static_cast<const float*>(world),&x,&y,nullptr);
   pixel[0]=std::round(x*1280);pixel[1]=std::round(y*720);
   return std::isfinite(pixel[0])&&std::isfinite(pixel[1]);
  };
  auto hover=[&](float* p){
   Point=MAKELPARAM(int(p[0]),int(p[1]));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,Point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(Point));
   Attempt=frame;++Stage;
  };
  if(!Stage){
   if(frame<Start+10)return;
   if(bribe){
    // The incoming tank may be exposed for only a few seconds. Follow
    // the approach point with bound camera keys while the party is moving.
    float destination[]{1580.f,1100.f,0.f},view[2]{};
    if(project(destination,view)){
     RECT client{};GetClientRect(Current().Window,&client);
     const bool inside=view[0]>480&&view[0]<800&&view[1]>200&&view[1]<390;
     const unsigned key=inside?0:Scout_Pan_Key(Camera,view,client,frame,true);
     Pan_Attack_Camera(Camera,key);
    }
    for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
     auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
     if(!obj||(Read<unsigned char>(obj,0x3a0)&2)||Read<int>(obj,0x58)!=0||
        std::strcmp(Attack_Type_Name(obj),"T2B_TANK")||
        std::hypot(Read<float>(actor,0x78)-Read<float>(obj,0x78),Read<float>(actor,0x7c)-Read<float>(obj,0x7c))>180.f||
        leaf::Check_Mode_Grid_Points_PC(mode,6,obj,0)||!leaf::TacticalBribeAbilityClass_Can_Target(nullptr,actor,obj))continue;
     Target=Read<unsigned>(obj,0x50);break;
    }
    if(!Target){
     // On reload the hero can drift back after the first conversion.
     // Advance down the road with normal orders, still requiring a revealed,
     // targetable tank and an actual mouse hit before the second purchase.
     if(clock=="load"&&Approach<3&&(!Order||frame>=Order+420)){
      constexpr float road[][2]={{1450.f,1150.f},{1250.f,950.f},{1100.f,850.f}};
      auto* selection=static_cast<SelectEventClass*>(events::Create_Select_Event());
      selection->Field_244=1;selection->Entries_48[0]=hero;
      Publish_Mission_Command(selection);
      auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
      move->PosX=road[Approach][0];move->PosY=road[Approach][1];move->PosZ=0.f;
      Publish_Mission_Command(move);
      std::fprintf(stderr,"Fork suite approach: frame=%u hero=%u point=%u\n",frame,hero,Approach);
      ++Approach;Order=frame;
     }
     return;
    }
    Pan_Attack_Camera(Camera,0);
   }
   auto* selection=static_cast<SelectEventClass*>(events::Create_Select_Event());
   selection->Field_244=1;selection->Entries_48[0]=hero;
   Publish_Mission_Command(selection);
   Attempt=frame;++Stage;return;
  }
  if(Stage==1){
   auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),6);
   auto* node=list&&Read<int>(list,0x30)==1?Read<void*>(list,0x10):nullptr;
   if(!node||Read<void*>(node,0x18)!=static_cast<char*>(actor)+0x18){if(Selected)return Finish(frame,"selection-changed");return;}
   if(!Selected){
    Trace.Record(frame,"land",hero,"select","{}");Selected=true;
    if(!Replay.Begin(frame,hero,ability))return Finish(frame,"replay-diverged");
   }
   if(!leaf::Can_Perform_Object_Action_VN(actor,ability,1,1)){Pan_Attack_Camera(Camera,0);return;}
   auto* target=bribe?get(Target):actor;
   if(!target)return Finish(frame,"target-unavailable");
   float pixel[2]{};
   if(!project(static_cast<char*>(target)+0x78,pixel))return;
   RECT client{};GetClientRect(Current().Window,&client);
   static unsigned next_camera=0;
   if(frame>=next_camera){next_camera=frame+45;std::fprintf(stderr,"Fork suite camera: frame=%u pixel=%.0f,%.0f held=%u\n",frame,pixel[0],pixel[1],Camera.Held);}
   if(pixel[0]<300||pixel[0]>1180||pixel[1]<105||pixel[1]>450){
    Pan_Attack_Camera(Camera,Scout_Pan_Key(Camera,pixel,client,frame,true));return;
   }
   if(Camera.Held){Pan_Attack_Camera(Camera,0);Attempt=frame;return;}
   auto* bar=engine::ui::Peek_Command_Bar();
   for(const auto& entry:engine::ui::Named_Metadata()){
    auto* w=entry.Binding;
    if(!w||std::strncmp(entry.Name,"special_button_",15)||
       leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))||
       leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)!=ability)continue;
    auto* bounds=Slot<void*(*)(void*)>(w,76)(w);
    float x=0,y=0;
    if(!bounds||!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
    float button[]{std::round(x*1280),std::round(y*720)};
    void* hit=nullptr;
    leaf::Select_Mouse_Widget_XP(bar,button,&hit);
    if(hit!=w)continue;
    std::fprintf(stderr,"Fork suite land pick: frame=%u actor=%u type=%s ability=%d sole=1 eligible=1 x=%.0f y=%.0f\n",
                 frame,hero,Attack_Type_Name(actor),ability,button[0],button[1]);
    engine::graphics::Request_Development_Stage_Capture();
    if(!clock.empty())Land_Timer(actor,ability).Log("eligible",frame,hero,ability);
    hover(button);ButtonPoint=Point;Button=w;return;
   }
   return;
  }
  if(Stage>=8){
   Land_Timer timer(actor,ability);
   // A living companion blocks Summon independently of recharge. Send
   // only the companion to the compound and wait for ordinary combat.
   if(Stage==13){
    auto* data=Read<void*>(actor,0x100);
    auto* pet=get(Subject);
    if(!data)throw std::runtime_error("Missing companion record");
    if((frame-Attempt)%150==0)
     std::fprintf(stderr,"Fork suite companion combat: frame=%u linked=%u hp=%.2f x=%.2f y=%.2f remaining=%d\n",
       frame,Read<unsigned>(data,0x39c),pet?Read<float>(pet,0x5c):0.f,pet?Read<float>(pet,0x78):0.f,
       pet?Read<float>(pet,0x7c):0.f,timer.Remaining);
    if(pet||Read<unsigned>(data,0x39c)!=0x3fffff)return;
    std::fprintf(stderr,"Fork suite companion gone: frame=%u actor=%u subject=%u remaining=%d\n",
                 frame,hero,Subject,timer.Remaining);
    Subject=0;Effect=frame;Stage=8;return;
   }
   const bool occupied=!bribe&&Subject;
   const char* prefix=occupied?"occupied":"early";
   if(Stage==8){
    if(frame<Effect+20)return;
    Land_Clock_Snapshot(mode,hero,Subject,ability,occupied?"linked":"saved");
    game_stl::WString title{};
    title.Capacity=7;title.Size=7;
    std::memcpy(title.Buffer,occupied?L"LivePet":L"ArmTest",sizeof(L"ArmTest"));
    auto& metadata=engine::saves::Metadata();
    leaf::Enumerate_Save_Metadata_XQ(&metadata);
    if(!leaf::Save_Game_ABH(&metadata,nullptr,&title))throw std::runtime_error("Ability slot write failed");
    auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
    select->Field_244=1;select->Entries_48[0]=hero;
    Publish_Mission_Command(select);
    Attempt=frame;++Stage;return;
   }
   auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),6);
   auto* node=list&&Read<int>(list,0x30)==1?Read<void*>(list,0x10):nullptr;
   if(!node||Read<void*>(node,0x18)!=static_cast<char*>(actor)+0x18)return Finish(frame,"selection-changed");
   const int remaining=timer.Remaining;
   if(Stage==9){
    float pixel[]{float(LOWORD(ButtonPoint)),float(HIWORD(ButtonPoint))};
    void* hit=nullptr;
    leaf::Select_Mouse_Widget_XP(engine::ui::Peek_Command_Bar(),pixel,&hit);
    if(hit!=Button||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hit),0)!=ability)
     return Finish(frame,"early-button-unavailable");
    std::fprintf(stderr,"Fork suite %s hover: actor=%u ability=%d frame=%u x=%u y=%u remaining=%d\n",
                 prefix,hero,ability,frame,unsigned(LOWORD(ButtonPoint)),unsigned(HIWORD(ButtonPoint)),remaining);
    hover(pixel);return;
   }
   if(Stage<12){
    const bool down=Stage==10;
    auto* queue=events::Outgoing_Field<events::Event_Queue>();
    const int before=queue->Count;
    SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,Point);
    std::fprintf(stderr,"Fork suite %s input: actor=%u ability=%d frame=%u down=%u remaining=%d\n",
                 prefix,hero,ability,frame,unsigned(down),remaining);
    if(queue->Count!=before)return Finish(frame,"early-command");
    Attempt=frame;++Stage;return;
   }
   if(frame<Attempt+12)return;
   if(Read<int>(hud,0x948)==ability&&Read<int>(hud,0x940)>0&&Read<unsigned char>(hud,bribe?0x928:0x929))
    return Finish(frame,"early-reticle");
   Land_Clock_Snapshot(mode,hero,Subject,ability,prefix);
   if(occupied){
    for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
     auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
     if(!obj||(Read<unsigned char>(obj,0x3a0)&2))continue;
     auto* hint=Read<const char*>(obj,0x1c0);
     if(!hint||_stricmp(reinterpret_cast<const game_stl::String*>(hint+8)->c_str(),"garnak-fey"))continue;
     auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
     select->Field_244=1;select->Entries_48[0]=Subject;
     Publish_Mission_Command(select);
     auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
     move->PosX=Read<float>(obj,0x78);move->PosY=Read<float>(obj,0x7c);move->PosZ=Read<float>(obj,0x80);
     Publish_Mission_Command(move);
     std::fprintf(stderr,"Fork suite companion order: frame=%u pet=%u marker=%u x=%.2f y=%.2f\n",
                  frame,Subject,Read<unsigned>(obj,0x50),move->PosX,move->PosY);
     Attempt=frame;Stage=13;return;
    }
    return Finish(frame,"missing-compound");
   }
   std::fprintf(stderr,"Fork suite early observed: actor=%u ability=%d frame=%u active=0 remaining=%d\n",
                hero,ability,frame,remaining);
   return Finish(frame,"observed");
  }
  if(Stage==4){
   std::fprintf(stderr,"Fork suite reticle: kind=%d mode=%d count=%d action=%d\n",Read<int>(hud,0x948),Read<int>(hud,0x94c),Read<int>(hud,0x940),Read<int>(hud,0x92c));
   // Bribe uses the object attack cursor. Summon uses ground placement.
   if(Read<int>(hud,0x948)!=ability||Read<int>(hud,0x940)!=1||
      !Read<unsigned char>(hud,bribe?0x928:0x929))return Finish(frame,"no-reticle");
   // The ability data owns the live companion reference. Check both
   // the reference and countdown before dispatch and after registration.
   if(!bribe){
    auto* data=Read<void*>(actor,0x100);
    if(!data||Read<unsigned>(data,0x39c)!=0x3fffff||Read<int>(data,0x3a0)>0)
     return Finish(frame,"existing-companion");
    std::fprintf(stderr,"Fork suite companion before: actor=%u linked=%u countdown=%d\n",
                 hero,Read<unsigned>(data,0x39c),Read<int>(data,0x3a0));
   }
   auto* tank=bribe?get(Target):nullptr;
   if(bribe&&(!tank||Read<int>(tank,0x58)!=0||!leaf::TacticalBribeAbilityClass_Can_Target(nullptr,actor,tank)))
    return Finish(frame,"target-unavailable");
   // Test targets through the same terrain query and interaction cursor used
   // by the release handler. A clear screen pixel alone can still hit a cliff.
   float pixel[2]{};
   bool legal=false;
   for(unsigned i=0;i<(bribe?1u:24u);++i){
    const float radius=i<8?52.f:i<16?40.f:60.f;
    const float angle=(i%8)*.785398163f;
    float world[]{Read<float>(pos,0)+radius*std::cos(angle),Read<float>(pos,4)+radius*std::sin(angle),Read<float>(pos,8)};
    if(!project(bribe?static_cast<char*>(tank)+0x78:static_cast<void*>(world),pixel)||
       pixel[0]<250||pixel[0]>1250||pixel[1]<70||pixel[1]>490)continue;
    if(Attack_Mouse_Pick(hud,pixel)!=tank)continue;
    float ground[4]{};
    leaf::Screen_Terrain_Point_TA(mode,int(pixel[0]),int(pixel[1]),ground);
    const auto cursor=leaf::Determine_Interaction_Cursor_ZR(hud,tank,ground,pixel,Read<void*>(hud,0x820),nullptr);
    const float distance=std::hypot(ground[0]-Read<float>(pos,0),ground[1]-Read<float>(pos,4));
    std::fprintf(stderr,"Fork suite candidate: pixel=%.0f,%.0f world=%.2f,%.2f distance=%.1f cursor=%u\n",
                 pixel[0],pixel[1],ground[0],ground[1],distance,unsigned(cursor));
    if(bribe?(cursor==19||cursor==21||cursor==27):(cursor==23&&distance>=30&&distance<=70)){legal=true;break;}
   }
   if(!legal)return Finish(frame,"no-legal-target");
   std::fprintf(stderr,"Fork suite land aim: frame=%u target=%u x=%.0f y=%.0f credits=%.2f\n",
                frame,Target,pixel[0],pixel[1],Read<float>(player,0x70));
   engine::graphics::Request_Development_Stage_Capture();
   hover(pixel);return;
  }
  if(Stage<7){
   const bool down=Stage==2||Stage==5;
   const int replay=Replay.Next(Stage<4?Stage-2:Stage-3,frame,Point);
   if(replay<0)return Finish(frame,"replay-diverged");
   if(!replay)return;
   Trace.Mouse(frame,"land",hero,ability,Point,down);
   auto* queue=events::Outgoing_Field<events::Event_Queue>();
   const int before=queue->Count;
   std::fprintf(stderr,"Fork suite land input: frame=%u stage=%u down=%u x=%u y=%u\n",
                frame,Stage,unsigned(down),unsigned(LOWORD(Point)),unsigned(HIWORD(Point)));
   SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,Point);
   if(queue->Count>before&&queue->Last){
    auto* event=queue->Last;
    std::fprintf(stderr,"Fork suite queued: frame=%u type=%d player=%d stage=%u\n",frame,int(event->Type),int(event->PlayerID),Stage);
    if(event->Type==TacticalSpecialAbilityWithDummyTargetEventClass::kEventType||event->Type==TacticalSpecialAbilityEventClass::kEventType){
     const int kind=Read<int>(event,0x250);
     std::fprintf(stderr,"Fork suite command: kind=%d mode=%d count=%d actor=%u target=%u\n",
      kind,Read<int>(event,0x24c),Read<int>(event,0x4c),Read<unsigned>(event,0x50),Read<unsigned>(event,0x48));
     if(kind==ability&&Read<int>(event,0x4c)==1&&Read<unsigned>(event,0x50)==hero)
      Trace.Record(frame,"land",hero,"ability","{\"id\":"+std::to_string(ability)+"}");
    }
   }
   Attempt=frame;++Stage;return;
  }
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!obj||(Read<unsigned char>(obj,0x3a0)&2)||Read<int>(obj,0x58)!=6)continue;
   if(bribe?Read<unsigned>(obj,0x50)!=Target:std::strcmp(Attack_Type_Name(obj),"CUDDLES_THE_RANCOR")!=0)continue;
   if(!bribe){
    auto* data=Read<void*>(actor,0x100);
    if(!data||get(Read<unsigned>(data,0x39c))!=obj)continue;
    std::fprintf(stderr,"Fork suite companion after: actor=%u linked=%u countdown=%d\n",
                 hero,Read<unsigned>(data,0x39c),Read<int>(data,0x3a0));
   }
   std::fprintf(stderr,"Fork suite land observed: frame=%u actor=%u subject=%u type=%s owner=6 credits=%.2f\n",
                frame,hero,Read<unsigned>(obj,0x50),Attack_Type_Name(obj),Read<float>(player,0x70));
   if(!clock.empty())Land_Timer(actor,ability).Log("effect",frame,hero,ability);
   if(writer){
    Effect=frame;Subject=Read<unsigned>(obj,0x50);Stage=8;
    engine::graphics::Request_Development_Stage_Capture();return;
   }
   return Finish(frame,"observed");
  }
  if(frame>Attempt+450)return Finish(frame,"no-effect");
 }
};

struct Bothawui_Intimidation {
 unsigned Last=0,Senator=0,Palace=0,Issued=0,Target=0,PalaceGone=0;
 unsigned Bribe=0,Bribed=0,Waypoint=0;
 int BribeMode=0;
 void Run(void* registry,unsigned frame,unsigned hero,const std::vector<unsigned>& force){
  if(Last&&frame<Last+15)return;
  auto find=[&](unsigned id)->void*{
   auto* obj=collision::Find_Object_By_Id(registry,id);
   return obj&&!(Read<unsigned char>(obj,0x3a0)&2)?obj:nullptr;
  };
  if(!Last){
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!obj||(Read<unsigned char>(obj,0x3a0)&2))continue;
    const auto* type=Attack_Type_Name(obj);
    if(!std::strcmp(type,"SENATOR_POLO_SELAB"))Senator=Read<unsigned>(obj,0x50);
    if(!std::strcmp(type,"SENATOR_POLOS_PALACE"))Palace=Read<unsigned>(obj,0x50);
   }
   if(!Senator||!Palace||force.size()!=3)throw std::runtime_error("Incomplete Bothawui party or story objects");
   engine::ui::Named_Callback_1403477d0(nullptr);
  }
  auto* unit=find(hero);
  auto* senator=find(Senator);
  auto* palace=find(Palace);
  unsigned alive=0,moving=0;
  for(auto id:force)if(auto* obj=find(id)){
   ++alive;
   if(leaf::GameObjectClass_Has_Active_Orders_OI(obj))++moving;
  }
  auto health=[](void* obj){return obj?Read<float>(obj,0x5c):0.f;};
  auto x=[](void* obj){return obj?Read<float>(obj,0x78):0.f;};
  auto y=[](void* obj){return obj?Read<float>(obj,0x7c):0.f;};
  if(!Last||frame/150!=Last/150||(!palace&&!PalaceGone)){
   std::fprintf(stderr,"Fork intimidation sample: frame=%u alive=%u busy=%u hero=%.1f,%.1f hp=%.1f palace=%.1f senator=%.1f,%.1f life=%.1f\n",
     frame,alive,moving,x(unit),y(unit),health(unit),health(palace),x(senator),y(senator),health(senator));
   std::fflush(stderr);
  }
  Last=frame;
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  auto* victory=Read<void*>(mode,0x28);
  if(!unit||!senator||(victory&&Read<unsigned char>(victory,0x20)))return;
  // Allow the story to restore the senator and move him out of hiding
  // before issuing the next order, using the same cadence as retries.
  if(!palace){
   if(!PalaceGone)PalaceGone=frame;
   static const bool early=engine::development::Environment("EAW_FORK_INTIMIDATION")=="early";
   if((!early&&frame<PalaceGone+180)||(x(senator)>2300.f&&y(senator)>2300.f))return;
  }
  unsigned next=palace?Palace:Senator;
  static const bool direct=engine::development::Environment("EAW_FORK_INTIMIDATION")=="direct";
  static const bool flank=engine::development::Environment("EAW_FORK_INTIMIDATION")=="flank";
  if(!direct&&palace){
   auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
   if(!Issued){
    auto* type=Read<void*>(unit,0x298);
    auto** end=Read<void**>(type,0x1aa0);
    for(auto** it=Read<void**>(type,0x1a98);it!=end;++it)if(*it){
     const auto* name=Slot<const char*(*)(void*)>(*it,2)(*it);
     if(!_stricmp(name,"Tactical_Bribe_Ability"))BribeMode=Read<int>(*it,0x38);
    }
    if(!BribeMode)throw std::runtime_error("Missing tactical bribe");
    auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
    move->PosX=flank?1390.f:1580.f;move->PosY=1100.f;move->PosZ=0.f;
    Publish_Mission_Command(move);
    Issued=frame;
    std::fprintf(stderr,"Fork intimidation approach: frame=%u mode=%d target=%.1f,%.1f\n",frame,BribeMode,move->PosX,move->PosY);
    std::fflush(stderr);return;
   }
   if(Bribe){
    auto* obj=find(Bribe);
    if(obj&&Read<int>(obj,0x58)==6){
     Bribed=Bribe;
     std::fprintf(stderr,"Fork intimidation bribe accepted: frame=%u id=%u credits=%.2f\n",frame,Bribe,Read<float>(player,0x70));
     std::fflush(stderr);
     engine::graphics::Request_Development_Stage_Capture();
    }else if(obj&&frame<Issued+300)return;
    Bribe=0;
   }
   if(!Bribed&&leaf::Can_Perform_Object_Action_VN(unit,59,1,1)){
    for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
     auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
     if(!obj||(Read<unsigned char>(obj,0x3a0)&2)||Read<int>(obj,0x58)!=0||
        std::strcmp(Attack_Type_Name(obj),"T2B_TANK")||
        std::hypot(x(unit)-x(obj),y(unit)-y(obj))>180.f||
        leaf::Check_Mode_Grid_Points_PC(mode,6,obj,0)||!leaf::TacticalBribeAbilityClass_Can_Target(nullptr,unit,obj))continue;
     Bribe=Read<unsigned>(obj,0x50);
     auto* event=static_cast<TacticalSpecialAbilityEventClass*>(events::Create_Tactical_Special_Ability_Event());
     event->Mask_48=Bribe;
     event->Entries_50[0]=hero;
     event->Count_4c=1;
     event->Field_24c=BribeMode;
     event->Field_250=59;
     Publish_Mission_Command(event);
     Issued=frame;
     std::fprintf(stderr,"Fork intimidation bribe: frame=%u target=%u mode=%d credits=%.2f\n",frame,Bribe,BribeMode,Read<float>(player,0x70));
     std::fflush(stderr);return;
    }
   }
   if(!Bribed&&!Target&&moving&&frame<Issued+1300)return;
   if(Bribed&&!Target){
    const float route[][2]={{flank?1070.f:1510.f,flank?550.f:590.f},{620,400}};
    if(Waypoint&&frame<Issued+1300&&
       std::hypot(x(unit)-route[Waypoint-1][0],y(unit)-route[Waypoint-1][1])>75.f&&
       (moving||frame<Issued+150))return;
    if(Waypoint<2){
     auto* selection=static_cast<SelectEventClass*>(events::Create_Select_Event());
     selection->Field_244=0;
     for(auto id:force)if(find(id))selection->Entries_48[selection->Field_244++]=id;
     if(auto* obj=find(Bribed);obj&&Read<int>(obj,0x58)==6)selection->Entries_48[selection->Field_244++]=Bribed;
     Publish_Mission_Command(selection);
     auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
     move->PosX=route[Waypoint][0];move->PosY=route[Waypoint][1];move->PosZ=0.f;
     Publish_Mission_Command(move);
     Issued=frame;++Waypoint;
     std::fprintf(stderr,"Fork intimidation waypoint: frame=%u index=%u count=%d target=%.1f,%.1f\n",
       frame,Waypoint,selection->Field_244,move->PosX,move->PosY);
     std::fflush(stderr);return;
    }
   }
  }
  if(Target==next&&(moving||frame<Issued+180))return;
  auto* attack=static_cast<AttackEventClass*>(events::Create_Attack_Event());
  attack->Target_ID=next;
  for(auto id:force)if(find(id))attack->Target_List[attack->Target_Count++]=id;
  if(Bribed)if(auto* obj=find(Bribed);obj&&Read<int>(obj,0x58)==6)attack->Target_List[attack->Target_Count++]=Bribed;
  Publish_Mission_Command(attack);
  Target=next;Issued=frame;
  std::fprintf(stderr,"Fork intimidation order: frame=%u target=%u type=%s count=%d\n",
    frame,Target,Attack_Type_Name(find(Target)),attack->Target_Count);
  std::fflush(stderr);
  if(Target==Palace||Target==Senator)engine::graphics::Request_Development_Stage_Capture();
 }
};

struct Utapau_Extraction {
 unsigned Last=0,Issued=0,Target=0,Clear=0,Pickup=0,Shuttle=0,Garnak=0;
 std::vector<unsigned> Guards;
 unsigned Generator=0,Requested=0,Pet=0;
 int Summon=0;

 void Move(unsigned actor,void* destination,unsigned frame,const char* phase){
  auto* selection=static_cast<SelectEventClass*>(events::Create_Select_Event());
  selection->Entries_48[0]=actor;
  selection->Field_244=1;
  Publish_Mission_Command(selection);
  auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
  move->PosX=Read<float>(destination,0x78);
  move->PosY=Read<float>(destination,0x7c);
  move->PosZ=Read<float>(destination,0x80);
  Publish_Mission_Command(move);
  Issued=frame;
  std::fprintf(stderr,"Fork extract move: phase=%s frame=%u actor=%u target=%u x=%.2f y=%.2f\n",
    phase,frame,actor,Read<unsigned>(destination,0x50),move->PosX,move->PosY);
  std::fflush(stderr);
 }
 void Run(void* registry,unsigned frame,unsigned hero,const std::vector<unsigned>& force){
  if(Last&&frame<Last+20)return;
  auto find=[&](unsigned id)->void*{
   auto* obj=collision::Find_Object_By_Id(registry,id);
   return obj&&!(Read<unsigned char>(obj,0x3a0)&2)?obj:nullptr;
  };
  if(!Last){
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!obj||(Read<unsigned char>(obj,0x3a0)&2))continue;
    const unsigned id=Read<unsigned>(obj,0x50);
    if(Read<int>(obj,0x58)==6&&!std::strcmp(Attack_Type_Name(obj),"UNDERWORLD_HERO_SHUTTLE_LANDING"))Shuttle=id;
    auto* hint=Read<const char*>(obj,0x1c0);
    if(!hint)continue;
    auto* name=reinterpret_cast<const game_stl::String*>(hint+8)->c_str();
    if(!_stricmp(name,"compound"))Guards.push_back(id);
    else if(!_stricmp(name,"power"))Generator=id;
    else if(!_stricmp(name,"garnak-fey"))Garnak=id;
   }
   if(!Shuttle||!Garnak||Guards.size()!=12||!Generator)throw std::runtime_error("Missing Utapau extraction markers");
   std::fprintf(stderr,"Fork extract start: frame=%u hero=%u shuttle=%u garnak=%u power=%u guards=%zu\n",
     frame,hero,Shuttle,Garnak,Generator,Guards.size());
   engine::ui::Named_Callback_1403477d0(nullptr);
  }
  auto* unit=find(hero);
  auto* captive=find(Garnak);
  auto* ship=find(Shuttle);
  if(!unit||!captive||!ship)return;
  auto* power=find(Generator);
  unsigned guards=0,next=0,alive=0,moving=0;
  float best=1e10f,cx=0,cy=0;
  for(auto id:force)if(id!=hero)if(auto* obj=find(id)){
   ++alive;
   cx+=Read<float>(obj,0x78);cy+=Read<float>(obj,0x7c);
   if(leaf::GameObjectClass_Has_Active_Orders_OI(obj))++moving;
  }
  if(alive){cx/=alive;cy/=alive;}
  for(auto id:Guards)if(auto* obj=find(id)){
   ++guards;
   const float dx=Read<float>(obj,0x78)-cx,dy=Read<float>(obj,0x7c)-cy;
   const float score=dx*dx+dy*dy+(!std::strcmp(Attack_Type_Name(obj),"PLEX_SOLDIER_TEAM")?1.e7f:0.f);
   if(score<best){next=id;best=score;}
  }
  const float x=Read<float>(unit,0x78),y=Read<float>(unit,0x7c);
  auto distance=[&](void* obj){return std::hypot(x-Read<float>(obj,0x78),y-Read<float>(obj,0x7c));};
  if(!Last){
   auto* data=Read<void*>(unit,0x100);
   auto* type=data?Read<void*>(data,0x20):nullptr;
   if(!type||type!=Read<void*>(unit,0x298))throw std::runtime_error("Utapau hero ability type mismatch");
   auto** begin=Read<void**>(type,0x1a98);
   auto** end=Read<void**>(type,0x1aa0);
   for(auto** it=begin;it!=end;++it)if(*it){
    using Name=const char*(*)(void*);
    auto* name=(*reinterpret_cast<Name**>(*it))[2](*it);
    int mode=Read<int>(*it,0x38);
    std::fprintf(stderr,"Fork extract ability: name=%s mode=%d\n",name,mode);
    if(!_stricmp(name,"Summon_Ability"))Summon=mode;
   }
   std::fflush(stderr);
  }
  if(Summon&&!Requested&&leaf::Can_Perform_Object_Action_VN(unit,73,1,1)){
   auto* event=static_cast<TacticalSpecialAbilityWithDummyTargetEventClass*>(
    leaf::Construct_Tactical_Dummy_Target_Event(game_stl::Game_New(sizeof(TacticalSpecialAbilityWithDummyTargetEventClass))));
   event->Target_List[0]=hero;
   event->Target_Count=1;
   event->Field_0x24c=Summon;
   event->Field_0x250=73;
   event->Dummy_Target_IDs[0]=x-40;
   event->Dummy_Target_IDs[1]=y+50;
   event->Dummy_Target_IDs[2]=Read<float>(unit,0x80);
   event->Dummy_Target_Param=6;
   Publish_Mission_Command(event);
   Requested=frame;
   std::fprintf(stderr,"Fork extract summon: frame=%u mode=%d hero=%u\n",frame,Summon,hero);
   std::fflush(stderr);
  }
  if(Requested&&!Pet&&frame>Requested){
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!obj||Read<int>(obj,0x58)!=6||!std::strstr(Attack_Type_Name(obj),"RANCOR"))continue;
    Pet=Read<unsigned>(obj,0x50);
    std::fprintf(stderr,"Fork extract summon observed: frame=%u id=%u type=%s\n",frame,Pet,Attack_Type_Name(obj));
    std::fflush(stderr);break;
   }
  }
  if(!Last||frame/200!=Last/200){
   if(auto* pet=find(Pet))std::fprintf(stderr,"Fork extract companion: frame=%u id=%u health=%.1f x=%.1f y=%.1f\n",
      frame,Pet,Read<float>(pet,0x5c),Read<float>(pet,0x78),Read<float>(pet,0x7c));
   auto* target=find(Target);
   std::fprintf(stderr,"Fork extract sample: frame=%u alive=%u moving=%u center=%.1f,%.1f hero=%.1f,%.1f hp=%.1f power=%u guards=%u target=%u life=%.1f garnak=%d distance=%.1f shuttle=%.1f\n",
     frame,alive,moving,cx,cy,x,y,Read<float>(unit,0x5c),unsigned(power!=nullptr),guards,Target,
     target?Read<float>(target,0x5c):0.f,Read<int>(captive,0x58),distance(captive),distance(ship));
   std::fflush(stderr);
  }
  Last=frame;
  if(power||guards){
   if(find(Target)&&frame<Issued+800)return;
   Target=power?Generator:next;
   if(!alive&&power)throw std::runtime_error("Utapau escort lost");
   auto* attack=static_cast<AttackEventClass*>(events::Create_Attack_Event());
   attack->Target_ID=Target;
   for(auto id:force)if(find(id)){
    if(id==hero&&power)continue;
    attack->Target_List[attack->Target_Count++]=id;
   }
   if(Pet&&find(Pet))attack->Target_List[attack->Target_Count++]=Pet;
   if(!attack->Target_Count){delete attack;throw std::runtime_error("No available Utapau group");}
   Publish_Mission_Command(attack);Issued=frame;
   std::fprintf(stderr,"Fork extract order: frame=%u target=%u type=%s count=%d\n",
     frame,Target,Attack_Type_Name(find(Target)),attack->Target_Count);
   std::fflush(stderr);return;
  }
  if(!Clear){
   Clear=frame;
   engine::graphics::Request_Development_Stage_Capture();
   Move(hero,captive,frame,"pickup");
  }else if(!Pickup&&Read<int>(captive,0x58)!=0){
   Pickup=frame;
   engine::graphics::Request_Development_Stage_Capture();
   Move(hero,ship,frame,"return");
  }else if(frame>Issued+200&&!leaf::GameObjectClass_Has_Active_Orders_OI(unit)){
   auto* destination=Pickup?ship:captive;
   if(distance(destination)>(Pickup?48.f:43.f))Move(hero,destination,frame,Pickup?"return":"pickup");
  }
 }
};
}
bool Land_Clock_Reader(){
 static const bool enabled=engine::development::Background()&&
   engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
   engine::development::Environment("EAW_FORK_LAND_CLOCK")=="load";
 return enabled;
}
namespace {
struct Land_Restart {
 unsigned Hero=0,Subject=0,Loaded=0,Last=0;
 int Ability=0;
 Land_Ability_Probe Cast;
};
Land_Restart& Restart_Cast(){static Land_Restart state;return state;}
}
unsigned Observe_Land_Clock_Load(void* mode){
 auto& r=Restart_Cast();
 auto id=[](const char* key){
  const auto value=std::stoul(engine::development::Environment(key));
  if(!value||value>=0x3fffff)throw std::runtime_error("Invalid land checkpoint ID");
  return static_cast<unsigned>(value);
 };
 r.Hero=id("EAW_FORK_CLOCK_HERO");
 r.Subject=engine::development::Environment("EAW_FORK_CLOCK_SUBJECT")=="0"?0:id("EAW_FORK_CLOCK_SUBJECT");
 r.Ability=id("EAW_FORK_CLOCK_ABILITY");
 if(r.Ability!=59&&r.Ability!=73)throw std::runtime_error("Unknown land checkpoint");
 r.Loaded=Read<unsigned>(mode,0x10);
 Land_Clock_Snapshot(mode,r.Hero,r.Subject,r.Ability,"loaded");
 return r.Ability==59?6u:26u;
}
void Probe_Land_Recast(void* mode){
 auto& r=Restart_Cast();
 const auto frame=Read<unsigned>(mode,0x10);
 if(frame<=r.Last||r.Cast.Done)return;
 r.Last=frame;
 Trace_Suite_Definitions();
 auto* registry=Read<void*>(mode,0x18);
 auto* actor=collision::Find_Object_By_Id(registry,r.Hero);
 if(!actor||Read<unsigned char>(actor,0x3a0)&2)return r.Cast.Finish(frame,"hero-unavailable");
 if(!r.Cast.Start){
  Land_Timer timer(actor,r.Ability);
  if(frame>=r.Loaded+4200)return r.Cast.Finish(frame,"deadline");
  if((frame-r.Loaded)%300==0||timer.Remaining==1)timer.Log("waiting",frame,r.Hero,r.Ability);
  if(timer.Remaining!=0||!Current().Input_Enabled||Modifiers())return;
  if(r.Ability==73){
   auto* data=Read<void*>(actor,0x100);
   if(!data||Read<unsigned>(data,0x39c)!=0x3fffff)return;
  }
  timer.Log("ready",frame,r.Hero,r.Ability);
  r.Cast.Start=frame;
 }
 if(Current().Input_Enabled&&!Modifiers())r.Cast.Run(mode,registry,frame,r.Hero,r.Ability==59);
}
void Trace_Menu_Ability_Definitions(){Trace_Suite_Definitions();}
void Probe_Defiler_Objectives(void* mode,unsigned updates,unsigned renders){
 Trace_Suite_Definitions();
 static Orders_Probe p;
 static unsigned hero=0x3fffff;
 static std::vector<unsigned> force;
 auto* registry=Read<void*>(mode,0x18);
 const unsigned frame=Read<unsigned>(mode,0x10);
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 auto step=[&](unsigned phase){p.Phase=phase;p.Tick=GetTickCount();p.Render=renders;};
 auto waited=[&](){return renders>p.Render+2&&GetTickCount()-p.Tick>=100;};
 auto hover=[&](int x,int y,unsigned phase){
  p.Point=MAKELPARAM(x,y);
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,p.Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p.Point));
  step(phase);
 };
 static const bool extract=engine::development::Environment("EAW_FORK_UTAPAU_EXTRACT")=="1";
 static const bool intimidate=!engine::development::Environment("EAW_FORK_INTIMIDATION").empty();
 if(frame>=((extract||intimidate)?15000u:4500u))throw std::runtime_error("Defiler mission did not resolve");
 if(!Current().Input_Enabled||Modifiers())return;
 if(!p.Phase){
  auto** modes=*engine::modes::Manager_Field<void**,0x48>();
  if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||!modes[1]||
     *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Defiler mission lacks suspended campaign");
  if(!intimidate)utapau.Trace(modes[1],"suspended");
  const int before=queue->Count;
  if(!leaf::Select_All_Command_XN()||queue->Count!=before+1||!queue->Last||
     queue->Last->Type!=SelectAllEventClass::kEventType||queue->Last->PlayerID!=6)
   throw std::runtime_error("Defiler Select All did not enqueue");
  p.Started=updates;
  std::fprintf(stderr,"Fork compound select: frame=%u player=6 type=37 update=%u\n",frame,updates);
  std::fflush(stderr);step(1);return;
 }
 if(p.Phase==1){
  if(updates<p.Started+6)return;
  auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),6);
  const auto* head=reinterpret_cast<const char*>(list)+8;
  const auto* node=Read<const void*>(head,8);
  const int count=Read<int>(list,0x30);
  if(count<2||count>64)throw std::runtime_error("Unexpected Defiler selection size");
  for(int i=0;i<count;++i,node=Read<const void*>(node,8)){
   if(!node||node==head||!Read<char*>(node,0x18))throw std::runtime_error("Incomplete Defiler selection");
   auto* obj=Read<char*>(node,0x18)-0x18;
   const unsigned id=Read<unsigned>(obj,0x50);
   if(collision::Find_Object_By_Id(registry,id)!=obj||Read<int>(obj,0x58)!=6)
    throw std::runtime_error("Unexpected Defiler selection member");
   if(!std::strcmp(Attack_Type_Name(obj),intimidate?"TYBER_ZANN":"SILRI"))hero=id;
   force.push_back(id);
   std::fprintf(stderr,"Fork compound member: id=%u type=%s\n",id,Attack_Type_Name(obj));
  }
  if(hero==0x3fffff)throw std::runtime_error("Mission hero missing from selection");
  std::fprintf(stderr,"Fork compound selected: frame=%u count=%d hero=%u\n",frame,count,hero);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  if(extract||intimidate){step(7);return;}
  hover(35,585,2);return;
 }
 static const bool suite=engine::development::Background()&&engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1";
 if(suite&&(intimidate||extract)){
  static Land_Ability_Probe probe;
  probe.Run(mode,registry,frame,hero,intimidate);
  return;
 }
 if(intimidate){
  static Bothawui_Intimidation route;
  route.Run(registry,frame,hero,force);
  return;
 }
 if(extract){
  static Utapau_Extraction route;
  route.Run(registry,frame,hero,force);
  return;
 }
 if(p.Phase==2||p.Phase==4){
  if(!waited())return;
  const bool left=p.Phase==4;
  SendMessageA(Current().Window,left?WM_LBUTTONDOWN:WM_RBUTTONDOWN,left?MK_LBUTTON:MK_RBUTTON,p.Point);
  step(p.Phase+1);return;
 }
 if(p.Phase==3){
  if(!waited())return;
  const int before=queue->Count;
  SendMessageA(Current().Window,WM_RBUTTONUP,0,p.Point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=6)
   throw std::runtime_error("Utapau radar click did not queue a move");
  auto* order=static_cast<MoveToPositionEventClass*>(event);
  std::fprintf(stderr,"Fork compound order: frame=%u player=6 type=1 pixel=%u,%u target=%.3f,%.3f\n",
               frame,unsigned(LOWORD(p.Point)),unsigned(HIWORD(p.Point)),order->PosX,order->PosY);
  std::fflush(stderr);hover(35,585,4);return;
 }
 if(p.Phase==5){
  if(!waited())return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);
  if(engine::ui::Peek_Command_Bar())engine::ui::Named_Callback_1403477d0(nullptr);
  step(6);
 }
 if(p.LastTrace&&frame<p.LastTrace+100)return;
 unsigned alive=0,moving=0,guards=0,power=0,towers=0;
 for(auto id:force){
  auto* obj=collision::Find_Object_By_Id(registry,id);
  if(!obj||(Read<unsigned char>(obj,0x3a0)&2))continue;
  ++alive;
  if(leaf::GameObjectClass_Has_Active_Orders_OI(obj))++moving;
 }
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* obj=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!obj||(Read<unsigned char>(obj,0x3a0)&2))continue;
  auto* hint=Read<const char*>(obj,0x1c0);
  if(!hint)continue;
  auto* name=reinterpret_cast<const game_stl::String*>(hint+8)->c_str();
  if(!_stricmp(name,"compound"))++guards;
  else if(!_stricmp(name,"turbo"))++towers;
  else if(!_stricmp(name,"power"))++power;
  else if(_stricmp(name,"garnak-fey"))continue;
  if(!p.LastTrace)std::fprintf(stderr,"Fork compound marker: name=%s id=%u type=%s owner=%d x=%.2f y=%.2f\n",
    name,Read<unsigned>(obj,0x50),Attack_Type_Name(obj),Read<int>(obj,0x58),Read<float>(obj,0x78),Read<float>(obj,0x7c));
 }
 auto* unit=collision::Find_Object_By_Id(registry,hero);
 std::fprintf(stderr,"Fork compound sample: frame=%u alive=%u moving=%u x=%.2f y=%.2f health=%.2f guards=%u towers=%u power=%u\n",
   frame,alive,moving,unit?Read<float>(unit,0x78):0,unit?Read<float>(unit,0x7c):0,unit?Read<float>(unit,0x5c):0,guards,towers,power);
 std::fflush(stderr);
 if(!p.LastTrace||frame/500!=p.LastTrace/500)engine::graphics::Request_Development_Stage_Capture();
 p.LastTrace=frame;
}
void Probe_Land_Contact(void* mode,unsigned updates,unsigned renders){
 if(Land_Retreat_Enabled()&&Retreat_State().Started)return;
 static Orders_Probe p;
 static unsigned actors[10]{};
 static const bool approach=Beacon_Approach_Enabled();
 // Keep the longer patrol check out of the northern defenders' line of fire.
 static const bool patrol=approach&&engine::development::Environment("EAW_FORK_BEACON_PATROL")=="1";
 static const POINT away=patrol?POINT{162,695}:POINT{120,669};
 static unsigned soldiers[18]{},outbound=0,inbound=0,inside_since=0;
 if(approach&&p.Phase==16)return;
 static const bool resupply=engine::development::Environment("EAW_FORK_LAND_RESUPPLY")=="1";
 static Company_Drop second;
 static bool joined=false,recovering=false;
 static unsigned recovery=0;
 const bool combined=land_sources.WalkerSource!=0x3fffff;
 const unsigned actor_count=joined?10:combined?6:2;
 static bool north=false;
 // The northern barracks can fall with defenders elsewhere on Dathomir.
 // Scout a fixed circuit through the radar using the surviving selection.
 // Only ordinary movement and the units' own auto-acquisition apply here.
 static constexpr POINT circuit[]={{118,559},{140,609},{120,670},{68,617},{64,651},{120,669},{120,695}};
 static unsigned leg=0,idle_since=0;
 auto* registry=Read<void*>(mode,0x18);
 const int local=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
 auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),local));
 if(!player||!registry)throw std::runtime_error("Missing land player or registry");
 auto step=[&](unsigned phase){p.Phase=phase;p.Tick=GetTickCount();p.Render=renders;};
 auto waited=[&](){return renders>p.Render+2&&GetTickCount()-p.Tick>=100;};
 auto hover=[&](int x,int y,unsigned phase){
  p.Point=MAKELPARAM(x,y);
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,p.Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(p.Point));
  step(phase);
 };
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 // Return the camera to the owned beacon. A camera click does not
 // redirect any of the units already fighting in the north.
 if(p.Phase==11||p.Phase==12){
  if(!waited()||Modifiers())return;
  const bool down=p.Phase==11;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,p.Point);
  step(p.Phase+1);return;
 }
 if(p.Phase==13){
  if(!waited())return;
  second.Run(mode,updates,renders,true);
  if(second.p.Phase!=12||updates<=second.p.LastTrace+3||Modifiers())return;
  const int before=queue->Count;
  if(!leaf::Select_All_Command_XN()||queue->Count!=before+1||!queue->Last||
     queue->Last->Type!=SelectAllEventClass::kEventType||queue->Last->PlayerID!=local)
   throw std::runtime_error("Resupply Select All did not enqueue");
  std::fprintf(stderr,"Fork land regroup: player=%d type=37 source=%u update=%u\n",local,second.p.Id,updates);
  p.Started=updates;step(14);return;
 }
 if(!p.Phase){
  if(Modifiers()||!Current().Input_Enabled)return;
  const int before=queue->Count;
  if(!leaf::Select_All_Command_XN()||queue->Count!=before+1||!queue->Last||
     queue->Last->Type!=SelectAllEventClass::kEventType||queue->Last->PlayerID!=local)
   throw std::runtime_error("Land Select All did not enqueue");
  p.Started=updates;
  std::fprintf(stderr,"Fork land force requested: player=%d type=%d update=%u frame=%u\n",local,queue->Last->Type,updates,Read<unsigned>(mode,0x10));
  std::fflush(stderr);step(1);return;
 }
 if(p.Phase==1||p.Phase==14){
  if(updates<p.Started+6)return;
  auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),local);
  const auto* head=reinterpret_cast<const char*>(list)+8;
  const auto* node=Read<const void*>(head,8);
  const int count=Read<int>(list,0x30);
  unsigned found=0,walkers=0,source=0x3fffff,soldier_count=0;
  if(p.Phase==14){
   if(count<4||count>28)throw std::runtime_error("Unexpected regroup size");
   for(int i=0;i<count;++i,node=Read<const void*>(node,8)){
    if(!node||node==head||!Read<char*>(node,0x18))throw std::runtime_error("Incomplete regroup");
    auto* obj=Read<char*>(node,0x18)-0x18;
    const unsigned id=Read<unsigned>(obj,0x50);
    if(collision::Find_Object_By_Id(registry,id)!=obj||Read<int>(obj,0x58)!=local)
     throw std::runtime_error("Unexpected regroup owner");
    if(Read<unsigned>(obj,0x54)!=second.p.Id)continue;
    if(walkers>=4||std::strcmp(Attack_Type_Name(obj),"AT_ST_WALKER")||Read<void*>(obj,0x2b0))
     throw std::runtime_error("Unexpected regroup passenger");
    actors[6+walkers++]=id;
    std::fprintf(stderr,"Fork land regroup walker: id=%u source=%u x=%.2f y=%.2f\n",id,second.p.Id,Read<float>(obj,0x78),Read<float>(obj,0x7c));
   }
   if(walkers!=4)throw std::runtime_error("Missing walker after regroup");
   joined=true;
   std::fprintf(stderr,"Fork land regroup selected: count=%d leg=%u update=%u\n",count,leg,updates);
   std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
   if(leg)hover(circuit[leg-1].x,circuit[leg-1].y,2);else hover(85,553,2);
   return;
  }
  if(count!=(combined?24:20))throw std::runtime_error("Incomplete force after Select All");
  for(int i=0;i<count;++i,node=Read<const void*>(node,8)){
   if(!node||node==head||!Read<char*>(node,0x18))throw std::runtime_error("Incomplete land selection");
   auto* obj=Read<char*>(node,0x18)-0x18;
   auto* parent=Read<void*>(obj,0x2b0);
   auto id=Read<unsigned>(obj,0x50);
   if(parent){
    if(approach){
     if(soldier_count>=std::size(soldiers)||std::strcmp(Attack_Type_Name(obj),"SQUAD_STORMTROOPER"))
      throw std::runtime_error("Unexpected beacon assault selection");
     soldiers[soldier_count++]=id;
    }
    const unsigned origin=Read<unsigned>(obj,0x54);
    if(origin==0x3fffff||(source!=0x3fffff&&source!=origin))throw std::runtime_error("Land soldiers have inconsistent parent mode IDs");
    source=origin;
   }
   std::fprintf(stderr,"Fork land origin: id=%u source=%u\n",id,Read<unsigned>(obj,0x54));
   if(collision::Find_Object_By_Id(registry,id)!=obj||Read<int>(obj,0x58)!=local)
    throw std::runtime_error("Wrong land force owner or object");
   if(Withdraw_After_Loss()){
    if(land_sources.ForceCount>=std::size(land_sources.Force))throw std::runtime_error("Duplicate land withdrawal force");
    land_sources.Force[land_sources.ForceCount++]={id,Read<unsigned>(obj,0x54),parent?Read<unsigned>(parent,0x50):0x3fffffu,0};
   }
   if(!std::strcmp(Attack_Type_Name(obj),"STORMTROOPER_TEAM")&&found<2)actors[found++]=id;
   if(!std::strcmp(Attack_Type_Name(obj),"AT_ST_WALKER")){
    if(!combined||parent||walkers>=4||Read<unsigned>(obj,0x54)!=land_sources.WalkerSource)
     throw std::runtime_error("Unexpected walker in combined selection");
    actors[2+walkers++]=id;
   }
   std::fprintf(stderr,"Fork land force member: id=%u type=%s owner=%d parent=%u x=%.2f y=%.2f\n",
     id,Attack_Type_Name(obj),local,parent?Read<unsigned>(parent,0x50):0x3fffff,Read<float>(obj,0x78),Read<float>(obj,0x7c));
  }
  if(found!=2||actors[0]==actors[1]||walkers+2!=actor_count)throw std::runtime_error("Incomplete land team selection");
  land_sources.Deployment(source);
  auto& roster=Battle_Roster();
  roster.count=land_sources.Count-2;
  std::copy_n(land_sources.Ids+2,roster.count,roster.ids);
  std::fprintf(stderr,"Fork land force selected: player=%d count=%d update=%u render=%u\n",local,count,updates,renders);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  if(approach){
   if(combined||soldier_count!=std::size(soldiers))throw std::runtime_error("Missing landing infantry");
   hover(away.x,away.y,2);return;
  }
  hover(103,581,2);return;
 }
 // Toggle the profile's waypoint action while the original move is live.
 // This is local window input. The game builds and releases both lists.
 static const bool waypoints=resupply&&engine::development::Environment("EAW_FORK_LAND_WAYPOINTS")=="1";
 static unsigned preview=0,preview_render=0;
 if(waypoints&&p.Phase==4&&!north&&preview<4){
  // Keep the camera on the moving selection until the preview clears.
  if(updates<p.Started+65)return;
  if(Modifiers()||!Current().Input_Enabled||renders<preview_render+3)return;
  auto* hud=engine::ui::HUD_Field<void,0>();
  auto size=[&](unsigned offset){
   const auto first=Read<std::uintptr_t>(hud,offset),last=Read<std::uintptr_t>(hud,offset+8);
   if(last<first||(last-first)%sizeof(void*))throw std::runtime_error("Invalid waypoint list");
   return (last-first)/sizeof(void*);
  };
  const auto lines=size(0x8e8),models=size(0x900);
  auto* active=engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>();
  if(preview==0||preview==2){
   if(bool(*active)!=(preview==2))throw std::runtime_error("Unexpected waypoint toggle");
   auto* settings=player_profile::Field<void>(&PlayerProfileClass::KeySettings);
   unsigned key=1;
   while(key<256&&leaf::Find_Key_Binding_BZ(settings,key)!=0x12)++key;
   if(key==256)throw std::runtime_error("No waypoint hotkey");
   SendMessageA(Current().Window,WM_KEYDOWN,key,1);
   SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);
   if(bool(*active)!=(preview==0))throw std::runtime_error("Waypoint key did not toggle");
   std::fprintf(stderr,"Fork land waypoint toggle: key=%u active=%u update=%u\n",key,unsigned(*active),updates);
  }else{
   if(preview==1&&(!lines||!models)){
    if(updates>p.Started+600)throw std::runtime_error("Missing forecast during movement");
    return;
   }
   if(preview==3&&(lines||models))throw std::runtime_error("Waypoint forecast did not clear");
   std::fprintf(stderr,"Fork land waypoint lists: lines=%zu models=%zu update=%u\n",lines,models,updates);
   if(preview==1)engine::graphics::Request_Development_Stage_Capture();
  }
  ++preview;preview_render=renders;std::fflush(stderr);return;
 }
 if(p.Phase==2||p.Phase==4||p.Phase==7){
  if(!waited()||Modifiers())return;
  const bool left=p.Phase==4;
  SendMessageA(Current().Window,left?WM_LBUTTONDOWN:WM_RBUTTONDOWN,left?MK_LBUTTON:MK_RBUTTON,p.Point);
  step(p.Phase+1);return;
 }
 if(p.Phase==3){
  if(!waited())return;
  const int before=queue->Count;
  SendMessageA(Current().Window,WM_RBUTTONUP,0,p.Point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=local)
   throw std::runtime_error("Land force did not queue one movement event");
  auto* order=static_cast<MoveToPositionEventClass*>(event);
  std::fprintf(stderr,"Fork land contact order: player=%d type=%d pixel=%d,%d target=%.3f,%.3f update=%u\n",
    local,event->Type,LOWORD(p.Point),HIWORD(p.Point),order->PosX,order->PosY,updates);
  std::fflush(stderr);
  if(approach){
   if(!outbound)outbound=updates;else inbound=updates;
   if(inbound)hover(120,695,4);else hover(away.x,away.y,4);
  }else if(recovering)hover(120,690,4);
  else if(leg)hover(circuit[leg-1].x,circuit[leg-1].y,4);
  else if(north)hover(85,554,4);
  else hover(98,575,4);
  return;
 }
 if(p.Phase==5){
  if(!waited())return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);
  std::fprintf(stderr,"Fork land contact camera: pixel=%d,%d update=%u\n",LOWORD(p.Point),HIWORD(p.Point),updates);
  std::fflush(stderr);step(recovering?15:leg?10:joined?9:6);return;
 }
 if(p.Phase==8){
  if(!waited())return;
  const int before=queue->Count;
  SendMessageA(Current().Window,WM_RBUTTONUP,0,p.Point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=AttackEventClass::kEventType||event->PlayerID!=local){
   std::fprintf(stderr,"Fork land attack rejected: target=%u added=%d event=%d modifiers=%u update=%u\n",
      p.Id,queue->Count-before,event?int(event->Type):-1,unsigned(Modifiers()),updates);
   throw std::runtime_error("Land enemy click did not queue one attack");
  }
  auto* order=static_cast<AttackEventClass*>(event);
  std::fprintf(stderr,"Fork land contact attack: player=%d type=%d picked=%u target=%d count=%d update=%u\n",
   local,event->Type,p.Id,order->Target_ID,order->Target_Count,updates);
  std::fflush(stderr);step(9);return;
 }
 if(Withdraw_After_Loss()&&p.Phase==9&&Current().Input_Enabled&&!Modifiers()&&land_sources.Has_Dead_Soldier(registry)){
  land_sources.Observe_Force(mode,"request");
  Retreat_State().Started=updates;
  std::fprintf(stderr,"Fork land withdrawal requested: player=%d frame=%u update=%u\n",local,Read<unsigned>(mode,0x10),updates);
  std::fflush(stderr);
  return;
 }
 if(approach&&p.Phase==6){
  if(updates==p.LastTrace)return;
  p.LastTrace=updates;
  const unsigned wait=patrol?10000u:900u;
  if(updates>outbound+wait+5000)throw std::runtime_error("Beacon approach timed out");
  auto* beacon=collision::Find_Object_By_Id(registry,42460);
  if(!beacon)throw std::runtime_error("Lost landing point during approach");
  // Mirror the distance and type predicates of Find_Occupying_Owner_WG.
  // Owner changes and capacity are observed separately on simulation updates.
  const auto radius=Read<float>(Read<void*>(beacon,0x298),0x1fc0);
  float nearest=std::numeric_limits<float>::max();
  unsigned count=0,inside=0,closest=0;
  for(auto id:soldiers){
   auto* unit=collision::Find_Object_By_Id(registry,id);
   if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&0x42)||
      Read<unsigned char>(unit,0x3a7)||!Read<unsigned char>(Read<void*>(unit,0x298),0xe0))continue;
   float square=0;
   for(auto offset:{0x78,0x7c,0x80}){
    const auto delta=Read<float>(unit,offset)-Read<float>(beacon,offset);
    square+=delta*delta;
   }
   ++count;
   if(square<=radius*radius)++inside;
   if(square<nearest){nearest=square;closest=id;}
  }
  if(!count||!(radius>0))throw std::runtime_error("Missing capture-capable infantry or radius");
  const bool reached=inbound?inside!=0:nearest>400.f*400.f;
  if(!reached)inside_since=0;
  else if(!inside_since)inside_since=updates;
  static unsigned last_sample=0;
  if(updates>=last_sample+120||inside_since==updates){
   last_sample=updates;
   std::fprintf(stderr,"Fork beacon distance: returning=%u eligible=%u inside=%u closest=%u distance=%.3f radius=%.2f update=%u\n",
     unsigned(inbound!=0),count,inside,closest,std::sqrt(nearest),radius,updates);
  }
  if(!inside_since||Modifiers()||!Current().Input_Enabled)return;
  if(!inbound){
   if(updates<inside_since+wait&&Read<int>(beacon,0x58)==local)return;
   std::fprintf(stderr,"Fork beacon turn: outside_since=%u owner=%d update=%u\n",inside_since,Read<int>(beacon,0x58),updates);
   engine::graphics::Request_Development_Stage_Capture();
   inside_since=0;hover(120,695,2);return;
  }
  if(updates<inside_since+350||Read<int>(beacon,0x58)!=local||leaf::Player_Population_Limit_PB(registry,local)!=3)return;
  std::fprintf(stderr,"Fork beacon approach complete: inside_since=%u inside=%u owner=%d limit=3 update=%u\n",
    inside_since,inside,local,updates);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();step(16);return;
 }
 if(updates<p.LastTrace+100)return;
 p.LastTrace=updates;
 bool idle=true,alive=false;
 for(unsigned index=0;index<actor_count;++index){
  const auto id=actors[index];
  auto* unit=collision::Find_Object_By_Id(registry,id);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
  alive=true;
  const bool active=leaf::GameObjectClass_Has_Active_Orders_OI(unit);
  idle&=!active;
  std::fprintf(stderr,"Fork land route: id=%u active=%u x=%.2f y=%.2f update=%u\n",id,
    unsigned(active),Read<float>(unit,0x78),Read<float>(unit,0x7c),updates);
 }
 std::fflush(stderr);
 if(updates>=2000&&!p.Captured){p.Captured=true;engine::graphics::Request_Development_Stage_Capture();}
 if(updates>=2500&&!p.MotionCaptured){p.MotionCaptured=true;engine::graphics::Request_Development_Stage_Capture();}
 if(Modifiers())return;
 if(combined&&north&&(p.Phase==9||p.Phase==10||p.Phase==15)){
  auto* barracks=leg?nullptr:collision::Find_Object_By_Id(registry,p.Id);
  const bool destroyed=!barracks||(Read<unsigned char>(barracks,0x3a0)&2)||Read<float>(barracks,0x5c)<=0;
  // A company can be lost while the second barracks is still standing.
  // The camera and deployment panel leave the current attack in place.
  if(resupply&&!joined&&alive&&Current().Input_Enabled){
   const int used=leaf::Rounded_Group_Float_Sum_JL(registry,local);
   const int limit=leaf::Player_Population_Limit_PB(registry,local);
   auto* beacon=collision::Find_Object_By_Id(registry,42460);
   const bool owned=beacon&&Read<int>(beacon,0x58)==local&&!(Read<unsigned char>(beacon,0x3a0)&2);
   if(!recovery&&!owned&&limit==0){
    // The defenders can capture the original landing zone. Move back
    // through the radar and let normal beacon capture restore capacity.
    recovering=true;recovery=updates;idle_since=0;
    std::fprintf(stderr,"Fork land reclaim: player=%d beacon=42460 owned=0 used=%d limit=0 leg=%u update=%u\n",
       local,used,leg,updates);
    std::fflush(stderr);hover(120,695,2);return;
   }
   if(recovering){
    if(updates>recovery+5500)throw std::runtime_error("Landing zone was not recovered");
    if(!owned||limit!=3)return;
    recovering=false;step(leg?10:9);
    std::fprintf(stderr,"Fork land reclaimed: player=%d beacon=42460 owned=1 used=%d limit=%d update=%u\n",
       local,used,limit,updates);
    std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
   }
   if(owned&&limit==3&&used<limit){
    std::fprintf(stderr,"Fork land resupply: player=%d used=%d limit=%d leg=%u camera=120,690 update=%u\n",
      local,used,limit,leg,updates);
    std::fflush(stderr);idle_since=0;hover(120,690,11);return;
   }
  }
  // Units can keep fighting after their movement order ends. Wait for
  // a quiet interval before directing them to the next scouting point.
  const bool fighting=land_sources.LocalDamage;
  land_sources.LocalDamage=false;
  if(!alive||!idle||fighting){idle_since=0;return;}
  if(!destroyed)return;
  if(!idle_since){
   idle_since=updates;
   // Combat may interrupt the quiet interval several times at one stop.
   static unsigned captured_leg=~0u;
   if(!resupply||captured_leg!=leg){
    captured_leg=leg;
    engine::graphics::Request_Development_Stage_Capture();
   }
  }
  if(leg>=std::size(circuit)||updates-idle_since<600||!Current().Input_Enabled)return;
  // A late occupation can leave the surviving force idle north of the
  // beacon after the last sweep. Try the same radar approach as recovery
  // before deployment, without queuing another drop or claiming success.
  if(leg+1==std::size(circuit)){
   if(!resupply||!joined)return;
   auto* beacon=collision::Find_Object_By_Id(registry,42460);
   if(!beacon||(Read<unsigned char>(beacon,0x3a0)&2)||Read<int>(beacon,0x58)==local||
      leaf::Player_Population_Limit_PB(registry,local)!=0)return;
   std::fprintf(stderr,"Fork land late approach: player=%d beacon=42460 owner=%d limit=0 update=%u\n",
       local,Read<int>(beacon,0x58),updates);
  }
  auto point=circuit[leg++];
  std::fprintf(stderr,"Fork land scout: barracks=%u leg=%u idle_since=%u update=%u\n",p.Id,leg,idle_since,updates);
  std::fflush(stderr);idle_since=0;hover(point.x,point.y,2);return;
 }
 if(Land_Retreat_Enabled()&&!Withdraw_After_Loss()&&p.Phase==6){
  // Withdraw during the first group movement. The command bar controls
  // when the real retreat button is available.
  if(alive&&!idle&&updates>=p.Started+400&&Current().Input_Enabled){
   Retreat_State().Started=updates;
   std::fprintf(stderr,"Fork land withdrawal requested: player=%d frame=%u update=%u\n",local,Read<unsigned>(mode,0x10),updates);
   std::fflush(stderr);
  }
  if(updates>p.Started+1400)throw std::runtime_error("No moving land group for retreat");
  return;
 }
 if(!north&&p.Phase==9&&alive&&idle&&updates>4300){
  auto* target=collision::Find_Object_By_Id(registry,p.Id);
  if(target&&!(Read<unsigned char>(target,0x3a0)&2)&&Read<float>(target,0x5c)>0)return;
  north=true;
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Fork land advance: destroyed=%u update=%u\n",p.Id,updates);
  std::fflush(stderr);hover(85,553,2);return;
 }
 if(p.Phase!=6)return;
 auto* hud=engine::ui::HUD_Field<void,0>();
 RECT client{};GetClientRect(Current().Window,&client);
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
  const int owner=Read<int>(unit,0x58);
  if(owner<0||owner==local||!leaf_f::Get_Flag_Is_One(player,owner)||
     std::strcmp(Attack_Type_Name(unit),"R_GROUND_BARRACKS")||
     leaf::Check_Mode_Grid_Points_PC(mode,local,unit,0))continue;
  float x=0,y=0;
  if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),reinterpret_cast<float*>(static_cast<char*>(unit)+0x78),&x,&y,nullptr)||
     !(x>.23f&&x<.9f&&y>.08f&&y<.71f))continue;
  for(int offset:{-6,-3,0,-20,20,-40,40}){
   float pixel[]{std::floor(x*client.right),std::floor(y*client.bottom)+offset};
   void* token=nullptr;
   if(leaf::Pick_Object_At_Point_SO(hud,pixel,&token)!=unit)continue;
   // A newly revealed building can be pickable before the HUD offers
   // an attack. Respect the same cursor check as a player's right click.
   const auto* position=reinterpret_cast<const float*>(static_cast<char*>(unit)+0x78);
   const auto cursor=leaf::Determine_Interaction_Cursor_ZR(hud,unit,position,pixel,Read<void*>(hud,0x820),nullptr);
   if(cursor!=5&&cursor!=0x22)continue;
   p.Id=Read<unsigned>(unit,0x50);
   hover(int(pixel[0]),int(pixel[1]),7);
   std::fprintf(stderr,"Fork land contact pick: id=%u owner=%d type=%s visible=1 pixel=%d,%d update=%u\n",
    p.Id,owner,Attack_Type_Name(unit),LOWORD(p.Point),HIWORD(p.Point),updates);
   std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
  }
 }
}
void Observe_Land_Units(void* mode,unsigned updates){
 auto* registry=Read<void*>(mode,0x18);
 const int local=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
 const int count=Read<int>(registry,0x68);
 unsigned owned=0;
 const bool bothawui=engine::development::Environment("EAW_FORK_BOTHAWUI")=="1";
 if(bothawui){
  auto** modes=*engine::modes::Manager_Field<void**,0x48>();
  if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||!modes[1]||
     *static_cast<void***>(modes[1])!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Bothawui mission lacks suspended campaign");
  bothawui_campaign.Trace(modes[1],"suspended");
 }
 if(local<0||count<=0)throw std::runtime_error("No local player or land objects");
 for(int i=0;i<count;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
  if(bothawui){
   const auto* name=Attack_Type_Name(unit);
   if(!std::strcmp(name,"SENATOR_POLO_SELAB")||!std::strcmp(name,"SENATOR_POLOS_PALACE"))
    std::fprintf(stderr,"Fork Bothawui story object: id=%u owner=%d type=%s world=%.2f,%.2f\n",
      Read<unsigned>(unit,0x50),Read<int>(unit,0x58),name,Read<float>(unit,0x78),Read<float>(unit,0x7c));
  }
  if(Read<int>(unit,0x58)!=local)continue;
  ++owned;
  const auto* xyz=reinterpret_cast<const float*>(static_cast<const char*>(unit)+0x78);
  float x=0,y=0;
  const bool projected=leaf::Project_World_Point_BW(Read<void*>(mode,0x90),xyz,&x,&y,nullptr);
  std::fprintf(stderr,"Fork land unit: id=%u owner=%d type=%s world=%.2f,%.2f,%.2f projected=%u screen=%.4f,%.4f\n",
               Read<unsigned>(unit,0x50),local,Attack_Type_Name(unit),xyz[0],xyz[1],xyz[2],unsigned(projected),x,y);
 }
 std::fprintf(stderr,"Fork land registry: player=%d owned=%u objects=%d update=%u\n",local,owned,count,updates);
 std::fflush(stderr);
}

void Probe_Land_Orders(void* mode,unsigned updates,unsigned renders,unsigned source){
 static const bool raid=engine::development::Background()&&engine::development::Environment("EAW_FORK_REBEL_RAID")=="1";
 const bool reserve=Kuat_Drop_Enabled();
 static const bool flank=Kuat_Combined()&&engine::development::Environment("EAW_FORK_KUAT_FLANK")=="1";
 const bool bothawui=engine::development::Environment("EAW_FORK_BOTHAWUI")=="1";
 const bool mission=source==0x3fffff&&(bothawui||engine::development::Environment("EAW_FORK_DEFILER_MISSION")=="1");
 const bool minimap=!mission&&source==0x3fffff&&engine::development::Environment("EAW_FORK_MINIMAP_TEST")=="1";
 auto& state=land_orders;
 if(state.Phase==8)return;
 if(!state.Started)state.Started=updates;
 if(updates-state.Started>(minimap?2000u:flank?780u:450u))throw std::runtime_error("Timed out verifying land movement");
 auto* registry=Read<void*>(mode,0x18);
 auto* hud=engine::ui::HUD_Field<void,0>();
 const int local=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());
 if(state.Unit&&(collision::Find_Object_By_Id(registry,state.Id)!=state.Unit||Read<int>(state.Unit,0x58)!=local))
  throw std::runtime_error("Land order lost its team");
 auto selected=[](void* unit){return gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(unit));};
 auto active=[](void* unit){return leaf::GameObjectClass_Has_Active_Orders_OI(unit);};
 auto location=[](void* unit){return reinterpret_cast<const float*>(static_cast<char*>(unit)+0x78);};
 auto step=[&](unsigned phase){state.Phase=phase;state.Tick=GetTickCount();state.Render=renders;};
 auto waited=[&](DWORD ms){return renders>state.Render+2&&GetTickCount()-state.Tick>=ms;};
 auto hover=[&](int x,int y,unsigned phase){
  state.Point=MAKELPARAM(x,y);
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
  step(phase);
 };
 if(state.Phase==0){
  if(Modifiers())return;
  RECT client{};GetClientRect(Current().Window,&client);
  for(int i=0,count=Read<int>(registry,0x68);i<count;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<int>(unit,0x58)!=local||(Read<unsigned char>(unit,0x3a0)&2))continue;
   const bool walker=source!=0x3fffff&&!reserve;
   if(reserve){
    if(Read<unsigned>(unit,0x54)!=source||std::strcmp(Attack_Type_Name(unit),"SQUAD_REBEL_TROOPER"))continue;
   }else if(walker){
    if(Read<unsigned>(unit,0x54)!=source||std::strcmp(Attack_Type_Name(unit),"AT_ST_WALKER")||Read<void*>(unit,0x2b0))continue;
   }else if(mission){
    if(std::strcmp(Attack_Type_Name(unit),bothawui?"TYBER_ZANN":"SILRI"))continue;
   }else if(std::strcmp(Attack_Type_Name(unit),raid?"SQUAD_REBEL_TROOPER":"SQUAD_STORMTROOPER"))continue;
   auto* team=(walker||mission)?unit:Read<void*>(unit,0x2b0);
   if(!team||Read<int>(team,0x58)!=local||selected(team)||active(team))continue;
   float x=0,y=0;
   if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),location(unit),&x,&y,nullptr)||
      !(x>.25f&&x<.85f&&y>.15f&&y<.70f))continue;
   for(int offset:{-6,-3,0}){
    float pixel[2]{std::floor(x*client.right),std::floor(y*client.bottom)+offset};
    void* token=nullptr;
    auto* hit=leaf::Pick_Object_At_Point_SO(hud,pixel,&token);
    if(hit!=unit&&hit!=team)continue;
    state.Unit=team;state.Id=Read<unsigned>(team,0x50);
    hover(static_cast<int>(pixel[0]),static_cast<int>(pixel[1]),1);
    std::fprintf(stderr,"Fork land pick: actor=%u member=%u owner=%d pixel=%d,%d native_pick=1 idle=1 update=%u\n",
                 state.Id,Read<unsigned>(unit,0x50),local,LOWORD(state.Point),HIWORD(state.Point),updates);
    std::fflush(stderr);return;
   }
  }
  return;
 }
 if(state.Phase==1){
  if(!waited(100)||Modifiers())return;
  SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,state.Point);step(2);return;
 }
 if(state.Phase==2){
  if(!waited(75))return;
  SendMessageA(Current().Window,WM_LBUTTONUP,0,state.Point);step(3);return;
 }
 if(state.Phase==3){
  if(!waited(100)||!selected(state.Unit))return;
  std::fprintf(stderr,"Fork land selected: actor=%u native_selected=1 mouse_only=1 update=%u\n",state.Id,updates);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  if(minimap){
   // Follow the northbound route out of the landing zone on the Dathomir radar.
   hover(112,674,4);
   std::fprintf(stderr,"Fork minimap hover: actor=%u pixel=%d,%d update=%u\n",
                state.Id,LOWORD(state.Point),HIWORD(state.Point),updates);
   std::fflush(stderr);return;
  }
  // Open terrain in each mission's initial camera view.
  const int x=flank?445:bothawui?835:mission?453:856,y=flank?387:mission?236:297;
  float pixel[]{float(x),float(y)};void* token=nullptr;
  if(leaf::Pick_Object_At_Point_SO(hud,pixel,&token))throw std::runtime_error("Land order destination is occupied");
  hover(x,y,4);return;
 }
 if(state.Phase==4){
  if(!waited(125)||Modifiers())return;
  if(!selected(state.Unit)||active(state.Unit))throw std::runtime_error("Land selection changed before movement");
  std::memcpy(state.Start,location(state.Unit),sizeof state.Start);
  SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,state.Point);step(5);return;
 }
 if(state.Phase==5){
  if(!waited(75))return;
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  SendMessageA(Current().Window,WM_RBUTTONUP,0,state.Point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=local)
   throw std::runtime_error("Land click did not queue one position order");
  auto* order=static_cast<MoveToPositionEventClass*>(event);
  state.Target[0]=order->PosX;state.Target[1]=order->PosY;state.Target[2]=order->PosZ;
  state.Distance=Distance2(state.Start,state.Target);
  if(!std::isfinite(state.Distance)||!std::isfinite(order->PosZ)||state.Distance<2500.f)
   throw std::runtime_error("Invalid land move target");
  std::fprintf(stderr,"Fork land order: actor=%u type=%d player=%d added=%d start=%.3f,%.3f target=%.3f,%.3f,%.3f update=%u\n",
    state.Id,event->Type,event->PlayerID,queue->Count-before,state.Start[0],state.Start[1],order->PosX,order->PosY,order->PosZ,updates);
  std::fflush(stderr);step(6);return;
 }
 const float moved=std::sqrt(Distance2(location(state.Unit),state.Start));
 const float remaining=std::sqrt(Distance2(location(state.Unit),state.Target));
 const bool moving=active(state.Unit);
 if(state.Phase==6&&moving&&moved>10.f&&remaining+5.f<std::sqrt(state.Distance)){
  std::fprintf(stderr,"Fork land movement: actor=%u active=1 moved=%.3f remaining=%.3f update=%u\n",state.Id,moved,remaining,updates);
  std::fflush(stderr);step(7);
 }
 if(minimap&&state.Phase==7&&updates-state.LastTrace>=100){
  std::fprintf(stderr,"Fork land route: actor=%u active=%u moved=%.3f remaining=%.3f update=%u\n",
               state.Id,unsigned(moving),moved,remaining,updates);
  std::fflush(stderr);state.LastTrace=updates;
 }
 if(state.Phase==7&&!moving&&remaining<=20.f){
  if(!state.IdleSince)state.IdleSince=updates;
  if(updates>=state.IdleSince+3){
   std::fprintf(stderr,"Fork land arrival: actor=%u native_idle=1 moved=%.3f remaining=%.3f idle_updates=%u update=%u\n",
                state.Id,moved,remaining,updates-state.IdleSince,updates);
   std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();step(8);
  }
 }else state.IdleSince=0;
}

namespace {
// Send an actual drag through the hidden client. Confirm both the queued
// selection and the later simulation list before the normal movement test.
struct BoxSelectionProbe {
 unsigned Phase=0,Last=0,Tick=0,Sent=0;
 int Size=0;
 int Ids[127]{};
 bool Run(Orders_Probe& state,void* registry,unsigned updates,unsigned renders){
  if(Phase==8||(Byss_Formation()&&Phase==4))return false;
  if(Modifiers()||renders<=Last+2||GetTickCount()-Tick<100)return true;
  const auto player=Read<int>(state.Unit,0x58);
  auto window=Current().Window;
  const int step=Phase%4;
  const bool reverse=Phase>=4;
  const auto from=reverse?MAKELPARAM(1150,490):MAKELPARAM(240,90);
  const auto to=reverse?MAKELPARAM(240,90):MAKELPARAM(1150,490);
  if(step==0){
   SendMessageA(window,WM_MOUSEMOVE,0,from);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(from));
   SendMessageA(window,WM_LBUTTONDOWN,MK_LBUTTON,from);
  }else if(step==1){
   SendMessageA(window,WM_MOUSEMOVE,MK_LBUTTON,to);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(to));
   engine::graphics::Request_Development_Stage_Capture();
  }else if(step==2){
   auto* queue=events::Outgoing_Field<events::Event_Queue>();
   const auto before=queue->Count;
   std::fprintf(stderr,"Fork box release: reverse=%u actor=%u player=%d update=%u\n",unsigned(reverse),state.Id,player,updates);
   std::fflush(stderr);
   SendMessageA(window,WM_LBUTTONUP,0,to);
   if(queue->Count!=before+1||!queue->Last||queue->Last->Type!=SelectEventClass::kEventType||queue->Last->PlayerID!=player)
    throw std::runtime_error("Box selection did not queue one selection event");
   auto* event=static_cast<SelectEventClass*>(queue->Last);
   Size=event->Field_244;
   if(Size<2||Size>127)throw std::runtime_error("Expected multiple ships in the selection rectangle");
   std::copy_n(event->Entries_48,Size,Ids);
   std::sort(Ids,Ids+Size);
   if(!std::binary_search(Ids,Ids+Size,static_cast<int>(state.Id))||std::adjacent_find(Ids,Ids+Size)!=Ids+Size)
    throw std::runtime_error("Box selection omitted the cruiser or duplicated a ship");
   Sent=updates;
  }else{
   if(updates<Sent+6)return true;
   auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),player);
   // SelectEvent carries one ID per squadron. Registration expands its
   // selectable children into separate simulation list entries.
   std::set<void*> expected;
   auto include=[&](void* obj){
    if(obj&&::gameobject::Is_Selection_Flag_Set(static_cast<GameObjectClass*>(obj)))expected.insert(obj);
   };
   for(int i=0;i<Size;++i){
    auto* obj=collision::Find_Object_By_Id(registry,Ids[i]);
    if(!obj||Read<int>(obj,0x58)!=player)throw std::runtime_error("Invalid box selection ID");
    if(Byss_Formation())std::fprintf(stderr,"Fork formation selected: id=%d type=%s owner=%d\n",Ids[i],Attack_Type_Name(obj),player);
    include(obj);
    if(Read<unsigned char>(obj,0x348)==0xff)continue;
    auto* children=Read<void*>(obj,0x110);
    for(int j=0;j<Read<int>(children,0x18);++j)include(Read<void**>(children,0x10)[j]);
   }
   const int count=list?Read<int>(list,0x30):0;
   std::fprintf(stderr,"Fork box membership: queued=%d expected=%zu selected=%d\n",Size,expected.size(),count);
   if(count<2||count!=static_cast<int>(expected.size())||!expected.count(state.Unit))
    throw std::runtime_error("Selection list differs from box event");
   const auto* head=reinterpret_cast<const char*>(list)+8;
   auto* node=Read<const void*>(head,8);
   for(int i=0;i<count;++i){
    if(!node||node==head||!Read<void*>(node,0x18))throw std::runtime_error("Broken selection list");
    auto* object=Read<char*>(node,0x18)-0x18;
    if(Read<int>(object,0x58)!=player||!expected.erase(object))throw std::runtime_error("Unexpected box selection member");
    node=Read<const void*>(node,8);
   }
   if(node!=head||!expected.empty())throw std::runtime_error("Incomplete box selection");
   std::fprintf(stderr,"Fork box selected: reverse=%u actor=%u player=%d unique=%d members=%d update=%u\n",
                unsigned(reverse),state.Id,player,Size,count,updates);
   std::fflush(stderr);
   engine::graphics::Request_Development_Stage_Capture();
   if(reverse){
    SendMessageA(window,WM_MOUSEMOVE,0,state.Point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
    state.Render=renders;state.Tick=GetTickCount();
   }
  }
  ++Phase;Last=renders;Tick=GetTickCount();
  return true;
 }
};

// The first radar order leaves the ship outside the opening camera view.
// Center on that radar pixel, then issue a point command in the camera view.
struct WeakenDamageProbe {
 unsigned Id=0x3fffff,Start=0,Expiry=0,Last=0,LastCount=0;
 bool Enabled=engine::development::Environment("EAW_FORK_WEAKEN_DAMAGE")=="1";

 void* Find(void* registry){
  for(int i=0;i<Read<int>(registry,0x68);++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(unit&&Read<int>(unit,0x58)==1&&!std::strcmp(Attack_Type_Name(unit),"EMPIRE_DEFENSE_SATELLITE_LASER")){
    Id=Read<unsigned>(unit,0x50);
    return unit;
   }
  }
  throw std::runtime_error("No enemy defense satellite in this encounter");
 }

 void Sample(const Orders_Probe& state,void* registry,unsigned frame,bool snapshot=false){
  if(Id==0x3fffff||(!snapshot&&Last==frame))return;
  auto* enemy=collision::Find_Object_By_Id(registry,Id);
  if(!enemy||Read<int>(enemy,0x58)!=1||std::strcmp(Attack_Type_Name(enemy),"EMPIRE_DEFENSE_SATELLITE_LASER"))
   throw std::runtime_error("Enemy satellite unavailable during observation");
  auto* combat=Read<void*>(enemy,0xf0);
  auto* values=combat?Read<engine::modifiers::Settings*>(combat,0x138):nullptr;
  unsigned key=0,expiry=0,count=0;
  float value=0;
  if(values){
   auto* head=values->Trees[1].Head;
   for(auto* node=head->Parent;!node->Nil;){
    const int index=int(node->Key);
    if(index){node=index>0?node->Left:node->Right;continue;}
    for(auto* m=node->First;m!=node->Last;++m){
     ++count;key=Read<unsigned>(m,0x10);expiry=Read<unsigned>(m,4);value=m->Value;
    }
    break;
   }
  }
  if(!Start)Start=frame;
  if(expiry&&!Expiry)Expiry=expiry;
  if(frame>Start+600)throw std::runtime_error("Timed modifier observation incomplete");
  // Log transitions immediately, plus periodic samples and the expiry boundary.
  if(!snapshot&&frame!=Start&&count==LastCount&&frame<Last+30&&(!Expiry||frame+2<Expiry))return;
  if(!snapshot){Last=frame;LastCount=count;}
  std::fprintf(stderr,"Fork weaken %s: frame=%u actor=%u enemy=%u owner=1 type=%s at=%.3f,%.3f,%.3f combat=%u settings=%u count=%u key=%u expires=%u value=%.6f outgoing=%.6f incoming=%.6f\n",
    snapshot?"snapshot":"sample",frame,state.Id,Id,Attack_Type_Name(enemy),Read<float>(enemy,0x78),Read<float>(enemy,0x7c),Read<float>(enemy,0x80),
    unsigned(combat!=nullptr),unsigned(values!=nullptr),count,key,expiry,value,
    leaf::Object_Modifier_Scale_QT(state.Unit,enemy),leaf::Object_Modifier_Scale_QT(enemy,state.Unit));
  std::fflush(stderr);
 }
};

struct WeakenProbe {
 enum Step { Center, ReleaseCenter, Aim, Press, Release, Confirm, Observe, Done } Stage=Center;
 WeakenDamageProbe Damage;
 unsigned Issued=0;

 int Cooldown(void* unit,int ability=42)const{
  auto* behavior=Slot<void*(*)(void*,int)>(unit,2)(unit,0x46);
  auto* owner=behavior?Read<void*>(behavior,0x28):nullptr;
  auto* table=owner?Read<void*>(owner,0x1e8):nullptr;
  if(!table&&ability==9&&Base_Turbo_Probe()){
   // Distinguish absent behavior from a ready timer. Never set eligibility
   // or create countdown data in the diagnostic.
   static bool reported=false;
   if(!reported){
    std::fprintf(stderr,"Fork gunboat countdown missing: actor=%u behavior=%d owner=%d data=%d\n",
                 Read<unsigned>(unit,0x50),int(behavior!=nullptr),int(owner==unit),int(Read<void*>(unit,0x1e8)!=nullptr));
    reported=true;
   }
   return -1;
  }
  if(!table)throw std::runtime_error("Missing ability recharge table");
  return Read<int>(table,8+ability*sizeof(int));
 }

 bool CenterView(Orders_Probe& state,unsigned renders){
  if(Stage!=Center&&Stage!=ReleaseCenter)return false;
  const bool down=Stage==Center;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
  state.Tick=GetTickCount();state.Render=renders;
  Stage=down?ReleaseCenter:Aim;
  return true;
 }

 bool Target(Orders_Probe& state,void* registry,void* hud,void* scene,unsigned frame,unsigned updates,unsigned renders){
  if(Stage==Observe){
   // Save well after activation, with most of the effect still to run.
   if(Aura_Checkpoint()&&Damage.Expiry&&frame+360>=Damage.Expiry)aura_actor=state.Id;
   if(!Damage.Expiry||Damage.Last<Damage.Expiry+3)return false;
   Stage=Done;return true;
  }
  if(Modifiers())return false;
  if(Stage==Aim){
   const int kind=Read<int>(hud,0x948);
   std::fprintf(stderr,"Fork weaken targeting: actor=%u kind=%d active=%u mode=%u radius=%.1f decal=%.1f cooldown=%d frame=%u\n",
     state.Id,kind,unsigned(Read<unsigned char>(hud,0x929)),Read<unsigned>(hud,0x92c),
     Read<float>(hud,0x950),Read<float>(hud,0x954),Cooldown(state.Unit),frame);
   if(kind!=42||!Read<unsigned char>(hud,0x929)||Cooldown(state.Unit)>0)
    throw std::runtime_error("Weaken Enemy did not enter target selection");
   RECT client{};GetClientRect(Current().Window,&client);
   auto* enemy=Damage.Enabled?Damage.Find(registry):nullptr;
   if(enemy)Damage.Sample(state,registry,frame);
   for(float dx:{350.f,-350.f,200.f,-200.f}){
    float world[]{Read<float>(state.Unit,0x78)+dx,Read<float>(state.Unit,0x7c)+140.f,0.f};
    if(enemy){
     world[0]=Read<float>(enemy,0x78)+dx*.4f;
     world[1]=Read<float>(enemy,0x7c)-180.f;
    }
    float x=0,y=0;
    if(!leaf::Project_World_Point_BW(scene,world,&x,&y,nullptr))continue;
    float point[]{std::round(x*client.right),std::round(y*client.bottom)};
    if(!(point[0]>230&&point[0]<client.right-30&&point[1]>80&&point[1]<client.bottom*.7f))continue;
    void* token=nullptr;
    if(leaf::Pick_Object_At_Point_SO(hud,point,&token))continue;
    state.Point=MAKELPARAM(int(point[0]),int(point[1]));
    SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
    std::fprintf(stderr,"Fork weaken aim: actor=%u from=%.3f,%.3f world=%.3f,%.3f pixel=%.0f,%.0f update=%u\n",
      state.Id,Read<float>(state.Unit,0x78),Read<float>(state.Unit,0x7c),world[0],world[1],point[0],point[1],updates);
    std::fflush(stderr);
    engine::graphics::Request_Development_Stage_Capture();
    state.Tick=GetTickCount();state.Render=renders;Stage=Press;return false;
   }
   throw std::runtime_error("No visible target in range of the ship");
  }
  if(Stage==Press||Stage==Release){
   auto* queue=events::Outgoing_Field<events::Event_Queue>();
   const int before=queue->Count;
   const bool down=Stage==Press;
   SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
   if(queue->Count!=before){
    auto* event=queue->Last;
    if(Issued||queue->Count!=before+1||!event||event->Type!=SetUnitAbilityModeEventClass::kEventType)
     throw std::runtime_error("Expected one targeted ability command");
    auto* command=static_cast<SetUnitAbilityModeEventClass*>(event);
    if(command->Field_244!=1||command->Field_248!=42||command->PlayerID!=0||
       unsigned(command->Entries_48[0])!=state.Id||!command->Flag_24c)
     throw std::runtime_error("Wrong actor or ability in targeted command");
    Issued=updates;
    std::fprintf(stderr,"Fork weaken queued: actor=%u player=0 type=43 ability=42 target=%.3f,%.3f,%.3f update=%u\n",
       state.Id,command->Float_250,command->Float_254,command->Float_258,updates);
   }
   std::fflush(stderr);state.Tick=GetTickCount();state.Render=renders;Stage=down?Release:Confirm;
   return false;
  }
  if(!Issued)throw std::runtime_error("Target click did not queue a command");
  const int remaining=Cooldown(state.Unit);
  if(remaining<=0||Read<unsigned char>(hud,0x929)){
   if(updates-Issued>60)throw std::runtime_error("Weaken Enemy did not start recharging");
   return false;
  }
  std::fprintf(stderr,"Fork weaken confirmed: actor=%u cooldown=%d targeting=0 frame=%u update=%u\n",state.Id,remaining,frame,updates);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  Stage=Damage.Enabled?Observe:Done;
  state.Started=updates;
  return Stage==Done;
 }
};
WeakenProbe& Target_Test(){
 static WeakenProbe test;
 return test;
}

void Trace_Aura_Clock(const char* phase,void* actor,unsigned frame){
 std::fprintf(stderr,"Fork aura clock: phase=%s frame=%u actor=%u source=%u cooldown=%d\n",
      phase,frame,Read<unsigned>(actor,0x50),Read<unsigned>(actor,0x54),Target_Test().Cooldown(actor));
 std::fflush(stderr);
}
}

static bool Sole_Selection(void* registry,void* unit,int& count){
 const auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),Read<int>(unit,0x58));
 count=list?Read<int>(list,0x30):0;
 const auto* node=count==1?Read<const void*>(list,0x10):nullptr;
 return node&&Read<void*>(node,0x18)==static_cast<char*>(unit)+0x18;
}

void Trace_Mixed_Clocks(void* mode,const char* phase){
 auto* registry=Read<void*>(mode,0x18);
 for(int i=0;i<Read<int>(registry,0x68);++i){
  auto* ship=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!ship||Read<int>(ship,0x58)!=0||(Read<unsigned char>(ship,0x3a0)&2))continue;
  const auto* type=Attack_Type_Name(ship);
  const bool hero=type&&!std::strcmp(type,"SUNDERED_HEART");
  if(!type||(!hero&&std::strcmp(type,"CORELLIAN_CORVETTE")))continue;
  int count=0;
  Sole_Selection(registry,ship,count);
  std::fprintf(stderr,"Fork fleet clock: phase=%s frame=%u actor=%u source=%u selected=%u members=%d active=%u boost=%d weaken=%d\n",
    phase,Read<unsigned>(mode,0x10),Read<unsigned>(ship,0x50),Read<unsigned>(ship,0x54),
    unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(ship))),count,
    unsigned(leaf::Is_Unit_Ability_Enabled_VU(ship,9,1)!=0),Target_Test().Cooldown(ship,9),
    hero?Target_Test().Cooldown(ship,42):-1);
 }
 std::fflush(stderr);
}

// This background replay follows a private orbital save. Observe the
// command list, the per-object graphics and HUD independently of the box event.
static void Trace_Mixed_Fleet(void* mode,const char* phase){
 auto* registry=Read<void*>(mode,0x18);
 auto* scene=Read<void*>(mode,0x90);
 auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),0);
 const int count=list?Read<int>(list,0x30):0;
 std::fprintf(stderr,"Fork mixed state: phase=%s frame=%u count=%d\n",phase,Read<unsigned>(mode,0x10),count);
 if(count<0||count>127)throw std::runtime_error("Invalid mixed fleet selection size");
 if(list){
  const auto* head=reinterpret_cast<const char*>(list)+8;
  auto* node=Read<const void*>(head,8);
  for(int i=0;i<count;++i){
   if(!node||node==head||!Read<void*>(node,0x18))throw std::runtime_error("Broken fleet selection list");
   auto* member=Read<char*>(node,0x18)-0x18;
   std::fprintf(stderr,"Fork mixed member: actor=%u\n",Read<unsigned>(member,0x50));
   node=Read<const void*>(node,8);
  }
  if(node!=head)throw std::runtime_error("Wrong fleet selection length");
 }
 RECT client{};GetClientRect(Current().Window,&client);
 for(int i=0;i<Read<int>(registry,0x68);++i){
  auto* ship=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!ship||Read<int>(ship,0x58)!=0||(Read<unsigned char>(ship,0x3a0)&2))continue;
  const auto* type=Attack_Type_Name(ship);
  if(!type||(std::strcmp(type,"SUNDERED_HEART")&&std::strcmp(type,"CORELLIAN_CORVETTE")))continue;
  float x=0,y=0;
  if(!leaf::Project_World_Point_BW(scene,static_cast<char*>(ship)+0x78,&x,&y,nullptr))
   throw std::runtime_error("Fleet outside camera");
  auto* data=Read<void*>(ship,0xb0);
  const bool turbo=leaf::Has_Unit_Ability_VO(ship,9)!=0;
  std::fprintf(stderr,"Fork mixed ship: actor=%u source=%u type=%s flag=%u decal=%u turbo=%u active=%u timer=%d pixel=%.2f,%.2f\n",
    Read<unsigned>(ship,0x50),Read<unsigned>(ship,0x54),type,
    unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(ship))),
    unsigned(data&&Read<void*>(data,0x28)),unsigned(turbo),
    unsigned(turbo&&leaf::Is_Unit_Ability_Enabled_VU(ship,9,1)),turbo?Target_Test().Cooldown(ship,9):-1,
    x*client.right,y*client.bottom);
 }
 for(const auto& record:engine::ui::Named_Metadata()){
  auto* w=record.Binding;
  if(w&&!std::strncmp(record.Name,"special_button_",15)&&!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w)))
   std::fprintf(stderr,"Fork mixed button: name=%s ability=%u\n",record.Name,
                unsigned(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)));
 }
 std::fflush(stderr);
 engine::graphics::Request_Development_Stage_Capture();
}

static bool Selection_Cycle(){
 static const bool enabled=Turbo_Load_Enabled()&&engine::development::Environment("EAW_FORK_SELECTION_CYCLE")=="1";
 return enabled;
}

// A saved display bit, a live selection decal, the command list and the HUD
// can be out of sync. Observe each independently before sending the next click.
static void Trace_Selection(void* mode,void* unit,const char* phase){
 int count=0;
 const bool sole=Sole_Selection(Read<void*>(mode,0x18),unit,count);
 auto* data=Read<void*>(unit,0xb0);
 unsigned buttons=0;
 for(const auto& record:engine::ui::Named_Metadata()){
  auto* w=record.Binding;
  if(w&&!std::strncmp(record.Name,"special_button_",15)&&
     !leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))&&
     leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)==9)++buttons;
 }
 std::fprintf(stderr,"Fork selection state: phase=%s frame=%u actor=%u flag=%u decal=%u count=%d sole=%u buttons=%u orders=%u at=%.6f,%.6f\n",
     phase,Read<unsigned>(mode,0x10),Read<unsigned>(unit,0x50),
     unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(unit))),
     unsigned(data&&Read<void*>(data,0x28)),count,unsigned(sole),buttons,
     unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(unit)!=0),Read<float>(unit,0x78),Read<float>(unit,0x7c));
 std::fflush(stderr);
 engine::graphics::Request_Development_Stage_Capture();
}

void Trace_Turbo_Checkpoint(void* mode,void* unit,const char* phase){
 if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=0||
    std::strcmp(Attack_Type_Name(unit),"CORELLIAN_GUNBOAT")||!leaf::Has_Unit_Ability_VO(unit,9))
  throw std::runtime_error("Expected a live gunship with Turbo at checkpoint");
 auto* registry=Read<void*>(mode,0x18);
 int count=0;
 const bool sole=Sole_Selection(registry,unit,count);
 std::fprintf(stderr,"Fork turbo checkpoint: phase=%s frame=%u actor=%u source=%u active=%u timer=%d orders=%u selected=%u count=%d sole=%u\n",
    phase,Read<unsigned>(mode,0x10),Read<unsigned>(unit,0x50),Read<unsigned>(unit,0x54),
    unsigned(leaf::Is_Unit_Ability_Enabled_VU(unit,9,1)!=0),Target_Test().Cooldown(unit,9),
    unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(unit)!=0),
    unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(unit))),count,unsigned(sole));
 std::fflush(stderr);
}

void Trace_Aura_Checkpoint(void* mode,void* actor,bool restored){
 if(Read<int>(actor,0x58)!=0||std::strcmp(Attack_Type_Name(actor),"SUNDERED_HEART"))
  throw std::runtime_error("Unexpected aura checkpoint ship");
 auto* registry=Read<void*>(mode,0x18);
 auto& damage=Target_Test().Damage;
 if(restored)damage.Find(registry);
 Orders_Probe state;
 state.Unit=actor;state.Id=Read<unsigned>(actor,0x50);
 const unsigned frame=Read<unsigned>(mode,0x10);
 damage.Sample(state,registry,frame,true);
 Trace_Aura_Clock(restored?"loaded":"saved",actor,frame);
 if(restored)restored_hero_id=aura_actor=state.Id;
}

// After the hero finishes its own order, select the surviving fleet through
// the ordinary command and send it across the radar. Keep IDs across ticks.
namespace {
struct Hero_Advance {
 struct Ship {unsigned Id,Source;float Start[2];bool Moving=false;};
 std::vector<Ship> Ships;
 enum {Select,Hover,Press,Release,Observe,Done} Phase=Select;
 unsigned Sent=0;
 DWORD Tick=0;
 float Target[2]{};
 void Run(void* mode,unsigned updates){
  if(Phase==Done||engine::ui::Dialog_Activity().Battle_End)return;
  auto* registry=Read<void*>(mode,0x18);
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  constexpr LPARAM point=MAKELPARAM(146,600);
  if(Phase==Select){
   if(Modifiers())return;
   if(!leaf::Select_All_Command_XN()||queue->Count!=before+1||!queue->Last||
      queue->Last->Type!=SelectAllEventClass::kEventType||queue->Last->PlayerID!=0)
    throw std::runtime_error("Fleet Select All did not enqueue");
   std::fprintf(stderr,"Fork fleet select all: player=0 type=37 update=%u\n",updates);
   Sent=updates;Phase=Hover;return;
  }
  if(Phase==Hover){
   if(updates<Sent+6||Modifiers())return;
   auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),0);
   const int count=list?Read<int>(list,0x30):0;
   if(count<1||count>128)throw std::runtime_error("Invalid fleet selection size");
   const auto* head=reinterpret_cast<const char*>(list)+8;
   const auto* node=Read<const void*>(head,8);
   for(int i=0;i<count;++i,node=Read<const void*>(node,8)){
    if(!node||node==head||!Read<char*>(node,0x18))throw std::runtime_error("Incomplete fleet selection");
    auto* unit=Read<char*>(node,0x18)-0x18;
    const unsigned id=Read<unsigned>(unit,0x50),source=Read<unsigned>(unit,0x54);
    if(collision::Find_Object_By_Id(registry,id)!=unit||Read<int>(unit,0x58)!=0)
     throw std::runtime_error("Unexpected fleet selection member");
    Ships.push_back({id,source,{Read<float>(unit,0x78),Read<float>(unit,0x7c)}});
    std::fprintf(stderr,"Fork fleet selected: id=%u source=%u update=%u\n",id,source,updates);
   }
   engine::graphics::Request_Development_Stage_Capture();
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
   Tick=GetTickCount();Phase=Press;return;
  }
  if(GetTickCount()-Tick<75)return;
  if(Phase==Press){
   SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);
   Tick=GetTickCount();Phase=Release;return;
  }
  if(Phase==Release){
   SendMessageA(Current().Window,WM_RBUTTONUP,0,point);
   auto* event=queue->Last;
   if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=0)
    throw std::runtime_error("Fleet radar order did not enqueue");
   auto* move=static_cast<MoveToPositionEventClass*>(event);
   Target[0]=move->PosX;Target[1]=move->PosY;
   std::fprintf(stderr,"Fork fleet radar: player=0 type=1 members=%zu target=%.3f,%.3f update=%u\n",
                Ships.size(),Target[0],Target[1],updates);
   Phase=Observe;return;
  }
  for(auto& ship:Ships){
   if(ship.Moving)continue;
   auto* unit=collision::Find_Object_By_Id(registry,ship.Id);
   if(!unit||Read<unsigned>(unit,0x54)!=ship.Source||Read<int>(unit,0x58)!=0||
      !leaf::GameObjectClass_Has_Active_Orders_OI(unit))continue;
   const auto* pos=reinterpret_cast<const float*>(static_cast<char*>(unit)+0x78);
   const float moved=std::sqrt(Distance2(pos,ship.Start));
   const float start=std::sqrt(Distance2(ship.Start,Target)),remaining=std::sqrt(Distance2(pos,Target));
   if(moved>25&&remaining<start-10){
    ship.Moving=true;
    std::fprintf(stderr,"Fork fleet advancing: id=%u source=%u active=1 moved=%.3f before=%.3f after=%.3f update=%u\n",
                 ship.Id,ship.Source,moved,start,remaining,updates);
   }
  }
  if(std::all_of(Ships.begin(),Ships.end(),[](const Ship& s){return s.Moving;})){
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Fork fleet advance complete: members=%zu update=%u\n",Ships.size(),updates);
   std::fflush(stderr);Phase=Done;
  }
 }
};
}

// Probe the same HUD control during recharge on the uninterrupted writer.
// The reader remains passive until ready, so its trajectory is an independent control.
static void Trace_Wing(void* registry,void* fighter,const char* phase,unsigned frame);

static bool Ion_Advance(){
 static const bool enabled=Ion_Probe()&&engine::development::Environment("EAW_FORK_ION")=="foc"&&
     engine::development::Environment("EAW_FORK_ION_ESCORT")=="1"&&
     engine::development::Environment("EAW_FORK_ION_ADVANCE")=="1";
 return enabled;
}
// The selected member's clock does not describe the whole formation.
static void Trace_Ion_Formation(const void* team,unsigned frame){
 const auto* list=Read<void*>(team,0x110);
 const int count=list?Read<int>(list,0x18):0;
 if(count<1||count>3)return;
 auto** members=Read<void**>(list,0x10);
 if(!members)return;
 for(int i=0;i<count;++i){
  const auto* m=members[i];
  if(!m||Read<void*>(m,0x2b0)!=team||(Read<unsigned char>(m,0x3a0)&2))continue;
  const auto* state=Read<void*>(m,0xf0);
  if(!state||std::strcmp(Attack_Type_Name(m),"Y-WING"))continue;
  std::fprintf(stderr,"Fork ion formation: frame=%u team=%u actor=%u x=%.5f y=%.5f last_nebula=%d\n",
   frame,Read<unsigned>(team,0x50),Read<unsigned>(m,0x50),Read<float>(m,0x78),Read<float>(m,0x7c),Read<int>(state,0x104));
 }
}
static bool Ion_Close_Approach(){
 static const bool enabled=Ion_Advance()&&engine::development::Environment("EAW_FORK_ION_CLOSE")=="1";
 return enabled;
}
static void Try_Recharging_Ability(void* mode,const Orders_Probe& state,unsigned renders,int ability){
 static unsigned step=0,last=0,release=0;
 static DWORD tick=0;
 static LPARAM point=0;
 if(step==4||Modifiers()||leaf::Is_Unit_Ability_Enabled_VU(state.Unit,ability,1))return;
 const int remaining=Target_Test().Cooldown(state.Unit,ability);
 if(remaining<=0||renders<=last+2||GetTickCount()-tick<100)return;
 const auto frame=Read<unsigned>(mode,0x10);
 int count=0;
 if(ability==41){
  auto* list=Read<void*>(state.Unit,0x110);
  const int size=list?Read<int>(list,0x18):0;
  if(!Ion_Probe()||size<1||size>3||(!Ion_Advance()&&size!=3))return;
  if(step==1||step==2)
   Trace_Wing(Read<void*>(mode,0x18),Read<void**>(list,0x10)[0],step==1?"early_down":"early_up",frame);
 }else if(!Sole_Selection(Read<void*>(mode,0x18),state.Unit,count))return;
 if(step==0){
  auto* bar=engine::ui::Peek_Command_Bar();
  for(const auto& entry:engine::ui::Named_Metadata()){
   auto* w=entry.Binding;
   if(!w||std::strncmp(entry.Name,"special_button_",15)||
      leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))||
      leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)!=ability)continue;
   auto* bounds=Slot<void*(*)(void*)>(w,76)(w);
   float x=0,y=0;
   if(!bounds||!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
   float pixel[]{std::round(x*1280),std::round(y*720)};
   void* hit=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   if(hit!=w)continue;
   point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
   std::fprintf(stderr,"Fork suite early hover: actor=%u ability=%d frame=%u x=%u y=%u remaining=%d\n",
                state.Id,ability,frame,unsigned(LOWORD(point)),unsigned(HIWORD(point)),remaining);
   break;
  }
  if(!point)return;
 }else if(step<3){
  const bool down=step==1;
  auto* queue=ability==41?events::Outgoing_Field<events::Event_Queue>():nullptr;
  const auto before=queue?queue->Count:0;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,point);
  if(queue){
   auto* hud=engine::ui::HUD_Field<void,0>();
   if(queue->Count!=before||!hud||Read<unsigned char>(hud,0x928)||Read<unsigned char>(hud,0x929))
    throw std::runtime_error("Early ion input changed queue or reticle");
   std::fprintf(stderr,"Fork ion early: frame=%u team=%u down=%u queued=0 targeting=0\n",frame,state.Id,unsigned(down));
  }
  std::fprintf(stderr,"Fork suite early input: actor=%u ability=%d frame=%u down=%u remaining=%d\n",
               state.Id,ability,frame,unsigned(down),remaining);
  if(!down)release=frame;
 }else{
  if(frame<release+10)return;
  if(ability==41){
   auto* hud=engine::ui::HUD_Field<void,0>();
   if(!hud||Read<unsigned char>(hud,0x928)||Read<unsigned char>(hud,0x929))
    throw std::runtime_error("Early ion click acquired a targeting cursor");
   ion_early_observed=true;
  }
  std::fprintf(stderr,"Fork suite early observed: actor=%u ability=%d frame=%u active=0 remaining=%d\n",
               state.Id,ability,frame,remaining);
  engine::graphics::Request_Development_Stage_Capture();
 }
 ++step;tick=GetTickCount();last=renders;std::fflush(stderr);
}

// A fresh reader can select the fleet while the saved boosts are still
// running. Reacquire the three box members by ID before every observation.
struct Mixed_Recharge_Probe {
 unsigned Last=0;
 int Previous=-1;
 bool Ready=false;
 bool Observe(void* mode,const BoxSelectionProbe& box,const Orders_Probe& order){
  const auto frame=Read<unsigned>(mode,0x10);
  if(frame==Last)return true;
  Last=frame;
  if(box.Size!=3)throw std::runtime_error("Expected three saved fleet members");
  auto* registry=Read<void*>(mode,0x18);
  int active=0,ready=0,weaken=-1;
  for(int i=0;i<box.Size;++i){
   auto* ship=collision::Find_Object_By_Id(registry,box.Ids[i]);
   if(!ship||(Read<unsigned char>(ship,0x3a0)&2)){
    std::fprintf(stderr,"Fork recharge unavailable: actor=%d frame=%u\n",box.Ids[i],frame);
    std::fflush(stderr);return false;
   }
   const bool enabled=leaf::Is_Unit_Ability_Enabled_VU(ship,9,1)!=0;
   const int timer=Target_Test().Cooldown(ship,9);
   const bool hero=unsigned(box.Ids[i])==order.Id;
   if(hero)weaken=Target_Test().Cooldown(ship,42);
   active+=enabled;
   ready+=!enabled&&!timer;
   std::fprintf(stderr,"Fork recharge tick: frame=%u actor=%d source=%u active=%u timer=%d weaken=%d\n",
    frame,box.Ids[i],Read<unsigned>(ship,0x54),unsigned(enabled),timer,hero?weaken:-1);
  }
  // Capture each real state transition, including the interval in which
  // only one class has finished its active time or its recharge.
  const int current=active*16+ready*2+(weaken==0);
  if(current!=Previous){
   std::fprintf(stderr,"Fork recharge transition: frame=%u active=%d ready=%d weaken=%d\n",frame,active,ready,weaken);
   Trace_Mixed_Fleet(mode,"transition");
   Previous=current;
  }
  if(ready==3&&!weaken)Ready=true;
  return true;
 }
};

// Continue one private reader after the saved aura has expired. The ordinary
// reader still ends at the original passive observation boundary.
static void Recast_Weaken(void* mode,unsigned updates,unsigned renders){
 static Orders_Probe state;
 static WeakenProbe recast;
 static unsigned start=0,last=0,step=0,next=0;
 static bool done=false;
 const unsigned frame=Read<unsigned>(mode,0x10);
 if(done||frame==last||Modifiers())return;
 last=frame;
 auto* registry=Read<void*>(mode,0x18);
 state.Id=restored_hero_id;state.Unit=collision::Find_Object_By_Id(registry,state.Id);
 auto finish=[&](const char* result){
  std::fprintf(stderr,"Fork suite recast end: frame=%u reason=%s\n",frame,result);
  engine::graphics::Request_Development_Stage_Capture();
  std::fflush(stderr);done=true;
 };
 if(!state.Unit||(Read<unsigned char>(state.Unit,0x3a0)&2))return finish("actor-lost");
 auto* enemy=collision::Find_Object_By_Id(registry,Target_Test().Damage.Id);
 if(!enemy||(Read<unsigned char>(enemy,0x3a0)&2))return finish("target-lost");
 const int timer=recast.Cooldown(state.Unit);
 if(!start){
  start=frame;
  auto* selection=static_cast<SelectEventClass*>(events::Create_Select_Event());
  selection->PlayerID=0;selection->Field_244=1;selection->Entries_48[0]=state.Id;
  if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),selection))
   throw std::runtime_error("Weaken Enemy reselection rejected");
  return;
 }
 if(frame>start+2050)return finish("deadline");
 if(frame<next)return;
 int count=0;
 if(!Sole_Selection(registry,state.Unit,count))return;
 if(timer>0&&!step){
  Try_Recharging_Ability(mode,state,renders,42);
  // The stationary ship can be destroyed before recharge. Use normal fleet
  // orders to break contact and return to its own saved firing position.
  static unsigned leg=0;
  static float origin[2]{};
  const float x=Read<float>(state.Unit,0x78),y=Read<float>(state.Unit,0x7c);
  if(!leg&&frame>=start+45){origin[0]=x;origin[1]=y;}
  if((!leg&&frame>=start+45)||(leg==1&&timer<=520)){
   const float dx=leg?0.f:-1250.f,dy=leg?0.f:-925.f;
   auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
   move->PlayerID=0;move->PosX=origin[0]+dx;move->PosY=origin[1]+dy;move->PosZ=0.f;
   if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
    throw std::runtime_error("Weaken Enemy repositioning order rejected");
   ++leg;
   std::fprintf(stderr,"Fork suite reposition: frame=%u actor=%u leg=%u from=%.3f,%.3f to=%.3f,%.3f remaining=%d\n",
                frame,state.Id,leg,x,y,origin[0]+dx,origin[1]+dy,timer);
  }
  return;
 }
 if(!step){
  std::fprintf(stderr,"Fork suite return: frame=%u actor=%u at=%.3f,%.3f\n",frame,state.Id,
               Read<float>(state.Unit,0x78),Read<float>(state.Unit,0x7c));
  // Record the first frame with no recharge left independently of button availability.
  std::fprintf(stderr,"Fork suite ready: frame=%u actor=%u ability=42 timer=%d\n",frame,state.Id,timer);
  ++step;return;
 }
 if(step==1){
  if(timer)throw std::runtime_error("Unexpected Weaken Enemy cooldown before recast");
  auto* bar=engine::ui::Peek_Command_Bar();
  for(const auto& entry:engine::ui::Named_Metadata()){
   auto* w=entry.Binding;
   if(!w||std::strncmp(entry.Name,"special_button_",15)||
      leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))||
      leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)!=42)continue;
   auto* bounds=Slot<void*(*)(void*)>(w,76)(w);
   float x=0,y=0;
   if(!bounds||!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
   float pixel[]{std::round(x*1280),std::round(y*720)};
   void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   if(hit!=w)continue;
   std::fprintf(stderr,"Fork suite selection: frame=%u actor=%u source=%u type=%s count=%d sole=1 ability=42 timer=%d\n",
     frame,state.Id,Read<unsigned>(state.Unit,0x54),Attack_Type_Name(state.Unit),count,timer);
   state.Point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
   std::fprintf(stderr,"Fork ability pick: actor=%u id=42 x=%.0f y=%.0f update=%u\n",state.Id,pixel[0],pixel[1],updates);
   ++step;next=frame+4;return;
  }
  return;
 }
 if(step<4){
  const bool down=step==2;
  std::fprintf(stderr,"Fork suite input: frame=%u actor=%u ability=42 down=%u x=%u y=%u\n",
    frame,state.Id,unsigned(down),unsigned(LOWORD(state.Point)),unsigned(HIWORD(state.Point)));
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
  ++step;next=frame+4;recast.Stage=WeakenProbe::Aim;return;
 }
 if(recast.Stage==WeakenProbe::Observe){
  recast.Damage.Sample(state,registry,frame);
  if(recast.Damage.LastCount)return finish("observed");
  return;
 }
 recast.Target(state,registry,engine::ui::HUD_Field<void,0>(),Read<void*>(mode,0x90),frame,updates,renders);
 next=frame+4;
}

// Move a pair of ordinary cruisers toward a hostile emplacement. Keep the
// unpowered control firing and operate the HUD only on the reselected ship.
static bool Prepare_Power_Pair(void* registry,const Orders_Probe& state,unsigned frame){
 if(frame<paired.Next)return false;
 int count=0;
 const bool sole=Sole_Selection(registry,state.Unit,count);
 auto select=[&](bool both){
  auto* event=static_cast<SelectEventClass*>(events::Create_Select_Event());
  event->PlayerID=1;event->Entries_48[0]=state.Id;event->Field_244=1;
  if(both)event->Entries_48[event->Field_244++]=paired.Twin;
  if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),event))
   throw std::runtime_error("Tartan selection rejected");
 };
 if(!paired.Step){
  if(!sole)return false;
  auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),1));
  float best=std::numeric_limits<float>::infinity();
  const auto* start=reinterpret_cast<const float*>(static_cast<char*>(state.Unit)+0x78);
  paired.Actor=state.Id;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<void*>(unit,0x2b0)||(Read<unsigned>(unit,0x3a0)&2))continue;
   const int owner=Read<int>(unit,0x58);
   const bool twin=owner==1&&!std::strcmp(Attack_Type_Name(unit),"TARTAN_PATROL_CRUISER");
   if(!twin&&!(owner>=0&&owner!=1&&player&&leaf_f::Get_Flag_Is_One(player,owner)&&Fixed_Scout_Anchor(unit)))continue;
   const auto* pos=reinterpret_cast<const float*>(static_cast<char*>(unit)+0x78);
   const auto id=Read<unsigned>(unit,0x50);
   std::fprintf(stderr,"Fork power candidate: id=%u source=%u owner=%d type=%s x=%.3f y=%.3f\n",
     id,Read<unsigned>(unit,0x54),owner,Attack_Type_Name(unit),pos[0],pos[1]);
   if(twin){
    if(unit!=state.Unit&&!paired.Twin&&leaf::Has_Unit_Ability_VO(unit,29)&&!Target_Test().Cooldown(unit,29))paired.Twin=id;
   }else{
    const float d=std::sqrt(Distance2(start,pos));
    if(d>1&&d<best){
     best=d;paired.X=pos[0]+600.f*(start[0]-pos[0])/d;paired.Y=pos[1]+600.f*(start[1]-pos[1])/d;
    }
   }
  }
  if(!paired.Twin||!std::isfinite(best))throw std::runtime_error("No Tartan pair or hostile anchor");
  select(true);
 }else if(paired.Step==1){
  auto* twin=collision::Find_Object_By_Id(registry,paired.Twin);
  if(count!=2||!twin||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(twin)))return false;
  auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
  move->PlayerID=1;move->PosX=paired.X;move->PosY=paired.Y;move->PosZ=0.f;
  if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
   throw std::runtime_error("Tartan approach rejected");
  std::fprintf(stderr,"Fork power pair: frame=%u actor=%u twin=%u x=%.3f y=%.3f\n",frame,state.Id,paired.Twin,paired.X,paired.Y);
 }else if(paired.Step==2)select(false);
 else{
  if(frame>=paired.Next+150){
   paired.Next=frame;
   std::fprintf(stderr,"Fork power approach: frame=%u actor=%u x=%.3f y=%.3f shots=%u controls=%u\n",
      frame,state.Id,Read<float>(state.Unit,0x78),Read<float>(state.Unit,0x7c),paired.Shots,paired.Controls);
   std::fflush(stderr);
  }
  return sole&&paired.Shots>=2&&paired.Controls>=2;
 }
 ++paired.Step;paired.Next=frame+10;std::fflush(stderr);return false;
}

// A fighter squadron registers selectable children. Compare every list entry
// against the live team, then observe each member's native locomotor and position.
static void Trace_Wing(void* registry,void* fighter,const char* phase,unsigned frame){
 const bool ion=Ion_Probe();
 const int ability=ion?41:43;
 auto* team=Read<void*>(fighter,0x2b0);
 if(!team||std::strcmp(Attack_Type_Name(team),ion?"Y_WING_SQUADRON_CONTAINER":"TEAM")||Read<int>(team,0x58)!=0||
    collision::Find_Object_By_Id(registry,Read<unsigned>(team,0x50))!=team)throw std::runtime_error("Missing squadron team");
 auto* list=Read<void*>(team,0x110);
 const int size=list?Read<int>(list,0x18):0;
 const bool resumed=ion&&ion_loaded_team!=0x3fffff;
 const bool surviving=Ion_Advance()&&(!std::strcmp(phase,"early_down")||!std::strcmp(phase,"early_up")||!std::strcmp(phase,"withdraw"));
 if((resumed||surviving)?(size<1||size>3||(resumed&&Read<unsigned>(team,0x50)!=ion_loaded_team)):size!=(ion?3:5))
  throw std::runtime_error("Unexpected bomber or fighter count");
 const auto* selected=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),0);
 const int count=selected?Read<int>(selected,0x30):0;
 if(count<1||count>6)throw std::runtime_error("Unexpected squadron selection size");
 std::set<void*> actual;
 auto* node=Read<const void*>(selected,0x10);
 auto* head=reinterpret_cast<const char*>(selected)+8;
 for(int j=0;j<count;++j){
  if(!node||node==head||!Read<void*>(node,0x18))throw std::runtime_error("Broken squadron selection");
  auto* item=Read<char*>(node,0x18)-0x18;
  if(!actual.insert(item).second)throw std::runtime_error("Duplicate squadron selection");
  node=Read<const void*>(node,8);
 }
 if(node!=head)throw std::runtime_error("Unbounded squadron selection");
 const unsigned group=Read<unsigned>(team,0x50);
 std::fprintf(stderr,"Fork wing state: phase=%s frame=%u team=%u source=%u selected=%zu root=%zu active=%u\n",
   phase,frame,group,Read<unsigned>(team,0x54),actual.size(),actual.count(team),
   unsigned(leaf::Is_Unit_Ability_Enabled_VU(team,ability,1)));
 if((surviving||!std::strcmp(phase,"return_break"))&&(count!=size+1||!actual.count(team)))throw std::runtime_error("Missing selected ion survivor");
 actual.erase(team);
 for(int i=0;i<size;++i){
  auto* unit=Read<void**>(list,0x10)[i];
  if(!unit||Read<void*>(unit,0x2b0)!=team||Read<unsigned>(unit,0x54)!=Read<unsigned>(fighter,0x54)||
     Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2)||
     std::strcmp(Attack_Type_Name(unit),ion?"Y-WING":"X-WING")||!leaf::Has_Unit_Ability_VO(unit,ability)||
     collision::Find_Object_By_Id(registry,Read<unsigned>(unit,0x50))!=unit)
   throw std::runtime_error("Invalid squadron child");
  std::fprintf(stderr,"Fork wing member: team=%u actor=%u source=%u selected=%zu active=%u speed=%.5f x=%.5f y=%.5f z=%.5f\n",
   group,Read<unsigned>(unit,0x50),Read<unsigned>(unit,0x54),actual.erase(unit),
   unsigned(leaf::Is_Unit_Ability_Enabled_VU(unit,ability,1)),
   collision::Collision_Type_Speed(Read<void*>(unit,0x298),unit),
   Read<float>(unit,0x78),Read<float>(unit,0x7c),Read<float>(unit,0x80));
 }
 std::fflush(stderr);
 if(!actual.empty())throw std::runtime_error("Extra squadron recipient");
}

struct IonProbe {
 // The nearby squadron already supplied four measured arrow directions.
 // Sampling again on a distant ship can straddle the perspective divide.
 static bool Track(void* scene,void* target,unsigned updates,float (&pixel)[2]){
  auto& camera=Fleet_Navigation();
  // Find_Key_Binding_BZ uses the current modifier state. Release our
  // arrow and defer the pick just as Fleet_View_Ready does. Do not reset
  // the acquisition budget or substitute an unbound key.
  static bool waiting=false;
  if(Modifiers()){
   if(!waiting)std::fprintf(stderr,"Fork ion camera wait: update=%u held=%u\n",updates,unsigned(camera.Held));
   waiting=true;
   Pan_Attack_Camera(camera,0);
   return false;
  }
  if(waiting){
   std::fprintf(stderr,"Fork ion camera resumed: update=%u\n",updates);
   waiting=false;
  }
  RECT client{};GetClientRect(Current().Window,&client);
  float x=0,y=0;
  bool behind=false;
  leaf::Project_World_Point_BW(scene,static_cast<char*>(target)+0x78,&x,&y,&behind);
  pixel[0]=std::round(x*client.right);pixel[1]=std::round(y*client.bottom);
  if(behind||!std::isfinite(x)||!std::isfinite(y)||y>1.1f){
   // Return from behind the camera as in Fleet_View_Ready.
   Pan_Attack_Camera(camera,VK_DOWN);
   return false;
  }
  const bool inside=pixel[0]>320&&pixel[0]<client.right-100&&pixel[1]>100&&pixel[1]<client.bottom*.6f;
  if(inside&&!camera.Held)return true;
  Pan_Attack_Camera(camera,inside?0:Scout_Pan_Key(camera,pixel,client,updates,true));
  return false;
 }
 bool Turned=false;
 unsigned Team=0,Target=0,Started=0,Aiming=0,Aimed=0,Pressed=0,Released=0,Last=0;
 static float Shield(void* o){
  auto* combat=Read<void*>(o,0xf0);
  return combat&&Read<signed char>(o,0x342)!=-1?Read<float>(combat,0xfc):0.f;
 }
 static float Return_Range(const char* kind){
  return !std::strcmp(kind,"TARTAN_PATROL_CRUISER")?1100.f:900.f;
 }
 unsigned Scanned=0,ButtonFrame=0;
 char HoverEvidence[512]{};
 static bool Foc_Reader(){
  return ion_loaded_team!=0x3fffff&&engine::development::Environment("EAW_FORK_ION")=="foc";
 }
 // A visible hull is a better approach than a closer ship under fog.
 // Project without panning. A special cursor is meaningful only after
 // opening the reticle and picking the actual object at that pixel.
 unsigned Choose(void* mode,const Orders_Probe& state,void* registry,void* scene,void* hud,unsigned frame,bool reticle){
  const bool reader=Foc_Reader();
  const bool allow_patrol=reader||Ion_Close_Approach()||
      (Ion_Advance()&&engine::development::Environment("EAW_FORK_BASE_POWER")=="save");
  auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),0));
  RECT client{};
  if(reader)GetClientRect(Current().Window,&client);
  unsigned chosen=0,sampled=0;
  int best=-1;
  float nearest=std::numeric_limits<float>::infinity();
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* o=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!o||Read<int>(o,0x58)!=1||!leaf_f::Get_Flag_Is_One(player,1)||(Read<unsigned char>(o,0x3a0)&2)||
      !Read<void*>(o,0x2a0)||!(Shield(o)>0))continue;
   const auto id=Read<unsigned>(o,0x50);
   const auto* kind=Attack_Type_Name(o);
   const float d=std::hypot(Read<float>(o,0x78)-Read<float>(state.Unit,0x78),Read<float>(o,0x7c)-Read<float>(state.Unit,0x7c));
   if(!reticle)std::fprintf(stderr,"Fork ion candidate: target=%u type=%s shield=%.2f distance=%.2f x=%.2f y=%.2f\n",
      id,kind,Shield(o),d,Read<float>(o,0x78),Read<float>(o,0x7c));
   const bool hull=(allow_patrol&&!std::strcmp(kind,"TARTAN_PATROL_CRUISER"))||
                   !std::strcmp(kind,"STAR_DESTROYER")||!std::strcmp(kind,"ACCLAMATOR_ASSAULT_SHIP");
   int rank=0;
   if(reader){
    const bool blocked=leaf::Check_Mode_Grid_Points_PC(mode,0,o,0);
    float x=0,y=0;
    bool behind=false;
    leaf::Project_World_Point_BW(scene,static_cast<char*>(o)+0x78,&x,&y,&behind);
    float pixel[]={std::round(x*client.right),std::round(y*client.bottom)};
    const bool inside=!behind&&pixel[0]>0&&pixel[0]<client.right&&pixel[1]>0&&pixel[1]<client.bottom;
    const bool picked=inside&&Attack_Mouse_Pick(hud,pixel)==o;
    void* widget=nullptr;
    const int cursor=reticle&&picked?int(Attack_Cursor(scene,hud,o,pixel,&widget)):-1;
    ++sampled;
    // A transient pick on a distant hull should not turn the squadron
    // away from another visible hull before the HUD press is possible.
    const float limit=Return_Range(kind);
    rank=blocked?0:(cursor==21&&d<=limit)?2:1;
    std::fprintf(stderr,"Fork ion option: frame=%u target=%u type=%s distance=%.9f hull=%u grid_blocked=%u inside=%u picked=%u cursor=%d limit=%.0f\n",
      frame,id,kind,d,unsigned(hull),unsigned(blocked),unsigned(inside),unsigned(picked),cursor,limit);
   }
   if(!hull||!std::isfinite(d))continue;
   // Avoid repeatedly turning between ships of equal visibility.
   if(rank>best||(rank==best&&(id==Target||(chosen!=Target&&d<nearest)))){
    chosen=id;best=rank;nearest=d;
   }
  }
  if(reader)std::fprintf(stderr,"Fork ion choice: frame=%u reticle=%u previous=%u target=%u samples=%u\n",
     frame,unsigned(reticle),Target,chosen,sampled);
  Scanned=frame;
  return chosen;
 }
 bool Approach(void* mode,Orders_Probe& state,void* registry,void* scene,void* hud,unsigned frame,unsigned updates){
  if(!Started){
   // Earliest departure for each campaign's save fixture. Wait only on
   // the probe side, leaving native movement and the tactical clock alone.
   if(engine::development::Environment("EAW_FORK_BASE_POWER")=="save"&&
      frame<(Ion_Advance()?695u:281u))return false;
   Trace_Wing(registry,state.Unit,"start",frame);
   Team=Read<unsigned>(Read<void*>(state.Unit,0x2b0),0x50);
   Target=Choose(mode,state,registry,scene,hud,frame,false);
   if(!Target)throw std::runtime_error("No shielded opponent for Ion Cannon Shot");
   auto* o=collision::Find_Object_By_Id(registry,Target);
   auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
   // The direct line from the Eriadu entry point crosses the central nebula.
   const bool eriadu=!std::strcmp(Attack_Type_Name(o),"STAR_DESTROYER");
   move->PlayerID=0;move->PosX=eriadu?1400.f:-250.f;
   move->PosY=eriadu?-1800.f:-1900.f;move->PosZ=0.f;
   const bool patrol=Ion_Close_Approach()&&!std::strcmp(Attack_Type_Name(o),"TARTAN_PATROL_CRUISER");
   if(ion_loaded_team!=0x3fffff||patrol){
    // Head toward the patrol cruiser on the initial pass as well. Waiting
    // for the standard waypoint can miss it while the escorts are present.
    move->PosX=Read<float>(o,0x78);move->PosY=Read<float>(o,0x7c);
   }
   if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
    throw std::runtime_error("Y-wing approach rejected");
   Started=frame;
   std::fprintf(stderr,"Fork ion move: actor=%u target=%u frame=%u\n",state.Id,Target,frame);
   std::fflush(stderr);return false;
  }
  auto* o=collision::Find_Object_By_Id(registry,Target);
  if(!o||(Read<unsigned char>(o,0x3a0)&2))throw std::runtime_error("Lost ion target");
  float pixel[2]{};
  const bool visible=Track(scene,o,updates,pixel);
  const float d=std::hypot(Read<float>(o,0x78)-Read<float>(state.Unit,0x78),Read<float>(o,0x7c)-Read<float>(state.Unit,0x7c));
  if(frame>=Last+90){
   std::fprintf(stderr,"Fork ion approach: frame=%u distance=%.2f shield=%.2f pixel=%.1f,%.1f grid_blocked=%u\n",
    frame,d,Shield(o),pixel[0],pixel[1],unsigned(leaf::Check_Mode_Grid_Points_PC(mode,0,o,0)));
   std::fflush(stderr);Last=frame;
  }
  if(!visible||Attack_Mouse_Pick(hud,pixel)!=o)return false;
  std::fprintf(stderr,"Fork ion tracking: frame=%u target=%u distance=%.3f\n",frame,Target,d);
  Trace_Wing(registry,state.Unit,"before",frame);
  return true;
 }
 void Lost_Contact(Orders_Probe& state,void* registry,unsigned frame){
  // Allow already launched shots to resolve without further team reads or input.
  // The launcher closes on unavailable. Always report the original loss tick.
  if(ion_flight.Count&&ion_flight.Observe(registry,frame))return;
  std::fprintf(stderr,"Fork ion unavailable: actor=%u frame=%u lost=1\n",Team,ion_flight.Lost?ion_flight.Lost:frame);
  state.Phase=8;std::fflush(stderr);
 }
 // A radial reversal left the bombers closing on the patrol cruiser
 // while turning. Break away on the side of the friendly escort.
 void Break_Off(void* registry,void* team,void* target,void* member,unsigned frame,bool returning,bool escorted){
  Trace_Wing(registry,member,returning?"return_break":"withdraw",frame);
  float gx=Ion_Advance()?-2350.f:2450.f,gy=Ion_Advance()?-2850.f:-1900.f;
  if(escorted){
   const float x=Read<float>(team,0x78),y=Read<float>(team,0x7c);
   const float dx=x-Read<float>(target,0x78),dy=y-Read<float>(target,0x7c);
   const float distance=std::hypot(dx,dy);
   if(!std::isfinite(distance)||distance<1.f)throw std::runtime_error("Missing FoC withdrawal bearing");
   float ax=dx/distance,ay=dy/distance;
   unsigned escort=0x3fffff;
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* o=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!o||Read<int>(o,0x58)!=0||(Read<unsigned char>(o,0x3a0)&2)||
       std::strcmp(Attack_Type_Name(o),"NEBULON_B_FRIGATE"))continue;
    const float cross=dx*(Read<float>(o,0x7c)-y)-dy*(Read<float>(o,0x78)-x);
    if(!std::isfinite(cross)||cross==0.f)continue;
    // Keep the withdrawal on the escort side but head away from the
    // station. The shorter leg let the bombers idle in missile range.
    // At close range reduce the turn before crossing toward the escort.
    // Keep the full leg so the team does not stop alongside the cruiser.
    const float radial=returning?0.6f:(distance<450.f?0.42f:0.76f);
    const float side=std::copysign(std::sqrt(1.f-radial*radial),cross);
    ax=(radial*dx-side*dy)/distance;
    ay=(radial*dy+side*dx)/distance;
    escort=Read<unsigned>(o,0x50);
    break;
   }
   constexpr float leg=2400.f;
   gx=std::clamp(x+leg*ax,-3000.f,3000.f);
   gy=std::clamp(y+leg*ay,-3000.f,3000.f);
   std::fprintf(stderr,"Fork ion outbound: frame=%u team=%u x=%.2f y=%.2f dx=%.2f dy=%.2f goal=%.2f,%.2f\n",
    frame,Team,x,y,dx,dy,gx,gy);
   std::fprintf(stderr,"Fork ion course: frame=%u escort=%u returning=%d hit=%u\n",frame,escort,int(returning),ion_hit_frame);
  }
  auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
  move->PlayerID=0;move->PosX=gx;move->PosY=gy;move->PosZ=0.f;
  if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
   throw std::runtime_error("Y-wing withdrawal order rejected");
  Withdrawing=frame;
  std::fprintf(stderr,returning?"Fork ion return break: frame=%u team=%u target=%u\n":
                               "Fork ion withdraw: frame=%u team=%u target=%u\n",frame,Team,Target);
 }
 void Observe(Orders_Probe& state,void* registry,unsigned frame,void* mode,unsigned renders,bool writer){
  if(ion_flight.Lost)return Lost_Contact(state,registry,frame);
  auto* team=collision::Find_Object_By_Id(registry,Team);
  auto* o=collision::Find_Object_By_Id(registry,Target);
  auto* list=team?Read<void*>(team,0x110):nullptr;
  const int count=list?Read<int>(list,0x18):0;
  if(!team||!o||count<1||count>3||(Read<unsigned char>(team,0x3a0)&2)||(Read<unsigned char>(o,0x3a0)&2)){
   return Lost_Contact(state,registry,frame);
  }
  const auto timer=Target_Test().Cooldown(team,41);
  // An early click can occur between periodic samples after a loss.
  // Record the new roster before inspecting the selected members.
  if(Prior<0||count!=PriorCount||frame>=Last+30||timer!=std::max(0,Prior-1)||(!timer&&Prior>0)){
   std::fprintf(stderr,"Fork ion clock: frame=%u team=%u timer=%d active=%u members=%d target=%u shield=%.3f\n",
    frame,Team,timer,unsigned(leaf::Is_Unit_Ability_Enabled_VU(team,41,1)),count,Target,Shield(o));
   auto* data=Read<void*>(team,0x100);
   std::fprintf(stderr,"Fork ion status: frame=%u team_blocked=%u enemy_blocked=%u linked=%u hardpoint=%d\n",
    frame,unsigned(leaf::Is_Recently_Moving_Hierarchy_VM(team)),unsigned(leaf::Is_Recently_Moving_Hierarchy_VM(o)),
    unsigned(data&&Read<void*>(data,0x270)==o),data?Read<int>(data,0x278):-1);
   for(int i=0;i<count;++i){
    auto* m=Read<void**>(list,0x10)[i];
    if(!m||Read<void*>(m,0x2b0)!=team||(Read<unsigned char>(m,0x3a0)&2))continue;
    auto* firing=Read<void*>(m,0xf0);
    auto* aimed=firing?Read<void*>(firing,8):nullptr;
    std::fprintf(stderr,"Fork ion member: frame=%u actor=%u active=%u distance=%.2f aim=%u delay=%u\n",
     frame,Read<unsigned>(m,0x50),unsigned(leaf::Is_Unit_Ability_Enabled_VU(m,41,1)),
     std::hypot(Read<float>(o,0x78)-Read<float>(m,0x78),Read<float>(o,0x7c)-Read<float>(m,0x7c)),
     unsigned(aimed==o),firing?Read<unsigned>(firing,0x24):0);
   }
   Trace_Ion_Formation(team,frame);
   Last=frame;std::fflush(stderr);
  }
  Prior=timer;PriorCount=count;
  if(Foc_Reader()){
   // Wait for a new HUD dispatch, shield hit and positive cooldown.
   // Never repeat the writer's early click on the return leg.
   if(!Withdrawing&&Released&&timer>0&&ion_hit_target==Target&&ion_hit_frame>Released)
    Break_Off(registry,team,o,Read<void**>(list,0x10)[0],frame,true,true);
  }else if((writer||Ion_Advance())&&timer>0&&ion_hit_target==Target&&ion_save_team==0x3fffff){
   Orders_Probe selected{};
   selected.Id=Team;selected.Unit=team;
   Try_Recharging_Ability(mode,selected,renders,41);
   if(ion_early_observed&&!Withdrawing)
    Break_Off(registry,team,o,Read<void**>(list,0x10)[0],frame,false,writer&&Ion_Advance());
   if(writer&&Withdrawing&&frame>=Withdrawing+10)ion_save_team=Team;
  }
  if(frame>=Released+750||(writer&&ion_early_observed&&timer<450)||
     (ion_loaded_team!=0x3fffff&&ion_hit_target==Target&&timer>0&&timer<510)){
   std::fprintf(stderr,"Fork ion observation ended: frame=%u timer=%d\n",frame,timer);
   state.Phase=8;std::fflush(stderr);
  }
 }
 unsigned Withdrawing=0;
 int Prior=-1,PriorCount=0;
 void Aim(void* mode,unsigned updates,Orders_Probe& state,void* registry,void* scene,void* hud,unsigned frame,unsigned renders){
  auto* team=Read<void*>(state.Unit,0x2b0);
  auto* o=collision::Find_Object_By_Id(registry,Target);
  if(!Aimed&&Foc_Reader()&&(!Aiming||frame>=Scanned+60||!o)){
   const auto choice=Choose(mode,state,registry,scene,hud,frame,true);
   if(choice&&choice!=Target){
    Target=choice;
    o=collision::Find_Object_By_Id(registry,Target);
    auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
    move->PlayerID=0;move->PosX=Read<float>(o,0x78);move->PosY=Read<float>(o,0x7c);move->PosZ=0.f;
    if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
     throw std::runtime_error("FoC bomber course change rejected");
    std::fprintf(stderr,"Fork ion redirect: actor=%u target=%u frame=%u\n",state.Id,Target,frame);
    Started=frame;Turned=false;
   }
  }
  if(!o)throw std::runtime_error("Ion target disappeared");
  const auto timer=Target_Test().Cooldown(team,41);
  if(!Aimed){
   if(!Aiming)std::fprintf(stderr,"Fork ion reticle: frame=%u ability=%d count=%d object=%u area=%u timer=%d\n",frame,
    Read<int>(hud,0x948),Read<int>(hud,0x940),unsigned(Read<unsigned char>(hud,0x928)),unsigned(Read<unsigned char>(hud,0x929)),timer);
   if(Read<int>(hud,0x948)!=41||!Read<unsigned char>(hud,0x928))throw std::runtime_error("Ion reticle not active");
   if(!Aiming)Aiming=frame;
   float pixel[2]{};
   if(!Track(scene,o,updates,pixel)||Attack_Mouse_Pick(hud,pixel)!=o)return;
   void* widget=nullptr;
   const auto cursor=Attack_Cursor(scene,hud,o,pixel,&widget);
   const bool blocked=leaf::Check_Mode_Grid_Points_PC(mode,0,o,0);
   const bool ready=leaf::Can_Perform_Object_Action_VN(team,41,1,1);
   const bool eriadu=!std::strcmp(Attack_Type_Name(o),"STAR_DESTROYER");
   const float distance=std::hypot(Read<float>(state.Unit,0x78)-Read<float>(o,0x78),
                                   Read<float>(state.Unit,0x7c)-Read<float>(o,0x7c));
   // The HUD can accept a distant order that expires en route through a
   // nebula. Wait for a short approach and check the actual target state.
   const bool interference=leaf::Is_Recently_Moving_Hierarchy_VM(o);
   // Two shots failed to register hits near the edge of
   // the approach. Delay the HUD click only in this escorted writer.
   const bool patrol=Ion_Close_Approach()&&!std::strcmp(Attack_Type_Name(o),"TARTAN_PATROL_CRUISER");
   // The restored Tartan closes rapidly. Allow the HUD order on a
   // clear pick before it reaches the writer's shorter approach range.
   const bool distant=distance>(patrol?550.f:Foc_Reader()?Return_Range(Attack_Type_Name(o)):900.f);
   // In the save fixture, turn before a moving capital ship leaves sight.
   const bool closing=eriadu&&engine::development::Environment("EAW_FORK_BASE_POWER")=="save"&&
                      !blocked&&ready&&!interference&&distance<=1600.f;
   const unsigned turn_delay=patrol?350u:eriadu?925u:700u;
   if((blocked||distant)&&!Turned&&(closing||frame>=Started+turn_delay)){
    auto* turn=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
    // Give the westernmost bomber clearance on the second leg at Dantooine.
    // Only the escorted save writer changes its move order. Aim at the ship.
    const bool detour=Ion_Advance()&&!patrol&&ion_loaded_team==0x3fffff&&
      engine::development::Environment("EAW_FORK_BASE_POWER")=="save"&&
      !std::strcmp(Attack_Type_Name(o),"TARTAN_PATROL_CRUISER");
    const float tx=Read<float>(o,0x78),ty=Read<float>(o,0x7c);
    const float gx=tx+(detour?300.f:0.f);
    turn->PlayerID=0;turn->PosX=gx;turn->PosY=ty;turn->PosZ=0.f;
    if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),turn))
     throw std::runtime_error("Y-wing turn rejected");
    Turned=true;
    std::fprintf(stderr,"Fork ion turn: frame=%u actor=%u target=%u\n",frame,state.Id,Target);
    std::fprintf(stderr,"Fork ion waypoint: frame=%u target=%u x=%.5f y=%.5f goal_x=%.5f goal_y=%.5f\n",frame,Target,tx,ty,gx,ty);
    return;
   }
   if(blocked||cursor!=21||!ready||interference||distant||!(Shield(o)>0)){
    if(frame>=Last+60){
     std::fprintf(stderr,"Fork ion pending: frame=%u target=%u grid_blocked=%u cursor=%u timer=%d eligible=%u interference=%u\n",frame,Target,unsigned(blocked),cursor,timer,unsigned(ready),unsigned(leaf::Is_Recently_Moving_Hierarchy_VM(team)));
     std::fprintf(stderr,"Fork ion range: frame=%u target=%u distance=%.2f interference=%u\n",
      frame,Target,distance,unsigned(interference));
     Last=frame;std::fflush(stderr);
    }
    return;
   }
   // The FoC reader can lose visibility between hover and mouse-down.
   // Keep the actual hover sample, including its original frame and pixel.
   // Only the hover leading to a legal press belongs to the command trace.
   const int length=std::snprintf(HoverEvidence,sizeof HoverEvidence,
    "Fork ion ready: frame=%u team=%u target=%u eligible=1 grid_blocked=0 timer=%d\n"
    "Fork ion aim: frame=%u target=%u owner=%d type=%s cursor=%u x=%.0f y=%.0f shield=%.3f\n",
    frame,Read<unsigned>(team,0x50),Target,timer,
    frame,Target,Read<int>(o,0x58),Attack_Type_Name(o),cursor,pixel[0],pixel[1],Shield(o));
   if(length<0||static_cast<unsigned>(length)>=sizeof HoverEvidence)
    throw std::runtime_error("Incomplete ion hover sample");
   if(Foc_Reader())
    std::fprintf(stderr,"Fork ion hover: frame=%u target=%u x=%.0f y=%.0f cursor=%u timer=%d shield=%.3f\n",
     frame,Target,pixel[0],pixel[1],cursor,timer,Shield(o));
   else std::fputs(HoverEvidence,stderr);
   state.Point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
   Aimed=frame;engine::graphics::Request_Development_Stage_Capture();
  }else if(!Released){
   if(frame<=(Pressed?Pressed:Aimed))return;
   float pixel[]{float(LOWORD(state.Point)),float(HIWORD(state.Point))};
   if(Attack_Mouse_Pick(hud,pixel)!=o){
    RECT client{};GetClientRect(Current().Window,&client);
    float x=0,y=0;
    bool behind=false;
    leaf::Project_World_Point_BW(scene,static_cast<char*>(o)+0x78,&x,&y,&behind);
    if(behind||!std::isfinite(x)||!std::isfinite(y))
     throw std::runtime_error("Ion target left the camera between mouse edges");
    // A fighter can briefly cover the projected centre of a capital ship.
    // Require the same picked hull and legal cursor at a nearby client pixel.
    const float cx=std::round(x*client.right),cy=std::round(y*client.bottom);
    bool found=false;
    for(const auto& offset:std::array<std::array<int,2>,9>{{
        {0,0},{4,0},{-4,0},{0,4},{0,-4},{8,0},{-8,0},{0,8},{0,-8}}}){
     pixel[0]=cx+offset[0];pixel[1]=cy+offset[1];
     if(pixel[0]<=0||pixel[0]>=client.right||pixel[1]<=0||pixel[1]>=client.bottom||
        Attack_Mouse_Pick(hud,pixel)!=o)continue;
     void* widget=nullptr;
     if(Attack_Cursor(scene,hud,o,pixel,&widget)!=21)continue;
     found=true;
     std::fprintf(stderr,"Fork ion reacquired: frame=%u target=%u dx=%d dy=%d\n",frame,Target,offset[0],offset[1]);
     break;
    }
    if(!found)throw std::runtime_error("Lost cruiser between mouse edges");
    state.Point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
    SendMessageA(Current().Window,WM_MOUSEMOVE,Pressed?MK_LBUTTON:0,state.Point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
   }
   auto* picked=Attack_Mouse_Pick(hud,pixel);
   if(picked!=o||!(Shield(o)>0)||leaf::Is_Recently_Moving_Hierarchy_VM(o))
    throw std::runtime_error("Ion target lost at mouse edge");
   {
    void* widget=nullptr;
    const unsigned cursor=Attack_Cursor(scene,hud,picked,pixel,&widget);
    const bool blocked=leaf::Check_Mode_Grid_Points_PC(mode,0,o,0);
    const bool eligible=leaf::Can_Perform_Object_Action_VN(team,41,1,1);
    if(!Pressed&&Foc_Reader()){
     if(Read<int>(hud,0x948)!=41||!Read<unsigned char>(hud,0x928))
      throw std::runtime_error("Ion reticle lost before mouse-down");
     if((blocked||cursor!=21)&&eligible&&!timer){
      std::fprintf(stderr,"Fork ion hover obstructed: frame=%u hover=%u target=%u grid_blocked=%u cursor=%u eligible=%u timer=%d\n",
       frame,Aimed,Target,unsigned(blocked),cursor,unsigned(eligible),timer);
      // No input edge was sent. Resume normal tracking and timed target scans
      // without reopening the reticle or restarting the order budget.
      Aimed=0;
      HoverEvidence[0]=0;
      std::fflush(stderr);
      return;
     }
     if(!blocked&&cursor==21&&eligible&&!timer)std::fputs(HoverEvidence,stderr);
    }
    if(Foc_Reader())std::fprintf(stderr,"Fork ion edge: frame=%u target=%u grid_blocked=%u cursor=%u eligible=%u timer=%d\n",
     frame,Target,unsigned(blocked),cursor,unsigned(eligible),timer);
    if(blocked||cursor!=21||!eligible||timer)
     throw std::runtime_error("Ion target no longer legal at mouse edge");
   }
   std::fprintf(stderr,"Fork ion pick: frame=%u picked=%u expected=%u\n",frame,picked?Read<unsigned>(picked,0x50):0,Target);
   auto* q=events::Outgoing_Field<events::Event_Queue>();
   const auto before=q->Count;
   const bool down=!Pressed;
   SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
   std::fprintf(stderr,"Fork ion input: frame=%u down=%u x=%u y=%u queued=%d\n",frame,unsigned(down),unsigned(LOWORD(state.Point)),unsigned(HIWORD(state.Point)),int(q->Count-before));
   if(q->Count>before&&q->Last){
    auto* e=q->Last;
    std::fprintf(stderr,"Fork ion event: frame=%u type=%d player=%d\n",frame,int(e->Type),int(e->PlayerID));
    if(e->Type==TacticalSpecialAbilityEventClass::kEventType)
     std::fprintf(stderr,"Fork ion command: ability=%d mode=%d count=%d actor=%u target=%u\n",
      Read<int>(e,0x250),Read<int>(e,0x24c),Read<int>(e,0x4c),Read<unsigned>(e,0x50),Read<unsigned>(e,0x48));
   }
   (down?Pressed:Released)=frame;
   if(!down&&Foc_Reader())ion_flight=IonFlight{Team,Target};
  }
  state.Tick=GetTickCount();state.Render=renders;std::fflush(stderr);
 }
};

static void Queue_Gunboat_Move(void* mode,const Orders_Probe& state,unsigned frame,const char* leg){
 int count=0;
 if(!Sole_Selection(Read<void*>(mode,0x18),state.Unit,count))throw std::runtime_error("Turbo move lost selection");
 const float x=Read<float>(state.Unit,0x78)<0.f?2650.f:-2650.f;
 const float y=Read<float>(state.Unit,0x7c)<0.f?-2600.f:2600.f;
 auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
 move->PlayerID=Read<int>(state.Unit,0x58);move->PosX=x;move->PosY=y;move->PosZ=0.f;
 if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
  throw std::runtime_error("Gunboat movement rejected");
 std::fprintf(stderr,"Fork gunboat move: actor=%u frame=%u leg=%s x=%.0f y=%.0f\n",state.Id,frame,leg,x,y);
}

static void Power_Clock(void* mode,unsigned id){
 const unsigned frame=Read<unsigned>(mode,0x10);
 static unsigned last=~0u;
 if(id==0x3fffff||!id||frame==last)return;
 auto* ship=collision::Find_Object_By_Id(Read<void*>(mode,0x18),id);
 const bool turbo=Base_Turbo_Probe();
 const int ability=turbo?9:29;
 if(!ship||Read<int>(ship,0x58)!=(turbo?0:1)||
    std::strcmp(Attack_Type_Name(ship),turbo?"CORELLIAN_GUNBOAT":"TARTAN_PATROL_CRUISER"))return;
 last=frame;
 std::fprintf(stderr,"Fork power clock: frame=%u actor=%u source=%u active=%u timer=%d x=%.4f y=%.4f\n",
    frame,id,Read<unsigned>(ship,0x54),unsigned(leaf::Is_Unit_Ability_Enabled_VU(ship,ability,1)!=0),
    Target_Test().Cooldown(ship,ability),Read<float>(ship,0x78),Read<float>(ship,0x7c));
}

// Observe the same request status queried by the tactical AI. Never ask the
// coordinator to retreat. The defender's key must identify this exact ship.
static void Trace_Gravity(void* mode,void* ship,int enemy,const char* phase){
 auto* coordinator=Read<void*>(mode,0x30);
 if(!coordinator)throw std::runtime_error("No space retreat coordinator");
 const auto actor=Read<unsigned>(ship,0x50);
 const int owner=Read<int>(ship,0x58);
 for(int player:{owner,enemy}){
  auto* record=Slot<void*(*)(void*,int)>(mode,68)(mode,player);
  if(!record)throw std::runtime_error("Missing gravity player record");
  auto* head=Read<void*>(record,0x180);
  const auto count=Read<std::uint64_t>(record,0x188);
  if(!head||count>4096)throw std::runtime_error("Invalid retreat effect list");
  unsigned matches=0,seen=0;
  for(auto* node=Read<void*>(head,0);node!=head;node=Read<void*>(node,0)){
   if(!node||++seen>count)throw std::runtime_error("Broken retreat effect chain");
   if(Read<unsigned char>(node,0x10)&&Read<unsigned>(node,0x20)==actor&&Read<int>(node,0x38)==3)++matches;
  }
  if(seen!=count)throw std::runtime_error("Retreat effect count mismatch");
  const auto status=Slot<int(*)(void*,int)>(coordinator,9)(coordinator,player);
  std::fprintf(stderr,"Fork gravity state: phase=%s frame=%u actor=%u source=%u player=%d active=%u keys=%u matches=%u status=%d\n",
               phase,Read<unsigned>(mode,0x10),actor,Read<unsigned>(ship,0x54),player,
               unsigned(leaf::Is_Unit_Ability_Enabled_VU(ship,3,1)),seen,matches,status);
 }
 std::fflush(stderr);
}

void Trace_Ion_Load_Boundary(void* mode){
 if(Ion_Probe())ion_restore.Sample(mode,"load");
}

void Trace_Ion_Checkpoint(void* mode,void* team,unsigned source,const char* phase){
 auto* registry=Read<void*>(mode,0x18);
 const unsigned id=Read<unsigned>(team,0x50);
 auto* list=Read<void*>(team,0x110);
 const int count=list?Read<int>(list,0x18):0;
 if(!Ion_Probe()||count<1||count>3||Read<unsigned>(team,0x54)!=0x3fffff||
    Read<int>(team,0x58)!=0||std::strcmp(Attack_Type_Name(team),"Y_WING_SQUADRON_CONTAINER")||
    leaf::Is_Unit_Ability_Enabled_VU(team,41,1)||!leaf::Has_Unit_Ability_VO(team,41))
  throw std::runtime_error("Invalid ion container at checkpoint");
 if(!std::strcmp(phase,"restored")){
  ion_loaded_team=id;
  // The first update precedes the normal orders observer on fresh load.
  ion_restore.Sample(mode,nullptr);
 }
 else if(!std::strcmp(phase,"saved"))ion_restore.Sample(mode,"save");
 const int timer=Target_Test().Cooldown(team,41);
 if(timer<=0||timer>=600)throw std::runtime_error("Missing ion recharge at checkpoint");
 std::set<unsigned> members;
 for(int i=0;i<count;++i){
  auto* m=Read<void**>(list,0x10)[i];
  if(!m||Read<void*>(m,0x2b0)!=team||Read<unsigned>(m,0x54)!=source||Read<int>(m,0x58)!=0||
     (Read<unsigned char>(m,0x3a0)&2)||std::strcmp(Attack_Type_Name(m),"Y-WING")||
     collision::Find_Object_By_Id(registry,Read<unsigned>(m,0x50))!=m||
     !members.insert(Read<unsigned>(m,0x50)).second)
   throw std::runtime_error("Invalid ion member at checkpoint");
 }
 std::fprintf(stderr,"Fork ion checkpoint: phase=%s frame=%u team=%u source=%u owner=0 timer=%d members=",
              phase,Read<unsigned>(mode,0x10),id,source,timer);
 for(auto child:members)std::fprintf(stderr,"%u,",child);
 std::fprintf(stderr,"\n");std::fflush(stderr);
}

// Private campaign input only. Never change eligibility, clocks, fog or object positions.
namespace {
struct Scout_Ping {
 enum Step {Locate,SelectDown,SelectUp,FindStation,Button,ButtonDown,ButtonUp,Aim,PointDown,PointUp,Watch,Done};
 Step Phase=Locate;
 Attack_Probe Camera;
 unsigned Team=0,Members[3]{},Station=0,Last=0,Stopped=0,Edge=0,Render=0,Released=0,Selection=0;
 DWORD Tick=0;
 LPARAM Point=0;
 bool Held=false,WasVisible=false,FogLost=false,Second=false;
 LPARAM ButtonPoint=0;
 unsigned Early=0;
 float Position[3]{},Outside[3]{};
 void End(unsigned frame,const char* reason){
  Pan_Attack_Camera(Camera,0);
  if(Held)SendMessageA(Current().Window,WM_LBUTTONUP,0,Point);
  std::fprintf(stderr,"Fork ping end: frame=%u phase=%u reason=%s\n",frame,unsigned(Phase),reason);
  std::fflush(stderr);
  Phase=Done;
 }
 void Move(float x,float y,unsigned frame,unsigned renders,Step next){
  Point=MAKELPARAM(int(x),int(y));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(Point));
  Phase=next;Edge=frame;Render=renders;Tick=GetTickCount();
 }
 void Click(const char* kind,bool down,unsigned frame,unsigned renders,Step next){
  std::fprintf(stderr,"Fork ping input: frame=%u kind=%s down=%u pixel=%u,%u\n",frame,kind,unsigned(down),
               unsigned(LOWORD(Point)),unsigned(HIWORD(Point)));
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,Point);
  Held=down;Phase=next;Edge=frame;Render=renders;Tick=GetTickCount();
 }
 bool Pan(void* scene,const RECT& client,unsigned updates,const float* world,float* pixel){
  bool behind=false;
  float x=0,y=0;
  leaf::Project_World_Point_BW(scene,world,&x,&y,&behind);
  pixel[0]=std::round(x*client.right);pixel[1]=std::round(y*client.bottom);
  if(behind||!std::isfinite(x)||!std::isfinite(y)){
   Pan_Attack_Camera(Camera,VK_DOWN);Stopped=0;return false;
  }
  // During the entry sequence a moving fighter can drift while the arrow
  // keys are still inactive. Steer only when outside the exposed client.
  const unsigned key=pixel[1]<130?VK_UP:pixel[1]>client.bottom*.6f-20?VK_DOWN:
                     pixel[0]<400?VK_LEFT:pixel[0]>client.right-60?VK_RIGHT:0;
  if(updates%80==0)std::fprintf(stderr,"Fork ping camera: phase=%u pixel=%.0f,%.0f key=%u update=%u\n",unsigned(Phase),pixel[0],pixel[1],key,updates);
  if(key||Camera.Held){Pan_Attack_Camera(Camera,key);Stopped=0;return false;}
  if(!Stopped)Stopped=updates;
  return updates>=Stopped+4;
 }
 void Run(void* mode,unsigned source,unsigned updates,unsigned renders){
  const auto frame=Read<unsigned>(mode,0x10);
  static const unsigned first=engine::development::Environment("EAW_FORK_SCOUT_RECAST")=="eaw"?145u:300u;
  if(Phase==Done||frame<=Last||frame<first||engine::ui::Dialog_Activity().Battle_Load)return;
  Last=frame;
  static const auto recast=engine::development::Environment("EAW_FORK_SCOUT_RECAST");
  const bool repeat=recast=="foc"||recast=="eaw";
  if(frame>(repeat?2100u:1800u)){End(frame,"budget");return;}
  if(Modifiers()){End(frame,"modifiers");return;}
  auto* registry=Read<void*>(mode,0x18);
  auto* scene=Read<void*>(mode,0x90);
  auto* hud=engine::ui::HUD_Field<void,0>();
  auto* bar=engine::ui::Peek_Command_Bar();
  const auto local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
  if(!scene||!hud||!bar||local!=1){End(frame,"context");return;}
  auto get=[&](unsigned id)->void*{
   auto* p=collision::Find_Object_By_Id(registry,id);
   return p&&!(Read<unsigned char>(p,0x3a0)&2)?p:nullptr;
  };
  if(!Team){
   unsigned count=0;
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* p=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!p||(Read<unsigned char>(p,0x3a0)&2))continue;
    const auto id=Read<unsigned>(p,0x50);
    const auto owner=Read<int>(p,0x58);
    if(owner==local&&Read<unsigned>(p,0x54)==source&&!std::strcmp(Attack_Type_Name(p),"TIE_SCOUT")){
     if(count==3||!Read<void*>(p,0x2b0)){End(frame,"members");return;}
     Members[count++]=id;
     Team=Read<unsigned>(Read<void*>(p,0x2b0),0x50);
    }
    if((owner==0||owner==6)&&std::strstr(Attack_Type_Name(p),"_STAR_BASE_")){
     std::fprintf(stderr,"Fork ping candidate: frame=%u id=%u type=%s owner=%d pos=%.9g,%.9g,%.9g hidden=%u\n",
         frame,id,Attack_Type_Name(p),owner,Read<float>(p,0x78),Read<float>(p,0x7c),Read<float>(p,0x80),
         unsigned(leaf::Check_Mode_Grid_Points_PC(mode,local,p,0)));
     const auto* station_type=owner==0?(recast=="foc"?"REBEL_STAR_BASE_2":"REBEL_STAR_BASE_3"):"UNDERWORLD_STAR_BASE_2";
     if((!repeat||owner==0)&&!std::strcmp(Attack_Type_Name(p),station_type)){
      if(Station){End(frame,"ambiguous");return;}
      Station=id;std::memcpy(Position,static_cast<char*>(p)+0x78,sizeof Position);
     }
    }
   }
   if(count!=3||!Team||!Station){End(frame,"roster");return;}
  }
  auto* team=get(Team);
  auto* station=get(Station);
  if(!station||!team||std::memcmp(Position,static_cast<char*>(station)+0x78,sizeof Position)){
   End(frame,"station_or_team");return;
  }
  void* fighters[3]{};
  int clocks[3]{},totals[3]{};
  for(unsigned i=0;i<3;++i){
   auto* p=fighters[i]=get(Members[i]);
   if(!p||Read<void*>(p,0x2b0)!=team||Read<unsigned>(p,0x54)!=source||Read<int>(p,0x58)!=local||
      !Read<void*>(p,0x1e8)){
    const char* reason=!p?(collision::Find_Object_By_Id(registry,Members[i])?"marked_member":"absent_member"):
        Read<void*>(p,0x2b0)!=team?"changed_team":Read<unsigned>(p,0x54)!=source?"changed_source":
        Read<int>(p,0x58)!=local?"changed_owner":"missing_clock";
    std::fprintf(stderr,"Fork ping loss: frame=%u member=%u reason=%s\n",frame,Members[i],reason);
    End(frame,reason);return;
   }
   clocks[i]=Read<int>(Read<void*>(p,0x1e8),8+28*4);
   totals[i]=Read<int>(Read<void*>(p,0x1e8),0x13c+28*4);
  }
  RECT client{};GetClientRect(Current().Window,&client);
  float pixel[2]{};
  static const bool loaded=engine::development::Environment("EAW_FORK_SCOUT_SLOT")=="load";
  if(loaded&&!Second){
   std::fprintf(stderr,"Fork scout resumed clock: frame=%u team=%u source=%u members=%u,%u,%u clocks=%d,%d,%d totals=%d,%d,%d\n",
       frame,Team,source,Members[0],Members[1],Members[2],clocks[0],clocks[1],clocks[2],totals[0],totals[1],totals[2]);
   if(clocks[0]!=clocks[1]||clocks[0]!=clocks[2]||clocks[0]<0){End(frame,"loaded_clock");return;}
   if(!clocks[0])Second=true;
  }
  if(Phase==Locate){
   if(!Pan(scene,client,updates,reinterpret_cast<float*>(static_cast<char*>(fighters[0])+0x78),pixel))return;
   for(auto* fighter:fighters){
    float x=0,y=0;
    if(!leaf::Project_World_Point_BW(scene,static_cast<char*>(fighter)+0x78,&x,&y,nullptr))continue;
    for(int r:{0,2,4,8,12})for(int dx:{-1,0,1})for(int dy:{-1,0,1}){
     float point[]{std::round(x*client.right)+r*dx,std::round(y*client.bottom)+r*dy};
     void* token=nullptr;
     if(point[0]<240||point[0]>=client.right-20||point[1]<60||point[1]>=client.bottom*.65f||
        leaf::Pick_Object_At_Point_SO(hud,point,&token)!=fighter)continue;
     std::fprintf(stderr,"Fork ping pick: frame=%u source=%u team=%u member=%u pixel=%.0f,%.0f\n",
        frame,source,Team,Read<unsigned>(fighter,0x50),point[0],point[1]);
     Move(point[0],point[1],frame,renders,SelectDown);return;
    }
   }
   return;
  }
  if(Phase!=Watch&&(renders<=Render+2||frame<=Edge||GetTickCount()-Tick<75))return;
  if(Phase==SelectDown){Click("unit",true,frame,renders,SelectUp);return;}
  if(Phase==SelectUp){Stopped=0;Click("unit",false,frame,renders,FindStation);return;}
  static const bool retry_ping=engine::development::Environment("EAW_FORK_SCOUT_ESCORT")=="1";
  const bool retry_pending=retry_ping&&!Second&&Phase==Watch&&Early<4&&frame>=Released+30&&ping_count==3;
  if(Phase==FindStation||retry_pending){
   const auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),local);
   const int count=list?Read<int>(list,0x30):0;
   if(!count){
    if(retry_pending){End(frame,"early_selection");return;}
    if(frame>Edge+24){
     std::fprintf(stderr,"Fork ping miss: frame=%u since=%u\n",frame,Edge);
     End(frame,"unselected");
    }
    return;
   }
   const auto* head=reinterpret_cast<const char*>(list)+8;
   const auto* node=Read<const void*>(head,8);
   unsigned selected=0;
   for(int i=0;i<count&&node&&node!=head;++i,node=Read<const void*>(node,8)){
    const auto* entry=Read<const void*>(node,0x18);
    for(unsigned j=0;j<4;++j)
     if(entry==static_cast<const char*>(j?fighters[j-1]:team)+0x18)selected|=1u<<j;
   }
   const auto actual=int(bool(selected&1))+int(bool(selected&2))+int(bool(selected&4))+int(bool(selected&8));
   if(!selected||count!=actual){End(frame,"other_selection");return;}
   if(!Selection){
    Selection=selected;
    std::fprintf(stderr,"Fork ping selected: frame=%u team=%u count=%d mask=%u\n",frame,Team,count,selected);
   }else if(Selection!=selected){End(frame,"changed_selection");return;}
  }
  if(Phase==FindStation){
   float point[]{Position[0],Position[1],0};
   if(!Pan(scene,client,updates,point,pixel))return;
   if(loaded&&!Second)return;
   Phase=Button;
  }
  if(Phase==Button){
   int count=0;
   const bool sole=Sole_Selection(registry,team,count);
   for(const auto& record:engine::ui::Named_Metadata()){
    auto* w=record.Binding;
    if(!w||std::strncmp(record.Name,"special_button_",15)||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w))||
       leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0)!=28)continue;
    for(int slot:{76,77}){
     auto* bounds=Slot<void*(*)(void*)>(w,slot)(w);
     float x=0,y=0;
     if(!bounds||!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
     float point[]{std::round(x*client.right),std::round(y*client.bottom)};
     void* hit=nullptr;
     leaf::Select_Mouse_Widget_XP(bar,point,&hit);
     if(hit!=w)continue;
     std::fprintf(stderr,"Fork ping button: frame=%u team=%u count=%d sole_team=%u ability=28 pixel=%.0f,%.0f\n",
          frame,Team,count,unsigned(sole),point[0],point[1]);
     Move(point[0],point[1],frame,renders,ButtonDown);ButtonPoint=Point;return;
    }
   }
   if(frame%60==0)std::fprintf(stderr,"Fork ping waiting: frame=%u selected=%d team=%u\n",frame,count,Team);
   return;
  }
  if(Phase==ButtonDown){Click("button",true,frame,renders,ButtonUp);return;}
  if(Phase==ButtonUp){Stopped=0;Click("button",false,frame,renders,Aim);return;}
  auto** grids=Read<engine::visibility::Grid**>(mode,0x198);
  auto* grid=grids?grids[local]:nullptr;
  const bool enabled=engine::visibility::Fog_Of_War_Enabled()!=0;
  const bool fog=grid&&grid->Codes&&grid->Flag50!=1&&enabled;
  if(fog==FogLost){
   std::fprintf(stderr,"Fork ping fog: frame=%u enabled=%u grid=%u codes=%u flag=%d\n",frame,
      unsigned(enabled),unsigned(grid!=nullptr),unsigned(grid&&grid->Codes),grid?int(grid->Flag50):-1);
   FogLost=!fog;
  }
  if(!fog&&Phase!=Watch){End(frame,"fog");return;}
  auto inside=[&](const float* p){
   return p[0]>grid->Left+5&&p[0]<grid->Right-5&&p[1]>grid->Bottom+5&&p[1]<grid->Top-5;
  };
  if(Phase==Aim){
   if(Read<int>(hud,0x948)==28&&Read<unsigned char>(hud,0x929)){
    float center[]{Position[0],Position[1],0};
    if(!inside(center)){
     std::fprintf(stderr,"Fork ping grid bounds: station=%.9g,%.9g left=%.9g right=%.9g bottom=%.9g top=%.9g\n",
         center[0],center[1],grid->Left,grid->Right,grid->Bottom,grid->Top);
     End(frame,"bounds");return;
    }
    if(!Pan(scene,client,updates,center,pixel))return;
   }
   std::fprintf(stderr,"Fork ping reticle: frame=%u ability=%d mode=%d count=%d object=%u area=%u\n",frame,
       Read<int>(hud,0x948),Read<int>(hud,0x94c),Read<int>(hud,0x940),
       unsigned(Read<unsigned char>(hud,0x928)),unsigned(Read<unsigned char>(hud,0x929)));
   if(Read<int>(hud,0x948)!=28||!Read<unsigned char>(hud,0x929)){End(frame,"reticle");return;}
   float center[]{Position[0],Position[1],0};
   float x=0,y=0;
   if(!leaf::Project_World_Point_BW(scene,center,&x,&y,nullptr)){End(frame,"projection");return;}
   float world[4]{};
   bool legal=false;
   for(float radius:{0.f,220.f,420.f,600.f,780.f,870.f}){
    for(int i=0;i<(radius?16:1);++i){
     const float angle=float(i)*0.3926990817f;
     float requested[]{center[0]+radius*std::cos(angle),center[1]+radius*std::sin(angle),0.f};
     if(!inside(requested)||!leaf::Project_World_Point_BW(scene,requested,&x,&y,nullptr))continue;
     pixel[0]=std::round(x*client.right);pixel[1]=std::round(y*client.bottom);
     if(pixel[0]<235||pixel[0]>client.right-30||pixel[1]<80||pixel[1]>client.bottom*.63f)continue;
     auto* picked=Attack_Mouse_Pick(hud,pixel);
     void* hit=nullptr;
     const auto cursor=Attack_Cursor(scene,hud,picked,pixel,&hit);
     leaf::Screen_To_Ground_TX(hud,world,pixel);
     const float distance=std::hypot(world[0]-center[0],world[1]-center[1]);
     std::fprintf(stderr,"Fork ping projection: frame=%u pixel=%.0f,%.0f widget=%u picked=%u cursor=%u range=%.9g ignore_grid=%u allow_object=%u world=%.9g,%.9g distance=%.9g\n",
        frame,pixel[0],pixel[1],unsigned(hit!=nullptr),picked?Read<unsigned>(picked,0x50):0x3fffffu,cursor,
        Read<float>(hud,0x950),unsigned(Read<unsigned char>(hud,0x958)),unsigned(Read<unsigned char>(hud,0x92b)),world[0],world[1],distance);
     // Command 23 is the accepted position cursor. Do not dispatch it directly.
     if(cursor!=23||hit||picked||!inside(world)||!(distance<900)||(world[0]==0&&world[1]==0))continue;
     legal=true;break;
    }
    if(legal)break;
   }
   if(!legal){End(frame,"no_position");return;}
   bool found=false;
   for(int axis:{0,1})for(float offset:{-1600.f,1600.f}){
    if(found)break;
    Outside[0]=center[0];Outside[1]=center[1];Outside[axis]+=offset;
    found=inside(Outside)&&std::hypot(world[0]-Outside[0],world[1]-Outside[1])>1250&&
          leaf::Grid_Point_Is_Clear_KL(grid,Outside);
   }
   if(!found){End(frame,"outside");return;}
   std::fprintf(stderr,"Fork ping aim: frame=%u target=%u owner=%d type=%s pos=%.9g,%.9g,%.9g outside=%.9g,%.9g world=%.9g,%.9g,%.9g pixel=%.0f,%.0f members=%u,%u,%u\n",
     frame,Station,Read<int>(station,0x58),Attack_Type_Name(station),Position[0],Position[1],Position[2],Outside[0],Outside[1],
     world[0],world[1],world[2],pixel[0],pixel[1],Members[0],Members[1],Members[2]);
   Move(pixel[0],pixel[1],frame,renders,PointDown);
   engine::graphics::Request_Development_Stage_Capture();
   return;
  }
  // 2 marks an unavailable query. Continue sampling independent timers.
  const unsigned hidden=fog?unsigned(leaf::Check_Mode_Grid_Points_PC(mode,local,station,0)):2u;
  const unsigned dark=fog?unsigned(leaf::Grid_Point_Is_Clear_KL(grid,Position)):2u;
  const unsigned control=fog?unsigned(leaf::Grid_Point_Is_Clear_KL(grid,Outside)):2u;
  unsigned present=0;
  for(unsigned i=0;i<ping_count;++i)if(get(ping_projectiles[i]))present|=1u<<i;
  std::fprintf(stderr,"Fork ping sample: frame=%u station=%u hidden=%u dark=%u outside=%u tracked=%u,%u,%u present=%u clocks=%d,%d,%d totals=%d,%d,%d rate=%d\n",
    frame,Station,unsigned(hidden),unsigned(dark),unsigned(control),ping_projectiles[0],ping_projectiles[1],ping_projectiles[2],present,
    clocks[0],clocks[1],clocks[2],totals[0],totals[1],totals[2],*engine::simulation::Synchronizer_Field<int,0x20>());
  if(Phase==PointDown||Phase==PointUp){
   float point[]{float(LOWORD(Point)),float(HIWORD(Point))};
   void* hit=nullptr;
   auto* picked=Attack_Mouse_Pick(hud,point);
   const auto cursor=Attack_Cursor(scene,hud,picked,point,&hit);
   std::fprintf(stderr,"Fork ping edge: frame=%u down=%u cursor=%u widget=%u picked=%u\n",
       frame,unsigned(Phase==PointDown),cursor,unsigned(hit!=nullptr),picked?Read<unsigned>(picked,0x50):0x3fffffu);
   if(Phase==PointDown&&(cursor!=23||hit||picked)){End(frame,"changed_cursor");return;}
  }
  if(Phase==PointDown){
   if(Read<int>(hud,0x948)!=28||!Read<unsigned char>(hud,0x929)){End(frame,"lost_reticle");return;}
   Click("position",true,frame,renders,PointUp);return;
  }
  if(Phase==PointUp){
   Click("position",false,frame,renders,Watch);Released=frame;return;
  }
  if(fog&&WasVisible!=(hidden==0)){
   WasVisible=!hidden;
   engine::graphics::Request_Development_Stage_Capture();
  }
  // Revisit the same HUD button without skipping the per-frame observation.
  // An ignored click must leave the command queue and both target modes alone.
  if(retry_pending&&(Read<unsigned char>(hud,0x928)||Read<unsigned char>(hud,0x929))){
   End(frame,"early_targeting");return;
  }
  if(retry_pending&&renders>Render+2&&GetTickCount()-Tick>=100&&
     (Early!=3||frame>=Edge+10)){
   float retry[]{float(LOWORD(ButtonPoint)),float(HIWORD(ButtonPoint))};
   void* hit=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,retry,&hit);
   bool button=false;
   for(const auto& record:engine::ui::Named_Metadata()){
    if(hit&&record.Binding==hit&&!std::strncmp(record.Name,"special_button_",15)&&
       !leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(hit))&&
       leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hit),0)==28){button=true;break;}
   }
   if(!button||clocks[0]<=0||clocks[1]!=clocks[0]||clocks[2]!=clocks[0]){End(frame,"early_context");return;}
   auto targeting=[&](){return bool(Read<unsigned char>(hud,0x928)||Read<unsigned char>(hud,0x929));};
   auto* queue=events::Outgoing_Field<events::Event_Queue>();
   if(!queue){End(frame,"early_queue");return;}
   const auto before=queue->Count;
   if(!Early)Move(retry[0],retry[1],frame,renders,Watch);
   else if(Early<3){
    Held=Early==1;
    SendMessageA(Current().Window,Held?WM_LBUTTONDOWN:WM_LBUTTONUP,Held?MK_LBUTTON:0,ButtonPoint);
    Edge=frame;Render=renders;Tick=GetTickCount();
   }
   const auto delta=queue->Count-before;
   const bool active=targeting();
   const char* names[]{"hover","down","up","observed"};
   std::fprintf(stderr,"Fork ping retry: frame=%u stage=%s team=%u mask=%u ability=28 pixel=%u,%u remaining=%d delta=%d targeting=%u\n",
       frame,names[Early],Team,Selection,unsigned(LOWORD(ButtonPoint)),unsigned(HIWORD(ButtonPoint)),clocks[0],int(delta),unsigned(active));
   if(delta||active){End(frame,"early_accepted");return;}
   if(++Early==4)engine::graphics::Request_Development_Stage_Capture();
  }
  if(!ping_count&&frame>Released+90){End(frame,"no_spawn");return;}
  const auto rate=*engine::simulation::Synchronizer_Field<int,0x20>();
  if(rate<=0||rate>120){End(frame,"rate");return;}
  static const bool save=engine::development::Environment("EAW_FORK_SCOUT_SLOT")=="save";
  if(save&&!Second&&ping_save_team==0x3fffff&&Early==4&&ping_count==3&&frame>=Released+9u*unsigned(rate)&&
     fog&&hidden==1&&dark==1&&control==1&&clocks[0]>0&&clocks[1]==clocks[0]&&clocks[2]==clocks[0]){
   ping_save_team=Team;
   std::fprintf(stderr,"Fork scout save request: frame=%u team=%u source=%u left=%d\n",frame,Team,source,clocks[0]);
  }
  if(Second){
   if(frame>=Released+8u*unsigned(rate))End(frame,"observed");
   return;
  }
  if(frame<Released+30u*unsigned(rate)+5u)return;
  if(retry_ping&&Early!=4){End(frame,"missing_retry");return;}
  if(!repeat){End(frame,"observed");return;}
  if(!fog||hidden!=1||dark!=1||control!=1){End(frame,"recast_visibility");return;}
  if(ping_count!=3||present||clocks[0]||clocks[1]||clocks[2]){End(frame,"recast_clock");return;}
  std::fprintf(stderr,"Fork ping recast: frame=%u team=%u station=%u\n",frame,Team,Station);
  // Reset only the diagnostic tracking. Recheck the existing selection and
  // obtain the native ability button, area cursor and empty point again.
  ping_projectiles.fill(0);ping_count=0;
  Second=true;Selection=0;Stopped=0;Edge=frame;Phase=FindStation;
 }
};
}

namespace {
// Only a private Defend run registers these two tactical IDs. The scheduler
// chooses an independent phase for each hull when its behavior is attached.
struct Defend_Cycle {
 unsigned Sources[2]{},Ids[2]{},Ticks[2]{},Phase=0,Last=0,Render=0,Edge=0,Active=0,Expired=0;
 int Previous=-1;
 DWORD Time=0;
 LPARAM Point=0;
 unsigned Saved=0,Recast=0;
 unsigned PickStart=0,PickLast=0;
 float PickX=0,PickY=0;
 LPARAM PickPoint=0;
 int Limits[2]{-1,-1};
 bool Registered=false,Done=false;
 int Index(const void* object) const noexcept {
  if(Registered&&!Done&&object)for(int i=0;i<2;++i)
   if(Read<unsigned>(object,0x50)==Ids[i]&&Read<unsigned>(object,0x54)==Sources[i])return i;
  return -1;
 }
} defend_cycle;

struct Defend_Button {
 void* Widget=nullptr;
 const char* Name=nullptr;
 int SlotIndex=0;
 LPARAM Pixel=0;
};
static Defend_Button Pick_Ability_Button(int ability){
 auto* bar=engine::ui::Peek_Command_Bar();
 for(const auto& entry:engine::ui::Named_Metadata()){
  auto* widget=entry.Binding;
  if(!widget||std::strncmp(entry.Name,"special_button_",15)||
     leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))||
     leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)!=ability)continue;
  for(int slot:{76,77}){
   auto* bounds=Slot<void*(*)(void*)>(widget,slot)(widget);
   float x=0,y=0;
   if(!bounds||!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
   float pixel[]{std::round(x*1280),std::round(y*720)};
   if(!(pixel[0]>=0&&pixel[0]<1280&&pixel[1]>=0&&pixel[1]<720))continue;
   void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   if(hit!=widget)continue;
   return {widget,entry.Name,slot,MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]))};
  }
 }
 return {};
}

static Defend_Button Pick_Defend_Button(){return Pick_Ability_Button(1);}

// Use the same local selection event as a two-ship box, followed by a
// radar right click. Never select the escorts or set the ships' orders.
struct Defend_Contact {
 enum Step {Group,Check,Aim,Press,ReleaseButton,Verify,Hover,Down,Up,Travel,
            ControlSelect,ControlHover,ControlDown,ControlUp,ControlTravel,Stopping,Settling,Moving} Phase=Group;
 void* Button=nullptr;
 LPARAM Pixel=0;
 bool Toggled=false,FollowUp=false,TraceTurn=false;
 unsigned IdleSince=0,SplitStop=0;
 float Rest[2]{};
 static bool Idle_Control(){
  static const bool enabled=engine::development::Background()&&
      engine::development::Environment("EAW_FORK_ARENA_READER")=="1"&&
      engine::development::Environment("EAW_FORK_ARENA_IDLE")=="1";
  return enabled;
 }
 unsigned Recovery_Frames() const {
  // Six normal shield periods for the stationary FoC comparison. Incoming
  // fire can resume several periods after expiry. Never wait on a gain.
  return TraceTurn&&Idle_Control()?540u:310u;
 }
 unsigned LastGain[2]{};
 bool Baseline[2]{};
 unsigned Sent=0,Gains[2]{},Hit[2]{};
 float Start[2][2]{},Goal[2]{},ControlStart[2]{},ControlGoal[2]{};
 DWORD Tick=0;
 static bool Enabled(){
  static const bool enabled=engine::development::Background()&&
   engine::development::Environment("EAW_FORK_DEFEND_CONTACT")=="1";
  return enabled;
 }
 // Check the same per-ship query as the command bar. A right click
 // toggles the whole group, so refuse a mixed starting state.
 void Manual(void* const* ships,unsigned frame){
  const auto& s=defend_cycle;
  const bool a=leaf::Is_Ability_Available_VR(ships[0],1);
  const bool b=leaf::Is_Ability_Available_VR(ships[1],1);
  if(Phase==Check){
   std::fprintf(stderr,"Fork contact autofire: frame=%u actor=%u control=%u flags=%u,%u\n",
                frame,s.Ids[0],s.Ids[1],unsigned(a),unsigned(b));
   if(a!=b)throw std::runtime_error("Mixed Defend autofire group");
   Phase=a?Aim:Verify;
  }
  if(Phase==Verify){
   if(a||b){
    if(frame>Sent+45)throw std::runtime_error("Defend autofire stayed on");
    return;
   }
   std::fprintf(stderr,"Fork contact manual: frame=%u actor=%u control=%u flags=0,0\n",frame,s.Ids[0],s.Ids[1]);
   Phase=Hover;
   return;
  }
  auto* bar=engine::ui::Peek_Command_Bar();
  if(Phase==Aim){
   if(frame>Sent+120)throw std::runtime_error("Missing Defend pair HUD button");
   if(!a||!b)throw std::runtime_error("Defend autofire changed before right click");
   const auto button=Pick_Defend_Button();
   if(!button.Widget)return;
   Button=button.Widget;Pixel=button.Pixel;
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,Pixel);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(Pixel));
   std::fprintf(stderr,"Fork contact toggle: frame=%u name=%s id=1 x=%u y=%u selected=2\n",
                frame,button.Name,unsigned(LOWORD(Pixel)),unsigned(HIWORD(Pixel)));
   Tick=GetTickCount();Phase=Press;return;
  }
  if(GetTickCount()-Tick<80)return;
  float pixel[]{float(LOWORD(Pixel)),float(HIWORD(Pixel))};
  void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(hit!=Button||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hit),0)!=1)
   throw std::runtime_error("Defend autofire button changed");
  const bool press=Phase==Press;
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  SendMessageA(Current().Window,press?WM_RBUTTONDOWN:WM_RBUTTONUP,press?MK_RBUTTON:0,Pixel);
  const int added=queue->Count-before;
  std::fprintf(stderr,"Fork contact right: frame=%u down=%u added=%d\n",frame,unsigned(press),added);
  if(added){
   if(added!=1||Toggled||!queue->Last||queue->Last->Type!=SetAbilityAutofireEventClass::kEventType)
    throw std::runtime_error("Unexpected Defend toggle event");
   auto* toggle=static_cast<SetAbilityAutofireEventClass*>(queue->Last);
   const auto& ids=toggle->Object_IDs;
   if(toggle->Ability_ID!=1||toggle->Enable_Flag||toggle->Id_Count!=2||ids.ActiveCount!=2||!ids.Vector||
      !((unsigned(ids.Vector[0])==s.Ids[0]&&unsigned(ids.Vector[1])==s.Ids[1])||
        (unsigned(ids.Vector[1])==s.Ids[0]&&unsigned(ids.Vector[0])==s.Ids[1])))
    throw std::runtime_error("Wrong Defend toggle recipients or flag");
   std::fprintf(stderr,"Fork contact event: frame=%u type=58 id=1 enabled=0 recipients=%d,%d\n",frame,ids.Vector[0],ids.Vector[1]);
   Toggled=true;
  }
  if(!press&&!Toggled)throw std::runtime_error("No Defend autofire order");
  Tick=GetTickCount();Sent=frame;Phase=press?ReleaseButton:Verify;
  return;
 }
 // After the group advances, give just the control a second radar order.
 // Keep its selection until the hull has actually moved toward the new point.
 bool Advance_Control(void* registry,void* ship,unsigned frame,LPARAM point,LPARAM follow,unsigned delay){
  const auto& s=defend_cycle;
  const unsigned id=s.Ids[1];
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  if(Phase==ControlSelect){
   if(Modifiers())return false;
   auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
   select->PlayerID=0;select->Field_244=1;select->Entries_48[0]=id;
   if(!leaf::Add_Outgoing_Event_SL(queue,select)||queue->Count!=before+1||queue->Last!=select)
    throw std::runtime_error("Defend control selection was rejected");
   std::fprintf(stderr,"Fork control select: frame=%u id=%u source=%u type=5 player=0\n",frame,id,s.Sources[1]);
   Sent=frame;Phase=ControlHover;return false;
  }
  // Give the actor time to draw fire while the control finishes the close route.
  // Keep the same selection and issue the follow-up through the radar as well.
  if(FollowUp){
   if(Phase==ControlHover&&frame<Sent+delay)return false;
   point=follow;
  }
  if(frame<Sent+4)return false;
  int count=0;
  if(!Sole_Selection(registry,ship,count)||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(ship))){
   if(Phase==ControlHover&&frame<=Sent+45)return false;
   throw std::runtime_error("Defend control is not the sole selection");
  }
  const auto* pos=reinterpret_cast<const float*>(static_cast<char*>(ship)+0x78);
  // Keep the control selected until its ordinary Stop command has taken effect.
  if(Phase==Stopping){
   // On the private FoC reader the last 1200 units of the station leg
   // carry the control away from the actor and past the patrols.
   constexpr float station_stop_distance=1600.f;
   // Only the private EaW split reader. Some battles concentrate fire on
   // the control during the approach, others only near the destination.
   // Sample damage once. Never use the recovery result to decide when to stop.
   static const bool split_reader=Idle_Control()&&
      engine::development::Environment("EAW_FORK_ARENA_CONTROL")=="eaw";
   if(split_reader&&!SplitStop){
    if(frame<3150u)return false;
    if(frame!=3150u)throw std::runtime_error("Missed split control observation");
    SplitStop=Hit[1]>=2?3150u:3730u;
    std::fprintf(stderr,"Fork idle approach: frame=%u id=%u hits=%u stop=%u\n",frame,s.Ids[1],Hit[1],SplitStop);
   }
   const bool approaching=TraceTurn?Distance2(pos,ControlGoal)>station_stop_distance*station_stop_distance:
                         frame<(split_reader?SplitStop:3730u);
   if(approaching||Modifiers())return false;
   auto* settings=player_profile::Field<void>(&PlayerProfileClass::KeySettings);
   unsigned key=1;
   for(;key<256;++key)if(leaf::Find_Key_Binding_BZ(settings,key)==0x10)break;
   if(key==256||!leaf::GameObjectClass_Has_Active_Orders_OI(ship))
    throw std::runtime_error("Defend Stop needs a binding and moving control");
   SendMessageA(Current().Window,WM_KEYDOWN,key,1);
   SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);
   auto* event=queue->Last;
   if(queue->Count!=before+1||!event||event->Type!=StopMovementEventClass::kEventType||
      event->PlayerID!=0||!event->Unknown_Slot_7())
    throw std::runtime_error("Defend Stop did not queue a scheduled local command");
   std::fprintf(stderr,"Fork idle stop: frame=%u id=%u selected=1 ordered=1 key=%u type=%d player=0\n",
                frame,id,key,event->Type);
   Phase=Settling;Sent=frame;return false;
  }
  if(Phase==Settling){
   if(frame>Sent+600)throw std::runtime_error("Defend control did not settle");
   if(leaf::GameObjectClass_Has_Active_Orders_OI(ship)){IdleSince=0;return false;}
   if(!IdleSince||Distance2(pos,Rest)>1.f){
    IdleSince=frame;Rest[0]=pos[0];Rest[1]=pos[1];return false;
   }
   if(frame<IdleSince+6)return false;
   std::fprintf(stderr,"Fork idle settled: frame=%u id=%u since=%u\n",frame,id,IdleSince);
   // Only a pair of new, funded baseline ticks can qualify a stationary twin.
   Baseline[1]=false;LastGain[1]=0;
   Phase=Moving;return true;
  }
  if(Phase==ControlTravel){
   const bool ordered=leaf::GameObjectClass_Has_Active_Orders_OI(ship);
   // A reversing cruiser can travel away from its second goal while turning.
   // Only this reader traces a longer follow-up. The order and distance gates stay fixed.
   const bool turning=FollowUp&&TraceTurn;
   const unsigned elapsed=frame-Sent;
   if(elapsed>(turning?1200u:600u))throw std::runtime_error("Defend control missed its separate radar order");
   const float moved2=Distance2(pos,ControlStart);
   const float remaining=std::sqrt(Distance2(pos,ControlGoal));
   const bool advanced=ordered&&moved2>=75.f*75.f&&remaining+50.f<std::sqrt(Distance2(ControlStart,ControlGoal));
   if(turning&&(elapsed%60==0||advanced))
    std::fprintf(stderr,"Fork turn progress: frame=%u id=%u issued=%u x=%.6f y=%.6f ordered=%u moved=%.6f remaining=%.6f\n",
                 frame,id,Sent,pos[0],pos[1],unsigned(ordered),std::sqrt(moved2),remaining);
   if(!advanced)return false;
   std::fprintf(stderr,"Fork control moving: frame=%u id=%u x=%.3f y=%.3f ordered=1\n",frame,id,pos[0],pos[1]);
   if(follow&&!FollowUp){FollowUp=true;Phase=ControlHover;return false;}
   if(Idle_Control()){Phase=Stopping;return false;}
   Phase=Moving;return true;
  }
  if(Modifiers())return false;
  if(Phase==ControlHover){
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
   std::fprintf(stderr,"Fork control hover: frame=%u id=%u x=%u y=%u selected=1\n",
                frame,id,unsigned(LOWORD(point)),unsigned(HIWORD(point)));
   Tick=GetTickCount();Phase=ControlDown;return false;
  }
  if(GetTickCount()-Tick<80)return false;
  if(Phase==ControlDown){
   SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);
   std::fprintf(stderr,"Fork control down: frame=%u id=%u x=%u y=%u selected=1\n",
                frame,id,unsigned(LOWORD(point)),unsigned(HIWORD(point)));
   Tick=GetTickCount();Phase=ControlUp;return false;
  }
  ControlStart[0]=pos[0];ControlStart[1]=pos[1];
  SendMessageA(Current().Window,WM_RBUTTONUP,0,point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=0)
   throw std::runtime_error("Defend control radar click did not issue a local move");
  auto* order=static_cast<MoveToPositionEventClass*>(event);
  ControlGoal[0]=order->PosX;ControlGoal[1]=order->PosY;
  std::fprintf(stderr,"Fork control up: frame=%u id=%u x=%u y=%u selected=1 type=1 player=0 start=%.3f,%.3f target=%.3f,%.3f\n",
               frame,id,unsigned(LOWORD(point)),unsigned(HIWORD(point)),ControlStart[0],ControlStart[1],ControlGoal[0],ControlGoal[1]);
  engine::graphics::Request_Development_Stage_Capture();
  Sent=frame;Phase=ControlTravel;return false;
 }
 bool Advance(void* registry,unsigned frame){
  const auto& s=defend_cycle;
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  // On the restored Shola map, stop short of the original target so
  // the cruisers have less distance to travel under concentrated fire.
  static const bool near_contact=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_DEFEND_LOAD")=="1"&&
    engine::development::Environment("EAW_FORK_DEFEND_NEAR")=="1";
  static const bool midpoint=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_ARENA_READER")=="1"&&
    engine::development::Environment("EAW_FORK_ARENA_MIDPOINT")=="1";
  static const auto split=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_ARENA_READER")=="1"?
    engine::development::Environment("EAW_FORK_ARENA_CONTROL"):std::string{};
  // The FoC midpoint crosses asteroid fields south of the defending fleet.
  // Keep group and control radar clicks together. The group destination
  // includes a formation offset and is not the actor's final position.
  struct Route { const char* Name; LPARAM Group, Control, Follow=0; bool TraceTurn=false; unsigned Delay=2400; };
  static const Route routes[]={
   {"approach",MAKELPARAM(108,635),MAKELPARAM(97,640)},
   {"inward",  MAKELPARAM(95,630), MAKELPARAM(97,640)},
   {"close",   MAKELPARAM(91,624), MAKELPARAM(97,640)},
   {"flank",   MAKELPARAM(91,624), MAKELPARAM(82,632)},
   {"cross",   MAKELPARAM(78,626), MAKELPARAM(98,631)},
   {"stagger", MAKELPARAM(91,624), MAKELPARAM(97,640), MAKELPARAM(82,632)},
   {"turn",    MAKELPARAM(91,624), MAKELPARAM(97,640), MAKELPARAM(82,632), true},
   {"station", MAKELPARAM(91,624), MAKELPARAM(97,640), MAKELPARAM(75,611), true},
   {"early-station", MAKELPARAM(91,624), MAKELPARAM(97,640), MAKELPARAM(75,611), true, 1800},
   // Approach the east side of Dantooine's station through the patrols.
   {"station-east", MAKELPARAM(91,624), MAKELPARAM(97,640), MAKELPARAM(83,587), true, 1800},
   // Close beside the actor in the previous patrols' firing lane.
   {"patrol-line", MAKELPARAM(91,624), MAKELPARAM(97,640), MAKELPARAM(88,603), true, 1800}
  };
  const Route* route=nullptr;
  for(const auto& candidate:routes)if(split==candidate.Name){route=&candidate;break;}
  TraceTurn=route&&route->TraceTurn;
  const LPARAM point=route?route->Group:
                     midpoint?MAKELPARAM(132,657):near_contact?MAKELPARAM(127,652):MAKELPARAM(138,663);
  void* ships[2]{};
  bool moved=true;
  for(int i=0;i<2;++i){
   auto* ship=collision::Find_Object_By_Id(registry,s.Ids[i]);
   ships[i]=ship;
   const auto* pos=reinterpret_cast<const float*>(static_cast<char*>(ship)+0x78);
   if(Phase==Group){Start[i][0]=pos[0];Start[i][1]=pos[1];}
   const bool ordered=leaf::GameObjectClass_Has_Active_Orders_OI(ship);
   const float distance=std::sqrt(Distance2(pos,Start[i]));
   const float remaining=std::sqrt(Distance2(pos,i==1&&Phase>=ControlTravel&&!split.empty()?ControlGoal:Goal));
   if(i==1&&Idle_Control()&&Phase>=Settling)
    std::fprintf(stderr,"Fork idle sample: frame=%u id=%u ordered=%u x=%.9g y=%.9g\n",
                 frame,s.Ids[i],unsigned(ordered),pos[0],pos[1]);
   if(Phase==Group||frame%150==0)
    std::fprintf(stderr,"Fork contact position: frame=%u id=%u source=%u x=%.3f y=%.3f ordered=%u moved=%.3f remaining=%.3f hits=%u gains=%u\n",
                 frame,s.Ids[i],s.Sources[i],pos[0],pos[1],unsigned(ordered),distance,remaining,Hit[i],Gains[i]);
   moved&=ordered&&distance>=75.f&&remaining+50.f<std::sqrt(Distance2(Start[i],Goal));
  }
  // Observe the patrols independently of HUD selection and order issuance.
  // Link actual shield losses through the separate projectile impact log.
  if(TraceTurn&&Idle_Control()&&frame%30==0){
   unsigned patrols=0;
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!unit||Read<int>(unit,0x58)!=1||(Read<unsigned char>(unit,0x3a0)&2)||
       std::strcmp(Attack_Type_Name(unit),"TARTAN_PATROL_CRUISER"))continue;
    ++patrols;
    std::fprintf(stderr,"Fork patrol sample: frame=%u id=%u source=%u x=%.9g y=%.9g\n",
                 frame,Read<unsigned>(unit,0x50),Read<unsigned>(unit,0x54),Read<float>(unit,0x78),Read<float>(unit,0x7c));
   }
   std::fprintf(stderr,"Fork patrol count: frame=%u ships=%u\n",frame,patrols);
  }
  if(Phase==Moving)return true;
  if(Phase>=ControlSelect){
   const LPARAM point2=route?route->Control:
                       split=="eaw"?MAKELPARAM(135,648):MAKELPARAM(129,667);
   return Advance_Control(registry,ships[1],frame,point2,route?route->Follow:0,route?route->Delay:0);
  }
  if(Phase==Travel){
   if(!moved){
    if(frame>Sent+600)throw std::runtime_error("Defend pair did not advance toward the radar order");
    return false;
   }
   for(int i=0;i<2;++i){
    auto* p=ships[i];
    std::fprintf(stderr,"Fork contact moving: frame=%u id=%u x=%.3f y=%.3f ordered=1\n",frame,s.Ids[i],Read<float>(p,0x78),Read<float>(p,0x7c));
   }
   if(!split.empty()){
    if(!route&&(!midpoint||(split!="eaw"&&split!="foc")))throw std::runtime_error("Unknown Defend control route");
    Phase=ControlSelect;return false;
   }
   Phase=Moving;return true;
  }
  if(Modifiers())return false;
  if(Phase==Group){
   auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
   select->PlayerID=0;select->Field_244=2;
   select->Entries_48[0]=s.Ids[0];select->Entries_48[1]=s.Ids[1];
   if(!leaf::Add_Outgoing_Event_SL(queue,select)||queue->Count!=before+1||queue->Last!=select)
    throw std::runtime_error("Defend pair selection was rejected");
   std::fprintf(stderr,"Fork contact select: frame=%u actor=%u control=%u type=5 player=0\n",frame,s.Ids[0],s.Ids[1]);
   Sent=frame;Phase=Check;return false;
  }
  if(frame<Sent+4)return false;
  auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),0);
  if(!list||Read<int>(list,0x30)!=2)throw std::runtime_error("Expected two selected Defend recipients");
  const auto* head=reinterpret_cast<const char*>(list)+8;
  auto* node=Read<const void*>(head,8);
  unsigned mask=0;
  for(int i=0;i<2;++i){
   if(!node||node==head||!Read<char*>(node,0x18))throw std::runtime_error("Truncated Defend selection");
   auto* unit=Read<char*>(node,0x18)-0x18;
   mask|=unit==ships[0]?1:unit==ships[1]?2:0;
   node=Read<const void*>(node,8);
  }
  if(mask!=3||node!=head)throw std::runtime_error("Defend selection contains different recipients");
  if(Phase>=Check&&Phase<=Verify){Manual(ships,frame);return false;}
  if(Phase==Hover){
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
   std::fprintf(stderr,"Fork contact hover: frame=%u x=%u y=%u selected=2\n",frame,unsigned(LOWORD(point)),unsigned(HIWORD(point)));
   Tick=GetTickCount();Phase=Down;return false;
  }
  if(GetTickCount()-Tick<80)return false;
  if(Phase==Down){
   SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,point);
   std::fprintf(stderr,"Fork contact down: frame=%u x=%u y=%u selected=2\n",frame,unsigned(LOWORD(point)),unsigned(HIWORD(point)));
   Tick=GetTickCount();Phase=Up;return false;
  }
  SendMessageA(Current().Window,WM_RBUTTONUP,0,point);
  auto* event=queue->Last;
  if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=0)
   throw std::runtime_error("Defend radar click did not issue a local move");
  auto* order=static_cast<MoveToPositionEventClass*>(event);
  Goal[0]=order->PosX;Goal[1]=order->PosY;
  std::fprintf(stderr,"Fork contact up: frame=%u x=%u y=%u selected=2 type=1 player=0 target=%.3f,%.3f\n",
               frame,unsigned(LOWORD(point)),unsigned(HIWORD(point)),Goal[0],Goal[1]);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  Phase=Travel;Sent=frame;return false;
 }
 bool Ready(void* registry,unsigned frame,bool report=false) const {
  float amount[2]{};
  for(int i=0;i<2;++i){
   auto* unit=collision::Find_Object_By_Id(registry,defend_cycle.Ids[i]);
   auto* combat=Read<void*>(unit,0xf0);
   amount[i]=Read<float>(combat,0xfc);
   // The selected ship needs room for two normal 50-point increments.
   // Waiting for the control to lose as much can exhaust the leading ship.
   if(!Hit[i]||!Baseline[i]||defend_cycle.Limits[i]!=0||Read<int>(combat,0x100)!=-1||
      !(amount[i]>0.f&&amount[i]<2000.f)||(i==0&&amount[i]>1900.f))return false;
  }
  if(report)std::fprintf(stderr,"Fork contact ready: frame=%u actor=%.6f control=%.6f hits=%u,%u gains=%u,%u\n",
               frame,amount[0],amount[1],Hit[0],Hit[1],Gains[0],Gains[1]);
  return true;
 }
} defend_contact;
}

static void Observe_Defend_Hit(const void* target) noexcept {
 const int index=defend_cycle.Index(target);
 if(index>=0)++defend_contact.Hit[index];
}

bool Tracking_Defend_Cruiser(const void* object) noexcept {
 return defend_cycle.Index(object)>=0;
}

void Observe_Defend_Refresh(const void* object,const void* shield,float rate,float factor,int eligible,int total,
                            float maximum,float requested,float before,float after,float energy) noexcept {
 auto& s=defend_cycle;
 const int index=s.Index(object);
 if(index<0)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 const auto* combat=Read<const void*>(object,0xf0);
 if(!mode||!combat||!shield||Read<const void*>(shield,0x28)!=object)return;
 ++s.Ticks[index];
 if(after>before){
  const auto frame=Read<unsigned>(mode,0x10);
  auto& contact=defend_contact;
  if(contact.Gains[index]&&frame-contact.LastGain[index]==90)contact.Baseline[index]=true;
  contact.LastGain[index]=frame;
  ++contact.Gains[index];
 }
 std::fprintf(stderr,"Fork cycle refresh: frame=%u id=%u ordinal=%u next=%d period=%d rate=%.9g factor=%.9g eligible=%d total=%d max=%.9g requested=%.9g before=%.9g after=%.9g energy=%.9g left=%.9g storm=%d\n",
              Read<unsigned>(mode,0x10),s.Ids[index],s.Ticks[index],Read<int>(shield,0x30),Read<int>(shield,0x34),
              rate,factor,eligible,total,maximum,requested,before,after,energy,Read<float>(combat,0xf8),Read<int>(combat,0x100));
}

// Private Barrage evidence only. Keep this census independent of the
// trooper picker. A team can be protected even when its members are alive.
static void Trace_Barrage_Infantry(void* registry,unsigned frame,unsigned actor,const char* phase){
 unsigned count=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||!(Read<float>(unit,0x5c)>0))continue;
  const auto* name=Attack_Type_Name(unit);
  if(std::strcmp(name,"SQUAD_PLEX_SOLDIER")&&std::strcmp(name,"SQUAD_REBEL_TROOPER"))continue;
  auto* type=Read<void*>(unit,0x298);
  auto* parent=Read<void*>(unit,0x2b0);
  std::fprintf(stderr,"Arena Barrage infantry: frame=%u actor=%u phase=%s id=%u kind=%s owner=%d parent=%u hp=%.9g xy=%.9g,%.9g immune=%u type_immune=%u\n",
   frame,actor,phase,Read<unsigned>(unit,0x50),name,Read<int>(unit,0x58),parent?Read<unsigned>(parent,0x50):0x3fffffu,
   Read<float>(unit,0x5c),Read<float>(unit,0x78),Read<float>(unit,0x7c),
   unsigned(Read<unsigned char>(unit,0x3a7)),unsigned(Read<unsigned char>(type,0xa3)));
  ++count;
 }
 std::fprintf(stderr,"Arena Barrage roster: frame=%u actor=%u phase=%s count=%u\n",frame,actor,phase,count);
}

// Private land diagnostic. Observe native selection, position orders, reticle,
// target pack and clock. The first cast is the writer's only ability command.
// Observe immediately after restoration, before the first tactical update.
// A missing or deleted actor is evidence. Never reassign its role to a peer.
bool Observe_Barrage_Restart(void* mode,bool loading){
 auto& state=barrage_restart;
 const unsigned frame=Read<unsigned>(mode,0x10);
 auto* registry=Read<void*>(mode,0x18);
 auto lookup=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto deleted=[](const void* u){return unsigned((Read<unsigned char>(u,0x3a0)&2)!=0);};
 if(loading){
  if(state.Running)throw std::runtime_error("Repeated Barrage load");
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||deleted(u)||Read<int>(u,0x58)!=1||std::strcmp(Attack_Type_Name(u),"AT_ST_WALKER"))continue;
   auto* pack=Read<void*>(u,0x178);
   if(!pack||Read<unsigned>(pack,8)==0x3fffff)continue;
   if(state.Actor!=0x3fffff)throw std::runtime_error("Ambiguous restored Barrage actor");
   state.Actor=Read<unsigned>(u,0x50);
   state.Target=Read<unsigned>(pack,8);
  }
  if(state.Actor==0x3fffff)throw std::runtime_error("No restored Barrage actor");
  state.Start=frame;
  state.Running=true;
  Trace_Barrage_Aim("load",mode,lookup(state.Actor),state.Actor);
  std::fprintf(stderr,"Arena Barrage restart: frame=%u actor=%u target=%u\n",frame,state.Actor,state.Target);
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||deleted(u)||!Barrage_Trace(u))continue;
   auto* data=Read<void*>(u,0xe8);
   if(!data)throw std::runtime_error("Missing restored projectile data");
   auto* target=Read<void*>(data,8);
   std::fprintf(stderr,"Arena Barrage restored shot: frame=%u id=%u shooter=%u owner=%d target=%u launched=%u pos=%.9g,%.9g,%.9g\n",
     frame,Read<unsigned>(u,0x50),Read<unsigned>(data,0x58),Read<int>(u,0x58),
     target&&target==lookup(state.Target)?state.Target:0x3fffffu,Read<unsigned>(data,0x8c),
     Read<float>(u,0x78),Read<float>(u,0x7c),Read<float>(u,0x80));
  }
 }else if(!state.Running||frame<state.Last)throw std::runtime_error("Invalid Barrage reader frame");
 const auto complete=[&](){return frame-state.Start>=1800||(state.Lost&&frame-state.Lost>=30);};
 if(!loading&&frame==state.Last)return complete();
 state.Last=frame;
 auto* actor=lookup(state.Actor);
 auto* dummy=lookup(state.Target);
 const unsigned present=actor!=nullptr;
 const unsigned removed=actor?deleted(actor):0;
 const float hp=actor?Read<float>(actor,0x5c):0.f;
 const bool alive=present&&!removed&&hp>0;
 if(!alive&&!state.Lost)state.Lost=frame;
 if(alive&&state.Lost)throw std::runtime_error("Restored Barrage actor reappeared");
 unsigned bound=0x3fffff,flag=0,active=0;
 int remaining=-1,total=-1,direction=-1,counter=-1;
 if(alive){
  if(std::strcmp(Attack_Type_Name(actor),"AT_ST_WALKER")||Read<int>(actor,0x58)!=1)
   throw std::runtime_error("Restored Barrage actor identity changed");
  auto* pack=Read<void*>(actor,0x178);
  auto* behavior=Slot<void*(*)(void*,int)>(actor,2)(actor,0x1d);
  if(!pack||!behavior)throw std::runtime_error("Missing restored Barrage state");
  bound=Read<unsigned>(pack,8);
  flag=Read<unsigned char>(pack,0xc);
  counter=Read<int>(behavior,0x3c);
  active=leaf::Is_Unit_Ability_Enabled_VU(actor,5,1)!=0;
  const Land_Timer clock(actor,5);
  remaining=clock.Remaining;total=clock.Total;direction=clock.Direction;
 }
 const bool target_live=dummy&&!deleted(dummy);
 if(target_live&&(std::strcmp(Attack_Type_Name(dummy),"DUMMY_BARRAGE_TARGET")||Read<int>(dummy,0x58)!=0))
  throw std::runtime_error("Restored Barrage target identity changed");
 std::fprintf(stderr,"Arena Barrage resumed: frame=%u actor=%u present=%u deleted=%u hp=%.9g target=%u dummy=%u flag=%u counter=%d active=%u remaining=%d total=%d direction=%d\n",
  frame,state.Actor,present,removed,hp,bound,unsigned(target_live),flag,counter,active,remaining,total,direction);
 if(loading||complete()||(frame-state.Start)%60==0)
  Trace_Barrage_Infantry(registry,frame,state.Actor,"passive");
 if(loading||complete()||!alive)std::fflush(stderr);
 return complete();
}

struct Barrage_Trace_Scope {
 Barrage_Move_Trace* previous=barrage_move_trace;
 explicit Barrage_Trace_Scope(Barrage_Move_Trace& trace){barrage_move_trace=&trace;}
 ~Barrage_Trace_Scope(){barrage_move_trace=previous;}
};

static void Log_Barrage_Cursor(const Barrage_Move_Trace& trace,unsigned frame,unsigned actor,const char* phase){
 std::fprintf(stderr,"Arena Barrage decision: frame=%u actor=%u phase=%s command=%.9g,%.9g mouse=%d,%d cache=%d,%d observed=%d world=%.9g,%.9g,%.9g direct=%p reticle=%p object=%p path=%s query=%d grid=%d flags=%u required=%u matched=%d cursor=%d\n",
  frame,actor,phase,trace.command[0],trace.command[1],trace.mouse_x,trace.mouse_y,
  trace.cache_x,trace.cache_y,trace.observed,trace.world[0],trace.world[1],trace.world[2],trace.direct,trace.reticle,trace.object,
  trace.path,trace.query,trace.index,trace.flags,trace.required,trace.matched,trace.cursor);
}

// One more observed interval of separation would put the target outside
// the fixture's gap limit. Reacquire only while the button is still up.
static constexpr bool Barrage_Gap_Drifting(float hover,float press){
 return press>hover && press+(press-hover)>35.f;
}
static_assert(Barrage_Gap_Drifting(30.059f,33.119f));
static_assert(!Barrage_Gap_Drifting(33.773f,33.773f));
static_assert(!Barrage_Gap_Drifting(31.f,33.f));

// This private recast measures damage to one infantry subject. A living
// squad member can be protected inside a bunker. Use the two flags checked
// by Take_Damage_ZT, without inferring immunity from position or parentage.
static bool Barrage_Subject_Immune(const void* unit){
 auto* type=Read<void*>(unit,0x298);
 if(!type)throw std::runtime_error("Missing Barrage subject type");
 return Read<unsigned char>(unit,0x3a7)||Read<unsigned char>(type,0xa3);
}

// The saved position predates the approach. Resolve the intended trooper and
// the bunker nearest the hover point again on every sample, without retargeting.
static void Trace_Barrage_Subject(void* registry,unsigned frame,unsigned actor,unsigned victim,
                                  unsigned& bunker,const char* phase){
 constexpr unsigned none=0x3fffff;
 auto get=[&](unsigned id){return id==none?nullptr:collision::Find_Object_By_Id(registry,id);};
 auto* unit=get(victim);
 if(unit&&std::strcmp(Attack_Type_Name(unit),"SQUAD_REBEL_TROOPER"))throw std::runtime_error("Barrage subject ID reused");
 if(!std::strcmp(phase,"hover")){
  if(!unit)throw std::runtime_error("Missing Barrage hover subject");
  bunker=none;
  float closest=std::numeric_limits<float>::max();
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* candidate=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!candidate||(Read<unsigned char>(candidate,0x3a0)&2)||std::strcmp(Attack_Type_Name(candidate),"GARRISON_BUNKER_CAPTURABLE"))continue;
   const float gap=std::hypot(Read<float>(candidate,0x78)-Read<float>(unit,0x78),Read<float>(candidate,0x7c)-Read<float>(unit,0x7c));
   if(gap<closest){closest=gap;bunker=Read<unsigned>(candidate,0x50);}
  }
 }
 auto* host=get(bunker);
 if(host&&std::strcmp(Attack_Type_Name(host),"GARRISON_BUNKER_CAPTURABLE"))throw std::runtime_error("Barrage bunker ID reused");
 auto* parent=unit?Read<void*>(unit,0x2b0):nullptr;
 // Inspect the same contained vector as GameObjectWrapper_Get_Garrisoned_Units.
 // Report the individual and its linked parent separately. Distance alone
 // cannot distinguish an occupant from a unit standing beside the structure.
 int count=-1;
 bool member=false,group=false;
 if(host){
  if(auto* pack=Read<void*>(host,0xf8)){
   count=Read<int>(pack,0x28);
   auto** objects=Read<void**>(pack,0x20);
   if(count<0||unsigned(count)>(Read<unsigned>(pack,0x2c)&0x7fffffffu)||(count&&!objects))throw std::runtime_error("Invalid Barrage bunker roster");
   for(int i=0;i<count;++i){
    member|=unit&&objects[i]==unit;
    group|=parent&&objects[i]==parent;
   }
  }
 }
 auto value=[](void* object,int offset){return object?Read<float>(object,offset):0.f;};
 auto* type=unit?Read<void*>(unit,0x298):nullptr;
 std::fprintf(stderr,"Arena Barrage cover: frame=%u phase=%s actor=%u victim=%u present=%d hp=%.9g xy=%.9g,%.9g immune=%d type_immune=%d parent=%u bunker=%u host=%d host_xy=%.9g,%.9g count=%d member=%d group=%d\n",
  frame,phase,actor,victim,int(unit!=nullptr),value(unit,0x5c),value(unit,0x78),value(unit,0x7c),
  unit?int(Read<unsigned char>(unit,0x3a7)):-1,type?int(Read<unsigned char>(type,0xa3)):-1,
  parent?Read<unsigned>(parent,0x50):none,bunker,int(host!=nullptr),value(host,0x78),value(host,0x7c),count,int(member),int(group));
}

bool Probe_Arena_Barrage(void* mode,unsigned renders,unsigned source){
 Trace_Suite_Definitions();
 enum Stage {Select,SelectDown,SelectUp,Approach,MoveDown,MoveUp,Button,ButtonDown,ButtonUp,Aim,AimDown,AimUp,Observe};
 static Stage stage=Select;
 static Attack_Probe camera{};
 static unsigned actor_id=0x3fffff,edge=0,shown=0,order=0,first=0,victim=0x3fffff,aim_start=0;
 static unsigned restored_source=0,firing=0,observed_bunker=0x3fffff;
 static unsigned move_subject=0x3fffff;
 static float hover_gap=0;
 static DWORD tick=0;
 static LPARAM point=0;
 const unsigned frame=Read<unsigned>(mode,0x10);
 auto* registry=Read<void*>(mode,0x18);
 auto* hud=engine::ui::HUD_Field<void,0>();
 auto* bar=engine::ui::Peek_Command_Bar();
 auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
 auto live=[](void* u){return u&&!(Read<unsigned char>(u,0x3a0)&2)&&Read<float>(u,0x5c)>0;};
 auto x=[](void* u){return Read<float>(u,0x78);};
 auto y=[](void* u){return Read<float>(u,0x7c);};
 const bool recast=barrage_restart.Running;
 static const bool intercept=engine::development::Environment("EAW_FORK_BARRAGE_INTERCEPT")=="1";
 static unsigned radar_phase=0,intercept_order=0;
 // A previous ordinary move on Muunilinst reached this lane. The click is
 // independent of the current enemy location and grants no targeting rights.
 static constexpr float lane[]{2628.95f,3479.43f,112.354f};
 if(intercept&&(!recast||!engine::development::Background()))
  throw std::runtime_error("Missing private Barrage intercept reader");
 if(recast){
  if(!restored_source){
   const auto& saved=barrage_restart;
   auto* walker=get(saved.Actor);
   if(saved.Lost||frame!=saved.Start+1800||!live(walker)||Read<int>(walker,0x58)!=1||
      std::strcmp(Attack_Type_Name(walker),"AT_ST_WALKER"))
    throw std::runtime_error("Barrage recast actor unavailable");
   const auto* pack=Read<const void*>(walker,0x178);
   const Land_Timer clock(walker,5);
   if(!pack||Read<unsigned>(pack,8)!=0x3fffff||Read<unsigned char>(pack,0xc)||
      leaf::Is_Unit_Ability_Enabled_VU(walker,5,1)||clock.Remaining||clock.Direction||clock.Total!=1350)
    throw std::runtime_error("Barrage recharge incomplete");
   restored_source=Read<unsigned>(walker,0x54);
   if(!restored_source||restored_source==0x3fffff)throw std::runtime_error("Missing restored Barrage source");
   std::fprintf(stderr,"Arena Barrage recast: frame=%u actor=%u source=%u previous=%u\n",
    frame,saved.Actor,restored_source,saved.Target);
  }
  source=restored_source;
 }
 void* walkers[4]{};
 int count=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!live(u)||Read<int>(u,0x58)!=1||Read<unsigned>(u,0x54)!=source||std::strcmp(Attack_Type_Name(u),"AT_ST_WALKER"))continue;
  if(count>=4||!leaf::Has_Unit_Ability_VO(u,5))throw std::runtime_error("Unexpected Barrage company");
  walkers[count++]=u;
 }
 if(stage==Observe){
  Trace_Barrage_Aim("tick",mode,get(actor_id),actor_id);
  Trace_Barrage_Subject(registry,frame,actor_id,victim,observed_bunker,"tick");
 }
 if(count!=4)throw std::runtime_error("Barrage company incomplete");
 // Keep the subject that established the terrain gap through both edges
 // of each move. Reacquire between moves, independently of the final aim.
 const bool held_move=(stage==MoveDown||stage==MoveUp)&&move_subject!=0x3fffff;
 void* actor=nullptr;
 void* enemy=nullptr;
 float range=1.e9f;
 unsigned available=0,protected_count=0;
 // The writer keeps its original subject policy. Keep the held pixel and
 // subject fixed from mouse-down through release, even if protection changes.
 const bool choose_subject=recast&&stage<AimDown;
 for(auto* u:walkers){
  if(recast&&Read<unsigned>(u,0x50)!=barrage_restart.Actor)continue;
  if(actor_id!=0x3fffff&&Read<unsigned>(u,0x50)!=actor_id)continue;
  if(stage==Observe){actor=u;break;}
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* v=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!live(v)||Read<int>(v,0x58)!=0||std::strcmp(Attack_Type_Name(v),"SQUAD_REBEL_TROOPER")||
      (held_move&&Read<unsigned>(v,0x50)!=move_subject)||
      (stage>=AimDown&&Read<unsigned>(v,0x50)!=victim))continue;
   if(choose_subject){
    if(Barrage_Subject_Immune(v)){++protected_count;continue;}
    ++available;
   }
   const float distance=std::hypot(x(v)-x(u),y(v)-y(u));
   if(distance<range){range=distance;enemy=v;actor=u;}
  }
 }
 if(choose_subject&&(!enemy||actor_id==0x3fffff||frame%60==0||stage==Aim)){
  Trace_Barrage_Infantry(registry,frame,barrage_restart.Actor,"recast");
  std::fprintf(stderr,"Arena Barrage candidates: frame=%u actor=%u stage=%u available=%u protected=%u nearest=%u\n",
   frame,barrage_restart.Actor,unsigned(stage),available,protected_count,enemy?Read<unsigned>(enemy,0x50):0x3fffffu);
 }
 if(choose_subject&&!available&&protected_count)throw std::runtime_error("All Barrage recast subjects immune");
 if(!actor||(!enemy&&stage<Observe))throw std::runtime_error("Barrage participant unavailable");
 if(actor_id==0x3fffff){
  actor_id=Read<unsigned>(actor,0x50);
  std::fprintf(stderr,"Arena Barrage actor: frame=%u id=%u source=%u x=%.3f y=%.3f\n",frame,actor_id,source,x(actor),y(actor));
 }
 // Private save timing only. Keep the ordinary observation window unchanged.
 static const bool early_save=engine::development::Environment("EAW_FORK_BARRAGE_EARLY")=="1";
 bool firing_tick_two=false;
 const bool sample=stage==Observe||frame%60==0||!edge;
 for(auto* u:walkers){
  auto* pack=Read<void*>(u,0x178);
  if(!pack)throw std::runtime_error("Missing Barrage component");
  Land_Timer clock(u,5);
  const unsigned target=Read<unsigned>(pack,8),flag=Read<unsigned char>(pack,0xc);
  const unsigned active=leaf::Is_Unit_Ability_Enabled_VU(u,5,1)!=0;
  if(sample)std::fprintf(stderr,"Arena Barrage state: frame=%u id=%u source=%u active=%u target=%u flag=%u remaining=%d total=%d direction=%d hp=%.6g x=%.6g y=%.6g\n",
   frame,Read<unsigned>(u,0x50),source,active,target,flag,clock.Remaining,clock.Total,clock.Direction,Read<float>(u,0x5c),x(u),y(u));
  if(u!=actor&&(target!=0x3fffff||flag||active||clock.Remaining||clock.Direction))
   throw std::runtime_error("Unselected AT-ST changed Barrage state");
  if(u==actor&&stage==Observe){
   // The first state after a launch can already show one elapsed tick
   // on the restored walker. Anchor the observation window to tick zero.
   if(recast&&!firing&&flag&&active&&target!=0x3fffff&&target!=barrage_restart.Target&&
      clock.Direction==1&&clock.Total==300&&(clock.Remaining==0||clock.Remaining==1))
    firing=frame-unsigned(clock.Remaining);
   firing_tick_two=target!=0x3fffff&&active&&flag==1&&clock.Direction==1&&clock.Total==300&&clock.Remaining==2;
   if(target!=0x3fffff){
    auto* dummy=get(target);
    if(dummy)std::fprintf(stderr,"Arena Barrage target: frame=%u id=%u type=%s owner=%d x=%.6g y=%.6g\n",
      frame,target,Attack_Type_Name(dummy),Read<int>(dummy,0x58),x(dummy),y(dummy));
   }
   if(!first&&(target!=0x3fffff||flag||active||clock.Direction)){
    first=frame;engine::graphics::Request_Development_Stage_Capture();
   }
  }
 }
 if(stage==Observe){
  if(!first&&frame>edge+180)throw std::runtime_error("Barrage state did not change");
  if(recast){
   if(!first)return false;
   if(!firing&&frame>first+180)throw std::runtime_error("Barrage recast did not fire");
   // Include the complete second salvo and the first 75 ticks after release.
   if(!firing||frame<firing+375)return false;
  }else if(early_save){
   if(!first)return false;
   if(frame>first+180)throw std::runtime_error("Barrage did not reach firing tick two");
   if(!firing_tick_two)return false;
  }else if(!first||frame<first+75)return false;
  barrage_writer_actor=0x3fffff;
  Trace_Barrage_Infantry(registry,frame,actor_id,recast?"end":"save");
  // The early marker and save boundary form one contiguous diagnostic record.
  if(!recast&&early_save)
   std::fprintf(stderr,"Arena Barrage early: frame=%u actor=%u\n",frame,actor_id);
  std::fprintf(stderr,"Arena Barrage boundary: frame=%u actor=%u first=%u victim=%u\n",frame,actor_id,first,victim);
  return true;
 }
 if(!hud||!bar||!Current().Input_Enabled||Modifiers())return false;
 if(edge&&(frame<=edge+2||renders<=shown+2||GetTickCount()-tick<85))return false;
 auto project=[&](const void* pos,float* pixel){
  float u=0,v=0;bool behind=false;
  leaf::Project_World_Point_BW(Read<void*>(mode,0x90),pos,&u,&v,&behind);
  pixel[0]=std::round(u*1280);pixel[1]=std::round(v*720);
  if(!std::isfinite(pixel[0])||!std::isfinite(pixel[1]))throw std::runtime_error("Invalid Barrage projection");
  return !behind;
 };
 auto clear=[&](float u,float v,void* expected){
  float pt[]{u,v};void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pt,&hit);
  return !hit&&Attack_Mouse_Pick(hud,pt)==expected;
 };
 int selected=0;
 const bool sole=Sole_Selection(registry,actor,selected)&&::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor));
 if(stage>=Approach&&!sole){
  if(frame>edge+45)throw std::runtime_error("Wrong Barrage selection");
  return false;
 }
 // The passive reader has not yet sent a client mouse message. Its
 // background pointer can still be at the origin, inside the edge-scroll
 // region. Move only this private pointer before navigating with the keys.
 if(recast&&stage==Select&&engine::development::Background()){
  static bool centered=false;
  if(!centered){
   POINT prior{},current{};
   const HWND window=Current().Window;
   if(!window||!Read_Background_Pointer(window,prior))
    throw std::runtime_error("Missing Barrage background pointer");
   auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
   const int before=outgoing->Count;
   const LPARAM center=MAKELPARAM(640,360);
   SendMessageA(window,WM_MOUSEMOVE,0,center);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(center));
   if(!Read_Background_Pointer(window,current)||current.x!=640||current.y!=360||before!=outgoing->Count)
    throw std::runtime_error("Barrage pointer move failed");
   std::fprintf(stderr,"Arena Barrage center: frame=%u actor=%u prior=%ld,%ld pixel=%ld,%ld added=%d\n",
    frame,actor_id,prior.x,prior.y,current.x,current.y,outgoing->Count-before);
   centered=true;edge=frame;shown=renders;tick=GetTickCount();
   return false;
  }
 }
 // Only after the complete passive interval and the usual pointer
 // centering, use a normal radar click to bring the walker back into view.
 // Keep the subsequent stable world pick and sole selection mandatory.
 if(intercept&&stage==Select&&radar_phase<3){
  const HWND window=Current().Window;
  const LPARAM pixel=MAKELPARAM(96,621);
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  if(!radar_phase){
   SendMessageA(window,WM_MOUSEMOVE,0,pixel);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(pixel));
  }else{
   const bool down=radar_phase==1;
   SendMessageA(window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,pixel);
  }
  POINT observed{};
  const int added=queue->Count-before;
  std::fprintf(stderr,"Arena Barrage radar: frame=%u actor=%u phase=%u pixel=96,621 added=%d\n",
               frame,actor_id,radar_phase,added);
  if(added||!Read_Background_Pointer(window,observed)||observed.x!=96||observed.y!=621)
   throw std::runtime_error("Unexpected Barrage radar input");
  ++radar_phase;edge=frame;shown=renders;tick=GetTickCount();
  return false;
 }
 // Use the known lane for one ordinary approach order. During the
 // crossing keep that ground in view until a real subject comes in range.
 const bool waypoint=intercept&&!order&&stage>=Approach&&stage<=MoveUp;
 const bool crossing=intercept_order&&order==intercept_order&&frame<intercept_order+540;
 const bool watch_lane=stage==Approach&&(waypoint||crossing)&&range>135;
 if(stage==Select||stage==Approach){
  float pt[2]{};
  const bool front=watch_lane?project(lane,pt):project(static_cast<char*>(stage==Select?actor:enemy)+0x78,pt);
  const unsigned key=!front||pt[1]>(camera.Held==VK_DOWN?330:450)?VK_DOWN:
                     pt[1]<(camera.Held==VK_UP?220:105)?VK_UP:
                     pt[0]<(camera.Held==VK_LEFT?470:300)?VK_LEFT:
                     pt[0]>(camera.Held==VK_RIGHT?980:1180)?VK_RIGHT:0;
  if(key!=camera.Held||frame%60==0)std::fprintf(stderr,"Arena Barrage approach: frame=%u stage=%u actor=%u x=%.2f y=%.2f enemy=%u ex=%.2f ey=%.2f range=%.2f pixel=%.0f,%.0f key=%u\n",
    frame,unsigned(stage),actor_id,x(actor),y(actor),Read<unsigned>(enemy,0x50),x(enemy),y(enemy),range,pt[0],pt[1],key);
  // A restored camera can keep moving well past the key-up. Require a
  // stationary projection across multiple updates and renders before hover.
  if(recast&&stage==Select){
   static float anchor[2]{};
   static unsigned stable_since=0,stable_render=0;
   if(key||camera.Held)stable_since=0;
   else if(!stable_since||std::fabs(pt[0]-anchor[0])>1.f||std::fabs(pt[1]-anchor[1])>1.f){
    anchor[0]=pt[0];anchor[1]=pt[1];stable_since=frame;stable_render=renders;
    return false;
   }else if(frame-stable_since<10||renders-stable_render<6)return false;
  }
  if(key){Pan_Attack_Camera(camera,key);return false;}
  if(camera.Held){Pan_Attack_Camera(camera,0);edge=frame;return false;}
  if(frame<edge+10)return false;
  if(stage==Select){
   point=0;
   for(int r=0;!point&&r<=28;r+=4)for(int dx=-r;!point&&dx<=r;dx+=4)for(int dy=-r;!point&&dy<=r;dy+=4){
    const float u=pt[0]+dx,v=pt[1]+dy;
    if(clear(u,v,actor)&&clear(u-2,v,actor)&&clear(u+2,v,actor)&&clear(u,v-2,actor)&&clear(u,v+2,actor))
     point=MAKELPARAM(int(u),int(v));
   }
   if(!point)return false;
   if(recast)std::fprintf(stderr,"Arena Barrage settled: frame=%u actor=%u projection=%.0f,%.0f pixel=%u,%u\n",
    frame,actor_id,pt[0],pt[1],unsigned(LOWORD(point)),unsigned(HIWORD(point)));
  }else if(range<=135&& !leaf::Check_Mode_Grid_Points_PC(mode,1,enemy,0)){
   stage=Button;
   std::fprintf(stderr,"Arena Barrage in range: frame=%u actor=%u enemy=%u range=%.3f visible=1\n",
                frame,actor_id,Read<unsigned>(enemy,0x50),range);
  }else if(crossing||(order&&frame<order+420))return false;
 }else if(stage<=SelectUp&&!clear(float(LOWORD(point)),float(HIWORD(point)),actor)){
  throw std::runtime_error("Lost AT-ST under cursor");
 }
 Defend_Button button{};
 if(stage>=Button&&stage<=ButtonUp){
  if(!leaf::Can_Perform_Object_Action_VN(actor,5,1,1)){
   if(frame>edge+210)throw std::runtime_error("Barrage unavailable");
   return false;
  }
  button=Pick_Ability_Button(5);
  if(!button.Widget)throw std::runtime_error("Missing Barrage HUD button");
  if(stage!=Button&&button.Pixel!=point)throw std::runtime_error("Barrage button moved");
  point=button.Pixel;
 }
 const bool moving=stage>=Approach&&stage<=MoveUp;
 if(moving&&waypoint){
  // This is a player move into open terrain, not a chase or an ability
  // click. Keep the same pixel across edges and requery the native cursor.
  float pixel[]{float(LOWORD(point)),float(HIWORD(point))};
  if(stage==Approach&&!project(lane,pixel))return false;
  if(pixel[0]<245||pixel[0]>1250||pixel[1]<65||pixel[1]>490||!clear(pixel[0],pixel[1],nullptr))
   throw std::runtime_error("Barrage crossing obstructed");
  float ground[4]{};
  leaf::Screen_Terrain_Point_TA(mode,int(pixel[0]),int(pixel[1]),ground);
  const auto cursor=leaf::Determine_Interaction_Cursor_ZR(hud,nullptr,ground,pixel,Read<void*>(hud,0x820),nullptr);
  const float offset=std::hypot(ground[0]-lane[0],ground[1]-lane[1]);
  const float distance=std::hypot(ground[0]-x(actor),ground[1]-y(actor));
  std::fprintf(stderr,"Arena Barrage intercept: frame=%u actor=%u stage=%u pixel=%.0f,%.0f world=%.9g,%.9g,%.9g gap=%.3f distance=%.3f cursor=%u\n",
   frame,actor_id,unsigned(stage),pixel[0],pixel[1],ground[0],ground[1],ground[2],offset,distance,unsigned(cursor));
  if(cursor!=4||!(offset<=35&&distance>40)||!std::isfinite(distance)||!std::isfinite(ground[2]))
   throw std::runtime_error("Barrage crossing unavailable");
  point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
 }else if(moving||stage>=Aim){
  if(!moving&&(Read<int>(hud,0x948)!=5||Read<int>(hud,0x940)!=1||!Read<unsigned char>(hud,0x929))){
   std::fprintf(stderr,"Arena Barrage cursor: frame=%u kind=%d mode=%d count=%d object=%u ground=%u\n",frame,
    Read<int>(hud,0x948),Read<int>(hud,0x94c),Read<int>(hud,0x940),unsigned(Read<unsigned char>(hud,0x928)),unsigned(Read<unsigned char>(hud,0x929)));
   throw std::runtime_error("Missing Barrage reticle");
  }
  // Approach a point short of the infantry. Requery real terrain at every
  // input edge. Only a native position cursor can authorize the final click.
  if(!moving){
   if(!aim_start)aim_start=frame;
   if(frame>aim_start+120)throw std::runtime_error("No stable Barrage terrain");
  }
  // Abort a newly protected hover before evaluating the next press.
  // The original timeout still bounds reacquisition.
  if(recast&&stage==AimDown&&Barrage_Subject_Immune(enemy)){
   std::fprintf(stderr,"Arena Barrage protected: frame=%u actor=%u enemy=%u\n",frame,actor_id,victim);
   victim=0x3fffff;stage=Aim;return false;
  }
  // Prefer a lateral offset. A trooper running toward the actor can
  // otherwise occupy the hovered pixel before the next mouse edge.
  const float angle=std::atan2(y(actor)-y(enemy),x(actor)-x(enemy))+(moving?0.f:1.57079633f);
  const bool hover=stage==Approach||stage==Aim;
  // Account for every candidate before terrain sampling as well as the
  // native cursor, target gap and range checks.
  unsigned behind=0,outside=0,occupied=0,crowded=0,wrong_cursor=0,too_far=0,out_of_range=0,drifting=0;
  bool legal=false;
  // Keep all original picks first. Only an unpressed ability hover can
  // try the final 34-unit ring inside the native 35-unit gap limit.
  const int candidates=stage==Aim?64:hover?48:1;
  for(int i=0;i<candidates;++i){
   float pixel[]{float(LOWORD(point)),float(HIWORD(point))};
   if(hover){
    const float a=angle+float((i%2?1:-1)*((i%16+1)/2))*.39269908f;
    const float radius=moving?95.f+float(i/16)*15.f:22.f+float(i/16)*4.f;
    float world[]{x(enemy)+radius*std::cos(a),y(enemy)+radius*std::sin(a),Read<float>(enemy,0x80)};
    if(!project(world,pixel)){++behind;continue;}
   }
   if(pixel[0]<245||pixel[0]>1250||pixel[1]<65||pixel[1]>490){++outside;continue;}
   if(!clear(pixel[0],pixel[1],nullptr)){
    ++occupied;
    if(!hover)std::fprintf(stderr,"Arena Barrage obscured: frame=%u stage=%u pixel=%.0f,%.0f\n",
                           frame,unsigned(stage),pixel[0],pixel[1]);
    continue;
   }
   // A moving trooper can cover an initially clear point between press and release.
   // Check the neighborhood again before pressing. A held click must keep its pixel.
   if(stage==Aim||stage==AimDown){
    bool open=true;
    for(int radius:{8,16}){
     for(int dx=-radius;dx<=radius&&open;dx+=radius){
      for(int dy=-radius;dy<=radius;dy+=radius){
       if(!dx&&!dy)continue;
       if(!clear(pixel[0]+dx,pixel[1]+dy,nullptr)){open=false;break;}
      }
     }
     if(!open)break;
    }
    if(!open){
     ++crowded;
     if(stage==AimDown)std::fprintf(stderr,"Arena Barrage crowded: frame=%u pixel=%.0f,%.0f\n",frame,pixel[0],pixel[1]);
     continue;
    }
   }
   float ground[4]{};
   leaf::Screen_Terrain_Point_TA(mode,int(pixel[0]),int(pixel[1]),ground);
   auto query_cursor=[&](){return leaf::Determine_Interaction_Cursor_ZR(hud,nullptr,ground,pixel,Read<void*>(hud,0x820),nullptr);};
   const auto cursor=[&](){
    if(stage!=MoveUp||!engine::development::Background())return query_cursor();
    Barrage_Move_Trace trace;
    trace.terrain=ground;
    Barrage_Trace_Scope scope(trace);
    const auto result=query_cursor();
    trace.cursor=static_cast<int>(result);
    Log_Barrage_Cursor(trace,frame,actor_id,"probe");
    return result;
   }();
   const float gap=std::hypot(ground[0]-x(enemy),ground[1]-y(enemy));
   const float distance=std::hypot(ground[0]-x(actor),ground[1]-y(actor));
   if(!moving||frame%60==0||cursor==4)std::fprintf(stderr,"Arena Barrage terrain: frame=%u stage=%u enemy=%u pixel=%.0f,%.0f world=%.6g,%.6g,%.6g gap=%.3f distance=%.3f cursor=%u\n",
      frame,unsigned(stage),Read<unsigned>(enemy,0x50),pixel[0],pixel[1],ground[0],ground[1],ground[2],gap,distance,unsigned(cursor));
   // An empty pixel may be impassable. Require the ordinary move
   // cursor on all approach edges, separately from the ability cursor.
   if(moving){
    if(!(cursor==4&&gap<165&&distance>40))continue;
   }else{
    if(cursor!=23){++wrong_cursor;continue;}
    if(!(gap<=35)){++too_far;continue;}
    if(!(distance<=150)){++out_of_range;continue;}
   }
   if(stage==Aim)hover_gap=gap;
   if(stage==AimDown&&Barrage_Gap_Drifting(hover_gap,gap)){
    std::fprintf(stderr,"Arena Barrage drift: frame=%u actor=%u enemy=%u hover=%.9g press=%.9g\n",
                 frame,actor_id,victim,hover_gap,gap);
    ++drifting;continue;
   }
   point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
   legal=true;break;
  }
  if(stage==Aim||stage==AimDown||stage==AimUp){
   std::fprintf(stderr,"Arena Barrage search: frame=%u actor=%u stage=%u enemy=%u behind=%u outside=%u occupied=%u crowded=%u wrong_cursor=%u too_far=%u out_of_range=%u drifting=%u legal=%u\n",
    frame,actor_id,unsigned(stage),Read<unsigned>(enemy,0x50),behind,outside,occupied,crowded,wrong_cursor,too_far,out_of_range,drifting,unsigned(legal));
  }
  if(!legal){
   if(moving&&stage!=MoveUp){stage=Approach;return false;}
   // Only reacquire before pressing. Never move a held button to a new point.
   if(stage==Aim||stage==AimDown){
    if(stage==AimDown)std::fprintf(stderr,"Arena Barrage reacquire: frame=%u victim=%u\n",frame,victim);
    victim=0x3fffff;stage=Aim;return false;
   }
   throw std::runtime_error("No legal Barrage terrain");
  }
  if(stage==Approach)move_subject=Read<unsigned>(enemy,0x50);
  if(stage==Aim){
   victim=Read<unsigned>(enemy,0x50);
   std::fprintf(stderr,"Arena Barrage subject: frame=%u id=%u owner=0 type=%s hp=%.6g x=%.6g y=%.6g\n",
    frame,victim,Attack_Type_Name(enemy),Read<float>(enemy,0x5c),x(enemy),y(enemy));
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(stage==AimUp)Trace_Barrage_Infantry(registry,frame,actor_id,recast?"second":"first");
  if(stage>=Aim)Trace_Barrage_Subject(registry,frame,actor_id,victim,observed_bunker,
                                      stage==Aim?"hover":stage==AimDown?"press":"release");
 }
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const int before=queue->Count;
 if(stage%3==0){
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 }else{
  const bool down=stage%3==1;
  if(moving&&engine::development::Background()){
   Barrage_Move_Trace trace;
   {
    Barrage_Trace_Scope scope(trace);
    SendMessageA(Current().Window,down?WM_RBUTTONDOWN:WM_RBUTTONUP,down?MK_RBUTTON:0,point);
   }
   if(!down && trace.cursor!=-1)Log_Barrage_Cursor(trace,frame,actor_id,"release");
   std::fprintf(stderr,"Arena Barrage route: frame=%u actor=%u stage=%u gui=%d controller=%d action=%d special=%d dragging=%d cursor=%d dispatch=%d movement=%d inactive=%d centroid=%d submit=%d\n",
    frame,actor_id,unsigned(stage),trace.gui,trace.controller,trace.action,trace.special,trace.dragging,
    trace.cursor,trace.dispatch,trace.movement,trace.inactive,trace.centroid,trace.submit);
  }else{
   SendMessageA(Current().Window,moving?(down?WM_RBUTTONDOWN:WM_RBUTTONUP):(down?WM_LBUTTONDOWN:WM_LBUTTONUP),
                down?(moving?MK_RBUTTON:MK_LBUTTON):0,point);
  }
 }
 const int added=queue->Count-before;
 auto* event=added==1?queue->Last:nullptr;
 std::fprintf(stderr,"Arena Barrage input: frame=%u actor=%u stage=%u pixel=%u,%u widget=%s sole=%u added=%d type=%d\n",
    frame,actor_id,unsigned(stage),unsigned(LOWORD(point)),unsigned(HIWORD(point)),button.Widget?button.Name:"world",
    unsigned(sole),added,event?int(event->Type):-1);
 std::fflush(stderr);
 if(stage==MoveUp){
  if(!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=1)
   throw std::runtime_error("Barrage approach order rejected");
  auto* move=static_cast<MoveToPositionEventClass*>(event);
  if(waypoint){
   if(!(std::hypot(move->PosX-lane[0],move->PosY-lane[1])<=35)||!std::isfinite(move->PosZ))
    throw std::runtime_error("Barrage crossing order missed the lane");
   intercept_order=frame;
  }
  order=frame;move_subject=0x3fffff;
  std::fprintf(stderr,"Arena Barrage move: frame=%u actor=%u x=%.6g y=%.6g z=%.6g\n",frame,actor_id,move->PosX,move->PosY,move->PosZ);
 }
 if(stage==AimUp){
  // The position reticle issues SetUnitAbilityMode. Its entry list and
  // point occupy different offsets from tactical target events 40 and 57.
  if(!event||event->PlayerID!=1||event->Type!=SetUnitAbilityModeEventClass::kEventType)
   throw std::runtime_error("Barrage command rejected");
  const auto* command=static_cast<const SetUnitAbilityModeEventClass*>(event);
  if(command->Field_244!=1||command->Field_248!=5||command->Flag_24c!=1||
     unsigned(command->Entries_48[0])!=actor_id||!std::isfinite(command->Float_250)||
     !std::isfinite(command->Float_254)||!std::isfinite(command->Float_258))
   throw std::runtime_error("Wrong Barrage command");
  barrage_writer_actor=actor_id;
  Trace_Barrage_Aim("queue",mode,actor,actor_id);
  std::fprintf(stderr,"Arena Barrage queued: frame=%u kind=%d enable=%u count=%d actor=%u target=%u player=%d world=%.9g,%.9g,%.9g\n",
    frame,command->Field_248,unsigned(command->Flag_24c),command->Field_244,unsigned(command->Entries_48[0]),
    unsigned(command->Mask_260),command->PlayerID,command->Float_250,command->Float_254,command->Float_258);
 }
 edge=frame;shown=renders;tick=GetTickCount();
 stage=stage==MoveUp?Approach:Stage(stage+1);
 return false;
}

// Observations are enabled only for the selected tank in a private HUD attempt.
namespace {
struct Hunt_Trace {
 const void* Mode=nullptr;
 const void* Actor=nullptr;
 bool Moving=false;
};
thread_local Hunt_Trace hunt_trace;
}
void Observe_Hunt_Choice(const void* actor,const char* route,const void* target,const float* point) noexcept{
 if(!hunt_trace.Mode||actor!=hunt_trace.Actor)return;
 std::fprintf(stderr,"Arena Hunt choice: frame=%u actor=%u route=%s target=%u owner=%d from=%.9g,%.9g point=%.9g,%.9g\n",
              Read<unsigned>(hunt_trace.Mode,0x10),Read<unsigned>(actor,0x50),route,
              target?Read<unsigned>(target,0x50):0x3fffffu,target?Read<int>(target,0x58):-1,
              Read<float>(actor,0x78),Read<float>(actor,0x7c),point[0],point[1]);
}
void Observe_Hunt_Move(const void* actor,const float* point,bool begin,bool returned) noexcept{
 if(!hunt_trace.Mode||actor!=hunt_trace.Actor)return;
 hunt_trace.Moving=begin;
 std::fprintf(stderr,"Arena Hunt move: frame=%u actor=%u begin=%u point=%.9g,%.9g returned=%u\n",
              Read<unsigned>(hunt_trace.Mode,0x10),Read<unsigned>(actor,0x50),unsigned(begin),point[0],point[1],unsigned(returned));
}
void Observe_Hunt_Order(const void* actor,int kind,unsigned flags,const float* point,unsigned count) noexcept{
 if(!hunt_trace.Moving||actor!=hunt_trace.Actor)return;
 std::fprintf(stderr,"Arena Hunt order: frame=%u actor=%u kind=%d flags=%u point=%.9g,%.9g units=%u\n",
              Read<unsigned>(hunt_trace.Mode,0x10),Read<unsigned>(actor,0x50),kind,flags,point[0],point[1],count);
}

// The command names a team. Record each member separately so an enabled
// parent alone cannot be mistaken for a change in infantry spacing.
static void* Observe_Spread_Company(void* registry,unsigned frame,unsigned& actor_id){
 unsigned teams[2]{},counts[2]{},total=0;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!u||Read<int>(u,0x58)!=1||(Read<unsigned char>(u,0x3a0)&2)||
     std::strcmp(Attack_Type_Name(u),"STORMTROOPER_TEAM"))continue;
  if(total==2||!leaf::Has_Unit_Ability_VO(u,7)||!(Read<float>(u,0x5c)>0))
   throw std::runtime_error("Unexpected Spread Out team");
  teams[total++]=Read<unsigned>(u,0x50);
 }
 if(total!=2||teams[0]==teams[1])throw std::runtime_error("Missing Spread Out team");
 std::sort(teams,teams+2);
 if(actor_id==0x3fffff)actor_id=teams[0];
 if(actor_id!=teams[0])throw std::runtime_error("Spread Out team changed");
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!unit||Read<int>(unit,0x58)!=1||(Read<unsigned char>(unit,0x3a0)&2))continue;
  const auto id=Read<unsigned>(unit,0x50);
  unsigned team=id;
  if(id!=teams[0]&&id!=teams[1]){
   if(std::strcmp(Attack_Type_Name(unit),"SQUAD_STORMTROOPER"))continue;
   auto* parent=Read<void*>(unit,0x2b0);
   if(!parent||!(Read<float>(unit,0x5c)>0)||!leaf::Has_Unit_Ability_VO(unit,7))
    throw std::runtime_error("Invalid Spread Out member");
   team=Read<unsigned>(parent,0x50);
   if(team!=teams[0]&&team!=teams[1])throw std::runtime_error("Wrong Spread Out parent");
   ++counts[team==teams[1]];
  }
  const bool active=leaf::Is_Unit_Ability_Enabled_VU(unit,7,1)!=0;
  std::fprintf(stderr,"Arena Spread state: frame=%u id=%u team=%u active=%u byte=%u x=%.9g y=%.9g\n",
      frame,id,team,unsigned(active),unsigned(Read<unsigned char>(unit,0x3d8+16*7)),
      Read<float>(unit,0x78),Read<float>(unit,0x7c));
  if(active&&team!=actor_id)throw std::runtime_error("Unselected Spread Out team active");
 }
 if(counts[0]!=9||counts[1]!=9)throw std::runtime_error("Incomplete Spread Out company");
 return collision::Find_Object_By_Id(registry,actor_id);
}

// The local selection list contains the parent and all nine members.
// Compare entries by their actual selection-list links, not by count alone.
static bool Spread_Selection(void* registry,void* actor,int& count,unsigned frame,unsigned phase){
 const auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),Read<int>(actor,0x58));
 count=list?Read<int>(list,0x30):0;
 if(count!=10)return false;
 const auto* head=reinterpret_cast<const char*>(list)+8;
 const auto* node=Read<const void*>(head,8);
 unsigned ids[10]{};
 bool parent=false;
 for(int i=0;i<10;++i){
  if(!node||node==head||!Read<void*>(node,0x18))return false;
  auto* unit=Read<char*>(node,0x18)-0x18;
  if((Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=1)return false;
  if(unit==actor)parent=true;
  else if(Read<void*>(unit,0x2b0)!=actor||std::strcmp(Attack_Type_Name(unit),"SQUAD_STORMTROOPER"))return false;
  ids[i]=Read<unsigned>(unit,0x50);
  node=Read<const void*>(node,8);
 }
 if(!parent||node!=head)return false;
 std::sort(ids,ids+10);
 if(std::adjacent_find(ids,ids+10)!=ids+10)return false;
 std::fprintf(stderr,"Arena Spread members: frame=%u phase=%u ids=",frame,phase);
 for(unsigned i=0;i<10;++i)std::fprintf(stderr,"%s%u",i?",":"",ids[i]);
 std::fprintf(stderr,"\n");
 return true;
}

// Sample the same native state predicate used by fire control without
// supplying a target or changing orders. These are permissions, not shots.
static void Observe_Rocket_Mounts(void* tank,unsigned frame,bool active){
 auto* list=Read<void*>(tank,0x2d0);
 int count=list?Read<int>(list,0x10):0;
 auto** entries=list?Read<void**>(list,8):nullptr;
 if(!entries||count<=0||count>64)throw std::runtime_error("Missing T4B hardpoints");
 const auto id=Read<unsigned>(tank,0x50);
 for(int i=0;i<count;++i){
  auto* point=entries[i];
  const auto* data=point?Read<const void*>(point,0x20):nullptr;
  if(!data||Read<unsigned>(data,0x48)-5u>=6)continue;
  if(Read<void*>(point,0x10)!=tank)throw std::runtime_error("Wrong T4B hardpoint owner");
  const auto* projectile=Read<const char*>(data,0x210);
  const auto* name=projectile?reinterpret_cast<const game_stl::String*>(projectile+0xf8)->c_str():"<none>";
  std::fprintf(stderr,"Arena Rocket mount: frame=%u id=%u index=%d projectile=%s normal=%u rocket=%u active=%u allowed=%u\n",
   frame,id,i,name,unsigned(Read<unsigned char>(data,0x3d4)),unsigned(Read<unsigned char>(data,0x3d3)),
   unsigned(active),unsigned(leaf::Hardpoint_State_Allows_Firing_WF(point,nullptr)));
 }
}
static bool Pick_Approach_Terrain(void* mode,void* hud,void* bar,float goal_x,float goal_y,
                                  unsigned step,LPARAM& point,float* ground){
 for(int i=0;i<(step?1:49);++i){
  const float angle=float((i-1)%12)*.52359878f;
  const float radius=i?float(1+(i-1)/12)*12.f:0.f;
  float pixel[]{std::round(LOWORD(point)+radius*std::cos(angle)),std::round(HIWORD(point)+radius*std::sin(angle))};
  if(pixel[0]<245||pixel[0]>1250||pixel[1]<65||pixel[1]>490)continue;
  void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(hit||Attack_Mouse_Pick(hud,pixel))continue;
  leaf::Screen_Terrain_Point_TA(mode,int(pixel[0]),int(pixel[1]),ground);
  if(!(std::hypot(ground[0]-goal_x,ground[1]-goal_y)<=55))continue;
  if(leaf::Determine_Interaction_Cursor_ZR(hud,nullptr,ground,pixel,Read<void*>(hud,0x820),nullptr)!=4)continue;
  point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
  return true;
 }
 return false;
}

// Only the private hero reader continues past the contact snapshot.
// Retain object IDs across ticks. A queued command alone proves no effect.
struct Telekinesis_Trial {
 unsigned actor=0x3fffff,target=0x3fffff,contact=0,edge=0,shown=0,phase=0;
 DWORD tick=0;
 LPARAM point=0;
 float height=0;
};
static Telekinesis_Trial force_trial;

bool Probe_Arena_Telekinesis_Cast(void* mode,unsigned renders){
 auto& trial=force_trial;
 const auto frame=Read<unsigned>(mode,0x10);
 if(!engine::development::Background()||!trial.contact||frame>trial.contact+480)
  throw std::runtime_error("Telekinesis effect deadline");
 auto* registry=Read<void*>(mode,0x18);
 auto* actor=collision::Find_Object_By_Id(registry,trial.actor);
 auto* target=collision::Find_Object_By_Id(registry,trial.target);
 if(!actor||!target||Read<int>(actor,0x58)!=1||Read<int>(target,0x58)!=0||
    !(Read<float>(actor,0x5c)>0)||!(Read<float>(target,0x5c)>0)||
    (Read<unsigned char>(target,0x3a0)&2))
  throw std::runtime_error("Lost Telekinesis participant");
 auto* pack=Read<void*>(target,0x160);
 if(!pack)throw std::runtime_error("Missing Telekinesis target pack");
 const int state=Read<int>(pack,8);
 const float height=Read<float>(target,0x80);
 const unsigned source=Read<unsigned>(pack,0x4c);
 if(trial.phase==6){
  if(state||frame%15==0)
   std::fprintf(stderr,"Arena Telekinesis effect: frame=%u target=%u state=%d caster=%u z=%.9g hp=%.9g\n",
                frame,trial.target,state,source,height,Read<float>(target,0x5c));
  if(state&&source!=trial.actor)throw std::runtime_error("Unexpected Telekinesis source");
  return state==2&&height>trial.height+1.f;
 }
 if(state!=0)throw std::runtime_error("Target already lifted");
 auto* bar=engine::ui::Peek_Command_Bar();
 auto* hud=engine::ui::HUD_Field<void,0>();
 if(!bar||!hud||!Current().Input_Enabled||Modifiers())return false;
 if(frame<=trial.edge+2||renders<=trial.shown+2||GetTickCount()-trial.tick<85)return false;
 int count=0;
 if(!Sole_Selection(registry,actor,count)||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor)))
  throw std::runtime_error("Lost Telekinesis selection");
 if(leaf::Check_Mode_Grid_Points_PC(mode,1,target,0)||
    !leaf::Is_Telekinesis_Target_SO(engine::abilities::Resolve_Telekinesis(actor),actor,target))
  throw std::runtime_error("Lost Telekinesis target eligibility");
 unsigned cursor=0;
 if(trial.phase<3){
  const auto button=Pick_Ability_Button(13);
  if(!button.Widget||!leaf::Can_Perform_Object_Action_VN(actor,13,1,1)||
     (trial.phase&&button.Pixel!=trial.point))throw std::runtime_error("Telekinesis button unavailable");
  trial.point=button.Pixel;
 }else{
  if(Read<int>(hud,0x948)!=13||Read<int>(hud,0x940)!=1||!Read<unsigned char>(hud,0x928))
   throw std::runtime_error("No Telekinesis object reticle");
  if(trial.phase==3){
   float u=0,v=0;
   bool behind=false;
   leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(target)+0x78,&u,&v,&behind);
   u=std::round(u*1280);v=std::round(v*720);
   if(behind||!(u>=250&&u<=1250&&v>=70&&v<=490))
    throw std::runtime_error("Telekinesis target off screen");
   trial.point=MAKELPARAM(int(u),int(v));
  }
  float pixel[]{float(LOWORD(trial.point)),float(HIWORD(trial.point))},ground[4]{};
  void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(hit||Attack_Mouse_Pick(hud,pixel)!=target)throw std::runtime_error("Telekinesis pick changed");
  leaf::Screen_Terrain_Point_TA(mode,int(pixel[0]),int(pixel[1]),ground);
  cursor=unsigned(leaf::Determine_Interaction_Cursor_ZR(hud,target,ground,pixel,Read<void*>(hud,0x820),nullptr));
  if(cursor!=19&&cursor!=21&&cursor!=27)throw std::runtime_error("Invalid Telekinesis cursor");
 }
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const int before=queue->Count;
 if(trial.phase%3==0){
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,trial.point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(trial.point));
 }else{
  const bool down=trial.phase%3==1;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,trial.point);
 }
 const int added=queue->Count-before;
 std::fprintf(stderr,"Arena Telekinesis cast: frame=%u actor=%u target=%u step=%u pixel=%u,%u cursor=%u added=%d\n",
              frame,trial.actor,trial.target,trial.phase,unsigned(LOWORD(trial.point)),unsigned(HIWORD(trial.point)),cursor,added);
 if(trial.phase==5){
  auto* event=queue->Last;
  if(added!=1||!event||event->Type!=TacticalSpecialAbilityEventClass::kEventType||event->PlayerID!=1||
     Read<int>(event,0x250)!=13||Read<int>(event,0x4c)!=1||
     Read<unsigned>(event,0x50)!=trial.actor||Read<unsigned>(event,0x48)!=trial.target)
   throw std::runtime_error("Telekinesis object command mismatch");
  trial.height=height;
  std::fprintf(stderr,"Arena Telekinesis queued: frame=%u actor=%u target=%u mode=%d state=%d z=%.9g\n",
               frame,trial.actor,trial.target,Read<int>(event,0x24c),state,height);
 }else if(added)throw std::runtime_error("Early Telekinesis order");
 trial.edge=frame;trial.shown=renders;trial.tick=GetTickCount();++trial.phase;
 return false;
}

// Private FoC reader only. A position order cannot establish ability activation.
static bool Approach_Telekinesis_Target(void* mode,void* actor,unsigned renders){
 static Attack_Probe camera{};
 static unsigned step=0,edge=0,shown=0,ordered=0,subject=0x3fffff;
 static DWORD tick=0;
 static LPARAM point=0;
 static float destination[3]{};
 auto* registry=Read<void*>(mode,0x18);
 auto* hud=engine::ui::HUD_Field<void,0>();
 auto* bar=engine::ui::Peek_Command_Bar();
 const auto frame=Read<unsigned>(mode,0x10),id=Read<unsigned>(actor,0x50);
 const float x=Read<float>(actor,0x78),y=Read<float>(actor,0x7c);
 auto* ability=engine::abilities::Resolve_Telekinesis(actor);
 if(!ability)throw std::runtime_error("Missing Telekinesis ability");
 float range=1.e9f;
 void* target=nullptr;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!u||Read<int>(u,0x58)!=0||(Read<unsigned char>(u,0x3a0)&2)||!(Read<float>(u,0x5c)>0))continue;
  if(step&&Read<unsigned>(u,0x50)!=subject)continue;
  const auto* type=Attack_Type_Name(u);
  if(std::strcmp(type,"T2B_TANK")&&std::strcmp(type,"T4B_TANK"))continue;
  const float distance=std::hypot(Read<float>(u,0x78)-x,Read<float>(u,0x7c)-y);
  if(distance<range&&leaf::Is_Telekinesis_Target_SO(ability,actor,u)){target=u;range=distance;}
 }
 if(!target)throw std::runtime_error("Missing native Telekinesis target");
 const auto enemy=Read<unsigned>(target,0x50);
 const float tx=Read<float>(target,0x78),ty=Read<float>(target,0x7c);
 const bool visible=!leaf::Check_Mode_Grid_Points_PC(mode,1,target,0);
 if(frame%60==0)
  std::fprintf(stderr,"Arena Telekinesis route: frame=%u actor=%u x=%.9g y=%.9g hp=%.9g target=%u tx=%.9g ty=%.9g range=%.9g visible=%u\n",
               frame,id,x,y,Read<float>(actor,0x5c),enemy,tx,ty,range,unsigned(visible));
 if(!step&&range<=190&&visible){
  if(camera.Held)Pan_Attack_Camera(camera,0);
  const bool ready=leaf::Can_Perform_Object_Action_VN(actor,13,1,1);
  if(!ready||!Pick_Ability_Button(13).Widget)return false;
  force_trial.actor=id;force_trial.target=enemy;force_trial.contact=frame;
  std::fprintf(stderr,"Arena Telekinesis contact: frame=%u actor=%u source=%u target=%u type=%s x=%.9g y=%.9g tx=%.9g ty=%.9g hp=%.9g thp=%.9g range=%.9g visible=1 ready=1\n",
               frame,id,Read<unsigned>(actor,0x54),enemy,Attack_Type_Name(target),x,y,tx,ty,
               Read<float>(actor,0x5c),Read<float>(target,0x5c),range);
  engine::graphics::Request_Development_Stage_Capture();
  return true;
 }
 if(ordered&&frame<ordered+450)return false;
 if(edge&&(frame<=edge+2||renders<=shown+2||GetTickCount()-tick<85))return false;
 if(!step){
  if(!(range>0))return false;
  subject=enemy;
  destination[0]=tx+100.f*(x-tx)/range;
  destination[1]=ty+100.f*(y-ty)/range;
  destination[2]=Read<float>(target,0x80);
  float u=0,v=0;
  bool behind=false;
  leaf::Project_World_Point_BW(Read<void*>(mode,0x90),destination,&u,&v,&behind);
  u=std::round(u*1280);v=std::round(v*720);
  if(!std::isfinite(u)||!std::isfinite(v))throw std::runtime_error("Invalid vehicle projection");
  const unsigned key=behind||v>(camera.Held==VK_DOWN?340:440)?VK_DOWN:v<(camera.Held==VK_UP?230:115)?VK_UP:
                     u<(camera.Held==VK_LEFT?480:300)?VK_LEFT:u>(camera.Held==VK_RIGHT?890:1140)?VK_RIGHT:0;
  if(key){Pan_Attack_Camera(camera,key);return false;}
  if(camera.Held){Pan_Attack_Camera(camera,0);edge=frame;return false;}
  if(frame<=edge+9)return false;
  point=MAKELPARAM(int(u),int(v));
 }
 float ground[4]{};
 const bool found=Pick_Approach_Terrain(mode,hud,bar,destination[0],destination[1],step,point,ground);
 if(!found){
  if(step==2)throw std::runtime_error("Telekinesis approach terrain changed during click");
  step=0;return false;
 }
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const int before=queue->Count;
 if(!step){
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 }else SendMessageA(Current().Window,step==1?WM_RBUTTONDOWN:WM_RBUTTONUP,step==1?MK_RBUTTON:0,point);
 const int added=queue->Count-before;
 std::fprintf(stderr,"Arena Telekinesis move: frame=%u actor=%u target=%u step=%u pixel=%u,%u world=%.9g,%.9g,%.9g added=%d\n",
              frame,id,enemy,step,unsigned(LOWORD(point)),unsigned(HIWORD(point)),ground[0],ground[1],ground[2],added);
 if(step==2){
  auto* event=queue->Last;
  if(added!=1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=1)
   throw std::runtime_error("Hero approach rejected");
  auto* move=static_cast<MoveToPositionEventClass*>(event);
  if(!(std::hypot(move->PosX-ground[0],move->PosY-ground[1])<2))throw std::runtime_error("Hero destination changed");
  ordered=frame;
 }else if(added)throw std::runtime_error("Unexpected early hero movement event");
 step=(step+1)%3;edge=frame;shown=renders;tick=GetTickCount();
 return false;
}

// Matched FoC readers use the same Dantooine lane. One stays in the
// saved mode, the other clicks the HUD before advancing. Record the real
// move event and leave weapon acquisition to the normal targeting logic.
static bool Advance_Rocket_Tank(void* mode,void* actor,unsigned renders,bool active){
 static Attack_Probe camera{};
 static unsigned step=0,edge=0,shown=0,ordered=0;
 static DWORD tick=0;
 static LPARAM point=0;
 const auto frame=Read<unsigned>(mode,0x10);
 auto* registry=Read<void*>(mode,0x18);
 auto* hud=engine::ui::HUD_Field<void,0>();
 auto* bar=engine::ui::Peek_Command_Bar();
 const unsigned id=Read<unsigned>(actor,0x50);
 const float x=Read<float>(actor,0x78),y=Read<float>(actor,0x7c);
 if(ordered){
  if(frame%45==0||frame==ordered+650)
   std::fprintf(stderr,"Arena Rocket journey: frame=%u actor=%u active=%u x=%.9g y=%.9g\n",
                frame,id,unsigned(active),x,y);
  return frame>=ordered+650;
 }
 if(!bar||!hud||!Current().Input_Enabled||Modifiers())return false;
 int count=0;
 if(!Sole_Selection(registry,actor,count)||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor)))
  throw std::runtime_error("Lost heavy tank selection");
 if(edge&&(frame<=edge+2||renders<=shown+2||GetTickCount()-tick<85))return false;
 // Reproject after every pan, then verify the same terrain on each edge.
 constexpr float goal_x=1380,goal_y=1050;
 if(!step){
  float goal[]{goal_x,goal_y,5.f},u=0,v=0;
  bool behind=false;
  leaf::Project_World_Point_BW(Read<void*>(mode,0x90),goal,&u,&v,&behind);
  u=std::round(u*1280);v=std::round(v*720);
  if(!std::isfinite(u)||!std::isfinite(v))throw std::runtime_error("Invalid Rocket Attack projection");
  const unsigned key=behind||v>(camera.Held==VK_DOWN?340:440)?VK_DOWN:v<(camera.Held==VK_UP?230:115)?VK_UP:
                     u<(camera.Held==VK_LEFT?480:300)?VK_LEFT:u>(camera.Held==VK_RIGHT?890:1140)?VK_RIGHT:0;
  if(key!=camera.Held||frame%60==0)
   std::fprintf(stderr,"Arena Rocket pan: frame=%u actor=%u pixel=%.0f,%.0f key=%u\n",frame,id,u,v,key);
  if(key){Pan_Attack_Camera(camera,key);return false;}
  if(camera.Held){Pan_Attack_Camera(camera,0);edge=frame;return false;}
  if(frame<=edge+9)return false;
  point=MAKELPARAM(int(u),int(v));
 }
 float ground[4]{};
 const bool found=Pick_Approach_Terrain(mode,hud,bar,goal_x,goal_y,step,point,ground);
 if(!found){
  if(step)throw std::runtime_error("Rocket approach terrain changed");
  return false;
 }
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const int before=queue->Count;
 if(!step){
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 }else SendMessageA(Current().Window,step==1?WM_RBUTTONDOWN:WM_RBUTTONUP,step==1?MK_RBUTTON:0,point);
 const int added=queue->Count-before;
 std::fprintf(stderr,"Arena Rocket approach: frame=%u actor=%u step=%u active=%u pixel=%u,%u world=%.9g,%.9g,%.9g added=%d\n",
  frame,id,step,unsigned(active),unsigned(LOWORD(point)),unsigned(HIWORD(point)),ground[0],ground[1],ground[2],added);
 if(step==2){
  auto* event=queue->Last;
  if(added!=1||!event||event->Type!=MoveToPositionEventClass::kEventType||event->PlayerID!=0)
   throw std::runtime_error("Rocket approach rejected");
  auto* move=static_cast<MoveToPositionEventClass*>(event);
  if(!(std::hypot(move->PosX-ground[0],move->PosY-ground[1])<2))throw std::runtime_error("Rocket destination changed");
  ordered=frame;
  std::fprintf(stderr,"Arena Rocket order: frame=%u actor=%u from=%.9g,%.9g to=%.9g,%.9g\n",frame,id,x,y,move->PosX,move->PosY);
 }else if(added)throw std::runtime_error("Unexpected early movement event");
 ++step;edge=frame;shown=renders;tick=GetTickCount();
 return false;
}

// Private single-company encounter. Use the ordinary world pick, command bar,
// input bindings and scheduled event. Only the reader reverses the saved order.
bool Probe_Arena_Land_Toggle(void* mode,unsigned renders,bool reader,int ability){
 Trace_Suite_Definitions();
 static Attack_Probe camera{};
 static unsigned phase=0,edge=0,shown=0,stable=0,actor_id=0x3fffff;
 static LPARAM point=0;
 static DWORD tick=0;
 const unsigned frame=Read<unsigned>(mode,0x10);
 auto* registry=Read<void*>(mode,0x18);
 auto* hud=engine::ui::HUD_Field<void,0>();
 auto* bar=engine::ui::Peek_Command_Bar();
 const bool hunt=ability==6,spread=ability==7,rocket=ability==11,force=ability==13;
 static const auto contact=engine::development::Environment("EAW_FORK_ROCKET_CONTACT");
 const bool advance=rocket&&reader&&!contact.empty();
 if(!hunt&&!spread&&!rocket&&!force&&ability!=2)throw std::runtime_error("Invalid land toggle");
 const char* label=force?"Telekinesis":rocket?"Rocket":spread?"Spread":hunt?"Hunt":"Deploy";
 if(frame>(force?9000u:2200u))throw std::runtime_error(std::string(label)+" HUD timeout");
 void* actor=nullptr;
 unsigned pose=0;
 bool active=false,prior_orders=false;
 if(force){
  if(!reader||!engine::development::Background())throw std::runtime_error("Invalid Telekinesis reader");
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||Read<int>(u,0x58)!=1||(Read<unsigned char>(u,0x3a0)&2)||std::strcmp(Attack_Type_Name(u),"DARTH_VADER"))continue;
   if(actor||!(Read<float>(u,0x5c)>0)||!leaf::Has_Unit_Ability_VO(u,13)||!leaf::Has_Unit_Ability_VO(u,14))
    throw std::runtime_error("Unexpected Telekinesis caster");
   actor=u;
  }
  if(!actor||(actor_id!=0x3fffff&&actor_id!=Read<unsigned>(actor,0x50)))
   throw std::runtime_error("Lost Telekinesis caster");
  actor_id=Read<unsigned>(actor,0x50);
 }else if(spread){
  actor=Observe_Spread_Company(registry,frame,actor_id);
  if(!actor)throw std::runtime_error("Missing Spread Out actor");
  active=leaf::Is_Unit_Ability_Enabled_VU(actor,7,1)!=0;
 }else{
  const unsigned expected=hunt?5u:3u;
  const char* kind_name=rocket?"T4B_TANK":hunt?"T2B_TANK":"SPMAT_WALKER";
  if(rocket)rocket_trace=true;
  unsigned participants=0,ids[5]{};
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||Read<int>(u,0x58)!=((hunt||rocket)?0:1)||(Read<unsigned char>(u,0x3a0)&2)||
      std::strcmp(Attack_Type_Name(u),kind_name))continue;
   const unsigned id=Read<unsigned>(u,0x50);
   if(participants>=expected||!leaf::Has_Unit_Ability_VO(u,ability)||!(Read<float>(u,0x5c)>0))
    throw std::runtime_error(rocket?"Unexpected Rocket company":hunt?"Unexpected Hunt company":"Unexpected Deploy company");
   ids[participants++]=id;
  }
  if(participants!=expected)throw std::runtime_error(rocket?"Missing Rocket participant":hunt?"Missing Hunt participant":"Missing Deploy participant");
  std::sort(ids,ids+expected);
  if(actor_id==0x3fffff)actor_id=ids[0];
  if(ids[0]!=actor_id)throw std::runtime_error(rocket?"Rocket actor changed":hunt?"Hunt actor changed":"Deploy actor changed");
  for(unsigned i=0;i<expected;++i){
   auto id=ids[i];
   auto* unit=collision::Find_Object_By_Id(registry,id);
   auto* state=unit?Read<void*>(unit,0xa8):nullptr;
   if(!state)throw std::runtime_error(rocket?"Missing Rocket movement state":hunt?"Missing Hunt movement state":"Missing Deploy movement state");
   const unsigned kind=Read<unsigned>(state,0x48);
   const bool enabled=leaf::Is_Unit_Ability_Enabled_VU(unit,ability,1)!=0;
   if(rocket){
    if(id==actor_id){actor=unit;active=enabled;rocket_subject=id;}
    else if(enabled)throw std::runtime_error("Unselected heavy tank switched weapons");
    if(!phase||(!stable&&phase==6&&enabled!=reader)||frame%60==0){
     std::fprintf(stderr,"Arena Rocket state: frame=%u id=%u source=%u active=%u state=%u x=%.9g y=%.9g\n",
      frame,id,Read<unsigned>(unit,0x54),unsigned(enabled),kind,Read<float>(unit,0x78),Read<float>(unit,0x7c));
     if(id==actor_id)Observe_Rocket_Mounts(unit,frame,enabled);
    }
    continue;
   }
   if(hunt){
    auto* behavior=Slot<void*(*)(void*,int)>(unit,2)(unit,0x21);
    if(!behavior)throw std::runtime_error("Missing Hunt behavior");
    const int counter=Read<int>(behavior,0x3c);
    const bool orders=leaf::GameObjectClass_Has_Active_Orders_OI(unit);
    std::fprintf(stderr,"Arena Hunt state: frame=%u id=%u source=%u active=%u counter=%d state=%u orders=%u x=%.9g y=%.9g\n",
                 frame,id,Read<unsigned>(unit,0x54),unsigned(enabled),counter,kind,unsigned(orders),
                 Read<float>(unit,0x78),Read<float>(unit,0x7c));
    if(counter!=int(!enabled))throw std::runtime_error("Hunt counter mismatch");
    if(id==actor_id){
     actor=unit;active=enabled;
     hunt_trace.Mode=mode;hunt_trace.Actor=unit;
     prior_orders=orders;
    }else if(enabled)throw std::runtime_error("Unselected tank hunting");
    continue;
   }
   std::fprintf(stderr,"Arena Deploy state: frame=%u id=%u source=%u active=%u state=%u busy=%u\n",
                frame,id,Read<unsigned>(unit,0x54),unsigned(enabled),kind,unsigned(Read<unsigned char>(state,0x2b3)));
   if(id==actor_id){actor=unit;pose=kind;active=enabled;}
   else if(enabled||kind==24||kind==25)throw std::runtime_error("Unselected walker deployed");
  }
 }
 if(hunt&&!reader&&phase<6&&prior_orders){
  if(phase)throw std::runtime_error("Hunt actor received other orders");
  return false;
 }
 if(advance&&phase==7){
  if(active!=(contact=="active"))throw std::runtime_error("Unexpected heavy tank weapon reversal");
  if(!Advance_Rocket_Tank(mode,actor,renders,active))return false;
  std::fprintf(stderr,"Arena Rocket complete: frame=%u actor=%u since=%u active=%u\n",frame,actor_id,stable,unsigned(active));
  rocket_trace=false;
  return true;
 }
 if((hunt||spread||rocket)&&phase==6){
  if(frame>edge+300)throw std::runtime_error("Land toggle did not settle");
  if(active==reader){
   if(stable)throw std::runtime_error("Land toggle reversed without input");
   return false;
  }
  if(!stable){stable=frame;engine::graphics::Request_Development_Stage_Capture();}
  if(frame<stable+(reader?30u:120u))return false;
  if(advance){phase=7;return false;}
  std::fprintf(stderr,"Arena %s complete: frame=%u actor=%u since=%u active=%u\n",label,frame,actor_id,stable,unsigned(active));
  if(rocket)rocket_trace=false;
  if(hunt)hunt_trace={};
  return true;
 }
 if(phase==6){
  if(frame>edge+360)throw std::runtime_error("Deploy movement transition did not finish");
  // Update_Walk_Locomotor_YZ finishes undeployment (26) in state 0.
  // State 22 belongs to the inactive landing path, absent after this reload.
  const bool done=reader?(!active&&pose==0):(active&&pose==25);
  if(!done){stable=0;return false;}
  if(!stable){stable=frame;engine::graphics::Request_Development_Stage_Capture();}
  if(frame<stable+30)return false;
  std::fprintf(stderr,"Arena Deploy complete: frame=%u actor=%u since=%u active=%u state=%u\n",
               frame,actor_id,stable,unsigned(active),pose);
  return true;
 }
 if(!force&&active!=reader)throw std::runtime_error(std::string(label)+" unexpected state before input");
 if(!hud||!bar||!Current().Input_Enabled||Modifiers())return false;
 if(force&&!phase&&!edge){
  POINT current{};
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int count=queue->Count;
  const auto window=Current().Window;
  if(!window||!Read_Background_Pointer(window,current))throw std::runtime_error("Missing hero background pointer");
  const auto center=MAKELPARAM(640,360);
  SendMessageA(window,WM_MOUSEMOVE,0,center);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(center));
  if(!Read_Background_Pointer(window,current)||current.x!=640||current.y!=360||queue->Count!=count)
   throw std::runtime_error("Hero pointer move failed");
  edge=frame;return false;
 }
 // A restored hunting tank can leave the pick area within six updates.
 // Keep the same pixel and require a fresh update and render for each edge.
 const bool moving_pick=hunt&&reader&&phase<3;
 if(phase){
  if(moving_pick){
   if(frame<=edge||renders<=shown)return false;
  }else if(frame<=edge+2||renders<=shown+2||GetTickCount()-tick<85)return false;
 }
 auto pick=[&](float x,float y){
  float pixel[]{x,y};void* hit=nullptr;void* token=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  if(hit)return false;
  auto* picked=leaf::Pick_Object_At_Point_SO(hud,pixel,&token);
  if(picked==actor)return true;
  return spread&&picked&&Read<void*>(picked,0x2b0)==actor&&!std::strcmp(Attack_Type_Name(picked),"SQUAD_STORMTROOPER");
 };
 Defend_Button button{};
 if(!phase){
  float x=0,y=0;
  bool behind=false;
  leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(actor)+0x78,&x,&y,&behind);
  float pt[]{std::round(x*1280),std::round(y*720)};
  if(!std::isfinite(pt[0])||!std::isfinite(pt[1]))throw std::runtime_error(std::string(label)+" invalid projection");
  // Near the restored projection plane both horizontal calibration samples can
  // drift right. Use the fixed land view and reproject after each bound input.
  // Keep a held pan going past the pick boundary. On the restored EaW
  // map, releasing at the edge repeatedly moved the walker back outside.
  const unsigned key=behind||pt[1]>(camera.Held==VK_DOWN?330:450)?VK_DOWN:
                     pt[1]<(camera.Held==VK_UP?220:105)?VK_UP:
                     pt[0]<(camera.Held==VK_LEFT?470:300)?VK_LEFT:
                     pt[0]>(camera.Held==VK_RIGHT?980:1180)?VK_RIGHT:0;
  if(key!=camera.Held||frame%60==0)
   std::fprintf(stderr,"Arena %s aim: frame=%u actor=%u pixel=%.0f,%.0f behind=%u key=%u\n",
                label,frame,actor_id,pt[0],pt[1],unsigned(behind),key);
  if(key){Pan_Attack_Camera(camera,key);return false;}
  if(camera.Held){Pan_Attack_Camera(camera,0);edge=frame;return false;}
  if(frame<edge+10)return false;
  if(force){
   static float anchor[2]{};
   static unsigned since=0,last_render=0;
   if(!since||since<=edge||std::fabs(pt[0]-anchor[0])>1.f||std::fabs(pt[1]-anchor[1])>1.f){
    anchor[0]=pt[0];anchor[1]=pt[1];since=frame;last_render=renders;return false;
   }
   if(frame-since<10||renders-last_render<6)return false;
  }
  point=0;
  for(int radius=0;!point&&radius<=24;radius+=4)
   for(int dx=-radius;!point&&dx<=radius;dx+=4)
    for(int dy=-radius;!point&&dy<=radius;dy+=4){
     const float u=pt[0]+dx,v=pt[1]+dy;
     const float margin=moving_pick?4.f:2.f;
     if(pick(u,v)&&pick(u-margin,v)&&pick(u+margin,v)&&pick(u,v-margin)&&pick(u,v+margin))
      point=MAKELPARAM(int(u),int(v));
    }
  if(!point)return false;
 }else if(phase<3){
  if(!pick(float(LOWORD(point)),float(HIWORD(point)))){
   if((moving_pick||spread)&&phase==2)SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   throw std::runtime_error(std::string(label)+" lost unit under cursor");
  }
 }else{
  int count=0;
  const bool selected=spread?Spread_Selection(registry,actor,count,frame,phase):Sole_Selection(registry,actor,count);
  if(!selected||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor))){
   if(spread&&(frame==edge+4||frame==edge+45))
    std::fprintf(stderr,"Arena Spread selection: frame=%u actor=%u count=%d flag=%u\n",
                 frame,actor_id,count,unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor))));
   if(frame>edge+45)throw std::runtime_error(std::string(label)+" wrong selection");
   return false;
  }
  if(force)return Approach_Telekinesis_Target(mode,actor,renders);
  if(advance&&contact=="active"&&phase==3){
   if(frame<edge+40)return false;
   stable=frame;phase=7;return false;
  }
  if(!leaf::Can_Perform_Object_Action_VN(actor,ability,!reader,!reader)){
   if(frame>edge+180)throw std::runtime_error(std::string(label)+" unavailable");
   return false;
  }
  button=Pick_Ability_Button(ability);
  if(phase==3){
   if(!button.Widget){
    if(frame>edge+120)throw std::runtime_error(std::string(label)+" missing button");
    return false;
   }
   point=button.Pixel;
  }else if(!button.Widget||button.Pixel!=point)throw std::runtime_error(std::string(label)+" button moved");
 }
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const int before=queue->Count;
 if(phase%3==0){
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 }else{
  const bool down=phase%3==1;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,point);
 }
 std::fprintf(stderr,"Arena %s input: frame=%u actor=%u phase=%u x=%u y=%u widget=%s slot=%d sole=%u eligible=%u added=%d\n",
              label,frame,actor_id,phase,unsigned(LOWORD(point)),unsigned(HIWORD(point)),button.Widget?button.Name:"world",
              button.SlotIndex,unsigned(phase>=3),unsigned(phase>=3),queue->Count-before);
 std::fflush(stderr);
 edge=frame;shown=renders;tick=GetTickCount();++phase;
 return false;
}

// Read the selection list, not merely the display flag. The event dispatcher
// reports the actual recipients separately after the HUD publishes an order.
static void Observe_Lure_Selection(void* registry,unsigned frame,unsigned wing,const unsigned (&members)[5],
                                   unsigned expected){
 auto* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),0);
 const auto count=list?Read<int>(list,0x30):0;
 std::fprintf(stderr,"Arena Lure selection: frame=%u team=%u count=%d\n",frame,wing,count);
 if(count<1||count>6)throw std::runtime_error("Missing or mixed Lure selection");
 auto* head=reinterpret_cast<const char*>(list)+8;
 auto* node=Read<const void*>(head,8);
 unsigned seen=0;
 for(int i=0;i<count;++i){
  if(!node||node==head||!Read<char*>(node,0x18))throw std::runtime_error("Truncated Lure selection");
  auto* unit=Read<char*>(node,0x18)-0x18;
  const auto key=Read<unsigned>(unit,0x50);
  unsigned bit=key==wing?1u:0u;
  for(unsigned k=0;k<5;++k)if(key==members[k])bit=2u<<k;
  const auto flag=::gameobject::Has_Selection_Flag(reinterpret_cast<GameObjectClass*>(unit));
  std::fprintf(stderr,"Arena Lure selected: frame=%u index=%d id=%u flag=%u\n",frame,i,key,unsigned(flag));
  if(!flag||!(expected&bit)||(seen&bit)||Read<int>(unit,0x58)!=0||collision::Find_Object_By_Id(registry,key)!=unit)
   throw std::runtime_error("Wrong Lure selection member");
  seen|=bit;
  node=Read<const void*>(node,8);
 }
 if(node!=head||seen!=expected)throw std::runtime_error("Incomplete Lure team selection");
}

static void Observe_Lure_Clock(void* unit,unsigned frame){
 auto* behavior=static_cast<GameObjectClass*>(unit)->Get_Interface(0x46);
 auto* clock=behavior?Read<void*>(behavior,0x28):nullptr;
 auto* timers=clock?Read<void*>(clock,0x1e8):nullptr;
 auto* pack=Read<void*>(unit,0x1d8);
 if(!timers||clock!=unit||!pack)throw std::runtime_error("Missing individual Lure clock or pack");
 std::fprintf(stderr,"Arena Lure clock: frame=%u id=%u active=%u timer=%d total=%d pulses=%d next=%d\n",
              frame,Read<unsigned>(unit,0x50),unsigned(leaf::Is_Unit_Ability_Enabled_VU(unit,10,1)!=0),
              Read<int>(timers,8+4*10),Read<int>(timers,0x13c+4*10),Read<int>(pack,8),Read<int>(pack,0xc));
}

static void Observe_Lure_HUD(unsigned frame){
 auto* motion=engine::camera::Motion_Field<>();
 const auto button=Pick_Ability_Button(10);
 std::fprintf(stderr,"Arena Lure view: frame=%u cinematic=%u mode=%d button=%s\n",
              frame,unsigned(Read<unsigned char>(motion,0x34a)),Read<int>(motion,0x37c),
              button.Widget?button.Name:"-");
 if(button.Widget)return;
 for(const auto& entry:engine::ui::Named_Metadata()){
  auto* widget=entry.Binding;
  if(!widget||std::strncmp(entry.Name,"special_button_",15))continue;
  const auto ability=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0);
  const bool hidden=leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget));
  if(!hidden||ability==10)
   std::fprintf(stderr,"Arena Lure widget: frame=%u name=%s ability=%llu hidden=%u\n",
                frame,entry.Name,ability,unsigned(hidden));
 }
}

static void Probe_Lure_Button(void* registry,unsigned frame,unsigned contact,unsigned wing,
                              const unsigned (&members)[5],unsigned expected,bool click,bool early=false){
 static LPARAM point=0;
 static void* widget=nullptr;
 const auto elapsed=frame-contact;
 if(elapsed!=0&&elapsed!=4&&elapsed!=8)return;
 Observe_Lure_Selection(registry,frame,wing,members,expected);
 if(!engine::ui::Peek_Command_Bar()||!Current().Input_Enabled||Modifiers())
  throw std::runtime_error("Lure HUD unavailable");
 Observe_Lure_HUD(frame);
 const auto button=Pick_Ability_Button(10);
 if(!button.Widget||(elapsed&&(button.Pixel!=point||widget!=button.Widget)))
  throw std::runtime_error("Missing or changed Lure button");
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const auto before=queue->Count;
 if(elapsed==0){
  point=button.Pixel;widget=button.Widget;
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
 }else if(click){
  const bool down=elapsed==4;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,point);
 }
 const int added=queue->Count-before;
 std::fprintf(stderr,"Arena Lure HUD: frame=%u click=%u edge=%s widget=%s x=%u y=%u added=%d\n",
              frame,unsigned(click),elapsed==0?"hover":elapsed==4?"press":"release",
              button.Name,unsigned(LOWORD(point)),unsigned(HIWORD(point)),added);
 std::fflush(stderr);
 if(added!=int(click&&!early&&elapsed==8))throw std::runtime_error("Wrong Lure HUD event count");
}

static void Queue_Lure_Selection(unsigned actor){
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
 select->PlayerID=0;select->Field_244=1;select->Entries_48[0]=actor;
 const auto before=queue->Count;
 if(!leaf::Add_Outgoing_Event_SL(queue,select)||queue->Count!=before+1||queue->Last!=select)
  throw std::runtime_error("Lure selection rejected");
}

static void Queue_Lure_Move(unsigned frame,unsigned actor,float x,float y,const char* label){
 Queue_Lure_Selection(actor);
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const auto before=queue->Count;
 auto* order=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
 order->PlayerID=0;order->PosX=x;order->PosY=y;order->PosZ=0.f;
 if(!leaf::Add_Outgoing_Event_SL(queue,order)||queue->Count!=before+1||queue->Last!=order)
  throw std::runtime_error("Lure move rejected");
 std::fprintf(stderr,"Arena Lure %s: frame=%u actor=%u x=%.9g y=%.9g\n",label,frame,actor,x,y);
}

// A separate FoC reader. No writes to combat state, ability flags or clocks.
bool Probe_Arena_Lure_Cycle(void* mode,unsigned elapsed,unsigned team,unsigned original,
                            const unsigned (&fighters)[5],unsigned count,const char* route){
 auto* registry=Read<void*>(mode,0x18);
 const auto frame=Read<unsigned>(mode,0x10);
 auto* wing=collision::Find_Object_By_Id(registry,team);
 if(!wing||Read<int>(wing,0x58)!=0||(Read<unsigned char>(wing,0x3a0)&2)||std::strcmp(Attack_Type_Name(wing),"TEAM"))
  throw std::runtime_error("Lost Lure squadron");
 auto* old=collision::Find_Object_By_Id(registry,original);
 const bool present=old&&!(Read<unsigned char>(old,0x3a0)&2);
 std::fprintf(stderr,"Arena Lure cycle: frame=%u team=%u x=%.9g y=%.9g original=%u present=%u\n",
              frame,team,Read<float>(wing,0x78),Read<float>(wing,0x7c),original,unsigned(present));
 const bool reserve=!std::strcmp(route,"reserve");
 if(elapsed==1&&!reserve&&std::strcmp(route,"hold")){
  const bool west=!std::strcmp(route,"west");
  Queue_Lure_Move(frame,team,west?-3800.f:-3020.f,west?800.f:-2300.f,"return");
 }
 // The active slot was written 52 updates after the first release.
 constexpr unsigned expiry=480-52,ready=expiry+45*30,hover=ready+15;
 if(elapsed==expiry||elapsed==ready||elapsed==hover+9)
  engine::graphics::Request_Development_Stage_Capture();
 // Exercise the disabled HUD button with 37 updates still on the clock.
 // The normal mouse path must reject the release without adding an event.
 if(reserve){
  constexpr unsigned retry=ready-60;
  if(elapsed==retry){
   Queue_Lure_Selection(team);
   std::fprintf(stderr,"Arena Lure retry: frame=%u team=%u\n",frame,team);
  }
  if(elapsed>=retry+15&&elapsed<=retry+23)
   Probe_Lure_Button(registry,frame,frame-elapsed+retry+15,team,fighters,(2u<<count)-1,true,true);
 }
 if(elapsed==ready){
  Queue_Lure_Selection(team);
  std::fprintf(stderr,"Arena Lure reselect: frame=%u team=%u\n",frame,team);
 }
 if(elapsed>=hover&&elapsed<=hover+8)
  Probe_Lure_Button(registry,frame,frame-elapsed+hover,team,fighters,(2u<<count)-1,true);
 return elapsed>=hover+8+32;
}

// Reader-only approach. Both arms issue the same selection and movement events.
// Keep the order target separate from the combatant's current firing target.
bool Probe_Arena_Lure_Approach(void* mode,bool foc,bool at_load){
 constexpr unsigned none=0x3fffff;
 static unsigned start=0,cruiser=none,wing=none,enemy=none,follow=0,contact=0;
 static unsigned friends[5]{},opponents[7]{};
 auto* registry=Read<void*>(mode,0x18);
 const auto frame=Read<unsigned>(mode,0x10);
 auto id=[](const void* unit){return unit?Read<unsigned>(unit,0x50):0x3fffffu;};
 auto find=[&](unsigned key)->void*{
  auto* unit=collision::Find_Object_By_Id(registry,key);
  return unit&&!(Read<unsigned char>(unit,0x3a0)&2)?unit:nullptr;
 };
 auto move=[&](unsigned actor,float x,float y){Queue_Lure_Move(frame,actor,x,y,"move");};
 // Bind the actual saved squadron before any update can introduce other
 // fighters of the same type. Never let a later arrival replace a member.
 if(at_load){
  if(wing!=none||enemy!=none)throw std::runtime_error("Repeated Lure restore");
  unsigned a=0,t=0,hulls=0;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||(Read<unsigned char>(unit,0x3a0)&2))continue;
   const auto owner=Read<int>(unit,0x58);
   const auto* name=Attack_Type_Name(unit);
   if(owner==0&&!std::strcmp(name,"CALAMARI_CRUISER")){
    ++hulls;if(id(unit)<cruiser)cruiser=id(unit);
    continue;
   }
   const bool rebel=owner==0&&!std::strcmp(name,"A-WING");
   if(!rebel&&(owner!=1||std::strcmp(name,"TIE_FIGHTER")))continue;
   // A later save can already include station fighters without a campaign source.
   if(!rebel&&Read<unsigned>(unit,0x54)==none){
    std::fprintf(stderr,"Arena Lure unsourced: frame=%u id=%u parent=%u\n",
                 frame,id(unit),id(Read<void*>(unit,0x2b0)));
    continue;
   }
   auto* parent=Read<void*>(unit,0x2b0);
   std::fprintf(stderr,"Arena Lure restored: frame=%u id=%u owner=%d parent=%u source=%u\n",
                frame,id(unit),owner,id(parent),Read<unsigned>(unit,0x54));
   auto& team=rebel?wing:enemy;
   if(!parent||Read<int>(parent,0x58)!=owner||(team!=none&&team!=id(parent))||
      (rebel?a>=5:t>=7))throw std::runtime_error("Unexpected Lure fighter formation");
   team=id(parent);
   if(rebel)friends[a++]=id(unit);else opponents[t++]=id(unit);
  }
  if(hulls!=2||a!=5||t!=7||!find(wing)||!find(enemy))throw std::runtime_error("Incomplete Lure fleet");
  return false;
 }
 if(!start){
  if(wing==none||enemy==none)throw std::runtime_error("Missing restored Lure squadron");
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||Read<int>(unit,0x58)!=1||
      std::strcmp(Attack_Type_Name(unit),"TIE_FIGHTER"))continue;
   bool saved=false;
   for(auto key:opponents)saved|=key==id(unit);
   if(!saved)std::fprintf(stderr,"Arena Lure additional: frame=%u id=%u parent=%u source=%u\n",
                          frame,id(unit),id(Read<void*>(unit,0x2b0)),Read<unsigned>(unit,0x54));
  }
  for(auto key:opponents){
   auto* unit=find(key);
   if(!unit||id(Read<void*>(unit,0x2b0))!=enemy)throw std::runtime_error("Restored TIE membership changed");
  }
  for(auto key:friends){
   auto* unit=find(key);
   if(!unit||id(Read<void*>(unit,0x2b0))!=wing)throw std::runtime_error("Restored A-wing membership changed");
  }
  Trace_Suite_Definitions();
  start=frame;
  std::fprintf(stderr,"Arena Lure start: frame=%u cruiser=%u squadron=%u enemy=%u\n",start,cruiser,wing,enemy);
 }
 // A separate activation from the same opening save keeps the squadron
 // at its deployment point. Only the matched combat arms measure diversion.
 static const bool reserve=engine::development::Environment("EAW_FORK_LURE_CYCLE")=="reserve";
 if(reserve){
  if(!foc||engine::development::Environment("EAW_FORK_LURE_CLICK")!="1")
   throw std::runtime_error("Invalid reserve Lure reader");
  if(frame==start){
   Queue_Lure_Selection(wing);
   std::fprintf(stderr,"Arena Lure reserve: frame=%u team=%u\n",frame,wing);
  }
  if(frame<start+30)return false;
  if(!contact){
   contact=frame;
   engine::graphics::Request_Development_Stage_Capture();
  }
 }else if(!contact&&(frame-start)%10)return false;
 auto* hull=find(cruiser);
 if(!hull||!find(wing)||!find(enemy)){
  std::fprintf(stderr,"Arena Lure lost: frame=%u cruiser=%u wing=%u enemy=%u\n",
               frame,unsigned(hull!=nullptr),unsigned(find(wing)!=nullptr),unsigned(find(enemy)!=nullptr));
  throw std::runtime_error("Lost Lure approach participant");
 }
 bool engaged=false,in_range=false;
 auto sample=[&](unsigned key,bool imperial){
  auto* unit=find(key);
  if(!unit)return false;
  auto* combat=Read<void*>(unit,0xf0);
  const auto firing=id(combat?Read<void*>(combat,8):nullptr);
  const auto target=imperial?id(leaf::Find_Attached_Target_BQ(unit,nullptr)):none;
  engaged|=imperial&&(target==cruiser||firing==cruiser);
  std::fprintf(stderr,"Arena Lure sample: frame=%u id=%u parent=%u source=%u x=%.9g y=%.9g z=%.9g target=%u firing=%u\n",
               frame,key,id(Read<void*>(unit,0x2b0)),Read<unsigned>(unit,0x54),Read<float>(unit,0x78),
               Read<float>(unit,0x7c),Read<float>(unit,0x80),target,firing);
  return firing==cruiser&&target==cruiser;
 };
 sample(cruiser,false);sample(wing,false);sample(enemy,true);
 for(auto key:friends)sample(key,false);
 for(auto key:opponents){
  const bool attacking=sample(key,true);
  auto* tie=find(key);
  if(!tie||!attacking)continue;
  for(auto other:friends){
   auto* fighter=find(other);
   if(!fighter)continue;
   // Match Update_Proximity_Attacks_AAA, including altitude. Require
   // this individual fighter to have the cruiser as both target IDs.
   const float point[]={Read<float>(fighter,0x78),Read<float>(fighter,0x7c),Read<float>(fighter,0x80)};
   const double distance2=gameobject::Get_Squared_Distance_To_Point(static_cast<GameObjectClass*>(tie),point);
   if(distance2<=350.f*350.f){
    in_range=true;
    std::fprintf(stderr,"Arena Lure pair: frame=%u tie=%u wing=%u distance2=%.17g\n",
                 frame,key,other,distance2);
   }
  }
 }
 // Fixed map waypoints from the passive saves. No enemy command.
 if(!reserve&&frame==start)move(cruiser,foc?-500.f:-900.f,foc?850.f:-100.f);
 // On EaW the patrol can pass the cruiser before the squadron arrives.
 // Move the A-wings earlier but still require both targets and 3D contact.
 const unsigned approach_delay=foc?2200u:1100u;
 if(!reserve&&!follow&&frame>start&&(engaged||frame-start>=approach_delay)){
  // Meet at the cruiser waypoint. Its position at acquisition is stale by arrival.
  move(wing,foc?-500.f:-900.f,foc?850.f:-100.f);
  follow=frame;
 }
 if(!contact&&follow&&engaged&&in_range){
  contact=frame;
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(follow&&frame==follow+30){
  Observe_Lure_Selection(registry,frame,wing,friends,0x3fu);
  Observe_Lure_HUD(frame);
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(!contact){
  if(frame==start+30){
   const auto defend=Pick_Ability_Button(1);
   std::fprintf(stderr,"Arena Lure cruiser HUD: frame=%u button=%s\n",frame,defend.Widget?defend.Name:"-");
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(frame-start>=3900)throw std::runtime_error("No Lure approach contact");
  return false;
 }
 static const bool click=engine::development::Environment("EAW_FORK_LURE_CLICK")=="1";
 // In FoC one saved A-wing can be lost on approach. Bind the surviving
 // formation at contact using both the team interface and the restored IDs.
 // Bit zero identifies the team, bits 1..5 identify the five saved fighters.
 static unsigned formation=0;
 auto* team=static_cast<GameObjectClass*>(find(wing))->Get_Interface(0x16);
 const auto count=team?collision::Interface_Member_Count(team):0;
 if(count!=5&&!(foc&&count==4))throw std::runtime_error("Incomplete Lure contact team");
 unsigned present=1;
 for(int j=0;j<count;++j){
  auto* unit=collision::Interface_Member_At(team,j);
  unsigned bit=0;
  for(unsigned k=0;k<5;++k)if(id(unit)==friends[k])bit=2u<<k;
  if(!bit||(present&bit)||unit!=find(id(unit))||id(Read<void*>(unit,0x2b0))!=wing||Read<int>(unit,0x58)!=0)
   throw std::runtime_error("Wrong Lure contact member");
  present|=bit;
 }
 if(frame==contact)formation=present;
 if(present!=formation)throw std::runtime_error("Lure formation changed during observation");
 for(unsigned k=0;k<5;++k){
  auto* fighter=find(friends[k]);
  if(bool(fighter)!=bool(present&(2u<<k)))throw std::runtime_error("Inconsistent Lure registry");
  if(fighter)Observe_Lure_Clock(fighter,frame);
  else if(frame==contact)std::fprintf(stderr,"Arena Lure absent: frame=%u team=%u id=%u\n",frame,wing,friends[k]);
 }
 Probe_Lure_Button(registry,frame,contact,wing,friends,present,click);
 if(frame-contact<60)return false;
 std::fprintf(stderr,"Arena Lure end: frame=%u follow=%u contact=%u\n",frame,follow,contact);
 return true;
}

// The simultaneous-save test uses two independently picked HUD recipients.
bool Probe_Arena_Pair(void* mode,unsigned updates,unsigned renders,unsigned gunboat,unsigned cruiser){
 static unsigned which=0,phase=0,edge=0,shown=0,ids[2]{};
 static DWORD tick=0;
 static LPARAM point=0;
 auto* registry=Read<void*>(mode,0x18);
 const auto frame=Read<unsigned>(mode,0x10);
 if(frame<220)return false;
 if(frame>1900)throw std::runtime_error("Arena HUD actors did not overlap");
 const unsigned sources[]{gunboat,cruiser};
 const char* names[]{"CORELLIAN_GUNBOAT","CALAMARI_CRUISER"};
 const int abilities[]{9,1};
 if(!ids[0]){
  for(int i=0;i<Read<int>(registry,0x68);++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2))continue;
   for(int j=0;j<2;++j)if(Read<unsigned>(unit,0x54)==sources[j]&&!std::strcmp(Attack_Type_Name(unit),names[j])){
    if(ids[j]||!leaf::Has_Unit_Ability_VO(unit,abilities[j]))throw std::runtime_error("Invalid arena pair");
    ids[j]=Read<unsigned>(unit,0x50);
   }
  }
  if(!ids[0]||!ids[1])throw std::runtime_error("Arena pair is not deployed");
 }
 auto* actor=collision::Find_Object_By_Id(registry,ids[which]);
 auto* hud=engine::ui::HUD_Field<void,0>();
 auto* bar=engine::ui::Peek_Command_Bar();
 const int ability=abilities[which];
 if(!actor||Read<unsigned>(actor,0x54)!=sources[which]||Read<int>(actor,0x58)!=0||
    (Read<unsigned char>(actor,0x3a0)&2))throw std::runtime_error("Lost arena HUD actor");
 if(!hud||!bar||!Current().Input_Enabled||Modifiers())return false;
 auto stamp=[&](){edge=frame;shown=renders;tick=GetTickCount();++phase;};
 auto hover=[&](LPARAM pos){
  point=pos;
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));stamp();
 };
 auto pick=[&](float x,float y){
  float pixel[]{x,y};void* hit=nullptr;void* token=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  return !hit&&leaf::Pick_Object_At_Point_SO(hud,pixel,&token)==actor;
 };
 if(phase==0){
  Fleet_View_Ready(mode,updates,true,ids[which],true,false,true,names[which]);
  if(Fleet_Navigation().Held)return false;
  float x=0,y=0;
  if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(actor)+0x78,&x,&y,nullptr))return false;
  for(int r:{0,5,10,16,24,32})for(int dx:{0,-1,1})for(int dy:{0,-1,1}){
   const float u=std::round(x*1280)+dx*r,v=std::round(y*720)+dy*r;
   if(u>=230&&u<1260&&v>=70&&v<500&&pick(u,v)){
    hover(MAKELPARAM(int(u),int(v)));return false;
   }
  }
  return false;
 }
 if(renders<=shown+2||GetTickCount()-tick<85)return false;
 if(phase<=2){
  const bool down=phase==1;
  if(down&&!pick(float(LOWORD(point)),float(HIWORD(point)))){phase=0;return false;}
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,point);
  stamp();return false;
 }
 int count=0;
 if(!Sole_Selection(registry,actor,count)||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor))){
  if(frame>edge+60)throw std::runtime_error("Wrong arena HUD selection");
  return false;
 }
 const bool active=leaf::Is_Unit_Ability_Enabled_VU(actor,ability,1)!=0;
 if(phase<6){
  if(active||Target_Test().Cooldown(actor,ability))throw std::runtime_error("Arena ability already active or cooling");
  const auto button=Pick_Ability_Button(ability);
  if(phase==3){
   if(button.Widget)hover(button.Pixel);
   return false;
  }
  if(!button.Widget||button.Pixel!=point)throw std::runtime_error("Lost arena ability button");
  const bool down=phase==4;
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const int before=queue->Count;
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,point);
  std::fprintf(stderr,"Arena HUD: frame=%u actor=%u ability=%d down=%u added=%d\n",
               frame,ids[which],ability,unsigned(down),queue->Count-before);
  stamp();return false;
 }
 if(!active||Target_Test().Cooldown(actor,ability)<=0){
  if(frame>edge+30)throw std::runtime_error("Arena HUD activation not observed");
  return false;
 }
 if(!which){which=1;phase=0;return false;}
 auto* first=collision::Find_Object_By_Id(registry,ids[0]);
 if(!first||!leaf::Is_Unit_Ability_Enabled_VU(first,9,1)||Target_Test().Cooldown(first,9)<=0)
  throw std::runtime_error("No simultaneous arena abilities");
 return true;
}

void Probe_Defend_Cycle(void* mode,unsigned updates,unsigned renders,unsigned first,unsigned second){
 auto& s=defend_cycle;
 if(s.Done)return;
 auto* registry=Read<void*>(mode,0x18);
 const unsigned frame=Read<unsigned>(mode,0x10);
 if(!s.Registered){
  Trace_Suite_Definitions();
  s.Sources[0]=first;s.Sources[1]=second;
  for(int i=0;i<Read<int>(registry,0x68);++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned>(unit,0x3a0)&2)||std::strcmp(Attack_Type_Name(unit),"CALAMARI_CRUISER"))continue;
   for(int j=0;j<2;++j)if(Read<unsigned>(unit,0x54)==s.Sources[j]){
    if(s.Ids[j])throw std::runtime_error("Ambiguous tactical Defend source");
    s.Ids[j]=Read<unsigned>(unit,0x50);
   }
  }
  if(!s.Ids[0]||!s.Ids[1]||s.Ids[0]==s.Ids[1])throw std::runtime_error("Missing tactical Defend pair");
  s.Registered=true;
  std::fprintf(stderr,"Fork cycle start: frame=%u actor=%u control=%u\n",frame,s.Ids[0],s.Ids[1]);
 }
 if(frame==s.Last)return;
 s.Last=frame;
 const bool contact=Defend_Contact::Enabled();
 static const bool writer=engine::development::Background()&&engine::development::Environment("EAW_FORK_DEFEND_SAVE")=="1";
 if(writer&&contact)throw std::runtime_error("Defend writer needs the isolated HUD cycle");
 static const bool resumed=engine::development::Background()&&engine::development::Environment("EAW_FORK_DEFEND_LOAD")=="1";
 if(frame>(contact?9800u:resumed?5400u:writer?3600u:2500u))throw std::runtime_error("Defend HUD cycle timed out");
 void* actor=nullptr;
 int timer=0,enabled=0;
 for(int j=0;j<2;++j){
  auto* unit=collision::Find_Object_By_Id(registry,s.Ids[j]);
  if(s.Index(unit)!=j||Read<int>(unit,0x58)!=0||(Read<unsigned>(unit,0x3a0)&2)||
     !leaf::Has_Unit_Ability_VO(unit,1))throw std::runtime_error("Defend cohort lost a cruiser or ability");
  const bool active=leaf::Is_Unit_Ability_Enabled_VU(unit,1,1)!=0;
  const int remaining=Target_Test().Cooldown(unit,1);
  if(j==0){actor=unit;timer=remaining;enabled=active;}
  auto* combat=Read<void*>(unit,0xf0);
  auto* shield=Slot<void*(*)(void*,int)>(unit,2)(unit,0x10);
  if(!combat||!shield||Read<void*>(shield,0x28)!=unit)throw std::runtime_error("Defend shield owner changed");
  std::fprintf(stderr,"Fork cycle clock: frame=%u id=%u active=%u timer=%d next=%d period=%d shield=%.9g energy=%.9g hull=%.9g storm=%d\n",
       frame,s.Ids[j],unsigned(active),remaining,Read<int>(shield,0x30),Read<int>(shield,0x34),
       Read<float>(combat,0xfc),Read<float>(combat,0xf8),Read<float>(unit,0x5c),Read<int>(combat,0x100));
  if(contact){
   const bool limited108=leaf::Ratio_108_Below_Limit(combat);
   const bool limited100=leaf::Ratio_100_Below_Limit(combat);
   const int limits=int(limited108)+2*int(limited100);
   if(limits!=s.Limits[j]){
    std::fprintf(stderr,"Fork contact limits: frame=%u id=%u limit108=%u limit100=%u shield=%.9g active=%u timer=%d\n",
                 frame,s.Ids[j],unsigned(limited108),unsigned(limited100),Read<float>(combat,0xfc),unsigned(active),remaining);
    s.Limits[j]=limits;
   }
   const bool automatic=leaf::Is_Ability_Available_VR(unit,1);
   const bool changed=defend_contact.Phase>=Defend_Contact::Hover&&automatic;
   if(changed||frame==220||frame%150==0||(!j&&int(active)!=s.Previous)||remaining==1)
    std::fprintf(stderr,"Fork contact state: frame=%u id=%u autofire=%u active=%u timer=%d phase=%u\n",
                 frame,s.Ids[j],unsigned(automatic),unsigned(active),remaining,s.Phase);
   if(changed)throw std::runtime_error("Defend autofire returned after manual selection");
  }
  if(j&&(remaining||active))throw std::runtime_error("Unselected Defend control changed");
 }
 if(enabled!=s.Previous){
  std::fprintf(stderr,"Fork cycle edge: frame=%u actor=%u active=%d timer=%d\n",frame,s.Ids[0],enabled,timer);
  s.Previous=enabled;
  if(enabled){
   if(s.Phase==6&&!s.Active)s.Active=frame;
   else if(writer&&s.Phase==12&&s.Expired&&!s.Recast)s.Recast=frame;
   else throw std::runtime_error("Unexpected Defend activation");
  }else if(s.Active){
   s.Expired=frame;
   if(contact&&defend_contact.TraceTurn&&Defend_Contact::Idle_Control())
    std::fprintf(stderr,"Fork idle recovery: frame=%u control=%u until=%u\n",
                 frame,s.Ids[1],frame+defend_contact.Recovery_Frames());
  }
  engine::graphics::Request_Development_Stage_Capture();
 }
 if(frame<220||engine::ui::Dialog_Activity().Battle_Load)return;
 auto* hud=engine::ui::HUD_Field<void,0>();
 auto* bar=engine::ui::Peek_Command_Bar();
 if(!hud||!bar||!Current().Input_Enabled)return;
 if(contact&&!defend_contact.Advance(registry,frame)){
  // Pan while the control is still selected. Waiting for it to stop can leave
  // the actor behind the near plane until after the damage window closes.
  if(Defend_Contact::Idle_Control()&&defend_contact.Phase>=Defend_Contact::Stopping)
   Fleet_View_Ready(mode,updates,true,s.Ids[0],true,false,true,"CALAMARI_CRUISER");
  return;
 }
 auto stamp=[&](){s.Render=renders;s.Edge=frame;s.Time=GetTickCount();std::fflush(stderr);};
 auto hover=[&](float x,float y){
  s.Point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));
  SendMessageA(Current().Window,WM_MOUSEMOVE,0,s.Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(s.Point));
  ++s.Phase;stamp();
 };
 auto pick=[&](float x,float y,const char* edge=nullptr){
  float pixel[]{x,y};void* token=nullptr;void* hit=nullptr;
  leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  auto* object=hit?nullptr:leaf::Pick_Object_At_Point_SO(hud,pixel,&token);
  if(edge){
   std::fprintf(stderr,"Fork turn edge: frame=%u kind=%s actor=%u x=%d y=%d result=%s id=%u\n",
                frame,edge,s.Ids[0],int(x),int(y),hit?"widget":!object?"empty":object==actor?"actor":"other",
                object?Read<unsigned>(object,0x50):0u);
  }
  return object==actor;
 };
 auto trace=[&](const char* kind,int queue){
  std::fprintf(stderr,"Fork cycle input: phase=%u kind=%s frame=%u actor=%u x=%u y=%u active=%d timer=%d added=%d\n",
               s.Phase,kind,frame,s.Ids[0],unsigned(LOWORD(s.Point)),unsigned(HIWORD(s.Point)),enabled,timer,queue);
  std::fflush(stderr);
 };
 static const bool arena_reader=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_ARENA_READER")=="1";
 const bool moving_pick=arena_reader&&contact;
 if(s.Phase==0){
  if(!Fleet_View_Ready(mode,updates,true,s.Ids[0],true,false,false,"CALAMARI_CRUISER"))return;
  // The first hit after a camera pan can be transient on a moving ship.
  // Test one fixed pixel for a full click interval before sending any mouse input.
  auto interior=[&](float u,float v){
   return pick(u-4,v)&&pick(u+4,v)&&pick(u,v-4)&&pick(u,v+4);
  };
  // After a long turn the camera can still be coasting when the pan key is up.
  // Keep a fixed pixel on the same hull through a stationary interval.
  if(moving_pick&&defend_contact.TraceTurn){
   float x=0,y=0;
   if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(actor)+0x78,&x,&y,nullptr)){
    s.PickStart=0;return;
   }
   x*=1280;y*=720;
   auto on_hull=[&](float u,float v){
    if(!pick(u,v)||!interior(u,v)||!pick(u-4,v-4)||!pick(u-4,v+4)||!pick(u+4,v-4)||!pick(u+4,v+4))return false;
    // Small craft can cross the cursor between the last hover and mouse-up.
    for(int dx:{-12,0,12})for(int dy:{-12,0,12})
     if((dx||dy)&&!pick(u+dx,v+dy))return false;
    return true;
   };
   if(s.PickStart){
    const float u=float(LOWORD(s.PickPoint)),v=float(HIWORD(s.PickPoint));
    if(frame!=s.PickLast+1||!(std::abs(x-s.PickX)<=1.f&&std::abs(y-s.PickY)<=1.f)||!on_hull(u,v)){
     s.PickStart=0;return;
    }
   }else{
    // Prefer the upper hull, away from the fighters below the station-route click.
    // Fall back to a center-out search with the same clearance requirement.
    auto candidate=[&](int dx,int dy){
     const float u=std::round(x)+dx,v=std::round(y)+dy;
     if(!(u>=242&&u<1248&&v>=82&&v<488)||!on_hull(u,v))return;
     s.PickStart=frame;s.PickX=x;s.PickY=y;s.PickPoint=MAKELPARAM(int(u),int(v));
    };
    for(int dx:{0,8,-8,16,-16})if(!s.PickStart)candidate(dx,-20);
    for(int radius=0;radius<=32&&!s.PickStart;radius+=4)
     for(int dx=-radius;dx<=radius&&!s.PickStart;dx+=4)
      for(int dy=-radius;dy<=radius&&!s.PickStart;dy+=4)
       if(std::abs(dx)==radius||std::abs(dy)==radius)candidate(dx,dy);
    if(!s.PickStart){
     if(frame%60==0)std::fprintf(stderr,"Fork cycle miss: frame=%u x=%.4f y=%.4f\n",frame,x/1280,y/720);
     return;
    }
   }
   s.PickLast=frame;
   const int u=int(LOWORD(s.PickPoint)),v=int(HIWORD(s.PickPoint));
   std::fprintf(stderr,"Fork turn aim: frame=%u actor=%u since=%u x=%d y=%d center=%.6f,%.6f hits=17\n",
                frame,s.Ids[0],s.PickStart,u,v,x,y);
   if(frame<s.PickStart+12)return;
   std::fprintf(stderr,"Fork contact pick: frame=%u actor=%u since=%u x=%d y=%d\n",frame,s.Ids[0],s.PickStart,u,v);
   engine::graphics::Request_Development_Stage_Capture();
   hover(float(u),float(v));trace("ship",0);return;
  }
  if(moving_pick&&s.PickStart){
   const float u=float(LOWORD(s.PickPoint)),v=float(HIWORD(s.PickPoint));
   if(!pick(u,v)||!interior(u,v))s.PickStart=0;
   else if(frame<s.PickStart+6)return;
   else{
    std::fprintf(stderr,"Fork contact pick: frame=%u actor=%u since=%u x=%u y=%u\n",
                 frame,s.Ids[0],s.PickStart,unsigned(LOWORD(s.PickPoint)),unsigned(HIWORD(s.PickPoint)));
    engine::graphics::Request_Development_Stage_Capture();
    hover(u,v);trace("ship",0);return;
   }
  }
  float x=0,y=0;
  if(!leaf::Project_World_Point_BW(Read<void*>(mode,0x90),static_cast<char*>(actor)+0x78,&x,&y,nullptr))return;
  for(int radius:{0,4,8,16,24,32})for(int dx:{0,-1,1})for(int dy:{0,-1,1}){
   const float u=std::round(x*1280)+dx*radius,v=std::round(y*720)+dy*radius;
   if(u<230||u>=1260||v<70||v>=500||!pick(u,v))continue;
   if(moving_pick){
    // Prefer the interior of the projected hull over an exposed edge.
    if(!interior(u,v))continue;
    s.PickStart=frame;s.PickPoint=MAKELPARAM(int(u),int(v));return;
   }
   hover(u,v);trace("ship",0);return;
  }
  if(frame%60==0)std::fprintf(stderr,"Fork cycle miss: frame=%u x=%.4f y=%.4f\n",frame,x,y);
  return;
 }
 if(renders<=s.Render+2||GetTickCount()-s.Time<80||Modifiers())return;
 if(s.Phase<=2){
  const bool down=s.Phase==1;
  const char* edge=moving_pick&&defend_contact.TraceTurn?(down?"down":"up"):nullptr;
  const bool missed=(down||moving_pick)&&!pick(float(LOWORD(s.Point)),float(HIWORD(s.Point)),edge);
  if(down&&missed){
   if(moving_pick)throw std::runtime_error("Arena cruiser left hover before press");
   s.Phase=0;return;
  }
  // Always release a held button, even if the ship moved away.
  SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,s.Point);
  ++s.Phase;stamp();trace(down?"down":"up",0);
  if(missed)throw std::runtime_error("Arena cruiser left click before release");
  return;
 }
 int count=0;
 if(!Sole_Selection(registry,actor,count)||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor))){
  if(frame>s.Edge+45){
   std::fprintf(stderr,"Fork cycle selection failed: frame=%u actor=%u count=%d selected=%u\n",
                frame,s.Ids[0],count,unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(actor))));
   throw std::runtime_error("Defend actor is not the sole selection");
  }
  return;
 }
 // Use the native private save path while the first elapsed clock is
 // running. Never change a clock or restore a selection to satisfy the test.
 if(writer&&s.Active&&!s.Saved&&frame>=s.Active+112){
  if(s.Phase!=6||!enabled||timer!=113)throw std::runtime_error("Missed active Defend save frame");
  game_stl::WString title{};
  title.Capacity=7;title.Size=7;
  std::memcpy(title.Buffer,L"Defend1",sizeof(L"Defend1"));
  auto& metadata=engine::saves::Metadata();
  leaf::Enumerate_Save_Metadata_XQ(&metadata);
  if(!leaf::Save_Game_ABH(&metadata,nullptr,&title))throw std::runtime_error("Defend slot write failed");
  s.Saved=frame;
  std::fprintf(stderr,"Fork cycle saved: frame=%u actor=%u control=%u timer=%d\n",frame,s.Ids[0],s.Ids[1],timer);
  std::fflush(stderr);return;
 }
 if(s.Phase==3||s.Phase==6||(writer&&s.Phase==9)){
  if(s.Phase==3){
   if(s.Ticks[0]<3||s.Ticks[1]<3)return;
   if(contact&&!defend_contact.Ready(registry,frame))return;
   if(enabled||timer)throw std::runtime_error("Defend already active or recharging");
  }else if(s.Phase==9){
   if(!s.Saved||enabled||timer<0)throw std::runtime_error("Invalid Defend recharge");
   if(timer)return;
  }else{
   if(!s.Expired||frame<s.Expired+30)return;
   if(enabled||timer<=0)throw std::runtime_error("No Defend recharge window");
  }
  const auto button=Pick_Defend_Button();
  if(button.Widget){
   if(contact&&s.Phase==3)defend_contact.Ready(registry,frame,true);
   std::fprintf(stderr,"Fork cycle button: frame=%u actor=%u selection=%d sole=1 id=1 name=%s slot=%d hit=1\n",
                frame,s.Ids[0],count,button.Name,button.SlotIndex);
   hover(float(LOWORD(button.Pixel)),float(HIWORD(button.Pixel)));trace("button",0);
   engine::graphics::Request_Development_Stage_Capture();return;
  }
  if(frame%60==0)std::fprintf(stderr,"Fork cycle no button: frame=%u timer=%d phase=%u\n",frame,timer,s.Phase);
  return;
 }
 if(s.Phase==(writer?12u:9u)){
  if(writer){
   if(!s.Recast||frame<s.Recast+275)return;
   if(!enabled||timer<=0)throw std::runtime_error("Missing Defend recast");
  }else{
   if(frame<s.Expired+defend_contact.Recovery_Frames())return;
   if(enabled||timer<=0)throw std::runtime_error("Unexpected Defend state after early retry");
  }
  s.Done=true;
  std::fprintf(stderr,"Fork cycle complete: frame=%u actor=%u control=%u active=%u expired=%u timer=%d ticks=%u,%u\n",
              frame,s.Ids[0],s.Ids[1],s.Active,s.Expired,timer,s.Ticks[0],s.Ticks[1]);
  std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();return;
 }
 const bool down=s.Phase==4||s.Phase==7||s.Phase==10;
 float point[]{float(LOWORD(s.Point)),float(HIWORD(s.Point))};
 void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,point,&hit);
 if(!hit||leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(hit),0)!=1)
  throw std::runtime_error("Defend button changed before input");
 auto* queue=events::Outgoing_Field<events::Event_Queue>();
 const int before=queue->Count;
 SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,s.Point);
 ++s.Phase;stamp();trace(down?"down":"up",queue->Count-before);
}

void Probe_Space_Player_Orders(void* mode,const char* stage,unsigned updates,unsigned renders,unsigned base_ship,int gravity_enemy,unsigned* gravity_release){
 if(Ping_Test()){
  Trace_Suite_Definitions();
  static Scout_Ping ping;
  if(!std::strcmp(stage,"UpdateReturned"))ping.Run(mode,base_ship,updates,renders);
  return;
 }
 static const bool extend=engine::development::Background()&&
  engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
  engine::development::Environment("EAW_FORK_AURA_RECAST")=="1";
 static bool continued=false;
 if(continued){
  if(!std::strcmp(stage,"RenderReturned"))Recast_Weaken(mode,updates,renders);
  return;
 }
 if(Restored_Hero()&&aura_actor!=0x3fffff){
  if(std::strcmp(stage,"UpdateReturned"))return;
  auto* registry=Read<void*>(mode,0x18);
  Orders_Probe state;
  state.Id=aura_actor;state.Unit=collision::Find_Object_By_Id(registry,state.Id);
  if(!state.Unit||std::strcmp(Attack_Type_Name(state.Unit),"SUNDERED_HEART"))
   throw std::runtime_error("Ship unavailable after aura restore");
  auto& damage=Target_Test().Damage;
  const auto frame=Read<unsigned>(mode,0x10);
  damage.Sample(state,registry,frame);
  if(damage.Last==frame)Trace_Aura_Clock("resumed",state.Unit,frame);
  if(damage.Expiry&&frame>=damage.Expiry+4){
   std::fprintf(stderr,"Fork aura observation complete: frame=%u\n",frame);
   std::fflush(stderr);aura_actor=0x3fffff;
   Target_Test().Stage=WeakenProbe::Done;
   if(extend){
    continued=true;
    std::fprintf(stderr,"Fork suite recast begin: frame=%u\n",frame);
    std::fflush(stderr);
   }
  }
  return;
 }
 if(Probe_Battle_Finish(mode,stage,updates,renders))return;
 static const bool enabled=engine::development::Background()&&engine::development::Environment("EAW_FORK_SPACE_TACTICAL_ORDERS")=="1";
 static const bool check_arrival=engine::development::Environment("EAW_FORK_SPACE_TACTICAL_ARRIVAL")=="1";
 if(!enabled)return;
 // The restored ship finishes the serialized order without intervention.
 // Reacquire it each tick and wait for the native clock before picking it.
 // Trace the stopped and reissued scout rays without using the clearance
 // scenario's extra order, endpoint acceptance or completion state.
 static const bool trace_scout=Battle_Finish_Enabled() && Scout_Enabled() &&
     engine::development::Environment("EAW_FORK_POWER_TEST")=="1" &&
     engine::development::Environment("EAW_FORK_SPACE_CLEARANCE")!="1";
 static const bool pair=Power_Probe()&&engine::development::Environment("EAW_FORK_POWER_PAIR")=="1";
 static const bool power_load=Power_Probe()&&Flagship_Restore_Enabled();
 static const auto base_power=engine::development::Environment("EAW_FORK_BASE_POWER");
 const bool gravity=base_ship&&gravity_enemy>=0;
 const bool wing=base_ship&&Wing_Probe();
 const bool ion=wing&&Ion_Probe();
 if(ion&&ion_restore.Active&&!std::strcmp(stage,"UpdateReturned"))ion_restore.Sample(mode,nullptr);
 const bool turbo=base_ship&&Base_Turbo_Probe();
 const int base_ability=turbo?9:29;
 static unsigned gravity_cast=0;
 const bool base_writer=base_ship&&base_power=="save";
 const bool base_reader=base_ship&&base_power=="load";
 if(Power_Probe()&&!std::strcmp(stage,"UpdateReturned"))
  Power_Clock(mode,flight.Id!=0x3fffff?flight.Id:first_orders.Unit?first_orders.Id:settled_cruiser);
 static bool turbo_ready=false;
 if(Turbo_Load_Enabled()&&!turbo_ready){
  if(std::strcmp(stage,"UpdateReturned"))return;
  const auto frame=Read<unsigned>(mode,0x10);
  static const unsigned start=frame;
  static unsigned last=0;
  if(frame==last)return;
  last=frame;
  const auto id=flight.Id!=0x3fffff?flight.Id:settled_cruiser;
  auto* ship=collision::Find_Object_By_Id(Read<void*>(mode,0x18),id);
  static float previous_hull=-1.f;
  static bool lost=false;
  if(lost)return;
  if(!ship||(Read<unsigned char>(ship,0x3a0)&2)){
   std::fprintf(stderr,"Fork turbo unavailable: frame=%u actor=%u present=%u last_hull=%.6f\n",
                frame,id,unsigned(ship!=nullptr),previous_hull);
   std::fflush(stderr);lost=true;return;
  }
  const float hull=Read<float>(ship,0x5c);
  if(hull!=previous_hull){
   std::fprintf(stderr,"Fork turbo health: frame=%u actor=%u hull=%.6f\n",frame,id,hull);
   previous_hull=hull;
  }
  Trace_Turbo_Checkpoint(mode,ship,"resumed");
  const bool active=leaf::Is_Unit_Ability_Enabled_VU(ship,9,1)!=0;
  static bool was_active=true;
  if(active!=was_active)engine::graphics::Request_Development_Stage_Capture();
  was_active=active;
  if(frame-start>2600)throw std::runtime_error("Restored Turbo did not recharge");
  if(Await_Restored_Order(mode))return;
  if(Selection_Cycle())Trace_Selection(mode,ship,"idle");
  else{
   if(active||Target_Test().Cooldown(ship,9))return;
   std::fprintf(stderr,"Fork turbo ready: frame=%u actor=%u\n",frame,id);
  }
  std::fflush(stderr);
  turbo_ready=true;
  engine::graphics::Request_Development_Stage_Capture();
 }else if(Await_Restored_Order(mode))return;
 static const bool regroup=engine::development::Environment("EAW_FORK_REGROUP")=="1" &&
     engine::development::Environment("EAW_FORK_SUSTAINED_BATTLE")=="1";
 static const bool facing=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_FACING_TEST")=="1";
 const unsigned grouped_hero=Hero_Battle_Source();
 static const bool gunship=grouped_hero!=0x3fffff&&engine::development::Environment("EAW_FORK_GUNSHIP_BATTLE")=="1";
 static const bool solo=grouped_hero!=0x3fffff||Restored_Hero()||
    (Patrol_Sortie()&&engine::development::Environment("EAW_FORK_HERO_RETURN")=="sortie");
 static const bool minimap=solo||engine::development::Environment("EAW_FORK_MINIMAP_TEST")=="1";
 static Orders_Probe second_orders;
 const bool second=regroup && Attack_State().DamageSeen;
 auto& state=second ? second_orders : first_orders;
 // Track the real recharge counter through movement, expiry and combat.
 // A destroyed ship can vanish before the timer reaches zero.
 if(gunship&&state.Unit&&!std::strcmp(stage,"UpdateReturned")){
  auto* ship=collision::Find_Object_By_Id(Read<void*>(mode,0x18),state.Id);
  if(ship&&Read<unsigned>(ship,0x54)==grouped_hero&&!(Read<unsigned char>(ship,0x3a0)&2)){
   static int prior=-1,previous_timer=0;
   static unsigned next=0;
   const unsigned tick=Read<unsigned>(mode,0x10);
   const int active=leaf::Is_Unit_Ability_Enabled_VU(ship,9,1)!=0;
   const int timer=Target_Test().Cooldown(ship,9);
   if(active!=prior||tick>=next||(previous_timer>0&&!timer)){
    std::fprintf(stderr,"Fork gunship turbo: frame=%u actor=%u source=%u available=%u active=%d cooldown=%d\n",
       tick,state.Id,grouped_hero,unsigned(leaf::Has_Unit_Ability_VO(ship,9)),active,timer);
    std::fflush(stderr);prior=active;next=tick+30;
   }
   previous_timer=timer;
  }
 }
 if(state.Phase==8){
  if(wing)return;
  if(base_ship&&!gravity){
   if(!paired.Cast||std::strcmp(stage,"RenderReturned"))return;
   auto* ship=collision::Find_Object_By_Id(Read<void*>(mode,0x18),state.Id);
   const auto frame=Read<unsigned>(mode,0x10);
   if(!ship||ship!=state.Unit||Read<unsigned>(ship,0x54)!=base_ship||(Read<unsigned char>(ship,0x3a0)&2)){
    std::fprintf(stderr,"Fork base power unavailable: lost actor=%u frame=%u\n",state.Id,frame);
    paired.Cast=0;return;
   }
   if(!base_reader)Try_Recharging_Ability(mode,state,renders,base_ability);
   // A second long leg measures terminal speed without the modifier.
   if(turbo&&base_writer&&frame>=paired.Cast+635){
    static bool returning=false;
    if(!returning){Queue_Gunboat_Move(mode,state,frame,"normal");returning=true;}
   }
   const unsigned span=turbo?(base_reader?240u:900u):(base_reader?60u:270u);
   if(frame>=paired.Cast+span){
    std::fprintf(stderr,"Fork base power complete: actor=%u cast=%u frame=%u shots=%u\n",
                 state.Id,paired.Cast,frame,paired.Shots);
    std::fflush(stderr);paired.Cast=0;
   }
   return;
  }
  if(pair){
   if(paired.Cast&&Read<unsigned>(mode,0x10)>=paired.Cast+230){
    std::fprintf(stderr,"Fork power pair complete: actor=%u twin=%u shots=%u controls=%u\n",
                 paired.Actor,paired.Twin,paired.Shots,paired.Controls);
    std::fflush(stderr);paired.Cast=0;
   }
   return;
  }
  if(Selection_Cycle()){
   static bool complete=false;
   if(!complete){
    auto* ship=collision::Find_Object_By_Id(Read<void*>(mode,0x18),state.Id);
    if(!ship)throw std::runtime_error("Gunship missing after selection cycle");
    Trace_Selection(mode,ship,"arrived");
    complete=true;
   }
   return;
  }
  if(Turbo_Load_Enabled())return;
  static const bool advance=engine::development::Environment("EAW_FORK_HERO_ADVANCE")=="1";
  if(advance&&grouped_hero!=0x3fffff){
   static Hero_Advance fleet;
   if(!std::strcmp(stage,"UpdateReturned"))fleet.Run(mode,updates);
   return;
  }
  if(Byss_Formation()){
   static BoxSelectionProbe formation;
   auto* registry=Read<void*>(mode,0x18);
   if(formation.Phase<4){
    if(!registry||collision::Find_Object_By_Id(registry,state.Id)!=state.Unit)
     throw std::runtime_error("Byss scout unavailable before group selection");
    if(std::strcmp(stage,"RenderReturned")||formation.Run(state,registry,updates,renders))return;
   }
  }
  if(!second && Attack_Enabled())Probe_Attack(mode,stage,updates,renders,state.Unit,state.Id);
  return;
 }
 if(state.Phase==7&&!check_arrival)return;
 // A loaded battle can reopen with its cruisers under the command bar.
 // Wait for the saved order to settle, then pan using the ordinary bindings.
 static const bool restored_scout=Scout_Enabled()&&Flight_Probe()&&Flagship_Restore_Enabled();
 if(base_reader&&ion&&settled_cruiser==0x3fffff){
  if(std::strcmp(stage,"UpdateReturned"))return;
  const auto tick=Read<unsigned>(mode,0x10);
  auto* team=collision::Find_Object_By_Id(Read<void*>(mode,0x18),ion_loaded_team);
  auto* list=team?Read<void*>(team,0x110):nullptr;
  if(!list||Read<int>(list,0x18)<1||(Read<unsigned char>(team,0x3a0)&2)){
   std::fprintf(stderr,"Fork ion unavailable: actor=%u frame=%u lost=1\n",ion_loaded_team,tick);
   state.Id=ion_loaded_team;state.Phase=8;std::fflush(stderr);return;
  }
  const int left=Target_Test().Cooldown(team,41);
  static unsigned last=0;
  if(!last||tick>=last+30||!left){
   std::fprintf(stderr,"Fork ion resume: frame=%u team=%u timer=%d active=%u members=%d\n",
    tick,ion_loaded_team,left,unsigned(leaf::Is_Unit_Ability_Enabled_VU(team,41,1)),Read<int>(list,0x18));
   if(engine::development::Environment("EAW_FORK_ION")=="foc")
    std::fprintf(stderr,"Fork ion return position: frame=%u team=%u x=%.2f y=%.2f\n",
     tick,ion_loaded_team,Read<float>(team,0x78),Read<float>(team,0x7c));
   std::fflush(stderr);last=tick;
  }
  if(left){
   // Follow the saved withdrawal during the final six seconds. Only the
   // camera moves here. Select surviving bombers after observing zero.
   if(left<=180&&IonProbe::Foc_Reader()&&!engine::ui::Dialog_Activity().Battle_Load){
    auto* member=Read<void**>(list,0x10)[0];
    if(member&&Read<void*>(member,0x2b0)==team&&!(Read<unsigned char>(member,0x3a0)&2))
     Fleet_View_Ready(mode,updates,true,Read<unsigned>(member,0x50),true,false,true);
   }
   return;
  }
 }
 if(base_ship&&settled_cruiser==0x3fffff){
  auto* registry=Read<void*>(mode,0x18);
  const auto frame=Read<unsigned>(mode,0x10);
  if(frame<30||engine::ui::Dialog_Activity().Battle_Load)return;
  const auto owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<unsigned>(unit,0x54)!=base_ship||Read<int>(unit,0x58)!=owner||
      (Read<unsigned char>(unit,0x3a0)&2)||std::strcmp(Attack_Type_Name(unit),ion?"Y-WING":wing?"X-WING":turbo?"CORELLIAN_GUNBOAT":gravity?"INTERDICTOR_CRUISER":"TARTAN_PATROL_CRUISER"))continue;
   const auto id=Read<unsigned>(unit,0x50);
   if(wing){
    auto* team=Read<void*>(unit,0x2b0);
    if(ion&&team){
     auto* kind=static_cast<const char*>(leaf::GameObject_Get_Effective_Type_OV(team));
     std::fprintf(stderr,"Fork ion roster: source=%u actor=%u team=%u type=%s effective=%s owner=%d member41=%u team41=%u clock=%u\n",
      base_ship,id,Read<unsigned>(team,0x50),Attack_Type_Name(team),
      kind?reinterpret_cast<const game_stl::String*>(kind+0xf8)->c_str():"none",Read<int>(team,0x58),
      unsigned(leaf::Has_Unit_Ability_VO(unit,41)),unsigned(leaf::Has_Unit_Ability_VO(team,41)),unsigned(Read<void*>(team,0x1e8)!=nullptr));
    }
    if(!team||std::strcmp(Attack_Type_Name(team),ion?"Y_WING_SQUADRON_CONTAINER":"TEAM")||Read<int>(team,0x58)!=0||
       !leaf::Has_Unit_Ability_VO(unit,ion?41:43)||!leaf::Has_Unit_Ability_VO(team,ion?41:43))continue;
    std::fprintf(stderr,"Fork wing fighter: source=%u team=%u actor=%u owner=%d frame=%u\n",
                 base_ship,Read<unsigned>(team,0x50),id,owner,frame);
    if(settled_cruiser==0x3fffff)settled_cruiser=id;
    continue;
   }
   if(settled_cruiser!=0x3fffff||collision::Find_Object_By_Id(registry,id)!=unit)
    throw std::runtime_error("Ambiguous campaign ship in the tactical registry");
   settled_cruiser=id;
   paired.Actor=id;
   if(gravity){
    if(!leaf::Has_Unit_Ability_VO(unit,3))throw std::runtime_error("Interdictor lacks ability 3");
    std::fprintf(stderr,"Fork gravity ship: source=%u actor=%u owner=%d defender=%d frame=%u\n",base_ship,id,owner,gravity_enemy,frame);
   }else if(turbo){
    if(!leaf::Has_Unit_Ability_VO(unit,9))throw std::runtime_error("Missing gunboat Turbo");
    std::fprintf(stderr,"Fork base gunboat: source=%u actor=%u owner=%d ability9=1 frame=%u\n",base_ship,id,owner,frame);
   }else std::fprintf(stderr,"Fork base Tartan: source=%u actor=%u owner=%d ability29=%u frame=%u\n",
                base_ship,id,owner,unsigned(leaf::Has_Unit_Ability_VO(unit,29)),frame);
  }
  if(settled_cruiser==0x3fffff&&frame>=180)throw std::runtime_error("Campaign ship absent from tactical registry");
  if(settled_cruiser==0x3fffff)return;
 }
 const unsigned required=second?0x3fffff:settled_cruiser;
 // Camera calibration must follow the entry animation. This hull can
 // already have combat orders and the probe never issues a move to it.
 if(base_ship&&Read<unsigned>(mode,0x10)<220)return;
 if(base_reader&&!ion&&!state.Started){
  // Wait for recharge before panning. The restored order can carry the
  // cruiser well beyond the saved camera while the timer runs.
  auto* ship=collision::Find_Object_By_Id(Read<void*>(mode,0x18),settled_cruiser);
  if(!ship||(Read<unsigned char>(ship,0x3a0)&2)||Read<unsigned>(ship,0x54)!=base_ship){
   std::fprintf(stderr,"Fork base power unavailable: lost before recast actor=%u\n",settled_cruiser);
   state.Phase=8;return;
  }
  if(Target_Test().Cooldown(ship,base_ability)||leaf::Is_Unit_Ability_Enabled_VU(ship,base_ability,1))return;
 }
 if((second||restored_scout||required!=0x3fffff) && state.Phase==0){
  static const unsigned started=updates;
  if(updates-started>900)throw std::runtime_error("Fleet cruiser not selected within 900 updates");
  if(!state.Started && (std::strcmp(stage,"UpdateReturned") || !Fleet_View_Ready(mode,updates,restored_scout||required!=0x3fffff,required,base_ship!=0,gravity)))return;
 }
 const unsigned frame=Read<unsigned>(mode,0x10);if(frame<220||engine::ui::Dialog_Activity().Battle_Load)return;
 if(!state.Started)state.Started=updates;
 // The gunship travels about 5,125 units here. After Turbo expires at
 // 690 ticks its ordinary speed is 2.52 units/tick. Include deceleration
 // and the idle samples in this probe's own deadline.
 static const bool suite=engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1";
 static const bool repeat_turbo=gunship&&!Turbo_Save_Enabled()&&!engine::development::Environment("EAW_FORK_GUNSHIP_SOURCE").empty();
 static unsigned first_activation=0;
 static BoxSelectionProbe box_probe;
 static const bool mixed=engine::development::Background()&&grouped_hero!=0x3fffff&&
     engine::development::Environment("EAW_FORK_MIXED_FLEET")=="1";
 static IonProbe bomber;
 static const bool recharge=mixed&&engine::development::Environment("EAW_FORK_MIXED_SAVE")=="load"&&
     engine::development::Environment("EAW_FORK_MIXED_RECHARGE")=="1";
 const unsigned order_budget=(pair||power_load||base_ship)?4000u:recharge?4800u:first_activation?2600u:gunship?1800u:solo?1400u:900u;
 if(updates>state.Started+order_budget)throw std::runtime_error(state.Phase==7?"Tactical player arrival did not complete within ordinary updates":"Tactical player orders did not complete within ordinary updates");
 auto* registry=Read<void*>(mode,0x18);auto* scene=Read<void*>(mode,0x90);auto* hud=engine::ui::HUD_Field<void,0>();
 if(suite)Trace_Suite_Definitions();
 // After release the recipient is the team, even if the bomber originally
 // picked dies. Resolve the team anew and sample its surviving members.
 if(ion&&bomber.Released){
  if(!std::strcmp(stage,"UpdateReturned"))bomber.Observe(state,registry,frame,mode,renders,base_writer);
  return;
 }
 if(ion&&state.Unit&&!std::strcmp(stage,"UpdateReturned")){
  auto* member=collision::Find_Object_By_Id(registry,state.Id);
  auto* team=member?Read<void*>(member,0x2b0):nullptr;
  if(team&&Read<void*>(team,0x1e8)){
   static int prior=-1;
   static bool prior_team=false,prior_child=false;
   const bool active=leaf::Is_Unit_Ability_Enabled_VU(team,41,1)!=0;
   const bool child=leaf::Is_Unit_Ability_Enabled_VU(member,41,1)!=0;
   const int timer=Target_Test().Cooldown(team,41);
   if(active!=prior_team||child!=prior_child||timer!=std::max(0,prior-1)||(!timer&&prior>0)||frame%60==0){
    std::fprintf(stderr,"Fork ion clock: frame=%u team=%u timer=%d active=%u child=%u x=%.2f y=%.2f\n",
     frame,Read<unsigned>(team,0x50),timer,unsigned(active),
     unsigned(child),Read<float>(member,0x78),Read<float>(member,0x7c));
    Trace_Ion_Formation(team,frame);
    std::fflush(stderr);
   }
   prior=timer;prior_team=active;prior_child=child;
  }
 }
 if(recharge&&(state.Phase==13||state.Phase==3)){
  static Mixed_Recharge_Probe watch;
  if(!std::strcmp(stage,"UpdateReturned")&&!watch.Observe(mode,box_probe,state)){
   state.Phase=8;return;
  }
  if(state.Phase==13){
   if(!watch.Ready||std::strcmp(stage,"RenderReturned"))return;
   std::fprintf(stderr,"Fork recharge ready: actor=%u frame=%u\n",state.Id,frame);
   std::fflush(stderr);
   state.Phase=3;state.Tick=GetTickCount();state.Render=renders;return;
  }
 }
 if(base_ship&&state.Unit){
  auto* ship=collision::Find_Object_By_Id(registry,state.Id);
  if(ship!=state.Unit||Read<unsigned>(ship,0x54)!=base_ship||(Read<unsigned char>(ship,0x3a0)&2)||
     (!gravity&&!wing&&state.Phase==3&&paired.Shots<2&&updates-state.Started>3500)){
   if(ion)std::fprintf(stderr,"Fork ion unavailable: actor=%u frame=%u lost=%u\n",state.Id,frame,
     unsigned(ship!=state.Unit||(ship&&(Read<unsigned char>(ship,0x3a0)&2))));
   else if(gravity){
    std::fprintf(stderr,"Fork gravity unavailable: lost actor=%u frame=%u\n",state.Id,frame);
    if(gravity_release)throw std::runtime_error("Arena Interdictor lost before release");
   }
   else std::fprintf(stderr,"Fork base power unavailable: contact actor=%u frame=%u shots=%u\n",
                state.Id,frame,paired.Shots);
   std::fflush(stderr);state.Phase=8;return;
  }
 }
 if(pair&&state.Unit&&(collision::Find_Object_By_Id(registry,state.Id)!=state.Unit||
     (paired.Twin&&!collision::Find_Object_By_Id(registry,paired.Twin))||updates-state.Started>3500)){
  std::fprintf(stderr,"Fork power pair complete: unavailable frame=%u actor=%u twin=%u shots=%u controls=%u\n",
     frame,state.Id,paired.Twin,paired.Shots,paired.Controls);
  std::fflush(stderr);state.Phase=8;return;
 }
 if(state.Unit&&collision::Find_Object_By_Id(registry,state.Id)!=state.Unit)throw std::runtime_error("Tactical controls unit disappeared before order verification");
 auto& target_test=Target_Test();
 if(target_test.Damage.Id!=0x3fffff&&target_test.Stage!=WeakenProbe::Done&&!std::strcmp(stage,"UpdateReturned"))
  target_test.Damage.Sample(state,registry,frame);
 if(state.Unit&&state.Phase>=5)state.Orders|=leaf::GameObjectClass_Has_Active_Orders_OI(state.Unit);
 if(state.Phase==7&&clearance.Leg==1&&Flight_Probe())
  Trace_Flight_Pose(state.Unit,state.Id,frame,leaf::GameObjectClass_Has_Active_Orders_OI(state.Unit));
 if(std::strcmp(stage,"RenderReturned"))return;
 static unsigned staging_moves=0,selected_at=0;
 static int power_stage=0;
 static const bool weaken=solo&&engine::development::Environment("EAW_FORK_WEAKEN_TEST")=="1";
 if(state.Phase==7){
  if(Power_Probe()&&!power_load)Try_Recharging_Ability(mode,state,renders,29);
  if(suite&&gunship&&Turbo_Save_Enabled()&&!Turbo_Load_Enabled())Try_Recharging_Ability(mode,state,renders,9);
  static const bool stop=engine::development::Environment("EAW_FORK_STOP_TEST")=="1";
  static StopProbe stop_probe;
  if(stop&&!second&&stop_probe.Run(state,updates))return;
  const auto* position=reinterpret_cast<const float*>(static_cast<char*>(state.Unit)+0x78);const float remaining=Distance2(position,state.Target);const bool active=leaf::GameObjectClass_Has_Active_Orders_OI(state.Unit);
  if(trace_scout && !second) {
   if(!active && clearance.Unit==state.Unit && clearance.HasPath &&
      (updates>=state.LastTrace+60 || (remaining<=625.f && !state.IdleSince))) {
    std::fprintf(stderr,"Fork scout endpoint: leg=%u actor=%u projected=%.3f,%.3f path=%.3f,%.3f position=%.3f,%.3f endpoint=%.3f requested=%.3f update=%u\n",
        clearance.Leg,state.Id,state.Target[0],state.Target[1],clearance.Last[0],clearance.Last[1],
        position[0],position[1],std::sqrt(Distance2(position,clearance.Last)),std::sqrt(remaining),updates);
    std::fflush(stderr);
   }
  } else if(clearance.Check(state,position,active,updates,solo))return;
  // A ray command may assign a nearby clear endpoint. Keep both distances in the trace.
  const float arrival=solo?Distance2(position,clearance.Last):remaining;
  if(updates>=state.LastTrace+60){state.LastTrace=updates;std::fprintf(stderr,"Fork space player arrival progress: id=%u active_now=%u remaining=%.3f position=%.3f,%.3f update=%u\n",state.Id,unsigned(active),double(std::sqrt(remaining)),double(position[0]),double(position[1]),updates);std::fflush(stderr);}
  if(!active&&arrival<=625.f){
   if(!state.IdleSince){state.IdleSince=updates;state.Tick=GetTickCount();}
   if(updates>=state.IdleSince+2&&GetTickCount()-state.Tick>=100){
    if(solo&&power_stage==0){
     std::fprintf(stderr,"Fork hero staging arrival: actor=%u leg=%u remaining=%.3f frame=%u update=%u\n",
                  state.Id,staging_moves,double(std::sqrt(arrival)),frame,updates);
     state.Phase=3;state.IdleSince=0;state.MotionCaptured=false;selected_at=0;return;
    }
    state.Phase=8;
    if(trace_scout && !second)clearance.Unit=nullptr;
    if(facing)std::fprintf(stderr,"Fork facing arrival: actor=%u angle=%.5f update=%u\n",
      state.Id,Read<float>(state.Unit,0x8c),updates);
    std::fprintf(stderr,"Fork space player arrival complete: id=%u native_idle=1 remaining=%.3f within25=1 idle_updates=%u mouse_only=1 update=%u\n",state.Id,double(std::sqrt(arrival)),updates-state.IdleSince,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
  }else state.IdleSince=0;
  return;
 }
 if(!state.Captured){state.Captured=true;engine::graphics::Request_Development_Stage_Capture();}
 RECT client{};GetClientRect(Current().Window,&client);
 auto project=[&](const void* world,float (&pixel)[2]){
  float x=0,y=0;if(!leaf::Project_World_Point_BW(scene,world,&x,&y,nullptr))return false;pixel[0]=x*client.right;pixel[1]=y*client.bottom;
  return std::isfinite(pixel[0])&&std::isfinite(pixel[1])&&pixel[0]>=230&&pixel[0]<client.right-20&&pixel[1]>=80&&pixel[1]<client.bottom*.7f;
 };
 auto hover=[&](const float* pixel,unsigned phase){state.Point=MAKELPARAM(static_cast<short>(pixel[0]),static_cast<short>(pixel[1]));SendMessageA(Current().Window,WM_MOUSEMOVE,0,state.Point);leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));state.Phase=phase;state.Render=renders;state.Tick=GetTickCount();};
 auto waited=[&](unsigned ms){return renders>state.Render+2&&GetTickCount()-state.Tick>=ms;};
 static unsigned cycle=0;
 if(Selection_Cycle()&&state.Phase==12){
  if(Modifiers()||!waited(100))return;
  if(cycle==1||cycle==2){
   const bool down=cycle==1;
   SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
   state.Render=renders;state.Tick=GetTickCount();++cycle;return;
  }
  int count=0;
  Sole_Selection(registry,state.Unit,count);
  if(count)return;
  if(cycle==3){
   Trace_Selection(mode,state.Unit,"cleared");
   state.Tick=GetTickCount();state.Render=renders;++cycle;return;
  }
  // Issue a normal right click with no unit selected. No ship should move.
  if(cycle==4||cycle==5){
   const bool down=cycle==4;
   SendMessageA(Current().Window,down?WM_RBUTTONDOWN:WM_RBUTTONUP,down?MK_RBUTTON:0,state.Point);
   state.Render=renders;state.Tick=GetTickCount();state.Issued=frame;++cycle;return;
  }
  if(frame-state.Issued<15)return;
  Trace_Selection(mode,state.Unit,"unselected");
  state.Unit=nullptr;state.Phase=0;state.Issued=0;cycle=7;return;
 }
 if(state.Phase==0){
  if(Modifiers())return;
  const int local=leaf_c::Current_Pointer_Field_4C(players::Primary_Field<leaf_c::PointerList>());if(local<0)return;
  auto* movement=Slot<void*(*)(void*)>(mode,69)(mode);if(!movement)return;
  if(Restored_Hero()){
   static unsigned next=0;
   if(updates>=next){
    auto* hero=collision::Find_Object_By_Id(registry,restored_hero_id);
    if(!hero)throw std::runtime_error("Hero no longer in combat before selection");
    float pixel[2]{};
    const bool visible=project(static_cast<char*>(hero)+0x78,pixel);
    void* token=nullptr;
    std::fprintf(stderr,"Fork aura hull: actor=%u owner=%d local=%d selected=%u movable=%u orders=%u visible=%u pixel=%.1f,%.1f picked=%u frame=%u\n",
      restored_hero_id,Read<int>(hero,0x58),local,unsigned(::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(hero))),
      unsigned(leaf::Can_Move_Object_PU(movement,hero)),unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(hero)),unsigned(visible),
      pixel[0],pixel[1],unsigned(visible&&leaf::Pick_Object_At_Point_SO(hud,pixel,&token)==hero),frame);
    std::fflush(stderr);next=updates+90;
   }
  }
  const auto count=Read<int>(registry,0x68);
  for(int i=0;i<count;++i){auto* object=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!object||Read<int>(object,0x58)!=local||(Read<unsigned char>(object,0x3a0)&2))continue;
   if(!base_ship&&(!leaf::Can_Move_Object_PU(movement,object)||leaf::GameObjectClass_Has_Active_Orders_OI(object)))continue;
   // As with a restored patrol cruiser, re-click the exact hull even if
   // the saved selection flag was already set. Verify the live list below.
   const unsigned expected=Restored_Hero()?restored_hero_id:required;
   if(expected!=0x3fffff ? Read<unsigned>(object,0x50)!=expected :
      (grouped_hero==0x3fffff&&::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(object))))continue;
   // Story delivery changes fleet order. Scout with a patrol cruiser in
   // both rosters so the movement, visibility and fire checks use the same class.
   if(second&&Read<unsigned>(object,0x50)==first_orders.Id)continue;
   static const bool autosave=engine::development::Environment("EAW_FORK_BATTLE_AUTOSAVE")=="1";
   if(solo&&(Read<unsigned>(object,0x54)!=(grouped_hero!=0x3fffff?grouped_hero:Campaign_Cohort_State().Rows[0].Id)||
             std::strcmp(Attack_Type_Name(object),gunship?"CORELLIAN_GUNBOAT":"SUNDERED_HEART")!=0))continue;
   if((Scout_Enabled()||(autosave&&grouped_hero==0x3fffff))&&std::strcmp(Attack_Type_Name(object),
       Byss_Attack()?"CORELLIAN_CORVETTE":"TARTAN_PATROL_CRUISER")!=0)continue;
   float pixel[2];
   if(!project(static_cast<char*>(object)+0x78,pixel))continue;
   void* token=nullptr;
   if(leaf::Pick_Object_At_Point_SO(hud,pixel,&token)!=object){
    if(!solo&&required==0x3fffff)continue;
    // The projected pivot can miss a rotated mesh. Only click a nearby
    // pixel if the normal pick ray identifies the same restored cruiser.
    const int cx=int(pixel[0]),cy=int(pixel[1]);
    bool hit=false;
    for(int radius:{2,4,8,12}){
     for(const auto& direction:std::array<std::array<int,2>,8>{{
         {0,-1},{0,1},{-1,0},{1,0},{-1,-1},{1,-1},{-1,1},{1,1}}}){
      pixel[0]=float(cx+radius*direction[0]);pixel[1]=float(cy+radius*direction[1]);
      if(leaf::Pick_Object_At_Point_SO(hud,pixel,&token)==object){hit=true;break;}
     }
     if(hit)break;
    }
    if(!hit)continue;
    std::fprintf(stderr,"Fork flight hull pick: id=%u pivot=%d,%d pixel=%d,%d update=%u\n",
                 Read<unsigned>(object,0x50),cx,cy,int(pixel[0]),int(pixel[1]),updates);
   }
   if(Selection_Cycle()&&!cycle)Trace_Selection(mode,object,"before");
   state.Unit=object;state.Id=Read<unsigned>(object,0x50);hover(pixel,1);std::fprintf(stderr,"Fork space player selection candidate: id=%u owner=%d x=%.1f y=%.1f native_pick=1 idle=%u update=%u type=%s\n",state.Id,local,pixel[0],pixel[1],unsigned(!base_ship||!leaf::GameObjectClass_Has_Active_Orders_OI(object)),updates,Attack_Type_Name(object));std::fflush(stderr);return;
  }return;
 }
 static const bool box=engine::development::Environment("EAW_FORK_BOX_TEST")=="1";
 if(mixed&&state.Phase==1){
  static unsigned step=0;
  if(Modifiers()||!waited(100))return;
  if(step==0){
   Trace_Mixed_Fleet(mode,"loaded");++step;
  }else if(box_probe.Phase==4&&step<5){
   if(step==1){
    Trace_Mixed_Fleet(mode,"forward");
    float empty[]{430.f,240.f};
    void* token=nullptr;
    if(leaf::Pick_Object_At_Point_SO(hud,empty,&token))throw std::runtime_error("Fleet clear pixel occupied");
    hover(empty,1);
   }else if(step==2||step==3){
    const bool down=step==2;
    SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
   }else{
    int count=0;
    Sole_Selection(registry,state.Unit,count);
    if(count)return;
    Trace_Mixed_Fleet(mode,"cleared");
   }
   ++step;
  }else if(box_probe.Phase==8){
   Trace_Mixed_Fleet(mode,"reverse");
   if(engine::development::Environment("EAW_FORK_MIXED_SAVE")=="load"){
    Trace_Mixed_Clocks(mode,"reselected");
    std::fprintf(stderr,"Fork mixed restart complete: actor=%u frame=%u\n",state.Id,frame);
    std::fflush(stderr);state.Phase=recharge?13:8;return;
   }
   state.Phase=3; // Leave the group selected for the ordinary ability picker.
  }else{
   box_probe.Run(state,registry,updates,renders);
   return;
  }
  state.Tick=GetTickCount();state.Render=renders;return;
 }
 if(box&&state.Phase==1&&box_probe.Run(state,registry,updates,renders))return;
 if(state.Phase==1){if(Modifiers()||!waited(100))return;SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,state.Point);state.Phase=2;state.Render=renders;state.Tick=GetTickCount();return;}
 if(state.Phase==2){if(!waited(75))return;SendMessageA(Current().Window,WM_LBUTTONUP,0,state.Point);state.Phase=3;state.Render=renders;state.Tick=GetTickCount();return;}
 if(state.Phase==3){
  if(!waited(100)||!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(state.Unit)))return;
  if(Turbo_Load_Enabled()){
   // A persisted display flag alone does not identify the command recipients.
   int count=0;
   if(!Sole_Selection(registry,state.Unit,count))return;
   if(Selection_Cycle()){
    Trace_Selection(mode,state.Unit,cycle?"reselected":"selected");
    if(!cycle){
     float empty[]{430.f,240.f};
     void* token=nullptr;
     if(leaf::Pick_Object_At_Point_SO(hud,empty,&token))throw std::runtime_error("Selection clear pixel occupied");
     hover(empty,12);cycle=1;return;
    }
    // Move via the regular radar path without exercising the ability again.
    power_stage=4;
   }
  }
  if(first_activation&&power_stage==4){
   // Keep the ship selected. Observe the normal recharge signal, then let
   // the existing widget picker and mouse path find the button again.
   if(leaf::Is_Unit_Ability_Enabled_VU(state.Unit,9,1)||target_test.Cooldown(state.Unit,9)!=0)return;
   std::fprintf(stderr,"Fork gunship rearmed: actor=%u first=%u frame=%u update=%u\n",
                state.Id,first_activation,frame,updates);
   std::fflush(stderr);
   engine::graphics::Request_Development_Stage_Capture();
   state.Started=updates;power_stage=0;selected_at=0;
  }
  if(power_load&&!power_stage&&Target_Test().Cooldown(state.Unit,29))return;
  if(pair&&!power_stage&&!Prepare_Power_Pair(registry,state,frame))return;
  // Let the opposing force approach naturally. Wait for at least two
  // unpowered projectiles. The reviewer also checks their actual intervals.
  if(base_ship&&!gravity&&!wing&&base_power.empty()&&!power_stage&&paired.Shots<2)return;
  static const bool ability_test=engine::development::Environment("EAW_FORK_POWER_TEST")=="1";
  if((ability_test||solo||gravity||wing)&&power_stage<4){
   const bool targeting=weaken&&target_test.Stage!=WeakenProbe::Done;
   // A ship already in clear space is still in view after selection.
   // Only a staging move requires a camera recenter before aiming.
   if(targeting&&staging_moves&&target_test.CenterView(state,renders))return;
   // The mixed command bar has separate Boost controls for the two
   // ship classes. Keep the same selection while clicking each control.
   static void* first_boost_button=nullptr;
   static bool pair_boosted=false;
   const int power=ion?41:wing?43:gravity?3:targeting?42:(solo||turbo)?9:29;
   auto enabled_now=[&](){return leaf::Is_Unit_Ability_Enabled_VU(state.Unit,power,1)!=0;};
   static unsigned wing_start=0,wing_cast=0,wing_release=0;
   if(power_stage==0){
    if(ion&&!bomber.Approach(mode,state,registry,scene,hud,frame,updates))return;
    if(wing&&!ion){
     if(!wing_start){
      Trace_Wing(registry,state.Unit,"start",frame);
      const float x=Read<float>(state.Unit,0x78)<0.f?2600.f:-2600.f;
      const float y=Read<float>(state.Unit,0x7c)<0.f?-2600.f:2600.f;
      auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
      move->PlayerID=0;move->PosX=x;move->PosY=y;move->PosZ=0.f;
      if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
       throw std::runtime_error("X-wing movement rejected");
      std::fprintf(stderr,"Fork wing move: team=%u frame=%u x=%.0f y=%.0f\n",Read<unsigned>(Read<void*>(state.Unit,0x2b0),0x50),frame,x,y);
      wing_start=frame;
      return;
     }
     const auto since=wing_release?wing_release:wing_cast?wing_cast:wing_start;
     if(frame<since+120)return;
     Trace_Wing(registry,state.Unit,wing_release?"normal":wing_cast?"held":"before",frame);
     if(wing_release){
      power_stage=4;state.Phase=8;
      std::fprintf(stderr,"Fork wing complete: source=%u team=%u frame=%u\n",base_ship,Read<unsigned>(Read<void*>(state.Unit,0x2b0),0x50),frame);
      std::fflush(stderr);return;
     }
    }
    if(gravity_cast&&frame<gravity_cast+45)return;
    if(enabled_now()!=bool(wing?wing_cast:gravity_cast))throw std::runtime_error("Unexpected ability state before HUD input");
    if(gravity){
     auto* coordinator=Read<void*>(mode,0x30);
     if(!coordinator)throw std::runtime_error("Missing space retreat coordinator");
     if(!gravity_cast&&Read<int>(coordinator,0x28)>0)return;
     Trace_Gravity(mode,state.Unit,gravity_enemy,gravity_cast?"held":"before");
    }
    auto* bar=engine::ui::Peek_Command_Bar();
    for(const auto& record:engine::ui::Named_Metadata()){
     auto* w=record.Binding;
     if(!w||std::strncmp(record.Name,"special_button_",15)||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(w)))continue;
     const auto ability=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(w),0);
     std::fprintf(stderr,"Fork ability widget: name=%s id=%llu actor=%u\n",record.Name,static_cast<unsigned long long>(ability),state.Id);
     if(ability!=power||(mixed&&pair_boosted&&w==first_boost_button))continue;
     for(int slot:{76,77}){
      auto* bounds=Slot<void*(*)(void*)>(w,slot)(w);
      float x=0,y=0;
      if(!bounds||!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),static_cast<char*>(bounds)+8,&x,&y,nullptr))continue;
      float point[]{std::round(x*client.right),std::round(y*client.bottom)};
      void* hit=nullptr;
      leaf::Select_Mouse_Widget_XP(bar,point,&hit);
      if(hit!=w)continue;
      if(mixed){
       if(power==9&&!first_boost_button)first_boost_button=w;
       std::fprintf(stderr,"Fork mixed pick: name=%s ability=%d\n",record.Name,power);
      }
      if(suite){
       int count=0;
       const bool sole=Sole_Selection(registry,state.Unit,count);
       std::fprintf(stderr,"Fork suite selection: frame=%u actor=%u source=%u type=%s count=%d sole=%u ability=%d timer=%d\n",
                    frame,state.Id,Read<unsigned>(state.Unit,0x54),Attack_Type_Name(state.Unit),count,unsigned(sole),power,
                    ion?Target_Test().Cooldown(Read<void*>(state.Unit,0x2b0),41):wing?-1:Target_Test().Cooldown(state.Unit,power));
      }
      // Commit to aiming only once the control can actually be picked.
      // A missing button can still require moving out of a nebula first.
      if(targeting&&!staging_moves&&target_test.Stage==WeakenProbe::Center)target_test.Stage=WeakenProbe::Aim;
      hover(point,3);
      if(ion)bomber.ButtonFrame=frame;
      std::fprintf(stderr,"Fork ability pick: actor=%u id=%d x=%.0f y=%.0f update=%u\n",state.Id,power,point[0],point[1],updates);
      std::fflush(stderr);power_stage=1;return;
     }
    }
    if(!solo)throw std::runtime_error("No pickable ability control on selected ship");
    if(!selected_at){
     selected_at=frame;
     std::fprintf(stderr,"Fork hero controls: actor=%u leg=%u turbo=%u weaken=%u nebula=%u frame=%u\n",state.Id,staging_moves,
       unsigned(leaf::Has_Unit_Ability_VO(state.Unit,9)),unsigned(leaf::Has_Unit_Ability_VO(state.Unit,42)),
       unsigned(leaf::Is_Recently_Moving_Hierarchy_VM(state.Unit)),frame);
     engine::graphics::Request_Development_Stage_Capture();
    }
    if(frame-selected_at<(staging_moves?180u:30u))return;
    if(staging_moves||!leaf::Is_Recently_Moving_Hierarchy_VM(state.Unit))
     throw std::runtime_error("No hero ability control after waiting for the command bar");
    ++staging_moves;
    state.Started=updates;state.Phase=4;
   }
   // A slow render can satisfy the wall-clock delay without advancing
   // the tactical frame. Keep hover, down, up and reticle on distinct ticks.
   if(ion&&power_stage>=1&&power_stage<=3&&frame<=bomber.ButtonFrame)return;
   if(power_stage==1||power_stage==2){
    if(ion)bomber.ButtonFrame=frame;
    const bool down=power_stage==1;
    if(suite)std::fprintf(stderr,"Fork suite input: frame=%u actor=%u ability=%d down=%u x=%u y=%u\n",
                         frame,state.Id,power,unsigned(down),unsigned(LOWORD(state.Point)),unsigned(HIWORD(state.Point)));
    SendMessageA(Current().Window,down?WM_LBUTTONDOWN:WM_LBUTTONUP,down?MK_LBUTTON:0,state.Point);
    state.Render=renders;state.Tick=GetTickCount();++power_stage;return;
   }
   if(power_stage==3){
    if(ion){bomber.Aim(mode,updates,state,registry,scene,hud,frame,renders);return;}
    if(targeting){
     if(target_test.Target(state,registry,hud,scene,frame,updates,renders))power_stage=0;
     return;
    }
    if(mixed&&!pair_boosted){
     // The first button belongs to the standard corvettes in this save.
     // Observe both clocks after the first update of the active boosts.
     // The enable flag can already be set on the dispatch frame (timer 0).
     unsigned active=0;
     for(int i=0;i<box_probe.Size;++i){
      auto* ship=collision::Find_Object_By_Id(registry,box_probe.Ids[i]);
      if(!ship)throw std::runtime_error("Mixed fleet member missing before activation");
      if(ship!=state.Unit&&leaf::Is_Unit_Ability_Enabled_VU(ship,9,1)&&Target_Test().Cooldown(ship,9)>0)++active;
     }
     if(active!=2)return;
     Trace_Mixed_Fleet(mode,"pair");
     state.Tick=GetTickCount();state.Render=renders;
     pair_boosted=true;power_stage=0;return;
    }
    if(wing){
     if(enabled_now()==bool(wing_cast))return;
     Trace_Wing(registry,state.Unit,wing_cast?"off":"on",frame);
     engine::graphics::Request_Development_Stage_Capture();
     if(!wing_cast){
      wing_cast=frame;
      std::fprintf(stderr,"Fork ability activated: actor=%u id=43 mouse_only=1 frame=%u update=%u\n",state.Id,frame,updates);
     }else wing_release=frame;
     power_stage=0;
     std::fflush(stderr);return;
    }
    if(gravity){
     if(enabled_now()==bool(gravity_cast))return;
     Trace_Gravity(mode,state.Unit,gravity_enemy,gravity_cast?"off":"on");
     engine::graphics::Request_Development_Stage_Capture();
     if(!gravity_cast){
      gravity_cast=frame;power_stage=0;
      std::fprintf(stderr,"Fork ability activated: actor=%u id=3 mouse_only=1 frame=%u update=%u\n",state.Id,frame,updates);
     }else{
      power_stage=4;state.Phase=8;
      std::fprintf(stderr,"Fork gravity complete: actor=%u frame=%u\n",state.Id,frame);
      if(gravity_release)*gravity_release=frame;
     }
     std::fflush(stderr);return;
    }
    if(!enabled_now())return;
    if(mixed){
     // Apply the same observation boundary to the hero. Keep the pair's
     // original timestamps so the verifier can still detect restarts.
     if(Target_Test().Cooldown(state.Unit,9)<=0)return;
     Trace_Mixed_Fleet(mode,"boosted");
     std::fprintf(stderr,"Fork mixed complete: actor=%u frame=%u\n",state.Id,frame);
     std::fflush(stderr);state.Phase=8;return;
    }
    if(solo){
     std::fprintf(stderr,"Fork hero turbo: actor=%u source=%u nebula=%u frame=%u\n",state.Id,
                  Read<unsigned>(state.Unit,0x54),unsigned(leaf::Is_Recently_Moving_Hierarchy_VM(state.Unit)),frame);
     state.Started=updates;
    }
    std::fprintf(stderr,"Fork ability activated: actor=%u id=%d mouse_only=1 frame=%u update=%u\n",state.Id,power,frame,updates);
    if(solo||Power_Probe())engine::graphics::Request_Development_Stage_Capture();
    std::fflush(stderr);power_stage=4;
    if(Turbo_Load_Enabled()){
     Trace_Turbo_Checkpoint(mode,state.Unit,"reactivated");
     state.Phase=8;return;
    }
    if(turbo){
     Queue_Gunboat_Move(mode,state,frame,"boost");
    }else if(base_writer){
     int count=0;
     if(!Sole_Selection(registry,state.Unit,count))throw std::runtime_error("Base power move lost sole selection");
     // Keep this lifecycle run separate from the firing comparison. Use the
     // native queue to fly back toward the attacking fleet's entry point.
     auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
     move->PlayerID=Read<int>(state.Unit,0x58);move->PosX=3050.f;move->PosY=-2640.f;move->PosZ=0.f;
     if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),move))
      throw std::runtime_error("Eriadu Tartan movement rejected");
     std::fprintf(stderr,"Fork base power move queued: actor=%u frame=%u x=3050 y=-2640\n",state.Id,frame);
    }
    if(base_ship||pair){paired.Cast=frame;state.Phase=8;return;}
    if(repeat_turbo&&!first_activation){first_activation=frame;return;}
    first_activation=0;
   }
  }
  if((box&&!second)||required!=0x3fffff||Restored_Hero()||grouped_hero!=0x3fffff){
   int count=0;
   if(!Sole_Selection(registry,state.Unit,count))return;
   std::fprintf(stderr,"Fork %s: actor=%u members=1 update=%u\n",box?"box replaced":Restored_Hero()?"aura selected":"flight selected",state.Id,updates);
  }
  std::fprintf(stderr,"Fork space player selection complete: id=%u native_selected=1 mouse_only=1 update=%u\n",state.Id,updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();
  if(minimap){
   // A point inside the radar on the 1280x720 recovery HUD.
   // The two retained fleets start on opposite sides of the map.
   // The Byss spawn is inside a 2800-unit nebula. Move out on radar
   // before clicking Turbo, then issue a second order in clear space.
   const bool approach=weaken&&target_test.Damage.Enabled&&power_stage==0;
   const float pixel[2]{Selection_Cycle()?40.f:Turbo_Save_Enabled()?36.f:approach?98.f:solo?(power_stage==0?104.f:120.f):(Read<float>(state.Unit,0x78)<0.f?65.f:126.f),Selection_Cycle()?609.f:Turbo_Save_Enabled()?591.f:approach?643.f:659.f};
   hover(pixel,5);
   std::fprintf(stderr,"Fork minimap hover: actor=%u pixel=%d,%d update=%u\n",
                state.Id,LOWORD(state.Point),HIWORD(state.Point),updates);
   std::fflush(stderr);
   return;
  }
  if(facing){
   // Drag from the selected ship itself before testing a drag on empty space.
   void* token=nullptr;
   float pixel[2]{float(LOWORD(state.Point)),float(HIWORD(state.Point))};
   if(leaf::Pick_Object_At_Point_SO(hud,pixel,&token)!=state.Unit)
    throw std::runtime_error("Facing probe lost the selected ship");
   std::memcpy(state.Start,static_cast<char*>(state.Unit)+0x78,12);
   std::fprintf(stderr,"Fork rotate start: actor=%u angle=%.5f update=%u\n",state.Id,Read<float>(state.Unit,0x8c),updates);
   SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,state.Point);
   state.Phase=9;state.Render=renders;state.Tick=GetTickCount();return;
  }
  state.Phase=4;
 }
 if(state.Phase==9){
  if(!waited(75))return;
  const int x=LOWORD(state.Point),y=HIWORD(state.Point);
  state.Point=MAKELPARAM(x+(x>client.right/2?-90:90),y+50);
  SendMessageA(Current().Window,WM_MOUSEMOVE,MK_RBUTTON,state.Point);
  leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
  state.Phase=10;state.Render=renders;state.Tick=GetTickCount();return;
 }
 if(state.Phase==10){
  if(!waited(75))return;
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  const auto before=queue->Count;
  SendMessageA(Current().Window,WM_RBUTTONUP,0,state.Point);
  auto* event=queue->Last;
  std::fprintf(stderr,"Fork rotate queued: actor=%u type=%d player=%d added=%d update=%u\n",
    state.Id,event?event->Type:-1,event?event->PlayerID:-1,queue->Count-before,updates);std::fflush(stderr);
  if(queue->Count!=before+1||!event||event->Type!=20||event->PlayerID!=Read<int>(state.Unit,0x58))
   throw std::runtime_error("Drag from selected ship did not queue Facing");
  state.Phase=11;state.Issued=updates;return;
 }
 if(state.Phase==11){
  const auto* pos=reinterpret_cast<const float*>(static_cast<char*>(state.Unit)+0x78);
  if(updates<state.Issued+30||leaf::GameObjectClass_Has_Active_Orders_OI(state.Unit))return;
  std::fprintf(stderr,"Fork rotate idle: actor=%u angle=%.5f moved=%.2f update=%u\n",
    state.Id,Read<float>(state.Unit,0x8c),std::sqrt(Distance2(pos,state.Start)),updates);std::fflush(stderr);
  state.Issued=0;state.Phase=4;
 }
 if(state.Phase==4){
  if(Modifiers())return;
  constexpr unsigned scout_steps=12;
  float offsets[scout_steps][2]{{0,0},{600,0},{0,600},{-600,0},{0,-600},{1000,500},{-1000,500},{500,-1000},{-500,-1000}};
  std::memcpy(state.Start,static_cast<char*>(state.Unit)+0x78,12);
  unsigned first=1;void* selected_anchor=nullptr;
  if(Scout_Enabled()&&!second){
   static bool inventory_reported=false;if(!inventory_reported){Report_Scout_Inventory(mode,registry,scene,hud,state.Unit,updates);inventory_reported=true;}
   // Only the explicit scout scenario stages closer through the SAME real
   // mouse move/arrival path. Ordinary movement and attack-only stay unchanged.
   const int local=Read<int>(state.Unit,0x58);
   auto* player=static_cast<leaf_f::FlagTableOwner*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),local));
   void* nearest=nullptr;float best=std::numeric_limits<float>::infinity();
   for(int i=0,count=Read<int>(registry,0x68);i<count;++i){auto* object=leaf::Cached_List_Element_At_Entry(registry,i);if(!object||object==state.Unit||(Read<unsigned char>(object,0x3a0)&2))continue;
    const int owner=Read<int>(object,0x58);if(owner<0||owner==local||!player||!leaf_f::Get_Flag_Is_One(player,owner)||!Fixed_Scout_Anchor(object))continue;
    if(Byss_Assault()&&std::strcmp(Attack_Type_Name(object),"EMPIRE_STAR_BASE_2"))continue;
    const float distance=Distance2(state.Start,reinterpret_cast<const float*>(static_cast<char*>(object)+0x78));
    if(std::isfinite(distance)&&distance>1.f&&distance<best){best=distance;nearest=object;}
   }
   if(!nearest)throw std::runtime_error("Scouting scenario has no actual fixed targetable rendered hostile anchor");
   selected_anchor=nearest;const auto* target=reinterpret_cast<const float*>(static_cast<char*>(nearest)+0x78);const float distance=std::sqrt(best);const float step=distance<2400.f?distance*.5f:1200.f;
   // A restored camera can put the cruiser close to the HUD. Preserve
   // the heading and try shorter clicks down to one twelfth of the leg.
   for(unsigned i=0;i<scout_steps;++i){
    const float fraction=step*(1.f-static_cast<float>(i)/scout_steps)/distance;
    offsets[i][0]=(target[0]-state.Start[0])*fraction;
    offsets[i][1]=(target[1]-state.Start[1])*fraction;
   }
   first=0;
   if(Byss_Attack()){
    // Reuse the measured Byss opening maneuver before the separate
    // right-click scout toward the station.
    offsets[0][0]=600.f;offsets[0][1]=0.f;
   }
  }
  const unsigned end=selected_anchor?scout_steps:9u;
  for(unsigned index=first;index<end;++index){
   const auto& offset=offsets[index];
   float target[3]{state.Start[0]+offset[0],state.Start[1]+offset[1],0};
   float pixel[2];if(!project(target,pixel))continue;
   void* token=nullptr;if(leaf::Pick_Object_At_Point_SO(hud,pixel,&token))continue;
   if(selected_anchor){auto& attack=Attack_State();
    if(Byss_Assault())attack.StationLeg=true;
    attack.ScoutAnchor=selected_anchor;attack.ScoutAnchorId=Read<unsigned>(selected_anchor,0x50);std::fprintf(stderr,"Fork space player fixed scout anchor: actor=%u target=%u type=%s targetable=1 model=1 locomotor=0 moving_ancestor=0 constructing=0 distance=%.1f update=%u\n",state.Id,attack.ScoutAnchorId,Attack_Type_Name(selected_anchor),double(std::sqrt(Distance2(state.Start,reinterpret_cast<const float*>(static_cast<char*>(selected_anchor)+0x78)))),updates);std::fflush(stderr);}
   std::memcpy(state.Target,target,12);state.Distance=Distance2(state.Start,state.Target);hover(pixel,5);std::fprintf(stderr,"Fork space player move candidate: id=%u world=%.1f,%.1f x=%.1f y=%.1f empty_pick=1 update=%u\n",state.Id,target[0],target[1],pixel[0],pixel[1],updates);std::fflush(stderr);return;
  }return;
 }
 if(state.Phase==5){if(Modifiers()||!waited(100))return;
  if(leaf::GameObjectClass_Has_Active_Orders_OI(state.Unit))throw std::runtime_error("Tactical controls unit received orders before the probe command");
  if(!::gameobject::Has_Selection_Flag(static_cast<GameObjectClass*>(state.Unit)))throw std::runtime_error("Tactical controls selection changed before the move command");
  state.Orders=false;std::memcpy(state.Start,static_cast<char*>(state.Unit)+0x78,12);state.Distance=Distance2(state.Start,state.Target);
  SendMessageA(Current().Window,WM_RBUTTONDOWN,MK_RBUTTON,state.Point);state.Phase=6;state.Render=renders;state.Tick=GetTickCount();state.Issued=updates;return;}
 if(state.Phase==6){
  if(state.Issued){
   if(!waited(75))return;

   static bool dragged=false;
   if(facing&&!dragged){
    const int x=LOWORD(state.Point),y=HIWORD(state.Point);
    const int dx=x>client.right/2?-100:100;
    const int dy=y>client.bottom/3?-52:52;
    std::fprintf(stderr,"Fork facing drag: actor=%u from=%d,%d to=%d,%d update=%u\n",
      state.Id,x,y,x+dx,y+dy,updates);std::fflush(stderr);
    state.Point=MAKELPARAM(x+dx,y+dy);
    SendMessageA(Current().Window,WM_MOUSEMOVE,MK_RBUTTON,state.Point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(state.Point));
    dragged=true;state.Render=renders;state.Tick=GetTickCount();return;
   }
   auto* queue=events::Outgoing_Field<events::Event_Queue>();
   const int before=queue->Count;
   SendMessageA(Current().Window,WM_RBUTTONUP,0,state.Point);
   dragged=false;
   static const bool check_clearance=engine::development::Environment("EAW_FORK_SPACE_CLEARANCE")=="1";
   if(check_clearance || (trace_scout && !second))clearance.Queued(state,*queue,before,updates,facing);
   if(minimap){
    auto* event=queue->Last;
    if(queue->Count!=before+1||!event||event->Type!=MoveToPositionEventClass::kEventType||
       event->PlayerID!=Read<int>(state.Unit,0x58))
     throw std::runtime_error("Minimap click did not queue a single position order for the selected player");
    auto* move=static_cast<MoveToPositionEventClass*>(event);
    state.Target[0]=move->PosX;state.Target[1]=move->PosY;state.Target[2]=move->PosZ;
    state.Distance=Distance2(state.Start,state.Target);
    if(solo){
     clearance.Unit=state.Unit;
     clearance.HasPath=false;
     ++clearance.Leg;
    }
    std::fprintf(stderr,"Fork minimap queued: actor=%u type=%d player=%d added=%d target=%.3f,%.3f update=%u\n",
      state.Id,event->Type,event->PlayerID,queue->Count-before,move->PosX,move->PosY,updates);
    std::fflush(stderr);
   }
   if(facing){
    auto* event=queue->Last;
    std::fprintf(stderr,"Fork facing queued: actor=%u type=%d player=%d added=%d update=%u\n",
      state.Id,event?event->Type:-1,event?event->PlayerID:-1,queue->Count-before,updates);std::fflush(stderr);
    if(queue->Count!=before+1||!event||event->Type!=19||event->PlayerID!=Read<int>(state.Unit,0x58))
     throw std::runtime_error("Right drag did not queue MoveToRayFacing");
   }
   state.Issued=0;state.Render=renders;state.Tick=GetTickCount();std::fprintf(stderr,"Fork space player move input released: id=%u update=%u\n",state.Id,updates);std::fflush(stderr);return;}
  const auto* position=reinterpret_cast<const float*>(static_cast<char*>(state.Unit)+0x78);const float moved=Distance2(position,state.Start),remaining=Distance2(position,state.Target);
  if(!state.MotionCaptured&&state.Orders&&moved>25.f){state.MotionCaptured=true;engine::graphics::Request_Development_Stage_Capture();}
  if(updates>=state.LastTrace+60){state.LastTrace=updates;std::fprintf(stderr,"Fork space player move progress: id=%u orders_seen=%u active_now=%u position=%.3f,%.3f,%.3f start=%.3f,%.3f target=%.3f,%.3f moved=%.3f remaining=%.3f update=%u\n",state.Id,unsigned(state.Orders),unsigned(leaf::GameObjectClass_Has_Active_Orders_OI(state.Unit)),double(position[0]),double(position[1]),double(position[2]),double(state.Start[0]),double(state.Start[1]),double(state.Target[0]),double(state.Target[1]),double(std::sqrt(moved)),double(std::sqrt(remaining)),updates);std::fflush(stderr);}
  if(state.Orders&&moved>25.f&&remaining<state.Distance-100.f){state.Phase=7;std::fprintf(stderr,"Fork space player move complete: id=%u native_orders=1 moved=%.3f distance_before=%.3f distance_after=%.3f mouse_only=1 update=%u\n",state.Id,double(std::sqrt(moved)),double(std::sqrt(state.Distance)),double(std::sqrt(remaining)),updates);std::fflush(stderr);engine::graphics::Request_Development_Stage_Capture();}
 }
}
}
