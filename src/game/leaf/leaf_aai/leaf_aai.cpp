#include "game/io/verbose_log.hpp"
#include "game/io/script_probe_scope.hpp"
#include "game/lua/script/chunk_cache.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/collision/object_extents.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/cinematic_input.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/leaf/leaf_fe/leaf_api_fe.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xy/leaf_api_xy.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/core/debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
// FleetBehaviorClass event source and fleet data, 0x140431925..14043193a.
struct FleetData_AAI { std::uint8_t Pad[0x40]; void* Target; std::int32_t TargetId; };
struct FleetSource_AAI { std::uint8_t Pad[0xc0]; FleetData_AAI* Fleet; };
static_assert(offsetof(FleetData_AAI, Target)==0x40);
static_assert(offsetof(FleetData_AAI, TargetId)==0x48);
static_assert(offsetof(FleetSource_AAI, Fleet)==0xc0);
// Intrusive object list: node +0x18 points to the object's embedded link.
struct ObjectLink_AAI { std::uint8_t Prefix[0x18]; };
struct TypeObject_AAI { std::uint8_t Prefix[0x18]; ObjectLink_AAI Link; std::uint8_t Pad[0x268]; void* Type; };
struct ObjectNode_AAI { void* Prev; ObjectNode_AAI* Next; void* Unused; ObjectLink_AAI* ObjectLink; };
struct ObjectList_AAI { std::uint8_t Pad[0x40]; ObjectNode_AAI Sentinel; };
static_assert(offsetof(TypeObject_AAI, Link)==0x18);
static_assert(offsetof(TypeObject_AAI, Type)==0x298);
static_assert(offsetof(ObjectNode_AAI, Next)==8);
static_assert(offsetof(ObjectNode_AAI, ObjectLink)==0x18);
static_assert(offsetof(ObjectList_AAI, Sentinel)==0x40);
struct Frame_AAI { std::uint8_t Pad[0x10]; std::uint32_t Number; };
struct FrameHolder_AAI { std::uint8_t Pad[0x20]; Frame_AAI* Frame; };
struct DisableObject_AAI { void** Vtable; std::uint8_t Pad08[0x2b0]; FrameHolder_AAI* FrameHolder; std::uint8_t Pad2c0[0xe0]; std::uint8_t Flags; };
struct DisableBehavior_AAI { void** Vtable; std::uint8_t Pad08[0x20]; DisableObject_AAI* Object; std::uint32_t EndFrame; };
static_assert(offsetof(Frame_AAI, Number)==0x10);
static_assert(offsetof(FrameHolder_AAI, Frame)==0x20);
static_assert(offsetof(DisableObject_AAI, FrameHolder)==0x2b8);
static_assert(offsetof(DisableObject_AAI, Flags)==0x3a0);
static_assert(offsetof(DisableBehavior_AAI, Object)==0x28);
static_assert(offsetof(DisableBehavior_AAI, EndFrame)==0x30);
struct CameraState_AAI {
 std::uint8_t Pad[0x348]; std::uint8_t Active; std::uint8_t Pad349; std::uint8_t Started; std::uint8_t Transition;
 std::uint8_t Pad34c[2]; std::uint8_t Initialized; std::uint8_t Suppressed; std::uint8_t Pad350[0x2c];
 std::uint32_t Counter; std::uint32_t CounterHigh;
};
static_assert(offsetof(CameraState_AAI, Active)==0x348);
static_assert(offsetof(CameraState_AAI, Started)==0x34a);
static_assert(offsetof(CameraState_AAI, Transition)==0x34b);
static_assert(offsetof(CameraState_AAI, Initialized)==0x34e);
static_assert(offsetof(CameraState_AAI, Suppressed)==0x34f);
static_assert(offsetof(CameraState_AAI, Counter)==0x37c);
static_assert(offsetof(CameraState_AAI, CounterHigh)==0x380);
template<class Fn> Fn Slot_AAI(void* object, std::size_t slot) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]); }
}
namespace leaf {
// FleetBehaviorClass slot 16; RAX at ret is the source's fleet record.
void* Remove_Fleet_Target_AAI(void* self, void* source, void* target) {
 Remove_Fleet_Contained_Object_AAF(self,source,target);
 auto* fleet=static_cast<FleetSource_AAI*>(source)->Fleet;
 if(fleet->Target==target) { fleet->Target=nullptr; fleet->TargetId=-2; }
 return fleet;
}
REIMPL_REPLACE(0x140431910, leaf::Remove_Fleet_Target_AAI);
// Original name unknown; preserves the null-link dereference in the original.
void Release_Objects_Of_Type_AAI(void* self, void* type) {
 auto* list=static_cast<ObjectList_AAI*>(self);
 for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
  auto* object=node->ObjectLink?reinterpret_cast<TypeObject_AAI*>(reinterpret_cast<std::uint8_t*>(node->ObjectLink)-offsetof(TypeObject_AAI,Link)):nullptr;
  // The intrusive link is at +0x18 of GameObjectClass, not at its start.
  if(object->Type==type) Release_Object_Resources_ZZ(object);
 }
}
REIMPL_REPLACE(0x1402b3960, leaf::Release_Objects_Of_Type_AAI);
bool Dispatch_Mouse_Position_AAI(std::uint32_t event,std::uint32_t packed) {
 (void)event;
 reimpl::original<void(*)(void*)>(0x140022ea0)(engine::application::Demo_Field<void,0x0>());
 float point[2]={static_cast<float>(static_cast<std::int16_t>(packed)),static_cast<float>(static_cast<std::int16_t>(packed>>16))};
 if(!engine::ui::Cinematic_Input_Flag(engine::ui::Modal_State()) && !Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),11,point)) {
  if(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()==0) { float copy[2]={point[0],point[1]}; Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),7,copy); }
  else { const bool query=*reimpl::at<std::uint8_t>(0x140a61eb9)!=0; *engine::ui::Command_Bar_At<float,0x140b2a08c>()=point[0]; *engine::ui::Command_Bar_At<float,0x140b2a090>()=point[1]; if(query) reimpl::original<bool(*)(void*)>(0x1402e7430)(engine::ui::Command_Bar_At<void,0x140b27f60>()); }
 }
 return true;
}
REIMPL_REPLACE(0x140063290, leaf::Dispatch_Mouse_Position_AAI);
std::uintptr_t Begin_Behavior_Disable_AAI(void* self,std::uint32_t duration,void* attachment) {
 auto* behavior=static_cast<DisableBehavior_AAI*>(self);
 if(!(behavior->Object->Flags&0x10)) {
  behavior->Object->Flags|=0x10;
  for(auto* id=reimpl::at<const std::int32_t>(0x1408b38f0);id!=reimpl::at<const std::int32_t>(0x1408b3900);++id) {
   // signature from call site 0x1406472e9: RCX receiver, EDX behavior id.
   void* member=Slot_AAI<void*(*)(void*,std::int32_t)>(behavior->Object,2)(behavior->Object,*id);
   // signature from call site 0x1406472f7: only RCX; RDX is vtable scratch.
   if(member) Slot_AAI<void(*)(void*)>(member,24)(member);
  }
 }
 // signature from call site 0x140647316: only RCX is defined after the loop.
 Slot_AAI<void(*)(void*)>(self,23)(self);
 if(leaf::Timeout_Check_Field_2BC_Entry(behavior->Object)) Begin_Timed_Effect_UQ(behavior->Object,0.3f);
 behavior->EndFrame=behavior->Object->FrameHolder->Frame->Number+duration;
 if(attachment) return reinterpret_cast<std::uintptr_t>(Create_Attached_Object_AAD(behavior->Object,attachment));
 return 0;
}
REIMPL_REPLACE(0x140647290, leaf::Begin_Behavior_Disable_AAI);
void Update_Battle_Camera_AAI(void* self) {
 auto* state=static_cast<CameraState_AAI*>(self); state->Started=0; state->Counter=0;
 void* game=*engine::modes::Manager_Field<void*,0x38>(); if(!game)return;
 if(*engine::config::Game_Constants_Field<std::uint8_t,0x15d2>()&&state->Initialized&&!state->Suppressed) {
  reimpl::original<void(*)(void*,std::uint8_t)>(0x14044cd50)(engine::ui::Modal_State(),1);
  ::tiny::Set_Byte_Field<0xf>(engine::ui::Modal_State(),1);
  // signature from call sites 0x1402ccc5b/0x1402ccc6c: RCX only; EAX tested.
  if(Slot_AAI<std::int32_t(*)(void*)>(game,28)(game)!=1&&Slot_AAI<std::int32_t(*)(void*)>(game,28)(game)==2) {
   state->Started=Start_Battle_Camera_ZZ(self,game);
   if(state->Started) { state->Counter=1;state->CounterHigh=0;state->Transition=1;state->Active=1; }
  }
 }
 if(!state->Started) {
  if(!state->Initialized) {state->Initialized=1;return;}
  if(!state->Suppressed) {
   reimpl::original<void(*)(void*,std::uint8_t)>(0x14044cd50)(engine::ui::Modal_State(),0);
   ::tiny::Set_Byte_Field<0xf>(engine::ui::Modal_State(),1);
   *engine::ui::Modal_Field<std::uint8_t,0x83>()=1;
  }
 }
 if(!state->Initialized)state->Initialized=1;
}
REIMPL_REPLACE(0x1402ccbf0, leaf::Update_Battle_Camera_AAI);
}

namespace {
// Shared object projections from the assigned routines' accesses.
struct Unit_AAI {
 void** Vtable; std::uint8_t Pad08[0x44]; std::uint32_t Owner;
 std::uint32_t Id; std::uint32_t PreviousId; std::uint32_t Player; float Health;
 std::uint8_t Pad60[0x18]; float Position[3]; float Facing[3];
 std::uint8_t Pad90[0x70]; void* Effects; std::uint8_t Pad108[0x50]; void* Weapon;
 std::uint8_t Pad160[0xc8]; void* Movement; std::uint8_t Pad230[0x68]; void* Type;
 std::uint8_t Pad2a0[0x10]; Unit_AAI* Related; std::uint8_t Pad2b8[0xa9]; std::int8_t WeaponTag;
 std::uint8_t Pad362[7]; std::int8_t PositionTag; std::uint8_t Pad36a[0x24]; std::int8_t AttachmentTag;
};
static_assert(offsetof(Unit_AAI, Owner)==0x4c);
static_assert(offsetof(Unit_AAI, Id)==0x50);
static_assert(offsetof(Unit_AAI, PreviousId)==0x54);
static_assert(offsetof(Unit_AAI, Player)==0x58);
static_assert(offsetof(Unit_AAI, Health)==0x5c);
static_assert(offsetof(Unit_AAI, Position)==0x78);
static_assert(offsetof(Unit_AAI, Facing)==0x84);
static_assert(offsetof(Unit_AAI, Effects)==0x100);
static_assert(offsetof(Unit_AAI, Weapon)==0x158);
static_assert(offsetof(Unit_AAI, Movement)==0x228);
static_assert(offsetof(Unit_AAI, Type)==0x298);
static_assert(offsetof(Unit_AAI, Related)==0x2b0);
static_assert(offsetof(Unit_AAI, WeaponTag)==0x361);
static_assert(offsetof(Unit_AAI, PositionTag)==0x369);
static_assert(offsetof(Unit_AAI, AttachmentTag)==0x38e);
struct Game_AAI { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Game_AAI, Registry)==0x18);
void* Registry_AAI(){return (*engine::modes::Manager_Field<Game_AAI*,0x38>())->Registry;}
struct BuildRecord_AAI { std::uint64_t Key; void* Type; };
static_assert(sizeof(BuildRecord_AAI)==0x10);
static_assert(offsetof(BuildRecord_AAI, Type)==8);
struct BuildSettings_AAI { std::uint8_t Pad[0x2fc0]; BuildRecord_AAI* Records; std::int32_t Count; };
struct Player_AAI { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; BuildSettings_AAI* Settings; std::uint8_t Pad70[0x118]; void* ConstructionType; };
struct RecordList_AAI { std::uint8_t Pad[8]; ObjectNode_AAI Sentinel; };
static_assert(offsetof(BuildSettings_AAI, Records)==0x2fc0);
static_assert(offsetof(BuildSettings_AAI, Count)==0x2fc8);
static_assert(offsetof(Player_AAI, Id)==0x4c);
static_assert(offsetof(Player_AAI, Settings)==0x68);
static_assert(offsetof(Player_AAI, ConstructionType)==0x188);
static_assert(offsetof(RecordList_AAI, Sentinel)==8);
struct SignalObject_AAI { std::uint8_t Pad[0x38]; std::uint8_t SignalGenerator[0x20]; };
static_assert(offsetof(SignalObject_AAI, SignalGenerator)==0x38);
struct RefreshUI_AAI {
 std::uint8_t Active; std::uint8_t Pad01[0x60f]; game_stl::String Filename;
 std::uint8_t Pad630[0x9b8]; std::uintptr_t Context;
 std::uint8_t Padff0[0x112c]; std::int32_t Mode; std::uint8_t Pad2120[0x6a8];
 std::uintptr_t Parameters[31];
};
static_assert(offsetof(RefreshUI_AAI, Active)==0);
static_assert(offsetof(RefreshUI_AAI, Filename)==0x610);
static_assert(offsetof(RefreshUI_AAI, Context)==0xfe8);
static_assert(offsetof(RefreshUI_AAI, Mode)==0x211c);
static_assert(offsetof(RefreshUI_AAI, Parameters)==0x27c8);
}
namespace leaf {
void Ensure_Player_Construction_AAI(void* self) {
 auto* player=static_cast<Player_AAI*>(self);if(!player->ConstructionType)return;
 auto* objects=static_cast<DynamicVectorClass<void*>*>(Collect_Objects_Of_Type_BQ(Registry_AAI(),player->ConstructionType,nullptr));
 if(!objects||objects->ActiveCount<=0||!objects->Vector[0])return;
 void* planet=objects->Vector[0];
 // signature from call site 0x1402812a5: RCX object, EDX interface id 6.
 void* builder=Slot_AAI<void*(*)(void*,std::int32_t)>(planet,2)(planet,6);if(!builder)return;
 const auto count=player->Settings->Count;
 for(std::int32_t i=0;i<count;++i){
  void* type=player->Settings->Records[i].Type;
  auto* list=static_cast<RecordList_AAI*>(Record72_At_Index_Entry(Registry_AAI(),player->Id));
  bool found=false;
  for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next){
   void* object=node->ObjectLink?reinterpret_cast<std::uint8_t*>(node->ObjectLink)-0x18:nullptr;
   if(object&&GameObject_Get_Effective_Type_OV(object)==type){found=true;break;}
  }
  if(!found)Create_Constructed_Object_AAC(builder,type,planet,player->Id);
 }
}
REIMPL_REPLACE(0x140281240, leaf::Ensure_Player_Construction_AAI);
bool End_Target_Light_Effect_AAI(void* self,void* object,void* target){
 if(!object||!target)return false;
 Change_Object_Animation_YF(object,0x23,0xffff,0,0.2f,1.0f,0,0,0,0);
 Remove_Named_Object_Effect(self,object,target,0);
 // signature from call site 0x1406fe5fc: RCX target, EDX interface id 0x30.
 void* light=Slot_AAI<void*(*)(void*,std::int32_t)>(target,2)(target,0x30);
 if(light){
  End_Light_Effect_AAF(light,target);
  void* dispatcher=engine::signals::Get_Dispatcher();
  Dispatch_Optional_Signal_UB(dispatcher,static_cast<SignalObject_AAI*>(object)->SignalGenerator,0x29,0);
 }
 return true;
}
REIMPL_REPLACE(0x1406fe570, leaf::End_Target_Light_Effect_AAI);
bool Refresh_Command_Bar_AAI(void* self){
 auto* ui=static_cast<RefreshUI_AAI*>(self);if(!ui->Active)return true;
 game_stl::String filename;Copy_String_Construct(&filename,&ui->Filename);
 Clear_UI_Resources_VW(self,0,0,0); // rule 9: volatile pass-throughs are don't-care.
 auto* a=ui->Parameters;
 const auto result=Initialize_Command_Bar_AAB(self,&filename,ui->Context,a[23],a[25],a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],a[9],a[10],a[11],a[12],a[13],a[14],a[15],a[16],a[17],a[18],a[19],a[20],a[22],a[21],a[24],a[26],a[27],a[28],a[29],a[30],1);
 if(ui->Mode==1)Reset_Selection_Display_ZD(self);
 game_stl::Tidy(&filename);return static_cast<std::uint8_t>(result)!=0;
}
REIMPL_REPLACE(0x1402ea110, leaf::Refresh_Command_Bar_AAI);
}

namespace {
struct EventPosition_AAI { std::uint8_t Pad[0x48]; std::uint32_t SourceId; std::uint32_t TargetId; std::uint32_t Value; float Position[3]; std::uint8_t UsePosition; };
static_assert(offsetof(EventPosition_AAI, SourceId)==0x48);
static_assert(offsetof(EventPosition_AAI, TargetId)==0x4c);
static_assert(offsetof(EventPosition_AAI, Value)==0x50);
static_assert(offsetof(EventPosition_AAI, Position)==0x54);
static_assert(offsetof(EventPosition_AAI, UsePosition)==0x60);
struct MoveData_AAI { std::uint8_t Pad[8]; std::int32_t Frame; std::uint8_t Pad0c[0xc]; void* Sound; std::uint8_t Pad20[8]; float Damage; };
static_assert(offsetof(MoveData_AAI, Frame)==8);
static_assert(offsetof(MoveData_AAI, Sound)==0x18);
static_assert(offsetof(MoveData_AAI, Damage)==0x28);
}
namespace leaf {
void Execute_Object_Position_Event_AAI(void* self){
 auto* event=static_cast<EventPosition_AAI*>(self);
 for(std::int32_t i=0;i<3;++i)event->Position[i]=net::Quantize_Range(net::Event_Quantizers().data(),event->Position[i],i+1);
 auto lookup=[](std::uint32_t id){return ::collision::Find_Object_By_Id(Registry_AAI(),id);};
 auto* source=static_cast<Unit_AAI*>(lookup(event->SourceId));auto* target=event->TargetId==0x3fffff?nullptr:static_cast<Unit_AAI*>(lookup(event->TargetId));
 if(!source||(!target&&!event->UsePosition))return;
 bool checkMode=true;
 if(source->WeaponTag==-1){
  if(source->PositionTag==-1){if(source->AttachmentTag==-1)return;}
  else if(source->AttachmentTag==-1)checkMode=false;
 }
 if(checkMode){
  void* game=*engine::modes::Manager_Field<void*,0x38>();if(!game)return;
  // signature from call site 0x14040a4b1: RCX game, EDX event value.
  void* context=Slot_AAI<void*(*)(void*,std::uint32_t)>(game,68)(game,event->Value);
  if(!context||!Singleton_Gate_Check_Entry(context))return;
 }
 auto ready=[&](){return source->Weapon&&!(Range_Fraction_Of_Global_Clamped(source->Weapon)<0.99f);};
 if(source->PositionTag!=-1){
  if(!ready())return;
  // signature from call site 0x14040a50a: RCX source, EDX interface id 0x37.
  void* member=Slot_AAI<void*(*)(void*,std::int32_t)>(source,2)(source,0x37);
  if(member)Set_Pending_Position_VY(member,reinterpret_cast<const std::uint32_t*>(target&&!event->UsePosition?target->Position:event->Position));
 }else if(source->AttachmentTag!=-1){
  void* hardpoint=reimpl::original<void*(*)(void*)>(0x140394e60)(source);
  if(hardpoint&&target)Attach_Target_In_Range_UO(hardpoint,target,event->Value);
 }else{
  if(!ready())return;
  // signature from call site 0x14040a59d: RCX source, EDX interface id 0x2f.
  void* weapon=Slot_AAI<void*(*)(void*,std::int32_t)>(source,2)(source,0x2f);if(!weapon)return;
  Fire_Weapon_At_Object_AAD(weapon,source,target);
 }
 float zero[3]={0,0,0};
 auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(Registry_AAI(),0x67,source->Player,-1,zero,0.0f,0x7fffffff,-1));
 if(objects)for(std::int32_t i=0;i<objects->ActiveCount;++i)if(objects->Vector[i])Destroy_Object_ZI(objects->Vector[i],1);
}
REIMPL_REPLACE(0x14040a3b0, leaf::Execute_Object_Position_Event_AAI);
std::uint32_t Update_Movement_Damage_AAI(void* self,void* object,std::int32_t frame){
 auto* unit=static_cast<Unit_AAI*>(object);if(!unit||!unit->Movement)return 0x80650002;
 auto* move=static_cast<MoveData_AAI*>(unit->Movement);
 if(move->Frame<=frame){
  if(move->Frame==frame){
   void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),unit->Player);
   if(owner==Current_Pointer(::players::Primary_Field<void>()))Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),move->Sound,unit,0.0f,0);
  }
  Take_Damage_ZT(unit,1,move->Damage/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),unit,nullptr,nullptr,nullptr,0,1,0xffffffff,0,nullptr,0,nullptr);
  auto* target=static_cast<Unit_AAI*>(Damage_Nearby_Enemies_AAA(self,unit));
  if(target&&unit->Movement){
   float speed=collision::Collision_Type_Speed(unit->Type,unit);
   float x=target->Position[0]-unit->Position[0],y=target->Position[1]-unit->Position[1],z=target->Position[2]-unit->Position[2];
   float length=foundation::Square_Root((x*x+y*y)+z*z);
   if(length>0.0f){float inverse=1.0f/length;x=x*inverse;y=inverse*y;z=inverse*z;}
   float position[3]={x*speed+unit->Position[0],y*speed+unit->Position[1],z*speed+unit->Position[2]};
   Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(unit),position,0);
  }
 }
 return 0x650000;
}
REIMPL_REPLACE(0x1406379a0, leaf::Update_Movement_Damage_AAI);
}

namespace {
struct DialogEvent_AAI { std::int32_t Kind; std::uint32_t Pad; game_stl::String Name; std::uint8_t Checked; };
struct DialogEntry_AAI { std::uint8_t Pad[0x30]; void* Object; };
struct DialogLookup_AAI { void* First; DialogEntry_AAI* Entry; };
static_assert(offsetof(DialogEvent_AAI, Kind)==0);
static_assert(offsetof(DialogEvent_AAI, Name)==8);
static_assert(offsetof(DialogEvent_AAI, Checked)==0x28);
static_assert(offsetof(DialogEntry_AAI, Object)==0x30);
static_assert(offsetof(DialogLookup_AAI, Entry)==8);
}
namespace leaf {
std::uintptr_t Dispatch_Tech_Dialog_Event_AAI(void* self){
 auto* event=static_cast<DialogEvent_AAI*>(self);
 if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Tech_Tree().Dialog))return 0;
 auto matches=[&](const char* name,std::size_t size){return event->Name.Size==size&&std::memcmp(event->Name.c_str(),name,size)==0;};
 if(event->Kind==0||(event->Kind==1&&matches("IDC_BUTTON_CLOSE",16)))return End_Tactical_UI_Mode_NA();
 if(event->Kind==2&&event->Checked){
  if(matches("IDC_DROID_LOG_RADIO",19)){End_Tactical_UI_Mode_NA();Show_Droid_Log_Dialog_VG();return 0;}
  if(matches("IDC_DATA_CHART_RADIO",20)){End_Tactical_UI_Mode_NA();Show_Campaign_Chart_XK();return 0;}
  if(matches("IDC_SUMMARY_SCREEN_RADIO",24)){End_Tactical_UI_Mode_NA();if(!*reimpl::at<std::uint8_t>(0x140a62590))Show_Production_Summary_YX(*engine::modes::Manager_Field<void*,0x38>());return 0;}
  if(!matches("IDC_TECH_TREE_RADIO",19)){
   if(matches("IDC_TECH_TREE_LAND",18))engine::ui::Tech_Tree().Space=0;
   else if(matches("IDC_TECH_TREE_SPACE",19))engine::ui::Tech_Tree().Space=1;
   else return 0;
  }
  End_Tactical_UI_Mode_NA();Initialize_Tech_Tree_Dialog_VB();return 0;
 }
 if(event->Kind==17){
  game_stl::String key;Copy_String_Construct(&key,Uppercase_Thread_String_UB(&event->Name));
  std::uint64_t hash=0xcbf29ce484222325;
  for(std::uint64_t i=0;i<key.Size;++i)hash=(hash^static_cast<std::uint8_t>(key.c_str()[i]))*0x100000001b3;
  auto value=static_cast<std::uint32_t>(hash)&0x7fffffff;
  std::int32_t seed=static_cast<std::int32_t>((value%127773)*16807-(value/127773)*2836);
  if(seed<0)seed=static_cast<std::int32_t>(static_cast<std::uint32_t>(seed)+0x7fffffff);
  DialogLookup_AAI out;
  auto* result=static_cast<DialogLookup_AAI*>(Find_String_Hash_Position_KO(engine::ui::Tech_Tree_Map(),&out,&key,static_cast<std::uint64_t>(static_cast<std::int64_t>(seed))));
  if(result->Entry&&result->Entry!=static_cast<DialogEntry_AAI*>(engine::ui::Tech_Tree_Map_Sentinel())){
   leaf::Reset_Command_Counter_AA(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,1);
   Select_Object_And_Layout_AAD(engine::ui::Command_Bar_At<void,0x140b27f60>(),result->Entry->Object);
  }
  game_stl::Tidy(&key);
 }
 return 0;
}
REIMPL_REPLACE(0x14011e820, leaf::Dispatch_Tech_Dialog_Event_AAI);
std::uint32_t Initialize_Perception_System_AAI(){
 engine::verbose::Log("AI startup", "perception");
 engine::ai::Bind_Perception_Runtime();
 bool ok=true;
 ok=(Load_Perception_Enums_WW()!=0)&&ok;
 ok=(Initialize_Perception_Tokens_XY()!=0)&&ok;
 ok=folded::Return_True()&&ok;
 engine::verbose::Log("AI startup", "evaluators and hints");
 ok=(Load_Evaluator_Directory_AAD(*&engine::ai::Evaluator_Registry_Slot(),0)!=0)&&ok;
 ok=(Load_AI_Hint_Sets_WW()!=0)&&ok;
 using InitializeManager=bool(*)(void*,void*,std::uint8_t);
 engine::verbose::Log("AI startup", "perception manager");
 ok=engine::ai::Initialize_Perception_Manager(engine::ai::Perception_Manager_Slot(),The_Archive_Manager(),0)&&ok;
 engine::verbose::Log("AI startup", "goals");
 ok=(Load_Goal_Directory_WQ(static_cast<void*>(engine::ai::Goal_Registry_Slot()),0)!=0)&&ok;
 ok=(Load_Goal_Functions_WS(engine::ai::Proposal_Registry_Slot(),0)!=0)&&ok;
 engine::verbose::Log("AI startup", "Lua plans");
 {
  // Initial directory pass only. Never keep closures or misses across reloads.
  engine::io::ScriptProbeScope probes(engine::io::ScriptProbeScope::Pass::PlanDirectory);
  engine::lua::ScriptChunkScope chunks;
  ok=Load_Plan_Directories_AAD(static_cast<void*>(engine::ai::Plan_Registry_Slot()),0)&&ok;
  engine::verbose::Log("AI startup","reused chunks=%u loose misses=%u",chunks.Hits(),probes.Hits());
 }
 engine::verbose::Log("AI startup", "templates");
 ok=(Load_AI_Template_Directory_XB(static_cast<void*>(engine::ai::Template_Registry_Slot()),0)!=0)&&ok;
 void* manager=engine::ai::Get_Personality_Manager();
 engine::verbose::Log("AI startup", "personalities");
 ok=(Load_AI_Player_Files_XW(manager,0)!=0)&&ok;
 engine::verbose::Log("AI startup", "functions and terrain");
 ok=(Initialize_Perception_Functions_WV()!=0)&&ok;
 Load_Contrast_Definitions_ZW(engine::ai::Contrast_Field<std::uint64_t,0x140b396a0>(),engine::ai::Contrast_Field<std::uint64_t,0x140b396a8>(),engine::ai::Contrast_Field<void,0x140b396b0>());
 Load_Terrain_Effectiveness_WS();return ok?1u:0u;
}
REIMPL_REPLACE(0x1404753b0, leaf::Initialize_Perception_System_AAI);
}

namespace {
struct Reward_AAI { std::uint8_t Pad[0x50]; game_stl::String TypeName; game_stl::String Enabled; game_stl::String Style; };
struct NamedType_AAI { std::uint8_t Pad[0xf8]; game_stl::String Name; };
struct BeamEffect_AAI { std::uint8_t Pad[0x130]; std::int32_t State; std::int32_t Frames; };
struct BeamBehavior_AAI { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x154]; float Duration; };
struct BeamList_AAI { std::uint32_t Pad[4]; std::uint32_t ObjectId; };
struct BeamListEntry_AAI { BeamList_AAI** First; std::uint64_t Count; };
struct ChanceSettings_AAI { std::uint8_t Pad[0x11]; std::uint8_t Unconditional; };
struct AreaBehavior_AAI { void** Vtable; std::uint8_t Pad08[0x168]; ChanceSettings_AAI* Settings; std::uint8_t Chance[0x28]; float Minimum; float Maximum; std::uint8_t Pad1a8[4]; float Radius; float Ramp; };
struct ShieldObject_AAI { std::uint8_t Pad[0xf0]; void* Shields; };
struct AreaEffects_AAI { std::uint8_t Pad[0xe0]; float Radius; float Radius2; std::uint8_t Active; };
static_assert(offsetof(Reward_AAI, TypeName)==0x50);
static_assert(offsetof(Reward_AAI, Enabled)==0x70);
static_assert(offsetof(Reward_AAI, Style)==0x90);
static_assert(offsetof(NamedType_AAI, Name)==0xf8);
static_assert(offsetof(BeamEffect_AAI, State)==0x130);
static_assert(offsetof(BeamEffect_AAI, Frames)==0x134);
static_assert(offsetof(BeamBehavior_AAI, Name)==0x18);
static_assert(offsetof(BeamBehavior_AAI, Duration)==0x18c);
static_assert(offsetof(BeamList_AAI, ObjectId)==0x10);
static_assert(offsetof(BeamListEntry_AAI, First)==0);
static_assert(offsetof(BeamListEntry_AAI, Count)==8);
static_assert(offsetof(ChanceSettings_AAI, Unconditional)==0x11);
static_assert(offsetof(AreaBehavior_AAI, Settings)==0x170);
static_assert(offsetof(AreaBehavior_AAI, Chance)==0x178);
static_assert(offsetof(AreaBehavior_AAI, Minimum)==0x1a0);
static_assert(offsetof(AreaBehavior_AAI, Maximum)==0x1a4);
static_assert(offsetof(AreaBehavior_AAI, Radius)==0x1ac);
static_assert(offsetof(AreaBehavior_AAI, Ramp)==0x1b0);
static_assert(offsetof(ShieldObject_AAI, Shields)==0xf0);
static_assert(offsetof(AreaEffects_AAI, Radius)==0xe0);
static_assert(offsetof(AreaEffects_AAI, Radius2)==0xe4);
static_assert(offsetof(AreaEffects_AAI, Active)==0xe8);
}
namespace leaf {
void Reward_Object_Highlight_AAI(void* self){
 auto* reward=static_cast<Reward_AAI*>(self);if(!reward->TypeName.Size||!reward->Enabled.Size)return;
 void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->TypeName.c_str());
 auto* objects=static_cast<DynamicVectorClass<Unit_AAI*>*>(Collect_Objects_Of_Type_BQ(Registry_AAI(),type,nullptr));
 if(!objects->ActiveCount)return;Unit_AAI* unit=objects->Vector[0];if(!unit)return;
 bool enabled=foundation::Parse_Integer(reward->Enabled.c_str())!=0;
 std::int32_t style=-1;if(reward->Style.Size)style=foundation::Parse_Integer(reward->Style.c_str());
 auto* name=static_cast<NamedType_AAI*>(unit->Type);
 if(enabled){
  Story_Log_Printf_NL("STORY REWARD - Highlighting object %s\015\012",name->Name.c_str());
  float zero[3]={0,0,0};Create_Object_Highlight_AAE(unit,zero,0);
  if(style!=-1){float point[3]={unit->Position[0],unit->Position[1],unit->Position[2]};Create_UI_Effect_YX(engine::ui::Command_Bar_At<void,0x140b27f60>(),point,-1.0f,style,0,unit);}
 }else{
  Story_Log_Printf_NL("STORY REWARD - Unhighlighting object %s\015\012",name->Name.c_str());
  gameobject::Release_Light_Effect_Object(reinterpret_cast<GameObjectClass*>(unit));
  if(style!=-1)reimpl::original<void(*)(void*,std::int32_t)>(0x1402ff240)(engine::ui::Command_Bar_At<void,0x140b27f60>(),style);
 }
}
REIMPL_REPLACE(0x14045f3f0, leaf::Reward_Object_Highlight_AAI);
void Update_Beam_Target_AAI(void* self,void* object){
 auto* behavior=static_cast<BeamBehavior_AAI*>(self);auto* source=static_cast<Unit_AAI*>(object);if(!source||!source->Effects)return;
 auto* effects=static_cast<BeamEffect_AAI*>(source->Effects);if(!effects->State)return;
 auto* entry=static_cast<BeamListEntry_AAI*>(Find_Crc_Keyed_Entry(effects,*reinterpret_cast<const std::string*>(&behavior->Name)));
 if(!entry->Count)return;
 auto* target=static_cast<Unit_AAI*>(::collision::Find_Object_By_Id(Registry_AAI(),(*entry->First)->ObjectId));if(!target)return;
 Unit_AAI* effective=gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target))?target->Related:target;
 if(!Check_Target_With_Script_Override(self,source,effective,nullptr)||Check_Target_Exclusion_With_Script_Override(self,source,effective,nullptr)){
  Clear_Object_Emitter_UU(self,source,target);effects->State=0;return;
 }
 const auto state=effects->State;if(state!=1&&state!=2)return;
 float heading[4];Direction_To_Euler_BV(heading,source->Position,target->Position);
 // GameObjectClass Query_Interface slot 2, 0x140388d50; slot 94 receives heading.
 void* mover=Slot_AAI<void*(*)(void*,std::int32_t)>(source,2)(source,1);
 // signature from call sites 0x140705f64/0x140705fed: RCX mover, RDX heading; R8 is vtable scratch.
 if(mover)Slot_AAI<void(*)(void*,const float*)>(mover,94)(mover,heading);
 if(state==1){
  if(!Heading_Difference_Within(source->Facing,heading,0.1f))return;
  effects=static_cast<BeamEffect_AAI*>(source->Effects);if(!effects)return;
  effects->State=2;effects->Frames=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*behavior->Duration);
  Change_Object_Animation_YF(source,0x2d,0,1,0.2f,1.0f,0,0,0,0);Apply_Effect_To_Two_Objects_CG(self,source,target);
 }else{
  Disable_Named_Emitter_NF(self,source,reinterpret_cast<std::uintptr_t>(target));
  effects=static_cast<BeamEffect_AAI*>(source->Effects);if(!effects)return;
  effects->Frames=static_cast<std::int32_t>(static_cast<std::uint32_t>(effects->Frames)-1);
  Apply_Beam_Damage_ZZ(self,source,target);
  if(effects->Frames<=0)Clear_Object_Emitter_UU(self,source,target);
 }
}
REIMPL_REPLACE(0x140705e50, leaf::Update_Beam_Target_AAI);
bool Apply_Probabilistic_Area_Damage_AAI(void* self,void* object,void* target){
 auto* behavior=static_cast<AreaBehavior_AAI*>(self);auto* source=static_cast<Unit_AAI*>(object);auto* other=static_cast<Unit_AAI*>(target);
 // signature from call site 0x1406fe8b0: RCX receiver, incoming RDX source and R8 target.
 if(!Slot_AAI<bool(*)(void*,void*,void*)>(self,5)(self,object,target))return false;
 auto* shields=static_cast<ShieldObject_AAI*>(object)->Shields;
 if(shields&&::leaf::Ratio_110_At_Most_Limit_Entry(shields))return false;
 auto* effects=static_cast<AreaEffects_AAI*>(source->Effects);if(!effects)return false;
 if(!behavior->Settings->Unconditional&&other){
  if(effects->Active==1)return true;
  float x=source->Position[0]-other->Position[0],y=source->Position[1]-other->Position[1],z=source->Position[2]-other->Position[2];float squared=(x*x+y*y)+z*z;
  if(behavior->Minimum*behavior->Minimum>squared||squared>behavior->Maximum*behavior->Maximum)return false;
  DynamicVectorClass<void*> objects;engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);objects.Vector=nullptr;objects.ActiveCount=0;objects.VectorMax=0;objects.IsAllocated=-1;
  bool success=false;
  if(Collect_Unlisted_First_MD(self,object,behavior->Radius,&objects)){
   // signature from call site 0x1406fe9c5: RCX embedded chance object, XMM1 converted count.
   float chance=Slot_AAI<float(*)(void*,float)>(behavior->Chance,2)(behavior->Chance,static_cast<float>(objects.ActiveCount));
   float lower=chance<0.0f?0.0f:chance; // MAXSS selects second operand for NaN.
   float probability=lower<=1.0f?lower:1.0f;
   if(lower!=lower)probability=lower;
   success=!(leaf_h::Random_Unit()>=probability);
  }
  if(objects.Vector){
   if(objects.IsAllocated){using Heap=void*(*)();using Free=int(*)(void*,std::uint32_t,void*);(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,objects.Vector);}
   else game_stl::Game_Delete(objects.Vector,0);
  }
  if(!success)return false;
 }
 bool ramped=false;float radius=behavior->Radius;
 if(behavior->Ramp>0.0f){
  // signature from call site 0x1406fea33: RCX only; signed EAX frame count.
  const auto frames=Slot_AAI<std::int32_t(*)(void*)>(self,3)(self);
  float scaled=((static_cast<float>(frames)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()))/behavior->Ramp)*behavior->Radius;
  if(behavior->Radius>=scaled){radius=scaled;ramped=true;}
 }
 if(!Apply_Area_Damage_ZZ(self,object,radius))return false;
 if(ramped){effects->Radius=radius;effects->Radius2=radius;effects->Active=1;}
 Set_Object_Animation_CL(source,0x1f,0xffff,1.0f);Apply_Effect_To_Two_Objects_CG(self,source,other);Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(source),0xe);return true;
}
REIMPL_REPLACE(0x1406fe880, leaf::Apply_Probabilistic_Area_Damage_AAI);
}

namespace {
struct MembershipList_AAI { std::uint8_t Storage[0x48]; };
struct SpatialIndex_AAI { std::uint8_t Storage[0x38]; };
struct RegistryMode_AAI { std::uint8_t Pad[0x18]; void* Primary; void* Secondary; };
static_assert(sizeof(MembershipList_AAI)==0x48);
static_assert(sizeof(SpatialIndex_AAI)==0x38);
static_assert(offsetof(RegistryMode_AAI, Primary)==0x18);
static_assert(offsetof(RegistryMode_AAI, Secondary)==0x20);
// Registry layout from 0x14029c800; arrays retain their original 0x48/0x38 strides.
struct RegistryState_AAI {
 std::uint8_t Pad0[0x18];
 std::int32_t PlayerCount;
 std::uint8_t Pad1c[0x4];
 RegistryMode_AAI* Mode;
 std::uint8_t Pad28[0x10];
 MembershipList_AAI Objects;
 std::uint8_t Pad80[0x48];
 MembershipList_AAI* PlayerObjects;
 SpatialIndex_AAI* PlayerSpatial;
 SpatialIndex_AAI* SpatialA;
 SpatialIndex_AAI* SpatialB;
 MembershipList_AAI Units;
 MembershipList_AAI Structures;
 MembershipList_AAI Projectiles;
 MembershipList_AAI* PlayerUnits;
 MembershipList_AAI Visible;
 MembershipList_AAI Hidden;
 MembershipList_AAI Pending;
 MembershipList_AAI Selected;
 MembershipList_AAI Active;
 MembershipList_AAI Dormant;
 MembershipList_AAI Special;
 DynamicVectorClass<void*> Pointers;
 DynamicVectorClass<void*> References;
 std::uint8_t Pad3f0[0x18];
 MembershipList_AAI Unowned;
 std::uint8_t Pad450[0x18];
 DynamicVectorClass<void*> SelectionB;
 DynamicVectorClass<void*> SelectionA;
 std::uint8_t Pad498[0xa8];
 DynamicVectorClass<void*>* PlayerVectors;
 MembershipList_AAI* PlayerSpecial;
 std::uint8_t Pad550[0x8];
 SpatialIndex_AAI* SpatialC;
 MembershipList_AAI ExtraA;
 MembershipList_AAI ExtraB;
 DynamicVectorClass<void*> ExtraVector;
 std::uint8_t Pad608[0x35];
 std::uint8_t Clearing;
};
static_assert(offsetof(RegistryState_AAI, PlayerCount)==0x18);
static_assert(offsetof(RegistryState_AAI, Mode)==0x20);
static_assert(offsetof(RegistryState_AAI, Objects)==0x38);
static_assert(offsetof(RegistryState_AAI, PlayerObjects)==0xc8);
static_assert(offsetof(RegistryState_AAI, PlayerSpatial)==0xd0);
static_assert(offsetof(RegistryState_AAI, SpatialA)==0xd8);
static_assert(offsetof(RegistryState_AAI, SpatialB)==0xe0);
static_assert(offsetof(RegistryState_AAI, Units)==0xe8);
static_assert(offsetof(RegistryState_AAI, Structures)==0x130);
static_assert(offsetof(RegistryState_AAI, Projectiles)==0x178);
static_assert(offsetof(RegistryState_AAI, PlayerUnits)==0x1c0);
static_assert(offsetof(RegistryState_AAI, Visible)==0x1c8);
static_assert(offsetof(RegistryState_AAI, Hidden)==0x210);
static_assert(offsetof(RegistryState_AAI, Pending)==0x258);
static_assert(offsetof(RegistryState_AAI, Selected)==0x2a0);
static_assert(offsetof(RegistryState_AAI, Active)==0x2e8);
static_assert(offsetof(RegistryState_AAI, Dormant)==0x330);
static_assert(offsetof(RegistryState_AAI, Special)==0x378);
static_assert(offsetof(RegistryState_AAI, Pointers)==0x3c0);
static_assert(offsetof(RegistryState_AAI, References)==0x3d8);
static_assert(offsetof(RegistryState_AAI, Unowned)==0x408);
static_assert(offsetof(RegistryState_AAI, SelectionB)==0x468);
static_assert(offsetof(RegistryState_AAI, SelectionA)==0x480);
static_assert(offsetof(RegistryState_AAI, PlayerVectors)==0x540);
static_assert(offsetof(RegistryState_AAI, PlayerSpecial)==0x548);
static_assert(offsetof(RegistryState_AAI, SpatialC)==0x558);
static_assert(offsetof(RegistryState_AAI, ExtraA)==0x560);
static_assert(offsetof(RegistryState_AAI, ExtraB)==0x5a8);
static_assert(offsetof(RegistryState_AAI, ExtraVector)==0x5f0);
static_assert(offsetof(RegistryState_AAI, Clearing)==0x63d);

void Free_Dynamic_AAI(DynamicVectorClass<void*>* vector){
 if(!vector->Vector)return;
 if(vector->IsAllocated){using GetHeap=void*(*)();using HeapFree=int(*)(void*,std::uint32_t,void*);(*reimpl::at<HeapFree>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,vector->Vector);}
 else game_stl::Game_Delete(vector->Vector,0);
 vector->Vector=nullptr;vector->ActiveCount=0;vector->VectorMax=0;
}
void Drain_Membership_AAI(MembershipList_AAI* list,bool release){
 while(statics::List_First_Or_Null<0x8,0x18>(reinterpret_cast<std::uint8_t*>(list))){
  void* out;void* member=leaf::Take_First_Membership(list,&out);
  if(release&&member){void* object=static_cast<std::uint8_t*>(member)-0x18;
   // signature from call sites in 0x14029c800: RCX object only, slot 1 release.
   if(object)Slot_AAI<void(*)(void*)>(object,1)(object);
  }
 }
}
}
namespace leaf {
void Clear_Object_Registry_AAI(void* self){
 auto* registry=static_cast<RegistryState_AAI*>(self);registry->Clearing=1;
 void* other=registry->Mode->Primary;if(other==self)other=registry->Mode->Secondary;
 // Objects' sentinel is +8 within the membership list.
 auto* list=reinterpret_cast<RecordList_AAI*>(&registry->Objects);
 while(list->Sentinel.Next!=&list->Sentinel){
  auto* link=list->Sentinel.Next->ObjectLink;void* object=link?reinterpret_cast<std::uint8_t*>(link)-0x18:nullptr;
  Mark_Object_For_Removal_ZJ(object);if(other)Remove_Registry_Object_AAA(other,object);Remove_Registry_Object_AAA(self,object);
 }
 Drain_Membership_AAI(&registry->Unowned,false);Drain_Membership_AAI(&registry->Objects,true);
 DynamicVectorRefClass_Clear_OY(&registry->References);
 Drain_Membership_AAI(&registry->Units,true);Drain_Membership_AAI(&registry->Structures,true);Drain_Membership_AAI(&registry->Projectiles,true);
 auto clearSelection=[](DynamicVectorClass<void*>* vector){
  if(!vector->Vector)return;
  if(vector->IsAllocated){using GetHeap=void*(*)();using HeapFree=int(*)(void*,std::uint32_t,void*);(*reimpl::at<HeapFree>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,vector->Vector);}
  else Delete_Selection_Records_OU(vector->Vector,3);
  vector->Vector=nullptr;vector->ActiveCount=0;vector->VectorMax=0;
 };
 clearSelection(&registry->SelectionA);clearSelection(&registry->SelectionB);
 Drain_Membership_AAI(&registry->Visible,true);Drain_Membership_AAI(&registry->Hidden,true);Drain_Membership_AAI(&registry->Pending,true);Drain_Membership_AAI(&registry->Selected,true);Drain_Membership_AAI(&registry->Active,true);Drain_Membership_AAI(&registry->Dormant,true);Drain_Membership_AAI(&registry->Special,true);
 Reset_Pointer_Vector_Storage_CE(&registry->Pointers);Free_Dynamic_AAI(&registry->ExtraVector);
 Drain_Membership_AAI(&registry->ExtraA,true);Drain_Membership_AAI(&registry->ExtraB,true);
 for(std::int32_t i=0;i<registry->PlayerCount;++i){
  if(registry->PlayerObjects)Drain_Membership_AAI(registry->PlayerObjects+i,true);
  if(registry->PlayerSpatial)engine::graphics::Clear_Cull_Tree(registry->PlayerSpatial+i);
  if(registry->PlayerVectors)Free_Dynamic_AAI(registry->PlayerVectors+i);
  if(registry->PlayerUnits)Drain_Membership_AAI(registry->PlayerUnits+i,true);
  if(registry->PlayerSpecial)Drain_Membership_AAI(registry->PlayerSpecial+i,true);
 }
 if(registry->SpatialA)engine::graphics::Clear_Cull_Tree(registry->SpatialA);
 if(registry->SpatialC)engine::graphics::Clear_Cull_Tree(registry->SpatialC);
 if(registry->SpatialB)engine::graphics::Clear_Cull_Tree(registry->SpatialB);
 Update_Spatial_Cell_Sizes_XN(self);registry->Clearing=0;
}
REIMPL_REPLACE(0x14029c800, leaf::Clear_Object_Registry_AAI);
}

namespace {
struct InfectionData_AAI { std::uint8_t Pad[8]; std::int32_t Remaining; std::uint8_t Pad0c[4]; void* Filter; float Radius; std::uint32_t Value; float Duration; std::uint8_t Pad24[4]; void* Attachment; float Threshold; std::uint32_t AttachmentId; };
struct InfectionShield_AAI { std::uint8_t Pad[0x114]; std::int32_t LastFrame; std::int32_t Consecutive; };
struct InfectionUnit_AAI { std::uint8_t Pad[0xf0]; InfectionShield_AAI* Shield; std::uint8_t Padf8[0x120]; InfectionData_AAI* Infection; };
static_assert(offsetof(InfectionData_AAI, Remaining)==8);
static_assert(offsetof(InfectionData_AAI, Filter)==0x10);
static_assert(offsetof(InfectionData_AAI, Radius)==0x18);
static_assert(offsetof(InfectionData_AAI, Value)==0x1c);
static_assert(offsetof(InfectionData_AAI, Duration)==0x20);
static_assert(offsetof(InfectionData_AAI, Attachment)==0x28);
static_assert(offsetof(InfectionData_AAI, Threshold)==0x30);
static_assert(offsetof(InfectionData_AAI, AttachmentId)==0x34);
static_assert(offsetof(InfectionShield_AAI, LastFrame)==0x114);
static_assert(offsetof(InfectionShield_AAI, Consecutive)==0x118);
static_assert(offsetof(InfectionUnit_AAI, Shield)==0xf0);
static_assert(offsetof(InfectionUnit_AAI, Infection)==0x218);
std::int32_t Player_Count_AAI(){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);}
}
namespace leaf {
void Spread_Infection_AAI(void*,void* object){
 auto* source=static_cast<Unit_AAI*>(object);auto* initial=static_cast<InfectionUnit_AAI*>(object)->Infection;if(!initial)return;
 const auto frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
 for(std::int32_t i=0;i<Player_Count_AAI();++i){
  auto* player=static_cast<Player_AAI*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));if(!player)continue;
  float point[3]={source->Position[0],source->Position[1],source->Position[2]};
  auto* objects=static_cast<DynamicVectorClass<Unit_AAI*>*>(Query_Radius_Objects_VY(Registry_AAI(),-1,player->Id,point,initial->Radius,0x7fffffff,0));if(!objects)continue;
  const auto count=objects->ActiveCount;
  for(std::int32_t j=0;j<count;++j){
   Unit_AAI* candidate=objects->Vector[j];if(!candidate)continue;
   auto* shield=static_cast<InfectionUnit_AAI*>(static_cast<void*>(candidate))->Shield;
   if(!shield||shield->LastFrame==frame||!reimpl::original<bool(*)(void*,void*,void*)>(0x1406cc790)(source,candidate,initial->Filter))continue;
   // GameObjectClass Query_Interface slot 2, interface id 0x54.
   void* behavior=Slot_AAI<void*(*)(void*,std::int32_t)>(candidate,2)(candidate,0x54);
   if(behavior&&tiny::Dword_Field_Equals<0x3c,0>(behavior)){shield->Consecutive=0;continue;}
   if(shield->LastFrame==static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-1))shield->Consecutive=static_cast<std::int32_t>(static_cast<std::uint32_t>(shield->Consecutive)+1);else shield->Consecutive=0;
   shield->LastFrame=frame;
   // COMISS/JB treats unordered as below as well.
   if(!(static_cast<float>(shield->Consecutive)>=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*initial->Threshold))continue;
   if(candidate!=source){
    behavior=Slot_AAI<void*(*)(void*,std::int32_t)>(candidate,2)(candidate,0x54);
    if(behavior){
     if(tiny::Dword_Field_Equals<0x3c,0>(behavior)){shield->Consecutive=0;continue;}
     // signature from call site 0x140636cda: RCX behavior; RDX vtable scratch.
     Slot_AAI<void(*)(void*)>(behavior,23)(behavior);
    }else{
     game_stl::String name;game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"INFECTION\000",10);name.Size=9;
     void* created=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);
     if(created)Attach_Behavior_PU(candidate,created,0);
    }
    auto* from=static_cast<InfectionUnit_AAI*>(object)->Infection;auto* to=static_cast<InfectionUnit_AAI*>(static_cast<void*>(candidate))->Infection;
    if(from&&to){
     auto* attached=static_cast<Unit_AAI*>(Create_Attached_Object_AAD(candidate,from->Attachment));if(attached)to->AttachmentId=attached->Id;
     to->Remaining=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*from->Duration);
     to->Value=from->Value;to->Filter=from->Filter;to->Radius=from->Radius;to->Duration=from->Duration;to->Attachment=from->Attachment;to->Threshold=from->Threshold;
    }
   }
   shield->Consecutive=0;
  }
 }
}
REIMPL_REPLACE(0x140636ae0, leaf::Spread_Infection_AAI);
}

namespace {
void* Process_Heap_AAI(){return (*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();}
void* Heap_Allocate_AAI(std::uint64_t bytes){return (*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_AAI(),0,bytes);}
void* Heap_Reallocate_AAI(void* memory,std::uint64_t bytes){return (*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_AAI(),0,memory,bytes);}
void Heap_Free_AAI(void* memory){(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_AAI(),0,memory);}
void Append_Dynamic_Pointer_AAI(DynamicVectorClass<void*>* vector,void* value){
 std::int32_t index=vector->ActiveCount;
 const auto capacity=vector->VectorMax;
 if(index>=capacity){
  std::int32_t growth=capacity/10;if(growth<10)growth=10;
  auto size=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
  if(size==0){
   if(vector->Vector){if(vector->IsAllocated)Heap_Free_AAI(vector->Vector);else game_stl::Game_Delete(vector->Vector,0);vector->Vector=nullptr;vector->ActiveCount=0;vector->VectorMax=0;index=0;}
  }else{
   const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(size));const auto bytes=n>~std::uint64_t{0}/8?~std::uint64_t{0}:n*8;
   if(!vector->Vector){vector->Vector=static_cast<void**>(vector->IsAllocated?Heap_Allocate_AAI(n*8):game_stl::Game_New(bytes));vector->VectorMax=size;vector->ActiveCount=0;index=0;}
   else{
    void** memory;
    if(vector->IsAllocated)memory=static_cast<void**>(Heap_Reallocate_AAI(vector->Vector,n*8));
    else{memory=static_cast<void**>(game_stl::Game_New(bytes));auto copied=capacity<size?capacity:size;for(std::int32_t i=0;i<copied;++i)memory[i]=vector->Vector[i];game_stl::Game_Delete(vector->Vector,0);}
    vector->Vector=memory;vector->VectorMax=size;if(index>size)index=size;vector->ActiveCount=index;
   }
  }
 }
 vector->Vector[index]=value;vector->ActiveCount=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);
}
struct RepairType_AAI { std::uint8_t Pad[0x1648]; std::uint64_t Category; std::uint8_t Pad1650[0x880]; float Radius; std::uint8_t Pad1ed4[0xc]; void* Attachment; std::uint64_t Mask; std::int32_t Amount; };
struct ObjectBehavior_AAI { std::uint8_t Pad[0x28]; Unit_AAI* Object; };
static_assert(offsetof(RepairType_AAI, Category)==0x1648);
static_assert(offsetof(RepairType_AAI, Radius)==0x1ed0);
static_assert(offsetof(RepairType_AAI, Attachment)==0x1ee0);
static_assert(offsetof(RepairType_AAI, Mask)==0x1ee8);
static_assert(offsetof(RepairType_AAI, Amount)==0x1ef0);
static_assert(offsetof(ObjectBehavior_AAI, Object)==0x28);
}
namespace leaf {
void Repair_Nearby_Allies_AAI(void* self,void* type){
 auto* behavior=static_cast<ObjectBehavior_AAI*>(self);auto* settings=static_cast<RepairType_AAI*>(type);
 if(!type||!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),8,-1)||!behavior->Object||behavior->Object->Type!=type)return;
 const float radius=settings->Radius;if(!(radius>0.0f))return;
 DynamicVectorClass<void*> players;players.VTable=engine::players::Player_Vector_Table(0x1408159c8);players.Vector=static_cast<void**>(Heap_Allocate_AAI(0x40));players.ActiveCount=0;players.VectorMax=8;players.IsAllocated=-1;
 reimpl::original<void(*)(void*,std::uint32_t,void*)>(0x140294750)(::players::Primary_Field<void>(),behavior->Object->Player,&players);
 Append_Dynamic_Pointer_AAI(&players,::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),behavior->Object->Player));
 for(std::int32_t i=0;i<players.ActiveCount;++i){
  float point[3]={behavior->Object->Position[0],behavior->Object->Position[1],behavior->Object->Position[2]};
  auto* player=static_cast<Player_AAI*>(players.Vector[i]);
  void* found=Query_Radius_Objects_VY(Registry_AAI(),-1,player->Id,point,radius,0x7fffffff,0);if(!found)continue;
  DynamicVectorClass<void*> copy;Copy_Pointer_Vector_BS(&copy,found);
  const auto count=copy.ActiveCount;
  for(std::int32_t j=0;j<count;++j){
   auto* candidate=static_cast<Unit_AAI*>(copy.Vector[j]);if(!candidate)continue;
   if(!(static_cast<RepairType_AAI*>(candidate->Type)->Category&static_cast<RepairType_AAI*>(behavior->Object->Type)->Mask))continue;
   float health=candidate->Health;float maximum=Get_Modified_Speed_RJ(candidate->Type,candidate);
   if(health<maximum){float next=static_cast<float>(settings->Amount)+health;next=next<maximum?next:maximum;Set_Object_Health_Clamped(candidate,next);}
   Debug_Printf("%s: Health increased to %.2f\012",static_cast<NamedType_AAI*>(candidate->Type)->Name.c_str(),static_cast<double>(candidate->Health));
   if(settings->Attachment)Create_Attached_Object_AAD(candidate,settings->Attachment);
  }
  if(copy.Vector){if(copy.IsAllocated)Heap_Free_AAI(copy.Vector);else game_stl::Game_Delete(copy.Vector,0);}
 }
 players.VTable=engine::players::Player_Vector_Table(0x1408159c8);if(players.Vector){if(players.IsAllocated)Heap_Free_AAI(players.Vector);else game_stl::Game_Delete(players.Vector,0);}
}
REIMPL_REPLACE(0x1404cb6f0, leaf::Repair_Nearby_Allies_AAI);
}

namespace {
struct PathRecord_AAI { float Position[3]; std::uint8_t Other[0x28]; };
static_assert(sizeof(PathRecord_AAI)==0x34);
struct Path_AAI { game_stl::Vector<PathRecord_AAI> Records; game_stl::Vector<std::uint32_t> Words; std::uint32_t Kind; std::uint32_t Owner; std::uint8_t Tail[0x10]; };
static_assert(sizeof(Path_AAI)==0x48);
static_assert(offsetof(Path_AAI, Kind)==0x30);
static_assert(offsetof(Path_AAI, Owner)==0x34);
struct PathQuery_AAI { float Origin[3]; std::uint32_t Pad0c; std::uint64_t Pad10; void* Object; std::uint32_t Kind; std::uint32_t Filter24; std::uint32_t Filter28; std::uint32_t Target; float Clearance; std::uint32_t Pad34; std::uint8_t Enabled; std::uint8_t Pad39[3]; std::uint32_t Flags; std::uint32_t Mask; std::uint8_t Pad44; std::uint8_t SpecialClearance; std::uint8_t Pad46[2]; std::uint32_t Mode; std::uint8_t Tail[4]; };
static_assert(sizeof(PathQuery_AAI)==0x50);
static_assert(offsetof(PathQuery_AAI, Object)==0x18);
static_assert(offsetof(PathQuery_AAI, Target)==0x2c);
static_assert(offsetof(PathQuery_AAI, Clearance)==0x30);
static_assert(offsetof(PathQuery_AAI, Flags)==0x3c);
static_assert(offsetof(PathQuery_AAI, Mask)==0x40);
static_assert(offsetof(PathQuery_AAI, Enabled)==0x38);
static_assert(offsetof(PathQuery_AAI, SpecialClearance)==0x45);
static_assert(offsetof(PathQuery_AAI, Mode)==0x48);
struct PathType_AAI { std::uint8_t Pad[0x1688]; std::int32_t Collision; std::uint8_t Pad168c[0x10]; std::int32_t Kind; std::uint8_t Pad16a0[0x38]; float Clearance; };
struct Locomotor_AAI { std::uint8_t Pad[0x1f0]; void* Orders; };
struct LocomotorUnit_AAI { std::uint8_t Pad[0xa8]; Locomotor_AAI* Locomotor; };
static_assert(offsetof(PathType_AAI, Collision)==0x1688);
static_assert(offsetof(PathType_AAI, Kind)==0x169c);
static_assert(offsetof(PathType_AAI, Clearance)==0x16d8);
static_assert(offsetof(Locomotor_AAI, Orders)==0x1f0);
static_assert(offsetof(LocomotorUnit_AAI, Locomotor)==0xa8);
#pragma pack(push, 4)
struct AvoidCommand_AAI { std::uint64_t Zero0; std::uint64_t Zero8; std::uint32_t Zero10; float Limit14; float Limit18; float Limit1c; float Limit20; std::uint32_t Kind; void* Target; std::uint64_t Zero30; std::uint64_t Zero38; std::uint64_t Zero40; std::uint32_t Zero48; std::uint32_t Mask; std::uint32_t Active; std::uint64_t Limit54; std::uint32_t Zero5c; std::uint32_t Flags; };

#pragma pack(pop)
static_assert(offsetof(AvoidCommand_AAI, Target)==0x28);
static_assert(offsetof(AvoidCommand_AAI, Kind)==0x24);
static_assert(offsetof(AvoidCommand_AAI, Mask)==0x4c);
static_assert(offsetof(AvoidCommand_AAI, Active)==0x50);
static_assert(offsetof(AvoidCommand_AAI, Limit54)==0x54);
static_assert(offsetof(AvoidCommand_AAI, Flags)==0x60);
static_assert(sizeof(AvoidCommand_AAI)==0x64);
void Prepare_Path_Query_AAI(PathQuery_AAI* query,Unit_AAI* object,std::uint32_t mode){
 auto* type=static_cast<PathType_AAI*>(object->Type);const auto kind=type->Kind;
 reimpl::original<void*(*)(void*)>(0x140673ac0)(query);reimpl::original<bool(*)(void*,void*)>(0x14067c9f0)(query,object);
 query->Flags=query->Mask|0x10;query->Mask=query->Flags;
 if((static_cast<std::uint32_t>(kind)-5u&0xfffffffbu)==0)query->Mask|=1;
 query->Enabled=0;query->Mode=mode;
 if(type->Clearance>0.0f){query->SpecialClearance=1;query->Clearance=type->Clearance;}
}
float Distance_AAI(const float* first,const float* second,bool yFirst){
 float x=first[0]-second[0],y=first[1]-second[1],z=first[2]-second[2];return foundation::Square_Root((yFirst?y*y+x*x:x*x+y*y)+z*z);
}
}
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
namespace leaf {
bool Queue_Path_Avoidance_AAI(void*,void* object,void* other){
 auto* source=static_cast<Unit_AAI*>(object);if(!source||!other)return false;
 float projected[3]={0,0,0};float radius=0.0f;
 if(Project_To_Collision_Boundary_QC(source,other,projected)){float distanceToBoundary=Distance_AAI(projected,source->Position,false);float objectRadius=collision::Collision_Object_Radius(source);radius=objectRadius+distanceToBoundary;}
 float next[3]={0,0,0};PathQuery_AAI query;Prepare_Path_Query_AAI(&query,source,2);
 Path_AAI path;Init_Default_Record(&path);float distance=0;
 void* planner=engine::modes::Dynamic_Land_Pathfinder();
 bool result=false;
 if(Find_Path_With_Output_AAA(planner,&query,&path,radius,&distance,next)){
  void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),source->Player);
  auto* locomotor=static_cast<LocomotorUnit_AAI*>(object)->Locomotor;
  if(player&&locomotor){
   game_stl::Vector<void*> candidates{nullptr,nullptr,nullptr};float extent=radius*1.75f;if(80.0f>extent)extent=80.0f;
   float rectangle[4]={source->Position[0]-extent,source->Position[1]-extent,extent*2.0f,extent*2.0f};
   void* game=*engine::modes::Manager_Field<void*,0x38>();
   // signature from call site 0x1406856d5: RCX game, XMM1 rectangle Y and XMM2 width; both temporaries stored before the call.
   void* world=Slot_AAI<void*(*)(void*,float,float)>(game,71)(game,rectangle[1],rectangle[3]);
   void* spatial=world?::leaf::Find_Element_By_Key_Int_20_Entry(world,0x10):nullptr;
   if(spatial){
    reimpl::original<void(*)(void*,const float*,void*)>(0x1405d7a00)(spatial,rectangle,&candidates);
    Sort_Avoidance_Candidates_IV(candidates.First,candidates.Last,source->Position);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(candidates.Last-candidates.First);++i){
     auto* candidate=static_cast<Unit_AAI*>(candidates.First[i]);if(!candidate||candidate==source)continue;
     void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),candidate->Player);
     if(!owner||!collision::Owners_Related(player,owner))continue;
     float out=0;if(!Find_Path_Intersection_NR(Get_Singleton_Token_TY(),source,candidate,&path,&out))continue;
     if(locomotor->Orders){AvoidCommand_AAI command;command.Zero0=0;command.Zero8=0;command.Zero10=0;command.Limit14=1.0e18f;command.Limit18=1.0e18f;command.Limit1c=1.0e18f;command.Limit20=1.0e18f;command.Kind=3;command.Target=candidate;command.Zero30=0;command.Zero38=0;command.Zero40=0;command.Zero48=0;command.Mask=0x3f;command.Active=1;command.Limit54=0x5d5e0b6b;command.Zero5c=0;command.Flags=0x1000001;Queue_Formation_Command_ZJ(locomotor->Orders,&command);result=true;}
     break;
    }
   }
   if(candidates.First)game_stl::Free_Storage(&candidates);
  }
 }
 reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();return result;
}
REIMPL_REPLACE(0x140685490, leaf::Queue_Path_Avoidance_AAI);
}

#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include <intrin.h>
namespace {
// Path-following behavior fields observed at 0x1405c84e3 and 0x1405c87c4.
struct PathBehavior_AAI { std::uint8_t Pad[0x38]; std::uint32_t Owner; std::uint8_t Pad3c[0x1c]; float Destination[3]; };
struct PathLocomotor_AAI { std::uint8_t Pad[0x48]; std::int32_t Kind; };
struct PathStatus_AAI { std::uint8_t Pad[0x6d]; std::uint8_t Committed; };
static_assert(offsetof(PathBehavior_AAI,Owner)==0x38);
static_assert(offsetof(PathBehavior_AAI,Destination)==0x58);
static_assert(offsetof(PathLocomotor_AAI,Kind)==0x48);
static_assert(offsetof(PathStatus_AAI,Committed)==0x6d);
void* Planner_AAI(){
 return engine::modes::Dynamic_Land_Pathfinder();
}
}
namespace leaf {
bool Commit_Target_Path_AAI(void* self,void* object,void* target,std::uint8_t toward,std::int32_t kind,std::uint32_t mode){
 // Original static at 0x140b395dc is initialized from 0x1408007d4 and 0x1408007e8.
 constexpr float terrain_padding=2.0f*20.0f;
 constexpr float prune_distance=60.0f; // 0x140a44118
 auto* unit=static_cast<Unit_AAI*>(object);if(!unit)return false;
 void* locomotor=static_cast<LocomotorUnit_AAI*>(object)->Locomotor;if(!locomotor)return false;
 // signature from call site 0x1405c818b: RCX object, EDX interface id 1; RAX receiver.
 void* mover=Slot_AAI<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
 float radius=collision::Collision_Object_Radius(object),padding;
 if(!target)padding=0.0f+radius;
 else{
  auto* other=static_cast<Unit_AAI*>(target);radius=radius+collision::Collision_Object_Radius(target);
  float distance=Distance_AAI(unit->Position,other->Position,true);padding=distance+radius;
  float projected[3]={0,0,0};
  if(toward){
   if(Resolve_Path_Ticket_Position_US(object,target,projected)){
    float projectedDistance=Distance_AAI(projected,unit->Position,true);
    if(!(distance>projectedDistance))distance=Distance_AAI(projected,unit->Position,true);
   }
   padding=distance+radius;
  }else if(Project_To_Collision_Boundary_QC(object,target,projected)){
   float projectedDistance=Distance_AAI(projected,unit->Position,true);float objectRadius=collision::Collision_Object_Radius(object);padding=objectRadius+projectedDistance;
  }
 }
 if(kind==3)padding=padding+terrain_padding;
 float distance=0,next[3]={0,0,0};PathQuery_AAI query;Prepare_Path_Query_AAI(&query,unit,mode);
 if(toward&&target)query.Target=static_cast<Unit_AAI*>(target)->Id;
 Path_AAI path;Init_Default_Record(&path);
 auto count=[&](){return static_cast<std::uint32_t>(path.Records.Last-path.Records.First);};
 auto cleanup=[&](){reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();};
 if(!Find_Path_With_Output_AAA(Planner_AAI(),&query,&path,padding,&distance,next)||count()<2){cleanup();return false;}
 // signature from call site 0x1405c84d5: RCX behavior, RDX path; AL success.
 if(!Slot_AAI<bool(*)(void*,void*)>(self,16)(self,&path)){cleanup();return false;}
 auto* behavior=static_cast<PathBehavior_AAI*>(self);path.Owner=behavior->Owner;path.Kind=kind;
 if(kind!=3&&count()>2&&(next[0]!=0.0f||next[1]!=0.0f||next[2]!=0.0f)){
  auto* record=static_cast<PathRecord_AAI*>(Get_Entry_Clamped(&path,count()-2));float position[3]={record->Position[0],record->Position[1],record->Position[2]};bool prune=true;
  if(toward){
   std::uint8_t copied[96];Copy_Record52_Head_MD_Entry(&path,copied,count()-1);
   float bounds[8];reimpl::original<float*(*)(float*)>(0x14020cfb0)(bounds);std::uint32_t boundsKind;
   Build_Collision_Path_Bounds_PX(target,bounds,&boundsKind);float x=bounds[0],y=bounds[1];
   float r1=collision::Collision_Object_Width(object);float r2=collision::Collision_Object_Width(target);float sum=r1+r2;
   float offsetY=y*sum,offsetX=x*sum,transformed[3];auto* point=Transform_Scale_Offset_LS_Entry(bounds,transformed);
   float boundaryY=point[1]-offsetY,boundaryX=point[0]-offsetX;
   float length=foundation::Square_Root(x*x+y*y);
   if(length>0.0f){float reciprocal=1.0f/length;y=reciprocal*y;x=reciprocal*x;}
   float dot=(position[1]-boundaryY)*y+x*(position[0]-boundaryX);
   prune=dot>prune_distance; // JBE also suppresses pruning for unordered.
  }
  if(prune){std::uint32_t result=0;void* context=reimpl::original<void*(*)()>(0x1403b7cb0)();
   if(reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,std::uint32_t*)>(0x1405a4c10)(context,position,next,static_cast<PathType_AAI*>(unit->Type)->Collision,&result))reimpl::original<void(*)(void*,std::uint32_t)>(0x140550670)(&path,count()-1);
  }
 }
 // Signatures from 0x1405c871d/732e/733d/734f/7369: mover slots 47,49,48,47,50; RCX receiver, EDX owner/token or RDX path.
 if(!Slot_AAI<bool(*)(void*,std::uint32_t)>(mover,47)(mover,behavior->Owner)){
  auto token=Slot_AAI<std::uint32_t(*)(void*)>(mover,49)(mover);Slot_AAI<void(*)(void*,std::uint32_t)>(mover,48)(mover,token);
  if(!Slot_AAI<bool(*)(void*,std::uint32_t)>(mover,47)(mover,behavior->Owner)){cleanup();return false;}
 }
 Slot_AAI<void(*)(void*,void*)>(mover,50)(mover,&path);
 static_cast<PathStatus_AAI*>(collision::Collision_Last_Ticket(locomotor))->Committed=1;
 auto locomotorKind=static_cast<PathLocomotor_AAI*>(locomotor)->Kind;
 if(locomotorKind==0x16||locomotorKind==0x25)tiny::Set_Dword_Field<0x48>(locomotor,0);
 auto* last=static_cast<PathRecord_AAI*>(Get_Entry_Clamped(&path,count()-1));behavior->Destination[0]=last->Position[0];behavior->Destination[1]=last->Position[1];behavior->Destination[2]=last->Position[2];cleanup();return true;
}
REIMPL_REPLACE(0x1405c80e0,leaf::Commit_Target_Path_AAI);
}

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
namespace {
// Reinforcement registry, game mode, player and type projections from 0x1402bf2d0 and 0x1402b5fe0.
struct ReinforcementMode_AAI { std::uint8_t Pad[0x288]; float (*Orientations)[3]; std::uint8_t Pad290[0xa8]; void* Terrain; };
struct ReinforcementRegistry_AAI { std::uint8_t Pad[0x20]; ReinforcementMode_AAI* Mode; std::uint8_t Pad28[0x528]; void* PlayerLists; };
struct ReinforcementSession_AAI { std::uint8_t Pad[0x40]; std::uint8_t Units[0x40]; };
struct ReinforcementNode_AAI { std::uint8_t Pad[0x18]; DynamicVectorClass<std::int32_t> Units; };
struct ReinforcementPlayer_AAI { std::uint8_t Pad[0x48]; std::int32_t Orientation; std::int32_t Id; std::uint8_t Pad50[0x278]; void** Types; std::int32_t TypeCount; };
struct ReinforcementUnit_AAI { std::uint8_t Pad[0xc8]; void* Transport; std::uint8_t Padd0[0x263]; std::int8_t MovingTag; std::uint8_t Pad334[2]; std::int8_t TeamTag; std::int8_t CompositeTag; std::uint8_t Pad338[0x10]; std::int8_t MembersTag; };
struct ReinforcementType_AAI { std::uint8_t Pad[0xd8]; std::uint8_t LiftModel; std::uint8_t Padd9[0x85f]; BuildRecord_AAI* Transports; std::int32_t TransportCount; std::uint8_t Pad944[0x14]; BuildRecord_AAI* Models; std::int32_t CompositeCount; std::uint8_t Pad964[0x14]; BuildRecord_AAI* Children; std::int32_t ChildCount; std::uint8_t Pad984[0x11e4]; float Lift; std::uint8_t Pad1b6c[0x2fc]; void* TransportOverride; };
struct ReinforcementModel_AAI { std::uint8_t Pad[0x67]; std::uint8_t NoBounds; std::uint8_t Pad68[0x5f0]; float Scale; };
struct LandingTransport_AAI { std::uint8_t Pad[0xbc]; std::uint8_t Special; };
static_assert(offsetof(ReinforcementMode_AAI,Orientations)==0x288);
static_assert(offsetof(ReinforcementMode_AAI,Terrain)==0x338);
static_assert(offsetof(ReinforcementRegistry_AAI,Mode)==0x20);
static_assert(offsetof(ReinforcementRegistry_AAI,PlayerLists)==0x550);
static_assert(offsetof(ReinforcementSession_AAI,Units)==0x40);
static_assert(offsetof(ReinforcementNode_AAI,Units)==0x18);
static_assert(offsetof(ReinforcementPlayer_AAI,Orientation)==0x48);
static_assert(offsetof(ReinforcementPlayer_AAI,Id)==0x4c);
static_assert(offsetof(ReinforcementPlayer_AAI,Types)==0x2c8);
static_assert(offsetof(ReinforcementPlayer_AAI,TypeCount)==0x2d0);
static_assert(offsetof(ReinforcementUnit_AAI,Transport)==0xc8);
static_assert(offsetof(ReinforcementUnit_AAI,MovingTag)==0x333);
static_assert(offsetof(ReinforcementUnit_AAI,TeamTag)==0x336);
static_assert(offsetof(ReinforcementUnit_AAI,CompositeTag)==0x337);
static_assert(offsetof(ReinforcementUnit_AAI,MembersTag)==0x348);
static_assert(offsetof(ReinforcementType_AAI,LiftModel)==0xd8);
static_assert(offsetof(ReinforcementType_AAI,Transports)==0x938);
static_assert(offsetof(ReinforcementType_AAI,TransportCount)==0x940);
static_assert(offsetof(ReinforcementType_AAI,Models)==0x958);
static_assert(offsetof(ReinforcementType_AAI,CompositeCount)==0x960);
static_assert(offsetof(ReinforcementType_AAI,Children)==0x978);
static_assert(offsetof(ReinforcementType_AAI,ChildCount)==0x980);
static_assert(offsetof(ReinforcementType_AAI,Lift)==0x1b68);
static_assert(offsetof(ReinforcementType_AAI,TransportOverride)==0x1e68);
static_assert(offsetof(ReinforcementModel_AAI,NoBounds)==0x67);
static_assert(offsetof(ReinforcementModel_AAI,Scale)==0x658);
static_assert(offsetof(LandingTransport_AAI,Special)==0xbc);
void* Query_Reinforcement_Interface_AAI(void* object,std::uint32_t id){
 // signature from call sites 0x1402bf751, 1402bf85a, 1402bfd8b and 1402b66a8: RCX object, EDX id, RAX interface.
 return Slot_AAI<void*(*)(void*,std::uint32_t)>(object,2)(object,id);
}
void Enable_Reinforcement_Mover_AAI(void* object,bool testMover){
 void* mover=Query_Reinforcement_Interface_AAI(object,1);
 // signature from call sites 0x1402bf762, 1402bf865 and 1402bfc4d: RCX mover, DL=1; no result used.
 if(!testMover||mover)Slot_AAI<void(*)(void*,std::uint8_t)>(mover,82)(mover,1);
}
void Init_Reinforcement_Vector_AAI(DynamicVectorClass<void*>* vector){engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);vector->Vector=nullptr;vector->ActiveCount=0;vector->VectorMax=0;vector->IsAllocated=0;}
DynamicVectorClass<std::int32_t>* Reinforcement_Ids_AAI(void* session,std::uint32_t player){
 struct Result_AAI { ReinforcementNode_AAI* Node; std::uint64_t Other; };static_assert(offsetof(Result_AAI,Node)==0);
 Result_AAI result;auto* out=static_cast<Result_AAI*>(leaf::Insert_Persistent_Units_QP(static_cast<ReinforcementSession_AAI*>(session)->Units,&result,&player));
 if(reinterpret_cast<std::uintptr_t>(out->Node)==~std::uintptr_t{0}-0x17)return nullptr;
 return &out->Node->Units;
}
void* Stored_Reinforcement_AAI(ReinforcementRegistry_AAI* registry,std::int32_t id){return reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),registry->Mode,id);}
}
namespace leaf {
void* Place_Reinforcement_Group_AAI(void* self,std::int32_t id,const float* position,std::uint32_t playerId){
 auto* registry=static_cast<ReinforcementRegistry_AAI*>(self);
 void* session=Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),registry->Mode);
 auto* player=static_cast<ReinforcementPlayer_AAI*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),playerId));if(!player)return nullptr;
 float orientation[3]={registry->Mode->Orientations[player->Orientation][0],registry->Mode->Orientations[player->Orientation][1],registry->Mode->Orientations[player->Orientation][2]};
 void* created;
 if(session){
  auto* ids=Reinforcement_Ids_AAI(session,playerId);if(!ids||ids->ActiveCount<1)return nullptr;
  std::int32_t index=0;while(ids->Vector[index]!=id){if(++index>=ids->ActiveCount)return nullptr;}
  auto* old=static_cast<Unit_AAI*>(Stored_Reinforcement_AAI(registry,id));ids->Vector[index]=0x3fffff;if(!old)return nullptr;
  auto* flags=static_cast<ReinforcementUnit_AAI*>(static_cast<void*>(old));
  if(flags->TeamTag!=-1){
   DynamicVectorClass<void*> members,spawned;Init_Reinforcement_Vector_AAI(&members);Init_Reinforcement_Vector_AAI(&spawned);Append_Contained_Objects_CF(old,&members,1);
   for(std::int32_t i=0;i<members.ActiveCount;++i){
    float input[3]={position[0],position[1],position[2]},out[3];auto* member=static_cast<Unit_AAI*>(members.Vector[i]);Find_Free_Position_ZA(self,input,out,member->Type,2500.0f,0.0f,nullptr);
    if(out[0]==0.0f&&out[1]==0.0f&&out[2]==0.0f){out[0]=position[0];out[1]=position[1];}out[2]=0.0f;
    auto* item=static_cast<Unit_AAI*>(Create_Object_ZI(self,member->Type,playerId,out,orientation,1,0));
    if(item){Append_Dynamic_Pointer_AAI(&spawned,item);item->PreviousId=old->Id;void* type=GameObject_Get_Effective_Type_OV(old);Distribute_Type_Value_PC(self,item,type);}
   }
   void* type=GameObject_Get_Effective_Type_OV(old);created=Create_Team_ZI(self,&spawned,type,1,nullptr,0);if(created)Enable_Reinforcement_Mover_AAI(created,true);Free_Dynamic_AAI(&spawned);Free_Dynamic_AAI(&members);
  }else if(flags->CompositeTag!=-1){
   float out[3]={position[0],position[1],0};void* type=GameObject_Get_Effective_Type_OV(old);created=Create_Composite_Object_AAE(self,type,playerId,out,orientation);if(!created)return nullptr;
   static_cast<Unit_AAI*>(created)->PreviousId=old->Id;if(static_cast<ReinforcementUnit_AAI*>(created)->MovingTag!=-1)Enable_Reinforcement_Mover_AAI(created,false);Distribute_Type_Value_PC(self,created,static_cast<Unit_AAI*>(created)->Type);
  }else{
   void* type=old->Type;float out[3]={position[0],position[1],0};created=Create_Object_ZI(self,type,playerId,out,orientation,1,0);if(!created)return nullptr;static_cast<Unit_AAI*>(created)->PreviousId=old->Id;
   if(static_cast<ReinforcementUnit_AAI*>(created)->MovingTag!=-1)Enable_Reinforcement_Mover_AAI(created,false);Distribute_Type_Value_PC(self,created,type);
  }
 }else{
  auto* type=static_cast<ReinforcementType_AAI*>(Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id));if(!type)return nullptr;
  if(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1&&leaf_fe::Find_Pointer_Index_In_2C8_Entry(player,type)==0xffffffffu)return nullptr;
  if(type->ChildCount>0){
   DynamicVectorClass<void*> spawned;Init_Reinforcement_Vector_AAI(&spawned);
   for(std::int32_t i=0;i<type->ChildCount;++i){
    void* child=type->Children[i].Type;float input[3]={position[0],position[1],position[2]},out[3];Find_Free_Position_ZA(self,input,out,child,2500.0f,0.0f,nullptr);
    if(out[0]==0.0f&&out[1]==0.0f&&out[2]==0.0f){out[0]=position[0];out[1]=position[1];}out[2]=0;
    void* item=Create_Object_ZI(self,child,playerId,out,orientation,1,0);if(item){Append_Dynamic_Pointer_AAI(&spawned,item);Distribute_Type_Value_PC(self,item,type);}
   }
   created=Create_Team_ZI(self,&spawned,type,1,nullptr,0);if(created)Enable_Reinforcement_Mover_AAI(created,true);Free_Dynamic_AAI(&spawned);
  }else{
   float out[3]={position[0],position[1],0};
   if(type->CompositeCount!=0){created=Create_Composite_Object_AAE(self,type,playerId,out,orientation);if(created){if(static_cast<ReinforcementUnit_AAI*>(created)->MovingTag!=-1)Enable_Reinforcement_Mover_AAI(created,false);Distribute_Type_Value_PC(self,created,static_cast<Unit_AAI*>(created)->Type);}}
   else{created=Create_Object_ZI(self,type,playerId,out,orientation,1,0);if(!created)return nullptr;if(static_cast<ReinforcementUnit_AAI*>(created)->MovingTag!=-1)Enable_Reinforcement_Mover_AAI(created,false);Distribute_Type_Value_PC(self,created,type);}
  }
  if(created)Erase_Pointer_Or_Clear_Slot_JL(player,reinterpret_cast<std::uintptr_t>(type));
 }
 if(!created)return nullptr;
 if(static_cast<ReinforcementUnit_AAI*>(created)->MembersTag==-1)Add_Mode_Timed_Modifier_UQ(created);
 else{void* members=Query_Reinforcement_Interface_AAI(created,0x16);auto count=collision::Interface_Member_Count(members);for(std::int32_t i=0;i<count;++i){void* item=collision::Interface_Member_At(members,i);Add_Mode_Timed_Modifier_UQ(item);}}
 return created;
}
REIMPL_REPLACE(0x1402bf2d0,leaf::Place_Reinforcement_Group_AAI);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct FleetMergeResult_AAI { void* Vtable; std::int32_t Id; std::uint32_t Padding; };
static_assert(offsetof(FleetMergeResult_AAI,Vtable)==0);
static_assert(offsetof(FleetMergeResult_AAI,Id)==8);
struct ReinforcementPlayerList_AAI { std::uint8_t Storage[0x48]; };
static_assert(sizeof(ReinforcementPlayerList_AAI)==0x48);
}
namespace leaf {
void* Place_Transport_Reinforcement_AAI(void* self,std::int32_t id,const float* position,std::uint32_t playerId,std::uint8_t consume){
 auto* registry=static_cast<ReinforcementRegistry_AAI*>(self);
 bool fresh=leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1;
 DynamicVectorClass<std::int32_t>* ids=nullptr;
 if(!fresh){
  void* session=Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),registry->Mode);if(!session)return nullptr;
  ids=Reinforcement_Ids_AAI(session,playerId);if(!ids||ids->ActiveCount==0)return nullptr;
  const auto count=ids->ActiveCount;
  for(std::int32_t i=0;i<count;++i){if(ids->Vector[i]!=0x3fffff){auto* first=static_cast<Unit_AAI*>(Stored_Reinforcement_AAI(registry,ids->Vector[i]));if(first)playerId=first->Player;break;}}
 }
 auto* player=static_cast<ReinforcementPlayer_AAI*>(::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),playerId));
 float orientation[3]={0,0,0};if(player){orientation[0]=registry->Mode->Orientations[player->Orientation][0];orientation[1]=registry->Mode->Orientations[player->Orientation][1];orientation[2]=registry->Mode->Orientations[player->Orientation][2];}
 std::int32_t* copy=nullptr;bool heap=false;std::int32_t copyCount=0;
 auto cleanup=[&](){if(copy){if(heap)Heap_Free_AAI(copy);else game_stl::Game_Delete(copy,0);}};
 if(!fresh){
  std::int32_t i=0;while(i<ids->ActiveCount&&ids->Vector[i]!=id)++i;if(i==ids->ActiveCount)return nullptr;
  heap=ids->IsAllocated!=0;const auto capacity=ids->VectorMax;
  if(capacity!=0){auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*4;copy=static_cast<std::int32_t*>(heap?Heap_Allocate_AAI(bytes):game_stl::Game_New(bytes));copyCount=ids->ActiveCount;for(std::int32_t j=0;j<ids->ActiveCount;++j)copy[j]=ids->Vector[j];}
  for(std::int32_t j=0;j<copyCount;){if(copy[j]!=id){const auto remaining=copyCount-j-1;if(remaining){if(heap)std::memmove(copy+j,copy+j+1,static_cast<std::size_t>(remaining)*4);else for(std::int32_t k=0;k<remaining;++k)copy[j+k]=copy[j+k+1];}--copyCount;}else ++j;}
 }
 float point[3]={position[0],position[1],position[2]};
 // signature from call site 0x1402b6343: RCX mode; EAX mode kind. XMM1 is a stored position temporary (rule 14).
 if(registry->Mode&&Slot_AAI<std::int32_t(*)(void*)>(registry->Mode,28)(registry->Mode)==1&&registry->Mode&&registry->Mode->Terrain)point[2]=Terrain_Bilinear_Height_CE(registry->Mode->Terrain,position[0],position[1]);
 Unit_AAI* old=nullptr;ReinforcementType_AAI* sourceType=nullptr;ReinforcementType_AAI* transportType=nullptr;void* created=nullptr;
 if(fresh){
  sourceType=static_cast<ReinforcementType_AAI*>(Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id));
  if(!player || !sourceType)return nullptr;
  bool found=false;if(player->Types)for(std::int32_t i=0;i<player->TypeCount;++i)if(player->Types[i]==sourceType){found=true;break;}
  if(!found){cleanup();return nullptr;}
  if(sourceType->Transports&&sourceType->TransportCount>0)transportType=static_cast<ReinforcementType_AAI*>(sourceType->Transports[0].Type);
  else return nullptr;
 }else{
  old=static_cast<Unit_AAI*>(Stored_Reinforcement_AAI(registry,id));if(old)transportType=static_cast<ReinforcementType_AAI*>(old->Type);
 }
 if(!transportType){cleanup();return nullptr;}
 {
  if(transportType->TransportOverride)transportType=static_cast<ReinforcementType_AAI*>(transportType->TransportOverride);
  auto* effective=fresh?sourceType:static_cast<ReinforcementType_AAI*>(GameObject_Get_Effective_Type_OV(old));float lift=0;
  if(transportType){lift=transportType->Lift;
   if(transportType->LiftModel&&effective&&effective->Models&&effective->CompositeCount>0){auto* model=static_cast<ReinforcementModel_AAI*>(effective->Models[0].Type);
    if(model&&!model->NoBounds){void* render=Get_Type_Model_YP(model,1,nullptr);if(render){
     float bounds[8];
     // signature from call site 0x1402b64bb: RCX render object, RDX bounds; no return used.
     Slot_AAI<void(*)(void*,float*)>(render,11)(render,bounds);float scaled=(bounds[2]+bounds[5])*model->Scale;lift=scaled<=lift?lift:scaled;
    }}
   }
  }
  point[2]=point[2]+lift;created=Create_Object_ZI(self,transportType,playerId,point,orientation,1,0);
  if(!created){cleanup();return nullptr;}
  if(!fresh)static_cast<Unit_AAI*>(created)->PreviousId=old->Id;
  game_stl::String behaviorName;behaviorName.Pointer=static_cast<char*>(game_stl::Game_New(0x20));behaviorName.Size=0x11;behaviorName.Capacity=0x1f;std::memcpy(behaviorName.Pointer,"TRANSPORT_LANDING",0x12);
  void* behavior=Create_Named_Behavior_NL(&behaviorName);game_stl::Tidy(&behaviorName);if(behavior)Attach_Behavior_PU(created,behavior,0);
  void* transport=static_cast<ReinforcementUnit_AAI*>(created)->Transport;
  if(fresh){if(sourceType){if(transport)reimpl::original<void(*)(void*,void*)>(0x1404ee230)(transport,sourceType);Distribute_Type_Value_PC(self,created,sourceType);}}
  else if(old&&transport){void* type=GameObject_Get_Effective_Type_OV(old);reimpl::original<void(*)(void*,void*)>(0x1404ee230)(transport,type);type=GameObject_Get_Effective_Type_OV(old);Distribute_Type_Value_PC(self,created,type);}
 }
 if(!fresh){
  for(std::int32_t i=0;i<ids->ActiveCount;++i)if(ids->Vector[i]==id)ids->Vector[i]=0x3fffff;
  if(old&&old->Related&&static_cast<ReinforcementUnit_AAI*>(static_cast<void*>(old->Related))->TeamTag!=-1){
   Unit_AAI* fleet=old->Related;Unit_AAI* parent=fleet->Related;if(parent&&static_cast<ReinforcementUnit_AAI*>(static_cast<void*>(parent))->TeamTag!=-1)parent=parent->Related;
   void* fleetBehavior=Query_Reinforcement_Interface_AAI(fleet,4);if(fleetBehavior)Remove_Fleet_Contained_Object_AAF(fleetBehavior,static_cast<ObjectBehavior_AAI*>(fleetBehavior)->Object,old);
   void* owned=Query_Reinforcement_Interface_AAI(old,5);if(owned&&Attach_Unowned_Object_WI(owned,old,parent)){Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalObject_AAI*>(static_cast<void*>(old))->SignalGenerator,8,0);
    FleetMergeResult_AAI result;events::Install_Fleet_Result(&result);result.Id=id;Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalObject_AAI*>(static_cast<void*>(fleet))->SignalGenerator,8,reinterpret_cast<std::uintptr_t>(&result));
   }
  }
  cleanup();return created;
 }
 if(player){
  if(consume)reimpl::original<void(*)(void*,void*)>(0x1402862b0)(player,sourceType);
  void* transport=static_cast<ReinforcementUnit_AAI*>(created)->Transport;
  if(transport&&reimpl::original<bool(*)(void*,void*)>(0x140280c10)(player,sourceType)){
   static_cast<LandingTransport_AAI*>(transport)->Special=1;reimpl::original<void(*)(void*,void*)>(0x1402861a0)(player,sourceType);
   const auto index=player->Id;auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
   if(index>=0&&index<static_cast<std::int32_t>(players->Last-players->First)&&registry->PlayerLists){
    auto* lists=static_cast<ReinforcementPlayerList_AAI*>(registry->PlayerLists);
    if(Attach_Intrusive_Membership_BP(lists[index].Storage,&static_cast<TypeObject_AAI*>(created)->Link,1)){
     // signature from call site 0x1402b6804: RCX created object only; no defined flags and result ignored.
     Slot_AAI<void(*)(void*)>(created,0)(created);
    }
   }
  }
 }
 cleanup();return created;
}
REIMPL_REPLACE(0x1402b5fe0,leaf::Place_Transport_Reinforcement_AAI);
}

namespace {
static_assert(offsetof(PathRecord_AAI,Position)==0x0);
static_assert(offsetof(Path_AAI,Records)==0x0);
static_assert(offsetof(Path_AAI,Words)==0x18);
static_assert(offsetof(AvoidCommand_AAI,Zero0)==0x0);
static_assert(offsetof(AvoidCommand_AAI,Zero8)==0x8);
static_assert(offsetof(AvoidCommand_AAI,Zero10)==0x10);
static_assert(offsetof(AvoidCommand_AAI,Limit14)==0x14);
static_assert(offsetof(AvoidCommand_AAI,Limit18)==0x18);
static_assert(offsetof(AvoidCommand_AAI,Limit1c)==0x1c);
static_assert(offsetof(AvoidCommand_AAI,Limit20)==0x20);
static_assert(offsetof(AvoidCommand_AAI,Zero30)==0x30);
static_assert(offsetof(AvoidCommand_AAI,Zero38)==0x38);
static_assert(offsetof(AvoidCommand_AAI,Zero40)==0x40);
static_assert(offsetof(AvoidCommand_AAI,Zero48)==0x48);
static_assert(offsetof(AvoidCommand_AAI,Zero5c)==0x5c);
}

namespace {
static_assert(offsetof(MembershipList_AAI,Storage)==0);
static_assert(offsetof(ReinforcementPlayerList_AAI,Storage)==0);
}
