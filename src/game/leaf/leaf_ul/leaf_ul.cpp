#include "game/application/development_session.hpp"
#include "game/application/battle_scoring_trace.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/render/blob.hpp"
#include "game/ui/battle_summary.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/saves/path_storage.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/players/index_lookup.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/maps/catalog.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/ui/progressbar.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/resources.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/application/launch_display.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "leaf_api_ul.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
namespace {
// Original names unknown; fields evidenced by 0x14045def0.
struct Story_Planets_UL { std::uint8_t Pad0[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; game_stl::Vector<game_stl::String> Planets; };
static_assert(offsetof(Story_Planets_UL,Name)==0x18);
static_assert(offsetof(Story_Planets_UL,Planets)==0x360);
struct Target_Link_UL { std::uint8_t Pad0[0x10]; void* Target; };
static_assert(offsetof(Target_Link_UL,Target)==0x10);
struct Target_State_UL { std::uint8_t Pad0[8]; void* Target; Target_Link_UL* Link; std::uint8_t Pad18[0x130]; void* Pending; std::uint32_t Pending_Count; std::int32_t Pending_Index; };
static_assert(offsetof(Target_State_UL,Target)==8);
static_assert(offsetof(Target_State_UL,Link)==0x10);
static_assert(offsetof(Target_State_UL,Pending)==0x148);
static_assert(offsetof(Target_State_UL,Pending_Count)==0x150);
static_assert(offsetof(Target_State_UL,Pending_Index)==0x154);
struct Target_Object_UL { std::uint8_t Pad0[0x38]; std::uint8_t Signal_Interface[0xb8]; Target_State_UL* State; };
static_assert(offsetof(Target_Object_UL,Signal_Interface)==0x38);
static_assert(offsetof(Target_Object_UL,State)==0xf0);
struct Target_Behavior_UL { void** Vtable; std::uint8_t Pad8[0x20]; Target_Object_UL* Object; };
static_assert(offsetof(Target_Behavior_UL,Vtable)==0);
static_assert(offsetof(Target_Behavior_UL,Object)==0x28);
struct Shadow_Timer_UL { std::uint8_t Pad0[0x25c]; std::uint32_t Next_Frame; };
static_assert(offsetof(Shadow_Timer_UL,Next_Frame)==0x25c);
struct Shadow_Object_UL { std::uint8_t Pad0[0xf0]; void* State; std::uint8_t PadF8[8]; Shadow_Timer_UL* Timer; std::uint8_t Pad108[0x29f]; std::uint8_t Disabled; };
static_assert(offsetof(Shadow_Object_UL,State)==0xf0);
static_assert(offsetof(Shadow_Object_UL,Timer)==0x100);
static_assert(offsetof(Shadow_Object_UL,Disabled)==0x3a7);
struct Shadow_Controller_UL { void** Vtable; std::uint8_t Pad8[0x170]; float Update_Time; float Radius; float Fade; float Interval; };
static_assert(offsetof(Shadow_Controller_UL,Vtable)==0);
static_assert(offsetof(Shadow_Controller_UL,Update_Time)==0x178);
static_assert(offsetof(Shadow_Controller_UL,Radius)==0x17c);
static_assert(offsetof(Shadow_Controller_UL,Fade)==0x180);
static_assert(offsetof(Shadow_Controller_UL,Interval)==0x184);
}
// Original function names are unknown; descriptive names below follow the recovered operations.
namespace leaf {
void Register_Hardpoint_Target_In_Range_UL() { Set_Deferred_Callback_UB(16,const_cast<char*>("Hardpoint_Target_In_Range")); }
REIMPL_REPLACE(0x14001b1c0,leaf::Register_Hardpoint_Target_In_Range_UL);
void Register_Space_Conflict_Begin_UL() { Set_Deferred_Callback_UB(0,const_cast<char*>("Space_Conflict_Begin")); }
REIMPL_REPLACE(0x14001c5f0,leaf::Register_Space_Conflict_Begin_UL);
bool Find_Nearest_Neutral_Distance_UL(void* self,void* script,double* distance) { return Find_Nearest_Matching_Distance_UD(self,script,distance,0); }
REIMPL_REPLACE(0x14072d590,leaf::Find_Nearest_Neutral_Distance_UL);
bool Read_Shadow_State_UL(void* self,void* reader,std::uint8_t* overall) {
 if(Read_Reference_State_TX(self,reader,overall)) return true;
 if(static_cast<ChunkReaderClass*>(reader)->ChunkReaderClass::Cur_Chunk_Id()!=0x10000) return false;
 *overall &= Load_State_Chunks_MH(self,reader); return true;
}
REIMPL_REPLACE(0x140680f20,leaf::Read_Shadow_State_UL);
void Replace_Story_Planet_Names_UL(void* self,const void* match,const void* replacement) {
 auto* s=static_cast<Story_Planets_UL*>(self); auto* from=static_cast<const game_stl::String*>(match); auto* to=static_cast<const game_stl::String*>(replacement);
 for(std::uint32_t i=0; i<s->Planets.size(); ++i) {
  auto* item=s->Planets.First+i;
  if(item->Size==from->Size && std::memcmp(item->c_str(),from->c_str(),item->Size)==0) {
   if(item!=to) Assign_String_TA(item,to->c_str(),to->Size);
   Story_Log_Printf_NL("EVENT %s, replacing %s with %s\015\012",s->Name.c_str(),from->c_str(),to->c_str());
  }
 }
 Replace_Story_Parameters_UC(self,match,replacement);
}
REIMPL_REPLACE(0x14045def0,leaf::Replace_Story_Planet_Names_UL);
void Clear_Deleted_Target_UL(void* self,void* object,void* target) {
 auto* s=static_cast<Target_Behavior_UL*>(self); auto* o=static_cast<Target_Object_UL*>(object);
 if(o!=s->Object) return; auto* state=o->State; if(!state) return;
 // Signature from call site 0x14056622e: rcx=self, edx=0; return ignored, slot 27.
 if(state->Target==target) reinterpret_cast<void(*)(void*,std::uint32_t)>(s->Vtable[27])(self,0);
 if(state->Pending==target) {
  Dispatch_Optional_Signal_UB(statics::Signal_Generator(),o?o->Signal_Interface:nullptr,0x29,0);
  state->Pending=nullptr; state->Pending_Count=0; state->Pending_Index=-1;
 }
 if(state->Link && state->Link->Target==target) state->Link=nullptr;
}
REIMPL_REPLACE(0x1405661f0,leaf::Clear_Deleted_Target_UL);
void Update_Shadow_Target_UL(void* self,void* object,std::uint32_t frame) {
 if(!object) return; auto* s=static_cast<Shadow_Controller_UL*>(self); auto* o=static_cast<Shadow_Object_UL*>(object);
 if(s->Update_Time>=0.0f) Update_Object_Shadow_UI(self,object);
 auto* timer=o->Timer; if(!timer) return;
 if(o->State && ::leaf::Ratio_110_At_Most_Limit_Entry(o->State)) return;
 if(o->Disabled==1 || frame<timer->Next_Frame) return;
 // 0x1408007c0 is 0.5f; the conversion is explicitly to signed 64 bits.
 timer->Next_Frame=frame+static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*s->Interval+0.5f));
 // Signatures from call sites 0x1406fbbfb/0x1406fbbea: rcx=self, rdx=object; return ignored, slots 32/33.
 if(s->Fade>0.0f || s->Radius>0.0f) reinterpret_cast<void(*)(void*,void*)>(s->Vtable[32])(self,object);
 else if(s->Fade<0.0f) reinterpret_cast<void(*)(void*,void*)>(s->Vtable[33])(self,object);
}
REIMPL_REPLACE(0x1406fbb20,leaf::Update_Shadow_Target_UL);
}

#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <intrin.h>
namespace {
// Script evaluator layouts from 0x14065e090 and 0x1407364d0.
struct Script_Environment_UL { std::uint8_t Pad0[0x50]; void* Owner; };
struct Script_Context_UL { std::uint8_t Pad0[0x58]; Script_Environment_UL* Environment; };
struct Production_Context_UL { std::uint8_t Pad0[0x38]; void* Production; };
struct Production_Owner_UL { std::uint8_t Pad0[0x50]; Production_Context_UL* Context; };
struct Production_Behavior_UL { std::uint8_t Pad0[0x28]; Production_Owner_UL* Owner; };
struct Script_Evaluator_UL { std::uint8_t Pad0[0x98]; void* Owner; Production_Behavior_UL* Behavior; };
struct Owner_Value_UL { std::uint8_t Pad0[0xc]; std::int32_t Index; };
struct Player_Record_UL { std::uint8_t Pad0[0x68]; game_stl::String* Name; };
static_assert(offsetof(Script_Environment_UL,Owner)==0x50);
static_assert(offsetof(Script_Context_UL,Environment)==0x58);
static_assert(offsetof(Production_Context_UL,Production)==0x38);
static_assert(offsetof(Production_Owner_UL,Context)==0x50);
static_assert(offsetof(Production_Behavior_UL,Owner)==0x28);
static_assert(offsetof(Script_Evaluator_UL,Owner)==0x98);
static_assert(offsetof(Script_Evaluator_UL,Behavior)==0xa0);
static_assert(offsetof(Owner_Value_UL,Index)==0xc);
static_assert(offsetof(Player_Record_UL,Name)==0x68);
void Enter_String_Static_UL(std::uintptr_t guard,std::uintptr_t destructor) {
 auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
 auto epoch=*reinterpret_cast<std::int32_t*>(tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]+0xd4);
 auto* state=reimpl::at<std::int32_t>(guard);
 if(*state<=epoch) return;
 reimpl::call<void>(0x14076a054,state);
 if(*state==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor)); reimpl::call<void>(0x140769ff4,state); }
}
void Clear_Strings_UL(game_stl::Vector<game_stl::String>* v) {
 if(v->size()) { auto* first=v->First; auto* end=v->Last; for(auto* p=first;p!=end;++p) game_stl::Tidy(p); v->Last=first; }
}
struct Grid_Record_A_UL { std::uint64_t First,Second; std::uint32_t Count; std::uint32_t Pad; };
struct Grid_Record_B_UL { std::uint64_t First; std::uint32_t Count; std::uint32_t Pad; std::uint64_t Last; };
static_assert(sizeof(Grid_Record_A_UL)==24);static_assert(sizeof(Grid_Record_B_UL)==24);
static_assert(offsetof(Grid_Record_A_UL,First)==0);static_assert(offsetof(Grid_Record_A_UL,Second)==8);static_assert(offsetof(Grid_Record_A_UL,Count)==16);
static_assert(offsetof(Grid_Record_B_UL,First)==0);static_assert(offsetof(Grid_Record_B_UL,Count)==8);static_assert(offsetof(Grid_Record_B_UL,Last)==16);
struct Grid_Storage_UL { std::uint8_t Pad0[8]; game_stl::Vector<Grid_Record_A_UL> First; std::uint32_t First_Count; std::uint32_t Pad24; game_stl::Vector<std::uint64_t> Indices; std::uint32_t Index_Count; std::uint32_t Pad44; game_stl::Vector<Grid_Record_B_UL> Second; std::uint8_t Pad60[0x104]; std::uint8_t Dirty; };
static_assert(offsetof(Grid_Storage_UL,First)==8);static_assert(offsetof(Grid_Storage_UL,First_Count)==0x20);static_assert(offsetof(Grid_Storage_UL,Indices)==0x28);static_assert(offsetof(Grid_Storage_UL,Index_Count)==0x40);static_assert(offsetof(Grid_Storage_UL,Second)==0x48);static_assert(offsetof(Grid_Storage_UL,Dirty)==0x164);
struct Edit_Display_UL { void** Vtable; };
struct Edit_Text_UL { void** Vtable; std::uint8_t Pad8[0x60]; void* Font; std::uint8_t Pad70[0x30]; float ColorA[4]; float ColorB[4]; std::uint8_t PadC0[8]; std::uint32_t Position,Previous_Position; std::uint8_t Reset_Color; std::uint8_t PadD1[3]; std::uint32_t Selection,Previous_Selection; std::uint8_t PadDC[0x24]; game_stl::WString Pending; Edit_Display_UL Display; std::uint8_t Pad128[0x38]; std::uint8_t Dirty; };
static_assert(offsetof(Edit_Text_UL,Vtable)==0);static_assert(offsetof(Edit_Text_UL,Font)==0x68);static_assert(offsetof(Edit_Text_UL,ColorA)==0xa0);static_assert(offsetof(Edit_Text_UL,ColorB)==0xb0);static_assert(offsetof(Edit_Text_UL,Position)==0xc8);static_assert(offsetof(Edit_Text_UL,Previous_Position)==0xcc);static_assert(offsetof(Edit_Text_UL,Reset_Color)==0xd0);static_assert(offsetof(Edit_Text_UL,Selection)==0xd4);static_assert(offsetof(Edit_Text_UL,Previous_Selection)==0xd8);static_assert(offsetof(Edit_Text_UL,Pending)==0x100);static_assert(offsetof(Edit_Text_UL,Display)==0x120);static_assert(offsetof(Edit_Text_UL,Dirty)==0x160);static_assert(offsetof(Edit_Display_UL,Vtable)==0);
}
namespace leaf {
bool Evaluate_Player_Name_UL(void* self,void* script,double* output) {
 auto* s=static_cast<Script_Evaluator_UL*>(self); if(!s->Owner) return false;
 
 auto* strings=(&engine::ai::Perception_Name_Scratch(0x140b39bf0)); Clear_Strings_UL(strings);
 if(!Gather_Script_Strings_TX(script,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43dec>(),strings)) return false;
 auto* owner=static_cast<Owner_Value_UL*>(Get_Cached_Owner_Value_KR(s->Owner));
 auto* record=::players::Native_Index_Lookup<Player_Record_UL*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner->Index);
 auto* name=record->Name; *output=0.0;
 auto* first=strings->First; const auto count=strings->size(); const auto capacity=name->Capacity; const auto size=name->Size;
 for(std::uint32_t i=0;i<count;++i) { auto* item=first+i; const char* text=capacity>=16?name->Pointer:name->Buffer; if(item->Size==size && std::memcmp(item->c_str(),text,item->Size)==0) { *output=1.0; break; } }
 return true;
}
REIMPL_REPLACE(0x14065e090,leaf::Evaluate_Player_Name_UL);
bool Evaluate_Production_Count_UL(void* self,void* script,double* output) {
 auto* s=static_cast<Script_Evaluator_UL*>(self); if(!s->Owner || s->Owner!=static_cast<Script_Context_UL*>(script)->Environment->Owner) return false;
 void* production=s->Behavior->Owner->Context->Production;
 
 auto* strings=(&engine::ai::Perception_Name_Scratch(0x140b3b348)); Clear_Strings_UL(strings);
 if(!Gather_Script_Strings_TX(script,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),strings)) *output=static_cast<double>(Count_Production_Types_MI(production,nullptr,-1));
 else { *output=0.0; for(std::uint32_t i=0;i<strings->size();++i) { auto* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(strings->First+i)); if(type) *output=static_cast<double>(Count_Production_Types_MI(production,type,-1))+*output; } }
 return true;
}
REIMPL_REPLACE(0x1407364d0,leaf::Evaluate_Production_Count_UL);
void Reset_Grid_Storage_UL(void* self) {
 auto* s=static_cast<Grid_Storage_UL*>(self); const std::uint32_t count=2u*(static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Height))*(static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Width));
 Reset_Spatial_Index_TY(self); s->First_Count=0; s->Index_Count=0;
 if(count<s->First.size()) s->First.Last=s->First.First+count;
 else if(count>s->First.size()) { if(count>s->First.capacity()) Grow_Zero_Record24_Vector_TD(&s->First,count); else { while(s->First.size()<count) { auto* r=s->First.Last++;r->First=0;r->Second=0;r->Count=0; } } }
 const std::uint32_t indices=count+1;
 if(indices<s->Indices.size()) s->Indices.Last=s->Indices.First+indices;
 else if(indices>s->Indices.size()) { if(indices>s->Indices.capacity()) Grow_Zero_Qwords_SW(&s->Indices,indices); else { const auto added=indices-s->Indices.size();std::memset(s->Indices.Last,0,added*8);s->Indices.Last+=added; } }
 if(count<s->Second.size()) s->Second.Last=s->Second.First+count;
 else if(count>s->Second.size()) { if(count>s->Second.capacity()) Grow_Triple_Pointers_SK(&s->Second,count); else { while(s->Second.size()<count) { auto* r=s->Second.Last++;r->First=0;r->Count=0;r->Last=0; } } }
 s->Dirty=1;
}
REIMPL_REPLACE(0x1405a3960,leaf::Reset_Grid_Storage_UL);
void Set_Edit_Text_UL(void* self,const void* text,void* source,std::uint8_t image,std::uint8_t flag) {engine::graphics::Reset_Teletype_Text(self,text,source,image,flag);}
REIMPL_REPLACE(0x140278c70,leaf::Set_Edit_Text_UL);
}

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/core/debug.hpp"
namespace {
struct Plan_Flag_UL { std::uint8_t Pad0[0x4a]; std::uint8_t Flag; };
struct Plan_Entry_UL { Plan_Flag_UL* Object; std::uint8_t Pad8[0x48]; };
struct Plan_Type_UL { std::uint8_t Pad0[0xaa]; std::uint8_t Disabled; };
struct Plan_Object_UL { std::uint8_t Pad0[0x50]; Plan_Type_UL* Type; std::uint8_t Pad58[0x78]; game_stl::Vector<void*> Groups; Plan_Entry_UL* Entries; };
struct Plan_Group_UL { std::uint8_t Pad0[0x20]; game_stl::Vector<std::int32_t> Indices; std::uint8_t Pad38[0x78]; std::uint8_t Has_Inactive,Has_Active; std::uint8_t PadB2[6]; };
static_assert(offsetof(Plan_Flag_UL,Flag)==0x4a);static_assert(sizeof(Plan_Entry_UL)==0x50);static_assert(offsetof(Plan_Entry_UL,Object)==0);static_assert(offsetof(Plan_Type_UL,Disabled)==0xaa);static_assert(offsetof(Plan_Object_UL,Type)==0x50);static_assert(offsetof(Plan_Object_UL,Groups)==0xd0);static_assert(offsetof(Plan_Object_UL,Entries)==0xe8);static_assert(offsetof(Plan_Group_UL,Indices)==0x20);static_assert(offsetof(Plan_Group_UL,Has_Inactive)==0xb0);static_assert(offsetof(Plan_Group_UL,Has_Active)==0xb1);static_assert(sizeof(Plan_Group_UL)==0xb8);
// AutoResolveClass: RTTI 0x1408755b8, destructor 0x1404910c0.
struct Resolve_Side_UL {
 void* Object0; std::uint8_t Pad8[8]; void* Object10; std::uint8_t Pad18[8]; void* Object20; void* Object28;
 game_stl::Vector<std::uint8_t[0x18]> Objects30; game_stl::Vector<void*> Objects48; void* References[9]; std::uint8_t PadA8[0x10];
};
static_assert(sizeof(Resolve_Side_UL)==0xb8);static_assert(offsetof(Resolve_Side_UL,Object0)==0);static_assert(offsetof(Resolve_Side_UL,Object10)==0x10);static_assert(offsetof(Resolve_Side_UL,Object20)==0x20);static_assert(offsetof(Resolve_Side_UL,Object28)==0x28);static_assert(offsetof(Resolve_Side_UL,Objects30)==0x30);static_assert(offsetof(Resolve_Side_UL,Objects48)==0x48);static_assert(offsetof(Resolve_Side_UL,References)==0x60);
struct Resolve_Vector_UL { game_stl::Vector<std::uint8_t[16]> Values; std::uint8_t Pad18[8]; };
static_assert(sizeof(Resolve_Vector_UL)==0x20);static_assert(offsetof(Resolve_Vector_UL,Values)==0);
struct Auto_Resolve_UL { void** Vtable; std::uint8_t Pad8[0x58]; void* Reference; game_stl::Vector<void*> Objects; std::uint8_t Pad80[0x10]; Resolve_Side_UL Sides[2]; Resolve_Vector_UL Vectors[7];game_stl::Vector<std::uint8_t[16]> Final_Vector; };
static_assert(sizeof(Auto_Resolve_UL)==0x2f8);static_assert(offsetof(Auto_Resolve_UL,Final_Vector)==0x2e0);static_assert(offsetof(Auto_Resolve_UL,Vtable)==0);static_assert(offsetof(Auto_Resolve_UL,Reference)==0x60);static_assert(offsetof(Auto_Resolve_UL,Objects)==0x68);static_assert(offsetof(Auto_Resolve_UL,Sides)==0x90);static_assert(offsetof(Auto_Resolve_UL,Vectors)==0x200);
void Release_Reference_UL(void* p) {
 // Signature from call sites 0x140491176..0x1404912d8: rcx=member, slot 1, no defined additional arguments or consumed result.
 if(p) reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[1])(p);
}
struct NAT_Array_UL { void* Vtable; void* Data; std::int32_t Count; std::int32_t Capacity; };
struct NAT_State_UL { void* Collection; NAT_Array_UL Mappings; NAT_Array_UL Ports; NAT_Array_UL Protocols; };
static_assert(sizeof(NAT_Array_UL)==24);static_assert(offsetof(NAT_Array_UL,Data)==8);static_assert(offsetof(NAT_Array_UL,Count)==16);static_assert(offsetof(NAT_State_UL,Collection)==0);static_assert(offsetof(NAT_State_UL,Mappings)==8);static_assert(offsetof(NAT_State_UL,Ports)==0x20);static_assert(offsetof(NAT_State_UL,Protocols)==0x38);
}
namespace leaf {
void Accumulate_Plan_Object_States_UL(void* self,void* object) {
 auto* s=static_cast<Plan_Object_UL*>(object); if(s->Type->Disabled) return;
 for(std::uint32_t i=0;i<s->Groups.size();++i) {
  void* group=s->Groups.First[i]; if(!group) continue;
  auto* record=*engine::ai::Selection_Cache_Buffer<Plan_Group_UL*>(engine::ai::Selection_Buffer::GoalRecords)+i; auto* indices=record->Indices.First;
  for(std::uint32_t j=0;j<record->Indices.size();++j) { auto flag=s->Entries[indices[j]].Object->Flag;record->Has_Active|=flag;record->Has_Inactive|=static_cast<std::uint8_t>(flag==0); }
  if(record->Has_Inactive) Accumulate_Weighted_Objects_UB(self,object,group,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),record);
  if(record->Has_Active) Accumulate_Weighted_Objects_UB(self,object,group,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),record);
 }
 *engine::ai::Selection_Cache_Value<bool>(engine::ai::Selection_Value::PrimaryReady)=Check_AI_Plan_Constraints_CW(object,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryWeights));
 *engine::ai::Selection_Cache_Value<bool>(engine::ai::Selection_Value::SecondaryReady)=Check_AI_Plan_Constraints_CW(object,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryWeights));
}
REIMPL_REPLACE(0x14072aad0,leaf::Accumulate_Plan_Object_States_UL);
void Destroy_AutoResolve_UL(void* self) {
 auto* s=static_cast<Auto_Resolve_UL*>(self); engine::simulation::Install_Auto_Resolve_Table(self); Reset_AutoResolve_UD(self);
 for(int i=7;i>=0;--i) { auto& v=i==7?s->Final_Vector:s->Vectors[i].Values;if(v.First) { const auto bytes=(reinterpret_cast<std::uintptr_t>(v.End)-reinterpret_cast<std::uintptr_t>(v.First))&~std::uint64_t{15};game_stl::Deallocate_Bytes(v.First,bytes);v.First=nullptr;v.Last=nullptr;v.End=nullptr; } }
 for(int i=1;i>=0;--i) { auto& side=s->Sides[i];for(int j=8;j>=0;--j) { Release_Reference_UL(side.References[j]);side.References[j]=nullptr; }
  Destroy_Reference_Vector_RI(&side.Objects48);statics::Tidy_Vector<0x18>(reinterpret_cast<std::uint8_t**>(&side.Objects30));
  Release_Reference_UL(side.Object28);side.Object28=nullptr;Release_Reference_UL(side.Object20);side.Object20=nullptr;Release_Reference_UL(side.Object10);side.Object10=nullptr;Release_Reference_UL(side.Object0);side.Object0=nullptr;
 }
 if(s->Objects.First) game_stl::Free_Storage(&s->Objects); Release_Reference_UL(s->Reference); engine::simulation::Install_Auto_Resolve_Table(self,true);
}
REIMPL_REPLACE(0x1404910c0,leaf::Destroy_AutoResolve_UL);
// Entry implemented by game/net/nat_mapping.cpp.

}

#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct Parse_Token_UL { Parse_Token_UL* Next; std::uint8_t Pad8[8]; std::uint32_t Kind; std::uint8_t Pad14[4]; game_stl::String Text; std::uint32_t Line; std::uint8_t Flag; };
struct Listbox_Record_UL { std::uint8_t Pad0[8]; std::uint32_t Line; std::uint8_t PadC[4]; game_stl::String Name; std::uint32_t Kind; std::int32_t Pixels[4]; float Normalized[4]; std::uint8_t Pad54[0x194]; };
struct Parsed_Node_UL { Parsed_Node_UL* Next; Parsed_Node_UL* Previous; void* Value; };
struct Parse_Owner_UL { std::uint8_t Pad0[0xc8]; Parsed_Node_UL* Head; std::uint64_t Size; };
static_assert(offsetof(Parse_Token_UL,Next)==0);static_assert(offsetof(Parse_Token_UL,Kind)==0x10);static_assert(offsetof(Parse_Token_UL,Text)==0x18);static_assert(offsetof(Parse_Token_UL,Line)==0x38);static_assert(offsetof(Parse_Token_UL,Flag)==0x3c);
static_assert(offsetof(Listbox_Record_UL,Line)==8);static_assert(offsetof(Listbox_Record_UL,Name)==0x10);static_assert(offsetof(Listbox_Record_UL,Kind)==0x30);static_assert(offsetof(Listbox_Record_UL,Pixels)==0x34);static_assert(offsetof(Listbox_Record_UL,Normalized)==0x44);static_assert(sizeof(Listbox_Record_UL)==0x1e8);
static_assert(offsetof(Parse_Owner_UL,Head)==0xc8);static_assert(offsetof(Parse_Owner_UL,Size)==0xd0);static_assert(offsetof(Parsed_Node_UL,Next)==0);static_assert(offsetof(Parsed_Node_UL,Previous)==8);static_assert(offsetof(Parsed_Node_UL,Value)==16);
struct Save_Record_UL { std::uint8_t Pad0[0x28]; game_stl::String Name; std::uint8_t Pad48[0x28]; };
struct Save_List_UL { void* Vtable; Save_Record_UL* Data; std::int32_t Count; };
static_assert(offsetof(Save_Record_UL,Name)==0x28);static_assert(sizeof(Save_Record_UL)==0x70);static_assert(offsetof(Save_List_UL,Data)==8);static_assert(offsetof(Save_List_UL,Count)==0x10);
}
namespace leaf {
void Parse_Listbox_UL(void* parser,void* owner,void* iterator) {
 auto** token=static_cast<Parse_Token_UL**>(iterator);auto* list=static_cast<Parse_Owner_UL*>(owner);
 game_stl::String text{};text.Capacity=15;
 auto read=[&] { auto* p=*token; if(&text!=&p->Text) Assign_String_TA(&text,p->Text.c_str(),p->Text.Size); return p->Kind; };
 read();auto* memory=game_stl::Game_New(0x1e8);auto* item=memory?static_cast<Listbox_Record_UL*>(Construct_Listbox_UA(memory)):nullptr;item->Kind=11;
 *token=(*token)->Next;read();item->Line=(*token)->Line;if(&item->Name!=&text) Assign_String_TA(&item->Name,text.c_str(),text.Size);
 *token=(*token)->Next;Parse_Rectangle_TX(parser,item->Pixels,item->Normalized,iterator,0);
 auto kind=read();if(kind-0x21u<9) while(kind-0x21u<9 || kind==7) {*token=(*token)->Next;kind=read();}
 auto* head=list->Head;
 if(list->Size==0xaaaaaaaaaaaaaaaULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
 auto* node=static_cast<Parsed_Node_UL*>(game_stl::Game_New(24));node->Value=item;++list->Size;node->Next=head;node->Previous=head->Previous;head->Previous=node;node->Previous->Next=node;
 game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1401de400,leaf::Parse_Listbox_UL);
bool Save_Game_Name_Unchanged_UL() {
 game_stl::String key;key.Pointer=static_cast<char*>(game_stl::Game_New(32));key.Size=18;key.Capacity=31;std::memcpy(key.Pointer,"IDC_SAVE_GAME_LIST",18);key.Pointer[18]=0;
 auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,&key);game_stl::Tidy(&key);
 if(index==-1 || index==engine::saves::Save_Dialog().New_Slot) return false;
 game_stl::WString edited{};edited.Capacity=7;
 key.Pointer=static_cast<char*>(game_stl::Game_New(32));key.Size=23;key.Capacity=31;std::memcpy(key.Pointer,"IDC_SAVE_GAME_NAME_EDIT",23);key.Pointer[23]=0;
 Get_Gadget_Wide_Name_TY(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,reinterpret_cast<const std::string*>(&key),&edited);game_stl::Tidy(&key);
 game_stl::WString saved;float bounds[4];Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(),&saved,index,bounds);
 bool equal=saved.Size==edited.Size;for(std::uint64_t i=0;equal && i<saved.Size;++i) equal=saved.c_str()[i]==edited.c_str()[i];game_stl::Tidy(&saved);game_stl::Tidy(&edited);return equal;
}
REIMPL_REPLACE(0x1400df590,leaf::Save_Game_Name_Unchanged_UL);
std::uint32_t Delete_Save_Game_UL(void* self,std::int32_t index) {
 const auto* slots=static_cast<const Save_List_UL*>(self);
 if(!slots||!slots->Data||index<0||index>=slots->Count)return 0;
 const auto& name=slots->Data[index].Name;
 const auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
 const auto* extension=engine::application::Startup().Save_Extension;
 if(!name.Size||!directory||!directory->Size||!extension||!*extension)return 0;

 // Use the enumerated filename, never the displayed title or a format string.
 std::string file(name.c_str(),name.Size);
 file+='.';file+=extension;
 if(file.find_first_of("\\/:*?\"<>|")!=file.npos||file.find('\0')!=file.npos)return 0;
 try {
  namespace fs=std::filesystem;
  const auto requested=fs::path(directory->c_str())/file;
  const auto path=engine::development::Write_Path(requested,false);
  if(path!=fs::absolute(requested).lexically_normal())return 0;
  return DeleteFileW(engine::development::Extended_Path(path).c_str())?1u:0u;
 }catch(const std::system_error&){return 0;}
}
REIMPL_REPLACE(0x1400545f0,leaf::Delete_Save_Game_UL);
}

#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include <limits>
namespace {
// A 0x68-byte key/list record; its named members are handled by 0x1404b3b90 / 0x1404b3e40.
struct Key_List_Record_UL { std::uint8_t Storage[0x68]; };
static_assert(sizeof(Key_List_Record_UL)==0x68);
struct Multi_List_UL { void* Vtable; void* Link; void* First; void* Last; std::uint64_t Field20,Field28; std::uint32_t Count,Enabled; std::int32_t Tag; std::uint32_t Pad3C; void* Owner; };
static_assert(sizeof(Multi_List_UL)==0x48);static_assert(offsetof(Multi_List_UL,Vtable)==0);static_assert(offsetof(Multi_List_UL,Link)==8);static_assert(offsetof(Multi_List_UL,First)==0x10);static_assert(offsetof(Multi_List_UL,Last)==0x18);static_assert(offsetof(Multi_List_UL,Field20)==0x20);static_assert(offsetof(Multi_List_UL,Field28)==0x28);static_assert(offsetof(Multi_List_UL,Count)==0x30);static_assert(offsetof(Multi_List_UL,Enabled)==0x34);static_assert(offsetof(Multi_List_UL,Tag)==0x38);static_assert(offsetof(Multi_List_UL,Owner)==0x40);
#pragma pack(push,4)
struct Terrain_Shadow_UL { std::uint32_t Id; std::uint64_t Value; std::int32_t Index; std::uint32_t Count; std::int32_t Other_Index; std::uint32_t Other_Count; std::uint8_t Pad1C[4]; Multi_List_UL Blobs; void* Begin; void* End; void* Capacity; };
#pragma pack(pop)
static_assert(sizeof(Terrain_Shadow_UL)==0x80);static_assert(offsetof(Terrain_Shadow_UL,Id)==0);static_assert(offsetof(Terrain_Shadow_UL,Value)==4);static_assert(offsetof(Terrain_Shadow_UL,Index)==0xc);static_assert(offsetof(Terrain_Shadow_UL,Count)==0x10);static_assert(offsetof(Terrain_Shadow_UL,Other_Index)==0x14);static_assert(offsetof(Terrain_Shadow_UL,Other_Count)==0x18);static_assert(offsetof(Terrain_Shadow_UL,Blobs)==0x20);static_assert(offsetof(Terrain_Shadow_UL,Begin)==0x68);static_assert(offsetof(Terrain_Shadow_UL,End)==0x70);static_assert(offsetof(Terrain_Shadow_UL,Capacity)==0x78);
struct Terrain_Array_UL { void* Vtable; Terrain_Shadow_UL* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Terrain_Array_UL,Data)==8);static_assert(offsetof(Terrain_Array_UL,Count)==0x10);static_assert(offsetof(Terrain_Array_UL,Capacity)==0x14);
void Initialize_Multi_List_UL(Multi_List_UL* s,std::uintptr_t table) { s->Count=0;s->Last=nullptr;s->First=nullptr;s->Field20=0;s->First=&s->Link;s->Field20=0;s->Last=nullptr;s->Field28=0;s->Enabled=1;s->Tag=-999;s->Owner=nullptr;s->Link=&s->Link;reimpl::use_original_vtable(s,table); }
Terrain_Shadow_UL* Allocate_Terrain_UL(std::uint64_t count) {
 constexpr auto max=std::numeric_limits<std::uint64_t>::max();const auto bytes=count>max/128?max:count*128;const auto total=bytes>max-8?max:bytes+8;
 auto* storage=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,total));if(!storage)return nullptr;*storage=count;auto* data=reinterpret_cast<Terrain_Shadow_UL*>(storage+1);
 for(std::uint64_t i=0;i<count;++i) {auto* r=data+i;r->Id=0;r->Value=0;r->Index=-1;r->Count=0;r->Other_Index=-1;r->Other_Count=0;Initialize_Multi_List_UL(&r->Blobs,0x140818ef0);r->Begin=nullptr;r->End=nullptr;r->Capacity=nullptr;void* tail=nullptr;while(reimpl::original<void*(*)(void*)>(0x14012ef50)(&r->Blobs)) {void* out;leaf::Take_First_Membership(&r->Blobs,&out);tail=r->Begin;}r->End=tail;}
 return data;
}
}
namespace leaf {
void* Insert_Key_List_Record_UL(void* self,void* position,const void* value) {
 auto* v=static_cast<game_stl::Vector<Key_List_Record_UL>*>(self);auto* where=static_cast<Key_List_Record_UL*>(position);auto index=where-v->First;const auto size=v->size();constexpr std::uint64_t limit=0x276276276276276;
 if(size==limit) Throw_Container_Length_RX();const auto oldcap=v->capacity();if(oldcap>limit-(oldcap>>1)) Throw_Bad_Array_New_Length_Entry();auto capacity=oldcap+(oldcap>>1);if(capacity<size+1)capacity=size+1;if(capacity>limit)Throw_Bad_Array_New_Length_Entry();
 auto* data=static_cast<Key_List_Record_UL*>(game_stl::Allocate_Bytes(capacity*0x68));auto* inserted=data+index;auto* constructed_begin=inserted+1;auto* constructed_end=inserted+1;
 // Outer exception handler 0x1407e3e50 destroys its constructed range, frees storage, and rethrows.
 try {
  Construct_Key_List_Copy_TZ(inserted,value);constructed_begin=inserted;
  auto copy_range=[&](Key_List_Record_UL* first,Key_List_Record_UL* last,Key_List_Record_UL* out) {
   auto* current=out;
   try {for(;first!=last;++first,++current)Construct_Key_List_Copy_TZ(current,first);}
   catch(...) {for(auto* p=out;p!=current;++p)Destroy_List_Record_KL(p);throw;}
  };
  if(where==v->Last) {copy_range(v->First,v->Last,data);}
  else {copy_range(v->First,where,data);constructed_begin=data;copy_range(where,v->Last,inserted+1);}
 } catch(...) { for(auto* p=constructed_begin;p!=constructed_end;++p)Destroy_List_Record_KL(p);game_stl::Deallocate_Bytes(data,capacity*0x68);throw; }
 if(v->First) {auto* last=v->Last;for(auto* p=v->First;p!=last;++p)Destroy_List_Record_KL(p);game_stl::Deallocate_Bytes(v->First,v->capacity()*0x68);}
 v->First=data;v->Last=data+size+1;v->End=data+capacity;return inserted;
}
REIMPL_REPLACE(0x1403c4b00,leaf::Insert_Key_List_Record_UL);
void Resize_Terrain_Shadows_UL(void* self,std::uint32_t count,std::uint8_t set_count,std::uint8_t preserve) {
 auto* s=static_cast<Terrain_Array_UL*>(self);
 if(!count) reimpl::original<void(*)(void*)>(0x140138f30)(self);
 else {
  const auto signed_count=static_cast<std::int32_t>(count);const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(signed_count));auto* old=s->Data;Terrain_Shadow_UL* data;
  if(s->Capacity&0x80000000u) {auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();if(old)data=static_cast<Terrain_Shadow_UL*>((*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,n*128));else data=static_cast<Terrain_Shadow_UL*>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,n*128));}
  else {data=Allocate_Terrain_UL(n);if(old) {if(preserve) {auto cap=static_cast<std::int32_t>(s->Capacity<<1)>>1;auto copies=signed_count<cap?signed_count:cap;for(std::int32_t i=0;i<copies;++i) reimpl::original<void*(*)(void*,void*)>(0x140138820)(data+i,s->Data+i);}if(s->Data)Delete_Terrain_Shadow_UB(s->Data,3);}}
  s->Data=data;s->Capacity=(s->Capacity&0x80000000u)|(count&0x7fffffffu);if(!old)s->Count=0;else if(s->Count>signed_count)s->Count=signed_count;
 }
 if(set_count)s->Count=static_cast<std::int32_t>(s->Capacity<<1)>>1;
}
REIMPL_REPLACE(0x140139f20,leaf::Resize_Terrain_Shadows_UL);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/net/bit_stream.hpp"
namespace {
struct Lobby_Map_UL { std::uint8_t Pad0[0x1d0]; game_stl::String Name,Display; std::int32_t Mode; std::uint32_t Crc; std::uint8_t Pad218[8]; std::uint32_t Kind; };
struct Map_Record_UL { game_stl::String Name; std::uint8_t Pad20[0x20];game_stl::WString Display;std::uint8_t Pad60[0x4c];std::uint32_t Kind;std::uint8_t PadB0[4];std::uint8_t Has_Display; };
static_assert(offsetof(Lobby_Map_UL,Name)==0x1d0);static_assert(offsetof(Lobby_Map_UL,Display)==0x1f0);static_assert(offsetof(Lobby_Map_UL,Mode)==0x210);static_assert(offsetof(Lobby_Map_UL,Crc)==0x214);static_assert(offsetof(Lobby_Map_UL,Kind)==0x220);static_assert(offsetof(Map_Record_UL,Name)==0);static_assert(offsetof(Map_Record_UL,Display)==0x40);static_assert(offsetof(Map_Record_UL,Kind)==0xac);static_assert(offsetof(Map_Record_UL,Has_Display)==0xb4);
struct Draw_Text_Owner_UL { std::uint8_t Pad0[8];void* Source;std::uint8_t Pad10[0x84];std::uint32_t Maximum;std::uint8_t Pad98[8];void** Items;std::uint8_t PadA8[0x10];float Row_Height; };
static_assert(offsetof(Draw_Text_Owner_UL,Source)==8);static_assert(offsetof(Draw_Text_Owner_UL,Maximum)==0x94);static_assert(offsetof(Draw_Text_Owner_UL,Items)==0xa0);static_assert(offsetof(Draw_Text_Owner_UL,Row_Height)==0xb8);
struct Compress_Target_UL {std::uint32_t Type;};
struct Compress_Stream_UL {void** Vtable;};
struct Compress_State_UL {Compress_Target_UL* Target;std::uint8_t Pad8[8];std::uint32_t Buffer_Size,Size,Original_Size;std::uint8_t Pad1C[4];void* Buffer;std::uint8_t Pad28[8];std::uint32_t Position;std::uint8_t Compressed,Disabled;std::uint8_t Pad36[2];game_stl::String Name;Compress_Stream_UL Stream;};
static_assert(offsetof(Compress_Target_UL,Type)==0);static_assert(offsetof(Compress_Stream_UL,Vtable)==0);static_assert(offsetof(Compress_State_UL,Target)==0);static_assert(offsetof(Compress_State_UL,Buffer_Size)==0x10);static_assert(offsetof(Compress_State_UL,Size)==0x14);static_assert(offsetof(Compress_State_UL,Original_Size)==0x18);static_assert(offsetof(Compress_State_UL,Buffer)==0x20);static_assert(offsetof(Compress_State_UL,Position)==0x30);static_assert(offsetof(Compress_State_UL,Compressed)==0x34);static_assert(offsetof(Compress_State_UL,Disabled)==0x35);static_assert(offsetof(Compress_State_UL,Name)==0x38);static_assert(offsetof(Compress_State_UL,Stream)==0x58);
}
namespace leaf {
void Set_Lobby_Map_UL(void* self,const void* name) {
 auto* s=static_cast<Lobby_Map_UL*>(self);auto* text=static_cast<const game_stl::String*>(name);
 Debug_Printf("%s -- New map: %s\012",reimpl::at<const char>(0x140803c80),text->c_str());
 if(s->Mode==1) {
  game_stl::Vector<game_stl::String*> maps{};Collect_Selected_Objects_UC(engine::resources::Campaigns(),&maps,1,1);auto* data=maps.First;const auto count=maps.size();const auto size=text->Size;
  for(std::uint64_t i=0;i<count;++i) {auto* item=data[i];if(size==item->Size && std::memcmp(text->c_str(),item->c_str(),size)==0) {s->Kind=2;if(&s->Name!=item) {Assign_String_TA(&s->Name,item->c_str(),item->Size);data=maps.First;}Update_Sum_Of_Spans_Div_472(self);break;}}
  if(data)game_stl::Deallocate_Bytes(data,(reinterpret_cast<std::uintptr_t>(maps.End)-reinterpret_cast<std::uintptr_t>(data))&~std::uint64_t{7});
 } else {
  auto* record=static_cast<Map_Record_UL*>(Find_Named_Record_KL(engine::maps::Get(),name));if(!record)return;s->Kind=record->Kind;
  if(&s->Name!=&record->Name)Assign_String_TA(&s->Name,record->Name.c_str(),record->Name.Size);
  if(record->Has_Display) {game_stl::String display;Construct_Utf8_From_Wide_BV(&display,record->Display.c_str());Move_Assign_String_KX_Entry(&s->Display,&display);game_stl::Tidy(&display);s->Crc=Cached_File_Crc_KL(engine::maps::Get(),record);}
  Update_Sum_Of_Spans_Div_472(self);
 }
}
REIMPL_REPLACE(0x140070f70,leaf::Set_Lobby_Map_UL);
void Replace_Draw_Text_UL(void* self,const void* text,std::int32_t index) {
 engine::console::Replace_Line(self,text,index);
}
REIMPL_REPLACE(0x14007ec00,leaf::Replace_Draw_Text_UL);
bool Compress_And_Send_UL(void* self,const void* name) {
 auto* s=static_cast<Compress_State_UL*>(self);if(s->Compressed || s->Disabled || s->Target->Type!=4)return false;auto* stream=&s->Stream;
 // Signatures from 0x14022ed81 (rcx,rdx,r8d,r9d,stack byte), 0x14022ed90 (eax result), 0x14022edaf (rcx,rdx,r8d; r9=vtable scratch), close slots at 0x14022edf6/0x14022ee57.
 if(!reinterpret_cast<bool(*)(void*,const void*,std::uint32_t,std::uint32_t,std::uint8_t)>(stream->Vtable[3])(stream,name,0,0,0))return false;
 s->Size=reinterpret_cast<std::uint32_t(*)(void*)>(stream->Vtable[9])(stream);
 void* plain=reimpl::call<void*>(0x140769c9c,static_cast<std::uint64_t>(s->Size));reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(stream->Vtable[5])(stream,plain,s->Size);
 auto doubled=s->Size*2u;void* compressed=reimpl::call<void*>(0x140769c9c,static_cast<std::uint64_t>(doubled));std::uint32_t length=doubled;
 auto status=reimpl::original<std::uint64_t(*)(void*,std::uint32_t*,void*,std::uint32_t,std::int32_t)>(0x1407a1470)(compressed,&length,plain,s->Size,9);
 game_stl::Game_Delete(plain,0);reinterpret_cast<void(*)(void*)>(stream->Vtable[4])(stream);
 if(static_cast<std::int32_t>(status)!=0) {game_stl::Game_Delete(compressed,0);return false;}
 s->Original_Size=s->Size;s->Size=length;if(!length)return false;s->Compressed=1;s->Buffer_Size=length;Assign_String_UA(&s->Name,name);s->Position=0;s->Buffer=compressed;reinterpret_cast<void(*)(void*)>(stream->Vtable[4])(stream);
 void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet)return false;
 // Signature from call site 0x14022ee76: rcx=packet, slot 0, result ignored.
 reinterpret_cast<void(*)(void*)>((*static_cast<void***>(packet))[0])(packet);
 net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::FileTransfer),packet);
 auto* bits=static_cast<BitStreamClass*>(packet);bits->BitStreamClass::Write_Bits(s->Original_Size,32);bits->BitStreamClass::Write_Bits(s->Size,32);bits->BitStreamClass::Write_String(*reinterpret_cast<std::string*>(&s->Name));
 return leaf::Query_Connection_Reliable(s->Target,packet,nullptr);
}
REIMPL_REPLACE(0x14022ed30,leaf::Compress_And_Send_UL);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
namespace {
struct Battle_Unit_Type_UL {std::uint8_t Pad0[0x140];game_stl::WString Name;std::uint8_t Pad160[0x16c0];game_stl::String Image;};
struct Battle_Unit_Node_UL {Battle_Unit_Node_UL* Left;Battle_Unit_Node_UL* Parent;Battle_Unit_Node_UL* Right;std::uint8_t Color,Nil;std::uint8_t Pad1A[6];Battle_Unit_Type_UL* Type;std::int32_t Count;};
static_assert(offsetof(Battle_Unit_Type_UL,Name)==0x140);static_assert(offsetof(Battle_Unit_Type_UL,Image)==0x1820);static_assert(offsetof(Battle_Unit_Node_UL,Left)==0);static_assert(offsetof(Battle_Unit_Node_UL,Parent)==8);static_assert(offsetof(Battle_Unit_Node_UL,Right)==0x10);static_assert(offsetof(Battle_Unit_Node_UL,Nil)==0x19);static_assert(offsetof(Battle_Unit_Node_UL,Type)==0x20);static_assert(offsetof(Battle_Unit_Node_UL,Count)==0x28);
Battle_Unit_Node_UL* Next_Battle_Unit_UL(Battle_Unit_Node_UL* node) {if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil)node=node->Left;}else{auto* p=node->Parent;while(!p->Nil && node==p->Right){node=p;p=p->Parent;}node=p;}return node;}
struct Mod_Record_UL {std::uint8_t Pad0[0x20];game_stl::String Name;std::uint64_t Id;std::uint8_t Pad48[0x18];};
struct Mod_Manager_UL {std::uint8_t Pad0[0x328];game_stl::Vector<Mod_Record_UL> Mods;};
struct IPC_Mapping_UL {void* View;void* Handle;std::uint64_t Size;};
static_assert(sizeof(Mod_Record_UL)==0x60);static_assert(offsetof(Mod_Record_UL,Name)==0x20);static_assert(offsetof(Mod_Record_UL,Id)==0x40);static_assert(offsetof(Mod_Manager_UL,Mods)==0x328);static_assert(offsetof(IPC_Mapping_UL,View)==0);static_assert(offsetof(IPC_Mapping_UL,Handle)==8);static_assert(offsetof(IPC_Mapping_UL,Size)==16);
void Disable_Mod_Buttons_UL() {for(auto va:{std::uintptr_t{0x1407ffb70},std::uintptr_t{0x1407ffb88}}){game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Capacity=31;name.Size=va==0x1407ffb70?19:22;std::memcpy(name.Pointer,reimpl::at<const char>(va),name.Size+1);leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf094),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);}}
bool Send_Mod_Relaunch_UL(const game_stl::String* mod,std::uint64_t id,bool steam) {
 game_stl::String message{};message.Capacity=15;auto pid=(*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentProcessId))();leaf::Format_String_UA(&message,"PGCC_%d",pid);
 IPC_Mapping_UL ipc{nullptr,reinterpret_cast<void*>(~std::uintptr_t{0}),0};bool sent=false;
 if(leaf::Create_IPC_Mapping_PO(message.c_str(),&ipc,0x1000)) {if(steam)leaf::Format_String_UA(&message,"RELAUNCH STEAMMOD=%lld",id);else leaf::Format_String_UA(&message,"RELAUNCH MODPATH=Mods/%s",mod->c_str());auto written=leaf::Write_Shared_Ring_CN(&ipc,message.c_str(),static_cast<std::uint32_t>(message.Size)+1,0xffffffffu);leaf::Close_Shared_Memory_CN(&ipc);sent=static_cast<std::uint64_t>(static_cast<std::uint32_t>(written))==message.Size+1;}
 if(ipc.Handle!=reinterpret_cast<void*>(~std::uintptr_t{0}))(*reimpl::at<int(*)(void*)>(reimpl::Import::KERNEL32_CloseHandle))(ipc.Handle);ipc.Handle=reinterpret_cast<void*>(~std::uintptr_t{0});game_stl::Tidy(&message);return sent;
}
}
namespace leaf {
void Refresh_Battle_Units_UL() {
 for(int side=0;side<2;++side){auto* head=static_cast<Battle_Unit_Node_UL*>(engine::ui::Battle_Summary_Lists().Trees[side].Head);auto* node=head->Left;const auto skip=engine::ui::Battle_Summary_Lists().Offset[side];for(std::int32_t j=0;j<skip;++j)if(node!=head)node=Next_Battle_Unit_UL(node);
  for(std::uint32_t i=0;i<12;++i){game_stl::String key{};key.Capacity=15;Format_String_UA(&key,(side?"IDC_ENEMY_UNIT%d":"IDC_YOUR_UNIT%d"),i);auto* stdkey=reinterpret_cast<const std::string*>(&key);void* dialog=engine::ui::Primary_GUI_Field<void,0>();auto id=[&]{return engine::ui::Battle_End().Dialog;};
   if(node==head){
    engine::ui::Clear_Named_Custom_Image_Tint(dialog,id(),stdkey);game_stl::WString empty{};empty.Capacity=7;Assign_Wide_Text_TC(&empty,L"",0);engine::ui::Set_Named_Custom_Image_Caption(dialog,id(),&key,&empty);game_stl::Tidy(&empty);
    Set_Gadget_Visible_NY(dialog,id(),stdkey,0);Format_String_UA(&key,(side?"IDC_ENEMY_UNIT_NAME%d":"IDC_YOUR_UNIT_NAME%d"),i);game_stl::WString blank{};blank.Capacity=7;Assign_Wide_Text_TC(&blank,L"",0);Set_Gadget_Text_NY(dialog,id(),stdkey,&blank);game_stl::Tidy(&blank);
   }else{
    auto* type=node->Type;game_stl::String image;Copy_String_Construct(&image,&type->Image);float color[4];auto* rgba=engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,255);Set_Gadget_Image_By_Name_BS(dialog,id(),stdkey,reinterpret_cast<const std::string*>(&image),rgba,2,1);game_stl::Tidy(&image);
    engine::ui::Clear_Named_Custom_Image_Border_Color(dialog,id(),stdkey);Named_Control_Slot11_RA(dialog,id(),stdkey);Set_Gadget_Visible_NY(dialog,id(),stdkey,1);
    if(engine::development::Trace_Battle_Scoring())
     std::fprintf(stderr,"Fork scoring icon: side=%d slot=%u count=%d type=%s\n",side,i,node->Count,engine::development::Scoring_Type_Name(type));
    const auto count=node->Count;game_stl::WString label{};label.Capacity=7;Assign_Wide_Text_TC(&label,L"",0);if(count>1)Format_Wide_String_TZ(&label,L"x%d",count);engine::ui::Set_Named_Custom_Image_Caption(dialog,id(),&key,&label);
    Format_String_UA(&key,(side?"IDC_ENEMY_UNIT_NAME%d":"IDC_YOUR_UNIT_NAME%d"),i);Set_Gadget_Text_NY(dialog,id(),stdkey,&type->Name);node=Next_Battle_Unit_UL(node);game_stl::Tidy(&label);
   }game_stl::Tidy(&key);
  }
 }
}
REIMPL_REPLACE(0x14008b840,leaf::Refresh_Battle_Units_UL);
bool Launch_Selected_Mod_UL() {
 game_stl::String key{};key.Capacity=15;key.Size=13;std::memcpy(key.Buffer,"IDC_MODS_LIST\000",14);auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf094),&key);game_stl::Tidy(&key);if(index<0)return false;
 if(index<0x800){game_stl::Vector<game_stl::String> mods{};Enumerate_Mod_Directories_CW(reinterpret_cast<std::vector<std::string>*>(&mods));bool sent=false;if(index<static_cast<std::int32_t>(mods.size())) {Disable_Mod_Buttons_UL();auto* mod=mods.First+index;Debug_Printf("%s -- Launching Mod: %s\012",reimpl::at<const char>(0x1407ffba0),mod->c_str());sent=Send_Mod_Relaunch_UL(mod,0,false);}if(mods.First){for(auto* p=mods.First;p!=mods.Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(&mods);}return sent;}
 index-=0x800;auto* manager=static_cast<Mod_Manager_UL*>(static_cast<void*>(engine::steam::Get_Lobby()));if(index>=static_cast<std::int32_t>(manager->Mods.size()))return false;manager=static_cast<Mod_Manager_UL*>(static_cast<void*>(engine::steam::Get_Lobby()));auto* mod=static_cast<Mod_Record_UL*>(Vector96_At_TD(&manager->Mods,static_cast<std::uint64_t>(index)));Disable_Mod_Buttons_UL();Debug_Printf("%s -- Launching Steam Mod: %s\012",reimpl::at<const char>(0x1407ffc08),mod->Name.c_str());return Send_Mod_Relaunch_UL(nullptr,mod->Id,true);
}
REIMPL_REPLACE(0x1400248b0,leaf::Launch_Selected_Mod_UL);
}

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
namespace {
struct Firewall_State_UL {std::uint8_t Pad0[0x50];void* Manager;std::uint8_t Pad58[8];void* Profile;std::uint8_t Pad68[8];NAT_Array_UL Ports,Protocols;};
static_assert(offsetof(Firewall_State_UL,Manager)==0x50);static_assert(offsetof(Firewall_State_UL,Profile)==0x60);static_assert(offsetof(Firewall_State_UL,Ports)==0x70);static_assert(offsetof(Firewall_State_UL,Protocols)==0x88);
// IUnknown Release, COM slot 2; signatures from calls 0x140223622, 0x14022362d, 0x1402236fe, 0x140223709, 0x14022373d, 0x140223748: only rcx defined.
void Release_COM_UL(void* p) {reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[2])(p);}
struct Internet_Player_UL {std::uint8_t Record[0x1d8];};
struct Internet_Player_Source_UL {std::uint8_t Pad0[0x2d0];game_stl::Vector<Internet_Player_UL> Players;};
static_assert(offsetof(Internet_Player_Source_UL,Players)==0x2d0);static_assert(sizeof(Internet_Player_UL)==0x1d8);
void Free_Internet_Array_UL(NAT_Array_UL* s) {if(!s->Data)return;if(static_cast<std::uint32_t>(s->Capacity)&0x80000000u){auto* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,s->Data);}else leaf::Delete_Internet_Player_PC(s->Data,3);s->Data=nullptr;s->Count=0;s->Capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Capacity)&0x80000000u);}
Internet_Player_UL* Allocate_Internet_Array_UL(std::uint64_t count) {const auto bytes=count>(~std::uint64_t{0}-8)/0x1d8?~std::uint64_t{0}:count*0x1d8+8;auto* storage=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,bytes));if(!storage)return nullptr;*storage=count;auto* data=reinterpret_cast<Internet_Player_UL*>(storage+1);for(std::uint64_t i=0;i<count;++i)leaf::Construct_Internet_Player_UB(data+i);return data;}
}
namespace leaf {
// Entry implemented by game/net/firewall.cpp.

void* Copy_Internet_Players_UL(void* self) {
 Enter_String_Static_UL(0x140a61bbc,0x1407e7ba0);auto* s=reimpl::at<NAT_Array_UL>(0x140a10ef8);Free_Internet_Array_UL(s);auto* source=static_cast<Internet_Player_Source_UL*>(self);
 for(auto* item=source->Players.First;item!=source->Players.Last;++item){auto index=static_cast<std::uint32_t>(s->Count);const auto cap=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Capacity)<<1)>>1;
  if(static_cast<std::int32_t>(index)>=cap){auto growth=cap/10;if(growth<10)growth=10;const auto newcap=static_cast<std::uint32_t>(cap)+static_cast<std::uint32_t>(growth);
   if(!newcap){Free_Internet_Array_UL(s);index=static_cast<std::uint32_t>(s->Count);}
   else {auto* old=s->Data;Internet_Player_UL* data;const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(newcap)));
    if(static_cast<std::uint32_t>(s->Capacity)&0x80000000u){auto* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();if(old)data=static_cast<Internet_Player_UL*>((*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,n*0x1d8));else data=static_cast<Internet_Player_UL*>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,n*0x1d8));}
    else {data=Allocate_Internet_Array_UL(n);if(old){const auto copies=static_cast<std::int32_t>(newcap)<cap?static_cast<std::int32_t>(newcap):cap;for(std::int32_t i=0;i<copies;++i)Assign_Configuration_TR(data+i,static_cast<Internet_Player_UL*>(s->Data)+i);if(s->Data)Delete_Internet_Player_PC(s->Data,3);}}
    s->Capacity=static_cast<std::int32_t>((static_cast<std::uint32_t>(s->Capacity)&0x80000000u)|(newcap&0x7fffffffu));s->Data=data;index=old?(s->Count<static_cast<std::int32_t>(newcap)?static_cast<std::uint32_t>(s->Count):newcap):0;
   }
  }
  s->Count=static_cast<std::int32_t>(index+1);Assign_Configuration_TR(static_cast<Internet_Player_UL*>(s->Data)+static_cast<std::int32_t>(index),item);
 }return s;
}
REIMPL_REPLACE(0x14006f070,leaf::Copy_Internet_Players_UL);
}

#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Render_Batch_UL {void* Texture;std::uint32_t Effect;std::uint32_t PadC;void* Stream_Effect;};
static_assert(offsetof(Render_Batch_UL,Texture)==0);static_assert(offsetof(Render_Batch_UL,Effect)==8);static_assert(offsetof(Render_Batch_UL,Stream_Effect)==0x10);
}
namespace leaf {
void Flush_Render_Batches_UL(void*,std::int32_t buffer){auto* v=engine::graphics::Blob_Queue<game_stl::Vector<void*>>();const auto count=static_cast<std::int32_t>(v->size());if(!count || !engine::graphics::Blob_State().Buckets)return;auto first=static_cast<std::uint32_t>(engine::graphics::Blob_State().First_Vertex);
 if(buffer<0 || static_cast<std::int32_t>(first)<0){Resize_Qwords_Zero_TY(v,0);engine::graphics::Blob_State().First_Vertex=-1;engine::graphics::Blob_State().Task=nullptr;return;}
 std::uint32_t matrix[12];std::memcpy(matrix,engine::math::Identity_Affine_Data<0>(),48);Set_Matrix_And_Enable_SQ(matrix);
 for(std::int32_t i=0;i<engine::graphics::Blob_State().Bucket_Count;++i){auto* lists=static_cast<game_stl::Vector<void*>*>(engine::graphics::Blob_State().Buckets);const auto n=static_cast<std::uint32_t>(lists[i].size());if(!n)continue;auto* batch=reinterpret_cast<Render_Batch_UL*(*)(void*,std::int32_t)>(&engine::graphics::Shadow_Resource_At)(engine::graphics::Shadow_Resources(),i);if(!batch)return;const auto vertices=n*4;
  if(batch->Stream_Effect)Draw_Stream_Passes_SU(buffer,first,-1,0,vertices,n,4,batch->Stream_Effect);
  else {reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,batch->Texture,1,1);Draw_Buffer_Primitives_SO(buffer,first,-1,0,vertices,n,4,batch->Effect,0,0);}first+=vertices;
 }
 if(count>0)std::memset(v->First,0,static_cast<std::uint64_t>(count)*8);Resize_Qwords_Zero_TY(v,0);engine::graphics::Blob_State().First_Vertex=-1;engine::graphics::Blob_State().Task=nullptr;
 for(std::int32_t i=0;i<engine::graphics::Blob_State().Bucket_Count;++i){auto* lists=static_cast<game_stl::Vector<void*>*>(engine::graphics::Blob_State().Buckets);if(lists[i].size())lists[i].Last=lists[i].First;}
}
REIMPL_REPLACE(0x14013aaa0,leaf::Flush_Render_Batches_UL);


}

#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include <xmmintrin.h>
namespace {
struct Sky_Mode_UL {void** Vtable;std::uint8_t Pad8[0x330];void* Scene;};
struct Sky_Player_UL {std::uint8_t Pad0[0x68];void* Type;};
struct Sky_Type_UL {std::uint8_t Pad0[0x2d00];game_stl::String Image;float Color[4];};
struct Sky_Shadow_UL {std::uint8_t Pad0[0x94];std::uint8_t Visible;std::uint8_t Pad95[0x1b];float Opacity;std::uint8_t PadB4[4];float Color[4];std::uint8_t PadC8[0x18];std::uint32_t Image;};
struct Sky_Blob_UL {std::uint8_t Pad0[0xcc];std::uint8_t Visible;std::uint8_t PadCD[0x4b];float Opacity;float Color[4];std::uint32_t Image;};
struct Sky_Owner_UL {std::uint8_t Pad0[0x850];Sky_Shadow_UL* Shadow;Sky_Blob_UL* Blob;std::uint8_t Pad860[0xf4];float Scale;};
static_assert(offsetof(Sky_Mode_UL,Vtable)==0);static_assert(offsetof(Sky_Mode_UL,Scene)==0x338);static_assert(offsetof(Sky_Player_UL,Type)==0x68);static_assert(offsetof(Sky_Type_UL,Image)==0x2d00);static_assert(offsetof(Sky_Type_UL,Color)==0x2d20);static_assert(offsetof(Sky_Shadow_UL,Visible)==0x94);static_assert(offsetof(Sky_Shadow_UL,Opacity)==0xb0);static_assert(offsetof(Sky_Shadow_UL,Color)==0xb8);static_assert(offsetof(Sky_Shadow_UL,Image)==0xe0);static_assert(offsetof(Sky_Blob_UL,Visible)==0xcc);static_assert(offsetof(Sky_Blob_UL,Opacity)==0x118);static_assert(offsetof(Sky_Blob_UL,Color)==0x11c);static_assert(offsetof(Sky_Blob_UL,Image)==0x12c);static_assert(offsetof(Sky_Owner_UL,Shadow)==0x850);static_assert(offsetof(Sky_Owner_UL,Blob)==0x858);static_assert(offsetof(Sky_Owner_UL,Scale)==0x954);
// Signatures from 0x140035817/0x14003582c/0x1400358b3/0x140035a01/0x140035a16/0x140035aa9: only rcx defined, return ignored, slots 1 release / 0 retain.
void Sky_Reference_UL(void* p,std::size_t slot){reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[slot])(p);}
struct Texture_Rect_UL {std::uint8_t Record[0x90];};
struct Tiled_Parent_UL {std::uint8_t Pad0[0xb8];float Position[2];};
struct Tiled_Control_UL {std::uint8_t Pad0[0x10];game_stl::String Name;std::uint8_t Pad30[0x14];float Position[2],Width;std::uint8_t Pad50[0x30];Tiled_Parent_UL* Parent;std::uint8_t Pad88[0x18];Texture_Rect_UL Left,Right;game_stl::Vector<Texture_Rect_UL> Tiles;std::uint32_t Tile_Rect[4],Other_Rect[4];std::uint8_t Enabled;};
static_assert(sizeof(Texture_Rect_UL)==0x90);static_assert(offsetof(Tiled_Parent_UL,Position)==0xb8);static_assert(offsetof(Tiled_Control_UL,Name)==0x10);static_assert(offsetof(Tiled_Control_UL,Position)==0x44);static_assert(offsetof(Tiled_Control_UL,Width)==0x4c);static_assert(offsetof(Tiled_Control_UL,Parent)==0x80);static_assert(offsetof(Tiled_Control_UL,Left)==0xa0);static_assert(offsetof(Tiled_Control_UL,Right)==0x130);static_assert(offsetof(Tiled_Control_UL,Tiles)==0x1c0);static_assert(offsetof(Tiled_Control_UL,Tile_Rect)==0x1d8);static_assert(offsetof(Tiled_Control_UL,Other_Rect)==0x1e8);static_assert(offsetof(Tiled_Control_UL,Enabled)==0x1f8);
}
namespace leaf {
void Create_Player_Sky_UL(void* self){auto* s=static_cast<Sky_Owner_UL*>(self);if(s->Shadow || s->Scale<=0.0f)return;auto* mode=*engine::modes::Manager_Field<Sky_Mode_UL*,0x38>();auto kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 // Signature from call sites 0x1400356f8/0x14003590f: rcx mode, eax result, slot 28.
 if(mode){kind=reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode);mode=*engine::modes::Manager_Field<Sky_Mode_UL*,0x38>();}
 if(kind==1){if(!mode || !mode->Scene || s->Shadow)return;auto* scene=mode->Scene;auto* player=static_cast<Sky_Player_UL*>(Current_Pointer(::players::Primary_Field<void>()));auto* type=static_cast<Sky_Type_UL*>(player->Type);if(!type)return;game_stl::String image;Copy_String_Construct(&image,&type->Image);if(!image.Size){game_stl::Tidy(&image);return;}auto id=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&image);
  if(!id){if(s->Shadow){Sky_Reference_UL(s->Shadow,1);s->Shadow=nullptr;}}
  else{auto* storage=game_stl::Game_New(0x148);auto* object=storage?static_cast<Sky_Shadow_UL*>(Construct_Shadow_Blob_TY(storage)):nullptr;if(s->Shadow!=object){if(s->Shadow)Sky_Reference_UL(s->Shadow,1);s->Shadow=object;if(object)Sky_Reference_UL(object,0);}s->Shadow->Image=id;float rgba[4];auto* color=::Float4_Copy(rgba,type->Color);std::memcpy(s->Shadow->Color,color,16);s->Shadow->Opacity=1.0f;s->Shadow->Visible=1;Set_Byte_2c_Unless_Owner_Thread(s->Shadow,0);Append_Child_And_Set_Owner_BS(scene,s->Shadow);}game_stl::Tidy(&image);
 }else{if(mode){kind=reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode);mode=*engine::modes::Manager_Field<Sky_Mode_UL*,0x38>();}else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();if(kind!=2 || !mode || s->Blob)return;auto* player=static_cast<Sky_Player_UL*>(Current_Pointer(::players::Primary_Field<void>()));auto* type=static_cast<Sky_Type_UL*>(player->Type);if(!type)return;game_stl::String image;Copy_String_Construct(&image,&type->Image);if(!image.Size){game_stl::Tidy(&image);return;}auto id=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&image);
  if(!id){if(s->Blob){Sky_Reference_UL(s->Blob,1);s->Blob=nullptr;}}
  else{auto* storage=game_stl::Game_New(0x170);auto* object=storage?static_cast<Sky_Blob_UL*>(Construct_Blob_QB(storage)):nullptr;if(s->Blob!=object){if(s->Blob)Sky_Reference_UL(s->Blob,1);s->Blob=object;if(object)Sky_Reference_UL(object,0);}s->Blob->Image=id;float rgba[4];auto* color=::Float4_Copy(rgba,type->Color);std::memcpy(s->Blob->Color,color,16);s->Blob->Opacity=1.0f;s->Blob->Visible=0;
   // Signatures from call sites 0x140035a75/0x140035a81/0x140035a91: rcx -> pointer (slots32/15), then rcx,rdx and ignored return (slot21); rdx/r8 used as vtable scratch.
   auto* scene=reinterpret_cast<void*(*)(void*)>(mode->Vtable[32])(mode);auto* list=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(scene))[15])(scene);reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(list))[21])(list,s->Blob);
  }game_stl::Tidy(&image);
 }
}
REIMPL_REPLACE(0x1400356b0,leaf::Create_Player_Sky_UL);
void Rebuild_Tiled_Control_UL(void* self){engine::ui::Rebuild_Progressbar(self);}
REIMPL_REPLACE(0x1401f2360,leaf::Rebuild_Tiled_Control_UL);
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include <cmath>
namespace {
struct Path_Ticket_UL {std::uint8_t Pad0[0x60];std::uint32_t Index;std::uint8_t Pad64[8];std::uint8_t Flag;};
struct Movement_State_UL {std::uint8_t Pad0[0x48];std::uint32_t Mode;std::uint8_t Pad4C[0xa0];float Speed;std::uint8_t PadF0[0x68];float Desired;};
struct Movement_Object_UL {std::uint8_t Pad0[0x78];float Position[3],Heading[3];std::uint8_t Pad90[0x18];Movement_State_UL* State;std::uint8_t PadB0[0x1e8];void* Type;};
struct Movement_Behavior_UL {void** Vtable;std::uint8_t Pad8[0x20];Movement_Object_UL* Object;};
static_assert(offsetof(Path_Ticket_UL,Index)==0x60);static_assert(offsetof(Path_Ticket_UL,Flag)==0x6c);static_assert(offsetof(Movement_State_UL,Mode)==0x48);static_assert(offsetof(Movement_State_UL,Speed)==0xec);static_assert(offsetof(Movement_State_UL,Desired)==0x158);static_assert(offsetof(Movement_Object_UL,Position)==0x78);static_assert(offsetof(Movement_Object_UL,Heading)==0x84);static_assert(offsetof(Movement_Object_UL,State)==0xa8);static_assert(offsetof(Movement_Object_UL,Type)==0x298);static_assert(offsetof(Movement_Behavior_UL,Vtable)==0);static_assert(offsetof(Movement_Behavior_UL,Object)==0x28);
float Min_Float_UL(float a,float b){return a<b?a:b;}float Max_Float_UL(float a,float b){return a>b?a:b;}
struct Subdivision_Type_UL {std::uint8_t Pad0[0x1ff0];float Spacing,Amplitude;};
struct Subdivision_State_UL {std::uint8_t Pad0[0x30];void* Spline;std::uint8_t Pad38[0x48];float Position[3];};
struct Subdivision_Object_UL {std::uint8_t Pad0[0xe8];Subdivision_State_UL* State;std::uint8_t PadF0[0x1a8];Subdivision_Type_UL* Type;};
static_assert(offsetof(Subdivision_Type_UL,Spacing)==0x1ff0);static_assert(offsetof(Subdivision_Type_UL,Amplitude)==0x1ff4);static_assert(offsetof(Subdivision_State_UL,Spline)==0x30);static_assert(offsetof(Subdivision_State_UL,Position)==0x80);static_assert(offsetof(Subdivision_Object_UL,State)==0xe8);static_assert(offsetof(Subdivision_Object_UL,Type)==0x298);
void Normalize_Triple_UL(float* p){auto length=foundation::Square_Root((p[1]*p[1]+p[0]*p[0])+p[2]*p[2]);if(length>0.0f){auto inverse=1.0f/length;p[0]*=inverse;p[1]*=inverse;p[2]*=inverse;}}
}
namespace leaf {
bool Update_Movement_Speed_UL(void* self){auto* s=static_cast<Movement_Behavior_UL*>(self);auto* state=s->Object->State;auto* type=s->Object->Type;auto* path=static_cast<Path_Ticket_UL*>(collision::Collision_Last_Ticket(state));const float maximum=collision::Collision_Type_Speed(type,s->Object);float angle=Scaled_Field_38C_By_Mode(type);
 // Signatures from call sites 0x140638fbe/0x140638fdf/0x140639415/0x140639461: slots92/57/70/91; rcx only, xmm0/bool/pointer/xmm0 result respectively. rdx at first call is vtable scratch.
 float deceleration=reinterpret_cast<float(*)(void*)>(s->Vtable[92])(self);float current=state->Speed;std::uint8_t immediate=0;float desired=maximum;if(reinterpret_cast<bool(*)(void*)>(s->Vtable[57])(self)){desired=state->Desired;if(desired==0.0f)tiny::Set_Dword_Field<0x48>(state,0x23);}
 if(path){float heading[3];std::memcpy(heading,s->Object->Heading,12);float target[3]{};float steering[3];auto* ticket=static_cast<Path_Ticket_UL*>(collision::Collision_Last_Ticket(s->Object->State));if(!ticket)std::memcpy(target,s->Object->Heading,12);else Compute_Path_Heading_UA(self,ticket,ticket->Index,s->Object->Position,1,0,target,steering);
  const bool aligned=reimpl::original<bool(*)(void*,void*,float)>(0x14020afe0)(heading,target,angle);if(!path->Flag && !aligned){auto* factor=static_cast<const float*>(Gated_Vector_Element_JN(path,path->Index));float capped=factor[1]*maximum;if(desired>capped){desired=factor[1]*maximum;if(current>desired && state->Mode!=0x23)immediate=1;}}
  auto* next=static_cast<const float*>(Gated_Pointer_Element_QF(path,path->Index+1));const float next_speed=next[1]*maximum;if(current>next_speed){const double distance=static_cast<double>(current*current-next_speed*next_speed)/(static_cast<double>(deceleration)*2.0);float corner[4];behaviors::Locomotor_Path_Bisector(path,corner,s->Object);float delta[3]{};if(Get_Path_Segment_Delta(path,path->Index,delta)){delta[2]=0.0f;float length=foundation::Square_Root((delta[1]*delta[1]+delta[0]*delta[0])+0.0f);if(length>0.0f){const float inv=1.0f/length;delta[0]*=inv;delta[1]*=inv;delta[2]*=inv;}
    float direction[2];auto* d=Degrees_To_Cos_Sin_LB_Entry(s->Object->Heading,direction);foundation::Square_Root((d[0]*d[0]+d[1]*d[1])+0.0f);float dx=delta[0],dy=delta[1];const float px=s->Object->Position[0],py=s->Object->Position[1];length=foundation::Square_Root(dy*dy+dx*dx);if(static_cast<double>(length)>0.0){const float inv=1.0f/length;dx*=inv;dy*=inv;}const float cx=corner[2],cy=-corner[3];auto cosine=static_cast<float>(foundation::Absolute(static_cast<double>(cx*dy+dx*cy)));if(cosine!=1.0f){const float denominator=dx*cx-dy*cy;if(denominator!=0.0f){const float t=((corner[0]-px)*dy-(corner[1]-py)*dx)/denominator;const float x=px-(corner[0]+t*cy),y=py-(corner[1]+t*cx);const float reach=foundation::Square_Root(y*y+x*x);if(distance>=static_cast<double>(reach))desired=Min_Float_UL(desired,next_speed);}}}
  }
 }
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto* obstacles=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(mode))[70])(mode);if(obstacles)desired=Min_Float_UL(Minimum_Collision_Speed_OK(obstacles,desired,s->Object,&immediate),desired);if(state->Mode==0x23)desired=deceleration;
 if(desired>current){float acceleration=reinterpret_cast<float(*)(void*)>(s->Vtable[91])(self);current+=Min_Float_UL(acceleration,desired-current);}else if(current>desired){if(immediate)current=desired;else current-=Min_Float_UL(deceleration,current-desired);}state->Speed=current<0.0f?0.0f:Min_Float_UL(maximum,current);return false;
}
REIMPL_REPLACE(0x140638f40,leaf::Update_Movement_Speed_UL);
void Subdivide_Spline_Path_UL(void*,const float* from,const float* to,float amplitude,float spacing,void* object,std::int32_t mode,std::uint8_t ground_last,std::uint8_t keep_last){auto* o=static_cast<Subdivision_Object_UL*>(object);if(!o->Type || !o->State)return;amplitude*=o->Type->Amplitude;spacing*=o->Type->Spacing;auto* spline=o->State->Spline;if(!spline)return;
 float dx=from[0]-to[0],dy=from[1]-to[1],dz=from[2]-to[2];const float mx=(from[0]+to[0])*0.5f+1.0f,my=(from[1]+to[1])*0.5f+1.0f,mz=(to[2]+from[2])*0.5f+1.0f;float a[3]{my*dz-mz*dy,-(mx*dz-dx*mz),mx*dy-dx*my};float b[3]{a[1]*dz-a[2]*dy,-(a[0]*dz-a[2]*dx),a[0]*dy-a[1]*dx};Normalize_Triple_UL(a);Normalize_Triple_UL(b);float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);auto n=_mm_cvttss_si32(_mm_set_ss(std::ceil(length/spacing)));if(n<1)return;float step=1.0f/static_cast<float>(n),t=step;float previous[3];auto count=reimpl::original<std::int64_t(*)(void*)>(0x14022fe40)(spline);Copy_Vec3_At_Index(spline,previous,static_cast<std::uint32_t>(count-1));
 if(mode==0){for(std::int32_t i=0;i<n;++i){float point[3]{(1.0f-t)*from[0]+t*to[0],t*to[1]+(1.0f-t)*from[1],t*to[2]+(1.0f-t)*from[2]};if(i!=n-1)reimpl::original<void(*)(float*,float,const float*,const float*)>(0x1404c6ce0)(point,amplitude,a,b);std::memcpy(previous,point,12);Append_Triple_UA(spline,point);t+=step;}}
 else if(mode==1){auto* terrain=SceneClass_Get_Root_LW(reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object)));const float height_delta=o->State->Position[2]-Terrain_Bilinear_Height_CE(terrain,o->State->Position[0],o->State->Position[1]);float bounds[6];Terrain_Height_Bounds_CE(terrain,bounds);bounds[3]-=amplitude+1.0f;bounds[4]-=amplitude+1.0f;
  for(std::int32_t i=0;i<n;++i){float point[3]{(1.0f-t)*from[0]+t*to[0],t*to[1]+(1.0f-t)*from[1],t*to[2]+(1.0f-t)*from[2]};if(!(std::fabs(point[0]-bounds[0])>bounds[3]) && !(std::fabs(point[1]-bounds[1])>bounds[4])){if(i==n-1 && keep_last){if(ground_last)point[2]=Terrain_Bilinear_Height_CE(terrain,point[0],point[1]);}else{reimpl::original<void(*)(float*,float,const float*,const float*)>(0x1404c6ce0)(point,amplitude,a,b);const float prior=previous[2];float surface[3];Sample_Terrain_SK(terrain,point[0],point[1],surface,nullptr);point[2]=Max_Float_UL((1.0f-0.3f)*prior,Max_Float_UL(point[2],surface[2]+height_delta));}Append_Triple_UA(spline,point);}std::memcpy(previous,point,12);t+=step;}
 }
}
REIMPL_REPLACE(0x1404c9990,leaf::Subdivide_Spline_Path_UL);
}

#include "game/foundation/hash_map_layout.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e090(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Player_Name_UL(self,context,const_cast<double*>(output)))!=0;}
}
