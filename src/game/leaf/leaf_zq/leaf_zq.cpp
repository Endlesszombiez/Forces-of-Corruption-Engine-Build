#include "game/simulation/work_profile.hpp"
#include "game/application/battle_scoring_trace.hpp"
#include "game/modes/land_search.hpp"
#include "game/modes/formation_scratch.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/modes/space_entry_formations.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/ai/property_lists.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/visibility_prefixes.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/production/construction_record.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/color_components.hpp"
#include <string>
#include <stdexcept>
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_loading.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/model_access.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/render/callback_queue.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "leaf_api_zq.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include <cstddef>
namespace {
// Original names unknown; owner-chain links and object eligibility flags from 14068ece0.
struct Link_ZQ { std::uint8_t Pad[0x28]; Link_ZQ* Parent; };
static_assert(offsetof(Link_ZQ,Parent)==0x28);
struct Player_ZQ { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_ZQ,Id)==0x4c);
struct Group_ZQ { std::uint8_t Pad[0x38]; Link_ZQ* Owner; };
static_assert(offsetof(Group_ZQ,Owner)==0x38);
struct Type_ZQ { std::uint8_t Pad[0x29]; std::uint8_t Flag29,Flag2a; };
static_assert(offsetof(Type_ZQ,Flag29)==0x29);
static_assert(offsetof(Type_ZQ,Flag2a)==0x2a);
struct Object_ZQ {
 std::uint8_t Pad0[0x298]; Type_ZQ* Type; std::uint8_t Pad2a0[0x10]; Object_ZQ* Parent;
 std::uint8_t Pad2b8[0x7d]; std::uint8_t Flag335,Flag336; std::uint8_t Pad337[0x5a]; std::uint8_t Flag391,Flag392;
};
static_assert(offsetof(Object_ZQ,Type)==0x298);
static_assert(offsetof(Object_ZQ,Parent)==0x2b0);
static_assert(offsetof(Object_ZQ,Flag335)==0x335);
static_assert(offsetof(Object_ZQ,Flag336)==0x336);
static_assert(offsetof(Object_ZQ,Flag391)==0x391);
static_assert(offsetof(Object_ZQ,Flag392)==0x392);
struct Owner_Id_ZQ { std::int32_t Unused,Id; };
static_assert(offsetof(Owner_Id_ZQ,Id)==4);
struct Render_Holder_ZQ { std::uint8_t Pad[0x48]; void* Render; };
static_assert(offsetof(Render_Holder_ZQ,Render)==0x48);
struct Type_Link_ZQ { void* Unused; Type_Link_ZQ* Next; };
static_assert(offsetof(Type_Link_ZQ,Next)==8);
struct Weather_Record_ZQ { float Intensity; std::uint8_t Pad[8]; std::uint32_t Weather; };
static_assert(offsetof(Weather_Record_ZQ,Intensity)==0);
static_assert(offsetof(Weather_Record_ZQ,Weather)==0xc);
struct Weather_List_ZQ { std::uint8_t Pad[0x48]; void** First; void** Last; };
static_assert(offsetof(Weather_List_ZQ,First)==0x48);
static_assert(offsetof(Weather_List_ZQ,Last)==0x50);
struct Weather_Owner_ZQ {
 std::uint8_t Pad[0x420]; Weather_List_ZQ* List; Weather_Record_ZQ* Current; Weather_Record_ZQ* Next;
 std::int32_t Index; std::uint32_t Weather; std::uint8_t Pad440[8]; float Intensity;
 std::uint8_t Pad44c[8]; std::uint8_t Flag;
};
static_assert(offsetof(Weather_Owner_ZQ,List)==0x420);
static_assert(offsetof(Weather_Owner_ZQ,Current)==0x428);
static_assert(offsetof(Weather_Owner_ZQ,Next)==0x430);
static_assert(offsetof(Weather_Owner_ZQ,Index)==0x438);
static_assert(offsetof(Weather_Owner_ZQ,Weather)==0x43c);
static_assert(offsetof(Weather_Owner_ZQ,Intensity)==0x448);
static_assert(offsetof(Weather_Owner_ZQ,Flag)==0x454);
struct Mode_ZQ { std::uint8_t Pad[8]; std::uint32_t Choice; std::uint8_t Padc[0xc]; void* Scene; };
static_assert(offsetof(Mode_ZQ,Choice)==8);
static_assert(offsetof(Mode_ZQ,Scene)==0x18);
}
namespace leaf {
bool Add_To_Group_ZQ(void* self,void* object) { return Add_Object_To_Instantiated_Group_ZC(self,object); }
REIMPL_REPLACE(0x1404d3620,leaf::Add_To_Group_ZQ);
bool Add_Eligible_Object_ZQ(void* self,void* object) {
 if(!object) return false;
 auto* value=static_cast<Object_ZQ*>(object);
 auto* owner=static_cast<Group_ZQ*>(self)->Owner;
 auto* player=reinterpret_cast<Player_ZQ*>(owner->Parent->Parent->Parent);
 if(static_cast<Owner_Id_ZQ*>(Get_Cached_Owner_Value_KR(object))->Id!=player->Id) return false;
 if(value->Flag336!=0xff && (!value->Parent || value->Parent->Flag335!=0xff)) return false;
 if(value->Flag335!=0xff || value->Flag391!=0xff || value->Flag392!=0xff || value->Type->Flag2a || value->Type->Flag29) return false;
 return Add_Object_To_Instantiated_Group_ZC(self,object);
}
REIMPL_REPLACE(0x14068ece0,leaf::Add_Eligible_Object_ZQ);
std::uint8_t Save_Plan_Group_ZQ(void* self,ChunkWriterClass* writer) {
 std::uint8_t ok=static_cast<std::uint8_t>(writer->ChunkWriterClass::Begin_Chunk(2)) & 1;
 ok &= Save_Instantiated_Group_ZC(self,writer);
 ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::End_Chunk());
 ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Begin_Chunk(0));
 void* identity=self;
 ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Begin_Micro_Chunk(1));
 ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Write(&identity,8,nullptr));
 ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::End_Micro_Chunk());
 foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
 return ok & static_cast<std::uint8_t>(writer->ChunkWriterClass::End_Chunk());
}
REIMPL_REPLACE(0x140690840,leaf::Save_Plan_Group_ZQ);
// Early returns leave an unspecified RAX; rule 5 uses zero there.
std::int32_t Play_Selected_SFX_ZQ() {
 auto index=*reimpl::at<std::int32_t>(0x140a11c8c);
 if(index<0) return 0;
 void* event=foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),index);
 if(!event) return 0;
 return Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,1.0f,0,0); // 1407ffaf8 = 1.0f.
}
REIMPL_REPLACE(0x1400e8e20,leaf::Play_Selected_SFX_ZQ);
void Set_Particle_Transition_ZQ(void* self,std::int32_t index,float value,float duration) {
 void* render=static_cast<Render_Holder_ZQ*>(self)->Render;
 if(!render) return;
 // Signature from call site 140265a8c: RCX receiver, untouched EDX index, XMM2/3 parameters.
 using Get_Type_Fn=Type_Link_ZQ*(*)(void*,std::int32_t,float,float);
 auto* type=(*reinterpret_cast<Get_Type_Fn const**>(render))[4](render,index,value,duration);
 for(;type;type=type->Next) if(type==engine::graphics::Hierarchy_Type<Type_Link_ZQ>()) {
  Set_Hierarchy_Particle_Transition_ZG(render,engine::graphics::Visibility_Prefix(index),value,duration); return;
 }
}
REIMPL_REPLACE(0x140265a60,leaf::Set_Particle_Transition_ZQ);
bool Advance_Weather_ZQ(void* self) {
 auto* state=static_cast<Weather_Owner_ZQ*>(self);
 auto* list=state->List;
 if(!list) return false;
 auto count=static_cast<std::int32_t>(list->Last-list->First);
 if(!count) { state->List=nullptr; return false; }
 std::int32_t index=0;
 if(count>1) {
  state->Index=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Index)+1);
  index=state->Index;
  if(index>=count) {state->Index=0;index=0;}
  if(index<0) return false;
 }
 state->Index=index<=count?index:count;
 auto* record=reinterpret_cast<Weather_Record_ZQ*>(Get_Qword_At_Or_Zero(list,state->Index));
 auto previous=state->Weather;
 state->Current=record;state->Next=record;
 auto weather=record->Weather;state->Weather=weather;state->Intensity=record->Intensity;state->Flag=0;
 auto* mode=*engine::modes::Manager_Field<Mode_ZQ*,0x38>();
 Start_Weather_Audio_YO(static_cast<void*>(&audio::Weather_Audio()),weather,state->Intensity,mode?mode->Choice:0);
 if(count>1) {
  auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Index)+1);
  state->Next=reinterpret_cast<Weather_Record_ZQ*>(Get_Qword_At_Or_Zero(state->List,next<count?next:0));
  if(!state->Next) {state->List=nullptr;return false;}
 }
 Apply_Weather_Values_ZF(self);
 if(previous!=weather) Mark_Linked_Object_Interfaces_Dirty_OD((*engine::modes::Manager_Field<Mode_ZQ*,0x38>())->Scene);
 return true;
}
REIMPL_REPLACE(0x1404690c0,leaf::Advance_Weather_ZQ);
}

#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <windows.h>
namespace {
struct Control_ZQ { std::uint8_t Pad[0x30]; std::uint32_t Type; };
static_assert(offsetof(Control_ZQ,Type)==0x30);
struct Plan_Type_ZQ { std::uint8_t Pad[0x34]; std::uint32_t Kind; };
static_assert(offsetof(Plan_Type_ZQ,Kind)==0x34);
struct Plan_Wrapper_ZQ { std::uint8_t Pad[0x28]; Plan_Type_ZQ* Type; };
static_assert(offsetof(Plan_Wrapper_ZQ,Type)==0x28);
struct Plan_ZQ { std::uint8_t Pad[0x58]; void* Interface; std::uint8_t Pad60[0x18]; std::uint32_t Min,Max; std::uint8_t Pad80[0x10]; Plan_Wrapper_ZQ* Wrapper; };
static_assert(offsetof(Plan_ZQ,Interface)==0x58);
static_assert(offsetof(Plan_ZQ,Min)==0x78);
static_assert(offsetof(Plan_ZQ,Max)==0x7c);
static_assert(offsetof(Plan_ZQ,Wrapper)==0x90);
struct Plan_State_ZQ {
 std::uint8_t Pad[0x20]; Plan_ZQ* Plan; void* Owner; std::uint8_t Pad30[8]; void* Pending;
 std::uint8_t Pad40[4]; std::uint32_t Min,Max; std::uint8_t Active,Pad4d,Flag;
 std::uint8_t Pad4f[9]; void** First; void** Last; std::uint8_t Pad68[0x130];
 std::uint32_t Kind; std::int32_t Id; std::uint8_t Pad1a0[8]; std::uint32_t Total;
};
static_assert(offsetof(Plan_State_ZQ,Plan)==0x20);
static_assert(offsetof(Plan_State_ZQ,Owner)==0x28);
static_assert(offsetof(Plan_State_ZQ,Pending)==0x38);
static_assert(offsetof(Plan_State_ZQ,Min)==0x44);
static_assert(offsetof(Plan_State_ZQ,Max)==0x48);
static_assert(offsetof(Plan_State_ZQ,Active)==0x4c);
static_assert(offsetof(Plan_State_ZQ,Flag)==0x4e);
static_assert(offsetof(Plan_State_ZQ,First)==0x58);
static_assert(offsetof(Plan_State_ZQ,Last)==0x60);
static_assert(offsetof(Plan_State_ZQ,Kind)==0x198);
static_assert(offsetof(Plan_State_ZQ,Id)==0x19c);
static_assert(offsetof(Plan_State_ZQ,Total)==0x1a8);
struct Object_Type_Name_ZQ { std::uint8_t Pad[0x848]; std::uint8_t Name[0x20]; };
static_assert(offsetof(Object_Type_Name_ZQ,Name)==0x848);
struct Typed_Object_ZQ { std::uint8_t Pad[0x298]; Object_Type_Name_ZQ* Type; };
static_assert(offsetof(Typed_Object_ZQ,Type)==0x298);
struct Id_Record_ZQ { std::uint8_t Pad[8]; std::int32_t Id; };
static_assert(offsetof(Id_Record_ZQ,Id)==8);
struct Service_Node_ZQ { std::uint8_t Pad[8]; Service_Node_ZQ* Next; std::uint8_t Pad10[8]; void* Member; };
static_assert(offsetof(Service_Node_ZQ,Next)==8);
static_assert(offsetof(Service_Node_ZQ,Member)==0x18);
struct Service_List_ZQ { std::uint8_t Pad[8]; Service_Node_ZQ Sentinel; };
static_assert(offsetof(Service_List_ZQ,Sentinel)==8);
struct Service_Owner_ZQ { std::uint8_t Pad[0x38]; void* Store; Service_List_ZQ* List; void* Execution; std::int32_t Deadline; };
static_assert(offsetof(Service_Owner_ZQ,Store)==0x38);
static_assert(offsetof(Service_Owner_ZQ,List)==0x40);
static_assert(offsetof(Service_Owner_ZQ,Execution)==0x48);
static_assert(offsetof(Service_Owner_ZQ,Deadline)==0x50);
struct Service_Task_ZQ { void** Vtable; std::uint32_t Current,Next; std::uint8_t Pad10[0x18]; std::uint8_t Repeat; std::uint8_t Pad29[3]; float Time; void** Release; std::uint8_t Pad38[8]; std::uint8_t Membership[0x68]; std::uint8_t Finished; };
static_assert(offsetof(Service_Task_ZQ,Current)==8);
static_assert(offsetof(Service_Task_ZQ,Next)==0xc);
static_assert(offsetof(Service_Task_ZQ,Repeat)==0x28);
static_assert(offsetof(Service_Task_ZQ,Time)==0x2c);
static_assert(offsetof(Service_Task_ZQ,Release)==0x30);
static_assert(offsetof(Service_Task_ZQ,Membership)==0x40);
static_assert(offsetof(Service_Task_ZQ,Finished)==0xa8);
struct Frame_ZQ { std::uint8_t Pad[0x10]; std::int32_t Frame; };
static_assert(offsetof(Frame_ZQ,Frame)==0x10);
}
namespace leaf {
// No direct/data references reported by xref; target is void. Rule 7 permits void.
void Update_List_If_Type_ZQ(void*,void* control,void* comparator,std::uint8_t update) {
 if(control && static_cast<Control_ZQ*>(control)->Type==0xb) Update_List_Scrollbar_XQ(control,comparator,update);
}
REIMPL_REPLACE(0x1401c4b90,leaf::Update_List_If_Type_ZQ);
std::uint32_t Initialize_Plan_ZQ(void* self,void* plan,void* owner) {
 auto* state=static_cast<Plan_State_ZQ*>(self);auto* source=static_cast<Plan_ZQ*>(plan);
 state->Plan=source;state->Pending=nullptr;state->Flag=0;state->Owner=owner;
 auto* type=source->Wrapper->Type;state->Kind=type->Kind;
 bool resolved=false;
 if(state->Kind==0 && source->Interface) {
  // Signature from call site 1406c0d44: RCX interface; RDX source and R8 type remain defined from entry.
  using First_Fn=void*(*)(void*,void*,void*);
  void* object=(*reinterpret_cast<First_Fn const**>(source->Interface))[6](source->Interface,plan,type);
  if(object) {
   void* receiver=state->Plan->Interface;
   void* manager=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment);
   auto* table=*static_cast<void***>(manager);
   // Signature from call site 1406c0d6b: RCX only, other argument registers volatile.
   using Object_Fn=Typed_Object_ZQ*(*)(void*);
   auto* item=(*reinterpret_cast<Object_Fn const**>(receiver))[6](receiver);
   // Signature from call site 1406c0d8a: RCX manager, RDX type name, R8 output id.
   reinterpret_cast<void(*)(void*,void*,std::int32_t*)>(table[4])(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment),&item->Type->Name,&state->Id);
   resolved=true;
  }
 }
 if(!resolved) {
  if(state->Kind==1) state->Id=static_cast<Id_Record_ZQ*>(Find_Global_Child_SF(state->Plan->Wrapper->Type))->Id;
  else state->Id=-1;
 }
 Initialize_Property_Lists_TK();
 engine::ai::Property_Estimate_Mode()=1;
 Select_Production_Candidates_YY(self);
 if(state->Active) {
  state->Plan->Max=state->Max;state->Plan->Min=state->Min;
  if(state->Last-state->First) {
   std::uint32_t index=0;
   do { if(state->First[index]) state->Total+=static_cast<std::uint32_t>(Field_Pair_By_Index(state->First[index],static_cast<std::int32_t>(state->Kind))); ++index; }
   while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(state->Last-state->First));
  }
 }
 return state->Active;
}
REIMPL_REPLACE(0x1406c0d00,leaf::Initialize_Plan_ZQ);
void Service_Tasks_ZQ(void* self) {
 auto* owner=static_cast<Service_Owner_ZQ*>(self);
 ServicedAISystemClass_Schedule_MM(self);
 if(owner->Execution) {
  auto* mode=*engine::modes::Manager_Field<Frame_ZQ*,0x38>();
  if((mode?mode->Frame:0)>=owner->Deadline) {
   owner->Deadline=static_cast<std::int32_t>(static_cast<std::uint32_t>(mode?mode->Frame:0)+90);
   engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Paths);
   Build_Execution_Paths_NI(owner->Execution);
  }
 }
 if(owner->Store) { engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Store); Service_Free_Store_ZB(owner->Store); }
 auto* list=owner->List;auto* sentinel=&list->Sentinel;auto* node=sentinel->Next;
 while(node!=sentinel) {
  auto* task=node->Member?reinterpret_cast<Service_Task_ZQ*>(static_cast<std::uint8_t*>(node->Member)-0x40):nullptr;
  // Signature from call site 14052664e: RCX task, EDX event 1, R8D current state.
  using Event_Fn=void(*)(void*,std::uint32_t,std::uint32_t);
  reinterpret_cast<Event_Fn>(task->Vtable[1])(task,1,task->Current);
  std::int32_t remaining=50;
  while(task->Repeat && --remaining>=0) {
   // Signature from call site 140526678: same slot, event 3 and current state.
   auto fn=reinterpret_cast<Event_Fn>(task->Vtable[1]);auto current=task->Current;task->Repeat=0;fn(task,3,current);
   task->Current=task->Next;
   const auto ticks=engine::timing::Clock_Ticks(); // verified IAT: timeGetTime.
   const auto elapsed=static_cast<std::uint32_t>(ticks-engine::timing::Clock_Origin());
   task->Time=static_cast<float>(static_cast<std::uint64_t>(elapsed))/1000.0f; // 1408007f8.
   // Signature from call site 1405266ad: RCX task, EDX event 2, R8D current state.
   reinterpret_cast<Event_Fn>(task->Vtable[1])(task,2,task->Current);
  }
  // Null node member uses absolute 0xa8 in the original as well.
  auto* finished=node->Member?static_cast<std::uint8_t*>(node->Member)+0x68:reinterpret_cast<std::uint8_t*>(0xa8);
  if(*finished) {
   task=node->Member?reinterpret_cast<Service_Task_ZQ*>(static_cast<std::uint8_t*>(node->Member)-0x40):nullptr;
   if(task) {
    node=node->Next;
    if(Detach_Intrusive_Membership_BP(list,&task->Membership)) {
     // Signature from call site 1405266f7: RCX release interface only.
     reinterpret_cast<void(*)(void*)>(task->Release[1])(&task->Release);
    }
   }
  } else node=node->Next;
 }
}
REIMPL_REPLACE(0x140526590,leaf::Service_Tasks_ZQ);
}

#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
namespace {
// Original names unknown; audio type fields and selection list from 1400442f0/140044ba0.
struct Audio_Type_ZQ { std::uint8_t Pad[0xf8]; game_stl::String Name; std::uint8_t Pad118[0xe98]; void* Move; std::uint8_t Padfb8[0x78]; void* Group_Move; std::uint8_t Pad1038[0x18]; void* Response; std::uint8_t Pad1058[0x358]; void* Selectable; std::uint8_t Pad13b8[8]; void* Detectable; };
static_assert(offsetof(Audio_Type_ZQ,Name)==0xf8);
static_assert(offsetof(Audio_Type_ZQ,Move)==0xfb0);
static_assert(offsetof(Audio_Type_ZQ,Group_Move)==0x1030);
static_assert(offsetof(Audio_Type_ZQ,Response)==0x1050);
static_assert(offsetof(Audio_Type_ZQ,Selectable)==0x13b0);
static_assert(offsetof(Audio_Type_ZQ,Detectable)==0x13c0);
struct Audio_Object_ZQ { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x23c]; Audio_Type_ZQ* Type; std::uint8_t Pad2a0[0x96]; std::uint8_t Flag336,Flag337; std::uint8_t Pad338[0x10]; std::uint8_t Flag348; };
static_assert(offsetof(Audio_Object_ZQ,Owner)==0x58);
static_assert(offsetof(Audio_Object_ZQ,Type)==0x298);
static_assert(offsetof(Audio_Object_ZQ,Flag336)==0x336);
static_assert(offsetof(Audio_Object_ZQ,Flag337)==0x337);
static_assert(offsetof(Audio_Object_ZQ,Flag348)==0x348);
struct Selection_ZQ { std::uint8_t Pad[0x48]; Audio_Object_ZQ** Objects; std::int32_t Count; };
static_assert(offsetof(Selection_ZQ,Objects)==0x48);
static_assert(offsetof(Selection_ZQ,Count)==0x50);
// Signature from call sites 140044333/3b6/3db and 140044be7/c3e: RCX mode only.
std::uint8_t Mode_Flag_ZQ(void* mode,std::size_t slot) { using Fn=std::uint8_t(*)(void*); return (*reinterpret_cast<Fn const**>(mode))[slot](mode); }
std::int32_t Mode_Id_ZQ(void* mode) { using Fn=std::int32_t(*)(void*); return (*reinterpret_cast<Fn const**>(mode))[28](mode); }
void* Point_Audio_ZQ(Audio_Type_ZQ* type,const float* point) {
 if(leaf::Has_Selectable_At_Point_ZD(point)) return type->Selectable;
 if(leaf::Has_Detectable_Object_At_ZC(point)) return type->Detectable;
 return nullptr;
}
}
namespace leaf {
void Play_Selection_Move_ZQ(void* self,const float* point) {
 auto* selected=static_cast<Audio_Object_ZQ*>(Select_Minimum_Ranked_OK(self,1));if(!selected)return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return;
 if(Mode_Flag_ZQ(mode,31)==1) {
  void* event=selected->Type->Move;
  if(!event) { Debug_Printf("WARNING: %s has no Fleet Move SFXEvent defined.\012",selected->Type->Name.c_str());event=Select_Type_Icon_CO(selected->Type,selected);if(!event)return; }
  Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),event,selected,0.0f,0);return;
 }
 mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode || Mode_Flag_ZQ(mode,30)!=1)return;
 mode=*engine::modes::Manager_Field<void*,0x38>();
 auto id=mode?Mode_Id_ZQ(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 void* event=(id==2 && point)?Point_Audio_ZQ(selected->Type,point):nullptr;
 auto* selection=static_cast<Selection_ZQ*>(self);std::int32_t count=0;
 for(std::int32_t i=0,n=selection->Count;i<n;++i) {auto* obj=selection->Objects[i];if(obj->Flag348==0xff && obj->Flag336==0xff && obj->Flag337==0xff)++count;}
 if(!event && count>1)event=selected->Type->Group_Move;
 if(!event)event=Select_Type_Icon_CO(selected->Type,selected);if(!event)return;
 auto playing=Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),event,selected,0.0f,0);
 auto n=selection->Count;if(playing==-1 || !n || (n==1 && *selection->Objects==selected))return;
 auto maximum=n-1;std::uint32_t attempts=0;Audio_Object_ZQ* other;
 do {
  auto index=foundation::random_integer(&foundation::Free_Random_State(),0,maximum);
  other=selection->Objects[index];if(other==selected) {if(++attempts>50)return;continue;}
  if(other)break;
 }while(true);
 if(other->Type!=selected->Type && !Has_Unit_Ability_VO(other,0x2e) && other->Type->Response) Set_Notification_Target(audio::Primary_Sound_Manager_Field<void,0x0>(),playing,other->Type->Response,other);
}
REIMPL_REPLACE(0x1400442f0,leaf::Play_Selection_Move_ZQ);
void Play_Owned_Object_Move_ZQ(void*,void* object,const float* point) {
 if(!object)return;auto* obj=static_cast<Audio_Object_ZQ*>(object);
 if(obj->Owner!=Current_Pointer_Field_4C(::players::Primary_Field<void>()))return;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto fallback=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 std::int32_t id=fallback;
 if(mode) {id=Mode_Id_ZQ(mode);mode=*engine::modes::Manager_Field<void*,0x38>();fallback=*engine::modes::Manager_Field<std::int32_t,0x1c>();}
 void* event=nullptr;
 if(!id) {
  event=obj->Type->Move;
  if(!event)Debug_Printf("WARNING: %s has no Fleet Move SFXEvent defined.\012",obj->Type->Name.c_str());
 } else {
  auto current=mode?Mode_Id_ZQ(mode):fallback;
  if(current==2 && point) event=Point_Audio_ZQ(obj->Type,point);
 }
 if(!event)event=Select_Type_Icon_CO(obj->Type,obj);
 if(event)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),event,obj,0.0f,0);
}
REIMPL_REPLACE(0x140044ba0,leaf::Play_Owned_Object_Move_ZQ);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include <cstring>
namespace {
struct Text_Command_ZQ { std::uint8_t Pad[0x50]; game_stl::String Key,Duration,Type,Remove,Hidden,Color,Category; };
static_assert(offsetof(Text_Command_ZQ,Key)==0x50);
static_assert(offsetof(Text_Command_ZQ,Duration)==0x70);
static_assert(offsetof(Text_Command_ZQ,Type)==0x90);
static_assert(offsetof(Text_Command_ZQ,Remove)==0xb0);
static_assert(offsetof(Text_Command_ZQ,Hidden)==0xd0);
static_assert(offsetof(Text_Command_ZQ,Color)==0xf0);
static_assert(offsetof(Text_Command_ZQ,Category)==0x110);
// Original name unknown; movement search arguments copied fieldwise at 14067b4cd..5a8.
struct Search_Args_ZQ {
 float Position[3],Direction[3]; void* Object; std::uint32_t A20,A24,A28,A2c; float Value30;
 std::uint32_t A34; std::uint8_t Flag38,Pad39[3]; std::uint32_t A3c,A40;
 std::uint8_t Flag44,Flag45,Pad46[2]; std::uint32_t A48;
};
static_assert(offsetof(Search_Args_ZQ,Position)==0);
static_assert(offsetof(Search_Args_ZQ,Direction)==0xc);
static_assert(offsetof(Search_Args_ZQ,Object)==0x18);
static_assert(offsetof(Search_Args_ZQ,A20)==0x20);
static_assert(offsetof(Search_Args_ZQ,A24)==0x24);
static_assert(offsetof(Search_Args_ZQ,A28)==0x28);
static_assert(offsetof(Search_Args_ZQ,A2c)==0x2c);
static_assert(offsetof(Search_Args_ZQ,Value30)==0x30);
static_assert(offsetof(Search_Args_ZQ,A34)==0x34);
static_assert(offsetof(Search_Args_ZQ,Flag38)==0x38);
static_assert(offsetof(Search_Args_ZQ,A3c)==0x3c);
static_assert(offsetof(Search_Args_ZQ,A40)==0x40);
static_assert(offsetof(Search_Args_ZQ,Flag44)==0x44);
static_assert(offsetof(Search_Args_ZQ,Flag45)==0x45);
static_assert(offsetof(Search_Args_ZQ,A48)==0x48);
struct Path_Cursor_ZQ { game_stl::Vector<void*> Storage; std::uint8_t Path[0x58]; };
static_assert(offsetof(Path_Cursor_ZQ,Storage)==0);
static_assert(offsetof(Path_Cursor_ZQ,Path)==0x18);
static_assert(sizeof(Path_Cursor_ZQ)==0x70);
struct Path_Range_ZQ { std::uint8_t* First; std::uint8_t* Last; };
static_assert(offsetof(Path_Range_ZQ,First)==0);
static_assert(offsetof(Path_Range_ZQ,Last)==8);
struct Spatial_Search_ZQ { std::uint8_t Pad0[0x20]; std::uint32_t State; float Position[3]; std::uint8_t Pad30[0x18]; float Radius; std::uint8_t Tail[0x64]; };
static_assert(offsetof(Spatial_Search_ZQ,State)==0x20);
static_assert(offsetof(Spatial_Search_ZQ,Position)==0x24);
static_assert(offsetof(Spatial_Search_ZQ,Radius)==0x48);
static_assert(sizeof(Spatial_Search_ZQ)==0xb0);
}
namespace leaf {
void Execute_Text_Command_ZQ(void* self) {
 auto* command=static_cast<Text_Command_ZQ*>(self);if(!command->Key.Size)return;
 float duration=5.0f; // 140803520.
 if(command->Duration.Size) duration=static_cast<float>(foundation::Parse_Double(command->Duration.c_str()));
 void* type=command->Type.Size?Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),command->Type.c_str()):nullptr;
 std::uint8_t hidden=1;if(command->Hidden.Size)hidden=foundation::Parse_Integer(command->Hidden.c_str())!=0;
 float color[4];Copy_Float4(color,engine::config::Game_Constants_Field<float,0x1280>());std::uint8_t gated=1;
 if(command->Category.Size) {
  std::string category(command->Category.c_str());
  foundation::Uppercase(category.data());
  if(category=="HINT") {
   game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=17;name.Capacity=31;
   std::memcpy(name.Pointer,"GUI_Text_Hint_SFX",18);
   Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);game_stl::Tidy(&name);
   std::memcpy(color,engine::config::Game_Constants_Field<float,0x1250>(),16);gated=0;
  } else if(category=="SYSTEM") {std::memcpy(color,engine::config::Game_Constants_Field<float,0x1260>(),16);gated=0;}
  else if(category=="TASK") {std::memcpy(color,engine::config::Game_Constants_Field<float,0x1270>(),16);gated=0;}
  else gated=category!="ALIEN_SPEECH";
 }
 if(command->Color.Size) {
  // FoC story text uses a space-delimited RGB triple. A short tuple
  // leaves the selected category color intact.
  std::string buffer(command->Color.c_str());
  char* context=nullptr;
  const auto* red=strtok_s(buffer.data()," ",&context);
  const auto* green=red?strtok_s(nullptr," ",&context):nullptr;
  const auto* blue=green?strtok_s(nullptr," ",&context):nullptr;
  if(blue) {
   Store_Byte_As_Unit_Float_LO_Entry(color,static_cast<std::uint8_t>(foundation::Parse_Integer(red)));
   engine::graphics::Set_Color_Green(color,static_cast<std::uint8_t>(foundation::Parse_Integer(green)));
   engine::graphics::Set_Color_Blue(color,static_cast<std::uint8_t>(foundation::Parse_Integer(blue)));
  }
 }
 if(command->Remove.Size)Remove_Named_Text_VT(engine::ui::Command_Bar_At<void,0x140b27f60>(),command->Key.c_str());
 else Add_Localized_Screen_Text_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(),command->Key.c_str(),duration,type,hidden,color,gated);

}
REIMPL_REPLACE(0x1404614a0,leaf::Execute_Text_Command_ZQ);
std::uint32_t Find_Path_Position_ZQ(void* self,const void* arguments,float padding,float* output) {
 engine::pathfinding::Land_Search search(arguments);
 auto* dst=&search.Query;
 Path_Cursor_ZQ cursor;
 reimpl::original<void*(*)(void*)>(0x1405c4720)(&cursor);
 std::uint8_t result=0;
 if(Copy_Adjusted_Current_Path_UN(self,&cursor)) {
  Spatial_Search_ZQ spatial;Construct_Spatial_State_KL(&spatial,dst->Object);float distance=0.0f;
  auto* range=reinterpret_cast<Path_Range_ZQ*>(&cursor.Path);
  auto count=static_cast<std::uint32_t>((range->Last-range->First)/0x34)-1;
  auto* position=static_cast<float*>(Get_Entry_Clamped(&cursor.Path,count));
  spatial.Position[0]=position[0];spatial.Position[1]=position[1];spatial.Position[2]=position[2];spatial.State=1;
  void* token=reimpl::original<void*(*)()>(0x140047780)();
  spatial.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(token,dst->Object);
  Reset_Movement_Previews_UT(&spatial);
  float next[4]; // [rsp+40..50], untouched before the query.
  result=static_cast<std::uint8_t>(Find_Clear_Path_Position_ZE(self,&cursor,padding,&distance,output,next,nullptr,&spatial));
  Destroy_Path_Storage_UP(&spatial);
 }
 reinterpret_cast<LocomotorSubObject*>(&cursor.Path)->~LocomotorSubObject();
 if(cursor.Storage.First)game_stl::Deallocate_Bytes(cursor.Storage.First,cursor.Storage.capacity()*8);
 return result;
}
REIMPL_REPLACE(0x14067b4c0,leaf::Find_Path_Position_ZQ);
}

#include "game/anim/animation_bits.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include <intrin.h>
namespace {
struct Triple_ZQ {float X,Y,Z;};
static_assert(offsetof(Triple_ZQ,X)==0);
static_assert(offsetof(Triple_ZQ,Y)==4);
static_assert(offsetof(Triple_ZQ,Z)==8);
static_assert(sizeof(Triple_ZQ)==12);
struct Formation_ZQ {std::uint8_t Pad[0x28];void* World;std::uint8_t Pad30[2];std::uint8_t Facing,Project,Valid;std::uint8_t Pad35[0x93];game_stl::Vector<void*> Renderables;std::uint8_t Pade0[0x10];Triple_ZQ From,Position,Angles;std::uint8_t Pad114[0xc];Triple_ZQ To;};
static_assert(offsetof(Formation_ZQ,World)==0x28);
static_assert(offsetof(Formation_ZQ,Facing)==0x32);
static_assert(offsetof(Formation_ZQ,Project)==0x33);
static_assert(offsetof(Formation_ZQ,Valid)==0x34);
static_assert(offsetof(Formation_ZQ,Renderables)==0xc8);
static_assert(offsetof(Formation_ZQ,From)==0xf0);
static_assert(offsetof(Formation_ZQ,Position)==0xfc);
static_assert(offsetof(Formation_ZQ,Angles)==0x108);
static_assert(offsetof(Formation_ZQ,To)==0x120);
struct Formation_Type_ZQ {std::uint8_t Pad[0x658];float Scale;};
static_assert(offsetof(Formation_Type_ZQ,Scale)==0x658);
struct Formation_Object_ZQ {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x23c];Formation_Type_ZQ* Type;std::uint8_t Pad2a0[0x10];void* Parent;};
static_assert(offsetof(Formation_Object_ZQ,Owner)==0x58);
static_assert(offsetof(Formation_Object_ZQ,Type)==0x298);
static_assert(offsetof(Formation_Object_ZQ,Parent)==0x2b0);
}
namespace leaf {
std::uint8_t Apply_Formation_ZQ(void* self,void* objects,std::uint8_t bypass,std::uint8_t apply,std::uintptr_t,std::uint8_t deferred,std::uint8_t lights) {
 auto* formation=static_cast<Formation_ZQ*>(self);auto* input=static_cast<game_stl::Vector<Formation_Object_ZQ*>*>(objects);
 if(!(static_cast<std::uint64_t>(input->Last-input->First)))return 0;
 Triple_ZQ position=formation->Position;
 if(!formation->Facing){position.Z+=formation->To.Z-formation->From.Z;position.Y+=formation->To.Y-formation->From.Y;position.X+=formation->To.X-formation->From.X;}
 Triple_ZQ angles=formation->Angles;
 if(formation->Facing){Triple_ZQ temp;angles=*static_cast<Triple_ZQ*>(Direction_To_Euler_BV(&temp,&formation->From,&formation->To));}
 Clear_Setup_Attachments_PN(self);
 engine::modes::Formation_Points<Triple_ZQ> scratch;
 engine::modes::Formation_Flags flags;
 auto* positions=&scratch.Values;
 auto* bits=&flags.Values;
 auto* first=*input->First;void* type=first->Type;auto count=static_cast<std::uint32_t>(input->Last-input->First);
 if(first->Parent){type=Query_Slot2_Then_Forward(first->Parent);count=0;first=*input->First;}
 formation->Valid=Build_Formation_Positions_ZE(*engine::modes::Manager_Field<void*,0x38>(),&position.X,&angles.X,type,first->Owner,0,positions,bits,count,0,objects,0,1);
 if(positions->Last-positions->First!=input->Last-input->First)return 0;
 float color[4];Copy_Float4(color,engine::config::Game_Constants_Field<float,0x114c>());
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(input->Last-input->First);++i){
  auto* object=input->First[i];Triple_ZQ point=positions->First[i];
  auto flag=bits->Data[static_cast<std::int32_t>(i)>>3] & (1u<<(i&7));
  bool highlight=!flag;
  if(!bypass){void* grid=Indexed_Element_Or_Null_Entry(formation->World,object->Owner);if(Grid_Point_Is_Clear_KL(grid,&point.X))highlight=true;}
  if(highlight && lights){
   gameobject::Set_Light_Effect_State(static_cast<GameObjectClass*>(static_cast<void*>(object)),1);
   float copied[4];std::memcpy(copied,color,12);gameobject::Set_Light_Effect_Chunk1(static_cast<GameObjectClass*>(static_cast<void*>(object)),reinterpret_cast<std::int32_t*>(copied));
   gameobject::Set_Light_Effect_Float_24(static_cast<GameObjectClass*>(static_cast<void*>(object)),(0x1.bc16d6p+59f));
   Ensure_Holder_And_Set_Ratio_Entry(object);
  }else gameobject::Set_Light_Effect_State(static_cast<GameObjectClass*>(static_cast<void*>(object)),0);
  if(apply && formation->Valid){
   if(deferred){void* event=game_stl::Game_New(0x60);if(event)event=reimpl::original<void*(*)(void*)>(0x1405aea90)(event);reimpl::original<void(*)(void*,void*,const float*,float)>(0x1405aeec0)(event,object,&point.X,angles.Z);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);}
   else Set_Ground_Position_TX(object,&point.X,angles.Z);
  }else if(i<static_cast<std::uint32_t>(formation->Renderables.Last-formation->Renderables.First) && (formation->Facing || formation->Project)){
   Apply_Ground_Transform_TV(self,&point.X,&angles.X,formation->Renderables.First[i],object->Type);
   Set_Renderable_Scale_PB(formation->Renderables.First[i],object->Type->Scale);
   Update_Projected_Position_BZ(formation->Renderables.First[i],&point.X,angles.Z,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),0);
  }
 }
 auto result=formation->Valid;return result;
}
REIMPL_REPLACE(0x1403bd840,leaf::Apply_Formation_ZQ);
}

#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
struct Scoring_ZQ {std::uint8_t Pad[0x10];void* Script;};
static_assert(offsetof(Scoring_ZQ,Script)==0x10);
struct Signal_Data_ZQ {void** Vtable;void* Type;void* Unused;void* Old;void* New;std::int32_t Pad28,Id;void* Object;};
static_assert(offsetof(Signal_Data_ZQ,Vtable)==0);
static_assert(offsetof(Signal_Data_ZQ,Type)==8);
static_assert(offsetof(Signal_Data_ZQ,Old)==0x18);
static_assert(offsetof(Signal_Data_ZQ,New)==0x20);
static_assert(offsetof(Signal_Data_ZQ,Id)==0x2c);
static_assert(offsetof(Signal_Data_ZQ,Object)==0x30);
struct Signal_Mode_Link_ZQ {std::uint8_t Pad[0x20];void* Mode;};
static_assert(offsetof(Signal_Mode_Link_ZQ,Mode)==0x20);
struct Signal_Object_ZQ {void** Vtable;std::uint8_t Pad8[0x10];void* Objects;std::uint8_t Pad20[0x30];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Owner;std::uint8_t Pad5c[0x23c];void* Type;std::uint8_t Pad2a0[0x18];Signal_Mode_Link_ZQ* Mode;std::uint8_t Pad2c0[0x70];std::int8_t Killer;std::uint8_t Pad331[5];std::uint8_t Flag336;};
static_assert(offsetof(Signal_Object_ZQ,Vtable)==0);
static_assert(offsetof(Signal_Object_ZQ,Objects)==0x18);
static_assert(offsetof(Signal_Object_ZQ,Id)==0x50);
static_assert(offsetof(Signal_Object_ZQ,Owner)==0x58);
static_assert(offsetof(Signal_Object_ZQ,Killer)==0x330);
static_assert(offsetof(Signal_Object_ZQ,Type)==0x298);
static_assert(offsetof(Signal_Object_ZQ,Mode)==0x2b8);
static_assert(offsetof(Signal_Object_ZQ,Flag336)==0x336);
struct Object_List_ZQ {std::uint8_t Pad[0x68];std::int32_t Count;};
static_assert(offsetof(Object_List_ZQ,Count)==0x68);
struct Type_Flag_ZQ {std::uint8_t Pad[0x3b];std::uint8_t Excluded;};
static_assert(offsetof(Type_Flag_ZQ,Excluded)==0x3b);
struct Lua_Arguments_ZQ {void** Vtable;std::uint8_t Pad8[8];game_stl::Vector<void*> Values;};
static_assert(offsetof(Lua_Arguments_ZQ,Vtable)==0);
static_assert(offsetof(Lua_Arguments_ZQ,Values)==0x10);
// LuaValue slots 0/1 use the common refcount implementations 1401f92b0/1401f92c0.
// Signature from the refcount call sites throughout 140486970: RCX value only.
void Retain_ZQ(void* value){if(value){using Fn=void(*)(void*);(*reinterpret_cast<Fn const**>(value))[0](value);}}
void Release_ZQ(void* value){if(value){using Fn=void(*)(void*);(*reinterpret_cast<Fn const**>(value))[1](value);}}
void Append_Argument_ZQ(Lua_Arguments_ZQ* args,void* value){
 Retain_ZQ(value);auto* end=args->Values.Last;
 if(end==args->Values.End)leaf::Insert_Ref_Vector_TB(&args->Values,end,&value);
 else{*end=value;Retain_ZQ(value);++args->Values.Last;}Release_ZQ(value);
}
Lua_Arguments_ZQ* Begin_Arguments_ZQ(void* value){
 if(!value)return nullptr;auto* args=reinterpret_cast<Lua_Arguments_ZQ*>(luascript::Alloc_Lua_Table());
 Append_Argument_ZQ(args,value);Retain_ZQ(args);return args;
}
void Finish_Arguments_ZQ(void* script,Lua_Arguments_ZQ* args,const char* text){
 void* result;leaf::Invoke_Named_Callback_YW(script,&result,text,args,0);Release_ZQ(result);
 leaf::Queue_Sole_Reference_UQ(&args,0,0,0);Release_ZQ(args);
}
// Signature from call sites 140486bc3/140486a3a: RCX mode, result EAX.
std::int32_t Signal_Mode_ZQ(void* object){using Fn=std::int32_t(*)(void*);return (*reinterpret_cast<Fn const**>(object))[28](object);}
// Signature from the slot-2 call sites: RCX object, EDX interface index; RAX pointer result.
void* Signal_Interface_ZQ(void* object,std::uint32_t index){using Fn=void*(*)(void*,std::uint32_t);return (*reinterpret_cast<Fn const**>(object))[2](object,index);}
bool Signal_Type_ZQ(Signal_Data_ZQ* data,const void* wanted,void* sender){
 if(!data)return false;
 // Signature from call site 140486c76 (and 140486e86): RCX data, untouched RDX sender,
 // R9 data; R8 holds the switch target and is scratch (CODEX_INDIRECT rule 6).
 using Fn=const void*(*)(void*);
 (void)sender;const void* type=reinterpret_cast<Fn>(data->Vtable[0])(data);
 while(type){if(type==wanted)return true;std::memcpy(&type,static_cast<const std::uint8_t*>(type)+8,sizeof type);}
 return false;
}
struct Lua_Pointer_ZQ {void** Vtable;std::uint32_t References;std::uint32_t Pad;void* Value;};
static_assert(offsetof(Lua_Pointer_ZQ,References)==8);
static_assert(offsetof(Lua_Pointer_ZQ,Value)==0x10);
}
namespace leaf {
static void Receive_Scoring_Signal_Impl_ZQ(void* self,void* sender,std::uint32_t signal,void* payload){
 if(signal-2>0x25)return;
 // Object registration and mode teardown are native even after the Lua
 // thread finishes. Other events can only deliver scoring callbacks.
 if(signal!=4 && signal!=0x1c && signal!=0x23 && signal!=0x24 &&
    !engine::ai::Scoring_Script_State(self))return;
 auto* state=static_cast<Scoring_ZQ*>(self);auto* data=static_cast<Signal_Data_ZQ*>(payload);
 auto* object=sender?reinterpret_cast<Signal_Object_ZQ*>(static_cast<std::uint8_t*>(sender)-0x38):nullptr;
 switch(signal){
 case 2:case 3:case 4:{
  bool matches=Signal_Type_ZQ(data,engine::production::Construction_Type(),sender);
  if(signal!=4 && !object)return;
  if(!matches)return;
  Signal_Object_ZQ* produced=nullptr;
  if(signal==4){
   produced=static_cast<Signal_Object_ZQ*>(data->Object);
   if(produced){if(produced->Flag336!=0xff)produced=static_cast<Signal_Object_ZQ*>(reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x140432710)(Signal_Interface_ZQ(produced,4),produced,0));Listen_To_Scoring_Object_SN(self,produced);}
  }
  if(signal==4 && !engine::ai::Scoring_Script_State(self))return;
  void* type=data->Type;if(signal!=4 && !type)return;if(!object)return;
  auto* args=Begin_Arguments_ZQ(Wrap_Game_Object_RP(object,state->Script,1));
  if(signal==4 && produced)Append_Argument_ZQ(args,Wrap_Game_Object_RP(produced,state->Script,1));
  else if(signal!=4 || type)Append_Argument_ZQ(args,Create_Type_Wrapper_YD(type,state->Script));
  else{Release_ZQ(args);return;}
  Finish_Arguments_ZQ(state->Script,args,signal==2?"Galactic_Production_Begin_Event":signal==3?"Galactic_Production_Canceled_Event":"Galactic_Production_End_Event");return;
 }
 case 0xe:{
  if(!Signal_Type_ZQ(data,engine::production::Ownership_Change_Type(),sender))return;
  void* old=data->Old;void* next=data->New;if(old==next)return;
  auto nextid=next?static_cast<Player_ZQ*>(next)->Id:-1;auto oldid=old?static_cast<Player_ZQ*>(old)->Id:-1;if(!object)return;
  auto* args=Begin_Arguments_ZQ(Wrap_Game_Object_RP(object,state->Script,1));
  void* nextplayer=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),nextid);
  void* oldplayer=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),oldid);
  if(!nextplayer)nextplayer=::collision::Find_Flagged_Owner(::players::Primary_Field<void>());
  if(!oldplayer)oldplayer=::collision::Find_Flagged_Owner(::players::Primary_Field<void>());
  if(nextplayer && oldplayer){Append_Argument_ZQ(args,Get_Player_Result_QQ(nextplayer,state->Script));Append_Argument_ZQ(args,Get_Player_Result_QQ(oldplayer,state->Script));Finish_Arguments_ZQ(state->Script,args,"Galactic_Planet_Faction_Change");}
  else{Queue_Sole_Reference_UQ(&args,0,0,0);Release_ZQ(args);}return;
 }
 case 0x1c:Listen_To_Scoring_Object_SN(self,payload);return;
 case 0x22:{
  if(!Signal_Type_ZQ(data,engine::production::Construction_Type(),sender))return;
  void* item=nullptr;if(data->Id!=0x3fffff)item=::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZQ*,0x38>())->Scene,static_cast<std::uint32_t>(data->Id));
  void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(data->New)));
  Send_Tactical_Production_End_ZC(self,item,data->Type,player);return;
 }
 case 0x23:{
  auto* mode=static_cast<Signal_Object_ZQ*>(payload);
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),mode->Objects,self,0x1c);
  auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
  for(std::int32_t i=0;i<static_cast<std::int32_t>(players->Last-players->First);++i){
   void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(players,i);
   if(player)Attach_Signal_If_Present_QP(statics::Signal_Generator(),player,self,0x22);
  }
  for(std::int32_t i=0;i<static_cast<Object_List_ZQ*>(mode->Objects)->Count;++i){
   auto* item=static_cast<Signal_Object_ZQ*>(Cached_List_Element_At_Entry(mode->Objects,i));
   if(!Signal_Mode_ZQ(mode)){if(Signal_Interface_ZQ(item,3))Attach_Scoring_Objects_TC(self,item);}
   else if(!static_cast<Type_Flag_ZQ*>(item->Type)->Excluded && !Signal_Interface_ZQ(item,8) && !Signal_Interface_ZQ(item,0xc))Listen_To_Scoring_Object_SN(self,item);
  }
  Send_Game_Mode_Starting_Event_ZB(self,payload);return;
 }
 case 0x24:{
  auto* mode=static_cast<Signal_Object_ZQ*>(payload);Send_Game_Mode_Ending_Event_ZB(self,payload);if(engine::ai::Scoring_Retiring(self))return;
  if(!Signal_Mode_ZQ(mode)){
   Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),self);
   Attach_Signal_If_Present_QP(statics::Signal_Generator(),engine::modes::Manager_Field<void,0x0>(),self,0x23);
   Attach_Signal_If_Present_QP(statics::Signal_Generator(),engine::modes::Manager_Field<void,0x0>(),self,0x24);
  }
  Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),mode->Objects,self,0x1c);return;
 }
 case 0x25:{
  for(std::int32_t i=0;i<2;++i)if(static_cast<std::int32_t>(collision::Type_Behavior_Index(object->Type,static_cast<std::int32_t>(i)))==0x2e)return;
  const auto mode=Signal_Mode_ZQ(object->Mode->Mode);
  if(engine::development::Trace_Battle_Scoring())
   std::fprintf(stderr,"Fork scoring event: mode=%d id=%u owner=%d killer=%d type=%s\n",mode,object->Id,object->Owner,int(object->Killer),engine::development::Scoring_Type_Name(object->Type));
  if(!mode)Send_Galactic_Destroyed_Event_ZC(self,object);else Tactical_Unit_Destroyed_Event_ZF(self,object);return;
 }
 case 0x26:{
  if(!object)return;auto* args=Begin_Arguments_ZQ(Wrap_Game_Object_RP(object,state->Script,1));
  void* type=static_cast<void*>(tiny::Planetary_Type_Through_Object(Signal_Interface_ZQ(object,3),object));
  if(type)Append_Argument_ZQ(args,Create_Type_Wrapper_YD(type,state->Script));
  else{
   auto* value=static_cast<Lua_Pointer_ZQ*>(game_stl::Game_New(0x18));
   if(value){value->References=0;value->Value=nullptr;engine::lua::Initialize_Pointer_Header(value,engine::lua::Pointer_Kind::Pointer);reinterpret_cast<RefCountClass*>(value)->RefCountClass::AddRef();}
   // This constructor already acquired the temporary reference; append does not acquire it twice.
   void* temporary=value;auto* end=args->Values.Last;
   if(end==args->Values.End)Insert_Ref_Vector_TB(&args->Values,end,&temporary);
   else{*end=temporary;Retain_ZQ(temporary);++args->Values.Last;}Release_ZQ(temporary);
  }
  if(payload)Append_Argument_ZQ(args,Create_Type_Wrapper_YD(payload,state->Script));
  Finish_Arguments_ZQ(state->Script,args,"Galactic_Starbase_Level_Change");return;
 }
 case 0x27:{
  if(!object || !payload)return;
  auto* args=Begin_Arguments_ZQ(Create_Type_Wrapper_YD(GameObject_Get_Effective_Type_OV(object),state->Script));
  Append_Argument_ZQ(args,Wrap_Game_Object_RP(payload,state->Script,1));Finish_Arguments_ZQ(state->Script,args,"Galactic_Neutralized_Event");return;
 }
 default:return;
 }
}
void Receive_Scoring_Signal_ZQ(void* self,void* sender,std::uint32_t signal,void* payload){
 struct Context{void* Self;void* Sender;std::uint32_t Signal;void* Payload;} context{self,sender,signal,payload};
 engine::ai::Run_Scoring_Operation(self,+[](void* p)->std::uint32_t{auto& c=*static_cast<Context*>(p);Receive_Scoring_Signal_Impl_ZQ(c.Self,c.Sender,c.Signal,c.Payload);return 1;},&context);
}
REIMPL_REPLACE(0x140486970,leaf::Receive_Scoring_Signal_ZQ);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_hk/leaf_api_hk.hpp"
#include "game/render/terrain_cell_loading.hpp"
#include "game/render/terrain_header.hpp"
#include "game/render/terrain_decal_loading.hpp"
#include "game/render/terrain_source.hpp"
namespace {
std::int32_t Color_Capacity_ZQ(std::uint32_t value){return static_cast<std::int32_t>(value<<1)>>1;}
}
namespace leaf {
bool Load_Terrain_ZQ(void* self,ChunkReaderClass* reader){return engine::graphics::Load_Terrain_Section_With_Shared_Quality(self,*reader);}
REIMPL_REPLACE(0x140132a30,leaf::Load_Terrain_ZQ);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
namespace {
// Original names unknown: neutralization configuration and cost records, 1406171e0.
struct Cost_Value_ZQ {float Amount;std::uint8_t Pad[0xc];leaf_h::RecordKey Key;};
static_assert(offsetof(Cost_Value_ZQ,Amount)==0);
static_assert(offsetof(Cost_Value_ZQ,Key)==0x10);
static_assert(sizeof(Cost_Value_ZQ)==0x30);
struct Cost_Node_ZQ {
 Cost_Node_ZQ *Left,*Parent,*Right;std::uint8_t Color,Nil,Pad[6];std::int32_t Key;std::uint32_t Pad24;game_stl::Vector<Cost_Value_ZQ> Values;
};
static_assert(offsetof(Cost_Node_ZQ,Left)==0);
static_assert(offsetof(Cost_Node_ZQ,Parent)==8);
static_assert(offsetof(Cost_Node_ZQ,Right)==0x10);
static_assert(offsetof(Cost_Node_ZQ,Color)==0x18);
static_assert(offsetof(Cost_Node_ZQ,Nil)==0x19);
static_assert(offsetof(Cost_Node_ZQ,Key)==0x20);
static_assert(offsetof(Cost_Node_ZQ,Values)==0x28);
static_assert(sizeof(Cost_Node_ZQ)==0x40);
struct Cost_Map_ZQ {Cost_Node_ZQ* Head;std::uint64_t Size;float Minimum,Maximum;std::uint8_t MinEnabled,MaxEnabled;};
static_assert(offsetof(Cost_Map_ZQ,Head)==0);
static_assert(offsetof(Cost_Map_ZQ,Size)==8);
static_assert(offsetof(Cost_Map_ZQ,Minimum)==0x10);
static_assert(offsetof(Cost_Map_ZQ,Maximum)==0x14);
static_assert(offsetof(Cost_Map_ZQ,MinEnabled)==0x18);
static_assert(offsetof(Cost_Map_ZQ,MaxEnabled)==0x19);
struct Neutral_Config_ZQ {
 std::uint8_t Pad[0x6c];std::int32_t FlagIndex;std::uint8_t Pad70[0xc0];std::int32_t Levels;
 std::uint8_t Pad134[0x14];std::int32_t AlternateLevels;std::uint8_t Pad14c[0x15c];Cost_Map_ZQ Costs;
 std::uint8_t Pad2c8[0x2c];std::int32_t Corruption;
};
static_assert(offsetof(Neutral_Config_ZQ,FlagIndex)==0x6c);
static_assert(offsetof(Neutral_Config_ZQ,Levels)==0x130);
static_assert(offsetof(Neutral_Config_ZQ,AlternateLevels)==0x148);
static_assert(offsetof(Neutral_Config_ZQ,Costs)==0x2a8);
static_assert(offsetof(Neutral_Config_ZQ,Corruption)==0x2f4);
struct Neutral_Object_ZQ {void** Vtable;std::uint8_t Pad8[0x50];std::int32_t Player;std::uint8_t Pad5c[0x5c];Neutral_Config_ZQ* Config;std::uint8_t Padc0[0x1d8];void* Type;};
static_assert(offsetof(Neutral_Object_ZQ,Vtable)==0);
static_assert(offsetof(Neutral_Object_ZQ,Player)==0x58);
static_assert(offsetof(Neutral_Object_ZQ,Config)==0xb8);
static_assert(offsetof(Neutral_Object_ZQ,Type)==0x298);
struct Cost_Type_ZQ {std::uint8_t Pad[0x13];std::uint8_t Flag13,Flag14;std::uint8_t Pad15[0x1fa7];float BaseCost;};
static_assert(offsetof(Cost_Type_ZQ,Flag13)==0x13);
static_assert(offsetof(Cost_Type_ZQ,Flag14)==0x14);
static_assert(offsetof(Cost_Type_ZQ,BaseCost)==0x1fbc);
struct Neutral_Cost_Record_ZQ {
 Cost_Type_ZQ* Type;void* KeyType;std::int32_t ObjectId;std::uint32_t Pad14;game_stl::List Costs;float Result;std::uint32_t Pad2c;
 std::uint8_t Enabled,Pad31[7];float Random1,Random2;game_stl::String Name;std::uint8_t Alternate,Pad61,NoObject,Pad63[5];
};
static_assert(offsetof(Neutral_Cost_Record_ZQ,Type)==0);
static_assert(offsetof(Neutral_Cost_Record_ZQ,KeyType)==8);
static_assert(offsetof(Neutral_Cost_Record_ZQ,ObjectId)==0x10);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Costs)==0x18);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Result)==0x28);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Enabled)==0x30);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Random1)==0x38);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Random2)==0x3c);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Name)==0x40);
static_assert(offsetof(Neutral_Cost_Record_ZQ,Alternate)==0x60);
static_assert(offsetof(Neutral_Cost_Record_ZQ,NoObject)==0x62);
static_assert(sizeof(Neutral_Cost_Record_ZQ)==0x68);
struct Evaluator_ZQ {void** Vtable;std::uint8_t Pad[0x20];};
struct Neutralizer_ZQ {
 std::uint8_t Pad[0x150];const char* Name;std::uint8_t Pad158[0x20];Evaluator_ZQ Levels,Prior,Corruption;
 float Flag14Multiplier,Flag13Multiplier,Random1Min,Random1Max,Random2Min,Random2Max;
};
static_assert(sizeof(Evaluator_ZQ)==0x28);
static_assert(offsetof(Evaluator_ZQ,Vtable)==0);
static_assert(offsetof(Neutralizer_ZQ,Name)==0x150);
static_assert(offsetof(Neutralizer_ZQ,Levels)==0x178);
static_assert(offsetof(Neutralizer_ZQ,Prior)==0x1a0);
static_assert(offsetof(Neutralizer_ZQ,Corruption)==0x1c8);
static_assert(offsetof(Neutralizer_ZQ,Flag14Multiplier)==0x1f0);
static_assert(offsetof(Neutralizer_ZQ,Flag13Multiplier)==0x1f4);
static_assert(offsetof(Neutralizer_ZQ,Random1Min)==0x1f8);
static_assert(offsetof(Neutralizer_ZQ,Random1Max)==0x1fc);
static_assert(offsetof(Neutralizer_ZQ,Random2Min)==0x200);
static_assert(offsetof(Neutralizer_ZQ,Random2Max)==0x204);
struct Timed_Cost_ZQ {game_stl::ListNode Links;float Amount;std::int32_t Expiry;std::uint32_t Tag,Pad;leaf_h::RecordKey Key;};
static_assert(offsetof(Timed_Cost_ZQ,Links)==0);
static_assert(offsetof(Timed_Cost_ZQ,Amount)==0x10);
static_assert(offsetof(Timed_Cost_ZQ,Expiry)==0x14);
static_assert(offsetof(Timed_Cost_ZQ,Tag)==0x18);
static_assert(offsetof(Timed_Cost_ZQ,Key)==0x20);
static_assert(sizeof(Timed_Cost_ZQ)==0x40);
Cost_Node_ZQ* Cost_Successor_ZQ(Cost_Node_ZQ* node){
 if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;return node;}
 auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}return parent;
}
float Evaluate_Cost_ZQ(Evaluator_ZQ& evaluator,float input){
 // Signature from call sites 140617480/140617a36/140617a5d: RCX evaluator,
 // XMM1 input, XMM0 result; integer positions have no defined argument.
 using Fn=float(*)(void*,float);return reinterpret_cast<Fn>(evaluator.Vtable[2])(&evaluator,input);
}
template<std::size_t N>
void Append_Cost_ZQ(game_stl::List& list,float amount,const char (&tag)[N]){
 leaf_h::RecordKey temporary,copy;
 void* value=leaf::Init_Key_Record_Mask_3fffff_Entry(&temporary);
 // All four inlined append sites load -1.0f at 0x140891814: expiry is -1.
 leaf::Copy_Object_Key_Record_Entry(&copy,value);
 auto crc=leaf::crc32_bytes_Entry(tag,static_cast<std::uint32_t>(N-1),0);
 auto* head=list.Head;
 if(list.Size==0x3ffffffffffffff)throw std::length_error("list too long");
 auto* node=static_cast<Timed_Cost_ZQ*>(game_stl::Game_New(0x40));
 node->Amount=amount;node->Expiry=-1;node->Tag=crc;leaf::Copy_Object_Key_Record_Entry(&node->Key,&copy);
 ++list.Size;auto* previous=head->Prev;node->Links.Prev=previous;node->Links.Next=head;head->Prev=&node->Links;previous->Next=&node->Links;
 leaf::Clear_Object_Key_Record(&copy);leaf::Clear_Object_Key_Record(&temporary);
}
}
// The original only moves the unwritten R9 home byte into the tree copier.
#pragma warning(push)
#pragma warning(disable:4700 4701)
namespace leaf {
void Compute_Neutralization_Costs_ZQ(void* self,void* records,void* player,void* object){
 auto* state=static_cast<Neutralizer_ZQ*>(self);auto* source=static_cast<Neutral_Object_ZQ*>(object);auto* config=source->Config;if(!config)return;
 // Signature from call site 14061722c: RCX source, EDX=3, untouched entry
 // R8 player and R9 source; result RAX interface. No conflicting XMM inputs.
 using Interface=void*(*)(void*,std::uint32_t,void*,void*);
 void* iface=reinterpret_cast<Interface>(source->Vtable[2])(source,3,player,object);if(!iface)return;
 auto* vector=static_cast<game_stl::Vector<Neutral_Cost_Record_ZQ>*>(records);
 const auto corruption=config->Corruption!=-1;const float levels=static_cast<float>(config->Levels),alternate=static_cast<float>(config->AlternateLevels);
 for(auto* record=vector->First;record!=vector->Last;++record){
  if(state->Name)leaf::Assign_String_TA(&record->Name,state->Name,std::strlen(state->Name));
  Neutral_Object_ZQ* sceneObject=nullptr;
  if(!record->NoObject){sceneObject=static_cast<Neutral_Object_ZQ*>(::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZQ*,0x38>())->Scene,static_cast<std::uint32_t>(record->ObjectId)));if(!sceneObject)continue;}
  if(!record->Type || !record->KeyType)continue;
  // JAE tests 0 >= bound; unordered takes the random path.
  record->Random1=!(0.0f>=state->Random1Min) && !(0.0f>=state->Random1Max)?foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),state->Random1Min,state->Random1Max):*engine::config::Game_Constants_Field<float,0x11f0>();
  record->Random2=!(0.0f>=state->Random2Min) && !(0.0f>=state->Random2Max)?foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),state->Random2Min,state->Random2Max):*engine::config::Game_Constants_Field<float,0x11f0>();
  float base=record->Type->BaseCost;if(record->Type->Flag13==1)base*=state->Flag13Multiplier;else if(record->Type->Flag14==1)base*=state->Flag14Multiplier;
  auto id=record->NoObject?reimpl::original<std::int32_t(*)(void*)>(0x1403f94c0)(iface):sceneObject->Player;
  void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);
  float level=0;if(owner && Flag_Table_Is_Clear(owner,config->FlagIndex))level=record->Alternate==1?alternate:levels;
  float baseLevels=Evaluate_Cost_ZQ(state->Levels,level)*base,protection=0;
  Cost_Map_ZQ map{};auto* head=static_cast<Cost_Node_ZQ*>(game_stl::Game_New(0x40));map.Head=head;head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;
  head->Parent=static_cast<Cost_Node_ZQ*>(Copy_Object_Key_Tree_VN(&map,config->Costs.Head->Parent,head,0));map.Size=config->Costs.Size;
  if(!head->Parent->Nil){auto* n=head->Parent;while(!n->Left->Nil)n=n->Left;head->Left=n;n=head->Parent;while(!n->Right->Nil)n=n->Right;head->Right=n;}
  else{head->Left=head;head->Right=head;}
  map.Minimum=config->Costs.Minimum;map.Maximum=config->Costs.Maximum;map.MinEnabled=config->Costs.MinEnabled;map.MaxEnabled=config->Costs.MaxEnabled;
  if(sceneObject){
   leaf_h::RecordKey key;void* keyPointer=Key_Init_From_Source(&key,sceneObject,static_cast<std::uint64_t>(-2),0);
   for(auto* n=head->Left;n!=head;n=Cost_Successor_ZQ(n)){
    struct Location_ZQ {Cost_Node_ZQ* Parent;std::uint32_t Left;std::uint32_t Pad;};
    static_assert(offsetof(Location_ZQ,Parent)==0);static_assert(offsetof(Location_ZQ,Left)==8);
    Location_ZQ location{head->Parent,0};auto* candidate=head;auto* search=head->Parent;
    while(!search->Nil){location.Parent=search;if(search->Key<n->Key){search=search->Right;location.Left=0;}else{candidate=search;search=search->Left;location.Left=1;}}
    if(candidate->Nil || n->Key<candidate->Key){
     if(map.Size==0x3ffffffffffffff)reimpl::original<void(*)()>(0x1400501c0)();
     auto* fresh=static_cast<Cost_Node_ZQ*>(game_stl::Game_New(0x40));fresh->Key=n->Key;fresh->Values={};fresh->Left=head;fresh->Parent=head;fresh->Right=head;fresh->Color=0;fresh->Nil=0;
     candidate=static_cast<Cost_Node_ZQ*>(Insert_Tree_Node_QI(&map,&location,fresh));head=map.Head;
    }
    auto* entry=candidate->Values.First;
    if(entry!=candidate->Values.Last){
     do{if(leaf_h::Record_Key_Equal(&entry->Key,static_cast<leaf_h::RecordKey*>(keyPointer))){
       if(entry+1!=candidate->Values.Last)std::memmove(entry,entry+1,static_cast<std::size_t>(candidate->Values.Last-(entry+1))*0x30);
       Clear_Object_Key_Record(&(candidate->Values.Last-1)->Key);--candidate->Values.Last;
      }else ++entry;
     }while(entry!=candidate->Values.Last);
    }
   }
   Clear_Object_Key_Record(&key);
  }
  bool hasValues=false;for(auto* n=head->Left;n!=head;n=Cost_Successor_ZQ(n))if(n->Values.First!=n->Values.Last){hasValues=true;break;}
  if(map.Size && hasValues){
   // GreaterThan<float> slot 0, implementation 14033fa70; Multiply<float>
   // slot 0, implementation 1404ad990. RTTI confirms both callback classes.
   void* greater=engine::modifiers::Float_Greater_Table();bool first=true;
   float product=0;
   for(auto* n=head->Left;n!=head;n=Cost_Successor_ZQ(n)){
    if(n->Values.First==n->Values.Last)continue;float maximum=n->Values.First->Amount;
    for(auto* value=n->Values.First;value!=n->Values.Last;++value){
     using Greater=std::uint8_t(*)(void*,const float*,const float*);
     if(reinterpret_cast<Greater const*>(greater)[0](&greater,&value->Amount,&maximum)==1)maximum=value->Amount;
    }
    if(first){product=maximum;first=false;}else{
     product=Multiply_Pointed_Floats_RW(nullptr,&product,&maximum);
    }
   }
   if(map.MinEnabled==1 && map.Minimum>product)product=map.Minimum;
   if(map.MaxEnabled==1 && !(map.Maximum>product) && product!=map.Maximum)product=map.Maximum;
   protection=(product-1.0f)*base;
  }
  using Erase=void(*)(void*,void*,void*);::engine::modifiers::Erase_Modifier_Tree(&map,&map,head->Parent);
  head->Parent=head;head->Left=head;head->Right=head;map.Size=0;map.Minimum=0;map.Maximum=0;map.MinEnabled=0;map.MaxEnabled=0;
  ::engine::modifiers::Erase_Modifier_Tree(&map,&map,map.Head->Parent);game_stl::Game_Delete(map.Head,0x40);
  float prior=0;
  if(sceneObject && static_cast<Cost_Type_ZQ*>(sceneObject->Type)->Flag13==1){
   auto count=Get_Neutralized_Type_Count_ZE(statics::Quit_Handler_Singleton(),record->KeyType,static_cast<Neutral_Object_ZQ*>(player)->Player);
   float input=static_cast<float>(count);if(input>=0)prior=Evaluate_Cost_ZQ(state->Prior,input)*base;
  }
  float corruptionCost=-Evaluate_Cost_ZQ(state->Corruption,static_cast<float>(corruption))*base;
  Append_Cost_ZQ(record->Costs,base,"TEXT_HERO_NEUTRALIZE_BASE_COST");
  if(baseLevels!=0)Append_Cost_ZQ(record->Costs,baseLevels,"TEXT_HERO_NEUTRALIZE_COST_BASE_LEVELS");
  if(protection!=0)Append_Cost_ZQ(record->Costs,protection,"TEXT_HERO_NEUTRALIZE_COST_HERO_PROTECTION");
  if(prior!=0)Append_Cost_ZQ(record->Costs,prior,"TEXT_HERO_NEUTRALIZE_COST_PRIOR_NEUTRALIZATIONS");
  if(corruptionCost!=0)Append_Cost_ZQ(record->Costs,corruptionCost,"TEXT_HERO_NEUTRALIZE_COST_PLANETARY_CORRUPTION");
  record->Result=1.0f;record->Enabled=1;
 }
}
REIMPL_REPLACE(0x1406171e0,leaf::Compute_Neutralization_Costs_ZQ);
}
#pragma warning(pop)

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace {
// GameObjectClass fields and its formation interfaces from 1404fd5b0.
struct Lead_State_ZQ {std::uint8_t Pad[8];Triple_ZQ Position;std::uint8_t Pad14[0x24];Triple_ZQ Facing;std::uint8_t Pad44[0x188];std::int32_t GridX,GridY;};
static_assert(offsetof(Lead_State_ZQ,Position)==8);
static_assert(offsetof(Lead_State_ZQ,Facing)==0x38);
static_assert(offsetof(Lead_State_ZQ,GridX)==0x1cc);
static_assert(offsetof(Lead_State_ZQ,GridY)==0x1d0);
struct Lead_Object_ZQ;
struct Lead_Members_ZQ {std::uint8_t Pad[0x10];Lead_Object_ZQ** Members;std::int32_t Count;std::uint8_t Pad1c[0x88];Triple_ZQ Position,Target;};
static_assert(offsetof(Lead_Members_ZQ,Members)==0x10);
static_assert(offsetof(Lead_Members_ZQ,Count)==0x18);
static_assert(offsetof(Lead_Members_ZQ,Position)==0xa4);
static_assert(offsetof(Lead_Members_ZQ,Target)==0xb0);
struct Lead_Object_ZQ {void** Vtable;std::uint8_t Pad8[0x48];std::int32_t Id;std::uint8_t Pad54[0x24];Triple_ZQ Position,Facing;std::uint8_t Pad90[0x18];Lead_State_ZQ* State;std::uint8_t Padb0[0x60];Lead_Members_ZQ* Members;std::uint8_t Pad118[0x230];std::uint8_t MemberFlag;};
static_assert(offsetof(Lead_Object_ZQ,Vtable)==0);
static_assert(offsetof(Lead_Object_ZQ,Id)==0x50);
static_assert(offsetof(Lead_Object_ZQ,Position)==0x78);
static_assert(offsetof(Lead_Object_ZQ,Facing)==0x84);
static_assert(offsetof(Lead_Object_ZQ,State)==0xa8);
static_assert(offsetof(Lead_Object_ZQ,Members)==0x110);
static_assert(offsetof(Lead_Object_ZQ,MemberFlag)==0x348);
using Lead_Group_ZQ=engine::modes::Space_Entry_Formation_State;
void* Ensure_Lead_Grid_ZQ(){return engine::modes::fighter_cells::Get();}
void Trig_Lead_ZQ(float angle,float& cosine,float& sine){
 std::uint32_t bits;std::memcpy(&bits,&angle,4);
 cosine=(bits&0x7f800000)>0x1d000000?foundation::Cosine(angle):1.0f;
 sine=(bits&0x7f800000)>0x1d000000?foundation::Sine(angle):angle;
}
void Write_Lead_State_ZQ(Lead_Object_ZQ* object,const Triple_ZQ& position,const Triple_ZQ& facing){
 object->State->Position=position;object->State->Facing=facing;
}
}
namespace leaf {
float Set_Lead_Formation_ZQ(void* self,std::int32_t index,std::int32_t remaining,float radius,void* owner){
 if(!remaining)return radius;
 Triple_ZQ bounds;Squad_Bounds_Size_OW(self,index,&bounds.X);
 const float extent=foundation::Square_Root((bounds.Y*bounds.Y+bounds.X*bounds.X)+bounds.Z*bounds.Z);
 float ringRadius=extent*0.5f+radius;float totalRadius=ringRadius;
 float diameter=extent*2.0f;const float initialDiameter=ringRadius*2.0f;if(!(diameter>initialDiameter))diameter=initialDiameter;
 std::int32_t* rings=nullptr;std::int32_t count=0;std::uint32_t capacity=0;
 do{
  auto perRing=static_cast<std::int32_t>(_mm_cvttss_si32(_mm_set_ss(diameter/extent)) + std::uint32_t{1});if(perRing>remaining)perRing=remaining;
  auto cap=Color_Capacity_ZQ(capacity);
  if(count>=cap){
   auto growth=cap/10;if(growth<10)growth=10;auto wanted=static_cast<std::int32_t>(static_cast<std::uint32_t>(cap)+static_cast<std::uint32_t>(growth));
   if(!wanted){if(rings){game_stl::Game_Delete(rings,0);rings=nullptr;capacity=0;count=0;}}
   else{
    auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(wanted));auto bytes=n>UINT64_MAX/4?UINT64_MAX:n*4;
    auto* storage=reimpl::original<std::int32_t*(*)(std::uint64_t)>(0x140769c9c)(bytes);
    if(rings){auto copy=cap;if(wanted<copy)copy=wanted;for(std::int32_t i=0;i<copy;++i)storage[i]=rings[i];game_stl::Game_Delete(rings,0);if(wanted<count)count=wanted;}
    else count=0;
    rings=storage;capacity=static_cast<std::uint32_t>(wanted)&0x7fffffff;
   }
  }
  rings[count++]=perRing;totalRadius+=extent;remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining)-static_cast<std::uint32_t>(perRing));diameter=totalRadius*2.0f;
 }while(remaining>0);
 auto* lead=static_cast<Lead_Object_ZQ*>(owner);const float leadX=lead->Position.X,leadY=lead->Position.Y,heading=lead->Facing.Z;
 std::int64_t objectIndex=0;
 for(std::int32_t ring=0;ring<count;++ring){
  auto perRing=rings[ring];float angle=perRing==1?90.0f:25.0f;float step=perRing==1?90.0f:130.0f/static_cast<float>(perRing-1);
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  // GameModeClass slot 69: base/Galactic 14017d070 return null, Land
  // 1403b8070 and Space 1404d77d0 return a pointer and read RCX only.
  using Get_Coordinator=void*(*)(void*);void* coordinator=(*reinterpret_cast<Get_Coordinator const**>(mode))[69](mode);
  if(perRing>0){
   const float radians=(3.1415927410125732f*2.0f)/360.0f;
   const float zero=ringRadius*0.0f;
   for(std::int32_t k=0;k<perRing;++k){
    auto* object=static_cast<Lead_Object_ZQ*>(static_cast<Lead_Group_ZQ*>(self)->Categories[index].Vector[objectIndex++]);
    float degrees=(heading+angle)+270.0f;while(degrees>360.0f)degrees-=360.0f;while(0.0f>degrees)degrees+=360.0f;
    float c,s;Trig_Lead_ZQ(degrees*radians,c,s);
    Triple_ZQ position{leadX+(c*ringRadius-s*zero),leadY+(s*ringRadius+c*zero),object->Position.Z};
    reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(0x10,"Set_Lead_Formation -- Ship %d - %.2f, %.2f\n",object->Id,static_cast<double>(position.X),static_cast<double>(position.Y));
    Set_Object_Position_Pair(object,&lead->Facing.X);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&position.X,1);
    Write_Lead_State_ZQ(object,position,object->Facing);if(coordinator)Remove_Object_From_Coordinators_NM(coordinator,object);Ensure_Movement_Coordinator_UQ(object);
    if(object->MemberFlag!=0xff){
     auto* members=object->Members;
     // GameObjectClass slot 2, Query_Interface(index), all implementations
     // consume RCX and EDX; the requested interface index is 0x16.
     using Query=void*(*)(void*,std::uint32_t);void* interface= reinterpret_cast<Query>(object->Vtable[2])(object,0x16);
     void* type=Query_Slot2_Then_Forward(object);Select_Grid_Position_TY(Ensure_Lead_Grid_ZQ(),object);
     auto x=object->State->GridX,y=object->State->GridY;Add_Object_To_Member_Grid_RZ(Ensure_Lead_Grid_ZQ(),object,x,y);
     members->Position=position;members->Target=position;
     gameobject::Set_Team_Destination(interface,&position.X);Update_Formation_Local_Positions_NX(interface);
     const auto memberCount=members->Count;
     for(std::int32_t m=0;m<memberCount;++m){
      Triple_ZQ local;Int_Triple_Table_Get(type,&local,m);float adjusted=heading;if(heading>360.0f)adjusted-=360.0f;float mc,ms;Trig_Lead_ZQ(adjusted*radians,mc,ms);
      // The sine and small-angle paths have distinct ADDSS operand order.
      float rotatedX=local.X*mc-ms*local.Y;float rotatedY;
      std::uint32_t bits;float a=adjusted*radians;std::memcpy(&bits,&a,4);
      if((bits&0x7f800000)>0x1d000000)rotatedY=local.Y*mc+ms*local.X;else rotatedY=a*local.X+local.Y*mc;
      auto* member=m<members->Count?members->Members[m]:nullptr;
      local={rotatedX+position.X,rotatedY+position.Y,member->Position.Z};
      Set_Object_Position_Pair(member,&lead->Facing.X);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(member),&local.X,1);Write_Lead_State_ZQ(member,position,object->Facing);
     }
    }
    angle+=step;
   }
  }
  ringRadius+=extent;
 }
 if(rings)game_stl::Game_Delete(rings,0);
 return totalRadius;
}
REIMPL_REPLACE(0x1404fd5b0,leaf::Set_Lead_Formation_ZQ);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
namespace {
// Terrain-cell marking state and alRenderable collision-query layouts, 1404f88b0.
struct Mark_Type_ZQ {std::uint8_t Pad[0x94];std::uint8_t UseModel;std::uint8_t Pad95[0x14b];game_stl::String ModelName;std::uint8_t Pad200[0x458];float Scale;std::uint8_t Pad65c[0x75c];Mark_Type_ZQ* Alternate;};
static_assert(offsetof(Mark_Type_ZQ,UseModel)==0x94);
static_assert(offsetof(Mark_Type_ZQ,ModelName)==0x1e0);
static_assert(offsetof(Mark_Type_ZQ,Scale)==0x658);
static_assert(offsetof(Mark_Type_ZQ,Alternate)==0xdb8);
struct Mark_Dirty_ZQ {std::uint8_t Pad[8];std::uint8_t Dirty;};
static_assert(offsetof(Mark_Dirty_ZQ,Dirty)==8);
struct Mark_Mode_ZQ {void** Vtable;std::uint8_t Pad8[0x330];void* Terrain;};
static_assert(offsetof(Mark_Mode_ZQ,Vtable)==0);
static_assert(offsetof(Mark_Mode_ZQ,Terrain)==0x338);
struct Mark_Mode_Link_ZQ {std::uint8_t Pad[0x20];Mark_Mode_ZQ* Mode;};
static_assert(offsetof(Mark_Mode_Link_ZQ,Mode)==0x20);
struct Mark_Object_ZQ {std::uint8_t Pad[0x78];Triple_ZQ Position,Facing;std::uint8_t Pad90[0x178];Mark_Dirty_ZQ* Dirty;std::uint8_t Pad210[0x88];Mark_Type_ZQ* Type;void* Render;std::uint8_t Pad2a8[0x10];Mark_Mode_Link_ZQ* Mode;std::uint8_t Pad2c0[0xe1];std::uint8_t Flags;};
static_assert(offsetof(Mark_Object_ZQ,Position)==0x78);
static_assert(offsetof(Mark_Object_ZQ,Facing)==0x84);
static_assert(offsetof(Mark_Object_ZQ,Dirty)==0x208);
static_assert(offsetof(Mark_Object_ZQ,Type)==0x298);
static_assert(offsetof(Mark_Object_ZQ,Render)==0x2a0);
static_assert(offsetof(Mark_Object_ZQ,Mode)==0x2b8);
static_assert(offsetof(Mark_Object_ZQ,Flags)==0x3a1);
struct Mark_Owner_ZQ {std::uint8_t Pad[0x28];Mark_Object_ZQ* Object;};
static_assert(offsetof(Mark_Owner_ZQ,Object)==0x28);
struct Mark_Cell_ZQ {std::uint8_t Pad[0x10];std::uint8_t Flags;std::uint8_t Tail[0xb];};
static_assert(offsetof(Mark_Cell_ZQ,Flags)==0x10);
static_assert(sizeof(Mark_Cell_ZQ)==0x1c);
struct Mark_Grid_ZQ {std::int32_t Width,Height;float CellWidth,CellHeight,OriginX,OriginY;Mark_Cell_ZQ* Cells;};
static_assert(offsetof(Mark_Grid_ZQ,Width)==0);
static_assert(offsetof(Mark_Grid_ZQ,Height)==4);
static_assert(offsetof(Mark_Grid_ZQ,CellWidth)==8);
static_assert(offsetof(Mark_Grid_ZQ,CellHeight)==0xc);
static_assert(offsetof(Mark_Grid_ZQ,OriginX)==0x10);
static_assert(offsetof(Mark_Grid_ZQ,OriginY)==0x14);
static_assert(offsetof(Mark_Grid_ZQ,Cells)==0x18);
#pragma pack(push,4)
struct Mark_Packed_Hit_ZQ {std::uint8_t Flag0,Flag1;std::uint16_t Pad2;float Fraction,Zero,Vector[4];std::uint64_t Object;};
#pragma pack(pop)
static_assert(offsetof(Mark_Packed_Hit_ZQ,Flag0)==0);
static_assert(offsetof(Mark_Packed_Hit_ZQ,Flag1)==1);
static_assert(offsetof(Mark_Packed_Hit_ZQ,Fraction)==4);
static_assert(offsetof(Mark_Packed_Hit_ZQ,Zero)==8);
static_assert(offsetof(Mark_Packed_Hit_ZQ,Vector)==0xc);
static_assert(offsetof(Mark_Packed_Hit_ZQ,Object)==0x1c);
struct Mark_Query_ZQ {Mark_Packed_Hit_ZQ* Hit;void* Unknown;std::uint8_t Flag,Pad11[3];std::uint32_t Mode;Triple_ZQ Start,End,Delta,Direction;float Squared,Length;};
static_assert(offsetof(Mark_Query_ZQ,Hit)==0);
static_assert(offsetof(Mark_Query_ZQ,Unknown)==8);
static_assert(offsetof(Mark_Query_ZQ,Flag)==0x10);
static_assert(offsetof(Mark_Query_ZQ,Mode)==0x14);
static_assert(offsetof(Mark_Query_ZQ,Start)==0x18);
static_assert(offsetof(Mark_Query_ZQ,End)==0x24);
static_assert(offsetof(Mark_Query_ZQ,Delta)==0x30);
static_assert(offsetof(Mark_Query_ZQ,Direction)==0x3c);
static_assert(offsetof(Mark_Query_ZQ,Squared)==0x48);
static_assert(offsetof(Mark_Query_ZQ,Length)==0x4c);
static_assert(sizeof(Mark_Query_ZQ)==0x50);
void* Mark_Model_ZQ(void* render){return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(render));}
}
namespace leaf {
void Mark_Object_Terrain_ZQ(void* self,void* owner){
 if(!owner)return;auto* object=static_cast<Mark_Object_ZQ*>(owner);const Triple_ZQ position=object->Position;
 auto* mode=object->Mode->Mode;Mark_Mode_ZQ* tactical=nullptr;
 // GameModeClass slot 28 returns the integer mode ID (implementations
 // 14018ceb0, 14018cec0 and 14017d070); the call site reads EAX.
 if(mode && Mode_Id_ZQ(mode)==1)tactical=mode;
 if(Mode_Id_ZQ(object->Mode->Mode)!=1 || !tactical || !tactical->Terrain || !object->Type)return;
 auto* alternate=object->Type->Alternate;auto* type=alternate?alternate:object->Type;const bool useModel=type->UseModel!=0;
 float width,height,left,bottom,offset;
 if(!(static_cast<Mark_Owner_ZQ*>(self)->Object->Flags&8)){
  width=Get_Model_Width_YW(type);height=Get_Scaled_Model_Radius_YV(type);left=Get_Type_Height_YX(type);bottom=Get_Type_Minimum_Extent_YZ(type);offset=reimpl::original<float(*)(void*)>(0x140372f60)(type);
 }else{
  void* render=static_cast<Mark_Owner_ZQ*>(self)->Object->Render;if(!render)return;
  struct Bounds_ZQ {Triple_ZQ Maximum,Minimum;std::uint8_t Tail[8];};Bounds_ZQ bounds;
  static_assert(offsetof(Bounds_ZQ,Maximum)==0);static_assert(offsetof(Bounds_ZQ,Minimum)==0xc);static_assert(sizeof(Bounds_ZQ)==0x20);
  Update_Renderable_Bounds_OW(Mark_Model_ZQ(render),&bounds);
  left=bounds.Maximum.X-bounds.Minimum.X;bottom=bounds.Maximum.Y-bounds.Minimum.Y;width=bounds.Minimum.X*2.0f;height=bounds.Minimum.Y*2.0f;offset=bounds.Minimum.Z;
 }
 void* model=nullptr;
 if(useModel){
  if(alternate){
   model=Find_Load_Model_YI(*engine::graphics::Asset_Manager_Field<void*>(),alternate->ModelName.c_str());
   if(model){
    // alRenderable/alHModel slot 4 is Get_Type; alHModel 14012ef90
    // returns descriptor 140a12370, linked through Parent at +8.
    using GetType=Type_Link_ZQ*(*)(void*);auto* descriptor=(*reinterpret_cast<GetType const**>(model))[4](model);
    while(descriptor && descriptor!=engine::graphics::Hierarchy_Type<Type_Link_ZQ>())descriptor=descriptor->Next;
    if(!descriptor)model=nullptr;
    else if(!object->Render)model=nullptr;
    else{
     // RenderObject slot 7 returns its transform; signature from call
     // site 1404f8b2d: RCX only, RAX points to twelve floats.
     using Transform=const float*(*)(void*);const float* source=(*reinterpret_cast<Transform const**>(object->Render))[7](object->Render);
     float matrix[12];std::memcpy(matrix,source,sizeof(matrix));float scale=alternate->Scale/object->Type->Scale;
     for(int i=0;i<12;++i)if((i&3)!=3)matrix[i]*=scale;
     // alHModel slot 11 Set_Transform, implementation 14012c6a0
     // forwards RCX/RDX to alRenderable 14013f7c0; XMM1 is a temporary.
     using SetTransform=void(*)(void*,const float*);(*reinterpret_cast<SetTransform const**>(model))[11](model,matrix);
    }
   }
  }else{if(!object->Render)return;model=Mark_Model_ZQ(object->Render);}
 }
 if(width>0){
  float x=0;
  do{
   if(height>0){float y=0;const float localX=x+left;
    do{
     float angle=((0x1.921fb6p+1f*2.0f)/360.0f)*object->Facing.Z;
     float c,s;Trig_Lead_ZQ(angle,c,s);const float localY=y+bottom;
     Triple_ZQ point{position.X+(c*localX-s*localY),position.Y+(s*localX+c*localY),0.0f+position.Z};
     bool queryPassed=true;
     if(model){
      Mark_Packed_Hit_ZQ hit;hit.Flag0=1;hit.Flag1=0;hit.Fraction=1.0f;hit.Zero=0;hit.Vector[0]=0;hit.Vector[1]=0;hit.Vector[2]=1;hit.Vector[3]=0;hit.Object=0;
      Mark_Query_ZQ query;query.Hit=&hit;query.Unknown=nullptr;query.Flag=0;query.Mode=1;query.Start={point.X,point.Y,-1000.0f};query.End={point.X,point.Y,1000.0f};
      query.Delta={point.X-point.X,point.Y-point.Y,1000.0f-(-1000.0f)};
      query.Squared=(query.Delta.X*query.Delta.X+query.Delta.Y*query.Delta.Y)+query.Delta.Z*query.Delta.Z;
      query.Length=foundation::Square_Root(query.Squared);float inverse=1.0f/query.Length;
      query.Direction={query.Delta.X*inverse,query.Delta.Y*inverse,query.Delta.Z*inverse};
      // alHModel/alRenderable slot 16 Ray_Intersect: implementations
      // 14012c9c0 and 14013b7d0 read RCX/RDX, return AL. XMM1 is scratch.
      using Ray=std::uint8_t(*)(void*,void*);queryPassed=(*reinterpret_cast<Ray const**>(model))[16](model,&query)!=0;
     }
     if(queryPassed){
      auto* grid=reinterpret_cast<Mark_Grid_ZQ*>(&engine::modes::Terrain_Grid());
      auto ix=_mm_cvttss_si32(_mm_set_ss((point.X+grid->OriginX)/grid->CellWidth));auto iy=_mm_cvttss_si32(_mm_set_ss((point.Y+grid->OriginY)/grid->CellHeight));
      Mark_Cell_ZQ* cell=nullptr;if(ix>=0 && ix<grid->Width && iy>=0 && iy<grid->Height)cell=grid->Cells+static_cast<std::int32_t>(static_cast<std::uint32_t>(iy)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(ix));
      float h=Query_Terrain_Height_KU(tactical->Terrain,&point.X);float ground=Terrain_Bilinear_Height_CE(tactical->Terrain,point.X,point.Y)+offset;h+=5.0f;
      // The original checks the flag before checking cell for null.
      if(!(h>ground && (cell->Flags&0x20)) && cell && !reimpl::original<bool(*)(void*,void*)>(0x14059efa0)(cell,object)){
       Append_Owner_Value_QF(cell,reinterpret_cast<std::uint64_t>(object));
       float color[8];engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1.0f,0.0f,1.0f,1.0f);Set_Terrain_Cell_Color_RO(tactical,cell,1,color);
      }
     }
     y+=10.0f;
    }while(height>y);
   }
   x+=10.0f;
  }while(width>x);
 }
 if(object->Dirty){object->Dirty->Dirty=1;if(alternate && model){
  // alHModel deleting destructor slot 2, implementation 14012eed0:
  // RCX object, EDX flags; returns object pointer in RAX (unused here).
  using Destroy=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Destroy const**>(model))[2](model,1);
 }}
}
REIMPL_REPLACE(0x1404f88b0,leaf::Mark_Object_Terrain_ZQ);
}
