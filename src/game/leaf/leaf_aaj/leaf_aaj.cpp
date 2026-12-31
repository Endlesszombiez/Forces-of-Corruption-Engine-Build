#include "game/application/space_restore_trace.hpp"
#include "game/application/content_title.hpp"
#include "game/production/opportunity_target.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/modes/action_settings.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/foundation/record_vector_cleanup.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_fa/leaf_api_fa.hpp"
#include "game/behaviors/weapon_update_state.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/trivial_tree28.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_es/leaf_api_es.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/simulation/random_state.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/render/atlas_index.hpp"
#include "game/config/damage.hpp"
#include "game/foundation/hardpoint_types.hpp"
#include "game/foundation/type_name_scratch.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include <stdexcept>
#include "game/render/primitive_fill_benchmark.hpp"
#include "game/render/texture_cache.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/render/model_hierarchy.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <windows.h>
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
namespace {
// Original names unknown. Field evidence: assigned functions' loads/stores.
struct Object_AAJ;
struct Type_AAJ { std::uint8_t Pad0[0xf8]; game_stl::String Name; };
static_assert(offsetof(Type_AAJ,Name)==0xf8);
struct Object_AAJ {
 void** Vtable; std::uint8_t Pad08[0x48]; std::int32_t Id; std::uint32_t Pad54; std::int32_t Player; std::uint8_t Pad5c[0x1c];
 float Position[3]; float Angles[3]; std::uint8_t Pad90[0x18]; void* Movement;
 std::uint8_t Padb0[0x1e8]; Type_AAJ* Type; void* Model; std::uint8_t Pad2a8[8]; Object_AAJ* Link; void* Mode;
 std::uint8_t Pad2c0[0x88]; std::uint8_t LinkMarker; std::uint8_t Pad349[0x57]; std::uint8_t Flags[6];
 std::uint8_t Pad3a6[0x25]; std::uint8_t DeathFlag; std::uint8_t Pad3cc[0xeb4]; void* Sound;
};
static_assert(offsetof(Object_AAJ,Id)==0x50); static_assert(offsetof(Object_AAJ,Player)==0x58);
static_assert(offsetof(Object_AAJ,Position)==0x78); static_assert(offsetof(Object_AAJ,Angles)==0x84);
static_assert(offsetof(Object_AAJ,Movement)==0xa8); static_assert(offsetof(Object_AAJ,Type)==0x298);
static_assert(offsetof(Object_AAJ,Model)==0x2a0); static_assert(offsetof(Object_AAJ,Link)==0x2b0);
static_assert(offsetof(Object_AAJ,Mode)==0x2b8); static_assert(offsetof(Object_AAJ,LinkMarker)==0x348);
static_assert(offsetof(Object_AAJ,Flags)==0x3a0); static_assert(offsetof(Object_AAJ,DeathFlag)==0x3cb);
static_assert(offsetof(Object_AAJ,Sound)==0x1280);
struct Owner_AAJ { std::uint8_t Pad0[0x28]; Object_AAJ* Object; };
static_assert(offsetof(Owner_AAJ,Object)==0x28);
struct Wrapper_AAJ { std::uint8_t Pad0[0x60]; Object_AAJ* Object; };
static_assert(offsetof(Wrapper_AAJ,Object)==0x60);
struct ScriptOwner_AAJ { std::uint8_t Pad0[0x610]; void* Script; };
static_assert(offsetof(ScriptOwner_AAJ,Script)==0x610);
struct ScriptName_AAJ { std::uint8_t Pad0[0x68]; game_stl::String Filename; };
static_assert(offsetof(ScriptName_AAJ,Filename)==0x68);
struct Player_AAJ { std::uint8_t Pad0[0x360]; void* UI; std::uint8_t Pad368[0x38]; void* Queues; };
static_assert(offsetof(Player_AAJ,UI)==0x360); static_assert(offsetof(Player_AAJ,Queues)==0x3a0);
struct UI_AAJ { std::uint8_t Pad0[0x50]; void* Child; };
struct UIChild_AAJ { std::uint8_t Pad0[0x38]; void* Receiver; };
static_assert(offsetof(UI_AAJ,Child)==0x50); static_assert(offsetof(UIChild_AAJ,Receiver)==0x38);
struct Movement_AAJ { std::uint8_t Pad0[0x1f0]; void* Orders; };
static_assert(offsetof(Movement_AAJ,Orders)==0x1f0);
struct OrderQueue_AAJ { std::uint8_t Pad0[0x10]; std::uint8_t Pending[0x10]; };
static_assert(offsetof(OrderQueue_AAJ,Pending)==0x10);
// Packed command record at rbp-0x29; final byte is rbp+0x3a.
#pragma pack(push,1)
struct Command_AAJ {
 std::uint64_t Zero0,Zero8; float Zero10,Zero14; std::uint32_t Sentinel18,Sentinel1c,Sentinel20,Kind;
 Object_AAJ* Target; void* Context; std::uint64_t Zero38,Zero40; std::uint32_t Zero48;
 std::uint64_t Mask,Sentinel54; std::uint8_t Flags[8];
};
#pragma pack(pop)
static_assert(sizeof(Command_AAJ)==0x64); static_assert(offsetof(Command_AAJ,Target)==0x28);
static_assert(offsetof(Command_AAJ,Context)==0x30); static_assert(offsetof(Command_AAJ,Mask)==0x4c);
static_assert(offsetof(Command_AAJ,Flags)==0x5c);
void Make_Command_AAJ(Command_AAJ& c) { c.Zero0=0;c.Zero8=0;c.Zero10=0;c.Zero14=0;
 c.Sentinel18=0x5d5e0b6b;c.Sentinel1c=0x5d5e0b6b;c.Sentinel20=0x5d5e0b6b;c.Kind=3;
 c.Zero38=0;c.Zero40=0;c.Zero48=0;c.Mask=0x3f;c.Sentinel54=0x5d5e0b6b;
}
template<class F> F Slot_AAJ(void* object,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
void* Query_AAJ(void* object,std::uint32_t kind) {
 // signature from call site: rcx receiver, edx behavior ID; rax consumed.
 return Slot_AAJ<void*(*)(void*,std::uint32_t)>(object,2)(object,kind);
}
void* Player_By_Index_AAJ(std::int32_t index) {return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),index);}
std::int32_t Mode_AAJ() {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 0x14042d13a: only rcx; eax mode identifier.
 return mode?Slot_AAJ<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
}
struct Dynamic_AAJ { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_AAJ,Data)==8); static_assert(offsetof(Dynamic_AAJ,Count)==0x10); static_assert(offsetof(Dynamic_AAJ,Capacity)==0x14);
struct Containment_AAJ { std::uint8_t Pad0[0x150]; Dynamic_AAJ Members; };
static_assert(offsetof(Containment_AAJ,Members)==0x150);
void Remove_First_Null_AAJ(Dynamic_AAJ* v) {
 if(v->Count<=0)return;
 const auto remaining=v->Count-1;
 if(remaining!=0) {
  if(v->Capacity&0x80000000u) std::memmove(v->Data,v->Data+1,static_cast<std::size_t>(remaining)*8);
  else for(std::int32_t i=0;i<remaining;++i)v->Data[i]=v->Data[i+1];
 }
 --v->Count;
}
}
namespace leaf {
std::uint64_t Lua_Sell_Object_AAJ(void* self,void* script) {
 auto* wrapper=static_cast<Wrapper_AAJ*>(self);
 if(!wrapper->Object){Script_Error_VR(script,"GameObjectWrapper::Sell -- this object is already dead.");return 0;}
 void* behavior=Query_AAJ(wrapper->Object,0x2b);
 Object_AAJ* object=wrapper->Object;
 if(!behavior){Script_Error_VR(script,"GameObjectWrapper::Sell -- object %s cannot be sold.",object->Type->Name.c_str());return 0;}
 Sell_Tactical_Object_AAA(behavior,object);return 0;
}
REIMPL_REPLACE(0x14057f740,leaf::Lua_Sell_Object_AAJ);
bool Reload_Matching_Script_AAJ(void* self,const void* names) {
 auto* owner=static_cast<ScriptOwner_AAJ*>(self);
 auto* list=static_cast<const game_stl::Vector<game_stl::String>*>(names);
 if(owner->Script)for(std::int32_t i=0;i<static_cast<std::int32_t>(list->Last-list->First);++i){
  auto* name=static_cast<game_stl::String*>(::tiny::Field_Address<0x88>(owner->Script));
  if(foundation::Compare_Case_Insensitive(list->First[i].c_str(),name->c_str())==0){
   game_stl::String filename;
   leaf::Copy_String_Construct(&filename,&static_cast<ScriptName_AAJ*>(owner->Script)->Filename);
   Load_Behavior_Script_AAC(self,&filename,0,1);game_stl::Tidy(&filename);break;
  }
 }
 return true;
}
REIMPL_REPLACE(0x14052fa90,leaf::Reload_Matching_Script_AAJ);
std::int32_t Remove_All_Contained_AAJ(void* self,void* source) {
 auto* owner=static_cast<Containment_AAJ*>(self);
 while(owner->Members.Count>0){void* object=owner->Members.Data[0];if(!object)Remove_First_Null_AAJ(&owner->Members);
 else if(!Remove_Contained_Unit_AAF(self,object,&owner->Members,source,-1))break;}
 return Update_Building_Level_PH(self);
}
REIMPL_REPLACE(0x1404b7350,leaf::Remove_All_Contained_AAJ);
#pragma warning(push)
#pragma warning(disable:4701) // Game string copy constructor initializes bone on the found path.
bool Attach_Effect_At_Matching_Bone_AAJ(void*,void* self,void* type,const void* names) {
 if(!type||!self)return false;
 auto* object=static_cast<Object_AAJ*>(self);auto* list=static_cast<const game_stl::Vector<game_stl::String>*>(names);
 game_stl::String bone; bool found=false;
 if(object->Model){void* model=game::Get_Hierarchy_Model(object->Model);if(model)for(auto* p=list->First;p!=list->Last;++p){
 if(Find_Owner_String_Index_RW(model,p->c_str())>=0){leaf::Copy_String_Construct(&bone,p);found=true;break;}}}
 if(!found){bone.Size=4;bone.Capacity=15;std::memcpy(bone.Buffer,"ROOT",4);bone.Buffer[4]=0;}
 Create_Attached_Effect_AAA(self,type,bone.Size?bone.c_str():nullptr);game_stl::Tidy(&bone);return true;
}
REIMPL_REPLACE(0x14048e6b0,leaf::Attach_Effect_At_Matching_Bone_AAJ);
#pragma warning(pop)
void* Construct_For_Player_AAJ(void*,void* input,std::int32_t player,void* planet) {
 if(!planet||!input||player==-1)return nullptr;
 void* behavior=Query_AAJ(planet,6);if(!behavior)return nullptr;
 void* result=Create_Constructed_Object_AAC(behavior,input,planet,player);if(!result)return nullptr;
 if(Current_Pointer_Field_4C(::players::Primary_Field<void>())==player){
  if(auto* sound=static_cast<Object_AAJ*>(input)->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
  Enable_Matching_Render_Record_RH(engine::ui::Command_Bar_At<void,0x140b27f60>(),planet,result);
 }
 auto* p=static_cast<Player_AAJ*>(Player_By_Index_AAJ(player));
 if(p&& ::players::Control_Source_Present<bool, void*>(p)){
  auto* ui=static_cast<UI_AAJ*>(Find_Current_Global_Child_ST(p->UI,0));
  void* receiver=static_cast<UIChild_AAJ*>(ui->Child)->Receiver;
  // signature from call site 0x1403f6743: rcx receiver, rdx constructed object.
  Slot_AAJ<void(*)(void*,void*)>(receiver,19)(receiver,result);
 }
 return result;
}
REIMPL_REPLACE(0x1403f6650,leaf::Construct_For_Player_AAJ);
bool Queue_Ground_Target_AAJ(void* self,void* target,void* context) {
 Object_AAJ* object=static_cast<Owner_AAJ*>(self)->Object;if(!object)return false;
 if(Mode_AAJ()==2&&object->Link&&object->Link->LinkMarker!=0xff)object=object->Link;
 auto* movement=static_cast<Movement_AAJ*>(object->Movement);if(!movement||!movement->Orders)return false;
 if(!target&&Find_Queued_Target_CF(movement->Orders,nullptr,-1)){Pop_Movement_Order_ZL(&static_cast<OrderQueue_AAJ*>(movement->Orders)->Pending);return true;}
 if(Find_Queued_Target_CF(movement->Orders,nullptr,-1)==target)return false;
 float range;
 auto kind=Query_Order_Range_TF(movement->Orders,object,target,&range);if(!kind)return false;
 Command_AAJ command;Make_Command_AAJ(command);command.Flags[0]=0;command.Flags[1]=1;command.Flags[2]=0;command.Flags[3]=0;command.Flags[4]=1;command.Flags[5]=0;command.Flags[6]=0;command.Flags[7]=1;
 command.Target=gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target))?static_cast<Object_AAJ*>(target)->Link:static_cast<Object_AAJ*>(target);
 command.Context=context;
 if(kind==1)Remove_Object_From_Formation_ZH(movement->Orders,object);
 Queue_Formation_Command_Members_AAB(movement->Orders,&command);return true;
}
REIMPL_REPLACE(0x14042d0f0,leaf::Queue_Ground_Target_AAJ);
bool Queue_Space_Target_AAJ(void* self,void* target,void* context) {
 auto* owner=static_cast<Owner_AAJ*>(self);if(!owner->Object)return false;if(!target)return true;
 auto* movement=static_cast<Movement_AAJ*>(owner->Object->Movement);if(!movement->Orders)return false;
 if(Find_Queued_Target_CF(movement->Orders,nullptr,-1)==target)return false;
 float range;auto kind=Query_Order_Range_TF(movement->Orders,owner->Object,target,&range);if(!kind)return false;
 Command_AAJ command;Make_Command_AAJ(command);command.Flags[0]=0;command.Flags[1]=0;command.Flags[2]=0;command.Flags[3]=0;command.Flags[4]=1;command.Flags[5]=0;command.Flags[6]=0;command.Flags[7]=1;
 command.Target=static_cast<Object_AAJ*>(target)->Link?static_cast<Object_AAJ*>(target)->Link:static_cast<Object_AAJ*>(target);command.Context=context;
 if(kind!=1){Queue_Formation_Command_Members_AAB(movement->Orders,&command);return true;}
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 0x1406464e1: rcx mode, rax coordinator system.
 void* system=Slot_AAJ<void*(*)(void*)>(mode,69)(mode);if(!system)return false;
 void* coordinator=Create_Movement_Coordinator_UA(system);if(!coordinator)return false;
 // signature from call site 0x140646509: rcx coordinator, rdx object, r8d zero.
 Slot_AAJ<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,owner->Object,0);
 Set_Movement_Destination_ZL(coordinator,&command);return true;
}
REIMPL_REPLACE(0x1406463f0,leaf::Queue_Space_Target_AAJ);
}
namespace {
void Free_Dynamic_Block_AAJ(void* data,std::uint32_t flags) {
 if(!data)return;
 if(flags&0x80000000u){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,data);}
 else game_stl::Game_Delete(data,0);
}
void* Allocate_Dynamic_Block_AAJ(std::uint64_t bytes,std::uint32_t flags) {
 if(flags&0x80000000u){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();return (*reimpl::at<void*(*)(HANDLE,DWORD,std::size_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes);}
 return reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes);
}
struct FleetOwner_AAJ { std::uint8_t Pad0[0x40]; Object_AAJ* Object; void* Container; };
static_assert(offsetof(FleetOwner_AAJ,Object)==0x40);static_assert(offsetof(FleetOwner_AAJ,Container)==0x48);
struct FleetContainer_AAJ { std::uint8_t Pad0[8]; Dynamic_AAJ Members; };
static_assert(offsetof(FleetContainer_AAJ,Members)==8);
struct BehaviorOwner_AAJ { std::uint8_t Pad0[0x28]; Object_AAJ* Owner; };
static_assert(offsetof(BehaviorOwner_AAJ,Owner)==0x28);
struct ModeSystem_AAJ { std::uint8_t Pad0[0x18]; void* Objects; };
static_assert(offsetof(ModeSystem_AAJ,Objects)==0x18);
struct StartMode_AAJ { void** Vtable;std::uint8_t Pad08[0x90];std::uint8_t Pending;std::uint8_t Pad99;std::uint8_t Starting; };
static_assert(offsetof(StartMode_AAJ,Pending)==0x98);static_assert(offsetof(StartMode_AAJ,Starting)==0x9a);
struct LaunchState_AAJ { std::uint8_t Pad0[0x14];float Direction[3];std::uint8_t Pad20[0xc];float Destination[3];std::uint8_t Pad38[0x24];std::int32_t Frame;std::uint8_t Pad60[0x200];std::uint8_t Done; };
static_assert(offsetof(LaunchState_AAJ,Direction)==0x14);static_assert(offsetof(LaunchState_AAJ,Destination)==0x2c);static_assert(offsetof(LaunchState_AAJ,Frame)==0x5c);static_assert(offsetof(LaunchState_AAJ,Done)==0x260);
struct PlayerFaction_AAJ {std::uint8_t Pad0[0x68];void* Faction;};
struct FactionSound_AAJ {std::uint8_t Pad0[0x6b0];void* Launch;};
static_assert(offsetof(PlayerFaction_AAJ,Faction)==0x68);static_assert(offsetof(FactionSound_AAJ,Launch)==0x6b0);
struct OrbitState_AAJ {std::uint64_t Unknown;std::int32_t State;float Position[3];std::uint8_t Pad18[8];float ZAngle;float Start;float LastPosition[3];float LastAngles[3];float Duration;float Pad44;float LastTime;};
static_assert(offsetof(OrbitState_AAJ,State)==8);static_assert(offsetof(OrbitState_AAJ,Position)==0xc);static_assert(offsetof(OrbitState_AAJ,ZAngle)==0x20);static_assert(offsetof(OrbitState_AAJ,Start)==0x24);static_assert(offsetof(OrbitState_AAJ,LastPosition)==0x28);static_assert(offsetof(OrbitState_AAJ,LastAngles)==0x34);static_assert(offsetof(OrbitState_AAJ,Duration)==0x40);static_assert(offsetof(OrbitState_AAJ,LastTime)==0x48);
struct OrbitObject_AAJ {std::uint8_t Pad0[0x160];OrbitState_AAJ* Orbit;};
static_assert(offsetof(OrbitObject_AAJ,Orbit)==0x160);
}
namespace leaf {
std::uintptr_t Start_Mode_And_Refund_AAJ(void* self) {
 Clear_Modal_State_AAF(engine::ui::Modal_State());
 *engine::modes::Manager_Field<std::int32_t,0x30>()=1;*engine::modes::Manager_Field<std::uint8_t,0x34>()=0;
 auto* mode=static_cast<StartMode_AAJ*>(self);mode->Pending=0;mode->Starting=1;
 // signature from call site 0x14035cffa: rcx only, al tested against one.
 if(Slot_AAJ<std::uint8_t(*)(void*)>(self,30)(self)==1){
  for(std::int32_t i=0;i<static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);++i){
   auto* player=static_cast<Player_AAJ*>(Player_By_Index_AAJ(i));if(player&&player->Queues)Refund_Queued_Objects_UF(player->Queues);
  }
 }
 // signature from call site 0x14035d06d: no defined argument survives prior calls.
 auto callback=*engine::simulation::Auto_Resolve_Field<std::uintptr_t(*)(),0x18>();return callback?callback():0;
}
REIMPL_REPLACE(0x14035cfc0,leaf::Start_Mode_And_Refund_AAJ);
void Destroy_Fleet_Members_AAJ(void* self) {
 auto* owner=static_cast<FleetOwner_AAJ*>(self);void* behavior=Query_AAJ(owner->Object,4);
 auto* vector=&static_cast<FleetContainer_AAJ*>(owner->Container)->Members;
 if(reinterpret_cast<std::uintptr_t>(owner->Container)==~std::uintptr_t{7})return;
 const auto flags=vector->Capacity;const auto capacity=static_cast<std::int32_t>(flags<<1)>>1;if(!capacity)return;
 auto** copy=static_cast<void**>(Allocate_Dynamic_Block_AAJ(static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8,flags));
 std::int32_t count=vector->Count;
 for(std::int32_t i=0;i<count;++i){copy[i]=vector->Data[i];count=vector->Count;}
 for(std::int32_t i=0;i<count;++i){
  Remove_Fleet_Contained_Object_AAF(behavior,static_cast<BehaviorOwner_AAJ*>(behavior)->Owner,copy[i]);
  void* object=copy[i];void* transport=object?Query_AAJ(object,0x13):nullptr;
  if(transport){
   // signature from call sites 0x1406cbcf0 / 0x1406cbcf8: rcx only, results ignored; slots 0 and 37.
   Slot_AAJ<void(*)(void*)>(transport,0)(transport);Slot_AAJ<void(*)(void*)>(transport,37)(transport);
  }else if(object){static_cast<Object_AAJ*>(object)->Flags[5]=1;Destroy_Object_ZI(object,1);}
  if(transport){ // signature from call site 0x1406cbd21: release slot 1, rcx only.
   Slot_AAJ<void(*)(void*)>(transport,1)(transport);
  }
 }
 Free_Dynamic_Block_AAJ(copy,flags);
}
REIMPL_REPLACE(0x1406cbbf0,leaf::Destroy_Fleet_Members_AAJ);
void Visit_All_Fleet_Objects_AAJ(void* self) {
 Initialize_Mode_Script_AAB(self);float origin[3]={0,0,0};
 auto* mode=static_cast<ModeSystem_AAJ*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
 auto* objects=static_cast<Dynamic_AAJ*>(reimpl::original<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,const float*,float,std::int32_t,std::int32_t)>(0x1402a9ff0)(mode->Objects,3,-1,-1,origin,0.0f,0x7fffffff,-1));
 for(std::int32_t i=0;i<objects->Count;++i){void* object=objects->Data[i];if(!object)continue;
 auto* direct=static_cast<Dynamic_AAJ*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));if(!direct)continue;
 for(std::int32_t j=0;j<direct->Count;++j){void* member=direct->Data[j];if(member){
 // signature from call site 0x14068eea3: rcx visitor, rdx member. slot 19.
 Slot_AAJ<void(*)(void*,void*)>(self,19)(self,member);}}
 auto* fleets=static_cast<Dynamic_AAJ*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));if(!fleets)continue;
 for(std::int32_t j=0;j<fleets->Count;++j){void* fleet=fleets->Data[j];if(!fleet)continue;void* behavior=Query_AAJ(fleet,4);if(!behavior)continue;
 for(std::int32_t k=0;k<static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(behavior,fleet));++k){
 void* member=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x140432710)(behavior,fleet,static_cast<std::uint32_t>(k));
 // signature from call site 0x14068ef37: rcx visitor, rdx returned member; r8 is vtable scratch.
 Slot_AAJ<void(*)(void*,void*)>(self,19)(self,member);
 }}
 }
}
REIMPL_REPLACE(0x14068eda0,leaf::Visit_All_Fleet_Objects_AAJ);
bool Update_Launch_Travel_AAJ(void* self,void* state,std::uint32_t* status) {
 *status=0x650000;auto* launch=static_cast<LaunchState_AAJ*>(state);auto* owner=static_cast<Owner_AAJ*>(self);
 const auto frame=++launch->Frame;
 if(frame<25){
 if(!*events::Scheduled_Field<std::uint8_t,0xbe>()){Set_Flag_Pair(owner->Object->Model,1);owner->Object->Flags[2]|=1;}
 void* behavior=Query_AAJ(owner->Object,0x18);if(behavior&&!Has_Positive_Count_SB(behavior)){
 // signature from call site 0x1405cbc93: rcx behavior, rdx vtable scratch; slot 24, ignored return.
 Slot_AAJ<void(*)(void*)>(behavior,24)(behavior);}
 }else if(frame>=150){if(launch->Done==1)Reset_Movement_State_AAD(self,state);}
 else {
 if(frame==45){auto* player=static_cast<PlayerFaction_AAJ*>(Player_By_Index_AAJ(owner->Object->Player));void* event=static_cast<FactionSound_AAJ*>(player->Faction)->Launch;if(event)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),event,owner->Object,0.0f,0);}
 else if(frame==120){if(void* behavior=Query_AAJ(owner->Object,0x18)){
 // signature from call site 0x1405cbd36: rcx behavior, rdx vtable scratch; slot 23.
 Slot_AAJ<void(*)(void*)>(behavior,23)(behavior);}}
 float x=launch->Direction[0],y=launch->Direction[1],z=launch->Direction[2];
 float length=foundation::Square_Root((x*x+y*y)+z*z);
 if(length>0.0f){float reciprocal=1.0f/length;x*=reciprocal;y*=reciprocal;z*=reciprocal;}
 float step=reimpl::original<float(*)(void*,std::int32_t)>(0x14049d400)(engine::camera::Motion_Field<void,0x0>(),frame);
 float position[3]={owner->Object->Position[0]+x*step,owner->Object->Position[1]+y*step,owner->Object->Position[2]+z*step};
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(owner->Object),position,0);
 if(::leaf::Target48_Flag30_Or_True_J_Entry(owner->Object->Model)){
 x=position[0]-launch->Destination[0];y=position[1]-launch->Destination[1];z=position[2]-launch->Destination[2];
 length=foundation::Square_Root((x*x+y*y)+z*z);
 if((0x1.b58p+12f)>length){Set_Flag_Pair(owner->Object->Model,0);owner->Object->Flags[2]&=0xfe;}
 }
 }
 return true;
}
REIMPL_REPLACE(0x1405cbc10,leaf::Update_Launch_Travel_AAJ);
std::uint32_t Update_Orbit_Entry_AAJ(void* self,void* object,std::uint32_t frame) {
 static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), static_cast<std::int32_t>(frame));
 auto* orbit=static_cast<OrbitObject_AAJ*>(object)->Orbit;if(!orbit)return 0x80650001;
 if(orbit->State==3)Update_Teleport_XJ(self,object,orbit);
 else if(orbit->State==2)Update_Orbit_And_Damage_AAD(self,object,orbit);
 else if(orbit->State==1){
 float position[3]={orbit->Position[0],orbit->Position[1],*engine::config::Game_Constants_Field<float,0x2c0>()+orbit->Position[2]};
 const float angleLimit=(180.0f);
 float angles[3]={orbit->LastAngles[0]>angleLimit?360.0f:0.0f,orbit->LastAngles[1]>angleLimit?360.0f:0.0f,orbit->ZAngle};
 float now=static_cast<float>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 float fraction=(now-orbit->Start)/ *engine::config::Game_Constants_Field<float,0x2c4>();
 // MAXSS keeps its second operand for unordered inputs.
 fraction=(0.0f>fraction)?0.0f:fraction;
 if(1.0f>fraction){
 float intermediate[3]={position[0],position[1],(position[2]-orbit->LastPosition[2])*fraction+orbit->LastPosition[2]};
 Set_Position_Refresh(static_cast<GameObjectClass*>(object),intermediate,0);
 float result[16];float first[3]={orbit->LastAngles[0],orbit->LastAngles[1],orbit->LastAngles[2]};
 Interpolate_Wrapped_Angles_CM(result,first,angles,fraction);reimpl::original<void(*)(void*,const float*)>(0x1403a8710)(object,result);
 }else {
 Set_Position_Refresh(static_cast<GameObjectClass*>(object),position,0);reimpl::original<void(*)(void*,const float*)>(0x1403a8710)(object,angles);
 std::memcpy(orbit->LastPosition,position,12);std::memcpy(orbit->LastAngles,angles,12);orbit->State=2;orbit->Start=now;if(orbit->Duration>0.0f)orbit->LastTime=now;
 }
 }
 return 0x650000;
}
REIMPL_REPLACE(0x14063f210,leaf::Update_Orbit_Entry_AAJ);
}
namespace {
struct AuraType_AAJ {std::uint8_t Pad0[0x120];game_stl::String Name;std::uint8_t Pad140[0x1e18];float Duration,Radius,Modifier0,Modifier1;std::uint8_t Pad1f68[8];void* Effect;std::uint64_t Categories;};
static_assert(offsetof(AuraType_AAJ,Name)==0x120);static_assert(offsetof(AuraType_AAJ,Duration)==0x1f58);static_assert(offsetof(AuraType_AAJ,Radius)==0x1f5c);static_assert(offsetof(AuraType_AAJ,Modifier0)==0x1f60);static_assert(offsetof(AuraType_AAJ,Modifier1)==0x1f64);static_assert(offsetof(AuraType_AAJ,Effect)==0x1f70);static_assert(offsetof(AuraType_AAJ,Categories)==0x1f78);
struct AuraObject_AAJ {std::uint8_t Pad0[0xe8];void* Special;void* Modifiers;};
struct ModifierPair_AAJ {std::uint8_t Records[2][0x20];};
static_assert(sizeof(ModifierPair_AAJ)==0x40);
struct ModifierOwner_AAJ {std::uint8_t Pad0[0x138];void* Values;};
struct CategoryType_AAJ {std::uint8_t Pad0[0x1648];std::uint64_t Categories;};
struct PlayerIndex_AAJ {std::uint8_t Pad0[0x4c];std::int32_t Index;};
static_assert(offsetof(AuraObject_AAJ,Special)==0xe8);static_assert(offsetof(AuraObject_AAJ,Modifiers)==0xf0);static_assert(offsetof(ModifierOwner_AAJ,Values)==0x138);static_assert(offsetof(CategoryType_AAJ,Categories)==0x1648);static_assert(offsetof(PlayerIndex_AAJ,Index)==0x4c);
struct ObjectKey_AAJ {std::uint32_t Id;std::uint32_t Padding;void* Type;std::uint64_t Value;std::uint32_t Index;std::uint32_t Tail;};
static_assert(sizeof(ObjectKey_AAJ)==0x20);
}
namespace leaf {
void Apply_Type_Aura_AAJ(void* self,void* type) {
 if(!type||!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),8,-1))return;
 auto* owner=static_cast<Owner_AAJ*>(self);Object_AAJ* object=owner->Object;
 if(!object||object->Type!=type||!static_cast<AuraObject_AAJ*>(static_cast<void*>(object))->Special)return;
 auto* aura=static_cast<AuraType_AAJ*>(type);const float radius=aura->Radius;if(!(radius>0.0f))return;
 const auto player=object->Player;ObjectKey_AAJ key;Key_Init_From_Source(&key,object,~std::uint64_t{0},0);
 std::uint32_t modifiers[2];std::uint32_t bits;std::memcpy(&bits,&aura->Modifier0,4);modifiers[0]=bits^0x80000000u;std::memcpy(&bits,&aura->Modifier1,4);modifiers[1]=bits^0x80000000u;
 Dynamic_AAJ players;players.Vtable=engine::players::Player_Vector_Table(0x1408159c8);players.Capacity=0x80000008u;players.Data=static_cast<void**>(Allocate_Dynamic_Block_AAJ(0x40,0x80000000u));players.Count=0;
 Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),player,&players);
 for(std::int32_t i=0;i<players.Count;++i){float position[3];std::memcpy(position,owner->Object->Position,12);
 auto* mode=static_cast<ModeSystem_AAJ*>(*engine::modes::Manager_Field<void*,0x38>());
 void* found=Query_Radius_Objects_VY(mode->Objects,-1,static_cast<PlayerIndex_AAJ*>(players.Data[i])->Index,position,radius,0x7fffffff,0);if(!found)continue;
 Dynamic_AAJ objects;Copy_Pointer_Vector_BS(&objects,found);const auto count=objects.Count;
 for(std::int32_t j=0;j<count;++j){auto* target=static_cast<Object_AAJ*>(objects.Data[j]);if(!target)continue;
 if(!(aura->Categories&static_cast<CategoryType_AAJ*>(static_cast<void*>(target->Type))->Categories)||target->Player==player)continue;
 auto* data=static_cast<AuraObject_AAJ*>(static_cast<void*>(target));if(!data->Modifiers)continue;
 auto* modifier=static_cast<ModifierOwner_AAJ*>(data->Modifiers);void* values=modifier?modifier->Values:nullptr;
 // +0x138 is a pointer, not the modifier record itself.
 if(!values)continue;
 for(std::int32_t k=0;k<2;++k){std::int32_t index=0;game_stl::String name;leaf::Copy_String_Construct(&name,&aura->Name);
 auto* pair=static_cast<ModifierPair_AAJ*>(values);
 Set_Keyed_Modifier_UA(&pair->Records[k],&modifiers[k],&index,&key,name.c_str(),aura->Duration);game_stl::Tidy(&name);}
 if(aura->Effect)Create_Attached_Object_AAD(target,aura->Effect);
 }
 Free_Dynamic_Block_AAJ(objects.Data,objects.Capacity);
 }
 players.Vtable=engine::players::Player_Vector_Table(0x1408159c8);Free_Dynamic_Block_AAJ(players.Data,players.Capacity);if(players.Data){players.Capacity&=0x80000000u;players.Data=nullptr;players.Count=0;}
 Clear_Object_Key_Record(&key);
}
REIMPL_REPLACE(0x1404d0800,leaf::Apply_Type_Aura_AAJ);
double Benchmark_Fill_Rate_AAJ() {
 auto* manager=*engine::graphics::Asset_Manager_Field<void*>();
 if(!manager)throw std::logic_error("Primitive benchmark asset manager is not initialized");
 return engine::graphics::Benchmark_Primitive_Fill_Rate_With_Frame(engine::graphics::Driver_Texture_Cache(manager),+[]{return Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0);}).Rate;
}
REIMPL_REPLACE(0x140182100,leaf::Benchmark_Fill_Rate_AAJ);
}

namespace {
struct Locomotion_AAJ {std::uint8_t Pad0[0x48];std::uint32_t State;std::uint8_t Pad4c[0x9c];std::uint32_t Turn,Landing;std::uint8_t Padf0[0x19d];std::uint8_t Active;};
static_assert(offsetof(Locomotion_AAJ,State)==0x48);static_assert(offsetof(Locomotion_AAJ,Turn)==0xe8);static_assert(offsetof(Locomotion_AAJ,Landing)==0xec);static_assert(offsetof(Locomotion_AAJ,Active)==0x28d);
struct AnimationType_AAJ {std::uint8_t Pad0[0x30];std::uint8_t Mode;std::uint8_t Pad31[5];std::uint8_t Turns;};
static_assert(offsetof(AnimationType_AAJ,Mode)==0x30);static_assert(offsetof(AnimationType_AAJ,Turns)==0x36);
struct PathFlag_AAJ {std::uint8_t Pad0[0x6d];std::uint8_t Turns;};static_assert(offsetof(PathFlag_AAJ,Turns)==0x6d);
void Set_State_AAJ(void* movement,std::uint32_t state){tiny::Set_Dword_Field<0x48>(movement,state);}
}
namespace leaf {
std::uint32_t Update_Locomotor_AAJ(void* self,void* pass_rdx,std::uint32_t frame){
 static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(pass_rdx), static_cast<std::int32_t>(frame));
 // signature from call sites 0x140641928/0x140641d46: rcx only, al tested; locomotor slots 66/96.
 if(Slot_AAJ<bool(*)(void*)>(self,66)(self)||Mode_AAJ()!=1)return 0x650000;
 auto* owner=static_cast<Owner_AAJ*>(self);auto* movement=static_cast<Locomotion_AAJ*>(owner->Object->Movement);
 if(!movement)return 0x80650001;
 if(movement->State>22||!(0x5f8001u&(1u<<movement->State)))return 0x80650002;
 if(!owner->Object->Type)return 0x80650001;
 for(;;){
  switch(movement->State){
  case 0:{movement->Active=1;void* current=owner->Object->Movement;if(!current)return 0x650000;
   auto* path=static_cast<PathFlag_AAJ*>(collision::Collision_Last_Ticket(current));if(!path)return 0x650000;
   if(!path->Turns){Set_State_AAJ(current,22);return 0x650000;}Set_State_AAJ(current,15);break;}
  case 15:case 17:{const bool turn=movement->State==15;movement->Active=1;
   auto* current=static_cast<Locomotion_AAJ*>(owner->Object->Movement);if(!current)return 0x650000;
   auto* type=static_cast<AnimationType_AAJ*>(static_cast<void*>(owner->Object->Type));if(!type)return 0x650000;
   if(type->Turns){std::int32_t desired;
    if(turn){float angles[3];std::memcpy(angles,owner->Object->Angles,12);float pathAngles[4],delta[4];
     void* path=collision::Collision_Last_Ticket(current);Compute_Path_Angles_UC(self,pathAngles,path);Subtract_Euler_Once_CE(pathAngles,delta,angles);
     desired=delta[2]>0.0f&&180.0f>delta[2]?12:14;
    }else desired=static_cast<std::int32_t>(reimpl::original<std::uint64_t(*)(void*)>(0x140640b30)(self));
    if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(owner->Object))!=desired){
     float speed=reimpl::original<float(*)(void*)>(0x1403736a0)(type);
     Change_Object_Animation_YF(owner->Object,desired,0xffff,0,(0.03333f*4.0f),speed,0,0,0,0);return 0x650000;}
    if(!Is_Animation_At_End_ST(owner->Object))return 0x650000;
   }
   if(turn)current->Turn=0;Set_State_AAJ(current,turn?16:18);break;}
  case 16:movement->Active=1;if(Update_Turn_Animation_YO(self))return 0x650000;break;
  case 18:movement->Active=1;if(Resume_Path_YM(self))return 0x650000;break;
  case 19:movement->Active=1;if(Update_Path_Movement_AAF(self))return 0x650000;break;
  case 20:movement->Active=1;if(Update_Landing_Animation_YO(self))return 0x650000;break;
  case 22:{movement->Active=0;auto* current=static_cast<Locomotion_AAJ*>(owner->Object->Movement);if(!current)return 0x650000;current->Landing=0;
   auto* type=static_cast<AnimationType_AAJ*>(static_cast<void*>(owner->Object->Type));auto group=Get_Dominant_Relation_WC(owner->Object);
   Change_Object_Animation_YF(owner->Object,group,0,type->Mode,(0.03333f*3.0f),1.0f,0,0,0,0);
   void* mode=*engine::modes::Manager_Field<void*,0x38>();
   // signature from call site 0x140641d37: rcx mode only; rax coordinator system.
   void* system=Slot_AAJ<void*(*)(void*)>(mode,69)(mode);
   if(!Slot_AAJ<bool(*)(void*)>(self,96)(self))Change_Locomotor_State_ZL(owner->Object,system,1);return 0x650000;}
  default:break;
  }
 }
}
REIMPL_REPLACE(0x140641910,leaf::Update_Locomotor_AAJ);
}

namespace {
struct ReplacementType_AAJ {std::uint8_t Pad0[0x8c0];void* Replacement;};static_assert(offsetof(ReplacementType_AAJ,Replacement)==0x8c0);
struct ReplacementObject_AAJ {std::uint8_t Pad0[0x18];std::uint8_t Key[0x20];std::uint8_t Pad38[0x356];std::uint8_t Marker;};static_assert(offsetof(ReplacementObject_AAJ,Key)==0x18);static_assert(offsetof(ReplacementObject_AAJ,Marker)==0x38e);
struct ReplacementFaction_AAJ {std::uint8_t Pad0[0x2060];void* Own;std::uint8_t Pad2068[8];void* Enemy;std::uint8_t Pad2078[8];void* Friend;};static_assert(offsetof(ReplacementFaction_AAJ,Own)==0x2060);static_assert(offsetof(ReplacementFaction_AAJ,Enemy)==0x2070);static_assert(offsetof(ReplacementFaction_AAJ,Friend)==0x2080);
struct PlanetRow_AAJ {void* Planet;std::uint8_t Pad08[0x18];void* Slots[3];std::uint8_t Pad38[0x10];void* Slot4;void* Slot11;void* Slot5;std::uint8_t Pad60[0x30];void* Secondary;std::uint8_t Pad98[0x80];void* Slot7;void* Slot9;std::uint8_t Pad128[8];void* Slot3;std::uint8_t Pad138[8];void* Slot10;void* Slot14;std::uint8_t Tail[0x38];};
static_assert(sizeof(PlanetRow_AAJ)==0x188);static_assert(offsetof(PlanetRow_AAJ,Planet)==0);static_assert(offsetof(PlanetRow_AAJ,Slots)==0x20);static_assert(offsetof(PlanetRow_AAJ,Slot4)==0x48);static_assert(offsetof(PlanetRow_AAJ,Slot11)==0x50);static_assert(offsetof(PlanetRow_AAJ,Slot5)==0x58);static_assert(offsetof(PlanetRow_AAJ,Secondary)==0x90);static_assert(offsetof(PlanetRow_AAJ,Slot7)==0x118);static_assert(offsetof(PlanetRow_AAJ,Slot9)==0x120);static_assert(offsetof(PlanetRow_AAJ,Slot3)==0x130);static_assert(offsetof(PlanetRow_AAJ,Slot10)==0x140);static_assert(offsetof(PlanetRow_AAJ,Slot14)==0x148);
struct ArrowRecord_AAJ {void* Model;std::uint8_t Active,Flag,Follow,Pad0b;std::uint32_t Mode;void* Source;void* Planet;std::uint32_t Kind,Index;char Text[0x40];};
static_assert(sizeof(ArrowRecord_AAJ)==0x68);static_assert(offsetof(ArrowRecord_AAJ,Active)==8);static_assert(offsetof(ArrowRecord_AAJ,Flag)==9);static_assert(offsetof(ArrowRecord_AAJ,Follow)==0xa);static_assert(offsetof(ArrowRecord_AAJ,Mode)==0xc);static_assert(offsetof(ArrowRecord_AAJ,Source)==0x10);static_assert(offsetof(ArrowRecord_AAJ,Planet)==0x18);static_assert(offsetof(ArrowRecord_AAJ,Kind)==0x20);static_assert(offsetof(ArrowRecord_AAJ,Index)==0x24);static_assert(offsetof(ArrowRecord_AAJ,Text)==0x28);
struct FlashUI_AAJ {std::uint8_t Pad0[0xde0];PlanetRow_AAJ* Rows;std::int32_t Count;std::uint8_t Padec[0x1330];std::uint32_t Mode;std::uint8_t Pad2120[0x168];ArrowRecord_AAJ Arrows[10];std::uint8_t Loaded;};
static_assert(offsetof(FlashUI_AAJ,Rows)==0xde0);static_assert(offsetof(FlashUI_AAJ,Count)==0xde8);static_assert(offsetof(FlashUI_AAJ,Mode)==0x211c);static_assert(offsetof(FlashUI_AAJ,Arrows)==0x2288);static_assert(offsetof(FlashUI_AAJ,Loaded)==0x2698);
}
namespace leaf {
bool Replace_Object_Type_AAJ(void* self,void* incoming){
 auto* object=static_cast<Object_AAJ*>(incoming);
 if(static_cast<ReplacementObject_AAJ*>(incoming)->Marker==0xff){object=object->Link;if(!object||static_cast<ReplacementObject_AAJ*>(static_cast<void*>(object))->Marker==0xff)return false;}else if(!object)return false;
 if(!object->Type)return false;void* type=static_cast<ReplacementType_AAJ*>(static_cast<void*>(object->Type))->Replacement;if(!type)return false;
 auto objects=[](){return static_cast<ModeSystem_AAJ*>(*engine::modes::Manager_Field<void*,0x38>())->Objects;};
 auto* replacement=static_cast<Object_AAJ*>(Create_Object_ZI(objects(),type,object->Player,object->Position,object->Angles,0,0));if(!replacement)return false;
 Copy_Hardpoint_State_ZZ(self,object,replacement);Transfer_Attached_Objects_UR(self,object,replacement);
 for(std::int32_t i=0;i<static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);++i){void* player=Player_By_Index_AAJ(i);
  void* entry=reimpl::original<void*(*)(void*,std::int32_t)>(0x1402ad080)(objects(),i);if(entry){
   if(Value_List_Contains(entry,&static_cast<ReplacementObject_AAJ*>(static_cast<void*>(object))->Key)==1)Register_Object_And_Children_OR(objects(),replacement,i);
   if(player){std::int32_t id=object->Id;auto index=reimpl::original<std::int32_t(*)(void*,const std::int32_t*)>(0x1402811d0)(player,&id);if(index>=0)Move_Object_To_Group_KX(player,replacement,index);}
  }
 }
 auto* player=static_cast<Player_AAJ*>(Player_By_Index_AAJ(static_cast<Object_AAJ*>(incoming)->Player));void* current=Current_Pointer(::players::Primary_Field<void>());
 if(player){Advance_84_If_Below_88_Entry(player);reimpl::original<void(*)(void*,void*,void*)>(0x140497460)(player->Queues,object,replacement);
  Dynamic_AAJ related;related.Vtable=engine::players::Player_Vector_Table(0x1408159c8);related.Data=nullptr;related.Count=0;related.Capacity=0;
  reimpl::original<void(*)(void*,std::int32_t,void*)>(0x140294750)(::players::Primary_Field<void>(),static_cast<PlayerIndex_AAJ*>(static_cast<void*>(player))->Index,&related);
  for(std::int32_t i=0;i<related.Count;++i){auto* other=static_cast<Player_AAJ*>(related.Data[i]);if(other&&other!=player){Advance_84_If_Below_88_Entry(other);if(other->Queues)reimpl::original<void(*)(void*,void*,void*)>(0x140497460)(other->Queues,object,replacement);}}
  related.Vtable=engine::players::Player_Vector_Table(0x1408159c8);Free_Dynamic_Block_AAJ(related.Data,related.Capacity);
 }
 replacement->DeathFlag=object->DeathFlag;Destroy_Object_ZI(object,1);if(!player||!current)return true;
 auto* faction=static_cast<ReplacementFaction_AAJ*>(static_cast<PlayerFaction_AAJ*>(static_cast<void*>(player))->Faction);void* sound;
 if(player==current)sound=faction->Own;
 else if(reimpl::original<std::uint8_t(*)(void*,void*)>(0x1402823e0)(current,player)==1)sound=faction->Friend;
 else if(collision::Owners_Related(current,player)==1)sound=faction->Enemy;else return true;
 if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);return true;
}
REIMPL_REPLACE(0x14070f070,leaf::Replace_Object_Type_AAJ);
void Flash_Command_Component_AAJ(void* self,const char* name,std::int32_t kind,std::uint32_t index,const char* text,std::uint8_t arrow,std::uint8_t follow){
 void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);auto* matches=static_cast<Dynamic_AAJ*>(Collect_Secondary_Objects_By_Type(static_cast<ModeSystem_AAJ*>(*engine::modes::Manager_Field<void*,0x38>())->Objects,type));if(!matches->Count)return;
 auto* ui=static_cast<FlashUI_AAJ*>(self);auto* planet=static_cast<Object_AAJ*>(matches->Data[0]);PlanetRow_AAJ* row=nullptr;
 for(std::int32_t i=0;i<ui->Count;++i)if(ui->Rows[i].Planet==planet){row=&ui->Rows[i];break;}if(!row)return;
 if(!Planet_Is_In_Viewport_CQ(self,planet)){float position[3];std::memcpy(position,planet->Position,12);Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position);Update_Planet_Rows_AAD(self);}
 void* component=nullptr;void* secondary=nullptr;std::uint32_t flag=0;
 switch(kind){case 2:if(index>2)return;component=row->Slots[index];break;case 3:component=row->Slot3;break;case 4:component=row->Slot4;flag=1;break;case 5:component=row->Slot5;secondary=row->Secondary;break;case 7:component=row->Slot7;break;case 9:component=row->Slot9;break;case 10:component=row->Slot10;break;case 11:case 12:component=row->Slot11;break;case 14:component=row->Slot14;break;default:break;}
 // signature from call sites 0x1402f5729/0x1402f5860: rcx receiver, edx flag, r8d zero, xmm3 half, stack int 3; component slot 36.
 auto flash=[flag](void* p){Slot_AAJ<void(*)(void*,std::uint32_t,std::uint32_t,float,std::int32_t)>(p,36)(p,flag,0,0.5f,3);};
 if(component){flash(component);if(arrow)Add_Tutorial_Arrow_ZC(self,component,planet,text,follow,static_cast<std::uint32_t>(kind),index);}
 else if(kind==13){if(!ui->Loaded)Load_Ten_Render_Models_YZ(self,engine::graphics::model_names::Tutorial_Arrow);
  for(auto& record:ui->Arrows)if(!record.Active){record.Source=nullptr;record.Planet=planet;if(text)std::strcpy(record.Text,text);else record.Text[0]=0;record.Flag=0;record.Mode=ui->Mode;record.Follow=follow;record.Kind=13;record.Index=index;if(!follow||planet){record.Active=1;Position_Interface_Object_ST(self,&record);}break;}
 }
 if(secondary)flash(secondary);
}
REIMPL_REPLACE(0x1402f55a0,leaf::Flash_Command_Component_AAJ);
}

namespace {
struct Region_AAJ {float Left,Top,Right,Bottom;};
static_assert(sizeof(Region_AAJ)==16);
struct PostType_AAJ {
 std::uint8_t Pad0[0x13];
 std::uint8_t IsDummy;
 std::uint8_t Pad14[0xd8];
 std::uint32_t Hash;
 std::uint8_t Padf0[0x8];
 game_stl::String Name;
 std::uint8_t Pad118[0x4];
 std::uint32_t NameHash;
 game_stl::String Label;
 game_stl::WString LocalizedLabel;
 std::uint8_t Pad160[0x21c];
 float Scale0;
 std::uint8_t Pad380[0x4];
 float Scale1;
 std::uint8_t Pad388[0x50];
 game_stl::String Resource0;
 game_stl::String Resource1;
 game_stl::String Resource2;
 std::uint32_t ResourceHash0;
 std::uint32_t ResourceHash1;
 std::uint32_t ResourceHash2;
 std::uint8_t Pad444[0x428];
 std::int32_t BuildLimit;
 std::uint8_t Pad870[0x30];
 std::int32_t Category;
 std::uint8_t Pad8a4[0x34];
 game_stl::String Description;
 game_stl::WString LocalizedDescription;
 std::uint8_t Pad918[0x560];
 Dynamic_AAJ HardpointNames;
 Dynamic_AAJ HardpointIndices;
 std::uint8_t Padea8[0x64];
 std::int32_t GroundFlag;
 std::int32_t SpaceFlag;
 std::uint8_t Padf14[0x7e4];
 game_stl::String RegionName0;
 Region_AAJ Region0;
 game_stl::String RegionName1;
 Region_AAJ Region1;
 std::uint8_t Pad1758[0x74];
 std::uint32_t NameIndex;
 game_stl::String IndexName;
};
static_assert(offsetof(PostType_AAJ,IsDummy)==0x13);
static_assert(offsetof(PostType_AAJ,Hash)==0xec);
static_assert(offsetof(PostType_AAJ,Name)==0xf8);
static_assert(offsetof(PostType_AAJ,NameHash)==0x11c);
static_assert(offsetof(PostType_AAJ,Label)==0x120);
static_assert(offsetof(PostType_AAJ,LocalizedLabel)==0x140);
static_assert(offsetof(PostType_AAJ,Scale0)==0x37c);
static_assert(offsetof(PostType_AAJ,Scale1)==0x384);
static_assert(offsetof(PostType_AAJ,Resource0)==0x3d8);
static_assert(offsetof(PostType_AAJ,Resource1)==0x3f8);
static_assert(offsetof(PostType_AAJ,Resource2)==0x418);
static_assert(offsetof(PostType_AAJ,ResourceHash0)==0x438);
static_assert(offsetof(PostType_AAJ,ResourceHash1)==0x43c);
static_assert(offsetof(PostType_AAJ,ResourceHash2)==0x440);
static_assert(offsetof(PostType_AAJ,BuildLimit)==0x86c);
static_assert(offsetof(PostType_AAJ,Category)==0x8a0);
static_assert(offsetof(PostType_AAJ,Description)==0x8d8);
static_assert(offsetof(PostType_AAJ,LocalizedDescription)==0x8f8);
static_assert(offsetof(PostType_AAJ,HardpointNames)==0xe78);
static_assert(offsetof(PostType_AAJ,HardpointIndices)==0xe90);
static_assert(offsetof(PostType_AAJ,GroundFlag)==0xf0c);
static_assert(offsetof(PostType_AAJ,SpaceFlag)==0xf10);
static_assert(offsetof(PostType_AAJ,RegionName0)==0x16f8);
static_assert(offsetof(PostType_AAJ,Region0)==0x1718);
static_assert(offsetof(PostType_AAJ,RegionName1)==0x1728);
static_assert(offsetof(PostType_AAJ,Region1)==0x1748);
static_assert(offsetof(PostType_AAJ,NameIndex)==0x17cc);
static_assert(offsetof(PostType_AAJ,IndexName)==0x17d0);

void Append_Type_Index_AAJ(Dynamic_AAJ& v,std::int32_t value){
 auto count=v.Count;const auto capacity=static_cast<std::int32_t>(v.Capacity<<1)>>1;
 if(capacity<=count){auto growth=capacity/10;if(growth<10)growth=10;auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
  if(!next){if(v.Data){Free_Dynamic_Block_AAJ(v.Data,v.Capacity);v.Capacity&=0x80000000u;v.Data=nullptr;v.Count=0;count=0;}}
  else{void* data;auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(next))*4;
   if(v.Data&&(v.Capacity&0x80000000u)){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();data=(*reimpl::at<void*(*)(HANDLE,DWORD,void*,std::size_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,v.Data,bytes);}
   else{data=(v.Capacity&0x80000000u)?Allocate_Dynamic_Block_AAJ(bytes,v.Capacity):game_stl::Game_New(next<0?~std::uint64_t{0}:bytes);
    if(v.Data){auto n=next<capacity?next:capacity;for(std::int32_t i=0;i<n;++i)static_cast<std::int32_t*>(data)[i]=reinterpret_cast<std::int32_t*>(v.Data)[i];game_stl::Game_Delete(v.Data,0);}}
   if(!v.Data){v.Count=0;count=0;}else{count=v.Count<next?v.Count:next;v.Count=count;}v.Data=static_cast<void**>(data);v.Capacity=(v.Capacity&0x80000000u)|(static_cast<std::uint32_t>(next)&0x7fffffffu);
  }
 }
 reinterpret_cast<std::int32_t*>(v.Data)[count]=value;++v.Count;
}
}
namespace leaf {
void Rebuild_Type_Hardpoint_Indices_AAJ(void* self){
 auto* type=static_cast<PostType_AAJ*>(self);
 auto& indices=type->HardpointIndices;if(indices.Data){Free_Dynamic_Block_AAJ(indices.Data,indices.Capacity);indices.Capacity&=0x80000000u;indices.Data=nullptr;indices.Count=0;}
 for(std::int32_t i=0;i<type->HardpointNames.Count;++i){auto* names=reinterpret_cast<game_stl::String*>(type->HardpointNames.Data);auto index=foundation::Find_Hardpoint_Type(names[i].c_str());if(index!=-1)Append_Type_Index_AAJ(indices,index);}
}
void Postprocess_Object_Type_AAJ(void* self){
 auto* type=static_cast<PostType_AAJ*>(self);char* upper=foundation::Type_Name_Buffer();std::strcpy(upper,type->Name.c_str());foundation::Uppercase(upper);
 auto crc=[](const game_stl::String& name){return crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);};
 type->NameHash=crc32_bytes_Entry(upper,static_cast<std::uint32_t>(type->Name.Size),0);type->Hash=type->NameHash;
 if(type->Label.Size)Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&type->Label,&type->LocalizedLabel,1);
 if(type->Description.Size)Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&type->Description,&type->LocalizedDescription,1);
 type->Scale0=1.0f*type->Scale0;type->Scale1=1.0f*type->Scale1;
 type->ResourceHash0=crc(type->Resource0);type->ResourceHash1=crc(type->Resource1);type->ResourceHash2=crc(type->Resource2);
 engine::config::Find_Armor_Index(type->ResourceHash0);engine::config::Find_Armor_Index(type->ResourceHash1);engine::config::Find_Damage_Index(type->ResourceHash2);
 if(!type->Category&&(type->BuildLimit>0||type->BuildLimit==-1)&&!type->IsDummy){game_stl::String tag;tag.Pointer=static_cast<char*>(game_stl::Game_New(32));tag.Size=22;tag.Capacity=31;std::memcpy(tag.Pointer,"DUMMY_GROUND_STRUCTURE\000",23);bool match=Has_Named_Tag_CQ(self,&tag);game_stl::Tidy(&tag);
  if(!match){if(!type->GroundFlag){if(!type->SpaceFlag)type->GroundFlag=1;else goto script;}if(type->SpaceFlag)type->SpaceFlag=0;}}
script:
 Reload_Type_Script_AAC(self,0);if(type->IndexName.Size)type->NameIndex=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&type->IndexName);
 Rebuild_Type_Hardpoint_Indices_AAJ(self);
 auto region=[](game_stl::String& name,Region_AAJ& rect){if(!name.Size)return;void* texture=atlas::Command_Bar_Texture_As<void>();if(!texture)return;
  // signature from call sites 0x140378824/0x1403788d1 and 0x1403788f7/0x1403789a4: refcount slots 0/1, rcx only; rule 14, xmm values stored before release.
  Slot_AAJ<void(*)(void*)>(texture,0)(texture);Query_Texture_Region_CO(name.c_str(),&rect.Left,&rect.Top,&rect.Right,&rect.Bottom);
  auto width=leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(texture));auto height=leaf_f::Get_Cached_Value_1C(static_cast<leaf_f::CachedPairOwner*>(texture));
  rect.Left/=static_cast<float>(width);rect.Top/=static_cast<float>(height);rect.Right/=static_cast<float>(width);rect.Bottom/=static_cast<float>(height);Slot_AAJ<void(*)(void*)>(texture,1)(texture);
 };
 region(type->RegionName0,type->Region0);region(type->RegionName1,type->Region1);
}
REIMPL_REPLACE(0x1403782a0,leaf::Postprocess_Object_Type_AAJ);
}

namespace {
struct LaunchVariant_AAJ {LaunchState_AAJ Base;std::uint8_t Pad264[0x4e];std::uint8_t Light;};static_assert(offsetof(LaunchVariant_AAJ,Light)==0x2b2);
struct LaunchMode_AAJ {std::uint8_t Pad0[0x628];float Center[3];};static_assert(offsetof(LaunchMode_AAJ,Center)==0x628);
struct LaunchMarker_AAJ {std::uint8_t Pad0[0x34b];std::uint8_t Marker;};static_assert(offsetof(LaunchMarker_AAJ,Marker)==0x34b);
}
namespace leaf {
bool Update_Launch_Approach_AAJ(void* self,void* state,std::uint32_t* status){
 *status=0x650000;auto* owner=static_cast<Owner_AAJ*>(self);auto* data=static_cast<LaunchVariant_AAJ*>(state);auto& launch=data->Base;
 auto frame=launch.Frame;
 if(frame==-1){float nearRange=*engine::camera::Motion_Field<float,0x1ac>(),farRange=*engine::camera::Motion_Field<float,0x1b0>();float fraction=0.5f;
  if(farRange-nearRange>1.0f){auto* object=owner->Object;auto* mode=static_cast<LaunchMode_AAJ*>(object->Mode);float direction[3]={*engine::camera::Motion_Field<float,0x198>(),*engine::camera::Motion_Field<float,0x19c>(),*engine::camera::Motion_Field<float,0x1a0>()};
   float scale=*engine::camera::Motion_Field<float,0x16c>();float dot=((scale*launch.Direction[1]+mode->Center[1])*direction[1]+(scale*launch.Direction[0]+mode->Center[0])*direction[0])+(scale*launch.Direction[2]+mode->Center[2])*direction[2];
   float projected=((launch.Destination[1]-object->Position[1])*direction[1]+direction[0]*(launch.Destination[0]-object->Position[0]))+(launch.Destination[2]-object->Position[2])*direction[2];
   float numerator=((direction[1]*dot-object->Position[1])*direction[1]+direction[0]*(direction[0]*dot-object->Position[0]))+(direction[2]*dot-object->Position[2])*direction[2];
   float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(projected)));float point[3];
   if(absolute>=(0x1.a36e2ep-14f)){float t=numerator/projected;point[2]=(launch.Destination[2]-object->Position[2])*t+object->Position[2];point[1]=(launch.Destination[1]-object->Position[1])*t+object->Position[1];point[0]=t*(launch.Destination[0]-object->Position[0])+object->Position[0];}else point[0]=point[1]=point[2]=0.0f;
   float x=launch.Destination[0]-point[0],y=launch.Destination[1]-point[1],z=launch.Destination[2]-point[2];float distance=foundation::Square_Root((x*x+y*y)+z*z);fraction=1.0f-(distance-nearRange)/(farRange-nearRange);
   if(0.0f>fraction)fraction=0.0f;
  }
  fraction=1.0f<fraction?1.0f:fraction;
  frame=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),1,4)+static_cast<std::int32_t>(fraction*4.0f)*5;
  if(frame<0)frame=0;else if(frame>24)frame=24;launch.Frame=frame;
 }
 auto hide=[owner](){Set_Flag_Pair(owner->Object->Model,1);owner->Object->Flags[2]|=1;};
 auto show=[owner](){Set_Flag_Pair(owner->Object->Model,0);owner->Object->Flags[2]&=0xfe;};
 if(*engine::camera::Motion_Field<std::uint8_t,0x34f>()){if(!*events::Scheduled_Field<std::uint8_t,0xbe>())hide();return true;}
 ++frame;if(frame>=150){Reset_Movement_State_AAD(self,state);return true;}launch.Frame=frame;
 if(frame<25){if(!*events::Scheduled_Field<std::uint8_t,0xbe>())hide();void* behavior=Query_AAJ(owner->Object,0x18);if(behavior&&!Has_Positive_Count_SB(behavior)){
  // signature from call site 0x1405ccd39: rcx behavior; rdx vtable scratch. slot 24.
  Slot_AAJ<void(*)(void*)>(behavior,24)(behavior);}return true;}
 if(data->Light&&frame<35&&!*events::Scheduled_Field<std::uint8_t,0xbe>())hide();
 if(frame==35){auto* player=static_cast<PlayerFaction_AAJ*>(Player_By_Index_AAJ(owner->Object->Player));void* sound=static_cast<FactionSound_AAJ*>(player->Faction)->Launch;if(sound)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,owner->Object,0.0f,0);
  if(Child_Id_Lookup_Then_Flag_Clear(owner->Object,Current_Pointer(::players::Primary_Field<void>()),0)==1||static_cast<LaunchMarker_AAJ*>(static_cast<void*>(owner->Object))->Marker==0xff)show();
  else if(!Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),Current_Pointer_Field_4C(::players::Primary_Field<void>()),owner->Object,0)||!engine::visibility::Fog_Of_War_Enabled())show();
  if(data->Light){gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(owner->Object),6);float zero[3]={0,0,0};gameobject::Set_Light_Effect_Chunk1(reinterpret_cast<GameObjectClass*>(owner->Object),reinterpret_cast<const std::int32_t*>(zero));auto time=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()*4u);gameobject::Set_Light_Effect_Float_24(reinterpret_cast<GameObjectClass*>(owner->Object),115.0f/static_cast<float>(time));Ensure_Holder_And_Set_Ratio_Entry(owner->Object);void* attachment=Query_AAJ(owner->Object,0x4b);Remove_Object_Attachment_TC(owner->Object,attachment);}
 }else if(frame==120){if(void* behavior=Query_AAJ(owner->Object,0x18)){
  // signature from call site 0x1405cced7: rcx behavior, r8 vtable scratch; slot 23.
  Slot_AAJ<void(*)(void*)>(behavior,23)(behavior);}}
 float direction[3];std::memcpy(direction,launch.Direction,12);float step=reimpl::original<float(*)(void*,std::int32_t)>(0x14049d400)(engine::camera::Motion_Field<void,0x0>(),frame);float position[3]={owner->Object->Position[0]+direction[0]*step,owner->Object->Position[1]+direction[1]*step,owner->Object->Position[2]+direction[2]*step};Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(owner->Object),position,0);
 if(!data->Light&&::leaf::Target48_Flag30_Or_True_J_Entry(owner->Object->Model)){float x=position[0]-launch.Destination[0],y=position[1]-launch.Destination[1],z=position[2]-launch.Destination[2];float distance=foundation::Square_Root((x*x+y*y)+z*z);if(distance<7000.0f){show();gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(owner->Object),0);}}
 return true;
}
REIMPL_REPLACE(0x1405cc970,leaf::Update_Launch_Approach_AAJ);
}

namespace {
struct KeyNode_AAJ {KeyNode_AAJ* Next;KeyNode_AAJ* Previous;std::uint8_t Pad10[0x10];ObjectKey_AAJ Key;};
static_assert(sizeof(KeyNode_AAJ)==0x40);static_assert(offsetof(KeyNode_AAJ,Next)==0);static_assert(offsetof(KeyNode_AAJ,Previous)==8);static_assert(offsetof(KeyNode_AAJ,Key)==0x20);
struct KeyList_AAJ {KeyNode_AAJ* Head;std::uint64_t Count;};static_assert(sizeof(KeyList_AAJ)==0x10);
struct TreeNode_AAJ {TreeNode_AAJ* Left;TreeNode_AAJ* Parent;TreeNode_AAJ* Right;std::uint8_t Color,Nil;std::uint8_t Tail[0xe];};
static_assert(offsetof(TreeNode_AAJ,Left)==0);static_assert(offsetof(TreeNode_AAJ,Parent)==8);static_assert(offsetof(TreeNode_AAJ,Right)==0x10);static_assert(offsetof(TreeNode_AAJ,Nil)==0x19);static_assert(sizeof(TreeNode_AAJ)==0x28);
struct Tree_AAJ {TreeNode_AAJ* Head;std::uint64_t Count;};
struct ExtendedTree_AAJ {TreeNode_AAJ* Head;std::uint64_t Count,Extra;std::uint16_t Flags;std::uint8_t Tail[6];};
static_assert(offsetof(ExtendedTree_AAJ,Head)==0);static_assert(offsetof(ExtendedTree_AAJ,Count)==8);static_assert(offsetof(ExtendedTree_AAJ,Extra)==0x10);static_assert(offsetof(ExtendedTree_AAJ,Flags)==0x18);static_assert(sizeof(ExtendedTree_AAJ)==0x20);
struct Record16_AAJ {std::uint64_t First,Second;};
// PlanetaryDataPackClass, RTTI 0x140876760; member layout from destructor 0x1404b5fb0.
struct PlanetPack_AAJ {
 void* Vtable;
 Dynamic_AAJ Built;
 Dynamic_AAJ Upgrades;
 Dynamic_AAJ Lines;
 Dynamic_AAJ Trade;
 std::uint8_t KeyOwner[0x38];
 ExtendedTree_AAJ EarlyTree;
 Dynamic_AAJ Objects0;
 Dynamic_AAJ Objects1;
 Dynamic_AAJ Objects2;
 Dynamic_AAJ Types;
 std::uint8_t Pad120[0x30];
 Dynamic_AAJ Members;
 Dynamic_AAJ Contained;
 void* Reference0;
 void* Reference1;
 void* Reference2;
 void* Reference3;
 std::uint8_t Pad1a0[0x10];
 Dynamic_AAJ Modifiers;
 std::uint8_t Pad1c8[0x18];
 game_stl::String Name;
 std::uint8_t Pad200[0x40];
 KeyList_AAJ SimpleList;
 KeyList_AAJ Keys0;
 std::uint8_t Pad260[0x8];
 KeyList_AAJ Keys1;
 std::uint8_t Pad278[0x10];
 KeyList_AAJ Keys2;
 std::uint8_t Pad298[0x10];
 ExtendedTree_AAJ LateTree;
 std::uint8_t Pad2c8[0x8];
 Tree_AAJ ObjectsTree;
 std::uint8_t Pad2e0[0x20];
 void* Pending;
 std::uint8_t Pad308[0x18];
 game_stl::Vector<Record16_AAJ> Records0;
 game_stl::Vector<Record16_AAJ> Records1;
};
static_assert(offsetof(PlanetPack_AAJ,Vtable)==0x0);
static_assert(offsetof(PlanetPack_AAJ,Built)==0x8);
static_assert(offsetof(PlanetPack_AAJ,Upgrades)==0x20);
static_assert(offsetof(PlanetPack_AAJ,Lines)==0x38);
static_assert(offsetof(PlanetPack_AAJ,Trade)==0x50);
static_assert(offsetof(PlanetPack_AAJ,KeyOwner)==0x68);
static_assert(offsetof(PlanetPack_AAJ,EarlyTree)==0xa0);
static_assert(offsetof(PlanetPack_AAJ,Objects0)==0xc0);
static_assert(offsetof(PlanetPack_AAJ,Objects1)==0xd8);
static_assert(offsetof(PlanetPack_AAJ,Objects2)==0xf0);
static_assert(offsetof(PlanetPack_AAJ,Types)==0x108);
static_assert(offsetof(PlanetPack_AAJ,Members)==0x150);
static_assert(offsetof(PlanetPack_AAJ,Contained)==0x168);
static_assert(offsetof(PlanetPack_AAJ,Reference0)==0x180);
static_assert(offsetof(PlanetPack_AAJ,Reference1)==0x188);
static_assert(offsetof(PlanetPack_AAJ,Reference2)==0x190);
static_assert(offsetof(PlanetPack_AAJ,Reference3)==0x198);
static_assert(offsetof(PlanetPack_AAJ,Modifiers)==0x1b0);
static_assert(offsetof(PlanetPack_AAJ,Name)==0x1e0);
static_assert(offsetof(PlanetPack_AAJ,SimpleList)==0x240);
static_assert(offsetof(PlanetPack_AAJ,Keys0)==0x250);
static_assert(offsetof(PlanetPack_AAJ,Keys1)==0x268);
static_assert(offsetof(PlanetPack_AAJ,Keys2)==0x288);
static_assert(offsetof(PlanetPack_AAJ,LateTree)==0x2a8);
static_assert(offsetof(PlanetPack_AAJ,ObjectsTree)==0x2d0);
static_assert(offsetof(PlanetPack_AAJ,Pending)==0x300);
static_assert(offsetof(PlanetPack_AAJ,Records0)==0x320);
static_assert(offsetof(PlanetPack_AAJ,Records1)==0x338);

void Clear_Dynamic_AAJ(Dynamic_AAJ& v){if(v.Data){Free_Dynamic_Block_AAJ(v.Data,v.Capacity);v.Capacity&=0x80000000u;v.Data=nullptr;v.Count=0;}}
void Destroy_Key_List_AAJ(KeyList_AAJ& list){list.Head->Previous->Next=nullptr;auto* node=list.Head->Next;while(node){auto* next=node->Next;leaf::Clear_Object_Key_Record(&node->Key);game_stl::Game_Delete(node,0x40);node=next;}list.Head->Next=list.Head;list.Head->Previous=list.Head;list.Count=0;::engine::modes::Destroy_Action_List_Storage(&list);}
void Clear_Pack_Tree_AAJ(Tree_AAJ& tree,bool reset){auto* head=tree.Head;auto* node=head->Parent;while(!node->Nil){foundation::Erase_Trivial_Tree28(&tree,&tree,node->Right);auto* next=node->Left;game_stl::Game_Delete(node,0x28);node=next;}if(reset){head->Parent=head;head->Left=head;head->Right=head;tree.Count=0;}}
void Destroy_Extended_Tree_AAJ(ExtendedTree_AAJ& tree){auto* head=tree.Head;::engine::modifiers::Erase_Modifier_Tree(&tree,&tree,head->Parent);head->Parent=head;head->Left=head;head->Right=head;tree.Count=0;tree.Extra=0;tree.Flags=0;::engine::modifiers::Erase_Modifier_Tree(&tree,&tree,tree.Head->Parent);game_stl::Game_Delete(tree.Head,0x40);}
}
namespace leaf {
void Destroy_Planetary_Data_AAJ(void* self){
 auto* pack=static_cast<PlanetPack_AAJ*>(self);leaf::Install_Planetary_Data_Table_OA(self);
 for(std::int32_t i=0;i<pack->Modifiers.Count;++i){auto* list=static_cast<KeyList_AAJ*>(pack->Modifiers.Data[i]);if(list){Destroy_Key_List_AAJ(*list);game_stl::Game_Delete(list,0x20);}}
 Clear_Dynamic_AAJ(pack->Modifiers);
 while(pack->Contained.Count>0){auto* object=pack->Contained.Data[0];if(!object)Remove_First_Null_AAJ(&pack->Contained);else if(!Remove_Contained_Unit_AAF(self,object,&pack->Contained,nullptr,-1))break;}
 while(pack->Members.Count>0){auto* object=static_cast<Object_AAJ*>(pack->Members.Data[0]);if(!object){Remove_First_Null_AAJ(&pack->Members);continue;}
  std::int32_t index=0;while(index<pack->Members.Count&&(!pack->Members.Data[index]||pack->Members.Data[index]!=object))++index;if(index>=pack->Members.Count)break;
  bool erased=Erase_Pointer_Vector_BP(&pack->Members,index);if(!(object->Flags[0]&2))Destroy_Object_ZI(object,1);if(!erased)break;
 }
 Update_Building_Level_PH(self);Clear_Pack_Tree_AAJ(pack->ObjectsTree,true);pack->Pending=nullptr;pack->Records0.Last=pack->Records0.First;pack->Records1.Last=pack->Records1.First;
 if(pack->Records1.First){auto bytes=static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(pack->Records1.End)-reinterpret_cast<std::uintptr_t>(pack->Records1.First))&~std::uint64_t{15};game_stl::Deallocate_Bytes(pack->Records1.First,bytes);pack->Records1.First=nullptr;pack->Records1.Last=nullptr;pack->Records1.End=nullptr;}
 foundation::Tidy_Trivial_Vector24(&pack->Records0);Clear_Pack_Tree_AAJ(pack->ObjectsTree,false);game_stl::Game_Delete(pack->ObjectsTree.Head,0x28);
 Destroy_Extended_Tree_AAJ(pack->LateTree);Destroy_Key_List_AAJ(pack->Keys2);Destroy_Key_List_AAJ(pack->Keys1);Destroy_Key_List_AAJ(pack->Keys0);
 pack->SimpleList.Head->Previous->Next=nullptr;auto* node=pack->SimpleList.Head->Next;while(node){auto* next=node->Next;game_stl::Game_Delete(node,0x28);node=next;}game_stl::Game_Delete(pack->SimpleList.Head,0x28);
 game_stl::Tidy(&pack->Name);leaf::Install_Planetary_Vector_Table_OA(&pack->Modifiers,leaf::Planetary_Vector_Kind_OA::Visibility);Clear_Dynamic_AAJ(pack->Modifiers);
 // signature from call sites 0x1404b662b/3d/4f/61: rcx smart-pointer member only, release slot 1.
 if(pack->Reference3)Slot_AAJ<void(*)(void*)>(pack->Reference3,1)(pack->Reference3);
 if(pack->Reference2)Slot_AAJ<void(*)(void*)>(pack->Reference2,1)(pack->Reference2);
 if(pack->Reference1)Slot_AAJ<void(*)(void*)>(pack->Reference1,1)(pack->Reference1);
 if(pack->Reference0)Slot_AAJ<void(*)(void*)>(pack->Reference0,1)(pack->Reference0);
 leaf::Install_Planetary_Vector_Table_OA(&pack->Contained,leaf::Planetary_Vector_Kind_OA::ObjectPointers);Clear_Dynamic_AAJ(pack->Contained);leaf::Install_Planetary_Vector_Table_OA(&pack->Members,leaf::Planetary_Vector_Kind_OA::ObjectPointers);Clear_Dynamic_AAJ(pack->Members);
 leaf::Install_Planetary_Vector_Table_OA(&pack->Types,leaf::Planetary_Vector_Kind_OA::TypePointers);Clear_Dynamic_AAJ(pack->Types);
 leaf::Install_Planetary_Vector_Table_OA(&pack->Objects2,leaf::Planetary_Vector_Kind_OA::ObjectPointers);Clear_Dynamic_AAJ(pack->Objects2);leaf::Install_Planetary_Vector_Table_OA(&pack->Objects1,leaf::Planetary_Vector_Kind_OA::ObjectPointers);Clear_Dynamic_AAJ(pack->Objects1);leaf::Install_Planetary_Vector_Table_OA(&pack->Objects0,leaf::Planetary_Vector_Kind_OA::ObjectPointers);Clear_Dynamic_AAJ(pack->Objects0);
 Destroy_Extended_Tree_AAJ(pack->EarlyTree);leaf::Reset_Map_Pair_JL(&pack->KeyOwner);
 leaf::Install_Planetary_Vector_Table_OA(&pack->Trade,leaf::Planetary_Vector_Kind_OA::Trade);Clear_Dynamic_AAJ(pack->Trade);leaf::Install_Planetary_Vector_Table_OA(&pack->Lines,leaf::Planetary_Vector_Kind_OA::Lines);Clear_Dynamic_AAJ(pack->Lines);leaf::Install_Planetary_Vector_Table_OA(&pack->Upgrades,leaf::Planetary_Vector_Kind_OA::Upgrades);Clear_Dynamic_AAJ(pack->Upgrades);leaf::Install_Planetary_Vector_Table_OA(&pack->Built,leaf::Planetary_Vector_Kind_OA::Built);Clear_Dynamic_AAJ(pack->Built);
}
REIMPL_REPLACE(0x1404b5fb0,leaf::Destroy_Planetary_Data_AAJ);
}

namespace {
struct WeaponType_AAJ {std::uint8_t Pad0[0x48];std::uint32_t Kind;std::uint8_t Pad4c;std::uint8_t Depletes;std::uint8_t Pad4e[2];std::uint8_t Special;std::uint8_t Pad51[0x1db];float Range;std::uint8_t Pad230[0x1a6];std::uint8_t Retarget;};
static_assert(offsetof(WeaponType_AAJ,Kind)==0x48);static_assert(offsetof(WeaponType_AAJ,Depletes)==0x4d);static_assert(offsetof(WeaponType_AAJ,Special)==0x50);static_assert(offsetof(WeaponType_AAJ,Range)==0x22c);static_assert(offsetof(WeaponType_AAJ,Retarget)==0x3d6);
struct Weapon_AAJ {std::uint8_t Pad0[0x10];Object_AAJ* Owner;std::uint8_t Pad18[8];WeaponType_AAJ* Type;float Charge;std::uint8_t Pad2c[0x14];Object_AAJ* Target;Weapon_AAJ* TargetWeapon;Object_AAJ* Opportunity;std::uint32_t Cooldown;std::uint8_t Pad5c[8];std::int32_t LastSearch;std::uint8_t Pad68[4];std::uint8_t Enabled,Firing,Blocked;std::uint8_t Pad6f[0x51];Object_AAJ* SpecialTarget;std::int32_t SpecialPlayer,SpecialFrame;};
static_assert(offsetof(Weapon_AAJ,Owner)==0x10);static_assert(offsetof(Weapon_AAJ,Type)==0x20);static_assert(offsetof(Weapon_AAJ,Charge)==0x28);static_assert(offsetof(Weapon_AAJ,Target)==0x40);static_assert(offsetof(Weapon_AAJ,TargetWeapon)==0x48);static_assert(offsetof(Weapon_AAJ,Opportunity)==0x50);static_assert(offsetof(Weapon_AAJ,Cooldown)==0x58);static_assert(offsetof(Weapon_AAJ,LastSearch)==0x64);static_assert(offsetof(Weapon_AAJ,Enabled)==0x6c);static_assert(offsetof(Weapon_AAJ,Firing)==0x6d);static_assert(offsetof(Weapon_AAJ,Blocked)==0x6e);static_assert(offsetof(Weapon_AAJ,SpecialTarget)==0xc0);static_assert(offsetof(Weapon_AAJ,SpecialPlayer)==0xc8);static_assert(offsetof(Weapon_AAJ,SpecialFrame)==0xcc);
struct WeaponObject_AAJ {std::uint8_t Pad0[0xf0];void* TargetData;std::uint8_t Padf8[8];void* Suppression;std::uint8_t Pad108[8];void* Children;};static_assert(offsetof(WeaponObject_AAJ,TargetData)==0xf0);static_assert(offsetof(WeaponObject_AAJ,Suppression)==0x100);static_assert(offsetof(WeaponObject_AAJ,Children)==0x110);
struct TargetData_AAJ {std::uint8_t Pad0[0x148];void* Target;};static_assert(offsetof(TargetData_AAJ,Target)==0x148);
struct Suppression_AAJ {std::uint8_t Pad0[0x2a4];std::uint8_t Enabled;};static_assert(offsetof(Suppression_AAJ,Enabled)==0x2a4);
struct WeaponObjectType_AAJ {std::uint8_t Pad0[0x8a];std::uint8_t MovingFire;std::uint8_t Pad8b[0x13];std::uint8_t NoSelfTarget;};static_assert(offsetof(WeaponObjectType_AAJ,MovingFire)==0x8a);static_assert(offsetof(WeaponObjectType_AAJ,NoSelfTarget)==0x9e);
struct Tick_AAJ {std::uint8_t Pad0[0x10];std::int32_t Frame;};static_assert(offsetof(Tick_AAJ,Frame)==0x10);
struct WeaponMode_AAJ {std::uint8_t Pad0[0x20];Tick_AAJ* Clock;};static_assert(offsetof(WeaponMode_AAJ,Clock)==0x20);
struct WeaponFaction_AAJ {std::uint8_t Pad0[0x108];std::uint8_t Disabled;};static_assert(offsetof(WeaponFaction_AAJ,Disabled)==0x108);
struct OpportunitySignal_AAJ {void* Vtable;void* Target;void* Weapon;};static_assert(sizeof(OpportunitySignal_AAJ)==0x18);
void Clear_Weapon_Target_AAJ(void* weapon,void* slot){leaf::Clear_Weapon_Reference_AK(weapon,static_cast<void**>(slot));}
bool Weapon_Autotarget_AAJ(void* weapon){return leaf_fa::Weapon_Autotarget_Allowed(weapon);}
void* Weapon_Signal_Receiver_AAJ(Object_AAJ* object,bool& valid){void* source=object;if(object->Link){void* children=static_cast<WeaponObject_AAJ*>(static_cast<void*>(object->Link))->Children;if(children){if(leaf::Get_First_Node_Link(children)!=object){valid=false;return nullptr;}source=object->Link;}}struct SignalOwner {std::uint8_t Pad0[0x38];std::uint8_t Signal[8];};static_assert(offsetof(SignalOwner,Signal)==0x38);return source?&static_cast<SignalOwner*>(source)->Signal:nullptr;}
}
namespace leaf {
void Update_Weapon_AAJ(void* self,std::uint32_t elapsed){
 auto* weapon=static_cast<Weapon_AAJ*>(self);auto* type=weapon->Type;if(!type||type->Kind-5u>5)return;
 if(engine::application::space_trace::hardpoints){
  using engine::application::space_trace::Id;
  auto* clock=*engine::modes::Manager_Field<Tick_AAJ*,0x38>();
  const auto read=[self](int offset){int value;std::memcpy(&value,static_cast<const char*>(self)+offset,sizeof value);return value;};
  std::fprintf(stderr,"Fork ion hardpoint: frame=%d actor=%u slot=%d elapsed=%u target=%u opportunity=%u delay=%u burst=%d search=%d firing=%u blocked=%u bones=%d,%d\n",
    clock?clock->Frame:-1,Id(weapon->Owner),read(0x18),elapsed,Id(weapon->Target),Id(weapon->Opportunity),
    weapon->Cooldown,read(0x5c),weapon->LastSearch,unsigned(weapon->Firing),unsigned(weapon->Blocked),read(0x38),read(0x3c));
 }
 if(weapon->Target&&weapon->TargetWeapon&&weapon->TargetWeapon->Owner!=weapon->Target)weapon->TargetWeapon=nullptr;
 if(!weapons::Update_Enabled_Flag()||!weapon->Enabled||(type->Depletes==1&&0.0f>=weapon->Charge)||weapon->Blocked==1||(weapon->Owner->Flags[0]&0x10))return;
 if(leaf_fa::Linked_Count_Is_Zero_Or_Missing_Entry(weapon->Owner)==1||GameObjectClass_Is_Locomotor_State24_OI(weapon->Owner)==1||GameObjectClass_Is_Locomotor_State26_OI(weapon->Owner)==1)return;
 if(weapon->Cooldown){if(elapsed>weapon->Cooldown)weapon->Cooldown=0;else{weapon->Cooldown-=elapsed;if(weapon->Cooldown)return;}}
 if(weapon->Type->Special==1){if(!weapon->SpecialTarget)return;if(!Hardpoint_State_Allows_Firing_WF(self,weapon->SpecialTarget)){void* mode=*engine::modes::Manager_Field<void*,0x38>();std::int32_t frame=mode?static_cast<Tick_AAJ*>(mode)->Frame:0;if(frame<=static_cast<std::int32_t>(static_cast<std::uint32_t>(weapon->SpecialFrame)+300u))return;
  if(weapon->SpecialPlayer==Current_Pointer_Field_4C(::players::Primary_Field<void>()))Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);
  Clear_Weapon_Target_AAJ(self,&weapon->SpecialTarget);weapon->SpecialPlayer=-1;weapon->SpecialFrame=0;return;}}
 else if(!Hardpoint_State_Allows_Firing_WF(self,weapon->Target))return;
 auto* movement=static_cast<Locomotion_AAJ*>(weapon->Owner->Movement);if(movement&&!static_cast<WeaponObjectType_AAJ*>(static_cast<void*>(weapon->Owner->Type))->MovingFire&&movement->State==28)return;
 if(weapon->Target&&weapon->TargetWeapon&&(weapon->TargetWeapon->Owner!=weapon->Target||(weapon->TargetWeapon->Type&&weapon->TargetWeapon->Type->Depletes==1&&0.0f>=weapon->TargetWeapon->Charge)))weapon->TargetWeapon=nullptr;
 if(!weapon->Type->Special&&!weapon->Target&&!Weapon_Autotarget_AAJ(self))return;
 bool fired=false;
 if(weapon->Target){if(!Weapon_Autotarget_AAJ(self)){void* behavior=Query_AAJ(weapon->Owner,9);void* orders=nullptr;
   if(Mode_AAJ()==2&&weapon->Owner->Link&&weapon->Owner->Link->LinkMarker!=0xff)orders=static_cast<Movement_AAJ*>(weapon->Owner->Link->Movement)->Orders;
   else if(weapon->Owner->Movement)orders=static_cast<Movement_AAJ*>(weapon->Owner->Movement)->Orders;
   // signature from call site 0x1403876d8: rcx behavior only; al tested, slot 33.
   if(behavior&&!Slot_AAJ<bool(*)(void*)>(behavior,33)(behavior)){if(!orders||Find_Queued_Target_CF(orders,nullptr,-1)!=weapon->Target)return;}
  }
  auto* data=static_cast<TargetData_AAJ*>(static_cast<WeaponObject_AAJ*>(static_cast<void*>(weapon->Owner))->TargetData);if(data&&weapon->Target==data->Target&&static_cast<WeaponObjectType_AAJ*>(static_cast<void*>(weapon->Target->Type))->NoSelfTarget)return;
  if(!weapon->TargetWeapon||weapon->Target==weapon->TargetWeapon->Owner)fired=Fire_Weapon_At_Object_AAF(self,weapon->Target,weapon->TargetWeapon);
 }
 if(weapon->Type->Special==1&&weapon->SpecialTarget){fired=Fire_Weapon_At_Object_AAF(self,weapon->SpecialTarget,nullptr);if(fired)Clear_Weapon_Target_AAJ(self,&weapon->SpecialTarget);}
 if(fired){if(!weapon->Firing){weapon->Firing=1;bool valid=true;void* source=Weapon_Signal_Receiver_AAJ(weapon->Owner,valid);if(valid){void* dispatcher=engine::signals::Get_Dispatcher();Dispatch_Optional_Signal_UB(dispatcher,source,0x20,0);}}}else weapon->Firing=0;
 if(weapon->Type->Special==1)return;
 if(weapon->Target){auto* player=weapon->Owner?static_cast<Player_AAJ*>(Player_By_Index_AAJ(weapon->Owner->Player)):nullptr;if((!player||!player->UI||weapon->Type->Range>*engine::config::Game_Constants_Field<float,0x11848>())&&!weapon->Type->Retarget)return;}
 if(!weapon->Target&&!Weapon_Autotarget_AAJ(self))return;if(fired)return;
 bool cleared=false;
 if(weapon->Opportunity){if((!Is_Recently_Moving_Hierarchy_VM(weapon->Owner)||!GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),weapon->Opportunity->Player,weapon->Owner->Position,1))&&Fire_Weapon_At_Object_AAF(self,weapon->Opportunity,nullptr))return;Clear_Weapon_Target_AAJ(self,&weapon->Opportunity);cleared=true;}
 auto* object=weapon->Owner;auto frame=static_cast<WeaponMode_AAJ*>(object->Mode)->Clock->Frame;
 if((!weapon->Opportunity&&cleared)||static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-static_cast<std::uint32_t>(weapon->LastSearch))>static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*0.5f)){
  weapon->LastSearch=frame;auto* suppression=static_cast<Suppression_AAJ*>(static_cast<WeaponObject_AAJ*>(static_cast<void*>(object))->Suppression);
  if(!(object->Flags[1]&0x10)&&(!suppression||!suppression->Enabled)){
   engine::simulation::Work_Profile::Span search_time(engine::simulation::Work_Profile::Searches);
   bool moving=Is_Recently_Moving_Hierarchy_VM(object);auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);void* player=Player_By_Index_AAJ(weapon->Owner->Player);float best=-1.0f;auto own=static_cast<PlayerIndex_AAJ*>(player)->Index;auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1);void* chosen=nullptr;
   for(std::int32_t n=0;n<count;++n){bool advance=true;if(index!=own){void* other=Player_By_Index_AAJ(index);if(!other||(moving&&GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),static_cast<PlayerIndex_AAJ*>(other)->Index,weapon->Owner->Position,1)))advance=false;
     else{auto* faction=static_cast<WeaponFaction_AAJ*>(static_cast<PlayerFaction_AAJ*>(other)->Faction);if((!faction||!faction->Disabled)&&collision::Owners_Related(player,other)==1){void* target=Choose_Nearby_Target_WI(self,other,&best);if(target){chosen=target;if(best==1.0f)break;}}}}
    if(advance){++index;if(index>=count)index=0;}
   }
   if(chosen){if(weapon->Opportunity)Clear_Weapon_Target_AAJ(self,&weapon->Opportunity);Set_Slot_Notify_On_Change_Entry(self,chosen,reinterpret_cast<void**>(&weapon->Opportunity));}
  }
 }
 if(weapon->Opportunity){if(!Fire_Weapon_At_Object_AAF(self,weapon->Opportunity,nullptr))Clear_Weapon_Target_AAJ(self,&weapon->Opportunity);else{OpportunitySignal_AAJ signal;signal.Vtable=const_cast<void*>(engine::production::Opportunity_Target_Table());signal.Target=weapon->Opportunity;signal.Weapon=self;bool valid=true;void* source=Weapon_Signal_Receiver_AAJ(weapon->Owner,valid);if(!valid)return;void* dispatcher=engine::signals::Get_Dispatcher();Dispatch_Optional_Signal_UB(dispatcher,source,0x21,reinterpret_cast<std::uintptr_t>(&signal));}}
}
REIMPL_REPLACE(0x140387400,leaf::Update_Weapon_AAJ);
}

namespace {
struct UIBar_AAJ {float Begin,End,Width;};static_assert(sizeof(UIBar_AAJ)==12);
struct TransitionUI_AAJ {
 std::uint8_t Pad0[0x5a8];
 UIBar_AAJ Bar0;
 UIBar_AAJ Bar1;
 std::uint8_t Pad5c0[0xa00];
 void* Camera;
 std::uint8_t Padfc8[0x40];
 float ScaleX;
 float ScaleY;
 std::uint8_t Pad1010[0xe4];
 std::uint8_t Transform[0x30];
 std::uint8_t Pad1124[0xf2c];
 void* Holder;
 std::uint8_t HolderFlag;
 std::uint8_t Pad2059[0x59];
 std::uint8_t DetailFlag;
 std::uint8_t Pad20b3[0x1];
 std::uint32_t DetailCount;
 void* Detail;
 std::uint8_t Pad20c0[0x58];
 std::uint8_t Pending;
 std::uint8_t Pad2119[0x3];
 std::int32_t Mode;
 std::uint8_t Pad2120[0xa8];
 void* Clones[10];
 std::uint8_t Pad2218[0x488];
 std::uint32_t Counter;
 std::uint8_t Pad26a4[0x31c];
 std::uint8_t Text0[0x28];
 std::uint8_t Text1[0x28];
 std::uint8_t Pad2a10[0x24];
 std::uint8_t DayClock;
 std::uint8_t Pad2a35[0xb1];
 std::uint8_t DialogFlag;
};
static_assert(offsetof(TransitionUI_AAJ,Bar0)==0x5a8);
static_assert(offsetof(TransitionUI_AAJ,Bar1)==0x5b4);
static_assert(offsetof(TransitionUI_AAJ,Camera)==0xfc0);
static_assert(offsetof(TransitionUI_AAJ,ScaleX)==0x1008);
static_assert(offsetof(TransitionUI_AAJ,ScaleY)==0x100c);
static_assert(offsetof(TransitionUI_AAJ,Transform)==0x10f4);
static_assert(offsetof(TransitionUI_AAJ,Holder)==0x2050);
static_assert(offsetof(TransitionUI_AAJ,HolderFlag)==0x2058);
static_assert(offsetof(TransitionUI_AAJ,DetailFlag)==0x20b2);
static_assert(offsetof(TransitionUI_AAJ,DetailCount)==0x20b4);
static_assert(offsetof(TransitionUI_AAJ,Detail)==0x20b8);
static_assert(offsetof(TransitionUI_AAJ,Pending)==0x2118);
static_assert(offsetof(TransitionUI_AAJ,Mode)==0x211c);
static_assert(offsetof(TransitionUI_AAJ,Clones)==0x21c8);
static_assert(offsetof(TransitionUI_AAJ,Counter)==0x26a0);
static_assert(offsetof(TransitionUI_AAJ,Text0)==0x29c0);
static_assert(offsetof(TransitionUI_AAJ,Text1)==0x29e8);
static_assert(offsetof(TransitionUI_AAJ,DayClock)==0x2a34);
static_assert(offsetof(TransitionUI_AAJ,DialogFlag)==0x2ae6);

void* UI_Control_AAJ(std::int32_t id){return engine::ui::Named_Binding(id);}
void UI_Flag_AAJ(void* object,std::size_t slot,std::uint8_t flag){
 // signature from call sites 0x140306400 through 0x140306c1f: component slots 15/16, rcx receiver and dl flag only (edx is used for zero).
 Slot_AAJ<void(*)(void*,std::uint8_t)>(object,slot)(object,flag);
}
float* UI_Floats_AAJ(void* object,std::uintptr_t address){
 if(address==0x14034c660)return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80,0x2f8>(object));
 if(address==0x14034c990)return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80,0x2e0>(object));
 if(address==0x14034c050)return static_cast<float*>(leaf::Select_Subfield_300_Or_308_Entry(object));
 return reimpl::original<float*(*)(void*)>(address)(object);
}
}
namespace leaf {
void Set_Command_UI_Mode_AAJ(void* self,std::int32_t mode){
 auto* ui=static_cast<TransitionUI_AAJ*>(self);void* root=UI_Control_AAJ(0);void* panel=UI_Control_AAJ(0x5a);void* tactical=UI_Control_AAJ(0xe1);void* detail=UI_Control_AAJ(0x210);void* c218=UI_Control_AAJ(0x218);void* c233=UI_Control_AAJ(0x233);void* c239=UI_Control_AAJ(0x239);void* c2ab=UI_Control_AAJ(0x2ab);void* c2ae=UI_Control_AAJ(0x2ae);
 if(!root&&!panel&&!tactical&&!detail&&!c218&&!c233&&!c239){ui->Mode=0;return;}
 if(!ui->Clones[0]){void* source=UI_Control_AAJ(0x4f);for(auto& clone:ui->Clones)clone=Clone_Component_YP(source,0,nullptr,nullptr);}
 ui->Mode=mode;
 if(mode==1){UI_Flag_AAJ(root,16,0);UI_Flag_AAJ(root,15,0);UI_Flag_AAJ(panel,16,0);UI_Flag_AAJ(tactical,16,1);UI_Flag_AAJ(tactical,15,1);UI_Flag_AAJ(c218,15,1);UI_Flag_AAJ(c233,15,1);UI_Flag_AAJ(c2ae,15,1);UI_Flag_AAJ(c239,15,1);UI_Flag_AAJ(c2ab,15,1);
  if(ui->Mode==1){const char* bone=(ui->DayClock ? "day_clock" : "fight_bar_g");void* source=UI_Control_AAJ(ui->DayClock?0x2b2:0);float position[3];leaf::Get_Triple_Via_Object_C8_AK(source,reinterpret_cast<std::uint64_t>(bone),position);position[0]=std::floor(position[0])+0.5f;position[1]=std::floor(position[1])+0.5f;
   for(void* clone:ui->Clones){float* size=UI_Floats_AAJ(clone,0x14034c660);float projected[2];Project_World_Point_BW(ui->Camera,position,&projected[0],&projected[1],nullptr);projected[0]*=ui->ScaleX;projected[1]*=ui->ScaleY;Set_Component_Position_OQ(clone,projected,nullptr,1);position[0]+=size[0];}}
  for(void* clone:ui->Clones)UI_Flag_AAJ(clone,15,0);*engine::tutorial::Field<std::uint8_t>(0x1f5)=0;ui->Counter=0;
 }else if(mode==2||mode==3){bool optional=mode==3;
  if(!optional||root){UI_Flag_AAJ(root,16,1);UI_Flag_AAJ(root,15,1);}if(!optional||panel){UI_Flag_AAJ(panel,16,1);UI_Flag_AAJ(panel,15,1);}if(!optional||tactical){UI_Flag_AAJ(tactical,16,0);UI_Flag_AAJ(tactical,15,0);}
  if(!optional||c218)UI_Flag_AAJ(c218,15,1);if(!optional||c233)UI_Flag_AAJ(c233,15,1);if(!optional||c2ae)UI_Flag_AAJ(c2ae,15,1);if(!optional||c239)UI_Flag_AAJ(c239,15,1);
  if(mode==2)UI_Flag_AAJ(c2ab,15,1);
  if(mode==3){if(!ui->Holder)ui->Holder=UI_Control_AAJ(0x108);if(ui->Holder)UI_Flag_AAJ(ui->Holder,15,1);ui->HolderFlag=0;if(c2ab)UI_Flag_AAJ(c2ab,15,1);}
  for(std::int32_t id=0xe5;id<=0xe8;++id){void* control=UI_Control_AAJ(id);if(!optional||control){
   auto fn=Slot_AAJ<void(*)(void*,void*,std::uint32_t)>(control,20);void* text=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(control), mode==3?1u:0u)));
   // signature from call sites 0x1403065b9/0x1403066a1: rcx control, rdx text, r8d zero; component slot 20.
   fn(control,text,0);}}
  if(mode==2){if(!ui->Holder)ui->Holder=UI_Control_AAJ(0x108);UI_Flag_AAJ(ui->Holder,15,1);ui->HolderFlag=0;}
  for(void* clone:ui->Clones)UI_Flag_AAJ(clone,15,1);ui->Pending=1;leaf::Reset_Flag_And_Notify_Entry(self);ui->Counter=0;
  auto* count=engine::ui::Input_Disable_Count_Field<std::int32_t>();*count=static_cast<std::int32_t>(static_cast<std::uint32_t>(*count)-1u);if(*count<0)*count=0;
 }else{if(root){UI_Flag_AAJ(root,16,1);UI_Flag_AAJ(root,15,1);}if(panel){UI_Flag_AAJ(panel,16,0);UI_Flag_AAJ(panel,15,1);}if(tactical){UI_Flag_AAJ(tactical,16,1);UI_Flag_AAJ(tactical,15,1);}if(c218)UI_Flag_AAJ(c218,15,1);if(c233)UI_Flag_AAJ(c233,15,1);if(c2ae)UI_Flag_AAJ(c2ae,15,1);if(c2ab)UI_Flag_AAJ(c2ab,15,1);Clear_Detached_UI_References_CV(self);}
 ui->DayClock=0;Reset_UI_Resource_State_TC(self);Clear_Record_UI_VU(self);Clear_Selected_Detail_WA(self);Clear_Detail_UI_VU(self);
 // Only Forces of Corruption defines corruption_shell and hack_shell.
 if(!engine::application::Base_Title()){
  Close_Corruption_Dialog_VV(self);
  Reset_GUI_Component_OP(self);
 }
 ui->DetailFlag=0;ui->DialogFlag=0;
 if(detail){ui->DetailCount=0;ui->Detail=nullptr;void* control=UI_Control_AAJ(0x210);if(control)UI_Flag_AAJ(control,15,1);}
 if(ui->Mode!=0){void* control=UI_Control_AAJ(ui->Mode==1?0:0xe1);float scale[3]={1,1,1};
  // signature from call site 0x14030697a: rcx control, rdx transform, r8 scale; r9 vtable scratch. component slot 25.
  Slot_AAJ<void(*)(void*,void*,const float*)>(control,25)(control,&ui->Transform,scale);}
 void* control=UI_Control_AAJ(ui->Mode==1?(ui->DayClock?0x2c4:0x26e):0x26f);float point[3];
 // signature from call site 0x1403069bb: rcx control, rdx output; r8 vtable scratch. component slot 10 returns pointer.
 float* result=Slot_AAJ<float*(*)(void*,float*)>(control,10)(control,point);float offset=*result;
 auto bar=[offset](void* component,UIBar_AAJ& bounds){if(!component)return;float* extent=UI_Floats_AAJ(component,0x14034c990);float* inset=UI_Floats_AAJ(component,0x14034c660);float origin=*UI_Floats_AAJ(component,0x14034c050);float* other=UI_Floats_AAJ(component,0x14034c990);float begin=((origin+*other/2.0f+offset)-*extent/2.0f)+*inset;bounds.Begin=begin;float end=(begin+*extent)-*inset*2.0f;bounds.End=end;bounds.Width=end-begin;};
 bar(UI_Control_AAJ(0x1e5),ui->Bar0);bar(UI_Control_AAJ(0x1ec),ui->Bar1);
 auto kind=[](){return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());};
 if(static_cast<std::uint32_t>(mode)-2u<=1){bool enabled=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());void* c=UI_Control_AAJ(0x3b);if(c)UI_Flag_AAJ(c,16,static_cast<std::uint8_t>(enabled));c=UI_Control_AAJ(0xe9);if(c)UI_Flag_AAJ(c,16,static_cast<std::uint8_t>(enabled));c=UI_Control_AAJ(0x26d);if(c)UI_Flag_AAJ(c,16,static_cast<std::uint8_t>(enabled&&kind()));c=UI_Control_AAJ(0x26c);if(c)UI_Flag_AAJ(c,16,static_cast<std::uint8_t>(enabled&&kind()));Clear_Detached_UI_References_CV(self);
 }else{void* c=UI_Control_AAJ(0x26a);if(c){auto fn=Slot_AAJ<void(*)(void*,std::uint8_t)>(c,16);auto flag=kind();fn(c,static_cast<std::uint8_t>(flag));}c=UI_Control_AAJ(0x26b);if(c){auto fn=Slot_AAJ<void(*)(void*,std::uint8_t)>(c,16);auto flag=kind();fn(c,static_cast<std::uint8_t>(flag));}}
 for(std::int32_t id=0x27e;id<=0x288;++id)if(void* c=UI_Control_AAJ(id))Set_Pointer_Slot_RX(c,nullptr,1);
 for(std::int32_t id=0x295;id<=0x29f;++id)if(void* c=UI_Control_AAJ(id))Set_Pointer_Slot_RX(c,nullptr,1);
 Rebuild_Objective_Panel_ZG(self,0);Clear_Selected_Detail_WA(self);Clear_Record_UI_VU(self);Clear_Detail_UI_VU(self);Reset_Mode_Button_Color_PG(self);leaf::Clear_Entries_Delete_V_Entry(self);Resize_Text_Deque_TE(&ui->Text0,0);Resize_Text_Deque_TE(&ui->Text1,0);Set_Tactical_Component_Positions_PT(self);Close_Campaign_Modal_AAC(self);
}
REIMPL_REPLACE(0x140306290,leaf::Set_Command_UI_Mode_AAJ);
}

static_assert(offsetof(Object_AAJ,Vtable)==0);
static_assert(offsetof(Command_AAJ,Zero0)==0);static_assert(offsetof(Command_AAJ,Zero8)==8);static_assert(offsetof(Command_AAJ,Zero10)==0x10);static_assert(offsetof(Command_AAJ,Zero14)==0x14);static_assert(offsetof(Command_AAJ,Sentinel18)==0x18);static_assert(offsetof(Command_AAJ,Sentinel1c)==0x1c);static_assert(offsetof(Command_AAJ,Sentinel20)==0x20);static_assert(offsetof(Command_AAJ,Kind)==0x24);static_assert(offsetof(Command_AAJ,Zero38)==0x38);static_assert(offsetof(Command_AAJ,Zero40)==0x40);static_assert(offsetof(Command_AAJ,Zero48)==0x48);static_assert(offsetof(Command_AAJ,Sentinel54)==0x54);
static_assert(offsetof(Dynamic_AAJ,Vtable)==0);static_assert(offsetof(StartMode_AAJ,Vtable)==0);static_assert(offsetof(ModifierPair_AAJ,Records)==0);
static_assert(offsetof(ObjectKey_AAJ,Id)==0);static_assert(offsetof(ObjectKey_AAJ,Type)==8);static_assert(offsetof(ObjectKey_AAJ,Value)==0x10);static_assert(offsetof(ObjectKey_AAJ,Index)==0x18);
static_assert(offsetof(Region_AAJ,Left)==0);static_assert(offsetof(Region_AAJ,Top)==4);static_assert(offsetof(Region_AAJ,Right)==8);static_assert(offsetof(Region_AAJ,Bottom)==12);
static_assert(offsetof(LaunchVariant_AAJ,Base)==0);static_assert(offsetof(KeyList_AAJ,Head)==0);static_assert(offsetof(KeyList_AAJ,Count)==8);static_assert(offsetof(Tree_AAJ,Head)==0);static_assert(offsetof(Tree_AAJ,Count)==8);
static_assert(offsetof(OpportunitySignal_AAJ,Vtable)==0);static_assert(offsetof(OpportunitySignal_AAJ,Target)==8);static_assert(offsetof(OpportunitySignal_AAJ,Weapon)==0x10);
static_assert(offsetof(UIBar_AAJ,Begin)==0);static_assert(offsetof(UIBar_AAJ,End)==4);static_assert(offsetof(UIBar_AAJ,Width)==8);
