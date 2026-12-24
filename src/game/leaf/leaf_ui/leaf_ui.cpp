#include "game/application/tactical_controls.hpp"
#include "game/modes/land_search.hpp"
#include "game/ai/task_force.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/component_tables.hpp"
#include "game/ui/editbox.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/cleanup.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_ui.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/core/debug.hpp"
#include <intrin.h>
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_t/leaf_api_lua_t.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <cmath>
#include <cstdlib>

namespace {
// Original names unknown; fields follow the loads/stores in the assigned functions.
struct Condition_UI { std::uint8_t Pad[0x98]; std::uint64_t Key; void* Flags; };
static_assert(offsetof(Condition_UI,Key)==0x98);
static_assert(offsetof(Condition_UI,Flags)==0xa0);
struct Signal_Object_UI { std::uint8_t Pad[0x38]; std::uint8_t Generator; };
static_assert(offsetof(Signal_Object_UI,Generator)==0x38);
struct Attack_State_UI { std::uint8_t Pad[0x10]; std::uintptr_t Data; std::uint8_t Pad18[0x130]; void* Target; std::uint32_t First,Second; };
static_assert(offsetof(Attack_State_UI,Data)==0x10);
static_assert(offsetof(Attack_State_UI,Target)==0x148);
static_assert(offsetof(Attack_State_UI,First)==0x150);
static_assert(offsetof(Attack_State_UI,Second)==0x154);
struct Attack_Object_UI { std::uint8_t Pad[0x38]; std::uint8_t Generator; std::uint8_t Pad39[0xb7]; Attack_State_UI* State; std::uint8_t PadF8[8]; void* Required; };
static_assert(offsetof(Attack_Object_UI,Generator)==0x38);
static_assert(offsetof(Attack_Object_UI,State)==0xf0);
static_assert(offsetof(Attack_Object_UI,Required)==0x100);
struct Attack_Behavior_UI { std::uint8_t Pad[0x18]; std::uint8_t Listener[0x10]; Attack_Object_UI* Object; };
static_assert(offsetof(Attack_Behavior_UI,Listener)==0x18);
static_assert(offsetof(Attack_Behavior_UI,Object)==0x28);
struct Story_Object_UI { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint32_t Kind; std::uint8_t Pad3c[0x324]; float Position[3]; std::uint8_t Pad36c[4]; game_stl::String ObjectName; };
static_assert(offsetof(Story_Object_UI,Name)==0x18);
static_assert(offsetof(Story_Object_UI,Kind)==0x38);
static_assert(offsetof(Story_Object_UI,Position)==0x360);
static_assert(offsetof(Story_Object_UI,ObjectName)==0x370);
struct Story_Planet_UI { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; std::int32_t Count; std::uint32_t Hash; game_stl::Vector<game_stl::String> Planets; };
static_assert(offsetof(Story_Planet_UI,Name)==0x18);
static_assert(offsetof(Story_Planet_UI,Count)==0x360);
static_assert(offsetof(Story_Planet_UI,Hash)==0x364);
static_assert(offsetof(Story_Planet_UI,Planets)==0x368);
struct Samples_UI { std::uint8_t Pad[0x20]; std::uint8_t Spline[0x190]; float* Values; std::uint8_t Pad1b8[0x10]; game_stl::Vector<float> Samples; };
static_assert(offsetof(Samples_UI,Spline)==0x20);
static_assert(offsetof(Samples_UI,Values)==0x1b0);
static_assert(offsetof(Samples_UI,Samples)==0x1c8);
struct Plan_Tuning_UI { std::uint8_t Pad[0xac]; float Base,Extra; std::uint8_t Enabled; };
static_assert(offsetof(Plan_Tuning_UI,Base)==0xac);
static_assert(offsetof(Plan_Tuning_UI,Extra)==0xb0);
static_assert(offsetof(Plan_Tuning_UI,Enabled)==0xb4);
struct Plan_Scale_UI { std::uint8_t Pad[0x30]; float Value; };
static_assert(offsetof(Plan_Scale_UI,Value)==0x30);
struct Plan_Scale_Holder_UI { Plan_Scale_UI* Data; };
static_assert(offsetof(Plan_Scale_Holder_UI,Data)==0);
struct Plan_Owner_UI { std::uint8_t Pad[0x48]; Plan_Scale_Holder_UI* Scale; };
static_assert(offsetof(Plan_Owner_UI,Scale)==0x48);
struct Plan_UI { std::uint8_t Pad[0x20]; Plan_Owner_UI* Owner; std::uint8_t Pad28[8]; float Base,Factor; std::uint8_t Pad38[4]; float Range; std::uint8_t Pad40[0x10]; Plan_Tuning_UI* Tuning; std::uint8_t Pad58[0x154]; std::uint32_t Id; };
static_assert(offsetof(Plan_UI,Owner)==0x20);
static_assert(offsetof(Plan_UI,Base)==0x30);
static_assert(offsetof(Plan_UI,Factor)==0x34);
static_assert(offsetof(Plan_UI,Range)==0x3c);
static_assert(offsetof(Plan_UI,Tuning)==0x50);
static_assert(offsetof(Plan_UI,Id)==0x1ac);
struct Plan_Result_UI { std::uint8_t Pad[8]; std::uint32_t Id; };
static_assert(offsetof(Plan_Result_UI,Id)==8);
}
namespace leaf {
// CRT callback registrations; RIP targets checked against their original strings.
void Register_No_Units_Remaining_UI() { Set_Deferred_Callback_UB(7,const_cast<char*>("No_Units_Remaining")); }
REIMPL_REPLACE(0x14001b1e0,leaf::Register_No_Units_Remaining_UI);
void Register_Space_Conflict_End_UI() { Set_Deferred_Callback_UB(1,const_cast<char*>("Space_Conflict_End")); }
REIMPL_REPLACE(0x14001c600,leaf::Register_Space_Conflict_End_UI);
std::uint32_t Evaluate_Composite_Flag_UI(void* self,void* context,double* output) {
 auto* s=static_cast<Condition_UI*>(self); game_stl::String name{}; game_stl::Construct_Empty(&name);
 const bool found=Find_Typed_Name_UC(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ec4>(),&name);
 if(found) *output=Lookup_Composite_Flag_KZ(s->Flags,&name,s->Key)!=0 ? 1.0 : 0.0;
 game_stl::Tidy(&name); return found ? 1u : 0u;
}
REIMPL_REPLACE(0x14065eb10,leaf::Evaluate_Composite_Flag_UI);
void Set_Attack_Target_UI(void* self,void* target,std::uintptr_t data,std::uint32_t first,std::uint32_t second) {
 auto* b=static_cast<Attack_Behavior_UI*>(self); auto* o=b->Object; auto* s=o->State;
 if(!s || !o->Required) return;
 if(s->Target && !target) {
  void* generator=o ? &o->Generator : nullptr;
  Dispatch_Optional_Signal_UB(statics::Signal_Generator(),generator,0x29,0);
  s->Target=nullptr; s->First=first; s->Second=second; s->Data=data;
  engine::application::Observe_Ion_Pending("write",o,s);
 } else {
  s->Target=target; s->First=first; s->Second=second; s->Data=data;
  engine::application::Observe_Ion_Pending("write",o,s);
  if(target) {
   auto* generator=&static_cast<Signal_Object_UI*>(target)->Generator;
   Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,b->Listener,0x28);
   Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,b->Listener,1);
  }
 }
}
REIMPL_REPLACE(0x1405688f0,leaf::Set_Attack_Target_UI);
void Set_Story_Object_Parameter_UI(void* self,std::int32_t index,void* parameters) {
 if(index!=0) return; auto* s=static_cast<Story_Object_UI*>(self); auto* v=static_cast<game_stl::Vector<game_stl::String>*>(parameters);
 if(s->Kind==0x20) {
  for(int i=0;i<3;++i) s->Position[i]=static_cast<float>(std::atof(v->First[i].c_str()));
  return;
 }
 Resize_String_UA(&s->ObjectName,0,0);
 if(v->First->Size) {
  char buffer[256]; std::strcpy(buffer,v->First->c_str()); Assign_String_TA(&s->ObjectName,buffer,std::strlen(buffer));
  if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),buffer)) Story_Log_Printf_NL("STORY MODE ERROR!  Event %s, invalid object name %s\r\n",s->Name.c_str(),buffer);
 }
}
REIMPL_REPLACE(0x140465b80,leaf::Set_Story_Object_Parameter_UI);
void Recompute_Interpolated_Values_UI(void* self) {
 if((*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
 auto* s=static_cast<Samples_UI*>(self); Resize_Zero_Dwords_UA(&s->Samples,0);
 const auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*)>(0x14022fe40)(s->Spline));
 if(count<=0) return;
 auto append=[&](const float* value) { if(s->Samples.Last==s->Samples.End) Insert_Dword_Reallocate_TA(&s->Samples,s->Samples.Last,reinterpret_cast<const std::uint32_t*>(value)); else *s->Samples.Last++=*value; };
 std::int32_t i=0;
 for(;i<count-1;++i) {
  const float start=s->Values[i], finish=s->Values[i+1];
  const auto steps=static_cast<std::int32_t>(Get_Int_Vector_Item_Or_Zero(s->Spline,i));
  if(steps>0) { const float delta=finish-start; const float inverse=1.0f/static_cast<float>(steps); for(std::int32_t j=0;j<steps;++j) { const float value=(static_cast<float>(j)*inverse)*delta+start; append(&value); } }
 }
 append(&s->Values[i]);
}
REIMPL_REPLACE(0x140156930,leaf::Recompute_Interpolated_Values_UI);
void Set_Story_Planet_Parameters_UI(void* self,std::int32_t index,void* parameters) {
 auto* s=static_cast<Story_Planet_UI*>(self); auto* v=static_cast<game_stl::Vector<game_stl::String>*>(parameters);
 if(index==0) {
  Resize_Strings_UA(&s->Planets,0);
  for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<v->size();++i) {
   if(!v->First[i].Size) continue;
   char buffer[256]; std::strcpy(buffer,v->First[i].c_str()); foundation::Uppercase(buffer);
   game_stl::String text{}; game_stl::Construct_Empty(&text);
   engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{
    Assign_String_TA(&text,buffer,std::strlen(buffer));
    if(s->Planets.Last==s->Planets.End) Insert_String_Copy_Reallocate_TD(&s->Planets,s->Planets.Last,&text);
    else { Copy_String_Construct(s->Planets.Last,&text); ++s->Planets.Last; }
    if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),buffer)) Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid planet name %s\r\n",s->Name.c_str(),buffer);
   });
  }
 } else if(index==1) s->Count=foundation::Parse_Integer(v->First->c_str());
 else if(index==2) s->Hash=leaf_h::Hashed_Name_Value(v->First->c_str());
}
REIMPL_REPLACE(0x140464760,leaf::Set_Story_Planet_Parameters_UI);
void Update_AI_Plan_UI(void* self,void* plan) {
 auto* p=static_cast<Plan_UI*>(plan); static_cast<Plan_Result_UI*>(self)->Id=p->Id;
 Update_AI_Plan_Ranges_CX(plan);
 Copy_Record24_Vector_TY(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryWeights),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues));
 Copy_Record24_Vector_TY(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryWeights),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues));
 auto* t=p->Tuning;
 if(t->Enabled) { float value=p->Base; const float scale=p->Owner->Scale->Data->Value; if(scale>0.0f) value+=scale*p->Factor; const float sum=t->Extra+t->Base; p->Range=sum>value ? sum : value; }
}
REIMPL_REPLACE(0x14072bee0,leaf::Update_AI_Plan_UI);
}

namespace {
// MSVC static initialization guards use the current thread's epoch.
template<class F> void Guard_UI(std::uintptr_t guard,std::uintptr_t destructor,F initialize) {
 const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
 auto** blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
 const auto epoch=*reinterpret_cast<std::int32_t*>(blocks[index]+0xd4);
 if(*reimpl::at<std::int32_t>(guard)>epoch) {
  reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
  if(*reimpl::at<std::int32_t>(guard)==-1) { initialize(); reimpl::call<int>(0x140769ee4,reimpl::at<void>(destructor)); reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard)); }
 }
}
struct Text_Style_UI { std::uint8_t Pad[0x3b0]; std::int32_t Limit; };
static_assert(offsetof(Text_Style_UI,Limit)==0x3b0);
// TextButtonComponentClass: text, style, input flag and cursor evidenced by 14034cad0.
struct Text_Button_UI { std::uint8_t Pad[0x80]; Text_Style_UI* Style; std::uint8_t Pad88[0x580]; game_stl::WString Text; std::uint8_t Pad628[0x19c]; std::uint8_t InputEnabled; std::uint8_t Pad7c5[3]; std::int32_t Cursor; };
static_assert(offsetof(Text_Button_UI,Style)==0x80);
static_assert(offsetof(Text_Button_UI,Text)==0x608);
static_assert(offsetof(Text_Button_UI,InputEnabled)==0x7c4);
static_assert(offsetof(Text_Button_UI,Cursor)==0x7c8);
// ShadowBlobManagerClass database record.
struct Shadow_Blob_UI { std::uint8_t Pad[0x20]; std::uint32_t RenderMode; std::uint8_t Pad24[4]; game_stl::String Shader,Texture,Texture2; };
static_assert(offsetof(Shadow_Blob_UI,RenderMode)==0x20);
static_assert(offsetof(Shadow_Blob_UI,Shader)==0x28);
static_assert(offsetof(Shadow_Blob_UI,Texture)==0x48);
static_assert(offsetof(Shadow_Blob_UI,Texture2)==0x68);
struct Lua_Owner_UI { std::uint8_t Pad[0x58]; void* State; };
static_assert(offsetof(Lua_Owner_UI,State)==0x58);
struct Named_Record_UI { std::uint8_t Pad[0x10]; game_stl::String Name; };
static_assert(offsetof(Named_Record_UI,Name)==0x10);
struct Named_Vector_UI { std::uint8_t Pad[0x20]; Named_Record_UI* Type; void** First; void** Last; };
static_assert(offsetof(Named_Vector_UI,Type)==0x20);
static_assert(offsetof(Named_Vector_UI,First)==0x28);
static_assert(offsetof(Named_Vector_UI,Last)==0x30);
}
namespace leaf {
bool Handle_Text_Button_Key_UI(void* self,std::uint32_t key,std::int32_t state) {
 auto* s=static_cast<Text_Button_UI*>(self); if(!s->InputEnabled) return false;
 const auto length=static_cast<std::int32_t>(s->Text.Size); void* result;
 auto erase=[&] { Erase_One_WChar_At(&s->Text,&result,const_cast<wchar_t*>(s->Text.c_str())+s->Cursor); if(!s->Text.Size) s->Cursor=0; };
 switch(key) {
 case 8: if(length<1) return true; if(s->Cursor) { --s->Cursor; erase(); } break;
 case 13: case 27: return true;
 case 35: if(length<1) return true; s->Cursor=length; Measure_Text_Prefix_SL(s); return true;
 case 36: if(length<1) return true; s->Cursor=0; Measure_Text_Prefix_SL(s); return true;
 case 37: if(length<1 || s->Cursor<1) return true; --s->Cursor; Measure_Text_Prefix_SL(s); return true;
 case 39: if(length<1 || s->Cursor>=length) return true; ++s->Cursor; Measure_Text_Prefix_SL(s); return true;
 case 46: if(length<1) return true; if(s->Cursor!=length) erase(); break;
 default: {
  const auto limit=s->Style ? static_cast<std::uint32_t>(s->Style->Limit) : 0u;
  if(s->Text.Size>=limit) return true;
  if(!reimpl::original<bool(*)(std::uint16_t)>(0x140216630)(static_cast<std::uint16_t>(key)) && key!=32) return true;
  const auto character=static_cast<std::int8_t>(Translate_Key_PN(key,state));
  const auto currentLimit=s->Style ? s->Style->Limit : 0;
  if(static_cast<std::int32_t>(s->Text.Size)<currentLimit) {
   const bool empty=s->Text.Size==0; const bool atEnd=s->Cursor==static_cast<std::int32_t>(s->Text.Size);
   const auto offset=empty || atEnd ? static_cast<std::int64_t>(s->Text.Size) : s->Cursor;
   Insert_Wide_Character_UB(&s->Text,&result,s->Text.c_str()+offset,static_cast<std::uint16_t>(static_cast<std::int32_t>(character)));
   if(empty) s->Cursor=1; else if(atEnd) s->Cursor=static_cast<std::int32_t>(s->Text.Size); else ++s->Cursor;
  }
 }
 }
 TextButtonComponentClass_Notify_Text_Changed_OI(s); Measure_Text_Prefix_SL(s); return true;
}
REIMPL_REPLACE(0x14034cad0,leaf::Handle_Text_Button_Key_UI);
// The sole caller 1404279a0 ignores rax, including the helper tail calls.
void Parse_Shadow_Blob_Entry_UI(void*,const void* key,const void* value,void* record) {
 auto* k=static_cast<const game_stl::String*>(key); auto* v=static_cast<const game_stl::String*>(value); auto* s=static_cast<Shadow_Blob_UI*>(record);
 auto is=[&](const char* text,std::uint64_t length) { return k->Size==length && std::memcmp(k->c_str(),text,static_cast<std::size_t>(length))==0; };
 if(is("TEXTURE_NAME",12)) { if(&s->Texture!=v) Assign_String_TA(&s->Texture,v->c_str(),v->Size); }
 else if(is("RENDER_MODE",11)) { game_stl::String copy; Copy_String_Construct(&copy,v); s->RenderMode=Consume_Render_Mode_CF(&copy); }
 else if(is("SHADER_NAME",11)) { if(&s->Shader!=v) Assign_String_TA(&s->Shader,v->c_str(),v->Size); }
 else if(is("TEXTURE_NAME_2",14)) Assign_String_UA(&s->Texture2,v);
 else Debug_Printf("Warning: ShadowBlobManagerClass::Parse_Database_Entry() - Unprocessed entry '%s' in ShadowBlobManagerClass object.\n",k->c_str());
}
REIMPL_REPLACE(0x1404274f0,leaf::Parse_Shadow_Blob_Entry_UI);
void* Describe_Named_Vector_UI(void* self,void* output) {
 Guard_UI(0x140b31a00,0x1407f3830,[] { game_stl::Construct_Empty(reimpl::at<game_stl::String>(0x140b319e0)); });
 auto* s=static_cast<Named_Vector_UI*>(self); game_stl::String name; Copy_String_Construct(&name,&s->Type->Name);
 Format_String_UA(reimpl::at<void>(0x140b319e0),"%s(%d)",name.c_str(),static_cast<std::int64_t>(s->Last-s->First));
 game_stl::Tidy(&name); return Copy_String_Construct(output,reimpl::at<void>(0x140b319e0));
}
REIMPL_REPLACE(0x1404dda70,leaf::Describe_Named_Vector_UI);
}

namespace {
template<class F> F Slot_UI(void* object,std::size_t slot) { return (*reinterpret_cast<F**>(object))[slot]; }
struct Research_Player_UI { std::uint8_t Pad[0x68]; void* Types; std::uint8_t Pad70[0x14]; std::int32_t Level; };
static_assert(offsetof(Research_Player_UI,Types)==0x68);
static_assert(offsetof(Research_Player_UI,Level)==0x84);
struct Research_Condition_UI { std::uint8_t Pad[0x98]; Research_Player_UI* Player; };
static_assert(offsetof(Research_Condition_UI,Player)==0x98);
struct Research_Type_UI { std::uint8_t Pad[0xc1]; std::uint8_t Special; std::uint8_t PadC2[0x7da]; std::int32_t Level; };
static_assert(offsetof(Research_Type_UI,Special)==0xc1);
static_assert(offsetof(Research_Type_UI,Level)==0x89c);
struct Draw_Text_UI { std::uint8_t Pad[0x70]; game_stl::WString Text; };
static_assert(offsetof(Draw_Text_UI,Text)==0x70);
struct Text_Cache_UI { std::uint8_t Pad[8]; void* Source; std::uint8_t VectorPrefix[8]; Draw_Text_UI** Items; std::int32_t Count,Capacity,Cursor; };
static_assert(offsetof(Text_Cache_UI,Source)==8);
static_assert(offsetof(Text_Cache_UI,VectorPrefix)==0x10);
static_assert(offsetof(Text_Cache_UI,Items)==0x18);
static_assert(offsetof(Text_Cache_UI,Count)==0x20);
static_assert(offsetof(Text_Cache_UI,Capacity)==0x24);
static_assert(offsetof(Text_Cache_UI,Cursor)==0x28);
struct Text_Image_UI { void** Vtable; std::uint8_t Pad08[0x14]; float X,Y,Width,Height,Alpha; std::uint8_t Pad30[0x20]; void* Text; void* Texture; std::int32_t PixelWidth,PixelHeight; std::uint8_t Pad68[0x58]; void* Image; };
static_assert(offsetof(Text_Image_UI,X)==0x1c);
static_assert(offsetof(Text_Image_UI,Y)==0x20);
static_assert(offsetof(Text_Image_UI,Width)==0x24);
static_assert(offsetof(Text_Image_UI,Height)==0x28);
static_assert(offsetof(Text_Image_UI,Alpha)==0x2c);
static_assert(offsetof(Text_Image_UI,Text)==0x50);
static_assert(offsetof(Text_Image_UI,Texture)==0x58);
static_assert(offsetof(Text_Image_UI,PixelWidth)==0x60);
static_assert(offsetof(Text_Image_UI,PixelHeight)==0x64);
static_assert(offsetof(Text_Image_UI,Image)==0xc0);
struct Story_Spawn_UI { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; game_stl::Vector<game_stl::String> Planets,Ships,OtherShips; std::uint32_t Mode; bool First,Second,Third; };
static_assert(offsetof(Story_Spawn_UI,Name)==0x18);
static_assert(offsetof(Story_Spawn_UI,Planets)==0x360);
static_assert(offsetof(Story_Spawn_UI,Ships)==0x378);
static_assert(offsetof(Story_Spawn_UI,OtherShips)==0x390);
static_assert(offsetof(Story_Spawn_UI,Mode)==0x3a8);
static_assert(offsetof(Story_Spawn_UI,First)==0x3ac);
static_assert(offsetof(Story_Spawn_UI,Second)==0x3ad);
static_assert(offsetof(Story_Spawn_UI,Third)==0x3ae);
struct Mode_Node_UI { Mode_Node_UI *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[2]; std::uint32_t Key,Value; };
static_assert(offsetof(Mode_Node_UI,Left)==0);
static_assert(offsetof(Mode_Node_UI,Parent)==8);
static_assert(offsetof(Mode_Node_UI,Right)==0x10);
static_assert(offsetof(Mode_Node_UI,Nil)==0x19);
static_assert(offsetof(Mode_Node_UI,Key)==0x1c);
static_assert(offsetof(Mode_Node_UI,Value)==0x20);
}
namespace leaf {
bool Evaluate_Research_Type_UI(void* self,void* context,double* output) {
 auto* s=static_cast<Research_Condition_UI*>(self); if(!s->Player) return false;
 
 auto* names=(&engine::ai::Perception_Name_Scratch(0x140b3a0b0));
 if(names->size()) { for(auto* text=names->First;text!=names->Last;++text) game_stl::Tidy(text); names->Last=names->First; }
 if(!Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names)) return false;
 *output=0.0;
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<names->size();++i) {
  auto* type=static_cast<Research_Type_UI*>(Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(names->First+i)));
  if(type && List_Contains_Pointer(type,s->Player->Types)) {
   if((!type->Special && type->Level<=s->Player->Level) || (type->Special && statics::Contains_Pointer<0x1b0,0x1b8>(s->Player,type))) { *output=1.0; break; }
  }
 }
 return true;
}
REIMPL_REPLACE(0x140668ab0,leaf::Evaluate_Research_Type_UI);
void Set_Text_And_Image_UI(void* self,const void* text,void* source,std::uint8_t image,std::uint8_t flag) {
    engine::graphics::Set_Draw_Text(self,text,source,image,flag);
}
REIMPL_REPLACE(0x14025bcc0,leaf::Set_Text_And_Image_UI);
void Cache_Draw_Text_UI(void* self,const void* text,std::int32_t x,std::int32_t y,float* color) {
 auto* s=static_cast<Text_Cache_UI*>(self); auto* t=static_cast<const game_stl::WString*>(text);
 const float fx=static_cast<float>(x)/static_cast<float>(Read_First_Of_Zeroed_Pair());
 const float fy=static_cast<float>(y)/static_cast<float>(Read_Second_Of_Zeroed_Pair());
 if(s->Cursor<s->Count) {
  auto* item=s->Items[s->Cursor];
  bool matches=t->Size==item->Text.Size && std::memcmp(t->c_str(),item->Text.c_str(),static_cast<std::size_t>(t->Size*2))==0;
  // signature from call sites 14005252a/140052542: rcx receiver only, xmm0 float return; slots 14/15.
  if(matches) matches=Slot_UI<float(*)(void*)>(item,14)(item)==static_cast<float>(x) && Slot_UI<float(*)(void*)>(item,15)(item)==static_cast<float>(y);
  if(matches) { ++s->Cursor;  return; }
  // signature from call site 140052571: rcx item, edx=1; destructor slot 0.
  if(item) Slot_UI<void*(*)(void*,std::uint32_t)>(item,0)(item,1);
  auto* memory=game_stl::Game_New(0xc8); float local[4];
  s->Items[s->Cursor]=memory ? static_cast<Draw_Text_UI*>(Construct_Positioned_Draw_Text_TZ(memory,text,fx,fy,Copy_Float4(local,color),s->Source,0,0)) : nullptr;
 } else {
  auto* memory=game_stl::Game_New(0xc8); float local[4];
  auto* item=memory ? static_cast<Draw_Text_UI*>(Construct_Positioned_Draw_Text_TZ(memory,text,fx,fy,Copy_Float4(local,color),s->Source,0,0)) : nullptr;
  const auto cap=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Capacity)*2)>>1;
  if(s->Count>=cap) Resize_Pointer_Vector_BV(s->VectorPrefix,static_cast<std::uint32_t>(cap+(cap/10<10 ? 10 : cap/10)),0,1);
  s->Items[s->Count]=item; ++s->Count;
 }
 engine::ui::Append_UI_Primitive(engine::ui::Overlay_UI_Scene<void*>(),s->Items[s->Cursor]);
 ++s->Cursor;
}
REIMPL_REPLACE(0x140052460,leaf::Cache_Draw_Text_UI);
void Set_Story_Spawn_Parameters_UI(void* self,std::int32_t index,void* parameters) {
 auto* s=static_cast<Story_Spawn_UI*>(self); auto* v=static_cast<game_stl::Vector<game_stl::String>*>(parameters);
 if(index==0 || index==2 || index==3) {
  auto* dest=index==0 ? &s->Planets : index==2 ? &s->Ships : &s->OtherShips; Resize_Strings_UA(dest,0);
  for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<v->size();++i) {
   if(!v->First[i].Size) continue;
   char buffer[256]; std::strcpy(buffer,v->First[i].c_str()); foundation::Uppercase(buffer);
   game_stl::String name{}; game_stl::Construct_Empty(&name);
   engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]{
    Assign_String_TA(&name,buffer,std::strlen(buffer));
    if(dest->Last==dest->End) Insert_String_Copy_Reallocate_TD(dest,dest->Last,&name); else { Copy_String_Construct(dest->Last,&name); ++dest->Last; }
    if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),buffer)) Story_Log_Printf_NL(index==0 ? "Error!  Story Mode - Event %s, invalid planet name %s\r\n" : "Error!  Story Mode - Event %s, invalid ship name %s\r\n",s->Name.c_str(),buffer);
   });
  }
 } else if(index==1) {
  const char* name=v->First->c_str(); std::uint32_t mode=0;
  if(name) { const auto key=crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0); auto* head=*engine::story::Name_Registry_As<Mode_Node_UI*>(); auto* candidate=head; auto* node=head->Parent;
   while(!node->Nil) { if(node->Key<key) node=node->Right; else { candidate=node; node=node->Left; } }
   if(!candidate->Nil && candidate->Key<=key && candidate!=head) mode=candidate->Value;
  }
  s->Mode=mode;
 } else if(index==4) { if(v->size()==1) s->First=foundation::Parse_Integer(v->First->c_str())!=0; }
 else if(index==5) { if(v->size()) s->Second=foundation::Parse_Integer(v->First->c_str())!=0; }
 else if(index==6) { if(v->size()) s->Third=foundation::Parse_Integer(v->First->c_str())!=0; }
}
REIMPL_REPLACE(0x140465380,leaf::Set_Story_Spawn_Parameters_UI);
}

namespace {
// BarComponentClass records (0x50 bytes); qword and dword stores from 140348140.
struct Bar_Record_UI { void* Owner; std::uint64_t A,B,C,D; std::uint32_t Minimum,Maximum; float Scale; std::uint32_t Zero; std::uint32_t State; std::uint8_t Pad3c[4]; void* Reference; std::uint8_t Enabled; std::uint8_t Pad49[7]; };
static_assert(sizeof(Bar_Record_UI)==0x50);
static_assert(offsetof(Bar_Record_UI,Owner)==0);
static_assert(offsetof(Bar_Record_UI,A)==8);
static_assert(offsetof(Bar_Record_UI,B)==0x10);
static_assert(offsetof(Bar_Record_UI,C)==0x18);
static_assert(offsetof(Bar_Record_UI,D)==0x20);
static_assert(offsetof(Bar_Record_UI,Minimum)==0x28);
static_assert(offsetof(Bar_Record_UI,Maximum)==0x2c);
static_assert(offsetof(Bar_Record_UI,Scale)==0x30);
static_assert(offsetof(Bar_Record_UI,Zero)==0x34);
static_assert(offsetof(Bar_Record_UI,State)==0x38);
static_assert(offsetof(Bar_Record_UI,Reference)==0x40);
static_assert(offsetof(Bar_Record_UI,Enabled)==0x48);
struct Bar_Style_UI { std::uint8_t Pad[0x3e4]; std::uint8_t Enabled; };
static_assert(offsetof(Bar_Style_UI,Enabled)==0x3e4);
struct Bar_Component_UI { std::uint8_t Pad[0x80]; Bar_Style_UI* Style; std::uint8_t Pad88[0x40]; game_stl::Vector<Bar_Record_UI> First,Second; Bar_Record_UI Records[6]; std::uint64_t A,B; std::uint32_t C; std::uint8_t Flag; std::uint8_t Pad2ed[7]; std::uint32_t D; };
static_assert(offsetof(Bar_Component_UI,Style)==0x80);
static_assert(offsetof(Bar_Component_UI,First)==0xc8);
static_assert(offsetof(Bar_Component_UI,Second)==0xe0);
static_assert(offsetof(Bar_Component_UI,Records)==0xf8);
static_assert(offsetof(Bar_Component_UI,A)==0x2d8);
static_assert(offsetof(Bar_Component_UI,B)==0x2e0);
static_assert(offsetof(Bar_Component_UI,C)==0x2e8);
static_assert(offsetof(Bar_Component_UI,Flag)==0x2ec);
static_assert(offsetof(Bar_Component_UI,D)==0x2f4);
}
namespace leaf {
void* Construct_Bar_Component_UI(void* self,void* owner) {
 Construct_Base_Component_UA(self,owner); auto* s=static_cast<Bar_Component_UI*>(self);
 engine::ui::Install_Component_Table(s,engine::ui::Component_Kind::Bar); // RTTI: BarComponentClass.
 s->First={}; s->Second={};
 for(auto& r:s->Records) { r.Owner=nullptr; r.A=0; r.B=0; r.C=0; r.D=0; r.Minimum=0; r.Maximum=100; r.Scale=1.0f; r.Zero=0; r.State=0; r.Reference=nullptr; r.Enabled=1; }
 s->A=0; s->B=0; s->C=0; s->Flag=0; s->D=0;
 // The original empties both vectors immediately after zero initialization;
 // neither release-slot loop can execute before an external call.
 s->First.Last=s->First.First; s->Second.Last=s->Second.First;
 s->Records[4].Owner=s; s->Records[5].Owner=s;
 s->Records[4].Maximum=100; s->Records[5].Maximum=100;
 s->Records[4].Enabled=s->Style ? s->Style->Enabled&1 : 1;
 s->Records[5].Enabled=s->Style ? s->Style->Enabled&1 : 1;
 return s;
}
REIMPL_REPLACE(0x1403480e0,leaf::Construct_Bar_Component_UI);
bool Execute_Console_Line_UI(void* self,const void* text,void* error) {
 Guard_UI(0x140b09e00,0x1407edea0,[] {});
 auto* s=static_cast<Lua_Owner_UI*>(self); if(!s->State) return false;
 auto* input=static_cast<const game_stl::String*>(text); if(input->Size==0x7fffffffffffffff) leaf::Throw_Vector_Too_Long_RW();
 game_stl::String line;
 // The ignored allocator-tag byte is not read by 140242440 (it clears edx at 140242463).
 reimpl::original<void*(*)(void*,std::uint8_t,const void*,const char*,std::uint64_t,const char*,std::uint64_t)>(0x140242440)(&line,0,input,input->c_str(),input->Size,reimpl::at<char>(0x140819c5c),1);
 auto* buffer=reimpl::at<game_stl::String>(0x140a15770);
 if(buffer->Capacity-buffer->Size<line.Size) Grow_String_Append_SW(buffer,line.Size,0,line.c_str(),line.Size);
 else { auto* dest=const_cast<char*>(buffer->c_str())+buffer->Size; buffer->Size+=line.Size; std::memmove(dest,line.c_str(),static_cast<std::size_t>(line.Size)); dest[line.Size]=0; }
 game_stl::Tidy(&line); Resize_String_UA(error,0,0);
 auto* state=static_cast<lua50::lua_State*>(s->State);
 const int status=luaL_loadbuffer(state,buffer->c_str(),static_cast<std::size_t>(buffer->Size),reimpl::at<char>(0x140855f08));
 if(status==3 && std::strstr(lua_tostring(state,-1),"near `<eof>'")) return false;
 buffer->Size=0; const_cast<char*>(buffer->c_str())[0]=0;
 if(status==0 && lua_pcall(state,0,-1,0)==0) return true;
 const char* message=lua_tostring(state,-1); if(!message) message=reimpl::at<char>(0x140855f20);
 Assign_String_TA(error,message,std::strlen(message)); lua_settop(state,-2); return false;
}
REIMPL_REPLACE(0x140244a00,leaf::Execute_Console_Line_UI);
void Split_Normalized_Path_UI(const void* text,void* directory,void* filename) {
 Guard_UI(0x140b09d14,0x1407edc80,[] {});
 auto* global=reimpl::at<game_stl::String>(0x140a15708);
 auto* trimmed=static_cast<game_stl::String*>(Trim_Thread_Local_Text_TZ(text));
 auto saved=*trimmed; *trimmed=*global; *global=saved;
 reimpl::original<void(*)(void*)>(0x140200ba0)(global);
 for(std::int32_t i=0;i<static_cast<std::int32_t>(global->Size);++i) { auto* data=const_cast<char*>(global->c_str()); if(data[i]=='/') data[i]='\\'; }
 const char* data=global->c_str(); std::int32_t slash=-1;
 for(auto i=global->Size;i!=0;) { --i; if(data[i]=='\\') { slash=static_cast<std::int32_t>(i); break; } }
 if(slash==-1) { auto* dest=static_cast<game_stl::String*>(filename); auto old=*dest; *dest=*global; *global=old; return; }
 const auto* colon=static_cast<const char*>(std::memchr(data,':',static_cast<std::size_t>(global->Size)));
 auto start=colon ? static_cast<std::int32_t>(colon-data) : 0;
 if(data[start]=='.') ++start;
 if(data[start]=='\\') ++start;
 const auto offset=static_cast<std::uint64_t>(static_cast<std::int64_t>(start));
 if(global->Size<offset) reimpl::original<void(*)()>(0x1400501e0)();
 auto length=static_cast<std::uint64_t>(static_cast<std::int64_t>(slash-start)); if(global->Size-offset<length) length=global->Size-offset;
 game_stl::String part{}; game_stl::Construct_Empty(&part); Assign_String_TA(&part,data+offset,length);
 auto* dir=static_cast<game_stl::String*>(directory); auto old=*dir; *dir=part; part=old; game_stl::Tidy(&part);
 const auto next=static_cast<std::uint64_t>(static_cast<std::int64_t>(slash)+1);
 if(global->Size<next) reimpl::original<void(*)()>(0x1400501e0)();
 // This substring is constructed, not assigned: capacity is size|15 (minimum 22).
 const auto size=global->Size-next; game_stl::Construct_Empty(&part);
 if(size>0x7fffffffffffffff) leaf::Throw_Vector_Too_Long_RW();
 if(size<=15) { part.Size=size; std::memmove(part.Buffer,global->c_str()+next,static_cast<std::size_t>(size)); part.Buffer[size]=0; }
 else { auto capacity=size|15; if(capacity>0x7fffffffffffffff) capacity=0x7fffffffffffffff; else if(capacity<22) capacity=22; part.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); part.Size=size; part.Capacity=capacity; std::memmove(part.Pointer,global->c_str()+next,static_cast<std::size_t>(size)); part.Pointer[size]=0; }
 auto* file=static_cast<game_stl::String*>(filename); old=*file; *file=part; part=old; game_stl::Tidy(&part);
}
REIMPL_REPLACE(0x14023f240,leaf::Split_Normalized_Path_UI);
}

namespace {
struct Edit_Control_UI { std::uint8_t Pad[0x4c]; float Width; std::uint8_t Pad50[0x68]; void* Font; std::uint8_t PadC0[0x25]; std::uint8_t Extra; std::uint8_t PadE6[0xa]; game_stl::WString Text; std::uint8_t Pad110[4]; std::int32_t Cursor; std::uint8_t Pad118[8]; std::int32_t Limit; std::uint8_t Pad124[7]; std::uint8_t NoWidthCheck; std::uint8_t Pad12c[0xc]; std::uint8_t Password; std::uint8_t Pad139[7]; game_stl::WString Display; std::uint8_t Pad160[0x120]; float Border; };
static_assert(offsetof(Edit_Control_UI,Width)==0x4c);
static_assert(offsetof(Edit_Control_UI,Font)==0xb8);
static_assert(offsetof(Edit_Control_UI,Extra)==0xe5);
static_assert(offsetof(Edit_Control_UI,Text)==0xf0);
static_assert(offsetof(Edit_Control_UI,Cursor)==0x114);
static_assert(offsetof(Edit_Control_UI,Limit)==0x120);
static_assert(offsetof(Edit_Control_UI,NoWidthCheck)==0x12b);
static_assert(offsetof(Edit_Control_UI,Password)==0x138);
static_assert(offsetof(Edit_Control_UI,Display)==0x140);
static_assert(offsetof(Edit_Control_UI,Border)==0x280);
struct Bounds_UI { float Center[3],Extent[3]; };
static_assert(sizeof(Bounds_UI)==0x18);
struct Scene_Size_UI { std::uint8_t Pad[0x10]; std::int32_t Width,Height; };
static_assert(offsetof(Scene_Size_UI,Width)==0x10);
static_assert(offsetof(Scene_Size_UI,Height)==0x14);
struct Bounds_Owner_UI { std::uint8_t Pad[0x18]; void* Registry; std::uint8_t Pad20[0x1b0]; std::uint32_t Ids[2]; std::uint8_t Pad1d8[0x150]; void* Scene; std::uint8_t Pad330[8]; Scene_Size_UI* Size; std::uint8_t Pad340[0xd8]; Bounds_UI Bounds; };
static_assert(offsetof(Bounds_Owner_UI,Registry)==0x18);
static_assert(offsetof(Bounds_Owner_UI,Ids)==0x1d0);
static_assert(offsetof(Bounds_Owner_UI,Scene)==0x328);
static_assert(offsetof(Bounds_Owner_UI,Size)==0x338);
static_assert(offsetof(Bounds_Owner_UI,Bounds)==0x418);
struct Timer_Node_UI { Timer_Node_UI* Next; Timer_Node_UI* Prev; std::uint32_t Key; float Time; };
static_assert(offsetof(Timer_Node_UI,Next)==0);
static_assert(offsetof(Timer_Node_UI,Prev)==8);
static_assert(offsetof(Timer_Node_UI,Key)==0x10);
static_assert(offsetof(Timer_Node_UI,Time)==0x14);
struct Timer_Bucket_UI { Timer_Node_UI* First; Timer_Node_UI* Last; };
static_assert(sizeof(Timer_Bucket_UI)==0x10);
struct Timer_State_UI { std::uint8_t Pad[8]; float Accumulated,Rate; std::uint8_t Pad10[8]; Timer_Node_UI* Head; std::uint64_t Count; Timer_Bucket_UI* Buckets; std::uint8_t Pad30[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Timer_State_UI,Accumulated)==8);
static_assert(offsetof(Timer_State_UI,Rate)==0xc);
static_assert(offsetof(Timer_State_UI,Head)==0x18);
static_assert(offsetof(Timer_State_UI,Count)==0x20);
static_assert(offsetof(Timer_State_UI,Buckets)==0x28);
static_assert(offsetof(Timer_State_UI,Mask)==0x40);
struct Timer_Object_UI { std::uint8_t Pad[0x38]; std::uint8_t Generator; std::uint8_t Pad39[0x167]; Timer_State_UI* State; std::uint8_t Pad1a8[0xf0]; void* Type; };
static_assert(offsetof(Timer_Object_UI,Generator)==0x38);
static_assert(offsetof(Timer_Object_UI,State)==0x1a0);
static_assert(offsetof(Timer_Object_UI,Type)==0x298);
struct Timer_Behavior_UI { std::uint8_t Pad[0x34]; std::int32_t Interval; };
static_assert(offsetof(Timer_Behavior_UI,Interval)==0x34);
std::uint64_t Hash_Timer_Key_UI(std::uint32_t key) { const auto value=(key^0xdeadbeef)&0x7fffffff; const auto hash=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-(value/0x1f31d)*0xb14); return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffff) : hash)); }
}
namespace leaf {
bool Insert_Edit_Control_Character_UI(void* self,char character) {return engine::ui::Insert_Edit_Character(self,character);}
REIMPL_REPLACE(0x1401e6880,leaf::Insert_Edit_Control_Character_UI);
void Update_Playable_Bounds_UI(void* self) {
 auto* s=static_cast<Bounds_Owner_UI*>(self); Scene_Assign_Reference_QW(s->Scene,s->Size);
 // signature from call site 1403b98ee: rcx self and rdx out buffer; slot 63.
 // Out occupies rsp+40..rsp+60 (32 bytes), six float fields are subsequently read.
 struct Bounds_Output { Bounds_UI Bounds; std::uint8_t Tail[8]; } out;
 Slot_UI<void(*)(void*,void*)>(self,63)(self,&out);
 const auto b=out.Bounds;
 bool nonzero=false; for(float f:b.Center) nonzero=nonzero || f!=0.0f; for(float f:b.Extent) nonzero=nonzero || f!=0.0f;
 if(!nonzero) return;
 const float left=(b.Center[0]-b.Extent[0])+400.0f, right=(b.Extent[0]+b.Center[0])-400.0f;
 const float bottom=(b.Center[1]-b.Extent[1])+400.0f, top=(b.Extent[1]+b.Center[1])-400.0f;
 if(left>=right || bottom>=top) s->Bounds=b;
 else {
  s->Bounds.Center[0]=(right+left)*0.5f; s->Bounds.Extent[0]=std::fabs(right-left);
  s->Bounds.Extent[1]=std::fabs(top-bottom); s->Bounds.Center[1]=(top+bottom)*0.5f;
  s->Bounds.Center[2]=((b.Extent[2]+b.Center[2])+(b.Center[2]-b.Extent[2]))*0.5f;
  s->Bounds.Extent[0]*=0.5f; s->Bounds.Extent[2]=std::fabs((b.Extent[2]+b.Center[2])-(b.Center[2]-b.Extent[2])); s->Bounds.Extent[2]*=0.5f; s->Bounds.Extent[1]*=0.5f;
 }
 float position[3]; for(int i=0;i<3;++i) position[i]=((b.Extent[i]+b.Center[i])-(b.Center[i]-b.Extent[i]))/2.0f;
 for(int i=0;i<2;++i) { void* object=collision::Find_Object_By_Id(s->Registry,s->Ids[i]); if(object) Set_Position_Refresh(static_cast<GameObjectClass*>(object),position,0); }
 engine::graphics::Startup_Cube_Generation()=0xffffffff;
 const auto height=s->Size->Height; const auto width=s->Size->Width;
 Initialize_Collision_Cells_UA(&engine::modes::Terrain_Grid(),width,height,20.0f,20.0f);
}
REIMPL_REPLACE(0x1403b98a0,leaf::Update_Playable_Bounds_UI);
std::uint32_t Update_Timed_Entries_UI(void* self,void* object,std::int32_t frame) {
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* o=static_cast<Timer_Object_UI*>(object);
 const float speed=Get_Modified_Speed_RJ(o->Type,object); const float extra=Modified_Player_Value_RH(o->Type,object);
 auto* s=o->State; const float delta=(speed+extra)* *engine::config::Game_Constants_Field<float,0x10fc>();
 auto* node=s->Head->Next;
 while(node!=s->Head) {
  node->Time-=delta;
  // Original comiss zero,time; jb retains unordered (NaN) entries too.
  if(!(node->Time<=0.0f)) { node=node->Next; continue; }
  auto& bucket=s->Buckets[Hash_Timer_Key_UI(node->Key)&s->Mask];
  if(bucket.Last==node) { if(bucket.First==node) { bucket.First=s->Head; bucket.Last=s->Head; } else bucket.Last=node->Prev; }
  else if(bucket.First==node) bucket.First=node->Next;
  auto* removed=node; node=node->Next; --s->Count; removed->Prev->Next=node; node->Prev=removed->Prev; game_stl::Game_Delete(removed,0x18);
  if(!s->Count) Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&o->Generator,0x2d,0);
 }
 const float ticks=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()); const float accumulated=s->Accumulated; s->Accumulated=0.0f;
 s->Rate=(ticks*accumulated)/static_cast<float>(static_cast<Timer_Behavior_UI*>(self)->Interval); return 0x650000;
}
REIMPL_REPLACE(0x14058bd80,leaf::Update_Timed_Entries_UI);
}

namespace {
struct Path_Component_UI { std::uint8_t Pad[0x348]; std::int8_t State; };
static_assert(offsetof(Path_Component_UI,State)==0x348);
struct Path_Object_UI { std::uint8_t Pad[0x2b0]; Path_Component_UI* Component; };
static_assert(offsetof(Path_Object_UI,Component)==0x2b0);
struct Path_Record_UI { float Values[9]; std::int32_t Kind; Path_Object_UI* Object; void* Data; std::uint32_t A; float B,C,D; std::uint32_t Flags,E,F; float G; std::uint32_t H; std::uint8_t Bytes[8]; std::uint8_t Pad64[4]; };
static_assert(sizeof(Path_Record_UI)==0x68);
static_assert(offsetof(Path_Record_UI,Values)==0);
static_assert(offsetof(Path_Record_UI,Kind)==0x24);
static_assert(offsetof(Path_Record_UI,Object)==0x28);
static_assert(offsetof(Path_Record_UI,Data)==0x30);
static_assert(offsetof(Path_Record_UI,Flags)==0x48);
static_assert(offsetof(Path_Record_UI,Bytes)==0x5c);
struct Path_Owner_UI { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Objects; std::uint8_t Pad28[0xd0]; game_stl::Vector<Path_Record_UI> Records; std::uint8_t Pad110[0xc0]; std::uint32_t State; };
static_assert(offsetof(Path_Owner_UI,Objects)==0x10);
static_assert(offsetof(Path_Owner_UI,Records)==0xf8);
static_assert(offsetof(Path_Owner_UI,State)==0x1d0);
std::int32_t Game_Mode_UI() {
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call sites 140420f9e, 1406fc419 etc.: rcx mode only, eax enum; slot 28.
 return mode ? Slot_UI<std::int32_t(*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
}
struct Script_Type_UI { std::uint8_t Pad[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x1530]; std::uint64_t Mask; };
static_assert(offsetof(Script_Type_UI,Name)==0xf8);
static_assert(offsetof(Script_Type_UI,Mask)==0x1648);
struct Script_Object_UI { std::uint8_t Pad[0x298]; Script_Type_UI* Type; };
static_assert(offsetof(Script_Object_UI,Type)==0x298);
struct Object_Array_UI { std::uint8_t Pad[8]; Script_Object_UI** Items; std::int32_t Count; };
static_assert(offsetof(Object_Array_UI,Items)==8);
static_assert(offsetof(Object_Array_UI,Count)==0x10);
struct Script_Condition_UI { std::uint8_t Pad[0x98]; void* Owner; };
static_assert(offsetof(Script_Condition_UI,Owner)==0x98);
struct Script_Context_Data_UI { std::uint8_t Pad[0x50]; void* Value; };
static_assert(offsetof(Script_Context_Data_UI,Value)==0x50);
struct Script_Context_UI { std::uint8_t Pad[0x58]; Script_Context_Data_UI* Data; };
static_assert(offsetof(Script_Context_UI,Data)==0x58);
}
namespace leaf {
void Append_Path_Record_UI(void* self,const void* record) {
 auto* s=static_cast<Path_Owner_UI*>(self); auto* input=static_cast<const Path_Record_UI*>(record);
 const auto mode=Game_Mode_UI(); const float distance=mode==1 ? 20.0f : 80.0f;
 if(mode==2 && input->Object && input->Object->Component && input->Object->Component->State!=-1) return;
 if(input->Kind==3 && !input->Object) return;
 std::uint32_t flagged=0; const auto count=static_cast<std::int32_t>(s->Records.size());
 for(std::uint32_t i=0;i<static_cast<std::uint32_t>(count);++i) { auto* r=static_cast<std::uint64_t>(i)<s->Records.size() ? s->Records.First+i : reimpl::at<Path_Record_UI>(0x140a28950); if(r->Flags&8) ++flagged; }
 if(flagged>=*engine::config::Game_Constants_Field<std::uint32_t,0x13f0>()) return;
 Path_Record_UI local; std::memcpy(&local,input,0x64); local.Flags|=4;
 auto item=[&](std::uint32_t i) { return static_cast<std::uint64_t>(i)<s->Records.size() ? s->Records.First+i : static_cast<Path_Record_UI*>(foundation::Movement_Order_Fallback()); };
 if(count==0) {
  if(s->Records.Last==s->Records.End) Insert_Record104_SW(&s->Records,s->Records.Last,&local);
  else { std::memcpy(s->Records.Last,&local,0x64); ++s->Records.Last; }
 } else {
  if(Equal_Path_Records_KY(item(0),input)) return;
  if(static_cast<std::int32_t>(s->Objects.size())!=0) {
   float origin[4]; Clamp_Position_To_Mode_PT(&local,origin,s->Objects.size() ? *s->Objects.First : nullptr);
   const auto total=static_cast<std::uint32_t>(s->Records.size()); const auto end=total<2 ? total : total+1;
   if(end>2) for(std::uint32_t i=1;i+1<end;++i) {
    if(item(i)->Flags&4) {
     float position[4]; Clamp_Position_To_Mode_PT(item(i),position,s->Objects.size() ? *s->Objects.First : nullptr);
     const float dy=position[1]-origin[1], dx=position[0]-origin[0]; const float d=foundation::Square_Root(dy*dy+dx*dx);
     if(distance>d) { for(std::uint32_t j=0;j<=i;++j) item(j)->Bytes[2]=1; return; }
    }
   }
  }
  Prepend_Record104_UA(&s->Objects,&local);
 }
 if(static_cast<std::int32_t>(s->Records.size())==1 || s->State==3) s->State=0;
}
REIMPL_REPLACE(0x140420f70,leaf::Append_Path_Record_UI);
bool Evaluate_Object_Type_Mask_UI(void* self,void* context,double* output) {
 auto* s=static_cast<Script_Condition_UI*>(self); if(!s->Owner) return false;
 
 auto* names=(&engine::ai::Perception_Name_Scratch(0x140b3aba0));
 if(names->size()) { for(auto* name=names->First;name!=names->Last;++name) game_stl::Tidy(name); names->Last=names->First; }
 Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
 
 auto* masks=(&engine::ai::Perception_Mask_Scratch(0x140b3abc0)); if(masks->size()) masks->Last=masks->First;
 Collect_Void_Pointers_TQ(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),masks);
 if(!names->size() && !masks->size()) return false;
 auto* value=static_cast<Script_Context_UI*>(context)->Data->Value;
 auto* groups=static_cast<Object_Array_UI*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(s->Owner)); std::uint32_t result=0;
 for(std::int32_t i=0;i<groups->Count;++i) {
  // signature from call site 1406da993: rcx condition, rdx group, r8 context value; AL boolean, slot 11.
  if(!Slot_UI<bool(*)(void*,void*,void*)>(s,11)(s,groups->Items[i],value)) continue;
  auto* objects=static_cast<Object_Array_UI*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(groups->Items[i])))); if(!objects) continue;
  const auto nameCount=names->size(),maskCount=masks->size();
  for(std::int64_t j=0;j<objects->Count;++j) {
   std::uint32_t bit=1;
   if(nameCount) {
    auto* type=objects->Items[j]->Type;
    for(std::uint32_t k=0;static_cast<std::uint64_t>(k)<nameCount;++k) {
     auto& name=names->First[k]; if(type->Name.Size==name.Size && std::memcmp(type->Name.c_str(),name.c_str(),static_cast<std::size_t>(name.Size))==0) { result|=bit; break; }
     bit=(bit<<1)|(bit>>31);
    }
   }
   for(std::uint32_t k=0;static_cast<std::uint64_t>(k)<maskCount;++k) {
    const auto mask=masks->First[k]; if(!mask || (objects->Items[j]->Type->Mask&mask)) result|=1u<<((k+static_cast<std::uint32_t>(nameCount))&31);
   }
  }
 }
 *output=static_cast<double>(result); return true;
}
REIMPL_REPLACE(0x1406da7d0,leaf::Evaluate_Object_Type_Mask_UI);
}

#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
namespace {
struct Boundary_Record_UI {
 float Position[3],Duplicate[3]; std::int32_t Kind; std::uint32_t Padding;
 void* Object; std::int32_t CellX,CellY; float Direction[2]; std::uint64_t Tail[3];
};
static_assert(sizeof(Boundary_Record_UI)==0x50);
static_assert(offsetof(Boundary_Record_UI,Kind)==0x18);
static_assert(offsetof(Boundary_Record_UI,Object)==0x20);
static_assert(offsetof(Boundary_Record_UI,CellX)==0x28);
static_assert(offsetof(Boundary_Record_UI,Direction)==0x30);
static_assert(offsetof(Boundary_Record_UI,Tail)==0x38);
struct Boundary_Object_UI { std::uint8_t Pad[0x50]; std::int32_t Id; };
static_assert(offsetof(Boundary_Object_UI,Id)==0x50);
struct Boundary_Owner_UI { void* Vtable; game_stl::Vector<void*> Records; std::uint8_t Pad20[0x140]; game_stl::Vector<Boundary_Object_UI*> Objects; std::uint8_t Pad178[0x18]; std::int32_t Id; std::uint8_t HasBoundary; };
static_assert(offsetof(Boundary_Owner_UI,Records)==8);
static_assert(offsetof(Boundary_Owner_UI,Objects)==0x160);
static_assert(offsetof(Boundary_Owner_UI,Id)==0x190);
static_assert(offsetof(Boundary_Owner_UI,HasBoundary)==0x194);
struct Boundary_Node_UI { Boundary_Node_UI* Next; Boundary_Node_UI* Prev; std::int32_t Id; float Geometry[8]; };
static_assert(offsetof(Boundary_Node_UI,Id)==0x10);
static_assert(offsetof(Boundary_Node_UI,Geometry)==0x14);
struct Boundary_Bucket_UI { Boundary_Node_UI* First; Boundary_Node_UI* Last; };
struct Boundary_Map_UI { void* Pad; Boundary_Node_UI* Head; std::uint64_t Count; Boundary_Bucket_UI* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Boundary_Map_UI,Head)==8);
static_assert(offsetof(Boundary_Map_UI,Buckets)==0x18);
static_assert(offsetof(Boundary_Map_UI,Mask)==0x30);
float Negate_Bits_UI(float f) { auto bits=_mm_castps_si128(_mm_set_ss(f)); return _mm_cvtss_f32(_mm_castsi128_ps(_mm_xor_si128(bits,_mm_set_epi32(0,0,0,static_cast<int>(0x80000000u))))); }
}
namespace leaf {
void Build_Movement_Boundaries_UI(void* self,void* map) {
 auto* s=static_cast<Boundary_Owner_UI*>(self); auto* m=static_cast<Boundary_Map_UI*>(map); s->HasBoundary=0;
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<s->Objects.size();++i) {
  auto* object=s->Objects.First[i]; if(Classify_Movement_Collision_PU(object,nullptr)!=16) continue;
  auto& bucket=m->Buckets[Hash_Timer_Key_UI(static_cast<std::uint32_t>(object->Id))&m->Mask];
  auto* node=bucket.Last; if(node==m->Head) continue;
  while(node->Id>object->Id && node!=bucket.First) node=node->Prev;
  if(node->Id<object->Id || node->Id>object->Id || node==m->Head) continue;
  float point[2]={engine::pathfinding::Query().Start[0],engine::pathfinding::Query().Start[1]},parameters[2],out[2];
  reimpl::original<float*(*)(const void*,float*,const float*)>(0x14020db20)(node->Geometry,parameters,point);
  auto append=[&](std::uintptr_t address,std::int32_t kind,bool negate) {
   auto* pos=reimpl::original<float*(*)(const void*,float*,float)>(address)(node->Geometry,out,parameters[0]);
   const float x=pos[0],y=pos[1]; float dx=node->Geometry[2],dy=node->Geometry[3];
   if(negate) { dx=Negate_Bits_UI(dx); dy=Negate_Bits_UI(dy); }
   auto* r=static_cast<Boundary_Record_UI*>(game_stl::Game_New(0x50));
   if(r) { r->Position[0]=x;r->Position[1]=y;r->Position[2]=0;r->Duplicate[0]=x;r->Duplicate[1]=y;r->Duplicate[2]=0;r->Kind=kind;r->Object=object;r->CellX=0;r->CellY=0;r->Direction[0]=dx;r->Direction[1]=dy;r->Tail[0]=0;r->Tail[1]=0;r->Tail[2]=0; }
   void* value=r;
   if(s->Records.Last==s->Records.End) Insert_Qword_SV(&s->Records,s->Records.Last,&value); else *s->Records.Last++=value;
  };
  append(0x14020db70,7,true); append(0x14020dbc0,8,false); s->HasBoundary=1;
 }
 auto add=[&](const float* p,std::int32_t kind) {
  // The stack input occupies 0x38 bytes; Add_Copied_Record reads through +0x34.
  struct Input { float Position[3],Duplicate[3]; std::int32_t Kind; std::uint32_t Padding; void* Object; std::int32_t CellX,CellY; std::uint64_t Direction; } r;
  static_assert(sizeof(Input)==0x38);
  for(int i=0;i<3;++i) r.Duplicate[i]=r.Position[i]=p[i];
  r.Kind=kind;r.Object=nullptr;r.Direction=0;
  r.CellX=_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+p[0])/ engine::modes::Terrain_Grid().Cell_Width));
  r.CellY=_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+p[1])/ engine::modes::Terrain_Grid().Cell_Height));
  Add_Copied_Record_TZ(&s->Records,&r);
 };
 if(!s->Objects.size() || s->HasBoundary) { s->HasBoundary=1;add(engine::pathfinding::Query().Start,5); }
 if(s->Id==0x3fffff) add(engine::pathfinding::Query().End,6);
}
REIMPL_REPLACE(0x140676ec0,leaf::Build_Movement_Boundaries_UI);
}

#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
namespace {
using Reference_Vector_UI=game_stl::Vector<void*>;
struct Script_Loader_UI { game_stl::Vector<Reference_Vector_UI>* Vectors; void* Source; };
static_assert(offsetof(Script_Loader_UI,Vectors)==0);
static_assert(offsetof(Script_Loader_UI,Source)==8);
struct Loader_Type_UI { std::uint8_t Pad[0x28]; game_stl::String Name; };
static_assert(offsetof(Loader_Type_UI,Name)==0x28);
struct Loader_Record_UI { std::uint8_t Pad[0xe8]; Loader_Type_UI* Type; std::uint8_t PadF0[8]; std::int32_t Index; };
static_assert(offsetof(Loader_Record_UI,Type)==0xe8);
static_assert(offsetof(Loader_Record_UI,Index)==0xf8);
struct Runtime_Type_UI { void* Name; Runtime_Type_UI* Next; };
static_assert(offsetof(Runtime_Type_UI,Next)==8);
void Reference_Add_UI(void* p) {
 // signature from call sites 1406889fa, 140688a7b, 140688c0f, 140688c55, 140688e22:
 // slot 0, rcx reference only; the result is ignored.
 Slot_UI<void(*)(void*)>(p,0)(p);
}
void Reference_Release_UI(void* p) {
 // signature from call sites 140688a30, 140688c3f, 140688dab, 140688e16, 140688e2a:
 // slot 1, rcx reference only; the result is ignored.
 Slot_UI<void(*)(void*)>(p,1)(p);
}
}
namespace leaf {
void Load_Named_Script_Objects_UI(void* self,void* record) {
 auto* s=static_cast<Script_Loader_UI*>(self);auto* r=static_cast<Loader_Record_UI*>(record);
 for(std::int32_t i=23;i>=0;--i) {
  const char* suffix=engine::ai::Task_Event_Name(i);
  const auto& source=r->Type->Name; const auto length=source.Size;
  if(length>0x7ffffffffffffffeULL) leaf::Throw_Vector_Too_Long_RW();
  game_stl::String prefix;game_stl::Construct_Empty(&prefix);
  prefix.Size=length+1;
  if(prefix.Size>15) { prefix.Capacity=(prefix.Size|15); if(prefix.Capacity>0x7fffffffffffffffULL) prefix.Capacity=0x7fffffffffffffffULL; if(prefix.Capacity<22) prefix.Capacity=22; prefix.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(prefix.Capacity+1)); }
  char* data=const_cast<char*>(prefix.c_str());std::memcpy(data,source.c_str(),static_cast<std::size_t>(length));data[length]='_';data[length+1]=0;
  auto* appended=static_cast<game_stl::String*>(Append_C_String_TX(&prefix,suffix));game_stl::String name=*appended;game_stl::Construct_Empty(appended);game_stl::Tidy(&prefix);
  auto find=[&]() -> void* {
   void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Source));
   void* object=Forward_Object58_Flag_Entry(model,const_cast<char*>(name.c_str()),0);void* selected=nullptr;
   if(object) {
    Reference_Add_UI(object);
    // signature from call sites 140688a02 and 140688c17: slot 4, rcx object only, rax type chain.
    auto* type=Slot_UI<Runtime_Type_UI*(*)(void*)>(object,4)(object);
    while(type) { if(engine::lua::Type_Matches(type,0x140a15820)) { Reference_Add_UI(object);selected=object;break; } type=type->Next; }
    Reference_Release_UI(object);
   }
   return selected;
  };
  void* selected=find();
  if(!selected) { Assign_String_TA(&name,"Default_",8); Append_C_String_TX(&name,engine::ai::Task_Event_Name(i));selected=find(); }
  if(selected) {
   if(!s->Vectors) { auto* allocated=static_cast<game_stl::Vector<Reference_Vector_UI>*>(game_stl::Game_New(0x18));if(allocated) *allocated={};s->Vectors=allocated; }
   auto* outer=s->Vectors;const auto size=outer->size();
   if(static_cast<std::int32_t>(size)<=r->Index) {
    const auto target=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(r->Index)+1)));
    if(target<size) { auto* end=outer->First+target;Destroy_Lua_Function_Vectors_MT(end,outer->Last);outer->Last=end; }
    else if(target>size) {
     if(target>static_cast<std::uint64_t>(outer->End-outer->First)) Grow_Lua_Vectors_SJ(outer,target);
     else { auto* end=outer->Last;for(auto count=target-size;count;--count) *end++={};Destroy_Lua_Function_Vectors_MT(end,end);outer->Last=end; }
    }
   }
   auto* inner=&s->Vectors->First[r->Index];const auto innerSize=inner->size();
   if(static_cast<std::int32_t>(innerSize)<=i) {
    const auto target=static_cast<std::uint64_t>(i)+1;
    if(target<innerSize) { auto* end=inner->First+target;for(auto* p=end;p!=inner->Last;++p) if(*p) Reference_Release_UI(*p);inner->Last=end; }
    else if(target>innerSize) { if(target>static_cast<std::uint64_t>(inner->End-inner->First)) Grow_Intrusive_Pointer_Vector_SN(inner,target);else {std::memset(inner->Last,0,static_cast<std::size_t>((target-innerSize)*8));inner->Last=inner->First+target;} }
   }
   auto* entry=&inner->First[i];if(*entry!=selected) {if(*entry) Reference_Release_UI(*entry);*entry=selected;Reference_Add_UI(selected);}Reference_Release_UI(selected);
  }
  game_stl::Tidy(&name);
 }
}
REIMPL_REPLACE(0x140688820,leaf::Load_Named_Script_Objects_UI);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
namespace {
struct Shadow_UI { std::uint8_t Pad[0x94]; std::uint8_t Flag; std::uint8_t Pad95[0x4b]; std::uint32_t Index; };
static_assert(offsetof(Shadow_UI,Flag)==0x94);
static_assert(offsetof(Shadow_UI,Index)==0xe0);
struct Blob_UI { std::uint8_t Pad[0xcc]; std::uint8_t Enabled; std::uint8_t PadCD[0x4b]; float Opacity,Color[4];std::uint32_t Index; };
static_assert(offsetof(Blob_UI,Enabled)==0xcc);
static_assert(offsetof(Blob_UI,Opacity)==0x118);
static_assert(offsetof(Blob_UI,Color)==0x11c);
static_assert(offsetof(Blob_UI,Index)==0x12c);
struct Shadow_State_UI { std::uint8_t Pad[0x260]; Shadow_UI* Shadow; Blob_UI* Blob; };
static_assert(offsetof(Shadow_State_UI,Shadow)==0x260);
static_assert(offsetof(Shadow_State_UI,Blob)==0x268);
struct Render_Link_UI { std::uint8_t Pad[0x20]; void* Receiver; };
static_assert(offsetof(Render_Link_UI,Receiver)==0x20);
struct Shadow_Object_UI { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x7c]; Shadow_State_UI* State;std::uint8_t Pad108[0x1b0];Render_Link_UI* Render; };
static_assert(offsetof(Shadow_Object_UI,Position)==0x78);
static_assert(offsetof(Shadow_Object_UI,State)==0x100);
static_assert(offsetof(Shadow_Object_UI,Render)==0x2b8);
struct Shadow_Behavior_UI { std::uint8_t Pad[0x178];float Radius;std::uint8_t Pad17C[0x14];game_stl::String Name;float Color[4]; };
static_assert(offsetof(Shadow_Behavior_UI,Radius)==0x178);
static_assert(offsetof(Shadow_Behavior_UI,Name)==0x190);
static_assert(offsetof(Shadow_Behavior_UI,Color)==0x1b0);
}
namespace leaf {
void Update_Object_Shadow_UI(void* self,void* object) {
 auto* s=static_cast<Shadow_Behavior_UI*>(self);auto* o=static_cast<Shadow_Object_UI*>(object);auto* state=o->State;if(!state) return;
 void* mode=nullptr;
 auto query=[&](bool reload=true) {
  // signature from call sites 1406fc455,54c,661,6f5,774,87a:
  // slot 28, rcx mode, eax enum; rdx/r8/r9 have no defined arguments.
  std::int32_t value=mode?Slot_UI<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
  if(mode && reload) mode=*engine::modes::Manager_Field<void*,0x38>();return value;
 };
 auto scene=[&]() {
  // signature from call sites 1406fc4fa,68f: slot 32, rcx render receiver, rax scene.
  void* receiver=o->Render->Receiver;return Slot_UI<void*(*)(void*)>(receiver,32)(receiver);
 };
 auto blobContainer=[&]() {
  // signature from call sites 1406fc61f,71c: slot 32, rcx cached mode, rax receiver.
  void* receiver=Slot_UI<void*(*)(void*)>(mode,32)(mode);
  // signature from call sites 1406fc62b,728: slot 15, rcx receiver, rax container.
  return Slot_UI<void*(*)(void*)>(receiver,15)(receiver);
 };
 // Refcount signatures from call sites 1406fc4ab,4c0,5ab,5c0,6d4,74e:
 // slots 0/1, rcx reference only, result ignored.
 if(reimpl::original<bool(*)(void*)>(0x14039b090)(object)) {
  if(!s->Name.Size) return;const auto index=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&s->Name);if(index==0xffffffffu) return;
  mode=*engine::modes::Manager_Field<void*,0x38>();
  if(query()==1) {
   if(!state->Shadow) {
    void* allocated=game_stl::Game_New(0x148);auto* value=allocated?static_cast<Shadow_UI*>(Construct_Shadow_Blob_TY(allocated)):nullptr;
    if(state->Shadow!=value) { if(state->Shadow) Reference_Release_UI(state->Shadow);state->Shadow=value;if(value) Reference_Add_UI(value); }
    state->Shadow->Index=index;state->Shadow->Flag=1;Set_Byte_2c_Unless_Owner_Thread(state->Shadow,0);
    void* sc=scene();if(sc && SceneClass_Get_Root_LW(sc)) Append_Child_And_Set_Owner_BS(SceneClass_Get_Root_LW(sc),state->Shadow);
    mode=*engine::modes::Manager_Field<void*,0x38>();
   }
  } else if(query()==2 && !state->Blob && mode) {
   void* allocated=game_stl::Game_New(0x170);auto* value=allocated?static_cast<Blob_UI*>(Construct_Blob_QB(allocated)):nullptr;
   if(state->Blob!=value) {if(state->Blob) Reference_Release_UI(state->Blob);state->Blob=value;if(value) Reference_Add_UI(value);}
   state->Blob->Index=index;float color[4];float* copied=Copy_Float4(color,s->Color);std::memcpy(state->Blob->Color,copied,16);
   state->Blob->Opacity=1.0f;state->Blob->Enabled=0;
   void* container=blobContainer();
   // signature from call site 1406fc63b: slot 21, rcx container, rdx blob;
   // r8 holds only the vtable scratch; result ignored.
   Slot_UI<void(*)(void*,void*)>(container,21)(container,state->Blob);mode=*engine::modes::Manager_Field<void*,0x38>();
  }
 } else {
  mode=*engine::modes::Manager_Field<void*,0x38>();
  if(query()==1) {
   if(state->Shadow) {void* sc=scene();if(sc && SceneClass_Get_Root_LW(sc)) Remove_Reference_NT(SceneClass_Get_Root_LW(sc),state->Shadow);
    if(state->Shadow) {Reference_Release_UI(state->Shadow);state->Shadow=nullptr;}mode=*engine::modes::Manager_Field<void*,0x38>();
   }
  } else if(query()==2 && state->Blob && mode) {
   void* container=blobContainer();
   // signature from call site 1406fc738: slot 22, rcx container, rdx blob;
   // r8 holds only the vtable scratch; result ignored.
   Slot_UI<void(*)(void*,void*)>(container,22)(container,state->Blob);
   if(state->Blob) {Reference_Release_UI(state->Blob);state->Blob=nullptr;}mode=*engine::modes::Manager_Field<void*,0x38>();
  }
 }
 auto visible=[&]() {return !tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) && !*engine::ui::Modal_Field<std::uint8_t,0x81>() && reimpl::original<bool(*)(void*)>(0x14039b020)(object);};
 if(query()==1) {
  if(state->Shadow) {if(visible()) {float scale[2]={s->Radius*2.0f,s->Radius*2.0f};float position[3];std::memcpy(position,o->Position,12);Update_Terrain_Shadow_Transform_TM(state->Shadow,position,0.0f,scale,1.0f);Set_Byte_2c_Unless_Owner_Thread(state->Shadow,1);}else Set_Byte_2c_Unless_Owner_Thread(state->Shadow,0);}
 } else if(query(false)==2 && state->Blob) {
  if(visible()) {float scale[2]={s->Radius*2.0f,s->Radius*2.0f};float position[3];std::memcpy(position,o->Position,12);alBlob_Set_Transform_PK(state->Blob,position,0.0f,scale,1.0f);state->Blob->Enabled=1;} else state->Blob->Enabled=0;
 }
}
REIMPL_REPLACE(0x1406fc3d0,leaf::Update_Object_Shadow_UI);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
namespace {
struct Effect_Type_UI { std::uint8_t Pad[0x120];game_stl::String Name;std::uint8_t Pad140[0xcac];float Priority; };
static_assert(offsetof(Effect_Type_UI,Name)==0x120);
static_assert(offsetof(Effect_Type_UI,Priority)==0xdec);
struct Effect_Component_UI { std::uint8_t Pad[0x138];void* Modifiers; };
static_assert(offsetof(Effect_Component_UI,Modifiers)==0x138);
struct Effect_Object_UI {std::uint8_t Pad[0x58];std::int32_t Player;std::uint8_t Pad5C[0x94];Effect_Component_UI* Component;std::uint8_t PadF8[8];void* State;std::uint8_t Pad108[0x190];Effect_Type_UI* Type;};
static_assert(offsetof(Effect_Object_UI,Player)==0x58);
static_assert(offsetof(Effect_Object_UI,Component)==0xf0);
static_assert(offsetof(Effect_Object_UI,State)==0x100);
static_assert(offsetof(Effect_Object_UI,Type)==0x298);
struct Effect_Player_UI { std::uint8_t Pad[0x4c];std::int32_t Id; };
static_assert(offsetof(Effect_Player_UI,Id)==0x4c);
struct Effect_Behavior_UI {std::uint8_t Pad[0x178];float Radius;std::int32_t ModifierIndex;};
static_assert(offsetof(Effect_Behavior_UI,Radius)==0x178);
static_assert(offsetof(Effect_Behavior_UI,ModifierIndex)==0x17c);
struct Effect_Node_UI {Effect_Node_UI* Next;Effect_Node_UI* Prev;std::uint32_t Id;};
static_assert(offsetof(Effect_Node_UI,Id)==0x10);
struct Effect_List_UI {Effect_Node_UI* Head;std::uint64_t Count;};
struct Effect_Mode_UI {std::uint8_t Pad[0x18];void* Registry;};
static_assert(offsetof(Effect_Mode_UI,Registry)==0x18);
struct Effect_Array_UI {void* Vtable;Effect_Object_UI** Items;std::int32_t Count;};
static_assert(offsetof(Effect_Array_UI,Items)==8);
static_assert(offsetof(Effect_Array_UI,Count)==0x10);
struct Effect_Name_UI {std::uint8_t Pad[0x18];std::string Name;};
static_assert(offsetof(Effect_Name_UI,Name)==0x18);
}
namespace leaf {
void Apply_Best_Target_Effect_UI(void* self,void* object) {
 if(!object) return;auto* o=static_cast<Effect_Object_UI*>(object);
 auto* player=::players::Native_Index_Lookup<Effect_Player_UI*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),o->Player);if(!player) return;
 const auto playerId=player->Id;if(!o->State) return;
 auto* list=static_cast<Effect_List_UI*>(Find_Crc_Keyed_Entry(o->State,static_cast<Effect_Name_UI*>(self)->Name));
 for(auto* node=list->Head->Next;node!=list->Head;) {
  void* registry=(*engine::modes::Manager_Field<Effect_Mode_UI*,0x38>())->Registry;
  void* found=collision::Find_Object_By_Id(registry,node->Id);auto* next=node->Next;
  if(!found) {node->Prev->Next=next;next->Prev=node->Prev;--list->Count;game_stl::Game_Delete(node,0x18);}node=next;
 }
 if(list->Count) return;
 float zero[3]={};
 auto* array=static_cast<Effect_Array_UI*>(Filter_Objects_KX((*engine::modes::Manager_Field<Effect_Mode_UI*,0x38>())->Registry,-1,-1,playerId,zero,0.0f,0x7fffffff,-1));if(!array) return;
 Effect_Object_UI* best=nullptr;
 for(std::int32_t i=0;i<array->Count;++i) {
  auto* candidate=array->Items[i];if(!candidate || !candidate->Component || !leaf_h::Test_Object_Against_Owner(reinterpret_cast<leaf_h::PairFieldsOwner*>(self),candidate) || !Child_Id_Lookup_Then_Check(candidate,player,0)) continue;
  if(!best || (candidate->Type && best->Type && candidate->Type->Priority>best->Type->Priority)) best=candidate;
 }
 if(!best || !best->Component->Modifiers) return;
 auto* s=static_cast<Effect_Behavior_UI*>(self);float radius=Negate_Bits_UI(s->Radius);
 game_stl::String name;const auto& source=o->Type->Name;
 name.Size=source.Size;name.Capacity=15;
 if(source.Size<16) std::memcpy(name.Buffer,source.c_str(),16);
 else { name.Capacity=source.Size|15;if(name.Capacity>0x7fffffffffffffffULL) name.Capacity=0x7fffffffffffffffULL;name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(name.Capacity+1));std::memcpy(name.Pointer,source.c_str(),static_cast<std::size_t>(source.Size+1)); }
 // ObjectKeyRecord is 0x20 bytes; the initializer writes through +0x18.
 alignas(8) std::uint8_t key[0x20];
 void* initialized=Init_Object_Key_From_Name(self,key,object,0);
 Set_Keyed_Modifier_UA(best->Component->Modifiers,reinterpret_cast<const std::uint32_t*>(&radius),&s->ModifierIndex,initialized,name.c_str(),-1.0f);
 Clear_Object_Key_Record(key);game_stl::Tidy(&name);
 Apply_Named_Object_Effect(self,object,best,0,1);Apply_Effect_To_Two_Objects_CG(self,object,best);
 reimpl::original<void(*)(void*,std::int32_t)>(0x140392ba0)(best,4);
}
REIMPL_REPLACE(0x1406fb360,leaf::Apply_Best_Target_Effect_UI);
}

#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
namespace {
struct Loss_Type_UI {std::uint8_t Pad[0x140];game_stl::WString Name;};
static_assert(offsetof(Loss_Type_UI,Name)==0x140);
struct Loss_UI {Loss_Type_UI* Type;std::int32_t Player;std::uint32_t Pad;};
static_assert(sizeof(Loss_UI)==0x10);
static_assert(offsetof(Loss_UI,Player)==8);
struct Loss_Input_UI {Loss_Type_UI* Title;Loss_UI* First;Loss_UI* Last;};
static_assert(offsetof(Loss_Input_UI,First)==8);
static_assert(offsetof(Loss_Input_UI,Last)==0x10);
struct Loss_Node_UI {Loss_Node_UI* Left;Loss_Node_UI* Parent;Loss_Node_UI* Right;std::uint8_t Color,Nil,Pad[6];game_stl::WString Key;std::int32_t Count;std::uint32_t Pad44;};
static_assert(sizeof(Loss_Node_UI)==0x48);
static_assert(offsetof(Loss_Node_UI,Left)==0);
static_assert(offsetof(Loss_Node_UI,Parent)==8);
static_assert(offsetof(Loss_Node_UI,Right)==0x10);
static_assert(offsetof(Loss_Node_UI,Color)==0x18);
static_assert(offsetof(Loss_Node_UI,Nil)==0x19);
static_assert(offsetof(Loss_Node_UI,Key)==0x20);
static_assert(offsetof(Loss_Node_UI,Count)==0x40);
struct Loss_Map_UI {Loss_Node_UI* Head;std::uint64_t Size;};
struct Loss_Location_UI {Loss_Node_UI* Parent;std::uint32_t Left;std::uint32_t Padding;};
static_assert(sizeof(Loss_Location_UI)==0x10);
static_assert(offsetof(Loss_Location_UI,Left)==8);
bool Wide_Less_UI(const game_stl::WString& a,const game_stl::WString& b) {
 auto count=a.Size<b.Size?a.Size:b.Size;auto* x=a.c_str();auto* y=b.c_str();
 for(std::uint64_t i=0;i<count;++i) {auto left=static_cast<std::uint16_t>(x[i]);auto right=static_cast<std::uint16_t>(y[i]);if(left!=right) return left<right;}return a.Size<b.Size;
}
Loss_Map_UI Empty_Loss_Map_UI() {
 auto* head=static_cast<Loss_Node_UI*>(game_stl::Game_New(0x48));head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;return {head,0};
}
}
namespace leaf {
void Populate_Battle_Loss_Lists_UI(void* input) {
 if(!input) return;auto* s=static_cast<Loss_Input_UI*>(input);*reimpl::at<void*>(0x140a61c30)=nullptr;
 auto* manager=engine::ui::Primary_GUI_Field<void,0>();
 if(s->Title) {
  *reimpl::at<Loss_Type_UI*>(0x140a61c30)=s->Title;
  game_stl::String id;id.Pointer=static_cast<char*>(game_stl::Game_New(0x20));id.Size=16;id.Capacity=31;std::memcpy(id.Pointer,"IDC_TITLE_STATIC\000",17);
  auto* color=static_cast<const float*>(engine::graphics::Palette_Color(1));
  Set_Gadget_Text_Color_By_Name_BS(manager,*reimpl::at<std::int32_t>(0x140a11030),reinterpret_cast<const std::string*>(&id),reinterpret_cast<const std::wstring*>(&s->Title->Name),color);game_stl::Tidy(&id);
 }
 auto your=Empty_Loss_Map_UI();auto enemy=Empty_Loss_Map_UI();const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 game_stl::WString text{};text.Capacity=7;
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(s->Last-s->First);++i) {
  const auto& name=s->First[i].Type->Name;if(&text!=&name) Assign_Wide_Text_TC(&text,name.c_str(),name.Size);
  auto* map=s->First[i].Player==player?&your:&enemy;
  game_stl::WString key;key.Size=text.Size;key.Capacity=7;
  if(key.Size<8) std::memcpy(key.Buffer,text.c_str(),16);
  else {key.Capacity=key.Size|7;if(key.Capacity>0x7ffffffffffffffeULL) key.Capacity=0x7ffffffffffffffeULL;key.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&key,key.Capacity+1));std::memcpy(key.Pointer,text.c_str(),static_cast<std::size_t>(key.Size*2+2));}
  auto* current=map->Head->Parent;auto* lower=map->Head;Loss_Location_UI location{current,0,0};
  while(!current->Nil) {location.Parent=current;if(!Wide_Less_UI(current->Key,key)) {lower=current;location.Left=1;current=current->Left;}else {location.Left=0;current=current->Right;}}
  if(lower->Nil || Wide_Less_UI(key,lower->Key)) {
   if(map->Size==0x38e38e38e38e38eULL) leaf::Throw_Vector_Too_Long_RZ();
   auto* node=static_cast<Loss_Node_UI*>(game_stl::Game_New(0x48));node->Key=key;node->Count=1;node->Left=map->Head;node->Parent=map->Head;node->Right=map->Head;node->Color=0;node->Nil=0;Insert_Tree_Node_QI(map,&location,node);
  } else {game_stl::Tidy(&key);lower->Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(lower->Count)+1);}
 }
 auto populate=[&](Loss_Map_UI& map,std::uintptr_t name,std::uint64_t length) {
  auto makeId=[&](game_stl::String& id) {game_stl::Construct_Empty(&id);Assign_String_TA(&id,reimpl::at<const char>(name),length);};
  game_stl::String id;makeId(id);
  engine::ui::Clear_Named_Listbox_Rows(manager,*reimpl::at<std::int32_t>(0x140a11030),&id,0);game_stl::Tidy(&id);
  std::uint32_t row=0;
  for(auto* node=map.Head->Left;node!=map.Head;) {
   Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1408048c0),node->Count,node->Key.c_str());
   game_stl::WString wide{};wide.Capacity=7;std::uint64_t count=0;while(text.c_str()[count]) ++count;Assign_Wide_Text_TC(&wide,text.c_str(),count);
   makeId(id);void* first=engine::graphics::Palette_Color(1);void* second=engine::graphics::Palette_Color(1);
   Dispatch_Named_Dialog_Entry_Thunk(manager,*reimpl::at<std::int32_t>(0x140a11030),reinterpret_cast<const std::string*>(&id),&wide,row,second,first,0,0,1,0);
   ++row;game_stl::Tidy(&id);game_stl::Tidy(&wide);
   if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;}
   else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}node=parent;}
  }
  makeId(id);engine::ui::Reset_Named_Listbox_Scroll(manager,*reimpl::at<std::int32_t>(0x140a11030),&id);game_stl::Tidy(&id);
  makeId(id);engine::ui::Refresh_Named_Listbox(manager,*reimpl::at<std::int32_t>(0x140a11030),&id);game_stl::Tidy(&id);
 };
 populate(your,0x1408048a8,18);populate(enemy,0x1408048d0,19);game_stl::Tidy(&text);
 reimpl::original<void(*)(void*,void*,void*)>(0x1400864d0)(&enemy,&enemy,enemy.Head->Parent);game_stl::Game_Delete(enemy.Head,0x48);
 reimpl::original<void(*)(void*,void*,void*)>(0x1400864d0)(&your,&your,your.Head->Parent);game_stl::Game_Delete(your.Head,0x48);
}
REIMPL_REPLACE(0x1400853b0,leaf::Populate_Battle_Loss_Lists_UI);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65eb10(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Composite_Flag_UI(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6da7d0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Object_Type_Mask_UI(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_668ab0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Research_Type_UI(p,in,const_cast<double*>(out)))!=0;}
}
