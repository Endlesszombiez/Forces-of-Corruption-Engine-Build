#include "game/foundation/owned_trivial_vector.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/leaf/leaf_fx/leaf_api_fx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_ge/typed_check.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/config/game_constants.hpp"
#include "game/camera/tactical_runtime.hpp"
#include <cstdint>
#include <cwchar>
#include <cstdio>
#include "game/application/development_session.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ai/goal_manager.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/modal.hpp"
#include "game/simulation/random_state.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/result_pool.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/config/damage.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/action_settings.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/io/random_history.hpp"
#include "game/application/startup_settings.hpp"
#include "game/config/multiplayer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/foundation/random_state.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/foundation/memory.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/render/lazy_colors.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/io/logging.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_uk.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/core/debug.hpp"
#include "game/render/ref_count.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <windows.h>
namespace {
// Original class names unknown; fields follow the loads/stores in the assigned routines.
struct Effect_UK { unsigned char Pad[0x188]; float Duration; unsigned char Gap[0x4c]; float Delay; };
static_assert(offsetof(Effect_UK,Duration)==0x188);
static_assert(offsetof(Effect_UK,Delay)==0x1d8);
struct Stealth_State_UK { unsigned char Pad[0x294]; std::uint32_t Phase; unsigned char Gap[4]; float Duration; float Inverse_Duration; std::uint8_t Active; unsigned char Gap2[0x13]; std::uint32_t Counter; unsigned char Gap3[0x4c]; std::int32_t Expiry; };
static_assert(offsetof(Stealth_State_UK,Phase)==0x294);
static_assert(offsetof(Stealth_State_UK,Duration)==0x29c);
static_assert(offsetof(Stealth_State_UK,Inverse_Duration)==0x2a0);
static_assert(offsetof(Stealth_State_UK,Active)==0x2a4);
static_assert(offsetof(Stealth_State_UK,Counter)==0x2b8);
static_assert(offsetof(Stealth_State_UK,Expiry)==0x308);
struct Effect_Object_UK { unsigned char Pad[0x38]; unsigned char Signal[0xc8]; Stealth_State_UK* State; };
static_assert(offsetof(Effect_Object_UK,Signal)==0x38);
static_assert(offsetof(Effect_Object_UK,State)==0x100);
struct Mode_Time_UK { unsigned char Pad[0x10]; std::int32_t Time; };
static_assert(offsetof(Mode_Time_UK,Time)==0x10);
struct Mod_Dialog_UK { unsigned char Pad[0x20]; game_stl::String Name; std::uint64_t Id; };
static_assert(offsetof(Mod_Dialog_UK,Name)==0x20);
static_assert(offsetof(Mod_Dialog_UK,Id)==0x40);
struct Mapping_UK { void* View; HANDLE Handle; std::uint64_t Size; };
static_assert(offsetof(Mapping_UK,Handle)==8);
static_assert(sizeof(Mapping_UK)==0x18);
struct Steam_Context_UK { unsigned char Pad[0x20]; void* Matchmaking; };
static_assert(offsetof(Steam_Context_UK,Matchmaking)==0x20);
template<class Fn> Fn Slot_UK(void* object, std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
void Free_Text_UK(game_stl::String& text) { if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1); }
void Free_Text_UK(game_stl::WString& text) { if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2); }
}
namespace leaf {
// CRT callback registrations; RIP targets 1408a8c28 and 1408a8ca8 are the verified names.
void Register_Target_Owner_Callback_UK() { Set_Deferred_Callback_UB(6,const_cast<char*>("Current_Target_Owner_Changed")); }
REIMPL_REPLACE(0x14001b180,leaf::Register_Target_Owner_Callback_UK);
void Register_Move_Finished_Callback_UK() { Set_Deferred_Callback_UB(18,const_cast<char*>("Unit_Move_Finished")); }
REIMPL_REPLACE(0x14001b300,leaf::Register_Move_Finished_Callback_UK);
void Replace_Story_Parameters_Forward_UK(void* self,const void* match,const void* replacement) { Replace_Story_Parameters_UC(self,match,replacement); }
REIMPL_REPLACE(0x14045e020,leaf::Replace_Story_Parameters_Forward_UK);
void Expire_Named_Object_Effect_UK(void* self,void* owner,void* object) {
 if(Named_List_Contains_Object_UB(self,owner,object)) {
  const float delay=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*static_cast<Effect_UK*>(self)->Delay;
  static_cast<Effect_Object_UK*>(owner)->State->Expiry=_mm_cvtt_ss2si(_mm_set_ss(delay))+(*engine::modes::Manager_Field<Mode_Time_UK*,0x38>())->Time;
  Remove_Named_Object_Effect(self,owner,object,0);
 }
}
REIMPL_REPLACE(0x1407151c0,leaf::Expire_Named_Object_Effect_UK);
void Set_Steam_Lobby_Integer_UK(void*,std::uint64_t lobby,const void* key,std::int64_t value) {
 game_stl::String text; text.Pointer=nullptr;text.Size=0;text.Capacity=15;
 Format_String_UA(&text,"%lld",value);
 auto* context=static_cast<Steam_Context_UK*>(engine::steam::Context_Call<void*(*)(void*)>());
 // Signature from call site 14006d89e: RCX interface, RDX lobby, R8 key, R9 formatted text; result ignored.
 void* receiver=context->Matchmaking;
 Slot_UK<void(*)(void*,std::uint64_t,const char*,const char*)>(receiver,20)(receiver,lobby,static_cast<const game_stl::String*>(key)->c_str(),text.c_str());
 Free_Text_UK(text);
}
REIMPL_REPLACE(0x14006d830,leaf::Set_Steam_Lobby_Integer_UK);
std::uint32_t Launch_Steam_Mod_UK(void* self) {
 auto* dialog=static_cast<Mod_Dialog_UK*>(self);
 Debug_Printf("%s -- Launching Steam Mod: %s\012","LoadModDialogClass::Launch_Steam_Mod",dialog->Name.c_str());
 game_stl::String text; text.Pointer=nullptr;text.Size=0;text.Capacity=15;
 auto process=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentProcessId))();
 Format_String_UA(&text,"PGCC_%d",process);
 Mapping_UK mapping{nullptr,INVALID_HANDLE_VALUE,0};
 bool result=false;
 if(Create_IPC_Mapping_PO(text.c_str(),&mapping,0x1000)) {
  Format_String_UA(&text,"RELAUNCH STEAMMOD=%lld",dialog->Id);
  auto written=static_cast<std::uint32_t>(Write_Shared_Ring_CN(&mapping,text.c_str(),static_cast<std::uint32_t>(text.Size)+1,0xffffffff));
  Close_Shared_Memory_CN(&mapping);
  result=written==text.Size+1;
 }
 if(mapping.Handle!=INVALID_HANDLE_VALUE) (*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_CloseHandle))(mapping.Handle);
 mapping.Handle=INVALID_HANDLE_VALUE;
 Free_Text_UK(text);
 return result?1u:0u;
}
REIMPL_REPLACE(0x140024750,leaf::Launch_Steam_Mod_UK);

void Begin_Stealth_Effect_UK(void* self,void* object) {
 if(!object)return;
 auto* target=static_cast<Effect_Object_UK*>(object);auto* state=target->State;
 const float duration=static_cast<Effect_UK*>(self)->Duration;
 if(!state)return;
 const float inverse=1.0f/duration;
 state->Counter=0;state->Active=0;state->Phase=0;state->Duration=duration;state->Inverse_Duration=inverse;
 // Preserve the singleton initialization and exit-list insertion before dispatch.
 void* manager=engine::signals::Get_Dispatcher();
 Dispatch_Optional_Signal_UB(manager,target->Signal,0x29,0);
 reimpl::original<std::uint64_t(*)(void*,std::uint64_t,std::uint64_t,std::uint64_t)>(0x1403a8280)(object,reinterpret_cast<std::uint64_t>(engine::graphics::model_names::BaseMesh),0,0);
 Set_Model_Resource_Flags_KR(object,0);
 reimpl::original<std::uint64_t(*)(void*,std::uint64_t,std::uint64_t,std::uint64_t)>(0x1403a8280)(object,reinterpret_cast<std::uint64_t>(engine::graphics::model_names::Stealth),1,0);
}
REIMPL_REPLACE(0x1405931b0,leaf::Begin_Stealth_Effect_UK);
void Set_Planet_Control_Visibility_UK(std::int32_t planet,std::uint8_t visible) {
 game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
 auto* manager=engine::ui::Primary_GUI_Field<void,0>();
 auto control=[&](std::uintptr_t format,bool clear,bool icon) {
  Format_String_UA(&name,reimpl::at<const char>(format),planet);
  auto* text=reinterpret_cast<const std::string*>(&name);
  if(icon) engine::ui::Clear_Named_Custom_Image_Tint(manager,*reimpl::at<std::int32_t>(0x140a12230),text);
  Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12230),text,icon?0:visible);
  if(clear)engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12230),text);
 };
 control(0x140816620,false,false);control(0x140816638,false,false);control(0x140816650,true,true);
 control(0x140816668,false,false);control(0x140816680,true,false);control(0x140805c60,true,false);
 control(0x140816690,true,false);control(0x1408166a0,false,false);control(0x1408166b8,true,false);
 control(0x1408166c8,false,false);control(0x1408166e0,true,false);control(0x1408166f0,false,false);
 control(0x140816708,true,false);control(0x140816718,false,false);control(0x140816730,true,false);
 control(0x140816740,true,false);control(0x140816750,false,false);control(0x140816768,false,false);
 for(int hero=0;hero<8;++hero) {
  Format_String_UA(&name,"IDC_HERO%d_ICON%d",planet,hero);
  auto* text=reinterpret_cast<const std::string*>(&name);
  Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12230),text,0);
  engine::ui::Clear_Named_Custom_Image_Tint(manager,*reimpl::at<std::int32_t>(0x140a12230),text);
  engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12230),text);
  Invoke_Named_Control_Slot12_RD(manager,*reimpl::at<std::int32_t>(0x140a12230),text);
 }
 control(0x1408183c0,false,false);
 Free_Text_UK(name);
}
REIMPL_REPLACE(0x14011cdc0,leaf::Set_Planet_Control_Visibility_UK);
} // namespace leaf

#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
namespace {
// LuaValue<vector<SmartPtr<LuaVar>>,2>, vtable 140855fe8: refcount then vector.
struct Lua_Array_UK { void* Vtable; std::uint32_t References; std::uint32_t Pad; game_stl::Vector<void*> Values; };
static_assert(offsetof(Lua_Array_UK,References)==8);
static_assert(offsetof(Lua_Array_UK,Values)==0x10);
static_assert(sizeof(Lua_Array_UK)==0x28);
struct Lua_Pool_Node_UK { Lua_Pool_Node_UK* Next; Lua_Pool_Node_UK* Previous; Lua_Array_UK* Value; };
static_assert(offsetof(Lua_Pool_Node_UK,Value)==0x10);
static_assert(sizeof(Lua_Pool_Node_UK)==0x18);
struct Lua_Pool_UK { Lua_Pool_Node_UK* Head; std::uint64_t Size; };
static_assert(offsetof(Lua_Pool_UK,Size)==8);
struct Triple_Text_UK { game_stl::String A,B,C; std::uint64_t D,E; };
static_assert(sizeof(Triple_Text_UK)==0x70);
static_assert(offsetof(Triple_Text_UK,B)==0x20);
static_assert(offsetof(Triple_Text_UK,C)==0x40);
static_assert(offsetof(Triple_Text_UK,D)==0x60);
static_assert(offsetof(Triple_Text_UK,E)==0x68);
struct Triple_Vector_UK { void* Vtable; Triple_Text_UK* Data; std::int32_t Size; std::uint32_t Capacity; };
static_assert(offsetof(Triple_Vector_UK,Data)==8);
static_assert(offsetof(Triple_Vector_UK,Size)==0x10);
static_assert(offsetof(Triple_Vector_UK,Capacity)==0x14);
struct Target_Type_UK { unsigned char Pad[0x26]; std::uint8_t Is_Special; unsigned char Gap[0xd1]; game_stl::String Name; };
static_assert(offsetof(Target_Type_UK,Is_Special)==0x26);
static_assert(offsetof(Target_Type_UK,Name)==0xf8);
struct Target_Object_UK;
struct Target_Link_UK { unsigned char Pad[0x110]; void* Link; };
static_assert(offsetof(Target_Link_UK,Link)==0x110);
struct Target_Object_UK { void* Vtable; unsigned char Pad[0x30]; unsigned char Signal[0xb8]; void* State; void* Effect; unsigned char Gap[0x190]; Target_Type_UK* Type; void* Model; unsigned char Gap2[8]; Target_Link_UK* Parent; };
static_assert(offsetof(Target_Object_UK,Signal)==0x38);
static_assert(offsetof(Target_Object_UK,State)==0xf0);
static_assert(offsetof(Target_Object_UK,Effect)==0xf8);
static_assert(offsetof(Target_Object_UK,Type)==0x290);
// Separate view for the actual +100 effect, +298 type and +2b0 parent fields.
struct Movement_Object_UK { void* Vtable; unsigned char Pad[0x30]; unsigned char Signal[0xb8]; void* Movement; unsigned char Gap[8]; void* Effect; unsigned char Gap2[0x190]; Target_Type_UK* Type; unsigned char Gap3[0x10]; Target_Link_UK* Parent; };
static_assert(offsetof(Movement_Object_UK,Signal)==0x38);
static_assert(offsetof(Movement_Object_UK,Movement)==0xf0);
static_assert(offsetof(Movement_Object_UK,Effect)==0x100);
static_assert(offsetof(Movement_Object_UK,Type)==0x298);
static_assert(offsetof(Movement_Object_UK,Parent)==0x2b0);
struct Movement_Owner_UK { void* Vtable; unsigned char Pad[0x20]; Movement_Object_UK* Object; };
static_assert(offsetof(Movement_Owner_UK,Object)==0x28);
struct Movement_State_UK { unsigned char Pad[8]; Movement_Object_UK* Target; unsigned char Gap[8]; std::int32_t Mode; unsigned char Gap2[0x12c]; Movement_Object_UK* Previous; std::int32_t Transition; };
static_assert(offsetof(Movement_State_UK,Target)==8);
static_assert(offsetof(Movement_State_UK,Mode)==0x18);
static_assert(offsetof(Movement_State_UK,Previous)==0x148);
static_assert(offsetof(Movement_State_UK,Transition)==0x150);
struct Model_Tint_UK { unsigned char Pad[0x13c]; float Red,Green,Blue,Alpha; };
static_assert(offsetof(Model_Tint_UK,Red)==0x13c);
static_assert(offsetof(Model_Tint_UK,Green)==0x140);
static_assert(offsetof(Model_Tint_UK,Blue)==0x144);
static_assert(offsetof(Model_Tint_UK,Alpha)==0x148);
struct Hero_Fades_UK { unsigned char Pad[0x178]; std::int32_t Out_Start,Out_End,In_Start,In_End; };
static_assert(offsetof(Hero_Fades_UK,Out_Start)==0x178);
static_assert(offsetof(Hero_Fades_UK,Out_End)==0x17c);
static_assert(offsetof(Hero_Fades_UK,In_Start)==0x180);
static_assert(offsetof(Hero_Fades_UK,In_End)==0x184);
struct Hero_Pair_UK { unsigned char Pad[0x60]; void* Object; void* Model; unsigned char Gap[0x28]; void* Group; std::uint8_t Finished; unsigned char Gap2[0x47]; Hero_Fades_UK* Fades; };
static_assert(offsetof(Hero_Pair_UK,Object)==0x60);
static_assert(offsetof(Hero_Pair_UK,Model)==0x68);
static_assert(offsetof(Hero_Pair_UK,Group)==0x98);
static_assert(offsetof(Hero_Pair_UK,Finished)==0xa0);
static_assert(offsetof(Hero_Pair_UK,Fades)==0xe8);
struct Condition_UK { unsigned char Pad[0x98]; Movement_Object_UK* Object; };
static_assert(offsetof(Condition_UK,Object)==0x98);
struct Epoch_Block_UK { unsigned char Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Epoch_Block_UK,Epoch)==0xd4);
void Guard_UK(std::uintptr_t guard,std::uintptr_t cleanup) {
 auto** blocks=reinterpret_cast<Epoch_Block_UK**>(__readgsqword(0x58));
 if(*reimpl::at<std::int32_t>(guard)>blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
  reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
  if(*reimpl::at<std::int32_t>(guard)==-1) {
   reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));
   reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
  }
 }
}
void Clear_Strings_UK(game_stl::Vector<game_stl::String>& list) {
 auto* first=list.First; auto* last=list.Last;
 if(first!=last) {for(auto* p=first;p!=last;++p)game_stl::Tidy(p);list.Last=first;}
}
bool Contains_Name_UK(const game_stl::Vector<game_stl::String>& names,const game_stl::String& name) {
 auto* first=names.First;const auto count=names.Last-first;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i)
  if(name.Size==first[i].Size && std::memcmp(name.c_str(),first[i].c_str(),name.Size)==0)return true;
 return false;
}
struct Named_Type_UK { unsigned char Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Type_UK,Name)==0xf8);
struct Named_Object_UK { unsigned char Pad[0x298]; Named_Type_UK* Type; };
static_assert(offsetof(Named_Object_UK,Type)==0x298);
struct Object_List_UK { void* Vtable; Named_Object_UK** Data; std::int32_t Size; };
static_assert(offsetof(Object_List_UK,Data)==8);
static_assert(offsetof(Object_List_UK,Size)==0x10);
}
namespace leaf {
void Refill_Lua_Array_Pool_UK() {engine::lua::Refill_Result_Table_Pool();}
REIMPL_REPLACE(0x14024bb80,leaf::Refill_Lua_Array_Pool_UK);
void Resize_Triple_Text_Array_UK(void* self,std::int32_t count,std::uint8_t fill,std::uint8_t preserve) {
    engine::resources::Resize_Campaign_Starting_Forces(self,count,fill,preserve);
}
REIMPL_REPLACE(0x140479d60,leaf::Resize_Triple_Text_Array_UK);
void Set_Movement_Mode_UK(void* self,std::int32_t mode) {
 auto* owner=static_cast<Movement_Owner_UK*>(self);if(!owner->Object)return;
 auto* state=static_cast<Movement_State_UK*>(owner->Object->Movement);if(!state)return;
 // Signature from call site 140568cb4: RCX self, EDX incoming mode, EAX result.
 auto previous=Slot_UK<std::int32_t(*)(void*,std::int32_t)>(self,30)(self,mode);
 if(mode==4) {
  if(previous!=4) {
   auto* object=owner->Object;auto* parent=object->Parent;
   bool dispatch=true;void* signal=object->Signal;
   if(parent && parent->Link) {
    if(Get_First_Node_Link(parent->Link)!=owner->Object)dispatch=false;
    else {parent=owner->Object->Parent;signal=parent?static_cast<void*>(reinterpret_cast<Movement_Object_UK*>(parent)->Signal):nullptr;}
   }
   if(dispatch)Dispatch_Optional_Signal_UB(statics::Signal_Generator(),signal,0x1e,0);
  }
  auto* object=owner->Object;
  if(object && object->Effect) {
   // Recovered private helper takes the effect's +8 subobject, target and two zero flags.
   struct Effect_Subobject { unsigned char Pad[8]; unsigned char Query[1]; };
   static_assert(offsetof(Effect_Subobject,Query)==8);
    ::leaf_ge::Object_Typed_Check_9_With_Temp(static_cast<Effect_Subobject*>(object->Effect)->Query,state->Target,0,0);
  }
  auto resolve=[](Movement_Object_UK* obj)->void* {return obj&&obj->Parent?static_cast<void*>(obj->Parent):obj;};
  auto* a=resolve(state->Previous);auto* b=resolve(state->Target);
  if(a && a==b && state->Transition!=0)return;
  object=owner->Object;
  if(object->Type->Is_Special) {
   // Signature from call sites 140568db6 and 140568dc4: RCX receiver, EDX=1 on query only; AL predicate.
   void* behavior=Slot_UK<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
   if(behavior && Slot_UK<bool(*)(void*)>(behavior,53)(behavior))return;
  }
 }
 state->Mode=mode;
}
REIMPL_REPLACE(0x140568c80,leaf::Set_Movement_Mode_UK);
void Update_Hero_Pair_Frame_UK(void* self,std::int32_t frame) {
 auto* pair=static_cast<Hero_Pair_UK*>(self);if(!pair->Object || pair->Finished || !pair->Fades)return;
 float count=static_cast<float>(static_cast<std::int32_t>(Model_Get_Animation_Frame_Count_LX(pair->Model)));
 auto last=_mm_cvtt_ss2si(_mm_set_ss(count));
 auto* fades=pair->Fades;
 if(fades) {
  auto start=fades->In_Start;if(start>=last)start=last;auto end=fades->In_End;
  if(start!=end && frame>=start && frame<=end) {
   float alpha=static_cast<float>(frame-start)/static_cast<float>(end-start);
   auto* model=static_cast<Model_Tint_UK*>(game::Get_Hierarchy_Model(pair->Model));
   model->Red=1;model->Green=1;model->Blue=1;model->Alpha=alpha;
  }
 }
 // Signature from call site 1405daaf4: RCX object, EDX=1, no return consumed (slot 20).
 Slot_UK<void(*)(void*,std::uint32_t)>(pair->Object,20)(pair->Object,1);
 Draw_All_Group_Members_UB(pair->Group);
 if(static_cast<float>(frame)>=count) {
  if(pair->Object) {pair->Finished=1;Detach_Hero_Pair_RJ(self);}
 } else {
  Set_Animation_Frame_Float_ML(pair->Model,static_cast<float>(frame),0);
  Update_Model_Animations_RS(pair->Model,0,0);
  fades=pair->Fades;if(!fades)return;
  auto start=fades->Out_Start;if(start>=last)start=last;auto end=fades->Out_End;
  if(end>start) {if(end>=last)end=last;last=end;}
  if(start<last && frame>=start) {
   float alpha=1.0f-static_cast<float>(frame-start+1)/static_cast<float>(last-start);
   auto* model=static_cast<Model_Tint_UK*>(game::Get_Hierarchy_Model(pair->Model));
   model->Alpha=alpha;model->Red=1;model->Green=1;model->Blue=1;
  }
 }
}
REIMPL_REPLACE(0x1405daa20,leaf::Update_Hero_Pair_Frame_UK);
bool Transport_Matches_Type_List_UK(void* self,void* script,double* result) {
 auto* condition=static_cast<Condition_UK*>(self);auto* object=condition->Object;if(!object)return false;
 // Signature from call site 14073353d: RCX object, EDX=41; RAX interface.
 auto* behavior=Slot_UK<void*(*)(void*,std::uint32_t)>(object,2)(object,41);
 void* found=nullptr;
 if(behavior) {
  found=gameobject::Tactical_Build_Reference(behavior,condition->Object);
  if(!found)found=gameobject::Tactical_Object_Reference(behavior,condition->Object);
 }
 if(!found) {*result=0;return true;}
 auto& names=engine::ai::Perception_Name_Scratch(0x140b3b1a8);Clear_Strings_UK(names);
 if(!Gather_Script_Strings_TX(script,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),&names)) {*result=1;return true;}
 *result=0;
 if(Contains_Name_UK(names,static_cast<Named_Object_UK*>(found)->Type->Name))*result=1;
 return true;
}
REIMPL_REPLACE(0x140733500,leaf::Transport_Matches_Type_List_UK);
bool Production_Matches_Type_List_UK(void* self,void* script,double* result) {
 auto* condition=static_cast<Condition_UK*>(self);auto* object=condition->Object;if(!object)return false;
 // Signature from call site 14065f3ed: RCX object, EDX=3; RAX interface.
 void* production=Slot_UK<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
 auto& names=engine::ai::Perception_Name_Scratch(0x140b39b70);Clear_Strings_UK(names);
 if(!Gather_Script_Strings_TX(script,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),&names))return false;
 auto match=[&](Object_List_UK* list) {
  const auto size=list->Size;auto* first=names.First;auto count=names.Last-first;
  for(int i=0;i<size;++i) {
   if(count) {
    const auto& name=list->Data[i]->Type->Name;
    for(std::uint32_t j=0;j<static_cast<std::uint64_t>(count);++j)
     if(name.Size==first[j].Size && std::memcmp(name.c_str(),first[j].c_str(),name.Size)==0)return true;
   }
  }
  return false;
 };
 if(match(static_cast<Object_List_UK*>(Get_Behavior_Record_RY(production,condition->Object)))) {*result=1;return true;}
 if(match(static_cast<Object_List_UK*>(Get_Embedded_Record_RX(production,condition->Object)))) {*result=1;return true;}
 std::uint64_t number=0;Lookup_Lua_Number_Bits_NL(script,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df8>(),&number);
 double value;std::memcpy(&value,&number,8);
 if(value!=1.0) {
  object=condition->Object;
  // Signature from call site 14065f68f: RCX object, EDX=6; RAX interface.
  auto* ability=Slot_UK<void*(*)(void*,std::uint32_t)>(object,2)(object,6);if(!ability)return false;
  auto* type=static_cast<Named_Type_UK*>(Get_First_Recharge_Entry_BU(ability,condition->Object,0,nullptr,nullptr,nullptr));
  if(type && Contains_Name_UK(names,type->Name)) {*result=1;return true;}
 }
 *result=0;return true;
}
REIMPL_REPLACE(0x14065f3b0,leaf::Production_Matches_Type_List_UK);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include <bit>
namespace {
struct Membership_UK { unsigned char Pad[0x30]; unsigned char Identity[0x10]; std::uint8_t Flag40,Flag41,Flag42; unsigned char Gap[0xd]; void* Reference; std::uint64_t Saved; std::uint32_t Field60,Field64,Field68; unsigned char Gap2[4]; void* List70; void* List78; };
static_assert(offsetof(Membership_UK,Identity)==0x30);
static_assert(offsetof(Membership_UK,Flag40)==0x40);
static_assert(offsetof(Membership_UK,Flag41)==0x41);
static_assert(offsetof(Membership_UK,Flag42)==0x42);
static_assert(offsetof(Membership_UK,Reference)==0x50);
static_assert(offsetof(Membership_UK,Saved)==0x58);
static_assert(offsetof(Membership_UK,Field60)==0x60);
static_assert(offsetof(Membership_UK,Field64)==0x64);
static_assert(offsetof(Membership_UK,Field68)==0x68);
static_assert(offsetof(Membership_UK,List70)==0x70);
static_assert(offsetof(Membership_UK,List78)==0x78);
struct Story_Lists_UK { unsigned char Pad[0x360]; game_stl::Vector<game_stl::String> Names; game_stl::Vector<std::uint32_t> A,B; std::uint32_t Value; };
static_assert(offsetof(Story_Lists_UK,Names)==0x360);
static_assert(offsetof(Story_Lists_UK,A)==0x378);
static_assert(offsetof(Story_Lists_UK,B)==0x390);
static_assert(offsetof(Story_Lists_UK,Value)==0x3a8);
struct Cull_Box_UK { float Center[3],Extent[3]; };
static_assert(sizeof(Cull_Box_UK)==0x18);
struct Cull_Item_UK { unsigned char Pad[0x20]; Cull_Box_UK* Box; };
static_assert(offsetof(Cull_Item_UK,Box)==0x20);
struct Cull_List_UK { unsigned char Pad[0x18]; Cull_Item_UK** First; Cull_Item_UK** Last; };
static_assert(offsetof(Cull_List_UK,First)==0x18);
static_assert(offsetof(Cull_List_UK,Last)==0x20);
struct Cull_State_UK { unsigned char Pad[0x10]; Cull_List_UK* Items; std::uint32_t Object_Count,Depth; std::uint8_t No_Recurse; unsigned char Gap[3]; std::uint32_t Mask; float Max_Ratio,Leaf_Size; std::uint8_t Logged; };
static_assert(offsetof(Cull_State_UK,Items)==0x10);
static_assert(offsetof(Cull_State_UK,Object_Count)==0x18);
static_assert(offsetof(Cull_State_UK,Depth)==0x1c);
static_assert(offsetof(Cull_State_UK,No_Recurse)==0x20);
static_assert(offsetof(Cull_State_UK,Mask)==0x24);
static_assert(offsetof(Cull_State_UK,Max_Ratio)==0x28);
static_assert(offsetof(Cull_State_UK,Leaf_Size)==0x2c);
static_assert(offsetof(Cull_State_UK,Logged)==0x30);
struct Goal_Name_Node_UK { Goal_Name_Node_UK* Next; Goal_Name_Node_UK* Previous; game_stl::String Name; void* Value; };
static_assert(offsetof(Goal_Name_Node_UK,Previous)==8);
static_assert(offsetof(Goal_Name_Node_UK,Name)==0x10);
static_assert(offsetof(Goal_Name_Node_UK,Value)==0x30);
struct Goal_Bucket_UK { Goal_Name_Node_UK* First;Goal_Name_Node_UK* Last; };
struct Goal_Name_Map_UK { std::uint64_t Hasher;Goal_Name_Node_UK* Head; std::uint64_t Size; Goal_Bucket_UK* Buckets;void* End;void* Capacity;std::uint64_t Mask; };
static_assert(offsetof(Goal_Name_Map_UK,Head)==8);
static_assert(offsetof(Goal_Name_Map_UK,Buckets)==0x18);
static_assert(offsetof(Goal_Name_Map_UK,Mask)==0x30);
struct Goal_Registry_UK { unsigned char Pad[8];Goal_Name_Map_UK Map; };
static_assert(offsetof(Goal_Registry_UK,Map)==8);
Goal_Name_Node_UK* Find_Goal_Name_UK(Goal_Registry_UK* registry,const game_stl::String* name) {
 auto* map=&registry->Map;
 auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(map),reinterpret_cast<const std::string*>(name));
 auto bucket=map->Buckets[static_cast<std::uint64_t>(hash)&map->Mask];
 auto* node=bucket.Last;if(node==map->Head)return map->Head;
 for(;;) {
  const auto n=name->Size,m=node->Name.Size;const auto size=n<m?n:m;
  auto c=std::memcmp(name->c_str(),node->Name.c_str(),size);
  if(c>0 || (c==0 && n>=m)) {
   auto reverse=std::memcmp(node->Name.c_str(),name->c_str(),size);
   if(reverse<0 || (reverse==0 && m<n))return map->Head;
   return node?node:map->Head;
  }
  if(node==bucket.First)return map->Head;node=node->Previous;
 }
}
struct Goal_Template_UK { unsigned char Pad[0x90]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Goal_Template_UK,Names)==0x90);
struct Goal_Owner_UK { unsigned char Pad[0x48];Goal_Template_UK** Template;unsigned char Gap[0x24];std::int32_t Initialized;unsigned char Gap2[0x18];void* Goal; };
static_assert(offsetof(Goal_Owner_UK,Template)==0x48);
static_assert(offsetof(Goal_Owner_UK,Initialized)==0x74);
static_assert(offsetof(Goal_Owner_UK,Goal)==0x90);
}
namespace leaf {
std::uint32_t Load_Membership_State_UK(void* self,void* context,void* input) {
 auto* value=static_cast<Membership_UK*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t ok=1;
 while(reader->Open_Chunk()) {
  auto id=reader->Cur_Chunk_Id();
  if(id==0)ok&=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self,context,input));
  else if(id==10)ok&=static_cast<std::uint8_t>(Load_Membership_List_UC(input,&value->List70));
  else if(id==11)ok&=static_cast<std::uint8_t>(Load_Membership_List_UC(input,&value->List78));
  else if(id==1) {
   while(reader->Open_Micro_Chunk()) {
    switch(reader->Cur_Micro_Chunk_Id()) {
     case 2:reader->Read(&value->Flag40,1,nullptr);break;
     case 3: {
      if(value->Reference) {
       // Signature from call site 140739743: RCX smart-pointer member, slot 1, no result read.
       Slot_UK<void(*)(void*)>(value->Reference,1)(value->Reference);value->Reference=nullptr;
      }
      auto read=reader->Read(&value->Reference,8,nullptr);
      if(value->Reference)Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(&value->Reference),0x18,reinterpret_cast<std::uint64_t>(value->Reference),0,0);
      ok&=static_cast<std::uint8_t>(read)&1;break;
     }
     case 4: {std::uint64_t saved=0;ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(value->Identity):0);break;}
     case 5:reader->Read(&value->Flag41,1,nullptr);break;
     case 6:reader->Read(&value->Flag42,1,nullptr);break;
     case 7:reader->Read(&value->Field60,4,nullptr);break;
     case 8: {
      auto size=reader->Cur_Micro_Chunk_Length();value->Saved=0x3fffff;ok&=static_cast<std::uint8_t>(reader->Read(&value->Saved,static_cast<std::int32_t>(size),nullptr));
      if(size==8 && value->Saved)reimpl::original<void(*)(void*,std::uint64_t,std::uint32_t,std::uint32_t)>(0x1401fe5e0)(&value->Saved,value->Saved,0,0);break;
     }
     case 9:reader->Read(&value->Field64,4,nullptr);break;
     case 12:reader->Read(&value->Field68,4,nullptr);break;
    }
    reader->Close_Micro_Chunk();
   }
  }
  reader->Close_Chunk();
 }
 return ok;
}
REIMPL_REPLACE(0x140739620,leaf::Load_Membership_State_UK);
std::uint32_t Load_Story_Lists_UK(void* self,void* input) {
 auto* lists=static_cast<Story_Lists_UK*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t ok=1;
 Resize_Strings_UA(&lists->Names,0);Resize_Zero_Dwords_UA(&lists->A,0);Resize_Zero_Dwords_UA(&lists->B,0);
 game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;std::uint32_t value=0;
 while(reader->Open_Chunk()) {
  auto id=reader->Cur_Chunk_Id();
  if(id==25)ok&=static_cast<std::uint8_t>(Load_Story_Fields_TN(self,input));
  else if(id==26) {
   while(reader->Open_Micro_Chunk()) {
    auto field=reader->Cur_Micro_Chunk_Id();
    if(field==31 || field==38) {
     ok&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));auto* list=field==31?&lists->A:&lists->B;
     if(list->Last==list->End)Insert_Dword_Reallocate_TA(list,list->Last,&value);else {*list->Last=value;++list->Last;}
    } else if(field==37) {
     ok&=static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr));
     auto& list=lists->Names;
     if(list.Last==list.End)Insert_String_Copy_Reallocate_TD(&list,list.Last,&name);else {Copy_String_Construct(list.Last,&name);++list.Last;}
    } else if(field==39)reader->Read(&lists->Value,4,nullptr);
    reader->Close_Micro_Chunk();
   }
  }
  reader->Close_Chunk();
 }
 Free_Text_UK(name);return ok;
}
REIMPL_REPLACE(0x14045c1b0,leaf::Load_Story_Lists_UK);
void Log_Tree_Cull_UK(void* self) {
 if(!engine::logging::Random_History() || !(*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Sync_Filter)&0x20))return;
 auto* state=static_cast<Cull_State_UK*>(self);game_stl::String text;text.Pointer=nullptr;text.Size=0;text.Capacity=15;state->Logged=1;
 Format_String_UA(&text,"TreeCull: OC:%d, D:%d, NR:%d, M:%d, MOR:%f(%8.8X), LS:%f(%8.8X)\012",state->Object_Count,state->Depth,static_cast<std::uint32_t>(state->No_Recurse),state->Mask,static_cast<double>(state->Max_Ratio),std::bit_cast<std::uint32_t>(state->Max_Ratio),static_cast<double>(state->Leaf_Size),std::bit_cast<std::uint32_t>(state->Leaf_Size));
 auto* filename=engine::logging::Random_History_Name();Log_To_File_TZ(filename,"%s",text.c_str());
 for(auto** item=state->Items->First;item!=state->Items->Last;++item) {
  const auto box=*(*item)->Box;
  filename=engine::logging::Random_History_Name();
  Log_To_File_TZ(filename,"CTR: %f(%8.8X), %f(%8.8X), %f(%8.8X) EXT: %f(%8.8X), %f(%8.8X), %f(%8.8X)\012",static_cast<double>(box.Center[0]),std::bit_cast<std::uint32_t>(box.Center[0]),static_cast<double>(box.Center[1]),std::bit_cast<std::uint32_t>(box.Center[1]),static_cast<double>(box.Center[2]),std::bit_cast<std::uint32_t>(box.Center[2]),static_cast<double>(box.Extent[0]),std::bit_cast<std::uint32_t>(box.Extent[0]),static_cast<double>(box.Extent[1]),std::bit_cast<std::uint32_t>(box.Extent[1]),static_cast<double>(box.Extent[2]),std::bit_cast<std::uint32_t>(box.Extent[2]));
 }
 Free_Text_UK(text);
}
REIMPL_REPLACE(0x14020ed70,leaf::Log_Tree_Cull_UK);
void Initialize_Goal_Blocks_UK(void* self) {
 auto* owner=static_cast<Goal_Owner_UK*>(self);if(owner->Initialized>=1)return;
 auto* source=*owner->Template;std::uint32_t i=0;
 if(source->Names.Last!=source->Names.First)do {
  auto* registry=static_cast<Goal_Registry_UK*>(engine::ai::Goal_Registry_Slot());
  auto* name=static_cast<const game_stl::String*>(Uppercase_Thread_String_UB(source->Names.First+i));
  auto* node=Find_Goal_Name_UK(registry,name);
  if(node!=registry->Map.Head && node->Value)reimpl::original<void(*)(void*,std::uint64_t)>(0x1406ca8c0)(owner->Goal,reinterpret_cast<std::uint64_t>(node->Value));
  ++i;
 }while(i<static_cast<std::uint64_t>(source->Names.Last-source->Names.First));
 owner->Initialized=1;
}
REIMPL_REPLACE(0x140693550,leaf::Initialize_Goal_Blocks_UK);
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
namespace {
struct Tooltip_Row_UK { unsigned char Pad[0x2b];std::uint8_t Enabled;unsigned char Tail[4]; };
static_assert(offsetof(Tooltip_Row_UK,Enabled)==0x2b);
static_assert(sizeof(Tooltip_Row_UK)==0x30);
struct Tooltip_Override_UK { unsigned char Pad[0x1c0];game_stl::String Name; };
static_assert(offsetof(Tooltip_Override_UK,Name)==0x1c0);
void* Build_Ability_Name_UK(void* output,std::uint32_t id,std::uintptr_t call_site) {
 auto* prefix=static_cast<char*>(game_stl::Game_New(0x20));std::memcpy(prefix,"TEXT_TOOLTIP_ABILITY_",21);prefix[21]=0;
 game_stl::String suffix;suffix.Pointer=nullptr;std::memcpy(suffix.Buffer,"_NAME",5);suffix.Buffer[5]=0;suffix.Size=5;suffix.Capacity=15;
 game_stl::String name;
 auto* table=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
 // Signature from call sites 14043f465 / 14043f7a3: RCX enum table, RDX result string, R8D id. Return is ignored.
 (void)call_site;Slot_UK<void(*)(void*,void*,std::uint32_t)>(table,5)(table,&name,id);
 if(!name.Size) {
  std::memcpy(output,&name,sizeof name);name.Size=0;name.Capacity=15;name.Buffer[0]=0;
  game_stl::Game_Delete(prefix,0x20);return output;
 }
 if(name.Size>0x7fffffffffffffea) {leaf::Throw_Vector_Too_Long_RW();__assume(0);}
 auto size=name.Size+21;auto capacity=size|15;
 if(capacity>0x7fffffffffffffff)capacity=0x7fffffffffffffff;
 else if(capacity<22)capacity=22;
 game_stl::String combined;combined.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));combined.Size=size;combined.Capacity=capacity;
 std::memcpy(combined.Pointer,prefix,21);std::memmove(combined.Pointer+21,name.c_str(),name.Size);combined.Pointer[size]=0;
 leaf::Concatenate_And_Move_String_TY(output,&combined,&suffix);
 game_stl::Tidy(&combined);game_stl::Tidy(&name);Free_Text_UK(suffix);game_stl::Game_Delete(prefix,0x20);return output;
}
struct Lobby_Player_UK { unsigned char Pad[0xa0];std::uint32_t Index;unsigned char Tail[0x134]; };
static_assert(offsetof(Lobby_Player_UK,Index)==0xa0);
static_assert(sizeof(Lobby_Player_UK)==0x1d8);
struct Lobby_State_UK { unsigned char Pad[0x160];std::uint64_t Lobby;unsigned char Gap[0xc8];unsigned char Options[0x88];game_stl::Vector<Lobby_Player_UK> A,B;unsigned char Gap2[0x5c];std::uint8_t Active; };
static_assert(offsetof(Lobby_State_UK,Lobby)==0x160);
static_assert(offsetof(Lobby_State_UK,Options)==0x230);
static_assert(offsetof(Lobby_State_UK,A)==0x2b8);
static_assert(offsetof(Lobby_State_UK,B)==0x2d0);
static_assert(offsetof(Lobby_State_UK,Active)==0x344);
struct Lobby_Pair_UK { game_stl::String Key,Value; };
static_assert(offsetof(Lobby_Pair_UK,Value)==0x20);
static_assert(sizeof(Lobby_Pair_UK)==0x40);
}
namespace leaf {
void* Get_Ability_Tooltip_Name_UK(void* self,void* output,std::uint32_t id) {
 if(id>76 || !static_cast<Tooltip_Row_UK*>(self)[id].Enabled) {auto* text=static_cast<game_stl::String*>(output);text->Pointer=nullptr;text->Capacity=15;text->Size=0;return output;}
 return Build_Ability_Name_UK(output,id,0x14043f7a3);
}
REIMPL_REPLACE(0x14043f6e0,leaf::Get_Ability_Tooltip_Name_UK);
void* Get_Object_Ability_Tooltip_Name_UK(void* self,void* output,std::int32_t index,void* object) {
 auto empty=[&]()->void* {auto* text=static_cast<game_stl::String*>(output);text->Pointer=nullptr;text->Capacity=15;text->Size=0;return output;};
 if(!object)return empty();auto id=collision::Type_Behavior_Index(object,index);
 if(id>76 || !static_cast<Tooltip_Row_UK*>(self)[id].Enabled)return empty();
 auto* override_name=static_cast<Tooltip_Override_UK*>(Pointer_Vector_1ab0_At(object,index));
 if(override_name && override_name->Name.Size) {Copy_String_Construct(output,&override_name->Name);return output;}
 return Build_Ability_Name_UK(output,id,0x14043f465);
}
REIMPL_REPLACE(0x14043f340,leaf::Get_Object_Ability_Tooltip_Name_UK);
std::uint32_t Parse_AI_Template_Fields_UK(void*,void* cursor,void* category_output,void* goal_output) {
 if(static_cast<std::int32_t>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor))<0)return 1;
 for(;;) {
  std::string field;
  bool success=false;
  if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&field))>=0) {
   bool category=field.size()==8 && std::memcmp(field.c_str(),"Category",8)==0;
   bool goal=field.size()==9 && std::memcmp(field.c_str(),"Goal_Type",9)==0;
   if(category || goal) {
    std::string text;
    if(static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&text))>=0) {
     if(category) {
      std::uint64_t value;
      auto* table=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
      // Signature from call site 14067229b: RCX table, RDX string, R8 8-byte output local; AL success.
      if(Slot_UK<bool(*)(void*,const void*,void*)>(table,4)(table,&text,&value)) {
       if(category_output) {auto* out=static_cast<game_stl::Vector<std::uint32_t>*>(category_output);if(out->Last==out->End)Insert_Dword_SW(out,out->Last,&value);else {*out->Last=static_cast<std::uint32_t>(value);++out->Last;}}
       success=true;
      }else Debug_Printf("%s is not a recognised goal category when parsing AI template xml file.\012",text.c_str());
     } else {
      auto* registry=static_cast<Goal_Registry_UK*>(engine::ai::Goal_Registry_Slot());
      auto* name=static_cast<const game_stl::String*>(Uppercase_Thread_String_UB(&text));
      auto* node=Find_Goal_Name_UK(registry,name);
      if(node!=registry->Map.Head && node->Value) {
       void* value=node->Value;
       if(goal_output) {auto* out=static_cast<game_stl::Vector<void*>*>(goal_output);if(out->Last==out->End)Insert_Qword_SV(out,out->Last,&value);else {*out->Last=value;++out->Last;}}
       success=true;
      } else Debug_Printf("%s is not a recognised goal type name when parsing AI template xml file.\012",text.c_str());
     }
    }
    
   }else Debug_Printf("Unrecognised field type \"%s\" in AI template xml file.\012",field.c_str());
  }
  if(!success) {return 0;}
  auto next=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
  if(next<0)break;
 }
 return static_cast<std::int32_t>(Xml_Cursor_Exit_To_Parent_KS_Entry(cursor))<0?0u:1u;
}
REIMPL_REPLACE(0x1406721c0,leaf::Parse_AI_Template_Fields_UK);
void Publish_Steam_Lobby_Options_UK(void* self) {
 auto* lobby=static_cast<Lobby_State_UK*>(self);if(!lobby->Active)return;
 game_stl::Vector<Lobby_Pair_UK> pairs{nullptr,nullptr,nullptr};
 reimpl::original<void(*)(void*,std::uint64_t)>(0x14007c890)(&pairs,128);
 std::uint32_t present[9]{};
 auto players=[&](game_stl::Vector<Lobby_Player_UK>& list) {
  for(std::uint64_t i=0;i<static_cast<std::uint64_t>(list.Last-list.First);++i) {
   auto* player=list.First+i;
   if(player->Index<9) {present[player->Index]=1;Serialize_Player_Options_UD(self,&pairs,player);}
  }
 };
 players(lobby->B);players(lobby->A);
 for(int i=0;i<9;++i)if(!present[i])Clear_Steam_Player_Lobby_Data_UE(self,lobby->Lobby,i);
 Append_Game_Options_UF(self,&pairs,lobby->Options);Serialize_Host_Options_UD(self,&pairs,&lobby->Lobby);
 for(std::uint64_t i=0;i<static_cast<std::uint64_t>(pairs.Last-pairs.First);++i) {
  auto id=lobby->Lobby;auto* pair=pairs.First+i;
  auto* context=static_cast<Steam_Context_UK*>(engine::steam::Context_Call<void*(*)(void*)>());
  void* receiver=context->Matchmaking;
  // Signature from call site 1400772bc: RCX interface, RDX lobby, R8 key, R9 value; no result used.
  Slot_UK<void(*)(void*,std::uint64_t,const char*,const char*)>(receiver,20)(receiver,id,pair->Key.c_str(),pair->Value.c_str());
 }
 if(pairs.First) {
  for(auto* pair=pairs.First;pair!=pairs.Last;++pair) {game_stl::Tidy(&pair->Value);game_stl::Tidy(&pair->Key);}
  game_stl::Deallocate_Bytes(pairs.First,static_cast<std::uint64_t>(pairs.End-pairs.First)*0x40);
 }
}
REIMPL_REPLACE(0x140077070,leaf::Publish_Steam_Lobby_Options_UK);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
namespace {
// Target-finding state; offsets established by 1406498f0.
struct Find_State_UK { unsigned char Pad[0xc];std::int32_t State;unsigned char Gap[0x18];std::uint8_t Changed;unsigned char Gap2[0x17];unsigned char Listener[0x28];void* Tracked;unsigned char Gap3[0x18];void* Type;unsigned char Gap4[8];void* Destination;void* Owner;unsigned char Gap5[0x32];std::uint8_t Alternate; };
static_assert(offsetof(Find_State_UK,State)==0xc);
static_assert(offsetof(Find_State_UK,Changed)==0x28);
static_assert(offsetof(Find_State_UK,Listener)==0x40);
static_assert(offsetof(Find_State_UK,Tracked)==0x68);
static_assert(offsetof(Find_State_UK,Type)==0x88);
static_assert(offsetof(Find_State_UK,Destination)==0x98);
static_assert(offsetof(Find_State_UK,Owner)==0xa0);
static_assert(offsetof(Find_State_UK,Alternate)==0xda);
struct Find_Type_UK { unsigned char Pad[0x894];std::uint32_t Restricted; };
static_assert(offsetof(Find_Type_UK,Restricted)==0x894);
struct Find_Owner_UK { unsigned char Pad[0xf0];void* Child; };
static_assert(offsetof(Find_Owner_UK,Child)==0xf0);
struct Find_Child_UK { unsigned char Pad[0x28];void* Value; };
static_assert(offsetof(Find_Child_UK,Value)==0x28);
struct Find_Value_UK { unsigned char Pad[0x50];void* Context; };
static_assert(offsetof(Find_Value_UK,Context)==0x50);
struct Find_Context_UK { unsigned char Pad[0x38];void* Receiver; };
static_assert(offsetof(Find_Context_UK,Receiver)==0x38);
struct Find_Object_UK { unsigned char Pad[0x38];unsigned char Signal[0x278];void* Parent;unsigned char Gap[0x7d];std::uint8_t Parent_Mode; };
static_assert(offsetof(Find_Object_UK,Signal)==0x38);
static_assert(offsetof(Find_Object_UK,Parent)==0x2b0);
static_assert(offsetof(Find_Object_UK,Parent_Mode)==0x335);
}
namespace leaf {
void Resolve_Target_State_UK(void* self,void* target) {
 auto* s=static_cast<Find_State_UK*>(self);
 auto finish=[&](std::int32_t state) {s->Changed=1;s->State=state;};
 if(static_cast<Find_Type_UK*>(s->Type)->Restricted>0 || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(s->Type),95,-1) || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(s->Type),96,-1) || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(s->Type),92,-1) || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(s->Type),91,-1)) {finish(8);return;}
 if(!target) {finish(7);return;}
 // Signature from call sites 1406499ab / 1406499bb: RCX target, EDX query id; RAX pointer.
 auto* a=Slot_UK<void*(*)(void*,std::uint32_t)>(target,2)(target,4);
 auto* b=Slot_UK<void*(*)(void*,std::uint32_t)>(target,2)(target,5);
 auto* child=static_cast<Find_Child_UK*>(Get_Target_Child_Value_UB(static_cast<Find_Owner_UK*>(s->Owner)->Child));
 auto* context=static_cast<Find_Value_UK*>(child->Value)->Context;
 auto holder=[&]() {return leaf_h::Holder_Pointer_At_Or_Null(a,static_cast<leaf_h::PointerHolderOwner*>(target),0);};
 auto dispatch=[&](std::size_t slot,bool indirect) {
  auto* receiver=static_cast<Find_Context_UK*>(context)->Receiver;
  // Signature from call sites 140649a07 / 140649a1e / 140649a7e / 140649ae7: RCX receiver, RDX object, return ignored. Cache the slot before the holder lookup.
  auto fn=Slot_UK<void(*)(void*,void*)>(receiver,slot);auto* object=indirect?holder():target;fn(receiver,object);
 };
 auto attach=[&](void* object,std::int32_t key) {Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<Find_Object_UK*>(object)->Signal,s->Listener,key);};
 if(!s->Destination) {
  if(a)dispatch(19,true);else if(b)dispatch(19,false);
  Increment_Keyed_Entry(s->Owner,reinterpret_cast<std::uint64_t>(s->Type));finish(8);return;
 }
 if(a) {dispatch(20,true);attach(target,27);s->Tracked=holder();finish(s->Alternate?24:6);}
 else if(b) {
  dispatch(20,false);attach(target,27);s->Tracked=target;
  auto* parent=static_cast<Find_Object_UK*>(target)->Parent;
  if(static_cast<Find_Object_UK*>(parent)->Parent_Mode==255) {attach(parent,27);finish(s->Alternate?24:6);}else finish(s->Alternate?24:4);
 }else attach(target,27);
 if(s->Tracked)attach(s->Tracked,16);else finish(7);
}
REIMPL_REPLACE(0x1406498f0,leaf::Resolve_Target_State_UK);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
namespace {
struct Music_State_UK { unsigned char Pad[0x1c];std::int32_t Mode_Id;unsigned char Gap[0x18];void* Mode;unsigned char Gap2[0x1a4];std::uint8_t Disabled; };
static_assert(offsetof(Music_State_UK,Mode_Id)==0x1c);
static_assert(offsetof(Music_State_UK,Mode)==0x38);
static_assert(offsetof(Music_State_UK,Disabled)==0x1e4);
struct Music_Mode_UK { void* Vtable;std::uint32_t Environment;unsigned char Gap[0xc];void* Manager; };
static_assert(offsetof(Music_Mode_UK,Environment)==8);
static_assert(offsetof(Music_Mode_UK,Manager)==0x18);
struct Music_Player_UK { unsigned char Pad[0x68];void* Faction; };
static_assert(offsetof(Music_Player_UK,Faction)==0x68);
struct Music_Faction_UK { unsigned char Pad[0x480];void* Space_Track;unsigned char Gap[0x48];void* Land_Track;unsigned char Gap2[0x2610];void* Special_Type;unsigned char Gap3[0x120];DynamicVectorClass<void*> Tracks[8]; };
static_assert(offsetof(Music_Faction_UK,Space_Track)==0x480);
static_assert(offsetof(Music_Faction_UK,Land_Track)==0x4d0);
static_assert(offsetof(Music_Faction_UK,Special_Type)==0x2ae8);
static_assert(offsetof(Music_Faction_UK,Tracks)==0x2c10);
struct Music_List_UK { unsigned char Pad[0x10];std::int32_t Count; };
static_assert(offsetof(Music_List_UK,Count)==0x10);
struct Modifier_Record_UK {std::uint32_t Value,Expiry;unsigned char Gap[8];unsigned char Key[0x20];};
static_assert(offsetof(Modifier_Record_UK,Expiry)==4);
static_assert(offsetof(Modifier_Record_UK,Key)==0x10);
static_assert(sizeof(Modifier_Record_UK)==0x30);
struct Modifier_Node_UK { Modifier_Node_UK *Left,*Parent,*Right;std::uint8_t Color,Nil;unsigned char Gap[0xe];game_stl::Vector<Modifier_Record_UK> Records;};
static_assert(offsetof(Modifier_Node_UK,Nil)==0x19);
static_assert(offsetof(Modifier_Node_UK,Records)==0x28);
struct Modifier_State_UK { unsigned char Pad[0xa0];Modifier_Node_UK* Head;std::uint64_t Count;std::int32_t Min,Max;std::uint8_t Min_Changed,Max_Changed;};
static_assert(offsetof(Modifier_State_UK,Head)==0xa0);
static_assert(offsetof(Modifier_State_UK,Min)==0xb0);
static_assert(offsetof(Modifier_State_UK,Max)==0xb4);
static_assert(offsetof(Modifier_State_UK,Min_Changed)==0xb8);
static_assert(offsetof(Modifier_State_UK,Max_Changed)==0xb9);
struct Modifier_Object_UK {unsigned char Pad[0xb8];Modifier_State_UK* State;unsigned char Gap[0x1d8];void* Type;};
static_assert(offsetof(Modifier_Object_UK,State)==0xb8);
static_assert(offsetof(Modifier_Object_UK,Type)==0x298);
struct Modifier_Player_UK {unsigned char Pad[0x4c];std::int32_t Id;unsigned char Gap[0x18];void* Faction;};
static_assert(offsetof(Modifier_Player_UK,Id)==0x4c);
static_assert(offsetof(Modifier_Player_UK,Faction)==0x68);
}
namespace leaf {
void Play_Environment_Music_UK(void* self,std::uint8_t force) {
 auto* s=static_cast<Music_State_UK*>(self);auto* mode=s->Mode;if(!mode)return;
 // Signatures from call sites 14028f03d/057/0a4/19d/1b8: RCX mode only; AL predicate, RAX name, EAX mode respectively.
 if(!Slot_UK<bool(*)(void*)>(mode,30)(mode))return;
 mode=s->Mode;if(mode && Slot_UK<std::uint8_t(*)(void*)>(mode,31)(mode)==1)return;
 if(!force) {auto state=*audio::Music_Field<std::uint32_t,0xc>();if(state-7<=1 || state-11<=2 || s->Disabled==1)return;}
 mode=s->Mode;auto environment=static_cast<Music_Mode_UK*>(mode)->Environment;
 auto* name=Slot_UK<const char*(*)(void*)>(mode,29)(mode);Debug_Printf("Tactical Mode %s: map environment type = %d\012",name,environment);
 if(environment>7)return;if(s->Mode_Id==2)environment=7;
 auto* players=::players::Primary_Field<leaf_c::PointerList>();
 if(!Current_Pointer(players) || !s->Mode)return;
 auto* faction=static_cast<Music_Faction_UK*>(static_cast<Music_Player_UK*>(Current_Pointer(players))->Faction);
 if(!faction || !static_cast<Music_Mode_UK*>(s->Mode)->Manager)return;
 auto count=static_cast<std::int32_t>(players->End-players->Begin);void* track=nullptr;
 for(std::int32_t i=0;i<count;++i) {
  auto* player=static_cast<Music_Player_UK*>(collision::Find_Owner_By_Index(players,i));if(!player || !player->Faction)continue;
  auto* type=static_cast<Music_Faction_UK*>(player->Faction)->Special_Type;if(!type)continue;
  auto* active=*engine::modes::Manager_Field<Music_Mode_UK*,0x38>();
  auto* list=static_cast<Music_List_UK*>(Collect_Objects_Of_Type_BQ(active->Manager,type,nullptr));if(!list || list->Count<=0)continue;
  mode=s->Mode;
  if(Slot_UK<std::int32_t(*)(void*)>(mode,28)(mode)==2)track=faction->Space_Track;
  else {mode=s->Mode;if(Slot_UK<std::int32_t(*)(void*)>(mode,28)(mode)==1)track=faction->Land_Track;}
  if(track)break;
 }
 if(!track) {auto& list=faction->Tracks[environment];if(list.ActiveCount<1)return;auto index=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,list.ActiveCount-1);track=list.Vector[index];}
 if(track)Queue_Playback_TX(audio::Music_Field<void,0x0>(),track,7,0,0);
}
REIMPL_REPLACE(0x14028f020,leaf::Play_Environment_Music_UK);
std::int32_t Update_Production_Modifiers_UK(void* self,void* object,std::int32_t* output) {
 if(!object)return 0;auto* o=static_cast<Modifier_Object_UK*>(object);if(!o->Type || !o->State)return 0;auto* s=o->State;
 auto now=static_cast<std::uint32_t>(Get_Registry_Value10());
 for(auto* node=s->Head->Left;node!=s->Head;) {
  auto& records=node->Records;
  for(auto* record=records.First;record!=records.Last;) {
   if(record->Expiry<now) {for(auto* src=record+1;src!=records.Last;++src)std::memcpy(src-1,src,sizeof *src);Clear_Object_Key_Record((records.Last-1)->Key);--records.Last;}else ++record;
  }
  if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil)node=node->Left;}
  else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}node=parent;}
 }
 std::int32_t player=-1;Update_Planet_Tooltip_UF(self,object,s,&player);
 if(player==-1) {s->Min=0;s->Min_Changed=1;s->Max=5;s->Max_Changed=1;}
 else {
  s->Min=1;s->Min_Changed=1;auto* p=static_cast<Modifier_Player_UK*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));
  if(p && p->Faction) {auto max=leaf_fx::Find_Named_Int_Or_Five_Entry(o->Type,static_cast<statics::GameString*>(p->Faction));s->Max=max<s->Min?5:max;s->Max_Changed=1;}
 }
 Update_Political_Leaning_TU(self,object,s,&player);
 auto result_player=player;
 if(player==-1) {auto* first=First_Element_With_Flag_108((&engine::factions::Primary()));if(first) {auto* p=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),first);result_player=reinterpret_cast<Modifier_Player_UK*>(p)->Id;}}
 Populate_Object_Actions_TR(reinterpret_cast<std::uintptr_t>(self),reinterpret_cast<std::uintptr_t>(object),s);
 void* compare=engine::modifiers::Int_Greater_Table();void* combine=engine::modifiers::Int_Plus_Table();
 auto result=Reduce_Int_Modifiers_OV(&s->Head,&combine,&compare);*output=result_player;return result;
}
REIMPL_REPLACE(0x1403f6af0,leaf::Update_Production_Modifiers_UK);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Line_Owner_UK { unsigned char Pad[0x8e8];game_stl::Vector<std::uint64_t> Lines; };
static_assert(offsetof(Line_Owner_UK,Lines)==0x8e8);
struct Line_Mode_UK { unsigned char Pad[0x338];void* Terrain; };
static_assert(offsetof(Line_Mode_UK,Terrain)==0x338);
}
namespace leaf {
void Create_Command_Line_UK(void* self,const float* start,const float* end,std::uint8_t dashed,float phase) {
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return;
 // Signature from call sites 14003ea21 and 14003eabc: RCX mode, RAX scene pointer / EAX mode id.
 auto* scene=Slot_UK<void*(*)(void*)>(mode,32)(mode);
 float color[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,0,0,255);
 (void)engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Command_Line);
 float a[3]={start[0],start[1],start[2]},b[3]={end[0],end[1],end[2]};
 bool create=true;
 if(Slot_UK<std::int32_t(*)(void*)>(mode,28)(mode)==1) {
  auto* terrain=static_cast<Line_Mode_UK*>(mode)->Terrain;
  if(!terrain)create=false;
  else {a[2]=Terrain_Bilinear_Height_CE(terrain,a[0],a[1])+1.0f;b[2]=Terrain_Bilinear_Height_CE(terrain,b[0],b[1])+1.0f;}
 }
 if(create) {
  auto* memory=game_stl::Game_New(0x18);auto* line=memory?reimpl::original<void*(*)(void*)>(0x140428580)(memory):nullptr;
  auto* texture=engine::config::Game_Constants_Field<game_stl::String,0xb0>();
  // Same waypoint mode as the other tactical line producers (0x1409cf228).
  constexpr std::uint32_t waypoint_mode=2;
  Create_Line_Effect_TY(line,scene,a,b,texture->c_str(),engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Command_Line),waypoint_mode);
  if(dashed)Set_Line_Dashes_If_Present_RV(line,*engine::config::Game_Constants_Field<float,0x13e4>(),*engine::config::Game_Constants_Field<float,0x13e8>(),phase);
  auto& lines=static_cast<Line_Owner_UK*>(self)->Lines;auto value=reinterpret_cast<std::uint64_t>(line);
  if(lines.Last==lines.End)Insert_Qword_Vector_TB(&lines,lines.Last,&value);else {*lines.Last=value;++lines.Last;}
 }

}
REIMPL_REPLACE(0x14003e9e0,leaf::Create_Command_Line_UK);
}

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
namespace {
struct Control_Parent_UK {unsigned char Pad[0xb8];float X,Y;};
static_assert(offsetof(Control_Parent_UK,X)==0xb8);
static_assert(offsetof(Control_Parent_UK,Y)==0xbc);
struct Strip_Control_UK {unsigned char Pad[0x10];game_stl::String Name;unsigned char Gap[0xc];std::int32_t Pixel_Width,Pixel_Height;float X,Y,Width,Height;unsigned char Gap2[0x2c];Control_Parent_UK* Parent;unsigned char Gap3[0x18];unsigned char Left[0x90],Middle[0x90],Right[0x90];std::uint32_t Rects[12][4];void* Textures[4];};
static_assert(offsetof(Strip_Control_UK,Name)==0x10);
static_assert(offsetof(Strip_Control_UK,Pixel_Width)==0x3c);
static_assert(offsetof(Strip_Control_UK,Pixel_Height)==0x40);
static_assert(offsetof(Strip_Control_UK,X)==0x44);
static_assert(offsetof(Strip_Control_UK,Y)==0x48);
static_assert(offsetof(Strip_Control_UK,Width)==0x4c);
static_assert(offsetof(Strip_Control_UK,Height)==0x50);
static_assert(offsetof(Strip_Control_UK,Parent)==0x80);
static_assert(offsetof(Strip_Control_UK,Left)==0xa0);
static_assert(offsetof(Strip_Control_UK,Middle)==0x130);
static_assert(offsetof(Strip_Control_UK,Right)==0x1c0);
static_assert(offsetof(Strip_Control_UK,Rects)==0x250);
static_assert(offsetof(Strip_Control_UK,Textures)==0x310);
}
namespace leaf {
void Rebuild_Three_Part_Control_UK(void* self) {
    engine::ui::Rebuild_Pushbutton(self);
}
REIMPL_REPLACE(0x1401eec40,leaf::Rebuild_Three_Part_Control_UK);
}

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct Profile_Font_UK {unsigned char Pad[0xc];std::int32_t Height;};
static_assert(offsetof(Profile_Font_UK,Height)==0xc);
struct Profile_Display_UK {std::uint8_t Enabled;unsigned char Gap[7];Profile_Font_UK* Font;void* Vtable;void** Rows;std::int32_t Count;std::uint32_t Capacity;std::int32_t Used;std::uint32_t Last_Update;};
static_assert(offsetof(Profile_Display_UK,Font)==8);
static_assert(offsetof(Profile_Display_UK,Rows)==0x18);
static_assert(offsetof(Profile_Display_UK,Count)==0x20);
static_assert(offsetof(Profile_Display_UK,Capacity)==0x24);
static_assert(offsetof(Profile_Display_UK,Used)==0x28);
static_assert(offsetof(Profile_Display_UK,Last_Update)==0x2c);
struct Profile_Node_UK {void* Next;Profile_Node_UK* Reference;void* Children;const char* Name;std::int32_t Samples;unsigned char Gap[4];std::int64_t Total;};
static_assert(offsetof(Profile_Node_UK,Reference)==8);
static_assert(offsetof(Profile_Node_UK,Children)==0x10);
static_assert(offsetof(Profile_Node_UK,Name)==0x18);
static_assert(offsetof(Profile_Node_UK,Samples)==0x20);
static_assert(offsetof(Profile_Node_UK,Total)==0x28);
}
namespace leaf {
void Refresh_Profile_Display_UK(void* self) {
 auto* s=static_cast<Profile_Display_UK*>(self);if(!s->Enabled)return;
 auto now=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();if(now-s->Last_Update<1000)return;
 s->Used=0;s->Last_Update=now;
 float color[4];engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,0.0f,1.0f,0.0f,1.0f);
 auto draw=[&](const void* text,std::int32_t y) {float copy[4];Copy_Float4(copy,color);Cache_Draw_Text_UI(self,text,8,y,copy);};
 game_stl::WString title;title.Pointer=nullptr;title.Size=0;title.Capacity=7;
 Assign_Wide_Text_TC(&title,L"Profile Timings:",16);draw(&title,8);
 auto height=s->Font->Height;Free_Text_UK(title);std::int32_t y=height+8+s->Font->Height;
 auto lookup=[](std::int32_t index) {return reimpl::original<Profile_Node_UK*(*)(const void*,std::int32_t)>(0x1402163c0)(reimpl::at<void>(0x140a61a60),index);};
 auto* node=lookup(0);auto* reference=node?node->Reference:nullptr;auto total=reference?reference->Total:0;std::int64_t sum=0;
 char buffer[264];
 auto format=*reimpl::at<int(WINAPIV*)(char*,const char*,...)>(reimpl::Import::USER32_wsprintfA);
 auto line=[&]() {game_stl::String narrow;narrow.Pointer=nullptr;narrow.Size=0;narrow.Capacity=15;Assign_String_TA(&narrow,buffer,std::strlen(buffer));game_stl::WString wide;Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));Free_Text_UK(narrow);draw(&wide,y);auto row_height=s->Font->Height;Free_Text_UK(wide);return row_height;};
 format(buffer,reimpl::at<const char>(0x140802608));y+=line()+s->Font->Height;
 for(std::int32_t i=0;node;node=lookup(++i)) {
  LARGE_INTEGER frequency{};(*reimpl::at<BOOL(WINAPI*)(LARGE_INTEGER*)>(reimpl::Import::KERNEL32_QueryPerformanceFrequency))(&frequency);auto milliseconds=node->Total/(frequency.QuadPart/1000);
  char index[32];if(i<10)Format_Narrow_Unbounded_Flagged_IY(index,"%d",i);else {index[0]=static_cast<char>(i+55);index[1]=0;}
  auto percent_root=reimpl::original<std::uint32_t(*)(const void*)>(0x140216450)(node);auto percent_reference=reimpl::original<std::uint32_t(*)(void*)>(0x140215b40)(node);
  format(buffer,reimpl::at<const char>(0x140802648),index,reimpl::at<const char>(node->Children?0x140802640:0x14080263c),percent_reference,percent_root,node->Samples,static_cast<std::uint32_t>(milliseconds),node->Name);
  y+=line();if(node->Samples)sum+=node->Total;
 }
 if(reference && total) {y+=s->Font->Height;format(buffer,reimpl::at<const char>(0x140802670),100-static_cast<std::uint32_t>((sum*100)/total));line();}
 while(s->Used<s->Count) {
  auto index=s->Used;auto* row=s->Rows[index];
  // Signature from call site 1400522f8: RCX row, EDX deleting flag 1; result unused.
  if(row)Slot_UK<void*(*)(void*,std::uint32_t)>(row,0)(row,1);
  index=s->Used;if(index>=0 && index<s->Count) {auto count=s->Count-index-1;if(count) {if(s->Capacity&0x80000000)std::memmove(s->Rows+index,s->Rows+index+1,static_cast<std::size_t>(count)*8);else for(int j=0;j<count;++j)s->Rows[index+j]=s->Rows[index+j+1];}--s->Count;}
 }
 reimpl::original<void(*)()>(0x140215d70)();
}
REIMPL_REPLACE(0x140051d10,leaf::Refresh_Profile_Display_UK);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
struct Recharge_Mode_UK {unsigned char Pad[0x18];void* Manager;unsigned char Gap[0x78];std::uint8_t Active;};
static_assert(offsetof(Recharge_Mode_UK,Manager)==0x18);
static_assert(offsetof(Recharge_Mode_UK,Active)==0x98);
struct Recharge_Type_UK {unsigned char Pad[0xc7];std::uint8_t Show;unsigned char Gap[0x830];game_stl::WString Name;float Color[4];};
static_assert(offsetof(Recharge_Type_UK,Show)==0xc7);
static_assert(offsetof(Recharge_Type_UK,Name)==0x8f8);
static_assert(offsetof(Recharge_Type_UK,Color)==0x918);
struct Recharge_Display_UK {unsigned char Pad[0x18];DynamicVectorClass<void*> Items;};
static_assert(offsetof(Recharge_Display_UK,Items)==0x18);
}
namespace leaf {
float Draw_Recharge_Timers_UK(void* self,float y) {
 auto* mode=*engine::modes::Manager_Field<Recharge_Mode_UK*,0x38>();
 // Signatures from 14003d2ed/71f/742/81e/841: RCX mode only; AL predicate.
 auto predicate=[](void* object,std::size_t slot) {return Slot_UK<std::uint8_t(*)(void*)>(object,slot)(object);};
 if(!mode || !mode->Active || !predicate(mode,31) || tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1)return y;
 float point[3]{};
 auto* list=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX((*engine::modes::Manager_Field<Recharge_Mode_UK*,0x38>())->Manager,6,-1,-1,point,0.0f,0x7fffffff,-1));
 for(std::int32_t i=0;i<list->ActiveCount;++i) {
  auto* object=list->Vector[i];if(!object)continue;
  // Signature from call site 14003d3e1: RCX object, EDX behavior id 6, RAX pointer.
  auto* behavior=Slot_UK<void*(*)(void*,std::uint32_t)>(object,2)(object,6);if(!behavior)continue;
  for(int j=0;j<2;++j) {
   float span;auto* type=static_cast<Recharge_Type_UK*>(Get_First_Recharge_Entry_BU(behavior,object,j,nullptr,&span,nullptr));if(!type || type->Show!=1)continue;
   game_stl::WString text;text.Pointer=nullptr;text.Size=type->Name.Size;text.Capacity=0;
   if(text.Size<8) {std::memcpy(text.Buffer,type->Name.c_str(),16);text.Capacity=7;}
   else {auto capacity=text.Size|7;if(capacity>0x7ffffffffffffffe)capacity=0x7ffffffffffffffe;text.Pointer=static_cast<wchar_t*>(game_stl::Allocate_Bytes((capacity+1)*2));std::memcpy(text.Pointer,type->Name.c_str(),text.Size*2+2);text.Capacity=capacity;}
   Append_WString_ST(&text,L" ",1);
   auto seconds=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(span)))+1u);
   // Galactic recharge labels previously formatted minutes and seconds
   // through two writable buffers in the original image. Keep the full
   // signed minute range and the minimum two-digit padding on our stack.
   wchar_t clock[32];
   const int length=std::swprintf(clock,32,L"%02d:%02d",seconds/60,seconds%60);
   if(length>0)Append_WString_ST(&text,clock,static_cast<std::size_t>(length));
   static const bool trace=engine::development::Background()&&
       engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1";
   if(trace){
    static bool logged=false;
    if(!logged&&length>0){
     std::fprintf(stderr,"Fork galactic recharge: seconds=%d clock=%ls\n",seconds,clock);
     logged=true;
    }
   }
   float x=0.0f;mode=*engine::modes::Manager_Field<Recharge_Mode_UK*,0x38>();
   if(mode) {if(predicate(mode,31)==1)x=*engine::config::Game_Constants_Field<float,0x1234>();else {mode=*engine::modes::Manager_Field<Recharge_Mode_UK*,0x38>();if(mode && predicate(mode,30)==1)x=*engine::config::Game_Constants_Field<float,0x1228>();}}
   auto* memory=game_stl::Game_New(200);void* item=nullptr;
   if(memory) {float color[4];Copy_Float4(color,type->Color);item=Construct_Positioned_Draw_Text_TZ(memory,&text,x,y,color,engine::ui::Gameplay_Font(1),0,1);}
   auto& items=static_cast<Recharge_Display_UK*>(self)->Items;auto capacity=items.VectorMax;
   if(items.ActiveCount>=capacity) {auto grow=capacity/10;if(grow<10)grow=10;Resize_Pointer_Vector_BV(&items,static_cast<std::uint32_t>(capacity+grow),0,1);}
   items.Vector[items.ActiveCount]=item;++items.ActiveCount;
   reimpl::original<void(*)(std::uint8_t*,std::uint8_t*)>(0x14025c080)(engine::ui::Primary_UI_Scene<std::uint8_t*>(),static_cast<std::uint8_t*>(item));
   mode=*engine::modes::Manager_Field<Recharge_Mode_UK*,0x38>();
   if(mode) {if(predicate(mode,31)==1)y+=*engine::config::Game_Constants_Field<float,0x123c>();else {mode=*engine::modes::Manager_Field<Recharge_Mode_UK*,0x38>();if(mode && predicate(mode,30)==1)y+=*engine::config::Game_Constants_Field<float,0x1230>();}}
   Free_Text_UK(text);
  }
 }
 return y;
}
REIMPL_REPLACE(0x14003d2b0,leaf::Draw_Recharge_Timers_UK);
}

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include <cmath>
namespace {
struct Flight_State_UK {unsigned char Pad[0x14];float Velocity[3];unsigned char Gap[0xc];float Origin[3];unsigned char Gap2[0x10];std::int32_t State;unsigned char Gap3[4];std::int32_t Phase;float Acceleration;std::uint32_t Flags;std::int32_t Timer;float Climb;unsigned char Gap4[0x24];float Previous[3];unsigned char Gap5[0xc];float Target[3];};
static_assert(offsetof(Flight_State_UK,Velocity)==0x14);
static_assert(offsetof(Flight_State_UK,Origin)==0x2c);
static_assert(offsetof(Flight_State_UK,State)==0x48);
static_assert(offsetof(Flight_State_UK,Phase)==0x50);
static_assert(offsetof(Flight_State_UK,Acceleration)==0x54);
static_assert(offsetof(Flight_State_UK,Flags)==0x58);
static_assert(offsetof(Flight_State_UK,Timer)==0x5c);
static_assert(offsetof(Flight_State_UK,Climb)==0x60);
static_assert(offsetof(Flight_State_UK,Previous)==0x88);
static_assert(offsetof(Flight_State_UK,Target)==0xa0);
struct Flight_Object_UK {unsigned char Pad[0x38];unsigned char Signal[0x40];float Position[3];unsigned char Gap[4];float Angles[2];unsigned char Gap2[0x18];Flight_State_UK* Movement;unsigned char Gap3[0x58];void* Node_Link;unsigned char Gap4[0x188];void* Type;void* Model;unsigned char Gap5[8];Flight_Object_UK* Parent;void* Mode_Holder;unsigned char Gap6[0x87];std::uint8_t Parent_Mode;unsigned char Gap7[0x58];std::uint8_t Flags;};
static_assert(offsetof(Flight_Object_UK,Signal)==0x38);
static_assert(offsetof(Flight_Object_UK,Position)==0x78);
static_assert(offsetof(Flight_Object_UK,Angles)==0x88);
static_assert(offsetof(Flight_Object_UK,Movement)==0xa8);
static_assert(offsetof(Flight_Object_UK,Node_Link)==0x108);
static_assert(offsetof(Flight_Object_UK,Type)==0x298);
static_assert(offsetof(Flight_Object_UK,Model)==0x2a0);
static_assert(offsetof(Flight_Object_UK,Parent)==0x2b0);
static_assert(offsetof(Flight_Object_UK,Mode_Holder)==0x2b8);
static_assert(offsetof(Flight_Object_UK,Parent_Mode)==0x347);
static_assert(offsetof(Flight_Object_UK,Flags)==0x3a0);
struct Flight_Parent_UK {unsigned char Pad[0x110];void* Node_Link;};
static_assert(offsetof(Flight_Parent_UK,Node_Link)==0x110);
struct Flight_Holder_UK {unsigned char Pad[0x20];void* Mode;};
static_assert(offsetof(Flight_Holder_UK,Mode)==0x20);
struct Flight_Type_UK {unsigned char Pad[0xdfc];float Height;};
static_assert(offsetof(Flight_Type_UK,Height)==0xdfc);
struct Flight_Behavior_UK {unsigned char Pad[0x28];Flight_Object_UK* Object;};
static_assert(offsetof(Flight_Behavior_UK,Object)==0x28);
}
namespace leaf {
std::uint32_t Update_Starship_Flight_UK(void* self,void* object,std::int32_t frame) {
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* behavior=static_cast<Flight_Behavior_UK*>(self);auto* o=static_cast<Flight_Object_UK*>(object);auto* movement=o->Movement;if(!movement)return 0x650000;
 movement->Flags=0;if(!o->Type)return 0x650000;float position[3];std::memcpy(position,o->Position,12);movement->Climb=0.0f;bool thrust=true;
 auto set_state=[](Flight_State_UK* state,std::uint32_t value) {tiny::Set_Dword_Field<0x48>(state,value);};
 auto set_position=[](void* target,const float* point) {Set_Position_Refresh(static_cast<GameObjectClass*>(target),point,0);};
 auto zero=[](const float* value) {return value[0]==0.0f && value[1]==0.0f && value[2]==0.0f;};
 auto different=[](const float* a,const float* b) {return a[0]!=b[0] || a[1]!=b[1] || a[2]!=b[2];};
 switch(movement->State) {
 case 0:if(different(static_cast<float*>(Get_Render_Value_NF(self)),position)) {movement->Acceleration=0.05f;set_state(movement,1);}break;
 case 1:Update_Steering_Toward_Target_QO(self,object,movement);break;
 case 2:case 3:StarshipLocomotorBehaviorClass_Update_Turn_NK(self,object,movement);break;
 case 4:
  if(movement->Timer>0) {--movement->Timer;return 0x650000;}
  // Signature from call site 140623901: RCX locomotor, no result consumed.
  Slot_UK<void(*)(void*)>(self,83)(self);thrust=false;break;
 case 5: {
  float back[3]={-1.0f,0.0f,0.0f},forward[3]={1.0f,0.0f,0.0f};auto* ship=behavior->Object;
  auto radians=[](float angle) {return ((3.1415927410125732f*2.0f)/360.0f)*angle;};
  Rotate_Float_Pair_By_Angle_Approx_MD_Entry(back,radians(ship->Angles[0]));reimpl::original<void(*)(float*,float)>(0x1402bab90)(back,radians(ship->Angles[1]));
  Rotate_Float_Pair_By_Angle_Approx_MD_Entry(forward,radians(ship->Angles[0]));reimpl::original<void(*)(float*,float)>(0x1402bab90)(forward,radians(ship->Angles[1]));
  float velocity[3]={forward[0]*1500.0f,forward[1]*1500.0f,forward[2]*1500.0f};
  std::memcpy(movement->Origin,position,12);for(int i=0;i<3;++i)position[i]+=back[i]*7500.0f;set_position(behavior->Object,position);set_state(movement,4);std::memcpy(movement->Velocity,velocity,12);
  movement->Timer=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,30)+120;return 0x650000;
 }
 case 6:movement->Acceleration=0.0f;if(zero(movement->Velocity))set_state(movement,7);break;
 case 7:movement->Acceleration=0.0f;break;
 case 8: {
  if(movement->Timer==-1) {movement->Timer=40;std::memcpy(movement->Previous,position,12);std::memcpy(movement->Target,position,12);}
  else {if(movement->Timer>0 && --movement->Timer==0)std::memset(movement->Target,0,12);std::memcpy(position,movement->Previous,12);}
  auto* ship=behavior->Object;auto* parent=ship->Parent;auto* state=ship->Movement;
  if(!parent || !static_cast<Flight_Parent_UK*>(static_cast<void*>(parent))->Node_Link)set_state(state,1);
  else {
   auto* leader=static_cast<Flight_Object_UK*>(Get_First_Node_Link(static_cast<Flight_Parent_UK*>(static_cast<void*>(parent))->Node_Link));
   if(leader && state) {
    if(leader->Flags&2) {ship=behavior->Object;for(int i=0;i<3;++i)state->Target[i]=state->Velocity[i]+ship->Position[i];}
    else if(leader->Parent_Mode!=255) {
     // Signature from call site 140623b0e: RCX leader, EDX behavior id 21; RAX pointer.
     auto* formation=Slot_UK<void*(*)(void*,std::uint32_t)>(leader,2)(leader,21);float angles[3];std::uint8_t fallback=0;
     auto* target=Formation_Position_OF(formation,behavior->Object,angles,&fallback);if(fallback)state->Timer=40;
     std::memcpy(state->Target,target,12);float pair[3];std::memcpy(pair,angles,12);Set_Object_Position_Pair(behavior->Object,pair);
    }
   }
  }
  if(movement->Timer==0) {ship=behavior->Object;if(different(movement->Target,ship->Position)) {for(int i=0;i<3;++i)movement->Velocity[i]=movement->Target[i]-ship->Position[i];ship=behavior->Object;}set_position(ship,movement->Target);}
  thrust=false;break;
 }
 default:break;
 }
 if(movement->State==8 && movement->Timer==0)return 0x650000;
 if(thrust)Apply_Thrust_And_Damping_NZ(self,object,movement);if(zero(movement->Velocity))return 0x650000;
 for(int i=0;i<3;++i)position[i]+=movement->Velocity[i];float old_height=o->Position[2];auto desired_height=static_cast<float*>(Get_Render_Value_NF(self))[2];
 auto* mode=static_cast<Flight_Holder_UK*>(o->Mode_Holder)->Mode;
 // Signature from call site 140623ca2: RCX mode; EAX mode id.
 if(mode && Slot_UK<std::int32_t(*)(void*)>(mode,28)(mode)==1 && static_cast<Line_Mode_UK*>(mode)->Terrain)desired_height+=Terrain_Bilinear_Height_CE(static_cast<Line_Mode_UK*>(mode)->Terrain,position[0],position[1]);
 if(desired_height>old_height+0.1f) {auto delta=desired_height-old_height;auto limit=::leaf::Scaled_Field_3A0_By_Mode(o->Type);movement->Climb=delta<limit?delta:limit;}
 else if(old_height+0.1f>desired_height) {auto delta=desired_height-old_height;auto limit=-::leaf::Scaled_Field_3A0_By_Mode(o->Type);movement->Climb=delta>limit?delta:limit;}
 position[2]+=movement->Climb;
 if(movement->State==8) {std::memcpy(movement->Previous,position,12);auto fraction=1.0f-static_cast<float>(movement->Timer)/40.0f;float interpolated[3];interpolated[0]=fraction*(movement->Target[0]-position[0])+position[0];interpolated[1]=(movement->Target[1]-position[1])*fraction+position[1];interpolated[2]=(movement->Target[2]-position[2])*fraction+position[2];set_position(object,interpolated);}
 else {
  set_position(object,position);
  if(movement->Phase==10) {Dispatch_Optional_Signal_UB(statics::Signal_Generator(),o->Signal,9,0);movement->Phase=11;}else if(movement->Phase!=11)return 0x650000;
  auto* ship=behavior->Object;float threshold=10.0f;
  if(ship->Model) {float bounds[6];ModelClass_World_Bounds_OV(ship->Model,bounds);auto first=bounds[0]+bounds[3],second=bounds[1]+bounds[4],third=bounds[2]+bounds[5];auto maximum=first>second?first:second;threshold=maximum>third?(first>second?first:second):third;ship=behavior->Object;}
  float x=ship->Position[0],y=ship->Position[1],z=ship->Position[2];auto* destination=static_cast<float*>(Get_Render_Value_NF(self));x=destination[0]-x;y=destination[1]-y;z=static_cast<Flight_Type_UK*>(behavior->Object->Type)->Height-z;
  auto distance=foundation::Square_Root((x*x+y*y)+z*z);distance=std::fabs(distance);
  if(threshold>distance) {Dispatch_Optional_Signal_UB(statics::Signal_Generator(),o->Signal,10,0);movement->Phase=9;}
 }
 return 0x650000;
}
REIMPL_REPLACE(0x1406236b0,leaf::Update_Starship_Flight_UK);
}

#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
namespace {
struct Battlefield_Effect_UK {unsigned char Pad[0x178];std::int32_t Key;float Income,Population,Build,Cost,Time;std::uint8_t Flags[5];};
static_assert(offsetof(Battlefield_Effect_UK,Key)==0x178);
static_assert(offsetof(Battlefield_Effect_UK,Income)==0x17c);
static_assert(offsetof(Battlefield_Effect_UK,Population)==0x180);
static_assert(offsetof(Battlefield_Effect_UK,Build)==0x184);
static_assert(offsetof(Battlefield_Effect_UK,Cost)==0x188);
static_assert(offsetof(Battlefield_Effect_UK,Time)==0x18c);
static_assert(offsetof(Battlefield_Effect_UK,Flags)==0x190);
struct Battlefield_Player_UK {unsigned char Pad[0x1b0];game_stl::List Flags_A;unsigned char Gap[8];game_stl::List Flags_B;unsigned char Gap2[8];game_stl::List Flags_C;unsigned char Gap3[8];unsigned char Income[0x38];game_stl::List Population;unsigned char Gap4[0x10];game_stl::List Flags_D;unsigned char Gap5[8];unsigned char Build[0x20],Cost[0x20],Time[0x20];game_stl::List Flags_E;};
static_assert(offsetof(Battlefield_Player_UK,Flags_A)==0x1b0);
static_assert(offsetof(Battlefield_Player_UK,Flags_B)==0x1c8);
static_assert(offsetof(Battlefield_Player_UK,Flags_C)==0x1e0);
static_assert(offsetof(Battlefield_Player_UK,Income)==0x1f8);
static_assert(offsetof(Battlefield_Player_UK,Population)==0x230);
static_assert(offsetof(Battlefield_Player_UK,Flags_D)==0x250);
static_assert(offsetof(Battlefield_Player_UK,Build)==0x268);
static_assert(offsetof(Battlefield_Player_UK,Cost)==0x288);
static_assert(offsetof(Battlefield_Player_UK,Time)==0x2a8);
static_assert(offsetof(Battlefield_Player_UK,Flags_E)==0x2c8);
struct Battlefield_Type_UK {unsigned char Pad[0x120];game_stl::String Name;};
static_assert(offsetof(Battlefield_Type_UK,Name)==0x120);
struct Battlefield_Record_UK {std::uint32_t Value,Expiry,Hash;unsigned char Gap[4];unsigned char Key[0x20];};
static_assert(offsetof(Battlefield_Record_UK,Expiry)==4);
static_assert(offsetof(Battlefield_Record_UK,Hash)==8);
static_assert(offsetof(Battlefield_Record_UK,Key)==0x10);
static_assert(sizeof(Battlefield_Record_UK)==0x30);
struct Battlefield_Node_UK {Battlefield_Node_UK *Next,*Previous;std::uint32_t Value,Expiry,Hash;unsigned char Gap[4];unsigned char Key[0x20];};
static_assert(offsetof(Battlefield_Node_UK,Value)==0x10);
static_assert(offsetof(Battlefield_Node_UK,Expiry)==0x14);
static_assert(offsetof(Battlefield_Node_UK,Hash)==0x18);
static_assert(offsetof(Battlefield_Node_UK,Key)==0x20);
static_assert(sizeof(Battlefield_Node_UK)==0x40);
}
namespace leaf {
std::uint32_t Apply_Battlefield_Modifiers_UK(void* self,void* object) {
 if(!object)return 0;auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return 0;
 // Signature from call site 1406f02fe: RCX mode; AL predicate.
 if(!Slot_UK<bool(*)(void*)>(mode,30)(mode))return 0;
 foundation::OwnedTrivialVector<std::int32_t> ids;
 ids.IsAllocated=-1;
 Collect_Related_Player_IDs_CP(self,object,ids.Storage());
 auto* effect=static_cast<Battlefield_Effect_UK*>(self);std::uint8_t changed=0;
 auto* cursor=ids.Vector;
 for(std::int32_t i=0;i<ids.ActiveCount;++i,++cursor) {
  auto id=*cursor;
  // Signature from call site 1406f03cc: RCX mode, EDX player id; RAX player.
  auto* player=static_cast<Battlefield_Player_UK*>(Slot_UK<void*(*)(void*,std::int32_t)>(mode,68)(mode,id));if(!player)continue;
  if(effect->Income!=1.0f) {
   float delta=effect->Income-1.0f;auto* type=static_cast<Battlefield_Type_UK*>(static_cast<Modifier_Object_UK*>(object)->Type);auto& source=type->Name;
   game_stl::String name;name.Pointer=nullptr;name.Size=source.Size;name.Capacity=0;
   if(source.Size<16) {std::memcpy(name.Buffer,source.c_str(),16);name.Capacity=15;}
   else {auto capacity=source.Size|15;if(capacity>0x7fffffffffffffff)capacity=0x7fffffffffffffff;name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));std::memcpy(name.Pointer,source.c_str(),source.Size+1);name.Capacity=capacity;}
   unsigned char key[0x20];auto* value=Init_Object_Key_From_Name(self,key,object,0);
   changed|=static_cast<std::uint8_t>(Insert_Timed_Modifier_TY(player->Income,&delta,&effect->Key,value,name.c_str(),-1.0f));Clear_Object_Key_Record(key);Free_Text_UK(name);Mark_Filtered_Objects_MC(self,id);
  }
  auto make_key=[&](unsigned char* key) {return Init_Object_Key_From_Name(self,key,object,0);};
  auto list_append=[&](game_stl::List& list,std::uint32_t value,bool byte) {
   unsigned char key[0x20];auto* source=make_key(key);Battlefield_Record_UK record;record.Expiry=0xffffffff;Copy_Object_Key_Record_Entry(record.Key,source);record.Hash=crc32_bytes_Entry("",0,0);
   auto* head=reinterpret_cast<Battlefield_Node_UK*>(list.Head);
   if(list.Size==0x3ffffffffffffff) {reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));__assume(0);}
   auto* node=static_cast<Battlefield_Node_UK*>(game_stl::Game_New(0x40));if(byte)*reinterpret_cast<std::uint8_t*>(&node->Value)=static_cast<std::uint8_t>(value);else node->Value=value;
   node->Expiry=record.Expiry;node->Hash=record.Hash;Copy_Object_Key_Record_Entry(node->Key,record.Key);++list.Size;auto* previous=head->Previous;node->Previous=previous;node->Next=head;head->Previous=node;previous->Next=node;
   Clear_Object_Key_Record(record.Key);changed|=1;Clear_Object_Key_Record(key);
  };
  if(effect->Population!=1.0f) {auto base=*reinterpret_cast<const std::int32_t*>(engine::modes::Action_Default_Field());auto adjusted=Round_Float_To_Int(static_cast<float>(base)*effect->Population);list_append(player->Population,static_cast<std::uint32_t>(adjusted)-static_cast<std::uint32_t>(base),false);}
  auto vector_append=[&](float factor,void* map) {
   if(factor==1.0f)return;auto delta=factor-1.0f;unsigned char key[0x20];auto* source=make_key(key);
   auto* vector=static_cast<game_stl::Vector<Battlefield_Record_UK>*>(Tree_Vector_Value_TA(map,&effect->Key));if(static_cast<std::uint64_t>(vector->End-vector->First)<16)Rebuild_Key_Vector_KQ(vector,16);
   Battlefield_Record_UK record;std::memcpy(&record.Value,&delta,4);record.Expiry=0xffffffff;Copy_Object_Key_Record_Entry(record.Key,source);record.Hash=crc32_bytes_Entry("",0,0);
   if(vector->Last==vector->End)Insert_Key_Triple_TE(vector,vector->Last,&record);else {auto* out=vector->Last;out->Value=record.Value;out->Expiry=record.Expiry;out->Hash=record.Hash;Copy_Object_Key_Record_Entry(out->Key,record.Key);++vector->Last;}
   Clear_Object_Key_Record(record.Key);changed|=1;Clear_Object_Key_Record(key);
  };
  vector_append(effect->Build,player->Build);vector_append(effect->Cost,player->Cost);vector_append(effect->Time,player->Time);
  if(effect->Flags[0]==1)list_append(player->Flags_A,1,true);
  if(effect->Flags[1]==1)list_append(player->Flags_B,1,true);
  if(effect->Flags[2]==1)list_append(player->Flags_C,1,true);
  if(effect->Flags[3]==1)list_append(player->Flags_D,1,true);
  if(effect->Flags[4]==1)list_append(player->Flags_E,1,true);
 }
 return changed;
}
REIMPL_REPLACE(0x1406f02c0,leaf::Apply_Battlefield_Modifiers_UK);
}

#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/foundation/string_vector_storage.hpp"
namespace {
// GameConstantsClass: names/types from XML descriptors at 140a33c90; stores from 1402c91c0.
struct Config_Color_UK { float Components[4]; };
struct Config_Interpolator_UK { void* VTable; std::uint8_t Enabled; unsigned char Pad[7]; game_stl::Vector<unsigned char> Samples; };
static_assert(offsetof(Config_Interpolator_UK,Enabled)==8);
static_assert(offsetof(Config_Interpolator_UK,Samples)==0x10);
static_assert(sizeof(Config_Interpolator_UK)==0x28);
#pragma pack(push,1)
struct Game_Constants_UK {
 std::uint8_t Loaded;
 unsigned char Gap60[0x3b];
 float Camera_Stop_Left;
 float Camera_Stop_Right;
 float Camera_Z_Position;
 std::uint8_t Space_Tactical_Camera_Locked;
 std::uint8_t Land_Tactical_Camera_Locked;
 unsigned char Gap144[0x46];
 game_stl::String LoopWaypointLineTextureName;
 game_stl::String WaypointLineTextureName;
 game_stl::String WaypointFlagModelName;
 std::uint32_t MaximumPoliticalControl;
 std::uint32_t MaximumStarbaseLevel;
 std::uint32_t MaximumGroundbaseLevel;
 std::uint32_t MaximumSpecialStructures;
 std::uint32_t MaximumSpecialStructuresLand;
 std::uint32_t MaximumSpecialStructuresSpace;
 float MaximumFleetMovementDistance;
 float TradeRouteMovementFactor;
 float Fleet_Maintenance_Update_Delay_Seconds;
 float Default_Defense_Adjust;
 float Space_Auto_Resolve_Delay_Seconds;
 float Land_Auto_Resolve_Delay_Seconds;
 float Production_Speed_Factor;
 float Political_Control_Change_Time_Seconds;
 unsigned char Gap304[0x8];
 std::uint8_t Political_Income_Curve_Enabled;
 unsigned char Gap312[0x7];
 game_stl::Vector<unsigned char> Political_Income_Samples;
 Config_Interpolator_UK Progressive_Taxation;
 float Income_Redistribution;
 float Credit_Cap_Per_Planet;
 float Fiscal_Cycle_Time_In_Secs;
 float Medium_Coin_Stack_Size;
 float Large_Coin_Stack_Size;
 float Black_Market_Income_Mult_Min;
 float Black_Market_Income_Mult_Max;
 std::uint32_t Num_Structures_For_Medium_Planet_Name;
 std::uint32_t Num_Structures_For_Large_Planet_Name;
 float GMC_InitialPitchAngleDegrees;
 float GMC_ZoomedPitchAngleDegrees;
 float GMC_InitialPullbackDistance;
 float GMC_ZoomedPullbackPlanetRadiusFraction;
 float GMC_ZoomedPositionOffsetPlanetRadiusFractions;
 float GMC_ZoomedPositionOffsetPlanetRadiusFractions_Y;
 float GMC_ZoomedPositionOffsetPlanetRadiusFractions_Z;
 float GMC_ZoomTime;
 float GMC_Battle_Zoom_Time;
 float GMC_Battle_Fade_Time;
 float Galactic_Right_Button_Scroll_Speed_Factor;
 float Galactic_Scroll_Plane;
 unsigned char Gap528[0x44];
 game_stl::String GUI_Movement_Click_Radar_Event_Name;
 game_stl::String GUI_Movement_Double_Click_Radar_Event_Name;
 game_stl::String GUI_Attack_Movement_Click_Radar_Event_Name;
 float GUI_Move_Acknowledge_Scale_Land;
 float GUI_Move_Acknowledge_Scale_Space;
 std::uint32_t Tactical_Edge_Scroll_Region;
 std::uint32_t Tactical_Max_Scroll_Speed;
 std::uint32_t Tactical_Min_Scroll_Speed;
 std::uint32_t Tactical_Offscreen_Scroll_Region;
 unsigned char Gap664[0x10];
 float Push_Scroll_Speed_Modifier;
 float Scroll_Deceleration_Factor;
 float Scroll_Acceleration_Factor;
 std::uint32_t Map_Preview_Image_Size;
 std::uint32_t Tooltip_Delay;
 std::uint32_t Encyclopedia_Delay;
 std::uint32_t Long_Encyclopedia_Delay;
 float Text_Reveal_Rate;
 std::uint32_t Subtitle_Line_Percent;
 float Japanese_ST_Line_Percent;
 float Telekinesis_Hover_Height;
 float Telekinesis_Transition_Time;
 float Telekinesis_Wobble_Cycle_Time;
 float Telekinesis_Wobble_Fade_Time;
 float Telekinesis_Max_Wobble_Angle;
 float Telekinesis_Max_Bob_Height;
 float Earthquake_Transition_Time;
 float Earthquake_Shake_Speed;
 float Earthquake_Shake_Magnitude;
 float Earthquake_Shake_Magnitude_Y;
 float Earthquake_Shake_Magnitude_Z;
 std::uint8_t AIUsesFogOfWarGalactic;
 std::uint8_t AIUsesFogOfWarSpace;
 std::uint8_t AIUsesFogOfWarLand;
 std::uint8_t SetupPhaseEnabled;
 std::uint8_t AlwaysBypassAutoResolve;
 std::uint8_t AutomaticAutoResolve;
 std::uint8_t AutoResolveVoteDefaultToTactical;
 unsigned char Gap756[0x1];
 std::uint32_t AutoResolveVoteDefaultTimeOut;
 std::uint8_t PlayModeSwitchMovies;
 unsigned char Gap768[0x7];
 game_stl::String Game_Scoring_Script_Name;
 std::uint8_t Pay_As_You_Go;
 std::uint8_t Use_Neutral_UI_Color;
 unsigned char Gap804[0x2];
 Config_Color_UK Neutral_UI_Color;
 Config_Color_UK Player_Color;
 Config_Color_UK Enemy_Color;
 float ShieldRechargeIntervalInSecs;
 float EnergyRechargeIntervalInSecs;
 float EnergyToShieldExchangeRate;
 Config_Color_UK Win_Message_Color;
 Config_Color_UK Lose_Message_Color;
 game_stl::String Win_Lose_Message_Font;
 std::uint32_t Win_Lose_Message_Font_Size;
 unsigned char Gap968[0x24];
 std::uint32_t Game_Play_UI_Credit_Font_Size;
 unsigned char Gap1008[0x24];
 std::uint32_t Game_Play_UI_Countdown_Font_Size;
 unsigned char Gap1048[0x24];
 std::uint32_t In_Game_Message_Default_Font_Size;
 unsigned char Gap1088[0x24];
 std::uint32_t Event_Message_Default_Font_Size;
 unsigned char Gap1128[0x24];
 std::uint32_t Bink_Player_Caption_Font_Size;
 unsigned char Gap1168[0x24];
 std::uint32_t Tool_Tip_Font_Size;
 unsigned char Gap1208[0x24];
 std::uint32_t Tool_Tip_Small_Font_Size;
 unsigned char Gap1248[0x24];
 std::uint32_t Command_Bar_Default_Font_Size;
 unsigned char Gap1288[0x24];
 std::uint32_t Text_Button_Default_Font_Size;
 unsigned char Gap1328[0x24];
 std::uint32_t Game_Object_Name_Font_Size;
 Config_Color_UK Battle_Pending_Message_Color;
 unsigned char Gap1352[0x4];
 game_stl::String Battle_Pending_Message_Font;
 std::uint32_t Battle_Pending_Message_Font_Size;
 float Battle_Pending_Message_Pos_X;
 float Battle_Pending_Message_Pos_Y;
 float MaxInfluenceTransitionAlignmentBonus;
 float MaxInfluenceTransitionAlignmentPenalty;
 float MaxCreditIncomeAlignmentBonus;
 float MaxCreditIncomeAlignmentPenalty;
 float MaxCombatAccuracyAlignmentBonus;
 float MaxCombatDamageAlignmentBonus;
 float MaxCombatSensorRangeAlignmentBonus;
 std::uint32_t MP_Default_Credits;
 std::uint32_t MP_Default_Start_Tech_Level;
 std::uint32_t MP_Default_Max_Tech_Level;
 std::uint32_t MP_Default_Allow_Auto_Resolve;
 std::uint32_t MP_Default_Game_Timer;
 std::uint32_t MP_Default_Win_Condition;
 std::uint32_t MP_Default_Win_Condition_Int_Param;
 float MP_Default_Win_Condition_Float_Param;
 std::uint8_t MP_Default_Allow_Heroes;
 std::uint8_t MP_Default_Allow_SuperWeapons;
 std::uint8_t MP_Default_Pre_Built_Base;
 std::uint8_t MP_Default_Allow_Random_Events;
 std::uint8_t MP_Default_Free_Starting_Units;
 unsigned char Gap1464[0x3];
 std::uint32_t MP_Default_Land_Tactical_Win_Condition;
 std::uint32_t MP_Default_Space_Tactical_Win_Condition;
 float Multiplayer_Losing_Team_Bonus_Credit_Percentage;
 float Max_Galactic_Zoom_Distance;
 float Min_Galactic_Zoom_Speed;
 float Max_Galactic_Zoom_Speed;
 float Galactic_Zoom_Acceleration;
 float Galactic_Zoom_Light_Level;
 unsigned char Gap1536[0x28];
 DynamicVectorClass<std::string> Random_Story_Triggers;
 unsigned char Gap1568[0x8];
 DynamicVectorClass<std::string> Random_Story_Rebel_Construction;
 DynamicVectorClass<std::string> Random_Story_Empire_Construction;
 DynamicVectorClass<std::string> Random_Story_Rebel_Destroy;
 DynamicVectorClass<std::string> Random_Story_Empire_Destroy;
 DynamicVectorClass<std::string> Random_Story_Rewards;
 DynamicVectorClass<std::string> Random_Story_Reward_Rebel_Buildable;
 DynamicVectorClass<std::string> Random_Story_Reward_Empire_Buildable;
 DynamicVectorClass<std::string> Random_Story_Reward_Rebel_Unit;
 DynamicVectorClass<std::string> Random_Story_Reward_Empire_Unit;
 float HardPoint_Target_Reticle_Enemy_Screen_Size;
 float HardPoint_Target_Reticle_Friendly_Screen_Size;
 DynamicVectorClass<std::string> HardPoint_Target_Reticle_Enemy_Texture[13];
 DynamicVectorClass<std::string> HardPoint_Target_Reticle_Enemy_Tracked_Texture[13];
 DynamicVectorClass<std::string> HardPoint_Target_Reticle_Friendly_Texture[13];
 DynamicVectorClass<std::string> HardPoint_Target_Reticle_Friendly_Tracked_Texture[13];
 unsigned char Gap3976[0x3a8];
 DynamicVectorClass<std::string> Debug_Hot_Key_Load_Map;
 DynamicVectorClass<std::string> Debug_Hot_Key_Load_Map_Script;
 game_stl::String Debug_Hot_Key_Load_Campaign;
 DynamicVectorClass<std::string> Activated_Slice_Ability_Names;
 DynamicVectorClass<std::string> Activated_Black_Market_Ability_Names;
 DynamicVectorClass<std::string> Activated_Sabotage_Ability_Names;
 DynamicVectorClass<std::string> Activated_Neutralize_Hero_Ability_Names;
 DynamicVectorClass<std::string> Activated_Siphon_Credits_Ability_Names;
 DynamicVectorClass<std::string> Activated_System_Spy_Ability_Names;
 unsigned char Gap4296[0x60];
 std::uint32_t Max_Ground_Forces_On_Planet;
 float Allow_Reinforcement_Percentage_Normalized;
 float AI_SpaceEvaluatorRegionSize;
 float AI_LandEvaluatorRegionSize;
 float AI_SpaceThreatDistanceFactor;
 float AI_LandThreatDistanceFactor;
 float AI_SpaceThreatTurnRateFactor;
 float AI_LandThreatTurnRateFactor;
 float AI_SpaceThreatLookAheadTime;
 float AI_LandThreatLookAheadTime;
 float AI_SpaceAreaThreatScaleFactor;
 float AI_LandAreaThreatScaleFactor;
 std::uint32_t AI_FogCellsPerThreatCell;
 float AI_SpaceThreatDecayStep;
 float AI_BuildTaskReservationSeconds;
 float AI_SpaceThreatRangeCap;
 float AI_LandThreatRangeCap;
 Config_Color_UK LandFOWColor;
 Config_Color_UK SpaceFOWColor;
 Config_Color_UK SpaceReinforceFOWColor;
 Config_Color_UK SetupPhaseFOWColor;
 Config_Color_UK SetupPhaseInvalidDragColor;
 Config_Color_UK Good_Ground_Color_Tint;
 Config_Color_UK Retreat_Color_Tint;
 unsigned char Gap4540[0x40];
 float SpaceFOWHeight;
 float DesiredLandFOWCellSize;
 float DesiredSpaceFOWCellSize;
 float SetupPhaseCountdownSeconds;
 float LandFOWRegrowTime;
 float SpaceFOWRegrowTime;
 std::uint8_t SpaceReinforceFeedbackOnlyWhileDragging;
 unsigned char Gap4568[0x3];
 std::uint32_t Water_Render_Target_Resolution;
 float Water_Clip_Plane_Offset;
 std::uint8_t Occlusion_Silhouettes_Enabled;
 unsigned char Gap4580[0x3];
 float Laser_Beam_Z_Scale_Factor;
 float Laser_Kite_Z_Scale_Factor;
 float Mouse_Over_Highlight_Scale;
 float Default_Hero_Respawn_Time;
 float MinimumDragDistance;
 float MinimumDragSelectDistance;
 unsigned char Gap4640[0x24];
 float GUI_Planet_Flash_Level;
 float GUI_Planet_Fade_Duration;
 float GUI_Tactical_Countdown_Timers_Screen_X;
 float GUI_Tactical_Countdown_Timers_Screen_Y;
 float GUI_Tactical_Countdown_Timers_Screen_Spacing;
 float GUI_Strategic_Countdown_Timers_Screen_X;
 float GUI_Strategic_Countdown_Timers_Screen_Y;
 float GUI_Strategic_Countdown_Timers_Screen_Spacing;
 std::uint32_t BeaconPlaceDelay;
 float CB_Flash_Duration;
 std::uint32_t CB_Flash_Count;
 std::uint32_t Icons_Per_Column;
 Config_Color_UK Hint_Text_Color;
 Config_Color_UK System_Text_Color;
 Config_Color_UK Task_Text_Color;
 Config_Color_UK Speech_Text_Color;
 float CB_Movie_Offset;
 float CB_Movie_Offset_Y;
 unsigned char Gap4816[0x38];
 Config_Color_UK CB_Movie_Color;
 unsigned char Gap5016[0xb8];
 std::uint32_t Encyclopedia_Layout_Count;
 std::uint32_t Encyclopedia_Population_Offset;
 std::uint32_t Encyclopedia_Name_Offset;
 std::uint32_t Encyclopedia_Cost_Offset;
 std::uint32_t Encyclopedia_Icon_X_Offset;
 std::uint32_t Encyclopedia_Icon_Y_Offset;
 std::uint32_t Encyclopedia_Class_Y_Offset;
 float Encyclopedia_Fade_Rate;
 float Encyclopedia_Min_Display_Time;
 unsigned char Gap5092[0x28];
 float WaypointLineLandDashLength;
 float WaypointLineLandGapLength;
 float WaypointLineLandDashVelocity;
 std::uint32_t MaxWaypointsPerPath;
 std::uint32_t SpacePathfindMaxExpansions;
 float CurrentPathCostCoefficientSpace;
 std::uint32_t SpacePathfindFrameDelayDelta;
 float SpacePathFailureDistanceCutoffCoefficient;
 float SpacePathFailureMaxExpansionsCoefficient;
 float SpacePathFailureForwardExpansionIncrement;
 float SpacePathFailureRotationExpansionIncrement;
 std::uint32_t SpacePathingTries;
 float SpaceStaticObstacleAvoidanceBonusDistance;
 float MinObstacleCostSpace;
 float MaxObstacleCostSpace;
 float ObstacleAreaOverlapForMaxSpace;
 float XYExpansionDistanceSpace;
 float MaxRotationsSpace;
 float MatchFacingDeltaSpace;
 float OccupationRadiusCoefficientSpace;
 float DestinationSearchRadiusIncrementSpace;
 std::uint8_t UseLinearCollisionChecks;
 unsigned char Gap5180[0x3];
 float WaitOperatorCostCoefficient;
 float WaitOperatorBaseFrameTime;
 float WaitOperatorSpeedCoefficient;
 float LandWaitOperatorSpeedCoefficient;
 float SpaceLocomotorFacingLookaheadAcc;
 float FinalFacing180Penalty;
 float SpecialAlignedOperatorBonus;
 float ThreatExpansionDistance;
 float OffMapCostPenalty;
 float MaxLandFormationFormupFrames;
 std::uint32_t SpaceObjectTrackingInterval;
 std::uint32_t SpaceObjectTrackingTreeCount;
 std::uint32_t LandObjectTrackingInterval;
 std::uint32_t LandObjectTrackingTreeCount;
 float MinObstacleCostLand;
 float MaxObstacleCostLand;
 float XYExpansionDistanceLand;
 std::uint8_t ShouldDisplayPredictionPaths;
 std::uint8_t ShouldDisplaySyncedPaths;
 unsigned char Gap5252[0x2];
 float SyncedFrameInterval;
 std::uint8_t ShowUnitAIPlanAttachment;
 unsigned char Gap5260[0x3];
 std::uint32_t ShowUnitAIPlanAttachment_Additional_1;
 float LandPredictionTimeInterval;
 float RepushDistance;
 float MinLandPredictionDistance;
 std::uint8_t ShouldSkipLandFormup;
 std::uint8_t ShouldInfantryTeamsSplitAcrossFormations;
 unsigned char Gap5280[0x2];
 float VehicleFormationRecruitmentDistance;
 float InfantryFormationRecruitmentDistance;
 std::uint32_t FramesPerCollisionCheck;
 std::uint32_t FramesPerPositionApproximationRebuild;
 float CloseEnoughAngleForMoveStart;
 float DynamicObstacleOverlapPenalty;
 std::uint32_t DynamicAvoidanceRectangleBound;
 std::uint8_t ShouldDisplayPotentialPath;
 unsigned char Gap5312[0x3];
 float TurnInPlaceSlowdownCorvette;
 float TurnInPlaceSlowdownFrigate;
 float TurnInPlaceSlowdownCapital;
 float FormationMinimumSideError;
 float FormationMaximumSideError;
 float ApproximationSmoothCosAngle;
 float ApproximationForwardDistance;
 float MinimumStoppedVsStoppedOverlapCoefficient;
 float MovingVsMovingLookAheadTime;
 float LandDestinationProximity;
 float LandTemporaryDestinationProximity;
 float BetweenFormationSpacing;
 float Destination_Collision_Query_Extension;
 std::uint32_t DynamicLandComplexityQuota;
 std::uint32_t DynamicLandQuotaResetInterval;
 float FinalFormationFacingMinimumAngle;
 float FinalFormationFacingDeltaCoefficient;
 float WalkAnimationCutoff;
 float DoubleClickMoveMaxSpeedRatio;
 float Fleeing_Infantry_Speed_Bonus;
 float IdleWalkBlendTime;
 float CrouchIdleWalkBlendTime;
 float MoveBlendTime;
 float CrouchMoveBlendTime;
 float TeamMoveBlendTime;
 float TeamCrouchMoveBlendTime;
 float InfantryTurnBlendTime;
 std::uint32_t MovementReevaluationFrameCount;
 float Engines_Disabled_Speed_Modifier;
 float Crouch_Move_Fire_Angle_Cutoff;
 std::uint32_t Max_Move_Frame_Delay;
 float Spread_Out_Spacing_Coefficient;
 float Max_Formation_Area;
 float Short_Range_Attack_Formation_Coefficient;
 float Solo_Attack_Range;
 float Base_Land_Targeting_Arc_Angle_Coefficient;
 std::uint8_t Rotate_Formation_Facing_Moves;
 std::uint8_t ShouldUseSpaceIdleMovement;
 unsigned char Gap5460[0x2];
 float SpaceIdleMovementSpeed;
 float SpaceIdlePathCullCoefficient;
 float IdleMovementFrames;
 float Asteroid_Field_Damage;
 float Asteroid_Field_Damage_Rate;
 float Shield_Flash_Scale;
 float Shield_Flash_Scale_Y;
 float Shield_Flash_Scale_Z;
 float Shield_Flash_Duration;
 float Hull_Vs_Hard_Points_Health_Constraint;
 float Low_Threat_Reachability_Tolerance;
 float Medium_Threat_Reachability_Tolerance;
 float High_Threat_Reachability_Tolerance;
 float Overrun_Auto_Resolve_Multiple;
 float AutoResolveAttritionAllowanceFactor;
 float AutoResolveTransportLosses;
 float AutoResolveDisplayTime;
 float RetreatAutoResolveLoserAttrition;
 float RetreatAutoResolveWinnerAttrition;
 float AutoResolveLoserAttrition;
 float AutoResolveWinnerAttrition;
 float Minimum_Tactical_Overrun_Time_In_Secs;
 float Tactical_Overrun_Multiple;
 float Space_Retreat_Allowed_Countdown_Seconds;
 float Land_Retreat_Allowed_Countdown_Seconds;
 float GripperCombatGridSnapDistance;
 float Object_Max_Speed_Multiplier_Galactic;
 float Object_Max_Speed_Multiplier_Space;
 float Object_Max_Speed_Multiplier_Land;
 float Object_Max_Health_Multiplier_Space;
 float Object_Max_Health_Multiplier_Land;
 std::uint8_t Auto_Rotate_For_Space_Targeting;
 std::uint8_t Auto_Adjust_Move_For_Space_Targeting;
 std::uint8_t In_Game_Cinematics;
 unsigned char Gap5588[0x1];
 float Production_Speed_Mod_Base_Vs_Tech_0;
 float Production_Speed_Mod_Base_Vs_Tech_1;
 float Production_Speed_Mod_Base_Vs_Tech_2;
 float Production_Speed_Mod_Base_Vs_Tech_3;
 float Production_Speed_Mod_Base_Vs_Tech_4;
 game_stl::Vector<unsigned char> Unit_Command_Rankings_By_Category;
 game_stl::Vector<unsigned char> Unit_Command_Ranking_Values;
 unsigned char Gap5728[0x48];
 game_stl::Vector<unsigned char> Damage_Types;
 game_stl::Vector<unsigned char> Armor_Types;
 game_stl::Vector<unsigned char> Damage_To_Armor_Mod;
 std::uint32_t Damage_To_Armor_Mod_Additional_6;
 unsigned char Gap5808[0x4];
 game_stl::Vector<unsigned char> Damage_Modifier_Keys;
 std::uint32_t Damage_To_Armor_Mod_Additional_14;
 unsigned char Gap5840[0x4];
 game_stl::Vector<unsigned char> Damage_Modifier_Values;
 unsigned char Gap71432[0x10020];
 std::uint8_t Display_Bink_Movie_Frames;
 unsigned char Gap71436[0x3];
 float Space_Retreat_Attrition_Factor;
 float Land_Retreat_Attrition_Factor;
 float Blockade_Run_Attrition_Factor;
 float Transport_Refill_Threshold;
 float Squadron_Refill_Threshold;
 float Space_Collidable_Grid_Cull_Size;
 float Land_Collidable_Grid_Cull_Size;
 float Space_Large_Ship_Grid_Cull_Size;
 std::uint32_t Min_Skirmish_Credits;
 std::uint32_t Max_Skirmish_Credits;
 float Tactical_Build_Time_Multiplier;
 std::uint64_t Raid_Force_Free_Object_Category_Mask;
 std::uint64_t Raid_Force_Limited_Object_Category_Mask;
 std::uint32_t Raid_Force_Max_Limited_Objects;
 std::uint32_t Raid_Force_Max_Heros;
 game_stl::String Raid_Force_Required_Faction;
 std::uint64_t Raid_Force_Extra_Limits;
 std::uint32_t Max_Build_Queue;
 float Elevated_Vulnerability_Duration;
 float Elevated_Vulnerability_Factor;
 float Space_Elevated_Vulnerability_Duration;
 float Space_Elevated_Vulnerability_Factor;
 std::uint32_t Space_Tactical_Unit_Cap;
 std::uint32_t Terrain_Resurface_Rand;
 float Terrain_Resurface_Tolerance;
 float Min_Game_Speed;
 float Max_Game_Speed;
 std::uint32_t Game_Speed_Trackbar_Steps;
 float Object_Importance_Decay_Factor;
 float Unit_Presence_Relaxation_Time;
 unsigned char Gap71624[0x1c];
 std::uint32_t Demo_Attract_Start_Timeout_Seconds;
 unsigned char Gap71656[0x1c];
 std::uint32_t Skirmish_Reinforcement_Delay_Frames;
 float Distribute_Credit_Quantum;
 Config_Interpolator_UK Diminishing_Firepower;
 float Ion_Storm_Shield_Disable_Time;
 float Nebula_Ability_Disable_Time;
 float Depleted_Shield_Disable_Time;
 float Force_Ability_Disable_Time;
 Config_Color_UK Nebula_Effect_Color;
 float Depleted_Shield_Damage_Increment;
 float Depleted_Shield_Regen_Cap;
 float Base_Shield_Speed_Modifier;
 float Base_Shield_Vulnerability_Modifier;
 float Hardpoint_Recharge_Cutoff_For_Opportunity_Fire;
 std::uint32_t Skirmish_Buy_Credits;
 float Battle_Load_Planet_Viewport;
 float Battle_Load_Planet_Viewport_Y;
 float Battle_Load_Planet_Viewport_Z;
 float Battle_Load_Planet_Viewport_W;
 float Team_Healthbar_Offset;
 float Saliency_Size;
 float Saliency_Power;
 float Saliency_X;
 float Saliency_Y;
 float Saliency_Health;
 float Saliency_Targets;
 float Saliency_Speed;
 float Planet_Reveal_Delay_Time;
 float Battle_Load_Planet_Direction;
 float Battle_Load_Planet_Direction_Y;
 float Battle_Load_Planet_Direction_Z;
 unsigned char Gap71836[0xc];
 float Base_Shield_Delay_Time;
 std::uint8_t Use_Reinforcement_Points;
 std::uint8_t Strategic_Queue_Tactical_Battles;
 unsigned char Gap71844[0x2];
 float Health_Bar_Scale;
 float Land_Health_Bar_Scale;
 float Min_Health_Bar_Scale;
 float Credits_Spacing;
 float Credits_Scroll_Rate;
 game_stl::String Credits_Font;
 std::uint32_t Credits_Font_Size;
 std::uint32_t Credits_Rows;
 float Credits_Top_Color;
 float Credits_Top_Color_Y;
 float Credits_Top_Color_Z;
 float Credits_Bottom_Color;
 float Credits_Bottom_Color_Y;
 float Credits_Bottom_Color_Z;
 float Credits_Header_Top_Color;
 float Credits_Header_Top_Color_Y;
 float Credits_Header_Top_Color_Z;
 float Credits_Header_Bottom_Color;
 float Credits_Header_Bottom_Color_Y;
 float Credits_Header_Bottom_Color_Z;
 float Credits_Margin;
 unsigned char Gap71992[0x24];
 float Credits_Logo_1_Width;
 float Credits_Logo_1_Height;
 float Credits_Logo_1_Y_Offset;
 unsigned char Gap72040[0x24];
 float Credits_Logo_2_Width;
 float Credits_Logo_2_Height;
 float Credits_Logo_2_Y_Offset;
 unsigned char Gap72088[0x24];
 float Credits_Logo_3_Width;
 float Credits_Logo_3_Height;
 float Credits_Logo_3_Y_Offset;
 unsigned char Gap72152[0x34];
 DynamicVectorClass<std::string> Object_Visual_Status_Particle_Attach_Bone_Names;
 unsigned char Gap72200[0x18];
 float Tractor_Beam_Width;
 unsigned char Gap72208[0x4];
 game_stl::String Tractor_Beam_Texture;
 std::uint32_t Tractor_Beam_Frames;
 Config_Color_UK Tractor_Beam_Color;
 unsigned char Gap72496[0xec];
 float Control_Point_Domination_Victory_Time_In_Secs;
 float Camera_FX_Manager_Letterbox_Height;
 unsigned char Gap72512[0x8];
 float Melee_Cutoff_Range;
 unsigned char Gap73256[0x2e4];
 std::uint32_t Battle_Pending_Timeout_Seconds;
 std::uint8_t Main_Menu_Demo_Attract_Mode;
 unsigned char Gap73264[0x3];
 float Under_Construction_Damage_Multiplier;
 std::uint32_t Indigenous_Spawn_Destruction_Reward;
 float Advisor_Hint_Interval;
 float Advisor_Hint_Duration;
 std::uint8_t Radar_Colorize_Selected_Units;
 unsigned char Gap73284[0x3];
 Config_Color_UK Radar_Selected_Units_Color;
 std::uint8_t Radar_Colorize_Multiplayer_Enemy;
 unsigned char Gap73304[0x3];
 Config_Color_UK Radar_Multiplayer_Enemy_Color;
 std::uint32_t Radar_Color_Mode;
 std::uint8_t Animate_During_Galactic_Mode_Pause;
 std::uint8_t Land_Base_Destruction_Forces_Retreat;
 std::uint8_t Space_Station_Destruction_Forces_Retreat;
 unsigned char Gap73328[0x1];
 float Space_Capture_Allowed_Countdown_Seconds;
 float Land_Capture_Allowed_Countdown_Seconds;
 float Space_Reinforcement_Collision_Check_Distance;
 float Health_Bar_Spacing;
 float Max_Bombing_Run_Interval_Seconds;
 float Min_Bombing_Run_Interval_Seconds;
 float Bombing_Run_Reduction_Per_Squadron_Percent;
 float Max_Bombard_Interval_Seconds;
 float Min_Bombard_Interval_Seconds;
 unsigned char Gap73400[0x24];
 float Override_Death_Persistence_Duration;
 std::uint8_t AI_Uses_Galactic_Pop_Cap;
 unsigned char Gap73408[0x3];
 float Space_Guard_Range;
 float Land_Guard_Range;
 float Auto_Resolve_Tactical_Multiplier;
 unsigned char Gap73552[0x84];
 float Corruption_Line_Radius;
 float Corruption_Line_Start_End_Offset;
 float Corruption_Line_Grow_Seconds;
 unsigned char Gap73580[0x10];
 float Corruption_Path_Width;
 unsigned char Gap73596[0xc];
 float Bribery_Fleet_Reveal_Range;
 unsigned char Gap73872[0x110];
 float Sensor_Jamming_Time;
 float Stealth_Detection_Time;
 unsigned char Gap73896[0x10];
 float First_Strike_Extra_Damage_Percent;
 float Garrisoned_Max_Attack_Distance_Multiplier;
 std::uint32_t Pathfinder_Slot_Index;
 unsigned char Gap74040[0x84];
 std::uint32_t Max_Remote_Bombs_Per_Player;
 unsigned char Gap74224[0xb4];
 std::uint32_t Tactical_Command_Bar_Buildable_Row_Count;
 std::uint32_t Strategic_Command_Bar_Buildable_Row_Count;
 std::uint32_t Master_Decal_Slot_Count;
};
#pragma pack(pop)
static_assert(offsetof(Game_Constants_UK,Loaded)==0x0);
static_assert(offsetof(Game_Constants_UK,Camera_Stop_Left)==0x3c);
static_assert(offsetof(Game_Constants_UK,Camera_Stop_Right)==0x40);
static_assert(offsetof(Game_Constants_UK,Camera_Z_Position)==0x44);
static_assert(offsetof(Game_Constants_UK,Space_Tactical_Camera_Locked)==0x48);
static_assert(offsetof(Game_Constants_UK,Land_Tactical_Camera_Locked)==0x49);
static_assert(offsetof(Game_Constants_UK,LoopWaypointLineTextureName)==0x90);
static_assert(offsetof(Game_Constants_UK,WaypointLineTextureName)==0xb0);
static_assert(offsetof(Game_Constants_UK,WaypointFlagModelName)==0xd0);
static_assert(offsetof(Game_Constants_UK,MaximumPoliticalControl)==0xf0);
static_assert(offsetof(Game_Constants_UK,MaximumStarbaseLevel)==0xf4);
static_assert(offsetof(Game_Constants_UK,MaximumGroundbaseLevel)==0xf8);
static_assert(offsetof(Game_Constants_UK,MaximumSpecialStructures)==0xfc);
static_assert(offsetof(Game_Constants_UK,MaximumSpecialStructuresLand)==0x100);
static_assert(offsetof(Game_Constants_UK,MaximumSpecialStructuresSpace)==0x104);
static_assert(offsetof(Game_Constants_UK,MaximumFleetMovementDistance)==0x108);
static_assert(offsetof(Game_Constants_UK,TradeRouteMovementFactor)==0x10c);
static_assert(offsetof(Game_Constants_UK,Fleet_Maintenance_Update_Delay_Seconds)==0x110);
static_assert(offsetof(Game_Constants_UK,Default_Defense_Adjust)==0x114);
static_assert(offsetof(Game_Constants_UK,Space_Auto_Resolve_Delay_Seconds)==0x118);
static_assert(offsetof(Game_Constants_UK,Land_Auto_Resolve_Delay_Seconds)==0x11c);
static_assert(offsetof(Game_Constants_UK,Production_Speed_Factor)==0x120);
static_assert(offsetof(Game_Constants_UK,Political_Control_Change_Time_Seconds)==0x124);
static_assert(offsetof(Game_Constants_UK,Political_Income_Curve_Enabled)==0x130);
static_assert(offsetof(Game_Constants_UK,Political_Income_Samples)==0x138);
static_assert(offsetof(Game_Constants_UK,Progressive_Taxation)==0x150);
static_assert(offsetof(Game_Constants_UK,Income_Redistribution)==0x178);
static_assert(offsetof(Game_Constants_UK,Credit_Cap_Per_Planet)==0x17c);
static_assert(offsetof(Game_Constants_UK,Fiscal_Cycle_Time_In_Secs)==0x180);
static_assert(offsetof(Game_Constants_UK,Medium_Coin_Stack_Size)==0x184);
static_assert(offsetof(Game_Constants_UK,Large_Coin_Stack_Size)==0x188);
static_assert(offsetof(Game_Constants_UK,Black_Market_Income_Mult_Min)==0x18c);
static_assert(offsetof(Game_Constants_UK,Black_Market_Income_Mult_Max)==0x190);
static_assert(offsetof(Game_Constants_UK,Num_Structures_For_Medium_Planet_Name)==0x194);
static_assert(offsetof(Game_Constants_UK,Num_Structures_For_Large_Planet_Name)==0x198);
static_assert(offsetof(Game_Constants_UK,GMC_InitialPitchAngleDegrees)==0x19c);
static_assert(offsetof(Game_Constants_UK,GMC_ZoomedPitchAngleDegrees)==0x1a0);
static_assert(offsetof(Game_Constants_UK,GMC_InitialPullbackDistance)==0x1a4);
static_assert(offsetof(Game_Constants_UK,GMC_ZoomedPullbackPlanetRadiusFraction)==0x1a8);
static_assert(offsetof(Game_Constants_UK,GMC_ZoomedPositionOffsetPlanetRadiusFractions)==0x1ac);
static_assert(offsetof(Game_Constants_UK,GMC_ZoomedPositionOffsetPlanetRadiusFractions_Y)==0x1b0);
static_assert(offsetof(Game_Constants_UK,GMC_ZoomedPositionOffsetPlanetRadiusFractions_Z)==0x1b4);
static_assert(offsetof(Game_Constants_UK,GMC_ZoomTime)==0x1b8);
static_assert(offsetof(Game_Constants_UK,GMC_Battle_Zoom_Time)==0x1bc);
static_assert(offsetof(Game_Constants_UK,GMC_Battle_Fade_Time)==0x1c0);
static_assert(offsetof(Game_Constants_UK,Galactic_Right_Button_Scroll_Speed_Factor)==0x1c4);
static_assert(offsetof(Game_Constants_UK,Galactic_Scroll_Plane)==0x1c8);
static_assert(offsetof(Game_Constants_UK,GUI_Movement_Click_Radar_Event_Name)==0x210);
static_assert(offsetof(Game_Constants_UK,GUI_Movement_Double_Click_Radar_Event_Name)==0x230);
static_assert(offsetof(Game_Constants_UK,GUI_Attack_Movement_Click_Radar_Event_Name)==0x250);
static_assert(offsetof(Game_Constants_UK,GUI_Move_Acknowledge_Scale_Land)==0x270);
static_assert(offsetof(Game_Constants_UK,GUI_Move_Acknowledge_Scale_Space)==0x274);
static_assert(offsetof(Game_Constants_UK,Tactical_Edge_Scroll_Region)==0x278);
static_assert(offsetof(Game_Constants_UK,Tactical_Max_Scroll_Speed)==0x27c);
static_assert(offsetof(Game_Constants_UK,Tactical_Min_Scroll_Speed)==0x280);
static_assert(offsetof(Game_Constants_UK,Tactical_Offscreen_Scroll_Region)==0x284);
static_assert(offsetof(Game_Constants_UK,Push_Scroll_Speed_Modifier)==0x298);
static_assert(offsetof(Game_Constants_UK,Scroll_Deceleration_Factor)==0x29c);
static_assert(offsetof(Game_Constants_UK,Scroll_Acceleration_Factor)==0x2a0);
static_assert(offsetof(Game_Constants_UK,Map_Preview_Image_Size)==0x2a4);
static_assert(offsetof(Game_Constants_UK,Tooltip_Delay)==0x2a8);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Delay)==0x2ac);
static_assert(offsetof(Game_Constants_UK,Long_Encyclopedia_Delay)==0x2b0);
static_assert(offsetof(Game_Constants_UK,Text_Reveal_Rate)==0x2b4);
static_assert(offsetof(Game_Constants_UK,Subtitle_Line_Percent)==0x2b8);
static_assert(offsetof(Game_Constants_UK,Japanese_ST_Line_Percent)==0x2bc);
static_assert(offsetof(Game_Constants_UK,Telekinesis_Hover_Height)==0x2c0);
static_assert(offsetof(Game_Constants_UK,Telekinesis_Transition_Time)==0x2c4);
static_assert(offsetof(Game_Constants_UK,Telekinesis_Wobble_Cycle_Time)==0x2c8);
static_assert(offsetof(Game_Constants_UK,Telekinesis_Wobble_Fade_Time)==0x2cc);
static_assert(offsetof(Game_Constants_UK,Telekinesis_Max_Wobble_Angle)==0x2d0);
static_assert(offsetof(Game_Constants_UK,Telekinesis_Max_Bob_Height)==0x2d4);
static_assert(offsetof(Game_Constants_UK,Earthquake_Transition_Time)==0x2d8);
static_assert(offsetof(Game_Constants_UK,Earthquake_Shake_Speed)==0x2dc);
static_assert(offsetof(Game_Constants_UK,Earthquake_Shake_Magnitude)==0x2e0);
static_assert(offsetof(Game_Constants_UK,Earthquake_Shake_Magnitude_Y)==0x2e4);
static_assert(offsetof(Game_Constants_UK,Earthquake_Shake_Magnitude_Z)==0x2e8);
static_assert(offsetof(Game_Constants_UK,AIUsesFogOfWarGalactic)==0x2ec);
static_assert(offsetof(Game_Constants_UK,AIUsesFogOfWarSpace)==0x2ed);
static_assert(offsetof(Game_Constants_UK,AIUsesFogOfWarLand)==0x2ee);
static_assert(offsetof(Game_Constants_UK,SetupPhaseEnabled)==0x2ef);
static_assert(offsetof(Game_Constants_UK,AlwaysBypassAutoResolve)==0x2f0);
static_assert(offsetof(Game_Constants_UK,AutomaticAutoResolve)==0x2f1);
static_assert(offsetof(Game_Constants_UK,AutoResolveVoteDefaultToTactical)==0x2f2);
static_assert(offsetof(Game_Constants_UK,AutoResolveVoteDefaultTimeOut)==0x2f4);
static_assert(offsetof(Game_Constants_UK,PlayModeSwitchMovies)==0x2f8);
static_assert(offsetof(Game_Constants_UK,Game_Scoring_Script_Name)==0x300);
static_assert(offsetof(Game_Constants_UK,Pay_As_You_Go)==0x320);
static_assert(offsetof(Game_Constants_UK,Use_Neutral_UI_Color)==0x321);
static_assert(offsetof(Game_Constants_UK,Neutral_UI_Color)==0x324);
static_assert(offsetof(Game_Constants_UK,Player_Color)==0x334);
static_assert(offsetof(Game_Constants_UK,Enemy_Color)==0x344);
static_assert(offsetof(Game_Constants_UK,ShieldRechargeIntervalInSecs)==0x354);
static_assert(offsetof(Game_Constants_UK,EnergyRechargeIntervalInSecs)==0x358);
static_assert(offsetof(Game_Constants_UK,EnergyToShieldExchangeRate)==0x35c);
static_assert(offsetof(Game_Constants_UK,Win_Message_Color)==0x360);
static_assert(offsetof(Game_Constants_UK,Lose_Message_Color)==0x370);
static_assert(offsetof(Game_Constants_UK,Win_Lose_Message_Font)==0x380);
static_assert(offsetof(Game_Constants_UK,Win_Lose_Message_Font_Size)==0x3a0);
static_assert(offsetof(Game_Constants_UK,Game_Play_UI_Credit_Font_Size)==0x3c8);
static_assert(offsetof(Game_Constants_UK,Game_Play_UI_Countdown_Font_Size)==0x3f0);
static_assert(offsetof(Game_Constants_UK,In_Game_Message_Default_Font_Size)==0x418);
static_assert(offsetof(Game_Constants_UK,Event_Message_Default_Font_Size)==0x440);
static_assert(offsetof(Game_Constants_UK,Bink_Player_Caption_Font_Size)==0x468);
static_assert(offsetof(Game_Constants_UK,Tool_Tip_Font_Size)==0x490);
static_assert(offsetof(Game_Constants_UK,Tool_Tip_Small_Font_Size)==0x4b8);
static_assert(offsetof(Game_Constants_UK,Command_Bar_Default_Font_Size)==0x4e0);
static_assert(offsetof(Game_Constants_UK,Text_Button_Default_Font_Size)==0x508);
static_assert(offsetof(Game_Constants_UK,Game_Object_Name_Font_Size)==0x530);
static_assert(offsetof(Game_Constants_UK,Battle_Pending_Message_Color)==0x534);
static_assert(offsetof(Game_Constants_UK,Battle_Pending_Message_Font)==0x548);
static_assert(offsetof(Game_Constants_UK,Battle_Pending_Message_Font_Size)==0x568);
static_assert(offsetof(Game_Constants_UK,Battle_Pending_Message_Pos_X)==0x56c);
static_assert(offsetof(Game_Constants_UK,Battle_Pending_Message_Pos_Y)==0x570);
static_assert(offsetof(Game_Constants_UK,MaxInfluenceTransitionAlignmentBonus)==0x574);
static_assert(offsetof(Game_Constants_UK,MaxInfluenceTransitionAlignmentPenalty)==0x578);
static_assert(offsetof(Game_Constants_UK,MaxCreditIncomeAlignmentBonus)==0x57c);
static_assert(offsetof(Game_Constants_UK,MaxCreditIncomeAlignmentPenalty)==0x580);
static_assert(offsetof(Game_Constants_UK,MaxCombatAccuracyAlignmentBonus)==0x584);
static_assert(offsetof(Game_Constants_UK,MaxCombatDamageAlignmentBonus)==0x588);
static_assert(offsetof(Game_Constants_UK,MaxCombatSensorRangeAlignmentBonus)==0x58c);
static_assert(offsetof(Game_Constants_UK,MP_Default_Credits)==0x590);
static_assert(offsetof(Game_Constants_UK,MP_Default_Start_Tech_Level)==0x594);
static_assert(offsetof(Game_Constants_UK,MP_Default_Max_Tech_Level)==0x598);
static_assert(offsetof(Game_Constants_UK,MP_Default_Allow_Auto_Resolve)==0x59c);
static_assert(offsetof(Game_Constants_UK,MP_Default_Game_Timer)==0x5a0);
static_assert(offsetof(Game_Constants_UK,MP_Default_Win_Condition)==0x5a4);
static_assert(offsetof(Game_Constants_UK,MP_Default_Win_Condition_Int_Param)==0x5a8);
static_assert(offsetof(Game_Constants_UK,MP_Default_Win_Condition_Float_Param)==0x5ac);
static_assert(offsetof(Game_Constants_UK,MP_Default_Allow_Heroes)==0x5b0);
static_assert(offsetof(Game_Constants_UK,MP_Default_Allow_SuperWeapons)==0x5b1);
static_assert(offsetof(Game_Constants_UK,MP_Default_Pre_Built_Base)==0x5b2);
static_assert(offsetof(Game_Constants_UK,MP_Default_Allow_Random_Events)==0x5b3);
static_assert(offsetof(Game_Constants_UK,MP_Default_Free_Starting_Units)==0x5b4);
static_assert(offsetof(Game_Constants_UK,MP_Default_Land_Tactical_Win_Condition)==0x5b8);
static_assert(offsetof(Game_Constants_UK,MP_Default_Space_Tactical_Win_Condition)==0x5bc);
static_assert(offsetof(Game_Constants_UK,Multiplayer_Losing_Team_Bonus_Credit_Percentage)==0x5c0);
static_assert(offsetof(Game_Constants_UK,Max_Galactic_Zoom_Distance)==0x5c4);
static_assert(offsetof(Game_Constants_UK,Min_Galactic_Zoom_Speed)==0x5c8);
static_assert(offsetof(Game_Constants_UK,Max_Galactic_Zoom_Speed)==0x5cc);
static_assert(offsetof(Game_Constants_UK,Galactic_Zoom_Acceleration)==0x5d0);
static_assert(offsetof(Game_Constants_UK,Galactic_Zoom_Light_Level)==0x5d4);
static_assert(offsetof(Game_Constants_UK,Random_Story_Triggers)==0x600);
static_assert(offsetof(Game_Constants_UK,Random_Story_Rebel_Construction)==0x620);
static_assert(offsetof(Game_Constants_UK,Random_Story_Empire_Construction)==0x638);
static_assert(offsetof(Game_Constants_UK,Random_Story_Rebel_Destroy)==0x650);
static_assert(offsetof(Game_Constants_UK,Random_Story_Empire_Destroy)==0x668);
static_assert(offsetof(Game_Constants_UK,Random_Story_Rewards)==0x680);
static_assert(offsetof(Game_Constants_UK,Random_Story_Reward_Rebel_Buildable)==0x698);
static_assert(offsetof(Game_Constants_UK,Random_Story_Reward_Empire_Buildable)==0x6b0);
static_assert(offsetof(Game_Constants_UK,Random_Story_Reward_Rebel_Unit)==0x6c8);
static_assert(offsetof(Game_Constants_UK,Random_Story_Reward_Empire_Unit)==0x6e0);
static_assert(offsetof(Game_Constants_UK,HardPoint_Target_Reticle_Enemy_Screen_Size)==0x6f8);
static_assert(offsetof(Game_Constants_UK,HardPoint_Target_Reticle_Friendly_Screen_Size)==0x6fc);
static_assert(offsetof(Game_Constants_UK,HardPoint_Target_Reticle_Enemy_Texture)==0x700);
static_assert(offsetof(Game_Constants_UK,HardPoint_Target_Reticle_Enemy_Tracked_Texture)==0x838);
static_assert(offsetof(Game_Constants_UK,HardPoint_Target_Reticle_Friendly_Texture)==0x970);
static_assert(offsetof(Game_Constants_UK,HardPoint_Target_Reticle_Friendly_Tracked_Texture)==0xaa8);
static_assert(offsetof(Game_Constants_UK,Debug_Hot_Key_Load_Map)==0xf88);
static_assert(offsetof(Game_Constants_UK,Debug_Hot_Key_Load_Map_Script)==0xfa0);
static_assert(offsetof(Game_Constants_UK,Debug_Hot_Key_Load_Campaign)==0xfb8);
static_assert(offsetof(Game_Constants_UK,Activated_Slice_Ability_Names)==0xfd8);
static_assert(offsetof(Game_Constants_UK,Activated_Black_Market_Ability_Names)==0xff0);
static_assert(offsetof(Game_Constants_UK,Activated_Sabotage_Ability_Names)==0x1008);
static_assert(offsetof(Game_Constants_UK,Activated_Neutralize_Hero_Ability_Names)==0x1020);
static_assert(offsetof(Game_Constants_UK,Activated_Siphon_Credits_Ability_Names)==0x1038);
static_assert(offsetof(Game_Constants_UK,Activated_System_Spy_Ability_Names)==0x1050);
static_assert(offsetof(Game_Constants_UK,Max_Ground_Forces_On_Planet)==0x10c8);
static_assert(offsetof(Game_Constants_UK,Allow_Reinforcement_Percentage_Normalized)==0x10cc);
static_assert(offsetof(Game_Constants_UK,AI_SpaceEvaluatorRegionSize)==0x10d0);
static_assert(offsetof(Game_Constants_UK,AI_LandEvaluatorRegionSize)==0x10d4);
static_assert(offsetof(Game_Constants_UK,AI_SpaceThreatDistanceFactor)==0x10d8);
static_assert(offsetof(Game_Constants_UK,AI_LandThreatDistanceFactor)==0x10dc);
static_assert(offsetof(Game_Constants_UK,AI_SpaceThreatTurnRateFactor)==0x10e0);
static_assert(offsetof(Game_Constants_UK,AI_LandThreatTurnRateFactor)==0x10e4);
static_assert(offsetof(Game_Constants_UK,AI_SpaceThreatLookAheadTime)==0x10e8);
static_assert(offsetof(Game_Constants_UK,AI_LandThreatLookAheadTime)==0x10ec);
static_assert(offsetof(Game_Constants_UK,AI_SpaceAreaThreatScaleFactor)==0x10f0);
static_assert(offsetof(Game_Constants_UK,AI_LandAreaThreatScaleFactor)==0x10f4);
static_assert(offsetof(Game_Constants_UK,AI_FogCellsPerThreatCell)==0x10f8);
static_assert(offsetof(Game_Constants_UK,AI_SpaceThreatDecayStep)==0x10fc);
static_assert(offsetof(Game_Constants_UK,AI_BuildTaskReservationSeconds)==0x1100);
static_assert(offsetof(Game_Constants_UK,AI_SpaceThreatRangeCap)==0x1104);
static_assert(offsetof(Game_Constants_UK,AI_LandThreatRangeCap)==0x1108);
static_assert(offsetof(Game_Constants_UK,LandFOWColor)==0x110c);
static_assert(offsetof(Game_Constants_UK,SpaceFOWColor)==0x111c);
static_assert(offsetof(Game_Constants_UK,SpaceReinforceFOWColor)==0x112c);
static_assert(offsetof(Game_Constants_UK,SetupPhaseFOWColor)==0x113c);
static_assert(offsetof(Game_Constants_UK,SetupPhaseInvalidDragColor)==0x114c);
static_assert(offsetof(Game_Constants_UK,Good_Ground_Color_Tint)==0x115c);
static_assert(offsetof(Game_Constants_UK,Retreat_Color_Tint)==0x116c);
static_assert(offsetof(Game_Constants_UK,SpaceFOWHeight)==0x11bc);
static_assert(offsetof(Game_Constants_UK,DesiredLandFOWCellSize)==0x11c0);
static_assert(offsetof(Game_Constants_UK,DesiredSpaceFOWCellSize)==0x11c4);
static_assert(offsetof(Game_Constants_UK,SetupPhaseCountdownSeconds)==0x11c8);
static_assert(offsetof(Game_Constants_UK,LandFOWRegrowTime)==0x11cc);
static_assert(offsetof(Game_Constants_UK,SpaceFOWRegrowTime)==0x11d0);
static_assert(offsetof(Game_Constants_UK,SpaceReinforceFeedbackOnlyWhileDragging)==0x11d4);
static_assert(offsetof(Game_Constants_UK,Water_Render_Target_Resolution)==0x11d8);
static_assert(offsetof(Game_Constants_UK,Water_Clip_Plane_Offset)==0x11dc);
static_assert(offsetof(Game_Constants_UK,Occlusion_Silhouettes_Enabled)==0x11e0);
static_assert(offsetof(Game_Constants_UK,Laser_Beam_Z_Scale_Factor)==0x11e4);
static_assert(offsetof(Game_Constants_UK,Laser_Kite_Z_Scale_Factor)==0x11e8);
static_assert(offsetof(Game_Constants_UK,Mouse_Over_Highlight_Scale)==0x11ec);
static_assert(offsetof(Game_Constants_UK,Default_Hero_Respawn_Time)==0x11f0);
static_assert(offsetof(Game_Constants_UK,MinimumDragDistance)==0x11f4);
static_assert(offsetof(Game_Constants_UK,MinimumDragSelectDistance)==0x11f8);
static_assert(offsetof(Game_Constants_UK,GUI_Planet_Flash_Level)==0x1220);
static_assert(offsetof(Game_Constants_UK,GUI_Planet_Fade_Duration)==0x1224);
static_assert(offsetof(Game_Constants_UK,GUI_Tactical_Countdown_Timers_Screen_X)==0x1228);
static_assert(offsetof(Game_Constants_UK,GUI_Tactical_Countdown_Timers_Screen_Y)==0x122c);
static_assert(offsetof(Game_Constants_UK,GUI_Tactical_Countdown_Timers_Screen_Spacing)==0x1230);
static_assert(offsetof(Game_Constants_UK,GUI_Strategic_Countdown_Timers_Screen_X)==0x1234);
static_assert(offsetof(Game_Constants_UK,GUI_Strategic_Countdown_Timers_Screen_Y)==0x1238);
static_assert(offsetof(Game_Constants_UK,GUI_Strategic_Countdown_Timers_Screen_Spacing)==0x123c);
static_assert(offsetof(Game_Constants_UK,BeaconPlaceDelay)==0x1240);
static_assert(offsetof(Game_Constants_UK,CB_Flash_Duration)==0x1244);
static_assert(offsetof(Game_Constants_UK,CB_Flash_Count)==0x1248);
static_assert(offsetof(Game_Constants_UK,Icons_Per_Column)==0x124c);
static_assert(offsetof(Game_Constants_UK,Hint_Text_Color)==0x1250);
static_assert(offsetof(Game_Constants_UK,System_Text_Color)==0x1260);
static_assert(offsetof(Game_Constants_UK,Task_Text_Color)==0x1270);
static_assert(offsetof(Game_Constants_UK,Speech_Text_Color)==0x1280);
static_assert(offsetof(Game_Constants_UK,CB_Movie_Offset)==0x1290);
static_assert(offsetof(Game_Constants_UK,CB_Movie_Offset_Y)==0x1294);
static_assert(offsetof(Game_Constants_UK,CB_Movie_Color)==0x12d0);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Layout_Count)==0x1398);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Population_Offset)==0x139c);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Name_Offset)==0x13a0);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Cost_Offset)==0x13a4);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Icon_X_Offset)==0x13a8);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Icon_Y_Offset)==0x13ac);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Class_Y_Offset)==0x13b0);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Fade_Rate)==0x13b4);
static_assert(offsetof(Game_Constants_UK,Encyclopedia_Min_Display_Time)==0x13b8);
static_assert(offsetof(Game_Constants_UK,WaypointLineLandDashLength)==0x13e4);
static_assert(offsetof(Game_Constants_UK,WaypointLineLandGapLength)==0x13e8);
static_assert(offsetof(Game_Constants_UK,WaypointLineLandDashVelocity)==0x13ec);
static_assert(offsetof(Game_Constants_UK,MaxWaypointsPerPath)==0x13f0);
static_assert(offsetof(Game_Constants_UK,SpacePathfindMaxExpansions)==0x13f4);
static_assert(offsetof(Game_Constants_UK,CurrentPathCostCoefficientSpace)==0x13f8);
static_assert(offsetof(Game_Constants_UK,SpacePathfindFrameDelayDelta)==0x13fc);
static_assert(offsetof(Game_Constants_UK,SpacePathFailureDistanceCutoffCoefficient)==0x1400);
static_assert(offsetof(Game_Constants_UK,SpacePathFailureMaxExpansionsCoefficient)==0x1404);
static_assert(offsetof(Game_Constants_UK,SpacePathFailureForwardExpansionIncrement)==0x1408);
static_assert(offsetof(Game_Constants_UK,SpacePathFailureRotationExpansionIncrement)==0x140c);
static_assert(offsetof(Game_Constants_UK,SpacePathingTries)==0x1410);
static_assert(offsetof(Game_Constants_UK,SpaceStaticObstacleAvoidanceBonusDistance)==0x1414);
static_assert(offsetof(Game_Constants_UK,MinObstacleCostSpace)==0x1418);
static_assert(offsetof(Game_Constants_UK,MaxObstacleCostSpace)==0x141c);
static_assert(offsetof(Game_Constants_UK,ObstacleAreaOverlapForMaxSpace)==0x1420);
static_assert(offsetof(Game_Constants_UK,XYExpansionDistanceSpace)==0x1424);
static_assert(offsetof(Game_Constants_UK,MaxRotationsSpace)==0x1428);
static_assert(offsetof(Game_Constants_UK,MatchFacingDeltaSpace)==0x142c);
static_assert(offsetof(Game_Constants_UK,OccupationRadiusCoefficientSpace)==0x1430);
static_assert(offsetof(Game_Constants_UK,DestinationSearchRadiusIncrementSpace)==0x1434);
static_assert(offsetof(Game_Constants_UK,UseLinearCollisionChecks)==0x1438);
static_assert(offsetof(Game_Constants_UK,WaitOperatorCostCoefficient)==0x143c);
static_assert(offsetof(Game_Constants_UK,WaitOperatorBaseFrameTime)==0x1440);
static_assert(offsetof(Game_Constants_UK,WaitOperatorSpeedCoefficient)==0x1444);
static_assert(offsetof(Game_Constants_UK,LandWaitOperatorSpeedCoefficient)==0x1448);
static_assert(offsetof(Game_Constants_UK,SpaceLocomotorFacingLookaheadAcc)==0x144c);
static_assert(offsetof(Game_Constants_UK,FinalFacing180Penalty)==0x1450);
static_assert(offsetof(Game_Constants_UK,SpecialAlignedOperatorBonus)==0x1454);
static_assert(offsetof(Game_Constants_UK,ThreatExpansionDistance)==0x1458);
static_assert(offsetof(Game_Constants_UK,OffMapCostPenalty)==0x145c);
static_assert(offsetof(Game_Constants_UK,MaxLandFormationFormupFrames)==0x1460);
static_assert(offsetof(Game_Constants_UK,SpaceObjectTrackingInterval)==0x1464);
static_assert(offsetof(Game_Constants_UK,SpaceObjectTrackingTreeCount)==0x1468);
static_assert(offsetof(Game_Constants_UK,LandObjectTrackingInterval)==0x146c);
static_assert(offsetof(Game_Constants_UK,LandObjectTrackingTreeCount)==0x1470);
static_assert(offsetof(Game_Constants_UK,MinObstacleCostLand)==0x1474);
static_assert(offsetof(Game_Constants_UK,MaxObstacleCostLand)==0x1478);
static_assert(offsetof(Game_Constants_UK,XYExpansionDistanceLand)==0x147c);
static_assert(offsetof(Game_Constants_UK,ShouldDisplayPredictionPaths)==0x1480);
static_assert(offsetof(Game_Constants_UK,ShouldDisplaySyncedPaths)==0x1481);
static_assert(offsetof(Game_Constants_UK,SyncedFrameInterval)==0x1484);
static_assert(offsetof(Game_Constants_UK,ShowUnitAIPlanAttachment)==0x1488);
static_assert(offsetof(Game_Constants_UK,ShowUnitAIPlanAttachment_Additional_1)==0x148c);
static_assert(offsetof(Game_Constants_UK,LandPredictionTimeInterval)==0x1490);
static_assert(offsetof(Game_Constants_UK,RepushDistance)==0x1494);
static_assert(offsetof(Game_Constants_UK,MinLandPredictionDistance)==0x1498);
static_assert(offsetof(Game_Constants_UK,ShouldSkipLandFormup)==0x149c);
static_assert(offsetof(Game_Constants_UK,ShouldInfantryTeamsSplitAcrossFormations)==0x149d);
static_assert(offsetof(Game_Constants_UK,VehicleFormationRecruitmentDistance)==0x14a0);
static_assert(offsetof(Game_Constants_UK,InfantryFormationRecruitmentDistance)==0x14a4);
static_assert(offsetof(Game_Constants_UK,FramesPerCollisionCheck)==0x14a8);
static_assert(offsetof(Game_Constants_UK,FramesPerPositionApproximationRebuild)==0x14ac);
static_assert(offsetof(Game_Constants_UK,CloseEnoughAngleForMoveStart)==0x14b0);
static_assert(offsetof(Game_Constants_UK,DynamicObstacleOverlapPenalty)==0x14b4);
static_assert(offsetof(Game_Constants_UK,DynamicAvoidanceRectangleBound)==0x14b8);
static_assert(offsetof(Game_Constants_UK,ShouldDisplayPotentialPath)==0x14bc);
static_assert(offsetof(Game_Constants_UK,TurnInPlaceSlowdownCorvette)==0x14c0);
static_assert(offsetof(Game_Constants_UK,TurnInPlaceSlowdownFrigate)==0x14c4);
static_assert(offsetof(Game_Constants_UK,TurnInPlaceSlowdownCapital)==0x14c8);
static_assert(offsetof(Game_Constants_UK,FormationMinimumSideError)==0x14cc);
static_assert(offsetof(Game_Constants_UK,FormationMaximumSideError)==0x14d0);
static_assert(offsetof(Game_Constants_UK,ApproximationSmoothCosAngle)==0x14d4);
static_assert(offsetof(Game_Constants_UK,ApproximationForwardDistance)==0x14d8);
static_assert(offsetof(Game_Constants_UK,MinimumStoppedVsStoppedOverlapCoefficient)==0x14dc);
static_assert(offsetof(Game_Constants_UK,MovingVsMovingLookAheadTime)==0x14e0);
static_assert(offsetof(Game_Constants_UK,LandDestinationProximity)==0x14e4);
static_assert(offsetof(Game_Constants_UK,LandTemporaryDestinationProximity)==0x14e8);
static_assert(offsetof(Game_Constants_UK,BetweenFormationSpacing)==0x14ec);
static_assert(offsetof(Game_Constants_UK,Destination_Collision_Query_Extension)==0x14f0);
static_assert(offsetof(Game_Constants_UK,DynamicLandComplexityQuota)==0x14f4);
static_assert(offsetof(Game_Constants_UK,DynamicLandQuotaResetInterval)==0x14f8);
static_assert(offsetof(Game_Constants_UK,FinalFormationFacingMinimumAngle)==0x14fc);
static_assert(offsetof(Game_Constants_UK,FinalFormationFacingDeltaCoefficient)==0x1500);
static_assert(offsetof(Game_Constants_UK,WalkAnimationCutoff)==0x1504);
static_assert(offsetof(Game_Constants_UK,DoubleClickMoveMaxSpeedRatio)==0x1508);
static_assert(offsetof(Game_Constants_UK,Fleeing_Infantry_Speed_Bonus)==0x150c);
static_assert(offsetof(Game_Constants_UK,IdleWalkBlendTime)==0x1510);
static_assert(offsetof(Game_Constants_UK,CrouchIdleWalkBlendTime)==0x1514);
static_assert(offsetof(Game_Constants_UK,MoveBlendTime)==0x1518);
static_assert(offsetof(Game_Constants_UK,CrouchMoveBlendTime)==0x151c);
static_assert(offsetof(Game_Constants_UK,TeamMoveBlendTime)==0x1520);
static_assert(offsetof(Game_Constants_UK,TeamCrouchMoveBlendTime)==0x1524);
static_assert(offsetof(Game_Constants_UK,InfantryTurnBlendTime)==0x1528);
static_assert(offsetof(Game_Constants_UK,MovementReevaluationFrameCount)==0x152c);
static_assert(offsetof(Game_Constants_UK,Engines_Disabled_Speed_Modifier)==0x1530);
static_assert(offsetof(Game_Constants_UK,Crouch_Move_Fire_Angle_Cutoff)==0x1534);
static_assert(offsetof(Game_Constants_UK,Max_Move_Frame_Delay)==0x1538);
static_assert(offsetof(Game_Constants_UK,Spread_Out_Spacing_Coefficient)==0x153c);
static_assert(offsetof(Game_Constants_UK,Max_Formation_Area)==0x1540);
static_assert(offsetof(Game_Constants_UK,Short_Range_Attack_Formation_Coefficient)==0x1544);
static_assert(offsetof(Game_Constants_UK,Solo_Attack_Range)==0x1548);
static_assert(offsetof(Game_Constants_UK,Base_Land_Targeting_Arc_Angle_Coefficient)==0x154c);
static_assert(offsetof(Game_Constants_UK,Rotate_Formation_Facing_Moves)==0x1550);
static_assert(offsetof(Game_Constants_UK,ShouldUseSpaceIdleMovement)==0x1551);
static_assert(offsetof(Game_Constants_UK,SpaceIdleMovementSpeed)==0x1554);
static_assert(offsetof(Game_Constants_UK,SpaceIdlePathCullCoefficient)==0x1558);
static_assert(offsetof(Game_Constants_UK,IdleMovementFrames)==0x155c);
static_assert(offsetof(Game_Constants_UK,Asteroid_Field_Damage)==0x1560);
static_assert(offsetof(Game_Constants_UK,Asteroid_Field_Damage_Rate)==0x1564);
static_assert(offsetof(Game_Constants_UK,Shield_Flash_Scale)==0x1568);
static_assert(offsetof(Game_Constants_UK,Shield_Flash_Scale_Y)==0x156c);
static_assert(offsetof(Game_Constants_UK,Shield_Flash_Scale_Z)==0x1570);
static_assert(offsetof(Game_Constants_UK,Shield_Flash_Duration)==0x1574);
static_assert(offsetof(Game_Constants_UK,Hull_Vs_Hard_Points_Health_Constraint)==0x1578);
static_assert(offsetof(Game_Constants_UK,Low_Threat_Reachability_Tolerance)==0x157c);
static_assert(offsetof(Game_Constants_UK,Medium_Threat_Reachability_Tolerance)==0x1580);
static_assert(offsetof(Game_Constants_UK,High_Threat_Reachability_Tolerance)==0x1584);
static_assert(offsetof(Game_Constants_UK,Overrun_Auto_Resolve_Multiple)==0x1588);
static_assert(offsetof(Game_Constants_UK,AutoResolveAttritionAllowanceFactor)==0x158c);
static_assert(offsetof(Game_Constants_UK,AutoResolveTransportLosses)==0x1590);
static_assert(offsetof(Game_Constants_UK,AutoResolveDisplayTime)==0x1594);
static_assert(offsetof(Game_Constants_UK,RetreatAutoResolveLoserAttrition)==0x1598);
static_assert(offsetof(Game_Constants_UK,RetreatAutoResolveWinnerAttrition)==0x159c);
static_assert(offsetof(Game_Constants_UK,AutoResolveLoserAttrition)==0x15a0);
static_assert(offsetof(Game_Constants_UK,AutoResolveWinnerAttrition)==0x15a4);
static_assert(offsetof(Game_Constants_UK,Minimum_Tactical_Overrun_Time_In_Secs)==0x15a8);
static_assert(offsetof(Game_Constants_UK,Tactical_Overrun_Multiple)==0x15ac);
static_assert(offsetof(Game_Constants_UK,Space_Retreat_Allowed_Countdown_Seconds)==0x15b0);
static_assert(offsetof(Game_Constants_UK,Land_Retreat_Allowed_Countdown_Seconds)==0x15b4);
static_assert(offsetof(Game_Constants_UK,GripperCombatGridSnapDistance)==0x15b8);
static_assert(offsetof(Game_Constants_UK,Object_Max_Speed_Multiplier_Galactic)==0x15bc);
static_assert(offsetof(Game_Constants_UK,Object_Max_Speed_Multiplier_Space)==0x15c0);
static_assert(offsetof(Game_Constants_UK,Object_Max_Speed_Multiplier_Land)==0x15c4);
static_assert(offsetof(Game_Constants_UK,Object_Max_Health_Multiplier_Space)==0x15c8);
static_assert(offsetof(Game_Constants_UK,Object_Max_Health_Multiplier_Land)==0x15cc);
static_assert(offsetof(Game_Constants_UK,Auto_Rotate_For_Space_Targeting)==0x15d0);
static_assert(offsetof(Game_Constants_UK,Auto_Adjust_Move_For_Space_Targeting)==0x15d1);
static_assert(offsetof(Game_Constants_UK,In_Game_Cinematics)==0x15d2);
static_assert(offsetof(Game_Constants_UK,Production_Speed_Mod_Base_Vs_Tech_0)==0x15d4);
static_assert(offsetof(Game_Constants_UK,Production_Speed_Mod_Base_Vs_Tech_1)==0x15d8);
static_assert(offsetof(Game_Constants_UK,Production_Speed_Mod_Base_Vs_Tech_2)==0x15dc);
static_assert(offsetof(Game_Constants_UK,Production_Speed_Mod_Base_Vs_Tech_3)==0x15e0);
static_assert(offsetof(Game_Constants_UK,Production_Speed_Mod_Base_Vs_Tech_4)==0x15e4);
static_assert(offsetof(Game_Constants_UK,Unit_Command_Rankings_By_Category)==0x15e8);
static_assert(offsetof(Game_Constants_UK,Unit_Command_Ranking_Values)==0x1600);
static_assert(offsetof(Game_Constants_UK,Damage_Types)==0x1660);
static_assert(offsetof(Game_Constants_UK,Armor_Types)==0x1678);
static_assert(offsetof(Game_Constants_UK,Damage_To_Armor_Mod)==0x1690);
static_assert(offsetof(Game_Constants_UK,Damage_To_Armor_Mod_Additional_6)==0x16a8);
static_assert(offsetof(Game_Constants_UK,Damage_Modifier_Keys)==0x16b0);
static_assert(offsetof(Game_Constants_UK,Damage_To_Armor_Mod_Additional_14)==0x16c8);
static_assert(offsetof(Game_Constants_UK,Damage_Modifier_Values)==0x16d0);
static_assert(offsetof(Game_Constants_UK,Display_Bink_Movie_Frames)==0x11708);
static_assert(offsetof(Game_Constants_UK,Space_Retreat_Attrition_Factor)==0x1170c);
static_assert(offsetof(Game_Constants_UK,Land_Retreat_Attrition_Factor)==0x11710);
static_assert(offsetof(Game_Constants_UK,Blockade_Run_Attrition_Factor)==0x11714);
static_assert(offsetof(Game_Constants_UK,Transport_Refill_Threshold)==0x11718);
static_assert(offsetof(Game_Constants_UK,Squadron_Refill_Threshold)==0x1171c);
static_assert(offsetof(Game_Constants_UK,Space_Collidable_Grid_Cull_Size)==0x11720);
static_assert(offsetof(Game_Constants_UK,Land_Collidable_Grid_Cull_Size)==0x11724);
static_assert(offsetof(Game_Constants_UK,Space_Large_Ship_Grid_Cull_Size)==0x11728);
static_assert(offsetof(Game_Constants_UK,Min_Skirmish_Credits)==0x1172c);
static_assert(offsetof(Game_Constants_UK,Max_Skirmish_Credits)==0x11730);
static_assert(offsetof(Game_Constants_UK,Tactical_Build_Time_Multiplier)==0x11734);
static_assert(offsetof(Game_Constants_UK,Raid_Force_Free_Object_Category_Mask)==0x11738);
static_assert(offsetof(Game_Constants_UK,Raid_Force_Limited_Object_Category_Mask)==0x11740);
static_assert(offsetof(Game_Constants_UK,Raid_Force_Max_Limited_Objects)==0x11748);
static_assert(offsetof(Game_Constants_UK,Raid_Force_Max_Heros)==0x1174c);
static_assert(offsetof(Game_Constants_UK,Raid_Force_Required_Faction)==0x11750);
static_assert(offsetof(Game_Constants_UK,Raid_Force_Extra_Limits)==0x11770);
static_assert(offsetof(Game_Constants_UK,Max_Build_Queue)==0x11778);
static_assert(offsetof(Game_Constants_UK,Elevated_Vulnerability_Duration)==0x1177c);
static_assert(offsetof(Game_Constants_UK,Elevated_Vulnerability_Factor)==0x11780);
static_assert(offsetof(Game_Constants_UK,Space_Elevated_Vulnerability_Duration)==0x11784);
static_assert(offsetof(Game_Constants_UK,Space_Elevated_Vulnerability_Factor)==0x11788);
static_assert(offsetof(Game_Constants_UK,Space_Tactical_Unit_Cap)==0x1178c);
static_assert(offsetof(Game_Constants_UK,Terrain_Resurface_Rand)==0x11790);
static_assert(offsetof(Game_Constants_UK,Terrain_Resurface_Tolerance)==0x11794);
static_assert(offsetof(Game_Constants_UK,Min_Game_Speed)==0x11798);
static_assert(offsetof(Game_Constants_UK,Max_Game_Speed)==0x1179c);
static_assert(offsetof(Game_Constants_UK,Game_Speed_Trackbar_Steps)==0x117a0);
static_assert(offsetof(Game_Constants_UK,Object_Importance_Decay_Factor)==0x117a4);
static_assert(offsetof(Game_Constants_UK,Unit_Presence_Relaxation_Time)==0x117a8);
static_assert(offsetof(Game_Constants_UK,Demo_Attract_Start_Timeout_Seconds)==0x117c8);
static_assert(offsetof(Game_Constants_UK,Skirmish_Reinforcement_Delay_Frames)==0x117e8);
static_assert(offsetof(Game_Constants_UK,Distribute_Credit_Quantum)==0x117ec);
static_assert(offsetof(Game_Constants_UK,Diminishing_Firepower)==0x117f0);
static_assert(offsetof(Game_Constants_UK,Ion_Storm_Shield_Disable_Time)==0x11818);
static_assert(offsetof(Game_Constants_UK,Nebula_Ability_Disable_Time)==0x1181c);
static_assert(offsetof(Game_Constants_UK,Depleted_Shield_Disable_Time)==0x11820);
static_assert(offsetof(Game_Constants_UK,Force_Ability_Disable_Time)==0x11824);
static_assert(offsetof(Game_Constants_UK,Nebula_Effect_Color)==0x11828);
static_assert(offsetof(Game_Constants_UK,Depleted_Shield_Damage_Increment)==0x11838);
static_assert(offsetof(Game_Constants_UK,Depleted_Shield_Regen_Cap)==0x1183c);
static_assert(offsetof(Game_Constants_UK,Base_Shield_Speed_Modifier)==0x11840);
static_assert(offsetof(Game_Constants_UK,Base_Shield_Vulnerability_Modifier)==0x11844);
static_assert(offsetof(Game_Constants_UK,Hardpoint_Recharge_Cutoff_For_Opportunity_Fire)==0x11848);
static_assert(offsetof(Game_Constants_UK,Skirmish_Buy_Credits)==0x1184c);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Viewport)==0x11850);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Viewport_Y)==0x11854);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Viewport_Z)==0x11858);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Viewport_W)==0x1185c);
static_assert(offsetof(Game_Constants_UK,Team_Healthbar_Offset)==0x11860);
static_assert(offsetof(Game_Constants_UK,Saliency_Size)==0x11864);
static_assert(offsetof(Game_Constants_UK,Saliency_Power)==0x11868);
static_assert(offsetof(Game_Constants_UK,Saliency_X)==0x1186c);
static_assert(offsetof(Game_Constants_UK,Saliency_Y)==0x11870);
static_assert(offsetof(Game_Constants_UK,Saliency_Health)==0x11874);
static_assert(offsetof(Game_Constants_UK,Saliency_Targets)==0x11878);
static_assert(offsetof(Game_Constants_UK,Saliency_Speed)==0x1187c);
static_assert(offsetof(Game_Constants_UK,Planet_Reveal_Delay_Time)==0x11880);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Direction)==0x11884);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Direction_Y)==0x11888);
static_assert(offsetof(Game_Constants_UK,Battle_Load_Planet_Direction_Z)==0x1188c);
static_assert(offsetof(Game_Constants_UK,Base_Shield_Delay_Time)==0x1189c);
static_assert(offsetof(Game_Constants_UK,Use_Reinforcement_Points)==0x118a0);
static_assert(offsetof(Game_Constants_UK,Strategic_Queue_Tactical_Battles)==0x118a1);
static_assert(offsetof(Game_Constants_UK,Health_Bar_Scale)==0x118a4);
static_assert(offsetof(Game_Constants_UK,Land_Health_Bar_Scale)==0x118a8);
static_assert(offsetof(Game_Constants_UK,Min_Health_Bar_Scale)==0x118ac);
static_assert(offsetof(Game_Constants_UK,Credits_Spacing)==0x118b0);
static_assert(offsetof(Game_Constants_UK,Credits_Scroll_Rate)==0x118b4);
static_assert(offsetof(Game_Constants_UK,Credits_Font)==0x118b8);
static_assert(offsetof(Game_Constants_UK,Credits_Font_Size)==0x118d8);
static_assert(offsetof(Game_Constants_UK,Credits_Rows)==0x118dc);
static_assert(offsetof(Game_Constants_UK,Credits_Top_Color)==0x118e0);
static_assert(offsetof(Game_Constants_UK,Credits_Top_Color_Y)==0x118e4);
static_assert(offsetof(Game_Constants_UK,Credits_Top_Color_Z)==0x118e8);
static_assert(offsetof(Game_Constants_UK,Credits_Bottom_Color)==0x118ec);
static_assert(offsetof(Game_Constants_UK,Credits_Bottom_Color_Y)==0x118f0);
static_assert(offsetof(Game_Constants_UK,Credits_Bottom_Color_Z)==0x118f4);
static_assert(offsetof(Game_Constants_UK,Credits_Header_Top_Color)==0x118f8);
static_assert(offsetof(Game_Constants_UK,Credits_Header_Top_Color_Y)==0x118fc);
static_assert(offsetof(Game_Constants_UK,Credits_Header_Top_Color_Z)==0x11900);
static_assert(offsetof(Game_Constants_UK,Credits_Header_Bottom_Color)==0x11904);
static_assert(offsetof(Game_Constants_UK,Credits_Header_Bottom_Color_Y)==0x11908);
static_assert(offsetof(Game_Constants_UK,Credits_Header_Bottom_Color_Z)==0x1190c);
static_assert(offsetof(Game_Constants_UK,Credits_Margin)==0x11910);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_1_Width)==0x11938);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_1_Height)==0x1193c);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_1_Y_Offset)==0x11940);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_2_Width)==0x11968);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_2_Height)==0x1196c);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_2_Y_Offset)==0x11970);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_3_Width)==0x11998);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_3_Height)==0x1199c);
static_assert(offsetof(Game_Constants_UK,Credits_Logo_3_Y_Offset)==0x119a0);
static_assert(offsetof(Game_Constants_UK,Object_Visual_Status_Particle_Attach_Bone_Names)==0x119d8);
static_assert(offsetof(Game_Constants_UK,Tractor_Beam_Width)==0x11a08);
static_assert(offsetof(Game_Constants_UK,Tractor_Beam_Texture)==0x11a10);
static_assert(offsetof(Game_Constants_UK,Tractor_Beam_Frames)==0x11a30);
static_assert(offsetof(Game_Constants_UK,Tractor_Beam_Color)==0x11a34);
static_assert(offsetof(Game_Constants_UK,Control_Point_Domination_Victory_Time_In_Secs)==0x11b30);
static_assert(offsetof(Game_Constants_UK,Camera_FX_Manager_Letterbox_Height)==0x11b34);
static_assert(offsetof(Game_Constants_UK,Melee_Cutoff_Range)==0x11b40);
static_assert(offsetof(Game_Constants_UK,Battle_Pending_Timeout_Seconds)==0x11e28);
static_assert(offsetof(Game_Constants_UK,Main_Menu_Demo_Attract_Mode)==0x11e2c);
static_assert(offsetof(Game_Constants_UK,Under_Construction_Damage_Multiplier)==0x11e30);
static_assert(offsetof(Game_Constants_UK,Indigenous_Spawn_Destruction_Reward)==0x11e34);
static_assert(offsetof(Game_Constants_UK,Advisor_Hint_Interval)==0x11e38);
static_assert(offsetof(Game_Constants_UK,Advisor_Hint_Duration)==0x11e3c);
static_assert(offsetof(Game_Constants_UK,Radar_Colorize_Selected_Units)==0x11e40);
static_assert(offsetof(Game_Constants_UK,Radar_Selected_Units_Color)==0x11e44);
static_assert(offsetof(Game_Constants_UK,Radar_Colorize_Multiplayer_Enemy)==0x11e54);
static_assert(offsetof(Game_Constants_UK,Radar_Multiplayer_Enemy_Color)==0x11e58);
static_assert(offsetof(Game_Constants_UK,Radar_Color_Mode)==0x11e68);
static_assert(offsetof(Game_Constants_UK,Animate_During_Galactic_Mode_Pause)==0x11e6c);
static_assert(offsetof(Game_Constants_UK,Land_Base_Destruction_Forces_Retreat)==0x11e6d);
static_assert(offsetof(Game_Constants_UK,Space_Station_Destruction_Forces_Retreat)==0x11e6e);
static_assert(offsetof(Game_Constants_UK,Space_Capture_Allowed_Countdown_Seconds)==0x11e70);
static_assert(offsetof(Game_Constants_UK,Land_Capture_Allowed_Countdown_Seconds)==0x11e74);
static_assert(offsetof(Game_Constants_UK,Space_Reinforcement_Collision_Check_Distance)==0x11e78);
static_assert(offsetof(Game_Constants_UK,Health_Bar_Spacing)==0x11e7c);
static_assert(offsetof(Game_Constants_UK,Max_Bombing_Run_Interval_Seconds)==0x11e80);
static_assert(offsetof(Game_Constants_UK,Min_Bombing_Run_Interval_Seconds)==0x11e84);
static_assert(offsetof(Game_Constants_UK,Bombing_Run_Reduction_Per_Squadron_Percent)==0x11e88);
static_assert(offsetof(Game_Constants_UK,Max_Bombard_Interval_Seconds)==0x11e8c);
static_assert(offsetof(Game_Constants_UK,Min_Bombard_Interval_Seconds)==0x11e90);
static_assert(offsetof(Game_Constants_UK,Override_Death_Persistence_Duration)==0x11eb8);
static_assert(offsetof(Game_Constants_UK,AI_Uses_Galactic_Pop_Cap)==0x11ebc);
static_assert(offsetof(Game_Constants_UK,Space_Guard_Range)==0x11ec0);
static_assert(offsetof(Game_Constants_UK,Land_Guard_Range)==0x11ec4);
static_assert(offsetof(Game_Constants_UK,Auto_Resolve_Tactical_Multiplier)==0x11ec8);
static_assert(offsetof(Game_Constants_UK,Corruption_Line_Radius)==0x11f50);
static_assert(offsetof(Game_Constants_UK,Corruption_Line_Start_End_Offset)==0x11f54);
static_assert(offsetof(Game_Constants_UK,Corruption_Line_Grow_Seconds)==0x11f58);
static_assert(offsetof(Game_Constants_UK,Corruption_Path_Width)==0x11f6c);
static_assert(offsetof(Game_Constants_UK,Bribery_Fleet_Reveal_Range)==0x11f7c);
static_assert(offsetof(Game_Constants_UK,Sensor_Jamming_Time)==0x12090);
static_assert(offsetof(Game_Constants_UK,Stealth_Detection_Time)==0x12094);
static_assert(offsetof(Game_Constants_UK,First_Strike_Extra_Damage_Percent)==0x120a8);
static_assert(offsetof(Game_Constants_UK,Garrisoned_Max_Attack_Distance_Multiplier)==0x120ac);
static_assert(offsetof(Game_Constants_UK,Pathfinder_Slot_Index)==0x120b0);
static_assert(offsetof(Game_Constants_UK,Max_Remote_Bombs_Per_Player)==0x12138);
static_assert(offsetof(Game_Constants_UK,Tactical_Command_Bar_Buildable_Row_Count)==0x121f0);
static_assert(offsetof(Game_Constants_UK,Strategic_Command_Bar_Buildable_Row_Count)==0x121f4);
static_assert(offsetof(Game_Constants_UK,Master_Decal_Slot_Count)==0x121f8);

void Copy_Config_Color_UK(float* out,std::int32_t r,std::int32_t g,std::int32_t b,std::int32_t a) {
 float temporary[4];auto* value=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(temporary,r,g,b,a);
 std::memcpy(out,value,16);
}
void Copy_Config_Float_Color_UK(float* out,float r,float g,float b,float a) {
 float temporary[4];auto* value=engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(temporary,r,g,b,a);
 std::memcpy(out,value,16);
}
void Reset_Config_Curve_UK(Config_Interpolator_UK* curve) {
 Config_Interpolator_UK empty; engine::camera::Install_Cubic_Interpolator_Table(&empty);empty.Enabled=0;empty.Samples.First=nullptr;empty.Samples.Last=nullptr;empty.Samples.End=nullptr;
 leaf::Assign_Triple_Record_Owner_TZ(curve,&empty);
 if(empty.Samples.First) {auto bytes=static_cast<std::uint64_t>((empty.Samples.End-empty.Samples.First)/12)*12;game_stl::Deallocate_Bytes(empty.Samples.First,bytes);}
}
void Clear_Config_Strings_UK(DynamicVectorClass<std::string>& strings,bool inline_delete) {
 if(!strings.Vector)return;
 (void)inline_delete;
 if(strings.IsAllocated) HeapFree(GetProcessHeap(),0,strings.Vector);
 else leaf::Delete_Strings_KO(strings.Vector,3);
 strings.VectorMax=0;strings.Vector=nullptr;strings.ActiveCount=0;
}
}
namespace leaf {
void Reset_Game_Constants_UK(void* self) {
 engine::config::Reset_Multiplayer_Configuration(self);
 engine::text::Reset_Startup_Font_Configuration(self);
 auto* c=static_cast<Game_Constants_UK*>(self);
 c->Loaded = 0x0u;
 Copy_Config_Color_UK(c->Neutral_UI_Color.Components,0x96,0x96,0x96,0xff);
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Pay_As_You_Go);
 c->Use_Neutral_UI_Color = 0x1u;
 Copy_Config_Color_UK(c->Player_Color.Components,0,0xff,0,0xff);
 Copy_Config_Color_UK(c->Enemy_Color.Components,0xff,0,0,0xff);
 c->Camera_Stop_Left = -50.0f;
 c->Camera_Stop_Right = 50.0f;
 c->Camera_Z_Position = -60.0f;
 c->Space_Tactical_Camera_Locked = 0x1u;
 c->Land_Tactical_Camera_Locked = 0x1u;
 c->Default_Defense_Adjust = 1.0f;
 c->Fleet_Maintenance_Update_Delay_Seconds = 1.0f;
 c->Space_Auto_Resolve_Delay_Seconds = 0.0f;
 c->Land_Auto_Resolve_Delay_Seconds = 0.0f;
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Speed);
 c->Political_Control_Change_Time_Seconds = 1.0f;
 c->Political_Income_Curve_Enabled = 0x0u;
 c->Political_Income_Samples.Last = c->Political_Income_Samples.First;
 Reset_Config_Curve_UK(&c->Progressive_Taxation);
 c->Income_Redistribution = 0.0f;
 c->GUI_Movement_Click_Radar_Event_Name.Size = 0;
 c->Credit_Cap_Per_Planet = 5000.0f;
 c->Fiscal_Cycle_Time_In_Secs = 60.0f;
 c->Medium_Coin_Stack_Size = 1000.0f;
 c->Large_Coin_Stack_Size = 2000.0f;
 c->Black_Market_Income_Mult_Min = 1.0f;
 c->Black_Market_Income_Mult_Max = 1.0f;
 c->Num_Structures_For_Medium_Planet_Name = 0x2u;
 c->Num_Structures_For_Large_Planet_Name = 0x3u;
 c->GMC_InitialPitchAngleDegrees = -45.0f;
 c->GMC_ZoomedPitchAngleDegrees = -45.0f;
 c->GMC_InitialPullbackDistance = 100.0f;
 c->GMC_ZoomedPullbackPlanetRadiusFraction = 3.0f;
 c->GMC_ZoomedPositionOffsetPlanetRadiusFractions = 0.0f;
 c->GMC_ZoomedPositionOffsetPlanetRadiusFractions_Y = 0.0f;
 c->GMC_ZoomedPositionOffsetPlanetRadiusFractions_Z = 0.200000003f;
 c->GMC_ZoomTime = 1.0f;
 c->Galactic_Right_Button_Scroll_Speed_Factor = 1.0f;
 c->Galactic_Scroll_Plane = 10.0f;
 c->GMC_Battle_Zoom_Time = 1.0f;
 c->GMC_Battle_Fade_Time = 0.5f;
 const_cast<char*>(c->GUI_Movement_Click_Radar_Event_Name.c_str())[0] = 0;
 c->GUI_Movement_Double_Click_Radar_Event_Name.Size = 0; const_cast<char*>(c->GUI_Movement_Double_Click_Radar_Event_Name.c_str())[0] = 0;
 c->GUI_Attack_Movement_Click_Radar_Event_Name.Size = 0; const_cast<char*>(c->GUI_Attack_Movement_Click_Radar_Event_Name.c_str())[0] = 0;
 c->GUI_Move_Acknowledge_Scale_Land = 1.0f;
 c->GUI_Move_Acknowledge_Scale_Space = 1.0f;
 c->Tactical_Edge_Scroll_Region = 0x2u;
 c->Tactical_Max_Scroll_Speed = 0x1388u;
 c->Tactical_Min_Scroll_Speed = 0x3e8u;
 c->Tactical_Offscreen_Scroll_Region = 0x32u;
 c->MaximumPoliticalControl = 0x1u;
 c->MaximumStarbaseLevel = 0x1u;
 c->MaximumGroundbaseLevel = 0x1u;
 c->MaximumSpecialStructures = 0x1u;
 c->MaximumSpecialStructuresLand = 0x3u;
 c->MaximumSpecialStructuresSpace = 0x3u;
 c->MaximumFleetMovementDistance = 1.0f;
 c->TradeRouteMovementFactor = 1.0f;
 c->Telekinesis_Hover_Height = 15.0f;
 c->Telekinesis_Transition_Time = 1.0f;
 c->Telekinesis_Wobble_Cycle_Time = 1.5f;
 c->Telekinesis_Wobble_Fade_Time = 1.0f;
 c->Telekinesis_Max_Wobble_Angle = 5.0f;
 c->Telekinesis_Max_Bob_Height = 3.0f;
 c->Earthquake_Transition_Time = 3.0f;
 c->Earthquake_Shake_Speed = 5.0f;
 c->Earthquake_Shake_Magnitude = 3.0f;
 c->Earthquake_Shake_Magnitude_Y = 3.0f;
 c->Earthquake_Shake_Magnitude_Z = 0.5f;
 engine::config::Reset_AI_Fog_Setting(self,0);
 engine::config::Reset_AI_Fog_Setting(self,2);
 engine::config::Reset_AI_Fog_Setting(self,1);
 c->SetupPhaseEnabled = 0x0u;
 c->AlwaysBypassAutoResolve = 0x0u;
 c->AutomaticAutoResolve = 0x0u;
 c->AutoResolveVoteDefaultToTactical = 0x0u;
 c->AutoResolveVoteDefaultTimeOut = 0xau;
 c->PlayModeSwitchMovies = 0x1u;
 c->ShieldRechargeIntervalInSecs = 1.0f;
 c->EnergyRechargeIntervalInSecs = 1.0f;
 c->EnergyToShieldExchangeRate = 1.0f;
 c->MaxInfluenceTransitionAlignmentBonus = 0.0f;
 c->MaxInfluenceTransitionAlignmentPenalty = 0.0f;
 c->MaxCreditIncomeAlignmentBonus = 0.0f;
 c->MaxCreditIncomeAlignmentPenalty = 0.0f;
 c->MaxCombatAccuracyAlignmentBonus = 0.0f;
 c->MaxCombatDamageAlignmentBonus = 0.0f;
 c->MaxCombatSensorRangeAlignmentBonus = 0.0f;
 c->Max_Galactic_Zoom_Distance = 100.0f;
 c->Min_Galactic_Zoom_Speed = 50.0f;
 c->Max_Galactic_Zoom_Speed = 500.0f;
 c->Galactic_Zoom_Acceleration = 300.0f;
 c->Galactic_Zoom_Light_Level = 0.25f;
 Clear_Config_Strings_UK(c->Random_Story_Triggers,false);
 Clear_Config_Strings_UK(c->Random_Story_Rebel_Construction,false);
 Clear_Config_Strings_UK(c->Random_Story_Empire_Construction,false);
 Clear_Config_Strings_UK(c->Random_Story_Rebel_Destroy,false);
 Clear_Config_Strings_UK(c->Random_Story_Empire_Destroy,false);
 Clear_Config_Strings_UK(c->Random_Story_Rewards,false);
 Clear_Config_Strings_UK(c->Random_Story_Reward_Rebel_Buildable,false);
 Clear_Config_Strings_UK(c->Random_Story_Reward_Empire_Buildable,false);
 Clear_Config_Strings_UK(c->Random_Story_Reward_Rebel_Unit,false);
 Clear_Config_Strings_UK(c->Random_Story_Reward_Empire_Unit,false);
 c->Game_Scoring_Script_Name.Size = 0; const_cast<char*>(c->Game_Scoring_Script_Name.c_str())[0] = 0;
 c->HardPoint_Target_Reticle_Enemy_Screen_Size = 0.0299999993f;
 c->HardPoint_Target_Reticle_Friendly_Screen_Size = 0.0299999993f;
 for (std::size_t index=0; index<13; ++index) {
  Clear_Config_Strings_UK(c->HardPoint_Target_Reticle_Enemy_Texture[index],true);
  Clear_Config_Strings_UK(c->HardPoint_Target_Reticle_Enemy_Tracked_Texture[index],true);
  Clear_Config_Strings_UK(c->HardPoint_Target_Reticle_Friendly_Texture[index],true);
  Clear_Config_Strings_UK(c->HardPoint_Target_Reticle_Friendly_Tracked_Texture[index],true);
 }
 Clear_Config_Strings_UK(c->Debug_Hot_Key_Load_Map,true);
 Clear_Config_Strings_UK(c->Debug_Hot_Key_Load_Map_Script,true);
 Assign_String_TA(&c->Debug_Hot_Key_Load_Campaign,"",0);
 c->Max_Ground_Forces_On_Planet = 0xeu;
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Reinforcement_Percentage);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Space_Region_Size);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Land_Region_Size);
 c->AI_SpaceThreatDistanceFactor = 1.0f;
 c->AI_LandThreatDistanceFactor = 1.0f;
 c->AI_SpaceThreatTurnRateFactor = 1.0f;
 c->AI_LandThreatTurnRateFactor = 1.0f;
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Space_Look_Ahead);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Land_Look_Ahead);
 c->AI_SpaceAreaThreatScaleFactor = 1.0f;
 c->AI_LandAreaThreatScaleFactor = 1.0f;
 engine::config::Reset_Perception_Configuration(self);
 c->AI_SpaceThreatDecayStep = 1.0f;
 c->AI_BuildTaskReservationSeconds = 1.0f;
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Space_Range_Cap);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Land_Range_Cap);
 Copy_Config_Color_UK(c->LandFOWColor.Components,0x96,0x96,0x96,0xff);
 Copy_Config_Color_UK(c->SpaceFOWColor.Components,0x96,0x96,0x96,0xff);
 Copy_Config_Color_UK(c->SetupPhaseFOWColor.Components,0x96,0x96,0x96,0xff);
 Copy_Config_Color_UK(c->SetupPhaseInvalidDragColor.Components,0xc0,0,0,0xff);
 c->SetupPhaseCountdownSeconds = 30.0f;
 Copy_Config_Color_UK(c->SpaceReinforceFOWColor.Components,0x96,0x96,0x96,0xff);
 c->SpaceFOWHeight = 0.0f;
 c->DesiredLandFOWCellSize = 20.0f;
 c->DesiredSpaceFOWCellSize = 50.0f;
 Copy_Config_Color_UK(c->Good_Ground_Color_Tint.Components,0,0xff,0,0xff);
 Copy_Config_Color_UK(c->Retreat_Color_Tint.Components,0xff,0xff,0,0xff);
 c->LandFOWRegrowTime = 5.0f;
 c->SpaceFOWRegrowTime = 5.0f;
 c->SpaceReinforceFeedbackOnlyWhileDragging = 0x0u;
 c->Water_Render_Target_Resolution = 0x100u;
 c->Water_Clip_Plane_Offset = 10.0f;
 c->Occlusion_Silhouettes_Enabled = 0x1u;
 c->Laser_Beam_Z_Scale_Factor = 0.0f;
 c->Laser_Kite_Z_Scale_Factor = 0.0f;
 c->Mouse_Over_Highlight_Scale = 3.0f;
 c->Default_Hero_Respawn_Time = 10.0f;
 c->MinimumDragDistance = 4.0f;
 c->MinimumDragSelectDistance = 15.0f;
 c->GUI_Planet_Flash_Level = 10.0f;
 c->GUI_Planet_Fade_Duration = 2.0f;
 c->GUI_Tactical_Countdown_Timers_Screen_X = 0.0f;
 c->GUI_Tactical_Countdown_Timers_Screen_Y = 0.0f;
 c->GUI_Tactical_Countdown_Timers_Screen_Spacing = 0.100000001f;
 c->GUI_Strategic_Countdown_Timers_Screen_X = 0.0f;
 c->GUI_Strategic_Countdown_Timers_Screen_Y = 0.0f;
 c->GUI_Strategic_Countdown_Timers_Screen_Spacing = 0.100000001f;
 c->SpacePathfindMaxExpansions = 0xbb8u;
 c->CurrentPathCostCoefficientSpace = 1.0f;
 c->SpacePathfindFrameDelayDelta = 0x2u;
 c->SpacePathFailureDistanceCutoffCoefficient = 0.25f;
 c->SpacePathFailureMaxExpansionsCoefficient = 2.0f;
 c->SpacePathFailureRotationExpansionIncrement = 0.5f;
 c->SpacePathFailureForwardExpansionIncrement = 0.5f;
 c->SpacePathingTries = 0x4u;
 c->SpaceStaticObstacleAvoidanceBonusDistance = 50.0f;
 c->MinObstacleCostSpace = 5.0f;
 c->MaxObstacleCostSpace = 5.0f;
 c->ObstacleAreaOverlapForMaxSpace = 1.0f;
 c->XYExpansionDistanceSpace = 300.0f;
 c->MaxRotationsSpace = 24.0f;
 c->MatchFacingDeltaSpace = 20.0f;
 c->OccupationRadiusCoefficientSpace = 1.0f;
 c->DestinationSearchRadiusIncrementSpace = 50.0f;
 c->UseLinearCollisionChecks = 0x1u;
 c->WaitOperatorCostCoefficient = 1.0f;
 c->WaitOperatorBaseFrameTime = 100.0f;
 c->WaitOperatorSpeedCoefficient = 0.100000001f;
 c->LandWaitOperatorSpeedCoefficient = 0.5f;
 c->SpaceLocomotorFacingLookaheadAcc = 1.0f;
 c->SpaceObjectTrackingInterval = 0x5au;
 c->LandObjectTrackingInterval = 0x5au;
 c->SpaceObjectTrackingTreeCount = 0x2du;
 c->LandObjectTrackingTreeCount = 0x2du;
 c->MinObstacleCostLand = 15.0f;
 c->MaxObstacleCostLand = 15.0f;
 c->XYExpansionDistanceLand = 75.0f;
 c->FinalFacing180Penalty = 1.5f;
 c->SpecialAlignedOperatorBonus = 0.600000024f;
 c->ThreatExpansionDistance = 600.0f;
 c->OffMapCostPenalty = 5.0f;
 c->MaxLandFormationFormupFrames = 240.0f;
 c->ShowUnitAIPlanAttachment = 0x0u;
 c->ShowUnitAIPlanAttachment_Additional_1 = 0x3f800000u;
 c->ShouldDisplayPredictionPaths = 0x1u;
 c->ShouldDisplaySyncedPaths = 0x0u;
 c->SyncedFrameInterval = 75.0f;
 c->LandPredictionTimeInterval = 4.0f;
 c->RepushDistance = 5.0f;
 c->MinLandPredictionDistance = 60.0f;
 c->ShouldSkipLandFormup = 0x0u;
 c->ShouldInfantryTeamsSplitAcrossFormations = 0x0u;
 c->VehicleFormationRecruitmentDistance = 60.0f;
 c->InfantryFormationRecruitmentDistance = 60.0f;
 c->FramesPerCollisionCheck = 0x4u;
 c->FramesPerPositionApproximationRebuild = 0x4u;
 c->CloseEnoughAngleForMoveStart = 45.0f;
 c->MovementReevaluationFrameCount = 0xau;
 c->DynamicObstacleOverlapPenalty = 5.0f;
 c->DynamicAvoidanceRectangleBound = 0xau;
 c->ShouldDisplayPotentialPath = 0x0u;
 c->TurnInPlaceSlowdownCorvette = 1.0f;
 c->TurnInPlaceSlowdownFrigate = 1.0f;
 c->TurnInPlaceSlowdownCapital = 1.0f;
 c->FormationMinimumSideError = 0.100000001f;
 c->FormationMaximumSideError = 15.0f;
 c->ApproximationSmoothCosAngle = 0.984799981f;
 c->ApproximationForwardDistance = 2.0f;
 c->MinimumStoppedVsStoppedOverlapCoefficient = 0.150000006f;
 c->MovingVsMovingLookAheadTime = 2.0f;
 c->LandDestinationProximity = 80.0f;
 c->LandTemporaryDestinationProximity = 20.0f;
 c->BetweenFormationSpacing = 5.0f;
 c->Destination_Collision_Query_Extension = 60.0f;
 c->DynamicLandComplexityQuota = 0x64u;
 c->DynamicLandQuotaResetInterval = 0x5u;
 c->FinalFormationFacingMinimumAngle = 15.0f;
 c->FinalFormationFacingDeltaCoefficient = 0.0f;
 c->WalkAnimationCutoff = 0.400000006f;
 c->DoubleClickMoveMaxSpeedRatio = 1.25f;
 engine::config::Reset_Perception_Float_Setting(c,engine::config::Perception_Float_Setting::Fleeing_Speed);
 c->Asteroid_Field_Damage = 0.100000001f;
 c->Asteroid_Field_Damage_Rate = 0.0f;
 c->Shield_Flash_Scale = 1.0f;
 c->Shield_Flash_Scale_Y = 1.10000002f;
 c->Shield_Flash_Scale_Z = 1.25f;
 c->Shield_Flash_Duration = 0.100000001f;
 c->Hull_Vs_Hard_Points_Health_Constraint = 0.200000003f;
 c->Low_Threat_Reachability_Tolerance = 1000.0f;
 c->Medium_Threat_Reachability_Tolerance = 3000.0f;
 c->High_Threat_Reachability_Tolerance = 5000.0f;
 c->Overrun_Auto_Resolve_Multiple = 0.0f;
 c->AutoResolveAttritionAllowanceFactor = 0.333330005f;
 c->AutoResolveTransportLosses = 0.333332986f;
 c->AutoResolveDisplayTime = 10.0f;
 c->Minimum_Tactical_Overrun_Time_In_Secs = 10.0f;
 c->Tactical_Overrun_Multiple = 0.0f;
 c->GripperCombatGridSnapDistance = 30.0f;
 c->RetreatAutoResolveLoserAttrition = 0.75f;
 c->RetreatAutoResolveWinnerAttrition = 0.5f;
 c->AutoResolveLoserAttrition = 0.899999976f;
 c->AutoResolveWinnerAttrition = 1.0f;
 c->Object_Max_Speed_Multiplier_Galactic = 1.0f;
 c->Object_Max_Speed_Multiplier_Space = 1.0f;
 c->Object_Max_Speed_Multiplier_Land = 1.0f;
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Space_Health);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Land_Health);
 c->Auto_Rotate_For_Space_Targeting = 0x1u;
 c->Auto_Adjust_Move_For_Space_Targeting = 0x1u;
 c->In_Game_Cinematics = 0x0u;
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Tech0);
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Tech1);
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Tech2);
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Tech3);
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Tech4);
 engine::config::Reset_Perception_Float_Setting(c,engine::config::Perception_Float_Setting::Disabled_Engines_Speed);
 c->Crouch_Move_Fire_Angle_Cutoff = 0.0f;
 c->Max_Move_Frame_Delay = 0x0u;
 c->Spread_Out_Spacing_Coefficient = 1.5f;
 c->Max_Formation_Area = 16.0f;
 c->Short_Range_Attack_Formation_Coefficient = 1.60000002f;
 c->Solo_Attack_Range = 60.0f;
 c->Base_Land_Targeting_Arc_Angle_Coefficient = 0.200000003f;
 c->Rotate_Formation_Facing_Moves = 0x1u;
 c->ShouldUseSpaceIdleMovement = 0x0u;
 c->SpaceIdleMovementSpeed = 1.0f;
 c->SpaceIdlePathCullCoefficient = 1.5f;
 c->IdleMovementFrames = 5.0f;
 for(auto* p=c->Unit_Command_Rankings_By_Category.First;p!=c->Unit_Command_Rankings_By_Category.Last;p+=sizeof(game_stl::String))game_stl::Tidy(reinterpret_cast<game_stl::String*>(p));
 c->Unit_Command_Rankings_By_Category.Last = c->Unit_Command_Rankings_By_Category.First;
 c->Unit_Command_Ranking_Values.Last = c->Unit_Command_Ranking_Values.First;
 Clear_Type_Collections_LU(self);
 c->Display_Bink_Movie_Frames = 0x0u;
 c->Space_Retreat_Attrition_Factor = 0.0f;
 c->Land_Retreat_Attrition_Factor = 0.0f;
 c->Blockade_Run_Attrition_Factor = 0.0f;
 c->Transport_Refill_Threshold = 0.5f;
 c->Squadron_Refill_Threshold = 0.5f;
 c->Space_Collidable_Grid_Cull_Size = 200.0f;
 c->Land_Collidable_Grid_Cull_Size = 64.0f;
 c->Space_Large_Ship_Grid_Cull_Size = 500.0f;
 c->Min_Skirmish_Credits = 0x3e8u;
 c->Max_Skirmish_Credits = 0xc350u;
 c->Tactical_Build_Time_Multiplier = 1.0f;
 c->Raid_Force_Free_Object_Category_Mask = 0x0u;
 c->Raid_Force_Limited_Object_Category_Mask = 0x0u;
 c->Raid_Force_Max_Limited_Objects = 0x0u;
 c->Raid_Force_Max_Heros = 0x0u;
 c->Raid_Force_Required_Faction.Size = 0; const_cast<char*>(c->Raid_Force_Required_Faction.c_str())[0] = 0;
 c->Raid_Force_Extra_Limits = 0x0u;
 Copy_Config_Color_UK(c->Win_Message_Color.Components,0xff,200,0x78,0xff);
 Copy_Config_Color_UK(c->Lose_Message_Color.Components,0xff,200,0x78,0xff);
 Assign_String_TA(&c->Win_Lose_Message_Font,"Arial Unicode MS",0x10);
 c->Win_Lose_Message_Font_Size = 0x24u;
 c->Game_Play_UI_Credit_Font_Size = 0x8u;
 c->Game_Play_UI_Countdown_Font_Size = 0xcu;
 c->In_Game_Message_Default_Font_Size = 0xcu;
 c->Event_Message_Default_Font_Size = 0x7u;
 c->Bink_Player_Caption_Font_Size = 0xau;
 c->Tool_Tip_Font_Size = 0x7u;
 c->Tool_Tip_Small_Font_Size = 0x5u;
 c->Command_Bar_Default_Font_Size = 0xcu;
 c->Text_Button_Default_Font_Size = 0xcu;
 c->Game_Object_Name_Font_Size = 0x7u;
 Copy_Config_Color_UK(c->Battle_Pending_Message_Color.Components,0xff,0xff,0xff,0xff);
 Assign_String_TA(&c->Battle_Pending_Message_Font,"Arial Unicode MS",0x10);
 c->Battle_Pending_Message_Font_Size = 0x24u;
 c->Battle_Pending_Message_Pos_X = -1.0f;
 c->Battle_Pending_Message_Pos_Y = 0.5f;
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Land_Vulnerability_Duration);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Land_Vulnerability_Factor);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Space_Vulnerability_Duration);
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Space_Vulnerability_Factor);
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::Queue_Limit);
 c->Tooltip_Delay = 0x1f4u;
 c->Encyclopedia_Delay = 0x1f4u;
 c->Long_Encyclopedia_Delay = 0x7d0u;
 c->Text_Reveal_Rate = 30.0f;
 c->Subtitle_Line_Percent = 0x3f051eb8u;
 c->Japanese_ST_Line_Percent = 0.930000007f;
 c->Map_Preview_Image_Size = 0x100u;
 { game_stl::String empty; empty.Pointer=nullptr; empty.Size=0; empty.Capacity=15;
 Move_Assign_String_KX_Entry(&c->LoopWaypointLineTextureName,&empty); Free_Text_UK(empty); }
 { game_stl::String empty; empty.Pointer=nullptr; empty.Size=0; empty.Capacity=15;
 Move_Assign_String_KX_Entry(&c->WaypointLineTextureName,&empty); Free_Text_UK(empty); }
 { game_stl::String empty; empty.Pointer=nullptr; empty.Size=0; empty.Capacity=15;
 Assign_String_TA(&empty,"",0);
 Move_Assign_String_KX_Entry(&c->WaypointFlagModelName,&empty); Free_Text_UK(empty); }
 c->Space_Tactical_Unit_Cap = 0xau;
 c->WaypointLineLandDashLength = 5.0f;
 c->WaypointLineLandGapLength = 5.0f;
 c->WaypointLineLandDashVelocity = 1.0f;
 c->MaxWaypointsPerPath = 0x6u;
 c->Demo_Attract_Start_Timeout_Seconds = 0x5u;
 c->Terrain_Resurface_Rand = 0x3u;
 c->Terrain_Resurface_Tolerance = 0.0299999993f;
 c->IdleWalkBlendTime = 0.5f;
 c->CrouchIdleWalkBlendTime = 0.75f;
 c->MoveBlendTime = 0.5f;
 c->CrouchMoveBlendTime = 0.75f;
 c->TeamMoveBlendTime = 0.100000001f;
 c->TeamCrouchMoveBlendTime = 0.5f;
 c->InfantryTurnBlendTime = 0.25f;
 c->Min_Game_Speed = 0.5f;
 c->Max_Game_Speed = 2.0f;
 c->Game_Speed_Trackbar_Steps = 0x4u;
 c->Object_Importance_Decay_Factor = 0.899999976f;
 c->Unit_Presence_Relaxation_Time = 5.0f;
 c->Skirmish_Reinforcement_Delay_Frames = 0x5au;
 c->Distribute_Credit_Quantum = 1000.0f;
 Reset_Config_Curve_UK(&c->Diminishing_Firepower);
 c->Ion_Storm_Shield_Disable_Time = 5.0f;
 c->Nebula_Ability_Disable_Time = 5.0f;
 c->Force_Ability_Disable_Time = 5.0f;
 c->Depleted_Shield_Disable_Time = 5.0f;
 c->Depleted_Shield_Damage_Increment = 0.25f;
 c->Depleted_Shield_Regen_Cap = 0.25f;
 Copy_Config_Float_Color_UK(c->Nebula_Effect_Color.Components,1.0f,1.0f,1.0f,0.2f);
 engine::config::Reset_Perception_Float_Setting(c,engine::config::Perception_Float_Setting::Shield_Speed);
 c->Base_Shield_Vulnerability_Modifier = 1.0f;
 c->Hardpoint_Recharge_Cutoff_For_Opportunity_Fire = 5.0f;
 c->Skirmish_Buy_Credits = 0x7d0u;
 c->Battle_Load_Planet_Viewport = 0.0f;
 c->Battle_Load_Planet_Viewport_Y = 1.0f;
 c->Battle_Load_Planet_Viewport_Z = 0.0f;
 c->Battle_Load_Planet_Viewport_W = 1.0f;
 c->Planet_Reveal_Delay_Time = 0.5f;
 c->Battle_Load_Planet_Direction = 0.0f;
 c->Battle_Load_Planet_Direction_Y = 1.0f;
 c->Battle_Load_Planet_Direction_Z = 0.0f;
 c->Saliency_Size = 1.0f;
 c->Saliency_Power = 1.0f;
 c->Saliency_X = 1.0f;
 c->Saliency_Y = 1.0f;
 c->Saliency_Health = 1.0f;
 c->Saliency_Targets = 1.0f;
 c->Saliency_Speed = 1.0f;
 c->Base_Shield_Delay_Time = 10.0f;
 foundation::clear_string_vector(&c->Activated_Slice_Ability_Names);
 foundation::clear_string_vector(&c->Activated_Black_Market_Ability_Names);
 foundation::clear_string_vector(&c->Activated_Sabotage_Ability_Names);
 foundation::clear_string_vector(&c->Activated_Neutralize_Hero_Ability_Names);
 foundation::clear_string_vector(&c->Activated_Siphon_Credits_Ability_Names);
 foundation::clear_string_vector(&c->Activated_System_Spy_Ability_Names);
 c->Use_Reinforcement_Points = 0x1u;
 c->Strategic_Queue_Tactical_Battles = 0x0u;
 c->BeaconPlaceDelay = 0x1388u;
 c->CB_Flash_Duration = 1.0f;
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::CB_Flash_Count);
 c->Icons_Per_Column = 0x5u;
 engine::graphics::Set_Color_From_Bytes(c->Hint_Text_Color.Components,0,0xc1,0x5b,0xff);
 engine::graphics::Set_Color_From_Bytes(c->System_Text_Color.Components,0xff,0x18,0x27,0xff);
 engine::graphics::Set_Color_From_Bytes(c->Task_Text_Color.Components,0x6d,0xf7,0xff,0xff);
 engine::graphics::Set_Color_From_Bytes(c->Speech_Text_Color.Components,0xff,0xff,0xff,0xff);
 c->CB_Movie_Offset = 0.0f;
 c->CB_Movie_Offset_Y = 285.0f;
 engine::graphics::Set_Color_From_Bytes(c->CB_Movie_Color.Components,0xff,0xff,0xff,0xff);
 c->Encyclopedia_Layout_Count = 0x5u;
 c->Encyclopedia_Population_Offset = 0xbu;
 c->Encyclopedia_Name_Offset = 0x44u;
 c->Encyclopedia_Cost_Offset = 0xf9u;
 c->Encyclopedia_Icon_X_Offset = 0x27u;
 c->Encyclopedia_Icon_Y_Offset = 0xfffffff4u;
 c->Encyclopedia_Class_Y_Offset = 0x5u;
 c->Encyclopedia_Fade_Rate = 4.0f;
 c->Encyclopedia_Min_Display_Time = 0.25f;
 c->Health_Bar_Scale = 20.0f;
 c->Land_Health_Bar_Scale = 20.0f;
 c->Min_Health_Bar_Scale = 0.0f;
 c->Credits_Spacing = 0.00999999978f;
 c->Credits_Scroll_Rate = -0.00999999978f;
 Assign_String_TA(&c->Credits_Font,"Arial Unicode MS",0x10);
 c->Credits_Font_Size = 0xau;
 c->Credits_Rows = 0xau;
 c->Credits_Top_Color = 1.0f;
 c->Credits_Top_Color_Y = 1.0f;
 c->Credits_Top_Color_Z = 1.0f;
 c->Credits_Bottom_Color = 1.0f;
 c->Credits_Bottom_Color_Y = 1.0f;
 c->Credits_Bottom_Color_Z = 1.0f;
 c->Credits_Header_Top_Color = 1.0f;
 c->Credits_Header_Top_Color_Y = 1.0f;
 c->Credits_Header_Top_Color_Z = 1.0f;
 c->Credits_Header_Bottom_Color = 1.0f;
 c->Credits_Header_Bottom_Color_Y = 1.0f;
 c->Credits_Header_Bottom_Color_Z = 1.0f;
 c->Credits_Margin = 0.0f;
 c->Credits_Logo_1_Width = 0.100000001f;
 c->Credits_Logo_1_Height = 0.100000001f;
 c->Credits_Logo_1_Y_Offset = 0.5f;
 c->Credits_Logo_2_Width = 0.100000001f;
 c->Credits_Logo_2_Height = 0.100000001f;
 c->Credits_Logo_2_Y_Offset = 0.5f;
 c->Credits_Logo_3_Width = 0.100000001f;
 c->Credits_Logo_3_Height = 0.100000001f;
 c->Credits_Logo_3_Y_Offset = 0.5f;
 foundation::clear_string_vector(&c->Object_Visual_Status_Particle_Attach_Bone_Names);
 c->Tractor_Beam_Width = 2.0f;
 Assign_String_TA(&c->Tractor_Beam_Texture,"tractor_beam00.tga",0x12);
 c->Tractor_Beam_Frames = 0xau;
 Unpack_ARGB_To_Floats(c->Tractor_Beam_Color.Components,0xffffffff);
 c->Team_Healthbar_Offset = 0.0f;
 c->Control_Point_Domination_Victory_Time_In_Secs = 0.0f;
 engine::config::Reset_Modal_Setting(self,engine::config::Modal_Setting::Letterbox_Height);
 c->MP_Default_Credits = 0x0u;
 c->MP_Default_Start_Tech_Level = 0x0u;
 c->MP_Default_Max_Tech_Level = 0x0u;
 c->MP_Default_Allow_Auto_Resolve = 0x0u;
 c->MP_Default_Game_Timer = 0x0u;
 c->MP_Default_Win_Condition = 0x0u;
 c->MP_Default_Win_Condition_Int_Param = 0x0u;
 c->MP_Default_Win_Condition_Float_Param = 0.0f;
 c->MP_Default_Allow_Heroes = 0x1u;
 c->MP_Default_Allow_SuperWeapons = 0x1u;
 c->MP_Default_Pre_Built_Base = 0x1u;
 c->MP_Default_Allow_Random_Events = 0x1u;
 c->MP_Default_Free_Starting_Units = 0x1u;
 c->MP_Default_Land_Tactical_Win_Condition = 0x11u;
 c->MP_Default_Space_Tactical_Win_Condition = 0x15u;
 c->Multiplayer_Losing_Team_Bonus_Credit_Percentage = 0.0f;
 c->Melee_Cutoff_Range = 25.0f;
 c->Space_Retreat_Allowed_Countdown_Seconds = 0.0f;
 c->Land_Retreat_Allowed_Countdown_Seconds = 0.0f;
 c->Battle_Pending_Timeout_Seconds = 0xau;
 c->Main_Menu_Demo_Attract_Mode = 0x0u;
 c->Under_Construction_Damage_Multiplier = 2.0f;
 c->Indigenous_Spawn_Destruction_Reward = 0x0u;
 c->Advisor_Hint_Interval = 90.0f;
 c->Advisor_Hint_Duration = 20.0f;
 c->Radar_Colorize_Selected_Units = 0x1u;
 engine::graphics::Store_Four_Floats(c->Radar_Selected_Units_Color.Components,1.0f,1.0f,1.0f,1.0f);
 c->Radar_Colorize_Multiplayer_Enemy = 0x1u;
 engine::graphics::Store_Four_Floats(c->Radar_Multiplayer_Enemy_Color.Components,1.0f,0.0f,0.0f,1.0f);
 c->Radar_Color_Mode = 0x3u;
 c->Animate_During_Galactic_Mode_Pause = 0x1u;
 c->Land_Base_Destruction_Forces_Retreat = 0x0u;
 c->Push_Scroll_Speed_Modifier = 2.0f;
 c->Scroll_Deceleration_Factor = 1.03999996f;
 c->Scroll_Acceleration_Factor = 0.0199999996f;
 c->Space_Station_Destruction_Forces_Retreat = 0x0u;
 c->Space_Capture_Allowed_Countdown_Seconds = 0.0f;
 c->Land_Capture_Allowed_Countdown_Seconds = 0.0f;
 c->Space_Reinforcement_Collision_Check_Distance = 0.0f;
 c->Health_Bar_Spacing = 1.0f;
 c->Max_Bombing_Run_Interval_Seconds = 60.0f;
 c->Min_Bombing_Run_Interval_Seconds = 10.0f;
 c->Bombing_Run_Reduction_Per_Squadron_Percent = 0.200000003f;
 c->Max_Bombard_Interval_Seconds = 60.0f;
 c->Min_Bombard_Interval_Seconds = 10.0f;
 engine::config::Reset_Production_Setting(self,engine::config::Production_Setting::AI_Pop_Cap);
 c->Space_Guard_Range = 1000.0f;
 c->Land_Guard_Range = 150.0f;
 c->Override_Death_Persistence_Duration = 0.0f;
 c->Auto_Resolve_Tactical_Multiplier = 1.0f;
 c->Corruption_Line_Radius = 10.0f;
 c->Corruption_Line_Start_End_Offset = 25.0f;
 c->Corruption_Line_Grow_Seconds = 5.0f;
 c->Corruption_Path_Width = 16.0f;
 c->Bribery_Fleet_Reveal_Range = 75.0f;
 c->Sensor_Jamming_Time = 1.0f;
 c->Stealth_Detection_Time = 1.0f;
 c->First_Strike_Extra_Damage_Percent = 1.0f;
 engine::config::Reset_Perception_Float_Setting(self,engine::config::Perception_Float_Setting::Garrisoned_Distance);
 c->Max_Remote_Bombs_Per_Player = 0x1u;
 c->Pathfinder_Slot_Index = 0x3e7u;
 c->Tactical_Command_Bar_Buildable_Row_Count = 0x18u;
 c->Strategic_Command_Bar_Buildable_Row_Count = 0x1au;
 c->Master_Decal_Slot_Count = 0x10u;
}
REIMPL_REPLACE(0x1402c91c0,leaf::Reset_Game_Constants_UK);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65f3b0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Production_Matches_Type_List_UK(self,context,const_cast<double*>(output)))!=0;}
}
