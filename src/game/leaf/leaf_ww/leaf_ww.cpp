#include "game/ai/task_force.hpp"
#include "game/ai/planet_target.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/ui/component_text.hpp"
#include <bit>
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/render/radar_database.hpp"
#include "game/leaf/leaf_fc/leaf_api_fc.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/modifier_literals.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/text/line_wrap.hpp"
#include "game/statics/static_templates.hpp"
#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include <memory>
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/hint_sets.hpp"
#include <limits>
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/component_text.hpp"
#include "game/text/font_manager.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include <stdexcept>
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
// Original names unknown. Layouts follow the member operands in the assigned routines.
struct PointerVector {void** First;void** Last;};
static_assert(offsetof(PointerVector,First)==0);static_assert(offsetof(PointerVector,Last)==8);
struct AIPlayer {std::uint8_t Pad[0x360];void* AI;};
static_assert(offsetof(AIPlayer,AI)==0x360);
struct RouteNodeWW {void* Planet;std::uint32_t Weight,Padding;};
static_assert(sizeof(RouteNodeWW)==0x10);
struct EvaluatorOwner {void* Vtable;game_stl::Vector<RouteNodeWW> Nodes;AIPlayer* Player;};
static_assert(offsetof(EvaluatorOwner,Nodes)==8);
static_assert(offsetof(EvaluatorOwner,Player)==0x20);
struct ChildSystem {std::uint8_t Pad[0x38];void* System;};
static_assert(offsetof(ChildSystem,System)==0x38);
struct GridTarget {std::uint8_t Pad[0x78];float Position[3];};
static_assert(offsetof(GridTarget,Position)==0x78);
struct GridEvaluator {void* Vtable;std::uint8_t Pad08[0xa0];GridTarget* Target;std::uint8_t PadB0[0x40];void* Area;};
static_assert(offsetof(GridEvaluator,Target)==0xa8);static_assert(offsetof(GridEvaluator,Area)==0xf0);
struct SpaceForce {void* Vtable;std::uint8_t Pad08[0x20];void* Vtable28;std::uint8_t Pad30[8];void* Vtable38;std::uint8_t Pad40[0xe0];game_stl::Vector<std::uint32_t> Indices;};
static_assert(offsetof(SpaceForce,Vtable28)==0x28);static_assert(offsetof(SpaceForce,Vtable38)==0x38);static_assert(offsetof(SpaceForce,Indices)==0x120);
struct WeightedList {void* Vtable;std::uint8_t Pad08[0x18];std::uint32_t PoolIndex;std::uint8_t Pad24[4];game_stl::Vector<void*> Values;};
static_assert(offsetof(WeightedList,PoolIndex)==0x20);static_assert(offsetof(WeightedList,Values)==0x28);
struct WeightedMember {void* Vtable;std::uint8_t Pad08[0x20];void* Function;void* Owner;std::uint8_t Flag;};
static_assert(offsetof(WeightedMember,Function)==0x28);static_assert(offsetof(WeightedMember,Owner)==0x30);static_assert(offsetof(WeightedMember,Flag)==0x38);
struct LoadFields {std::uint8_t Pad[0x98];std::uint32_t First;std::uint32_t Second;};
static_assert(offsetof(LoadFields,First)==0x98);static_assert(offsetof(LoadFields,Second)==0x9c);
struct PerceptionSystem {void* Vtable;std::uint8_t Pad08[0x30];foundation::IdentityMap Map;std::uint8_t OtherMap[0x40];game_stl::Vector<std::uint8_t> Names;};
static_assert(offsetof(PerceptionSystem,Map)==0x38);static_assert(offsetof(PerceptionSystem,OtherMap)==0x78);static_assert(offsetof(PerceptionSystem,Names)==0xb8);
}
namespace leaf {
std::uint32_t Evaluate_Default_Tokens_WW(void* self,void* input,double* output) {return Evaluate_Normalized_Tokens_WG(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>(),output);}
REIMPL_REPLACE(0x1406d95c0,leaf::Evaluate_Default_Tokens_WW);
std::uint32_t Evaluate_Default_Group_WW(void* self,void* input,double* output) {return Evaluate_Weighted_Group_WA(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>(),output);}
REIMPL_REPLACE(0x1406db240,leaf::Evaluate_Default_Group_WW);
void* Get_Thread_Value_WW(void* self,void* script,void* arguments) {return Get_Thread_Value_VZ(self,script,arguments);}
REIMPL_REPLACE(0x140255870,leaf::Get_Thread_Value_WW);
std::int32_t Count_Increasing_Hero_Speeds_WW(void* self) {
 auto* v=static_cast<PointerVector*>(self);auto count=v->Last-v->First;void* previous=count?*v->First:nullptr;std::int32_t result=1;
 if(static_cast<std::uint32_t>(count)!=0){std::uint32_t i=0;do {void* current=static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(v->Last-v->First)?v->First[i]:nullptr;
 if(Compare_Hero_Speed_WO(previous,current)<0){++result;previous=current;}++i;if(i>=static_cast<std::uint32_t>(v->Last-v->First))break;}while(true);}return result;
}
REIMPL_REPLACE(0x1404118d0,leaf::Count_Increasing_Hero_Speeds_WW);
std::int64_t Evaluate_Player_Income_WW(void* self,std::int32_t index) {
 auto* owner=static_cast<EvaluatorOwner*>(self);if(!owner->Player->AI)return static_cast<std::uint32_t>(*reimpl::at<std::int32_t>(0x1408b6c8c));
 auto* child=static_cast<ChildSystem*>(Find_Current_Global_Child_ST(owner->Player->AI,0));
 // Initialize_Object_Matrices_TT walks the live object registry. The
 // perception vector resumes in saved order and can have a different index
 // for the same planet. Charge the route for its actual destination.
 using Get=PointerVector*(*)(void*);
 auto* targets=(*reinterpret_cast<Get**>(child->System))[8](child->System);
 auto* planet=owner->Nodes.First[index].Planet;
 auto* target=engine::ai::Find_Planet_Target(targets->First,targets->Last,planet);
 if(!target)throw std::logic_error("Missing galactic perception target for route node");
 return _mm_cvttsd_si64(_mm_set_sd(Evaluate_Income_WC(owner->Player->AI,target,0,0)));
}
REIMPL_REPLACE(0x140693db0,leaf::Evaluate_Player_Income_WW);
std::uint8_t Evaluate_Target_Grid_WW(void* self,void* request,double* output,std::uint8_t clear) {
 auto* s=static_cast<GridEvaluator*>(self);if(s->Target){void* manager=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);if(!manager)return 0;
 // Signature from call site 0x1406d5a62: rcx manager, rdx target position; full rax result, slot 48.
 using Find=void*(*)(void*,const float*);void* area=(*reinterpret_cast<Find**>(manager))[48](manager,s->Target->Position);
 if(area&&area!=s->Area){ // Signature from call site 0x1406d5a7f: rcx self, rdx area; r8 holds only the vtable scratch, slot 13.
 using Set=void(*)(void*,void*);(*reinterpret_cast<Set**>(self))[13](self,area);}
 if(!s->Area){*reinterpret_cast<std::uint64_t*>(output)=0;return 1;}}
 return Evaluate_Grid_Area_WN(self,request,output,clear);
}
REIMPL_REPLACE(0x1406d5a10,leaf::Evaluate_Target_Grid_WW);
void* Delete_Space_Task_Force_WW(void* self,std::uint32_t flags) {
 return engine::ai::Delete_Task_Force(self,flags);
}
REIMPL_REPLACE(0x1406e4d70,leaf::Delete_Space_Task_Force_WW);
void* Create_Weighted_Type_List_WW(std::uint32_t index) {return engine::lua::New_Weighted_Type_List(index);}
REIMPL_REPLACE(0x14068da30,leaf::Create_Weighted_Type_List_WW);
std::uint8_t Load_Evaluator_Fields_WW(void* self,void* input) {
 auto* r=static_cast<ChunkReaderClass*>(input);const auto id=r->Cur_Chunk_Id();if(id!=0x10000){return static_cast<std::uint8_t>((id==0x10001?Load_Binding_Tree_WB(self,input):Load_Perceptual_Evaluator_QT(self,input))&1);}
 auto* s=static_cast<LoadFields*>(self);while(r->Open_Micro_Chunk()){const auto micro=r->Cur_Micro_Chunk_Id();if(micro==0)r->Read(&s->First,4,nullptr);else if(micro==1)r->Read(&s->Second,4,nullptr);r->Close_Micro_Chunk();}return 1;
}
REIMPL_REPLACE(0x14064e030,leaf::Load_Evaluator_Fields_WW);
std::uintptr_t Destroy_AI_Perception_System_WW(void* self) {engine::ai::Destroy_Perception(self);return 0;}
REIMPL_REPLACE(0x1404dafd0,leaf::Destroy_AI_Perception_System_WW);
}
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct UnitGroup {void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(UnitGroup)==0x18);static_assert(offsetof(UnitGroup,Data)==8);static_assert(offsetof(UnitGroup,Count)==0x10);
struct AbilityGroups {std::uint8_t Pad[0x18c0];UnitGroup Groups[1];};
static_assert(offsetof(AbilityGroups,Groups)==0x18c0);
struct UnitTeam {std::uint8_t Pad[0x348];std::int8_t Kind;};static_assert(offsetof(UnitTeam,Kind)==0x348);
struct AbilityUnit {std::uint8_t Pad[0x2b0];UnitTeam* Team;};static_assert(offsetof(AbilityUnit,Team)==0x2b0);
struct ScriptSignal {std::uint8_t Pad[0x28];std::uint8_t Generator[0x30];void* State;std::uint8_t Pad60[0xc1];std::uint8_t Disabled;};
static_assert(offsetof(ScriptSignal,Generator)==0x28);static_assert(offsetof(ScriptSignal,State)==0x58);static_assert(offsetof(ScriptSignal,Disabled)==0x121);
struct ScriptProxy {std::uint8_t Pad[0x20];std::uint32_t Kind;std::uint8_t Pad24[4];std::uint8_t Listener[0x10];ScriptSignal* Script;void* Key;std::uint8_t Flag;};
static_assert(offsetof(ScriptProxy,Kind)==0x20);static_assert(offsetof(ScriptProxy,Listener)==0x28);static_assert(offsetof(ScriptProxy,Script)==0x38);static_assert(offsetof(ScriptProxy,Key)==0x40);static_assert(offsetof(ScriptProxy,Flag)==0x48);
struct ProxyNode {std::uint8_t Pad[0x20];ScriptProxy* Value;};static_assert(offsetof(ProxyNode,Value)==0x20);
struct ProxyResult {ProxyNode* Node;std::uint8_t Inserted;std::uint8_t Pad[7];};static_assert(sizeof(ProxyResult)==0x10);
struct ProxyKey {void* Script;void* Key;std::uint64_t Zero;};
// Signature from call sites 0x1402582dc/2ee/37d/38f and 0x1406a2e41/e1f: rcx only, no result read, ref slots 0/1.
void Reference_WW(void* p,unsigned slot) {using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(p))[slot](p);}
struct SpeechRecord {void* Value;std::uint8_t Flag;std::uint8_t Pad09[3];std::uint32_t State;std::int64_t Index;};
static_assert(sizeof(SpeechRecord)==0x18);static_assert(offsetof(SpeechRecord,Flag)==8);static_assert(offsetof(SpeechRecord,State)==0xc);static_assert(offsetof(SpeechRecord,Index)==0x10);
struct SpeechOwner {std::uint8_t Pad[8];foundation::IdentityMap Map;std::uint8_t Pad48[0x18];game_stl::Vector<SpeechRecord*> Active;};
static_assert(offsetof(SpeechOwner,Map)==8);static_assert(offsetof(SpeechOwner,Active)==0x60);
std::uint32_t Hash_Dword_WW(std::uint32_t key) {auto x=(key^0xdeadbeef)&0x7fffffff;auto n=static_cast<std::int32_t>((x%0x1f31d)*0x41a7-(x/0x1f31d)*0xb14);return static_cast<std::uint32_t>(n<0?n+0x7fffffff:n);}
struct PlayerID {std::uint8_t Pad[0x478];std::uint32_t ID;};static_assert(offsetof(PlayerID,ID)==0x478);
struct PlayerEvaluator {std::uint8_t Pad[0x98];PlayerID* Player;};static_assert(offsetof(PlayerEvaluator,Player)==0x98);
struct EvalFrame {std::uint8_t Pad[0x40];void* System;};static_assert(offsetof(EvalFrame,System)==0x40);
struct EvalRequest {std::uint8_t Pad[0x58];EvalFrame* Frame;};static_assert(offsetof(EvalRequest,Frame)==0x58);
std::int32_t* Epoch_WW() {auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));struct Epoch{std::uint8_t Pad[0xd4];std::int32_t Value;};static_assert(offsetof(Epoch,Value)==0xd4);return &reinterpret_cast<Epoch*>(tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)])->Value;}
void Guard_WW(std::uintptr_t guard,std::uintptr_t cleanup) {auto* value=reimpl::at<std::int32_t>(guard);if(*value>*Epoch_WW()){reimpl::call<void>(0x14076a054,value);if(*value==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));reimpl::call<void>(0x140769ff4,value);}}}
void Push_Dword_WW(game_stl::Vector<std::uint32_t>* v,const std::uint32_t* value) {if(v->Last==v->End)leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);else {*v->Last=*value;++v->Last;}}
struct StoryOwner {std::uint8_t Pad[0xa0];std::uint8_t Plots[0x10];};static_assert(offsetof(StoryOwner,Plots)==0xa0);
}
namespace leaf {
bool Post_Autofire_Event_WW(void* self,void* control) {
 auto ability=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),0));auto kind=ability;if(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),3)==1)kind=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),4));
 auto* group=&static_cast<AbilityGroups*>(self)->Groups[kind];bool available=true;for(std::int32_t i=0;i<group->Count;++i){auto* unit=static_cast<AbilityUnit*>(group->Data[i]);if((!unit->Team||unit->Team->Kind==-1)&&Has_Unit_Ability_VO(unit,ability)){available=Is_Ability_Available_VR(unit,ability);if(!available)break;}}
 std::unique_ptr<EventClass> event(events::Create_Set_Ability_Autofire_Event());
 events::Initialize_Ability_Autofire(event.get(),group,ability,static_cast<std::uint8_t>(!available));
 return Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event.release());
}
REIMPL_REPLACE(0x14030edf0,leaf::Post_Autofire_Event_WW);
void* Get_Script_Proxy_WW(void* script,void* key,std::uint8_t flag) {
 ProxyResult found{};if(key){ProxyKey pair{script,key,0};Insert_Pair_Auto_Growth_QJ(&engine::lua::Script_Proxy_Cache(),&found,&pair);if(!found.Inserted){if(!found.Node->Value)throw std::logic_error("Recursive Script proxy construction");found.Node->Value->Flag=flag;return found.Node->Value;}}
 ScriptProxy* proxy=nullptr;bool ready=false;
 try{
  proxy=static_cast<ScriptProxy*>(game_stl::Game_New(0x50));proxy=static_cast<ScriptProxy*>(Construct_Lua_Script_Wrapper_WN(proxy));ready=true;proxy->Kind=0x42;auto* old=proxy->Script;
  bool inspect=true;if(old!=script){if(old)Reference_WW(old,1);proxy->Script=static_cast<ScriptSignal*>(script);if(script){Reference_WW(script,0);old=proxy->Script;}else inspect=false;}
  if(inspect&&old&&!old->Disabled&&old->State)Attach_Signal_If_Present_QP(statics::Signal_Generator(),old->Generator,proxy->Listener,0x2f);
  if(key){found.Node->Value=proxy;proxy->Key=key;}proxy->Flag=flag;return proxy;
 }catch(...){
  if(proxy){if(ready)leaf::LuaScriptWrapper_Delete_NS(proxy,1);else game_stl::Game_Delete(proxy,0x50);}
  if(found.Inserted && !found.Node->Value)engine::lua::Erase_Script_Proxy_Node(reinterpret_cast<engine::lua::Proxy_Cache_Node*>(found.Node));
  throw;
 }
}
REIMPL_REPLACE(0x140258250,leaf::Get_Script_Proxy_WW);
std::uint8_t Load_Active_Speech_WW(void* self,void* input) {
 if(!input)return 0;Kill_All_Active_Speech_WD(self,0);auto* s=static_cast<SpeechOwner*>(self);auto* r=static_cast<ChunkReaderClass*>(input);std::uint32_t ignored=0;
 while(r->Open_Chunk()){if(r->Cur_Chunk_Id()==1){while(r->Open_Micro_Chunk()){auto id=r->Cur_Micro_Chunk_Id();if(id==0)r->Read(&ignored,4,nullptr);else if(id==1){std::uint32_t key=0;r->Read(&key,4,nullptr);if(s->Map.count){auto& bucket=s->Map.buckets[Hash_Dword_WW(key)&s->Map.mask];auto* node=bucket.last;if(node!=s->Map.sentinel){bool missing=false;while(key<static_cast<std::uint32_t>(node->key)){if(node==bucket.first){missing=true;break;}node=node->previous;}if(!missing&&key<=static_cast<std::uint32_t>(node->key)){if(!node)node=s->Map.sentinel;if(node!=s->Map.sentinel&&node->value){auto* value=static_cast<SpeechRecord*>(game_stl::Game_New(0x18));if(value){value->Value=reinterpret_cast<void*>(node->value);value->Flag=0;value->State=localization::Current_As<std::uint32_t>();value->Index=-1;}if(s->Active.Last==s->Active.End)Insert_Qword_SV(&s->Active,s->Active.Last,&value);else {*s->Active.Last=value;++s->Active.Last;}}}}}}
 r->Close_Micro_Chunk();}}r->Close_Chunk();}return 1;
}
REIMPL_REPLACE(0x140320d90,leaf::Load_Active_Speech_WW);
std::uint8_t Evaluate_Player_Ratio_WW(void* self,void* input,double* output) {
 const auto id=static_cast<PlayerEvaluator*>(self)->Player->ID;auto* a=(&engine::ai::Perception_Selector(0x140b3b268));if(a->Last!=a->First)a->Last=a->First;Push_Dword_WW(a,&id);Push_Dword_WW(a,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
 auto* b=(&engine::ai::Perception_Selector(0x140b3b288));if(b->Last!=b->First)b->Last=b->First;Push_Dword_WW(b,&id);Push_Dword_WW(b,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e14>());auto* system=static_cast<EvalRequest*>(input)->Frame->System;if(!system)return 0;return static_cast<std::uint8_t>(Evaluate_Ratio_WB(system,input,output,reinterpret_cast<const std::uint64_t*>(a),reinterpret_cast<const std::uint64_t*>(b)));
}
REIMPL_REPLACE(0x1407354c0,leaf::Evaluate_Player_Ratio_WW);
void* Get_Story_Plot_WW(void* self,void* script,void* arguments) {
 auto* args=static_cast<luascript::LuaTable*>(arguments);const auto count=luascript::Param_Count(args);
 if(count!=1){Script_Error_VR(script,"Get_Story_Plot -- invalid number of parameters.  Expected 1, got %d.",count);return nullptr;}
 auto* value=luascript::Param(args,0);
 if(!value || !luascript::Is_Kind_Of(value,luascript::type_info::kLuaString)){Script_Error_VR(script,"Get_Story_Plot -- invalid type for parameter 1.  Expected string.");return nullptr;}
 value->AddRef();return engine::lua::With_Reference(value,[&]()->void* {
  auto* string=static_cast<luascript::LuaString*>(value);game_stl::String name{};game_stl::Construct_Empty(&name);
  return engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]()->void* {
   Assign_String_TA(&name,string->Value.c_str(),std::strlen(string->Value.c_str()));
   auto* mode=*engine::modes::Manager_Field<StoryOwner*,0x38>();const auto plot=Find_Named_Value_By_Crc_JR(mode->Plots,&name);game_stl::Tidy(&name);
   if(!plot){Lua_Warning_WA(script,"Get_Story_Plot -- plot %s not found.",string->Value.c_str());return nullptr;}
   auto* wrapper=static_cast<luascript::LuaVar*>(Create_Story_Plot_Wrapper_CY(reinterpret_cast<void*>(plot),script));if(!wrapper)return nullptr;
   wrapper->AddRef();return engine::lua::With_Reference(wrapper,[&]()->void* {return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),wrapper);});
  });
 });
}
REIMPL_REPLACE(0x1406a2d90,leaf::Get_Story_Plot_WW);
}
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/foundation/hash_map_layout.hpp"
namespace {
struct EnumRegistry {void* Vtable;foundation::HashMapLayout<std::int32_t,game_stl::String> IDs;foundation::HashMapLayout<game_stl::String,std::int32_t> Names;std::uint64_t Maximum;};
static_assert(offsetof(EnumRegistry,IDs)==8);static_assert(offsetof(EnumRegistry,Names)==0x48);static_assert(offsetof(EnumRegistry,Maximum)==0x88);static_assert(sizeof(EnumRegistry)==0x90);
// XML cursor: inline initialization at 0x14046d1f6 and destructor at 0x14046d7e0.
struct XMLCursor {void* Current;void* Root;game_stl::String Filename;void* Buffer;std::uint8_t Pad38[0x20];};
static_assert(offsetof(XMLCursor,Current)==0);static_assert(offsetof(XMLCursor,Root)==8);static_assert(offsetof(XMLCursor,Filename)==0x10);static_assert(offsetof(XMLCursor,Buffer)==0x30);static_assert(sizeof(XMLCursor)==0x58);
void Init_XML_WW(XMLCursor& cursor) {cursor.Current=nullptr;cursor.Root=nullptr;cursor.Filename.Size=0;cursor.Filename.Capacity=15;cursor.Filename.Pointer=nullptr;cursor.Buffer=nullptr;}
void Tidy_XML_WW(XMLCursor& cursor) {if(cursor.Root)leaf::Delete_XML_Node_VN(cursor.Root,1);if(cursor.Buffer)game_stl::Game_Delete(cursor.Buffer,0);game_stl::Tidy(&cursor.Filename);}
std::int32_t XML_Name_WW(XMLCursor& cursor,game_stl::String& name) {return static_cast<std::int32_t>(leaf::Xml_Cursor_Get_Name(&cursor,reinterpret_cast<std::string*>(&name)));}
std::int32_t XML_Text_WW(XMLCursor& cursor,game_stl::String& text) {return static_cast<std::int32_t>(leaf::Xml_Cursor_Get_Text(&cursor,reinterpret_cast<std::string*>(&text)));}
game_stl::String Empty_String_WW() {game_stl::String s;game_stl::Construct_Empty(&s);return s;}
void Construct_Enum_WW(EnumRegistry* s,const game_stl::String* name,std::uintptr_t vtable) {leaf::Construct_UInt_Conversion_QP(s,name);reimpl::use_original_vtable(s,vtable);s->IDs.Construct();s->Names.Construct();s->Maximum=0;}
void* Load_Dynamic_Enum_WW(const void* prefix,const void* name,std::uintptr_t baseVT,std::uintptr_t derivedVT) {
 auto* s=static_cast<EnumRegistry*>(game_stl::Game_New(0x90));if(!s)return nullptr;Construct_Enum_WW(s,static_cast<const game_stl::String*>(name),baseVT);reimpl::use_original_vtable(s,derivedVT);XMLCursor cursor;Init_XML_WW(cursor);
 game_stl::String extension=Empty_String_WW();std::memcpy(extension.Buffer,".XML",5);extension.Size=4;game_stl::String base;leaf::Concatenate_Strings_SW(&base,prefix,name);game_stl::String path;leaf::Concatenate_Moved_Strings_SV(&path,0,&base,&extension);game_stl::Tidy(&base);game_stl::Tidy(&extension);
 game_stl::String filename=Empty_String_WW();leaf::Assign_String_TA(&filename,path.c_str(),std::strlen(path.c_str()));auto status=static_cast<std::int32_t>(leaf::Parse_Xml_File_WI(&cursor,&filename,1));game_stl::Tidy(&filename);void* result=s;
 if(status<0){leaf::Debug_Printf_RZ("Error: can't open XML file %s\012",path.c_str());leaf::Debug_Printf_RZ("Error: Can't create database data from file %s\012",path.c_str());
 // Signature from call sites 0x14046d3b4/0x14046db84: deleting destructor slot 0, rcx registry, edx=1.
 using Delete=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Delete**>(s))[0](s,1);result=nullptr;
 }else {std::uint32_t next=0;while(status==0){auto key=Empty_String_WW();XML_Name_WW(cursor,key);auto value=Empty_String_WW();XML_Text_WW(cursor,value);std::uint32_t id=next;if(value.Size)id=static_cast<std::uint32_t>(foundation::Parse_Integer(value.c_str()));
 const bool ok=leaf::Register_Enum_Name_VU(s,static_cast<std::int32_t>(id),&key);if(!ok){leaf::Debug_Printf_RZ("ERROR: couldn't add enum entry (%s) with value %x to enum %s",key.c_str(),id,static_cast<const game_stl::String*>(name)->c_str());using Delete=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Delete**>(s))[0](s,1);game_stl::Tidy(&value);game_stl::Tidy(&key);result=nullptr;break;}
 ++next;game_stl::Tidy(&value);game_stl::Tidy(&key);status=static_cast<std::int32_t>(leaf::Xml_Cursor_Next_Sibling(&cursor));}}
 game_stl::Tidy(&path);Tidy_XML_WW(cursor);return result;
}
}
namespace leaf {
void* Create_Perception_Token_Enum_WW(const void* prefix,const void* name) {return foundation::Load_UInt_Enum(static_cast<const game_stl::String*>(prefix),static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046d0c0,leaf::Create_Perception_Token_Enum_WW);
void* Create_Surface_FX_Enum_WW(const void* prefix,const void* name) {return foundation::Load_Surface_Enum(static_cast<const game_stl::String*>(prefix),static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046d890,leaf::Create_Surface_FX_Enum_WW);
void* Create_Goal_State_Enum_WW(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Goal_State);}
REIMPL_REPLACE(0x1405e5890,leaf::Create_Goal_State_Enum_WW);
}
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
namespace {
struct EventSlot {void* Event;std::uint8_t Pad[0x20];};static_assert(sizeof(EventSlot)==0x28);
struct PlayerRules {std::uint8_t Pad[0x108];std::uint8_t Allied;std::uint8_t Pad109[0x1c77];EventSlot Events[8];std::uint8_t Pad1ec0[0x1e8];std::uint8_t Special;std::uint8_t Pad20a9[0xee7];game_stl::String Movie;};
static_assert(offsetof(PlayerRules,Allied)==0x108);static_assert(offsetof(PlayerRules,Events)==0x1d80);static_assert(offsetof(PlayerRules,Special)==0x20a8);static_assert(offsetof(PlayerRules,Movie)==0x2f90);
struct RulePlayer {std::uint8_t Pad[0x4c];std::int32_t Index;std::uint8_t Pad50[0x18];PlayerRules* Rules;};static_assert(offsetof(RulePlayer,Index)==0x4c);static_assert(offsetof(RulePlayer,Rules)==0x68);
struct RuleMode {std::uint32_t Kind;std::int32_t First;std::int32_t Second;std::uint8_t Pad0c[0x44];std::uint8_t Special;};static_assert(offsetof(RuleMode,First)==4);static_assert(offsetof(RuleMode,Second)==8);static_assert(offsetof(RuleMode,Special)==0x50);
struct RuleScreen {void* Vtable;std::uint8_t Pad08[0x2c8];std::uint8_t Done;std::uint8_t Pad2d1[3];std::uint32_t SpeechID;};static_assert(offsetof(RuleScreen,Done)==0x2d0);static_assert(offsetof(RuleScreen,SpeechID)==0x2d4);
struct RuleEvent {std::uint8_t Pad[0x20];std::uint32_t ID;};static_assert(offsetof(RuleEvent,ID)==0x20);
std::int32_t Screen_Kind_WW(void* s) { // Signature from call sites 0x140364cbd,0x140364ce5,0x140364d32/63/9e: rcx receiver, eax enum, slot 28; rdx at ce5 is vtable scratch.
 using F=std::int32_t(*)(void*);return (*reinterpret_cast<F**>(s))[28](s);}
struct PerceptionContext {foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;void* Evaluator;void* Subject;void* Extra;};
static_assert(offsetof(PerceptionContext,Evaluator)==0x40);static_assert(offsetof(PerceptionContext,Subject)==0x48);static_assert(offsetof(PerceptionContext,Extra)==0x50);static_assert(sizeof(PerceptionContext)==0x58);
struct Bindings {void* Vtable;foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;double Value;std::uint32_t Kind;std::uint8_t Pad54[4];PerceptionContext* Context;std::uint32_t* First;std::uint32_t* Last;std::uint64_t State;};
static_assert(offsetof(Bindings,Map)==8);static_assert(offsetof(Bindings,Value)==0x48);static_assert(offsetof(Bindings,Kind)==0x50);static_assert(offsetof(Bindings,Context)==0x58);static_assert(offsetof(Bindings,First)==0x60);static_assert(offsetof(Bindings,Last)==0x68);static_assert(offsetof(Bindings,State)==0x70);static_assert(sizeof(Bindings)==0x78);
struct EvalSubject {std::uint8_t Pad[0x28];RulePlayer* Player;};static_assert(offsetof(EvalSubject,Player)==0x28);
struct PlayerRelation {std::uint8_t Pad[0x28];void* Subject;};static_assert(offsetof(PlayerRelation,Subject)==0x28);
}
namespace leaf {
void Select_Mode_Speech_WW(void* self,std::int32_t ticks) {
 auto* s=static_cast<RuleScreen*>(self); // Signature from call site 0x140364b2f: rcx self, edx incoming ticks still defined, AL predicate; slot 30.
 using Active=bool(*)(void*,std::int32_t);if(!(*reinterpret_cast<Active**>(s))[30](s,ticks)||s->Done==1)return;
 void* modes=engine::modes::Manager_Field<void,0x0>();if(!*engine::modes::Manager_Field<std::uint8_t,0x1e3>()||!leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(modes),self)){s->Done=1;return;}
 if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1)return;
 if(ticks<static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*10))return;
 if(static_cast<std::uint32_t>(*audio::Speech_Field<void**,0x68>()-*audio::Speech_Field<void**,0x60>()))return;s->Done=1;
 auto* player=static_cast<RulePlayer*>(Current_Pointer(::players::Primary_Field<void>()));if(!player||!player->Rules)return;auto* rules=player->Rules;
 const auto attack=GameMode_Is_Attacker(modes,player->Index);const auto defend=reimpl::original<bool(*)(void*,std::uint32_t)>(0x14028aec0)(modes,static_cast<std::uint32_t>(player->Index));if(!attack&&!defend)return;
 auto* mode=static_cast<RuleMode*>(Next_Mode_Record_PA(modes));if(!mode)return;auto* first=static_cast<RulePlayer*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),mode->First));if(!first)return;auto* second=static_cast<RulePlayer*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),mode->Second));if(!second||!first->Rules||!second->Rules)return;
 auto* event=static_cast<RuleEvent*>(Find_Mode_Rule_Result_QH(self,player,static_cast<std::uint8_t>(attack)));if(!event){if(Screen_Kind_WW(self)==1){auto* parent=leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(modes),self);if(parent&&Screen_Kind_WW(parent)==0&&Count_Active_Player_Status_OU(parent,player->Index)<2){if(attack)event=static_cast<RuleEvent*>(rules->Events[6].Event);else if(defend)event=static_cast<RuleEvent*>(rules->Events[7].Event);}}
 if(!event&&mode->Special==1&&Screen_Kind_WW(self)==1){if(attack)event=static_cast<RuleEvent*>(rules->Events[4].Event);else if(defend)event=static_cast<RuleEvent*>(rules->Events[5].Event);}
 if(!event){if(Screen_Kind_WW(self)==1){if(attack){if(second->Rules->Special!=1)return;event=static_cast<RuleEvent*>(rules->Events[0].Event);}else {if(!defend)return;event=static_cast<RuleEvent*>(rules->Events[1].Event);}}else {if(Screen_Kind_WW(self)!=2)return;if(attack)event=static_cast<RuleEvent*>(rules->Events[2].Event);else {if(!defend)return;event=static_cast<RuleEvent*>(rules->Events[3].Event);}}}}
 if(!event)return;Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);game_stl::String movie;Copy_String_Construct(&movie,&rules->Movie);if(movie.Size&&Play_Screen_Movie_WL(engine::ui::Command_Bar_At<void,0x140b27f60>(),movie.c_str(),1)==1)s->SpeechID=event->ID;game_stl::Tidy(&movie);
}
REIMPL_REPLACE(0x140364b20,leaf::Select_Mode_Speech_WW);
std::uint32_t Evaluate_Player_Relation_WW(void* self,std::uint32_t mask,void* subject) {
 auto* owner=static_cast<PlayerRelation*>(self);if(!owner->Subject||!subject)return 0;
 // Signature from call site 0x140665a68: rcx subject, edx=3, pointer result, slot 2.
 using Behavior=void*(*)(void*,std::uint32_t);auto* behavior=(*reinterpret_cast<Behavior**>(owner->Subject))[2](owner->Subject,3);if(!behavior||!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(behavior),owner->Subject))return 0;
 auto* child=static_cast<ChildSystem*>(Find_Current_Global_Child_ST(subject,0));void* evaluator=child->System;
 auto& relation_parameters=engine::ai::Perception_Selector(0x140b39d70);
 if(!relation_parameters.First){auto* value=static_cast<std::uint32_t*>(game_stl::Game_New(4));*value=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc4>();relation_parameters={value,value+1,value+1};}

 PerceptionContext context;context.Map.Construct();context.Evaluator=evaluator;context.Subject=self;context.Extra=static_cast<EvalSubject*>(subject)->Player;Bindings bindings;engine::ai::Install_Parameter_Bindings_Table(&bindings);bindings.Map.Construct();bindings.Value=0;bindings.Kind=0;bindings.Context=&context;bindings.First=relation_parameters.First;bindings.Last=relation_parameters.Last;bindings.State=0;
 // Signature from call site 0x140665bf0: rcx self, pointer result, slot 5. At 0x140665c01: rcx evaluator, rdx bindings, r8 double output; result ignored, slot 1.
 using Get=void*(*)(void*);auto* eval=(*reinterpret_cast<Get**>(self))[5](self);double value;using Eval=void(*)(void*,void*,double*);(*reinterpret_cast<Eval**>(eval))[1](eval,&bindings,&value);const auto id=_mm_cvttsd_si32(_mm_set_sd(value));std::uint8_t result=static_cast<std::uint8_t>(mask)&1;auto* player=static_cast<EvalSubject*>(subject)->Player;
 if(player->Index!=id){auto* found=static_cast<RulePlayer*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id));bool ally=false;if(found){found=static_cast<RulePlayer*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id));ally=found->Rules&&found->Rules->Allied;}if(ally)result=static_cast<std::uint8_t>((mask>>2)&1);else if(Flag_Table_Is_Clear(player,id))result=0;else result=static_cast<std::uint8_t>((mask>>1)&1);}
 Destroy_Perception_Bindings_VT(&bindings);foundation::Destroy_Trivial_Hash_Map32(&context);return result;
}
REIMPL_REPLACE(0x140665a30,leaf::Evaluate_Player_Relation_WW);
}
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
namespace {
struct Vector3 {float X,Y,Z;};static_assert(sizeof(Vector3)==12);
struct CameraBox {std::uint32_t Words[0x42];};static_assert(sizeof(CameraBox)==0x108);
struct BoxSource {std::uint8_t Pad[0xf4];CameraBox Box;};static_assert(offsetof(BoxSource,Box)==0xf4);
struct BoxOwner {std::uint8_t Pad[0x40];BoxSource* Source;};static_assert(offsetof(BoxOwner,Source)==0x40);
struct MinimapView {void* Map;std::int32_t Kind;std::uint8_t Pad0c[0x64];float PlaneHeight;std::uint8_t Pad74[0x4c];std::uint8_t BoundSecond;std::uint8_t Padc1[0x6f];std::uint8_t BoundFirst;std::uint8_t Pad131[0x3b7];std::int32_t Disabled;};
static_assert(offsetof(MinimapView,Map)==0);static_assert(offsetof(MinimapView,Kind)==8);static_assert(offsetof(MinimapView,PlaneHeight)==0x70);static_assert(offsetof(MinimapView,BoundSecond)==0xc0);static_assert(offsetof(MinimapView,BoundFirst)==0x130);static_assert(offsetof(MinimapView,Disabled)==0x4e8);
float Min_WW(float a,float b){return a<b?a:b;}float Max_WW(float a,float b){return a>b?a:b;}
}
namespace leaf {
bool Set_Minimap_Visible_Corners_WW(void* self,void* source,void* grid,std::uint8_t clear) {
 auto* s=static_cast<MinimapView*>(self);if(s->Disabled||!s->Map)return false;leaf_fc::Set_Clamped_Fraction_A0_Entry(s->Map,engine::graphics::Minimap_Visible_Fraction());if(s->Kind!=1&&s->Kind!=2)return false;
 const float plane[4]={0,0,1,s->PlaneHeight+0.0f};struct BoxBuffer {CameraBox Box;std::uint8_t Padding[0x98];};static_assert(sizeof(BoxBuffer)==0x1a0);BoxBuffer box_storage;auto& box=box_storage.Box;auto* object=static_cast<BoxOwner*>(source);Assign_Dword_Record_KU(&box,&object->Source->Box);Assign_Dword_Record_KU(&box,&object->Source->Box);Vector3 hit[8];float fraction[8];reimpl::original<std::uint8_t(*)(const void*,const float*,void*,float*)>(0x1402330f0)(&box,plane,hit,fraction);
 Vector3 a,b,c,d;if(!(fraction[2]<0.0f)&&!(fraction[3]<0.0f)&&!(fraction[2]>1.0f)&&!(fraction[3]>1.0f)){c=hit[2];d=hit[3];}else {c=hit[6];d=hit[7];}if(!(fraction[0]<0.0f)&&!(fraction[1]<0.0f)){a=hit[0];b=hit[1];}else {a=hit[4];b=hit[5];c=hit[6];d=hit[7];}
 if(s->Kind==1?s->BoundFirst:s->BoundSecond){float xMin=Min_WW(Min_WW(Min_WW(a.X,b.X),c.X),d.X);float yMin=Min_WW(Min_WW(Min_WW(a.Y,b.Y),c.Y),d.Y);float zMin=Min_WW(Min_WW(Min_WW(a.Z,b.Z),c.Z),d.Z);float xMax=Max_WW(Max_WW(Max_WW(a.X,b.X),c.X),d.X);float yMax=Max_WW(Max_WW(Max_WW(a.Y,b.Y),c.Y),d.Y);float zMax=Max_WW(Max_WW(Max_WW(a.Z,b.Z),c.Z),d.Z);a={xMin,yMax,0};b={xMax,yMax,zMax};c={xMin,yMin,zMin};d={xMax,yMin,0};}
 Set_Viewport_Corners_NL(s->Map,&a.X,&b.X,&c.X,&d.X);Set_Minimap_Grid_WF(s->Map,grid);return Begin_Minimap_Update_WM(s->Map,clear);
}
REIMPL_REPLACE(0x140358ea0,leaf::Set_Minimap_Visible_Corners_WW);
}
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
namespace {
struct MovementType {std::uint8_t Pad[0x384];float Linear;std::uint8_t Pad388[0x1d90];float Range;};static_assert(offsetof(MovementType,Linear)==0x384);static_assert(offsetof(MovementType,Range)==0x2118);
struct MovementUnit {void* Vtable;std::uint8_t Pad08[0x70];Vector3 Position;float Angles[3];std::uint8_t Pad90[0x80];void* Members;std::uint8_t Pad118[0x180];MovementType* Type;std::uint8_t Pad2a0[0x10];MovementUnit* Team;std::uint8_t Pad2b8[0x90];std::int8_t Active;};
static_assert(offsetof(MovementUnit,Position)==0x78);static_assert(offsetof(MovementUnit,Angles)==0x84);static_assert(offsetof(MovementUnit,Members)==0x110);static_assert(offsetof(MovementUnit,Type)==0x298);static_assert(offsetof(MovementUnit,Team)==0x2b0);static_assert(offsetof(MovementUnit,Active)==0x348);
struct MovementOwner {std::uint8_t Pad[0x28];MovementUnit* Unit;};static_assert(offsetof(MovementOwner,Unit)==0x28);
float Unit_Speed_WW(MovementUnit* u){return collision::Collision_Type_Speed(u->Type,u);}
}
namespace leaf {
void Move_Toward_Target_WW(void* self,void* target,std::int32_t index) {
 if(!target)return;auto* s=static_cast<MovementOwner*>(self);auto* t=static_cast<MovementUnit*>(target);auto* origin=s->Unit;auto* team=origin->Team;
 if(team&&team->Active!=-1){ // Signature from call site 0x1405cee46: rcx team, edx=22, slot 2, return ignored.
 using F=void(*)(void*,std::uint32_t);(*reinterpret_cast<F**>(team))[2](team,22);origin=static_cast<MovementUnit*>(Get_First_Node_Link(team->Members));}
 Vector3 point=t->Position;if(index!=-1){alignas(16) std::uint8_t attachment[112];point=*static_cast<Vector3*>(Get_Attachment_Position_BU(target,attachment,index));}
 const float dx=point.X-origin->Position.X,dy=point.Y-origin->Position.Y;const float distance=dx*dx+dy*dy;
 if(origin==s->Unit){auto* unit=s->Unit;float upper=Unit_Speed_WW(unit)*1.5f;float lower=Object_Type_Mode_Scale_OQ(unit->Type,unit);float base=Unit_Speed_WW(unit);float desired=Team_Adjust_Speed_PL(self,base,lower,upper);
 float angular=Scaled_Field_38C_By_Mode(s->Unit->Type);float linear=s->Unit->Type->Linear;float yaw=::leaf::Scaled_Field_3A0_By_Mode(s->Unit->Type);base=Unit_Speed_WW(s->Unit);if(desired>base){float scale=desired/base;angular*=scale;linear*=scale;yaw*=scale;}
 float range=s->Unit->Type->Range;range+=GameObject_Get_Bounds_Radius_OV(target);range*=range;
 // COMISS/JBE selects the facing path for unordered as well as distance <= range.
 if(!(distance>range)){float yaw_out,pitch_out;if(!Is_Point_Within_Facing_LA(self,&point.X,&origin->Position.X,origin->Angles,45.0f,45.0f,range,&yaw_out,&pitch_out)){float speed=Unit_Speed_WW(s->Unit);Advance_Team_Movement_WJ(self,speed,point.Z);return;}}
 if(Avoid_Collision_WD(self,&point.X,angular,linear,yaw))return;Advance_Movement_Toward_Point_UB(self,&point.X,desired,&angular,&linear,&yaw);
 }else {float speed=Unit_Speed_WW(s->Unit);Advance_Team_Movement_WJ(self,speed,point.Z);}
}
REIMPL_REPLACE(0x1405cedf0,leaf::Move_Toward_Target_WW);
}
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
namespace {
struct ProximityType {std::uint8_t Pad[0xf8];game_stl::String Name;};static_assert(offsetof(ProximityType,Name)==0xf8);
struct AliasObject {std::uint8_t Pad[0x354];std::int32_t ID;};static_assert(offsetof(AliasObject,ID)==0x354);
struct ProximityObject {void* Vtable;std::uint8_t Pad08[0x70];Vector3 Position;std::uint8_t Pad84[0x34];AliasObject* Alias;std::uint8_t Padc0[0x1d8];ProximityType* Type;};static_assert(offsetof(ProximityObject,Position)==0x78);static_assert(offsetof(ProximityObject,Alias)==0xb8);static_assert(offsetof(ProximityObject,Type)==0x298);
struct ProximityEvaluator {std::uint8_t Pad[0x98];ProximityObject* Subject;std::uint8_t Pada0[0x28];ProximityObject** Objects;std::int32_t Count;};static_assert(offsetof(ProximityEvaluator,Subject)==0x98);static_assert(offsetof(ProximityEvaluator,Objects)==0xc8);static_assert(offsetof(ProximityEvaluator,Count)==0xd0);
void Reset_Strings_WW(game_stl::Vector<game_stl::String>* v){auto* first=v->First;auto* last=v->Last;for(auto* p=first;p!=last;++p)game_stl::Tidy(p);v->Last=first;}
}
namespace leaf {
std::uint8_t Evaluate_Proximity_WW(void* self,void* input,double* output){auto* s=static_cast<ProximityEvaluator*>(self);if(!s->Subject)return 0;auto* in=static_cast<Bindings*>(input);void* system=in->Context->Evaluator;
 auto* selectors=(&engine::ai::Perception_Selector(0x140b39b90));selectors->Last=selectors->First;Push_Dword_WW(selectors,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Push_Dword_WW(selectors,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dd8>());
 auto* names=(&engine::ai::Perception_Name_Scratch(0x140b39bb0));Reset_Strings_WW(names);Gather_Script_Strings_TX(input,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
 auto* tokens=(&engine::ai::Perception_Name_Scratch(0x140b39bd0));Reset_Strings_WW(tokens);Gather_Script_Strings_TX(input,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43dec>(),tokens);double weight=0;Lookup_Lua_Number_Bits_NL(input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c64>(),reinterpret_cast<std::uint64_t*>(&weight));if(tokens->First==tokens->Last&&names->First==names->Last)return 0;
 // Signature from call site 0x14065db1c: rcx subject, edx=3, slot 2, pointer result.
 using F=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<F**>(s->Subject))[2](s->Subject,3);*output=0;
 for(std::int32_t i=0;i<s->Count;++i){auto* object=s->Objects[i];auto* type=object->Type;double distance=0;if(weight>0){float dy=object->Position.Y-s->Subject->Position.Y,dx=object->Position.X-s->Subject->Position.X,dz=object->Position.Z-s->Subject->Position.Z;distance=static_cast<double>(foundation::Square_Root((dy*dy+dx*dx)+dz*dz));if(engine::modes::Galactic_Connection_Value(behavior,s->Subject,reinterpret_cast<std::uint64_t>(s->Objects[i])))distance=0;}
 const auto count=names->Last-names->First;for(std::uint32_t n=0;n<static_cast<std::uint64_t>(count);++n){auto* name=names->First+n;if(name->Size==type->Name.Size&&std::memcmp(name->c_str(),type->Name.c_str(),name->Size)==0){if(!(weight>0)){*output=1;return 1;}double score=1-(distance/static_cast<double>(*engine::config::Game_Constants_Field<float,0x108>()))*weight;*output=*output>score?*output:score;break;}}
 if(tokens->First!=tokens->Last){PerceptionContext context;context.Map.Construct();context.Evaluator=system;context.Subject=nullptr;context.Extra=nullptr;Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),s->Objects[i]->Alias->ID);context.Extra=in->Context->Extra;Bindings bindings;Construct_Perception_Bindings_QF(&bindings);bindings.Context=&context;bindings.State=0;bindings.First=selectors->First;bindings.Last=selectors->Last;Assign_Perception_Bindings_QF(&bindings,input);double value;bool ok=(Evaluate_Next_Token_OK(system,&bindings,&value)&0xff)!=0;bool finish=false;std::uint8_t result=0;if(ok&&value>0){if(!(weight>0)){*output=1;finish=true;result=1;}else {double score=1-(distance/static_cast<double>(*engine::config::Game_Constants_Field<float,0x108>()))*weight;*output=*output>score?*output:score;}}
 Destroy_Perception_Bindings_VT(&bindings);foundation::Destroy_Trivial_Hash_Map32(&context);if(!ok||finish)return result;}
 }return 1;
}
REIMPL_REPLACE(0x14065d830,leaf::Evaluate_Proximity_WW);
}
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace {
struct TextConfig {std::uint8_t Pad[0x3a0];float Width;std::uint8_t Pad3a4[0x14];std::int32_t Height;std::uint8_t Pad3bc[0x25];std::uint8_t FlagsA,FlagsB;};static_assert(offsetof(TextConfig,Width)==0x3a0);static_assert(offsetof(TextConfig,Height)==0x3b8);static_assert(offsetof(TextConfig,FlagsA)==0x3e1);static_assert(offsetof(TextConfig,FlagsB)==0x3e2);
struct TextRecord {void* Raster;std::uint8_t Pad08[8];std::int32_t Width,Height;std::uint8_t Pad18[8];game_stl::WString Text;};static_assert(offsetof(TextRecord,Raster)==0);static_assert(offsetof(TextRecord,Width)==0x10);static_assert(offsetof(TextRecord,Height)==0x14);static_assert(offsetof(TextRecord,Text)==0x20);
struct TextSlot {TextRecord* Record;std::uint8_t Pad08[0x20];std::uint32_t X,Y;float Width,Height,Scale;std::uint8_t Pad3c[4];std::uint32_t Time;std::uint8_t Pad44[12];};static_assert(sizeof(TextSlot)==0x50);static_assert(offsetof(TextSlot,X)==0x28);static_assert(offsetof(TextSlot,Y)==0x2c);static_assert(offsetof(TextSlot,Width)==0x30);static_assert(offsetof(TextSlot,Height)==0x34);static_assert(offsetof(TextSlot,Scale)==0x38);static_assert(offsetof(TextSlot,Time)==0x40);
struct TextWidget {std::uint8_t Pad[0x80];TextConfig* Config;std::uint8_t Pad88[0x580];game_stl::WString Text[2];std::uint8_t Pad648[0x28];TextSlot Slots[2];std::uint8_t Pad710[0x98];void* Font;std::uint8_t Pad7b0[0x2c];std::uint8_t Dirty;};static_assert(offsetof(TextWidget,Config)==0x80);static_assert(offsetof(TextWidget,Text)==0x608);static_assert(offsetof(TextWidget,Slots)==0x670);static_assert(offsetof(TextWidget,Font)==0x7a8);static_assert(offsetof(TextWidget,Dirty)==0x7dc);
void Delete_Text_WW(TextRecord* record){leaf::Destroy_Text_Record_OZ(record);game_stl::Game_Delete(record,0x50);}
}
namespace leaf {
void Set_Widget_Text_WW(void* self,const void* text,std::uint8_t which,std::uint8_t force){auto* s=static_cast<TextWidget*>(self);void* original=s->Font;void* font=original?original:engine::text::Component_Fallback_Font();if(!font)return;auto* t=static_cast<const game_stl::WString*>(text);auto& slot=s->Slots[which?0:1];if(!t||!t->Size){if(slot.Record)Delete_Text_WW(slot.Record);slot.Record=nullptr;return;}
 if(slot.Record){if(!force&&std::wcscmp(slot.Record->Text.c_str(),t->c_str())==0)return;Delete_Text_WW(slot.Record);}
 float limit=s->Config?s->Config->Width:0;auto name=Empty_String_WW();auto* raw=engine::ui::Indexed_Component_Font_Name(self);if(raw)Assign_String_TA(&name,raw,std::strlen(raw));else {auto* fallback=engine::config::Game_Constants_Field<game_stl::String,0x4c0>();Assign_String_TA(&name,fallback->c_str(),fallback->Size);}
 if(s->Dirty){Release_Cached_Raster_QJ(engine::text::Font_Manager(),s->Font);font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,s->Config?s->Config->Height:0,1,0,0,1.0f);s->Font=font;}
 if(limit!=0&&original){float width=engine::ui::Scaled_Component_Text_Width(reinterpret_cast<const std::wstring*>(text),font,slot.Scale);int height=s->Config?s->Config->Height:0;while(width>limit&&height>6){--height;Release_Cached_Raster_QJ(engine::text::Font_Manager(),s->Font);s->Font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,height,1,0,0,1.0f);float scale=slot.Scale;float ratio=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(text),s->Font,0);int count=Read_First_Of_Zeroed_Pair();width=((static_cast<float>(count)*(*engine::ui::Command_Bar_At<float,0x140b28f60>()))*scale)*ratio;s->Dirty=1;}font=s->Font;}
 Assign_Wide_String_TX(&s->Text[static_cast<std::uint64_t>(which)^1],text);auto* storage=game_stl::Game_New(0x50);auto* record=storage?static_cast<TextRecord*>(Construct_Text_Record_SW(storage,text,font,s->Config?static_cast<std::uint8_t>((s->Config->FlagsB>>2)&1):0,s->Config?static_cast<std::uint8_t>((s->Config->FlagsA>>3)&1):0,0)):nullptr;slot.Record=record;
 if(!record->Raster){Delete_Text_WW(record);slot.Record=nullptr;}else {slot.Time=*engine::ui::Command_Bar_At<std::uint32_t,0x140b2a8cc>();if(t->Size){slot.X=0;slot.Y=0;int w=record->Raster?leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(record->Raster)):0;record=slot.Record;slot.Width=static_cast<float>(record->Width)/static_cast<float>(w);int h=record->Raster?leaf_f::Get_Cached_Value_1C(static_cast<leaf_f::CachedPairOwner*>(record->Raster)):0;record=slot.Record;slot.Height=static_cast<float>(record->Height)/static_cast<float>(h);}}game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140351d50,leaf::Set_Widget_Text_WW);
}
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
namespace {
struct PathData {std::uint8_t Pad[8];Vector3 Destination,Offset;std::uint8_t Pad20[0x18];std::uint32_t A,B,C;std::uint8_t Pad44[4];std::int32_t Kind;std::uint8_t Pad4c[0x10c];float Speed;};static_assert(offsetof(PathData,Destination)==8);static_assert(offsetof(PathData,Offset)==0x14);static_assert(offsetof(PathData,A)==0x38);static_assert(offsetof(PathData,B)==0x3c);static_assert(offsetof(PathData,C)==0x40);static_assert(offsetof(PathData,Kind)==0x48);static_assert(offsetof(PathData,Speed)==0x158);
struct PathType {std::uint8_t Pad[0xde0];std::uint32_t Modifier;std::uint8_t Padde4[0x18];float Altitude;};static_assert(offsetof(PathType,Modifier)==0xde0);static_assert(offsetof(PathType,Altitude)==0xdfc);
struct EventSource {std::uint8_t Pad[0x138];void* Modifiers;};static_assert(offsetof(EventSource,Modifiers)==0x138);
struct PathUnit {void* Vtable;std::uint8_t Pad08[0x70];Vector3 Position;std::uint8_t Pad84[0x24];PathData* Data;std::uint8_t Padb0[0x40];EventSource* Events;std::uint8_t Padf8[0x18];void* Members;std::uint8_t Pad118[0x180];PathType* Type;std::uint8_t Pad2a0[0x10];PathUnit* Team;};static_assert(offsetof(PathUnit,Position)==0x78);static_assert(offsetof(PathUnit,Data)==0xa8);static_assert(offsetof(PathUnit,Events)==0xf0);static_assert(offsetof(PathUnit,Members)==0x110);static_assert(offsetof(PathUnit,Type)==0x298);static_assert(offsetof(PathUnit,Team)==0x2b0);
struct PathOwner {void* Vtable;std::uint8_t Pad08[0x20];PathUnit* Unit;};static_assert(offsetof(PathOwner,Unit)==0x28);
struct PathRecord {float X,Y;std::uint8_t Pad08[0x2c];};static_assert(sizeof(PathRecord)==0x34);
struct PathCursor {std::uint8_t Pad[0x18];game_stl::Vector<PathRecord> Records;std::uint8_t Pad30[0x3d];std::uint8_t Enabled;};static_assert(offsetof(PathCursor,Records)==0x18);static_assert(offsetof(PathCursor,Enabled)==0x6d);
PathCursor* Current_Path_WW(PathData* data){return static_cast<PathCursor*>(collision::Collision_Last_Ticket(data));}
void* Path_Behavior_WW(PathUnit* u,std::uint32_t kind){ // Signature from call sites 0x1405ce05d and 0x1405ce2f0: rcx unit, edx kind, slot 2, pointer result.
 using F=void*(*)(void*,std::uint32_t);return (*reinterpret_cast<F**>(u))[2](u,kind);}
bool Path_Last_WW(PathCursor* p){return leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(p));}
PathRecord* Last_Record_WW(PathCursor* p){return static_cast<PathRecord*>(leaf::Get_Entry_Clamped(&p->Records,static_cast<std::uint32_t>(p->Records.Last-p->Records.First)-1));}
}
namespace leaf {
void Update_Movement_Path_WW(void* self){auto* s=static_cast<PathOwner*>(self);auto* unit=s->Unit;auto* team=unit->Team;auto* data=unit->Data;void* members=nullptr;PathUnit* leader=nullptr;if(team){members=Path_Behavior_WW(team,22);leader=static_cast<PathUnit*>(Get_First_Node_Link(team->Members));unit=s->Unit;}
 auto* events=unit->Events;if(events){auto* type=static_cast<PathType*>(GameObject_Get_Effective_Type_OV(unit));std::uint32_t value=type->Modifier;alignas(8) std::uint8_t key[0x28];auto* record=Key_Init_From_Source(key,s->Unit,~std::uint64_t(0),0);Set_Keyed_Modifier_UA(events->Modifiers,&value,&engine::modifiers::Formation_Category_Key,record,engine::modifiers::Empty_Label,-1.0f);Clear_Object_Key_Record(key);}
 auto* path=Current_Path_WW(data);bool fallback=false;if(path){if(!path->Enabled)path->Enabled=1;float crossing[4];if(leader==s->Unit){behaviors::Locomotor_Path_Bisector(path,crossing,team);float dot=crossing[3]*(s->Unit->Position.Y-crossing[1])+crossing[2]*(s->Unit->Position.X-crossing[0]);if(!(static_cast<double>(dot)<-0.001)){for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i){auto* member=static_cast<PathUnit*>(collision::Interface_Member_At(members,i));auto* d=member->Data;if(Current_Path_WW(d))Advance_Progress_SG(Current_Path_WW(d));}}
 if(!Path_Last_WW(path))fallback=true;else if(data->Kind!=30){auto* record=Last_Record_WW(path);float x=record->X,y=record->Y,z=s->Unit->Type->Altitude;for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i){auto* member=static_cast<PathUnit*>(collision::Interface_Member_At(members,i));auto* d=member->Data;d->Destination={x,y,z};d->A=data->A;d->B=data->B;d->C=data->C;if(Current_Path_WW(d)){behaviors::Set_Locomotor_Path_To_Last(Current_Path_WW(d));Update_Hero_Movement_UU(Path_Behavior_WW(member,1));}}}
 }else {if(!members){behaviors::Locomotor_Path_Bisector(path,crossing,s->Unit);float dot=crossing[3]*(s->Unit->Position.Y-crossing[1])+crossing[2]*(s->Unit->Position.X-crossing[0]);if(!(static_cast<double>(dot)<-0.001))Advance_Progress_SG(path);if(Path_Last_WW(path)){auto* record=Last_Record_WW(path);float x=record->X,y=record->Y;data->Destination.Z=s->Unit->Type->Altitude;data->Destination.X=x;data->Destination.Y=y;Update_Hero_Movement_UU(self);}else fallback=true;}else fallback=true;}
 if(fallback){float speed=behaviors::Locomotor_Commanded_Speed(self); // Signature from call site 0x1405ce430: rcx self only, slot 57, AL predicate.
 using F=bool(*)(void*);if((*reinterpret_cast<F**>(self))[57](self))speed=team?team->Data->Speed:data->Speed;Advance_Team_Movement_WJ(self,speed,s->Unit->Type->Altitude);}}
 unit=s->Unit;Vector3 point={data->Offset.X+unit->Position.X,data->Offset.Y+unit->Position.Y,data->Offset.Z+unit->Position.Z};Vector3 adjusted;auto* result=Adjust_Camera_Terrain_Height_TD(self,&adjusted,&point.X);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Unit),static_cast<const float*>(result),0);
}
REIMPL_REPLACE(0x1405ce010,leaf::Update_Movement_Path_WW);
}
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
namespace {
struct LuaTypeInfo {void* Name;LuaTypeInfo* Base;};static_assert(offsetof(LuaTypeInfo,Base)==8);
bool Is_Lua_Type_WW(void* value,std::uintptr_t type){if(!value)return false; // Signature from call sites 0x14069948e/0x140699553/0x1406995b7/0x140699602: rcx LuaVar, slot 4, pointer return.
 using F=LuaTypeInfo*(*)(void*);for(auto* p=(*reinterpret_cast<F**>(value))[4](value);p;p=p->Base)if(engine::lua::Type_Matches(p,type))return true;return false;}
struct PerceptionChild {std::uint8_t Pad[0x38];void* System;std::uint8_t Pad40[0x29];std::uint8_t Initialized;};static_assert(offsetof(PerceptionChild,System)==0x38);static_assert(offsetof(PerceptionChild,Initialized)==0x69);
struct PerceptionPlayer {std::uint8_t Pad[0x360];void* AI;std::uint8_t Pad368[0x110];std::int32_t ID;};static_assert(offsetof(PerceptionPlayer,AI)==0x360);static_assert(offsetof(PerceptionPlayer,ID)==0x478);
struct TargetWrapper {std::uint8_t Pad[0x38];void* Target;};static_assert(offsetof(TargetWrapper,Target)==0x38);
struct PerceptionSystemOwner {std::uint8_t Pad[0x28];void* Owner;};static_assert(offsetof(PerceptionSystemOwner,Owner)==0x28);
struct PerceptionTarget {std::uint8_t Pad[0xb8];AliasObject* Alias;std::uint8_t Padc0[0x275];std::int8_t Kind;};static_assert(offsetof(PerceptionTarget,Alias)==0xb8);static_assert(offsetof(PerceptionTarget,Kind)==0x335);
struct PerceptionFunctionName {std::uint8_t Pad[0x20];game_stl::String Name;};static_assert(offsetof(PerceptionFunctionName,Name)==0x20);
PerceptionPlayer* Wrapped_Player_WW(void* p){return reinterpret_cast<PerceptionPlayer*>(tiny::Get_Qword_Field<0x28>(p));}
PerceptionTarget* Wrapped_Object_WW(void* p){return ::engine::lua::Wrapped_Object_Value<PerceptionTarget*>(p);}
}
namespace leaf {
void* Lua_Evaluate_Perception_WW(void*,void* script,void* arguments){auto* args=static_cast<luascript::LuaTable*>(arguments);auto count=args->Value.Last-args->Value.First;if(static_cast<std::uint64_t>(count)-2>1){Script_Error_VR(script,"Evaluate_Perception: Invalid number of parameters.  Expected 2 or 3, got %d.",count);return nullptr;}auto* name=args->Value.First[0];if(!Is_Lua_Type_WW(name,0x140a157d0)){Script_Error_VR(script,"Evaluate_Perception: Invalid parameter type for parameter 1. Expected string.");return nullptr;}
 // IAT slots verified against PerceptionFunctionG imports: manager pointer and Get_Managed_Object.
 using Find=void*(*)(void*,const void*);auto* function=engine::ai::Get_Perception_Function(engine::ai::Perception_Manager_Slot(),&static_cast<luascript::LuaString*>(name)->Value);if(!function){Script_Error_VR(script,"Evaluate_Perception: Unrecognised perception function %s.",static_cast<luascript::LuaString*>(name)->Value.c_str());return nullptr;}
 void* temporary=args->Value.First[1];void* player=nullptr;if(temporary){Reference_WW(temporary,0);if(Is_Lua_Type_WW(temporary,0x140a44260)){Reference_WW(temporary,0);player=temporary;}Reference_WW(temporary,1);}if(!player){Script_Error_VR(script,"Evaluate_Perception: Invalid parameter type for parameter 2.  Expected player object.");return nullptr;}
 void* target=nullptr;void* object=nullptr;void* result=nullptr;bool valid=true;if(count==3){auto* arg=args->Value.First[2];if(Is_Lua_Type_WW(arg,0x140a44280)){Reference_WW(arg,0);target=arg;}arg=args->Value.First[2];if(Is_Lua_Type_WW(arg,0x140a43b18)){Reference_WW(arg,0);object=arg;}
 if(!target&&!object){Script_Error_VR(script,"Evaluate_Perception: Invalid parameter type for parameter 3.  Expected AI target location or game object.");valid=false;}else if((target&&!static_cast<TargetWrapper*>(target)->Target)||(object&&!Wrapped_Object_WW(object))){Script_Error_VR(script,"Evaluate_Perception: target is already dead.");valid=false;}}
 if(valid){auto* ai=Wrapped_Player_WW(player)->AI;if(!ai)Script_Error_VR(script,"Evaluate_Perception: Cannot evaluate perceptions for players with no AI.");else {void* mode=*engine::modes::Manager_Field<void*,0x38>(); // Signature from call site 0x1406996b7: rcx mode, slot 28, EAX mode enum.
 using F=std::int32_t(*)(void*);auto* child=static_cast<PerceptionChild*>(Find_Current_Global_Child_ST(ai,(*reinterpret_cast<F**>(mode))[28](mode)));if(!child||!child->Initialized)Lua_Warning_WA(script,"Evaluate_Perception: Cannot evaluate perception - AI not yet initialized.  Ask again later.");else {void* system=child->System;PerceptionContext context;context.Map.Construct();context.Evaluator=system;context.Subject=nullptr;context.Extra=nullptr;Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),Wrapped_Player_WW(player)->ID);auto* owner=static_cast<PerceptionSystemOwner*>(system)->Owner;if(Owner_Index_Lookup_Field30(owner)){auto* enemy=static_cast<PerceptionPlayer*>(Owner_Index_Lookup_Field30(owner));Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),enemy->ID);}auto* current=static_cast<PerceptionPlayer*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>()));if(current)Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),current->ID);
 if(target){void* location=static_cast<TargetWrapper*>(target)->Target; // Signature from call site 0x1406997d4: rcx location, slot 5, pointer result.
 using Get=void*(*)(void*);Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),(*reinterpret_cast<Get**>(location))[5](location));context.Subject=static_cast<TargetWrapper*>(target)->Target;}else if(object){if(Wrapped_Object_WW(object)->Kind==-1){game_stl::String key;Construct_Object_Key_TZ(&key,Wrapped_Object_WW(object));Insert_Resolved_Pointer_RH(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),&key);game_stl::Tidy(&key);}else Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),Wrapped_Object_WW(object)->Alias->ID);}
 context.Extra=Wrapped_Player_WW(player);double value=0;using Evaluate=bool(*)(const void*,const void*,double*);if(engine::ai::Evaluate_Perception(function,&context,&value)){auto* number=luascript::New_Number(value);if(number){auto* table=luascript::Alloc_Lua_Table();luascript::Push(table,number);result=table;}}else Script_Error_VR(script,"Evaluate_Perception: Error evaluating perception function %s.",static_cast<PerceptionFunctionName*>(function)->Name.c_str());foundation::Destroy_Trivial_Hash_Map32(&context);}}}
 if(object)Reference_WW(object,1);if(target)Reference_WW(target,1);Reference_WW(player,1);return result;
}
REIMPL_REPLACE(0x140699430,leaf::Lua_Evaluate_Perception_WW);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
namespace {
struct PositionType {std::uint8_t Pad[0x18];std::uint8_t Direct,Mobile,Target;std::uint8_t Pad1b[0x4e9];float Radius;};static_assert(offsetof(PositionType,Direct)==0x18);static_assert(offsetof(PositionType,Mobile)==0x19);static_assert(offsetof(PositionType,Target)==0x1a);static_assert(offsetof(PositionType,Radius)==0x504);
struct PositionEvents {std::uint8_t Pad[0x148];void* Items;std::int32_t Count;};static_assert(offsetof(PositionEvents,Items)==0x148);static_assert(offsetof(PositionEvents,Count)==0x150);
struct PositionLink {void* Prefix;std::uint8_t Lookup[0x40];};static_assert(offsetof(PositionLink,Lookup)==8);
struct PositionUnit {std::uint8_t Pad[0x78];Vector3 Position;std::uint8_t Pad84[0x6c];PositionEvents* Events;std::uint8_t Padf8[8];PositionLink* Link;std::uint8_t Pad108[0x190];PositionType* Type;std::uint8_t Pad2a0[0xb8];std::int8_t Kind;};static_assert(offsetof(PositionUnit,Position)==0x78);static_assert(offsetof(PositionUnit,Events)==0xf0);static_assert(offsetof(PositionUnit,Link)==0x100);static_assert(offsetof(PositionUnit,Type)==0x298);static_assert(offsetof(PositionUnit,Kind)==0x358);
struct PositionRecord {std::uint8_t Pad[0x28];PositionUnit* Target;void* Context;std::uint8_t Pad38[0x10];std::uint32_t Flags;std::uint8_t Pad4c[0x1c];};static_assert(sizeof(PositionRecord)==0x68);static_assert(offsetof(PositionRecord,Target)==0x28);static_assert(offsetof(PositionRecord,Context)==0x30);static_assert(offsetof(PositionRecord,Flags)==0x48);
struct PositionOwner {PositionUnit** First;PositionUnit** Last;std::uint8_t Pad10[0xd8];game_stl::Vector<PositionRecord> Records;std::uint8_t Pad100[0x118];std::int32_t State;};static_assert(offsetof(PositionOwner,First)==0);static_assert(offsetof(PositionOwner,Last)==8);static_assert(offsetof(PositionOwner,Records)==0xe8);static_assert(offsetof(PositionOwner,State)==0x218);
// Original stack local is 0xb0 bytes; constructor's highest store is +0xa8.
struct PositionQuery {std::uint8_t Pad[0x20];std::uint32_t Kind;Vector3 Origin,Direction;std::uint8_t Pad3c[8];float Residual;std::uint8_t Pad48[4];Vector3 Center;float Radius;std::uint8_t Enabled;std::uint8_t Pad5d[0x53];};static_assert(sizeof(PositionQuery)==0xb0);static_assert(offsetof(PositionQuery,Kind)==0x20);static_assert(offsetof(PositionQuery,Origin)==0x24);static_assert(offsetof(PositionQuery,Direction)==0x30);static_assert(offsetof(PositionQuery,Residual)==0x44);static_assert(offsetof(PositionQuery,Center)==0x4c);static_assert(offsetof(PositionQuery,Radius)==0x58);static_assert(offsetof(PositionQuery,Enabled)==0x5c);
float Point_Distance_WW(const Vector3& a,const float* b){float x=a.X-b[0],y=a.Y-b[1],z=a.Z-b[2];return foundation::Square_Root((x*x+y*y)+z*z);}
}
namespace leaf {
void Select_Target_Position_WW(void* self,float* position){auto* s=static_cast<PositionOwner*>(self);auto count=s->Records.Last-s->Records.First;if(!static_cast<std::int32_t>(count))return;auto* record=s->Records.First+count-1;if(!record->Target||(record->Flags&2))return;PositionUnit* best=nullptr;float maximum=-1.0f;if(!static_cast<std::uint32_t>(s->Last-s->First))return;
 std::uint32_t i=0;do {if(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(s->Last-s->First)){auto* unit=s->First[i];if(unit){float radius=unit->Type->Radius;if(radius>maximum){maximum=radius;best=unit;}auto* e=unit->Events;if(e&&e->Items&&e->Count&&unit->Link){auto* object=Find_Entry_By_Id_38(unit->Link->Lookup,e->Count);if(object){ // Signature from call site 0x14040e3fd: rcx receiver, slot 26, XMM0 float; rdx holds vtable scratch.
 using F=float(*)(void*);float value=(*reinterpret_cast<F**>(object))[26](object);if(value>0&&value>maximum){maximum=value;best=unit;}}}}}++i;}while(i<static_cast<std::uint32_t>(s->Last-s->First));
 if(!best||!(Query_Targeting_At_Object_OS(best,record->Target,record->Context)&0xff))return;if(s->State==1&&static_cast<std::int32_t>(s->Last-s->First)==1&&best->Kind!=-1){auto* target=record->Target;if(target->Type->Direct||(best->Type->Mobile&&target->Type->Target)){std::memcpy(position,&target->Position,12);return;}}
 float range=Get_Object_Scale_WI(best->Type,best);range=(range-maximum)*0.2f+maximum;if(s->State==1){Vector3 origin=best->Position;PositionQuery query;Construct_Spatial_State_KL(&query,best);query.Origin=origin;query.Kind=3;query.Enabled=1;float distance=Point_Distance_WW(origin,position);if(0.0f>maximum-distance)query.Residual=0;else query.Residual=maximum-Point_Distance_WW(origin,position);query.Center={position[0],position[1],position[2]};query.Radius=range;alignas(16) float angles[4];auto* result=static_cast<Vector3*>(Direction_To_Euler_BV(angles,position,&origin));query.Direction=*result;Reset_Movement_Previews_UT(&query);auto* token=Get_Singleton_Token_TY();Find_Ring_Position_NR(token,&query,position);Destroy_Path_Storage_UP(&query);}else {auto* owner=engine::pathfinding::Get_Space_Pathfinder();alignas(16) float out[4];auto* result=Find_Ring_Position_PL(owner,out,best,position,0,range,0x3f,0,nullptr);std::memcpy(position,result,12);}
}
REIMPL_REPLACE(0x14040e260,leaf::Select_Target_Position_WW);
}
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
namespace {
using engine::resources::TradeRoute;
using engine::resources::TradeFile;
using engine::resources::TradeNode;
using engine::resources::TradeTree;
using engine::resources::TradeDatabase;
struct TradeInsert {void* Parent;std::uint32_t Left;std::uint32_t Pad;};static_assert(offsetof(TradeInsert,Parent)==0);static_assert(offsetof(TradeInsert,Left)==8);
template<class T>TradeNode<T>* Trade_Entry_WW(TradeTree<T>& tree,std::uint32_t key,std::uint64_t limit){auto* node=tree.Head->Parent;auto* found=tree.Head;TradeInsert location={node,0,0};while(!node->Nil){location.Parent=node;location.Left=key<=node->Key;if(location.Left){found=node;node=node->Left;}else node=node->Right;}
 if(found->Nil||key<found->Key){if(tree.Size==limit)leaf::Throw_Vector_Too_Long_RZ();auto* storage=static_cast<TradeNode<T>*>(game_stl::Game_New(sizeof(TradeNode<T>)));storage->Key=key;if constexpr(sizeof(T)==sizeof(TradeFile)){storage->Value.Name.Pointer=nullptr;storage->Value.Name.Size=0;storage->Value.Name.Capacity=15;storage->Value.Time=0;}else storage->Value=nullptr;storage->Left=tree.Head;storage->Parent=tree.Head;storage->Right=tree.Head;storage->Color=0;storage->Nil=0;found=static_cast<TradeNode<T>*>(leaf::Insert_Tree_Node_QI(&tree,&location,storage));}return found;}
template<class T>TradeNode<T>* Trade_Next_WW(TradeNode<T>* n){if(!n->Right->Nil){n=n->Right;while(!n->Left->Nil)n=n->Left;return n;}auto* p=n->Parent;while(!p->Nil&&n==p->Right){n=p;p=p->Parent;}return p;}
XMLCursor* New_XML_WW(){auto* p=static_cast<XMLCursor*>(game_stl::Game_New(0x58));if(p)Init_XML_WW(*p);return p;}
void Delete_XML_WW(XMLCursor* p){if(p){Tidy_XML_WW(*p);game_stl::Game_Delete(p,0x58);}}
}
namespace leaf {
std::uint8_t Load_Trade_Routes_WW(void* self,const void* filename,std::uint8_t reload){
 auto* s=static_cast<TradeDatabase*>(self);auto* name=static_cast<const game_stl::String*>(filename);
 Debug_Printf_RZ("Creating trade routes from XML database file %s...\012",name->c_str());
 if(&s->Filename!=name)Assign_String_TA(&s->Filename,name->c_str(),name->Size);
 // XML owns a std::string filename. Getter outputs also use std::string;
 // keeping their actual destructors avoids crossing the engine allocator boundary.
 struct Document {
  engine_xml::Document* Value;
  Document():Value(static_cast<engine_xml::Document*>(foundation::Allocate(sizeof(engine_xml::Document)))){new(Value)engine_xml::Document;}
  ~Document(){engine_xml::Clear(*Value);Value->~Document();foundation::Deallocate_Sized(Value,sizeof(engine_xml::Document));}
 };
 if(!reload){
  Document document;auto* cursor=document.Value;
  if(static_cast<std::int32_t>(Parse_Xml_File_WI(cursor,filename,1))<0)return 0;
  auto* head=s->Files.Head;foundation::Erase_String_Tree50(&s->Files,&s->Files,head->Parent);
  head->Parent=head;head->Left=head;head->Right=head;s->Files.Size=0;
  std::int32_t status;
  do {
   std::string tag,value;engine_xml::Name(cursor,&tag);engine_xml::Text(cursor,&value);
   std::string path=engine::resources::Trade_Route_Root;path+=value;
   FileClass file(path);
   if(!file.FileClass::Open(0,false))Debug_Printf_RZ("Error: Unable to open listed XML file '%s'\012",path.c_str());
   else {
    auto time=file.FileClass::Get_Date_Time();auto key=crc32_bytes_Entry(value.c_str(),static_cast<std::uint32_t>(std::strlen(value.c_str())),0);
    auto* entry=Trade_Entry_WW(s->Files,key,0x333333333333333ULL);
    Assign_String_TA(&entry->Value.Name,value.c_str(),value.size());entry->Value.Time=time;file.FileClass::Close();
   }
   status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
  }while(status==0);
 }
 for(auto* entry=s->Files.Head->Left;entry!=s->Files.Head;entry=Trade_Next_WW(entry)){
  char path[280];std::strcpy(path,engine::resources::Trade_Route_Root);std::strcat(path,entry->Value.Name.c_str());
  bool changed=false;
  if(reload){FileClass file(path);if(file.FileClass::Open(0,false)==1){auto time=file.FileClass::Get_Date_Time();changed=entry->Value.Time<time;if(changed)entry->Value.Time=time;file.FileClass::Close();}}
  if(!reload||changed){
   Debug_Printf_RZ("Creating trade routes from database file %s\012",entry->Value.Name.c_str());
   Document document;auto* cursor=document.Value;std::string path_name=path;
   if(static_cast<std::int32_t>(Parse_Xml_File_WI(cursor,&path_name,1))<0){Debug_Printf_RZ("Error: Can't create trade routes from database file %s\012",path);return 0;}
   std::int32_t status;
   do {
    std::string route_name;Lookup_Text_Attribute_BP(cursor,"Name",&route_name);
    char upper[256];std::strcpy(upper,route_name.c_str());foundation::Uppercase(upper);
    auto crc=crc32_bytes_Entry(upper,static_cast<std::uint32_t>(std::strlen(upper)),0);
    struct Pending_Route {TradeRoute* Value;~Pending_Route(){if(Value){Destroy_Trade_Route_Data_QM(Value);game_stl::Game_Delete(Value,0x80);}}} pending{engine::resources::New_Trade_Route(cursor)};
    auto* route=pending.Value;
    if(!reload){Assign_String_TA(&route->Name,upper,std::strlen(upper));route->CRC=crc;auto* node=Trade_Entry_WW(s->Routes,crc,0x555555555555555ULL);Pending_Route previous{node->Value};node->Value=route;pending.Value=nullptr;Debug_Printf_RZ("--- Created new TradeRouteClass for key '%s' - CRC %u\012",upper,crc);}
    else {
     auto* node=Trade_Entry_WW(s->Routes,crc,0x555555555555555ULL);auto* dest=node->Value;
     if(dest!=route)Assign_String_TA(&dest->Name,route->Name.c_str(),route->Name.Size);
     dest->CRC=route->CRC;Assign_Registered_Text_KL(&dest->First,&route->First);Assign_Registered_Text_KL(&dest->Second,&route->Second);
     dest->A=route->A;dest->B=route->B;dest->C=route->C;dest->D=route->D;
     if(&dest->Category!=&route->Category)Assign_String_TA(&dest->Category,route->Category.c_str(),route->Category.Size);
     // Transfer the new unique line clone; the temporary retires the previous clone.
     auto* old_line=dest->Type;dest->Type=route->Type;route->Type=old_line;
    }
    status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
   }while(status==0);
  }
 }
 if(s->Routes.Size){auto* node=s->Routes.Head->Left;while(node!=s->Routes.Head){Resolve_Name_Unless_None(&node->Value->First);Resolve_Name_Unless_None(&node->Value->Second);node=Trade_Next_WW(node);}}
 s->Loaded=1;return 1;
}
REIMPL_REPLACE(0x1404715e0,leaf::Load_Trade_Routes_WW);
}
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
namespace {
struct FindData {std::uint8_t Prefix[0x2c];char Filename[276];};static_assert(sizeof(FindData)==0x140);static_assert(offsetof(FindData,Filename)==0x2c);
struct HintMapValue {game_stl::String Name;foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;};static_assert(sizeof(HintMapValue)==0x60);static_assert(offsetof(HintMapValue,Map)==0x20);
struct HintNode {void* Next;void* Previous;game_stl::String Name;foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;};static_assert(offsetof(HintNode,Map)==0x30);
struct InsertResult {void* Node;std::uint8_t Inserted;std::uint8_t Pad[7];};static_assert(sizeof(InsertResult)==16);static_assert(offsetof(InsertResult,Inserted)==8);
struct HintPair {std::int32_t ID;std::uint8_t Pad[4];double Value;};static_assert(offsetof(HintPair,Value)==8);
game_stl::String Heap_Text_WW(std::uintptr_t va,std::size_t size,std::size_t capacity){game_stl::String s;s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));s.Size=size;s.Capacity=capacity;std::memcpy(s.Pointer,reimpl::at<const char>(va),size+1);return s;}
bool Is_Dot_File_WW(const char* s){return s[0]=='.'&&(s[1]==0||(s[1]=='.'&&s[2]==0));}
void Close_Find_WW(void* manager,void* state){engine_io::Close_Search(manager,state);}
std::int32_t XML_Child_WW(XMLCursor* s){return static_cast<std::int32_t>(engine_xml::Enter(s));}
void XML_Parent_WW(XMLCursor* s){engine_xml::Leave(s);}
}
namespace leaf {
std::uint32_t Load_AI_Hint_Sets_WW(){return engine::ai::Load_Hint_Sets()?1u:0u;}
REIMPL_REPLACE(0x1404dc690,leaf::Load_AI_Hint_Sets_WW);
std::uint32_t Load_Perception_Enums_WW(){
 auto* registry=static_cast<foundation::UInt_Enum*>(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 if(!registry)return 0;
 bool good=true;
 auto append=[&](const void* text){
  if(registry->Maximum>=static_cast<std::uint64_t>(std::numeric_limits<std::int32_t>::max()))return false;
  return Register_Enum_Name_VU(registry,static_cast<std::int32_t>(registry->Maximum)+1,text);
 };
 struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
 auto* directory=foundation::Type_Directory_Field<void,0>();
 const auto count=foundation::Type_Directory_Count(directory);
 for(std::int32_t i=0;i<count;++i){
  auto* object=foundation::Type_Directory_Element_As<void>(directory,i);if(!object){good=false;continue;}
  Text key;Construct_Game_Object_Type_Key_TZ(object,&key.Value);
  if(!append(&key.Value)){good=false;continue;}
  const std::string tag="PLANET";
  if(Has_Named_Tag_CQ(object,&tag)){
   const auto& typeName=static_cast<ProximityType*>(object)->Name;
   const std::string name="Planet_"+std::string(typeName.c_str(),typeName.Size);
   if(!append(&name))good=false;
  }
 }
 // Engine path constant; equation XML and all authored elements remain external.
 const std::string base=".\\Data\\XML\\AI\\PerceptualEquations\\";
 const std::string pattern=base+"*.XML";WIN32_FIND_DATAA data{};
 auto* manager=The_Archive_Manager();void* handle=engine_io::Find_First(*manager,pattern.c_str(),&data);
 if(handle!=INVALID_HANDLE_VALUE){
  struct Search{void* Manager;void* Handle;~Search(){engine_io::Close_Search(Manager,Handle);}} search{manager,handle};
  do{
   if(Is_Dot_File_WW(data.cFileName))continue;
   engine_xml::Document document;struct DocumentGuard{engine_xml::Document& Value;~DocumentGuard(){engine_xml::Clear(Value);}} guard{document};
   auto status=static_cast<std::int32_t>(engine_xml::Load(document,base+data.cFileName,true));
   if(status<0){good=false;continue;} // do/while still advances this search after a bad file.
   do{
    std::string tag;
    if(static_cast<std::int32_t>(engine_xml::Name(&document,&tag))<0){good=false;continue;}
    const std::string name="Function_"+tag;if(!append(&name))good=false;
   }while(static_cast<std::int32_t>(engine_xml::Next(&document))==0);
  }while(engine_io::Find_Next(manager,handle,&data));
 }
 return good?1u:0u;
}
REIMPL_REPLACE(0x1404de3c0,leaf::Load_Perception_Enums_WW);
}
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct TradeUIType {std::uint8_t Pad[0x140];game_stl::WString Name;std::uint8_t Pad160[0x16c0];game_stl::String Icon;};static_assert(offsetof(TradeUIType,Name)==0x140);static_assert(offsetof(TradeUIType,Icon)==0x1820);
struct TradeUIItem {std::uint8_t Pad[0xf0];std::int32_t ID;};static_assert(offsetof(TradeUIItem,ID)==0xf0);
struct TradeUIRecord {TradeUIType* Type;TradeUIItem* Item;std::uint8_t Pad10[0x51];std::uint8_t Visible;std::uint8_t Pad62[6];};static_assert(sizeof(TradeUIRecord)==0x68);static_assert(offsetof(TradeUIRecord,Type)==0);static_assert(offsetof(TradeUIRecord,Item)==8);static_assert(offsetof(TradeUIRecord,Visible)==0x61);
struct TradeUI {std::uint8_t Pad[0x2910];game_stl::Vector<TradeUIRecord> Records;std::uint8_t Pad2928[8];void* Active;};static_assert(offsetof(TradeUI,Records)==0x2910);static_assert(offsetof(TradeUI,Active)==0x2930);
struct TradeMoney {std::uint8_t Pad[0x70];float Money;};static_assert(offsetof(TradeMoney,Money)==0x70);
struct UIGadgetID {std::uint8_t Pad[0xa0];std::uint32_t ID;};static_assert(offsetof(UIGadgetID,ID)==0xa0);
struct UIExtent {float Width,Height;};static_assert(offsetof(UIExtent,Width)==0);static_assert(offsetof(UIExtent,Height)==4);
void* UI_Control_WW(std::int32_t id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
// Signatures from call sites: slots 15/16 at 1403e7c03/12 (rcx gadget, dl flag), slot 41 at 1403e7cf4/dfa/e20 (rcx,rdx text,r8b layer,r9d=0).
void UI_Flag_WW(void* object,std::size_t slot,std::uint8_t flag){using F=void(*)(void*,std::uint8_t);(*reinterpret_cast<F**>(object))[slot](object,flag);}
void UI_Text_WW(void* object,const void* text,std::uint8_t layer){using F=void(*)(void*,const void*,std::uint8_t,std::uint32_t);(*reinterpret_cast<F**>(object))[41](object,text,layer,0);}
void UI_Color_WW(void* object,std::uint8_t color){ // Signature from call sites 1403e7e93/eb4/f09/f2a: edx/r8d bytes extended, r9b blue, stack alpha and flag bytes; slot 37.
 using F=void(*)(void*,std::uint32_t,std::uint32_t,std::uint8_t,std::uint8_t,std::uint8_t);(*reinterpret_cast<F**>(object))[37](object,color,color,color,255,1);}
}
namespace leaf {
void Update_Trade_UI_WW(void* self){auto* s=static_cast<TradeUI*>(self);if(!s->Active)return;if(s->Records.Last==s->Records.First){Clear_Detail_UI_VU(self);return;}void* group=UI_Control_WW(0x242);if(!group)return;int limit=Owned_Named_Category_Count(0x246);auto* player=static_cast<TradeMoney*>(Current_Pointer(::players::Primary_Field<void>()));float money=player->Money;int displayed=0;bool full=false;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Records.Last-s->Records.First);++i){auto* record=s->Records.First+i;if(!record->Visible)continue;void* button=UI_Control_WW(displayed+0x246);if(!button)continue;auto* type=record->Type;if(!type){UI_Flag_WW(button,16,1);UI_Flag_WW(button,15,1);continue;}game_stl::String icon;Copy_String_Construct(&icon,&type->Icon); // Signature from 0x1403e7c55: rcx button, rdx C string, r8d=0; slot 20.
 using Image=void(*)(void*,const char*,std::uint32_t);(*reinterpret_cast<Image**>(button))[20](button,icon.Size?icon.c_str():"i_button_temporary.tga",0);UI_Flag_WW(button,15,0);Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>((s->Records.First+i)->Item->ID)),0);Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(static_cast<std::int32_t>(i))),1);
 void* cost_control=UI_Control_WW(displayed+0x25e);game_stl::WString cost;cost.Pointer=nullptr;cost.Size=0;cost.Capacity=7;float price=Sum_Clamped_Float_List_BX(s->Records.First+i);int rounded=_mm_cvttss_si32(_mm_set_ss(price+0.5f));Format_Wide_String_TZ(&cost,L"$ %d",rounded);UI_Text_WW(cost_control,&cost,1);UI_Flag_WW(cost_control,15,0);void* label=UI_Control_WW(displayed+0x252);auto* source=&(s->Records.First+i)->Type->Name;game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=0;if(source->Size<8){std::memcpy(text.Buffer,source->c_str(),16);text.Capacity=7;}else {auto capacity=source->Size|7ULL;if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));std::memcpy(text.Pointer,source->c_str(),static_cast<std::size_t>(source->Size*2+2));text.Capacity=capacity;}text.Size=source->Size;
 {engine::text::Owned_Wide_Lines words;auto* extent=static_cast<UIExtent*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(label));
 // Signature from 0x1403e7de2: slot 57, rcx label, rdx wide string, xmm2 width, r9d converted height, stack output vector.
 using Wrap=void(*)(void*,const void*,float,std::int32_t,void*);(*reinterpret_cast<Wrap**>(label))[57](label,&text,extent->Width,_mm_cvttss_si32(_mm_set_ss(extent->Height)),words.Storage());UI_Text_WW(label,words.Vector,1);UI_Text_WW(label,words.ActiveCount<2?nullptr:words.Vector+1,0);UI_Flag_WW(label,15,0);bool disabled=_mm_cvttss_si32(_mm_set_ss(money+0.5f))<rounded;UI_Flag_WW(button,16,static_cast<std::uint8_t>(disabled));alignas(16) float color[4];int shade=disabled?128:255;engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,shade,shade,shade,255);
 // Signature from 0x1403e7e75/eeb: rcx button, rdx color; slot 2, result ignored.
 using SetColor=void(*)(void*,const void*);(*reinterpret_cast<SetColor**>(button))[2](button,color);UI_Color_WW(cost_control,static_cast<std::uint8_t>(shade));UI_Color_WW(label,static_cast<std::uint8_t>(shade));++displayed;full=displayed>=limit;}
 game_stl::Tidy(&text);game_stl::Tidy(&cost);game_stl::Tidy(&icon);if(full)break;}
 if(!full)for(int i=displayed;i<limit;++i){void* button=UI_Control_WW(i+0x246);if(button){UI_Flag_WW(button,16,1);UI_Flag_WW(button,15,1);auto* label=UI_Control_WW(i+0x252);if(label){UI_Flag_WW(label,15,1);auto* cost=UI_Control_WW(i+0x25e);if(cost)UI_Flag_WW(cost,15,1);}}}
 int selected=(displayed-1)/2;if(selected<0)selected=0;if(selected>5)selected=5; // Signature from 0x1403e8179: rcx group, edx selected, slot 96.
 using Select=void(*)(void*,std::uint32_t);(*reinterpret_cast<Select**>(group))[96](group,static_cast<std::uint32_t>(selected));float matrix[12]={1,0,0,0,0,1,0,static_cast<float>(5-selected)*43.0f,0,0,1,0};for(int id=0x244;id<=0x245;++id){auto* control=static_cast<UIGadgetID*>(UI_Control_WW(id));if(control){auto key=control->ID;leaf::Forward_Index_Flag_To_Sub_C8_Entry(group,static_cast<std::int32_t>(key),1);leaf::Store_Record_Via_Field_C8_R(group,std::bit_cast<std::int32_t>(key),matrix);}}
}
REIMPL_REPLACE(0x1403e7a90,leaf::Update_Trade_UI_WW);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65d830(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Proximity_WW(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6d95c0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Tokens_WW(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6db240(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Group_WW(self,context,const_cast<double*>(output)))!=0;}
}
