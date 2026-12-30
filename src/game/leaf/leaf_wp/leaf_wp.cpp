#include "game/render/frame_lifecycle.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/ai/execution_path.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/io/story_log.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/foundation/type_slot_cleanup.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/net/broadcaster.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/light_database.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/weather.hpp"
extern "C" bool Owned_Load_Particle_Bounds(void*,void*);
extern "C" bool Owned_Read_Legacy_Particle_Bounds(void*,void*);
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/production.hpp"
#include "game/production/construction_record.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/texture_policy.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_wp.hpp"
#include <cmath>
#include <cwchar>
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>
namespace {
// EventLogWindow, RTTI 140890d00; title initialized at +80.
struct Event_Log_WP { std::uint8_t Prefix[0x80]; game_stl::String Title; };
static_assert(offsetof(Event_Log_WP,Title)==0x80);
struct Goal_Target_WP { std::uint8_t Prefix[0x20]; std::uint8_t Diagnostic; };
static_assert(offsetof(Goal_Target_WP,Diagnostic)==0x20);
struct Goal_Data_WP { std::uint8_t Prefix[0x60]; Goal_Target_WP* Target; };
static_assert(offsetof(Goal_Data_WP,Target)==0x60);
struct Goal_Node_WP { void* VTable; Goal_Data_WP* Data; };
static_assert(offsetof(Goal_Node_WP,Data)==8);
struct Configuration_WP { std::uint8_t Bytes[0x1d8]; };
static_assert(sizeof(Configuration_WP)==0x1d8);
struct Player_Vector_WP { void* VTable; Configuration_WP* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Player_Vector_WP,Data)==8);
static_assert(offsetof(Player_Vector_WP,Count)==0x10);
static_assert(offsetof(Player_Vector_WP,CapacityFlags)==0x14);
struct Script_Value_WP { void* VTable; std::uint32_t RefCount; game_stl::String Text; };
static_assert(offsetof(Script_Value_WP,RefCount)==8);
static_assert(offsetof(Script_Value_WP,Text)==0x10);
// Callback cache node: map key +20, Lua map +28, cached double +70, frame +78.
struct Cache_Node_WP {
 Cache_Node_WP* Left; Cache_Node_WP* Parent; Cache_Node_WP* Right;
 std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1a[6];
 std::uint32_t Key; std::uint8_t Pad24[4]; std::uint8_t LuaMap[0x48];
 double Value; std::int32_t Frame;
};
static_assert(offsetof(Cache_Node_WP,Left)==0);
static_assert(offsetof(Cache_Node_WP,Parent)==8);
static_assert(offsetof(Cache_Node_WP,Right)==0x10);
static_assert(offsetof(Cache_Node_WP,Nil)==0x19);
static_assert(offsetof(Cache_Node_WP,Key)==0x20);
static_assert(offsetof(Cache_Node_WP,LuaMap)==0x28);
static_assert(offsetof(Cache_Node_WP,Value)==0x70);
static_assert(offsetof(Cache_Node_WP,Frame)==0x78);
struct Evaluator_WP { void** VTable; std::uint8_t Prefix[0x90]; std::int32_t Age; std::uint8_t Pad9c[4]; Cache_Node_WP* Head; std::uint8_t Pada8[0x20]; double LastFrame; };
static_assert(offsetof(Evaluator_WP,VTable)==0);
static_assert(offsetof(Evaluator_WP,Age)==0x98);
static_assert(offsetof(Evaluator_WP,Head)==0xa0);
static_assert(offsetof(Evaluator_WP,LastFrame)==0xc8);
struct Evaluation_Input_WP { std::uint8_t Prefix[0x60]; std::int32_t* First; std::int32_t* Last; };
static_assert(offsetof(Evaluation_Input_WP,First)==0x60);
static_assert(offsetof(Evaluation_Input_WP,Last)==0x68);
// Render type fields used by the pending primitive flush, 140162a20.
struct Render_Type_WP {
 std::uint8_t Prefix[0x418]; std::uint32_t Mode; std::uint8_t Pad41c[0x450];
 std::int32_t DivideByFour; std::uint8_t Pad870[0xe]; std::uint8_t ForceModeTwo;
 std::uint8_t Pad87f[0x49]; void* Texture; std::uint8_t Pad8d0[0x400];
 void* SecondaryTexture; std::uint8_t Padcd8[0x680]; std::uint8_t Alternate;
};
static_assert(offsetof(Render_Type_WP,Mode)==0x418);
static_assert(offsetof(Render_Type_WP,DivideByFour)==0x86c);
static_assert(offsetof(Render_Type_WP,ForceModeTwo)==0x87e);
static_assert(offsetof(Render_Type_WP,Texture)==0x8c8);
static_assert(offsetof(Render_Type_WP,SecondaryTexture)==0xcd0);
static_assert(offsetof(Render_Type_WP,Alternate)==0x1358);
struct Pending_Render_WP {
 std::uint8_t Prefix[0xf8]; std::int32_t Enabled; std::uint8_t Padfc[0x1c];
 Render_Type_WP* Type; std::uint8_t Pad120[0x1a0]; std::uint32_t First;
 std::int32_t Vertices; std::int32_t PrimitiveType;
};
static_assert(offsetof(Pending_Render_WP,Enabled)==0xf8);
static_assert(offsetof(Pending_Render_WP,Type)==0x118);
static_assert(offsetof(Pending_Render_WP,First)==0x2c0);
static_assert(offsetof(Pending_Render_WP,Vertices)==0x2c4);
static_assert(offsetof(Pending_Render_WP,PrimitiveType)==0x2c8);
}
namespace leaf {
bool Maximum_Default_Evaluations_WP(void* self,void* input,double* output) {
 return Maximum_Matching_Evaluations_WB(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c8c>());
}
REIMPL_REPLACE(0x140669f20,leaf::Maximum_Default_Evaluations_WP);
bool Count_Default_Evaluations_WP(void* self,void* input,double* output) {
 return Count_Eligible_Evaluations_WH(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43db8>());
}
REIMPL_REPLACE(0x14066aa60,leaf::Count_Default_Evaluations_WP);
std::int32_t Initialize_Event_Log_Window_WP() {
 return engine::event_log::Initialize();
}
REIMPL_REPLACE(0x14001aa70,leaf::Initialize_Event_Log_Window_WP);
// AIInstantiatedGoalDiagnosticsNodeClass slot 3; 140475af0 is void.
void Print_Instantiated_Goal_WP(void* self) {
 auto* target=static_cast<Goal_Node_WP*>(self)->Data->Target;
 void* item=target ? &target->Diagnostic : nullptr;
 Print_Diagnostic_Node_WB(engine::ai::Get_Diagnostics_Manager(),item);
}
REIMPL_REPLACE(0x140691970,leaf::Print_Instantiated_Goal_WP);
void* Assign_Internet_Players_WP(void* self,const void* source) {
 auto* dst=static_cast<Player_Vector_WP*>(self);auto* src=static_cast<const Player_Vector_WP*>(source);
 if(dst!=src) {
  reimpl::original<void(*)(void*)>(0x14002cc20)(dst);
  dst->CapacityFlags=(dst->CapacityFlags&0x80000000u)|(src->CapacityFlags&0x7fffffffu);
  dst->CapacityFlags=(dst->CapacityFlags&0x7fffffffu)|(src->CapacityFlags&0x80000000u);
  auto capacity=static_cast<std::int32_t>(dst->CapacityFlags<<1)>>1;
  if(capacity) {
   Resize_Internet_Players_UP(dst,static_cast<std::uint32_t>(capacity),0,1);
   for(std::int32_t i=0;i<src->Count;++i) Assign_Configuration_TR(dst->Data+i,src->Data+i);
   dst->Count=src->Count;
  }
 }
 return self;
}
REIMPL_REPLACE(0x14002c550,leaf::Assign_Internet_Players_WP);
float* Clamp_Target_Position_WP(void* self,float* position,void* source) {
 Forecast_Target_Position_WM(self,position,source);
 float bounds[8];
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1405835dd: RCX mode, RDX stack box; no other defined arguments.
 auto get=reinterpret_cast<void(*)(void*,float*)>((*static_cast<void***>(mode))[0x208/8]);get(mode,bounds);
 for(int i=0;i<2;++i) {
  const float low=bounds[i]-bounds[i+3],high=bounds[i]+bounds[i+3],value=position[i];
  position[i]=low>value ? low : (high<value ? high : value);
 }
 const float value=position[2],low=(-5000.0f),high=(5000.0f);
 position[2]=low>value ? low : (high<value ? high : value);
 return position;
}
REIMPL_REPLACE(0x1405835c0,leaf::Clamp_Target_Position_WP);
std::uint32_t Push_Formatted_Script_Value_WP(void* state) {
 auto* userdata=lua_touserdata(static_cast<lua50::lua_State*>(state),1);
 Script_Value_WP value;engine::lua::Initialize_String_Header(&value);
 value.Text.Pointer=nullptr;value.Text.Size=0;value.Text.Capacity=15;
 return engine::lua::With_Cleanup(&value.Text,engine::lua::Tidy_String,[&]{
 void* object=*static_cast<void**>(userdata);
 // signature from call site 14024c363: RCX object, RDX &Text, slot 11 returns ignored.
 reinterpret_cast<void(*)(void*,game_stl::String*)>((*static_cast<void***>(object))[11])(object,&value.Text);
 Push_Script_Value_WF(state,&value);return std::uint32_t{1};
 });
}
REIMPL_REPLACE(0x14024c320,leaf::Push_Formatted_Script_Value_WP);
bool Find_Cached_Evaluation_WP(void* self,void* input,double* output) {
 auto* owner=static_cast<Evaluator_WP*>(self);auto key=Sum_Weighted_Lua_Values_MP(input);auto age=owner->Age;
 if(age) {
  auto* head=owner->Head;auto* node=head;auto* scan=head->Parent;
  while(!scan->Nil) {if(scan->Key<key)scan=scan->Right;else{node=scan;scan=scan->Left;}}
  if(!node->Nil && key>=node->Key && node!=head) {
   while(node->Key==key) {
    if(Lua_Maps_Equal_VX(node->LuaMap,input)) {
     const auto expiry=static_cast<std::int32_t>(static_cast<std::uint32_t>(age)* *engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()+static_cast<std::uint32_t>(node->Frame));
     if((age==-1 || expiry>=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()) && node->Frame!=0){*output=node->Value;return true;}
     break;
    }
    if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}
    else{auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
    if(node==owner->Head)break;
   }
  }
 }
 return Cache_Callback_Evaluation_WF(self,input,output,key);
}
REIMPL_REPLACE(0x14064d740,leaf::Find_Cached_Evaluation_WP);
bool Evaluate_With_Elapsed_Time_WP(void* self,void* input,double* output) {
 auto* owner=static_cast<Evaluator_WP*>(self);auto* request=static_cast<Evaluation_Input_WP*>(input);
 const auto selector=request->First==request->Last ? -1 : *request->First;
 // signature from call sites 14065aa5e/aaab/ab0a/ab17: slot 9, RCX self only, AL tested.
 auto disabled=[owner]{return reinterpret_cast<bool(*)(void*)>(owner->VTable[9])(owner);};
 if(selector==*engine::ai::Perception_Token_Field<std::int32_t,0x140a43d34>()) {
  if(disabled())*output=0;else{const double frame=static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());*output=(frame-owner->LastFrame)/frame;}return true;
 }
 if(selector==*engine::ai::Perception_Token_Field<std::int32_t,0x140a43d38>()) {
  if(disabled())*output=0;else *output=(static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-owner->LastFrame)/static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());return true;
 }
 // Rebuilding the saved path matrix can run before fleet fixups finish.
 // Read the last observation even if expired, without renewing either
 // timestamp. The next simulation query applies the usual age limit.
 if (engine::ai::Restoring_Galactic_Paths() && owner->Age) {
  const auto key = Sum_Weighted_Lua_Values_MP(input);
  if (Find_Recent_Lua_Map_WM(self,input,reinterpret_cast<void**>(output),key,-1)) return true;
 }
 const bool initial=disabled();void** table=owner->VTable;bool result;
 // signature from call sites 14065ab76/aba7: RCX self, RDX input, R8 output, R9D key; AL tested.
 if(initial) {
  if(disabled()) {
   auto key=Sum_Weighted_Lua_Values_MP(input);
   result=(owner->Age && Find_Recent_Lua_Map_WM(self,input,reinterpret_cast<void**>(output),key,owner->Age)) || Cache_Callback_Evaluation_WF(self,input,output,key);
  }else{table=owner->VTable;auto key=Sum_Weighted_Lua_Values_MP(input);result=reinterpret_cast<bool(*)(void*,void*,double*,std::uint32_t)>(table[10])(self,input,output,key);}
  if(result)owner->LastFrame=static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
 }else{auto key=Sum_Weighted_Lua_Values_MP(input);result=reinterpret_cast<bool(*)(void*,void*,double*,std::uint32_t)>(table[10])(self,input,output,key);}
 return result;
}
REIMPL_REPLACE(0x14065aa20,leaf::Evaluate_With_Elapsed_Time_WP);
void Draw_Pending_Primitives_WP(void* self,const float* const* matrix,std::int32_t buffer) {
 auto* draw=static_cast<Pending_Render_WP*>(self);
 if(draw->Vertices && draw->Enabled) {
  Set_Snapped_Grid_Matrix_WM(self,matrix);
  auto flags=&Set_Slot_Object_Flags;
  flags(0,draw->Type->Texture,0,0);auto* type=draw->Type;
  if(type->Mode==4 || type->Mode==5 || type->Mode==6 || type->Mode==11){flags(1,type->SecondaryTexture,0,0);type=draw->Type;}
  const auto vertices=draw->Vertices;const auto mode=type->ForceModeTwo ? 2u : type->Mode;
  Draw_Buffer_Primitives_SO(buffer,draw->First,-1,0,static_cast<std::uint32_t>(vertices),static_cast<std::uint32_t>(vertices/(type->DivideByFour ? 4 : 3)),draw->PrimitiveType,mode,type->Alternate!=0,0);
  draw->Vertices=0;
 }
}
REIMPL_REPLACE(0x140162a20,leaf::Draw_Pending_Primitives_WP);
}

namespace {
struct Type_Info_WP { void* Name; Type_Info_WP* Parent; };
static_assert(offsetof(Type_Info_WP,Parent)==8);
struct Visibility_Signal_WP { void** VTable; std::uint32_t Mask; std::uint8_t Padc[4]; void* Target; };
static_assert(offsetof(Visibility_Signal_WP,VTable)==0);
static_assert(offsetof(Visibility_Signal_WP,Mask)==8);
static_assert(offsetof(Visibility_Signal_WP,Target)==0x10);
struct Fog_Listener_WP { std::uint8_t Prefix[0x10]; std::uint8_t Visible; std::uint8_t Pad11[7]; double Frame; std::uint32_t Mask; };
static_assert(offsetof(Fog_Listener_WP,Visible)==0x10);
static_assert(offsetof(Fog_Listener_WP,Frame)==0x18);
static_assert(offsetof(Fog_Listener_WP,Mask)==0x20);
struct Signal_Target_WP { std::uint8_t Prefix[0x28]; std::uint8_t Signal; std::uint8_t Pad29[0x2f]; void* Object; std::uint8_t Pad60[0xc1]; std::uint8_t Invalid; };
static_assert(offsetof(Signal_Target_WP,Signal)==0x28);
static_assert(offsetof(Signal_Target_WP,Object)==0x58);
static_assert(offsetof(Signal_Target_WP,Invalid)==0x121);
struct Signal_Wrapper_WP { std::uint8_t Prefix[0x28]; std::uint8_t Signal; std::uint8_t Pad29[0xf]; Signal_Target_WP* Target; void* Shared; void* Key; std::uint8_t Flag; };
static_assert(offsetof(Signal_Wrapper_WP,Signal)==0x28);
static_assert(offsetof(Signal_Wrapper_WP,Target)==0x38);
static_assert(offsetof(Signal_Wrapper_WP,Shared)==0x40);
static_assert(offsetof(Signal_Wrapper_WP,Key)==0x48);
static_assert(offsetof(Signal_Wrapper_WP,Flag)==0x50);
struct Signal_Map_Node_WP { std::uint8_t Prefix[0x20]; Signal_Wrapper_WP* Wrapper; };
static_assert(offsetof(Signal_Map_Node_WP,Wrapper)==0x20);
struct Signal_Insert_Result_WP { Signal_Map_Node_WP* Node; std::uint8_t Inserted; std::uint8_t Pad9[7]; };
static_assert(offsetof(Signal_Insert_Result_WP,Node)==0);
static_assert(offsetof(Signal_Insert_Result_WP,Inserted)==8);
struct Signal_Key_WP { void* Shared; void* Key; std::uint64_t Empty; };
static_assert(offsetof(Signal_Key_WP,Shared)==0);
static_assert(offsetof(Signal_Key_WP,Key)==8);
static_assert(offsetof(Signal_Key_WP,Empty)==0x10);
}
namespace leaf {
// FoggedPerceptualUnitEvaluatorClass<PlanetForcePerceptualEvaluatorClass> secondary slot 1.
void Receive_Visibility_Signal_WP(void* self,std::uintptr_t unused_rdx,std::uintptr_t unused_r8,void* data) {
 (void)unused_rdx;(void)unused_r8;if(!data)return;
 auto* signal=static_cast<Visibility_Signal_WP*>(data);
 // signature from call site 1406dde7f: RCX data, RDX/R8 entry parameters unchanged, R9 data.
 auto* type=reinterpret_cast<Type_Info_WP*(*)(void*,std::uintptr_t,std::uintptr_t,void*)>(signal->VTable[0])(data,unused_rdx,unused_r8,data);
 while(type && type!=engine::signals::Visibility_Data_Type())type=type->Parent;
 if(!type)return;
 auto* listener=static_cast<Fog_Listener_WP*>(self);
 void* evaluator=static_cast<void*>(static_cast<std::uint8_t*>(self)-0xb0);
 if((signal->Mask&listener->Mask)==listener->Mask){Refresh_Perception_Values_VY(evaluator,signal->Target);listener->Visible=1;}
 else if(listener->Visible){Refresh_Perception_Values_VY(evaluator,signal->Target);listener->Frame=static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());listener->Visible=0;}
}
REIMPL_REPLACE(0x1406dde60,leaf::Receive_Visibility_Signal_WP);
void* Clone_Signal_Wrapper_WP(void* self,void* key) {
 auto* source=static_cast<Signal_Wrapper_WP*>(self);auto flag=source->Flag;auto* target=source->Target;void* shared=source->Shared;Signal_Wrapper_WP* result;
 if(key){
  Signal_Key_WP mapKey{shared,key,0};Signal_Insert_Result_WP insertion;
  Insert_Pair_QJ(&engine::lua::Signal_Wrapper_Cache(),&insertion,&mapKey);
  if(insertion.Inserted){result=static_cast<Signal_Wrapper_WP*>(Create_Lua_External_WM(0x43));Set_Signal_Target_RG(result,target,shared);insertion.Node->Wrapper=result;result->Key=key;}
  else result=insertion.Node->Wrapper;
 }else{
  result=static_cast<Signal_Wrapper_WP*>(Create_Lua_External_WM(0x43));
  if(target && target->Object && !target->Invalid){
   // signature from call sites 1402598ad/8ba/8cd/8df: smart-pointer slots 1 release / 0 retain; RCX only.
   auto ref=[](void* obj,std::size_t slot){reinterpret_cast<void(*)(void*)>((*static_cast<void***>(obj))[slot])(obj);};
   if(result->Target!=target){if(result->Target)ref(result->Target,1);result->Target=target;ref(target,0);}
   if(result->Shared!=shared){if(result->Shared)ref(result->Shared,1);result->Shared=shared;if(shared)ref(shared,0);}
   void* listener=result ? &result->Signal : nullptr;void* generator=result->Target ? &result->Target->Signal : nullptr;
   Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),generator,listener,0x2f);
  }
 }
 result->Flag=flag;return result;
}
REIMPL_REPLACE(0x1402597e0,leaf::Clone_Signal_Wrapper_WP);
}

namespace {
// EnumConversionClass<tVisibilityLevelType> contains two 0x40-byte hash maps.
struct Enum_Map_WP {
 std::uint8_t Traits;std::uint8_t Pad1[3];float Load;
 game_stl::ListNode* Head;std::uint64_t Size;game_stl::Vector<void*> Buckets;std::uint64_t Mask;std::uint64_t MaxIndex;
};
static_assert(sizeof(Enum_Map_WP)==0x40);
static_assert(offsetof(Enum_Map_WP,Traits)==0);
static_assert(offsetof(Enum_Map_WP,Load)==4);
static_assert(offsetof(Enum_Map_WP,Head)==8);
static_assert(offsetof(Enum_Map_WP,Size)==0x10);
static_assert(offsetof(Enum_Map_WP,Buckets)==0x18);
static_assert(offsetof(Enum_Map_WP,Mask)==0x30);
static_assert(offsetof(Enum_Map_WP,MaxIndex)==0x38);
struct Visibility_Conversion_WP {void* VTable;Enum_Map_WP Names;Enum_Map_WP Values;std::uint64_t State;};
static_assert(sizeof(Visibility_Conversion_WP)==0x90);
static_assert(offsetof(Visibility_Conversion_WP,Names)==8);
static_assert(offsetof(Visibility_Conversion_WP,Values)==0x48);
static_assert(offsetof(Visibility_Conversion_WP,State)==0x88);
void Construct_Enum_Map_WP(Enum_Map_WP& map) {
 map.Load=0;map.Traits=0;map.Head=nullptr;map.Size=0;
 auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));head->Next=head;head->Prev=head;map.Head=head;
 map.Buckets.First=nullptr;map.Buckets.Last=nullptr;map.Buckets.End=nullptr;map.Mask=7;map.MaxIndex=8;map.Load=1;
 leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));
}
}
namespace leaf {
void* Create_Visibility_Conversion_WP(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Visibility);}
REIMPL_REPLACE(0x140510120,leaf::Create_Visibility_Conversion_WP);
void Announce_Lan_Host_Left_WP(void* player) {
 if(!player || Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0))!=player)return;
 Clear_Preview_Callbacks_QB();Initialize_Lan_Lobby_WE();
 float color[4];Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(10)));
 game_stl::String control;control.Pointer=static_cast<char*>(game_stl::Game_New(32));control.Size=17;control.Capacity=31;
 std::memcpy(control.Pointer,"IDC_LAN_CHAT_LIST\000",18);
 const auto id=*reimpl::at<std::uint32_t>(0x140a61f24);*reimpl::at<std::uint32_t>(0x140a61f24)=id+1;
 void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_HOST_LEFT_GAME");
 Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),reinterpret_cast<const std::string*>(&control),text,id,color,color,0,0,1,0);
 game_stl::Tidy(&control);
}
REIMPL_REPLACE(0x1400b9ca0,leaf::Announce_Lan_Host_Left_WP);
}

namespace {
struct Tls_Block_WP {std::uint8_t Prefix[0xd4];std::int32_t Epoch;};
static_assert(offsetof(Tls_Block_WP,Epoch)==0xd4);
void Static_Guard_WP(std::uintptr_t guard,std::uintptr_t dtor) {
 auto** blocks=reinterpret_cast<Tls_Block_WP**>(__readgsqword(0x58));
 if(*reimpl::at<std::int32_t>(guard)>blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch){
  reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
  if(*reimpl::at<std::int32_t>(guard)==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(dtor));reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));}
 }
}
struct Player_Id_WP {std::uint8_t Prefix[0x58];std::int32_t Id;};
static_assert(offsetof(Player_Id_WP,Id)==0x58);
struct Owner_Faction_WP {std::uint8_t Prefix[0x478];std::uint32_t Faction;};
static_assert(offsetof(Owner_Faction_WP,Faction)==0x478);
struct Faction_Evaluator_WP {std::uint8_t Prefix[0x98];Player_Id_WP* Player;};
static_assert(offsetof(Faction_Evaluator_WP,Player)==0x98);
struct Source_Context_WP {std::uint8_t Prefix[0x40];void* Source;};
static_assert(offsetof(Source_Context_WP,Source)==0x40);
struct Context_Request_WP {std::uint8_t Prefix[0x58];Source_Context_WP* Context;};
static_assert(offsetof(Context_Request_WP,Context)==0x58);
void Append_Dword_WP(game_stl::Vector<std::uint32_t>* vector,const std::uint32_t* value) {
 if(vector->Last==vector->End)leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,value);
 else{*vector->Last=*value;++vector->Last;}
}
struct Gui_Texture_Owner_WP {std::uint8_t Prefix[0xa0];std::uint8_t Atlas[0x10];void* Texture;std::uint8_t Padb8[0x1230];const char* Directory;};
static_assert(offsetof(Gui_Texture_Owner_WP,Atlas)==0xa0);
static_assert(offsetof(Gui_Texture_Owner_WP,Texture)==0xb0);
static_assert(offsetof(Gui_Texture_Owner_WP,Directory)==0x12e8);
}
namespace leaf {
std::uint32_t Evaluate_Faction_Ratio_WP(void* self,void* input,double* output) {
 auto* evaluator=static_cast<Faction_Evaluator_WP*>(self);if(!evaluator->Player)return 0;
 Static_Guard_WP(0x140b3b140,0x1407fb460);
 auto* numerator=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140b3b128);
 if(numerator->Last!=numerator->First)numerator->Last=numerator->First;
 auto* owner=static_cast<Owner_Faction_WP*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),evaluator->Player->Id));
 std::uint32_t faction=owner->Faction;Append_Dword_WP(numerator,&faction);Append_Dword_WP(numerator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
 Static_Guard_WP(0x140b3b160,0x1407fb3f0);
 auto* denominator=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140b3b148);
 if(denominator->Last!=denominator->First)denominator->Last=denominator->First;
 Append_Dword_WP(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Append_Dword_WP(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
 auto* context=static_cast<Context_Request_WP*>(input)->Context;
 if(!context->Source)return 0;
 return Evaluate_Ratio_WB(context->Source,input,output,reinterpret_cast<const std::uint64_t*>(denominator),reinterpret_cast<const std::uint64_t*>(numerator));
}
REIMPL_REPLACE(0x1407331a0,leaf::Evaluate_Faction_Ratio_WP);
std::uint32_t Load_Gui_Texture_Definition_WP(void* self,void* cursor) {
 auto* owner=static_cast<Gui_Texture_Owner_WP*>(self);
 game_stl::String file,compressed;file.Pointer=nullptr;file.Size=0;file.Capacity=15;compressed.Pointer=nullptr;compressed.Size=0;compressed.Capacity=15;
 const bool haveFile=Lookup_Text_Attribute_BP(cursor,"File",&file);
 const bool haveCompressed=Lookup_Text_Attribute_BP(cursor,"Compressed_File",&compressed);
 bool result=false;
 if(haveFile & haveCompressed) {
  char path[0x100]{};
  if(engine::graphics::Low_Memory_Mode())Format_Narrow_Unbounded_Flagged_IY(path,"%s.dds",compressed.c_str());
  else Format_Narrow_Unbounded_Flagged_IY(path,"%s.tga",file.c_str());
  void* texture=Load_Texture_Wrapper_BT(path,1,0);
  if(owner->Texture!=texture) {
   // signature from call sites 1401c71cd/71e2: RCX smart pointer only, release slot 1 / retain slot 0.
   if(owner->Texture)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(owner->Texture))[1])(owner->Texture);
   owner->Texture=texture;if(texture)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(texture))[0])(texture);
  }
  Format_Narrow_Unbounded_Flagged_IY(path,"%s\\%s.mtd",owner->Directory,file.c_str());
  game_stl::String atlas;atlas.Pointer=nullptr;atlas.Size=0;atlas.Capacity=15;
  Assign_String_TA(&atlas,path,std::strlen(path));Load_Atlas_Index_TP(owner->Atlas,&atlas);game_stl::Tidy(&atlas);
  auto enter=[](void* value){return static_cast<std::int32_t>(engine_xml::Enter(value));};
  auto leave=[](void* value){return static_cast<std::int32_t>(engine_xml::Leave(value));};
  if(enter(cursor)>=0 && Parse_Gui_Texture_Configuration_UA(self,cursor) && leave(cursor)>=0 && static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor))>=0 && enter(cursor)>=0 && Parse_Font_Overrides_WO(self,cursor) && leave(cursor)>=0 && static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor))>=0 && enter(cursor)>=0 && (Read_Xml_Name_Values_SP(self,cursor)&0xff)!=0)result=true;
 }
 game_stl::Tidy(&compressed);game_stl::Tidy(&file);return result ? 1u : 0u;
}
REIMPL_REPLACE(0x1401c70d0,leaf::Load_Gui_Texture_Definition_WP);
}

namespace {
}
namespace leaf {
}

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
namespace {
// GameModeManager fields read/written by 14028d940.
#pragma pack(push, 1)
struct Mode_Manager_WP {
 std::uint8_t Prefix[0x1c];std::uint32_t Kind;std::uint32_t State;std::uint64_t Pending;
 std::uint8_t Pad2c[0xc];void* Current;DynamicVectorClass<void*> Modes;
 std::uint8_t Pad58[0x28];std::uint32_t Ready;std::uint8_t Pad84[4];void* RasterA;void* RasterB;
 std::uint8_t Pad98[0x19];std::uint8_t Flag;std::uint8_t Padb2[0x133];std::uint8_t Transition;
 std::uint8_t Pad1e6[0xe];std::uint64_t LastPair;std::uint32_t LastCount;
};
#pragma pack(pop)
static_assert(offsetof(Mode_Manager_WP,Kind)==0x1c);
static_assert(offsetof(Mode_Manager_WP,State)==0x20);
static_assert(offsetof(Mode_Manager_WP,Pending)==0x24);
static_assert(offsetof(Mode_Manager_WP,Current)==0x38);
static_assert(offsetof(Mode_Manager_WP,Modes)==0x40);
static_assert(offsetof(Mode_Manager_WP,Ready)==0x80);
static_assert(offsetof(Mode_Manager_WP,RasterA)==0x88);
static_assert(offsetof(Mode_Manager_WP,RasterB)==0x90);
static_assert(offsetof(Mode_Manager_WP,Flag)==0xb1);
static_assert(offsetof(Mode_Manager_WP,Transition)==0x1e5);
static_assert(offsetof(Mode_Manager_WP,LastPair)==0x1f4);
static_assert(offsetof(Mode_Manager_WP,LastCount)==0x1fc);
void Mode_Slot_WP(void* object,std::size_t slot){(*static_cast<void(***)(void*)>(object))[slot](object);}
void Append_Pointer_WP(game_stl::Vector<void*>& vector,void* item){if(vector.Last==vector.End)leaf::Insert_Qword_SV(&vector,vector.Last,&item);else *vector.Last++=item;}
struct Evaluator_Player_WP {std::uint8_t Pad[0x68];void* ModeKey;};
struct Evaluator_Context_WP {std::uint8_t Pad[0x50];void* Player;};
struct Evaluator_Request_WP {std::uint8_t Pad[0x58];Evaluator_Context_WP* Context;};
struct Mode_Objects_WP {std::uint8_t Pad[0x38];void* Objects;};
struct Evaluation_Mode_WP {std::uint8_t Pad[0x50];Mode_Objects_WP* Mode;};
struct Evaluation_Owner_WP {std::uint8_t Pad[0x28];Evaluation_Mode_WP* Owner;};
struct Object_Count_Evaluator_WP {std::uint8_t Pad[0x98];Evaluator_Player_WP* Player;Evaluation_Owner_WP* Owner;};
struct Object_Type_WP {std::uint8_t Pad[0x298];void* Type;};
static_assert(offsetof(Evaluator_Player_WP,ModeKey)==0x68);
static_assert(offsetof(Evaluator_Context_WP,Player)==0x50);
static_assert(offsetof(Evaluator_Request_WP,Context)==0x58);
static_assert(offsetof(Mode_Objects_WP,Objects)==0x38);
static_assert(offsetof(Evaluation_Mode_WP,Mode)==0x50);
static_assert(offsetof(Evaluation_Owner_WP,Owner)==0x28);
static_assert(offsetof(Object_Count_Evaluator_WP,Player)==0x98);
static_assert(offsetof(Object_Count_Evaluator_WP,Owner)==0xa0);
static_assert(offsetof(Object_Type_WP,Type)==0x298);
}
namespace leaf {
void Clear_All_Game_Modes_WP(void* object){
    engine::graphics::frames::End_Generation("mode_clear");
    Clear_Drained_Modes_WP(object);
}
void Clear_Drained_Modes_WP(void* object){
 auto* self=static_cast<Mode_Manager_WP*>(object);
 while(self->Current){
  audio::Reset_Speech_Conversation();audio::Cancel_SFX_Conversation();
  Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio()));
  void* dispatcher=engine::signals::Get_Dispatcher();
  Dispatch_Optional_Signal_UB(dispatcher,self,0x24,reinterpret_cast<std::uintptr_t>(self->Current));
  // Signatures from call sites 14028da31/3b/dac4/dace: RCX mode only; slots 5,2,11,6, ignored returns.
  Mode_Slot_WP(self->Current,5);Mode_Slot_WP(self->Current,2);
  if(self->Modes.Vector){const auto count=self->Modes.ActiveCount;for(std::int32_t i=0;i<count;++i)if(self->Modes.Vector[i]==self->Current){Move_Qword_Range_JK(&self->Modes,i,i+1,static_cast<std::uint32_t>(count-i-1));--self->Modes.ActiveCount;break;}}
  // Signature from call site 14028da98: RCX mode, EDX deleting flag 1, destructor slot 0.
  if(self->Current)(*static_cast<void*(***)(void*,std::uint32_t)>(self->Current))[0](self->Current,1);
  self->Current=nullptr;self->Transition=0;Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
  if(self->Modes.ActiveCount){self->Current=self->Modes.Vector[0];Mode_Slot_WP(self->Current,11);Mode_Slot_WP(self->Current,6);
   // Signature from call site 14028dad8: RCX mode, slot 28, EAX stored as mode kind.
   self->Kind=(*static_cast<std::uint32_t(***)(void*)>(self->Current))[28](self->Current);Select_Mode_Value_NA(engine::simulation::Synchronizer_Field<void,0x0>());
  }else{Clear_Named_Allocations_NJ();Clear_Global_Lua_Name_Table_SB();*engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=1;Write_Demo_Recording_TO(events::Scheduled_Field<void,0x0>(),*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(),nullptr);}
 }
 Reset_Shift_Table_Owner_KK(engine::simulation::Synchronizer_Field<void,0x0>());OutgoingEventQueueClass_Clear_ME(events::Outgoing_Field<void>());Clear_Queue_Owner_TH(events::Scheduled_Field<void,0x0>());
 self->Kind=0xffffffff;self->Current=nullptr;self->Pending=0;self->Flag=0;self->Ready=1;self->State=0;
 engine::text::Release_Mode_Auxiliary_Fonts(object);
 leaf::Release_All_Type_Slot_Objects(foundation::Type_Directory_Field<void,0x0>());Release_Perception_Script_Objects_ML();self->LastPair=~std::uint64_t{0};self->LastCount=0;
}
REIMPL_REPLACE(0x14028d940,leaf::Clear_All_Game_Modes_WP);
bool Count_Owned_Matching_Objects_WP(void* object,void* request,double* output){
 auto* self=static_cast<Object_Count_Evaluator_WP*>(object);auto* input=static_cast<Evaluator_Request_WP*>(request);
 if(!self->Player||self->Player!=input->Context->Player)return false;
 void* objects=self->Owner->Owner->Mode->Objects;
 auto* units=reinterpret_cast<game_stl::Vector<Object_Type_WP*>*>(&engine::ai::Perception_Type_Scratch(0x140b3b2e8));
 if(units->size())units->Last=units->First;Collect_Movable_Objects_WF(objects,units);
 auto* names=&engine::ai::Perception_Name_Scratch(0x140b3b308);
 if(names->size()){auto* first=names->First;auto* last=names->Last;for(auto* text=first;text!=last;++text)game_stl::Tidy(text);names->Last=first;}
 Gather_Script_Strings_TX(request,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
 if(!names->size()){*output=static_cast<double>(units->size());return true;}
 auto* types=&engine::ai::Perception_Type_Scratch(0x140b3b328);Resize_Qwords_Zero_TY(types,names->size());
 for(std::uint32_t i=0;i<names->size();++i){auto* storage=types->First;storage[i]=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(names->First+i));}
 *output=0;
 for(std::uint32_t i=0;i<units->size();++i)for(std::uint32_t j=0;j<types->size();++j){void* type=units->First[i]->Type;void* candidate=types->First[j];if(type==candidate||Has_Mode_Pair_Key_SV(type,self->Player->ModeKey,candidate)){*output=*output+1.0;break;}}
 return true;
}
REIMPL_REPLACE(0x140735ef0,leaf::Count_Owned_Matching_Objects_WP);
}

#include "game/core/debug.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
// XML cursor, 0x58 bytes allocated by 140488ec0 and 140489660.
struct Xml_Reader_WP {void* Document;void* Node;game_stl::String Filename;void* Buffer;std::uint8_t Tail[0x20];};
static_assert(sizeof(Xml_Reader_WP)==0x58);
static_assert(offsetof(Xml_Reader_WP,Document)==0);
static_assert(offsetof(Xml_Reader_WP,Node)==8);
static_assert(offsetof(Xml_Reader_WP,Filename)==0x10);
static_assert(offsetof(Xml_Reader_WP,Buffer)==0x30);
Xml_Reader_WP* New_Xml_Reader_WP(){auto* reader=static_cast<Xml_Reader_WP*>(game_stl::Game_New(0x58));if(reader){reader->Document=nullptr;reader->Node=nullptr;reader->Filename.Pointer=nullptr;reader->Filename.Size=0;reader->Filename.Capacity=15;reader->Buffer=nullptr;}return reader;}
void Delete_Xml_Reader_WP(Xml_Reader_WP* reader){if(!reader)return;if(reader->Node)leaf::Delete_XML_Node_VN(reader->Node,1);if(reader->Buffer)game_stl::Game_Delete(reader->Buffer,0);game_stl::Tidy(&reader->Filename);game_stl::Game_Delete(reader,0x58);}
struct Light_Node_WP {void* Next;void* Prev;std::uint32_t Key;std::uint8_t Pad14[4];void* Light;};
struct Light_Entry_WP {std::uint32_t Key;std::uint32_t Pad;void* Light;};
struct Light_Result_WP {Light_Node_WP* Node;std::uint8_t Inserted;std::uint8_t Pad9[7];};
static_assert(offsetof(Light_Node_WP,Light)==0x18);
static_assert(offsetof(Light_Entry_WP,Key)==0);
static_assert(offsetof(Light_Entry_WP,Light)==8);
static_assert(offsetof(Light_Result_WP,Node)==0);
static_assert(offsetof(Light_Result_WP,Inserted)==8);
void Reference_Slot_WP(void* object,std::size_t slot){(*static_cast<void(***)(void*)>(object))[slot](object);}
struct Gui_Message_WP {std::uint8_t Pad[0xa8];std::uint32_t Kind;};
struct Gui_Player_Record_WP {void* Object;std::uint8_t Pad[0x180];};
static_assert(sizeof(Gui_Player_Record_WP)==0x188);
struct Corruption_Gui_WP {std::uint8_t Pad[0xde0];Gui_Player_Record_WP* Players;std::uint8_t Pade8[0x13b8];Gui_Message_WP* Message;};
struct Corruption_Object_WP {std::uint8_t Pad[0x100];void* Behaviors;std::uint8_t Pad108[0x22e];std::uint8_t Contained;std::uint8_t Transport;};
struct Behavior_Registry_WP {std::uint8_t Pad[8];std::uint8_t Map;};
static_assert(offsetof(Gui_Message_WP,Kind)==0xa8);
static_assert(offsetof(Gui_Player_Record_WP,Object)==0);
static_assert(offsetof(Corruption_Gui_WP,Players)==0xde0);
static_assert(offsetof(Corruption_Gui_WP,Message)==0x21a0);
static_assert(offsetof(Corruption_Object_WP,Behaviors)==0x100);
static_assert(offsetof(Corruption_Object_WP,Contained)==0x336);
static_assert(offsetof(Corruption_Object_WP,Transport)==0x337);
static_assert(offsetof(Behavior_Registry_WP,Map)==8);
}
namespace leaf {
bool Load_Light_Database_WP(const char* filename){return engine::graphics::Load_Light_Types(filename);}
REIMPL_REPLACE(0x140488ec0,leaf::Load_Light_Database_WP);
void Display_Corruption_Removal_Cost_WP(void* object,void* event){
 if(!event||static_cast<Gui_Message_WP*>(event)->Kind!=0x1f2)return;auto* self=static_cast<Corruption_Gui_WP*>(object);
 if(!self->Message||self->Message->Kind!=0x206)return;
 auto slot=[self](std::int32_t index){return leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(self->Message),index);};
 if(slot(1)!=8)return;auto* selected=reinterpret_cast<Corruption_Object_WP*>(slot(2));void* planet=self->Players[static_cast<std::int32_t>(slot(0))].Object;if(!selected||!planet)return;
 if(selected->Contained!=0xff){
  DynamicVectorClass<Corruption_Object_WP*> children;children.VTable=reimpl::at<void>(0x140800488);children.Vector=nullptr;children.ActiveCount=0;children.VectorMax=0;children.IsAllocated=-1;
  Append_Contained_Objects_CF(selected,&children,1);
  for(std::int32_t i=0;i<children.ActiveCount;++i)if(children.Vector[i]&&Dispatch_Contained_Named_Event_VV(self,children.Vector[i],planet)==1){selected=children.Vector[i];break;}
  // Original explicitly destroys the dynamic vector before examining transports.
  children.VTable=reimpl::at<void>(0x140800488);if(children.Vector){if(children.IsAllocated){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,children.Vector);}else game_stl::Game_Delete(children.Vector,0);children.Vector=nullptr;children.ActiveCount=0;children.VectorMax=0;}
 }
 if(selected->Transport!=0xff){auto* children=static_cast<DynamicVectorClass<Corruption_Object_WP*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(selected))));if(children)for(std::int32_t i=0;i<children->ActiveCount;++i)if(children->Vector[i]&&Dispatch_Contained_Named_Event_VV(self,children->Vector[i],planet)==1){selected=children->Vector[i];break;}}
 if(!Dispatch_Contained_Named_Event_VV(self,selected,planet)||!selected->Behaviors)return;
 auto* registry=static_cast<Behavior_Registry_WP*>(selected->Behaviors);
 for(std::int32_t i=0;i<*engine::config::Game_Constants_Field<std::int32_t,0x10a8>();++i){
  auto* names=*engine::config::Game_Constants_Field<game_stl::String*,0x10a0>();void* behavior=Find_Named_Object_In_Manager(&registry->Map,names[i].c_str());if(!behavior)continue;
  const float cost=reimpl::original<float(*)(void*,void*)>(0x1405b1730)(behavior,planet);if(0.0f>=cost)return;
  void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x339));if(!widget)return;
  game_stl::WString text;Copy_Construct_WString(&text,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_CORRUPTION_REMOVAL_DISPLAY_TEXT"));
  // Signatures from call sites 1403e1a6c/1ac8: RCX widget, RDX wide text, R8B replace, R9D 0, slot 41.
  using SetText=void(*)(void*,void*,std::uint8_t,std::uint32_t);(*static_cast<SetText**>(widget))[41](widget,&text,1,0);
  wchar_t digits[0x20];Format_Wide_Counted_IY(digits,0x20,L"%d",Round_Float_To_Int(cost));Assign_Wide_Text_TC(&text,digits,std::wcslen(digits));
  (*static_cast<SetText**>(widget))[41](widget,&text,0,0);
  // Signature from call site 1403e1ad6: RCX widget, EDX 0, slot 15.
  (*static_cast<void(***)(void*,std::uint32_t)>(widget))[15](widget,0);
  auto set=(*static_cast<void(***)(void*,const char*,std::uint32_t)>(widget))[20];const char* icon=::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(widget));set(widget,icon,0);
  game_stl::Tidy(&text);return;
 }
}
REIMPL_REPLACE(0x1403e1790,leaf::Display_Corruption_Removal_Cost_WP);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct Weather_Tree_Node_WP {Weather_Tree_Node_WP* Left;Weather_Tree_Node_WP* Parent;Weather_Tree_Node_WP* Right;std::uint8_t Color;std::uint8_t Nil;std::uint8_t Pad1a[6];std::uint32_t Key;std::uint8_t Pad24[4];void* Weather;};
struct Weather_Tree_WP {Weather_Tree_Node_WP* Head;std::uint64_t Size;};
struct Weather_Database_WP {std::uint8_t Loaded;std::uint8_t Pad1[7];std::uint64_t Timestamp;game_stl::String Filename;Weather_Tree_WP Entries;};
struct Tree_Location_WP {Weather_Tree_Node_WP* Parent;std::uint32_t Left;std::uint8_t Pad[4];};
static_assert(sizeof(Weather_Tree_Node_WP)==0x30);
static_assert(offsetof(Weather_Tree_Node_WP,Left)==0);
static_assert(offsetof(Weather_Tree_Node_WP,Parent)==8);
static_assert(offsetof(Weather_Tree_Node_WP,Right)==0x10);
static_assert(offsetof(Weather_Tree_Node_WP,Color)==0x18);
static_assert(offsetof(Weather_Tree_Node_WP,Nil)==0x19);
static_assert(offsetof(Weather_Tree_Node_WP,Key)==0x20);
static_assert(offsetof(Weather_Tree_Node_WP,Weather)==0x28);
static_assert(offsetof(Weather_Tree_WP,Head)==0);
static_assert(offsetof(Weather_Tree_WP,Size)==8);
static_assert(offsetof(Weather_Database_WP,Loaded)==0);
static_assert(offsetof(Weather_Database_WP,Timestamp)==8);
static_assert(offsetof(Weather_Database_WP,Filename)==0x10);
static_assert(offsetof(Weather_Database_WP,Entries)==0x30);
static_assert(offsetof(Tree_Location_WP,Parent)==0);
static_assert(offsetof(Tree_Location_WP,Left)==8);
}
namespace leaf {
bool Load_Weather_Scenarios_WP(void* object,const void* input,std::uint8_t update){
    return engine::graphics::Load_Weather(*static_cast<engine::graphics::Weather_Database*>(object),*static_cast<const game_stl::String*>(input),update);
}
REIMPL_REPLACE(0x140489660,leaf::Load_Weather_Scenarios_WP);
}

#include <memory>
#include <string>
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
namespace {
struct Production_Type_WP {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x754];std::int32_t Buildable;std::uint8_t Pad870[0x30];std::int32_t Level;std::uint8_t Pad8a4[0x668];std::uint32_t SpaceLevel;std::uint32_t GroundLevel;};
struct Production_Queues_WP {std::uint8_t Pad[8];DynamicVectorClass<void*> Space;DynamicVectorClass<void*> Ground;};
struct Production_Building_WP {std::uint8_t Pad[0x38];std::uint8_t Signal;std::uint8_t Pad39[0x17];std::uint32_t Id;std::uint8_t Pad54[0x7c];Production_Queues_WP* Queues;std::uint8_t Padd8[0x1c0];Production_Type_WP* Type;};
struct Production_Player_WP {std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Pad50[0x12];std::uint8_t Limited;};
struct Population_Mode_WP {std::uint8_t Pad[0x18];void* Population;};
#pragma pack(push,1)
struct Construction_WP {void* VTable;Production_Type_WP* Type;float Time;std::uint64_t Timer;float Remaining;std::uint32_t Player;std::uint32_t Flags;float Cost;std::uint32_t BuildingId;void* State;};
#pragma pack(pop)
static_assert(offsetof(Production_Type_WP,Name)==0xf8);
static_assert(offsetof(Production_Type_WP,Buildable)==0x86c);
static_assert(offsetof(Production_Type_WP,Level)==0x8a0);
static_assert(offsetof(Production_Type_WP,SpaceLevel)==0xf0c);
static_assert(offsetof(Production_Type_WP,GroundLevel)==0xf10);
static_assert(offsetof(Production_Queues_WP,Space)==8);
static_assert(offsetof(Production_Queues_WP,Ground)==0x20);
static_assert(offsetof(Production_Building_WP,Signal)==0x38);
static_assert(offsetof(Production_Building_WP,Id)==0x50);
static_assert(offsetof(Production_Building_WP,Queues)==0xd0);
static_assert(offsetof(Production_Building_WP,Type)==0x298);
static_assert(offsetof(Production_Player_WP,Id)==0x4c);
static_assert(offsetof(Production_Player_WP,Limited)==0x62);
static_assert(offsetof(Population_Mode_WP,Population)==0x18);
static_assert(sizeof(Construction_WP)==0x38);
static_assert(offsetof(Construction_WP,VTable)==0);
static_assert(offsetof(Construction_WP,Type)==8);
static_assert(offsetof(Construction_WP,Time)==0x10);
static_assert(offsetof(Construction_WP,Timer)==0x14);
static_assert(offsetof(Construction_WP,Remaining)==0x1c);
static_assert(offsetof(Construction_WP,Player)==0x20);
static_assert(offsetof(Construction_WP,Flags)==0x24);
static_assert(offsetof(Construction_WP,Cost)==0x28);
static_assert(offsetof(Construction_WP,BuildingId)==0x2c);
static_assert(offsetof(Construction_WP,State)==0x30);
}
namespace leaf {
bool Queue_Object_Construction_WP(void* self,void* building,void* type,void* player,std::uint32_t flags){
 auto* source=static_cast<Production_Building_WP*>(building);auto* definition=static_cast<Production_Type_WP*>(type);auto* owner=static_cast<Production_Player_WP*>(player);
 if(!Can_Produce_Type_WC(player,type,building,1,0,nullptr,nullptr))return false;auto* queues=source->Queues;if(definition->Buildable<=0)return false;
 DynamicVectorClass<void*>* queue;
 if(definition->SpaceLevel||leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1))queue=&queues->Space;
 else{if(definition->Buildable<=0)return false;if(!definition->GroundLevel&&(!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5c,-1)||definition->Level!=1))return false;queue=&queues->Ground;}
 if(owner->Limited&&queue->ActiveCount>=engine::config::Current_Production_Configuration().Queue_Limit)return false;
 auto* mode=static_cast<Population_Mode_WP*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));if(!Population_Has_Capacity_PL(mode->Population,type,owner->Id,1))return false;
 const float cost=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,building)));const float time=Compute_Production_Price_UC(self,type,building);
 auto destroy=[](Construction_WP* item){engine::production::Delete_Construction_Record(item,1);};
 std::unique_ptr<Construction_WP,decltype(destroy)> owned(static_cast<Construction_WP*>(game_stl::Game_New(0x38)),destroy);
 auto* item=owned.get();if(item){engine::production::Install_Construction_Table(item);item->Player=static_cast<std::uint32_t>(owner->Id);item->Timer=0;item->Time=time;item->Cost=cost;item->Type=definition;item->Flags=flags;item->BuildingId=source->Id;item->State=nullptr;Set_Registry_Value_And_Scaled(&item->Timer,time);item->Remaining=time;}
 // Capture diagnostics before either story or signal callbacks can delete a record.
 const std::string typeName=definition->Name.c_str(),buildingName=source->Type->Name.c_str();const auto playerId=item->Player;
 // Prepare ordinary growth before charging; a reentrant story callback may fill it.
 if(queue->ActiveCount>=queue->VectorMax){auto capacity=static_cast<std::uint32_t>(queue->VectorMax);Resize_Pointer_Vector_BV(queue,capacity+std::max(capacity/10,10u),0,1);}
 if(!Flag62_Zero_Or_Global_Byte(player))Player_Add_Credits_NF(player,-cost,0);
 // Append reloads current storage/count after story reentry; keep ownership on failure.
 void* value=item;Add_Vector_Pointer_BV(queue,&value);owned.release();
 Dispatch_Optional_Signal_UB(engine::signals::Get_Dispatcher(),&source->Signal,2,reinterpret_cast<std::uintptr_t>(item));
 Debug_Printf("Object '%s' added to production queue at '%s' by player %d: countdown is %.2f seconds, once underway.\012",typeName.c_str(),buildingName.c_str(),playerId,static_cast<double>(time));return true;
}
REIMPL_REPLACE(0x1403fff70,leaf::Queue_Object_Construction_WP);
}

#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
struct Movement_Object_WP {std::uint8_t Pad[0x78];float Position[3];float Angles[3];std::uint8_t Pad90[0x18];void* Locomotor;std::uint8_t Padb0[0x1e8];void* Type;std::uint8_t Pad2a0[0x97];std::uint8_t Transport;std::uint8_t Pad338[0x10];std::uint8_t Unit;};
struct Movement_Group_WP {std::uint8_t Pad[0x28];game_stl::Vector<Movement_Object_WP*> Objects;std::uint8_t Target;};
struct Movement_Path_WP {std::uint8_t Pad[0x18];LocomotorSubObject Path;std::uint8_t Tail[0x10];};
static_assert(offsetof(Movement_Object_WP,Position)==0x78);
static_assert(offsetof(Movement_Object_WP,Angles)==0x84);
static_assert(offsetof(Movement_Object_WP,Locomotor)==0xa8);
static_assert(offsetof(Movement_Object_WP,Type)==0x298);
static_assert(offsetof(Movement_Object_WP,Transport)==0x337);
static_assert(offsetof(Movement_Object_WP,Unit)==0x348);
static_assert(offsetof(Movement_Group_WP,Objects)==0x28);
static_assert(offsetof(Movement_Group_WP,Target)==0x40);
float Root_WP(float value){return foundation::Square_Root(value);}
Movement_Object_WP* First_Movement_Object_WP(void* object){return static_cast<Movement_Object_WP*>(leaf_h::Pointer_Span_At_Or_Null(reinterpret_cast<leaf_h::PointerSpanOwner*>(object),0));}
}
namespace leaf {
std::uint32_t Compute_Group_Intercept_Frame_WP(void* object,void* input,void* target){
 if(!target)return 0;auto* self=static_cast<Movement_Group_WP*>(object);auto* groups=static_cast<game_stl::Vector<void*>*>(input);auto* goal=static_cast<Movement_Object_WP*>(target);float targetSpeed=0;
 if(goal->Locomotor){auto* path=static_cast<Movement_Path_WP*>(collision::Collision_Last_Ticket(goal->Locomotor));if(path){
  // Path.Value_30 is at path+48, the mode checked by the original.
  targetSpeed=path->Path.Value_30==6?*engine::config::Game_Constants_Field<float,0x1554>():path->Path.LocomotorSubObject::Maximum_Key_Scalar();
 }}
 float radius=-1;
 for(std::uint32_t i=0;i<self->Objects.size();++i){auto* item=self->Objects.First[i];if(item->Unit==0xff){float value=Object_Target_Radius_WM(item,&self->Target);if(radius==-1||radius>value)radius=value;}}
 if(radius==-1)radius=0;float best=-1;
 for(std::uint32_t i=0;i<groups->size();++i){void* group=groups->First[i];if(!group||static_cast<std::int32_t>(static_cast<std::uint64_t>(foundation::Formation_Member_Count(group)))==0)continue;auto* item=First_Movement_Object_WP(group);if(!item)continue;
  void* type=item->Transport==0xff?GameObject_Get_Effective_Type_OV(item):item->Type;float speed=collision::Collision_Type_Speed(type,item);
  float matrix[12];std::memcpy(matrix,engine::math::Identity_Affine_Data<0>(),16);std::memcpy(matrix+4,engine::math::Identity_Affine_Data<1>(),16);std::memcpy(matrix+8,engine::math::Identity_Affine_Data<2>(),16);Euler_Degrees_Matrix_CH(goal->Angles,matrix);
  const float dx=goal->Position[0]-item->Position[0],dy=goal->Position[1]-item->Position[1],dz=goal->Position[2]-item->Position[2];
  const float vx=(((matrix[1]*0.0f+matrix[0])+matrix[2]*0.0f)+matrix[3])*targetSpeed;
  const float vy=(((matrix[5]*0.0f+matrix[4])+matrix[6]*0.0f)+matrix[7])*targetSpeed;
  const float vz=targetSpeed*0.0f;
  const float a=((vy*vy+vx*vx)+vz*vz)-speed*speed;
  const float b=((vy*dy+dx*vx)+vz*dz)*2.0f;
  const float c=(dy*dy+dx*dx)+dz*dz;float time;
  if((0x1.a36e2ep-14f)>std::fabs(a)){if(b==0)continue;time=-c/b;}
  else{const float denominator=a*2.0f;const float discriminant=b*b-(a*4.0f)*c;if(0.0f>discriminant)continue;
   if(discriminant==0)time=-b/denominator;
   else{const float root=Root_WP(discriminant);const float first=(root-b)/denominator,second=(-b-root)/denominator;const float maximum=first>second?first:second;time=first<second?first:second;if(0.0f>maximum)continue;if(!(time>0))time=maximum;}
  }
  if(0.0f>time)continue;if(best!=-1&&!(best>time))continue;
  if(time>0){const float distance=Root_WP((dy*dy+dx*dx)+dz*dz);const float velocity=distance/time;if(radius>distance)time=0;else{time=time-radius/velocity;time=0.0f>time?0.0f:time;}}
  best=time;
 }
 const auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();if(best==-1)return frame;return static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(best)))+frame;
}
REIMPL_REPLACE(0x1405cff60,leaf::Compute_Group_Intercept_Frame_WP);
}

#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
namespace {
// Original name unknown: production button lists and selected object in the GUI.
struct Production_Gui_WP {std::uint8_t Pad[0x1110];DynamicVectorClass<void*> Previous;std::uint8_t Initialized;std::uint8_t Pad1129[0xff3];std::int32_t Mode;std::uint8_t Pad2120[0x30];void* Selected;std::uint8_t Pad2158[0x54];std::uint8_t Ground;std::uint8_t Pad21ad[0xb];std::int32_t GroundCount;std::int32_t SpaceCount;};
struct Button_Type_WP {std::uint8_t Pad[0x4c];std::uint8_t Infantry;std::uint8_t Vehicle;std::uint8_t Structure;std::uint8_t Space;std::uint8_t Hero;std::uint8_t Special;std::uint8_t Pad52[0xa6];game_stl::String Name;std::uint8_t Pad118[0x754];std::int32_t Buildable;std::uint8_t Pad870[0x69c];std::uint32_t SpaceLevel;std::uint8_t Padf10[0xc30];std::int32_t Row;};
static_assert(offsetof(Production_Gui_WP,Previous)==0x1110);
static_assert(offsetof(Production_Gui_WP,Initialized)==0x1128);
static_assert(offsetof(Production_Gui_WP,Mode)==0x211c);
static_assert(offsetof(Production_Gui_WP,Selected)==0x2150);
static_assert(offsetof(Production_Gui_WP,Ground)==0x21ac);
static_assert(offsetof(Production_Gui_WP,GroundCount)==0x21b8);
static_assert(offsetof(Production_Gui_WP,SpaceCount)==0x21bc);
static_assert(offsetof(Button_Type_WP,Infantry)==0x4c);
static_assert(offsetof(Button_Type_WP,Vehicle)==0x4d);
static_assert(offsetof(Button_Type_WP,Structure)==0x4e);
static_assert(offsetof(Button_Type_WP,Space)==0x4f);
static_assert(offsetof(Button_Type_WP,Hero)==0x50);
static_assert(offsetof(Button_Type_WP,Special)==0x51);
static_assert(offsetof(Button_Type_WP,Name)==0xf8);
static_assert(offsetof(Button_Type_WP,Buildable)==0x86c);
static_assert(offsetof(Button_Type_WP,SpaceLevel)==0xf0c);
static_assert(offsetof(Button_Type_WP,Row)==0x1b40);
struct Owner_Id_WP {std::uint8_t Pad[4];std::int32_t Id;};
static_assert(offsetof(Owner_Id_WP,Id)==4);
void* Widget_WP(std::int32_t id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
void Set_Widget_Flag_WP(void* object,std::size_t slot,std::uint8_t flag){(*static_cast<void(***)(void*,std::uint8_t)>(object))[slot](object,flag);}
void Free_Dynamic_Pointers_WP(DynamicVectorClass<void*>& vector){if(vector.Vector){if(vector.IsAllocated){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);}else game_stl::Game_Delete(vector.Vector,0);vector.Vector=nullptr;vector.VectorMax=0;vector.ActiveCount=0;}}
void Push_Dynamic_Pointer_WP(DynamicVectorClass<void*>& vector,void* value){
 const auto capacity=vector.VectorMax;if(vector.ActiveCount>=capacity){const auto grow=capacity/10<10?10:capacity/10;const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(grow));
  if(next==0)Free_Dynamic_Pointers_WP(vector);
  else {const auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(next));void** storage;
   if(vector.IsAllocated){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();if(vector.Vector)storage=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,vector.Vector,size*8));else storage=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,size*8));}
   else{const auto bytes=size>~std::uint64_t{0}/8?~std::uint64_t{0}:size*8;storage=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));if(vector.Vector){const auto copy=next<capacity?next:capacity;for(std::int32_t i=0;i<copy;++i)storage[i]=vector.Vector[i];game_stl::Game_Delete(vector.Vector,0);}}
   const bool wasEmpty=vector.Vector==nullptr;vector.Vector=storage;vector.VectorMax=next;vector.ActiveCount=wasEmpty?0:(vector.ActiveCount<next?vector.ActiveCount:next);
  }
 }
 vector.Vector[vector.ActiveCount++]=value;
}
bool Dynamic_Contains_WP(const DynamicVectorClass<void*>& vector,void* value){if(vector.Vector)for(std::int32_t i=0;i<vector.ActiveCount;++i)if(vector.Vector[i]==value)return true;return false;}
}
namespace leaf {
void Refresh_Production_Buttons_WP(void* object){
 auto* self=static_cast<Production_Gui_WP*>(object);if(self->Mode!=1)return;
 auto last=[](){return static_cast<std::int32_t>(*engine::config::Game_Constants_Field<std::uint32_t,0x121f4>()+9u);};
 // Signatures from call sites 14031462e..6c1 and 1403153fc/5562: GUI slots 20 (texture),15/16 (flags),41 (text),22 (pointer),2 (color),36 (animation), all arguments explicitly set there.
 if(!self->Selected){for(std::int32_t id=10;id<=last();++id){void* widget=Widget_WP(id);if(!widget)continue;
  (*static_cast<void(***)(void*,void*,std::uint32_t)>(widget))[20](widget,nullptr,0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(~std::uintptr_t{0}),0);Set_Widget_Flag_WP(widget,15,1);Set_Widget_Flag_WP(widget,16,1);
  auto text=(*static_cast<void(***)(void*,void*,std::uint8_t,std::uint32_t)>(widget))[41];text(widget,nullptr,1,0);(*static_cast<void(***)(void*,void*,std::uint8_t,std::uint32_t)>(widget))[41](widget,nullptr,0,0);(*static_cast<void(***)(void*,void*)>(widget))[22](widget,nullptr);
  float color[4];engine::graphics::Color_Constructor<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,128,128,128,255);(*static_cast<void(***)(void*,void*)>(widget))[2](widget,color);
 }Set_Widget_Flag_WP(Widget_WP(0x49),15,1);Set_Widget_Flag_WP(Widget_WP(0x48),15,1);Populate_Component_Buttons_UC(self,0);return;}
 void* player=leaf_c::Current_Pointer(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
 DynamicVectorClass<void*> enabledFirst{},enabledSecond{},disabledFirst{},disabledSecond{},limited{};
 std::int32_t first=11,second=10,nextFirst=11,nextSecond=10;
 const auto playerId=leaf_c::Current_Pointer_Field_4C(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
 auto* owner=reimpl::original<Owner_Id_WP*(*)(void*)>(0x1403956c0)(self->Selected);
 if(owner->Id==playerId){Populate_Component_Buttons_UC(self,1);const auto count=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());
  for(std::int32_t i=0;i<count;++i){auto* type=foundation::Type_Directory_Element_As<Button_Type_WP>(foundation::Type_Directory_Field<void,0x0>(),i);int failure;std::uint64_t detail[6];
   bool enabled=Can_Produce_Type_WC(player,type,self->Selected,0,0,&failure,detail);
   const auto category=type->Infantry?2:type->Vehicle?3:type->Space?0:type->Structure?1:type->Hero?5:type->Special?6:7;
   bool available=Can_Queue_Production_WK(player,type,self->Selected);if(!enabled&&failure==9){enabled=true;Push_Dynamic_Pointer_WP(limited,type);}
   bool ground=true;if(type->Buildable>0&&(type->SpaceLevel||leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1)))ground=false;
   if(static_cast<unsigned>(category-5)<2&&!enabled)available=false;const auto row=type->Row;
   if(category==7||ground!=static_cast<bool>(self->Ground))continue;
   if(row==-1){if(!enabled&&!available)continue;Debug_Printf("Warning!  %s does not have GUI_Row set.\012",type->Name.c_str());}
   if(enabled)Push_Dynamic_Pointer_WP(row==0?enabledFirst:enabledSecond,type);
   else if(available)Push_Dynamic_Pointer_WP(row==0?disabledFirst:disabledSecond,type);
  }
  const bool allowed=(self->Ground?self->GroundCount:self->SpaceCount)<engine::config::Current_Production_Configuration().Queue_Limit;bool changed=self->Previous.ActiveCount!=enabledFirst.ActiveCount+enabledSecond.ActiveCount;
  for(int row=0;row<2;++row){auto& list=row?enabledSecond:enabledFirst;auto* index=row?&nextSecond:&nextFirst;
   for(std::int32_t i=0;i<list.ActiveCount;++i){void* type=list.Vector[i];bool enabled=true;
    if(!row&&Dynamic_Contains_WP(limited,type))enabled=false;else enabled=!Player_Contains_Member(player,type);
    void* button=Update_Object_Button_WO(self,type,index,static_cast<std::uint8_t>(enabled),last(),2,static_cast<std::uint8_t>(allowed));
    if(!self->Initialized&&button&&!Dynamic_Contains_WP(self->Previous,type)){(*static_cast<void(***)(void*,std::uint32_t,std::uint32_t,float,std::uint32_t)>(button))[36](button,0,0,0.5f,3);changed=true;}
   }
   if(row)second=nextSecond;else first=nextFirst;
  }
  if(changed){Free_Dynamic_Pointers_WP(self->Previous);for(std::int32_t i=0;i<enabledFirst.ActiveCount;++i)Push_Dynamic_Pointer_WP(self->Previous,enabledFirst.Vector[i]);for(std::int32_t i=0;i<enabledSecond.ActiveCount;++i)Push_Dynamic_Pointer_WP(self->Previous,enabledSecond.Vector[i]);}
  self->Initialized=1;
 }else Populate_Component_Buttons_UC(self,0);
 for(int row=0;row<2;++row)for(std::int32_t id=row?second:first;id<=last();id+=2){void* widget=Widget_WP(id);Set_Widget_Flag_WP(widget,16,1);Set_Widget_Flag_WP(widget,15,1);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(~std::uintptr_t{0}),0);}
 Set_Widget_Flag_WP(Widget_WP(0x49),15,1);Set_Widget_Flag_WP(Widget_WP(0x48),15,1);
 // These locals always retain allocation flag zero, so their explicit destruction uses delete.
 if(limited.Vector)game_stl::Game_Delete(limited.Vector,0);if(disabledSecond.Vector)game_stl::Game_Delete(disabledSecond.Vector,0);if(enabledSecond.Vector)game_stl::Game_Delete(enabledSecond.Vector,0);if(disabledFirst.Vector)game_stl::Game_Delete(disabledFirst.Vector,0);if(enabledFirst.Vector)game_stl::Game_Delete(enabledFirst.Vector,0);
}
REIMPL_REPLACE(0x1403145c0,leaf::Refresh_Production_Buttons_WP);
}

#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
namespace {
// Original name unknown: render definition, with fields named for their micro-chunk IDs.
struct Render_Definition_WP {
 std::uint8_t Pad0[0x10];
 std::uint8_t Name[0x400];
 std::uint8_t Parameter20[0x4];
 std::uint8_t Loaded[0x1];
 std::uint8_t Pad415[0x3];
 std::uint8_t Parameter4[0x4];
 std::uint8_t Curve25[0x48];
 std::uint8_t Curve27[0x48];
 std::uint8_t Curve26[0x4c];
 std::uint8_t ByteCurve0[0x50];
 std::uint8_t ByteCurve1[0x50];
 std::uint8_t ByteCurve2[0x50];
 std::uint8_t ByteCurve3[0x50];
 std::uint8_t FloatCurve0[0xb0];
 std::uint8_t FloatCurve1[0xb0];
 std::uint8_t FloatCurve2[0xb0];
 float Color[4];
 std::uint8_t Parameter45[0x1];
 std::uint8_t Pad859[0x3];
 std::uint8_t Parameter18[0x4];
 std::uint8_t Parameter19[0x4];
 std::uint8_t Parameter23[0x4];
 std::uint8_t Parameter35[0x1];
 std::uint8_t Parameter72[0x1];
 std::uint8_t Pad86a[0x2];
 std::int32_t Primitive;
 std::int32_t VertexCount;
 std::uint8_t Pad874[0x4];
 std::uint8_t Parameter15[0x4];
 std::uint8_t Parameter43[0x1];
 std::uint8_t Parameter46[0x1];
 std::uint8_t Parameter59[0x1];
 std::uint8_t Parameter61[0x1];
 std::uint8_t Parameter62[0x4];
 std::uint8_t Parameter63[0x4];
 std::uint8_t Parameter64[0x4];
 std::uint8_t Parameter71[0x4];
 std::uint8_t Parameter65[0x1];
 std::uint8_t Pad891[0x3];
 std::uint8_t Parameter66[0x4];
 std::uint8_t Parameter47[0x4];
 std::uint8_t Parameter48[0x4];
 std::uint8_t Parameter7[0x1];
 std::uint8_t Pad8a1[0x3];
 std::uint8_t Parameter36[0x4];
 std::uint8_t Parameter51[0x4];
 std::uint8_t Parameter50[0x4];
 std::uint8_t Parameter52[0x4];
 std::uint8_t Parameter60[0x4];
 std::uint8_t Parameter37[0x4];
 std::uint8_t Parameter38[0x4];
 std::uint8_t Parameter42[0x4];
 std::uint8_t Parameter39[0x4];
 std::uint8_t Pad8c8[0x8];
 std::uint8_t Texture[0x408];
 std::uint8_t SecondaryTexture[0x400];
 std::uint8_t Parameter16[0x4];
 std::uint8_t Parameter67[0x1];
 std::uint8_t Pad10dd[0x3];
 std::uint8_t Parameter40[0x4];
 std::uint8_t Pad10e4[0x4];
 std::uint8_t Parameter10[0xc];
 std::uint8_t Parameter53[0x1];
 std::uint8_t Pad10f5[0x3];
 std::uint8_t Parameter12[0x4];
 std::uint8_t Parameter9[0x4];
 std::uint8_t Parameter11[0x4];
 std::uint8_t Parameter49[0x1];
 std::uint8_t Parameter68[0x1];
 std::uint8_t Parameter8[0x1];
 std::uint8_t Pad1107[0x251];
 std::uint8_t Parameter70[0x1];
};
static_assert(offsetof(Render_Definition_WP,Name)==0x10);
static_assert(offsetof(Render_Definition_WP,Parameter20)==0x410);
static_assert(offsetof(Render_Definition_WP,Loaded)==0x414);
static_assert(offsetof(Render_Definition_WP,Parameter4)==0x418);
static_assert(offsetof(Render_Definition_WP,Curve25)==0x41c);
static_assert(offsetof(Render_Definition_WP,Curve27)==0x464);
static_assert(offsetof(Render_Definition_WP,Curve26)==0x4ac);
static_assert(offsetof(Render_Definition_WP,ByteCurve0)==0x4f8);
static_assert(offsetof(Render_Definition_WP,ByteCurve1)==0x548);
static_assert(offsetof(Render_Definition_WP,ByteCurve2)==0x598);
static_assert(offsetof(Render_Definition_WP,ByteCurve3)==0x5e8);
static_assert(offsetof(Render_Definition_WP,FloatCurve0)==0x638);
static_assert(offsetof(Render_Definition_WP,FloatCurve1)==0x6e8);
static_assert(offsetof(Render_Definition_WP,FloatCurve2)==0x798);
static_assert(offsetof(Render_Definition_WP,Color)==0x848);
static_assert(offsetof(Render_Definition_WP,Parameter45)==0x858);
static_assert(offsetof(Render_Definition_WP,Parameter18)==0x85c);
static_assert(offsetof(Render_Definition_WP,Parameter19)==0x860);
static_assert(offsetof(Render_Definition_WP,Parameter23)==0x864);
static_assert(offsetof(Render_Definition_WP,Parameter35)==0x868);
static_assert(offsetof(Render_Definition_WP,Parameter72)==0x869);
static_assert(offsetof(Render_Definition_WP,Primitive)==0x86c);
static_assert(offsetof(Render_Definition_WP,VertexCount)==0x870);
static_assert(offsetof(Render_Definition_WP,Parameter15)==0x878);
static_assert(offsetof(Render_Definition_WP,Parameter43)==0x87c);
static_assert(offsetof(Render_Definition_WP,Parameter46)==0x87d);
static_assert(offsetof(Render_Definition_WP,Parameter59)==0x87e);
static_assert(offsetof(Render_Definition_WP,Parameter61)==0x87f);
static_assert(offsetof(Render_Definition_WP,Parameter62)==0x880);
static_assert(offsetof(Render_Definition_WP,Parameter63)==0x884);
static_assert(offsetof(Render_Definition_WP,Parameter64)==0x888);
static_assert(offsetof(Render_Definition_WP,Parameter71)==0x88c);
static_assert(offsetof(Render_Definition_WP,Parameter65)==0x890);
static_assert(offsetof(Render_Definition_WP,Parameter66)==0x894);
static_assert(offsetof(Render_Definition_WP,Parameter47)==0x898);
static_assert(offsetof(Render_Definition_WP,Parameter48)==0x89c);
static_assert(offsetof(Render_Definition_WP,Parameter7)==0x8a0);
static_assert(offsetof(Render_Definition_WP,Parameter36)==0x8a4);
static_assert(offsetof(Render_Definition_WP,Parameter51)==0x8a8);
static_assert(offsetof(Render_Definition_WP,Parameter50)==0x8ac);
static_assert(offsetof(Render_Definition_WP,Parameter52)==0x8b0);
static_assert(offsetof(Render_Definition_WP,Parameter60)==0x8b4);
static_assert(offsetof(Render_Definition_WP,Parameter37)==0x8b8);
static_assert(offsetof(Render_Definition_WP,Parameter38)==0x8bc);
static_assert(offsetof(Render_Definition_WP,Parameter42)==0x8c0);
static_assert(offsetof(Render_Definition_WP,Parameter39)==0x8c4);
static_assert(offsetof(Render_Definition_WP,Texture)==0x8d0);
static_assert(offsetof(Render_Definition_WP,SecondaryTexture)==0xcd8);
static_assert(offsetof(Render_Definition_WP,Parameter16)==0x10d8);
static_assert(offsetof(Render_Definition_WP,Parameter67)==0x10dc);
static_assert(offsetof(Render_Definition_WP,Parameter40)==0x10e0);
static_assert(offsetof(Render_Definition_WP,Parameter10)==0x10e8);
static_assert(offsetof(Render_Definition_WP,Parameter53)==0x10f4);
static_assert(offsetof(Render_Definition_WP,Parameter12)==0x10f8);
static_assert(offsetof(Render_Definition_WP,Parameter9)==0x10fc);
static_assert(offsetof(Render_Definition_WP,Parameter11)==0x1100);
static_assert(offsetof(Render_Definition_WP,Parameter49)==0x1104);
static_assert(offsetof(Render_Definition_WP,Parameter68)==0x1105);
static_assert(offsetof(Render_Definition_WP,Parameter8)==0x1106);
static_assert(offsetof(Render_Definition_WP,Parameter70)==0x1358);
struct Render_Instance_WP {std::uint8_t Pad[0x118];Render_Definition_WP* Definition;std::uint8_t Pad120[0x138];std::uint32_t Parameter55;std::uint32_t Parameter57;std::uint8_t Pad260[0x68];std::uint32_t Primitive;};
static_assert(offsetof(Render_Instance_WP,Definition)==0x118);
static_assert(offsetof(Render_Instance_WP,Parameter55)==0x258);
static_assert(offsetof(Render_Instance_WP,Parameter57)==0x25c);
static_assert(offsetof(Render_Instance_WP,Primitive)==0x2c8);
}
namespace leaf {
bool Load_Render_Definition_WP(void* object,void* input){
 auto* self=static_cast<Render_Instance_WP*>(object);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t success=1;bool data=false;
 // Image tables 140160280/2a4 and 1401602ec decoded; all unmatched IDs only close their chunk.
 while(reader->Open_Chunk()) {const auto chunkId=reader->Cur_Chunk_Id();switch(chunkId){
 case 0:while(reader->Open_Micro_Chunk()) {switch(reader->Cur_Micro_Chunk_Id()){
 case 0x19:success&=Owned_Read_Legacy_Particle_Bounds(self->Definition->Curve25,reader);break;
 case 0x1a:success&=Owned_Read_Legacy_Particle_Bounds(self->Definition->Curve26,reader);break;
 case 0x1b:success&=Owned_Read_Legacy_Particle_Bounds(self->Definition->Curve27,reader);break;
 }success&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());}break;
 case 1:
 success&=static_cast<std::uint8_t>(Load_Byte_Curve_WB(self->Definition->ByteCurve0,reader));
 success&=static_cast<std::uint8_t>(Load_Byte_Curve_WB(self->Definition->ByteCurve1,reader));
 success&=static_cast<std::uint8_t>(Load_Byte_Curve_WB(self->Definition->ByteCurve2,reader));
 success&=static_cast<std::uint8_t>(Load_Byte_Curve_WB(self->Definition->ByteCurve3,reader));
 success&=static_cast<std::uint8_t>(Load_Float_Curve_WC(self->Definition->FloatCurve0,reader));
 success&=static_cast<std::uint8_t>(Load_Float_Curve_WC(self->Definition->FloatCurve1,reader));
 success&=static_cast<std::uint8_t>(Load_Float_Curve_WC(self->Definition->FloatCurve2,reader));
 break;
 case 2:data=true;while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){
 case 0x4:reader->Read(&self->Definition->Parameter4,4,nullptr);break;
 case 0x5:reader->Read(&self->Definition->Primitive,4,nullptr);break;
 case 0x7:reader->Read(&self->Definition->Parameter7,1,nullptr);break;
 case 0x8:reader->Read(&self->Definition->Parameter8,1,nullptr);break;
 case 0x9:reader->Read(&self->Definition->Parameter9,4,nullptr);break;
 case 0xa:reader->Read(&self->Definition->Parameter10,12,nullptr);break;
 case 0xb:reader->Read(&self->Definition->Parameter11,4,nullptr);break;
 case 0xc:reader->Read(&self->Definition->Parameter12,4,nullptr);break;
 case 0xf:reader->Read(&self->Definition->Parameter15,4,nullptr);break;
 case 0x10:reader->Read(&self->Definition->Parameter16,4,nullptr);break;
 case 0x12:reader->Read(&self->Definition->Parameter18,4,nullptr);break;
 case 0x13:reader->Read(&self->Definition->Parameter19,4,nullptr);break;
 case 0x14:reader->Read(&self->Definition->Parameter20,4,nullptr);break;
 case 0x15:reader->Read(&self->Definition->Loaded,1,nullptr);break;
 case 0x17:reader->Read(&self->Definition->Parameter23,4,nullptr);break;
 case 0x23:reader->Read(&self->Definition->Parameter35,1,nullptr);break;
 case 0x24:reader->Read(&self->Definition->Parameter36,4,nullptr);break;
 case 0x25:reader->Read(&self->Definition->Parameter37,4,nullptr);break;
 case 0x26:reader->Read(&self->Definition->Parameter38,4,nullptr);break;
 case 0x27:reader->Read(&self->Definition->Parameter39,4,nullptr);break;
 case 0x28:reader->Read(&self->Definition->Parameter40,4,nullptr);break;
 case 0x2a:reader->Read(&self->Definition->Parameter42,4,nullptr);break;
 case 0x2b:reader->Read(&self->Definition->Parameter43,1,nullptr);break;
 case 0x2c:reader->Read(&self->Definition->Color,16,nullptr);break;
 case 0x2d:reader->Read(&self->Definition->Parameter45,1,nullptr);break;
 case 0x2e:reader->Read(&self->Definition->Parameter46,1,nullptr);break;
 case 0x2f:reader->Read(&self->Definition->Parameter47,4,nullptr);break;
 case 0x30:reader->Read(&self->Definition->Parameter48,4,nullptr);break;
 case 0x31:reader->Read(&self->Definition->Parameter49,1,nullptr);break;
 case 0x32:reader->Read(&self->Definition->Parameter50,4,nullptr);break;
 case 0x33:reader->Read(&self->Definition->Parameter51,4,nullptr);break;
 case 0x34:reader->Read(&self->Definition->Parameter52,4,nullptr);break;
 case 0x35:reader->Read(&self->Definition->Parameter53,1,nullptr);break;
 case 0x3b:reader->Read(&self->Definition->Parameter59,1,nullptr);break;
 case 0x3c:reader->Read(&self->Definition->Parameter60,4,nullptr);break;
 case 0x3d:reader->Read(&self->Definition->Parameter61,1,nullptr);break;
 case 0x3e:reader->Read(&self->Definition->Parameter62,4,nullptr);break;
 case 0x3f:reader->Read(&self->Definition->Parameter63,4,nullptr);break;
 case 0x40:reader->Read(&self->Definition->Parameter64,4,nullptr);break;
 case 0x41:reader->Read(&self->Definition->Parameter65,1,nullptr);break;
 case 0x42:reader->Read(&self->Definition->Parameter66,4,nullptr);break;
 case 0x43:reader->Read(&self->Definition->Parameter67,1,nullptr);break;
 case 0x44:reader->Read(&self->Definition->Parameter68,1,nullptr);break;
 case 0x46:reader->Read(&self->Definition->Parameter70,1,nullptr);break;
 case 0x47:reader->Read(&self->Definition->Parameter71,4,nullptr);break;
 case 0x48:reader->Read(&self->Definition->Parameter72,1,nullptr);break;
 case 6:reader->Skip(4);break;
 case 0x11:{reader->Read(&self->Definition->Color[0],4,nullptr);const float value=self->Definition->Color[0];self->Definition->Color[1]=value;self->Definition->Color[2]=value;break;}
 }success&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());}break;
 case 3:case 0x16:case 0x45:{const auto id=chunkId;game_stl::String text;game_stl::Construct_Empty(&text);
 try {
 success&=static_cast<std::uint8_t>(reader->Read_Engine_String(&text,nullptr));
 if(id==0x16){std::uint32_t i=0;while(i<text.Size){self->Definition->Name[i]=static_cast<std::uint8_t>(text.c_str()[i]);++i;}self->Definition->Name[i]=0;}
 else Lowercase_Base_Name_CK(reinterpret_cast<char*>(id==3?self->Definition->Texture:self->Definition->SecondaryTexture),text.c_str());
 } catch(...) {game_stl::Tidy(&text);throw;}
 game_stl::Tidy(&text);break;}
 case 0x29:success&=Owned_Load_Particle_Bounds(self->Definition->Curve25,reader);success&=Owned_Load_Particle_Bounds(self->Definition->Curve26,reader);success&=Owned_Load_Particle_Bounds(self->Definition->Curve27,reader);break;
 case 0x36:data=true;while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){case 0x37:reader->Read(&self->Parameter55,4,nullptr);break;case 0x39:reader->Read(&self->Parameter57,4,nullptr);break;}success&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());}break;
 }success&=static_cast<std::uint8_t>(reader->Close_Chunk());}
 if(self->Definition->Primitive==0){self->Definition->VertexCount=3;self->Primitive=0;}else if(self->Definition->Primitive==1){self->Definition->VertexCount=4;self->Primitive=4;}self->Definition->Loaded[0]=1;return success!=0&&data;
}
REIMPL_REPLACE(0x14015f900,leaf::Load_Render_Definition_WP);
}

#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace {
struct Timed_Text_Source_WP {std::uint8_t Pad[0xa0];void* Overlay;};
static_assert(offsetof(Timed_Text_Source_WP,Overlay)==0xa0);
}
namespace leaf {
void Update_Timed_Tactical_Text_WP(std::uint32_t frame,std::int32_t lower){
 game_stl::String key;game_stl::Construct_Empty(&key);
 const bool found=Find_Timed_Name_TT(*engine::video::Field<void*,0x140b306d0>(),static_cast<std::int32_t>(frame),lower,&key);
 auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),key.c_str()));
 game_stl::WString text{};text.Size=localized->Size;
 if(text.Size<8){std::memcpy(text.Buffer,localized->c_str(),16);text.Capacity=7;}
 else{const auto requested=text.Size|7;const auto capacity=requested>0x7ffffffffffffffe?0x7ffffffffffffffe:requested;text.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&text,capacity+1));std::memcpy(text.Pointer,localized->c_str(),text.Size*2+2);text.Capacity=capacity;}
 bool show=false;
 if(found){game_stl::String marker;game_stl::Construct_Empty(&marker);std::memcpy(marker.Buffer,"[TBL]",5);marker.Buffer[5]=0;marker.Size=5;game_stl::WString wide;
 Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&marker));show=text.Size!=wide.Size||(text.Size&&std::memcmp(text.c_str(),wide.c_str(),text.Size*2)!=0);game_stl::Tidy(&wide);game_stl::Tidy(&marker);}
 if(show){Clear_Global_Render_Objects_RH();
 *engine::video::Field<void*,0x140b306b0>()=Find_Or_Load_Font_VS(engine::text::Font_Manager(),engine::config::Game_Constants_Field<void,0x448>(),*engine::config::Game_Constants_Field<std::int32_t,0x468>(),0,0,0,1.0f);
 *reimpl::at<std::uint32_t>(0x140a28c98)=frame;auto duration=reimpl::original<std::uint32_t(*)(void*,void*)>(0x1405db880)(*engine::video::Field<void*,0x140b306d0>(),&key);if(!duration)duration=120;*reimpl::at<std::uint32_t>(0x140a28c9c)=duration;
 DynamicVectorClass<game_stl::WString> lines{};reimpl::use_original_vtable(&lines,0x1407ff8e0);Wrap_Text_Lines_UT(&text,(0x1.333334p-1f),*engine::video::Field<void*,0x140b306b0>(),0,&lines,0);
 const auto count=lines.ActiveCount;
 for(std::int32_t i=0;i<count;++i){void* storage=game_stl::Game_New(200);if(!storage)continue;float color[4];auto* rgba=engine::graphics::Color_Constructor<float*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
 void* drawFont=*engine::video::Field<void*,0x140b306b0>();void* object=Construct_Positioned_Draw_Text_TZ(storage,&lines.Vector[i],0,0,rgba,drawFont,0,0);if(!object)continue;
 const float width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&lines.Vector[i]),*engine::video::Field<void*,0x140b306b0>(),0);
 const float height=Field_Over_Probe_Ratio(*engine::video::Field<void*,0x140b306b0>(),0,0);const float baseline=0.95f-static_cast<float>(count-1)*height;
 // Signature from call site 14044f802: RCX and XMM1/2/3; stack color/font/byte flags retained from the constructor call.
 (*static_cast<void(***)(void*,float,float,float,float*,void*,std::uint8_t,std::uint8_t)>(object))[2](object,0.5f-width*0.5f,static_cast<float>(i)*height+baseline,baseline,rgba,drawFont,0,0);
 auto* source=*engine::video::Field<Timed_Text_Source_WP*,0x140b306d0>();if(source->Overlay)reimpl::original<void(*)(void*,void*)>(0x1405d9050)(source->Overlay,object);else reimpl::original<void(*)(void*,void*)>(0x14025c220)(engine::ui::Movie_UI_Scene<void*>(),object);
 auto& objects=*(&engine::ui::Timed_Text_Vector());if(objects.ActiveCount>=objects.VectorMax){const auto cap=objects.VectorMax;Resize_Pointer_Vector_BV(&objects,static_cast<std::uint32_t>(cap)+(cap/10<10?10:cap/10),0,1);}objects.Vector[objects.ActiveCount++]=object;*engine::video::Field<std::uint8_t,0x140b30699>()=1;
 }
 reimpl::use_original_vtable(&lines,0x1407ff8e0);if(lines.Vector){if(lines.IsAllocated){auto* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,lines.Vector);}else Delete_WStrings_KO(lines.Vector,3);}
 }else if(*engine::video::Field<std::uint8_t,0x140b30699>()&&*reimpl::at<std::uint32_t>(0x140a28c98)+*reimpl::at<std::uint32_t>(0x140a28c9c)<=frame)Clear_Global_Render_Objects_RH();
 game_stl::Tidy(&text);game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x14044f420,leaf::Update_Timed_Tactical_Text_WP);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct Random_Plot_Generator_WP {std::uint32_t Sequence;std::uint8_t Pad4[0x34];DynamicVectorClass<void*> Owned;DynamicVectorClass<void*> Enemies;DynamicVectorClass<void*> OwnedPlanets;DynamicVectorClass<void*> EnemyPlanets;std::uint8_t Pad98[8];game_stl::String Script;};
static_assert(offsetof(Random_Plot_Generator_WP,Sequence)==0);
static_assert(offsetof(Random_Plot_Generator_WP,Owned)==0x38);
static_assert(offsetof(Random_Plot_Generator_WP,Enemies)==0x50);
static_assert(offsetof(Random_Plot_Generator_WP,OwnedPlanets)==0x68);
static_assert(offsetof(Random_Plot_Generator_WP,EnemyPlanets)==0x80);
static_assert(offsetof(Random_Plot_Generator_WP,Script)==0xa0);
struct Plot_Type_WP {std::uint8_t Pad[0x13];std::uint8_t Planet;};
struct Plot_Parent_WP {std::uint8_t Pad[0x2c9];std::uint8_t Eligible;};
struct Plot_Object_WP {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x5c];Plot_Parent_WP* Parent;std::uint8_t Padc0[0x1d8];Plot_Type_WP* Type;std::uint8_t Pad2a0[0x95];std::int8_t PlanetIndex;};
static_assert(offsetof(Plot_Type_WP,Planet)==0x13);static_assert(offsetof(Plot_Parent_WP,Eligible)==0x2c9);
static_assert(offsetof(Plot_Object_WP,Owner)==0x58);static_assert(offsetof(Plot_Object_WP,Parent)==0xb8);static_assert(offsetof(Plot_Object_WP,Type)==0x298);static_assert(offsetof(Plot_Object_WP,PlanetIndex)==0x335);
struct Generated_Event_WP {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x1f0];void* Plot;std::uint8_t Pad230[0x48];game_stl::String Tag;std::uint8_t Pad298[0xc0];std::uint32_t Index;};
static_assert(offsetof(Generated_Event_WP,Name)==0x18);static_assert(offsetof(Generated_Event_WP,Plot)==0x228);static_assert(offsetof(Generated_Event_WP,Tag)==0x278);static_assert(offsetof(Generated_Event_WP,Index)==0x358);
struct Generated_Plot_WP {std::uint8_t Pad[0x18];std::uint8_t Events[0x620];void* Player;};
struct Story_Mode_WP {std::uint8_t Pad[0x18];void* Objects;std::uint8_t Pad20[0xe0];std::uint8_t Plots[0x40];};
struct Plot_Map_Node_WP {std::uint8_t Pad[0x18];void* Value;};
static_assert(offsetof(Generated_Plot_WP,Events)==0x18);static_assert(offsetof(Generated_Plot_WP,Player)==0x638);static_assert(offsetof(Story_Mode_WP,Objects)==0x18);static_assert(offsetof(Story_Mode_WP,Plots)==0x100);static_assert(offsetof(Plot_Map_Node_WP,Value)==0x18);
void Append_Plot_Object_WP(DynamicVectorClass<void*>& list,void* object){if(list.ActiveCount>=list.VectorMax){const auto cap=list.VectorMax;leaf::Resize_Pointer_Vector_BV(&list,static_cast<std::uint32_t>(cap)+(cap/10<10?10:cap/10),0,1);}list.Vector[list.ActiveCount++]=object;}
void Insert_Plot_Value_WP(void* map,std::uint32_t key,void* value){struct Result{Plot_Map_Node_WP* Node;std::uint64_t Other;};Result result;auto* out=static_cast<Result*>(leaf::Insert_Unsigned_Zero_QP(map,&result,&key));out->Node->Value=value;}
}
namespace leaf {
void Generate_Random_Story_Plot_WP(void* object){
 auto* self=static_cast<Random_Plot_Generator_WP*>(object);if(!*engine::modes::Manager_Field<Story_Mode_WP*,0x38>())return;
 self->Owned.ActiveCount=0;self->Enemies.ActiveCount=0;self->OwnedPlanets.ActiveCount=0;self->EnemyPlanets.ActiveCount=0;self->Script.Size=0;const_cast<char*>(self->Script.c_str())[0]=0;
 float origin[3]{};auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX((*engine::modes::Manager_Field<Story_Mode_WP*,0x38>())->Objects,2,-1,-1,origin,0,0x7fffffff,-1));
 const auto playerId=leaf_c::Current_Pointer_Field_4C(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
 for(std::int32_t i=0;i<objects->ActiveCount;++i){auto* candidate=static_cast<Plot_Object_WP*>(objects->Vector[i]);if(candidate->Owner==playerId){if(candidate->PlanetIndex!=-1)Append_Plot_Object_WP(self->Owned,candidate);else if(candidate->Type->Planet)Append_Plot_Object_WP(self->OwnedPlanets,candidate);}else if(candidate->PlanetIndex==-1){if(candidate->Type->Planet)Append_Plot_Object_WP(self->EnemyPlanets,candidate);}else if(candidate->Parent&&candidate->Parent->Eligible)Append_Plot_Object_WP(self->Enemies,candidate);}
 char plotName[32];const auto sequence=self->Sequence++;Format_Narrow_Unbounded_Flagged_IY(plotName,"Random_Plot_%d",sequence);
 auto* storage=game_stl::Game_New(0x668);auto* plot=storage?static_cast<Generated_Plot_WP*>(Construct_Story_Subplot_WJ(storage,plotName,0)):nullptr;
 const auto plotKey=crc32_bytes_Entry(plotName,static_cast<std::uint32_t>(std::strlen(plotName)),0);Generated_Event_WP* first=nullptr;
 const auto count=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),1,*engine::config::Game_Constants_Field<std::int32_t,0x618>());std::uint32_t eventIndex=0;
 if(count>0){for(std::int32_t i=0;i<count;++i){char triggerName[32];Format_Narrow_Unbounded_Flagged_IY(triggerName,"RANDOM_TRIGGER_%d",i);game_stl::String name;game_stl::Construct_Empty(&name);Assign_String_TA(&name,triggerName,std::strlen(triggerName));
 auto* event=static_cast<Generated_Event_WP*>(Build_Random_Story_Event_VM(self,&name,i));if(i==0)first=event;event->Index=eventIndex++;Add_Random_Trigger_Prerequisite_UX(self,event,i);Set_Story_Dialog_TK(self,event,i,plotName);event->Plot=plot;
 Insert_Plot_Value_WP(plot->Events,crc32_bytes_Entry(triggerName,static_cast<std::uint32_t>(std::strlen(triggerName)),0),event);
 auto* extra=static_cast<Generated_Event_WP*>(Create_Remove_Story_Goal_Event_VG(self,event,i));if(extra){extra->Index=eventIndex++;extra->Plot=plot;Insert_Plot_Value_WP(plot->Events,crc32_bytes_Entry(extra->Name.c_str(),static_cast<std::uint32_t>(std::strlen(extra->Name.c_str())),0),extra);}
 if(self->Script.Size==self->Script.Capacity)Grow_String_Append_SW(&self->Script,1,0,"\012",1);else{char* target=const_cast<char*>(self->Script.c_str());target[self->Script.Size++]=10;target[self->Script.Size]=0;}game_stl::Tidy(&name);
 }
 auto* reward=static_cast<Generated_Event_WP*>(Create_Random_Story_Reward_VN(self,count,0));if(reward){reward->Plot=plot;reward->Index=eventIndex;Set_Story_Dialog_TK(self,reward,count,plotName);Insert_Plot_Value_WP(plot->Events,crc32_bytes_Entry(reward->Name.c_str(),static_cast<std::uint32_t>(std::strlen(reward->Name.c_str())),0),reward);}}
 plot->Player=leaf_c::Current_Pointer(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));Rebuild_Event_Buckets_TB(plot);Insert_Plot_Value_WP((*engine::modes::Manager_Field<Story_Mode_WP*,0x38>())->Plots,plotKey,plot);Debug_Printf("%s\012",self->Script.c_str());
 if(Load_Story_Dialog_UA(plotName,const_cast<char*>(self->Script.c_str())))Dispatch_Story_Payload_TL(plotName,0,nullptr,&first->Tag,1,nullptr);
}
REIMPL_REPLACE(0x1404bfdc0,leaf::Generate_Random_Story_Plot_WP);
}

#include "game/foundation/hash_map_layout.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
namespace {
struct Formation_Object_WP {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[0x24];float Position[3];};
static_assert(offsetof(Formation_Object_WP,Id)==0x50);static_assert(offsetof(Formation_Object_WP,Position)==0x78);
struct Formation_Context_WP {std::uint8_t Pad[0x44];std::uint32_t Parameter44;std::uint32_t Parameter48;std::uint32_t Mask;std::uint8_t Pad50[4];std::uint32_t Parameter54;std::uint8_t Pad58[4];std::uint8_t Turn;std::uint8_t Pad5d[3];std::uint8_t Flag;};
static_assert(offsetof(Formation_Context_WP,Parameter44)==0x44);static_assert(offsetof(Formation_Context_WP,Parameter48)==0x48);static_assert(offsetof(Formation_Context_WP,Mask)==0x4c);static_assert(offsetof(Formation_Context_WP,Parameter54)==0x54);static_assert(offsetof(Formation_Context_WP,Turn)==0x5c);static_assert(offsetof(Formation_Context_WP,Flag)==0x60);
struct Formation_Order_WP {float Position[3];std::uint32_t Zero;std::uint64_t Zero10;std::uint64_t Sentinel18;std::uint32_t Sentinel20;std::uint32_t One;std::uint64_t Zero28;std::uint64_t Zero30;std::uint64_t Zero38;std::uint32_t Zero40;std::uint32_t Parameter44;std::uint32_t Parameter48;std::uint32_t Mask;std::uint32_t Zero50;std::uint32_t Parameter54;std::uint32_t Zero58;std::uint8_t Turn;std::uint8_t Zero5d[3];std::uint8_t Flag;std::uint8_t Zero61[2];std::uint8_t Enabled;};
static_assert(offsetof(Formation_Order_WP,Position)==0);static_assert(offsetof(Formation_Order_WP,Zero)==0xc);static_assert(offsetof(Formation_Order_WP,Zero10)==0x10);static_assert(offsetof(Formation_Order_WP,Sentinel18)==0x18);static_assert(offsetof(Formation_Order_WP,Sentinel20)==0x20);static_assert(offsetof(Formation_Order_WP,One)==0x24);static_assert(offsetof(Formation_Order_WP,Zero28)==0x28);static_assert(offsetof(Formation_Order_WP,Zero30)==0x30);static_assert(offsetof(Formation_Order_WP,Zero38)==0x38);static_assert(offsetof(Formation_Order_WP,Zero40)==0x40);static_assert(offsetof(Formation_Order_WP,Parameter44)==0x44);static_assert(offsetof(Formation_Order_WP,Parameter48)==0x48);static_assert(offsetof(Formation_Order_WP,Mask)==0x4c);static_assert(offsetof(Formation_Order_WP,Zero50)==0x50);static_assert(offsetof(Formation_Order_WP,Parameter54)==0x54);static_assert(offsetof(Formation_Order_WP,Zero58)==0x58);static_assert(offsetof(Formation_Order_WP,Turn)==0x5c);static_assert(offsetof(Formation_Order_WP,Zero5d)==0x5d);static_assert(offsetof(Formation_Order_WP,Flag)==0x60);static_assert(offsetof(Formation_Order_WP,Zero61)==0x61);static_assert(offsetof(Formation_Order_WP,Enabled)==0x63);
struct Formation_Record_WP {std::uint32_t Id;float Position[3];};static_assert(sizeof(Formation_Record_WP)==16);static_assert(offsetof(Formation_Record_WP,Id)==0);static_assert(offsetof(Formation_Record_WP,Position)==4);
Formation_Object_WP* Formation_Object_At_WP(void* value){return static_cast<Formation_Object_WP*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(value),0));}
}
namespace leaf {
float* Position_Formation_Orders_WP(void* self,float* output,void* input,void* settings){
 auto* objects=static_cast<game_stl::Vector<void*>*>(input);auto* context=static_cast<Formation_Context_WP*>(settings);void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // GameModeClass slot 71: 14017d070, LandModeClass 1403b8080 and SpaceModeClass 1403b8070 take only this; result ignored.
 (*static_cast<std::uintptr_t(***)(void*)>(mode))[71](mode);
 float sumX=0,sumY=0,sumZ=0;
 for(std::uint32_t i=0;i<objects->size();++i){auto* object=Formation_Object_At_WP(objects->First[i]);sumX+=object->Position[0];sumY+=object->Position[1];sumZ+=object->Position[2];}
 const float reciprocal=1.0f/static_cast<float>(objects->size());const float centerX=sumX*reciprocal,centerY=sumY*reciprocal,centerZ=sumZ*reciprocal;
 engine::modes::Formation_Sort_State().Origin[0]=centerX;engine::modes::Formation_Sort_State().Origin[1]=centerY;engine::modes::Formation_Sort_State().Origin[2]=centerZ;
 Sort_Pointers_By_Callback_VP(objects->First,objects->Last,static_cast<std::int64_t>(objects->size()),engine::modes::Compare_Formation_Span_Distance);
 float anchor[3]{};game_stl::Vector<std::uint32_t> ids{};
 for(std::uint32_t i=0;i<objects->size();++i){void* entry=objects->First[i];if(!entry)continue;auto* object=Formation_Object_At_WP(entry);if(!object)continue;const auto id=object->Id;if(ids.Last==ids.End)Insert_Dword_Reallocate_TA(&ids,ids.Last,&id);else *ids.Last++=id;}
 foundation::HashMapLayout<std::uint32_t,float[3]> exclusions;exclusions.Construct();
 for(std::uint32_t i=0;i<objects->size();++i){void* entry=objects->First[i];auto* object=Formation_Object_At_WP(entry);float dx=object->Position[0]-centerX,dy=object->Position[1]-centerY;
 if(Root_WP(dy*dy+dx*dx)==0){float target[3];auto* point=Clamp_Position_To_Mode_PT(context,target,object);dx=object->Position[0]-point[0];dy=object->Position[1]-point[1];}
 if(Root_WP(dy*dy+dx*dx)==0)continue;
 const float distance=Root_WP(dy*dy+dx*dx);if(distance>0){const float scale=1.0f/distance;dx*=scale;dy*=scale;}
 float direction[2]{dx,dy};float target[3];Clamp_Position_To_Mode_PT(context,target,object);std::uint32_t mask=0;if(context->Mask){float point[3];auto* position=Clamp_Position_To_Mode_PT(context,point,nullptr);mask=Query_Movement_Mask_TE(self,object,position);}
 float result[3];
 if(i==0){if(objects->size()>1){const float radius=Radius_Plus_Angle_Term_KT_Entry(object);target[0]+=dx*radius;target[1]+=dy*radius;target[2]+=0.0f;}
 engine::pathfinding::Get_Space_Pathfinder();
 float returned[3];auto* point=Find_Ring_Position_PL(engine::pathfinding::Space_Pathfinder_Instance(),returned,object,target,context->Turn,0,mask,reinterpret_cast<std::uint64_t>(&ids),&exclusions);result[0]=point[0];result[1]=point[1];result[2]=point[2];
 const float deltaX=result[0]-target[0],deltaY=result[1]-target[1],deltaZ=result[2]-target[2];float original[3];auto* base=Clamp_Position_To_Mode_PT(context,original,object);anchor[0]=deltaX+base[0];anchor[1]=deltaY+base[1];anchor[2]=deltaZ+base[2];
 }else{float returned[4];auto* point=Find_Line_Position_TV(self,returned,object,anchor,direction,mask,reinterpret_cast<std::uint64_t>(&ids),&exclusions);result[0]=point[0];result[1]=point[1];result[2]=point[2];}
 Formation_Order_WP order{};std::memcpy(order.Position,result,12);order.Sentinel18=0x5d5e0b6b5d5e0b6b;order.Sentinel20=0x5d5e0b6b;order.One=1;order.Parameter44=context->Parameter44;order.Parameter48=context->Parameter48;order.Mask=context->Mask&mask;order.Parameter54=context->Parameter54;order.Turn=context->Turn;order.Flag=context->Flag;order.Enabled=1;Set_Unit_Order_UU(entry,&order,0);
 Formation_Record_WP record{object->Id,{result[0],result[1],result[2]}};std::uint8_t insertion[176];Insert_Four_Dwords_LS(&exclusions,insertion,&record);
 }
 output[2]=anchor[2]-centerZ;output[1]=anchor[1]-centerY;output[0]=anchor[0]-centerX;foundation::Destroy_Trivial_Hash_Map32(&exclusions);if(ids.First)game_stl::Free_Storage(&ids);return output;
}
REIMPL_REPLACE(0x1405d2a60,leaf::Position_Formation_Orders_WP);
}

namespace engine::ai {
bool Galactic_Player_Callback_669f20(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Maximum_Default_Evaluations_WP(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66aa60(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Count_Default_Evaluations_WP(p,in,const_cast<double*>(out)))!=0;}
}
