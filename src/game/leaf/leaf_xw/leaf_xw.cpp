#include "game/behaviors/simple_i/projectile_behavior.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ai/data_manager.hpp"
#include "game/render/renderable.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
// Original names unknown; layouts and call signatures follow the assigned image.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <cstring>
#include <intrin.h>
#include <xmmintrin.h>
namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
template<class F> F Slot_XW(void* p,std::size_t n){return (*static_cast<F**>(p))[n];}
// Reference interfaces: signatures from call sites 13c744/759: only rcx defined;
// rdx at 13c744 is the vtable scratch (INDIRECT rule 6).
void Release_XW(void* p){Slot_XW<void(*)(void*)>(p,1)(p);}
void Retain_XW(void* p){Slot_XW<void(*)(void*)>(p,0)(p);}
struct Animation_Sounds_XW {std::uint64_t Unknown;game_stl::String Filename;};
FIELD(Animation_Sounds_XW,Filename,8);
struct Particle_Selector_XW {std::uint8_t Pad[0xc8];void* Current;void* Selector;};
FIELD(Particle_Selector_XW,Current,0xc8);FIELD(Particle_Selector_XW,Selector,0xd0);
struct Movement_State_XW {std::uint8_t Pad[0x48];std::int32_t Kind;std::uint8_t Pad4c[0x267];std::uint8_t Stopping;};
FIELD(Movement_State_XW,Kind,0x48);FIELD(Movement_State_XW,Stopping,0x2b3);
struct Movement_Type_XW {std::uint8_t Pad[0x23b0];float StopDistance;};
FIELD(Movement_Type_XW,StopDistance,0x23b0);
struct Moving_Object_XW {std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x24];Movement_State_XW* Movement;std::uint8_t Padb0[0x1e8];Movement_Type_XW* Type;};
FIELD(Moving_Object_XW,Position,0x78);FIELD(Moving_Object_XW,Movement,0xa8);FIELD(Moving_Object_XW,Type,0x298);
struct Locomotor_XW {void* Vtable;std::uint8_t Pad[0x20];Moving_Object_XW* Object;};
FIELD(Locomotor_XW,Object,0x28);
struct Named_Config_XW {std::uint8_t Pad[0x3c];char Name[1];};
FIELD(Named_Config_XW,Name,0x3c);
struct Search_Node_XW {std::uint8_t Pad[0x19];std::uint8_t Nil;std::uint8_t Pad1a[6];game_stl::String Key;};
FIELD(Search_Node_XW,Nil,0x19);FIELD(Search_Node_XW,Key,0x20);
struct Search_Result_XW {void* Parent;std::uint64_t Direction;Search_Node_XW* Bound;};
FIELD(Search_Result_XW,Bound,0x10);static_assert(sizeof(Search_Result_XW)==0x18);
struct Visibility_Type_XW {std::uint8_t Pad[0x58];std::uint8_t Flag;};FIELD(Visibility_Type_XW,Flag,0x58);
struct Visibility_Object_XW {std::uint8_t Pad[0x78];float Position[2];std::uint8_t Pad80[0x218];Visibility_Type_XW* Type;};
FIELD(Visibility_Object_XW,Position,0x78);FIELD(Visibility_Object_XW,Type,0x298);
struct Visibility_Owner_XW {std::uint8_t Pad[0x40];float Position[2];std::uint8_t Pad48[8];game_stl::Vector<std::uint32_t> Values;std::uint8_t Pad68;std::uint8_t Enabled;};
FIELD(Visibility_Owner_XW,Position,0x40);FIELD(Visibility_Owner_XW,Values,0x50);FIELD(Visibility_Owner_XW,Enabled,0x69);
struct Player_XW {std::uint8_t Pad[0x4c];std::int32_t Id;};FIELD(Player_XW,Id,0x4c);
std::int32_t Player_Count_XW(){return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);}
struct Selection_State_XW {std::uint8_t Pad[0x28];std::uint8_t Enabled;};FIELD(Selection_State_XW,Enabled,0x28);
struct Selection_Object_XW {std::uint8_t Pad[0x50];std::int32_t Player;std::uint8_t Pad54[0x104];Selection_State_XW* State;std::uint8_t Pad160[0x150];void* Team;std::uint8_t Pad2b8[0xb1];std::int8_t Behavior;};
FIELD(Selection_Object_XW,Player,0x50);FIELD(Selection_Object_XW,State,0x158);FIELD(Selection_Object_XW,Team,0x2b0);FIELD(Selection_Object_XW,Behavior,0x369);
struct Team_XW {void* Vtable;std::uint8_t Pad[0x340];std::int8_t Behavior;};FIELD(Team_XW,Behavior,0x348);
struct Selection_Global_XW {std::uint32_t Unknown;std::int32_t Mode;std::uint8_t Pad8[8];Selection_Object_XW** Data;std::int32_t Count;};
FIELD(Selection_Global_XW,Mode,4);FIELD(Selection_Global_XW,Data,0x10);FIELD(Selection_Global_XW,Count,0x18);
// Object's modifier record and player entries, from 3f8620.
struct Modifier_Player_XW {std::uint8_t Pad[0x58];std::int32_t Id;std::uint8_t Pad5c[0xc];void* Faction;};
FIELD(Modifier_Player_XW,Id,0x58);FIELD(Modifier_Player_XW,Faction,0x68);
struct Modifier_Data_XW {std::uint8_t Pad[0x68];std::uint8_t Value[0x30];std::int32_t Base,Index;std::uint8_t Pada0[0x28];Modifier_Player_XW** Players;std::int32_t Count;};
FIELD(Modifier_Data_XW,Value,0x68);FIELD(Modifier_Data_XW,Base,0x98);FIELD(Modifier_Data_XW,Index,0x9c);FIELD(Modifier_Data_XW,Players,0xc8);FIELD(Modifier_Data_XW,Count,0xd0);
struct Modifier_Object_XW {std::uint8_t Pad[0xb8];Modifier_Data_XW* Data;};FIELD(Modifier_Object_XW,Data,0xb8);
}
namespace leaf {
bool Reload_Animation_Sounds_XW(void* self){return Load_Animation_Sounds_XO(self,&static_cast<Animation_Sounds_XW*>(self)->Filename,1);}
REIMPL_REPLACE(0x140476e00,leaf::Reload_Animation_Sounds_XW);
std::uint32_t Select_Current_Particles_XW(void* self,std::int32_t id){
 auto* s=static_cast<Particle_Selector_XW*>(self);const auto result=static_cast<std::uint8_t>(Select_Item_NT(s->Selector,id));
 void* selected=Get_Current_Particles(s->Selector);if(s->Current!=selected){if(s->Current)Release_XW(s->Current);s->Current=selected;if(selected)Retain_XW(selected);}return result;
}
REIMPL_REPLACE(0x14013c700,leaf::Select_Current_Particles_XW);
void Stop_At_Path_Threshold_XW(void* self,std::uint32_t owner){
 auto* s=static_cast<Locomotor_XW*>(self);
 // signature from call site 14061e582: rcx and untouched edx are defined.
 if(!Slot_XW<bool(*)(void*,std::uint32_t)>(self,0x170/8)(self,owner))return;
 auto* m=s->Object->Movement;if(!m)return;
 if(m->Kind!=0x18&&m->Kind!=0x19&&m->Kind!=0x1a&&!m->Stopping){Stop_Locomotor_With_Audio_XJ(self,owner);return;}
 void* path=collision::Collision_Last_Ticket(m);const float limit=s->Object->Type->StopDistance;
 const float distance=path?Remaining_Path_Projection_OL(path,s->Object->Position):0.0f;
 if(limit>distance){m->Stopping=1;Stop_Locomotor_With_Audio_XJ(self,owner);return;}
 // signature from call site 14061e640: rcx=self, edx=0; return unused.
 Slot_XW<void(*)(void*,std::uint32_t)>(self,0x118/8)(self,0);
}
REIMPL_REPLACE(0x14061e570,leaf::Stop_At_Path_Threshold_XW);
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
void Update_Visibility_Players_XW(void* self,void* object,std::int32_t old_player,std::int32_t new_player){
 if(!object||old_player==new_player)return;auto* s=static_cast<Visibility_Owner_XW*>(self);auto* o=static_cast<Visibility_Object_XW*>(object);
 if(o->Type->Flag&&*engine::modes::Manager_Field<void*,0x38>()&&!Byte_30_Of_Ptr_1F0_Or_Zero(*engine::modes::Manager_Field<void*,0x38>()))return;
 if(!s->Enabled)return;game_stl::Vector<std::uint32_t> values{};
 for(std::int32_t i=0;i<Player_Count_XW();++i){auto* player=static_cast<Player_XW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player)continue;
 if(Flag_Table_Is_Clear(player,old_player)&&s->Values.First!=s->Values.Last)GameMode_Decay_Player_Table_NA(*engine::modes::Manager_Field<void*,0x38>(),player->Id,&s->Values);
 if(Flag_Table_Is_Clear(player,new_player)){if(values.Last!=values.First)values.Last=values.First;Update_Object_Visibility_Radius_XQ(*engine::modes::Manager_Field<void*,0x38>(),player->Id,object,reinterpret_cast<std::uintptr_t>(&values),0);}}
 Resize_Zero_Dwords_UA(&s->Values,0);Copy_Dword_Range_TY(&s->Values,values.First,values.Last);s->Position[0]=o->Position[0];s->Position[1]=o->Position[1];if(values.First)game_stl::Free_Storage(&values);
}
REIMPL_REPLACE(0x1405371c0,leaf::Update_Visibility_Players_XW);
void Post_Attack_Selection_XW(void* self,std::uint8_t play_sound){
 auto* o=static_cast<Selection_Object_XW*>(self);auto* g=engine::ui::HUD_Field<Selection_Global_XW,0x928>();
 if(g->Mode==2&&g->Count>0){auto* old=*g->Data;if(old&&old->Behavior!=-1&&old->State)old->State->Enabled=0;}
 Reset_Owned_Buffer(g);Release_Object_860_When_State_One(engine::ui::HUD_Field<void,0x0>());Release_Mode_Selection_PT(engine::ui::HUD_Field<void,0x0>());Invoke_Callback_If_Flagged(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,0);
 void* command=reimpl::call<void*>(0x140769c58,std::uint64_t{600});if(command)command=events::Construct_Attack_Event(command);
 const bool control=reimpl::original<bool(*)()>(0x14020e2b0)();Set_Command_Objects_CI(command,o->Player,0,0,control,nullptr,0);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),command);
 if(play_sound==1)Play_Selection_Command_SFX_XJ(engine::ui::HUD_Field<void,0x0>(),self,nullptr,nullptr);
 auto* team=static_cast<Team_XW*>(o->Team);if(!team||team->Behavior==-1){reimpl::original<void(*)(void*,std::int32_t)>(0x140392ba0)(self,3);return;}
 // signature from call site 140037362: rcx=team, edx=0x16; rax read.
 void* members=Slot_XW<void*(*)(void*,std::uint32_t)>(team,2)(team,0x16);const auto count=collision::Interface_Member_Count(members);
 for(std::int32_t i=0;i<count;++i){void* member=collision::Interface_Member_At(members,i);if(member)reimpl::original<void(*)(void*,std::int32_t)>(0x140392ba0)(member,3);}
}
REIMPL_REPLACE(0x140037250,leaf::Post_Attack_Selection_XW);
void* Copy_Object_Modifiers_XW(void*,void* output,void* object){
 (void)engine::modifiers::Default_Modifier_State();
 auto* o=static_cast<Modifier_Object_XW*>(object);auto* data=o->Data;
 auto copy=[&](){Copy_Object_Key_Owner_XR(output,data->Value);return output;};
 if(leaf_dx::Lookup_Chain_Or_Bits_10_11(object,std::uint32_t{0xffffffffu})==1)return copy();
 const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 if(player!=-1&&o->Data&&o->Data->Count>0){auto* d=o->Data;const auto count=d->Count;for(std::int64_t i=0;i<count;++i){if(d->Players[i]&&d->Players[i]->Id==player){
 game_stl::String empire;game_stl::Construct_Empty(&empire);std::memcpy(empire.Buffer,"Empire",6);empire.Buffer[6]=0;empire.Size=6;
 void* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&empire);auto* current=static_cast<Modifier_Player_XW*>(Current_Pointer(::players::Primary_Field<void>()));const bool same=current->Faction==faction;game_stl::Tidy(&empire);
 if(!same||_mm_cvtt_ss2si(_mm_load_ss(reinterpret_cast<const float*>(data->Value)))<1)return copy();
 leaf_eg::Init_Float_Pair_With_Sentinel_List(output,0.0f,-1);return output;}}}
 leaf_eg::Init_Float_Pair_With_Sentinel_List(output,static_cast<float>(data->Base),data->Index);return output;
}
REIMPL_REPLACE(0x1403f8620,leaf::Copy_Object_Modifiers_XW);
}

namespace {
struct Callstack_Entry_XW {std::uint8_t Pad[0x10];game_stl::String Name;};FIELD(Callstack_Entry_XW,Name,0x10);
struct Script_Record_XW {void* State;std::uint8_t Pad[0x38];};static_assert(sizeof(Script_Record_XW)==0x40);
struct Callstack_Owner_XW {std::uint8_t Pad[0x40];Script_Record_XW* Scripts;std::uint8_t Pad48[0x10];void* DefaultState;std::int32_t Active;};
FIELD(Callstack_Owner_XW,Scripts,0x40);FIELD(Callstack_Owner_XW,DefaultState,0x58);FIELD(Callstack_Owner_XW,Active,0x60);
void Destroy_Callstack_XW(game_stl::Vector<Callstack_Entry_XW*>* v){if(!v->First)return;for(auto** p=v->First;p!=v->Last;++p)if(*p){
 // signature from call sites 1402510f3 / 1402512fd: only rcx is defined.
 Release_XW(*p);}game_stl::Free_Storage(v);}
struct Sound_Record_XW {std::uint8_t Pad[0x20];game_stl::String Name;std::uint8_t Pad40[0xc8];};static_assert(sizeof(Sound_Record_XW)==0x108);FIELD(Sound_Record_XW,Name,0x20);
struct Sound_Owner_XW {std::uint64_t Unknown;std::int32_t Current;std::uint8_t Padc[4];Sound_Record_XW* Records;std::uint8_t Pad18[0x14];std::int32_t Sound;};
FIELD(Sound_Owner_XW,Current,8);FIELD(Sound_Owner_XW,Records,0x10);FIELD(Sound_Owner_XW,Sound,0x2c);
struct Sound_Event_XW {std::uint8_t Pad[0xba];std::int8_t Flags;};FIELD(Sound_Event_XW,Flags,0xba);
void Copy_Sound_Name_XW(game_stl::String* out,game_stl::String* name){
 if(!name||!name->Size){out->Pointer=nullptr;out->Size=0;out->Capacity=15;}else leaf::Copy_String_Construct(out,name);
}
// VisiblePerceptualEvaluatorClass<TacticalUnitPerceptualEvaluatorClass>, RTTI
// 1408ceb40 / 1408ceb90. The callback member has a four-byte adjustment and
// four unwritten padding bytes (the latter are deliberately left alone).
struct Visible_Evaluator_XW {void* Vtable;std::uint8_t Pad8[0x10];void* ReferenceVtable;std::uint8_t Pad20[0x68];void* Callback;std::uint32_t Adjustment;std::uint8_t Padding94[4];std::int32_t Index;std::uint32_t Zero;void* Head;std::uint64_t Size;};
FIELD(Visible_Evaluator_XW,ReferenceVtable,0x18);FIELD(Visible_Evaluator_XW,Callback,0x88);FIELD(Visible_Evaluator_XW,Adjustment,0x90);FIELD(Visible_Evaluator_XW,Index,0x98);FIELD(Visible_Evaluator_XW,Zero,0x9c);FIELD(Visible_Evaluator_XW,Head,0xa0);FIELD(Visible_Evaluator_XW,Size,0xa8);static_assert(sizeof(Visible_Evaluator_XW)==0xb0);
struct Evaluator_Node_XW {Evaluator_Node_XW* Left;Evaluator_Node_XW* Parent;Evaluator_Node_XW* Right;std::uint16_t Flags;std::uint8_t Pad[0x66];};
FIELD(Evaluator_Node_XW,Left,0);FIELD(Evaluator_Node_XW,Parent,8);FIELD(Evaluator_Node_XW,Right,0x10);FIELD(Evaluator_Node_XW,Flags,0x18);static_assert(sizeof(Evaluator_Node_XW)==0x80);
struct Particle_Type_XW {std::uint8_t Pad[0x480];float Radius;std::uint8_t Pad484[0x3fb];std::uint8_t UseTransform;std::uint8_t Pad880[0x10];std::uint8_t Expand;std::uint8_t Pad891[3];float Expansion;std::uint8_t Pad898[0x10];float Warmup,Duration;std::uint8_t Pad8b0[0x857];std::uint8_t Simple;};
FIELD(Particle_Type_XW,Radius,0x480);FIELD(Particle_Type_XW,UseTransform,0x87f);FIELD(Particle_Type_XW,Expand,0x890);FIELD(Particle_Type_XW,Expansion,0x894);FIELD(Particle_Type_XW,Warmup,0x8a8);FIELD(Particle_Type_XW,Duration,0x8ac);FIELD(Particle_Type_XW,Simple,0x1107);
struct Particle_Parent_XW {std::uint8_t Pad[0xc8];std::uint8_t Flag;};FIELD(Particle_Parent_XW,Flag,0xc8);
struct Particle_System_XW {std::uint8_t Pad[0xf8];std::int32_t Count;std::uint8_t Padfc[4];Particle_Parent_XW* Parent;std::uint8_t Pad108[4];float Age;std::uint8_t Pad110[8];Particle_Type_XW* Type;std::uint8_t Pad120[0xa4];float Box[6];float Minimum[3],Maximum[3];std::uint8_t Pad1f4[0x6c];void* Renderable;std::uint8_t Disabled;};
FIELD(Particle_System_XW,Count,0xf8);FIELD(Particle_System_XW,Parent,0x100);FIELD(Particle_System_XW,Age,0x10c);FIELD(Particle_System_XW,Type,0x118);FIELD(Particle_System_XW,Box,0x1c4);FIELD(Particle_System_XW,Minimum,0x1dc);FIELD(Particle_System_XW,Maximum,0x1e8);FIELD(Particle_System_XW,Renderable,0x260);FIELD(Particle_System_XW,Disabled,0x268);
struct Transform_XW {float Rows[3][4];};static_assert(sizeof(Transform_XW)==0x30);
}
namespace leaf {
// The caller-home byte is unwritten, but Assign_Reference_Vector_SQ reads no
// fourth argument: it is the allocator-tag argument erased by optimization.
void Refresh_Callstack_If_Changed_XW(void* self){
 auto* s=static_cast<Callstack_Owner_XW*>(self);const auto active=*engine::lua::Debugger_Field<std::int32_t,0x140a15834>();if(s->Active!=active)return;
 game_stl::Vector<Callstack_Entry_XW*> stack{};Capture_Lua_Callstack_XR(active==-1?s->DefaultState:s->Scripts[active].State,&stack,0);
 auto* global=engine::lua::Debugger_Field<game_stl::Vector<Callstack_Entry_XW*>,0x140b09ea8>();const auto count=static_cast<std::int32_t>(stack.size());std::int32_t i=0;
 const auto global_count=static_cast<std::int32_t>(global->size());bool mismatch=false;
 for(;i<count;++i){if(i>=global_count)goto cleanup;auto& a=stack.First[i]->Name;auto& b=global->First[i]->Name;if(a.Size!=b.Size||std::memcmp(a.c_str(),b.c_str(),a.Size)){mismatch=true;break;}}
 if(mismatch||i!=static_cast<std::int32_t>(global->size())){Assign_Reference_Vector_SQ(global,stack.First,stack.Last);*engine::lua::Debugger_Field<std::int32_t,0x140b09e80>()=static_cast<std::int32_t>(global->size())-1;*engine::lua::Debugger_Field<std::uint32_t,0x140b09e74>()=0;*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()=1;}
cleanup: Destroy_Callstack_XW(&stack);
}
REIMPL_REPLACE(0x140250f60,leaf::Refresh_Callstack_If_Changed_XW);
void Refresh_Callstack_If_Prefix_XW(void* self){
 auto* s=static_cast<Callstack_Owner_XW*>(self);const auto active=*engine::lua::Debugger_Field<std::int32_t,0x140a15834>();if(s->Active!=active)return;
 game_stl::Vector<Callstack_Entry_XW*> stack{};Capture_Lua_Callstack_XR(active==-1?s->DefaultState:s->Scripts[active].State,&stack,0);
 auto* global=engine::lua::Debugger_Field<game_stl::Vector<Callstack_Entry_XW*>,0x140b09ea8>();const auto count=static_cast<std::int32_t>(stack.size());std::int32_t i=0;const auto global_count=static_cast<std::int32_t>(global->size());
 for(;i<count;++i){if(i>=global_count)goto cleanup;auto& a=stack.First[i]->Name;auto& b=global->First[i]->Name;if(a.Size!=b.Size||std::memcmp(a.c_str(),b.c_str(),a.Size))goto cleanup;}
 if(i!=global_count)Assign_Reference_Vector_SQ(global,stack.First,stack.Last);
 *engine::lua::Debugger_Field<std::uint32_t,0x140b09e74>()=0;*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()=1;*engine::lua::Debugger_Field<std::int32_t,0x140b09e80>()=static_cast<std::int32_t>(global->size())-1;
cleanup: Destroy_Callstack_XW(&stack);
}
REIMPL_REPLACE(0x140251160,leaf::Refresh_Callstack_If_Prefix_XW);
void Change_Record_Sound_XW(void* self,void* object,std::int32_t index){
 auto* s=static_cast<Sound_Owner_XW*>(self);if(!object){s->Sound=-1;return;}game_stl::String name;Copy_Sound_Name_XW(&name,&s->Records[index].Name);
 if(s->Current!=index){if(s->Sound!=-1){game_stl::String old;Copy_Sound_Name_XW(&old,&s->Records[s->Current].Name);void* event=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&old);
 if(event)Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),event,object,*reimpl::at<float>(0x140a441a8));s->Sound=-1;game_stl::Tidy(&old);}
 if(name.Size){const auto id=Start_Named_Object_Sfx_XS(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,object,*reimpl::at<float>(0x140a441a8),0);auto* event=static_cast<Sound_Event_XW*>(Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&name));if(event&&event->Flags<=-1)s->Sound=id;}}
 game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1405ef6d0,leaf::Change_Record_Sound_XW);
bool Register_Tactical_Unit_Evaluators_XW(void* self){
 Initialize_Tactical_Evaluators_XS(self);
 constexpr std::uintptr_t callbacks[]={0x140733920,0x14072c65c,0x1407337f0,0x140732cc0,0x140732d00,0x1407331a0,0x140732f40,0x140733730,0x140733830,0x140733500,0x140733870,0x140732900};
 constexpr std::uintptr_t keys[]={0x140a43e20,0x140a43e10,0x140a43e1c,0x140a43e24,0x140a43e2c,0x140a43e38,0x140a43e34,0x140a43f4c,0x140a43f20,0x140a43f24,0x140a43f28,0x140a43efc};
 bool result=false;for(unsigned i=0;i<12;++i){
  void* evaluator=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalUnit,callbacks[i],(i==8||i==11)?-1:0);
  result=engine::ai::Publish_New_Child_Evaluator(self,*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(keys[i])),evaluator);
 }return result;
}
REIMPL_REPLACE(0x140733960,leaf::Register_Tactical_Unit_Evaluators_XW);
void Update_Particle_Bounds_XW(void* self,float delta){
 auto* s=static_cast<Particle_System_XW*>(self);s->Renderable=engine::graphics::Find_Renderable_Scene_As<>(s->Parent);if(!s->Renderable||s->Disabled)return;
 auto* t=s->Type;if(!(t->Duration==0.0f||std::isnan(t->Duration))&&!(t->Duration>=delta+s->Age)){Build_Particle_Render_Records_XS(self);s->Renderable=nullptr;return;}
 if((s->Age==0.0f||std::isnan(s->Age))&&!(t->Warmup==0.0f||std::isnan(t->Warmup))&&!(s->Age>t->Warmup)){
 do{Update_Particle_System_VR(self,0.1f);t=s->Type;}while(t->Warmup>=s->Age);}
 if((!s->Parent->Flag||*engine::graphics::Particle_Override_Field())&&t->Simple){Update_Particle_System_VR(self,delta);s->Renderable=nullptr;return;}
 for(unsigned i=0;i<3;++i){s->Minimum[i]=1.0e18f;s->Maximum[i]=-1.0e18f;}Update_Particle_System_VR(self,delta);t=s->Type;
 if(t->Expand){const float a=t->Expansion*1.5f;for(unsigned i=0;i<3;++i)s->Minimum[i]-=a;const float b=s->Type->Expansion*1.5f;for(unsigned i=0;i<3;++i)s->Maximum[i]=b+s->Maximum[i];t=s->Type;}
 if(!t->UseTransform){if(s->Count<1)for(unsigned i=0;i<6;++i)s->Box[i]=0.5f;else Set_Box_From_Corners_BY(s->Box,s->Minimum,s->Maximum);}else{
 // signature from call site 140163919: rcx=renderable; rax is an out-record pointer.
 auto* matrix=Slot_XW<Transform_XW*(*)(void*)>(s->Renderable,0x98/8)(s->Renderable);for(unsigned i=0;i<3;++i)s->Box[i]=matrix->Rows[i][3];const float radius=s->Type->Radius;for(unsigned i=3;i<6;++i)s->Box[i]=radius;}
 const float sum=(s->Box[3]*s->Box[3]+s->Box[4]*s->Box[4])+s->Box[5]*s->Box[5];if(sum==0.0f||std::isnan(sum))for(unsigned i=3;i<6;++i)s->Box[i]=1.0f;s->Renderable=nullptr;
}
REIMPL_REPLACE(0x140163670,leaf::Update_Particle_Bounds_XW);
}

namespace {
struct Callback_Type_XW {std::uint8_t Pad[0x86c];std::int32_t Count;std::uint8_t Pad870[0x69c];std::uint32_t Flag;};FIELD(Callback_Type_XW,Count,0x86c);FIELD(Callback_Type_XW,Flag,0xf0c);
struct Callback_Object_XW {std::uint8_t Pad[0xd0];void* Callbacks;};FIELD(Callback_Object_XW,Callbacks,0xd0);
struct Credits_Owner_XW {std::uint8_t Pad[0x28];void* Player;};FIELD(Credits_Owner_XW,Player,0x28);
struct Callback_Owner_XW {std::uint8_t Pad[0x28];Credits_Owner_XW* Owner;std::uint8_t Pad30[0x14];float Cost;std::uint8_t Pad48[6];std::uint8_t Refresh;std::uint8_t Pad4f[9];Callback_Type_XW** Types;std::uint8_t Pad60[0xa0];std::uint8_t Initialized;std::uint8_t Pad101[0x67];game_stl::Vector<std::int32_t> Slots;game_stl::Vector<Callback_Object_XW*> Objects;std::int32_t Charged;std::uint8_t Pad19c[8];float ChargedCost;};
FIELD(Callback_Owner_XW,Owner,0x28);FIELD(Callback_Owner_XW,Cost,0x44);FIELD(Callback_Owner_XW,Refresh,0x4e);FIELD(Callback_Owner_XW,Types,0x58);FIELD(Callback_Owner_XW,Initialized,0x100);FIELD(Callback_Owner_XW,Slots,0x168);FIELD(Callback_Owner_XW,Objects,0x180);FIELD(Callback_Owner_XW,Charged,0x198);FIELD(Callback_Owner_XW,ChargedCost,0x1a4);
bool Callback_Kind_XW(Callback_Type_XW* t){return t->Count<1||(!t->Flag&&!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(t),0x5f,-1));}
struct Cursor_Target_XW {std::uint8_t Pad[0xa8];std::uint32_t Kind;std::uint8_t Padac[0x14];std::uint8_t Flags;};FIELD(Cursor_Target_XW,Kind,0xa8);FIELD(Cursor_Target_XW,Flags,0xc0);
struct Cursor_Mode_XW {void* Vtable;std::uint8_t Pad8[0x10];void* Groups;};FIELD(Cursor_Mode_XW,Groups,0x18);
struct Cursor_Group_XW {std::uint8_t Pad[0x30];std::int32_t Count;};FIELD(Cursor_Group_XW,Count,0x30);
struct Cursor_Type_XW {std::uint8_t Pad[0x394];std::int32_t Flag;};FIELD(Cursor_Type_XW,Flag,0x394);
struct Cursor_Nearest_XW {std::uint8_t Pad[0x100];Cursor_Type_XW* Type;};FIELD(Cursor_Nearest_XW,Type,0x100);
struct Cursor_Owner_XW {std::uint8_t Pad[0x2042];std::uint8_t Active;std::uint8_t Pad2043[0x6f];std::uint8_t CheckFirst;std::uint8_t Pad20b3[0x1d];Cursor_Target_XW* Previous;std::uint8_t Pad20d8[0x54];float Position[2];std::uint8_t Pad2134[0x2c];Cursor_Target_XW* Dragged;std::uint8_t Pad2168[0x20];std::uint8_t FlagA,FlagB;std::uint8_t Pad218a[0x16];Cursor_Target_XW* Target;std::uint8_t Pad21a8[0x93e];std::uint8_t CheckSecond;};
FIELD(Cursor_Owner_XW,Active,0x2042);FIELD(Cursor_Owner_XW,CheckFirst,0x20b2);FIELD(Cursor_Owner_XW,Previous,0x20d0);FIELD(Cursor_Owner_XW,Position,0x212c);FIELD(Cursor_Owner_XW,Dragged,0x2160);FIELD(Cursor_Owner_XW,FlagA,0x2188);FIELD(Cursor_Owner_XW,FlagB,0x2189);FIELD(Cursor_Owner_XW,Target,0x21a0);FIELD(Cursor_Owner_XW,CheckSecond,0x2ae6);
bool Target_Flag_XW(void* p){return leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(p));}
void* Target_Root_XW(void* p){return reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(p),0));}
std::int32_t Mode_Kind_XW(){void* m=*engine::modes::Manager_Field<void*,0x38>();if(!m)return *engine::modes::Manager_Field<std::int32_t,0x1c>();
 // signature from call sites 1402f5cb4 / 1402f5eab: rcx=mode; eax read.
 return Slot_XW<std::int32_t(*)(void*)>(m,0xe0/8)(m);}
struct Find_Data_XW {std::uint8_t Metadata[0x2c];char Name[0x114];};FIELD(Find_Data_XW,Name,0x2c);static_assert(sizeof(Find_Data_XW)==0x140);
// SteamUGCDetails_t storage: rsp+60 through rsp+2690 in 140072c90.
struct Workshop_Details_XW {std::uint64_t Id;std::uint8_t Pad8[0x10];char Title[0x1fe3];char Tags[0x635];};
FIELD(Workshop_Details_XW,Title,0x18);FIELD(Workshop_Details_XW,Tags,0x1ffb);static_assert(sizeof(Workshop_Details_XW)==0x2630);
struct Workshop_Query_XW {std::uint64_t Handle;std::int32_t Result;std::uint32_t Count;};FIELD(Workshop_Query_XW,Result,8);FIELD(Workshop_Query_XW,Count,0xc);
struct Workshop_Item_XW {std::uint8_t Pad[0x20];game_stl::String Title;std::uint8_t Pad40[0x18];std::uint8_t Eaw,Foc;std::uint8_t Pad5a[6];};FIELD(Workshop_Item_XW,Title,0x20);FIELD(Workshop_Item_XW,Eaw,0x58);FIELD(Workshop_Item_XW,Foc,0x59);static_assert(sizeof(Workshop_Item_XW)==0x60);
struct Workshop_Owner_XW {std::uint8_t Pad[0x328];game_stl::Vector<Workshop_Item_XW> Items;std::uint8_t Pad340[9];std::uint8_t Complete;};FIELD(Workshop_Owner_XW,Items,0x328);FIELD(Workshop_Owner_XW,Complete,0x349);
struct Steam_Context_XW {std::uint8_t Pad[0x70];void* Ugc;};FIELD(Steam_Context_XW,Ugc,0x70);
}
namespace leaf {
bool Register_Game_Evaluators_XW(void* self){
 Register_Visible_Evaluator_XO(self);
 constexpr std::uintptr_t callbacks[]={0x1406e2140,0x1406e2090,0x1406e1f20,0x1406e1ff0,0x1406e1fb0,0x1406e2110,0x1406e1f00,0x1406e2060,0x1406e20e0};
 constexpr std::uintptr_t keys[]={0x140a43dac,0x140a43f08,0x140a43f18,0x140a43f38,0x140a43f60,0x140a43f78,0x140a43f7c,0x140a43f90,0x140a43f94};
 bool result=false;for(unsigned i=0;i<9;++i){
  void* e=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Game,callbacks[i],(i==3||i==7||i==8)?-1:0);
  result=engine::ai::Publish_New_Child_Evaluator(self,static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(keys[i])),e);
 }return result;
}
REIMPL_REPLACE(0x1406e2170,leaf::Register_Game_Evaluators_XW);
void Initialize_Object_Callbacks_XW(void* self){
 auto* s=static_cast<Callback_Owner_XW*>(self);if(s->Initialized){if(!s->Refresh)return;s->Refresh=0;
 for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Slots.size());++i){const auto id=s->Slots.First[i];if(id!=-1){auto* o=s->Objects.First[i];if(o->Callbacks){const bool kind=Callback_Kind_XW(s->Types[i]);void* table=Pointer_Pair_At_38(o->Callbacks,kind?1:0);Set_Entry_Flag_If_Key_Matches(table,id,reinterpret_cast<std::uint64_t>(self),0);}}}Restore_Link_Owners_SR(self);return;}
 s->Initialized=1;Resize_Zero_Dwords_UA(&s->Slots,0);const auto count=s->Objects.size();const auto old=s->Slots.size();if(count<old)s->Slots.Last=s->Slots.First+count;else if(old<count){const std::int32_t fill=-1;if(count>s->Slots.capacity())Grow_Dword_Vector_TB(&s->Slots,count,&fill);else{std::memset(s->Slots.Last,0xff,static_cast<std::size_t>((count-old)*4));s->Slots.Last+=count-old;}}
 auto* skipped=engine::ai::Selection_Cache_Buffer<game_stl::Vector<std::int32_t>>(engine::ai::Selection_Buffer::IgnoredIndices);std::int32_t skip=0;
 for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Objects.size());++i){if(skip<static_cast<std::int32_t>(skipped->size())&&skipped->First[skip]==i){++skip;continue;}auto* o=s->Objects.First[i];if(!o->Callbacks)continue;const bool kind=Callback_Kind_XW(s->Types[i]);auto** types=s->Types;auto* slots=s->Slots.First;void* table=Pointer_Pair_At_38(o->Callbacks,kind?1:0);slots[i]=static_cast<std::int32_t>(Allocate_Callback_Slot_XQ(table,types[i],self));}
 Restore_Link_Owners_SR(self);if(s->Charged){Player_Add_Credits_NF(s->Owner->Player,std::bit_cast<float>(std::bit_cast<std::uint32_t>(s->Cost)^0x80000000u),1);s->ChargedCost=s->Cost;s->Cost=0.0f;}
}
REIMPL_REPLACE(0x1406c2d60,leaf::Initialize_Object_Callbacks_XW);
std::uint32_t Choose_Mouse_Cursor_XW(void* self){
 auto* s=static_cast<Cursor_Owner_XW*>(self);if(*engine::tutorial::Field<std::uint8_t>(0x42))return 1;
 if(Mode_Kind_XW()==2&&GameMode_Player_Has_Active_Ability_OR(*engine::modes::Manager_Field<void*,0x38>(),Current_Pointer_Field_4C(::players::Primary_Field<void>())))return 0xffffffff;
 if(s->Dragged&&(s->Dragged->Flags&8))return 5;if(s->FlagA&&s->FlagB)return 0x16;if(!s->Target)goto fallback;
 if(!Target_Flag_XW(s->Target)&&reimpl::original<bool(*)(void*)>(0x14034ce20)(s->Target)&&!(s->Target->Flags&4))return 4;
 if(!Target_Flag_XW(s->Target)&&s->Target->Kind==0xf3){void* root=Target_Root_XW(s->Target);if(root){const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());if(Relate_Flag_Owner_Pair_Entry(root,static_cast<std::uint32_t>(player),0))return 2;
 const auto index=Current_Pointer_Field_4C(::players::Primary_Field<void>());auto* m=*engine::modes::Manager_Field<Cursor_Mode_XW*,0x38>();auto* group=reinterpret_cast<Cursor_Group_XW*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(m->Groups),index));if(group&&group->Count>0){void* groups=(*engine::modes::Manager_Field<Cursor_Mode_XW*,0x38>())->Groups;void* current=Current_Pointer(::players::Primary_Field<void>());auto* nearest=reimpl::original<Cursor_Nearest_XW*(*)(void*,void*,void*)>(0x1402a8ee0)(groups,current,root);if(nearest&&nearest->Type&&nearest->Type->Flag<0)return 0x33;return 0xf;}}goto fallback;}
 if(Mode_Kind_XW()==0&&!Target_Flag_XW(s->Target)&&s->Target->Kind-0x6au<9&&Target_Root_XW(s->Target)){
 auto* root=static_cast<Modifier_Player_XW*>(Target_Root_XW(s->Target));if(root&&root->Id==static_cast<Player_XW*>(Current_Pointer(::players::Primary_Field<void>()))->Id&&s->Previous){void* a=Target_Root_XW(s->Previous);void* b=Target_Root_XW(s->Target);if(a==b)return 0x1d;}goto fallback;}
 if(s->Target->Kind==0x217)return 0x1d;
 if((s->Target->Kind-0x2dfu<0x21||s->Target->Kind-0x32fu<10)?bool(s->Target->Flags&4):(s->Target->Kind-0x300u<7)){if(!Target_Flag_XW(s->Target))return 9;}
fallback:
 if(s->CheckFirst){float point[2]={s->Position[0],s->Position[1]};if(!Select_Mouse_Widget_XP(self,point,nullptr))return 0x21;}
 if(s->CheckSecond){float point[2]={s->Position[0],s->Position[1]};if(!Select_Mouse_Widget_XP(self,point,nullptr))return 0x21;}
 return s->Active&&s->Target?0:0xffffffff;
}
REIMPL_REPLACE(0x1402f5c80,leaf::Choose_Mouse_Cursor_XW);
std::uint32_t Load_AI_Player_Files_XW(void* self,std::uint8_t replace) {
 if(!self)return 0;const std::string directory=".\\Data\\XML\\AI\\Players\\";
 auto* archive=The_Archive_Manager();WIN32_FIND_DATAA found{};void* handle=engine_io::Find_First(*archive,(directory+"*.XML").c_str(),&found);
 if(handle==INVALID_HANDLE_VALUE)return 0;
 struct Search{void* Owner;void* Handle;~Search(){engine_io::Close_Search(Owner,Handle);}} search{archive,handle};bool good=true;
 do{if(found.cFileName[0]=='.'&&(!found.cFileName[1]||(found.cFileName[1]=='.'&&!found.cFileName[2])))continue;
  std::string path=directory+found.cFileName;auto* data=engine::ai::Get_Data_Manager();
  if(replace&&Registry_File_Date_Matches_KZ(data,&path))continue;
  if(!Load_Personality_File_XP(self,&path,replace))good=false;else Cache_File_Timestamp_QQ(data,&path);
 }while(engine_io::Find_Next(archive,handle,&found));return good?1u:0u;
}

REIMPL_REPLACE(0x1404e9ec0,leaf::Load_AI_Player_Files_XW);
// Entry body and registration moved to game/platform native module.
}

#include "game/foundation/identity_map.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
namespace {
// Perception graph/request fields observed in 1403f12e0.
struct Reach_Request_XW {void* Owner;std::uint64_t Unknown8;std::uint64_t Object;std::uint8_t Unknown18[2];std::uint8_t AllowEnemy,Unknown1b,IgnoreOwner;std::uint8_t Unknown1d[3];};
FIELD(Reach_Request_XW,Owner,0);FIELD(Reach_Request_XW,Object,0x10);FIELD(Reach_Request_XW,AllowEnemy,0x1a);FIELD(Reach_Request_XW,IgnoreOwner,0x1c);static_assert(sizeof(Reach_Request_XW)==0x20);
struct Reach_Edge_XW {std::uint32_t Index;std::uint8_t Pad[12];};FIELD(Reach_Edge_XW,Index,0);static_assert(sizeof(Reach_Edge_XW)==16);
struct Reach_Node_XW {void* Object;game_stl::Vector<Reach_Edge_XW> Edges;};FIELD(Reach_Node_XW,Object,0);FIELD(Reach_Node_XW,Edges,8);
struct Reach_Graph_XW {foundation::IdentityMap Map;game_stl::Vector<Reach_Node_XW*> Nodes;std::uint8_t Pad58[0x78];std::uint32_t* Invalid;std::uint8_t Padd8[0x18];std::uint32_t* Generations;std::uint8_t Padf8[0x10];Reach_Request_XW Request;std::uint32_t Generation;std::uint8_t Initialized;};
FIELD(Reach_Graph_XW,Map,0);FIELD(Reach_Graph_XW,Nodes,0x40);FIELD(Reach_Graph_XW,Invalid,0xd0);FIELD(Reach_Graph_XW,Generations,0xf0);FIELD(Reach_Graph_XW,Request,0x108);FIELD(Reach_Graph_XW,Generation,0x128);FIELD(Reach_Graph_XW,Initialized,0x12c);
struct Reach_Data_XW {std::uint8_t Pad[0x2f4];std::int32_t Player;};FIELD(Reach_Data_XW,Player,0x2f4);
struct Reach_Object_XW {std::uint8_t Pad[0xb8];Reach_Data_XW* Data;};FIELD(Reach_Object_XW,Data,0xb8);
struct Reach_Faction_XW {std::uint8_t Pad[0x10b];std::uint8_t AllowsEnemy;};FIELD(Reach_Faction_XW,AllowsEnemy,0x10b);
struct Reach_Owner_XW {std::uint8_t Pad[0x68];Reach_Faction_XW* Faction;};FIELD(Reach_Owner_XW,Faction,0x68);
// These weights are temporary inputs to this evaluation only. A scoped owner
// keeps concurrent/reentrant evaluations independent and frees on exceptions.
struct Balance_Weights_XW {
 game_stl::Vector<float> Values{};
 ~Balance_Weights_XW(){game_stl::Free_Storage(&Values);}
};
struct Balance_Record_XW {std::uint8_t Pad[0x10];std::uint8_t Enabled;std::uint8_t Pad11[7];};FIELD(Balance_Record_XW,Enabled,0x10);static_assert(sizeof(Balance_Record_XW)==24);
struct Balance_State_XW {std::uint8_t Pad[0x3d];std::uint8_t UseType,SkipSpecial;std::uint8_t Pad3f;std::int32_t Player;std::uint8_t Pad44[4];void* Object;std::int32_t Type;std::uint8_t Pad54[12];void* Extra;};
FIELD(Balance_State_XW,UseType,0x3d);FIELD(Balance_State_XW,SkipSpecial,0x3e);FIELD(Balance_State_XW,Player,0x40);FIELD(Balance_State_XW,Object,0x48);FIELD(Balance_State_XW,Type,0x50);FIELD(Balance_State_XW,Extra,0x60);
struct Balance_Player_XW {std::uint8_t Pad[0x84];std::uint32_t Category;};FIELD(Balance_Player_XW,Category,0x84);
struct Balance_Children_XW {std::uint8_t Pad[0x18];std::int32_t Count;};FIELD(Balance_Children_XW,Count,0x18);
struct Balance_Object_XW {std::uint8_t Pad[0x54];std::uint32_t Kind;std::uint8_t Pad58[0x60];Balance_Children_XW* Children;std::uint8_t Padc0[0x1d8];void* Type;std::uint8_t Pad2a0[0x95];std::int8_t Behavior;};
FIELD(Balance_Object_XW,Kind,0x54);FIELD(Balance_Object_XW,Children,0xb8);FIELD(Balance_Object_XW,Type,0x298);FIELD(Balance_Object_XW,Behavior,0x335);
struct Weighted_Mask_XW {std::uint64_t Mask;float Weight;std::uint8_t Pad[4];};FIELD(Weighted_Mask_XW,Mask,0);FIELD(Weighted_Mask_XW,Weight,8);static_assert(sizeof(Weighted_Mask_XW)==16);
}
namespace leaf {
std::uint32_t Collect_Perception_Groups_XW(void* self,const void* input,std::uint8_t require_behavior,void* output,void* output_bits,std::uint8_t append){
 auto* s=static_cast<Reach_Graph_XW*>(self);const auto* request=static_cast<const Reach_Request_XW*>(input);
 auto* vectors=engine::ai::Perception_Reachability_Vectors();auto* bits=engine::ai::Perception_Reachability_Bits();
 if(vectors[0].Last!=vectors[0].First)vectors[0].Last=vectors[0].First;Resize_Qwords_Zero_TY(vectors+1,0);Fill_Bit_Array_KK(bits,0);Fill_Bit_Array_KK(bits+1,0);s->Request=*request;
 if(!request->Owner||!request->Object)return 0;
 // Reacquire on either side of graph construction. The predicate reads
 // two scalar fields and retains no reference to the owner or its tree.
 auto allowed=[&] {
     return leaf::Flag_Clear_And_Value_Positive_Entry(
         Get_Cached_Owner_Value_KR(reinterpret_cast<void*>(request->Object)),request->Owner);
 };
 if(!request->IgnoreOwner && !allowed())return 0;
 if(!s->Initialized)Build_Object_Connection_Graph_UH(self);resize_animation_bits(bits,static_cast<std::int32_t>(s->Map.count));resize_animation_bits(bits+1,static_cast<std::int32_t>(s->Map.count));
 if(++s->Generation==0){Reset_Parallel_Tracking_UA(self);s->Generation=1;}
 foundation::IdentityNode* found;foundation::find_identity(&s->Map,&found,&request->Object);if(found==s->Map.sentinel)return 0;
 auto node_at=[&](std::uint32_t i){return i<s->Nodes.size()?s->Nodes.First[i]:nullptr;};
 bool direct=allowed();const auto index=static_cast<std::uint32_t>(found->value);
 if(direct&&require_behavior&&!static_cast<std::uint8_t>(reimpl::original<std::int32_t(*)(void*,void**)>(0x1403f23a0)(self,reinterpret_cast<void**>(node_at(index)))))direct=false;
 if(direct&&!s->Request.AllowEnemy&&(reinterpret_cast<Reach_Object_XW*>(request->Object)->Data->Player==-1||!static_cast<Reach_Owner_XW*>(s->Request.Owner)->Faction->AllowsEnemy)&&Is_Perception_Enemy_WA(self,reinterpret_cast<void*>(request->Object)))direct=false;
 if(direct){const auto result=Collect_Perception_Reachable_WV(self,node_at(index),index,require_behavior,vectors,bits,append);if(output)reimpl::original<void(*)(void*,void*)>(0x1403f2e60)(output,vectors);if(output_bits)assign_animation_bits(static_cast<AnimationBits*>(output_bits),bits);return result;}
 auto* initial=node_at(index);const auto edges=static_cast<std::int32_t>(initial->Edges.size());std::uint32_t best=0,best_count=0;
 for(std::uint32_t i=0;i<static_cast<std::uint32_t>(edges);++i){const auto next=i<initial->Edges.size()?initial->Edges.First[i].Index:0xffffffffu;auto* node=node_at(next);const auto mask=std::uint32_t{1}<<(next&31);
 if(s->Generations[next]==s->Generation&&(s->Invalid[next>>5]&mask))continue;
 if(!Filter_Perception_Owner_WO(self,reinterpret_cast<void**>(node))){s->Invalid[next>>5]|=mask;s->Generations[next]=s->Generation;continue;}
 const auto candidate=append?best:best^1u;const auto count=Collect_Perception_Reachable_WV(self,node,next,require_behavior,vectors+candidate,bits+candidate,append);
 if(!append&&static_cast<std::int32_t>(best_count)<static_cast<std::int32_t>(count)){best_count=count;best^=1;}}
 if(output&&output!=vectors+best){auto* out=static_cast<game_stl::Vector<void*>*>(output);const auto old=*out;*out=vectors[best];vectors[best]=old;}
 if(output_bits)assign_animation_bits(static_cast<AnimationBits*>(output_bits),bits+best);return best_count;
}
REIMPL_REPLACE(0x1403f12e0,leaf::Collect_Perception_Groups_XW);
void Update_Combat_Effect_Balances_XW(void* self,void* input,void* source,void* output,std::int32_t player){
 auto* s=static_cast<Balance_State_XW*>(self);auto* combatants=static_cast<game_stl::Vector<void*>*>(input);auto* balances=static_cast<game_stl::Vector<Balance_Record_XW>*>(output);auto* from=static_cast<game_stl::Vector<Balance_Record_XW>*>(source);
 if(output!=source){const auto bytes=reinterpret_cast<std::uintptr_t>(from->Last)-reinterpret_cast<std::uintptr_t>(from->First);auto* data=from->First;if(balances->capacity()<bytes/24)Reset_Record24_Capacity_SY(output,bytes/24);std::memmove(balances->First,data,bytes);balances->Last=reinterpret_cast<Balance_Record_XW*>(reinterpret_cast<std::uint8_t*>(balances->First)+bytes);}
 auto* owner=static_cast<Balance_Player_XW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));
 Balance_Weights_XW scratch;auto* weights=&scratch.Values;if(weights->Last!=weights->First)weights->Last=weights->First;const std::uint32_t zero=0;
 if(weights->capacity()<32)Grow_Fill_Dword_Vector_TD(weights,32,&zero);else {std::memset(weights->First,0,128);weights->Last=weights->First+32;}
 for(std::int32_t i=0;i<static_cast<std::int32_t>(combatants->size());++i){
 // signature from call site 14060d4a7 (and 14060d6f7): only rcx is defined; rax consumed.
 void* object=Slot_XW<void*(*)(void*)>(combatants->First[i],0x170/8)(combatants->First[i]);void* current=combatants->First[i];if(current)Retain_XW(current);void* type=Resolve_Target_Or_Self_Entry(Choose_Combat_Type_PC(self,&current));Resolve_Fleet_Transport_Object_OJ(object);
 if(Type_Has_Special_Abilities_AA(type)){void* target=Resolve_Fleet_Transport_Object_OJ(object);auto* masks=static_cast<game_stl::Vector<Weighted_Mask_XW>*>(Collect_Weighted_Masks_XP(type,reinterpret_cast<std::uintptr_t>(target),reinterpret_cast<std::uintptr_t>(s->Extra)));auto* p=masks->First;
 for(std::int32_t j=0;j<static_cast<std::int32_t>(masks->size());++j,++p){const auto mask=p->Mask;const float value=p->Weight-1.0f;if(mask){const auto bit=std::popcount((mask-1)^mask)-1;if(value>weights->First[bit])weights->First[bit]=value;}}}}
 balances->First[0].Enabled=1;balances->First[1].Enabled=0;
 if(s->Player==player&&s->Object){float amount=Get_Type_Scaled_Value_MC(s->Object);std::uint32_t selected=0xffffffff;if(amount>0){Select_Weighted_Record_MD(self,amount,s->Object,output,&selected);Consume_Effect_Balance_NZ(self,&amount,s->Object,output,static_cast<std::int32_t>(selected),weights,s->Type);}}
 for(std::int32_t i=0;i<static_cast<std::int32_t>(combatants->size());++i){auto* object=static_cast<Balance_Object_XW*>(Slot_XW<void*(*)(void*)>(combatants->First[i],0x170/8)(combatants->First[i]));void* current=combatants->First[i];if(current)Retain_XW(current);void* type=Choose_Combat_Type_PC(self,&current);std::uint32_t selected=0xffffffff;std::int32_t available=-1;
 auto consume=[&](void* key){float amount=Get_Type_Scaled_Value_MC(key);if(amount>0&&available!=0){Select_Weighted_Record_MD(self,amount,key,output,&selected);Consume_Effect_Balance_NZ(self,&amount,key,output,static_cast<std::int32_t>(selected),weights,s->Type);selected=0;available=0;}};
 if(!s->UseType&&object->Behavior!=-1){auto* children=object->Children;if(children){const auto count=children->Count;for(std::int32_t j=0;j<count;++j){void* child=reimpl::original<void*(*)(void*,std::int32_t)>(0x1404b8090)(children,j);if(child)consume(child);}}}
 else {const bool special=object->Kind==0x3fffff;const auto category=owner->Category;
 if(special&&leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(object->Type),0x5c,-1)&&s->SkipSpecial){reimpl::original<std::int64_t(*)(void*,std::int32_t)>(0x140373f40)(type,static_cast<std::int32_t>(category));}
 else {const auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::int32_t)>(0x140373f40)(type,static_cast<std::int32_t>(category)));if(special)for(std::int32_t j=0;j<count;++j){void* key=Category_Value_With_Fallback_BZ(type,category,j);if(key){const auto quantity=Find_Tier_Value_BW(type,category,key);if(static_cast<std::int32_t>(quantity)>0)for(std::uint32_t k=0;k<quantity;++k)consume(key);}}}
 if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),5,-1)||!s->UseType)consume(type);}}
}
REIMPL_REPLACE(0x14060d2a0,leaf::Update_Combat_Effect_Balances_XW);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
namespace {
struct Detour_Vector_XW {float V[3];};static_assert(sizeof(Detour_Vector_XW)==12);
struct Detour_Spline_XW {std::uint8_t Pad[0x88];float Length;};FIELD(Detour_Spline_XW,Length,0x88);
struct Detour_State_XW {std::uint8_t Pad[0x18];void* Target;std::uint8_t Pad20[0x10];void* Spline;float Radius;std::uint8_t Pad3c[12];void* Renderable;std::uint8_t Done;std::uint8_t Pad51[3];float Remaining;std::uint8_t Pad58[0x40];Detour_Vector_XW Direction;};
FIELD(Detour_State_XW,Target,0x18);FIELD(Detour_State_XW,Spline,0x30);FIELD(Detour_State_XW,Radius,0x38);FIELD(Detour_State_XW,Renderable,0x48);FIELD(Detour_State_XW,Done,0x50);FIELD(Detour_State_XW,Remaining,0x54);FIELD(Detour_State_XW,Direction,0x98);
struct Detour_Type_XW {std::uint8_t Pad[0x7e];std::uint8_t SubtractRadius,Terrain;std::uint8_t Pad80[0x43c];float Range;std::uint8_t Pad4c0[0x1b30];float Threshold;};
FIELD(Detour_Type_XW,SubtractRadius,0x7e);FIELD(Detour_Type_XW,Terrain,0x7f);FIELD(Detour_Type_XW,Range,0x4bc);FIELD(Detour_Type_XW,Threshold,0x1ff0);
struct Detour_Object_XW {std::uint8_t Pad[0x78];Detour_Vector_XW Position;std::uint8_t Pad84[0x64];Detour_State_XW* Detour;std::uint8_t Padf0[0x1a8];Detour_Type_XW* Type;};
FIELD(Detour_Object_XW,Position,0x78);FIELD(Detour_Object_XW,Detour,0xe8);FIELD(Detour_Object_XW,Type,0x298);
struct Detour_Ray_XW {Detour_Vector_XW Start,End,Delta,Unit;float Squared,Length;};FIELD(Detour_Ray_XW,Start,0);FIELD(Detour_Ray_XW,End,12);FIELD(Detour_Ray_XW,Delta,24);FIELD(Detour_Ray_XW,Unit,36);FIELD(Detour_Ray_XW,Squared,48);FIELD(Detour_Ray_XW,Length,52);static_assert(sizeof(Detour_Ray_XW)==56);
struct Detour_Sphere_XW {Detour_Vector_XW Center;float Radius;};FIELD(Detour_Sphere_XW,Center,0);FIELD(Detour_Sphere_XW,Radius,12);
// Hit at rbp+20, next local rbp+48: full 0x28-byte original storage.
struct Detour_Hit_XW {std::uint16_t Details;std::uint8_t Pad2[2];float Fraction,Unknown8;Detour_Vector_XW Normal,Point;std::uint8_t Pad24[4];};
FIELD(Detour_Hit_XW,Details,0);FIELD(Detour_Hit_XW,Fraction,4);FIELD(Detour_Hit_XW,Unknown8,8);FIELD(Detour_Hit_XW,Normal,12);FIELD(Detour_Hit_XW,Point,24);static_assert(sizeof(Detour_Hit_XW)==40);
struct Detour_Node_XW {Detour_Node_XW* Next;Detour_Node_XW* Previous;Detour_Vector_XW Position;std::uint8_t Pad[4];};FIELD(Detour_Node_XW,Next,0);FIELD(Detour_Node_XW,Previous,8);FIELD(Detour_Node_XW,Position,16);static_assert(sizeof(Detour_Node_XW)==32);
struct Detour_List_XW {Detour_Node_XW* First;Detour_Node_XW* Last;std::uint32_t Count;};FIELD(Detour_List_XW,First,0);FIELD(Detour_List_XW,Last,8);FIELD(Detour_List_XW,Count,16);
struct Detour_Iterator_XW {Detour_List_XW* Owner;Detour_Node_XW* Node;};FIELD(Detour_Iterator_XW,Owner,0);FIELD(Detour_Iterator_XW,Node,8);
Detour_Vector_XW Difference_XW(const Detour_Vector_XW& a,const Detour_Vector_XW& b){return {{a.V[0]-b.V[0],a.V[1]-b.V[1],a.V[2]-b.V[2]}};}
Detour_Vector_XW Midpoint_XW(const Detour_Vector_XW& a,const Detour_Vector_XW& b){return {{(a.V[0]+b.V[0])*0.5f,(a.V[1]+b.V[1])*0.5f,(a.V[2]+b.V[2])*0.5f}};}
float Detour_Squared_XW(const Detour_Vector_XW& a){return (a.V[1]*a.V[1]+a.V[0]*a.V[0])+a.V[2]*a.V[2];}
void Normalize_Detour_XW(Detour_Vector_XW& a){leaf::Normalize_Vector3_Fast_BP(&a);}
Detour_Node_XW* New_Detour_Node_XW(const Detour_Vector_XW& p){auto* n=static_cast<Detour_Node_XW*>(game_stl::Game_New(32));if(n){n->Position=p;n->Next=nullptr;n->Previous=nullptr;}return n;}
void Append_Detour_Node_XW(Detour_List_XW& list,Detour_Node_XW* node){if(!node)return;if(list.Last)list.Last->Next=node;node->Previous=list.Last;node->Next=nullptr;if(!list.Last)list.First=node;list.Last=node;++list.Count;}
Detour_Node_XW* Pop_Detour_Node_XW(Detour_List_XW& list,bool front){auto* n=front?list.First:list.Last;if(n){if(front){if(n->Next)n->Next->Previous=nullptr;list.First=n->Next;if(!list.First)list.Last=nullptr;}else{if(n->Previous)n->Previous->Next=nullptr;list.Last=n->Previous;if(!list.Last)list.First=nullptr;}n->Next=nullptr;n->Previous=nullptr;--list.Count;}return n;}
void Build_Detour_XW(void* self,void* object,void* target,bool front){
 auto* o=static_cast<Detour_Object_XW*>(object);auto* type=o->Type;if(!type)return;auto* state=o->Detour;if(!state)return;
 const float range=type->Range,old_radius=state->Radius;const auto position=o->Position;auto direction=state->Direction;Normalize_Detour_XW(direction);if(!target)return;
 const auto center=static_cast<Detour_Object_XW*>(target)->Position;const auto displacement=Difference_XW(center,position);const float dot=(direction.V[0]*displacement.V[0]+direction.V[1]*displacement.V[1])+displacement.V[2]*direction.V[2];
 if(dot<0.0f){state->Done=1;return;} // COMISS zero,dot / JA: unordered continues in both functions.
 const float offset=front?30.0f:20.0f;Detour_Vector_XW first,second;
 for(unsigned i=0;i<3;++i){first.V[i]=position.V[i]+direction.V[i]*offset;second.V[i]=first.V[i]+direction.V[i]*offset;}
 Detour_Ray_XW ray;for(unsigned i=0;i<3;++i){ray.End.V[i]=direction.V[i]*1000000.0f+second.V[i];ray.Start.V[i]=direction.V[i]*0.5f+second.V[i];ray.Delta.V[i]=ray.End.V[i]-ray.Start.V[i];}
 ray.Squared=Detour_Squared_XW(ray.Delta);ray.Length=foundation::Square_Root(ray.Squared);const float inverse=1.0f/ray.Length;for(unsigned i=0;i<3;++i)ray.Unit.V[i]=ray.Delta.V[i]*inverse;
 const float radius=foundation::Square_Root(Detour_Squared_XW(Difference_XW(second,center)));Detour_Sphere_XW sphere{center,radius};Detour_Hit_XW hit;hit.Details=1;hit.Fraction=1.0f;hit.Unknown8=0.0f;hit.Normal={{0,0,1}};hit.Point={{0,0,0}};
 if(!leaf::Ray_Sphere_Intersection_CN(&ray,&sphere,&hit)){state->Done=1;return;}const auto intersection=hit.Point;
 void* spline=game_stl::Game_New(200);if(spline)spline=leaf::Construct_Spline_LT(spline);void* current=state->Spline;
 // signature from call sites 1404cd259/1404cd26b and 1404cdea0/1404cdeb2:
 // reference slots 1 and 0 take only defined rcx (rdx is vtable scratch).
 if(current!=spline){if(current)Release_XW(current);state->Spline=spline;current=nullptr;if(spline){Retain_XW(spline);current=state->Spline;}}
 auto original_position=o->Position;leaf::Append_Triple_UA(current,&original_position);original_position=o->Position;leaf::Subdivide_Spline_Path_UL(self,original_position.V,first.V,0.0f,1.0f,object,0,0,1);
 auto incoming=Difference_XW(second,center);Normalize_Detour_XW(incoming);auto outgoing=Difference_XW(intersection,center);Normalize_Detour_XW(outgoing);auto middle=Midpoint_XW(outgoing,incoming);Normalize_Detour_XW(middle);
 auto nearer_in=Midpoint_XW(middle,incoming);Normalize_Detour_XW(nearer_in);auto nearer_out=Midpoint_XW(middle,outgoing);Normalize_Detour_XW(nearer_out);nearer_in=Midpoint_XW(nearer_in,incoming);Normalize_Detour_XW(nearer_in);
 // Rear traversal inserts outgoing then incoming; front traversal reverses it.
 auto* a=New_Detour_Node_XW(front?nearer_in:nearer_out);auto* b=New_Detour_Node_XW(front?nearer_out:nearer_in);Detour_List_XW list{nullptr,nullptr,0};Append_Detour_Node_XW(list,a);Append_Detour_Node_XW(list,b);
 Detour_Iterator_XW iterator{&list,list.First};Detour_Vector_XW extra{{0,0,0}};
 // Rear: rsp+60 becomes nearer_out, rbp-38 receives nearer_in.
 // Front: rsp+60 receives the original incoming, rbp-38 receives nearer_out.
 leaf::Subdivide_Sphere_Edge_VL((front?incoming:nearer_out).V,(front?nearer_out:nearer_in).V,extra.V,&list,&iterator,radius,front?type->Threshold:type->Threshold*0.5f);
 if(front&&static_cast<std::int32_t>(list.Count)>2){auto* n=Pop_Detour_Node_XW(list,true);if(n)game_stl::Game_Delete(n,32);n=Pop_Detour_Node_XW(list,true);if(n)game_stl::Game_Delete(n,32);}
 Detour_Vector_XW last=second;while(list.Count){auto* n=Pop_Detour_Node_XW(list,front);for(unsigned i=0;i<3;++i)last.V[i]=radius*n->Position.V[i]+center.V[i];leaf::Append_Triple_UA(state->Spline,&last);if(n)game_stl::Game_Delete(n,32);}
 direction.V[2]=0.0f;Normalize_Detour_XW(direction);
 auto trim=[&](float distance,Detour_Vector_XW& point){std::int32_t segment,point_index;
 if(!(static_cast<Detour_Spline_XW*>(state->Spline)->Length>distance))return false;
 if(!leaf::Evaluate_Spline_KQ(state->Spline,distance,point.V,&segment,&point_index))return false;
 if(static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*)>(0x14022fe40)(state->Spline))<=point_index)return false;
 auto i=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*)>(0x14022fe40)(state->Spline))-1;for(;i>=point_index;--i)reimpl::original<void(*)(void*,std::uint32_t)>(0x14022fcc0)(state->Spline,static_cast<std::uint32_t>(i));return true;};
 if(front||!o->Type->Terrain){const float extension=(range-old_radius)-offset;Detour_Vector_XW end;for(unsigned i=0;i<3;++i)end.V[i]=direction.V[i]*extension+last.V[i];leaf::Subdivide_Spline_Path_UL(self,last.V,end.V,1.0f,1.0f,object,front?0:1,front?0:1,1);leaf::Sample_Cubic_Spline_XR(state->Spline,10,0);Detour_Vector_XW point;
 if(trim(front?range:range-old_radius,point)){if(!front&&radius*radius<Detour_Squared_XW(Difference_XW(point,center))){void* scene=reinterpret_cast<void*>(leaf::GameObjectClass_Get_Render_Scene_OZ(object));point.V[2]=leaf::Terrain_Bilinear_Height_CE(leaf::SceneClass_Get_Root_LW(scene),point.V[0],point.V[1])-5.0f;}leaf::Append_Triple_UA(state->Spline,&point);}}
 else {const float distance=foundation::Square_Root(Detour_Squared_XW(Difference_XW(last,center)));const float extension=(radius-distance)+20.0f;last.V[0]=last.V[0]+direction.V[0]*extension;last.V[1]=direction.V[1]*extension+last.V[1];void* scene=reinterpret_cast<void*>(leaf::GameObjectClass_Get_Render_Scene_OZ(object));last.V[2]=leaf::Terrain_Bilinear_Height_CE(leaf::SceneClass_Get_Root_LW(scene),last.V[0],last.V[1])-5.0f;leaf::Append_Triple_UA(state->Spline,&last);}
 if(o->Type->SubtractRadius)state->Remaining=state->Remaining-state->Radius;leaf::Sample_Cubic_Spline_XR(state->Spline,front?10:20,0);state->Target=nullptr;state->Radius=0;state->Done=1;
 auto manager=[&](){void* scene=reinterpret_cast<void*>(leaf::GameObjectClass_Get_Render_Scene_OZ(object));
 // signature from call sites 1404cda03/1404ce59f and 1404cda71/1404ce60d: scene slot 0x78, rcx only, rax read.
 return Slot_XW<void*(*)(void*)>(scene,0x78/8)(scene);};
 if(projectiles::Spline_Rendering_Enabled_Flag()&&state->Renderable){void* m=manager();
 // signature from call site 1404cda10 / 1404ce5ac: rcx manager, rdx renderable; unused return.
 Slot_XW<void(*)(void*,void*)>(m,0xb0/8)(m,state->Renderable);}
 void* renderable=game_stl::Game_New(0xf0);if(renderable)renderable=reimpl::original<void*(*)(void*,void*)>(0x1407ad2e0)(renderable,state->Spline);if(state->Renderable!=renderable){if(state->Renderable)Release_XW(state->Renderable);state->Renderable=renderable;if(renderable)Retain_XW(renderable);}
 if(projectiles::Spline_Rendering_Enabled_Flag()){void* m=manager();
 // signature from call site 1404cda7e / 1404ce61a: rcx manager, rdx renderable; unused return.
 Slot_XW<void(*)(void*,void*)>(m,0xa8/8)(m,state->Renderable);}
}
}
namespace leaf {
void Build_Rear_Sphere_Detour_XW(void* self,void* object,void* target){Build_Detour_XW(self,object,target,false);}
REIMPL_REPLACE(0x1404cceb0,leaf::Build_Rear_Sphere_Detour_XW);
void Build_Front_Sphere_Detour_XW(void* self,void* object,void* target){Build_Detour_XW(self,object,target,true);}
REIMPL_REPLACE(0x1404cdb00,leaf::Build_Front_Sphere_Detour_XW);
}
