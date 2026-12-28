#include "game/events/hyper_jump.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/land_search.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_aw/leaf_api_aw.hpp"
#include "game/render/startup_targets.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/config/damage.hpp"
#include "game/players/control_source_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/render/scene_root.hpp"
#include "game/render/radar_database.hpp"
#include "game/ui/tooltip.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/gameobject/removal_runtime.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_fa/leaf_api_fa.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/storage.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/text/font_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_water.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
// Recovered leaf group AAA. Original names unknown unless stated otherwise.
#include "core/hook.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>

namespace {
struct Vec_AAA { float X,Y,Z; };
static_assert(sizeof(Vec_AAA)==12);
// GameObjectClass partial layout; accesses in the assigned game-object routines.
struct Type_AAA { std::uint8_t Pad[0x13]; std::uint8_t Hero; std::uint8_t Pad14[0xe4]; game_stl::String Name; std::uint8_t Pad118[0x328]; std::uint32_t Mask; std::uint8_t Pad444[0x30]; float Category; };
static_assert(offsetof(Type_AAA,Hero)==0x13);
static_assert(offsetof(Type_AAA,Name)==0xf8);
static_assert(offsetof(Type_AAA,Mask)==0x440);
static_assert(offsetof(Type_AAA,Category)==0x474);
struct Object_AAA {
 void** Vtable; std::uint8_t Pad08[0x48]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner; float Health;
 std::uint8_t Pad60[0x18]; Vec_AAA Position; Vec_AAA Rotation;
 std::uint8_t Pad90[0x30]; void* Contained;
 std::uint8_t PadC8[0x78]; void* Sale; std::uint8_t Pad148[8]; void* Build;
 std::uint8_t Pad158[0x140]; Type_AAA* Type; void* Model;
 std::uint8_t Pad2A8[0x10]; void* Registry;
 std::uint8_t Pad2C0[0x76]; std::int8_t ContainerFlag; std::int8_t TransportFlag;
 std::uint8_t Pad338[0x10]; std::int8_t TeamFlag; std::uint8_t Pad349[0x22]; std::int8_t SaleFlag;
};
static_assert(offsetof(Object_AAA,Vtable)==0);
static_assert(offsetof(Object_AAA,Id)==0x50);
static_assert(offsetof(Object_AAA,Owner)==0x58);
static_assert(offsetof(Object_AAA,Health)==0x5c);
static_assert(offsetof(Object_AAA,Position)==0x78);
static_assert(offsetof(Object_AAA,Rotation)==0x84);
static_assert(offsetof(Object_AAA,Contained)==0xc0);
static_assert(offsetof(Object_AAA,Sale)==0x140);
static_assert(offsetof(Object_AAA,Build)==0x150);
static_assert(offsetof(Object_AAA,Type)==0x298);
static_assert(offsetof(Object_AAA,Model)==0x2a0);
static_assert(offsetof(Object_AAA,Registry)==0x2b8);
static_assert(offsetof(Object_AAA,ContainerFlag)==0x336);
static_assert(offsetof(Object_AAA,TransportFlag)==0x337);
static_assert(offsetof(Object_AAA,TeamFlag)==0x348);
static_assert(offsetof(Object_AAA,SaleFlag)==0x36b);
struct Plan_Context_AAA { std::uint8_t Pad[0x48]; void* Planner; };
static_assert(offsetof(Plan_Context_AAA,Planner)==0x48);
struct Plan_AAA { std::uint8_t Pad[0x28]; Plan_Context_AAA* Context; std::uint8_t Pad30[0x160]; std::uint8_t Threshold[8]; };
static_assert(offsetof(Plan_AAA,Context)==0x28);
static_assert(offsetof(Plan_AAA,Threshold)==0x190);
struct Altitude_AAA { std::uint8_t Pad[0x7c]; float Height; };
static_assert(offsetof(Altitude_AAA,Height)==0x7c);
struct Projectile_Request_AAA { Object_AAA* Source; std::uint8_t Unwritten[0x10]; std::uint64_t Bone; void* Target; void* Data; std::uint32_t Flags; std::int32_t TargetBone; void* Output; float Category; std::uint32_t Mask; float Scale; std::uint8_t Probe,Result; };
static_assert(offsetof(Projectile_Request_AAA,Source)==0);
static_assert(offsetof(Projectile_Request_AAA,Bone)==0x18);
static_assert(offsetof(Projectile_Request_AAA,Target)==0x20);
static_assert(offsetof(Projectile_Request_AAA,Data)==0x28);
static_assert(offsetof(Projectile_Request_AAA,Flags)==0x30);
static_assert(offsetof(Projectile_Request_AAA,TargetBone)==0x34);
static_assert(offsetof(Projectile_Request_AAA,Output)==0x38);
static_assert(offsetof(Projectile_Request_AAA,Category)==0x40);
static_assert(offsetof(Projectile_Request_AAA,Mask)==0x44);
static_assert(offsetof(Projectile_Request_AAA,Scale)==0x48);
static_assert(offsetof(Projectile_Request_AAA,Probe)==0x4c);
static_assert(offsetof(Projectile_Request_AAA,Result)==0x4d);
// Query record initialized by 0x140673ac0 (highest store +0x48).
struct Path_Query_AAA { std::uint8_t Prefix[0x38]; std::uint8_t Enabled; std::uint8_t Pad39[3]; std::uint32_t Flags,Mask; std::uint8_t Tail[0xc]; };
static_assert(offsetof(Path_Query_AAA,Enabled)==0x38);
static_assert(offsetof(Path_Query_AAA,Flags)==0x3c);
static_assert(offsetof(Path_Query_AAA,Mask)==0x40);
struct Contained_AAA { std::uint8_t Pad[0x10]; Object_AAA** Objects; std::int32_t Count; };
static_assert(offsetof(Contained_AAA,Objects)==0x10);
static_assert(offsetof(Contained_AAA,Count)==0x18);
void* Registry_AAA() { struct Mode { std::uint8_t Pad[0x18]; void* Registry; }; static_assert(offsetof(Mode,Registry)==0x18); return (*engine::modes::Manager_Field<Mode*,0x38>())->Registry; }
// GameObjectClass Query_Interface, slot 2. Signature from call sites
// 0x140431899 / 0x1404318bf / 0x14071a589: rcx receiver, edx selector, rax pointer.
void* Query_AAA(void* object,std::uint32_t kind) { return (*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,kind); }
}
namespace leaf {
std::uint8_t Save_Game_Mode_Bit_AAA(void* self,void* output,std::uint8_t componentOnly) { return Save_Game_Mode_ZV(self,output,componentOnly)&1; }
REIMPL_REPLACE(0x1403baf10,leaf::Save_Game_Mode_Bit_AAA);
std::uint32_t Choose_Context_Plan_AAA(void* self,void* context) { return Choose_Potential_Plan_ZY(static_cast<Plan_AAA*>(self)->Context->Planner,context); }
REIMPL_REPLACE(0x1406b8850,leaf::Choose_Context_Plan_AAA);
bool Meets_Plan_Altitude_AAA(void* self,void* context) {
 auto* s=static_cast<Plan_AAA*>(self);
 if(!(Choose_Potential_Plan_ZY(s->Context->Planner,context)&0xff))return false;
 const float value=reimpl::original<float(*)(void*,float)>(0x140692860)(context,0.0f);
 if(static_cast<double>(value)>0.0 && static_cast<Altitude_AAA*>(context)->Height>value)return false;
 return Meets_Secondary_Threshold_QR(s->Threshold,context);
}
REIMPL_REPLACE(0x1406b8660,leaf::Meets_Plan_Altitude_AAA);
std::uint32_t Probe_Projectile_AAA(void* source,void* target,void* output) {
 Projectile_Request_AAA request; request.Source=static_cast<Object_AAA*>(source);request.Bone=~std::uint64_t{0};request.Data=nullptr;request.Flags=0;request.TargetBone=-1;request.Category=0;
 request.Mask=engine::config::Default_Damage_Hash();request.Scale=0;request.Result=0;
 if(request.Source){request.Category=request.Source->Type->Category;request.Mask=request.Source->Type->Mask;request.Scale=Get_Object_Scale_WI(request.Source->Type,source);}
 request.Target=target;request.Probe=1;request.Output=output;Spawn_Projectile_ZU(&request);return request.Result;
}
REIMPL_REPLACE(0x14054a970,leaf::Probe_Projectile_AAA);
void Find_Separation_Path_AAA(void* first,void* second,float* output) {
 output[0]=0;output[1]=0;output[2]=0;if(!first || !second)return;
 const float a=collision::Collision_Object_Radius(first);const float b=collision::Collision_Object_Radius(second);const float radii=a+b;
 auto& x=static_cast<Object_AAA*>(first)->Position;auto& y=static_cast<Object_AAA*>(second)->Position;
 float dx=x.X-y.X,dy=x.Y-y.Y,dz=x.Z-y.Z;
 float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);float distance=length+radii;
 Path_Query_AAA query;reimpl::original<void*(*)(void*)>(0x140673ac0)(&query);reimpl::original<bool(*)(void*,void*)>(0x14067c9f0)(&query,first);
 query.Enabled=0;query.Mask|=0x10;query.Flags=query.Mask;
 Find_Path_Position_ZQ(reimpl::original<void*(*)()>(0x140508e30)(),&query,distance,output);
}
REIMPL_REPLACE(0x1405c6ba0,leaf::Find_Separation_Path_AAA);
void* Create_Attached_Effect_AAA(void* self,void* type,const char* bone) {
 if(!type)return nullptr;auto* s=static_cast<Object_AAA*>(self);
 void* object=Create_Object_ZI(s->Registry,type,s->Owner,&s->Position,&s->Rotation,0,0);if(!object)return nullptr;
 std::int32_t index=-1;
 if(bone && s->Model && game::Get_Hierarchy_Model(s->Model))index=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(s->Model),bone);
 Vec_AAA zero{0,0,0};Attach_To_Parent_XN(object,self,index==-1?0:static_cast<std::uint32_t>(index),&zero.X);return object;
}
REIMPL_REPLACE(0x14038d230,leaf::Create_Attached_Effect_AAA);
void Remove_Contained_Heroes_AAA(void*,void* object) {
 auto* list=static_cast<Contained_AAA*>(static_cast<Object_AAA*>(object)->Contained);
 for(std::int64_t i=static_cast<std::int32_t>(list->Count-1);i>=0;--i){auto* child=list->Objects[i];
 if(child->ContainerFlag!=-1)Remove_Contained_Heroes_AAA(Query_AAA(child,4),list->Objects[i]);
 else if(child->TransportFlag!=-1)Destroy_Child_Objects_CA(reinterpret_cast<std::uintptr_t>(Query_AAA(child,5)),list->Objects[i],nullptr);
 else if(child->Type->Hero)Hero_Defeated_ZI(child,nullptr);
 Destroy_Object_ZI(list->Objects[i],1);
 }
}
REIMPL_REPLACE(0x140431860,leaf::Remove_Contained_Heroes_AAA);
bool Apply_Plan_Animation_AAA(void* self,void* object,void* target) {
 if(target && !Named_List_Contains_Object_UB(self,object,target))return false;
 Remove_Plan_Effects_ZX(self,object,target);
 // 0x14013b7d0 is the recovered folded return-false stub, with no side effects.
 (+[](void*, void*, void*) -> bool { return ::folded::Return_False(); })(self,object,target);
 struct Record { std::uint8_t Pad[0x1a0]; void* Event; };static_assert(offsetof(Record,Event)==0x1a0);
 auto* record=static_cast<Record*>(Scan_Records_From_Index_Entry(object,0x37));
 if(record && record->Event){Set_Object_Loop_Audio_BU(object,0,record->Event);if(target)Set_Object_Loop_Audio_BU(target,0,record->Event);}
 Set_Model_Animation_State_RO(static_cast<Object_AAA*>(object)->Model,0,0,1,0,1,static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),0);return true;
}
REIMPL_REPLACE(0x140715350,leaf::Apply_Plan_Animation_AAA);
bool Start_Area_Bomb_Plan_AAA(void* self,void* object,void* target) {
 if(!object || !target || !Check_Target_With_Script_Override(self,object,target,nullptr))return false;
 Refresh_Object_Then_Forward(object);auto* s=static_cast<Object_AAA*>(object);Vec_AAA position=static_cast<Object_AAA*>(target)->Position;
 Vec_AAA angle;Direction_To_Euler_BV(&angle,&s->Position,&static_cast<Object_AAA*>(target)->Position);angle.X=0;angle.Y=0;Set_Object_Position_Pair(object,&angle.X);
 Queue_Object_Removal_ZJ(Registry_AAA(),target);
 if(s->TeamFlag==-1)Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x43);
 else {void* team=Query_AAA(object,0x16);for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i){void* member=collision::Interface_Member_At(team,i);if(member)Set_Interface_46_Value(static_cast<GameObjectClass*>(member),0x43);}}
 return Spawn_Area_Bombs_ZU(self,object,&position);
}
REIMPL_REPLACE(0x14071a4d0,leaf::Start_Area_Bomb_Plan_AAA);

// Current adjustment rescales hull, hard points, and shields independently.
void Change_Player_Adjustment_AAA(void* self,std::int32_t value) {
 struct Owner { std::uint8_t Pad[0x28]; void* Player; std::uint8_t Pad30[0x28]; std::int32_t Index; };static_assert(offsetof(Owner,Player)==0x28);static_assert(offsetof(Owner,Index)==0x58);
 struct Player { std::uint8_t Pad[0x4c];std::int32_t Id; };static_assert(offsetof(Player,Id)==0x4c);
 struct Scale { std::uint8_t Pad[0x50];float Hull,Shield; };static_assert(offsetof(Scale,Hull)==0x50);static_assert(offsetof(Scale,Shield)==0x54);
 struct Node {Node* Prev;Node* Next;void* Unknown;void* Member;};static_assert(offsetof(Node,Next)==8);static_assert(offsetof(Node,Member)==0x18);
 struct List {std::uint8_t Pad[8];Node Head;};static_assert(offsetof(List,Head)==8);
 struct HardPoint {std::uint8_t Pad[0x28];float Health;};static_assert(offsetof(HardPoint,Health)==0x28);
 auto* s=static_cast<Owner*>(self);float hull=1,shield=1;
 if(s->Index!=-1){hull=static_cast<Scale*>(Get_Adjustment_KZ(self))->Hull;shield=static_cast<Scale*>(Get_Adjustment_KZ(self))->Shield;}
 s->Index=value;auto* list=static_cast<List*>(Record72_At_Index_Entry(Registry_AAA(),static_cast<Player*>(s->Player)->Id));
 for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next){auto* object=node->Member?reinterpret_cast<Object_AAA*>(static_cast<std::uint8_t*>(node->Member)-0x18):nullptr;if(!object)continue;
 float health=object->Health;auto* scale=static_cast<Scale*>(Get_Adjustment_KZ(self));Set_Object_Health_Clamped(object,health*(scale->Hull/hull));
 for(std::int32_t i=0;i<gameobject::Hardpoint_Count(object);++i){auto* point=static_cast<HardPoint*>(Vector_Element_Or_Null(object,i));if(point && point->Health>0){health=point->Health;scale=static_cast<Scale*>(Get_Adjustment_KZ(self));Set_Clamped_Scalar_0_To_Limit(point,health*(scale->Hull/hull));}}
 float old=Read_Float_FC_Or_Zero(object);scale=static_cast<Scale*>(Get_Adjustment_KZ(self));Set_Object_Shield_ZH(object,old*(scale->Shield/shield));}
}
REIMPL_REPLACE(0x1404b0dc0,leaf::Change_Player_Adjustment_AAA);
void Sell_Tactical_Object_AAA(void*,void* object) {
 if(!object)return;auto* s=static_cast<Object_AAA*>(object);
 struct Sale {std::uint8_t Pad[8];Object_AAA* Parent;};static_assert(offsetof(Sale,Parent)==8);
 struct Build {std::uint8_t Pad[0x2c];std::uint8_t Active;};static_assert(offsetof(Build,Active)==0x2c);
 auto* sale=static_cast<Sale*>(s->Sale);if(!sale)return;if(sale->Parent && sale->Parent->Build && static_cast<Build*>(sale->Parent->Build)->Active)return;
 auto cost=Related_Owner_Cost_NG(s->Type,object);void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner);if(player)Player_Add_Credits_NF(player,static_cast<float>(cost),0);
 struct TypeSound {std::uint8_t Pad[0x1480];void* Event;};static_assert(offsetof(TypeSound,Event)==0x1480);
 if(s->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())){void* event=reinterpret_cast<TypeSound*>(s->Type)->Event;if(event)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0,0,0);}
 struct PlayerType {std::uint8_t Pad[0x68];void* Type;};static_assert(offsetof(PlayerType,Type)==0x68);
 struct Faction {std::uint8_t Pad[0x2668];void* Event;};static_assert(offsetof(Faction,Event)==0x2668);
 void* event=static_cast<Faction*>(static_cast<PlayerType*>(player)->Type)->Event;if(event)Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),event,&s->Position,nullptr,0,0);
 // GameObjectClass slot 2; signature from call site 0x1405249c5 (rcx, edx=0x29; rax pointer).
 if(sale->Parent){void* behavior=Query_AAA(sale->Parent,0x29);if(behavior)Complete_Capture_YN(behavior,sale->Parent,object);}
 if(s->SaleFlag!=-1)::gameobject::Remove_Update_Object(object);
 Debug_Printf_RZ("%s: Sold (tactical) for %d credits.\n",s->Type->Name.c_str(),cost);Destroy_Object_ZI(object,1);
}
REIMPL_REPLACE(0x1405248b0,leaf::Sell_Tactical_Object_AAA);
bool Find_Path_With_Output_AAA(void* self,const void* input,void* output,float padding,float* distance,float* next) {
 engine::pathfinding::Land_Search search(input);
 auto& query=search.Query;
 struct Grid {std::uint8_t Pad[8];std::uint8_t Member[0x13b];std::uint8_t Retry;};static_assert(offsetof(Grid,Member)==8);static_assert(offsetof(Grid,Retry)==0x143);
 auto* s=static_cast<Grid*>(self);s->Retry=0;reimpl::original<void(*)(void*)>(0x14054e720)(output);
 if(!Build_Obstacle_Path_ZR(self,padding,distance,next))return false;
 if(query.Start[0]==query.End[0] && query.Start[1]==query.End[1] && query.Start[2]==query.End[2])return false;
 Reset_Grid_Storage_UY(self);reimpl::original<void(*)(void*,void*)>(0x14001fa90)(output,s->Member);
 if(Find_Terrain_Graph_Path_VE(self,const_cast<void*>(input),output))return true;s->Retry=1;return Find_Terrain_Graph_Path_VE(self,const_cast<void*>(input),output);
}
REIMPL_REPLACE(0x14067b310,leaf::Find_Path_With_Output_AAA);
void Update_Spawn_Animation_AAA(void* self,void* object,void* state) {
 struct State {std::uint8_t Pad[8];std::uint32_t Status;float Time;std::uint32_t Animation;std::uint8_t Pad14[0xc];void* Spawn;float Speed;std::uint8_t Pad2C[4];void* Type;std::uint32_t Transition;std::int32_t Frame;Vec_AAA Offset;float Duration;};
 static_assert(offsetof(State,Status)==8);static_assert(offsetof(State,Time)==0xc);static_assert(offsetof(State,Animation)==0x10);static_assert(offsetof(State,Spawn)==0x20);static_assert(offsetof(State,Speed)==0x28);static_assert(offsetof(State,Type)==0x30);static_assert(offsetof(State,Transition)==0x38);static_assert(offsetof(State,Frame)==0x3c);static_assert(offsetof(State,Offset)==0x40);static_assert(offsetof(State,Duration)==0x4c);
 struct MatrixObject {std::uint8_t Pad[0x248];float Row[3][4];};static_assert(offsetof(MatrixObject,Row)==0x248);
 auto* s=static_cast<State*>(state);auto* o=static_cast<Object_AAA*>(object);
 if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))!=0x2e){Init_Record_3c_Defaults(state);return;}
 if(s->Frame>=0 && gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object))>=static_cast<float>(s->Frame)){
 s->Frame=-1;auto* m=static_cast<MatrixObject*>(object);Vec_AAA pos;pos.X=((m->Row[0][1]*s->Offset.Y+m->Row[0][0]*s->Offset.X)+m->Row[0][2]*s->Offset.Z)+m->Row[0][3];pos.Y=((m->Row[1][1]*s->Offset.Y+m->Row[1][0]*s->Offset.X)+m->Row[1][2]*s->Offset.Z)+m->Row[1][3];pos.Z=((m->Row[2][1]*s->Offset.Y+m->Row[2][0]*s->Offset.X)+m->Row[2][2]*s->Offset.Z)+m->Row[2][3];
 void* spawned=Create_Object_ZI(Registry_AAA(),s->Type,o->Owner,&pos,&o->Rotation,1,0);if(spawned){
 // GameObjectClass slot 2, signature from call site 0x14064031a (rcx, edx=0x34).
 void* behavior=Query_AAA(spawned,0x34);if(!behavior)Destroy_Object_ZI(spawned,1);else {Schedule_Animation_YM(behavior,spawned,s->Animation,s->Duration,s->Transition,s->Speed);s->Spawn=spawned;
 struct Signals {std::uint8_t Pad[0x38];std::uint8_t Signal[8];};static_assert(offsetof(Signals,Signal)==0x38);
 struct Listener {std::uint8_t Pad[0x18];std::uint8_t Member[8];};static_assert(offsetof(Listener,Member)==0x18);
 Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),static_cast<Signals*>(spawned)->Signal,self?static_cast<Listener*>(self)->Member:nullptr,0x28);}}}
 if( ::gameobject::Object_Animation_State(object)==2){s->Status=3;s->Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());Count_Selected_Behaviors_PU(object,0,1);}
}
REIMPL_REPLACE(0x1406401b0,leaf::Update_Spawn_Animation_AAA);

std::uint32_t Update_Proximity_Attacks_AAA(void* self,void* object,std::int32_t frame) {
 struct Data {std::uint8_t Pad[8];std::int32_t Count,Next;};static_assert(offsetof(Data,Count)==8);static_assert(offsetof(Data,Next)==0xc);
 struct Owner {std::uint8_t Pad[0x1d8];Data* State;};static_assert(offsetof(Owner,State)==0x1d8);
 struct Entry {std::uint64_t Key;void* Type;};static_assert(sizeof(Entry)==0x10);static_assert(offsetof(Entry,Type)==8);
 struct Config {std::uint8_t Pad[0x20];float Radius;std::uint8_t Pad24[0xc];float Delay;std::int32_t Maximum;std::uint8_t Pad38[8];Entry* Entries;std::int32_t Count;};
 static_assert(offsetof(Config,Radius)==0x20);static_assert(offsetof(Config,Delay)==0x30);static_assert(offsetof(Config,Maximum)==0x34);static_assert(offsetof(Config,Entries)==0x40);static_assert(offsetof(Config,Count)==0x48);
 struct Behavior {std::uint8_t Pad[0x28];Owner* Object;};static_assert(offsetof(Behavior,Object)==0x28);
 auto* b=static_cast<Behavior*>(self);auto* state=b->Object->State;
 if(state && !Has_Positive_Count_SB(self)){auto* config=static_cast<Config*>(Scan_Records_From_Index_Entry(b->Object,10));if(config){Update_Linked_Render_Transition_ZC(self);if(frame>=state->Next){
 if(state->Count>=config->Maximum){
 // Signature from call site 0x14062b53e: rcx receiver, xmm1 delay loaded at 0x14062b52c; no defined rdx after 0x14062b6f0.
 (*static_cast<void(***)(void*,float)>(self))[24](self,config->Delay);
 }else{++state->Count;state->Next=static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*config->Delay))+static_cast<std::uint32_t>(frame));
 const double radius=static_cast<double>(config->Radius*config->Radius);const Vec_AAA position=static_cast<Object_AAA*>(object)->Position;
 struct Vector {void** Vtable;void** Items;std::int32_t Count;};static_assert(offsetof(Vector,Items)==8);static_assert(offsetof(Vector,Count)==0x10);
 struct Parent {std::uint8_t Pad[0x2b0];Object_AAA* ParentObject;};static_assert(offsetof(Parent,ParentObject)==0x2b0);
 for(std::int32_t i=0;i<config->Count;++i){auto* list=static_cast<Vector*>(Collect_Objects_Of_Type_BQ(Registry_AAA(),config->Entries[i].Type,nullptr));for(std::int32_t j=0;j<list->Count;++j){void* target=list->Items[j];Vec_AAA point=position;double distance=gameobject::Get_Squared_Distance_To_Point(static_cast<GameObjectClass*>(target),&point.X);
 // COMISD / JA skips only ordered greater; NaN follows the attack path.
 if(!(distance>radius)){auto* parent=static_cast<Parent*>(target)->ParentObject;if(parent && parent->TeamFlag!=-1)target=parent;if(Relate_Related_Owner_Pair_Entry(target,static_cast<std::uint32_t>(static_cast<Object_AAA*>(object)->Owner),0))Attack_With_Movement_Group_ZW(self,target,object);}}}
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 }}}}return 0x650000;
}
REIMPL_REPLACE(0x14062b4c0,leaf::Update_Proximity_Attacks_AAA);
void Attach_Death_Effect_AAA(void* self,void* object) {
 static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
 struct Config {std::uint8_t Pad[0x9a];std::uint8_t Random,Animation;std::uint8_t Pad9C[0xcfc];std::int32_t Group;std::uint32_t AnimationId;std::uint8_t PadDA0[0x130];std::int32_t Refresh;std::uint8_t PadED4[0x1334];float Chance;};
 static_assert(offsetof(Config,Random)==0x9a);static_assert(offsetof(Config,Animation)==0x9b);static_assert(offsetof(Config,Group)==0xd98);static_assert(offsetof(Config,AnimationId)==0xd9c);static_assert(offsetof(Config,Refresh)==0xed0);static_assert(offsetof(Config,Chance)==0x2208);
 struct Death {std::uint8_t Pad[0x34];std::uint8_t Flag;};static_assert(offsetof(Death,Flag)==0x34);
 struct Owner {std::uint8_t Pad[0x1d0];Death* Data;};static_assert(offsetof(Owner,Data)==0x1d0);
 auto* s=static_cast<Object_AAA*>(object);auto* type=reinterpret_cast<Config*>(s->Type);auto* data=static_cast<Owner*>(object)->Data;
 std::uint8_t animated=Change_Object_Animation_YF(object,type->Group,type->AnimationId,0,0.5f,1,0,0,0,0);
 auto* current=reinterpret_cast<Config*>(s->Type);if(!current->Animation)animated=1;if(current->Refresh>0)leaf::Update_Damage_Animation_YE(object);
 std::uint8_t flag;std::uint8_t destroy;
 if(data){flag=0;data->Flag=0;if(type->Random){float sample=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0,1);flag=static_cast<std::uint8_t>(type->Chance>=sample);data->Flag=flag;}destroy=flag^1;}
 else {flag=data->Flag;destroy=1;} // Preserve the original null-data dereference at 0x14058ce9a.
 Spawn_Object_Transition_Effects_ZY(self,object,flag!=0);
 auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 if(!Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),player,object,0)){game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x10;name.Capacity=0x1f;std::memcpy(name.Pointer,"DEFAULT_UNIT_DIE",16);name.Pointer[16]=0;Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name),object);game_stl::Tidy(&name);}
 if(!animated && destroy)Destroy_Object_ZI(object,1);
}
REIMPL_REPLACE(0x14058cdb0,leaf::Attach_Death_Effect_AAA);
bool Clear_Pending_Battle_Objects_AAA(void* self) {
 if(!tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))return true;
 if(*engine::camera::Motion_Field<std::int32_t,0x154>()<=180)return false;
 struct Request {std::uint8_t Pad[0x1c];std::int32_t Owner;};static_assert(offsetof(Request,Owner)==0x1c);
 Vec_AAA origin{0,0,0};auto owner=static_cast<Request*>(self)->Owner;
 auto* list=static_cast<game_stl::Vector<void*>*>(Collect_Filtered_Objects_TZ(Registry_AAA(),0x5c,owner,-1,&origin.X,0,0xffffffff));
 if(list){if(list->Last!=list->First){
 struct Flags {std::uint8_t Pad[0x3a0];std::uint8_t Flags;};static_assert(offsetof(Flags,Flags)==0x3a0);
 struct Type {std::uint8_t Pad[0x1e78];void* SpawnType;};static_assert(offsetof(Type,SpawnType)==0x1e78);
 struct Created {std::uint8_t Pad[0xe8];void* Data;};static_assert(offsetof(Created,Data)==0xe8);
 struct Data {std::uint8_t Pad[0x58];std::uint32_t Parent;std::uint8_t Pad5C[0xc];std::uint32_t Mask;};static_assert(offsetof(Data,Parent)==0x58);static_assert(offsetof(Data,Mask)==0x68);
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(list->Last-list->First);++i){if(static_cast<std::uint64_t>(list->Last-list->First)<=i)reimpl::original<void(*)()>(0x140025860)();auto* object=static_cast<Object_AAA*>(list->First[i]);if(object && !(reinterpret_cast<Flags*>(object)->Flags&0x40)){
 void* type=reinterpret_cast<Type*>(object->Type)->SpawnType;if(type){Vec_AAA point;void* position= ::gameobject::Position_With_Type_Offset<void*, void*>(object,&point);void* created=Create_Object_ZI(Registry_AAA(),type,owner,position,&object->Rotation,1,0);if(created && static_cast<Created*>(created)->Data){auto* data=static_cast<Data*>(static_cast<Created*>(created)->Data);data->Parent=object->Id;data=static_cast<Data*>(static_cast<Created*>(created)->Data);data->Mask=static_cast<Type_AAA*>(type)->Mask;}}
 Take_Damage_ZT(object,0,1.0e18f,nullptr,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
 }}
 if(list->First)game_stl::Free_Storage(list);game_stl::Game_Delete(list,0x18);return false;
 }reimpl::original<void*(*)(void*,std::uint32_t)>(0x140532bb0)(list,1);}
 return !tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>());
}
REIMPL_REPLACE(0x140533e30,leaf::Clear_Pending_Battle_Objects_AAA);
void Update_Delayed_Damage_AAA(void* self,void* object) {
 if(!object)return;void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x140700403: rcx mode, EAX mode kind; slot 28.
 std::int32_t kind=mode?(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();if(kind!=1)return;
 struct Data {std::uint8_t Pad[0x208];Object_AAA* Target;std::uint8_t Applied,Active;};static_assert(offsetof(Data,Target)==0x208);static_assert(offsetof(Data,Applied)==0x210);static_assert(offsetof(Data,Active)==0x211);
 struct Owner {std::uint8_t Pad[0x100];Data* State;};static_assert(offsetof(Owner,State)==0x100);
 struct Config {std::uint8_t Pad[0x184];float Base,Multiplier;std::uint32_t Cause;std::int32_t Animation;std::uint8_t Pad194[4];std::int32_t Frame;std::uint8_t Pad19C[4];void* Event;};
 static_assert(offsetof(Config,Base)==0x184);static_assert(offsetof(Config,Multiplier)==0x188);static_assert(offsetof(Config,Cause)==0x18c);static_assert(offsetof(Config,Animation)==0x190);static_assert(offsetof(Config,Frame)==0x198);static_assert(offsetof(Config,Event)==0x1a0);
 struct Type {std::uint8_t Pad[0x30];std::uint8_t Mode;};static_assert(offsetof(Type,Mode)==0x30);
 auto* data=static_cast<Owner*>(object)->State;if(!data || !data->Active)return;auto* c=static_cast<Config*>(self);
 if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))!=c->Animation){auto* type=reinterpret_cast<Type*>(static_cast<Object_AAA*>(object)->Type);auto group=Get_Dominant_Relation_WC(object);Change_Object_Animation_YF(object,group,0,type->Mode,0,1,0,0,0,0);Count_Selected_Behaviors_PU(object,0,1);data->Target=nullptr;data->Applied=0;data->Active=0;return;}
 if( ::gameobject::Object_Animation_State(object)==2){auto* type=reinterpret_cast<Type*>(static_cast<Object_AAA*>(object)->Type);auto group=Get_Dominant_Relation_WC(object);Change_Object_Animation_YF(object,group,0,type->Mode,0,1,0,0,0,0);Count_Selected_Behaviors_PU(object,0,1);if(data->Target){data->Target=nullptr;data->Applied=0;}data->Active=0;return;}
 if(!data->Target || data->Applied || !(gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object))>=static_cast<float>(c->Frame)))return;
 Debug_Printf_RZ("-- Applying damage to target 0x%08X\n",data->Target);auto* target=data->Target;if(target){float speed=Get_Modified_Speed_RJ(target->Type,target);float health=Modified_Player_Value_RH(target->Type,target);Take_Damage_ZT(target,c->Cause,(health+speed)*c->Multiplier+c->Base,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);if(c->Event)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),c->Event,object,0,0);}data->Applied=1;
}
REIMPL_REPLACE(0x1407003d0,leaf::Update_Delayed_Damage_AAA);

void Update_Surface_Effect_AAA(void* self,void* object,float progress,std::int32_t index) {
 struct Frame {std::uint8_t Pad[0xfc];float Alpha;std::uint8_t Tail[8];};static_assert(sizeof(Frame)==0x108);static_assert(offsetof(Frame,Alpha)==0xfc);
 struct State {Object_AAA* Object;std::int32_t Index;std::uint8_t PadC[4];Frame* Frames;std::uint8_t Pad18[0x10];std::uint8_t Failed,Frozen;};static_assert(offsetof(State,Object)==0);static_assert(offsetof(State,Index)==8);static_assert(offsetof(State,Frames)==0x10);static_assert(offsetof(State,Failed)==0x28);static_assert(offsetof(State,Frozen)==0x29);
 struct MatrixObject {std::uint8_t Pad[0x248];float Rows[3][4];};static_assert(offsetof(MatrixObject,Rows)==0x248);
 struct Terrain {std::uint8_t Pad[0x204];std::int32_t Enabled;};static_assert(offsetof(Terrain,Enabled)==0x204);
 struct Render {std::uint8_t Pad[0xd0];void* Particle;};static_assert(offsetof(Render,Particle)==0xd0);
 struct Descriptor {std::uint64_t Id;Descriptor* Parent;};static_assert(offsetof(Descriptor,Parent)==8);
 auto* state=static_cast<State*>(self);
 if(!state->Failed || state->Index!=index){if(!state->Object || state->Index!=index){Create_Surface_Effect_ZX(self,object,index);state->Index=index;state->Failed=state->Object==nullptr;}
 else if(!state->Frozen){auto* matrix=static_cast<MatrixObject*>(object);Vec_AAA position{matrix->Rows[0][3],matrix->Rows[1][3],matrix->Rows[2][3]};Vec_AAA rotation=static_cast<Object_AAA*>(object)->Rotation;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1405ee63d: rcx mode, rdx object, xmm2 progress and r9d index remain entry arguments; RAX pointer (slot 32). Rule 14: xmm1 rotation was stored at 0x1405ee62b, so position 2 uses rdx.
 void* terrainMode=mode?(*static_cast<void*(***)(void*,void*,float,std::int32_t)>(mode))[32](mode,object,progress,index):nullptr;
 if(terrainMode){
 // Signature from call site 0x1405ee652: rcx receiver; rdx is vtable scratch (slot 15).
 void* scene=(*static_cast<void*(***)(void*)>(terrainMode))[15](terrainMode);
 void* terrain=engine::graphics::Scene_Root<void*>(scene);
 if(terrain){float base=Terrain_Bilinear_Height_CE(terrain,position.X,position.Y);float height=Query_Terrain_Height_KU(terrain,&position.X);
 if(static_cast<Terrain*>(terrain)->Enabled && height-0.5f>base){position.Z=height+0.1f;float scale=engine::graphics::Terrain_Water_Alpha(terrain,height-base);
 if(scale!=1 && state->Object->Model){void* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(state->Object->Model));if(render){
 // Signature from call site 0x1405ee704: rcx receiver; rdx vtable scratch; RAX descriptor (slot 4).
 auto* descriptor=(*static_cast<Descriptor*(***)(void*)>(render))[4](render);for(;descriptor;descriptor=descriptor->Parent)if(descriptor==engine::graphics::Emitter_Type<Descriptor>()){float scales[4]{scale,scale,scale,scale};Set_Particle_Transition_YV(static_cast<Render*>(render)->Particle,4,scales,0);break;}
 }}}}}
 Set_Object_Position_Pair(state->Object,&rotation.X);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(state->Object),&position.X,1);
 }}
 void* emitter=Find_Object_Emitter_NY(self);if(emitter){float factor=0;if(!(0>progress))factor=progress<1?progress:1;if(std::isnan(progress))factor=progress;float alpha=state->Frames[state->Index].Alpha;alpha=(1-alpha)*factor+alpha;Set_Particle_Transition_YV(static_cast<Render*>(emitter)->Particle,0,&alpha,0.1f);}
}
REIMPL_REPLACE(0x1405ee570,leaf::Update_Surface_Effect_AAA);
bool Start_Radius_Damage_AAA(void* self,void* object,void* target) {
 // Signature from call site 0x1406fd02a: rcx/rdx/r8 are untouched entry parameters, AL predicate; slot 5.
 if(!(*static_cast<bool(***)(void*,void*,void*)>(self))[5](self,object,target))return false;
 struct Vector {void** Vtable;void** Items;std::int32_t Count;std::uint32_t Capacity;};static_assert(sizeof(Vector)==0x18);static_assert(offsetof(Vector,Items)==8);static_assert(offsetof(Vector,Count)==0x10);static_assert(offsetof(Vector,Capacity)==0x14);
 struct Combat {std::uint8_t Pad[0x1a8];Vector Textures,Targets,Other,More;};static_assert(offsetof(Combat,Textures)==0x1a8);static_assert(offsetof(Combat,Targets)==0x1c0);static_assert(offsetof(Combat,Other)==0x1d8);static_assert(offsetof(Combat,More)==0x1f0);
 struct Owner {std::uint8_t Pad[0xf0];void* Shields;std::uint8_t PadF8[8];Combat* Data;};static_assert(offsetof(Owner,Shields)==0xf0);static_assert(offsetof(Owner,Data)==0x100);
 struct Parent {std::uint8_t Pad[0x2b0];void* ParentObject;};static_assert(offsetof(Parent,ParentObject)==0x2b0);
 struct Flags {std::uint8_t Pad[0x2c0];void* Replacement;std::uint8_t Pad2C8[0xd8];std::uint8_t Flags;};static_assert(offsetof(Flags,Replacement)==0x2c0);static_assert(offsetof(Flags,Flags)==0x3a0);
 auto* owner=static_cast<Owner*>(object);if(owner->Shields && ::leaf::Ratio_110_At_Most_Limit_Entry(owner->Shields))return false;auto* data=owner->Data;if(!data)return false;
 ::foundation::free_dynamic_vector_storage(&data->Other);::foundation::free_dynamic_vector_storage(&data->More);::foundation::free_dynamic_vector_storage(&data->Targets);Tidy_Texture_References_OU(&data->Textures);
 if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))==0x28 &&  ::gameobject::Object_Animation_State(object)!=2)return false;
 void* behavior=Query_AAA(object,1);
 // Signature from call site 0x1406fd0c8: rcx interface, rdx vtable scratch, AL predicate; slot 53.
 if(behavior && (*static_cast<bool(***)(void*)>(behavior))[53](behavior))return false;
 void* resolved=gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(target))?static_cast<Parent*>(target)->ParentObject:target;
 if(!Check_Target_With_Script_Override(self,object,resolved,nullptr) || Check_Target_Exclusion_With_Script_Override(self,object,resolved,nullptr))return false;
 auto* o=static_cast<Object_AAA*>(object);Vec_AAA angle;Direction_To_Euler_BV(&angle,&o->Position,&static_cast<Object_AAA*>(target)->Position);angle.X=0;angle.Y=0;Set_Object_Position_Pair(object,&angle.X);Count_Selected_Behaviors_PU(object,1,1);Change_Object_Animation_YF(object,0x28,0xffff,0,0.1f,1,0,0,0,0);
 // Lightning always includes the selected unit. The radius collector
 // skips its center and counts the initial entry against the target cap.
 foundation::OwnedTrivialVector<void*> targets;
 targets.Append(target);
 Collect_Radius_Targets_WG(self,object,target,targets.Storage());
 auto* items=targets.Vector;
 const std::int32_t count=targets.Count();
 for(std::int32_t i=0;i<count;++i){auto* victim=static_cast<Object_AAA*>(items[i]);if(!victim)continue;Take_Damage_ZT(victim,4,victim->Health,object,nullptr,nullptr,nullptr,0,1,0xffffffff,0,nullptr,0,nullptr);auto* f=reinterpret_cast<Flags*>(victim);void* stored=(f->Flags&0x40) && f->Replacement?f->Replacement:victim;
 auto capacity=static_cast<std::int32_t>(data->Targets.Capacity<<1)>>1;if(data->Targets.Count>=capacity){auto growth=capacity/10;if(growth<10)growth=10;Resize_Pointer_Vector_BV(&data->Targets,static_cast<std::uint32_t>(capacity+growth),0,1);}data->Targets.Items[data->Targets.Count]=stored;++data->Targets.Count;
 }
 Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0xf);
 return true;
}
REIMPL_REPLACE(0x1406fd010,leaf::Start_Radius_Damage_AAA);
void* Damage_Nearby_Enemies_AAA(void*,void* object) {
 if(!object)return nullptr;
 struct Data {std::uint8_t Pad[0xc];float QueryRadius,DamageRadius;std::uint8_t Pad14[0x18];float Damage;Vec_AAA Center;};static_assert(offsetof(Data,QueryRadius)==0xc);static_assert(offsetof(Data,DamageRadius)==0x10);static_assert(offsetof(Data,Damage)==0x2c);static_assert(offsetof(Data,Center)==0x30);
 struct Owner {std::uint8_t Pad[0x228];Data* State;};static_assert(offsetof(Owner,State)==0x228);
 struct Type {std::uint8_t Pad[0x1648];std::uint64_t Category;std::uint8_t Pad1650[0x7a0];std::uint64_t Mask;};static_assert(offsetof(Type,Category)==0x1648);static_assert(offsetof(Type,Mask)==0x1df0);
 struct Flags {std::uint8_t Pad[0x333];std::int8_t Active;std::uint8_t Pad334[6];std::int8_t Dead;std::uint8_t Pad33B[0x65];std::uint8_t Flags;};static_assert(offsetof(Flags,Active)==0x333);static_assert(offsetof(Flags,Dead)==0x33a);static_assert(offsetof(Flags,Flags)==0x3a0);
 struct Player {std::uint8_t Pad[0x4c];std::int32_t Id;};static_assert(offsetof(Player,Id)==0x4c);
 struct Vector {void** Vtable;void** Items;std::int32_t Count;std::uint32_t Capacity;};static_assert(offsetof(Vector,Items)==8);static_assert(offsetof(Vector,Count)==0x10);static_assert(offsetof(Vector,Capacity)==0x14);
 struct Point {std::uint8_t Pad[0x20];void* Type;};static_assert(offsetof(Point,Type)==0x20);
 struct PointType {std::uint8_t Pad[0xa0];game_stl::String Name;};static_assert(offsetof(PointType,Name)==0xa0);
 auto* state=static_cast<Owner*>(object)->State;if(!state)return nullptr;auto* o=static_cast<Object_AAA*>(object);
 Vector players;engine::players::Install_Player_Vector(&players,0x1408159c8);players.Capacity=0x80000000;void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();players.Items=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,0x40));players.Count=0;players.Capacity=(players.Capacity&0x80000008)|8;Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),o->Owner,&players);
 const float radius=state->DamageRadius*state->DamageRadius;const float damage=state->Damage/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());float best=1e18f;void* nearest=nullptr;bool hit=false;
 for(std::int32_t i=0;i<players.Count;++i){Vec_AAA center=state->Center;auto* targets=static_cast<Vector*>(Query_Radius_Objects_VY(Registry_AAA(),-1,static_cast<Player*>(players.Items[i])->Id,&center.X,state->QueryRadius,0x7fffffff,0));if(!targets)continue;const auto count=targets->Count;
 for(std::int32_t j=0;j<count;++j){auto* victim=static_cast<Object_AAA*>(targets->Items[j]);if(!victim)continue;auto* flags=reinterpret_cast<Flags*>(victim);if(flags->Active==-1 || flags->Dead!=-1 || !(reinterpret_cast<Type*>(victim->Type)->Category&reinterpret_cast<Type*>(o->Type)->Mask) || (flags->Flags&0xc2))continue;
 void* point=Nearest_Hardpoint_CL(victim,&o->Position.X,0,0);Vec_AAA pos=victim->Position;if(point)Sample_Vec3_By_Index(point,&pos);float dz=o->Position.Z-pos.Z,dy=o->Position.Y-pos.Y,dx=o->Position.X-pos.X;float distance=(dy*dy+dx*dx)+dz*dz;
 if(radius>distance){hit=true;const char* name=nullptr;if(point && static_cast<Point*>(point)->Type)name=static_cast<PointType*>(static_cast<Point*>(point)->Type)->Name.c_str();Take_Damage_ZT(victim,1,damage,object,name,nullptr,nullptr,0,1,0xffffffff,0,nullptr,0,nullptr);}else if(!hit && best>distance){best=distance;nearest=victim;}
 }}
 if(hit)nearest=nullptr;engine::players::Install_Player_Vector(&players,0x1408159c8);if(players.Items){if(players.Capacity&0x80000000){heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,players.Items);}else game_stl::Game_Delete(players.Items,0);}return nearest;
}
REIMPL_REPLACE(0x140637540,leaf::Damage_Nearby_Enemies_AAA);

std::uintptr_t Lua_Start_Cinematic_Space_Retreat_AAA(void*,void* script,void* arguments) {
 struct Mode {std::uint8_t Pad[0x30];void* Retreat;};static_assert(offsetof(Mode,Retreat)==0x30);
 struct Arguments {std::uint8_t Pad[0x10];void** First;void** Last;};static_assert(offsetof(Arguments,First)==0x10);static_assert(offsetof(Arguments,Last)==0x18);
 struct Number {std::uint8_t Pad[0x10];double Value;};static_assert(offsetof(Number,Value)==0x10);
 struct Descriptor {std::uint64_t Id;Descriptor* Parent;};static_assert(offsetof(Descriptor,Parent)==8);
 struct Coordinator {std::uint8_t Pad[0x38];void** Objects;std::int32_t Count;std::uint32_t Capacity;};static_assert(offsetof(Coordinator,Objects)==0x38);static_assert(offsetof(Coordinator,Count)==0x40);static_assert(offsetof(Coordinator,Capacity)==0x44);
 auto error=[&](std::uintptr_t va){Script_Error_VR(script,reimpl::at<const char>(va));};auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();if(!mode){error(0x140898190);return 0;}
 // Signature from call site 0x140544b1f: rcx mode, rdx script and r8 arguments remain untouched entry parameters; EAX kind (GameModeClass slot 28).
 if((*reinterpret_cast<std::int32_t(***)(void*,void*,void*)>(mode))[28](mode,script,arguments)!=2){error(0x1408981e0);return 0;}
 auto* args=static_cast<Arguments*>(arguments);if(static_cast<std::uint64_t>(args->Last-args->First)<1){error(0x140898230);return 0;}
 // LuaValue slots 0/1 retain/release and slot 4 type descriptor: signatures from
 // 0x140544bb3, 0x140544bdf, 0x140544bbb and their second-parameter counterparts.
 auto retain=[](void* p){(*static_cast<void(***)(void*)>(p))[0](p);};auto release=[](void* p){(*static_cast<void(***)(void*)>(p))[1](p);};
 auto isNumber=[](void* p){if(!p)return false;auto* d=(*static_cast<Descriptor*(***)(void*)>(p))[4](p);for(;d;d=d->Parent)if(engine::lua::Type_Matches(d,0x140a157c0))return true;return false;};
 void* input=args->First[0];void* number=nullptr;std::int32_t player=0;
 if(input){retain(input);if(isNumber(input)){retain(input);number=input;}release(input);if(number)player=static_cast<std::int32_t>(static_cast<Number*>(number)->Value);}
 if(!number)error(0x140898280);
 std::int32_t delay=0;
 if(static_cast<std::uint64_t>(args->Last-args->First)>1){input=args->First[1];if(input)retain(input);void* next=isNumber(input)?input:nullptr;if(number!=next){if(number)release(number);number=next;if(number)retain(number);}if(input)release(input);if(number)delay=static_cast<std::int32_t>(static_cast<Number*>(number)->Value*30.0);else error(0x1408982e0);}
 auto* coordinator=static_cast<Coordinator*>(mode->Retreat);
 if(!coordinator)error(0x140898340);else {
 // Signature from call site 0x140544cea: rcx coordinator, AL predicate (slot 6).
 if(!(*reinterpret_cast<bool(***)(void*)>(coordinator))[6](coordinator))error(0x140898390);else {
 // Signature from call site 0x140544d0e: rcx coordinator, edx player id, result unused (slot 8).
 (*reinterpret_cast<void(***)(void*,std::int32_t)>(coordinator))[8](coordinator,player);Arrange_Attacker_Entry_ZT(coordinator);
 const std::uint32_t capacity=coordinator->Capacity;const auto countCapacity=static_cast<std::int32_t>(capacity<<1)>>1;void** objects=nullptr;std::int32_t count=0;
 if(countCapacity){const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(countCapacity))*8;
 if(capacity&0x80000000){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();objects=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));}
 else objects=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));count=coordinator->Count;for(std::int32_t i=0;i<count;++i){objects[i]=coordinator->Objects[i];count=coordinator->Count;}}
 struct Player {std::uint8_t Pad[0x68];void* Type;};static_assert(offsetof(Player,Type)==0x68);
 struct Type {std::uint8_t Pad[0x20c0];std::int32_t Delay;};static_assert(offsetof(Type,Delay)==0x20c0);
 struct Object {std::uint8_t Pad[0x3c9];std::uint8_t Retreat;};static_assert(offsetof(Object,Retreat)==0x3c9);
 auto* playerObject=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));const auto increment=static_cast<Type*>(playerObject->Type)->Delay;
 for(std::int64_t i=0;i<count;++i){if(!objects[i])continue;static_cast<Object*>(objects[i])->Retreat=1;void* behavior=Query_AAA(objects[i],1);
 // Signature from call site 0x140544dfc: rcx interface, edx=0, r8d delay, r9 vtable scratch (slot 85).
 if(behavior)(*static_cast<void(***)(void*,std::uint32_t,std::int32_t)>(behavior))[85](behavior,0,delay);delay=static_cast<std::int32_t>(static_cast<std::uint32_t>(delay)+static_cast<std::uint32_t>(increment));}
 if(objects){if(capacity&0x80000000){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,objects);}else game_stl::Game_Delete(objects,0);}
 }}if(number)release(number);return 0;
}
REIMPL_REPLACE(0x140544ae0,leaf::Lua_Start_Cinematic_Space_Retreat_AAA);
void Shutdown_Game_UI_AAA() {
 if(!engine::application::Current().UI_Ready){engine::ui::Shutdown_UI_Scenes([]{Clear_Render_Rectangles_MP();Clear_Global_Draw_Text_OU();Clear_Global_Texture_Rectangles_PA();});return;}
 Clear_Resource_Manager_ZT(engine::ui::HUD_Field<void,0x0>());
 engine::ui::Shutdown_Tooltip();
 Stop_Texture_Manager_RN(engine::input::Get_Cursor_Manager());
 engine::console::Release();
 engine::graphics::Shutdown_Galactic_Camera();
 engine::ui::Release_UI_Overlay();
 engine::ui::Clear_UI_Scene_Bindings();
 Clear_Render_Rectangles_MP();Clear_Global_Draw_Text_OU();Clear_Global_Texture_Rectangles_PA();engine::ui::Release_UI_Primary();
 engine::graphics::Release_Startup_Targets();Clear_Text_Records_OV();engine::text::Shutdown_All_Mode_Fonts();engine::text::Shutdown_Startup_Fonts();(void)::Reset_Global_Vector_A20();leaf::Clear_Hardware_Profile_Registry_CU();engine::application::Current().UI_Ready=0;
}
REIMPL_REPLACE(0x14004e290,leaf::Shutdown_Game_UI_AAA);
void Issue_Tactical_Build_AAA(void* self,void* object,void* requested,std::int32_t owner) {
 struct Builder {std::uint8_t Pad[0x28];void* Object;};static_assert(offsetof(Builder,Object)==0x28);
 struct Build {std::uint8_t Pad[8];void* Constructing;void* Existing;std::uint8_t Pad18[0x10];std::int32_t NextFrame;};static_assert(offsetof(Build,Constructing)==8);static_assert(offsetof(Build,Existing)==0x10);static_assert(offsetof(Build,NextFrame)==0x28);
 struct Mode {std::uint8_t Pad[0x10];std::int32_t Frame;};static_assert(offsetof(Mode,Frame)==0x10);
 struct Player {std::uint8_t Pad[0x28];game_stl::WString Name;std::uint8_t Pad48[4];std::int32_t Id;std::uint8_t Pad50[0x12];std::uint8_t Human;std::uint8_t Pad63[0xd];float Credits;};static_assert(offsetof(Player,Name)==0x28);static_assert(offsetof(Player,Id)==0x4c);static_assert(offsetof(Player,Human)==0x62);static_assert(offsetof(Player,Credits)==0x70);
 struct Requested {std::uint8_t Pad[0xf0];std::uint32_t Id;};static_assert(offsetof(Requested,Id)==0xf0);
 if(!object||object!=static_cast<Builder*>(self)->Object||!requested||owner==-1)return;auto* obj=static_cast<Object_AAA*>(object);auto* data=static_cast<Build*>(obj->Build);if(!data)return;
 auto sound=[](){Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);};
 auto error=[&](const char* reason){Debug_Printf_RZ("TacticalBuild: Player %d cannot build on %s(%d) because %s.\n",owner,obj->Type->Name.c_str(),obj->Id,reason);if(owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()))sound();};
 if(data->Constructing){error("there is already an object under construction");return;}if(data->Existing){error("there is already an object built at that location");return;}
 void* mode=*engine::modes::Manager_Field<void*,0x38>();if(mode&&Check_Mode_Grid_Points_PC(mode,owner,object,0)==1){error("it is under that player's FOW");return;}
 if(!Relate_Flag_Owner_Pair_Entry(object,owner,0)){Debug_Printf_RZ("TacticalBuild: Player %d cannot build on %s(%d) because it is not owned by an ally (current owner id=%d).\012",owner,obj->Type->Name.c_str(),obj->Id,obj->Owner);if(owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()))sound();return;}
 data=static_cast<Build*>(obj->Build);if(!data){Debug_Printf_RZ("TacticalBuild: Player %d cannot build on %s(%d) because its build cooldown timer is still active.\012",owner,obj->Type->Name.c_str(),obj->Id);return;}auto* current=*engine::modes::Manager_Field<Mode*,0x38>();if(data->NextFrame>(current?current->Frame:0)){Debug_Printf_RZ("TacticalBuild: Player %d cannot build on %s(%d) because its build cooldown timer is still active.\012",owner,obj->Type->Name.c_str(),obj->Id);return;}
 if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(requested),0x2a,-1))return;auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner));if(!player)return;
 if( ::players::Control_Source_Present<bool, void*>(player)&&!player->Human){Start_Tactical_Construction_ZY(self,object,requested,owner,0,0);return;}
 if(static_cast<float>(Scaled_Tactical_Cost_QB(requested,player))>player->Credits){sound();const char* name=static_cast<Type_AAA*>(requested)->Name.c_str();const auto* playerName=player->Name.c_str();auto cost=Scaled_Tactical_Cost_QB(requested,player);Debug_Printf_RZ("Player %S(%d) (w/ %d credits): Can't afford to build %s (%d credits)\012",playerName,player->Id,static_cast<std::int32_t>(player->Credits),name,cost);return;}
 void* event=nullptr;if(void* allocation=game_stl::Game_New(0x58))event=Construct_Tactical_Build_Event(allocation);Set_Triple_RY(event,obj->Id,static_cast<Requested*>(requested)->Id,static_cast<std::uint32_t>(owner));Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x14042edf0,leaf::Issue_Tactical_Build_AAA);
void Update_Beam_Damage_AAA(void* self,void* object) {
 struct Object {std::uint8_t Pad[0x100];void* Data;};static_assert(offsetof(Object,Data)==0x100);
 struct Data {std::uint8_t Pad[0x1b0];void** Effects;std::int32_t Count;std::uint8_t Pad1BC[0xc];Object_AAA** Targets;std::int32_t TargetCount;std::uint8_t Pad1D4[0xc];std::int32_t* SourceBones;std::uint8_t Pad1E8[0x10];std::int32_t* TargetBones;std::uint8_t Pad200[0x190];std::int32_t Remaining;std::int32_t Cooldown;};
 static_assert(offsetof(Data,Effects)==0x1b0);static_assert(offsetof(Data,Count)==0x1b8);static_assert(offsetof(Data,Targets)==0x1c8);static_assert(offsetof(Data,TargetCount)==0x1d0);static_assert(offsetof(Data,SourceBones)==0x1e0);static_assert(offsetof(Data,TargetBones)==0x1f8);static_assert(offsetof(Data,Remaining)==0x390);static_assert(offsetof(Data,Cooldown)==0x394);
 struct Config {std::uint8_t Pad[0x178];float Damage;std::uint8_t Pad17C[4];float Beam;std::uint8_t Pad184[0x64];float Range;std::uint8_t Pad1EC[4];std::uint8_t Heal;};static_assert(offsetof(Config,Damage)==0x178);static_assert(offsetof(Config,Beam)==0x180);static_assert(offsetof(Config,Range)==0x1e8);static_assert(offsetof(Config,Heal)==0x1f0);
 struct Matrix {float Values[12];};static_assert(sizeof(Matrix)==0x30);
 if(!object)return;auto* data=static_cast<Data*>(static_cast<Object*>(object)->Data);if(!data)return;auto* config=static_cast<Config*>(self);auto* source=static_cast<Object_AAA*>(object);if(data->Cooldown>0)--data->Cooldown;if(data->Remaining<=0)return;--data->Remaining;
 // Signature from call sites 0x14071b94f and 0x14071b965: slot 15, rcx self, rdx object, r8d reason=3, result unused.
 auto stop=[&](){(*static_cast<void(***)(void*,void*,std::uint32_t)>(self))[15](self,object,3);};
 if(data->Remaining<=0||data->TargetCount<=0){data->Remaining=0;stop();return;}
 for(std::int32_t i=0;i<data->Count;++i){auto* target=data->Targets[i];if(!target)continue;if(config->Beam>0){float x=source->Position.X-target->Position.X;float y=source->Position.Y-target->Position.Y;float distance=std::sqrt(x*x+y*y);float radius=collision::Collision_Object_Radius(data->Targets[i]);if(distance-radius>config->Range){stop();return;}}
 float damage=config->Damage/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());Take_Damage_ZT(data->Targets[i],config->Beam>0?4:0x16,damage,object,nullptr,nullptr,nullptr,0,1,0xffffffff,0,nullptr,0,nullptr);
 if(config->Heal&&Get_Speed_Fraction_RN(object)<::engine::constants::Scalar_One){Set_Object_Health_Clamped(object,damage+source->Health);leaf::Update_Damage_Animation_YE(object);}
 if(data->Effects[i]){Vec_AAA from,to; ::gameobject::Position_With_Type_Offset<void*, void*>(object,&from); ::gameobject::Position_With_Type_Offset<void*, void*>(data->Targets[i],&to);Matrix matrix;
 auto bone=data->SourceBones[i];if(bone>=0){alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(source->Model),bone,&matrix);from={matrix.Values[3],matrix.Values[7],matrix.Values[11]};}bone=data->TargetBones[i];if(bone>=0){alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(data->Targets[i]->Model),bone,&matrix);to={matrix.Values[3],matrix.Values[7],matrix.Values[11]};}Vec_AAA copiedFrom=from,copiedTo=to;Set_Corners_And_Notify_Children(data->Effects[i],&copiedFrom.X,&copiedTo.X);}
 }
}
REIMPL_REPLACE(0x14071b5d0,leaf::Update_Beam_Damage_AAA);
void Update_Chained_Area_Damage_AAA(void* self,void* object) {
 struct Object {std::uint8_t Pad[0x18];std::uint8_t Membership[8];std::uint8_t Pad20[0xe0];void* Data;std::uint8_t Pad108[0x22b];std::int8_t Category;std::uint8_t Pad334[6];std::int8_t Attached;std::uint8_t Pad33B[0x65];std::uint8_t Flags;};static_assert(offsetof(Object,Membership)==0x18);static_assert(offsetof(Object,Data)==0x100);static_assert(offsetof(Object,Category)==0x333);static_assert(offsetof(Object,Attached)==0x33a);static_assert(offsetof(Object,Flags)==0x3a0);
 struct Config {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x144];float Search;std::uint8_t Pad180[4];float Damage,Range;};static_assert(offsetof(Config,Name)==0x18);static_assert(offsetof(Config,Search)==0x17c);static_assert(offsetof(Config,Damage)==0x184);static_assert(offsetof(Config,Range)==0x188);
 struct Data {std::uint8_t Pad[0x2cc];std::int32_t Counter;};static_assert(offsetof(Data,Counter)==0x2cc);
 struct IdNode {IdNode* Next;IdNode* Prev;std::uint32_t Id;};static_assert(offsetof(IdNode,Prev)==8);static_assert(offsetof(IdNode,Id)==0x10);struct IdList {IdNode* Head;std::uint64_t Size;};static_assert(offsetof(IdList,Size)==8);
 struct Node {Node* Prev;Node* Next;void* Unknown;Object* Member;};static_assert(offsetof(Node,Next)==8);static_assert(offsetof(Node,Member)==0x18);
 struct Registry {std::uint8_t Pad[0x40];Node Head;};static_assert(offsetof(Registry,Head)==0x40);
 struct Bounds {Vec_AAA Center,Extent;};static_assert(offsetof(Bounds,Extent)==0xc);
 // ReferenceListClass<GameObjectClass>, RTTI 0x14085b948; initialized exactly at 0x140713561..0x1407135aa.
 struct ReferenceList {void* Vtable;Node Head;std::uint64_t Size;std::uint32_t Count,Unique;std::int32_t Tag;std::uint32_t Padding;void* Storage;};static_assert(offsetof(ReferenceList,Head)==8);static_assert(offsetof(ReferenceList,Size)==0x28);static_assert(offsetof(ReferenceList,Count)==0x30);static_assert(offsetof(ReferenceList,Unique)==0x34);static_assert(offsetof(ReferenceList,Tag)==0x38);static_assert(offsetof(ReferenceList,Storage)==0x40);static_assert(sizeof(ReferenceList)==0x48);
 struct Order {Vec_AAA Position;std::uint32_t Zero;std::uint8_t Constants[16];std::uint32_t Huge,Enabled;std::uint64_t Zeros[4];std::uint32_t Kind;std::uint8_t Values[16];std::uint32_t TailZero,TailFlags;};static_assert(offsetof(Order,Constants)==0x10);static_assert(offsetof(Order,Huge)==0x20);static_assert(offsetof(Order,Enabled)==0x24);static_assert(offsetof(Order,Zeros)==0x28);static_assert(offsetof(Order,Kind)==0x48);static_assert(offsetof(Order,Values)==0x4c);static_assert(offsetof(Order,TailZero)==0x5c);static_assert(offsetof(Order,TailFlags)==0x60);
 if(!object)return;auto* source=static_cast<Object*>(object);auto* data=static_cast<Data*>(source->Data);if(!data||!data->Counter)return;data->Counter=static_cast<std::int32_t>(static_cast<std::uint32_t>(data->Counter)-1);
 // Signature from call sites 0x14071302a and 0x1407136c4: slot 15, rcx self, rdx object, r8d=3, result unused.
 auto stop=[&](){(*static_cast<void(***)(void*,void*,std::uint32_t)>(self))[15](self,object,3);};if(data->Counter<=0){stop();return;}if(!Is_Animation_At_End_ST(object)&&data->Counter%5)return;
 auto* config=static_cast<Config*>(self);auto* list=static_cast<IdList*>(Find_Crc_Keyed_Entry(data,*reinterpret_cast<const std::string*>(&config->Name)));auto* current=static_cast<Object_AAA*>(collision::Find_Object_By_Id(Registry_AAA(),list->Head->Next->Id));
 float begin=static_cast<float>(reimpl::original<std::int32_t(*)(void*)>(0x140395570)(object))**reimpl::at<float>(0x1408007b8);float end=static_cast<float>(reimpl::original<std::int32_t(*)(void*)>(0x140395570)(object))**reimpl::at<float>(0x14080090c);
 auto* origin=static_cast<Object_AAA*>(object);
 auto unpack=[](Node* n)->Object_AAA*{return n->Member?reinterpret_cast<Object_AAA*>(reinterpret_cast<std::uint8_t*>(n->Member)-0x18):nullptr;};
 auto eligible=[&](Object_AAA* candidate){if(!candidate||!Relate_Related_Owner_Pair_Entry(candidate,origin->Owner,0))return false;auto* c=reinterpret_cast<Object*>(candidate);return !(c->Flags&0xc2)&&c->Attached==-1&&c->Category!=-1&&candidate->Model;};
 auto extent=[](Object_AAA* candidate){auto* b=static_cast<Bounds*>(GameObject_Get_Bounds_PA(candidate));return std::sqrt((b->Extent.X*b->Extent.X+b->Extent.Y*b->Extent.Y)+b->Extent.Z*b->Extent.Z);};
 auto distance=[&](Object_AAA* candidate){float x=candidate->Position.X-origin->Position.X,y=candidate->Position.Y-origin->Position.Y,z=candidate->Position.Z-origin->Position.Z;return std::sqrt((x*x+y*y)+z*z);};
 if(gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object))>begin&&end>gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object))){float range=config->Range;auto* registry=static_cast<Registry*>(Registry_AAA());for(auto* n=registry->Head.Next;n!=&registry->Head;n=n->Next){auto* c=unpack(n);if(eligible(c)){float d=distance(c);float radius=extent(c);if(range>=d-radius)Take_Damage_ZT(c,0x16,config->Damage,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);}}}
 if(Is_Animation_At_End_ST(object))Change_Object_Animation_YF(object,0x68,0xffff,1,(0x1.99999ap-4f),::engine::constants::Scalar_One,0,0,0,0);
 if(current){if(!GameObjectClass_Has_Active_Orders_OI(object)){float d=distance(current);auto* b=static_cast<Bounds*>(GameObject_Get_Bounds_PA(current));float radius=foundation::Vector_Length3(&b->Extent.X);if(d-radius>config->Range){Remove_Named_Object_Effect(self,object,current,0);current=nullptr;goto findNext;}}if(!(reinterpret_cast<Object*>(current)->Flags&0x42)&&!Is_Animation_At_End_ST(object))return;}
 findNext:
 list->Head->Prev->Next=nullptr;for(auto* n=list->Head->Next;n;){auto* next=n->Next;game_stl::Game_Delete(n,0x18);n=next;}list->Head->Next=list->Head;list->Head->Prev=list->Head;list->Size=0;
 float radius=config->Search*(0x1.4cccccp+0f);if(radius<0||radius==0||!source->Data){stop();return;}float nearestDistance=radius*radius;Object_AAA* nearest=nullptr;auto* registry=static_cast<Registry*>(Registry_AAA());for(auto* n=registry->Head.Next;n!=&registry->Head;n=n->Next){auto* c=unpack(n);if(!eligible(c)||!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),c)||c==current)continue;float y=c->Position.Y-origin->Position.Y,x=c->Position.X-origin->Position.X,z=c->Position.Z-origin->Position.Z;float squared=(y*y+x*x)+z*z;float e=extent(c);float value=squared-e;if(nearestDistance>value){nearest=c;nearestDistance=value;}}
 if(!nearest){stop();return;}Apply_Named_Object_Effect(self,object,nearest,0,0);ReferenceList references;reimpl::use_original_vtable(&references,0x14085b948);references.Head.Prev=&references.Head;references.Head.Next=&references.Head;references.Head.Unknown=nullptr;references.Head.Member=nullptr;references.Size=0;references.Count=0;references.Unique=1;references.Tag=-999;references.Storage=nullptr;
 // Signature from call site 0x1407135be: GameObjectClass slot 0 retain, only rcx defined; result unused.
 if(Attach_Intrusive_Membership_BP(&references,&source->Membership,1))(*static_cast<void(***)(void*)>(object))[0](object);
 Order order;order.Position=nearest->Position;order.Zero=0;std::memcpy(order.Constants,reimpl::at<void>(0x140800850),16);order.Huge=0x5d5e0b6b;order.Enabled=1;for(auto& zero:order.Zeros)zero=0;order.Kind=4;std::uint64_t a=0x3f,b=0x5d5e0b6b;std::memcpy(order.Values,&a,8);std::memcpy(order.Values+8,&b,8);order.TailZero=0;order.TailFlags=0x1000001;Move_Object_List_ZL(Registry_AAA(),&references,&nearest->Position.X,&order,1,0);
 reimpl::use_original_vtable(&references,0x14085b948);while(references.Head.Next!=&references.Head){auto* member=references.Head.Next->Member;if(!member||reinterpret_cast<std::uintptr_t>(member)==0x18)break;void* out;void* entry=Take_First_Membership(&references,&out);if(entry&&reinterpret_cast<std::uintptr_t>(entry)!=0x18){void* obj=reinterpret_cast<std::uint8_t*>(entry)-0x18;
 // Signature from call site 0x1407136a4: GameObjectClass slot 1 release, only rcx defined, result unused.
 (*static_cast<void(***)(void*)>(obj))[1](obj);}}Set_Generic_Multi_Linked_List_Vtable_RW(&references);
}
REIMPL_REPLACE(0x140712fd0,leaf::Update_Chained_Area_Damage_AAA);
void Remove_Registry_Object_AAA(void* self,void* object) {
 struct Node {Node* Prev;Node* Next;void* Unused;void* Member;};static_assert(offsetof(Node,Next)==8);static_assert(offsetof(Node,Member)==0x18);
 struct List {void* Vtable;Node Head;std::uint8_t Tail[0x20];};static_assert(offsetof(List,Head)==8);static_assert(sizeof(List)==0x48);
 struct Spatial {std::uint8_t Bytes[0x38];};static_assert(sizeof(Spatial)==0x38);
 struct Record {std::uint32_t Ids[10];std::uint8_t Pad28[4];std::uint8_t Keep;std::uint8_t Pad2D[7];};static_assert(offsetof(Record,Keep)==0x2c);static_assert(sizeof(Record)==0x34);
 struct Vector {void* Vtable;void** Items;std::int32_t Count;std::uint32_t Capacity;};static_assert(offsetof(Vector,Items)==8);static_assert(offsetof(Vector,Count)==0x10);static_assert(offsetof(Vector,Capacity)==0x14);
 struct Mode {std::uint8_t Pad[0x30];void* Retreat;void* Triggers;};static_assert(offsetof(Mode,Retreat)==0x30);static_assert(offsetof(Mode,Triggers)==0x38);
 struct Registry {std::uint8_t Pad0[0x20];Mode* Mode;std::uint8_t Pad28[0x10];List Objects;std::uint8_t IdMap[0x48];List* ByOwner;Spatial* OwnerSpatial;void* SpatialAll;void* SpatialOptional;List Group0;List Group1;List Group2;List* OwnerGroup;List Group3;List Group4;List Group5;List Group6;List Group7;List Group8;List Group9;Vector Pending;std::uint8_t Pad3D8[0x168];Vector* Records;List* PlayerLists;List* Tracked;void* SpatialTracked;List Group10;List Group11;};static_assert(offsetof(Registry,Mode)==0x20);static_assert(offsetof(Registry,Objects)==0x38);static_assert(offsetof(Registry,IdMap)==0x80);static_assert(offsetof(Registry,ByOwner)==0xc8);static_assert(offsetof(Registry,OwnerSpatial)==0xd0);static_assert(offsetof(Registry,SpatialAll)==0xd8);static_assert(offsetof(Registry,SpatialOptional)==0xe0);static_assert(offsetof(Registry,Group0)==0xe8);static_assert(offsetof(Registry,Group1)==0x130);static_assert(offsetof(Registry,Group2)==0x178);static_assert(offsetof(Registry,OwnerGroup)==0x1c0);static_assert(offsetof(Registry,Group3)==0x1c8);static_assert(offsetof(Registry,Group4)==0x210);static_assert(offsetof(Registry,Group5)==0x258);static_assert(offsetof(Registry,Group6)==0x2a0);static_assert(offsetof(Registry,Group7)==0x2e8);static_assert(offsetof(Registry,Group8)==0x330);static_assert(offsetof(Registry,Group9)==0x378);static_assert(offsetof(Registry,Pending)==0x3c0);static_assert(offsetof(Registry,Records)==0x540);static_assert(offsetof(Registry,PlayerLists)==0x548);static_assert(offsetof(Registry,Tracked)==0x550);static_assert(offsetof(Registry,SpatialTracked)==0x558);static_assert(offsetof(Registry,Group10)==0x560);static_assert(offsetof(Registry,Group11)==0x5a8);
 struct Object {std::uint8_t Pad[0x18];std::uint8_t Membership[0x10];std::uint8_t SpatialMember[0x10];std::uint8_t SignalMember[8];std::uint8_t Pad40[0x2fa];std::int8_t Attached;};static_assert(offsetof(Object,Membership)==0x18);static_assert(offsetof(Object,SpatialMember)==0x28);static_assert(offsetof(Object,SignalMember)==0x38);static_assert(offsetof(Object,Attached)==0x33a);
 struct Type {std::uint8_t Pad[0x23ec];float Counter;};static_assert(offsetof(Type,Counter)==0x23ec);
 auto* registry=static_cast<Registry*>(self);auto* obj=static_cast<Object_AAA*>(object);auto* members=static_cast<Object*>(object);
 if(obj->Registry==self)Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&members->SignalMember,0x28,0);
 if(members->Attached==-1)for(auto* n=registry->Objects.Head.Next;n!=&registry->Objects.Head;n=n->Next){void* other=n->Member?static_cast<std::uint8_t*>(n->Member)-0x18:nullptr;if(other!=object)leaf_fa::Clear_Object_References_Entry(other,object);}
 if(obj->Registry!=self)return;
 engine::application::Observe_Retreat_Removal(self,object);
 // GameObjectClass slot 1 release; signature from call sites 0x1402a6aa2..0x1402a6c6a, 0x1402a6cea, 0x1402a6d19, 0x1402a6d94 and 0x1402a7178: only rcx receiver is defined, result unused.
 auto release=[&](){(*static_cast<void(***)(void*)>(object))[1](object);};auto detach=[&](void* list){if(Detach_Intrusive_Membership_BP(list,&members->Membership)){release();return true;}return false;};
 for(auto* list:{&registry->Group0,&registry->Group1,&registry->Group2,&registry->Group3,&registry->Group4,&registry->Group5,&registry->Group6,&registry->Group7,&registry->Group8,&registry->Group9})detach(list);
 if(registry->Pending.Items){auto count=registry->Pending.Count;for(std::int32_t i=0;i<count;++i)if(registry->Pending.Items[i]==object){Move_Qword_Range_JK(&registry->Pending,i,i+1,static_cast<std::uint32_t>(count-i-1));--registry->Pending.Count;break;}}
 detach(&registry->Group10);detach(&registry->Group11);detach(&registry->ByOwner[obj->Owner]);
 // Signature from call sites 0x1402a6c83, 0x1402a6c94, 0x1402a6caa and 0x1402a6cc0: spatial index slot 2, rcx receiver, rdx object membership at +0x28, result unused.
 auto spatial=[&](void* p){(*static_cast<void(***)(void*,void*)>(p))[2](p,&members->SpatialMember);};spatial(&registry->OwnerSpatial[obj->Owner]);spatial(registry->SpatialAll);if(registry->SpatialTracked)spatial(registry->SpatialTracked);if(registry->SpatialOptional)spatial(registry->SpatialOptional);
 detach(&registry->OwnerGroup[obj->Owner]);if(registry->Tracked&&detach(&registry->Tracked[obj->Owner])){auto* list=&registry->Tracked[obj->Owner];if(list->Head.Next==&list->Head)Start_Command_Timer_ZO(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),obj->Owner));}
 const auto owner=obj->Owner;auto* first=*::players::Primary_Field<void**>();auto* last=*::players::Primary_Field<void**, 0x8>();if(owner>=0&&owner<static_cast<std::int32_t>(last-first)){auto* list=&registry->PlayerLists[owner];if(list)detach(list);}
 Remove_Command_Object_SJ(engine::ui::Command_Bar(),object);Remove_Object_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>(),object);
 // Signature from call site 0x1402a6dbf: GameModeClass slot 75, rcx mode and rdx removed object, result unused.
 (*reinterpret_cast<void(***)(void*,void*)>(registry->Mode))[75](registry->Mode,object);auto* mode=registry->Mode;if(mode->Retreat){Detach_Retreat_Object_ST(mode->Retreat,object);mode=registry->Mode;}if(mode->Triggers)Remove_Object_From_Timed_Triggers_ZY(mode->Triggers,object);leaf_ff::Clear_Pending_Pointers_If_Equal_Entry(engine::camera::Motion_System(),object);
 auto* records=&registry->Records[obj->Owner];if(records){std::int32_t sourceIndex=records->Count;for(std::int32_t i=sourceIndex-1;i>=0;--i,--sourceIndex){auto* record=static_cast<Record*>(records->Items[i]);bool any=false;for(auto& id:record->Ids){if(id==obj->Id)id=0x3fffff;any|=id!=0x3fffff;}if(any||record->Keep)continue;game_stl::Game_Delete(record,0x34);auto count=records->Count;if(i<count){const auto moveCount=static_cast<std::uint32_t>(count-i-1);if(moveCount){if(records->Capacity&0x80000000)std::memmove(records->Items+i,records->Items+sourceIndex,static_cast<std::size_t>(static_cast<std::int32_t>(moveCount))*8);else if(static_cast<std::int32_t>(moveCount)>0){if(i>sourceIndex){for(std::uint32_t n=moveCount;n>0;--n)records->Items[i+n-1]=records->Items[count-moveCount+n-1];}else for(std::uint32_t n=0;n<moveCount;++n)records->Items[i+n]=records->Items[i+n+1];}}--records->Count;}}}
 // Signature from call site 0x1402a70c3: callback target in rdx is scratch, rcx removed object is the only defined argument; result unused.
 gameobject::Dispatch_Removal_Callbacks(object);
 if(reinterpret_cast<Type*>(obj->Type)->Counter>0)if(void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),obj->Owner))Add_Counter_RZ(player,0xffffffff);
 if(collision::Type_Behavior_Index(obj->Type,0)==0x40)if(void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),obj->Owner))Adjust_Owner_Death_Counter_ZI(player,-1);
 const auto id=static_cast<std::int32_t>(obj->Id);Erase_Dword_Key_Node_Entry(&registry->IdMap,&id);detach(&registry->Objects);
}
REIMPL_REPLACE(0x1402a6a00,leaf::Remove_Registry_Object_AAA);
std::uint8_t Handle_Mouse_Event_AAA(void* self,std::int32_t event,const float* mouse) {
 struct Point {float X,Y;};static_assert(sizeof(Point)==8);
 struct Widget {void** Vtable;std::uint8_t Pad08[0x20];Widget* Parent;Point Position;std::uint8_t Pad38[0x58];void* Identity;std::uint8_t Pad98[0x10];std::int32_t Kind;std::uint8_t PadAC[0x14];std::uint8_t Flags;};static_assert(offsetof(Widget,Parent)==0x28);static_assert(offsetof(Widget,Position)==0x30);static_assert(offsetof(Widget,Identity)==0x90);static_assert(offsetof(Widget,Kind)==0xa8);static_assert(offsetof(Widget,Flags)==0xc0);
 struct Target {std::uint8_t Pad[0x335];std::int8_t Category;};static_assert(offsetof(Target,Category)==0x335);
 struct Planet {Object_AAA* Object;Object_AAA* Fleets[3];void* Slots[3];std::uint8_t Pad[0x150];};static_assert(sizeof(Planet)==0x188);
 struct Button {void* Widget;std::uint8_t Visible;std::uint8_t Pad09[0x1f];std::uint8_t Active;std::uint8_t Pad29[0x3f];};static_assert(offsetof(Button,Visible)==8);static_assert(offsetof(Button,Active)==0x28);static_assert(sizeof(Button)==0x68);
 struct UI {std::uint8_t Pad0[0x570];std::int32_t ViewState;std::uint8_t Pad574[0x86c];Planet* Planets;std::int32_t PlanetCount;std::uint8_t PadDEC[0x1d4];void* Camera;std::uint8_t PadFC8[0x20];void* Scene;std::uint8_t PadFF0[0x18];float ScaleX;float ScaleY;std::uint8_t Pad1010[0x1020];Target* WorldTarget;std::uint8_t DoubleClick;std::uint8_t Pad2039[0x79];std::uint8_t SpecialA;std::uint8_t Pad20B3[0xd];void* PreviewA;std::uint64_t Placement;Widget* TooltipA;Widget* TooltipB;std::uint8_t Pad20E0[0x3c];std::int32_t Enabled;std::uint8_t Pad2120[0xc];Point Mouse;std::uint8_t Pad2134[0x4];Widget* Hovered;std::uint8_t Pad2140[0x10];void* Selection;std::uint8_t Pad2158[0x8];Widget* Selected;std::uint8_t Pad2168[0x8];Widget** SelectedItems;std::int32_t SelectedCount;std::uint8_t Pad217C[0x4];Point DragStart;std::uint8_t BoxPressed;std::uint8_t BoxDragging;std::uint8_t Pad218A[0x6];void* BoxOutline;void* BoxFill;Widget* MouseWidget;std::uint8_t NotifyDrop;std::uint8_t AllowDrag;std::uint8_t Pad21AA[0x6e];std::uint8_t LeftPressed;std::uint8_t RightPressed;std::uint8_t Pad221A[0x2];Point PressPoint;std::uint8_t Moved;std::uint8_t Pad2225[0x1b];std::uint8_t ClickState;std::uint8_t Pad2241[0x47];Button Buttons[10];std::uint8_t Pad2698[0x1];std::uint8_t Disabled;std::uint8_t Pad269A[0x136];void(*OnDrop)();std::uint8_t Pad27D8[0xe0];bool(*CanClick)();std::uint8_t Pad28C0[0x172];std::uint8_t ShowButtons;std::uint8_t Pad2A33[0xb3];std::uint8_t SpecialB;std::uint8_t Pad2AE7[0x1];void* PreviewB;};static_assert(offsetof(UI,ViewState)==0x570);static_assert(offsetof(UI,Planets)==0xde0);static_assert(offsetof(UI,Camera)==0xfc0);static_assert(offsetof(UI,Scene)==0xfe8);static_assert(offsetof(UI,ScaleX)==0x1008);static_assert(offsetof(UI,ScaleY)==0x100c);static_assert(offsetof(UI,WorldTarget)==0x2030);static_assert(offsetof(UI,DoubleClick)==0x2038);static_assert(offsetof(UI,SpecialA)==0x20b2);static_assert(offsetof(UI,PreviewA)==0x20c0);static_assert(offsetof(UI,Placement)==0x20c8);static_assert(offsetof(UI,TooltipA)==0x20d0);static_assert(offsetof(UI,TooltipB)==0x20d8);static_assert(offsetof(UI,Enabled)==0x211c);static_assert(offsetof(UI,Mouse)==0x212c);static_assert(offsetof(UI,Hovered)==0x2138);static_assert(offsetof(UI,Selection)==0x2150);static_assert(offsetof(UI,Selected)==0x2160);static_assert(offsetof(UI,SelectedItems)==0x2170);static_assert(offsetof(UI,SelectedCount)==0x2178);static_assert(offsetof(UI,DragStart)==0x2180);static_assert(offsetof(UI,BoxPressed)==0x2188);static_assert(offsetof(UI,BoxDragging)==0x2189);static_assert(offsetof(UI,BoxOutline)==0x2190);static_assert(offsetof(UI,BoxFill)==0x2198);static_assert(offsetof(UI,MouseWidget)==0x21a0);static_assert(offsetof(UI,NotifyDrop)==0x21a8);static_assert(offsetof(UI,AllowDrag)==0x21a9);static_assert(offsetof(UI,LeftPressed)==0x2218);static_assert(offsetof(UI,RightPressed)==0x2219);static_assert(offsetof(UI,PressPoint)==0x221c);static_assert(offsetof(UI,Moved)==0x2224);static_assert(offsetof(UI,ClickState)==0x2240);static_assert(offsetof(UI,Buttons)==0x2288);static_assert(offsetof(UI,Disabled)==0x2699);static_assert(offsetof(UI,OnDrop)==0x27d0);static_assert(offsetof(UI,CanClick)==0x28b8);static_assert(offsetof(UI,ShowButtons)==0x2a32);static_assert(offsetof(UI,SpecialB)==0x2ae6);static_assert(offsetof(UI,PreviewB)==0x2ae8);
 struct Mode {void** Vtable;std::uint8_t Pad08[0x30];void* SpecialA;void* SpecialB;std::uint8_t Pad48[0x58];std::uint8_t Story[8];std::uint8_t PadA8[0x148];void* Placement;std::uint8_t Pad1F8[0x140];void* References;};static_assert(offsetof(Mode,SpecialA)==0x38);static_assert(offsetof(Mode,SpecialB)==0x40);static_assert(offsetof(Mode,Story)==0xa0);static_assert(offsetof(Mode,Placement)==0x1f0);static_assert(offsetof(Mode,References)==0x338);
 struct Rect {std::uint8_t Pad[8];Vec_AAA Position;float Width,Height;std::uint8_t Pad1C[0x14];float Scale;};static_assert(offsetof(Rect,Position)==8);static_assert(offsetof(Rect,Width)==0x14);static_assert(offsetof(Rect,Height)==0x18);static_assert(offsetof(Rect,Scale)==0x30);
 auto* ui=static_cast<UI*>(self);auto mode=[](){return *engine::modes::Manager_Field<Mode*,0x38>();};auto player=[](){return Current_Pointer_Field_4C(::players::Primary_Field<void>());};auto refresh=[&](){Reset_Tactical_Components_PT(self);};auto select=[&](void* p,std::uintptr_t r8=0,std::uintptr_t r9=0){Select_Component_UC(self,p,r8,r9);};
 auto error=[](){Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);};auto story=[&](const char* text){Post_Generic_Story_Trigger_UR(&mode()->Story,text);};
 auto group=[](void* p){return reimpl::original<bool(*)(void*)>(0x14034ce40)(p);};auto root=[](Widget* p){return static_cast<std::int32_t>(leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(p),0));};
 // Signatures from the byte-flag call sites: 0x1402f6e4b/6f58 slot64; 0x1402f764e/8080/8838/88ba slot65; 0x1402f7c9a/89c7/8a4a slot66; 0x1402f7a1c slot67; 0x1402f8092/80ce slot17. RCX widget, DL flag, unused return.
 auto flag=[](Widget* p,std::size_t slot,std::uint8_t value){reinterpret_cast<void(*)(void*,std::uint8_t)>(p->Vtable[slot])(p,value);};
 // Signature from call sites 0x1402f7f6a and 0x1402f8001: slot50, RCX widget, EDX flag, unused return.
 auto dragFlag=[](Widget* p,std::uint32_t value){reinterpret_cast<void(*)(void*,std::uint32_t)>(p->Vtable[50])(p,value);};
 // Signature from call sites 0x1402f7af3, 0x1402f8686, 0x1402f8725: slot76, RCX widget; RAX points to rectangle.
 auto rectangle=[](Widget* p){return reinterpret_cast<Rect*(*)(void*)>(p->Vtable[76])(p);};
 auto release=[](void*& p){if(p){(*static_cast<void(***)(void*)>(p))[1](p);p=nullptr;}}; // signature from call sites 0x1402f7763,7788,78ae,78f5,7d81,7e0e: slot1, RCX only.
 auto removePreview=[&](void*& p,bool removeReference){if(p){if(removeReference&&mode()&&mode()->References)Remove_Reference_NT(mode()->References,p);release(p);}};
 auto cancel=[&]()->std::uint8_t{refresh();select(nullptr);ui->BoxPressed=ui->BoxDragging=0;ui->LeftPressed=0;return 0;};auto complete=[&]()->std::uint8_t{select(nullptr);ui->BoxPressed=ui->BoxDragging=0;ui->LeftPressed=0;refresh();return 1;};
 auto placement=[&](){auto value=ui->Placement;if(value){void* owner=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(mode()));Commit_Selection_Placement_ZW(owner,value,&ui->Mouse.X);ui->Placement=0;}};
 Widget* hit=nullptr;auto hitTest=[&](void** output){Point point{mouse[0],mouse[1]};return Select_Mouse_Widget_XP(self,&point.X,output);};
 auto notify=[&](Widget* widget,std::size_t slot,bool post){game_stl::String value,name;game_stl::Construct_Empty(&value);const char* text=Text_CStr_Or_Null_Entry(widget);game_stl::Construct_Empty(&name);Assign_String_TA(&name,text,std::strlen(text));if(Story_Event_Allowed_CF(engine::tutorial::Field<void>(0x0),1,&name,&value)){if(post){reinterpret_cast<void(*)(void*,std::uint32_t)>(widget->Vtable[slot])(widget,1);Post_GUI_Item_Clicked_UQ(&mode()->Story,name.c_str());}else flag(widget,slot,1);}game_stl::Tidy(&name);game_stl::Tidy(&value);};
 if(!ui->Enabled||ui->Disabled)return 0;
 if(*engine::tutorial::Field<std::uint8_t>(0x42)){ui->ClickState=0;ui->LeftPressed=ui->RightPressed=0;ui->NotifyDrop=0;ui->BoxPressed=ui->BoxDragging=0;select(nullptr,reinterpret_cast<std::uintptr_t>(mouse));if(event==7)Clear_Text_Button_Entries_VV(self,1);return 0;}
 switch(event){
 case 0:{story("click");if(ui->ShowButtons)for(auto& b:ui->Buttons)if(b.Visible){Set_Flag_Pair(b.Widget,1);b.Visible=0;b.Active=0;}ui->DoubleClick=0;if(hitTest(reinterpret_cast<void**>(&hit))){if(!ui->Selected||!(ui->Selected->Flags&8)){if(hit){auto* w=hit->Parent?hit->Parent:hit;notify(w,64,false);}if(ui->Selected){Set_Drag_Position_SY(ui->Selected,mouse);if(group(ui->Selected))for(std::int32_t i=0;i<ui->SelectedCount;++i)if(ui->SelectedItems[i]!=ui->Selected)Set_Drag_Position_SY(ui->SelectedItems[i],mouse);}}return 1;}
 if(!ui->MouseWidget)return 0;flag(ui->MouseWidget,64,1);select(ui->MouseWidget);if(!ui->Selected)return 0;Set_Drag_Position_SY(ui->Selected,mouse);auto kind=ui->Selected->Kind;if(kind==0x1f2){story("start_fleet_drag");return Select_Root_Component_UM(self);}if(kind!=0x202)return 0;auto index=root(ui->Selected);if(index>=0){auto* target=ui->Planets[index].Object;if(Relate_Flag_Owner_Pair_Entry(target,player(),0)){story("start_land_drag");return Select_Root_Component_UM(self);}}select(nullptr);error();return 0;}
 case 1:{ui->Moved=0;placement();if(ui->DoubleClick){ui->LeftPressed=0;if(hitTest(reinterpret_cast<void**>(&hit))){select(nullptr);ui->BoxPressed=ui->BoxDragging=0;return 1;}return cancel();}if(ui->BoxPressed&&ui->BoxDragging){ui->LeftPressed=0;Complete_Drag_Selection_TH(self);refresh();return 1;}
 if(hitTest(reinterpret_cast<void**>(&hit))){std::uint8_t result=1;if(!hit){if(ui->Selected)select(nullptr);}else if(ui->Selected&&(ui->Selected->Flags&8)){
 // Signature from 0x1402f717f and 0x1402f71cd: slot69, rcx destination, rdx dragged widget, r8 zero/primary widget, unused return.
 reinterpret_cast<void(*)(void*,void*,void*)>(hit->Vtable[69])(hit,ui->Selected,nullptr);if(group(ui->Selected))for(std::int32_t i=0;i<ui->SelectedCount;++i){auto* w=ui->SelectedItems[i];if(w!=ui->Selected){reinterpret_cast<void(*)(void*,void*,void*)>(hit->Vtable[69])(hit,w,ui->Selected);w=ui->SelectedItems[i];reinterpret_cast<void(*)(void*)>(w->Vtable[19])(w); /* signature from call site 0x1402f71e1: rcx only */}}select(nullptr);if(ui->NotifyDrop&&ui->OnDrop)ui->OnDrop(); // signature from 0x1402f7216: no defined argument registers after Select_Component.
 ui->SelectedCount=0;
 }else{bool blocked=false;if(hit->Kind==0xf3){bool allowed=reimpl::original<bool(*)(void*,std::uint32_t)>(0x14028aec0)(engine::modes::Manager_Field<void,0x0>(),static_cast<std::uint32_t>(player()));if(allowed){auto* m=mode();std::int32_t kind=m?reinterpret_cast<std::int32_t(*)(void*)>(m->Vtable[28])(m):*engine::modes::Manager_Field<std::int32_t,0x1c>(); /* signature from call site 0x1402f7266: rcx mode, eax kind */if(kind==2)blocked=GameMode_Player_Has_Active_Ability_OR(mode(),player());}if(!blocked)blocked=ui->CanClick(); /* signature from 0x1402f729c: no defined args after prior calls */}if(blocked)result=0;else{select(nullptr);notify(hit,65,true);}}
 ui->LeftPressed=0;ui->NotifyDrop=0;ui->BoxPressed=ui->BoxDragging=0;refresh();return result;}
 // Only a released orbital fleet can initiate a jump. The hit-test can
 // report a blocked pad even when the ordinary hover callback rejected it.
 if(ui->Selected && ui->Selected->Kind==0x1f2 && engine::hyper_jump::Enabled() && ui->Planets) {
    auto* pad=hit ? hit : ui->MouseWidget;
    const int row=root(ui->Selected);
    const auto slot=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(ui->Selected),1);
    if(row>=0 && row<ui->PlanetCount && slot<3 && ui->Planets[row].Slots[slot]==ui->Selected) {
        auto& held=ui->Planets[row];
        void* target=nullptr;
        if(pad && (pad->Kind==0x1f2 || pad->Kind==0x202)) {
            const int index=root(pad);
            if(index>=0 && index<ui->PlanetCount) target=ui->Planets[index].Object;
        } else if(!pad && mode()) {
            void* model=nullptr;
            auto* picked=static_cast<Target*>(Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0>(),mouse,&model));
            if(picked && picked->Category!=-1) target=picked;
        }
        if(target && engine::hyper_jump::Try_Drop(held.Fleets[slot],held.Object,target))return cancel();
    }
 }
 if(ui->MouseWidget&&ui->Selected){auto kind=ui->MouseWidget->Kind,selectedKind=ui->Selected->Kind;if(kind==0x1f2){if(selectedKind==0x1f2){Drop_Fleet_Between_Slots_YD(self);refresh();return cancel();}if(selectedKind==0x202){Move_Selected_Fleet_WS(self);refresh();return cancel();}}else if(kind==0x202){if(selectedKind==0x1f2){Handle_Invasion_Selection_TA(self);refresh();return cancel();}if(selectedKind==0x202&&ui->MouseWidget!=ui->Selected){auto a=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(ui->Selected),0),b=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(ui->MouseWidget),0);auto* from=ui->Planets[a].Object;auto* to=ui->Planets[b].Object;Debug_Printf_RZ("Moving land forces from %s to surface of %s\012",from->Type->Name.c_str(),to->Type->Name.c_str());Post_Fleet_Move_Commands_WI(self,nullptr,from,2,to,1,nullptr);refresh();return cancel();}}else if(kind==0x206)Handle_Fleet_Drop_XL(self,ui->MouseWidget,ui->Selected);refresh();return cancel();}
 if(!ui->SpecialA&&!ui->SpecialB){auto* selected=ui->Selected;if(selected){if(selected->Kind==0x202){if(ui->WorldTarget&&ui->WorldTarget->Category!=-1){auto index=root(selected);auto* from=ui->Planets[index].Object;if(from!=static_cast<void*>(ui->WorldTarget))Post_Fleet_Move_Commands_WI(self,nullptr,from,2,ui->WorldTarget,0,nullptr);return cancel();}}else if(static_cast<std::uint32_t>(selected->Kind-0x21a)<0x14){Place_Selected_Campaign_Object_TH(self);return complete();}}if(ui->MouseWidget&&ui->MouseWidget->Kind==0x20c){flag(ui->MouseWidget,65,1);Post_GUI_Item_Clicked_UQ(&mode()->Story,Text_CStr_Or_Null_Entry(ui->MouseWidget));}return cancel();}
 if(ui->SpecialA){if(!mode()){release(ui->PreviewA);ui->SpecialA=0;if(!ui->SpecialB)return cancel();}else{Vec_AAA point;Screen_Terrain_Point_TA(mode(),static_cast<std::int32_t>(ui->Mouse.X),static_cast<std::int32_t>(ui->Mouse.Y),&point.X);void* table=mode()->SpecialA;if(!table)return complete();if(!Position_Is_Outside_Protection_OR(table,player(),&point.X)){error();return complete();}void* allocation=game_stl::Game_New(0x58);void* command=allocation?reimpl::original<void*(*)(void*)>(0x140524560)(allocation):nullptr;reimpl::original<void(*)(void*,const void*)>(0x1405247a0)(command,&point);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),command);reimpl::original<void(*)(void*,std::int32_t)>(0x140495360)(table,player());removePreview(ui->PreviewA,true);ui->SpecialA=0;return complete();}}
 if(!mode()){release(ui->PreviewB);ui->SpecialB=0;return cancel();}Vec_AAA point;Screen_Terrain_Point_TA(mode(),static_cast<std::int32_t>(ui->Mouse.X),static_cast<std::int32_t>(ui->Mouse.Y),&point.X);void* table=mode()->SpecialB;if(!table)return complete();if(!Point_Outside_Object_Radii_OQ(table,player(),&point.X)){error();return complete();}void* allocation=game_stl::Game_New(0x58);void* command=allocation?reimpl::original<void*(*)(void*)>(0x14052afc0)(allocation):nullptr;reimpl::original<void(*)(void*,const void*)>(0x1405247a0)(command,&point);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),command);reimpl::original<void(*)(void*,std::int32_t)>(0x1405295f0)(table,player());removePreview(ui->PreviewB,true);ui->SpecialB=0;return complete();}
 case 2:{story("click");placement();if(!hitTest(reinterpret_cast<void**>(&hit)))return 0;if(hit)notify(hit,67,false);auto* widget=ui->TooltipA;if(widget&&widget->Position.X<0){Vec_AAA origin,direction;Camera_Pixel_Ray_RY(ui->Camera,static_cast<std::int32_t>(mouse[0]),static_cast<std::int32_t>(mouse[1]),&origin.X,&direction.X);auto* r=rectangle(ui->TooltipA);const float y=(8.0f*768.0f/ui->ScaleY)*3.0f+r->Height/2.0f;
 const float x=8.0f*1024.0f/ui->ScaleX+r->Width/2.0f;
 origin.X=origin.X+x;origin.Y=origin.Y-y;origin.Z=0;Snap_Position_To_Cell_CO(self,&origin.X,r->Width,r->Height);Point point{0,0};Project_World_Point_BW(ui->Camera,&origin,&point.X,&point.Y,nullptr);point.X*=ui->ScaleX;point.Y*=ui->ScaleY;Set_Component_Position_OQ(ui->TooltipA,&point.X,nullptr,1);}return 1;}
 case 3:{ui->Moved=0;if(hitTest(reinterpret_cast<void**>(&hit))){if(hit)notify(hit,66,false);ui->RightPressed=0;refresh();return 1;}struct Player {std::uint8_t Pad[0x68];void* Type;};struct Type {std::uint8_t Pad[0x2000];void* SoundA;std::uint8_t Pad2008[0x48];void* SoundB;};static_assert(offsetof(Player,Type)==0x68);static_assert(offsetof(Type,SoundA)==0x2000);static_assert(offsetof(Type,SoundB)==0x2050);auto cancelSound=[&](bool second){auto* p=static_cast<Player*>(Current_Pointer(::players::Primary_Field<void>()));if(p){auto* t=static_cast<Type*>(p->Type);void* sound=second?t->SoundB:t->SoundA;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0,0,0);}};if(ui->SpecialA){removePreview(ui->PreviewA,true);cancelSound(false);ui->SpecialA=0;}if(ui->SpecialB){removePreview(ui->PreviewB,true);cancelSound(true);ui->SpecialB=0;}refresh();ui->RightPressed=0;return 0;}
 case 4:case 5:{ui->DoubleClick=1;if(!hitTest(reinterpret_cast<void**>(&hit))||!hit)return 0;if(hit->Kind==0xf1){CommandBar_Map_Click_OR(self,1,event==4?1:0,1);return 1;}if(hit->Kind==0xf3){flag(hit,event==4?65:66,1);return 1;}notify(hit->Parent?hit->Parent:hit,event==4?65:66,false);return 1;}
 case 7:{
 if(!hitTest(nullptr)&&!ui->MouseWidget&&!ui->WorldTarget)Clear_Text_Button_Entries_VV(self,1);
 auto* selected=ui->Selected;const float one=(1.0f),three=(3.0f),threshold=(12.0f);
 if(selected){if(selected->Flags&8){Set_Component_Position_OQ(selected,mouse,ui->MouseWidget,1);std::uint8_t enabled=0;if(ui->AllowDrag&&reimpl::original<bool(*)(void*)>(0x14034b330)(ui->Selected)){enabled=1;struct State {std::uint8_t Pad[0x44];std::int32_t Mode;};static_assert(offsetof(State,Mode)==0x44);if(ui->Enabled==1&&(engine::graphics::Galactic_Camera<State>())->Mode==3){auto* other=reinterpret_cast<Widget*>(leaf_c::Global_Table72_Value(0x79));if(ui->Selected->Identity==other->Identity)Link_Owner_Matching_Objects_TC(self,ui->Selection);}}dragFlag(ui->Selected,enabled);if(group(ui->Selected))for(std::int32_t i=0;i<ui->SelectedCount;++i){auto* w=ui->SelectedItems[i];auto* primary=ui->Selected;if(w!=primary){Point point=primary->Position;Set_Component_Position_OQ(w,(primary->Flags&1)?&point.X:mouse,ui->MouseWidget,0);dragFlag(ui->SelectedItems[i],enabled);}}}else{float y=mouse[1]-selected->Position.Y,x=mouse[0]-selected->Position.X;if(std::sqrt(y*y+x*x)>threshold){auto* w=ui->Selected;/* signature from 0x1402f8059: slot59 RCX widget, EAX enum */if(reinterpret_cast<std::int32_t(*)(void*)>(w->Vtable[59])(w)!=3&&!group(ui->Selected))flag(ui->Selected,65,1);flag(ui->Selected,17,1);if(group(ui->Selected))for(std::int32_t i=0;i<ui->SelectedCount;++i)if(ui->SelectedItems[i]!=ui->Selected)flag(ui->SelectedItems[i],17,1);game_stl::String sound;game_stl::Construct_Empty(&sound);std::memcpy(sound.Buffer,"GUI_Drag_Fleet",14);sound.Buffer[14]=0;sound.Size=14;Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0,0,0);game_stl::Tidy(&sound);Debug_Printf_RZ("Now dragging %s\012",Text_CStr_Or_Null_Entry(ui->Selected));}}}
 else if(ui->LeftPressed||ui->RightPressed){bool left=ui->LeftPressed!=0;if(hitTest(reinterpret_cast<void**>(&hit))&&hit&&hit->Kind==0xf1){bool move=ui->Moved!=0;if(!move){float x=mouse[0]-ui->PressPoint.X,y=mouse[1]-ui->PressPoint.Y;move=std::sqrt(x*x+y*y)>threshold;if(move)ui->Moved=1;}if(move)CommandBar_Map_Click_OR(self,0,left?1:0,0);}}
 else if(ui->BoxPressed&&!ui->BoxDragging){float x=ui->Mouse.X-ui->DragStart.X,y=ui->Mouse.Y-ui->DragStart.Y;if(std::sqrt(x*x+y*y)>threshold){ui->BoxDragging=1;if(!ui->BoxOutline){float minX=ui->DragStart.X<ui->Mouse.X?ui->DragStart.X:ui->Mouse.X,minY=ui->DragStart.Y<ui->Mouse.Y?ui->DragStart.Y:ui->Mouse.Y;float sx=ui->ScaleX,sy=ui->ScaleY;float x0=minX/sx,y0=minY/sy;float color[4];Copy_Float4(color,engine::config::Game_Constants_Field<float,0x324>());void* outline=nullptr;if(void* a=game_stl::Game_New(0x78)){float copy[4];Copy_Float4(copy,color);outline=Construct_Draw_Rect_KX(a,x0,y0,three/sx,three/sy,copy,0,(0x1.6f0068p-10f));}color[3]=(0x1.99999ap-3f);ui->BoxOutline=outline;void* fill=nullptr;if(void* a=game_stl::Game_New(0x50)){float copy[4];Copy_Float4(copy,color);fill=FillRect_Construct_JK(a,one/sx+x0,one/sy+y0,one/sx,one/sy,copy);}ui->BoxFill=fill;reimpl::original<void(*)(void*,void*)>(0x14025c080)(ui->Scene,ui->BoxOutline);reimpl::original<void(*)(void*,void*)>(0x14025c080)(ui->Scene,ui->BoxFill);}}}
 if(ui->BoxDragging&&ui->BoxOutline&&ui->BoxFill){auto min=[](float a,float b){return a<b?a:b;};auto max=[](float a,float b){return a>b?a:b;};float y=min(ui->DragStart.Y,ui->Mouse.Y),x=min(ui->DragStart.X,ui->Mouse.X);float height=max(three,max(ui->DragStart.Y,ui->Mouse.Y)-y),width=max(three,max(ui->DragStart.X,ui->Mouse.X)-x);float sx=ui->ScaleX,sy=ui->ScaleY;
 // Signatures from call sites 0x1402f8579/85bf (slot2) and 0x1402f8597/85e7 (slot4): rcx primitive, xmm1/xmm2 coordinates or dimensions, no defined integer arguments.
 auto set=[](void* p,std::size_t slot,float a,float b){(*static_cast<void(***)(void*,float,float)>(p))[slot](p,a,b);};set(ui->BoxOutline,2,x/sx,y/sy);set(ui->BoxOutline,4,width/sx,height/sy);set(ui->BoxFill,2,(x+one)/sx,(y+one)/sy);set(ui->BoxFill,4,(width-one)/sx,(height-one)/sy);}
 bool found=hitTest(reinterpret_cast<void**>(&hit));if((found?hit:ui->MouseWidget)!=ui->Hovered)Clear_Text_Button_Entries_VV(self,0);if(!ui->ViewState)Clear_UI_Entries_BW(self);Vec_AAA origin,direction;Camera_Pixel_Ray_RY(ui->Camera,static_cast<std::int32_t>(mouse[0]),static_cast<std::int32_t>(mouse[1]),&origin.X,&direction.X);
 auto destroyTooltip=[&](Widget*& p){if(p){BaseComponent_Destroy_SF(p);game_stl::Game_Delete(p,0xc8);}p=nullptr;ui->MouseWidget=nullptr;};if(ui->TooltipA){auto* r=rectangle(ui->TooltipA);float z=r->Position.Z-origin.Z;float x=r->Position.X-origin.X,y=r->Position.Y-origin.Y;float extent=(r->Width*r->Scale)*5.0f;extent=extent*r->Height*r->Scale;if((x*x+y*y)+z*z>extent)destroyTooltip(ui->TooltipA);}if(ui->TooltipB){auto* r=rectangle(ui->TooltipB);float h=(r->Height*r->Scale)*4.0f,w=r->Width*r->Scale;float y=r->Position.Y-origin.Y;double x=static_cast<double>(r->Position.X-origin.X);if(static_cast<float>(foundation::Absolute(x))>w||static_cast<float>(foundation::Absolute(static_cast<double>(y)))>h)destroyTooltip(ui->TooltipB);}return 0;}
 default:return 0;
 }
}
REIMPL_REPLACE(0x1402f6c30,leaf::Handle_Mouse_Event_AAA);
} // namespace leaf
