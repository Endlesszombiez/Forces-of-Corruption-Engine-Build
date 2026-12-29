#include "game/modes/collision_grid.hpp"
#include "game/ai/literal_index.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/production/modifier_entries.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/leaf/leaf_ge/typed_check.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/index_lookup.hpp"
#include "game/lua/script/global_values.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ui/component_text.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/wide_strings.hpp"
#include <stdexcept>
#include "game/ui/component_tables.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/font_manager.hpp"
#include "game/io/logging.hpp"
#include "game/render/graphics_detail_application.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/texture_quality.hpp"
#include "game/render/texture_loading.hpp"
#include "game/render/graphics_startup.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/localization/database.hpp"
#include "game/net/primary_network.hpp"
#include "game/threading/thread_identity.hpp"
// Recovered leaf_wb routines. Original names unknown unless identified below.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <windows.h>
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/lua/lua_bg/leaf_api_lua_bg.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_d/go_d.hpp"
namespace {
using U8=std::uint8_t; using U32=std::uint32_t; using I32=std::int32_t; using Word=std::uintptr_t;
// Signature is supplied at each call site; slot displacement divided by eight.
template<class F> F Slot_WB(void* object, std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
// Lua RTTI chains: +8 links the next type descriptor.
struct TypeInfo { void* Unknown; TypeInfo* Next; };
static_assert(offsetof(TypeInfo,Next)==8);
struct LuaValue { void** Vtable; Word Unknown08; union { double Number; Word Boolean; game_stl::String Text; }; };
static_assert(offsetof(LuaValue,Number)==0x10); static_assert(offsetof(LuaValue,Boolean)==0x10); static_assert(offsetof(LuaValue,Text)==0x10);
struct LuaArgs { U8 Pad[0x10]; LuaValue** First; LuaValue** Last; };
static_assert(offsetof(LuaArgs,First)==0x10); static_assert(offsetof(LuaArgs,Last)==0x18);
bool Has_Type_WB(LuaValue* value,Word type) {
 if(!value)return false;
 // signature from call site: rcx=value; slot +0x20 returns descriptor in rax.
 for(auto* t=Slot_WB<TypeInfo*(*)(void*)>(value,4)(value);t;t=t->Next)if(engine::lua::Type_Matches(t,type))return true;
 return false;
}
// LuaUserVar reference slots; signature from call sites: only rcx is defined.
void Retain_WB(LuaValue* v){Slot_WB<void(*)(void*)>(v,0)(v);}
void Release_WB(LuaValue* v){Slot_WB<void(*)(void*)>(v,1)(v);}
struct Wrapper { U8 Pad[0x60]; void* Object; }; static_assert(offsetof(Wrapper,Object)==0x60);
struct Thread { U8 Pad[0x60]; I32 Current; }; static_assert(offsetof(Thread,Current)==0x60);
struct LookupResult { Word Unknown; void* Node; };static_assert(offsetof(LookupResult,Node)==8);
struct ValueNode { U8 Pad[0x30]; void* Value; };static_assert(offsetof(ValueNode,Value)==0x30);
struct AbilityOwner { U8 Pad[0x28]; void* Object; };static_assert(offsetof(AbilityOwner,Object)==0x28);
struct PositionObject { U8 Pad[0x78]; float Position[3]; };static_assert(offsetof(PositionObject,Position)==0x78);
struct PairCommand { U8 Pad[0x40]; void** First; void** Last; U8 Pad50[0x28]; I32 State; };
static_assert(offsetof(PairCommand,First)==0x40);static_assert(offsetof(PairCommand,Last)==0x48);static_assert(offsetof(PairCommand,State)==0x78);
// Particle system pre-update fields, from 0x140163a90.
struct ParticleParent { U8 Pad[0xc8]; U8 Frozen; };static_assert(offsetof(ParticleParent,Frozen)==0xc8);
struct ParticleType { U8 Pad[0x87f]; U8 Special; };static_assert(offsetof(ParticleType,Special)==0x87f);
struct Particles { U8 Pad[0xf8]; I32 Mode; U8 Padfc[4]; ParticleParent* Parent; U8 Pad108[4]; float Time; U8 Pad110[8]; ParticleType* Type; U32 Seed; U8 Pad124[0x90]; float Delta; U8 Pad1b8[5]; U8 Dirty; U8 Pad1be[2]; U32 SavedSeed; U8 Pad1c4[0x18]; U32 Bounds[6]; U8 Pad1f4[0xd8]; U8 Disabled; };
static_assert(offsetof(Particles,Mode)==0xf8);static_assert(offsetof(Particles,Parent)==0x100);static_assert(offsetof(Particles,Time)==0x10c);static_assert(offsetof(Particles,Type)==0x118);static_assert(offsetof(Particles,Seed)==0x120);static_assert(offsetof(Particles,Delta)==0x1b4);static_assert(offsetof(Particles,Dirty)==0x1bd);static_assert(offsetof(Particles,SavedSeed)==0x1c0);static_assert(offsetof(Particles,Bounds)==0x1dc);static_assert(offsetof(Particles,Disabled)==0x2cc);
struct Dialog {U8 Pad[0x2040];U8 Open;U8 Pad2041[0xf];void* Child;U8 Pad2058[0xa98];U8 HasId;U8 Pad2af1[3];I32 Id;};
static_assert(offsetof(Dialog,Open)==0x2040);static_assert(offsetof(Dialog,Child)==0x2050);static_assert(offsetof(Dialog,HasId)==0x2af0);static_assert(offsetof(Dialog,Id)==0x2af4);
struct Mode {void** Vtable;U8 Pad08[0x10];void* Registry;};static_assert(offsetof(Mode,Registry)==0x18);
struct FadeValue {U8 Pad[0x2c];I32 Alpha;};static_assert(offsetof(FadeValue,Alpha)==0x2c);
struct FadeOwner {U8 Pad[0x26b2];U8 Active;U8 Pad26b3[0x35d];I32 Counter;U8 Pad2a14[0xc];void** Items;I32 Count;U8 Pad2a2c[4];U8 Alpha;};
static_assert(offsetof(FadeOwner,Active)==0x26b2);static_assert(offsetof(FadeOwner,Counter)==0x2a10);static_assert(offsetof(FadeOwner,Items)==0x2a20);static_assert(offsetof(FadeOwner,Count)==0x2a28);static_assert(offsetof(FadeOwner,Alpha)==0x2a30);
struct BuildContext { U8 Pad[0xf0];void* Target; };static_assert(offsetof(BuildContext,Target)==0xf0);
struct BuildTarget {U8 Pad[0x88];void* Amount;};static_assert(offsetof(BuildTarget,Amount)==0x88);
struct TaskRef {U8 Pad[0x10];void** Vtable;};static_assert(offsetof(TaskRef,Vtable)==0x10);
struct BuildState {U8 Pad[0x34];I32 Kind;};static_assert(offsetof(BuildState,Kind)==0x34);
struct BuildResult {U8 Pad[0x28];BuildState* State;};static_assert(offsetof(BuildResult,State)==0x28);
struct BuildOwner {U8 Pad[0xc];U32 State;U8 Pad10[0x18];U8 Dirty;U8 Pad29[0x17];U8 Listener[0x28];void* Object;U8 Pad70[0x18];void* Type;U8 Pad90[0x10];BuildContext* Context;U8 Pada8[0x20];TaskRef* Task;U8 Active;};
static_assert(offsetof(BuildOwner,State)==0xc);static_assert(offsetof(BuildOwner,Dirty)==0x28);static_assert(offsetof(BuildOwner,Listener)==0x40);static_assert(offsetof(BuildOwner,Object)==0x68);static_assert(offsetof(BuildOwner,Type)==0x88);static_assert(offsetof(BuildOwner,Context)==0xa0);static_assert(offsetof(BuildOwner,Task)==0xc8);static_assert(offsetof(BuildOwner,Active)==0xd0);
struct SignalObject {U8 Pad[0x38];U8 Generator[1];};static_assert(offsetof(SignalObject,Generator)==0x38);
}
namespace leaf {
// Entry implemented by game/net/primary_network.cpp.
bool Ability_Five_Allowed_WB(void* raw){auto* s=static_cast<AbilityOwner*>(raw);auto* mode=*engine::modes::Manager_Field<void*,0x38>(); // signature from call site 0x140568e32: rcx only, eax result; slot 28.
 I32 kind=mode?Slot_WB<I32(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<I32,0x1c>();
 return !(kind==2 && Is_Unit_Ability_Enabled_VU(s->Object,5,1));}
REIMPL_REPLACE(0x140568e10,leaf::Ability_Five_Allowed_WB);
Word Face_Immediate_WB(void* raw,void* script,void* argsRaw){auto* s=static_cast<Wrapper*>(raw);auto* args=static_cast<LuaArgs*>(argsRaw);if(!s->Object)return 0;
 if(!args || ((reinterpret_cast<Word>(args->Last)-reinterpret_cast<Word>(args->First))&~Word(7))==0)Script_Error_VR(script,reimpl::at<char>(0x1408a03b0));
 else {float position[4];if(static_cast<U8>(Resolve_Wrapper_Position_PU(*args->First,position,nullptr))){Face_Object_Toward_PG(s->Object,position);return 0;}Script_Error_VR(script,reimpl::at<char>(0x1408a0410));}return 0;}
REIMPL_REPLACE(0x140576110,leaf::Face_Immediate_WB);
Word Kill_Lua_Thread_WB(void*,void* script,void* argsRaw){auto* args=static_cast<LuaArgs*>(argsRaw);
 if(static_cast<Word>(args->Last-args->First)<1){Script_Error_VR(script,"LuaCreateThread::Kill -- Expected a thread id parameter.");return 0;}
 auto* value=*args->First;if(!Has_Type_WB(value,0x140a157c0)){Script_Error_VR(script,"LuaCreateThread::Kill -- Expected a number for thread id parameter.");return 0;}
 Retain_WB(value);return engine::lua::With_Reference(value,[&]() -> Word {I32 id=_mm_cvttsd_si32(_mm_set_sd(value->Number));if(static_cast<Thread*>(script)->Current!=id)Clear_Lua_Thread_Record_PF(script,id);return 0;});}
REIMPL_REPLACE(0x140255e40,leaf::Kill_Lua_Thread_WB);
Word Get_Global_Lua_Value_WB(void* self,void* script,void* argsRaw){auto* args=static_cast<LuaArgs*>(argsRaw);auto count=args->Last-args->First;
 if(count!=1){Script_Error_VR(script,"GlobalValue::Get -- Invalid number of parameters %d should be 1",count);return 0;}
 auto* value=*args->First;if(!Has_Type_WB(value,0x140a157d0)){Script_Error_VR(script,"GlobalValue::Get -- Invalid parameter 1, should be a string.");return 0;}
 return reinterpret_cast<Word>(engine::lua::Return_Global_Value(static_cast<luascript::LuaUserVar*>(self),value->Text));}

REIMPL_REPLACE(0x140255880,leaf::Get_Global_Lua_Value_WB);
bool Check_Pair_Grid_WB(void* raw){auto* s=static_cast<PairCommand*>(raw);if(static_cast<Word>(s->Last-s->First)<2 || !s->First[0] || !s->First[1]){s->State=2;return true;}
 void* first=s->First[0];void* second=s->First[1]; // signature from call sites 0x140686ec5/0x140686edb: rcx + edx=1, rax result; slot 2.
 void* a=Slot_WB<void*(*)(void*,U32)>(first,2)(first,1);void* b=Slot_WB<void*(*)(void*,U32)>(second,2)(second,1);
 if(a){if(!Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),first,static_cast<PositionObject*>(first)->Position,0)){s->State=3;return true;}if(!b)return false;}
 else if(!b){s->State=3;return true;}
 if(Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),second,static_cast<PositionObject*>(second)->Position,0))return false;s->State=3;return true;}
REIMPL_REPLACE(0x140686e80,leaf::Check_Pair_Grid_WB);
void Begin_Particle_Update_WB(void* raw,float delta){auto* s=static_cast<Particles*>(raw);if(s->Parent->Frozen && !*engine::graphics::Particle_Override_Field())return;
 s->Delta=delta;s->Dirty=1;s->SavedSeed=s->Seed;s->Time=delta+s->Time;
 s->Bounds[0]=s->Bounds[1]=s->Bounds[2]=0x5d5e0b6b;s->Bounds[3]=s->Bounds[4]=s->Bounds[5]=0xdd5e0b6b;
 if(!s->Mode && s->Disabled)return;
 if(s->Type->Special)return Advance_Particles_KV(raw,delta);return Age_And_Integrate_Particles_VR(raw,delta);}
REIMPL_REPLACE(0x140163a90,leaf::Begin_Particle_Update_WB);
void Open_Component_Dialog_WB(void* raw){auto* s=static_cast<Dialog*>(raw);auto* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x107));if(!component || s->Open)return;
 // signature from call site 0x1402f4ec0: rcx, edx=0, r8=callback; r9 is vtable scratch. Slot 93.
 Slot_WB<void(*)(void*,U32,void*)>(component,93)(component,0,reimpl::at<void>(0x1402f4f30));s->Open=1;
 // signature from 0x1402f4edd: rcx + dl=1; slot 15.
 if(s->Child)Slot_WB<void(*)(void*,U8)>(s->Child,15)(s->Child,1);
 if(s->HasId && s->Id!=-1){auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();auto* object=::collision::Find_Object_By_Id(mode->Registry,static_cast<U32>(s->Id));
 // signature from 0x1402f4f0e: rcx + edx=0x46; r8 is vtable scratch. Slot 2.
 void* ability=Slot_WB<void*(*)(void*,U32)>(object,2)(object,0x46);Arm_Modified_Recharge_VV(ability,0x37);}}
REIMPL_REPLACE(0x1402f4e90,leaf::Open_Component_Dialog_WB);
void Fade_Text_Buttons_WB(void* raw,I32 delta){auto* s=static_cast<FadeOwner*>(raw);bool allZero=true;
 for(I32 i=0;i<s->Count;++i){auto* object=s->Items[i]; // signature from call site 0x1402f4cf1: rcx + dl=1, rax pointer. Slot 78.
 auto* value=Slot_WB<FadeValue*(*)(void*,U8)>(object,78)(object,1);I32 alpha=static_cast<I32>(static_cast<U32>(value->Alpha)+static_cast<U32>(delta));if(alpha<0)alpha=0;else if(alpha>255)alpha=255;
 allZero=alpha==0 && allZero;object=s->Items[i]; // signature from 0x1402f4d33: rcx + edx=alpha; slot 4.
 Slot_WB<void(*)(void*,I32)>(object,4)(object,alpha);s->Alpha=static_cast<U8>(alpha);}
 if(!allZero)return;for(I32 i=0;i<s->Count;++i){void* object=s->Items[i];if(object){Destroy_Text_Button_VM(object);reimpl::call<void>(0x140769c94,object,std::size_t(0x7e8));}}
 s->Count=0;s->Active=0;s->Counter=0;s->Alpha=0;}
REIMPL_REPLACE(0x1402f4ca0,leaf::Fade_Text_Buttons_WB);
void Attach_Build_Object_WB(void* raw,void* objectRaw){auto* s=static_cast<BuildOwner*>(raw);auto* object=static_cast<SignalObject*>(objectRaw);s->Object=object;
 auto* manager=statics::Signal_Generator();Attach_Signal_If_Present_QP(manager,object?object->Generator:nullptr,s->Listener,0x10);
 if(s->Task){Remove_Build_Task_QW(s->Task);if(s->Task){ // signature from 0x140647e54: rcx=task+0x10, slot 1; no other argument is defined.
 auto* ref=&s->Task->Vtable;Slot_WB<void(*)(void*)>(ref,1)(ref);s->Task=nullptr;}}
 if(s->Active){U32 amount=Get_Type_Cost_VS(s->Type,nullptr);auto* target=static_cast<BuildTarget*>(s->Context->Target);
 reimpl::original<void(*)(void*,float)>(0x1406931e0)(target->Amount,static_cast<float>(static_cast<I32>(amount)));}
 auto* result=static_cast<BuildResult*>(Get_Target_Child_Value_UB(s->Context->Target));s->Dirty=1;s->State=result->State->Kind==0?0x16:3;}
REIMPL_REPLACE(0x140647df0,leaf::Attach_Build_Object_WB);
} // namespace leaf

namespace {
// PerceptionParameterBindingsClass (vtable 0x1408683e0); 0x78 bytes,
// with +8 hash storage and selector range at +0x60/+0x68.
struct BindingMap {U8 Flags[4];float Load;game_stl::ListNode* Head;Word Size;game_stl::Vector<Word> Buckets;Word Mask,Count;};
static_assert(offsetof(BindingMap,Head)==8);static_assert(offsetof(BindingMap,Size)==0x10);static_assert(offsetof(BindingMap,Buckets)==0x18);static_assert(sizeof(BindingMap)==0x40);
struct Bindings {void* Vtable;BindingMap Map;Word Value48;U32 Value50;U8 Pad54[4];void* Context;U32* First;U32* Last;Word State;};
static_assert(offsetof(Bindings,Map)==8);static_assert(offsetof(Bindings,Value48)==0x48);static_assert(offsetof(Bindings,Value50)==0x50);static_assert(offsetof(Bindings,Context)==0x58);static_assert(offsetof(Bindings,First)==0x60);static_assert(offsetof(Bindings,Last)==0x68);static_assert(offsetof(Bindings,State)==0x70);static_assert(sizeof(Bindings)==0x78);
struct EvalType {U8 Pad[0x4c];I32 Id;};static_assert(offsetof(EvalType,Id)==0x4c);
struct Evaluator {U8 Pad[0x98];EvalType* Type;void* Source;};static_assert(offsetof(Evaluator,Type)==0x98);static_assert(offsetof(Evaluator,Source)==0xa0);
struct ContextHolder {U8 Pad[0x58];void* Context;};static_assert(offsetof(ContextHolder,Context)==0x58);
struct Context {U8 Pad[0x40];void* Source;U8 Pad48[8];void* Extra;};static_assert(offsetof(Context,Source)==0x40);static_assert(offsetof(Context,Extra)==0x50);
struct EvalFrame {BindingMap Map;void* Source;void* Item;void* Extra;};static_assert(offsetof(EvalFrame,Source)==0x40);static_assert(offsetof(EvalFrame,Item)==0x48);static_assert(offsetof(EvalFrame,Extra)==0x50);
struct TlsBlock {U8 Pad[0xd4];I32 Epoch;};static_assert(offsetof(TlsBlock,Epoch)==0xd4);
void Append_WB(game_stl::Vector<U32>* v,const U32* value){if(v->Last==v->End)leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);else{*v->Last=*value;++v->Last;}}
void Reset_Selector_WB(Word base,Word,const U32* value){auto* v=&engine::ai::Perception_Selector(base);if(v->Last-v->First!=0)v->Last=v->First;Append_WB(v,value);}
void Setup_Bindings_WB(Bindings* b,void* context,Word selector){leaf::Construct_Perception_Bindings_QF(b);auto* v=&engine::ai::Perception_Selector(selector);b->Context=context;b->First=v->First;b->Last=v->Last;b->State=0;}
// signature from evaluator call sites: slot +0x40 has rcx only and returns vector pointer;
// slot +0x28 has rcx only and returns evaluator; slot +8 has rcx,rdx,r8 and AL result.
game_stl::Vector<void*>* Items_WB(void* source){return Slot_WB<game_stl::Vector<void*>*(*)(void*)>(source,8)(source);}
bool Eval_Item_WB(void* item,Bindings* b,double* result){void* evaluator=Slot_WB<void*(*)(void*)>(item,5)(item);return Slot_WB<bool(*)(void*,void*,double*)>(evaluator,1)(evaluator,b,result);}
struct Curve {game_stl::Vector<Word> Values;U8 Flag18;U8 Pad19[7];U8 Flag20;U8 Pad21[7];U32 Value28;U8 Samples[0x20];};
static_assert(offsetof(Curve,Flag18)==0x18);static_assert(offsetof(Curve,Flag20)==0x20);static_assert(offsetof(Curve,Value28)==0x28);static_assert(offsetof(Curve,Samples)==0x2c);
struct DiagNode {U8 Pad[0x10];DiagNode* Parent;U8 Pad18[0x40];void* Data;};static_assert(offsetof(DiagNode,Parent)==0x10);static_assert(offsetof(DiagNode,Data)==0x58);
struct DiagItem {Word Unknown;void* Parent;U8 Pad10[8];DiagNode* Node;U8 Enabled;};static_assert(offsetof(DiagItem,Parent)==8);static_assert(offsetof(DiagItem,Node)==0x18);static_assert(offsetof(DiagItem,Enabled)==0x20);
struct DiagOwner {U8 Pad[0x78];DiagNode* Current;};static_assert(offsetof(DiagOwner,Current)==0x78);
struct SceneManager {Word Unknown;void* Scene;};static_assert(offsetof(SceneManager,Scene)==8);
struct LockedRect {I32 Pitch;U8 Pad[4];U8* Data;};static_assert(offsetof(LockedRect,Data)==8);
struct TextureOwner {U8 Pad[0xd0];void* Texture;U8 Padd8[0x10];I32 Width,Height;U8 Padf0[0x380];LockedRect* Lock;U8 Pad478[0x3d];U8 Deferred;U8 Pad4b6[2];void* Buffer;};
static_assert(offsetof(TextureOwner,Texture)==0xd0);static_assert(offsetof(TextureOwner,Width)==0xe8);static_assert(offsetof(TextureOwner,Height)==0xec);static_assert(offsetof(TextureOwner,Lock)==0x470);static_assert(offsetof(TextureOwner,Deferred)==0x4b5);static_assert(offsetof(TextureOwner,Buffer)==0x4b8);
struct FontOwner {U8 Enabled;U8 Pad01[7];void* Font;U8 Pad10[8];void** Items;I32 Count;U32 Flags;};
static_assert(offsetof(FontOwner,Font)==8);static_assert(offsetof(FontOwner,Items)==0x18);static_assert(offsetof(FontOwner,Count)==0x20);static_assert(offsetof(FontOwner,Flags)==0x24);
}
namespace leaf {
U32 Evaluate_Ratio_WB(void* self,void* input,double* output,const std::uint64_t* numerator,const std::uint64_t* denominator){auto* src=static_cast<Bindings*>(input);Bindings first;Construct_Perception_Bindings_KZ(&first,src->Context,numerator);
 if(&first.Map!=&src->Map){std::memcpy(&first.Map,&src->Map,8);Assign_Binding_List_PH(&first.Map.Head,src->Map.Head->Next,src->Map.Head);auto count=Bucket_Count_For_Size_JL(&first.Map,first.Map.Size);Rehash_Integer_Table_KU(&first.Map,count);}
 first.Value48=src->Value48;first.Value50=src->Value50;U32 ok;
 if(!static_cast<U8>(Evaluate_Next_Token_OK(self,&first,output)))ok=0;
 else if(*output==0.0)ok=1;
 else {double divisor=0;Bindings second;Construct_Perception_Bindings_KZ(&second,src->Context,denominator);if(!static_cast<U8>(Evaluate_Next_Token_OK(self,&second,&divisor)))ok=0;else{if(*output>divisor)*output=1.0;else *output=*output/divisor;ok=1;}Destroy_Perception_Bindings_VT(&second);}
 Destroy_Perception_Bindings_VT(&first);return ok;}
REIMPL_REPLACE(0x1404de270,leaf::Evaluate_Ratio_WB);
U32 Load_Byte_Curve_WB(void* raw,void* readerRaw){auto* s=static_cast<Curve*>(raw);auto* r=static_cast<ChunkReaderClass*>(readerRaw);s->Values.Last=s->Values.First;Sample_Byte_Curve_KV(s,s->Samples,0x20);U8 ok=1;
 for(int chunk=0;chunk<2;++chunk){r->Open_Chunk();auto id=r->Cur_Chunk_Id();if(id==0 || id==1){while(r->Open_Micro_Chunk()){auto micro=r->Cur_Micro_Chunk_Id();if(id==0){if(micro==2)r->Read(&s->Flag18,1,nullptr);else if(micro==3)r->Read(&s->Flag20,1,nullptr);else if(micro==4)r->Read(&s->Value28,4,nullptr);}else if(micro==5){Word value;r->Read(&value,8,nullptr);if(s->Values.Last==s->Values.End)Insert_Qword_TE(s,s->Values.Last,&value);else{*s->Values.Last=value;++s->Values.Last;}Sort_Ascending_Values_VT(s->Values.First,s->Values.Last,s->Values.Last-s->Values.First,0);}r->Close_Micro_Chunk();}}ok&=static_cast<U8>(r->Close_Chunk());}
 Sample_Byte_Curve_KV(s,s->Samples,0x20);return ok;}
REIMPL_REPLACE(0x14016f740,leaf::Load_Byte_Curve_WB);
void Print_Diagnostic_Node_WB(void* raw,void* itemRaw){auto* s=static_cast<DiagOwner*>(raw);auto* item=static_cast<DiagItem*>(itemRaw);if(!item || !item->Enabled)return;
 auto node=[&](void* value){return reimpl::original<DiagNode*(*)(void*)>(0x140047820)(value);};
 if(s->Current){item->Parent=s->Current->Data;bool create=!node(item);if(!create){if(item->Parent && node(item)->Parent && node(item->Parent)){auto* current=node(item);auto* parent=node(item->Parent);if(parent!=current->Parent){node(item)->Data=nullptr;auto* old=node(item);auto* manager=static_cast<SceneManager*>(engine::application::Get_Debug_Window_Manager());Remove_Scene_Node_VT(manager->Scene,old);alD3dTextureEffectParam_Set_Texture_OP(item,nullptr);create=true;}}}
 if(create){auto* storage=game_stl::Game_New(0x68);auto* fresh=storage?static_cast<DiagNode*>(Construct_AI_Diags_Node_QQ(storage)):nullptr;alD3dTextureEffectParam_Set_Texture_OP(item,fresh);fresh->Data=item;Attach_Refcounted_Child_UB(s->Current,fresh);s->Current=fresh;}else s->Current=node(item);
 AIDiagnosticsClass_Refresh_Children_OI(item);s->Current=node(item)->Parent;}
 game_stl::String text;void* result=AIDiagnosticsClass_Get_Text_OS(item,&text);Print_Linked_Diagnostic_VA(s,result,item);game_stl::Tidy(&text);}
REIMPL_REPLACE(0x140475af0,leaf::Print_Diagnostic_Node_WB);
void Copy_Minimap_Pixels_WB(void* raw,const void* pixels,I32 width,I32 height){auto* s=static_cast<TextureOwner*>(raw);if(GetCurrentThreadId()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<U8>())return;
 if(!Ensure_Minimap_Textures_VU(s,s->Width,s->Height,0)){s->Deferred=1;if(s->Buffer)reimpl::call<void>(0x140769c94,s->Buffer,std::size_t(0));auto bytes=static_cast<Word>(static_cast<std::int64_t>(width)*height)*4;s->Buffer=reimpl::call<void*>(0x140769c9c,bytes);std::memmove(s->Buffer,pixels,bytes);return;}
 s->Deferred=0;if(s->Width!=width || s->Height!=height)return;s->Lock=nullptr;Lock_2D_Texture_NA(s->Texture,nullptr,reinterpret_cast<void**>(&s->Lock));if(!s->Lock)return;
 I32 rowBytes=static_cast<I32>(static_cast<U32>(s->Width)*4);if(s->Lock->Pitch==rowBytes){I32 bytes=static_cast<I32>(static_cast<U32>(s->Width)*static_cast<U32>(s->Height)*4);std::memmove(s->Lock->Data,pixels,static_cast<std::size_t>(static_cast<std::int64_t>(bytes)));}
 else {auto* dest=s->Lock->Data;auto* source=static_cast<const U8*>(pixels);for(I32 row=0;row<=s->Height;++row){std::memmove(dest,source,static_cast<std::size_t>(static_cast<std::int64_t>(rowBytes)));source+=rowBytes;dest+=s->Lock->Pitch;}}
 Unlock_2D_Texture_MG(s->Texture);s->Lock=nullptr;}
REIMPL_REPLACE(0x140268ca0,leaf::Copy_Minimap_Pixels_WB);
void Enable_Font_Items_WB(void* raw,U8 enabled){auto* s=static_cast<FontOwner*>(raw);if(!enabled){if(s->Enabled){I32 count=s->Count;while(count!=0){void* item=s->Items[0];if(item){ // signature from call site 0x140051c97: rcx + edx=1, destructor slot 0.
 Slot_WB<void*(*)(void*,U32)>(item,0)(item,1);count=s->Count;}
 if(count>0){I32 remaining=count-1;if(remaining){if(s->Flags&0x80000000u)std::memmove(s->Items,s->Items+1,static_cast<std::size_t>(remaining)*8);else for(I32 i=0;i<remaining;++i)s->Items[i]=s->Items[i+1];}--s->Count;count=s->Count;}}}s->Enabled=0;return;}
 if(!s->Font){game_stl::String text;game_stl::Construct_Empty(&text);const char* name="Fixedsys";Assign_String_TA(&text,name,std::strlen(name));s->Font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&text,9,0,0,0,::engine::constants::Scalar_One);game_stl::Tidy(&text);}s->Enabled=1;}
REIMPL_REPLACE(0x140051ba0,leaf::Enable_Font_Items_WB);
bool Average_Matching_Evaluations_WB(void* raw,void* input,double* output,U32 selector){auto* s=static_cast<Evaluator*>(raw);auto* holder=static_cast<ContextHolder*>(input);auto* list=Items_WB(static_cast<Context*>(holder->Context)->Source);
 Reset_Selector_WB(0x140b39f10,0x1407f72c0,engine::ai::Perception_Token_Field<U32,0x140a43dc4>());Reset_Selector_WB(0x140b39f30,0x1407f7250,&selector);*output=0;I32 matched=0;
 for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(list->Last-list->First);++i){Bindings first;Setup_Bindings_WB(&first,holder->Context,0x140b39f10);double id;if(!Eval_Item_WB(list->First[i],&first,&id)){Destroy_Perception_Bindings_VT(&first);return false;}
 if(s->Type->Id==_mm_cvttsd_si32(_mm_set_sd(id))){Bindings second;Setup_Bindings_WB(&second,holder->Context,0x140b39f30);double value[2];if(!Eval_Item_WB(list->First[i],&second,value)){Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);return false;}++matched;*output=value[0]+*output;Destroy_Perception_Bindings_VT(&second);}Destroy_Perception_Bindings_VT(&first);}
 if(*output!=0.0)*output=*output/static_cast<double>(matched);return true;}
REIMPL_REPLACE(0x140666df0,leaf::Average_Matching_Evaluations_WB);
bool Sum_Matching_Evaluations_WB(void* raw,void* input,double* output){auto* s=static_cast<Evaluator*>(raw);auto* holder=static_cast<ContextHolder*>(input);auto* list=Items_WB(static_cast<Context*>(holder->Context)->Source);*output=0;
 Reset_Selector_WB(0x140b39dd0,0x1407f73a0,engine::ai::Perception_Token_Field<U32,0x140a43dc4>());Reset_Selector_WB(0x140b39df0,0x1407f7870,engine::ai::Perception_Token_Field<U32,0x140a43d10>());
 for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(list->Last-list->First);++i){double id=0;Bindings first;Setup_Bindings_WB(&first,holder->Context,0x140b39dd0);if(!Eval_Item_WB(list->First[i],&first,&id)){Destroy_Perception_Bindings_VT(&first);return false;}
 if(s->Type->Id==_mm_cvttsd_si32(_mm_set_sd(id))){double value=0;Bindings second;Setup_Bindings_WB(&second,holder->Context,0x140b39df0);if(!Eval_Item_WB(list->First[i],&second,&value)){Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);return false;}*output=value+*output;Destroy_Perception_Bindings_VT(&second);}Destroy_Perception_Bindings_VT(&first);}return true;}
REIMPL_REPLACE(0x140667fb0,leaf::Sum_Matching_Evaluations_WB);
bool Count_Matching_Evaluations_WB(void* raw,void* input,double* output){auto* s=static_cast<Evaluator*>(raw);auto* holder=static_cast<ContextHolder*>(input);auto* list=Items_WB(s->Source);Reset_Selector_WB(0x140b3a050,0x1407f75d0,engine::ai::Perception_Token_Field<U32,0x140a43dc4>());*output=0;
 for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(list->Last-list->First);++i){Bindings b;Setup_Bindings_WB(&b,holder->Context,0x140b3a050);double value;if(!Eval_Item_WB(list->First[i],&b,&value)){Destroy_Perception_Bindings_VT(&b);return false;}if(s->Type->Id==_mm_cvttsd_si32(_mm_set_sd(value+0.5)))*output=*output+1.0;Destroy_Perception_Bindings_VT(&b);}return true;}
REIMPL_REPLACE(0x14066af70,leaf::Count_Matching_Evaluations_WB);
bool Maximum_Matching_Evaluations_WB(void* raw,void* input,double* output,U32 selector){auto* s=static_cast<Evaluator*>(raw);auto* holder=static_cast<ContextHolder*>(input);void* source=static_cast<Context*>(holder->Context)->Source;if(!source)return false;auto* list=Items_WB(source);
 Reset_Selector_WB(0x140b39d90,0x1407f7bf0,engine::ai::Perception_Token_Field<U32,0x140a43c58>());Append_WB((&engine::ai::Perception_Selector(0x140b39d90)),&selector);
 Reset_Selector_WB(0x140b39db0,0x1407f7560,engine::ai::Perception_Token_Field<U32,0x140a43c58>());Append_WB((&engine::ai::Perception_Selector(0x140b39db0)),engine::ai::Perception_Token_Field<U32,0x140a43dc4>());*output=0;
 for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(list->Last-list->First);++i){EvalFrame frame;frame.Map.Flags[0]=0;frame.Map.Load=0;frame.Map.Head=nullptr;frame.Map.Size=0;auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));head->Next=head;head->Prev=head;frame.Map.Head=head;frame.Map.Buckets={nullptr,nullptr,nullptr};frame.Map.Mask=7;frame.Map.Count=8;frame.Map.Load=1.0f;frame.Map.Buckets.First=static_cast<Word*>(game_stl::Game_New(0x80));frame.Map.Buckets.Last=frame.Map.Buckets.End=frame.Map.Buckets.First+16;for(auto* p=frame.Map.Buckets.First;p!=frame.Map.Buckets.Last;++p)*p=reinterpret_cast<Word>(head);
 frame.Extra=nullptr;frame.Item=list->First[i];frame.Source=source;void* evaluator=Slot_WB<void*(*)(void*)>(list->First[i],5)(list->First[i]);Lookup_Key_Ptr_Flag_Entry(&frame,*engine::ai::Perception_Token_Field<I32,0x140a43c58>(),evaluator);frame.Extra=static_cast<Context*>(holder->Context)->Extra;
 Bindings first;Setup_Bindings_WB(&first,&frame,0x140b39db0);double id[2];bool ok=static_cast<U8>(Evaluate_Next_Token_OK(source,&first,id))!=0;
 if(ok && s->Type->Id==_mm_cvttsd_si32(_mm_set_sd(id[0]))){Bindings second;Setup_Bindings_WB(&second,&frame,0x140b39d90);double value[2]={0};ok=static_cast<U8>(Evaluate_Next_Token_OK(source,&second,value))!=0;if(ok)*output=*output>value[0]?*output:value[0];Destroy_Perception_Bindings_VT(&second);}
 Destroy_Perception_Bindings_VT(&first);foundation::Destroy_Trivial_Hash_Map32(&frame);if(!ok)return false;}
 return true;}
REIMPL_REPLACE(0x14066aa80,leaf::Maximum_Matching_Evaluations_WB);
} // namespace leaf

namespace {
struct NamedComponent {const char* Name;void* Component;};static_assert(offsetof(NamedComponent,Component)==8);
struct TaskForceOwner {U8 Pad[0x28];U8 Listener[0xf8];LuaValue* Wrapper;};static_assert(offsetof(TaskForceOwner,Listener)==0x28);static_assert(offsetof(TaskForceOwner,Wrapper)==0x120);
struct ForceObject {U8 Pad[0x38];U8 Signals[0x278];void* Parent;};static_assert(offsetof(ForceObject,Signals)==0x38);static_assert(offsetof(ForceObject,Parent)==0x2b0);
struct ForceParent {U8 Pad[0x38];U8 Signals[0x2fe];U8 Valid;};static_assert(offsetof(ForceParent,Signals)==0x38);static_assert(offsetof(ForceParent,Valid)==0x336);
struct RangeType {U8 Pad[0x23e8];float Radius;};static_assert(offsetof(RangeType,Radius)==0x23e8);
struct RangeObject {U8 Pad[0x58];U32 Owner;U8 Pad5c[0x1c];float Position[3];U8 Pad84[0x214];RangeType* Type;};static_assert(offsetof(RangeObject,Owner)==0x58);static_assert(offsetof(RangeObject,Position)==0x78);static_assert(offsetof(RangeObject,Type)==0x298);
struct RangeRecord {U8 Pad[0x20];float Radius;};static_assert(offsetof(RangeRecord,Radius)==0x20);
struct BindingNode {BindingNode* Left;BindingNode* Parent;BindingNode* Right;U8 Color,Nil;U8 Pad1a[6];U32 Key;U8 Pad24[4];Bindings Value;};
static_assert(offsetof(BindingNode,Left)==0);static_assert(offsetof(BindingNode,Parent)==8);static_assert(offsetof(BindingNode,Right)==0x10);static_assert(offsetof(BindingNode,Nil)==0x19);static_assert(offsetof(BindingNode,Key)==0x20);static_assert(offsetof(BindingNode,Value)==0x28);static_assert(sizeof(BindingNode)==0xa0);
// Tree payload has the base 0x58-byte bindings, not the selector tail.
struct BaseBindings {void* Vtable;BindingMap Map;Word Context;U32 State;U8 Pad54[4];};static_assert(sizeof(BaseBindings)==0x58);
struct TreeBindingsNode {TreeBindingsNode* Left;TreeBindingsNode* Parent;TreeBindingsNode* Right;U8 Color,Nil;U8 Pad1a[6];U32 Key;U8 Pad24[4];BaseBindings Value;};
static_assert(offsetof(TreeBindingsNode,Parent)==8);static_assert(offsetof(TreeBindingsNode,Right)==0x10);static_assert(offsetof(TreeBindingsNode,Color)==0x18);static_assert(offsetof(TreeBindingsNode,Nil)==0x19);static_assert(offsetof(TreeBindingsNode,Key)==0x20);static_assert(offsetof(TreeBindingsNode,Value)==0x28);static_assert(sizeof(TreeBindingsNode)==0x80);
struct BindingTreeOwner {U8 Pad[0xa0];TreeBindingsNode* Head;Word Size;};static_assert(offsetof(BindingTreeOwner,Head)==0xa0);static_assert(offsetof(BindingTreeOwner,Size)==0xa8);
struct TreeLocation {TreeBindingsNode* Parent;U32 Left;U8 Pad[4];};static_assert(offsetof(TreeLocation,Left)==8);
struct BindingEntry {BindingEntry* Next;BindingEntry* Prev;Word Key;void* Value;};static_assert(offsetof(BindingEntry,Value)==0x18);
struct ModifierObjectType {U8 Pad[0x120];game_stl::String Name;};static_assert(offsetof(ModifierObjectType,Name)==0x120);
struct ModifierBehavior {U8 Pad[0x2c8];U8 Blocked;};static_assert(offsetof(ModifierBehavior,Blocked)==0x2c8);
struct ModifierObject {U8 Pad[0xb8];ModifierBehavior* Behavior;U8 Padc0[0x1d8];ModifierObjectType* Type;};static_assert(offsetof(ModifierObject,Behavior)==0xb8);static_assert(offsetof(ModifierObject,Type)==0x298);
struct ModifierTarget {U8 Pad[0xb8];void* Lists;U8 Padc0[0x10];void* Storage;};static_assert(offsetof(ModifierTarget,Lists)==0xb8);static_assert(offsetof(ModifierTarget,Storage)==0xd0);
struct ModifierEffect {U8 Pad[0x3c];I32 Kind;U8 Pad40[0x138];float Value;I32 Key;U8 Pad180[0xc];U32 Flags;};static_assert(offsetof(ModifierEffect,Kind)==0x3c);static_assert(offsetof(ModifierEffect,Value)==0x178);static_assert(offsetof(ModifierEffect,Key)==0x17c);static_assert(offsetof(ModifierEffect,Flags)==0x18c);
struct PointerListNode {PointerListNode* Next;PointerListNode* Prev;void* Value;};static_assert(offsetof(PointerListNode,Value)==0x10);
struct PointerList {PointerListNode* Head;Word Size;};static_assert(offsetof(PointerList,Size)==8);
struct ObjectKey {U8 Storage[0x20];};static_assert(sizeof(ObjectKey)==0x20);
struct TimedNode {TimedNode* Next;TimedNode* Prev;U32 Flags;I32 Expiry;U32 Hash;U8 Pad1c[4];ObjectKey Key;};static_assert(offsetof(TimedNode,Flags)==0x10);static_assert(offsetof(TimedNode,Expiry)==0x14);static_assert(offsetof(TimedNode,Hash)==0x18);static_assert(offsetof(TimedNode,Key)==0x20);static_assert(sizeof(TimedNode)==0x40);
struct TimedList {TimedNode* Head;Word Size;};static_assert(offsetof(TimedList,Size)==8);
struct ModifierLists {U8 Pad[0x1b8];TimedList** Lists;};static_assert(offsetof(ModifierLists,Lists)==0x1b8);
struct IndexedOwner {U8 Pad[0x48];I32 Index;};static_assert(offsetof(IndexedOwner,Index)==0x48);
struct StoryMode {U8 Pad[0xa0];U8 Story[1];};static_assert(offsetof(StoryMode,Story)==0xa0);
}
namespace {

static_assert(offsetof(BindingMap,Flags)==0);static_assert(offsetof(BindingMap,Load)==4);static_assert(offsetof(BindingMap,Mask)==0x30);static_assert(offsetof(BindingMap,Count)==0x38);
static_assert(offsetof(BaseBindings,Vtable)==0);static_assert(offsetof(BaseBindings,Map)==8);static_assert(offsetof(BaseBindings,Context)==0x48);static_assert(offsetof(BaseBindings,State)==0x50);
static_assert(offsetof(TreeBindingsNode,Left)==0);static_assert(offsetof(TreeLocation,Parent)==0);static_assert(offsetof(BindingEntry,Next)==0);
static_assert(offsetof(PointerListNode,Next)==0);static_assert(offsetof(PointerListNode,Prev)==8);static_assert(offsetof(PointerList,Head)==0);static_assert(offsetof(TimedList,Head)==0);
static_assert(offsetof(TimedNode,Next)==0);static_assert(offsetof(TimedNode,Prev)==8);static_assert(offsetof(LockedRect,Pitch)==0);static_assert(offsetof(FontOwner,Enabled)==0);
}
namespace leaf {
Word Flash_GUI_Component_WB(void*,void* script,void* argsRaw){auto* args=static_cast<LuaArgs*>(argsRaw);auto count=args->Last-args->First;if(count!=4){Script_Error_VR(script,reimpl::at<char>(0x1408bc6b0),count);return 0;}
 auto* name=args->First[0];if(!Has_Type_WB(name,0x140a157d0)){Script_Error_VR(script,reimpl::at<char>(0x1408bc700));return 0;}Retain_WB(name);
 auto* component=reimpl::original<NamedComponent*(*)(const char*)>(0x140347b70)(name->Text.c_str());if(!component || !component->Component){Script_Error_VR(script,reimpl::at<char>(0x1408bc748));Release_WB(name);return 0;}
 auto* flag=args->First[1];if(!Has_Type_WB(flag,0x140a157b0)){Script_Error_VR(script,reimpl::at<char>(0x1408bc780));Release_WB(name);return 0;}Retain_WB(flag);U8 state=static_cast<U8>(flag->Boolean);
 auto* rate=args->First[2];if(!Has_Type_WB(rate,0x140a157c0)){Script_Error_VR(script,reimpl::at<char>(0x1408bc7d0));Release_WB(flag);Release_WB(name);return 0;}Retain_WB(rate);float value=static_cast<float>(rate->Number);
 auto* repeat=args->First[3];if(!Has_Type_WB(repeat,0x140a157c0)){Script_Error_VR(script,reimpl::at<char>(0x1408bc820));Release_WB(rate);Release_WB(flag);Release_WB(name);return 0;}Retain_WB(repeat);
 // signature from 0x1406a7d3b: rcx,dl=1,r8d=state,xmm3=rate, stack dword repeat; slot 36.
 Slot_WB<void(*)(void*,U8,U32,float,U32)>(component->Component,36)(component->Component,1,state,value,repeat->Number!=0.0?1u:0u);
 Release_WB(repeat);Release_WB(rate);Release_WB(flag);Release_WB(name);return 0;}
REIMPL_REPLACE(0x1406a7ad0,leaf::Flash_GUI_Component_WB);
Word Add_Galactic_Force_WB(void* raw,void* script,void* argsRaw){TaskForceClass_Add_Force(static_cast<luascript::LuaUserVar*>(raw),static_cast<luascript::LuaScriptClass*>(script),static_cast<luascript::LuaTable*>(argsRaw));auto* s=static_cast<TaskForceOwner*>(raw);auto* args=static_cast<LuaArgs*>(argsRaw);auto* value=args->First[0];LuaValue* wrapper=nullptr;
 if(value){Retain_WB(value);if(Has_Type_WB(value,0x140a43b18)){Retain_WB(value);wrapper=value;}Release_WB(value);}
 if(wrapper && static_cast<Wrapper*>(static_cast<void*>(wrapper))->Object){auto* object=static_cast<ForceObject*>(static_cast<Wrapper*>(static_cast<void*>(wrapper))->Object);auto* manager=statics::Signal_Generator();Attach_Signal_If_Present_QP(manager,object?object->Signals:nullptr,s?s->Listener:nullptr,0x1b);
 if(!s->Wrapper){object=static_cast<ForceObject*>(static_cast<Wrapper*>(static_cast<void*>(wrapper))->Object);auto* parent=static_cast<ForceParent*>(object->Parent);if(parent && parent->Valid!=0xff){auto* fresh=static_cast<LuaValue*>(Wrap_Game_Object_RP(parent,script,1));if(s->Wrapper!=fresh){if(s->Wrapper)Release_WB(s->Wrapper);s->Wrapper=fresh;if(fresh)Retain_WB(fresh);}manager=statics::Signal_Generator();Attach_Signal_If_Present_QP(manager,parent->Signals,s->Listener,0x10);manager=statics::Signal_Generator();Attach_Signal_If_Present_QP(manager,parent->Signals,s->Listener,0x1b);}}
 }else Script_Error_VR(script,reimpl::at<char>(0x1408c0380));if(wrapper)Release_WB(wrapper);return 0;}
REIMPL_REPLACE(0x1406cd1a0,leaf::Add_Galactic_Force_WB);
bool Find_Range_Escape_Angle_WB(void*,void* targetRaw,float* output){auto* target=static_cast<RangeObject*>(targetRaw);auto* radius_objects=static_cast<DynamicVectorClass<void*>*>(gameobject::Radius_Objects());I32 count=radius_objects->ActiveCount;
 for(I32 i=0;i<count;++i){auto* object=static_cast<RangeObject*>(radius_objects->Vector[i]);if(!object)continue;
 if(!Relate_Flag_Owner_Pair_Entry(object,target->Owner,0) && (Is_Unit_Ability_Enabled_VU(object,0x20,1) || object->Type->Radius>0 || gameobject::Has_Special_Ability_Count_Positive(reinterpret_cast<GameObjectClass*>(object)))){
 float radius=object->Type->Radius;auto* record=static_cast<RangeRecord*>(Scan_Records_From_Index_Entry(object,0x20));if(record)radius=record->Radius;
 if(gameobject::Has_Special_Ability_Count_Positive(reinterpret_cast<GameObjectClass*>(object))){record=static_cast<RangeRecord*>(Scan_Records_From_Index_Entry(object,0x3f));if(record)radius=record->Radius;}
 float position[3];auto* p=gameobject::Get_Position_With_Type_Offset(reinterpret_cast<GameObjectClass*>(object),position);float x=target->Position[0]-p[0],y=target->Position[1]-p[1],z=target->Position[2]-p[2];
 if(radius*radius>(x*x+y*y)+z*z){p=gameobject::Get_Position_With_Type_Offset(reinterpret_cast<GameObjectClass*>(object),position);float direction[3]={target->Position[0]-p[0],target->Position[1]-p[1],target->Position[2]-p[2]};if(direction[0]==0 && direction[1]==0 && direction[2]==0){direction[0]=1;direction[1]=direction[2]=0;}float origin[3]={0,0,0};float angle[3];auto* result=static_cast<float*>(Direction_To_Euler_BV(angle,origin,direction));output[0]=result[0];output[1]=result[1];output[2]=result[2];return true;}}
 count=radius_objects->ActiveCount;}return false;}
REIMPL_REPLACE(0x1404c6e30,leaf::Find_Range_Escape_Angle_WB);
U32 Load_Binding_Tree_WB(void* raw,void* readerRaw){
 engine::ai::Literal_Index::Write mutation(raw);
 auto* s=static_cast<BindingTreeOwner*>(raw);auto* r=static_cast<ChunkReaderClass*>(readerRaw);U32 key=0;U8 ok=1;
 while(r->Open_Chunk()){auto id=r->Cur_Chunk_Id();if(id==0x10002){BaseBindings base;engine::ai::Install_Parameter_Bindings_Table(&base);base.Map.Flags[0]=0;base.Map.Size=0;base.Map.Head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));base.Map.Buckets.End=nullptr;base.Map.Mask=7;base.Map.Head->Next=base.Map.Head;base.Map.Head->Prev=base.Map.Head;base.Map.Buckets.First=nullptr;base.Map.Buckets.Last=nullptr;base.Map.Count=8;base.Map.Load=1;
 Assign_Qword_Storage_KO(&base.Map.Buckets,16,reinterpret_cast<Word>(base.Map.Head));base.State=0;base.Context=0;
 struct Record {BaseBindings Value;U32 Key;U8 Pad5c[4];};static_assert(offsetof(Record,Key)==0x58);Record copy;copy.Key=key;Copy_Parameter_Bindings_QB(&copy.Value,&base);
 auto* head=s->Head;auto* node=static_cast<TreeBindingsNode*>(game_stl::Game_New(0x80));node->Key=copy.Key;Copy_Parameter_Bindings_QB(&node->Value,&copy.Value);node->Left=head;node->Parent=head;node->Right=head;node->Color=0;node->Nil=0;
 TreeLocation location{head->Parent,0,{0}};auto* child=location.Parent;while(!child->Nil){location.Parent=child;if(child->Key>node->Key){location.Left=1;child=child->Left;}else{location.Left=0;child=child->Right;}}
 if(s->Size==0x1ffffffffffffffULL){leaf::Throw_Vector_Too_Long_RZ();__assume(0);}auto* inserted=static_cast<TreeBindingsNode*>(Insert_Tree_Node_QI(&s->Head,&location,node));Destroy_Perception_Bindings_VT(&copy.Value);
 engine::ai::Install_Parameter_Bindings_Table(&base);auto* sentinel=reinterpret_cast<BindingEntry*>(base.Map.Head);for(auto* e=sentinel->Next;e!=sentinel;e=e->Next){ // signature from 0x14064dfa7: rcx=value, slot 5, eax result; rdx is vtable scratch.
 if(Slot_WB<I32(*)(void*)>(e->Value,5)(e->Value)==2)Queue_Sole_Reference_UQ(&e->Value,0,0,0);}
 engine::ai::Destroy_Parameter_Bindings_Map(&base.Map);Load_Weighted_Values_VW(&inserted->Value,r);
 }else if(id==0x10003)r->Read(&key,4,nullptr);else ok=0;r->Close_Chunk();}return ok;}
REIMPL_REPLACE(0x14064ddc0,leaf::Load_Binding_Tree_WB);
U32 Apply_Type_Modifiers_WB(void* raw,void* objectRaw,void* targetRaw){auto* effect=static_cast<ModifierEffect*>(raw);auto* object=static_cast<ModifierObject*>(objectRaw);auto* target=static_cast<ModifierTarget*>(targetRaw);if(!object || !target || (object->Behavior && object->Behavior->Blocked==1) || !target->Storage)return 0;
 PointerList list;list.Size=0;list.Head=static_cast<PointerListNode*>(game_stl::Game_New(0x18));list.Head->Next=list.Head;list.Head->Prev=list.Head;U8 applied=0;
 if(Gather_Allowed_Types_VR(effect,&list,object)){for(auto* node=list.Head->Next;node!=list.Head;node=node->Next){void* type=node->Value;if(!type || static_cast<I32>(Get_Type_Cost_VS(type,nullptr))<=0)continue;
 void* modifier=engine::production::Object_Cost_Modifier_Entry(target->Storage,reinterpret_cast<std::uint64_t>(type));if(!modifier)continue;
 game_stl::String name;auto* copied=Copy_Stored_Name_CA(object->Type,reinterpret_cast<std::string*>(&name));ObjectKey key;void* result=Init_Object_Key_From_Name(effect,&key,object,0);
 applied|=static_cast<U8>(Insert_Timed_Modifier_TY(modifier,&effect->Value,&effect->Key,result,copied->c_str(),-1.0f));Clear_Object_Key_Record(&key);game_stl::Tidy(&name);}
 Apply_Named_Object_Effect(effect,object,target,0,1);if(applied==1)Apply_Effect_To_Two_Objects_CG(effect,object,target);}
 list.Head->Prev->Next=nullptr;auto* n=list.Head->Next;while(n){auto* next=n->Next;game_stl::Game_Delete(n,0x18);n=next;}game_stl::Game_Delete(list.Head,0x18);return applied;}
REIMPL_REPLACE(0x14070a3e0,leaf::Apply_Type_Modifiers_WB);
bool Queue_Timed_Effect_WB(void* raw,void* objectRaw,void* playerRaw,void* targetRaw){auto* effect=static_cast<ModifierEffect*>(raw);auto* object=static_cast<ModifierObject*>(objectRaw);auto* player=static_cast<IndexedOwner*>(playerRaw);auto* target=static_cast<ModifierTarget*>(targetRaw);if(!object || !player || !target || !target->Lists)return false;
 game_stl::String name;const auto& source=object->Type->Name;Word cap=0xf;if(source.Size<16){std::memcpy(name.Buffer,source.c_str(),16);}else{cap=source.Size|Word(15);if(cap>0x7fffffffffffffffULL)cap=0x7fffffffffffffffULL;name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));std::memmove(name.Pointer,source.c_str(),source.Size+1);}name.Size=source.Size;name.Capacity=cap;const char* text=name.c_str();
 auto** lists=static_cast<ModifierLists*>(target->Lists)->Lists;float duration=effect->Value;ObjectKey first;void* key=Init_Object_Key_From_Name(effect,&first,object,0);auto* list=lists[player->Index];I32 expiry=0;
 if(duration>0){I32 now=Get_Registry_Value10();float rate=Get_Global_Count_As_Float_RV();auto frames=_mm_cvttss_si64(_mm_set_ss(rate*duration+0.5f));expiry=static_cast<I32>(static_cast<U32>(frames)+static_cast<U32>(now));}else if(duration==-1.0f)expiry=-1;
 U32 flags=effect->Flags;ObjectKey second;Copy_Object_Key_Record_Entry(&second,key);U32 hash=text?crc32_bytes_Entry(text,static_cast<U32>(std::strlen(text)),0):0;
 auto* head=list->Head;if(list->Size==0x3ffffffffffffffULL){reimpl::call<void>(0x1407408dc,"list too long");__assume(0);}auto* node=static_cast<TimedNode*>(game_stl::Game_New(0x40));node->Flags=flags;node->Expiry=expiry;node->Hash=hash;Copy_Object_Key_Record_Entry(&node->Key,&second);++list->Size;auto* prev=head->Prev;node->Prev=prev;node->Next=head;head->Prev=node;prev->Next=node;
 Clear_Object_Key_Record(&second);Clear_Object_Key_Record(&first);game_stl::Tidy(&name);
 for(I32 i=0;i<static_cast<I32>((*::players::Primary_Field<Word, 0x8>()-*::players::Primary_Field<Word>())>>3);++i){void* owner=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),i);if(owner)Notify_Owner_Visibility_VR(target,owner);}
 if(effect->Kind==6){auto* mode=*engine::modes::Manager_Field<StoryMode*,0x38>();Story_Hero_Landed_BT(mode->Story,target,object);}Apply_Named_Object_Effect(effect,object,target,0,1);Apply_Effect_To_Two_Objects_CG(effect,object,target);return true;}
REIMPL_REPLACE(0x14070f510,leaf::Queue_Timed_Effect_WB);
} // namespace leaf

#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
namespace {
// Graphics record returned by 0x14025e500; 32-byte prefix of the 0x50 stack record.
// GameObject fields read by 0x14038d730; interface signatures follow its calls.
struct AttackType {U8 Pad[0x74]; U8 Special; U8 Pad75[0x2f]; U8 Persistent; U8 Pada5[0x1637]; I32 Blocked,RequiresInterface;};
struct AttackWeapon {U8 Pad[0x1f0];void* Queue;U8 Pad1f8[0xb0];I32 State;};
struct AttackFiring {U8 Pad[0x140];U8 Flag;U8 Pad141[7];void* Target;I32 Mode;};
struct AttackSpecial {U8 Pad[8];U8 Query[0x29c];U8 Enabled;U8 Pad2a5[0x17];I32 Cooldown;};
struct AttackCooldown {U8 Pad[0x20];I32 Cooldown;};
struct HardpointType {U8 Pad[0x20];I32 Id;U8 Pad24[0x24];U32 Category;U8 Pad4c[0x38a];U8 Excluded;};
struct Hardpoint {U8 Pad[0x18];I32 Index;U8 Pad1c[4];HardpointType* Type;};
struct Hardpoints {Word Unknown;Hardpoint** Data;I32 Count;};
struct AttackObject {U8 Pad[0x58];I32 Owner;U8 Pad5c[0x4c];AttackWeapon* Weapon;U8 Padb0[0x40];AttackFiring* Firing;U8 Padf8[8];AttackSpecial* Special;U8 Pad108[0x118];AttackCooldown* Cooldown;U8 Pad228[0x70];AttackType* Type;U8 Pad2a0[0x10];AttackObject* Parent;U8 Pad2b8[0x18];Hardpoints* HardpointsList;U8 Pad2d8[0x63];U8 AttackMarker;U8 Pad33c[0xc];U8 GroupMarker;U8 Pad349[0x57];U8 Flags;U8 Pad3a1[6];U8 Disabled;};
static_assert(offsetof(AttackType,Special)==0x74);
static_assert(offsetof(AttackType,Persistent)==0xa4);
static_assert(offsetof(AttackType,Blocked)==0x16dc);
static_assert(offsetof(AttackType,RequiresInterface)==0x16e0);
static_assert(offsetof(AttackWeapon,Queue)==0x1f0);
static_assert(offsetof(AttackWeapon,State)==0x2a8);
static_assert(offsetof(AttackFiring,Flag)==0x140);
static_assert(offsetof(AttackFiring,Target)==0x148);
static_assert(offsetof(AttackFiring,Mode)==0x150);
static_assert(offsetof(AttackSpecial,Query)==0x8);
static_assert(offsetof(AttackSpecial,Enabled)==0x2a4);
static_assert(offsetof(AttackSpecial,Cooldown)==0x2bc);
static_assert(offsetof(AttackCooldown,Cooldown)==0x20);
static_assert(offsetof(HardpointType,Id)==0x20);
static_assert(offsetof(HardpointType,Category)==0x48);
static_assert(offsetof(HardpointType,Excluded)==0x3d6);
static_assert(offsetof(Hardpoint,Index)==0x18);
static_assert(offsetof(Hardpoint,Type)==0x20);
static_assert(offsetof(Hardpoints,Data)==0x8);
static_assert(offsetof(Hardpoints,Count)==0x10);
static_assert(offsetof(AttackObject,Owner)==0x58);
static_assert(offsetof(AttackObject,Weapon)==0xa8);
static_assert(offsetof(AttackObject,Firing)==0xf0);
static_assert(offsetof(AttackObject,Special)==0x100);
static_assert(offsetof(AttackObject,Cooldown)==0x220);
static_assert(offsetof(AttackObject,Type)==0x298);
static_assert(offsetof(AttackObject,Parent)==0x2b0);
static_assert(offsetof(AttackObject,HardpointsList)==0x2d0);
static_assert(offsetof(AttackObject,AttackMarker)==0x33b);
static_assert(offsetof(AttackObject,GroupMarker)==0x348);
static_assert(offsetof(AttackObject,Flags)==0x3a0);
static_assert(offsetof(AttackObject,Disabled)==0x3a7);
I32 Attack_Mode_WB() {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call sites 0x14038da3f/da6f/dd5d: rcx=mode; eax read.
 return mode?Slot_WB<I32(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<I32,0x1c>();
}
void Update_Hardpoints_WB(AttackObject* self,void* target,Hardpoint* selected,bool filtered) {
 if(!self->HardpointsList)return;auto count=self->HardpointsList->Count;
 for(I32 i=0;i<count;++i){auto* hp=self->HardpointsList->Data[i];if(hp && hp->Type->Category-5u<6u && (!filtered || !hp->Type->Excluded))leaf::Set_Target_State_KR(hp,target,selected);}
}
}
namespace leaf {
// Read-only float 0x1407ffaf8 is 1.0f; RIP 0x14025d9d5.
void Apply_Graphics_Detail_WB(){engine::graphics::Graphics_Detail current;
 Get_Current_Graphics_Detail_VR(&current);
 const auto detail=engine::graphics::Apply_Startup_Detail_Profile(player_profile::Global(),current);
 if(engine::graphics::Shader_Quality()!=detail.Shader)Clamp_Global_Word_Limit_SC(detail.Shader);
 if(engine::graphics::Water_Quality()!=detail.Water)::Apply_Mode_Gated_By_Predicate(detail.Water);
 const I32 texture=engine::graphics::Apply_Graphics_Render_Options(detail);
 U32 width,height;Get_Render_Dimensions_LL(&width,&height,nullptr);
 auto log=engine::logging::Write_File;
 auto* profile=engine::graphics::Selected_Hardware_Profile();
 log("_GraphicsInit.txt","Applying detail settings: %s.\r\n",profile->Name.c_str());
 log("_GraphicsInit.txt","  Texture reduction: %d\r\n",texture);
 log("_GraphicsInit.txt","  Shader detail level: %d\r\n",detail.Shader);
 log("_GraphicsInit.txt","  Water detail level: %d\r\n",detail.Water);
 log("_GraphicsInit.txt","  Shadow Volumes: %d\r\n",U32(detail.Shadow_Volumes));
 log("_GraphicsInit.txt","  Soft Shadows: %d\r\n",U32(detail.Soft_Shadows));
 log("_GraphicsInit.txt","  Heat Distortions: %d\r\n",U32(detail.Heat));
 log("_GraphicsInit.txt","  Bloom: %d\r\n",U32(detail.Bloom));
 log("_GraphicsInit.txt","  Particle Detail: %f\r\n",double(detail.Particles));
 log("_GraphicsInit.txt","  Mesh Detail: %f\r\n",double(detail.Mesh));
 // 0x14025db4c writes R8D, despite the floating-point format conversion.
 log("_GraphicsInit.txt","  Shadow Detail: %f\r\n",U32(detail.Shadow_Detail));
 log("_GraphicsInit.txt"," \r\n");
}
REIMPL_REPLACE(0x14025d8e0,leaf::Apply_Graphics_Detail_WB);
bool Dispatch_Attack_WB(void* raw,void* targetRaw,I32 id,U8 flag,I32 mode,U32 extra,U8 bypass){
 auto* self=static_cast<AttackObject*>(raw);auto* target=static_cast<AttackObject*>(targetRaw);Hardpoint* selected=nullptr;
 if(target && id && target->HardpointsList){auto* list=target->HardpointsList;auto count=list->Count;for(I32 i=0;i<count;++i){auto* hp=list->Data[i];if(hp && hp->Type && hp->Type->Id==id){selected=hp;break;}}}
 void* owner=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),self->Owner);
 if(target){if(!leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(owner),target->Owner) && !bypass)return false;
  I32 cooldown=0;bool check=false;if(target->Cooldown){cooldown=target->Cooldown->Cooldown;check=true;}else if(target->Special && target->Special->Enabled){cooldown=target->Special->Cooldown;check=true;}
  if(check){I32 delta=_mm_cvtt_ss2si(_mm_set_ss(float(*engine::simulation::Synchronizer_Field<I32,0x20>()) * *engine::config::Game_Constants_Field<float,0x12094>()));I32 limit=static_cast<I32>(U32(delta)+U32(cooldown));if(limit<*engine::simulation::Synchronizer_Field<I32,0x0>() && !self->Type->Persistent && target->Owner!=self->Owner)return false;}}
 bool typeCheck=Is_Below_Global_Threshold_RX(self->Type);
 if(target && ((typeCheck && target->Weapon && target->Weapon->State==1) || target->Disabled==1 || (target->Flags&0x42)))return false;
 U8 allowed=0;if(mode==0 && self->Special){allowed=static_cast<U8>(Trigger_Random_Eligible_Event_UN(self->Special->Query,target,flag,0));if(!allowed &&  ::leaf_ge::Object_Typed_Check_9_With_Temp(self->Special->Query,target,reinterpret_cast<Word>(selected),flag!=0))return false;}
 // signature from 0x14038d928/d957/d994/dc70/dd87: rcx=object, edx=interface id, rax read.
 auto query=[](void* object,U32 kind){return Slot_WB<void*(*)(void*,U32)>(object,2)(object,kind);};
 void* iface=query(self,1);void* group=nullptr;auto* chosen=self;void* attack=nullptr;
 // signature from 0x14038d942: rcx=interface, RDX vtable scratch, AL tested.
 if(self->GroupMarker!=0xff && (!iface || !Slot_WB<bool(*)(void*)>(iface,70)(iface))){group=query(self,0x16);if(collision::Interface_Member_Count(group)>0)chosen=static_cast<AttackObject*>(collision::Interface_Member_At(group,0));}
 if(chosen && chosen->AttackMarker!=0xff)attack=query(self,9);
 if(target && attack){bool special=false;
  if(iface){if(self->Weapon){I32 index[2]={-1,0};I32 wanted=selected?selected->Index:-1;void* queue=self->Weapon->Queue;if(queue && Find_Queued_Target_CF(queue,index,0)==target && index[0]==wanted && self->Firing->Target==target && self->Firing->Mode==mode)return false;}
   special=Attack_Mode_WB()==1 && flag;
   // signature from 0x14038da8a: rcx=attack, rdx=target, r8=hardpoint, AL tested.
   if(!special && Attack_Mode_WB()==2)special=Slot_WB<bool(*)(void*,void*,void*)>(attack,37)(attack,target,selected);
  }
  if(special){if(group)gameobject::Set_Team_Flag_45(group,0);}
  else if(self->Firing)self->Firing->Flag=0;
  // signature from 0x14038dab4/dbed: rcx=attack, edx=0; no return read.
  Slot_WB<void(*)(void*,U32)>(attack,32)(attack,0);
  // signature from 0x14038dadd/dbbe/dc12/dc3d: rcx,rdx,r8,r9d and stack dword; no return read.
  auto set=Slot_WB<void(*)(void*,void*,void*,I32,U32)>(attack,38);
  if(mode)set(attack,target,selected,mode,extra);else if(flag && !allowed)set(attack,nullptr,nullptr,0,0xffffffff);
  if(special){Update_Hardpoints_WB(self,target,selected,true);if(!group && !Is_Unit_Ability_Enabled_VU(self,0x22,1))return true;}
 }
 if(!group && self->Parent && self->Parent->GroupMarker!=0xff)group=query(self->Parent,0x16);
 if(group){I32 index=selected?selected->Index:-1;if(flag){gameobject::Set_Team_Flag_44(group,0);gameobject::Set_Team_Flag_45(group,flag);}Group_Set_Target_RP(group,target,index);}
 if(attack){
  // signature from 0x14038dce0: rcx,rdx,r8,r9d=zero-extended flag, stack byte flag; no result.
  if(target)Slot_WB<void(*)(void*,void*,void*,U32,U8)>(attack,26)(attack,target,selected,flag,flag);
  // signature from 0x14038dcea: rcx=attack, dl=1; no result.
  else Slot_WB<void(*)(void*,U8)>(attack,27)(attack,1);
 }
 Update_Hardpoints_WB(self,target,selected,false);
 if(Attack_Mode_WB()==2 && self->Type){auto* type=self->Type;iface=query(self,1);
  // signature from 0x14038dd9b/ddbb/ddcb: rcx=iface; RDX scratch for slots53/72; AL/AL/EAX read.
  bool capable=iface?Slot_WB<bool(*)(void*)>(iface,53)(iface):false;I32 required=type->RequiresInterface;
  if(type->Special && iface && Slot_WB<bool(*)(void*)>(iface,72)(iface) && Slot_WB<I32(*)(void*)>(iface,71)(iface)==2)return false;
  if((!capable && required) || type->Blocked)return false;
 }
 return true;
}
REIMPL_REPLACE(0x14038d730,leaf::Dispatch_Attack_WB);
} // namespace leaf

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include <cwchar>
namespace {
// TextButtonComponentClass, vtable 0x140864180 (RTTI), writes in 0x140349a20.
struct ButtonDefinition {
 U8 Pad0[0x2e8];
 U32 PairA[2];
 U32 PairB[2];
 U8 Pad2f8[0x70];
 float ColorA[4];
 float ColorB[4];
 U8 Pad388[0x10];
 float Scale;
 U8 Pad39c[0x4];
 float MaxWidth;
 U8 Pad3a4[0x14];
 I32 FontHeight;
 U8 Pad3bc[0x4];
 game_stl::String Key;
 U8 Pad3e0[0x1];
 U8 FlagsA;
 U8 FlagsB;
};
static_assert(offsetof(ButtonDefinition,PairA)==0x2e8);
static_assert(offsetof(ButtonDefinition,PairB)==0x2f0);
static_assert(offsetof(ButtonDefinition,ColorA)==0x368);
static_assert(offsetof(ButtonDefinition,ColorB)==0x378);
static_assert(offsetof(ButtonDefinition,Scale)==0x398);
static_assert(offsetof(ButtonDefinition,MaxWidth)==0x3a0);
static_assert(offsetof(ButtonDefinition,FontHeight)==0x3b8);
static_assert(offsetof(ButtonDefinition,Key)==0x3c0);
static_assert(offsetof(ButtonDefinition,FlagsA)==0x3e1);
static_assert(offsetof(ButtonDefinition,FlagsB)==0x3e2);
struct TextRecord {
 void* Raster;
 U8 Pad8[0x8];
 I32 Width;
 I32 Height;
 U8 Pad18[0x8];
 game_stl::WString Text;
};
static_assert(offsetof(TextRecord,Raster)==0x0);
static_assert(offsetof(TextRecord,Width)==0x10);
static_assert(offsetof(TextRecord,Height)==0x14);
static_assert(offsetof(TextRecord,Text)==0x20);
struct TextButton {
 void** Vtable;
 U8 Pad8[0x78];
 ButtonDefinition* Definition;
 U8 Pad88[0x34];
 U32 FontIndex;
 U8 Flags;
 U8 Padc1[0x53f];
 Word Unknown600;
 game_stl::WString Text;
 game_stl::WString Secondary;
 game_stl::WString Tertiary;
 void* PrimaryOwner;
 TextRecord* PrimaryRecord;
 U8 Pad678[0xc];
 float PrimaryColor[4];
 I32 PrimaryIndex;
 Word PrimaryOrigin;
 float PrimaryXY[2];
 float PrimaryScale;
 I32 PrimaryMode;
 U32 Frame;
 U8 PrimaryEnabled;
 U8 Pad6b5[0x3];
 void* HoverOwner;
 TextRecord* HoverRecord;
 U8 Pad6c8[0xc];
 float HoverColor[4];
 I32 HoverIndex;
 Word HoverOrigin;
 float HoverXY[2];
 float HoverScale;
 I32 HoverMode;
 U8 Pad700[0x4];
 U8 HoverEnabled;
 U8 Pad705[0x3];
 void* OtherOwner;
 TextRecord* OtherRecord;
 U8 Pad718[0xc];
 float OtherColor[4];
 U8 Pad734[0x4];
 Word OtherOrigin;
 float OtherXY[2];
 U8 Pad748[0xc];
 U8 OtherEnabled;
 U8 Pad755[0x3];
 Word Unknown758;
 Word Unknown760;
 Word Unknown768;
 Word Unknown770;
 Word Unknown778;
 I32 Unknown780;
 I32 Percent;
 Word Unknown788;
 U32 Unknown790;
 U8 Pad794[0x4];
 Word Unknown798;
 U8 Enabled;
 U8 Pad7a1[0x7];
 void* Font;
 U32 SelectedFont;
 U32 PairA[2];
 U32 PairB[2];
 U8 Unknown7c4;
 U8 Pad7c5[0x3];
 Word Unknown7c8;
 U32 Unknown7d0;
 U8 Unknown7d4;
 U8 Pad7d5[0x3];
 U32 Unknown7d8;
 U8 Shrunk;
 U8 Flag7dd;
 U8 Flag7de;
 U8 Flag7df;
 U8 Flag7e0;
 U8 Flag7e1;
};
static_assert(offsetof(TextButton,Vtable)==0x0);
static_assert(offsetof(TextButton,Definition)==0x80);
static_assert(offsetof(TextButton,FontIndex)==0xbc);
static_assert(offsetof(TextButton,Flags)==0xc0);
static_assert(offsetof(TextButton,Unknown600)==0x600);
static_assert(offsetof(TextButton,Text)==0x608);
static_assert(offsetof(TextButton,Secondary)==0x628);
static_assert(offsetof(TextButton,Tertiary)==0x648);
static_assert(offsetof(TextButton,PrimaryOwner)==0x668);
static_assert(offsetof(TextButton,PrimaryRecord)==0x670);
static_assert(offsetof(TextButton,PrimaryColor)==0x684);
static_assert(offsetof(TextButton,PrimaryIndex)==0x694);
static_assert(offsetof(TextButton,PrimaryOrigin)==0x698);
static_assert(offsetof(TextButton,PrimaryXY)==0x6a0);
static_assert(offsetof(TextButton,PrimaryScale)==0x6a8);
static_assert(offsetof(TextButton,PrimaryMode)==0x6ac);
static_assert(offsetof(TextButton,Frame)==0x6b0);
static_assert(offsetof(TextButton,PrimaryEnabled)==0x6b4);
static_assert(offsetof(TextButton,HoverOwner)==0x6b8);
static_assert(offsetof(TextButton,HoverRecord)==0x6c0);
static_assert(offsetof(TextButton,HoverColor)==0x6d4);
static_assert(offsetof(TextButton,HoverIndex)==0x6e4);
static_assert(offsetof(TextButton,HoverOrigin)==0x6e8);
static_assert(offsetof(TextButton,HoverXY)==0x6f0);
static_assert(offsetof(TextButton,HoverScale)==0x6f8);
static_assert(offsetof(TextButton,HoverMode)==0x6fc);
static_assert(offsetof(TextButton,HoverEnabled)==0x704);
static_assert(offsetof(TextButton,OtherOwner)==0x708);
static_assert(offsetof(TextButton,OtherRecord)==0x710);
static_assert(offsetof(TextButton,OtherColor)==0x724);
static_assert(offsetof(TextButton,OtherOrigin)==0x738);
static_assert(offsetof(TextButton,OtherXY)==0x740);
static_assert(offsetof(TextButton,OtherEnabled)==0x754);
static_assert(offsetof(TextButton,Unknown758)==0x758);
static_assert(offsetof(TextButton,Unknown760)==0x760);
static_assert(offsetof(TextButton,Unknown768)==0x768);
static_assert(offsetof(TextButton,Unknown770)==0x770);
static_assert(offsetof(TextButton,Unknown778)==0x778);
static_assert(offsetof(TextButton,Unknown780)==0x780);
static_assert(offsetof(TextButton,Percent)==0x784);
static_assert(offsetof(TextButton,Unknown788)==0x788);
static_assert(offsetof(TextButton,Unknown790)==0x790);
static_assert(offsetof(TextButton,Unknown798)==0x798);
static_assert(offsetof(TextButton,Enabled)==0x7a0);
static_assert(offsetof(TextButton,Font)==0x7a8);
static_assert(offsetof(TextButton,SelectedFont)==0x7b0);
static_assert(offsetof(TextButton,PairA)==0x7b4);
static_assert(offsetof(TextButton,PairB)==0x7bc);
static_assert(offsetof(TextButton,Unknown7c4)==0x7c4);
static_assert(offsetof(TextButton,Unknown7c8)==0x7c8);
static_assert(offsetof(TextButton,Unknown7d0)==0x7d0);
static_assert(offsetof(TextButton,Unknown7d4)==0x7d4);
static_assert(offsetof(TextButton,Unknown7d8)==0x7d8);
static_assert(offsetof(TextButton,Shrunk)==0x7dc);
static_assert(offsetof(TextButton,Flag7dd)==0x7dd);
static_assert(offsetof(TextButton,Flag7de)==0x7de);
static_assert(offsetof(TextButton,Flag7df)==0x7df);
static_assert(offsetof(TextButton,Flag7e0)==0x7e0);
static_assert(offsetof(TextButton,Flag7e1)==0x7e1);
void Empty_Wide_WB(game_stl::WString& text){text.Pointer=nullptr;text.Size=0;text.Capacity=7;}
void Destroy_Text_WB(TextRecord* text){leaf::Destroy_Text_Record_OZ(text);game_stl::Game_Delete(text,0x50);}
void Assign_Wide_WB(game_stl::WString& dest,const game_stl::WString& source){foundation::Assign_Wide_String(&dest,source.c_str(),source.Size);

}
}
namespace leaf {
// Read-only float 0x1407ffaf8 is 1.0f; RIP 0x140349bf1.
void* Construct_Text_Button_WB(void* raw,void* ownerRaw){
 Construct_Button_Component_UY(raw,ownerRaw);auto* s=static_cast<TextButton*>(raw);auto* owner=static_cast<ButtonDefinition*>(ownerRaw);
 engine::ui::Install_Component_Table(s,engine::ui::Component_Kind::TextButton);s->Unknown600=0;Empty_Wide_WB(s->Text);Empty_Wide_WB(s->Secondary);Empty_Wide_WB(s->Tertiary);
 s->PrimaryOwner=nullptr;s->PrimaryRecord=nullptr;Float4_Set_One(s->PrimaryColor);s->PrimaryEnabled=1;s->PrimaryOrigin=0;s->PrimaryXY[0]=s->PrimaryXY[1]=0;
 s->HoverOwner=nullptr;s->HoverRecord=nullptr;Float4_Set_One(s->HoverColor);s->HoverEnabled=1;s->HoverOrigin=0;s->HoverXY[0]=s->HoverXY[1]=0;
 s->OtherOwner=nullptr;s->OtherRecord=nullptr;Float4_Set_One(s->OtherColor);s->OtherOrigin=0;s->OtherXY[0]=s->OtherXY[1]=0;s->OtherEnabled=1;
 s->Unknown760=0;s->Unknown768=0;s->Unknown770=0;s->Unknown758=0;s->Unknown778=0;s->Unknown780=0;s->Percent=100;s->Unknown788=0x3f800000;s->Unknown790=0;s->Unknown798=0;s->Enabled=1;s->Font=nullptr;
 s->PairA[0]=s->PairA[1]=s->PairB[0]=s->PairB[1]=0;s->Shrunk=0;s->Flag7dd=1;s->Unknown7c4=0;s->Unknown7c8=0;s->Unknown7d0=0;s->Unknown7d4=0;s->Unknown7d8=0;s->Flag7de=0;s->Flag7e1=0;
 if(!owner)return s;
 auto* def=s->Definition;s->PrimaryRecord=nullptr;s->PrimaryMode=2;s->PrimaryScale=def?def->Scale:1;s->PrimaryIndex=-1;s->HoverRecord=nullptr;s->HoverMode=2;s->HoverScale=def?def->Scale:1;s->HoverIndex=-1;
 s->PrimaryOwner=s;s->HoverOwner=s;s->OtherOwner=s;
 if(def)std::memcpy(s->PrimaryColor,def->ColorA,16);else{leaf_f::Float4_From_Byte_Args(s->PrimaryColor,255,255,255,255);def=s->Definition;}
 if(def)std::memcpy(s->HoverColor,def->ColorB,16);else leaf_f::Float4_From_Byte_Args(s->HoverColor,255,255,255,255);
 engine::ui::Component_Font_Selection fontSelection(s);
 engine::ui::Component_Fallback_Lease fallback(engine::config::Game_Constants_Field<game_stl::String,0x4e8>(),*engine::config::Game_Constants_Field<I32,0x508>());
 void* manager=engine::text::Font_Manager();
 auto finish=[&](){fontSelection.Commit();fallback.Commit();return s;};
 if(fontSelection.CStr())s->Font=Find_Or_Load_Font_VS(manager,fontSelection.Name(),s->Definition?s->Definition->FontHeight:0,1,0,0,1);
 auto* pair=s->Definition?s->Definition->PairA:nullptr;s->PairA[0]=pair[0];s->PairA[1]=pair[1];pair=s->Definition?s->Definition->PairB:nullptr;s->PairB[0]=pair[0];s->PairB[1]=pair[1];
 def=s->Definition;s->SelectedFont=s->FontIndex;
 if(def){if(def->FlagsB&0x80)s->Flags|=2;s->Flag7df=(def->FlagsB>>5)&1;s->Flag7e0=(def->FlagsB>>6)&1;}else{s->Flag7df=0;s->Flag7e0=0;}
 if(!owner->Key.Size)return finish();
 struct Wide {game_stl::WString Value;Wide(){Empty_Wide_WB(Value);}~Wide(){game_stl::Tidy(&Value);}} localText;
 auto& text=localText.Value;
 auto& database=localization::Master_Text();if(!database.Loaded)return finish();
 auto* localized=localization::Find_Name_Value(&database,std::string_view(owner->Key.c_str(),owner->Key.Size),true);
 foundation::Assign_Wide_String(&text,localized->data(),localized->size());
 void* originalFont=s->Font;void* chosen=originalFont?originalFont:fallback.Get();if(!chosen)return finish();
 auto* previous=s->PrimaryRecord;if(!text.Size){if(previous)Destroy_Text_WB(previous);s->PrimaryRecord=nullptr;return finish();}
 if(previous){if(std::wcscmp(previous->Text.c_str(),text.c_str())==0)return finish();Destroy_Text_WB(previous);s->PrimaryRecord=nullptr;}
 float maxWidth=s->Definition?s->Definition->MaxWidth:0;
 struct Narrow {game_stl::String Value;Narrow(){game_stl::Construct_Empty(&Value);}~Narrow(){game_stl::Tidy(&Value);}} localName;
 auto& name=localName.Value;auto* custom=fontSelection.Name();
 if(custom && custom->Size)Assign_String_TA(&name,custom->c_str(),custom->Size);else{auto* source=engine::config::Game_Constants_Field<game_stl::String,0x4c0>();Assign_String_TA(&name,source->c_str(),source->Size);}
 auto replaceFont=[&](I32 height){void* incoming=Find_Or_Load_Font_VS(manager,&name,height,1,0,0,1);if(!incoming)throw std::runtime_error("Unable to acquire component shrink font");if(s->Font)Release_Cached_Raster_QJ(manager,s->Font);s->Font=incoming;return incoming;};
 if(s->Shrunk)chosen=replaceFont(s->Definition?s->Definition->FontHeight:0);
 if(maxWidth!=0 && originalFont){float width=engine::ui::Scaled_Component_Text_Width(reinterpret_cast<const std::wstring*>(&text),chosen,s->PrimaryScale);I32 height=s->Definition?s->Definition->FontHeight:0;
  while(width>maxWidth && height>6){--height;replaceFont(height);float scale=s->PrimaryScale;float ratio=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text),s->Font,0);I32 renderWidth=Read_First_Of_Zeroed_Pair();float factor=float(renderWidth) * *engine::ui::Command_Bar_Field<float,0x1000>();s->Shrunk=1;width=(factor*scale)*ratio;}
  chosen=s->Font;
 }
 Assign_Wide_WB(s->Text,text);
 void* storage=game_stl::Game_New(0x50);TextRecord* record=nullptr;
 try{def=s->Definition;record=static_cast<TextRecord*>(Construct_Text_Record_SW(storage,&text,chosen,def?U8((def->FlagsB>>2)&1):0,def?U8((def->FlagsA>>3)&1):0,0));}catch(...){game_stl::Game_Delete(storage,0x50);throw;}
 s->PrimaryRecord=record;
 if(!record->Raster){Destroy_Text_WB(record);s->PrimaryRecord=nullptr;}
 else{s->Frame=*engine::ui::Command_Bar_Field<U32,0x296c>();if(text.Size){s->PrimaryOrigin=0;I32 width=record->Raster?leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(record->Raster)):0;record=s->PrimaryRecord;s->PrimaryXY[0]=float(record->Width)/float(width);I32 height=record->Raster?leaf_f::Get_Cached_Value_1C(static_cast<leaf_f::CachedPairOwner*>(record->Raster)):0;record=s->PrimaryRecord;s->PrimaryXY[1]=float(record->Height)/float(height);}}
 return finish();
}
REIMPL_REPLACE(0x140349a20,leaf::Construct_Text_Button_WB);
} // namespace leaf

namespace engine::ai {
bool Galactic_Player_Callback_667fb0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Sum_Matching_Evaluations_WB(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66af70(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Count_Matching_Evaluations_WB(p,in,const_cast<double*>(out)))!=0;}
}
