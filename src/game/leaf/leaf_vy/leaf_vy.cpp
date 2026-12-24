#include "game/ai/perception_selectors.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/render/window_state.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/production/modifier_entries.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/players/control_source_query.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_aj/index_record.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/lua/cleanup.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/text/text_crawl.hpp"
#include "game/io/story_log.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/platform/steam_identity.hpp"
#include "game/platform/steam_lifecycle.hpp"
#include "game/platform/steam_context.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/foundation/processor_power.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>

namespace {
using game_stl::String;
struct Player_VY { std::uint8_t Pad[0xa0]; std::int32_t Slot; std::uint8_t Tail[0x134]; };
static_assert(offsetof(Player_VY,Slot)==0xa0);
static_assert(sizeof(Player_VY)==0x1d8);
// DynamicVectorClass<InternetPlayerStruct>, RTTI 0x140800000.
struct Player_Vector_VY { void* VTable; Player_VY* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(Player_Vector_VY,Data)==8);
static_assert(offsetof(Player_Vector_VY,Count)==0x10);
static_assert(offsetof(Player_Vector_VY,Flags)==0x14);
struct Graphic_Detail_VY {
 String Name,Default_Name; std::uint32_t Flags; std::uint8_t Pad44[4];
 game_stl::Vector<String> Texts; std::uint64_t Values[8];
 std::int32_t Index; std::uint8_t PadA4[4]; game_stl::Vector<void*> Entries;
};
static_assert(offsetof(Graphic_Detail_VY,Default_Name)==0x20);
static_assert(offsetof(Graphic_Detail_VY,Flags)==0x40);
static_assert(offsetof(Graphic_Detail_VY,Texts)==0x48);
static_assert(offsetof(Graphic_Detail_VY,Values)==0x60);
static_assert(offsetof(Graphic_Detail_VY,Index)==0xa0);
static_assert(offsetof(Graphic_Detail_VY,Entries)==0xa8);
struct Ref_Binding_VY { void* First; std::uint32_t Kind; std::uint8_t Pad[4]; void* Second; };
static_assert(offsetof(Ref_Binding_VY,First)==0);
static_assert(offsetof(Ref_Binding_VY,Kind)==8);
static_assert(offsetof(Ref_Binding_VY,Second)==0x10);
static_assert(sizeof(Ref_Binding_VY)==0x18);
void Ref_Call_VY(void* object,std::size_t slot) {
 // signature from call site: 0x14014e582/599/5bb/5d0/622/630;
 // RCX is the smart-pointer receiver, return ignored. Slots 0 AddRef, 1 Release.
 using Fn=void(*)(void*);
 (*static_cast<Fn**>(object))[slot](object);
}
struct Signal_Target_VY { std::uint8_t Pad[0x38]; std::uint8_t Signals[1]; };
static_assert(offsetof(Signal_Target_VY,Signals)==0x38);
struct Ref_Member_VY { std::uint8_t Pad[0x10]; void* VTable; };
static_assert(offsetof(Ref_Member_VY,VTable)==0x10);
struct Goal_Budget_Holder_VY { std::uint8_t Pad[0x88]; void* Budget; };
static_assert(offsetof(Goal_Budget_Holder_VY,Budget)==0x88);
struct Goal_Plan_VY { std::uint8_t Pad[0xf0]; Goal_Budget_Holder_VY* Current; };
static_assert(offsetof(Goal_Plan_VY,Current)==0xf0);
struct Goal_VY {
 std::uint8_t Pad00[0x40]; std::uint8_t Listener[0x30]; Signal_Target_VY* Target;
 std::uint32_t Kind; std::uint8_t Pad7c[0xc]; void* Type; std::uint8_t Pad90[0x10];
 Goal_Plan_VY* Plan; std::uint8_t PadA8[0x20]; Ref_Member_VY* Reference;
};
static_assert(offsetof(Goal_VY,Listener)==0x40);
static_assert(offsetof(Goal_VY,Target)==0x70);
static_assert(offsetof(Goal_VY,Kind)==0x78);
static_assert(offsetof(Goal_VY,Type)==0x88);
static_assert(offsetof(Goal_VY,Plan)==0xa0);
static_assert(offsetof(Goal_VY,Reference)==0xc8);
struct Region_Entry_VY { std::uint8_t Pad[0x10]; std::uint32_t Mask,Index; std::uint32_t Tail; };
static_assert(offsetof(Region_Entry_VY,Mask)==0x10);
static_assert(offsetof(Region_Entry_VY,Index)==0x14);
static_assert(sizeof(Region_Entry_VY)==0x1c);
struct Region_Table_VY { std::uint8_t Pad[0x10]; Region_Entry_VY* Entries; };
static_assert(offsetof(Region_Table_VY,Entries)==0x10);
struct Region_Owner_VY { std::uint8_t Pad[0x30]; Region_Table_VY** Tables; std::uint8_t Pad38[0x28]; game_stl::Vector<std::int32_t>** Regions; };
static_assert(offsetof(Region_Owner_VY,Tables)==0x30);
static_assert(offsetof(Region_Owner_VY,Regions)==0x60);
}
namespace leaf {
std::int32_t Initialize_Story_Log_VY() {return engine::story_log::Initialize();}
REIMPL_REPLACE(0x14001ab40,leaf::Initialize_Story_Log_VY);
void Send_Wide_Steam_Chat_VY(void* self,const void* text) {
 String converted;
 Construct_Utf8_From_Wide_BV(&converted,static_cast<const game_stl::WString*>(text)->c_str());
 Send_Steam_Chat_UU(self,1,0,&converted);
 if(converted.Capacity>=0x10) game_stl::Deallocate_Bytes(converted.Pointer,converted.Capacity+1);
}
REIMPL_REPLACE(0x14006dfb0,leaf::Send_Wide_Steam_Chat_VY);
void Select_Known_Broadcast_Player_VY(std::int32_t slot) {
 game_stl::WString key;
 // Original intentionally leaves this copied key without a tidy call.
 Copy_Construct_WString(&key,engine::net::Broadcaster_Field<void>(0x38));
 auto* players=static_cast<Player_Vector_VY*>(Get_Players_In_Game_VT(engine::net::Broadcaster_Field<void>(0x0),&key));
 const std::int32_t count=players->Count;
 for(std::int32_t i=0;i<count;++i) if(players->Data[i].Slot==slot) {
  Select_Broadcast_Player_Slot_UR(engine::net::Broadcaster_Field<void>(0x0),slot); return;
 }
}
REIMPL_REPLACE(0x1400ba9e0,leaf::Select_Known_Broadcast_Player_VY);
void* Copy_Internet_Players_VY(void* self,const void* source) {
 auto* dst=static_cast<Player_Vector_VY*>(self); auto* src=static_cast<const Player_Vector_VY*>(source);
 reimpl::use_original_vtable(dst,0x140800000); dst->Data=nullptr; dst->Count=0;
 dst->Flags=src->Flags; // Both inlined bitfield assignments copy capacity and ownership.
 const std::int32_t count=static_cast<std::int32_t>(dst->Flags<<1)>>1;
 if(count!=0) {
  Resize_Internet_Players_UP(dst,static_cast<std::uint32_t>(count),0,1);
  std::int32_t n=src->Count;
  for(std::int32_t i=0;i<n;++i) { Assign_Configuration_TR(dst->Data+i,src->Data+i); n=src->Count; }
  dst->Count=n;
 }
 return dst;
}
REIMPL_REPLACE(0x140332c30,leaf::Copy_Internet_Players_VY);

std::int32_t Append_Ref_Binding_VY(void* self,void* first,std::uint32_t kind,void* second) { return engine::graphics::Append_Shadow_Resource(self,first,kind,second); }
void Set_Goal_Target_VY(void* self,void* target,std::uint32_t kind) {
 auto* goal=static_cast<Goal_VY*>(self);
 if(goal->Reference) {
  // signature from call site 0x14064ac2a: RCX points at +0x10, RDX target
  // and R8D kind are still incoming defined parameters; result ignored.
  using Release=void(*)(void*,void*,std::uint32_t);
  (*reinterpret_cast<Release**>(&goal->Reference->VTable))[1](&goal->Reference->VTable,target,kind);
  goal->Reference=nullptr;
 }
 goal->Kind=kind; goal->Target=static_cast<Signal_Target_VY*>(target);
 for(const std::int32_t signal : {2,4,3}) {
  void* source=goal->Target ? goal->Target->Signals : nullptr;
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),source,goal->Listener,signal);
 }
 const auto cost=Get_Type_Cost_VS(goal->Type,nullptr);
 reimpl::original<void(*)(void*,float)>(0x140693170)(goal->Plan->Current->Budget,static_cast<float>(static_cast<std::int32_t>(cost)));
}
REIMPL_REPLACE(0x14064abf0,leaf::Set_Goal_Target_VY);
bool Same_Connectivity_Region_VY(void* self,void* first,void* second,std::int32_t player,std::int32_t mode) {
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 std::int32_t game_mode;
 if(manager) {
  // signature from call site 0x14050ed12: RCX manager, RDX still incoming first.
  using Fn=std::int32_t(*)(void*,void*);
  game_mode=(*static_cast<Fn**>(manager))[28](manager,first);
 } else game_mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(game_mode!=1) return true;
 reimpl::original<void(*)(void*)>(0x14050fcd0)(self);
 if(player==-1 || mode!=0) return false;
 using Find=std::uint32_t(*)(void*,void*,std::uint32_t);
 const auto a=reimpl::original<Find>(0x14050e6c0)(self,first,0);
 const auto b=reimpl::original<Find>(0x14050e6c0)(self,second,0);
 if(a==0xffffffffu || b==0xffffffffu) return false;
 auto* owner=static_cast<Region_Owner_VY*>(self);
 auto* left=owner->Tables[0]->Entries+a; auto* right=owner->Tables[0]->Entries+b;
 void* singleton=foundation::Get_Movement_Class_Manager();
 const auto mask=leaf::Find_I32_Value_By_Key_JL(singleton,player);
 if((left->Mask&mask)!=left->Mask || (right->Mask&mask)!=right->Mask) return false;
 const auto& regions=owner->Regions[0][player];
 const auto count=static_cast<std::uint64_t>(regions.Last-regions.First);
 return left->Index<count && right->Index<count && regions.First[left->Index]==regions.First[right->Index];
}
REIMPL_REPLACE(0x14050ecd0,leaf::Same_Connectivity_Region_VY);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <intrin.h>
namespace {
struct Manager_VY { void* VTable; std::uint8_t Pad08[8]; std::int32_t Tick; std::uint8_t Pad14[4]; void* Registry; };
static_assert(offsetof(Manager_VY,Tick)==0x10);
static_assert(offsetof(Manager_VY,Registry)==0x18);
struct Value_Object_VY { void* VTable; std::uint8_t Pad08[0x340]; std::uint8_t Has_Aggregate; std::uint8_t Pad349[0x27]; std::uint8_t Has_Wrapper; };
static_assert(offsetof(Value_Object_VY,Has_Aggregate)==0x348);
static_assert(offsetof(Value_Object_VY,Has_Wrapper)==0x370);
struct Aggregate_VY { std::uint8_t Traits; float Load; game_stl::List List; game_stl::Vector<void*> Buckets; std::uint64_t Mask,Max; };
static_assert(offsetof(Aggregate_VY,Traits)==0);
static_assert(offsetof(Aggregate_VY,Load)==4);
static_assert(offsetof(Aggregate_VY,List)==8);
static_assert(offsetof(Aggregate_VY,Buckets)==0x18);
static_assert(offsetof(Aggregate_VY,Mask)==0x30);
static_assert(offsetof(Aggregate_VY,Max)==0x38);
struct Value_Node_VY { Value_Node_VY* Next; Value_Node_VY* Prev; std::uint32_t Id; float Value; };
static_assert(offsetof(Value_Node_VY,Id)==0x10);
static_assert(offsetof(Value_Node_VY,Value)==0x14);
struct Pending_Position_VY { std::uint8_t Pad[0x30]; std::uint32_t Position[3]; std::uint8_t Changed; };
static_assert(offsetof(Pending_Position_VY,Position)==0x30);
static_assert(offsetof(Pending_Position_VY,Changed)==0x3c);
struct Recharge_VY { std::uint8_t Pad[8]; std::uint32_t Start,End; std::uint8_t Pad10[0x18]; std::uint8_t Ready; };
static_assert(offsetof(Recharge_VY,Start)==8);
static_assert(offsetof(Recharge_VY,End)==0xc);
static_assert(offsetof(Recharge_VY,Ready)==0x28);
struct Position_Type_VY { std::uint8_t Pad[0x8b]; std::uint8_t Requires_Visibility; };
static_assert(offsetof(Position_Type_VY,Requires_Visibility)==0x8b);
struct Position_Object_VY {
 void* VTable; std::uint8_t Pad08[0x50]; std::uint32_t Owner; std::uint8_t Pad5c[0x94];
 Pending_Position_VY* Pending; std::uint8_t PadF8[0x60]; Recharge_VY* Recharge;
 std::uint8_t Pad160[0x138]; Position_Type_VY* Type; std::uint8_t Pad2A0[0xd8]; std::uint8_t Has_Ability;
};
static_assert(offsetof(Position_Object_VY,Owner)==0x58);
static_assert(offsetof(Position_Object_VY,Pending)==0xf0);
static_assert(offsetof(Position_Object_VY,Recharge)==0x158);
static_assert(offsetof(Position_Object_VY,Type)==0x298);
static_assert(offsetof(Position_Object_VY,Has_Ability)==0x378);
struct Position_Behavior_VY { std::uint8_t Pad[0x28]; Position_Object_VY* Object; };
static_assert(offsetof(Position_Behavior_VY,Object)==0x28);
struct Component_VY { std::uint8_t Pad[8]; void* Widget; };
static_assert(offsetof(Component_VY,Widget)==8);
struct Dependency_VY { std::uint64_t Unused; void* Type; };
static_assert(sizeof(Dependency_VY)==0x10);
static_assert(offsetof(Dependency_VY,Type)==8);
struct Build_Type_VY {
 std::uint8_t Pad00[0x13]; std::uint8_t Space; std::uint8_t Pad14[8]; std::uint8_t Land;
 std::uint8_t Pad1d[4]; std::uint8_t Disabled; std::uint8_t Pad22[7]; std::uint8_t Locked,Hidden;
 std::uint8_t Pad2B[0x855]; std::int32_t Object_Limit,All_Object_Limit,Dependency_Limit,All_Dependency_Limit;
 std::uint8_t Pad890[0x188]; Dependency_VY* Dependencies; std::int32_t Dependency_Count;
 std::uint8_t PadA24[0x4c]; Build_Type_VY* Parent;
};
static_assert(offsetof(Build_Type_VY,Space)==0x13);
static_assert(offsetof(Build_Type_VY,Land)==0x1c);
static_assert(offsetof(Build_Type_VY,Disabled)==0x21);
static_assert(offsetof(Build_Type_VY,Locked)==0x29);
static_assert(offsetof(Build_Type_VY,Hidden)==0x2a);
static_assert(offsetof(Build_Type_VY,Object_Limit)==0x880);
static_assert(offsetof(Build_Type_VY,All_Object_Limit)==0x884);
static_assert(offsetof(Build_Type_VY,Dependency_Limit)==0x888);
static_assert(offsetof(Build_Type_VY,All_Dependency_Limit)==0x88c);
static_assert(offsetof(Build_Type_VY,Dependencies)==0xa18);
static_assert(offsetof(Build_Type_VY,Dependency_Count)==0xa20);
static_assert(offsetof(Build_Type_VY,Parent)==0xa70);
struct Build_Owner_VY { std::uint8_t Pad[0x4c]; std::uint32_t Id; std::uint8_t Pad50[0x18]; void* Faction; };
static_assert(offsetof(Build_Owner_VY,Id)==0x4c);
static_assert(offsetof(Build_Owner_VY,Faction)==0x68);
struct Object_List_VY { std::uint8_t Pad[8]; void** Data; std::int32_t Count; };
static_assert(offsetof(Object_List_VY,Data)==8);
static_assert(offsetof(Object_List_VY,Count)==0x10);
struct Effect_State_VY { std::uint8_t Pad[0x1b8]; void** Lists; std::uint8_t Pad1C0[0x108]; std::uint8_t Disabled; };
static_assert(offsetof(Effect_State_VY,Lists)==0x1b8);
static_assert(offsetof(Effect_State_VY,Disabled)==0x2c8);
struct Effect_Object_VY { std::uint8_t Pad[0xb8]; Effect_State_VY* State; std::uint8_t PadC0[0x1d8]; void* Type; };
static_assert(offsetof(Effect_Object_VY,State)==0xb8);
static_assert(offsetof(Effect_Object_VY,Type)==0x298);
struct Effect_Owner_VY { std::uint8_t Pad[0x18]; String Name; std::uint8_t Pad38[0x140]; float Value; std::int32_t Key; };
static_assert(offsetof(Effect_Owner_VY,Name)==0x18);
static_assert(offsetof(Effect_Owner_VY,Value)==0x178);
static_assert(offsetof(Effect_Owner_VY,Key)==0x17c);
struct Effect_Player_VY { std::uint8_t Pad[0x28]; game_stl::WString Name; std::int32_t Index; std::uint8_t Pad4c[0x84]; void* Effects; };
static_assert(offsetof(Effect_Player_VY,Name)==0x28);
static_assert(offsetof(Effect_Player_VY,Index)==0x48);
static_assert(offsetof(Effect_Player_VY,Effects)==0xd0);
struct Named_Type_VY { std::uint8_t Pad[0xf8]; String Name; };
static_assert(offsetof(Named_Type_VY,Name)==0xf8);
struct Effect_Node_VY { Effect_Node_VY* Next; Effect_Node_VY* Prev; std::uint64_t Unknown[2]; std::uint8_t Object_Key[0x20]; };
static_assert(offsetof(Effect_Node_VY,Object_Key)==0x20);
static_assert(sizeof(Effect_Node_VY)==0x40);
struct Effect_List_VY { Effect_Node_VY* Head; std::uint64_t Size; };
struct Pointer_Node_VY { Pointer_Node_VY* Next; Pointer_Node_VY* Prev; void* Value; };
static_assert(offsetof(Pointer_Node_VY,Value)==0x10);
static_assert(sizeof(Pointer_Node_VY)==0x18);
struct Pointer_List_VY { Pointer_Node_VY* Head; std::uint64_t Size; };
void Destroy_Pointer_List_VY(Pointer_List_VY* list) {
 list->Head->Prev->Next=nullptr;
 auto* node=list->Head->Next;
 while(node) { auto* next=node->Next; game_stl::Game_Delete(node,0x18); node=next; }
 game_stl::Game_Delete(list->Head,0x18);
}
}
namespace leaf {
void* Highest_Aggregate_Object_VY(void* self) {
 if(!self) return nullptr;
 Aggregate_VY local;
 local.Traits=0; local.List.Size=0;
 auto* head=static_cast<Value_Node_VY*>(game_stl::Game_New(0x18)); head->Next=head; head->Prev=head;
 local.List.Head=reinterpret_cast<game_stl::ListNode*>(head); local.Buckets={nullptr,nullptr,nullptr}; local.Mask=7; local.Max=8;
 local.Load=::engine::constants::Scalar_One;
 Assign_Qword_Storage_KO(&local.Buckets,16,reinterpret_cast<std::uint64_t>(head));
 auto* object=static_cast<Value_Object_VY*>(self); const void* values=nullptr;
 if(object->Has_Wrapper!=0xff) {
  // signature from call site 0x14069bfe8: RCX object and EDX 0x3e; RAX pointer result.
  using Get=void*(*)(void*,std::uint32_t);
  void* wrapper=(*static_cast<Get**>(self))[2](self,0x3e);
  if(wrapper) values=Get_Wrapped_List_SE(wrapper);
 } else if(object->Has_Aggregate!=0xff) { Aggregate_Object_Values_VL(self,&local); values=&local; }
 void* result=nullptr;
 if(values) {
  auto* list=static_cast<const Aggregate_VY*>(values); auto* sentinel=reinterpret_cast<Value_Node_VY*>(list->List.Head);
  auto* best=sentinel->Next;
  if(best!=sentinel) {
   for(auto* n=best->Next;n!=sentinel;n=n->Next) if(n->Value>best->Value) best=n;
   result=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Manager_VY*,0x38>())->Registry,best->Id);
  }
 }
 statics::Destroy_Hash_Map_Trivial<0x18>(reinterpret_cast<std::uint8_t*>(&local)); return result;
}
REIMPL_REPLACE(0x14069bf60,leaf::Highest_Aggregate_Object_VY);
void Set_Pending_Position_VY(void* self,const std::uint32_t* position) {
 auto* behavior=static_cast<Position_Behavior_VY*>(self);
 auto* manager=*engine::modes::Manager_Field<Manager_VY*,0x38>(); if(!manager) return;
 // signature from call site 0x1404ea41a: RCX manager, EDX owner; R8 is vtable scratch.
 using Find=void*(*)(void*,std::uint32_t);
 void* owner=(*reinterpret_cast<Find**>(manager))[68](manager,behavior->Object->Owner);
 if(!owner) return;
 if(behavior->Object->Type->Requires_Visibility==1 && !engine::calculation::Player_Eligibility(owner)) return;
 auto* object=behavior->Object; auto* pending=object->Pending; if(!pending) return;
 auto* recharge=object->Recharge; if(!recharge) return;
 pending->Position[0]=position[0];pending->Position[1]=position[1];pending->Position[2]=position[2];pending->Changed=1;recharge->Ready=0;
 manager=*engine::modes::Manager_Field<Manager_VY*,0x38>(); recharge->Start=manager?static_cast<std::uint32_t>(manager->Tick):0;
 manager=*engine::modes::Manager_Field<Manager_VY*,0x38>(); const std::int32_t tick=manager?manager->Tick:0;
 const float duration=Float_4E8_Per_Count_158(behavior->Object->Type,nullptr)*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 // CVTTSS2SI rax retains the hardware indefinite result for NaN/overflow.
 recharge->End=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(duration)))+static_cast<std::uint32_t>(tick);
 object=behavior->Object;
 if(object->Has_Ability!=0xff) {
  // signature from call site 0x1404ea4f7: RCX object, EDX 0x46, RAX pointer.
  void* ability=(*reinterpret_cast<Find**>(object))[2](object,0x46);
  if(ability) Arm_Modified_Recharge_VV(ability,0x2f);
 }
}
REIMPL_REPLACE(0x1404ea3f0,leaf::Set_Pending_Position_VY);
std::uintptr_t Script_Component_Visibility_VY(void*,void* script,void* params) {
 using namespace luascript;
 auto* table=static_cast<LuaTable*>(params);
 const auto count=table->Value.Last-table->Value.First;
 if(count!=2) { Script_Error_VR(script,"GUI_Component_Visibility -- invalid number of parameters.  Expected 2, got %d.",count); return 0; }
 auto* name=table->Value.First[0];
 // LuaVar slots 4 Get_Type_Info, 0 AddRef, 1 Release; LuaString implementation
 // and signatures are declared in lua_script.hpp (type record 0x140a157d0).
 if(!name || !Is_Kind_Of(name,luascript::type_info::kLuaString)) { Script_Error_VR(script,"GUI_Component_Visibility -- invalid type for parameter 1.  Expected string."); return 0; }
 Add_Ref(name);
 auto* component=static_cast<Component_VY*>(reimpl::original<void*(*)(const char*)>(0x140347b70)(reinterpret_cast<LuaString*>(name)->Value.c_str()));
 if(!component || !component->Widget) Script_Error_VR(script,"GUI_Component_Visibility -- can't find component from name.");
 else {
  auto* value=table->Value.First[1];
  if(!value || !Is_Kind_Of(value,luascript::type_info::kLuaBool)) Script_Error_VR(script,"GUI_Component_Visibility -- invalid type for parameter 2.  Expected bool.");
  else {
   Add_Ref(value);
   // signature from call site 0x1406a8628: RCX component, DL inverted LuaBool.
   using Set=void(*)(void*,std::uint8_t);
   (*static_cast<Set**>(component->Widget))[15](component->Widget,!reinterpret_cast<LuaBool*>(value)->Value);
   Release(value);
  }
 }
 Release(name); return 0;
}
REIMPL_REPLACE(0x1406a84e0,leaf::Script_Component_Visibility_VY);
void* Script_Find_Player_VY(void* self,void* script,void* params) {
 using namespace luascript;
 auto* table=static_cast<LuaTable*>(params); const auto count=table->Value.Last-table->Value.First;
 if(count!=1) { Script_Error_VR(script,"Find_Player -- invalid number of parameters.  Expected 1, got %d.",count);return nullptr; }
 auto* name=table->Value.First[0];
 // LuaVar slots 4 Get_Type_Info, 0 AddRef, 1 Release, as above.
 if(!name || !Is_Kind_Of(name,luascript::type_info::kLuaString)) { Script_Error_VR(script,"Find_Player -- invalid type for parameter 1.  Expected string.");return nullptr; }
 Add_Ref(name);
 return engine::lua::With_Reference(name,[&]()->void* {
  auto* text=&reinterpret_cast<LuaString*>(name)->Value;void* player;
  if(_stricmp(text->c_str(),"local")==0)player=Current_Pointer(::players::Primary_Field<void>());
  else {
   void* faction=reinterpret_cast<void*>(Tree_Find_Value_Or_Zero(engine::factions::Converter_Slot(),text));
   if(!faction){Script_Error_VR(script,"Find_Player -- unknown faction %s.",text->c_str());return nullptr;}
   player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction);
   if(!player)return nullptr;
  }
  auto* variable=static_cast<LuaVar*>(Get_Player_Result_QQ(player,script));
  return Return_Variable(static_cast<LuaUserVar*>(self),variable);
 });
}
REIMPL_REPLACE(0x1406a4820,leaf::Script_Find_Player_VY);
bool Can_Build_Type_VY(void* self,void* input) {
 auto* type=static_cast<Build_Type_VY*>(input); auto* owner=static_cast<Build_Owner_VY*>(self);
 if(!type || type->Disabled==1 || Int32_9F8_Or_9FC_Entry(type)<=0) return false;
 const auto flags=*engine::modes::Manager_Field<std::uint8_t,0xdc>();
 if((type->Space==1 && !(flags&1)) || (type->Land==1 && !(flags&4)) || type->Hidden || type->Locked || !List_Contains_Pointer(type,owner->Faction)) return false;
 for(std::int32_t i=0;i<type->Dependency_Count;++i) {
  void* dependency=type->Dependencies[i].Type;
  if(dependency && Count_Type_Objects_VS(self,dependency,1)<=0) return false;
 }
 for(auto* parent=type->Parent;parent;parent=parent->Parent) {
  auto* list=static_cast<Object_List_VY*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Manager_VY*,0x38>())->Registry,parent,nullptr));
  if(!list) break;
  for(std::int32_t i=0;i<list->Count;++i) if(list->Data[i] && Relate_Flag_Owner_Pair_Entry(list->Data[i],owner->Id,0)==1) return false;
 }
 auto limit=type->Dependency_Limit;if(!limit || (limit>0 && static_cast<std::int32_t>(Count_Type_Dependencies_VL(self,type,0))>=limit)) return false;
 limit=type->All_Dependency_Limit;if(!limit || (limit>0 && static_cast<std::int32_t>(Count_Type_Dependencies_VL(self,type,1))>=limit)) return false;
 limit=type->Object_Limit;if(!limit || (limit>0 && Count_Type_Objects_VS(self,type,0)>=limit)) return false;
 limit=type->All_Object_Limit;return limit!=0 && (limit<1 || Count_Type_Objects_VS(self,type,1)<limit);
}
REIMPL_REPLACE(0x140288b80,leaf::Can_Build_Type_VY);
std::uint32_t Apply_Effect_To_Player_VY(void* self,void* input,void* target) {
 auto* object=static_cast<Effect_Object_VY*>(input); auto* player=static_cast<Effect_Player_VY*>(target);auto* effect=static_cast<Effect_Owner_VY*>(self);
 if(!object || !player || (object->State && object->State->Disabled==1) || !Int32_2F4_Of_Sub_B8_Or_Minus1(object)) return 0;
 Pointer_List_VY list; list.Size=0;list.Head=static_cast<Pointer_Node_VY*>(game_stl::Game_New(0x18));list.Head->Next=list.Head;list.Head->Prev=list.Head;
 std::uint8_t applied=0;
 if(Gather_Allowed_Types_VR(self,&list,object) && list.Head->Next!=list.Head) {
  for(auto* node=list.Head->Next;node!=list.Head;node=node->Next) {
   void* type=node->Value;
   if(!type || static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))<=0) continue;
   void* entry=engine::production::Player_Cost_Modifier_Entry(player,type);if(!entry) continue;
   String name;auto* text=Copy_Stored_Name_CA(object->Type,reinterpret_cast<std::string*>(&name));
   alignas(8) std::uint8_t key[0x20];void* value=Init_Object_Key_From_Name(self,key,object,0);
   applied|=static_cast<std::uint8_t>(Insert_Timed_Modifier_TY(entry,&effect->Value,&effect->Key,value,text->c_str(),-1.0f));
   Clear_Object_Key_Record(key);if(name.Capacity>=0x10) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
   Debug_Printf("%s has APPLIED its %s effect for object type %s to player %S.\012",static_cast<Named_Type_VY*>(object->Type)->Name.c_str(),effect->Name.c_str(),static_cast<Named_Type_VY*>(type)->Name.c_str(),player->Name.c_str());
  }
  if(applied==1) Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
 }
 Destroy_Pointer_List_VY(&list);return applied;
}
REIMPL_REPLACE(0x14070a640,leaf::Apply_Effect_To_Player_VY);
std::uint32_t Apply_Effect_To_Player_Collection_VY(void* self,void* input,void* target) {
 auto* object=static_cast<Effect_Object_VY*>(input);auto* player=static_cast<Effect_Player_VY*>(target);auto* effect=static_cast<Effect_Owner_VY*>(self);
 if(!object || !player || (object->State && object->State->Disabled==1) || !player->Effects) return 0;
 void* collection=player->Effects;
 Pointer_List_VY list;list.Size=0;list.Head=static_cast<Pointer_Node_VY*>(game_stl::Game_New(0x18));list.Head->Next=list.Head;list.Head->Prev=list.Head;
 std::uint8_t applied=0;
 if(Gather_Allowed_Types_VR(self,&list,object)) {
  for(auto* node=list.Head->Next;node!=list.Head;node=node->Next) {
   if(!node->Value) continue;
   void* entry=engine::production::Object_Time_Modifier_Entry(collection,reinterpret_cast<std::uint64_t>(node->Value));if(!entry) continue;
   String name;auto* text=Copy_Stored_Name_CA(object->Type,reinterpret_cast<std::string*>(&name));
   alignas(8) std::uint8_t key[0x20];void* value=Init_Object_Key_From_Name(self,key,object,0);
   applied|=static_cast<std::uint8_t>(Insert_Timed_Modifier_TY(entry,&effect->Value,&effect->Key,value,text->c_str(),-1.0f));
   Clear_Object_Key_Record(key);if(name.Capacity>=0x10) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
  }
  Apply_Named_Object_Effect(self,object,player,0,1);
  if(applied==1) Apply_Effect_To_Two_Objects_CG(self,object,player);
 }
 Destroy_Pointer_List_VY(&list);return applied;
}
REIMPL_REPLACE(0x14070b1a0,leaf::Apply_Effect_To_Player_Collection_VY);
std::uint32_t Remove_Effect_From_Player_VY(void* self,void* input,void* owner,void* target) {
 auto* object=static_cast<Effect_Object_VY*>(target);if(!input || !owner || !object || !object->State) return 0;
 const auto index=static_cast<Effect_Player_VY*>(owner)->Index;
 auto** slot=reinterpret_cast<Effect_List_VY**>(object->State->Lists)+index;
 alignas(8) std::uint8_t key[0x20];void* value=Init_Object_Key_From_Name(self,key,input,0);auto* list=*slot;
 std::int32_t removed=0;
 for(auto* node=list->Head->Next;node!=list->Head;) {
  const bool matches=leaf_h::Record_Key_Equal_Raw(node->Object_Key,value);
  auto* next=node->Next;
  if(matches) {node->Prev->Next=next;node->Next->Prev=node->Prev;--list->Size;Clear_Object_Key_Record(node->Object_Key);game_stl::Game_Delete(node,0x40);++removed;}
  node=next;
 }
 Clear_Object_Key_Record(key);
 auto count=[] {return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);};
 if(removed>0) for(std::int32_t i=0;i<count();++i) {
  void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
  if(player) Notify_Owner_Visibility_VR(target,player);
 }
 Remove_Named_Object_Effect(self,input,target,0);return removed>0?1u:0u;
}
REIMPL_REPLACE(0x14070fb90,leaf::Remove_Effect_From_Player_VY);
}

#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
struct Enum_Conversion_VY { void* VTable; foundation::HashMapLayout<String,std::uint32_t> By_Name; foundation::HashMapLayout<std::uint32_t,String> By_Id; std::uint64_t Tail; };
static_assert(offsetof(Enum_Conversion_VY,By_Name)==8);
static_assert(offsetof(Enum_Conversion_VY,By_Id)==0x48);
static_assert(offsetof(Enum_Conversion_VY,Tail)==0x88);
static_assert(sizeof(Enum_Conversion_VY)==0x90);
// SurfaceFXEventClass per-entry record, 0x108 stride, 18 entries.
struct Surface_Record_VY {
 String Name,Text,Sound,Animation,Texture,Particle;
 std::uint64_t First,Last; String Bone; std::uint64_t Link; std::uint32_t Count;
 float Duration; std::uint8_t Enabled; std::uint8_t Pad101[7];
};
static_assert(offsetof(Surface_Record_VY,Name)==0);
static_assert(offsetof(Surface_Record_VY,Text)==0x20);
static_assert(offsetof(Surface_Record_VY,Sound)==0x40);
static_assert(offsetof(Surface_Record_VY,Animation)==0x60);
static_assert(offsetof(Surface_Record_VY,Texture)==0x80);
static_assert(offsetof(Surface_Record_VY,Particle)==0xa0);
static_assert(offsetof(Surface_Record_VY,First)==0xc0);
static_assert(offsetof(Surface_Record_VY,Last)==0xc8);
static_assert(offsetof(Surface_Record_VY,Bone)==0xd0);
static_assert(offsetof(Surface_Record_VY,Link)==0xf0);
static_assert(offsetof(Surface_Record_VY,Count)==0xf8);
static_assert(offsetof(Surface_Record_VY,Duration)==0xfc);
static_assert(offsetof(Surface_Record_VY,Enabled)==0x100);
static_assert(sizeof(Surface_Record_VY)==0x108);
void Construct_String_Qword_VY(String& text) { text.Pointer=nullptr;text.Size=0;text.Capacity=15; }
String Small_String_VY(const char* text,std::size_t size) {
 String result;std::memcpy(result.Buffer,text,size+1);result.Size=size;result.Capacity=15;return result;
}
struct Node_Collection_VY {
 game_stl::Vector<void*> Items; std::uint32_t A,B,C;std::uint8_t D;std::uint8_t Pad25[3];std::uint32_t E,F;std::uint8_t G,H;
};
static_assert(offsetof(Node_Collection_VY,Items)==0);
static_assert(offsetof(Node_Collection_VY,A)==0x18);
static_assert(offsetof(Node_Collection_VY,B)==0x1c);
static_assert(offsetof(Node_Collection_VY,C)==0x20);
static_assert(offsetof(Node_Collection_VY,D)==0x24);
static_assert(offsetof(Node_Collection_VY,E)==0x28);
static_assert(offsetof(Node_Collection_VY,F)==0x2c);
static_assert(offsetof(Node_Collection_VY,G)==0x30);
static_assert(offsetof(Node_Collection_VY,H)==0x31);
struct Reservation_VY { std::uint32_t Unknown; std::int32_t Index; std::uint8_t Pad[0xb0]; };
static_assert(offsetof(Reservation_VY,Index)==4);
static_assert(sizeof(Reservation_VY)==0xb8);
struct Plan_Link40_VY { std::uint8_t Pad[0x40]; struct Next { std::uint8_t Pad[8]; void* Value; } *Link; };
static_assert(offsetof(Plan_Link40_VY,Link)==0x40);
static_assert(offsetof(Plan_Link40_VY::Next,Value)==8);
struct Plan_Link38_VY { std::uint8_t Pad[0x38]; Plan_Link40_VY* Link; };
struct Plan_Link50_VY { std::uint8_t Pad[0x50]; Plan_Link38_VY* Link; };
struct Plan_Link28_VY { std::uint8_t Pad[0x28]; Plan_Link50_VY* Link; };
struct Plan_Link90_VY { std::uint8_t Pad[0x90]; Plan_Link28_VY* Link; };
static_assert(offsetof(Plan_Link38_VY,Link)==0x38);
static_assert(offsetof(Plan_Link50_VY,Link)==0x50);
static_assert(offsetof(Plan_Link28_VY,Link)==0x28);
static_assert(offsetof(Plan_Link90_VY,Link)==0x90);
struct Reservation_Node_VY { std::uint8_t Pad[0x10]; Signal_Target_VY* Object; };
static_assert(offsetof(Reservation_Node_VY,Object)==0x10);
struct Reservation_Plan_VY {
 std::uint8_t Pad00[0x20]; Plan_Link90_VY* Parent;std::uint8_t Pad28[0x1c];float Budget;
 std::uint8_t Pad48[0x10];game_stl::Vector<void*> Objects;std::uint8_t Pad70[0x60];void** Types;
 std::uint8_t PadD8[0x30];game_stl::Vector<void*> Reserved;std::uint8_t Pad120[0x78];std::int32_t Mode;
};
static_assert(offsetof(Reservation_Plan_VY,Parent)==0x20);
static_assert(offsetof(Reservation_Plan_VY,Budget)==0x44);
static_assert(offsetof(Reservation_Plan_VY,Objects)==0x58);
static_assert(offsetof(Reservation_Plan_VY,Types)==0xd0);
static_assert(offsetof(Reservation_Plan_VY,Reserved)==0x108);
static_assert(offsetof(Reservation_Plan_VY,Mode)==0x198);
void Push_Pointer_VY(game_stl::Vector<void*>& vector,void* value) {
 if(vector.Last==vector.End) { const auto bits=reinterpret_cast<std::uint64_t>(value);leaf::Insert_Qword_Vector_TB(&vector,vector.Last,&bits); }
 else *vector.Last++=value;
}
}
namespace leaf {
void* Create_Subgame_Mode_Conversion_VY(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Subgame_Mode);}
REIMPL_REPLACE(0x1405de710,leaf::Create_Subgame_Mode_Conversion_VY);
void* Construct_Surface_Records_VY(void* self,void* node) {
 auto* records=static_cast<Surface_Record_VY*>(self);
 for(std::size_t i=0;i<18;++i) {
  auto& r=records[i];Construct_String_Qword_VY(r.Name);Construct_String_Qword_VY(r.Text);Construct_String_Qword_VY(r.Sound);
  Construct_String_Qword_VY(r.Animation);Construct_String_Qword_VY(r.Texture);Construct_String_Qword_VY(r.Particle);Construct_String_Qword_VY(r.Bone);
 }
 for(std::size_t i=0;i<18;++i) {
  auto& r=records[i];r.Duration=0.1f;
  auto* empty=static_cast<String*>(Assign_String_TA(&r.Particle,"",0));
  Assign_String_TA(&r.Texture,empty->c_str(),empty->Size);
  Assign_String_TA(&r.Animation,r.Texture.c_str(),r.Texture.Size);
  Assign_String_TA(&r.Sound,r.Animation.c_str(),r.Animation.Size);
  Assign_String_TA(&r.Bone,r.Sound.c_str(),r.Sound.Size);
  Assign_String_TA(&r.Text,r.Bone.c_str(),r.Bone.Size);
  Assign_String_TA(&r.Name,r.Text.c_str(),r.Text.Size);
  r.First=0;r.Last=0;r.Enabled=0;r.Link=0;r.Count=0;
 }
 try{if(node) Parse_Surface_Fx_Entries_VQ(self,node);}catch(...){leaf::Reset_Slot_Array(self);throw;}return self;
}
REIMPL_REPLACE(0x1405ebcd0,leaf::Construct_Surface_Records_VY);
std::uint32_t Load_Node_Collection_VY(void* self,void* input) {
 auto* collection=static_cast<Node_Collection_VY*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 Delete_Elements_And_Clear_0x30_Entry(self);std::uint8_t success=1;
 while(reader->Open_Chunk()) {
  const auto id=reader->Cur_Chunk_Id();
  if(id==0) {
   std::uint8_t valid=1;
   while(reader->Open_Micro_Chunk()) {
    void* output=nullptr;std::uint32_t bytes=4;
    // Jump table 0x1405d811c: 8054,8077,806b,8071,808e,8094,809a,80b1.
    switch(reader->Cur_Micro_Chunk_Id()) {
     case 0:output=&collection->C;break;case 1:output=&collection->D;bytes=1;break;
     case 2:output=&collection->A;break;case 3:output=&collection->B;break;
     case 4:output=&collection->E;break;case 5:output=&collection->F;break;
     case 6:output=&collection->G;bytes=1;break;case 7:output=&collection->H;bytes=1;break;default:valid=0;break;
    }
    if(output) reader->Read(output,bytes,0);reader->Close_Micro_Chunk();
   }
   success&=valid;
  } else if(id==1) {
   std::uint8_t valid=1;
   while(reader->Open_Chunk()) {
    if(reader->Cur_Chunk_Id()!=2) valid=0;
    else {
     void* object=game_stl::Game_New(0x30);if(object) object=Init_Empty_Index_Record_AJ_Entry(object);
     valid&=static_cast<std::uint8_t>(Load_Node_Collections_VV(object,reader));
     if(!valid) {if(object){Clear_Then_Tidy_Byte_Vector_Entry(object);game_stl::Game_Delete(object,0x30);}}
     else if(collection->Items.Last==collection->Items.End) Insert_Qword_SV(&collection->Items,collection->Items.Last,&object);
     else *collection->Items.Last++=object;
    }
    reader->Close_Chunk();
   }
   success&=valid;
  } else success=0;
  reader->Close_Chunk();
 }
 return success;
}
REIMPL_REPLACE(0x1405d7f10,leaf::Load_Node_Collection_VY);
void Commit_Reserved_Object_VY(void*,std::int32_t index,void* input) {
 auto* plan=static_cast<Reservation_Plan_VY*>(input);auto* reservations=*engine::ai::Selection_Cache_Buffer<Reservation_VY*>(engine::ai::Selection_Buffer::GoalRecords);
 const auto reserved=reservations[index].Index;
 if(reserved==-1) {Push_Pointer_VY(plan->Reserved,nullptr);return;}
 auto* parent=plan->Parent->Link->Link->Link->Link;
 auto** nodes=*engine::ai::Selection_Cache_Buffer<Reservation_Node_VY**>(engine::ai::Selection_Buffer::Candidates);auto* object=nodes[reserved]->Object;
 void* source=object?object->Signals:nullptr;
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),source,plan,0x1a);
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),source,plan,0x10);
 Push_Pointer_VY(plan->Reserved,object);
 (*engine::ai::Selection_Cache_Buffer<void**>(engine::ai::Selection_Buffer::Candidates))[reserved]=parent->Link->Value;
 auto* indices=engine::ai::Selection_Cache_Buffer<game_stl::Vector<std::uint32_t>>(engine::ai::Selection_Buffer::IgnoredIndices);
 const auto last=static_cast<std::uint32_t>(plan->Objects.Last-plan->Objects.First)-1;
 if(indices->Last==indices->End) Insert_Dword_Reallocate_TA(indices,indices->Last,&last);else *indices->Last++=last;
 if(plan->Mode==0) {
  const auto cost=Get_Type_Cost_VS(plan->Types[index],nullptr);plan->Budget-=static_cast<float>(static_cast<std::int32_t>(cost));
  (*engine::ai::Selection_Cache_Buffer<Reservation_VY*>(engine::ai::Selection_Buffer::GoalRecords))[index].Index=-1;
 }
}
REIMPL_REPLACE(0x140728fd0,leaf::Commit_Reserved_Object_VY);
void Open_Advanced_Video_Dialog_VY() {
 void* gui=engine::ui::Primary_GUI_Field<void,0>();auto* id=&engine::ui::Advanced_Video_Options().Id;
 if(engine::ui::Advanced_Video_Options().Active==1 && engine::ui::Find_Visible_Dialog_By_Id(gui,*id)) return;
 String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x30));name.Size=0x21;name.Capacity=0x2f;std::memcpy(name.Pointer,"IDD_ADVANCED_VIDEO_OPTIONS_DIALOG\000",0x22);
 *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reinterpret_cast<void*>(&leaf::Handle_Graphics_Options_Event_YU),0,1,1.0f,1));game_stl::Tidy(&name);
 engine::ui::Advanced_Video_Options().Initial_Windowed=leaf::Is_Render_Windowed();
 name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x17;name.Capacity=0x1f;std::memcpy(name.Pointer,"IDC_DIALOG_CLOSE_BUTTON\000",0x18);
 Set_Gadget_Visible_NY(gui,static_cast<std::int32_t>(*id),reinterpret_cast<std::string*>(&name),0);game_stl::Tidy(&name);
 alignas(8) std::uint8_t storage[0x30],current[0x30];void* detail=Get_Current_Graphics_Detail_VR(storage);std::memcpy(current,detail,0x30);Populate_Graphics_Detail_TP(current);
 name=Small_String_VY(engine::ui::Video_Options_Text(0x140804558),9);engine::ui::Advanced_Video_Options().Dirty=0;
 Invoke_Named_Control_Slot12_RD(gui,static_cast<std::int32_t>(*id),reinterpret_cast<std::string*>(&name));game_stl::Tidy(&name);
 engine::ui::Advanced_Video_Options().Active=1;
}
REIMPL_REPLACE(0x14007fad0,leaf::Open_Advanced_Video_Dialog_VY);
}

#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include <cmath>
namespace {
// PerceptionContextClass constructor 1403ef160 writes through +0x50.
struct Perception_Context_VY { Aggregate_VY Map; void* Evaluator;std::uint64_t Count;void* Subject; };
static_assert(offsetof(Perception_Context_VY,Map)==0);
static_assert(offsetof(Perception_Context_VY,Evaluator)==0x40);
static_assert(offsetof(Perception_Context_VY,Count)==0x48);
static_assert(offsetof(Perception_Context_VY,Subject)==0x50);
static_assert(sizeof(Perception_Context_VY)==0x58);
struct Perception_Bindings_VY { void* VTable;Aggregate_VY Map;std::uint64_t Value;std::uint32_t State;std::uint8_t Pad54[4];Perception_Context_VY* Context;std::uint32_t* First;std::uint32_t* Last;std::uint64_t Tail; };
static_assert(offsetof(Perception_Bindings_VY,Map)==8);
static_assert(offsetof(Perception_Bindings_VY,Value)==0x48);
static_assert(offsetof(Perception_Bindings_VY,State)==0x50);
static_assert(offsetof(Perception_Bindings_VY,Context)==0x58);
static_assert(offsetof(Perception_Bindings_VY,First)==0x60);
static_assert(offsetof(Perception_Bindings_VY,Last)==0x68);
static_assert(offsetof(Perception_Bindings_VY,Tail)==0x70);
static_assert(sizeof(Perception_Bindings_VY)==0x78);
void Copy_Binding_Map_VY(Perception_Bindings_VY& dst,const Aggregate_VY& src) {
 // The entire traits qword is copied by 1406d9085/1406d9e3c/1403f0b27.
 std::memcpy(&dst.Map,&src,8);
 leaf::Assign_Binding_List_PH(&dst.Map.List,src.List.Head->Next,src.List.Head);
 leaf::Rehash_Integer_Table_KU(&dst.Map,leaf::Bucket_Count_For_Size_JL(&dst.Map,dst.Map.List.Size));
}
void Push_Dword_VY(game_stl::Vector<std::uint32_t>& vector,const std::uint32_t* value) {
 if(vector.Last==vector.End) leaf::Insert_Dword_Reallocate_TA(&vector,vector.Last,value);else *vector.Last++=*value;
}
struct Perception_Subject_VY { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Perception_Subject_VY,Owner)==0x28);
struct Perception_Evaluator_VY { void* VTable;std::uint8_t Pad[0x98];Perception_Subject_VY* Subject; };
static_assert(offsetof(Perception_Evaluator_VY,Subject)==0xa0);
struct Perception_Node_VY {
 Perception_Node_VY* Left;Perception_Node_VY* Parent;Perception_Node_VY* Right;std::uint8_t Color,Nil;std::uint8_t Pad1A[0x16];
 Aggregate_VY Map;std::uint64_t Value;std::uint32_t State;
};
static_assert(offsetof(Perception_Node_VY,Left)==0);
static_assert(offsetof(Perception_Node_VY,Parent)==8);
static_assert(offsetof(Perception_Node_VY,Right)==0x10);
static_assert(offsetof(Perception_Node_VY,Nil)==0x19);
static_assert(offsetof(Perception_Node_VY,Map)==0x30);
static_assert(offsetof(Perception_Node_VY,Value)==0x70);
static_assert(offsetof(Perception_Node_VY,State)==0x78);
struct Perception_Owner_VY {
 std::uint8_t Pad[0x88];bool(*Evaluate)(void*,void*,std::uint64_t*);std::int32_t Adjustment;
 std::uint8_t Pad94[0xc];Perception_Node_VY* Head;std::uint64_t Size;std::uint8_t PadB0[0x28];Perception_Evaluator_VY* Evaluator;
};
static_assert(offsetof(Perception_Owner_VY,Evaluate)==0x88);
static_assert(offsetof(Perception_Owner_VY,Adjustment)==0x90);
static_assert(offsetof(Perception_Owner_VY,Head)==0xa0);
static_assert(offsetof(Perception_Owner_VY,Size)==0xa8);
static_assert(offsetof(Perception_Owner_VY,Evaluator)==0xd8);
struct Target_Id_VY { std::uint8_t Pad[0x478];std::int32_t Id; };
static_assert(offsetof(Target_Id_VY,Id)==0x478);
struct Evaluation_Info_VY { std::uint8_t Pad[0x40];void* Evaluator;std::uint8_t Pad48[8];void* Subject; };
static_assert(offsetof(Evaluation_Info_VY,Evaluator)==0x40);
static_assert(offsetof(Evaluation_Info_VY,Subject)==0x50);
struct Evaluation_Input_VY { void* VTable;Aggregate_VY Map;std::uint64_t Value;std::uint32_t State;std::uint8_t Pad54[4];Evaluation_Info_VY* Info; };
static_assert(offsetof(Evaluation_Input_VY,Map)==8);
static_assert(offsetof(Evaluation_Input_VY,Value)==0x48);
static_assert(offsetof(Evaluation_Input_VY,State)==0x50);
static_assert(offsetof(Evaluation_Input_VY,Info)==0x58);
struct Evaluation_Object_State_VY { std::uint8_t Pad[0x354];std::int32_t Id; };
static_assert(offsetof(Evaluation_Object_State_VY,Id)==0x354);
struct Evaluation_Object_VY { std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x34];Evaluation_Object_State_VY* State; };
static_assert(offsetof(Evaluation_Object_VY,Position)==0x78);
static_assert(offsetof(Evaluation_Object_VY,State)==0xb8);
struct Evaluation_Group_VY { void* VTable;std::uint8_t Pad08[0xa8];Evaluation_Object_VY** Objects;std::int32_t Count; };
static_assert(offsetof(Evaluation_Group_VY,Objects)==0xb0);
static_assert(offsetof(Evaluation_Group_VY,Count)==0xb8);
struct Distance_Owner_VY {std::uint8_t Pad[0x125];std::uint8_t Require_Access;};
static_assert(offsetof(Distance_Owner_VY,Require_Access)==0x125);
struct Distance_Player_VY {std::uint8_t Pad[0x4c];std::uint32_t Id;std::uint8_t Pad50[0x12];std::uint8_t Bypass;std::uint8_t Pad63[0x2fd];void* Global;};
static_assert(offsetof(Distance_Player_VY,Id)==0x4c);
static_assert(offsetof(Distance_Player_VY,Bypass)==0x62);
static_assert(offsetof(Distance_Player_VY,Global)==0x360);
struct Speed_VY {std::uint8_t Pad[0x50];float Speed;};
static_assert(offsetof(Speed_VY,Speed)==0x50);
struct Evaluator_Link_VY {std::uint8_t Pad[0x38];void* Evaluator;};
static_assert(offsetof(Evaluator_Link_VY,Evaluator)==0x38);
}
namespace leaf {
void Refresh_Perception_Values_VY(void* self,void* input) {
 auto* owner=static_cast<Perception_Owner_VY*>(self);auto* target=static_cast<Target_Id_VY*>(input);
 if(!owner->Evaluator || !target || !owner->Evaluator->Subject) return;
 auto* subject=owner->Evaluator->Subject;Perception_Context_VY context;
 Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(subject));context.Subject=target;
 Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),target->Id);
 if(Owner_Index_Lookup_Field30(subject->Owner)) {
  auto* player=static_cast<Target_Id_VY*>(Owner_Index_Lookup_Field30(subject->Owner));Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),player->Id);
 }
 // signature from call site 0x1406d902c: RCX evaluator, RDX context, ignored return (slot 4).
 using Update=void(*)(void*,void*);(*reinterpret_cast<Update**>(owner->Evaluator))[4](owner->Evaluator,&context);
 if(owner->Size<=100) for(auto* node=owner->Head->Left;node!=owner->Head;) {
  Perception_Bindings_VY bindings;Construct_Perception_Bindings_QF(&bindings);bindings.Context=&context;bindings.Value=0;bindings.State=0;bindings.First=nullptr;bindings.Last=nullptr;bindings.Tail=0;
  Copy_Binding_Map_VY(bindings,node->Map);bindings.Value=node->Value;bindings.State=node->State;
  std::uint64_t value;
  // signature from call site 0x1406d90db: adjusted RCX, RDX bindings, R8 out; AL success.
  if(owner->Evaluate(reinterpret_cast<std::uint8_t*>(owner->Evaluator)+owner->Adjustment,&bindings,&value)) {node->Value=value;node->State=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();}
  Destroy_Perception_Bindings_VT(&bindings);
  if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;}
  else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
 }
 foundation::Destroy_Trivial_Hash_Map32(&context);
}
REIMPL_REPLACE(0x1406d8f80,leaf::Refresh_Perception_Values_VY);
bool Evaluate_Group_Perception_VY(void* self,void* input,std::uint32_t key,double* output) {
 auto* group=static_cast<Evaluation_Group_VY*>(self);auto* query=static_cast<Evaluation_Input_VY*>(input);void* evaluator=query->Info->Evaluator;
 auto& parameters=engine::ai::Perception_Selector(0x140b3abe0);
 if(parameters.Last-parameters.First!=0)parameters.Last=parameters.First;
 Push_Dword_VY(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
 // signature from call site 0x1406d9c89: RCX group, EAX parameter key, slot 13.
 using Get=std::uint32_t(*)(void*);const auto id=(*reinterpret_cast<Get**>(group))[13](group);Push_Dword_VY(parameters,&id);Push_Dword_VY(parameters,&key);
 *output=0.0;const auto count=group->Count;
 for(std::int32_t i=0;i<count;++i) {
  auto* object=group->Objects[i];if(!object) continue;
  Perception_Context_VY context;Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(evaluator));
  Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),object->State->Id);context.Subject=query->Info->Subject;
  Perception_Bindings_VY bindings;Construct_Perception_Bindings_QF(&bindings);bindings.Context=&context;bindings.First=parameters.First;bindings.Last=parameters.Last;bindings.Tail=0;
  Copy_Binding_Map_VY(bindings,query->Map);bindings.Value=query->Value;bindings.State=query->State;
  double value=0.0;const auto success=Evaluate_Next_Token_OK(evaluator,&bindings,&value);
  if((success&0xff)==0) {Destroy_Perception_Bindings_VT(&bindings);foundation::Destroy_Trivial_Hash_Map32(&context);return false;}
  if(value>0.0) {*output=1.0;Destroy_Perception_Bindings_VT(&bindings);foundation::Destroy_Trivial_Hash_Map32(&context);return true;}
  Destroy_Perception_Bindings_VT(&bindings);foundation::Destroy_Trivial_Hash_Map32(&context);
 }
 return true;
}
REIMPL_REPLACE(0x1406d9bd0,leaf::Evaluate_Group_Perception_VY);
float Perception_Distance_VY(void* self,void** first,void** second,void* movement,void* storage,void* player_input,std::uint8_t simple) {
 // GameObject slot 2 queried with EDX=3 (signature from call sites 1403f070e/71f).
 using Behavior=void*(*)(void*,std::uint32_t);void* first_behavior=(*static_cast<Behavior**>(*first))[2](*first,3);
 void* second_behavior=(*static_cast<Behavior**>(*second))[2](*second,3);
 auto* player=static_cast<Distance_Player_VY*>(player_input);auto* vector=static_cast<game_stl::Vector<void*>*>(storage);
 if(static_cast<Distance_Owner_VY*>(self)->Require_Access &&  ::players::Control_Source_Present<std::uint8_t, void*>(player)==1 && !player->Bypass) {
  if(!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(first_behavior),*first) || !Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(second_behavior),*second)) {
   reimpl::original<void(*)(void*)>(0x140369d70)(vector);return 1.0e18f;
  }
 }
 // signature from call site 0x1403f078d: RCX behavior, RAX owner; slot 19.
 using Get=void*(*)(void*);void* owner=(*static_cast<Get**>(second_behavior))[19](second_behavior);
 if(leaf::Global_Lookup_Flag_And_Positive_Entry(owner,player->Id)) {if(vector->First) game_stl::Free_Storage(vector);return 0.0f;}
 auto* a=static_cast<Evaluation_Object_VY*>(*first);auto* b=static_cast<Evaluation_Object_VY*>(*second);
 const float x=b->Position[0]-a->Position[0],y=b->Position[1]-a->Position[1],z=b->Position[2]-a->Position[2];
 float distance=foundation::Square_Root((x*x+y*y)+z*z);
 if(movement)distance/=static_cast<Speed_VY*>(movement)->Speed;
 for(auto** entry=vector->First;entry!=vector->Last;++entry)if(*entry==*second){if(vector->First)game_stl::Free_Storage(vector);return 0.0f;}
 if(simple) distance+=100.0f;
 else {
  auto* link=static_cast<Evaluator_Link_VY*>(Find_Current_Global_Child_ST(player->Global,0));void* evaluator=link->Evaluator;
  Perception_Context_VY context;Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(evaluator));
  Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),static_cast<Evaluation_Object_VY*>(*second)->State->Id);context.Subject=player;
  auto& parameters=engine::ai::Perception_Selector(0x140b2ef50);if(parameters.Last-parameters.First!=0)parameters.Last=parameters.First;
  Push_Dword_VY(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Push_Dword_VY(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>());Push_Dword_VY(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>());
  Perception_Bindings_VY bindings;Construct_Perception_Bindings_QF(&bindings);bindings.Value=0;bindings.State=0;bindings.Context=&context;bindings.First=parameters.First;bindings.Last=parameters.Last;bindings.Tail=0;
  double value=0.0;if(Evaluate_Next_Token_OK(evaluator,&bindings,&value)&0xff)distance+=static_cast<float>(value);
  parameters.First[2]=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>();
  Perception_Bindings_VY other;Construct_Perception_Bindings_QF(&other);other.Value=0;other.State=0;other.Context=&context;other.First=parameters.First;other.Last=parameters.Last;other.Tail=0;
  Copy_Binding_Map_VY(bindings,other.Map);bindings.Context=&context;bindings.Value=0;bindings.State=0;bindings.First=other.First;bindings.Last=other.Last;bindings.Tail=0;
  Destroy_Perception_Bindings_VT(&other);
  if(Evaluate_Next_Token_OK(evaluator,&bindings,&value)&0xff)distance+=static_cast<float>(value);
  Destroy_Perception_Bindings_VT(&bindings);foundation::Destroy_Trivial_Hash_Map32(&context);
 }
 if(vector->First)game_stl::Free_Storage(vector);return distance;
}
REIMPL_REPLACE(0x1403f06d0,leaf::Perception_Distance_VY);
}

#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
namespace {
struct Bounds_VY { float Center[3],Extent[3]; };
static_assert(sizeof(Bounds_VY)==0x18);
static_assert(offsetof(Bounds_VY,Center)==0);
static_assert(offsetof(Bounds_VY,Extent)==0xc);
struct Sphere_VY { float Center[3],Radius; };
static_assert(offsetof(Sphere_VY,Center)==0);
static_assert(offsetof(Sphere_VY,Radius)==0xc);
static_assert(sizeof(Sphere_VY)==0x10);
struct Spatial_Object_VY {
 std::uint8_t Pad00[0x28]; void* Collision_VTable; std::uint8_t Pad30[0x48]; float Position[2];
 std::uint8_t Pad80[0x1c8]; std::uint8_t Transform[0xea]; std::int8_t Kinds[0x39];
 std::uint8_t Dimension_Mode; std::uint8_t Pad36c[0x3b]; std::uint8_t Excluded;
};
static_assert(offsetof(Spatial_Object_VY,Collision_VTable)==0x28);
static_assert(offsetof(Spatial_Object_VY,Position)==0x78);
static_assert(offsetof(Spatial_Object_VY,Transform)==0x248);
static_assert(offsetof(Spatial_Object_VY,Kinds)==0x332);
static_assert(offsetof(Spatial_Object_VY,Dimension_Mode)==0x36b);
static_assert(offsetof(Spatial_Object_VY,Excluded)==0x3a7);
struct Spatial_Link_VY { void* Pad0; void* Collision; void* Pad10; Spatial_Link_VY* Next; };
static_assert(offsetof(Spatial_Link_VY,Collision)==8);
static_assert(offsetof(Spatial_Link_VY,Next)==0x18);
struct Spatial_Tree_VY { void* Pad0; Spatial_Link_VY* Results; std::uint8_t Pad10[0x28]; };
static_assert(offsetof(Spatial_Tree_VY,Results)==8);
static_assert(sizeof(Spatial_Tree_VY)==0x38);
struct Pointer_Result_VY { void* VTable; void** Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(Pointer_Result_VY,Data)==8);
static_assert(offsetof(Pointer_Result_VY,Count)==0x10);
static_assert(offsetof(Pointer_Result_VY,Flags)==0x14);
struct Spatial_Owner_VY { std::uint8_t Pad0[0xd0]; Spatial_Tree_VY* Trees; Spatial_Tree_VY* Default_Tree; std::uint8_t PadE0[0x370]; Pointer_Result_VY Output; };
static_assert(offsetof(Spatial_Owner_VY,Trees)==0xd0);
static_assert(offsetof(Spatial_Owner_VY,Default_Tree)==0xd8);
static_assert(offsetof(Spatial_Owner_VY,Output)==0x450);
void Push_Result_VY(Pointer_Result_VY& vector,void* object) {
 const auto capacity=static_cast<std::int32_t>(vector.Flags<<1)>>1;
 if(vector.Count>=capacity) {auto growth=capacity/10;if(growth<10)growth=10;leaf::Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity+growth),0,1);}
 vector.Data[vector.Count]=object;++vector.Count;
}
Bounds_VY Make_Bounds_VY(const float* low,const float* high) {
 Bounds_VY box;for(int i=0;i<3;++i){box.Center[i]=(high[i]+low[i])*0.5f;box.Extent[i]=std::fabs(high[i]-low[i])*0.5f;}return box;
}
struct Lobby_Player_VY {
 game_stl::WString Name; std::uint8_t Pad20[0x40]; std::uint32_t Flags; std::uint8_t Pad64[4];
 std::uint64_t Ids[5]; std::uint32_t Setting90,Setting94; std::int32_t Slot; std::uint32_t Pad9c;
 std::int32_t Assignment,Index; std::uint8_t PadA8[0x1b]; std::uint8_t Local,Ready;
 std::uint8_t PadC5[0x53]; std::int32_t Ping,Limit; std::uint8_t Pad120[0xb8];
};
static_assert(sizeof(Lobby_Player_VY)==0x1d8);
static_assert(offsetof(Lobby_Player_VY,Name)==0);
static_assert(offsetof(Lobby_Player_VY,Flags)==0x60);
static_assert(offsetof(Lobby_Player_VY,Ids)==0x68);
static_assert(offsetof(Lobby_Player_VY,Setting90)==0x90);
static_assert(offsetof(Lobby_Player_VY,Setting94)==0x94);
static_assert(offsetof(Lobby_Player_VY,Slot)==0x98);
static_assert(offsetof(Lobby_Player_VY,Assignment)==0xa0);
static_assert(offsetof(Lobby_Player_VY,Index)==0xa4);
static_assert(offsetof(Lobby_Player_VY,Local)==0xc3);
static_assert(offsetof(Lobby_Player_VY,Ready)==0xc4);
static_assert(offsetof(Lobby_Player_VY,Ping)==0x118);
static_assert(offsetof(Lobby_Player_VY,Limit)==0x11c);
struct Lobby_Owner_VY { std::uint8_t Pad0[0x2d0]; game_stl::Vector<Lobby_Player_VY> Players; std::uint8_t Pad2e8[0x5c]; std::uint8_t Enabled; };
static_assert(offsetof(Lobby_Owner_VY,Players)==0x2d0);
static_assert(offsetof(Lobby_Owner_VY,Enabled)==0x344);
struct Steam_Context_VY { void* Pad0; void* User; void* Friends; };
static_assert(offsetof(Steam_Context_VY,User)==8);
static_assert(offsetof(Steam_Context_VY,Friends)==0x10);
Steam_Context_VY* Steam_Context_Init_VY() {
 using Fn=Steam_Context_VY*(*)(void*);
 // IAT 0x1407fdc70 -> SteamInternal_ContextInit, verified import name.
 return engine::steam::Context_Call<Fn>();
}
}
namespace leaf {
void* Query_Radius_Objects_VY(void* self,std::int32_t kind,std::int32_t tree_index,const float* position,float radius,std::int32_t maximum,std::uint8_t sort) {
 auto* owner=static_cast<Spatial_Owner_VY*>(self);auto& output=owner->Output;output.Count=0;
 auto* tree=tree_index==-1?owner->Default_Tree:owner->Trees+tree_index;if(!tree)return &output;
 // Constants 140800804 = 1e18f, 1408007c0 = 0.5f, read from RIP targets.
 float low[3]={position[0]-radius,position[1]-radius,position[2]-1.0e18f};
 float high[3]={position[0]+radius,position[1]+radius,position[2]+1.0e18f};
 auto bounds=Make_Bounds_VY(low,high);Sphere_VY sphere{{position[0],position[1],position[2]},radius};
 Query_Spatial_Bounds_VW(tree,&bounds);
 for(auto* link=tree->Results;link;link=link->Next) {
  auto* object=link->Collision?reinterpret_cast<Spatial_Object_VY*>(static_cast<std::uint8_t*>(link->Collision)-offsetof(Spatial_Object_VY,Collision_VTable)):nullptr;
  if(object->Excluded || (kind!=-1 && object->Kinds[kind]==-1))continue;
  const float y=object->Position[1]-position[1],x=object->Position[0]-position[0];
  if(!(radius*radius>=y*y+x*x)) {
   // signature from call site 0x1402a9217: RCX collision subobject; RAX bounds; slot 1.
   using Get=const Bounds_VY*(*)(void*);const auto* box=(*reinterpret_cast<Get**>(&object->Collision_VTable))[1](&object->Collision_VTable);
   Bounds_VY adjusted;
   if(object->Dimension_Mode!=0xff) {
    const float px=object->Position[0],py=object->Position[1];float width,height;
    reimpl::original<void(*)(void*,float*,float*)>(0x140396850)(object,&width,&height);
    float lo[3]={px-width,py-height,box->Center[2]-box->Extent[2]};float hi[3]={px+width,py+height,box->Extent[2]+box->Center[2]};
    adjusted=Make_Bounds_VY(lo,hi);box=&adjusted;
   }
   if(reimpl::original<std::int32_t(*)(const void*,const void*,const void*)>(0x14020c000)(box,&object->Transform,&sphere)!=8)continue;
  }
  Push_Result_VY(output,object);if(output.Count>=maximum)break;
 }
 if(sort && output.Count>0) {
  *reimpl::at<float>(0x140b15670)=position[0];*reimpl::at<float>(0x140b15674)=position[1];*reimpl::at<float>(0x140b15678)=position[2];
  const auto count=output.Count;game_stl::Vector<void*> temporary{};
  for(std::int32_t i=0;i<count;++i) {if(temporary.Last==temporary.End)Insert_Qword_Vector_TB(&temporary,temporary.Last,reinterpret_cast<const std::uint64_t*>(&output.Data[i]));else *temporary.Last++=output.Data[i];}
  Sort_Pointers_By_Callback_VP(temporary.First,temporary.Last,temporary.Last-temporary.First,reimpl::original<bool(*)(const void*,const void*)>(0x1402c0720));
  output.Count=0;for(std::int32_t i=0;i<count;++i)Push_Result_VY(output,temporary.First[i]);if(temporary.First)game_stl::Free_Storage(&temporary);
 }
 return &output;
}
REIMPL_REPLACE(0x1402a8fb0,leaf::Query_Radius_Objects_VY);
void Add_Steam_Lobby_Player_VY(void* self,std::uint64_t id) {
 void* manager=engine::steam::Get_Connection();reimpl::original<void(*)(void*,std::uint64_t)>(0x14006a210)(manager,id);
 auto* lobby=static_cast<Lobby_Owner_VY*>(self);if(!lobby->Enabled)return;
 Lobby_Player_VY player;Construct_Internet_Player_UB(&player);
 void* friends=Steam_Context_Init_VY()->Friends;
 // ISteamFriends slot 7, signature from call site 0x140073f87: RCX interface, RDX SteamID, RAX C string.
 using Name=const char*(*)(void*,std::uint64_t);const char* name=(*static_cast<Name**>(friends))[7](friends,id);
 String narrow;narrow.Pointer=nullptr;narrow.Size=0;narrow.Capacity=15;Assign_String_TA(&narrow,name,std::strlen(name));
 game_stl::WString wide;auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)));
 if(&player.Name!=converted){game_stl::Tidy(&player.Name);std::memcpy(&player.Name,converted,0x20);converted->Size=0;converted->Capacity=7;converted->Buffer[0]=0;}
 game_stl::Tidy(&wide);if(narrow.Capacity>=16)game_stl::Deallocate_Bytes(narrow.Pointer,narrow.Capacity+1);
 for(auto& field:player.Ids)field=id;
 void* user=Steam_Context_Init_VY()->User;std::uint64_t local_id;
 // ISteamUser slot 2, signature from call site 0x1400740cd: RCX interface, RDX out SteamID, RAX pointer.
 using Id=const std::uint64_t*(*)(void*,std::uint64_t*);
 if(id==*(*static_cast<Id**>(user))[2](user,&local_id)) {
  player.Setting94=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Faction);player.Setting90=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Color);
  player.Local=1;player.Ready=1;player.Slot=0;player.Assignment=0;player.Ping=(static_cast<std::int32_t>(foundation::Processor().Maximum_MHz)+50)/100;
  auto limit=*engine::simulation::Synchronizer_Field<std::int32_t,0x44>();if(limit>65535)limit=65535;player.Limit=limit>0?limit:0;player.Flags|=9;
  Collect_Selected_Bounds_UN(&engine::saves::Metadata(),&player);
 } else {
  void* record;std::int32_t count;player.Setting90=Kind_Slot_Lookup(self,0,-1,-1,&record,&count);
  player.Setting94=reimpl::original<std::uint32_t(*)(void*,std::int32_t,std::int32_t,std::int32_t)>(0x140073c30)(self,0,-1,-1);
  void* first=Copy_Internet_Players_UF(self);void* second=Copy_Internet_Players_UL(self);const auto slot=Find_Unused_Player_Slot_UV(second,first);
  if(slot!=-1)player.Assignment=slot;else Kick_Lobby_Player_VR(self,&player);player.Slot=slot;
 }
 auto& vector=lobby->Players;player.Index=static_cast<std::int32_t>(vector.Last-vector.First);
 if(vector.Last==vector.End)Insert_Internet_Player_UX(&vector,vector.Last,&player);else{Copy_Internet_Player_UP(vector.Last,&player);++vector.Last;}
 Update_Sum_Of_Spans_Div_472(self);Destroy_Internet_Player_KO(&player);
}
REIMPL_REPLACE(0x140073f20,leaf::Add_Steam_Lobby_Player_VY);
}

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
namespace {
struct Crawl_Node_VY { Crawl_Node_VY* Left; Crawl_Node_VY* Parent; Crawl_Node_VY* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; std::int32_t Key; std::uint8_t Pad24[4]; void* Data; };
static_assert(sizeof(Crawl_Node_VY)==0x30);
static_assert(offsetof(Crawl_Node_VY,Left)==0);
static_assert(offsetof(Crawl_Node_VY,Parent)==8);
static_assert(offsetof(Crawl_Node_VY,Right)==0x10);
static_assert(offsetof(Crawl_Node_VY,Nil)==0x19);
static_assert(offsetof(Crawl_Node_VY,Key)==0x20);
static_assert(offsetof(Crawl_Node_VY,Data)==0x28);
struct Crawl_Tree_VY { Crawl_Node_VY* Head; std::uint64_t Size; };
static_assert(offsetof(Crawl_Tree_VY,Head)==0);
static_assert(offsetof(Crawl_Tree_VY,Size)==8);
struct Crawl_Database_VY { std::uint8_t Pad0[0xb8]; String Name; Crawl_Tree_VY Entries; };
static_assert(offsetof(Crawl_Database_VY,Name)==0xb8);
static_assert(offsetof(Crawl_Database_VY,Entries)==0xd8);
struct Crawl_VY { std::uint8_t Pad0[0x60]; std::int32_t Language; };
static_assert(offsetof(Crawl_VY,Language)==0x60);
Crawl_Node_VY* Find_Crawl_VY(Crawl_Tree_VY& tree,std::int32_t key) {
 auto* candidate=tree.Head;auto* node=tree.Head->Parent;
 while(!node->Nil){if(node->Key>=key){candidate=node;node=node->Left;}else node=node->Right;}
 if(candidate->Nil || key<candidate->Key)return tree.Head;return candidate;
}
void Empty_Text_VY(String& text){text.Pointer=nullptr;text.Size=0;text.Capacity=15;}
void Release_Text_VY(String& text){if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);}
void Uppercase_Text_VY(String& text,char* buffer) {
 if(text.Size>=0x400)return;
 const char* input=text.c_str();char* out=buffer;do{*out++=*input;}while(*input++);
 foundation::Uppercase(buffer);leaf::Assign_String_TA(&text,buffer,std::strlen(buffer));
}
void Append_Text_VY(String& text,const char* source,std::uint64_t length) {
 if(length>text.Capacity-text.Size){leaf::Grow_String_Append_SW(&text,length,0,source,length);return;}
 char* target=const_cast<char*>(text.c_str())+text.Size;text.Size+=length;std::memmove(target,source,static_cast<std::size_t>(length));target[length]=0;
}
void Move_Text_VY(String& to,String& from){std::memcpy(&to,&from,0x20);from.Size=0;from.Capacity=15;from.Buffer[0]=0;}
void Duplicate_Crawl_Warning_VY(Crawl_Database_VY& owner,const String& language,Crawl_Node_VY* existing) {
 String error;Empty_Text_VY(error);error.Pointer=static_cast<char*>(game_stl::Game_New(0x50));error.Size=0x42;error.Capacity=0x4f;
 // RIP constants 1405da258/27b/286/291/29c resolve to 1408a6880..8a68c0.
 std::memcpy(error.Pointer,"Error while parsing TextCrawlDataFile: duplicate entry found for \012",0x42);error.Pointer[0x42]=0;
 if(owner.Name.Size>0x7ffffffffffffff8ull)leaf::Throw_Vector_Too_Long_RW();
 String entry;entry.Pointer=nullptr;entry.Size=0;entry.Capacity=0;
 const auto length=owner.Name.Size+7;std::uint64_t capacity=15;char* data=entry.Buffer;
 if(length>15){capacity=length|15;if(capacity>0x7fffffffffffffffull)capacity=0x7fffffffffffffffull;else if(capacity<0x16)capacity=0x16;data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));entry.Pointer=data;}
 entry.Size=length;entry.Capacity=capacity;std::memcpy(data,"entry \"",7);std::memmove(data+7,owner.Name.c_str(),static_cast<std::size_t>(owner.Name.Size));data[length]=0;
 Append_Text_VY(entry,reimpl::at<const char>(0x1408a68c8),15);
 String with_language;Move_Text_VY(with_language,entry);Append_Text_VY(with_language,language.c_str(),language.Size);
 String with_period;Move_Text_VY(with_period,with_language);Append_Text_VY(with_period,reimpl::at<const char>(0x14080329c),1);
 String complete;Move_Text_VY(complete,with_period);Append_Text_VY(error,complete.c_str(),complete.Size);
 Release_Text_VY(complete);game_stl::Tidy(&with_period);game_stl::Tidy(&with_language);Release_Text_VY(entry);
 leaf::Log_Warn_Message_Popup(error.c_str(),0,0);game_stl::Game_Delete(leaf::Extract_Tree_Node_LH(&owner.Entries,existing),0x30);Release_Text_VY(error);
}
struct Connection_VY { void* Pad0; void* Service; void* Interface; };
static_assert(offsetof(Connection_VY,Service)==8);
static_assert(offsetof(Connection_VY,Interface)==0x10);
}
namespace leaf {
// Original name unknown: recursive XML TextCrawlDataFile database traversal.
void Parse_Text_Crawl_Database_VY(void* self,void* cursor) {engine::text::Parse_Text_Crawl(self,cursor);}
REIMPL_REPLACE(0x1405d9e10,leaf::Parse_Text_Crawl_Database_VY);
void Shutdown_Connection_VY(void* self) {
 engine::steam::Shutdown_Connection(self,engine::steam::Shared_Identity().Enabled!=0,[](){engine::steam::Release_API();});
}
REIMPL_REPLACE(0x14006a190,leaf::Shutdown_Connection_VY);
}
