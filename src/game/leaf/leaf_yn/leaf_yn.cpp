#include "game/leaf/leaf_acs/leaf_api_acs.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/model/vertex_formats.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/application/startup_settings.hpp"
#include "game/leaf/leaf_acv/leaf_api_acv.hpp"
#include "game/production/estimate_scratch.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_aj/index_record.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/modes/startup_bridges.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ai/the_ai.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/render_target_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include <intrin.h>
#include <limits>
#include <cmath>
#include <d3d9.h>
#include <cstddef>
#include <cstring>
namespace {
// Original names unknown; layouts follow the member accesses in this group.
struct Event_YN { std::int32_t Kind; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(Event_YN,Name)==8);
struct Widget_YN { std::uint8_t Pad[0xa4]; std::uint32_t Kind; };
static_assert(offsetof(Widget_YN,Kind)==0xa4);
struct Ability_YN { std::uint8_t Pad[0x180]; float Duration; std::uint8_t Pad184[8]; float Recharge; };
static_assert(offsetof(Ability_YN,Duration)==0x180);
static_assert(offsetof(Ability_YN,Recharge)==0x18c);
struct Combat_YN { std::uint8_t Pad[0x2cc]; std::int32_t Timer; };
static_assert(offsetof(Combat_YN,Timer)==0x2cc);
struct Object_Type_YN { std::uint8_t Pad[0x37]; std::uint8_t No_Idle; std::uint8_t Pad38[0x77]; std::uint8_t Idle_Override; };
static_assert(offsetof(Object_Type_YN,No_Idle)==0x37);
static_assert(offsetof(Object_Type_YN,Idle_Override)==0xaf);
struct Movement_YN { std::uint8_t Pad[0xf4]; std::uint8_t Active; };
static_assert(offsetof(Movement_YN,Active)==0xf4);
struct Object_YN {
 void** Vtable; std::uint8_t Pad08[0xa0]; LocomotorDataPackClass* Locomotor;
 std::uint8_t PadB0[0x40]; Movement_YN* Movement; std::uint8_t PadF8[8]; Combat_YN* Combat;
 std::uint8_t Pad108[0x190]; Object_Type_YN* Type;
};
static_assert(offsetof(Object_YN,Locomotor)==0xa8);
static_assert(offsetof(Object_YN,Movement)==0xf0);
static_assert(offsetof(Object_YN,Combat)==0x100);
static_assert(offsetof(Object_YN,Type)==0x298);
struct Owner_YN { void** Vtable; std::uint8_t Pad08[0x20]; Object_YN* Object; };
static_assert(offsetof(Owner_YN,Object)==0x28);
struct Starbase_Type_YN { std::uint8_t Pad[0x86c]; std::int32_t Level; std::uint8_t Pad870[0x30]; std::int32_t Mode; std::uint8_t Pad8A4[0x668]; std::uint32_t Space; std::uint32_t Ground; };
static_assert(offsetof(Starbase_Type_YN,Level)==0x86c);
static_assert(offsetof(Starbase_Type_YN,Mode)==0x8a0);
static_assert(offsetof(Starbase_Type_YN,Space)==0xf0c);
static_assert(offsetof(Starbase_Type_YN,Ground)==0xf10);
struct Type_Holder_YN { std::uint8_t Pad[0x8c0]; Starbase_Type_YN* Starbase; };
static_assert(offsetof(Type_Holder_YN,Starbase)==0x8c0);
struct Arguments_YN { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Arguments_YN,First)==0x10);
static_assert(offsetof(Arguments_YN,Last)==0x18);
struct Type_Link_YN { void* Value; Type_Link_YN* Next; };
static_assert(offsetof(Type_Link_YN,Next)==8);
struct Wrapper_YN { void** Vtable; std::uint8_t Pad08[0x58]; void* Object; };
static_assert(offsetof(Wrapper_YN,Object)==0x60);
struct Planet_YN { void** Vtable; std::uint8_t Pad08[0x32d]; std::int8_t Kind; };
static_assert(offsetof(Planet_YN,Kind)==0x335);
// Every dynamic call below uses the signature from its call site; only the
// explicitly defined argument registers are passed (CODEX_INDIRECT rule 6).
template<class F> F Slot_YN(void* object,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
}
namespace leaf {
// Callback stored in the command table at 0x140a177c8 and following records.
void Production_Event_YN(void* self) {
 if ((static_cast<Widget_YN*>(self)->Kind-2u & 0xfffffffdu)!=0) return;
 const auto value=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self),0);
 Begin_Production_YB(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(value));
}
REIMPL_REPLACE(0x140346520,leaf::Production_Event_YN);
extern "C" void* Owned_Named_Method_140346520() noexcept {return reinterpret_cast<void*>(&leaf::Production_Event_YN);}
// Registered as the integer event callback by 0x1400e9920.
void Tutorial_Map_Event_YN(std::int32_t event) {
 if(event!=1 && event!=3)return;
 Close_Single_Player_ACS();
 if(event==1)Open_Tutorial_Map_Dialog_YB(); else Show_Main_Campaign_VC();
}
REIMPL_REPLACE(0x1400ea3a0,leaf::Tutorial_Map_Event_YN);
// Dialog callback supplied by 0x1400f5200; tail targets are declared void.
void Slice_Dialog_Event_YN(void* event) {
 auto* e=static_cast<Event_YN*>(event);
 if(e->Kind==0) { Close_Slice_Selection_Dialog(); return; }
 if(e->Kind!=1)return;
 if(e->Name.Size==0x17 && (std::memcmp(e->Name.c_str(),"IDC_SLICE_CANCEL_BUTTON",0x17)==0 || std::memcmp(e->Name.c_str(),"IDC_DIALOG_CLOSE_BUTTON",0x17)==0)) Close_Slice_Selection_Dialog();
 if(e->Name.Size==0x10 && std::memcmp(e->Name.c_str(),"IDC_SLICE_BUTTON",16)==0) Confirm_Slice_YB();
}
REIMPL_REPLACE(0x1400f53f0,leaf::Slice_Dialog_Event_YN);
bool Apply_Weapon_Disable_YN(void* self,void* object,void* target) {
 // signature from call site 0x140712de0: rcx=self, rdx=object, r8=target remain entry parameters.
 if(!Slot_YN<bool(*)(void*,void*,void*)>(self,5)(self,object,target))return false;
 auto* o=static_cast<Object_YN*>(object); auto* a=static_cast<Ability_YN*>(self);
 if(!o->Combat || !Check_Target_With_Script_Override(self,object,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr))return false;
 o->Combat->Timer=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*a->Recharge);
 Apply_Named_Object_Effect(self,object,target,0,0);
 gameobject::Set_Locomotor_Value_2A0(static_cast<GameObjectClass*>(object),a->Duration);
 Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x33);
 Change_Object_Animation_YF(object,0x68,0xffff,1,0.5f,1.0f,0,0,0,0);
 return true;
}
REIMPL_REPLACE(0x140712dc0,leaf::Apply_Weapon_Disable_YN);
void Recharge_Starbase_YN(void*,void* object,void* type) {
 if(!object || !type)return;
 auto* t=static_cast<Type_Holder_YN*>(type)->Starbase; if(!t)return;
 std::int32_t mode=0;
 if(t->Level>0 && t->Space==0 && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(t),0x5f,-1) && t->Level>0 && (t->Ground>0 || (leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(t),0x5c,-1) && t->Mode==1))) mode=1;
 // signature from call site 0x1405b1dda: rcx=object, edx=6.
 void* behavior=Slot_YN<void*(*)(void*,std::uint32_t)>(object,2)(object,6);
 if(!behavior)return;
 std::int32_t index=-1;
 if(!Get_First_Recharge_Entry_BU(behavior,object,mode,nullptr,nullptr,&index) || index==-1)return;
 void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index);
 if(player)Remove_Task_Of_Type_YC(behavior,object,mode,t,player,1);
}
REIMPL_REPLACE(0x1405b1d40,leaf::Recharge_Starbase_YN);
void Start_Idle_Animation_YN(void* self,std::uint8_t force) {
 if(Has_Positive_Count_SB(self)==1)return;
 auto* o=static_cast<Owner_YN*>(self)->Object; if(!o)return;
 auto* game=reinterpret_cast<GameObjectClass*>(o);
 const auto state=gameobject::Get_Unknown2A0_Int_Or_Minus_One(game);
 if(static_cast<std::uint8_t>(gameobject::Get_Type_Flag_Byte(game,true))!=0 && o->Type->Idle_Override==0) {
  if(o->Movement->Active!=0 && state!=0x19)GameObject_Stop_Locomotor_OP(o);
  return;
 }
 if(force!=0 && o->Type->No_Idle==1)return;
 // signature from call sites 0x1405695ec (rcx,edx), 0x1405695fa (rcx only; rdx is vtable scratch).
 void* locomotor=Slot_YN<void*(*)(void*,std::uint32_t)>(o,2)(o,1);
 if(locomotor && Slot_YN<bool(*)(void*)>(locomotor,53)(locomotor))return;
 if(reimpl::original<bool(*)(std::int32_t)>(0x14027b590)(state) || static_cast<std::uint32_t>(state-5)<=1 || gameobject::Model_Flag_108(o))return;
 const float delay=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.2f,0.75f);
 Change_Object_Animation_YF(o,6,0,1,delay,1.0f,0,0,0,0);
}
REIMPL_REPLACE(0x140569540,leaf::Start_Idle_Animation_YN);
void* Get_Next_Starbase_Type_YN(void* self,void* script,void* args) {return engine::lua::Query_Next_Base(self,script,args,false);}
REIMPL_REPLACE(0x14069a4e0,leaf::Get_Next_Starbase_Type_YN);
void Clear_Locomotor_And_Animate_YN(void* self,std::int32_t force) {
 auto* owner=static_cast<Owner_YN*>(self); auto* object=owner->Object;
 object->Locomotor->Clear_Queued_Elements(object,force);
 // signature from call site 0x14042c94d: rcx=self, edx=force.
 if(!Slot_YN<bool(*)(void*,std::int32_t)>(self,46)(self,force))return;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 0x14042c972: rcx=mode, no other defined arguments.
 const auto kind=mode?Slot_YN<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 struct Animation_Object_YN { std::uint8_t Pad[0x393]; std::int8_t Mode; };
 static_assert(offsetof(Animation_Object_YN,Mode)==0x393);
 struct Animation_Type_YN { std::uint8_t Pad[0x30]; std::uint8_t Mode; };
 static_assert(offsetof(Animation_Type_YN,Mode)==0x30);
 if(kind!=2 || reinterpret_cast<Animation_Object_YN*>(object)->Mode==-1) {
  auto* type=reinterpret_cast<Animation_Type_YN*>(object->Type);
  auto group=Get_Dominant_Relation_WC(object);
  Change_Object_Animation_YF(object,group,0,type->Mode,0.1f,1.0f,0,0,0,0);
 }
}
REIMPL_REPLACE(0x14042c920,leaf::Clear_Locomotor_And_Animate_YN);
}

namespace {
struct Capture_Data_YN { std::uint64_t Unknown; void* Pending; void* Target; };
static_assert(offsetof(Capture_Data_YN,Pending)==8);
static_assert(offsetof(Capture_Data_YN,Target)==0x10);
struct Capture_Object_YN { std::uint8_t Pad[0x150]; Capture_Data_YN* Capture; std::uint8_t Pad158[0x140]; void* Type; };
static_assert(offsetof(Capture_Object_YN,Capture)==0x150);
static_assert(offsetof(Capture_Object_YN,Type)==0x298);
struct Capture_Type_YN { std::uint8_t Pad[0xcc]; std::uint8_t Update_Position; };
static_assert(offsetof(Capture_Type_YN,Update_Position)==0xcc);
struct Story_Reward_YN { std::uint8_t Pad[0x50]; game_stl::String Faction; game_stl::String Level; };
static_assert(offsetof(Story_Reward_YN,Faction)==0x50);
static_assert(offsetof(Story_Reward_YN,Level)==0x70);
struct Player_Tech_YN { std::uint8_t Pad[0x88]; std::int32_t Maximum; };
static_assert(offsetof(Player_Tech_YN,Maximum)==0x88);
std::int32_t Player_Count_YN() { return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); }
struct Path_YN { std::uint8_t Pad[0x48]; std::int32_t Kind; std::uint8_t Pad4C[0x14]; std::int32_t Current; };
static_assert(offsetof(Path_YN,Kind)==0x48);
static_assert(offsetof(Path_YN,Current)==0x60);
struct Path_Point_YN { std::uint32_t Unknown; float Speed; };
static_assert(offsetof(Path_Point_YN,Speed)==4);
struct Heading_Object_YN { std::uint8_t Pad[0x84]; float Rotation[3]; };
static_assert(offsetof(Heading_Object_YN,Rotation)==0x84);
struct Loco_Speed_YN { std::uint8_t Pad[0xe8]; float Speed; };
static_assert(offsetof(Loco_Speed_YN,Speed)==0xe8);
struct Mesh_Storage_YN { void* Indices; void* Vertices; };
static_assert(offsetof(Mesh_Storage_YN,Vertices)==8);
struct Mesh_YN { std::uint8_t Pad[0x20]; std::uint32_t Vertex_Count; std::int32_t Face_Count; std::uint32_t Format; std::uint32_t FVF; std::uint32_t Stride; std::uint8_t Pad34[0x3c]; IDirect3DIndexBuffer9* Indices; IDirect3DVertexBuffer9* Vertices; std::uint8_t Pad80[0x88]; Mesh_Storage_YN* Storage; };
static_assert(offsetof(Mesh_YN,Vertex_Count)==0x20);
static_assert(offsetof(Mesh_YN,Face_Count)==0x24);
static_assert(offsetof(Mesh_YN,FVF)==0x2c);
static_assert(offsetof(Mesh_YN,Stride)==0x30);
static_assert(offsetof(Mesh_YN,Indices)==0x70);
static_assert(offsetof(Mesh_YN,Vertices)==0x78);
static_assert(offsetof(Mesh_YN,Storage)==0x108);
void Mesh_Error_YN(std::int32_t error) {
 if(error<0) {
  auto output=*reimpl::at<void(*)(const char*)>(reimpl::Import::KERNEL32_OutputDebugStringA); // OutputDebugStringA, verified IAT.
  output(leaf::Error_Code_Name_YG(error)); output("\n");
 }
}
}
namespace leaf {
void Complete_Capture_YN(void* self,void* object,void* target) {
 if(!object || !target)return;
 auto* o=static_cast<Capture_Object_YN*>(object); auto* c=o->Capture;
 if(!c || c->Pending || !c->Target || c->Target!=target)return;
 c->Target=nullptr;
 if(static_cast<Capture_Type_YN*>(o->Type)->Update_Position==1)Update_Persistent_Position_TY(self,object,target,0);
 for(std::int32_t i=0;i<Player_Count_YN();++i) {
  void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
  if(player)Notify_Owner_Visibility_VR(object,player);
 }
 Change_Object_Animation_YF(object,0x75,0xffff,0,0.0f,1.0f,0,0,0,0);
}
REIMPL_REPLACE(0x14042ecd0,leaf::Complete_Capture_YN);
std::uintptr_t Set_Story_Tech_Level_YN(void* self) {
 auto* reward=static_cast<Story_Reward_YN*>(self);
 if(!reward->Faction.Size || !reward->Level.Size)return Story_Log_Printf_NL("STORY REWARD - SET_TECH_LEVEL: missing faction or level\015\012");
 game_stl::String name; game_stl::Construct_Empty(&name);
 Assign_String_TA(&name,reward->Faction.c_str(),std::strlen(reward->Faction.c_str()));
 void* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
 game_stl::Tidy(&name);
 if(!faction)return Story_Log_Printf_NL("STORY REWARD - SET_TECH_LEVEL: unknown faction %s\015\012",reward->Faction.c_str());
 auto* player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction);
 if(!player)return Story_Log_Printf_NL("STORY REWARD - SET_TECH_LEVEL: no player for faction %s\015\012",reward->Faction.c_str());
 auto level=foundation::Parse_Integer(reward->Level.c_str());
 auto* tech=reinterpret_cast<Player_Tech_YN*>(player); if(tech->Maximum<level)tech->Maximum=level;
 Set_Technology_Level_YD(player,level,1,1);
 return Story_Log_Printf_NL("STORY REWARD - SET_TECH_LEVEL: set faction %s to level %d\015\012",reward->Faction.c_str(),level);
}
REIMPL_REPLACE(0x140461fc0,leaf::Set_Story_Tech_Level_YN);
bool Update_Turning_Animation_YN(void* self) {
 auto* owner=static_cast<Owner_YN*>(self); auto* object=owner->Object; void* type=object->Type;
 float heading[3]; float delta[3];
 auto* rotation=reinterpret_cast<Heading_Object_YN*>(object);
 float* result=Compute_Current_Path_Heading_UR(self,heading,0);
 Subtract_Euler_Once_CE(result,delta,rotation->Rotation);
 Get_Dominant_Relation_WC(owner->Object);
 float angle=delta[2];
 float speed=Positive_Value_3b0_Or_Scaled_38C_Entry(owner->Object->Type);
 if(angle>=180.0f)angle=-(360.0f-angle);
 float threshold=speed;
 auto* path=static_cast<Path_YN*>(collision::Collision_Last_Ticket(owner->Object->Locomotor));
 if(path && path->Kind!=3 && static_cast<Path_Point_YN*>(Gated_Pointer_Element_QF(path,path->Current))->Speed>0.0f)threshold=10.0f;
 auto group=Get_Dominant_Relation_WC(owner->Object);
 // Branches intentionally retain COMISS's unordered direction.
 if(0.0f>angle) {
  if(!(angle>-threshold)) {
   if(!(angle>-22.5f)) { if(!(angle>-45.0f))group=4;else {speed*=0.5f;group=0x17;} }
   else { speed=(speed*0.25f)*(angle/-11.25f);group=0x18; }
  }
 } else if(!(threshold>angle)) {
  if(!(22.5f>angle)) { if(!(45.0f>angle))group=3;else {speed*=0.5f;group=0x15;} }
  else {speed=(speed*0.25f)*(angle/11.25f);group=0x16;}
 }
 reinterpret_cast<Loco_Speed_YN*>(owner->Object->Locomotor)->Speed=speed;
 if(reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(group))return false;
 const float rate=reimpl::original<float(*)(void*)>(0x1403736a0)(type);
 Change_Object_Animation_YF(owner->Object,group,0xffff,0,(0.03333f*4.0f),rate,0,0,0,0);
 return true;
}
REIMPL_REPLACE(0x1406204f0,leaf::Update_Turning_Animation_YN);
std::uint32_t Upload_Mesh_Storage_YN(void* self) { return engine::graphics::Upload_Mesh_Storage_Entry(self); }
}

namespace {
struct Mode_Query_YN { void** Vtable; std::uint8_t Pad08[0x10]; void* Objects; };
static_assert(offsetof(Mode_Query_YN,Objects)==0x18);
struct Query_Result_YN { std::uint64_t Unknown; void** Objects; std::int32_t Count; };
static_assert(offsetof(Query_Result_YN,Objects)==8);
static_assert(offsetof(Query_Result_YN,Count)==0x10);
struct Owned_Object_YN { std::uint8_t Pad[0x58]; std::int32_t Owner; };
static_assert(offsetof(Owned_Object_YN,Owner)==0x58);
struct Swept_Record_YN { std::uint8_t Pad[0x20]; std::uint32_t Mask; };
static_assert(offsetof(Swept_Record_YN,Mask)==0x20);
struct Swept_Owner_YN { game_stl::Vector<Swept_Record_YN*> Records; std::uint32_t Current; std::int32_t Frame; std::uint32_t Mask; std::uint8_t Dirty; std::uint8_t Pad25[3]; std::int32_t Interval; std::int32_t Count; std::uint8_t Single; std::uint8_t Other_Single; };
static_assert(offsetof(Swept_Owner_YN,Current)==0x18);
static_assert(offsetof(Swept_Owner_YN,Frame)==0x1c);
static_assert(offsetof(Swept_Owner_YN,Mask)==0x20);
static_assert(offsetof(Swept_Owner_YN,Dirty)==0x24);
static_assert(offsetof(Swept_Owner_YN,Interval)==0x28);
static_assert(offsetof(Swept_Owner_YN,Count)==0x2c);
static_assert(offsetof(Swept_Owner_YN,Single)==0x30);
static_assert(offsetof(Swept_Owner_YN,Other_Single)==0x31);
struct Mode_Start_YN { void** Vtable; std::uint8_t Pad08[8]; std::uint32_t State; std::uint8_t Pad14[0x84]; std::uint8_t Active; std::uint8_t Pad99; std::uint8_t Ready; std::uint8_t Pad9B[0x205]; void* Tree; };
static_assert(offsetof(Mode_Start_YN,State)==0x10);
static_assert(offsetof(Mode_Start_YN,Active)==0x98);
static_assert(offsetof(Mode_Start_YN,Ready)==0x9a);
static_assert(offsetof(Mode_Start_YN,Tree)==0x2a0);
}
namespace leaf {
// Callback registered at 0x1402f4eb4; the notification ignores its return value.
void Warn_Inactive_Superweapon_YN() {
 float position[3]={0,0,0};
 auto* mode=*engine::modes::Manager_Field<Mode_Query_YN*,0x38>();
 auto* result=static_cast<Query_Result_YN*>(Filter_Objects_KX(mode->Objects,0x2c,-1,-1,position,0.0f,0x7fffffff,-1));
 if(result->Count<=0)return;
 void* object=*result->Objects;if(!object)return;
 if(leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>())!=static_cast<Owned_Object_YN*>(object)->Owner)return;
 // signature from call site 0x1402f4fba: rcx=object, edx=0x2c.
 void* behavior=Slot_YN<void*(*)(void*,std::uint32_t)>(object,2)(object,0x2c);
 if(!Activate_Tactical_Super_Weapon_YF(behavior))Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
}
REIMPL_REPLACE(0x1402f4f30,leaf::Warn_Inactive_Superweapon_YN);
void Reset_Swept_Bounds_YN(void* self) {
 if(*engine::simulation::Synchronizer_Field<std::uint8_t,0x35>())return;
 auto* o=static_cast<Swept_Owner_YN*>(self);
 if(o->Records.Last==o->Records.First) {
  Delete_Elements_And_Clear_0x30_Entry(self);
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  // signature from call site 0x1405d8194: rcx=mode, no other defined arguments.
  auto kind=mode?Slot_YN<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
  if(kind==1 || kind==2) {
   o->Interval=*engine::config::Game_Constants_Offset<std::int32_t>(kind==1?0x146c:0x1464);
   o->Count=(o->Single || o->Other_Single)?1:*engine::config::Game_Constants_Offset<std::int32_t>(kind==1?0x1470:0x1468);
  }
  for(std::int32_t i=0;i<o->Count;++i) {
   void* memory=game_stl::Game_New(0x30);
   auto* record=memory?static_cast<Swept_Record_YN*>(Init_Empty_Index_Record_AJ_Entry(memory)):nullptr;
   record->Mask=o->Mask;
   if(o->Records.Last==o->Records.End)Insert_Qword_SV(&o->Records,o->Records.Last,&record);
   else *o->Records.Last++=record;
  }
 }
 o->Frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();o->Current=0;
 game_stl::Vector<std::uint32_t> ids={nullptr,nullptr,nullptr};
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 0x1405d8268: rcx=mode, no other defined arguments.
 void* manager=Slot_YN<void*(*)(void*)>(mode,71)(mode);
 if(manager) {
  Collect_Matching_Mask_Ids_TZ(manager,o->Mask,&ids);
  for(std::uint32_t i=0;i<o->Records.size();++i) {
   auto relative=i>=o->Current?i-o->Current:static_cast<std::uint32_t>(o->Records.size())-o->Current+i;
   auto start=static_cast<std::int32_t>(static_cast<std::uint32_t>(o->Interval)*relative+static_cast<std::uint32_t>(o->Frame));
   Build_Swept_Bounds_YD(o->Records.First[i],start,static_cast<std::int32_t>(static_cast<std::uint32_t>(start)+static_cast<std::uint32_t>(o->Interval)),&ids,0.0f,nullptr);
  }
  o->Dirty=0;
 }
 if(ids.First)game_stl::Free_Storage(&ids);
}
REIMPL_REPLACE(0x1405d8140,leaf::Reset_Swept_Bounds_YN);
std::uintptr_t Start_Game_Mode_YN(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* m=static_cast<Mode_Start_YN*>(self);m->Active=1;m->State=0;
 // signature from call site 0x14035cb2c: rcx=self, untouched entry rdx/r8/r9.
 if(Slot_YN<std::uint8_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(self,30)(self,pass_rdx,pass_r8,pass_r9)==1) {
  m->Tree=engine::modes::fog::Replace(m->Tree);
 }
 void* registry=engine::ai::Get_The_AI();
 leaf_ei::Notify_Mode_Start(registry,self);
 leaf::Set_Target_And_Refresh_Flags_Entry(engine::ui::Modal_State(),self);
 m->Ready=1;
 if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1)for(std::int32_t i=0;i<Player_Count_YN();++i) {
  void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
  if(player)Set_Technology_Level_YD(player,1,0,0);
 }
 auto callback=*engine::simulation::Auto_Resolve_Field<std::uintptr_t(*)(),0x18>();
 // signature from call site 0x14035cbf9: no argument register has a defined value after the preceding calls.
 return callback?callback():0;
}
REIMPL_REPLACE(0x14035cb10,leaf::Start_Game_Mode_YN);
}

namespace {
struct Motion_Object_YN { std::uint8_t Pad[0x78]; float Position[3]; float Rotation[3]; float Desired_Rotation[3]; std::uint8_t Pad9C[0x305]; std::uint8_t Flags; };
static_assert(offsetof(Motion_Object_YN,Position)==0x78);
static_assert(offsetof(Motion_Object_YN,Rotation)==0x84);
static_assert(offsetof(Motion_Object_YN,Desired_Rotation)==0x90);
static_assert(offsetof(Motion_Object_YN,Flags)==0x3a1);
struct Loco_State_YN { std::uint8_t Pad[0xec]; std::uint32_t State[2]; std::uint8_t PadF4[0x1bf]; std::uint8_t Blocked; };
static_assert(offsetof(Loco_State_YN,State)==0xec);
static_assert(offsetof(Loco_State_YN,Blocked)==0x2b3);
struct Queued_Path_YN { std::uint8_t Pad[0x18]; std::uint8_t* First; std::uint8_t* Last; std::uint8_t Pad28[0x38]; std::int32_t Current; std::uint8_t Pad64[9]; std::uint8_t Active; };
static_assert(offsetof(Queued_Path_YN,First)==0x18);
static_assert(offsetof(Queued_Path_YN,Last)==0x20);
static_assert(offsetof(Queued_Path_YN,Current)==0x60);
static_assert(offsetof(Queued_Path_YN,Active)==0x6d);
struct Animation_Mode_YN {std::uint8_t Pad[0x30];std::uint8_t Mode;};
static_assert(offsetof(Animation_Mode_YN,Mode)==0x30);
struct Rotation_Ability_YN { void** Vtable; std::uint8_t Pad08[0x170]; float Chance; std::uint8_t Pad17C[0x14]; std::int32_t Group; std::uint32_t Speed_Bits; std::uint32_t Animation; float Extent; std::uint8_t Pad1A0[8]; float Duration; std::uint8_t Reverse; };
static_assert(offsetof(Rotation_Ability_YN,Chance)==0x178);
static_assert(offsetof(Rotation_Ability_YN,Group)==0x190);
static_assert(offsetof(Rotation_Ability_YN,Speed_Bits)==0x194);
static_assert(offsetof(Rotation_Ability_YN,Animation)==0x198);
static_assert(offsetof(Rotation_Ability_YN,Extent)==0x19c);
static_assert(offsetof(Rotation_Ability_YN,Duration)==0x1a8);
static_assert(offsetof(Rotation_Ability_YN,Reverse)==0x1ac);
struct Rotation_Combat_YN {std::uint8_t Pad[0x212];std::uint16_t Active;float Rate;float Angle;};
static_assert(offsetof(Rotation_Combat_YN,Active)==0x212);
static_assert(offsetof(Rotation_Combat_YN,Rate)==0x214);
static_assert(offsetof(Rotation_Combat_YN,Angle)==0x218);
struct Bone_Ability_YN {std::uint8_t Pad[0x17c];float Cooldown;float Range_Mode;std::uint8_t Pad184[0x64];float Range;};
static_assert(offsetof(Bone_Ability_YN,Cooldown)==0x17c);
static_assert(offsetof(Bone_Ability_YN,Range_Mode)==0x180);
static_assert(offsetof(Bone_Ability_YN,Range)==0x1e8);
struct Bone_Combat_YN {std::uint8_t Pad[0x1a8];std::uint8_t Textures[0x18];std::uint8_t Targets[0x18];std::uint8_t Sources[0x18];std::uint8_t Effects[0x18];std::uint8_t Pad208[0x188];std::int32_t Timer;std::int32_t Other_Timer;};
static_assert(offsetof(Bone_Combat_YN,Textures)==0x1a8);
static_assert(offsetof(Bone_Combat_YN,Targets)==0x1c0);
static_assert(offsetof(Bone_Combat_YN,Sources)==0x1d8);
static_assert(offsetof(Bone_Combat_YN,Effects)==0x1f0);
static_assert(offsetof(Bone_Combat_YN,Timer)==0x390);
static_assert(offsetof(Bone_Combat_YN,Other_Timer)==0x394);
}
namespace leaf {
bool Advance_Locomotor_State_YN(void* self,std::uint32_t* status) {
 auto* owner=static_cast<Owner_YN*>(self);auto* loco=owner->Object->Locomotor;
 if(!loco){*status=0x80650001;return true;}
 auto* state=reinterpret_cast<Loco_State_YN*>(loco);state->State[0]=0;state->State[1]=0;
 auto* path=static_cast<Queued_Path_YN*>(collision::Collision_Last_Ticket(loco));
 if(path && path->Active) {
  if(path->Current+2==static_cast<std::int32_t>((path->Last-path->First)/0x34)) {
   float edge[4];
   behaviors::Locomotor_Path_Bisector(path,edge,owner->Object);
   auto* motion=reinterpret_cast<Motion_Object_YN*>(owner->Object);
   if(edge[2]*(motion->Position[0]-edge[0])+edge[3]*(motion->Position[1]-edge[1])>-5.0f)Advance_Progress_SG(path);
  }
  if(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) { tiny::Set_Dword_Field<0x48>(loco,0);return true; }
  const float turn=Scaled_Field_38C_By_Mode(owner->Object->Type);
  auto* motion=reinterpret_cast<Motion_Object_YN*>(owner->Object);
  float desired[3]={motion->Desired_Rotation[0],motion->Desired_Rotation[1],motion->Desired_Rotation[2]};
  float heading[3]; Compute_Current_Path_Heading_UR(self,heading,0);
  if(heading[0]!=1e18f || heading[1]!=1e18f || heading[2]!=1e18f) {
   float delta[4];Subtract_Euler_Once_CE(heading,delta,desired);
   float angle=::Wrap_Degrees_180(delta[2]);
   float limit=10.0f;
   auto* current=static_cast<Path_YN*>(collision::Collision_Last_Ticket(owner->Object->Locomotor));
   if(current && (current->Kind==3 || static_cast<Path_Point_YN*>(Gated_Pointer_Element_QF(current,current->Current))->Speed==0.0f) && !(turn>10.0f))limit=turn;
   const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(angle)));
   if(absolute>limit) {tiny::Set_Dword_Field<0x48>(loco,0xf);return false;}
  }
  loco->Pop_Last_Queued_Element(owner->Object);
 }
 auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(owner->Object));
 if(!reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(group) && !(reinterpret_cast<Motion_Object_YN*>(owner->Object)->Flags&2) && !state->Blocked) {
  auto* type=reinterpret_cast<Animation_Mode_YN*>(owner->Object->Type);
  group=Get_Dominant_Relation_WC(owner->Object);
  Change_Object_Animation_YF(owner->Object,group,0,type->Mode,(0.03333f*15.0f),1.0f,0,0,0,0);
 }
 tiny::Set_Dword_Field<0x48>(loco,0x16);return true;
}
REIMPL_REPLACE(0x14061fc30,leaf::Advance_Locomotor_State_YN);
bool Apply_Rotation_Ability_YN(void* self,void* object,void* target) {
 // signature from call site 0x1406eec61: rcx=self, untouched entry rdx/r8.
 if(!Slot_YN<bool(*)(void*,void*,void*)>(self,5)(self,object,target))return false;
 // signature from call sites 0x1406eec77/85: rcx+edx, then rcx only (rdx is vtable scratch).
 void* loco=Slot_YN<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
 if(loco && Slot_YN<bool(*)(void*)>(loco,53)(loco))return false;
 auto* o=static_cast<Object_YN*>(object);auto* c=reinterpret_cast<Rotation_Combat_YN*>(o->Combat);if(!c || static_cast<std::uint8_t>(c->Active)==1)return false;
 auto state=gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));
 auto variant= ::gameobject::Object_Animation_State(object);
 if(state==5 && variant!=2)return false;
 if(!Check_Target_With_Script_Override(self,object,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr))return false;
 auto* a=static_cast<Rotation_Ability_YN*>(self);if(a->Chance==0.0f)return false;
 if(leaf_h::Random_Unit()>a->Chance)return false;
 float direction[4];float delta[4];
 Direction_To_Euler_BV(direction,reinterpret_cast<Motion_Object_YN*>(object)->Position,reinterpret_cast<Motion_Object_YN*>(target)->Position);
 Subtract_Euler_Once_CE(direction,delta,reinterpret_cast<Motion_Object_YN*>(object)->Rotation);
 if(std::fabs(delta[2])>15.0f)return false;
 Count_Selected_Behaviors_PU(object,1,1);
 float speed;std::memcpy(&speed,&a->Speed_Bits,4);
 Change_Object_Animation_YF(object,a->Group,a->Animation,0,0.2f,speed,0,0,0,0);
 Apply_Effect_To_Two_Objects_CG(self,object,target);c->Active=1;
 // Original computes the rate before calling slot 3 and rereads extent after it.
 if(a->Duration>0.0f) {
  float rate=((a->Extent/a->Duration)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()))*speed;
  // signature from call site 0x1406eee3e: rcx=self only.
  auto count=Slot_YN<std::int32_t(*)(void*)>(self,3)(self);
  struct Reverse_YN {std::uint8_t Pad[0x1b0];std::uint8_t Value;};static_assert(offsetof(Reverse_YN,Value)==0x1b0);
  const float half=a->Extent/2.0f;rate=static_cast<float>(count)*rate;
  if(static_cast<Reverse_YN*>(self)->Value==1){rate=-rate;c->Angle=half;}else c->Angle=-half;
  c->Rate=rate;
 }else {c->Angle=-(a->Extent/2.0f);c->Rate=a->Extent;}
 return true;
}
REIMPL_REPLACE(0x1406eec40,leaf::Apply_Rotation_Ability_YN);
bool Apply_Bone_Ability_YN(void* self,void* object,void* target) {
 auto* a=static_cast<Bone_Ability_YN*>(self);auto* o=static_cast<Object_YN*>(object);
 if(a->Range_Mode==0.0f && o->Movement && ::leaf::Ratio_110_At_Most_Limit_Entry(o->Movement))return false;
 if(target && a->Range_Mode>0.0f) {
  auto* from=reinterpret_cast<Motion_Object_YN*>(object);auto* to=reinterpret_cast<Motion_Object_YN*>(target);
  float x=from->Position[0]-to->Position[0],y=from->Position[1]-to->Position[1];
  float distance=foundation::Square_Root(x*x+y*y);
  if(distance-collision::Collision_Object_Radius(target)>a->Range)return false;
 }
 auto* c=reinterpret_cast<Bone_Combat_YN*>(o->Combat);if(!c || c->Timer>0 || c->Other_Timer>0)return false;
 foundation::free_dynamic_vector_storage(c->Sources);foundation::free_dynamic_vector_storage(c->Effects);foundation::free_dynamic_vector_storage(c->Targets);Tidy_Texture_References_OU(c->Textures);
 if(!static_cast<std::uint8_t>(Select_Ability_Targets_WN(self,object,target)))return false;
 Refresh_Object_Then_Forward(object);
 auto* type=reinterpret_cast<Animation_Mode_YN*>(o->Type);auto group=Get_Dominant_Relation_WC(object);
 Change_Object_Animation_YF(object,group,0,type->Mode,0.0f,1.0f,0,0,0,0);
 if(a->Range_Mode==0.0f)Count_Selected_Behaviors_PU(object,1,1);
 Attach_Bone_Effects_TJ(self,object,c);Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x45);
 c->Timer=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*a->Cooldown);return true;
}
REIMPL_REPLACE(0x14071ad50,leaf::Apply_Bone_Ability_YN);
}

namespace {
// These dialog literals were copied directly into a 32-byte allocation by the original.
void Dialog_String_YN(game_stl::String* text,std::uintptr_t va,std::uint64_t length) {
 text->Pointer=static_cast<char*>(game_stl::Game_New(0x20));text->Size=length;text->Capacity=0x1f;
 std::memcpy(text->Pointer,(engine::saves::Dialog_Text(va)?engine::saves::Dialog_Text(va):reimpl::at<char>(va)),static_cast<std::size_t>(length+1));
}
struct Inspection_YN { std::uint8_t Data[0x1a8]; };
static_assert(sizeof(Inspection_YN)==0x1a8);
void Ref_Assign_YN(void** destination,void* value) {
 if(*destination==value)return;
 // signature from call sites 0x14010a4ee/503/528/53d: rcx only, AddRef/Release slots.
 if(*destination)Slot_YN<void(*)(void*)>(*destination,1)(*destination);
 *destination=value;if(value)Slot_YN<void(*)(void*)>(value,0)(value);
}
}
namespace leaf {
void Open_Load_Game_Dialog_YN(std::uint8_t mode) {
 void* ui=engine::ui::Primary_GUI_Field<void,0>();
 if(engine::saves::Load_Dialog().Active==1 && engine::ui::Find_Visible_Dialog_By_Id(ui,engine::saves::Load_Dialog().Dialog))return;
 game_stl::String text;
 Dialog_String_YN(&text,0x1408153b8,0x14);
 engine::saves::Load_Dialog().Dialog=Create_Named_Dialog_UZ(ui,&text,reinterpret_cast<void*>(&leaf::Handle_Load_Dialog_ACV),0,1,1.0f,1);
 game_stl::Tidy(&text);
 Dialog_String_YN(&text,0x1407ffb28,0x17);
 Set_Gadget_Visible_NY(ui,engine::saves::Load_Dialog().Dialog,reinterpret_cast<const std::string*>(&text),0);game_stl::Tidy(&text);
 engine::saves::Load_Dialog().Confirmation=0;engine::saves::Load_Dialog().Recordings=0;
 Dialog_String_YN(&text,0x1408153d0,0x14);
 Dispatch_Gadget_Flag22_BS(ui,engine::saves::Load_Dialog().Dialog,reinterpret_cast<const std::string*>(&text),engine::saves::Load_Dialog().Recordings);game_stl::Tidy(&text);
 engine::ui::Set_Dialog_Dirty(ui,engine::saves::Load_Dialog().Dialog,1);
 if(!engine::saves::Recordings_Available()) {
  Dialog_String_YN(&text,0x1408153d0,0x14);Set_Gadget_Visible_NY(ui,engine::saves::Load_Dialog().Dialog,reinterpret_cast<const std::string*>(&text),0);game_stl::Tidy(&text);
 }
 Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());Refresh_Save_Game_List_YB();
 engine::saves::Load_Dialog().From_Menu=mode;engine::saves::Load_Dialog().Active=1;
}
REIMPL_REPLACE(0x1400bbf20,leaf::Open_Load_Game_Dialog_YN);
void Refresh_Object_Inspection_YN() {
 *reimpl::at<std::int32_t>(0x140a62364)=0;*reimpl::at<std::uint8_t>(0x140a62368)=0;
 Ref_Assign_YN(reimpl::at<void*>(0x140a62550),engine::graphics::Create_Render_Target(0x80,0x80));
 Ref_Assign_YN(reimpl::at<void*>(0x140a62388),engine::graphics::Create_Depth_Buffer(0x80,0x80));
 auto* records=reimpl::at<game_stl::Vector<Inspection_YN>>(0x140a62538);
 auto* end=records->Last;
 for(auto* item=records->First;item!=end;++item)Destroy_Inspection_Record_OK(item);
 records->Last=records->First;
 auto* objects=reimpl::at<game_stl::Vector<void*>>(0x140a62370);
 const auto count=static_cast<std::int32_t>(objects->Last-objects->First);
 for(std::int32_t i=0;i<count;++i) {
  void* object=objects->First[i];Inspection_YN item;Construct_String_Tree_Owner_MY(&item);
  if(records->Last==records->End)Insert_Inspection_Record_YE(records,records->Last,&item);
  else {Copy_Effect_Description_XU(records->Last,&item);++records->Last;}
  const auto index=static_cast<std::int32_t>(records->Last-records->First)-1;
  Create_Object_Preview_UZ(object,records->First+index);
  switch(*reimpl::at<std::int32_t>(0x140a62360)) {
   case 0:Gather_Object_Type_Information_TG(object,records->First+index);break;
   case 1:Collect_Trade_Route_Summary_TM(object,records->First+index);break;
   case 2:Collect_Type_Counts_TN(object,records->First+index);break;
  }
  Destroy_Inspection_Record_OK(&item);
 }
 // signature from call sites 0x14010a6f7/714: rcx only (vtable in rdx/rax is scratch).
 auto** texture=reimpl::at<void*>(0x140a62550);if(*texture){Slot_YN<void(*)(void*)>(*texture,1)(*texture);*texture=nullptr;}
 auto** surface=reimpl::at<void*>(0x140a62388);if(*surface){Slot_YN<void(*)(void*)>(*surface,1)(*surface);*surface=nullptr;}
 const bool alternate=*reimpl::at<std::int32_t>(0x140a62364)==1 && *reimpl::at<std::uint8_t>(0x140a62368)!=0;
 Sort_Inspection_Records_VM(records->First,records->Last,records->Last-records->First,reimpl::original<bool(*)(void*,void*)>(alternate?0x14010c1d0:0x14010c050));
 *reimpl::at<std::uint8_t>(0x140a62368)=!(*reimpl::at<std::int32_t>(0x140a62364)==1 && *reimpl::at<std::uint8_t>(0x140a62368));
 *reimpl::at<std::int32_t>(0x140a62364)=1;Sum_Story_Statistics_KU();
}
REIMPL_REPLACE(0x14010a4a0,leaf::Refresh_Object_Inspection_YN);
}

namespace {
void Audition_Text_YN(const char* key,std::uint64_t key_length,std::uintptr_t text_va,std::uint64_t text_length) {
 game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
 leaf::Assign_Wide_Text_TC(&text,reimpl::at<wchar_t>(text_va),text_length);
 game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,key,key_length);
 leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&name),&text);
 game_stl::Tidy(&name);game_stl::Tidy(&text);
}
struct Setup_Mode_YN { void** Vtable;std::uint8_t Pad08[0x10];void* Objects;std::uint8_t Pad20[0x80];std::uint8_t Story[1];};
static_assert(offsetof(Setup_Mode_YN,Objects)==0x18);
static_assert(offsetof(Setup_Mode_YN,Story)==0xa0);
struct Setup_Manager_YN {std::uint8_t Pad[0x68];std::int32_t Count;};
static_assert(offsetof(Setup_Manager_YN,Count)==0x68);
struct Setup_Stage_YN {std::uint8_t Pad[0x20];std::int32_t Span[2];Setup_Mode_YN* Mode;std::uint8_t Active;std::uint8_t Reset_Behaviors;std::uint8_t Pad32[3];std::uint8_t Timed;std::uint8_t Immediate;std::uint8_t Pad37;game_stl::WString Text;game_stl::Vector<game_stl::Vector<void*>> Groups;foundation::IdentityMap Identities;std::uint8_t PadMap[0xc8-0x70-sizeof(foundation::IdentityMap)];game_stl::Vector<void*> Models;};
static_assert(offsetof(Setup_Stage_YN,Span)==0x20);
static_assert(offsetof(Setup_Stage_YN,Mode)==0x28);
static_assert(offsetof(Setup_Stage_YN,Active)==0x30);
static_assert(offsetof(Setup_Stage_YN,Reset_Behaviors)==0x31);
static_assert(offsetof(Setup_Stage_YN,Timed)==0x35);
static_assert(offsetof(Setup_Stage_YN,Immediate)==0x36);
static_assert(offsetof(Setup_Stage_YN,Text)==0x38);
static_assert(offsetof(Setup_Stage_YN,Groups)==0x58);
static_assert(offsetof(Setup_Stage_YN,Identities)==0x70);
static_assert(offsetof(Setup_Stage_YN,Models)==0xc8);
struct Setup_Object_YN {std::uint8_t Pad[0x2b0];void* Linked;};
static_assert(offsetof(Setup_Object_YN,Linked)==0x2b0);
struct Setup_Player_YN {std::uint8_t Pad[0x4c];std::int32_t Index;};
static_assert(offsetof(Setup_Player_YN,Index)==0x4c);
}
namespace leaf {
void Open_Sound_Audition_YN() {
 if(*reimpl::at<std::uint8_t>(0x140a61a90)==1)return;
 *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>()=0;
 void* ui=engine::ui::Primary_GUI_Field<void,0>();game_stl::String text;
 Dialog_String_YN(&text,0x140802a58,0x1c);
 *reimpl::at<std::uint32_t>(0x140a10b98)=Create_Named_Dialog_UZ(ui,&text,reimpl::at<void>(0x140059620),0,1,1.0f,1);game_stl::Tidy(&text);
 Dialog_String_YN(&text,0x1407ffb28,0x17);Set_Gadget_Visible_NY(ui,*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&text),0);game_stl::Tidy(&text);
 constexpr std::uintptr_t radios[]={0x140802a78,0x140802a90,0x140802aa8};constexpr std::uint64_t lengths[]={0x14,0x16,0x17};
 for(int i=0;i<3;++i){Dialog_String_YN(&text,radios[i],lengths[i]);Dispatch_Gadget_Flag21_BS(ui,*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&text),0);game_stl::Tidy(&text);}
 for(int i=0;i<3;++i){Dialog_String_YN(&text,radios[i],lengths[i]);engine::ui::Set_Named_Listbox_Visible_Count(ui,*reimpl::at<std::int32_t>(0x140a10b98),&text,0);game_stl::Tidy(&text);}
 int selected=-1;
 if(*reimpl::at<std::uint8_t>(0x140a10ba0)==1){Populate_Sound_Audition_List_YF();selected=0;}
 else if(*reimpl::at<std::uint8_t>(0x140a61a91)==1){Fill_Music_Event_List_YC();selected=1;}
 else if(*reimpl::at<std::uint8_t>(0x140a61a92)==1){Fill_Speech_Event_List_YC();selected=2;}
 if(selected!=-1){game_stl::Construct_Empty(&text);Assign_String_TA(&text,reimpl::at<char>(radios[selected]),lengths[selected]);Dispatch_Gadget_Flag21_BS(ui,*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&text),1);game_stl::Tidy(&text);}
 Audition_Text_YN(reimpl::at<char>(0x140802ae8),0x14,0x140802ac0,0x12);
 Audition_Text_YN(reimpl::at<char>(0x140802b20),0x18,0x140802b00,0xe);
 Audition_Text_YN(reimpl::at<char>(0x140802b60),0x19,0x140802b40,0xf);
 for(std::int32_t i=0;i<30;++i){char key[128];Format_Narrow_Unbounded_Flagged_IY(key,"IDC_SFXEVENT_SAMPLE%d",i);Audition_Text_YN(key,std::strlen(key),0x1408005e4,1);}
 Refresh_Sample_Counts_CW();*reimpl::at<std::uint8_t>(0x140a61a90)=1;*reimpl::at<std::int32_t>(0x140a10b9c)=-1;
}
REIMPL_REPLACE(0x140058a70,leaf::Open_Sound_Audition_YN);
void Finish_Setup_Stage_YN(void* self) {
 auto* s=static_cast<Setup_Stage_YN*>(self);if(!s->Active)return;
 for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Models.Last-s->Models.First);++i)Update_Model_Animations_RS(s->Models.First[i],static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),0);
 if(!s->Active || !(s->Immediate || (s->Timed && leaf_h::Span_Sum_Within_Global_Limit(reinterpret_cast<const leaf_h::IntSpan*>(s->Span)))))return;
 Clear_Setup_Attachments_PN(self);Finish_Pending_Group_CA(self);Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),self);
 Free_Pointer_Vector_Range_Entry(s->Groups.First,s->Groups.Last);s->Groups.Last=s->Groups.First;foundation::clear_identity_map(&s->Identities);
 if(s->Reset_Behaviors) {
  for(std::int32_t i=0;i<static_cast<Setup_Manager_YN*>(s->Mode->Objects)->Count;++i) {
   void* object=Cached_List_Element_At_Entry(s->Mode->Objects,i);auto* game=static_cast<GameObjectClass*>(object);
   for(std::int32_t j=0;j<gameobject::Get_Byte_288_Signed(game);++j) {
    void* behavior=gameobject::Get_Pointer_Table_Entry(game,static_cast<std::int8_t>(j));bool excluded=false;
    // signature from call sites 0x1403bfcfe..0x1403bfd76: rcx=object, edx=category; r8 sometimes vtable scratch.
    for(auto category:{7u,2u,0x19u,0x36u,0x29u,0x2au,0x2bu})if(behavior==Slot_YN<void*(*)(void*,std::uint32_t)>(object,2)(object,category)){excluded=true;break;}
    // signature from call site 0x1403bfd84: rcx=behavior only.
    if(!excluded)Slot_YN<void(*)(void*)>(behavior,23)(behavior);
   }
   // signature from call site 0x1403bfda3: rcx=mode only.
   if(Slot_YN<std::int32_t(*)(void*)>(s->Mode,28)(s->Mode)==2) {
    void* linked=static_cast<Setup_Object_YN*>(object)->Linked;
    if(linked) { // signature from call sites 0x1403bfdc2/0x1403bfdd0: rcx+edx, then rcx only.
     void* behavior=Slot_YN<void*(*)(void*,std::uint32_t)>(linked,2)(linked,0x16);
     if(behavior)Slot_YN<void(*)(void*)>(behavior,23)(behavior);
    }
   }
  }
  s->Reset_Behaviors=0;
 }
 for(std::int32_t i=0;i<Player_Count_YN();++i) {
  auto* player=static_cast<Setup_Player_YN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
  void* table=Indexed_Element_Or_Null_Entry(s->Mode,player->Index);
  if(table)reimpl::original<void(*)(void*,std::uint8_t)>(0x1404c17f0)(table,0);
 }
 Update_Mode_Visibility_YB(self);
 for(std::int32_t i=0;i<Player_Count_YN();++i) {
  auto* player=static_cast<Setup_Player_YN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
  void* table=Indexed_Element_Or_Null_Entry(s->Mode,player->Index);
  if(table)reimpl::original<void(*)(void*,std::uint8_t)>(0x1404c17f0)(table,1);
 }
 Post_Generic_Story_Trigger_UR(s->Mode->Story,reimpl::at<char>(0x1408676f0));
 s->Text.Size=0;if(s->Text.Capacity>=8)s->Text.Pointer[0]=0;else s->Text.Buffer[0]=0;s->Active=0;
}
REIMPL_REPLACE(0x1403bfba0,leaf::Finish_Setup_Stage_YN);
}

namespace {
struct Victory_Record_YN {std::int32_t Kind;std::int32_t Player;std::int32_t Frames;std::uint32_t Extra[2];std::uint8_t Flag;std::uint8_t Silent;std::uint8_t Pad16[0x1a];};
static_assert(sizeof(Victory_Record_YN)==0x30);
static_assert(offsetof(Victory_Record_YN,Player)==4);
static_assert(offsetof(Victory_Record_YN,Frames)==8);
static_assert(offsetof(Victory_Record_YN,Silent)==0x15);
struct Victory_YN {Setup_Mode_YN* Mode;game_stl::Vector<Victory_Record_YN> Records;std::uint8_t Active;std::uint8_t Pad21[3];std::int32_t Frames;Victory_Record_YN Result;std::uint8_t Pad58[0x20];std::uint8_t Pending;std::uint8_t Defeated;};
static_assert(offsetof(Victory_YN,Records)==8);
static_assert(offsetof(Victory_YN,Active)==0x20);
static_assert(offsetof(Victory_YN,Frames)==0x24);
static_assert(offsetof(Victory_YN,Result)==0x28);
static_assert(offsetof(Victory_YN,Pending)==0x78);
static_assert(offsetof(Victory_YN,Defeated)==0x79);
struct Victory_Player_YN {std::uint8_t Pad[0x4c];std::int32_t Index;std::uint8_t Pad50[0x18];game_stl::String* Faction;};
static_assert(offsetof(Victory_Player_YN,Index)==0x4c);
static_assert(offsetof(Victory_Player_YN,Faction)==0x68);
struct Mesh_Vectors_YN {std::uint8_t Pad[0x34];std::uint32_t Object_Count;std::uint8_t Pad38[8];game_stl::Vector<std::uint32_t> Face_Offsets;game_stl::Vector<std::uint32_t> Vertex_Offsets;};
static_assert(offsetof(Mesh_Vectors_YN,Object_Count)==0x34);
static_assert(offsetof(Mesh_Vectors_YN,Face_Offsets)==0x40);
static_assert(offsetof(Mesh_Vectors_YN,Vertex_Offsets)==0x58);
struct Vertex24_YN {float Position[3];float Normal[3];};
static_assert(sizeof(Vertex24_YN)==0x18);
static_assert(offsetof(Vertex24_YN,Normal)==0xc);
struct Vertex36_YN {float Position[3];float Unknown[3];float Normal[3];};
static_assert(sizeof(Vertex36_YN)==0x24);
static_assert(offsetof(Vertex36_YN,Unknown)==0xc);
static_assert(offsetof(Vertex36_YN,Normal)==0x18);
void Append_Dword_YN(game_stl::Vector<std::uint32_t>* vector,std::uint32_t value) {
 if(vector->Last==vector->End)leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,&value);else *vector->Last++=value;
}
void* Mesh_Array_YN(std::uint64_t count,std::uint64_t stride) {
 const auto bytes=count>std::numeric_limits<std::uint64_t>::max()/stride?std::numeric_limits<std::uint64_t>::max():count*stride;
 return reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes);
}
}
namespace leaf {
bool Begin_Victory_YN(void* self,void* record) {
 auto* v=static_cast<Victory_YN*>(self);auto* r=static_cast<Victory_Record_YN*>(record);
 auto* found=v->Records.First;for(;found!=v->Records.Last;++found)if(found->Kind==r->Kind && found->Player==r->Player)break;
 if(found==v->Records.Last || v->Active==1)return false;
 auto* player=static_cast<Victory_Player_YN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),r->Player));if(!player)return false;
 v->Active=1;Copy_String_Record_UT(&v->Result,r);v->Frames=r->Frames;
 if(engine::development::Background()&&(engine::development::Environment("EAW_FORK_UTAPAU_COMPOUND")=="1"||!engine::development::Environment("EAW_FORK_INTIMIDATION").empty()))
  std::fprintf(stderr,"Fork compound victory: kind=%d player=%d frames=%d\n",r->Kind,r->Player,r->Frames);
 Debug_Printf("VICTORY - Victory type %d, player ID %d (%d), player faction %s, countdown frames = %d\012",v->Result.Kind,v->Result.Player,player->Index,player->Faction->c_str(),r->Frames);
 reimpl::original<void(*)(void*,std::uint8_t)>(0x1402f8c90)(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
 auto kind=static_cast<std::uint32_t>(v->Result.Kind);
 if(kind-0xbu>6 && kind-0x12u>4)return true;
 Post_Object_Key_And_Text_UQ((*engine::modes::Manager_Field<Setup_Mode_YN*,0x38>())->Story,player);
 if(v->Mode!=*engine::modes::Manager_Field<Setup_Mode_YN*,0x38>())return true;
 void* manager=engine::modes::Manager_Field<void,0x0>();
 auto index=leaf::Get_Child_Value_4_Or_Minus_One_O(manager);
 auto other=Lookup_Value08_Or_Minus_One_LE_Entry(manager);if(index==player->Index)index=other;
 void* second=index==-1?nullptr:collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index);
 Queue_Player_Transition_UT(manager,player,second);
 void* local=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());if(!local)return true;
 if(!r->Silent) {
  Play_Arrival_Audio_YD(self,player,local);
  const bool won=player==local || Flag_Table_Is_Clear_For_Entry(player,local);
  const bool lost=!won && collision::Owners_Related(local,player);
  if(won || lost) {
   auto* source=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),(won?"TEXT_WIN_TACTICAL":"TEXT_LOSE_TACTICAL")));
   game_stl::WString text;Copy_Construct_WString(&text,source);
   if(Has_Index_RZ(manager)) {
    source=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),(won?"TEXT_WIN_CORRUPTION_MISSION":"TEXT_LOSE_CORRUPTION_MISSION")));
    if(&text!=source)Assign_Wide_Text_TC(&text,source->c_str(),source->Size);
   }
   // signature from call sites 0x140343e21/ee7: rcx=mode, rdx=player, r8=&text.
   Slot_YN<void(*)(void*,void*,void*)>(v->Mode,77)(v->Mode,player,&text);
   if(won)v->Pending=0;
   game_stl::Tidy(&text);
  }
 }
 if(collision::Owners_Related(local,player) && v->Pending) {v->Pending=0;v->Defeated=1;return false;}
 return true;
}
REIMPL_REPLACE(0x140343b90,leaf::Begin_Victory_YN);
void* Combine_Geometry_YN(void* objects) {
 auto* list=static_cast<game_stl::Vector<void*>*>(objects);
 std::uint32_t vertices=0;std::int32_t indices=0;
 void* memory=game_stl::Game_New(0x110);auto* mesh=memory?static_cast<Mesh_YN*>(Construct_D3d_Mesh_KJ(memory)):nullptr;
 auto* vectors=reinterpret_cast<Mesh_Vectors_YN*>(mesh);void* last=nullptr;
 for(std::uint32_t i=0;i<list->size();++i) {
  last=list->First[i];Add_Offsets_If_Active(last,reinterpret_cast<std::int32_t*>(&vertices),&indices);
  Append_Dword_YN(&vectors->Vertex_Offsets,vertices);Append_Dword_YN(&vectors->Face_Offsets,static_cast<std::uint32_t>(indices/3));
 }
 if(!last || !vertices || !indices) {
  // signature from call site 0x140187add: rcx=mesh, edx=1, deleting destructor at slot 2.
  if(mesh)Slot_YN<void*(*)(void*,std::uint32_t)>(mesh,2)(mesh,1);return nullptr;
 }
 mesh->Vertex_Count=vertices;mesh->Face_Count=indices/3;
 const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(vertices)));
 auto* source=static_cast<Vertex24_YN*>(Mesh_Array_YN(count,0x18));
 if(source)for(std::uint64_t i=0;i<count;++i){source[i].Normal[1]=0;source[i].Normal[2]=0;}
 auto* index_data=static_cast<std::uint16_t*>(Mesh_Array_YN(static_cast<std::uint64_t>(static_cast<std::int64_t>(indices)),2));
 auto* dest=static_cast<Vertex36_YN*>(Mesh_Array_YN(count,0x24));
 if(dest)for(std::uint64_t i=0;i<count;++i){dest[i].Normal[1]=0;dest[i].Normal[2]=0;}
 void* vertex_cursor=source;std::uint16_t* index_cursor=index_data;std::uint32_t base=0;
 for(std::uint32_t i=0;i<list->size();++i)Append_Geometry_KO(list->First[i],&vertex_cursor,&index_cursor,&base);
 vectors->Object_Count=static_cast<std::uint32_t>(list->size());
 for(std::uint32_t i=0;i<vertices;++i) {
  for(int j=0;j<3;++j)dest[i].Position[j]=source[i].Position[j];
  for(int j=0;j<3;++j)dest[i].Unknown[j]=0;
  for(int j=0;j<3;++j)dest[i].Normal[j]=source[i].Normal[j];
 }
 mesh->Format=static_cast<std::uint32_t>(Find_Vertex_Type_Name_OE(model::vertex_format_name_nu2c()));
 mesh->FVF=Vertex_Type_Format_LV(static_cast<std::int32_t>(mesh->Format));mesh->Stride=Vertex_Type_Size_LV(static_cast<std::int32_t>(mesh->Format));
 const auto index_bytes=static_cast<std::uint32_t>(indices)*2u;
 Mesh_Error_YN(Create_Index_Buffer_MG(index_bytes,0,0x65,1,&mesh->Indices));
 void* mapped; // Written by IDirect3DIndexBuffer9::Lock, slot 11.
 Mesh_Error_YN(mesh->Indices->Lock(0,index_bytes,&mapped,0));void* mapped_indices=mapped;
 Mesh_Error_YN(static_cast<std::int32_t>(Create_Vertex_Buffer_MF(mesh->Vertex_Count*mesh->Stride,0,mesh->FVF,1,&mesh->Vertices)));
 const auto lock=mesh->Vertices->Lock(0,mesh->Vertex_Count*mesh->Stride,&mapped,0);Mesh_Error_YN(lock);
 std::memcpy(mapped_indices,index_data,static_cast<std::size_t>(static_cast<std::int64_t>(indices)*2));
 std::memcpy(mapped,dest,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(mesh->Vertex_Count*mesh->Stride))));
 mesh->Indices->Unlock();Mesh_Error_YN(lock); // Original checks vertex Lock's result here.
 Mesh_Error_YN(mesh->Vertices->Unlock());Read_Mesh_Buffers_UC(mesh);
 game_stl::Game_Delete(source,0);game_stl::Game_Delete(index_data,0);game_stl::Game_Delete(dest,0);return mesh;
}
REIMPL_REPLACE(0x140187650,leaf::Combine_Geometry_YN);
}

namespace {
struct Shield_State_YN {std::uint8_t Pad[8];std::int32_t State;std::uint8_t Mode;std::uint8_t Pad0D[3];std::int32_t Frame;};
static_assert(offsetof(Shield_State_YN,State)==8);
static_assert(offsetof(Shield_State_YN,Mode)==0xc);
static_assert(offsetof(Shield_State_YN,Frame)==0x10);
struct Shield_Node_YN {void* Behavior;std::uint8_t Pad08[8];Shield_Node_YN* Next;};
static_assert(offsetof(Shield_Node_YN,Behavior)==0);
static_assert(offsetof(Shield_Node_YN,Next)==0x10);
struct Shield_Object_YN {std::uint8_t Pad[0x30];Shield_Node_YN* Behaviors;std::uint8_t Pad38[0x20];std::int32_t Owner;std::uint8_t Pad5C[0x16c];Shield_State_YN* Shield;std::uint8_t Pad1D0[0xc8];void* Type;void* Loco;};
static_assert(offsetof(Shield_Object_YN,Behaviors)==0x30);
static_assert(offsetof(Shield_Object_YN,Owner)==0x58);
static_assert(offsetof(Shield_Object_YN,Shield)==0x1c8);
static_assert(offsetof(Shield_Object_YN,Type)==0x298);
static_assert(offsetof(Shield_Object_YN,Loco)==0x2a0);
struct Shield_Type_YN {std::uint8_t Pad[0xde4];std::int32_t Up_Animation;std::int32_t Down_Animation;std::uint8_t PadDEC[0x644];void* Sound;std::uint8_t Pad1438[0xd9c];float Color[4];float Alternate_Color[4];};
static_assert(offsetof(Shield_Type_YN,Up_Animation)==0xde4);
static_assert(offsetof(Shield_Type_YN,Down_Animation)==0xde8);
static_assert(offsetof(Shield_Type_YN,Sound)==0x1430);
static_assert(offsetof(Shield_Type_YN,Color)==0x21d4);
static_assert(offsetof(Shield_Type_YN,Alternate_Color)==0x21e4);
struct Shield_Faction_YN {std::uint8_t Pad[0x2398];void* Up_Friendly;std::uint8_t Pad23A0[8];void* Up_Enemy;std::uint8_t Pad23B0[8];void* Down_Friendly;std::uint8_t Pad23C0[8];void* Down_Enemy;};
static_assert(offsetof(Shield_Faction_YN,Up_Friendly)==0x2398);
static_assert(offsetof(Shield_Faction_YN,Up_Enemy)==0x23a8);
static_assert(offsetof(Shield_Faction_YN,Down_Friendly)==0x23b8);
static_assert(offsetof(Shield_Faction_YN,Down_Enemy)==0x23c8);
struct Shield_Player_YN {std::uint8_t Pad[0x68];Shield_Faction_YN* Faction;};
static_assert(offsetof(Shield_Player_YN,Faction)==0x68);
struct Shield_Sound_YN {std::uint8_t Pad[0xbc];float On;float Off;};
static_assert(offsetof(Shield_Sound_YN,On)==0xbc);
static_assert(offsetof(Shield_Sound_YN,Off)==0xc0);
struct Shield_Loco_YN {std::uint8_t Pad[0xa8];std::int32_t Bone;};
static_assert(offsetof(Shield_Loco_YN,Bone)==0xa8);
struct Shield_Bone_YN {std::uint8_t Pad[0x30];std::uint8_t Flags;std::uint8_t Pad31[0x8f];std::uint32_t State;};
static_assert(offsetof(Shield_Bone_YN,Flags)==0x30);
static_assert(offsetof(Shield_Bone_YN,State)==0xc0);
}
namespace leaf {
void Set_Shield_State_YN(void* self,void* object,std::uint8_t enabled,std::uint8_t mode,std::uint8_t force) {
 if(!object)return;auto* o=static_cast<Shield_Object_YN*>(object);auto* shield=o->Shield;if(!shield)return;
 const auto state=static_cast<std::int32_t>((enabled^1)+1);
 bool changed=true;
 if(!force && state==shield->State) {if(mode==shield->Mode)return;changed=false;}
 if(!force && enabled && shield->State==2) {
  const auto elapsed=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-static_cast<std::uint32_t>(shield->Frame));
  if(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())**engine::config::Game_Constants_Field<float,0x1189c>()>static_cast<float>(elapsed))return;
 }
 auto* type=static_cast<Shield_Type_YN*>(o->Type);auto* sound=static_cast<Shield_Sound_YN*>(type->Sound);
 if((state==2 && shield->State==1) || (state==1 && shield->State==2)) {
  const auto player=leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>());
  auto* faction=static_cast<Shield_Player_YN*>(leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>()))->Faction;
  if(faction) {
   bool friendly=o->Owner==player || Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uint32_t>(player),0)==1;
   bool enemy=!friendly && Relate_Related_Owner_Pair_Entry(object,static_cast<std::uint32_t>(player),0)==1;
   void* event=nullptr;
   if(friendly)event=state==2?faction->Up_Friendly:faction->Down_Friendly;
   else if(enemy)event=state==2?faction->Up_Enemy:faction->Down_Enemy;
   if(event)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
  }
  if(sound) {
   if(state==2)Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,sound->Off);
   else Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,sound->On,0);
  }
 }
 o->Shield->State=state;o->Shield->Mode=mode;
 std::uint32_t bone_state=enabled==1?(mode==1?4u:2u):0u;
 if(o->Loco) {
  auto bone=reinterpret_cast<Shield_Loco_YN*>(o->Loco)->Bone;
  if(bone!=-1) {
   void* model=game::Get_Hierarchy_Model(o->Loco);
   if(model) {
    auto* entry=static_cast<Shield_Bone_YN*>(Pair16_Value_At(model,bone));
    if(entry){entry->State=bone_state;entry->Flags=state==2?entry->Flags&0x7f:entry->Flags|0x80;alHModel_Update_Bounds_PH(model);entry->Flags=static_cast<std::uint8_t>((entry->Flags&0xfe)|(state!=1));}
    const auto index=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,"shield_cone"));
    if(index>=0) {entry=static_cast<Shield_Bone_YN*>(Pair16_Value_At(model,index));if(entry){entry->Flags&=0xfe;entry->Flags=static_cast<std::uint8_t>(entry->Flags|(state!=1));}}
   }
  }
 }
 void* bounds=GameObject_Get_Bounds_PA(object);
 for(auto* node=o->Behaviors;node;node=node->Next) {
  // signature from call site 0x14056b88c: rcx=behavior, rdx=node, r8=bounds (r9 vtable scratch).
  Slot_YN<void(*)(void*,void*,void*)>(node->Behavior,4)(node->Behavior,node,bounds);
 }
 type=static_cast<Shield_Type_YN*>(o->Type);auto up=type->Up_Animation,down=type->Down_Animation;
 if(up!=-1 && down!=-1) {
  std::int32_t repeats=0;auto current=gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));
  if((enabled==1 && current==down) || (enabled!=1 && current==up))repeats=Round_Float_To_Int(::gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object)));
  Change_Object_Animation_YF(object,enabled==1?up:down,0xffff,1,0.0f,1.0f,repeats,0,0,0);
 }
 type=static_cast<Shield_Type_YN*>(o->Type);float color[4];std::memcpy(color,mode==1?type->Alternate_Color:type->Color,sizeof color);
 Set_Shield_Shader_Color_NV(self,object,color);if(changed)Apply_Circle_Border_ST(self,object);
}
REIMPL_REPLACE(0x14056b540,leaf::Set_Shield_State_YN);
}

namespace {
using Production_Time_YN=engine::production::Estimate_Time;
static_assert(sizeof(Production_Time_YN)==8);
static_assert(offsetof(Production_Time_YN,Used)==0);
static_assert(offsetof(Production_Time_YN,Time)==4);
struct Production_Evaluator_YN {std::uint8_t Pad[0x10];void* Primary;std::uint8_t Pad18[0x1b8];void* Context;};
static_assert(offsetof(Production_Evaluator_YN,Primary)==0x10);
static_assert(offsetof(Production_Evaluator_YN,Context)==0x1d0);
struct Production_Context_YN {std::uint8_t Pad[0x28];void* Player;};
static_assert(offsetof(Production_Context_YN,Player)==0x28);
struct Production_Object_YN {std::uint8_t Pad[0xd0];void* Queue;};
static_assert(offsetof(Production_Object_YN,Queue)==0xd0);
struct Production_Faction_YN {std::uint8_t Pad[0x3b0];float Speed;};
static_assert(offsetof(Production_Faction_YN,Speed)==0x3b0);
struct Production_Player_YN {std::uint8_t Pad[0x68];Production_Faction_YN* Faction;};
static_assert(offsetof(Production_Player_YN,Faction)==0x68);
struct Production_Type_YN {std::uint8_t Pad[0x648];float Speed;std::uint8_t Pad64C[0x220];std::int32_t Level;std::uint8_t Pad870[0xc8];void** Children;std::int32_t Child_Count;std::uint8_t Pad944[0x5c8];std::uint32_t Space;std::uint32_t Ground;};
static_assert(offsetof(Production_Type_YN,Speed)==0x648);
static_assert(offsetof(Production_Type_YN,Level)==0x86c);
static_assert(offsetof(Production_Type_YN,Children)==0x938);
static_assert(offsetof(Production_Type_YN,Child_Count)==0x940);
static_assert(offsetof(Production_Type_YN,Space)==0xf0c);
static_assert(offsetof(Production_Type_YN,Ground)==0xf10);
// signature from call sites 0x140663c07/3deb/3eca/3fa4/3fdd/4008/4021/4053/405f/407c:
// rcx is the perception wrapper; all other registers are volatile call leftovers or vtable scratch.
void* Production_Object_From_Wrapper_YN(void* wrapper){return Slot_YN<void*(*)(void*)>(wrapper,6)(wrapper);}

bool Production_Bit_YN(void* type,std::int32_t bit){return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),bit,-1);}
}
namespace leaf {
float Estimate_Production_Time_YN(void* self,void* types,std::uint32_t category,void* output,std::uint8_t existing) {
 if(category>=6)return 1e18f;
 auto* input=static_cast<game_stl::Vector<void*>*>(types);auto* out=static_cast<game_stl::Vector<void*>*>(output);
 if(out) {
  Resize_Qwords_Zero_TY(out,0);std::uint64_t zero=0;const auto count=input->size();
  if(count<out->size())out->Last=out->First+count;
  else if(count>out->size()) {if(count>out->capacity())Grow_Qwords_Fill_TA(out,count,&zero);else {auto* end=out->First+count;while(out->Last!=end)*out->Last++=nullptr;}}
 }
 if(input->Last==input->First)return 0.0f;
 Refresh_Perception_Cache_YA(self,static_cast<std::int32_t>(category),0);
 // Category vectors start at self+0x18; 24-byte vector stride.
 struct Production_Vectors_YN {game_stl::Vector<void*> Entries[7];};
 static_assert(sizeof(Production_Vectors_YN)==0xa8);
 auto* candidates=&static_cast<Production_Vectors_YN*>(self)->Entries[category+1];
 auto* tables=engine::production::Estimate_Tables();
 for(std::int32_t table=0;table<2;++table) {
  auto* times=tables+table;times->Last=times->First;const auto count=candidates->size();
  Production_Time_YN value;value.Used=0;value.Time=0.0f;
  if(times->capacity()<count){std::uint64_t bits;std::memcpy(&bits,&value,8);Grow_Qword_Copy_SU(times,count,&bits);}
  else for(std::uint64_t i=0;i<count;++i) {times->Last->Used=0;times->Last->Time=0.0f;++times->Last;}
  for(std::int32_t i=0;i<static_cast<std::int32_t>(candidates->size());++i) {
   void* object=Production_Object_From_Wrapper_YN(candidates->First[i]);void* queue=static_cast<Production_Object_YN*>(object)->Queue;
   if(queue) {
    float time;
    if(existing) { // signature from call site 0x140663c2e: rcx=object, edx=6.
     void* behavior=Slot_YN<void*(*)(void*,std::uint32_t)>(object,2)(object,6);time=Sum_Production_Intervals_CA(reinterpret_cast<std::uintptr_t>(behavior),object,table);
    }else time=Sum_Production_Timing_TC(Pointer_Pair_At_38(queue,table),1,nullptr);
    times->First[i].Time=time;
   }
  }
 }
 auto* e=static_cast<Production_Evaluator_YN*>(self);float direct_total=0.0f;
 for(std::int32_t i=0;i<static_cast<std::int32_t>(input->size());++i) {
  auto* type=static_cast<Production_Type_YN*>(input->First[i]);if(!type)continue;
  auto* times=tables+((type->Level>0 && (type->Space>0 || Production_Bit_YN(type,0x5f)))?0:1);
  if(!Production_Bit_YN(type,0x5c) && !Production_Bit_YN(type,0x5b) && !Production_Bit_YN(type,0x5f) && !Production_Bit_YN(type,0x60)) {
   float best=1e18f;std::uint64_t selected=std::numeric_limits<std::uint64_t>::max();
   for(std::int32_t j=0;j<static_cast<std::int32_t>(times->size());++j) {
    void* object=Production_Object_From_Wrapper_YN(candidates->First[j]);
    // signature from call site 0x140663dfc: rcx=object, edx=3.
    void* behavior=Slot_YN<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
    if(!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(behavior),object))continue;
    void* player=static_cast<Production_Context_YN*>(e->Context)->Player;
    if(!Can_Produce_Type_WC(player,type,object,0,1,nullptr,nullptr))continue;
    float cost=times->First[j].Time;float speed;
    if(Production_Bit_YN(type,0x5d)) {
     // Preserve the original null-derived read at +0x648 when the child list is empty.
     auto* child=type->Child_Count>0?static_cast<Production_Type_YN*>(type->Children[1]):nullptr;speed=child->Speed;
    }else speed=type->Speed;
    if(speed>0.0f) {
     const float divisor=(speed*static_cast<Production_Player_YN*>(player)->Faction->Speed)*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
     auto* origin=reinterpret_cast<Motion_Object_YN*>(Production_Object_From_Wrapper_YN(e->Primary));auto* dest=reinterpret_cast<Motion_Object_YN*>(object);
     float y=origin->Position[1]-dest->Position[1],x=origin->Position[0]-dest->Position[0],z=origin->Position[2]-dest->Position[2];
     float distance=foundation::Square_Root((y*y+x*x)+z*z);cost+=distance/divisor;
    }
    const auto level=type->Space?reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8aa0)(behavior,object)-type->Space:reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8b30)(behavior,object)-type->Ground;
    cost*=static_cast<float>(level)**engine::config::Game_Constants_Field<float,0x148c>()+1.0f;
    if(best>cost){best=cost;selected=static_cast<std::uint32_t>(j);}
   }
   if(selected!=std::numeric_limits<std::uint64_t>::max()) {
    times->First[selected].Used=1;auto* record=&times->First[selected];
    void* object=Production_Object_From_Wrapper_YN(candidates->First[selected]);record->Time=Slot2_Child_Or_Scaled_890(type,object)+record->Time;
    if(out) {object=Production_Object_From_Wrapper_YN(candidates->First[selected]);out->First[i]=object;}
   }
  } else {
   if(out)out->First[i]=Production_Object_From_Wrapper_YN(e->Primary);
   void* object=Production_Object_From_Wrapper_YN(*candidates->First);direct_total+=Slot2_Child_Or_Scaled_890(type,object);
   if(candidates->size()!=0) {
    void* wrapper=*candidates->First;void* primary=Production_Object_From_Wrapper_YN(e->Primary);
    object=Production_Object_From_Wrapper_YN(wrapper);
    if(primary==object){times->First->Used=1;auto* record=times->First;object=Production_Object_From_Wrapper_YN(*candidates->First);record->Time=Slot2_Child_Or_Scaled_890(type,object)+record->Time;}
   }
  }
 }
 float maximum=0.0f;
 for(int table=0;table<2;++table)for(std::int32_t i=0;i<static_cast<std::int32_t>(tables[table].size());++i)if(tables[table].First[i].Used) {const float value=tables[table].First[i].Time;maximum=value>maximum?value:maximum;}
 return maximum>direct_total?maximum:direct_total;
}
REIMPL_REPLACE(0x1406639f0,leaf::Estimate_Production_Time_YN);
}

namespace {
// Sound-editor flag set: MSVC tree links and string key, from 1400e60a0.
struct Sound_Node_YN { Sound_Node_YN* Left; Sound_Node_YN* Parent; Sound_Node_YN* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Padding[6]; game_stl::String Key; };
static_assert(offsetof(Sound_Node_YN,Left)==0);
static_assert(offsetof(Sound_Node_YN,Parent)==8);
static_assert(offsetof(Sound_Node_YN,Right)==0x10);
static_assert(offsetof(Sound_Node_YN,Color)==0x18);
static_assert(offsetof(Sound_Node_YN,Nil)==0x19);
static_assert(offsetof(Sound_Node_YN,Key)==0x20);
static_assert(sizeof(Sound_Node_YN)==0x40);
struct Sound_Tree_YN { Sound_Node_YN* Head; std::uint64_t Size; };
static_assert(offsetof(Sound_Tree_YN,Head)==0);
static_assert(offsetof(Sound_Tree_YN,Size)==8);
struct Sound_Location_YN { Sound_Node_YN* Parent; std::uint32_t Side; std::uint32_t Padding; std::uint8_t Duplicate; std::uint8_t Tail[7]; };
static_assert(offsetof(Sound_Location_YN,Parent)==0);
static_assert(offsetof(Sound_Location_YN,Side)==8);
static_assert(offsetof(Sound_Location_YN,Duplicate)==0x10);
int Sound_Compare_YN(const game_stl::String& a,const game_stl::String& b) {
 const auto count=a.Size<b.Size?a.Size:b.Size;
 const int result=std::memcmp(a.c_str(),b.c_str(),static_cast<std::size_t>(count));
 return result!=0?result:(a.Size<b.Size?-1:a.Size>b.Size?1:0);
}
}
namespace leaf {
void Sound_Editor_Event_YN(void* event) {
 auto* e=static_cast<Event_YN*>(event);
 auto* ui=engine::ui::Primary_GUI_Field<void,0>();
 auto& dialog=*reimpl::at<std::int32_t>(0x140a11c88);
 if(!Back_Entry_Has_Id(ui,dialog))return;
 if(e->Kind==0){Close_Speech_State_WK();return;}
 auto named=[&](const char* text,std::size_t length){return e->Name.Size==length&&std::memcmp(e->Name.c_str(),text,length)==0;};
 auto& selected=*reimpl::at<std::int32_t>(0x140a11c8c);
 auto& flagged=*reimpl::at<std::uint8_t>(0x140a62199);
 auto* sound=audio::Primary_Sound_Manager_Field<void,0x0>();
 auto* tree=reimpl::at<Sound_Tree_YN>(0x140a621b0);
 auto lookup=[&](){return static_cast<game_stl::String*>(foundation::Pointer_Vector_50_Element(sound,selected));};
 if(e->Kind==2) {
  Clear_Active_Sfx_UA(sound);Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
  if(named("IDC_VIEW_ALL_RADIO_BUTTON",25)) {*reimpl::at<std::uint8_t>(0x140a11c90)=1;flagged=0;Refresh_SFX_List_YD();selected=-1;Update_Sound_Selection_VE();}
  if(named("IDC_VIEW_FLAGGED_RADIO_BUTTON",29)) {*reimpl::at<std::uint8_t>(0x140a11c90)=0;flagged=1;Refresh_SFX_List_YD();selected=-1;Update_Sound_Selection_VE();}
  return;
 }
 if(e->Kind==10) {
  if(named("IDC_LANGUAGE_LIST",17)) {
   game_stl::WString wide;wide.Pointer=nullptr;wide.Size=0;wide.Capacity=7;
   game_stl::String key;key.Pointer=static_cast<char*>(game_stl::Game_New(32));key.Size=17;key.Capacity=31;
   std::memcpy(key.Pointer,reimpl::at<void>(0x140816db8),18);
   const auto language=Read_Entry_Wide_Text_BP(ui,dialog,reinterpret_cast<const std::string*>(&key),&wide,nullptr,nullptr,nullptr);
   game_stl::Tidy(&key);
   *reimpl::at<std::uint32_t>(0x140a6219c)=language;
   Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a621a8));
   localization::Load_File(*reimpl::at<void*>(0x140a621a8),language,reimpl::at<char>(0x140800a50));
   Populate_Language_List_TF();Refresh_Local_List_UX();game_stl::Tidy(&wide);
  }
  if(named("IDC_SFXID_LIST",14))Update_Sound_Selection_VE();
  if(named("IDC_SAMPLES_LIST",16))Update_Language_Sample_Text_TF();
  return;
 }
 if(e->Kind!=1)return;
 if(named("IDC_CANCEL_BUTTON",17))Close_Speech_State_WK();
 if(named("IDC_SEARCH_BUTTON",17))Search_Sound_List_VH();
 if(named("IDC_FLAG_BUTTON",15)&&selected>=0) {
  game_stl::String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;
  if(auto* source=lookup()) {
   if(&key!=source)Assign_String_TA(&key,source->c_str(),source->Size);
   Sound_Location_YN location;
   auto* found=static_cast<Sound_Location_YN*>(Find_Tree_Hint_QI(tree,&location,tree->Head->Left,&key));
   const auto insertion=*found;
   if(!insertion.Duplicate) {
    if(tree->Size==0x3ffffffffffffffull)leaf::Throw_Vector_Too_Long_RZ();
    auto* head=tree->Head;
    auto* node=static_cast<Sound_Node_YN*>(game_stl::Game_New(0x40));
    node->Key.Pointer=nullptr;node->Key.Size=0;node->Key.Capacity=0;
    std::uint64_t capacity=15;
    if(key.Size<16)std::memcpy(node->Key.Buffer,key.c_str(),16);
    else {
     capacity=key.Size|15ull;if(capacity>0x7fffffffffffffffull)capacity=0x7fffffffffffffffull;
     node->Key.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
     std::memcpy(node->Key.Pointer,key.c_str(),static_cast<std::size_t>(key.Size+1));
    }
    node->Key.Size=key.Size;node->Key.Capacity=capacity;
    node->Left=head;node->Parent=head;node->Right=head;node->Color=0;node->Nil=0;
    Insert_Tree_Node_QI(tree,&insertion,node);
   }
   Refresh_SFX_List_YD();game_stl::Tidy(&key);
  }
 }
 if(named("IDC_UNFLAG_BUTTON",17)&&selected>=0) {
  game_stl::String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;
  if(auto* source=lookup()) {
   if(&key!=source)Assign_String_TA(&key,source->c_str(),source->Size);
   auto* bound=tree->Head;auto* walk=bound->Parent;
   while(!walk->Nil){if(Sound_Compare_YN(walk->Key,key)<0)walk=walk->Right;else{bound=walk;walk=walk->Left;}}
   if(!bound->Nil&&Sound_Compare_YN(key,bound->Key)>=0&&bound!=tree->Head) {
    auto* removed=static_cast<Sound_Node_YN*>(Extract_Tree_Node_LH(tree,bound));game_stl::Tidy(&removed->Key);game_stl::Game_Delete(removed,0x40);
    selected=-1;Refresh_SFX_List_YD();Update_Sound_Selection_VE();
   }
   game_stl::Tidy(&key);
  }
 }
 if(named("IDC_CLEAR_BUTTON",16)) {
  auto* head=tree->Head;
  Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(tree),reinterpret_cast<std::uintptr_t>(tree),head->Parent);
  head->Parent=head;head->Left=head;head->Right=head;tree->Size=0;
  if(flagged){selected=-1;Refresh_SFX_List_YD();Update_Sound_Selection_VE();}
 }
 if(named("IDC_PLAYENG_BUTTON",18)&&selected>=0)if(auto* source=lookup())Play_SFX_XT(sound,source,1.0f,0,0);
 if(named("IDC_PLAYLOC_BUTTON",18)&&selected>=0)if(auto* source=lookup()) {
  auto& current=localization::Current_As<std::uint32_t>();const auto saved=current;current=*reimpl::at<std::uint32_t>(0x140a6219c);
  Play_SFX_XT(sound,source,1.0f,0,0);current=saved;
 }
}
REIMPL_REPLACE(0x1400e60a0,leaf::Sound_Editor_Event_YN);
}
