#include "game/foundation/bitfield_enums.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/statics/static_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_gb/observed_target_position.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/players/control_source_query.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/scene_benchmarks.hpp"
#include "game/leaf/leaf_acp/leaf_api_acp.hpp"
#include "game/localization/database.hpp"
// Leaf AAS: original names unknown; layouts follow the named instructions.
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/behaviors/planet_query.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>

namespace {
// GameObjectClass fields used by these behaviors, confirmed by each access.
struct Object_AAS {
 void* Vtable; std::uint8_t Pad08[0x10]; std::uint8_t Listener[0x20];
 std::uint8_t Generator[0x18]; std::uint32_t Id; std::uint32_t ObjectIndex; std::int32_t Player;
 std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x24]; void* Data;
 std::uint8_t Padb0[8]; void* Containment; std::uint8_t Padc0[0x40]; void* Special;
 std::uint8_t Pad108[0x68]; void* EffectState; std::uint8_t Pad178[0x120]; void* Type;
};
static_assert(offsetof(Object_AAS,Listener)==0x18);
static_assert(offsetof(Object_AAS,Generator)==0x38);
static_assert(offsetof(Object_AAS,Id)==0x50);
static_assert(offsetof(Object_AAS,Player)==0x58);
static_assert(offsetof(Object_AAS,Position)==0x78);
static_assert(offsetof(Object_AAS,Data)==0xa8);
static_assert(offsetof(Object_AAS,Containment)==0xb8);
static_assert(offsetof(Object_AAS,Special)==0x100);
static_assert(offsetof(Object_AAS,EffectState)==0x170);
static_assert(offsetof(Object_AAS,Type)==0x298);
struct Behavior_AAS { std::uint8_t Pad[0x28]; Object_AAS* Owner; };
static_assert(offsetof(Behavior_AAS,Owner)==0x28);
struct System_AAS { std::uint8_t Pad[0x18]; void* Objects; void* Secondary; };
static_assert(offsetof(System_AAS,Objects)==0x18);
static_assert(offsetof(System_AAS,Secondary)==0x20);
System_AAS* System_AAS_Ptr(){return *engine::modes::Manager_Field<System_AAS*,0x38>();}
template<class F> F Slot_AAS(void* p,std::size_t slot){return reinterpret_cast<F>((*static_cast<void***>(p))[slot]);}
void* Query_AAS(void* p,std::uint32_t kind){return Slot_AAS<void*(*)(void*,std::uint32_t)>(p,2)(p,kind);}
std::int32_t Count_AAS(void* p){return collision::Interface_Member_Count(p);}
Object_AAS* Member_AAS(void* p,std::int32_t index){return static_cast<Object_AAS*>(collision::Interface_Member_At(p,index));}
struct ReplacementState_AAS {std::uint8_t Pad[0x230]; std::uint8_t Replaced;};
static_assert(offsetof(ReplacementState_AAS,Replaced)==0x230);
struct EffectState_AAS {void* Vtable; Object_AAS* Object;};
static_assert(offsetof(EffectState_AAS,Object)==8);
struct CorruptionBehavior_AAS {std::uint8_t Pad[0x100];void* Type;std::uint8_t Pad108[0x40];void* Effect;};
static_assert(offsetof(CorruptionBehavior_AAS,Type)==0x100);
static_assert(offsetof(CorruptionBehavior_AAS,Effect)==0x148);
}
namespace leaf {
// The tail forward leaves rdx unchanged: it is the removal source.
std::int32_t Remove_Contained_From_Object_AAS(void*,void* object){
 return Remove_All_Contained_AAJ(static_cast<Object_AAS*>(object)->Containment,object);
}
REIMPL_REPLACE(0x1403f7430,leaf::Remove_Contained_From_Object_AAS);
// Folded callback at 0x140876310; the target's only inputs are rcx/edx.
void Reset_Command_UI_Mode_AAS(){Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);}
REIMPL_REPLACE(0x1404b25f0,leaf::Reset_Command_UI_Mode_AAS);
void Replace_Object_Once_AAS(void* self,void* incoming){
 auto* object=static_cast<Object_AAS*>(incoming);
 auto* state=static_cast<ReplacementState_AAS*>(object->Special);
 if(state&&state->Replaced!=1){state->Replaced=Replace_Object_Type_AAJ(self,incoming);Destroy_Object_ZI(incoming,1);}
}
REIMPL_REPLACE(0x14070ec20,leaf::Replace_Object_Once_AAS);
bool Apply_Projectile_Effect_AAS(void* self,void* source,void* target){
 // signature from call site 0x140706bcb: rcx, rdx, r8 are untouched entry parameters; AL tested.
 if(!Slot_AAS<bool(*)(void*,void*,void*)>(self,5)(self,source,target)||!static_cast<Object_AAS*>(source)->Special)return false;
 if(!Can_Target_With_Projectile_AAK(self,source,target))return false;
 float position[3];std::memcpy(position,static_cast<Object_AAS*>(target)->Position,12);
 if(!Probe_Projectile_Position_AAD(source,position,nullptr))return false;
 if(void* effect=Find_Named_Ability_Object_CY(self,source))End_Ability_Effect_ZV(self,source,effect);
 Update_Effect_Duration_QS(self,source,target);return true;
}
REIMPL_REPLACE(0x140706bb0,leaf::Apply_Projectile_Effect_AAS);
std::uint8_t Queue_Ground_Target_For_Team_AAS(void* self,void* target,void* context){
 const bool result=Queue_Ground_Target_AAJ(self,target,context);
 // signature from call site 0x140630171: rcx owner, edx 0x16; r9 is vtable scratch.
 void* team=Query_AAS(static_cast<Behavior_AAS*>(self)->Owner,0x16);
 if(!team)return 0;
 for(std::int32_t i=0;i<Count_AAS(team);++i){
  void* member=Member_AAS(team,i);if(!member)continue;
  // signature from call site 0x1406301aa: rcx member, edx 1; r8 is vtable scratch.
  void* behavior=Query_AAS(member,1);if(!behavior)continue;
  // signature from call sites 0x1406301bc / 0x1406301d2: rcx; then rcx,rdx,r8.
  if(Slot_AAS<bool(*)(void*)>(behavior,68)(behavior))Slot_AAS<void(*)(void*,void*,void*)>(behavior,76)(behavior,target,context);
 }
 return static_cast<std::uint8_t>(result);
}
REIMPL_REPLACE(0x140630140,leaf::Queue_Ground_Target_For_Team_AAS);
bool Spawn_Corruption_Effect_AAS(void* self,void* source,void* target){
 if(!source||!target||!Check_Target_With_Script_Override(self,source,target,nullptr)||Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr))return false;
 float position[3];std::memcpy(position,static_cast<Object_AAS*>(target)->Position,12);
 Queue_Object_Removal_ZJ(System_AAS_Ptr()->Objects,target);
 Set_Interface_46_Value(static_cast<GameObjectClass*>(source),0x4a);Refresh_Object_Then_Forward(source);
 float orientation[3]={0,0,0};auto* behavior=static_cast<CorruptionBehavior_AAS*>(self);
 Create_Object_ZI(System_AAS_Ptr()->Objects,behavior->Type,static_cast<Object_AAS*>(source)->Player,position,orientation,1,0);
 if(behavior->Effect)reimpl::original<bool(*)(void*,void*,void*)>(0x14048e810)(self,source,behavior->Effect);
 Apply_Area_Corruption_AAH(self,source,position);return true;
}
REIMPL_REPLACE(0x14071d370,leaf::Spawn_Corruption_Effect_AAS);
void Clear_Object_Effects_AAS(void* self,void* source,void* target){
 auto* object=static_cast<Object_AAS*>(target);void* state=object->EffectState;
 if(!state||!reimpl::original<bool(*)(void*,void*)>(0x14053e1a0)(state,source))return;
 reimpl::original<void(*)(void*,const void*)>(0x14053e2d0)(state,source);
 // signature from call sites 0x140502d38/57/76/95: rcx object, edx kind;
 // 0x140502d46/65/84/da3: rcx queried behavior; rdx holds only its vtable.
 for(std::uint32_t kind:{9u,10u,11u,32u})if(void* behavior=Query_AAS(target,kind))Slot_AAS<void(*)(void*)>(behavior,23)(behavior);
 auto* current=static_cast<EffectState_AAS*>(object->EffectState);
 if(current&&current->Object){Remove_Object_By_Id_AAG(System_AAS_Ptr()->Objects,current->Object->Id);current->Object=nullptr;}
 void* listener=self?static_cast<Object_AAS*>(self)->Listener:nullptr;
 void* generator=source?static_cast<Object_AAS*>(source)->Generator:nullptr;
 Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,0x28);
}
REIMPL_REPLACE(0x140502ce0,leaf::Clear_Object_Effects_AAS);
} // namespace leaf

#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
namespace {
// DynamicVectorClass<T*>: GetProcessHeap ownership flag in capacity's high bit.
struct Dynamic_AAS {void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Dynamic_AAS,Data)==8);static_assert(offsetof(Dynamic_AAS,Count)==0x10);static_assert(offsetof(Dynamic_AAS,Capacity)==0x14);
void Free_Dynamic_AAS(void* block,std::uint32_t capacity){
 if(!block)return;
 if(capacity&0x80000000u){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,block);}
 else game_stl::Game_Delete(block,0);
}
struct ConfusionBehavior_AAS {std::uint8_t Pad[0x180];float Duration;std::uint8_t Pad184[0x14];void* Effect;};
static_assert(offsetof(ConfusionBehavior_AAS,Duration)==0x180);static_assert(offsetof(ConfusionBehavior_AAS,Effect)==0x198);
struct ConfusionState_AAS {std::uint8_t Pad[0x348];game_stl::Vector<std::uint32_t> Ids;};
static_assert(offsetof(ConfusionState_AAS,Ids)==0x348);
struct CaptureType_AAS {std::uint8_t Pad[0x1f10];float Radius;std::uint8_t Pad1f14[0x14];std::uint64_t Mask;};
static_assert(offsetof(CaptureType_AAS,Radius)==0x1f10);static_assert(offsetof(CaptureType_AAS,Mask)==0x1f28);
struct OrderState_AAS {std::uint8_t Pad[8];void* Previous;std::uint8_t Pad10[0x10];std::uint32_t NextFrame;};
static_assert(offsetof(OrderState_AAS,Previous)==8);static_assert(offsetof(OrderState_AAS,NextFrame)==0x20);
struct OrderObject_AAS {std::uint8_t Pad[0xf0];OrderState_AAS* Orders;std::uint8_t Padf8[8];void* Special;};
static_assert(offsetof(OrderObject_AAS,Orders)==0xf0);static_assert(offsetof(OrderObject_AAS,Special)==0x100);
struct OrderSpecial_AAS {std::uint8_t Pad[0x2a4];std::uint8_t Disabled;};
static_assert(offsetof(OrderSpecial_AAS,Disabled)==0x2a4);
struct Player_AAS {std::uint8_t Pad[0x48];std::int32_t Index;std::int32_t TreeIndex;std::uint8_t Pad50[0x18];void* Faction;};
static_assert(offsetof(Player_AAS,Index)==0x48);static_assert(offsetof(Player_AAS,TreeIndex)==0x4c);static_assert(offsetof(Player_AAS,Faction)==0x68);
struct Faction_AAS {std::uint8_t Pad[0x108];std::uint8_t Excluded;};static_assert(offsetof(Faction_AAS,Excluded)==0x108);
void* Player_At_AAS(std::int32_t index){return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),index);}
struct LinkedObject_AAS {std::uint8_t Pad[0x2b0];void* Link;std::uint8_t Pad2b8[0x90];std::uint8_t Marker;};
static_assert(offsetof(LinkedObject_AAS,Link)==0x2b0);static_assert(offsetof(LinkedObject_AAS,Marker)==0x348);
struct TransferData_AAS {std::uint8_t Pad[0x1d8];leaf_h::IntSpan Timer;Object_AAS* Target;};
static_assert(offsetof(TransferData_AAS,Timer)==0x1d8);static_assert(offsetof(TransferData_AAS,Target)==0x1e0);
}
namespace leaf {
std::uint32_t Confuse_Nearby_Objects_AAS(void* self,void* source,float radius){
 Dynamic_AAS objects;reimpl::use_original_vtable(&objects,0x140800488);objects.Data=nullptr;objects.Count=0;objects.Capacity=0x80000000u;
 const bool gathered=reimpl::original<bool(*)(void*,void*,float,void*)>(0x140717110)(self,source,radius,&objects); // 140716ef0 forwards its incoming xmm2 radius
 bool result=false;
 if(gathered&&static_cast<Object_AAS*>(source)->Special){
  auto* behavior=static_cast<ConfusionBehavior_AAS*>(self);auto* state=static_cast<ConfusionState_AAS*>(static_cast<Object_AAS*>(source)->Special);
  const std::int32_t frames=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*behavior->Duration);
  const std::int32_t count=objects.Count;
  for(std::int32_t i=0;i<count;++i){auto* object=static_cast<Object_AAS*>(objects.Data[i]);if(!object)continue;
   // signature from call site 0x140716fa7: rcx object, edx 0x53, RAX vtable.
   void* confuser=Query_AAS(object,0x53);
   if(!confuser){game_stl::String name;name.Size=7;name.Capacity=15;std::memcpy(name.Buffer,"CONFUSE",7);name.Buffer[7]=0;
    confuser=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);Attach_Behavior_PU(object,confuser,0);}
   if(confuser)Move_And_Lock_Orders_AAG(confuser,frames,behavior->Effect);
   const auto id=object->Id;auto& ids=state->Ids;
   if(ids.Last!=ids.End)*ids.Last++=id;else Insert_Dword_Reallocate_TA(&ids,ids.Last,&id);
  }result=true;
 }
 Free_Dynamic_AAS(objects.Data,objects.Capacity);return static_cast<std::uint32_t>(result);
}
REIMPL_REPLACE(0x140716ef0,leaf::Confuse_Nearby_Objects_AAS);
void Capture_Nearby_Units_AAS(void* self,void* type){
 if(!type||!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),8,-1))return;
 auto* behavior=static_cast<Behavior_AAS*>(self);Object_AAS* owner=behavior->Owner;
 if(!owner||owner->Type!=type)return;
 const float radius=static_cast<CaptureType_AAS*>(type)->Radius;if(0.0f>=radius)return;
 const auto player=owner->Player;
 Dynamic_AAS players;engine::players::Install_Player_Vector(&players,0x1408159c8);players.Capacity=0x80000000u;
 void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();players.Data=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,0x40));players.Count=0;players.Capacity=(players.Capacity&0x80000008u)|8;
 Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),player,&players);
 for(std::int32_t i=0;i<players.Count;++i){float position[3];std::memcpy(position,behavior->Owner->Position,12);
  void* found=Query_Radius_Objects_VY(System_AAS_Ptr()->Objects,-1,static_cast<Player_AAS*>(players.Data[i])->TreeIndex,position,radius,0x7fffffff,0);
  if(!found)continue;
  Dynamic_AAS units;Copy_Pointer_Vector_BS(&units,found);void** data=units.Data;const auto count=units.Count;
  for(std::int32_t j=0;j<count;++j){void* object=data[j];if(object&&Test_Mask_And_Flags(object,static_cast<CaptureType_AAS*>(behavior->Owner->Type)->Mask))Change_Unit_And_Linked_Ownership_AAK(self,object,player,type);}
  Free_Dynamic_AAS(data,units.Capacity);
 }
 engine::players::Install_Player_Vector(&players,0x1408159c8);Free_Dynamic_AAS(players.Data,players.Capacity);
}
REIMPL_REPLACE(0x1404ca020,leaf::Capture_Nearby_Units_AAS);
void* Choose_Order_Target_AAS(void* self,std::uint32_t frame,void** attachment,std::uint8_t* flag,float* rating){
 *attachment=nullptr;*flag=0;auto* behavior=static_cast<Behavior_AAS*>(self);auto* owner=static_cast<OrderObject_AAS*>(static_cast<void*>(behavior->Owner));auto* orders=owner->Orders;
 if(frame<orders->NextFrame||(owner->Special&&static_cast<OrderSpecial_AAS*>(owner->Special)->Disabled))return nullptr;
 const auto interval=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();orders->NextFrame=frame+static_cast<std::uint32_t>(interval);
 orders->NextFrame+=static_cast<std::uint32_t>(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,interval>>1));
 const float range=Compute_Order_Range_TY(self);if(0.0f>=range||!gameobject::Check_Type_Slots(static_cast<GameObjectClass*>(static_cast<void*>(behavior->Owner)),1))return nullptr;
 const auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);
 void* player=Player_At_AAS(behavior->Owner->Player);const auto ownIndex=static_cast<Player_AAS*>(player)->Index;const bool grid=Is_Recently_Moving_Hierarchy_VM(behavior->Owner);
 float best=-1.0f;std::int32_t index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1);void* chosen=nullptr;
 for(std::int32_t visited=0;visited<count;++visited){
  bool advance=true;
  if(index!=ownIndex){auto* other=static_cast<Player_AAS*>(Player_At_AAS(index));
   if(!other||(grid&&GameModeClass_Grid_Point_OJ(System_AAS_Ptr(),other->TreeIndex,behavior->Owner->Position,1)))advance=false;
   else if(!(other->Faction&&static_cast<Faction_AAS*>(other->Faction)->Excluded)&&collision::Owners_Related(player,other)==1){
    void* candidate=Find_Order_Target_AAG(self,other,&best);
    chosen=candidate;if(candidate&&orders->Previous==candidate&&best==1.0f)break;
   }
  }
  if(advance){++index;if(index>=count)index=0;}
 }
 *rating=best;if(chosen)*attachment=Find_Preferred_Attachment_NE(chosen,behavior->Owner);return chosen;
}
REIMPL_REPLACE(0x140568a00,leaf::Choose_Order_Target_AAS);
bool Transfer_Team_Target_AAS(void* self,void* source,void* context){
 auto* behavior=static_cast<Behavior_AAS*>(self);
 if(!gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(static_cast<void*>(behavior->Owner))))return Queue_Ground_Target_AAJ(self,source,context);
 if(!source||static_cast<LinkedObject_AAS*>(source)->Marker==0xff)return false;
 void* link=static_cast<LinkedObject_AAS*>(static_cast<void*>(behavior->Owner))->Link;if(!link||static_cast<LinkedObject_AAS*>(link)->Marker==0xff)return false;
 auto* ownerData=static_cast<TransferData_AAS*>(behavior->Owner->Data);if(!leaf_h::Span_Sum_Within_Global_Limit(&ownerData->Timer))return false;
 // signature from call sites 0x1405cb61c and 0x1405cb6ac: rcx object, edx interface kind.
 void* team=Query_AAS(source,0x16);
 for(std::int32_t i=0;i<Count_AAS(team);++i){auto* object=Member_AAS(team,i);auto* data=static_cast<TransferData_AAS*>(object->Data);
  if(!leaf_h::Span_Sum_Within_Global_Limit(&data->Timer))continue;
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Generator,static_cast<Object_AAS*>(self)->Listener,0x28);
  if(data->Target){void* iface=Query_AAS(object,1);void* listener=iface?static_cast<Object_AAS*>(iface)->Listener:nullptr;void* generator=data->Target?data->Target->Generator:nullptr;
   Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,0x28);}
  ownerData->Target=object;Set_Registry_Value_And_Scaled(&ownerData->Timer,10.0f);data->Target=nullptr;Set_Registry_Value_And_Scaled(&data->Timer,10.0f);break;
 }return false;
}
REIMPL_REPLACE(0x1405cb580,leaf::Transfer_Team_Target_AAS);
} // namespace leaf

namespace {
struct KeyBinding_AAS {std::uint32_t Key;std::uint32_t Modifier;};
static_assert(offsetof(KeyBinding_AAS,Key)==0);static_assert(offsetof(KeyBinding_AAS,Modifier)==4);
}
namespace leaf {
std::uint8_t Format_Key_Binding_AAS(const void* binding,void* output){
 const auto* key=static_cast<const KeyBinding_AAS*>(binding);auto* out=static_cast<game_stl::WString*>(output);
 out->Size=0;const_cast<wchar_t*>(out->c_str())[0]=0;
 game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;text.Buffer[0]=0;
 auto localize=[&](const char* id){auto* value=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),id));
  if(value!=&text)Assign_Wide_Text_TC(&text,value->c_str(),value->Size);};
 if(key->Modifier>=1&&key->Modifier<=3){
  constexpr const char* modifiers[]={"TEXT_KEY_SHIFT_MODIFIER","TEXT_KEY_CTRL_MODIFIER","TEXT_KEY_ALT_MODIFIER"};localize(modifiers[key->Modifier-1]);Append_WString_ST(out,text.c_str(),text.Size);
 }
 const char* name=nullptr;bool suppressed=false;
 // Decoded byte remap at 0x1400aaec8 and RVA switch table at 0x1400aadd8.
 switch(key->Key){
 case 0x8u:name="TEXT_KEY_BACKSPACE";break;
 case 0x9u:name="TEXT_KEY_TAB";break;
 case 0xdu:name="TEXT_KEY_ENTER";break;
 case 0x14u:name="TEXT_KEY_CAPITAL";break;
 case 0x20u:name="TEXT_KEY_SPACE";break;
 case 0x21u:name="TEXT_KEY_PAGE_UP";break;
 case 0x22u:name="TEXT_KEY_PAGE_DOWN";break;
 case 0x23u:name="TEXT_KEY_END";break;
 case 0x24u:name="TEXT_KEY_HOME";break;
 case 0x25u:name="TEXT_KEY_LEFT_ARROW";break;
 case 0x26u:name="TEXT_KEY_UP_ARROW";break;
 case 0x27u:name="TEXT_KEY_RIGHT_ARROW";break;
 case 0x28u:name="TEXT_KEY_DOWN_ARROW";break;
 case 0x2du:name="TEXT_KEY_INSERT";break;
 case 0x2eu:name="TEXT_KEY_DELETE";break;
 case 0x60u:name="TEXT_KEY_NUMPAD_0";break;
 case 0x61u:name="TEXT_KEY_NUMPAD_1";break;
 case 0x62u:name="TEXT_KEY_NUMPAD_2";break;
 case 0x63u:name="TEXT_KEY_NUMPAD_3";break;
 case 0x64u:name="TEXT_KEY_NUMPAD_4";break;
 case 0x65u:name="TEXT_KEY_NUMPAD_5";break;
 case 0x66u:name="TEXT_KEY_NUMPAD_6";break;
 case 0x67u:name="TEXT_KEY_NUMPAD_7";break;
 case 0x68u:name="TEXT_KEY_NUMPAD_8";break;
 case 0x69u:name="TEXT_KEY_NUMPAD_9";break;
 case 0x6au:name="TEXT_KEY_MULTIPLY";break;
 case 0x6bu:name="TEXT_KEY_ADD";break;
 case 0x6cu:name="TEXT_KEY_SEPERATOR";break;
 case 0x6du:name="TEXT_KEY_SUBTRACT";break;
 case 0x6eu:name="TEXT_KEY_DECIMAL";break;
 case 0x6fu:name="TEXT_KEY_DIVIDE";break;
 case 0x70u:name="TEXT_KEY_F1";break;
 case 0x71u:name="TEXT_KEY_F2";break;
 case 0x72u:name="TEXT_KEY_F3";break;
 case 0x73u:name="TEXT_KEY_F4";break;
 case 0x74u:name="TEXT_KEY_F5";break;
 case 0x75u:name="TEXT_KEY_F6";break;
 case 0x76u:name="TEXT_KEY_F7";break;
 case 0x77u:name="TEXT_KEY_F8";break;
 case 0x78u:name="TEXT_KEY_F9";break;
 case 0x79u:name="TEXT_KEY_F10";break;
 case 0x7au:name="TEXT_KEY_F11";break;
 case 0x7bu:name="TEXT_KEY_F12";break;
 case 0x7cu:name="TEXT_KEY_F13";break;
 case 0x7du:name="TEXT_KEY_F14";break;
 case 0x7eu:name="TEXT_KEY_F15";break;
 case 0x7fu:name="TEXT_KEY_F16";break;
 case 0x80u:name="TEXT_KEY_F17";break;
 case 0x81u:name="TEXT_KEY_F18";break;
 case 0x82u:name="TEXT_KEY_F19";break;
 case 0x83u:name="TEXT_KEY_F20";break;
 case 0x84u:name="TEXT_KEY_F21";break;
 case 0x85u:name="TEXT_KEY_F22";break;
 case 0x86u:name="TEXT_KEY_F23";break;
 case 0x87u:name="TEXT_KEY_F24";break;
 case 0x90u:name="TEXT_KEY_NUMLOCK";break;
 case 0x91u:name="TEXT_KEY_SCROLL";break;
 case 0xffffffffu:name="TEXT_KEY_UNDEFINED";break;
 case 0x10:case 0x11:case 0x12:case 0x1b:case 0xa0:case 0xa1:suppressed=true;break;
 default:break;
 }
 bool success=false;
 if(name){localize(name);Append_WString_ST(out,text.c_str(),text.Size);success=true;}
 else if(!suppressed && key->Key>0 && key->Key<256) {
  // Use the current keyboard layout without altering its dead-key state.
  const auto scan=MapVirtualKeyW(key->Key,MAPVK_VK_TO_VSC);
  wchar_t label[64]{};
  const auto length=scan?GetKeyNameTextW(static_cast<LONG>(scan<<16),label,64):0;
  if(length>0){Append_WString_ST(out,label,length);success=true;}
 }
 if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2);
 return static_cast<std::uint8_t>(success);
}
REIMPL_REPLACE(0x1400aa720,leaf::Format_Key_Binding_AAS);
} // namespace leaf

#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
namespace {
struct GarrisonObject_AAS {std::uint8_t Pad[0x2b0];void* Link;std::uint8_t Pad2b8[0xcb];std::uint8_t Marker;std::uint8_t Pad384[0x23];std::uint8_t Enabled;};
static_assert(offsetof(GarrisonObject_AAS,Link)==0x2b0);static_assert(offsetof(GarrisonObject_AAS,Marker)==0x383);static_assert(offsetof(GarrisonObject_AAS,Enabled)==0x3a7);
}
namespace leaf {
void Measure_Fill_Rates_AAS(double* output){
 auto* provider=static_cast<engine::graphics::Renderable_Mesh*>(Create_Fill_Rate_Test_YZ(150));
 engine::graphics::Measure_Fill_Rates_With_Services(output,provider,{alSimpleScene_Render_ACP,Measure_Render_Effect_AAL,Measure_Render_Effect_Precise_AAL});
}
REIMPL_REPLACE(0x140182470,leaf::Measure_Fill_Rates_AAS);
// Callback callers ignore RAX. Each direct branch target is void or ignored.
void Issue_Garrison_Or_Select_AAS(void* input){
 const auto root=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(input),0);
 if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fa2>()){if(static_cast<std::int32_t>(root)>=0)reimpl::original<void(*)(void*,std::int32_t)>(0x1402e5340)(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(root));return;}
 if(!root)return;
 auto* object=reinterpret_cast<GarrisonObject_AAS*>(root);
 if(object->Enabled&&object->Marker!=0xff){
  bool allowed=Is_Selected_Object_At_Valid_Position_WA(object);
  if(allowed&&object->Link){
   // signature from call sites 140346c1a/2d: rcx linked object, edx query kind.
   void* behavior=Query_AAS(object->Link,0x4f);if(!behavior)behavior=Query_AAS(object->Link,0x56);
   if(behavior)allowed=reimpl::original<bool(*)(void*,void*)>(0x140444500)(behavior,object);
  }
  if(allowed){void* event=game_stl::Game_New(0x50);if(event)event=reimpl::original<void*(*)(void*)>(0x140440ad0)(event);Set_Dword_Pair_SA(event,0x3fffff,static_cast<Object_AAS*>(static_cast<void*>(object))->Id);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);}
  else Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
 }else if(reimpl::original<bool(*)()>(0x14020e2d0)())Select_Other_Objects_TU(engine::ui::Command_Bar_At<void,0x140b27f60>(),input);
 else Select_Related_Objects_WT(engine::ui::Command_Bar_At<void,0x140b27f60>(),input);
}
REIMPL_REPLACE(0x140346b90,leaf::Issue_Garrison_Or_Select_AAS);
extern "C" void* Owned_Named_Method_140346b90() noexcept {return reinterpret_cast<void*>(&leaf::Issue_Garrison_Or_Select_AAS);}
}

#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
namespace {
struct RetreatRecord_AAS {std::uint32_t Unused;std::int32_t Players[2];std::uint8_t Padc[0x14];std::uint32_t State;};
static_assert(offsetof(RetreatRecord_AAS,Players)==4);static_assert(offsetof(RetreatRecord_AAS,State)==0x20);
struct RetreatSystem_AAS {std::uint8_t Pad[0x488];RetreatRecord_AAS* Record;std::int32_t Count;std::uint8_t Pad494[0x188];std::uint32_t Mode;};
static_assert(offsetof(RetreatSystem_AAS,Record)==0x488);static_assert(offsetof(RetreatSystem_AAS,Count)==0x490);static_assert(offsetof(RetreatSystem_AAS,Mode)==0x61c);
struct ChildSystem_AAS {std::uint8_t Pad[0x18];RetreatSystem_AAS* System;};static_assert(offsetof(ChildSystem_AAS,System)==0x18);
struct AIPlayer_AAS {std::uint8_t Pad[0x62];std::uint8_t AI;};static_assert(offsetof(AIPlayer_AAS,AI)==0x62);
struct GroundObject_AAS {std::uint8_t Pad[0x337];std::uint8_t Category;};static_assert(offsetof(GroundObject_AAS,Category)==0x337);
struct MovementTarget_AAS {std::uint8_t Data[0x68];};static_assert(sizeof(MovementTarget_AAS)==0x68);
struct MovementGroup_AAS {std::uint8_t Pad[0x10];game_stl::Vector<void*> Members;std::uint8_t Pad28[0xd0];game_stl::Vector<MovementTarget_AAS> Targets;std::uint8_t Pad110[0xc0];std::int32_t State;std::uint8_t Pad1d4[0x48];float Distance;std::uint8_t Pad220[0x10];void* Path;std::int32_t PathFrame;std::uint8_t Pad23c[8];std::uint32_t Deadline;std::uint8_t Pad248[0x40];std::uint32_t Player;};
static_assert(offsetof(MovementGroup_AAS,Members)==0x10);static_assert(offsetof(MovementGroup_AAS,Targets)==0xf8);static_assert(offsetof(MovementGroup_AAS,State)==0x1d0);static_assert(offsetof(MovementGroup_AAS,Distance)==0x21c);static_assert(offsetof(MovementGroup_AAS,Path)==0x230);static_assert(offsetof(MovementGroup_AAS,PathFrame)==0x238);static_assert(offsetof(MovementGroup_AAS,Deadline)==0x244);static_assert(offsetof(MovementGroup_AAS,Player)==0x288);
struct FrameSystem_AAS {std::uint8_t Pad[0x10];std::uint32_t Frame;};static_assert(offsetof(FrameSystem_AAS,Frame)==0x10);
std::uint32_t Frame_AAS(){auto* p=*engine::modes::Manager_Field<FrameSystem_AAS*,0x38>();return p?p->Frame:0;}
}
namespace leaf {
void Process_Surface_Retreat_AAS(void* self,void* source){
 auto* system=static_cast<RetreatSystem_AAS*>(self);
 auto run=[&](){
 if(!source)return;
 // signature from call site 1402aa537: rcx source, edx 3; r8/r9 entry values unused by slot 2 query.
 void* planet=Query_AAS(source,3);if(!planet)return;
 const auto mode=system->Mode;
 auto owner=[&](){return reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b50)(planet,source);};
 if(mode==1||mode==2){
  auto* child=static_cast<ChildSystem_AAS*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
  if(child->System->Count>0){child=static_cast<ChildSystem_AAS*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));child->System->Record->State=0;}
  for(int i=0;i<2;++i){const auto player=system->Record->Players[i];auto* p=static_cast<AIPlayer_AAS*>(Player_At_AAS(player));if(p&&((p->AI!=0)==(mode==1)))Retreat_Surface_Objects_AAD(self,source,player,0);}
 }else if(mode==3){
  auto* list=static_cast<Dynamic_AAS*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(source));
  for(std::int64_t i=static_cast<std::int32_t>(list->Count-1);i>=0;--i){auto* object=static_cast<Object_AAS*>(list->Data[i]);if(!object||static_cast<AIPlayer_AAS*>(Player_At_AAS(object->Player))->AI)continue;
   void* type=GameObject_Get_Effective_Type_OV(object);if(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))>0){void* player=Player_At_AAS(object->Player);const auto cost=Get_Type_Cost_VS(type,nullptr);Player_Add_Credits_NF(player,static_cast<float>(static_cast<std::int32_t>(cost)),1);}
   if(static_cast<GroundObject_AAS*>(static_cast<void*>(object))->Category!=0xff){void* behavior=Query_AAS(object,5);Destroy_Child_Objects_CA(reinterpret_cast<std::uintptr_t>(behavior),object,nullptr);}
   Destroy_Object_ZI(object,1);
  }
 }else return;
 if(owner()==-1)return;
 auto* p=static_cast<AIPlayer_AAS*>(Player_At_AAS(owner()));if(p&&((p->AI!=0)!=(mode==1)))return;
 if(mode!=1){auto* list=static_cast<Dynamic_AAS*>(Get_Embedded_Record_RX(planet,source));for(std::int32_t i=0;i<list->Count;++i){auto* object=static_cast<Object_AAS*>(list->Data[i]);void* type=object->Type;
  if(static_cast<std::int32_t>(Get_Type_Cost_VS(type,source))>0){void* player=Player_At_AAS(static_cast<Object_AAS*>(list->Data[i])->Player);const auto cost=Get_Type_Cost_VS(type,nullptr);Player_Add_Credits_NF(player,static_cast<float>(static_cast<std::int32_t>(cost)),1);}
 }}
 Trim_Contained_Units_To_Level_AAK(static_cast<Object_AAS*>(source)->Containment,0,source,-1);
 };run();system->Mode=0;
}
REIMPL_REPLACE(0x1402aa510,leaf::Process_Surface_Retreat_AAS);
void Update_Group_Movement_AAS(void* self){
 auto* group=static_cast<MovementGroup_AAS*>(self);void* nearest=nullptr;float centroid[4];
 for(std::uint32_t i=0;static_cast<std::int32_t>(i)<static_cast<std::int32_t>(group->Targets.Last-group->Targets.First);++i){if(i==0)nearest=Nearest_Eligible_To_Centroid_PZ(&group->Members,centroid);
  auto* target=static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(group->Targets.Last-group->Targets.First)?group->Targets.First+i:static_cast<MovementTarget_AAS*>(foundation::Movement_Order_Fallback());
  leaf::Update_Last_Observed_Target_Position_GB(target,group->Player,nearest);
 }
 bool finished=false;
 while(!finished){switch(group->State){
 case 0:case 2:if(Prepare_Formation_Path_ZJ(&group->Members,2))group->State=1;else finished=true;break;
 case 1:finished=Update_Formation_Order_AAL(self);break;
 case 3:finished=Advance_Group_Movement_AAK(self);break;
 case 4:finished=Check_Final_Movement_Order_AAG(self);break;
 case 5:finished=Update_Movement_Task_Readiness_OH(self);break;
 case 6:{bool busy=false;for(std::uint32_t i=0;i<static_cast<std::uint32_t>(group->Members.Last-group->Members.First);++i){void* object=group->Members.First[i];if(!object)continue;void* behavior=Query_AAS(object,1);if(!behavior)continue;
  // signature from call sites 140422d50 / 66: rcx behavior (rdx vtable scratch); then edx 0.
  if(Slot_AAS<bool(*)(void*)>(behavior,53)(behavior)||Slot_AAS<bool(*)(void*,std::uint32_t)>(behavior,56)(behavior,0)){busy=true;break;}}
  if(busy||Frame_AAS()<=group->Deadline)finished=true;else{group->Distance=-1.0f;group->State=0;}break;}
 default:break;
 }}
 if(group->Path){if(group->PathFrame>=0&&static_cast<float>(static_cast<std::int32_t>(Frame_AAS()-static_cast<std::uint32_t>(group->PathFrame)))>=(0x1.ep+5f)){
 reinterpret_cast<LocomotorElement*>(group->Path)->~LocomotorElement();game_stl::Game_Delete(group->Path,0x70);group->Path=nullptr;group->PathFrame=-1;
 }else Advance_Path_Distance_CD(group->Path,Minimum_Selected_Speed_PC(&group->Members));}
}
REIMPL_REPLACE(0x140422b70,leaf::Update_Group_Movement_AAS);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include <cmath>
namespace {
struct ModelObject_AAS {std::uint8_t Pad[0x2a0];void* Model;};static_assert(offsetof(ModelObject_AAS,Model)==0x2a0);
struct ModelIndex_AAS {std::uint8_t Pad[0xa8];std::int32_t Index;};static_assert(offsetof(ModelIndex_AAS,Index)==0xa8);
struct CollisionMesh_AAS {std::uint8_t Pad[0xc0];std::uint32_t Id;};static_assert(offsetof(CollisionMesh_AAS,Id)==0xc0);
struct EffectType_AAS {std::uint8_t Pad[0x2200];void* Type;};static_assert(offsetof(EffectType_AAS,Type)==0x2200);
// Result rbp-80..-58, ray rbp-40..+10 at 140502770; preserve padding.
struct RayResult_AAS {std::uint16_t Flags;std::uint8_t Pad2[2];float Fraction;std::uint32_t Unknown;float Normal[3];float Position[3];std::uint8_t Pad24[4];};
static_assert(sizeof(RayResult_AAS)==0x28);static_assert(offsetof(RayResult_AAS,Fraction)==4);static_assert(offsetof(RayResult_AAS,Unknown)==8);static_assert(offsetof(RayResult_AAS,Normal)==0xc);static_assert(offsetof(RayResult_AAS,Position)==0x18);
struct Ray_AAS {RayResult_AAS* Result;std::uint64_t Unknown;std::uint8_t Flag;std::uint8_t Pad11[3];std::uint32_t Id;float Start[3],End[3],Difference[3],Direction[3],LengthSquared,Length;};
static_assert(sizeof(Ray_AAS)==0x50);static_assert(offsetof(Ray_AAS,Unknown)==8);static_assert(offsetof(Ray_AAS,Flag)==0x10);static_assert(offsetof(Ray_AAS,Id)==0x14);static_assert(offsetof(Ray_AAS,Start)==0x18);static_assert(offsetof(Ray_AAS,End)==0x24);static_assert(offsetof(Ray_AAS,Difference)==0x30);static_assert(offsetof(Ray_AAS,Direction)==0x3c);static_assert(offsetof(Ray_AAS,LengthSquared)==0x48);static_assert(offsetof(Ray_AAS,Length)==0x4c);
}
namespace leaf {
bool Update_Surface_Effect_AAS(void* self,void* source,void* target){
 auto* object=static_cast<Object_AAS*>(target);auto* initial=static_cast<EffectState_AAS*>(object->EffectState);if(!initial)return false;
 void* model=static_cast<ModelObject_AAS*>(source)->Model;if(!model)return false;const auto index=static_cast<ModelIndex_AAS*>(model)->Index;if(index==-1)return false;
 void* hierarchy=game::Get_Hierarchy_Model(model);if(!hierarchy)return false;void* mesh=Pair16_Value_At(hierarchy,index);if(!mesh)return false;
 float dimensions[3];Get_Type_Dimensions_YX(object->Type,dimensions,dimensions+1);dimensions[2]=0;
 float a[4],b[4],direction[4];auto position= ::gameobject::Position_With_Type_Offset<float*, float*>;
 const float* pa=position(target,a);const float* pb=position(source,b);for(int i=0;i<3;++i)direction[i]=pb[i]-pa[i];Normalize_Vector3_Fast_BP(direction);
 const float extent=dimensions[0]>dimensions[1]?dimensions[0]:dimensions[1];float scaled[3];for(int i=0;i<3;++i)scaled[i]=direction[i]*extent;
 const float* pc=position(target,a);float start[3];for(int i=0;i<3;++i)start[i]=scaled[i]+pc[i];pc=position(target,a);
 RayResult_AAS result;result.Flags=1;result.Fraction=1.0f;result.Unknown=0;std::memcpy(result.Normal,engine::math::Identity_Affine_Data<2>(),16);result.Position[1]=0;result.Position[2]=0;
 Ray_AAS ray;ray.Result=&result;ray.Unknown=0;ray.Flag=0;ray.Id=static_cast<CollisionMesh_AAS*>(mesh)->Id;
 for(int i=0;i<3;++i){ray.Start[i]=start[i];ray.End[i]=pc[i]-scaled[i];ray.Difference[i]=ray.End[i]-ray.Start[i];}
 ray.LengthSquared=(ray.Difference[1]*ray.Difference[1]+ray.Difference[0]*ray.Difference[0])+ray.Difference[2]*ray.Difference[2];ray.Length=std::sqrt(ray.LengthSquared);const float inverse=1.0f/ray.Length;for(int i=0;i<3;++i)ray.Direction[i]=ray.Difference[i]*inverse;
 // signature from call site 1405029ff: rcx mesh, rdx ray; xmm1/2 stored as ray components (rule 14).
 if(!Slot_AAS<bool(*)(void*,Ray_AAS*)>(mesh,16)(mesh,&ray))return false;
 auto* state=static_cast<EffectState_AAS*>(object->EffectState);
 if(!initial->Object){if(!state)return true;if(state->Object){Remove_Object_By_Id_AAG(System_AAS_Ptr()->Objects,state->Object->Id);state->Object=nullptr;}
  void* type=static_cast<EffectType_AAS*>(object->Type)->Type;if(!type)return true;
  float zero[3]={0,0,0},angles[4];Direction_To_Euler_BV(angles,zero,result.Normal);angles[0]+=0.0f;angles[1]+=90.0f;angles[2]+=0.0f;
  state->Object=static_cast<Object_AAS*>(Create_Object_ZI(System_AAS_Ptr()->Objects,type,static_cast<Behavior_AAS*>(self)->Owner->Player,result.Position,angles,1,0));
 }else if(state&&state->Object){float zero[3]={0,0,0},angles[4];Direction_To_Euler_BV(angles,zero,result.Normal);angles[0]+=0.0f;angles[1]+=90.0f;angles[2]+=0.0f;Set_Object_Position_Pair(state->Object,angles);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(state->Object),result.Position,1);}
 return true;
}
REIMPL_REPLACE(0x140502770,leaf::Update_Surface_Effect_AAS);
}

#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct MarkerUI_AAS {std::uint8_t Pad[0x48];Object_AAS** Objects;std::int32_t Count;std::uint8_t Pad54[0xa0];float DragPoint[2];std::uint8_t Padfc[0x1c];float Point[2];std::uint8_t Pad120;std::uint8_t Dragging;std::uint8_t Pad122[0x776];std::uint8_t Markers[0x40];std::uint8_t Dirty;};
static_assert(offsetof(MarkerUI_AAS,Objects)==0x48);static_assert(offsetof(MarkerUI_AAS,Count)==0x50);static_assert(offsetof(MarkerUI_AAS,DragPoint)==0xf4);static_assert(offsetof(MarkerUI_AAS,Point)==0x118);static_assert(offsetof(MarkerUI_AAS,Dragging)==0x121);static_assert(offsetof(MarkerUI_AAS,Markers)==0x898);static_assert(offsetof(MarkerUI_AAS,Dirty)==0x8d8);
struct MarkerObject_AAS {std::uint8_t Pad[0x2b0];Object_AAS* Link;void* SceneOwner;std::uint8_t Pad2c0[0x73];std::uint8_t SelectCategory,GroundCategory;std::uint8_t Pad335[0x13];std::uint8_t TeamCategory;std::uint8_t Pad349[0x59];std::uint8_t Flags;};
static_assert(offsetof(MarkerObject_AAS,Link)==0x2b0);static_assert(offsetof(MarkerObject_AAS,SceneOwner)==0x2b8);static_assert(offsetof(MarkerObject_AAS,SelectCategory)==0x333);static_assert(offsetof(MarkerObject_AAS,GroundCategory)==0x334);static_assert(offsetof(MarkerObject_AAS,TeamCategory)==0x348);static_assert(offsetof(MarkerObject_AAS,Flags)==0x3a2);
struct SceneOwner_AAS {std::uint8_t Pad[0x20];void* Scene;};static_assert(offsetof(SceneOwner_AAS,Scene)==0x20);
struct Blob_AAS {std::uint8_t Pad[0x94];std::uint8_t Enabled;std::uint8_t Pad95[0x23];float Color[4];std::uint8_t Padc8[0x18];std::int32_t Index;};
static_assert(offsetof(Blob_AAS,Enabled)==0x94);static_assert(offsetof(Blob_AAS,Color)==0xb8);static_assert(offsetof(Blob_AAS,Index)==0xe0);
struct MarkerEntry_AAS {std::uint32_t Id;std::uint8_t Padding[4];void* Blob;};static_assert(offsetof(MarkerEntry_AAS,Blob)==8);static_assert(sizeof(MarkerEntry_AAS)==0x10);
struct PickedObject_AAS {std::uint8_t Pad[0x18];std::uint8_t Value[1];};static_assert(offsetof(PickedObject_AAS,Value)==0x18);
}
namespace leaf {
std::uint32_t Create_Tactical_Markers_AAS(void* self,std::uintptr_t pass_rdx,const float* screen){
 auto* ui=static_cast<MarkerUI_AAS*>(self);ui->Dirty=0;void* system=System_AAS_Ptr();
 // signature from call site 14004066a: rcx system; rdx and r8 are untouched entry arguments.
 const auto mode=Slot_AAS<std::int32_t(*)(void*,std::uintptr_t,const float*)>(system,28)(system,pass_rdx,screen);
 if(mode==1){float point[2];std::memcpy(point,ui->Dragging==1?ui->DragPoint:ui->Point,8);void* picked=Pick_Object_At_Point_SO(self,point,nullptr);
  const auto player=leaf_c::Current_Pointer_Field_4C(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
  void* object=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(System_AAS_Ptr()->Objects),player);
  if(!picked||!object||!Value_List_Contains(object,static_cast<PickedObject_AAS*>(picked)->Value)){
   game_stl::Vector<void*> selected{nullptr,nullptr,nullptr};
   for(std::int32_t i=0;i<ui->Count;++i){auto* current=ui->Objects[i];if(!current)continue;auto* fields=reinterpret_cast<MarkerObject_AAS*>(current);if(fields->GroundCategory==0xff||fields->SelectCategory==0xff)continue;void* behavior=Query_AAS(current,1);if(!behavior)continue;
    // signature from call sites 14004078c/7bb: rcx behavior; rdx vtable scratch.
    if(Slot_AAS<bool(*)(void*)>(behavior,69)(behavior)){current=fields->Link;if(!current)continue;behavior=Query_AAS(current,1);if(!behavior||!Slot_AAS<bool(*)(void*)>(behavior,70)(behavior))continue;}
    bool exists=false;for(auto** it=selected.First;it!=selected.Last;++it)if(*it==current){exists=true;break;}if(exists)continue;
    if(selected.Last!=selected.End)*selected.Last++=current;else {auto word=reinterpret_cast<std::uint64_t>(current);Insert_Qword_Vector_TB(&selected,selected.Last,&word);}
   }
   for(std::uint32_t i=0;i<static_cast<std::uint64_t>(selected.Last-selected.First);++i){auto* current=static_cast<Object_AAS*>(selected.First[i]);if(!current)continue;auto* playerObject=static_cast<Player_AAS*>(Player_At_AAS(current->Player));if(!playerObject||!playerObject->Faction)continue;auto* fields=reinterpret_cast<MarkerObject_AAS*>(current);bool marked=(fields->Flags&0x12)!=0;
    if(fields->TeamCategory!=0xff){void* team=Query_AAS(current,0x16);if(team&&Count_AAS(team)>0)marked=marked||((reinterpret_cast<MarkerObject_AAS*>(Member_AAS(team,0))->Flags&0x12)!=0);}
    const auto index=reimpl::original<std::int32_t(*)(void*,std::uint8_t)>(0x14033e4d0)(playerObject->Faction,static_cast<std::uint8_t>(marked));if(index==-1)continue;
    void* scene=static_cast<SceneOwner_AAS*>(fields->SceneOwner)->Scene;
    // signature from call site 1400408f9: rcx scene; rdx vtable scratch, r8/r9 volatile.
    scene=Slot_AAS<void*(*)(void*)>(scene,32)(scene);if(!scene)continue;void* root=SceneClass_Get_Root_LW(scene);if(!root)continue;
    void* blob=game_stl::Game_New(0x148);if(blob){blob=Construct_Shadow_Blob_TY(blob);if(blob)Slot_AAS<void(*)(void*)>(blob,0)(blob);}
    auto* fieldsBlob=static_cast<Blob_AAS*>(blob);fieldsBlob->Index=index;float color[4];auto* value=engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,255);std::memcpy(fieldsBlob->Color,value,16);
    fieldsBlob->Enabled=1;Set_Byte_2c_Unless_Owner_Thread(blob,0);Append_Child_And_Set_Owner_BS(root,blob);
    MarkerEntry_AAS entry;entry.Id=current->Id;entry.Blob=blob;Slot_AAS<void(*)(void*)>(blob,0)(blob);std::uint8_t inserted[16];Insert_Shadow_Blob_NC(ui->Markers,inserted,&entry);
    if(entry.Blob)Slot_AAS<void(*)(void*)>(entry.Blob,1)(entry.Blob);Slot_AAS<void(*)(void*)>(blob,1)(blob);
   }
   const auto result=Update_Tactical_Markers_AAK(self,screen,1);game_stl::Free_Storage(&selected);return static_cast<std::uint32_t>(result);
  }
 }
 Flush_Resource_References_PB(self);return 0;
}
REIMPL_REPLACE(0x140040640,leaf::Create_Tactical_Markers_AAS);
}

#include "game/behaviors/behavior.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
namespace {
struct DeploymentState_AAS {std::uint8_t Pad[0x50];std::int32_t Phase;std::uint8_t Pad54[4];Object_AAS* Effect;leaf_h::IntSpan Timer;std::uint8_t Pad68[0x55];std::uint8_t Landing;std::uint8_t Padbe[6];float Duration;std::uint8_t Landed,Finished;};
static_assert(offsetof(DeploymentState_AAS,Phase)==0x50);static_assert(offsetof(DeploymentState_AAS,Effect)==0x58);static_assert(offsetof(DeploymentState_AAS,Timer)==0x60);static_assert(offsetof(DeploymentState_AAS,Landing)==0xbd);static_assert(offsetof(DeploymentState_AAS,Duration)==0xc4);static_assert(offsetof(DeploymentState_AAS,Landed)==0xc8);static_assert(offsetof(DeploymentState_AAS,Finished)==0xc9);
struct DeploymentObject_AAS {std::uint8_t Pad[0xc8];DeploymentState_AAS* Deployment;};static_assert(offsetof(DeploymentObject_AAS,Deployment)==0xc8);
struct ModeFlag_AAS {std::uint8_t Pad[0x30];std::uint8_t Instant;};static_assert(offsetof(ModeFlag_AAS,Instant)==0x30);
struct ModifierPlayer_AAS {std::uint8_t Pad[0x2a8];std::uint8_t Modifiers[1];};static_assert(offsetof(ModifierPlayer_AAS,Modifiers)==0x2a8);
void* Deployment_Renderer_AAS(Object_AAS* effect){void* model=reinterpret_cast<ModelObject_AAS*>(effect)->Model;if(!model)return nullptr;void* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(model));if(!render)return nullptr;
 // signature from call sites 140643f29/fa3: rcx renderer, rdx vtable scratch.
 auto* type=Slot_AAS<game::RenderTypeDescriptor*(*)(void*)>(render,4)(render);while(type){if(type==engine::graphics::Emitter_Type<game::RenderTypeDescriptor>())return render;type=type->Parent;}return nullptr;}
void Set_Deployment_Transition_AAS(void* render,float* value){void* control=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xd0>(render));leaf::Set_Particle_Transition_YV(control,0,value,0.0f);}
}
namespace leaf {
std::uint32_t Update_Transport_Deployment_AAS(void* self,void* input,std::int32_t frame){
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(input),frame);
 auto* state=static_cast<DeploymentObject_AAS*>(input)->Deployment;if(!state)return 0x650000;
 if(state->Landing&&!state->Landed)Finish_Landing_Animation_AAB(self,state);
 auto* behavior=static_cast<Behavior_AAS*>(self);float progress=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(behavior->Owner));
 const float frames=static_cast<float>(reimpl::original<std::int32_t(*)(void*)>(0x140395570)(behavior->Owner));if(!(frames>0.0f))return 0x650000;progress/=frames;bool transition=false;
 switch(state->Phase){
 case 1:if(progress>(0x1.f5c29p-1f)){state->Phase=2;
  if(!state->Landing){void* system=System_AAS_Ptr();
   // signature from call site 140643e7d: rcx system, edx owner player; r8 vtable scratch.
   void* player=Slot_AAS<void*(*)(void*,std::int32_t)>(system,68)(system,behavior->Owner->Player);float time=1.0f;
   if(player){void* compare=engine::modifiers::Float_Greater_Table();void* plus=engine::modifiers::Float_Plus_Table();time=Reduce_Float_Modifiers_OV(static_cast<ModifierPlayer_AAS*>(player)->Modifiers,&plus,&compare)+1.0f;}
   Set_Registry_Value_And_Scaled(&state->Timer,time*2.0f);Generate_Rotated_Formation_ZC(self,state);
  }else{Set_Registry_Value_And_Scaled(&state->Timer,state->Duration);if(state->Effect)if(void* render=Deployment_Renderer_AAS(state->Effect)){float value=0;Set_Deployment_Transition_AAS(render,&value);}}
 }else transition=true;break;
 case 2:if(leaf_h::Span_Sum_Within_Global_Limit(&state->Timer)){
  if(!state->Landing){void* mode=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(System_AAS_Ptr()));if(mode){mode=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(System_AAS_Ptr()));if(static_cast<ModeFlag_AAS*>(mode)->Instant){while(state->Phase==2)Spawn_Deployment_Objects_AAL(self);break;}}Spawn_Deployment_Objects_AAL(self);
  }else if(!state->Finished){state->Phase=3;Change_Object_Animation_YF(behavior->Owner,0x2c,0,0,0.0f,(0x1.266666p+0f),0,0,0,0);}
 }break;
 case 3:transition=true;if(progress>0.5f&&state->Effect){Remove_Object_By_Id_AAG(System_AAS_Ptr()->Secondary,state->Effect->Id);state->Effect=nullptr;}
 if(progress>(0x1.f5c29p-1f)){behavior->Owner->ObjectIndex=0x3fffff;Destroy_Object_ZI(behavior->Owner,1);}break;
 case 4:if(Validate_Placement_WO(self,state))Finish_Transport_Landing_ZT(self,state);else reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b30)(behavior->Owner,0.0f,0);break;
 default:break;
 }
 if(state->Effect&&transition)if(void* render=Deployment_Renderer_AAS(state->Effect)){if(0.5f>progress)progress=0.0f;else progress=progress/2.0f+0.5f;Set_Deployment_Transition_AAS(render,&progress);}
 return 0x650000;
}
REIMPL_REPLACE(0x140643c30,leaf::Update_Transport_Deployment_AAS);
}

#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
namespace {
struct CombatSide_AAS {std::int32_t Player;std::uint8_t Pad4[0x2c];void* Representative;std::uint8_t Pad38[8];void* Contrast;std::uint8_t Pad48[0x10];game_stl::Vector<void*> Objects;void* Cheapest;std::uint8_t Tail78[0x40];};
static_assert(sizeof(CombatSide_AAS)==0xb8);static_assert(offsetof(CombatSide_AAS,Representative)==0x30);static_assert(offsetof(CombatSide_AAS,Contrast)==0x40);static_assert(offsetof(CombatSide_AAS,Objects)==0x58);static_assert(offsetof(CombatSide_AAS,Cheapest)==0x70);
struct AutoCombat_AAS {void* Vtable;std::uint8_t Ready,Running;std::uint8_t PadA[2];std::int32_t Player;std::uint8_t Pad10[4];std::int32_t Loser;std::uint8_t Pad18[0x24];std::uint8_t Finished,CheckEmpty;std::uint8_t Pad3e[0x12];std::uint64_t TypeId,TransportId;Object_AAS* Object;std::uint8_t Pad68[0x18];CombatSide_AAS Sides[2];};
static_assert(offsetof(AutoCombat_AAS,Ready)==8);static_assert(offsetof(AutoCombat_AAS,Running)==9);static_assert(offsetof(AutoCombat_AAS,Player)==0xc);static_assert(offsetof(AutoCombat_AAS,Loser)==0x14);static_assert(offsetof(AutoCombat_AAS,Finished)==0x3c);static_assert(offsetof(AutoCombat_AAS,CheckEmpty)==0x3d);static_assert(offsetof(AutoCombat_AAS,TypeId)==0x50);static_assert(offsetof(AutoCombat_AAS,TransportId)==0x58);static_assert(offsetof(AutoCombat_AAS,Object)==0x60);static_assert(offsetof(AutoCombat_AAS,Sides)==0x80);
struct CombatType_AAS {std::uint8_t Pad[0x848];std::uint8_t Name[0x20];};static_assert(offsetof(CombatType_AAS,Name)==0x848);
struct Contrast_AAS {std::uint8_t Pad[0x20];double Value;};static_assert(offsetof(Contrast_AAS,Value)==0x20);
struct TacticalPlayer_AAS {std::uint8_t Pad[0x454];std::uint32_t Value;};static_assert(offsetof(TacticalPlayer_AAS,Value)==0x454);
}
namespace leaf {
std::uint32_t Begin_Auto_Combat_AAS(void* self,std::int32_t player){
 auto* combat=static_cast<AutoCombat_AAS*>(self);if(combat->Running||!combat->Ready)return 0x80670003u;
 combat->Running=1;combat->Player=player;CombatSide_AAS* selected=nullptr;for(auto& side:combat->Sides)if(side.Player==player){selected=&side;break;}if(!selected)return 0x80670005u;
 for(auto& side:combat->Sides)if(side.Player==-1||(reinterpret_cast<std::uintptr_t>(side.Objects.Last)-reinterpret_cast<std::uintptr_t>(side.Objects.First))>>3==0)return 0x80670002u;
 if(combat->Object){void* table=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment);
  // signature from call site 14060cac3: rcx registry, rdx type name, r8 output id.
  Slot_AAS<void(*)(void*,void*,void*)>(table,4)(table,static_cast<CombatType_AAS*>(combat->Object->Type)->Name,&combat->TypeId);}
 game_stl::String name;name.Size=9;name.Capacity=15;std::memcpy(name.Buffer,"Transport\000",10);void* table=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
 // signature from call site 14060cb09: rcx registry, rdx string, r8 output id; xmm0 stored (rule 14).
 Slot_AAS<void(*)(void*,void*,void*)>(table,4)(table,&name,&combat->TransportId);game_stl::Tidy(&name);
 Reset_Tactical_Stats_ZD(statics::Quit_Handler_Singleton());
 for(std::int32_t i=0;i<static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);++i)if(void* p=Player_At_AAS(i))static_cast<TacticalPlayer_AAS*>(p)->Value=0;
 for(std::int32_t i=0;i<2;++i){auto& side=combat->Sides[i];Calculate_Combat_Contrast_AAG(self,&side.Objects,&side.Contrast,side.Player,&side.Cheapest);Select_Combat_Representatives_PQ(self,i);}
 auto& a=combat->Sides[0];auto& b=combat->Sides[1];
 if(!a.Representative&&!b.Representative&&combat->CheckEmpty&&0.0>=static_cast<Contrast_AAS*>(a.Contrast)->Value&&0.0>=static_cast<Contrast_AAS*>(b.Contrast)->Value){
  const auto ac=static_cast<std::uint64_t>(a.Objects.Last-a.Objects.First),bc=static_cast<std::uint64_t>(b.Objects.Last-b.Objects.First);std::size_t loser,winner;
  if(ac>bc){loser=0;winner=1;}else if(ac<bc){loser=1;winner=0;}else{loser=combat->Player==a.Player?1u:0u;winner=1u-loser;}
  combat->Loser=combat->Sides[loser].Player;
  // signature from call site 14060cd5f: rcx combat, edx winner; r8 vtable scratch.
  Slot_AAS<void(*)(void*,std::int32_t)>(self,5)(self,combat->Sides[winner].Player);combat->Finished=1;
 }
 return 0;
}
REIMPL_REPLACE(0x14060c9e0,leaf::Begin_Auto_Combat_AAS);
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
// MovingVsStoppedCollisionClass, RTTI vtable 1408b52e8, slot 4.
struct MovingCollision_AAS {std::uint8_t Pad[0x78];std::int32_t State;std::uint32_t ObjectId;std::uint8_t Pad80[4];std::uint8_t Trimmed;};
static_assert(offsetof(MovingCollision_AAS,State)==0x78);static_assert(offsetof(MovingCollision_AAS,ObjectId)==0x7c);static_assert(offsetof(MovingCollision_AAS,Trimmed)==0x84);
struct CollisionType_AAS {std::uint8_t Pad[0xcf];std::uint8_t Special;std::uint8_t Padd0[0x15cc];std::int32_t Category;};static_assert(offsetof(CollisionType_AAS,Special)==0xcf);static_assert(offsetof(CollisionType_AAS,Category)==0x169c);
struct CollisionObject_AAS {std::uint8_t Pad[0x333];std::uint8_t Moving;std::uint8_t Pad334[0x80];std::uint8_t Flag;};static_assert(offsetof(CollisionObject_AAS,Moving)==0x333);static_assert(offsetof(CollisionObject_AAS,Flag)==0x3b4);
struct CollisionData_AAS {std::uint8_t Pad[0x288];std::uint32_t Count;};static_assert(offsetof(CollisionData_AAS,Count)==0x288);
// Only the subobject's address is used, so avoid embedding its full class.
struct TicketFields_AAS {std::uint8_t Pad[0x18];std::uint8_t Ids[0x38];std::uint32_t Count;std::uint8_t Pad54[8];std::uint8_t Active;};
static_assert(offsetof(TicketFields_AAS,Ids)==0x18);static_assert(offsetof(TicketFields_AAS,Count)==0x50);static_assert(offsetof(TicketFields_AAS,Active)==0x5c);
}
namespace leaf {
std::uintptr_t Decide_Moving_Collision_AAS(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9){
 auto* state=static_cast<MovingCollision_AAS*>(self);
 // Tail-forward 140684fad, slot 3 = 140684cf0; all integer positions preserved, RAX passthrough (rules 5/9).
 if(state->State)return Slot_AAS<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(self,3)(self,pass_rdx,pass_r8,pass_r9);
 if(Advance_Pair_Action_VW(self))return 0;
 auto decide=[&]()->std::int32_t{
 if(state->ObjectId==0x3fffff)return 6;
 auto* first=static_cast<Object_AAS*>(::collision::Find_Object_By_Id(System_AAS_Ptr()->Objects,state->ObjectId));if(!first)return 6;
 auto* second=static_cast<Object_AAS*>(collision::Collision_Select_Peer(self,first));if(!second)return 6;
 if(!Collision_Within_Time_UT(first,second))return 5;
 const auto a=static_cast<CollisionType_AAS*>(first->Type)->Category,b=static_cast<CollisionType_AAS*>(second->Type)->Category;
 const bool special=static_cast<CollisionType_AAS*>(second->Type)->Special!=0;void* secondData=second->Data;if(!first->Data)return 6;
 auto* ticket=static_cast<TicketFields_AAS*>(collision::Collision_Last_Ticket(first->Data));
 if(ticket){if((reinterpret_cast<CollisionObject_AAS*>(second)->Moving!=0xff||special)&&ticket->Active){if(a==5&&b==5)return 2;return Move_Around_Collision_ZT(self)?5:7;}
  const std::uint32_t count=secondData?static_cast<CollisionData_AAS*>(secondData)->Count:0;
  if(ticket->Count>count&&reinterpret_cast<LocomotorSubObject*>(ticket->Ids)->Contains_Word(static_cast<std::int32_t>(second->Id)))return 5;
 }
 void* firstBehavior=Query_AAS(first,1);void* secondBehavior=Query_AAS(second,1);
 // signature from call sites 14068512f/14a: rcx behavior, rdx vtable scratch.
 bool firstMoving=firstBehavior&&Slot_AAS<bool(*)(void*)>(firstBehavior,70)(firstBehavior);
 bool secondMoving=secondBehavior&&Slot_AAS<bool(*)(void*)>(secondBehavior,70)(secondBehavior);
 const float scale=Get_Object_Scale_WI(first->Type,first);const float radius=collision::Collision_Object_Radius(second);bool attached=false;
 if(radius>scale||Is_Below_Global_Threshold_RX(first->Type))attached=Find_Attached_Target_BQ(first,nullptr)==second;else Find_Attached_Target_BQ(first,nullptr);
 if(static_cast<std::uint32_t>(a-5)<=1u){if(b==5&&!firstMoving&&(!secondMoving||attached))return 2;if(a==5&&attached)return 2;}
 // signature from call site 1406851d7: rcx first behavior only.
 const bool firstCanMove=Slot_AAS<bool(*)(void*)>(firstBehavior,54)(firstBehavior);
 const bool related=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(first,second);
 const bool eligible=related&&reimpl::original<bool(*)(void*)>(0x1405c8890)(second);
 bool avoid=false;if(a==9&&(static_cast<std::uint32_t>(b-5)<=1u||firstCanMove)&&!related){avoid=true;if(Move_Around_Collision_ZT(self))return 5;}
 const auto flag=reinterpret_cast<CollisionObject_AAS*>(second)->Flag;bool path=true;
 if(!related&&Endpoint_Overlaps_Unit_TQ(self,first,second)){
  if(Is_Collision_Compatible_UP(self,first,second)){
   float destination[3]={0,0,0};
   // Original 1406852af consumes AL from 1405c6ba0 (forwards 14067b4c0's result).
   path=reimpl::original<bool(*)(void*,void*,float*)>(0x1405c6ba0)(first,second,destination);
   if(Trim_Path_At_Obstruction_ZC(reinterpret_cast<std::uintptr_t>(self),first,second,destination)){state->Trimmed=1;return 5;}
   if(path){if(reimpl::original<bool(*)(void*,void*,void*,std::uint32_t)>(0x140685920)(self,first,second,0))return 1;}
  }else if(reimpl::original<bool(*)(void*,void*,void*,std::uint32_t)>(0x140685920)(self,first,second,0))return 1;
 }else {if(a==5&&b==5)return 2;if(!related&&reimpl::original<bool(*)(void*,void*,void*,std::uint32_t)>(0x140685920)(self,first,second,0))return 1;}
 void* firstPlayer=Player_At_AAS(first->Player);void* secondPlayer=Player_At_AAS(second->Player);
 bool allow=true;if(firstPlayer&&secondPlayer&&collision::Owners_Related(firstPlayer,secondPlayer)&&(!related||!eligible))allow=false;
 else if((a==5&&!firstMoving)||(a==6&&b==5))allow=false;
 const bool pairAllowed=!related||eligible;
 if((allow||special)&&pairAllowed&&!flag&&!avoid&&Move_Around_Collision_ZT(self))return 5;
 if(related)return 4;
 if((a>6||b>6)&&path){if(reimpl::original<bool(*)(void*,void*,void*,std::uint32_t)>(0x140685920)(self,first,second,1))return 1;if(Queue_Path_Avoidance_AAI(self,first,second))return 8;}
 return 7;
 };state->State=decide();return 0;
}
REIMPL_REPLACE(0x140684f90,leaf::Decide_Moving_Collision_AAS);
}

#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/core/debug.hpp"
namespace {
struct SpawnRequest_AAS {SpawnRequest_AAS* Next;SpawnRequest_AAS* Prev;std::uint32_t Frame;std::uint8_t Pad14[4];void* Type;std::int32_t Player;std::uint8_t Pad24[4];};
static_assert(sizeof(SpawnRequest_AAS)==0x28);static_assert(offsetof(SpawnRequest_AAS,Frame)==0x10);static_assert(offsetof(SpawnRequest_AAS,Type)==0x18);static_assert(offsetof(SpawnRequest_AAS,Player)==0x20);
struct SpawnContainer_AAS {std::uint8_t Pad[0x240];SpawnRequest_AAS* Head;std::uint64_t Size;};static_assert(offsetof(SpawnContainer_AAS,Head)==0x240);static_assert(offsetof(SpawnContainer_AAS,Size)==0x248);
struct SpawnTypeEntry_AAS {std::uint64_t Unknown;void* Type;};static_assert(offsetof(SpawnTypeEntry_AAS,Type)==8);
struct SpawnType_AAS {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x840];SpawnTypeEntry_AAS* Primary;std::int32_t PrimaryCount;std::uint8_t Pad964[0x14];SpawnTypeEntry_AAS* Secondary;std::int32_t SecondaryCount;std::uint8_t Pad984[0x8fc];void* Sound;std::uint8_t Pad1288[0xd80];void* Variant;};
static_assert(offsetof(SpawnType_AAS,Name)==0xf8);static_assert(offsetof(SpawnType_AAS,Primary)==0x958);static_assert(offsetof(SpawnType_AAS,PrimaryCount)==0x960);static_assert(offsetof(SpawnType_AAS,Secondary)==0x978);static_assert(offsetof(SpawnType_AAS,SecondaryCount)==0x980);static_assert(offsetof(SpawnType_AAS,Sound)==0x1280);static_assert(offsetof(SpawnType_AAS,Variant)==0x2008);
struct AIControllerPlayer_AAS {std::uint8_t Pad[0x360];void* AI;};static_assert(offsetof(AIControllerPlayer_AAS,AI)==0x360);
struct AIController_AAS {std::uint8_t Pad[0x50];void* Mode;};static_assert(offsetof(AIController_AAS,Mode)==0x50);
struct AIMode_AAS {std::uint8_t Pad[0x38];void* Production;};static_assert(offsetof(AIMode_AAS,Production)==0x38);
void Erase_Spawn_Request_AAS(SpawnContainer_AAS* container,SpawnRequest_AAS* request){request->Prev->Next=request->Next;request->Next->Prev=request->Prev;--container->Size;game_stl::Game_Delete(request,0x28);}
}
namespace leaf {
void Process_Pending_Spawns_AAS(void* self){
 auto* behavior=static_cast<Behavior_AAS*>(self);if(!behavior->Owner||!behavior->Owner->Containment)return;
 auto* container=static_cast<SpawnContainer_AAS*>(behavior->Owner->Containment);const auto frame=Frame_AAS();
 for(auto* request=container->Head->Next;request!=container->Head;){auto* next=request->Next;if(request->Frame>frame){request=next;continue;}
 void* prerequisite=nullptr;
 if(request->Type){auto* type=static_cast<SpawnType_AAS*>(request->Type);if(type->PrimaryCount>0)prerequisite=type->Primary->Type;else if(type->SecondaryCount>0)prerequisite=type->Secondary->Type;}
 void* variant=prerequisite?static_cast<SpawnType_AAS*>(prerequisite)->Variant:nullptr;
 bool erase=false;
 if(variant){auto count=[&](void* type){auto* child=static_cast<ChildSystem_AAS*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* objects=static_cast<Dynamic_AAS*>(Collect_Objects_Of_Type_BQ(child->System,type,nullptr));std::int32_t result=0;const auto n=objects->Count;for(std::int32_t i=0;i<n;++i){auto* object=static_cast<Object_AAS*>(objects->Data[i]);if(object&&object->Player==request->Player)++result;}return result;};
  const auto variants=count(variant),originals=count(prerequisite);
  if(originals>=variants||!behavior->Owner)erase=true;
  else{
   void* planet;
   {
    engine::planets::Scoped_Filter filter(request->Player,variant);
    auto predicate = reimpl::original<bool(*)(void*)>(0x1403ffdf0);
    planet=Find_Closest_Filtered_Object_NT(System_AAS_Ptr()->Objects,behavior->Owner->Position,
        nullptr,3,-1,-1,-1,reinterpret_cast<void*>(predicate),nullptr);
   }
   if(!planet)erase=true;
   else if(request->Type&&request->Player!=-1){void* iface=Query_AAS(planet,6);if(iface){void* spawned=Create_Constructed_Object_AAC(iface,request->Type,planet,request->Player);if(spawned){
    const auto player=leaf_c::Current_Pointer_Field_4C(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
    if(player==request->Player){void* sound=static_cast<SpawnType_AAS*>(request->Type)->Sound;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);Enable_Matching_Render_Record_RH(engine::ui::Command_Bar_At<void,0x140b27f60>(),planet,spawned);}
    void* owner=Player_At_AAS(request->Player);if(owner&& ::players::Control_Source_Present<bool, void*>(owner)){void* mode=Find_Current_Global_Child_ST(static_cast<AIControllerPlayer_AAS*>(owner)->AI,0);void* production=static_cast<AIMode_AAS*>(static_cast<AIController_AAS*>(mode)->Mode)->Production;
     // signature from call site 1403fca62: rcx production, rdx spawned.
     Slot_AAS<void(*)(void*,void*)>(production,19)(production,spawned);}
    erase=true;
   }}}
  }
 }else{
  float zero[3]={0,0,0};auto* found=static_cast<Dynamic_AAS*>(Filter_Objects_KX(System_AAS_Ptr()->Objects,3,request->Player,-1,zero,0.0f,0x7fffffff,-1));Dynamic_AAS planets;Copy_Pointer_Vector_BS(&planets,found);
  if(!planets.Count)erase=true;
  else{Sort_Dynamic_Objects_By_Distance_WE(self,&planets,behavior->Owner);void** objects=planets.Data;const auto count=planets.Count;
   for(std::int32_t i=0;i<count;++i){auto* planet=static_cast<Object_AAS*>(objects[i]);if(!planet)continue;void* spawned=Construct_For_Player_AAJ(self,request->Type,request->Player,planet);
    const char* typeName=static_cast<SpawnType_AAS*>(request->Type)->Name.c_str();const char* planetName=static_cast<SpawnType_AAS*>(planet->Type)->Name.c_str();
    Debug_Printf(spawned?"Spawned %s at %s\n":"Could not spawn %s at %s\n",typeName,planetName);
    if(spawned){erase=true;break;}
   }
  }Free_Dynamic_AAS(planets.Data,planets.Capacity);
 }
 next=request->Next;if(erase)Erase_Spawn_Request_AAS(container,request);request=next;
 }
}
REIMPL_REPLACE(0x1403fc750,leaf::Process_Pending_Spawns_AAS);
}
