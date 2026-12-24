#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/events/ev_a/tactical_special_ability_event.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
// Recovered leaf_zz functions; original names unknown unless noted.
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
namespace {
struct Vec3_ZZ { float X,Y,Z; };
struct Vec3_Output_ZZ {Vec3_ZZ Value;std::uint32_t Padding;};
static_assert(sizeof(Vec3_Output_ZZ)==16);
static_assert(sizeof(Vec3_ZZ)==12);
// Receiver of 14013d340: resource interface at +38.
struct Cube_Target_ZZ { std::uint8_t Pad[0x38]; void* Resource; };
FIELD(Cube_Target_ZZ,Resource,0x38);
// TacticalSpecialAbilityEventClass fields, from 140429cb0.
struct Barrage_Event_ZZ { std::uint8_t Pad[0x48]; std::uint32_t Target; std::uint8_t Pad4c[0x20c]; Vec3_ZZ Position; std::int32_t Owner; };
FIELD(Barrage_Event_ZZ,Target,0x48); FIELD(Barrage_Event_ZZ,Position,0x258); FIELD(Barrage_Event_ZZ,Owner,0x264);
struct Registry_Holder_ZZ { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(Registry_Holder_ZZ,Registry,0x18);
struct Object_Id_ZZ { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x24]; Vec3_ZZ Position; };
FIELD(Object_Id_ZZ,Id,0x50); FIELD(Object_Id_ZZ,Position,0x78);
struct Damage_Owner_ZZ { std::uint8_t Pad[0x5c]; float Health; std::uint8_t Pad60[0x340]; std::uint8_t Flags; };
FIELD(Damage_Owner_ZZ,Health,0x5c); FIELD(Damage_Owner_ZZ,Flags,0x3a0);
struct Behavior_Owner_ZZ { std::uint8_t Pad[0x28]; Damage_Owner_ZZ* Owner; };
FIELD(Behavior_Owner_ZZ,Owner,0x28);
// MovementCoordinatorClass, RTTI 14087b278; its two pointer vectors.
struct Coordinator_ZZ { void* VTable; void* Links; game_stl::Vector<void*> Members; game_stl::Vector<void*> Orders; };
FIELD(Coordinator_ZZ,VTable,0); FIELD(Coordinator_ZZ,Members,0x10); FIELD(Coordinator_ZZ,Orders,0x28);
}
namespace leaf {
std::uint8_t Render_Cube_If_Ready_ZZ(void* self,void* depth,void* scene,const float* position) {
    if (!self) return 0;
    void* resource=static_cast<Cube_Target_ZZ*>(self)->Resource;
    if (!resource) return 0;
    // Signature from call site 14013d371: RCX resource; untouched RDX/R8/R9 are entry arguments; EAX tested.
    using Ready=std::int32_t(*)(void*,void*,void*,const float*);
    if ((*static_cast<Ready**>(resource))[6](resource,depth,scene,position)!=1) return 0;
    return Render_Cube_Faces_ZT(self,depth,scene,position);
}
REIMPL_REPLACE(0x14013d340,leaf::Render_Cube_If_Ready_ZZ);
void Initialize_Barrage_Target_ZZ(void* self) {
    auto* event=static_cast<Barrage_Event_ZZ*>(self);
    auto quantize=net::Quantize_Range;
    auto* grid=net::Event_Quantizers().data();
    event->Position.X=quantize(grid,event->Position.X,1);
    event->Position.Y=quantize(grid,event->Position.Y,2);
    event->Position.Z=quantize(grid,event->Position.Z,3);
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),"Dummy_Barrage_Target");
    Vec3_ZZ orientation{0,0,0};
    auto* game=*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>();
    auto* object=static_cast<Object_Id_ZZ*>(Create_Object_ZI(game->Registry,type,event->Owner,&event->Position,&orientation,1,0));
    event->Target=object->Id;
    Execute_Group_Attack_ZS(self);
}
REIMPL_REPLACE(0x140429cb0,leaf::Initialize_Barrage_Target_ZZ);
void Kill_Behavior_Owner_ZZ(void* self) {
    auto* behavior=static_cast<Behavior_Owner_ZZ*>(self);
    if (!behavior->Owner) return;
    Take_Damage_ZT(behavior->Owner,1,behavior->Owner->Health,nullptr,nullptr,nullptr,nullptr,0,1,0xffffffff,0,nullptr,0,nullptr);
    if (!(behavior->Owner->Flags&0x40))
        Take_Damage_ZT(behavior->Owner,1,behavior->Owner->Health,nullptr,nullptr,nullptr,nullptr,0,1,0xffffffff,0,nullptr,0,nullptr);
}
REIMPL_REPLACE(0x140638bc0,leaf::Kill_Behavior_Owner_ZZ);
void Issue_Selected_Object_Order_ZZ(void* self,void* object,std::uint8_t move) {
    if (!object) return;
    Clear_Selection_And_Release_Objects_BV(self);
    if (!Has_Inactive_Local_Object_QD()) {
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
        return;
    }
    void* order=reimpl::call<void*>(0x140769c58,std::uint64_t{0x250});
    if (order) order=reimpl::original<void*(*)(void*)>(0x1403aee50)(order);
    reimpl::original<void(*)(void*,std::uint32_t,void*)>(0x1403af190)(order,static_cast<Object_Id_ZZ*>(object)->Id,nullptr);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),order);
    if (move==1) { Vec3_ZZ position=static_cast<Object_Id_ZZ*>(object)->Position; Play_Selection_Move_ZQ(self,&position.X); }
}
REIMPL_REPLACE(0x14003bc30,leaf::Issue_Selected_Object_Order_ZZ);
std::uintptr_t Mark_Obstacle_Owner_ZZ(void* self,void* object) {
    // 14001fa90 is the empty guard-check stub. The recovered callee is void;
    // no caller can use its residual RAX (CODEX_INDIRECT rule 5).
    if (object) Mark_Object_Terrain_ZQ(self,object);
    return 0;
}
REIMPL_REPLACE(0x1404f8800,leaf::Mark_Obstacle_Owner_ZZ);
void* Destroy_Movement_Coordinator_ZZ(void* self,std::uint32_t flags) {
    Destroy_Movement_Coordinator_AAE(self);
    if(flags&1) game_stl::Game_Delete(self,0xb8);
    return self;
}
REIMPL_REPLACE(0x1404f6a60,leaf::Destroy_Movement_Coordinator_ZZ);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
namespace {
// ProjectileBehaviorClass animation state, 14071ed40.
struct Projectile_Behavior_ZZ {
 std::uint8_t Pad[0xa0]; void* Owner; std::uint64_t ValueA8; std::uint8_t Padb0[0x20]; std::uint64_t ValueD0;
 std::int32_t Group; std::uint32_t Animation; float Speed; std::uint8_t Pade4[0x2c]; void* Audio; std::uint8_t Pad118[8];
 std::uint8_t Failed; std::uint8_t Pad121[3]; std::int32_t Count; std::uint32_t Category; std::uint32_t Frame;
};
FIELD(Projectile_Behavior_ZZ,Owner,0xa0); FIELD(Projectile_Behavior_ZZ,ValueA8,0xa8); FIELD(Projectile_Behavior_ZZ,ValueD0,0xd0);
FIELD(Projectile_Behavior_ZZ,Group,0xd8); FIELD(Projectile_Behavior_ZZ,Animation,0xdc); FIELD(Projectile_Behavior_ZZ,Speed,0xe0);
FIELD(Projectile_Behavior_ZZ,Audio,0x110); FIELD(Projectile_Behavior_ZZ,Failed,0x120); FIELD(Projectile_Behavior_ZZ,Count,0x124);
FIELD(Projectile_Behavior_ZZ,Category,0x128); FIELD(Projectile_Behavior_ZZ,Frame,0x12c);
struct Scale_Record_ZZ { void* Object; std::uint8_t Pad08[0x10]; std::uint32_t Category; std::uint32_t Scale; std::uint64_t Value20; void* Value28; std::uint32_t Value30; std::uint32_t Value34; std::uint64_t Value38; std::uint8_t Tail40[0x10]; };
FIELD(Scale_Record_ZZ,Object,0); FIELD(Scale_Record_ZZ,Category,0x18); FIELD(Scale_Record_ZZ,Value20,0x20); FIELD(Scale_Record_ZZ,Value38,0x38); static_assert(sizeof(Scale_Record_ZZ)==0x50);
// GameObjectClass owned rendering/behavior fields used in 14039fc90.
struct Render_Object_ZZ { std::uint8_t Pad[0x100]; void* Ability; std::uint8_t Pad108[0x198]; void* Model; void* SecondaryModel; std::uint8_t Pad2b0[8]; void* Mode; std::uint8_t Pad2c0[0x10]; void* Attachments; };
FIELD(Render_Object_ZZ,Ability,0x100); FIELD(Render_Object_ZZ,Model,0x2a0); FIELD(Render_Object_ZZ,SecondaryModel,0x2a8); FIELD(Render_Object_ZZ,Mode,0x2b8); FIELD(Render_Object_ZZ,Attachments,0x2d0);
struct Secondary_Model_ZZ { std::uint8_t Pad[0x40]; void* ReleaseInterface; }; FIELD(Secondary_Model_ZZ,ReleaseInterface,0x40);
struct Dynamic_Pointers_ZZ { void* VTable; void** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(Dynamic_Pointers_ZZ,Data,8); FIELD(Dynamic_Pointers_ZZ,Count,0x10); FIELD(Dynamic_Pointers_ZZ,CapacityFlags,0x14);
struct Ability_Link_ZZ { std::uint8_t Pad[8]; std::uint8_t Link[0x20]; }; FIELD(Ability_Link_ZZ,Link,8);
// Tactical GUI fields reset by 1402f8ea0.
struct Tactical_Panel_ZZ { std::uint8_t Pad[0x2030]; void* Selection; std::uint8_t Pad2038[0x168]; void* Active; std::uint8_t Pad21a8[0x4f1]; std::uint8_t Disabled; };
FIELD(Tactical_Panel_ZZ,Selection,0x2030); FIELD(Tactical_Panel_ZZ,Active,0x21a0); FIELD(Tactical_Panel_ZZ,Disabled,0x2699);
struct Widget_ZZ { std::uint8_t Pad[0xac]; std::uint32_t ValueAc; std::uint8_t Padb0[4]; std::uint32_t ValueB4; std::uint8_t Padb8[8]; std::uint8_t Flags; };
FIELD(Widget_ZZ,ValueAc,0xac); FIELD(Widget_ZZ,ValueB4,0xb4); FIELD(Widget_ZZ,Flags,0xc0);
}
namespace leaf {
std::uint8_t Start_Projectile_Animation_ZZ(void* self,std::uint32_t frame) {
 auto* s=static_cast<Projectile_Behavior_ZZ*>(self);
 if(!Change_Object_Animation_YF(s->Owner,s->Group,s->Animation,0,0.1f,s->Speed,0,0,0,0)) {
  if(Change_Object_Animation_YF(s->Owner,5,0xffff,0,0.1f,s->Speed,0,0,0,0)!=1){s->Failed=1;return 0;}
  s->Group=5;s->Animation=0xffff;
 }
 if(s->Audio)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),s->Audio,s->Owner,0.0f,0);
 Scale_Record_ZZ record;
 Construct_Object_Scale_Record_WS(&record,nullptr);
 record.Object=s->Owner;record.Category=s->Category;record.Value20=s->ValueA8;record.Value38=s->ValueD0;
 Spawn_Projectile_ZU(&record);
 Set_Muzzle_Flash_Visibility_CM(self,1);++s->Count;s->Frame=frame;return 1;
}
REIMPL_REPLACE(0x14071ed40,leaf::Start_Projectile_Animation_ZZ);
void Release_Object_Resources_ZZ(void* self) {
 auto* s=static_cast<Render_Object_ZZ*>(self);
 if(GameObjectClass_Get_Render_Scene_OZ(self))Remove_Attached_Model_PT(self);
 if(s->Model){
  // Signature from call site 14039fcbe: RCX model, slot 1, no result read.
  (*reinterpret_cast<void(***)(void*)>(s->Model))[1](s->Model);s->Model=nullptr;
 }
 Detach_And_Release_Game_Object_MG(s->Mode,self);
 if(s->SecondaryModel){auto* m=static_cast<Secondary_Model_ZZ*>(s->SecondaryModel);
  // Signature from call site 14039fcef: RCX secondary model +40, slot 1, no result read.
  (*reinterpret_cast<void(***)(void*)>(&m->ReleaseInterface))[1](&m->ReleaseInterface);s->SecondaryModel=nullptr;
 }
 Detach_All_Behaviors_SP(self);
 auto* list=static_cast<Dynamic_Pointers_ZZ*>(s->Attachments);
 if(list){
  while(list->Count>0){void* item=list->Data[0];if(item){
    // Signature from call site 14039fd34: RCX item and EDX deleting flag 1, destructor slot 0.
    (*reinterpret_cast<void*(***)(void*,std::uint32_t)>(item))[0](item,1);list=static_cast<Dynamic_Pointers_ZZ*>(s->Attachments);
   }
   if(list->Count>0){auto count=list->Count-1;if(count){if(list->CapacityFlags&0x80000000)std::memmove(list->Data,list->Data+1,static_cast<std::size_t>(count)*8);else for(std::int32_t i=0;i<count;++i)list->Data[i]=list->Data[i+1];}--list->Count;}
   list=static_cast<Dynamic_Pointers_ZZ*>(s->Attachments);
  }
  if(list){
   // Signature from call site 14039fdbc: RCX list, EDX deleting flag 1, destructor slot 0.
   (*reinterpret_cast<void*(***)(void*,std::uint32_t)>(list))[0](list,1);
  }s->Attachments=nullptr;
 }
 Initialize_Game_Object_ZM(self,0,0,0);
 if(s->Ability)reimpl::original<void(*)(void*,void*)>(0x14037c980)(static_cast<Ability_Link_ZZ*>(s->Ability)->Link,self);
}
REIMPL_REPLACE(0x14039fc90,leaf::Release_Object_Resources_ZZ);
void Reset_Tactical_Panel_ZZ(void* self) {
 auto* s=static_cast<Tactical_Panel_ZZ*>(self);if(s->Disabled)return;
 Refresh_Tactical_Viewport_ZN(self,1);
 float upper[2]={0,0},lower[2]={0,0};Credits_Screen_Bounds_RP(self,upper,lower);
 std::memcpy(engine::graphics::Radar_Field<void,0xe4>(),lower,8);std::memcpy(engine::graphics::Radar_Field<void,0xec>(),upper,8);
 Update_Radar_Bounds_QK(engine::graphics::Radar_Field<void,0x0>(),lower,upper);
 void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x204));
 if(widget){
  // Signature from call site 1402f8f4b: RCX widget, DL=1; R8 is only vtable scratch. Slot 15.
  (*reinterpret_cast<void(***)(void*,std::uint8_t)>(widget))[15](widget,1);
 }
 auto* display=reinterpret_cast<Widget_ZZ*>(leaf_c::Global_Table72_Value(0xe8));
 if(display){display->Flags&=0xef;display->ValueB4=0;display->ValueAc=0;}
 Hide_Panel_Widgets_TB(self);s->Active=nullptr;s->Selection=nullptr;
 widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x218));
 if(widget){Vec3_ZZ scale{1,1,1},position{0,0,0};
  // Signature from call site 1402f8fd6: RCX widget, RDX position, R8 scale; R9 is vtable scratch. Slot 25.
  (*reinterpret_cast<void(***)(void*,const Vec3_ZZ*,const Vec3_ZZ*)>(widget))[25](widget,&position,&scale);
 }
 Hide_Panel_Widgets_TB(self);
}
REIMPL_REPLACE(0x1402f8ea0,leaf::Reset_Tactical_Panel_ZZ);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cmath>
namespace {
// GameObjectClass fields used by the proximity-death callback.
struct Proximity_Object_ZZ { std::uint8_t Pad[0x58]; std::uint32_t Owner; std::uint8_t Pad5c[0x1c]; Vec3_ZZ Position; std::uint8_t Pad84[0x19c]; void* Proximity; std::uint8_t Pad228[0x78]; void* Model; std::uint8_t Pad2a8[0x8b]; std::int8_t Locomotor; std::uint8_t Pad334[6]; std::int8_t Contained; std::uint8_t Pad33b[0x65]; std::uint8_t Flags; };
FIELD(Proximity_Object_ZZ,Owner,0x58); FIELD(Proximity_Object_ZZ,Position,0x78); FIELD(Proximity_Object_ZZ,Proximity,0x220); FIELD(Proximity_Object_ZZ,Model,0x2a0); FIELD(Proximity_Object_ZZ,Locomotor,0x333); FIELD(Proximity_Object_ZZ,Contained,0x33a); FIELD(Proximity_Object_ZZ,Flags,0x3a0);
struct Proximity_State_ZZ { std::uint8_t Pad[0xc]; float Radius; std::uint8_t Pad10[0x10]; std::uint32_t Frame; };
FIELD(Proximity_State_ZZ,Radius,0xc); FIELD(Proximity_State_ZZ,Frame,0x20);
struct Object_Ring_Node_ZZ { Object_Ring_Node_ZZ* Previous; Object_Ring_Node_ZZ* Next; void* Chain; void* ObjectMember; };
FIELD(Object_Ring_Node_ZZ,Next,8); FIELD(Object_Ring_Node_ZZ,ObjectMember,0x18);
struct Object_Registry_ZZ { std::uint8_t Pad[0x40]; Object_Ring_Node_ZZ Objects; }; FIELD(Object_Registry_ZZ,Objects,0x40);
struct Control_ZZ { void* VTable; std::uint8_t Pad08[0x10]; std::int32_t Enabled; std::int32_t Owner; std::uint8_t Pad20[4]; std::int32_t Timer; std::int32_t Counter; std::uint8_t Pad2c[0xc]; void** Members; std::int32_t Count; std::uint8_t Pad44[0x3a]; std::uint8_t Locked; };
FIELD(Control_ZZ,Enabled,0x18); FIELD(Control_ZZ,Owner,0x1c); FIELD(Control_ZZ,Timer,0x24); FIELD(Control_ZZ,Counter,0x28); FIELD(Control_ZZ,Members,0x38); FIELD(Control_ZZ,Count,0x40); FIELD(Control_ZZ,Locked,0x7e);
struct Player_Record_ZZ { std::uint8_t Pad[0x68]; void* Type; }; FIELD(Player_Record_ZZ,Type,0x68);
struct Control_Type_ZZ { std::uint8_t Pad[0x2190]; float Delay; std::uint8_t Pad2194[0x3c]; void* LocalAudio; std::uint8_t Pad21d8[8]; void* AlliedAudio; };
FIELD(Control_Type_ZZ,Delay,0x2190); FIELD(Control_Type_ZZ,LocalAudio,0x21d0); FIELD(Control_Type_ZZ,AlliedAudio,0x21e0);
struct Audio_Object_ZZ { std::uint8_t Pad[0x298]; void* Type; }; FIELD(Audio_Object_ZZ,Type,0x298);
struct Audio_Type_ZZ { std::uint8_t Pad[0x1250]; void* Audio; }; FIELD(Audio_Type_ZZ,Audio,0x1250);
struct Area_Damage_ZZ { std::uint8_t Pad[0x1a8]; float Damage; }; FIELD(Area_Damage_ZZ,Damage,0x1a8);
struct Damage_List_ZZ { std::uint8_t Pad[0xf0]; game_stl::Vector<std::uint32_t> Damaged; }; FIELD(Damage_List_ZZ,Damaged,0xf0);
struct Area_Object_ZZ { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x24]; Vec3_ZZ Position; std::uint8_t Pad84[0x7c]; Damage_List_ZZ* Ability; };
FIELD(Area_Object_ZZ,Id,0x50); FIELD(Area_Object_ZZ,Position,0x78); FIELD(Area_Object_ZZ,Ability,0x100);
}
namespace leaf {
void Check_Proximity_Death_ZZ(void*,void* object,std::uint32_t frame) {
 auto* s=static_cast<Proximity_Object_ZZ*>(object);auto* state=static_cast<Proximity_State_ZZ*>(s->Proximity);
 if(!state || 0.0f>=state->Radius)return; // COMISS allows an unordered radius through this first gate.
 auto* game=*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>();auto* registry=static_cast<Object_Registry_ZZ*>(game->Registry);
 auto* sentinel=&registry->Objects;
 for(auto* node=sentinel->Next;node!=sentinel;node=node->Next){
  auto* candidate=node->ObjectMember?reinterpret_cast<Proximity_Object_ZZ*>(reinterpret_cast<std::uintptr_t>(node->ObjectMember)-0x18):nullptr;
  if(!candidate || (candidate->Flags&0xc2) || candidate->Contained!=-1 || candidate->Locomotor==-1 || !candidate->Model)continue;
  if(!Relate_Related_Owner_Pair_Entry(candidate,s->Owner,0))continue;
  float x=candidate->Position.X-s->Position.X,y=candidate->Position.Y-s->Position.Y,z=candidate->Position.Z-s->Position.Z;
  float distance=foundation::Square_Root((x*x+y*y)+z*z);
  if(Manager_Gated_Value(candidate)>distance)state->Frame=frame;
  if(!(state->Radius>=distance))continue;
  game_stl::String name;name.Pointer=nullptr;std::memcpy(name.Buffer,reimpl::at<void>(0x14085ae80),5);name.Buffer[5]=0;name.Size=5;name.Capacity=15;
  void* behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);
  if(behavior)Attach_Behavior_PU(s,behavior,0);else Destroy_Object_ZI(s,1);return;
 }
}
REIMPL_REPLACE(0x140637190,leaf::Check_Proximity_Death_ZZ);
void Begin_Control_For_Player_ZZ(void* self,std::int32_t owner) {
 if(owner==-1)return;auto* s=static_cast<Control_ZZ*>(self);
 // Signature from call site 1405350eb: RCX self and untouched EDX owner; EAX tested, slot 9.
 if((*reinterpret_cast<std::int32_t(***)(void*,std::int32_t)>(self))[9](self,owner)!=0 || s->Locked==1 || s->Counter>0 || s->Owner!=-1 || s->Enabled!=0)return;
 // Signature from call site 14053512e: RCX self, EDX owner, unused result; slot 8.
 (*reinterpret_cast<void(***)(void*,std::int32_t)>(self))[8](self,owner);
 auto* player=::players::Native_Index_Lookup<Player_Record_ZZ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner);
 auto* type=static_cast<Control_Type_ZZ*>(player->Type);s->Owner=owner;Collect_Eligible_World_Objects_KS(self);
 tiny::Set_Dword_Field<0x18>(self,1);
 s->Timer=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*type->Delay);
 // Signature from call site 14053517e: RCX self; RDX only vtable scratch, slot 10.
 (*reinterpret_cast<void(***)(void*)>(self))[10](self);
 Set_Object_List_Counters_PT(self,0);reimpl::original<void(*)(void*)>(0x14033fce0)(self);Move_To_Nearest_Targets_ZT(self);
 auto* current=static_cast<Player_Record_ZZ*>(Current_Pointer(::players::Primary_Field<void>()));type=static_cast<Control_Type_ZZ*>(current->Type);void* audio=nullptr;
 if(current==player){for(std::int32_t i=0;i<s->Count;++i){if(s->Members[i]){auto* t=static_cast<Audio_Type_ZZ*>(static_cast<Audio_Object_ZZ*>(s->Members[i])->Type);if(t->Audio){audio=t->Audio;break;}}}if(!audio)audio=type->LocalAudio;}
 else {if(collision::Owners_Related(current,player)!=1)return;audio=type->AlliedAudio;}
 if(audio)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),audio,0.0f,0,0);
}
REIMPL_REPLACE(0x1405350d0,leaf::Begin_Control_For_Player_ZZ);
std::uint32_t Apply_Area_Damage_ZZ(void* self,void* source,float radius) {
 if(!self||!source)return 0;
 auto* s=static_cast<Area_Object_ZZ*>(source);
 auto* ability=s->Ability;
 if(!ability)return 0;
 // Collect_Unlisted_First_MD grows this list with Resize_Pointer_Vector_BV.
 // Whirlwind uses the process heap for temporary targets.
 foundation::OwnedTrivialVector<Area_Object_ZZ*> objects;
 objects.IsAllocated=-1;
 if(!Collect_Unlisted_First_MD(self,source,radius,objects.Storage()))return 0;
 for(std::int32_t i=0;i<objects.Count();++i){
  auto* target=objects[i];
  if(!target)continue;
  Vec3_Output_ZZ rotation;
  Direction_To_Euler_BV(&rotation,&target->Position,&s->Position);
  Set_Object_Position_Pair(target,&rotation.Value.X);
  Take_Damage_ZT(target,2,static_cast<Area_Damage_ZZ*>(self)->Damage,source,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
  std::uint32_t id=target->Id;
  auto& ids=ability->Damaged;
  if(ids.Last==ids.End)Insert_Dword_Reallocate_TA(&ids,ids.Last,&id);
  else *ids.Last++=id;
 }
 return 1;
}
REIMPL_REPLACE(0x1406feb50,leaf::Apply_Area_Damage_ZZ);
}

#include "game/behaviors/behavior.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
namespace {
// Common MSVC ordered-map node links, as traversed by 140300c00/1403404c0.
struct Tree_Node_ZZ { Tree_Node_ZZ* Left; Tree_Node_ZZ* Parent; Tree_Node_ZZ* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1a[6]; };
FIELD(Tree_Node_ZZ,Left,0); FIELD(Tree_Node_ZZ,Parent,8); FIELD(Tree_Node_ZZ,Right,0x10); FIELD(Tree_Node_ZZ,Nil,0x19);static_assert(sizeof(Tree_Node_ZZ)==0x20);
Tree_Node_ZZ* Next_Node_ZZ(Tree_Node_ZZ* node){if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}else{auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}return node;}
struct Panel_Row_ZZ { void* Button; void* Component; std::uint8_t Removed; std::uint8_t Pad11[7]; };
FIELD(Panel_Row_ZZ,Button,0);FIELD(Panel_Row_ZZ,Component,8);FIELD(Panel_Row_ZZ,Removed,0x10);static_assert(sizeof(Panel_Row_ZZ)==0x18);
struct Panel_Node_ZZ { Tree_Node_ZZ Links; std::uint64_t Key; Panel_Row_ZZ* Row; }; FIELD(Panel_Node_ZZ,Key,0x20);FIELD(Panel_Node_ZZ,Row,0x28);
struct Panel_Map_ZZ { Tree_Node_ZZ* Head; std::uint64_t Size; };FIELD(Panel_Map_ZZ,Head,0);
struct Panel_Update_ZZ { std::uint8_t Pad[0x1ff8]; Panel_Map_ZZ Rows; std::uint8_t Pad2008[0xc0]; std::uint64_t Preview; std::uint8_t Pad20d0[0x4c]; std::int32_t Mode; std::uint8_t Pad2120[0xc]; Vec3_ZZ Position; std::uint8_t Pad2138[0x68]; void* Active; std::uint8_t Pad21a8[0x4f1]; std::uint8_t Disabled; std::uint8_t Pad269a; std::uint8_t State; };
FIELD(Panel_Update_ZZ,Rows,0x1ff8);FIELD(Panel_Update_ZZ,Preview,0x20c8);FIELD(Panel_Update_ZZ,Mode,0x211c);FIELD(Panel_Update_ZZ,Position,0x212c);FIELD(Panel_Update_ZZ,Active,0x21a0);FIELD(Panel_Update_ZZ,Disabled,0x2699);FIELD(Panel_Update_ZZ,State,0x269b);
struct Move_Object_ZZ { std::uint8_t Pad[0x78]; Vec3_ZZ Position; std::uint8_t Pad84[0x24]; void* Locomotor; std::uint8_t Padb0[0x60]; void* Group; std::uint8_t Pad118[0x180]; void* Type; std::uint8_t Pad2a0[0x10]; Move_Object_ZZ* Parent; std::uint8_t Pad2b8[0x90]; std::int8_t Team; };
FIELD(Move_Object_ZZ,Position,0x78);FIELD(Move_Object_ZZ,Locomotor,0xa8);FIELD(Move_Object_ZZ,Group,0x110);FIELD(Move_Object_ZZ,Type,0x298);FIELD(Move_Object_ZZ,Parent,0x2b0);FIELD(Move_Object_ZZ,Team,0x348);
struct Move_Type_ZZ { std::uint8_t Pad[0x15]; std::uint8_t Ground; };FIELD(Move_Type_ZZ,Ground,0x15);
struct Move_Locomotor_ZZ { std::uint8_t Pad[0x48]; std::int32_t State; std::uint8_t Pad4c[0x1a4]; void* Plan; };FIELD(Move_Locomotor_ZZ,State,0x48);FIELD(Move_Locomotor_ZZ,Plan,0x1f0);
struct Health_Record_ZZ { float Value; std::uint8_t Pad[0x2c]; };static_assert(sizeof(Health_Record_ZZ)==0x30);
struct Health_Node_ZZ { Tree_Node_ZZ Links; std::uint64_t Key; game_stl::Vector<Health_Record_ZZ> Values; };FIELD(Health_Node_ZZ,Values,0x28);
struct Health_Player_ZZ { std::uint8_t Pad[0x160]; Panel_Map_ZZ Health; float Minimum; float Maximum; std::uint8_t HasMinimum; std::uint8_t HasMaximum; };FIELD(Health_Player_ZZ,Health,0x160);FIELD(Health_Player_ZZ,Minimum,0x170);FIELD(Health_Player_ZZ,Maximum,0x174);FIELD(Health_Player_ZZ,HasMinimum,0x178);FIELD(Health_Player_ZZ,HasMaximum,0x179);
struct Cull_Object_ZZ { std::uint8_t Pad[0x54]; std::uint32_t Kind; std::uint8_t Pad58[0x2f0]; std::int8_t Team; };FIELD(Cull_Object_ZZ,Kind,0x54);FIELD(Cull_Object_ZZ,Team,0x348);
struct Control_Members_ZZ { std::uint8_t Pad[0x30]; Dynamic_Pointers_ZZ Members; };FIELD(Control_Members_ZZ,Members,0x30);
}
namespace leaf {
void Update_Tactical_Panel_Rows_ZZ(void* self){
 auto* s=static_cast<Panel_Update_ZZ*>(self);
 if(s->Mode==2)engine::ui::Refresh_Object_Icons(self);else if(s->Mode==3)Update_Ability_Rows_ZP(self);else if(s->Mode==1)Populate_Type_Buttons_VU(self);else return;
 if(s->State==2 || s->Disabled)return;
 for(auto* node=s->Rows.Head->Left;node!=s->Rows.Head;){auto* entry=reinterpret_cast<Panel_Node_ZZ*>(node);std::uint64_t key=entry->Key;auto* row=entry->Row;node=Next_Node_ZZ(node);
  if(!row->Removed){
   // Signatures from call sites 140300d53/140300d62: RCX respective widget only, slot 13, no result read.
   if(row->Button)(*reinterpret_cast<void(***)(void*)>(row->Button))[13](row->Button);
   if(row->Component)(*reinterpret_cast<void(***)(void*)>(row->Component))[13](row->Component);
  }else{
   if(row->Button){Destroy_Text_Button_VM(row->Button);game_stl::Game_Delete(row->Button,0x7e8);}if(row->Component)Destroy_Component_References_SY(row->Component,1);
   if(s->Active==row->Button)s->Active=nullptr;game_stl::Game_Delete(row,0x18);Erase_Qword_Key_LS(&s->Rows,&key);
  }
 }
 if(s->Preview){void* preview=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(*engine::modes::Manager_Field<void*,0x38>()));Preview_Selection_Placement_ZW(preview,s->Preview,&s->Position.X);}
}
REIMPL_REPLACE(0x140300c00,leaf::Update_Tactical_Panel_Rows_ZZ);
std::uint32_t Move_Away_From_Enemy_ZZ(void* self,void* object,std::int32_t frame){
 if(Has_Positive_Count_SB(self))return 0x650000;
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* s=static_cast<Move_Object_ZZ*>(object);auto* parent=s->Parent;
 if(parent && parent->Team!=-1 && Get_First_Node_Link(parent->Group)!=s)return 0;
 if(s->Team!=-1 && !parent)s=static_cast<Move_Object_ZZ*>(Get_First_Node_Link(s->Group));
 auto* locomotor=static_cast<Move_Locomotor_ZZ*>(s->Locomotor);
 bool move=!GameObjectClass_Has_Active_Orders_OI(s) && reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s)));
 if(locomotor->State==0x1c || locomotor->State==0x16)move=true;
 if(parent)locomotor=static_cast<Move_Locomotor_ZZ*>(parent->Locomotor);
 if(locomotor->Plan && Count_Flagged_Entries(locomotor->Plan)>1)move=false;
 if(Find_Attached_Target_BQ(s,nullptr))move=false;
 if(!reimpl::original<bool(*)(void*)>(0x14039b000)(static_cast<Behavior_Owner_ZZ*>(self)->Owner) && move){
  Vec3_ZZ point;Choose_Unit_Location_TQ(self,&point.X,s);
  if(!static_cast<Move_Type_ZZ*>(s->Type)->Ground){point.X+=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),30.0f,400.0f);point.Y+=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),30.0f,400.0f);point.Z=s->Position.Z;}
  Vec3_ZZ target=point;
  engine::application::Observe_Hunt_Move(s,&target.X,true,false);
  const bool returned=Move_Reference_Group_ZV(s,&target.X);
  engine::application::Observe_Hunt_Move(s,&target.X,false,returned);
 }return 0x650000;
}
REIMPL_REPLACE(0x140628b40,leaf::Move_Away_From_Enemy_ZZ);
void Cull_Excess_Controlled_Objects_ZZ(void* self){
 auto* s=static_cast<Control_ZZ*>(self);
 // Signature from call site 1403404d9: RCX self, slot 13, XMM0 consumed as float.
 float threshold=(*reinterpret_cast<float(***)(void*)>(self))[13](self);
 void* game=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 14034050b: RCX game and EDX owner, slot 68, RAX pointer.
 auto* player=static_cast<Health_Player_ZZ*>((*reinterpret_cast<void*(***)(void*,std::int32_t)>(game))[68](game,s->Owner));
 float total=0;bool first=true;void* greater=engine::modifiers::Float_Greater_Table();void* plus=engine::modifiers::Float_Plus_Table();
 for(auto* n=player->Health.Head->Left;n!=player->Health.Head;n=Next_Node_ZZ(n)){
  auto* values=&reinterpret_cast<Health_Node_ZZ*>(n)->Values;if(values->First==values->Last)continue;float best=values->First->Value;
  for(auto* r=values->First;r!=values->Last;++r){
   // GreaterThan<float> slot 0, implementation 14033fa70: RCX comparator, RDX/R8 operands, AL bool.
   if(reinterpret_cast<std::uint8_t(* const*)(void*,const float*,const float*)>(greater)[0](&greater,&r->Value,&best)==1)best=r->Value;
  }
  if(first){first=false;total=best;}else{
   // Plus<float> slot 0, implementation 14027f1f0: RCX comparator, RDX/R8 operands, XMM0 float.
   total=reinterpret_cast<float(* const*)(void*,const float*,const float*)>(plus)[0](&plus,&total,&best);
  }
 }
 if(player->HasMinimum==1 && player->Minimum>total)total=player->Minimum;
 if(player->HasMaximum==1 && !(player->Maximum>total) && total!=player->Maximum)total=player->Maximum;
 threshold-=total;
 for(std::int32_t i=s->Count-1;i>=0;--i){auto* object=static_cast<Cull_Object_ZZ*>(s->Members[i]);if(object->Team!=-1 || Find_Selectable_In_Hierarchy_VM(object,nullptr) || object->Kind==0x3fffff)continue;
  if(leaf_h::Random_Unit()<threshold){Erase_Pointer_Vector_BP(&static_cast<Control_Members_ZZ*>(self)->Members,i);Take_Damage_ZT(object,1,1.0e18f,nullptr,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);}
 }
}
REIMPL_REPLACE(0x1403404c0,leaf::Cull_Excess_Controlled_Objects_ZZ);
}

#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
namespace {
// The ellipse query initialized by 1405c8a30 is 0x48 bytes.
struct Storm_Query_ZZ { std::uint64_t Zero; float Cos,Sin; float StartX,StartY,EndX,EndY; float TimeStart,TimeEnd; std::uint32_t ObjectId,Mask; std::uint8_t Pad30[0x10]; game_stl::Vector<std::uint32_t>* Output; };
FIELD(Storm_Query_ZZ,Zero,0);FIELD(Storm_Query_ZZ,Cos,8);FIELD(Storm_Query_ZZ,Sin,0xc);FIELD(Storm_Query_ZZ,StartX,0x10);FIELD(Storm_Query_ZZ,StartY,0x14);FIELD(Storm_Query_ZZ,EndX,0x18);FIELD(Storm_Query_ZZ,EndY,0x1c);FIELD(Storm_Query_ZZ,TimeStart,0x20);FIELD(Storm_Query_ZZ,TimeEnd,0x24);FIELD(Storm_Query_ZZ,ObjectId,0x28);FIELD(Storm_Query_ZZ,Mask,0x2c);FIELD(Storm_Query_ZZ,Output,0x40);static_assert(sizeof(Storm_Query_ZZ)==0x48);
struct Storm_Object_ZZ { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x24]; Vec3_ZZ Position,Rotation; std::uint8_t Pad90[0x60]; void* Combat; std::uint8_t Padf8[0x1a0]; void* Type; std::uint8_t Pad2a0[0x102]; std::uint8_t Flags; };
FIELD(Storm_Object_ZZ,Id,0x50);FIELD(Storm_Object_ZZ,Position,0x78);FIELD(Storm_Object_ZZ,Rotation,0x84);FIELD(Storm_Object_ZZ,Combat,0xf0);FIELD(Storm_Object_ZZ,Type,0x298);FIELD(Storm_Object_ZZ,Flags,0x3a2);
struct Storm_Type_ZZ { std::uint8_t Pad[0x56]; std::uint8_t Storm; std::uint8_t Pad57[0xa1]; game_stl::String Name; };FIELD(Storm_Type_ZZ,Storm,0x56);FIELD(Storm_Type_ZZ,Name,0xf8);
struct Storm_Combat_ZZ { std::uint8_t Pad[0x100]; std::int32_t LastStormFrame; };FIELD(Storm_Combat_ZZ,LastStormFrame,0x100);
struct Hardpoint_ZZ { std::uint8_t Pad[0x20]; void* Type; float Health; std::uint8_t Pad2c[0x42]; std::uint8_t Disabled; std::uint8_t Pad6f[9]; std::int32_t* Ids; std::int32_t Count; };FIELD(Hardpoint_ZZ,Type,0x20);FIELD(Hardpoint_ZZ,Health,0x28);FIELD(Hardpoint_ZZ,Disabled,0x6e);FIELD(Hardpoint_ZZ,Ids,0x78);FIELD(Hardpoint_ZZ,Count,0x80);
struct Hardpoint_Type_ZZ { std::uint8_t Pad[0x4d]; std::uint8_t Destroyed; std::uint8_t Pad4e[0x38a]; std::uint8_t SpecialWeapon; };FIELD(Hardpoint_Type_ZZ,Destroyed,0x4d);FIELD(Hardpoint_Type_ZZ,SpecialWeapon,0x3d8);
struct Player_Name_ZZ { std::uint8_t Pad[0x28]; game_stl::WString Name; std::uint8_t Pad48[4]; std::uint32_t Id; };FIELD(Player_Name_ZZ,Name,0x28);FIELD(Player_Name_ZZ,Id,0x4c);
struct Weapon_Player_ZZ { std::uint8_t Pad[0x2f0]; std::uint8_t RequiredHardpoint; };FIELD(Weapon_Player_ZZ,RequiredHardpoint,0x2f0);
struct Owner_Index_ZZ { std::uint8_t Pad[0x58]; std::int32_t Owner; };FIELD(Owner_Index_ZZ,Owner,0x58);
std::int32_t Player_Count_ZZ(){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);}
}
namespace leaf {
std::uint32_t Update_Ion_Storm_ZZ(void* self,void* object,std::int32_t frame){
 Refresh_Int34_From_Slot5(self);static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* s=static_cast<Storm_Object_ZZ*>(object);if(s->Flags&4)return 0x650000;Apply_Shield_Regeneration_ZW(self,object);if(!s->Combat)return 0x650000;auto* combat=static_cast<Storm_Combat_ZZ*>(s->Combat);
 void* game=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 140549651: RCX game, slot 71, RAX pointer.
 void* system=(*reinterpret_cast<void*(***)(void*)>(game))[71](game);void* storm=system?::leaf::Find_Element_By_Key_Int_20_Entry(system,8):nullptr;
 bool hit=false;
 if(storm){game_stl::Vector<std::uint32_t> ids{nullptr,nullptr,nullptr};Storm_Query_ZZ query;leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));query.StartX=s->Position.X;query.StartY=s->Position.Y;query.EndX=query.StartX;query.EndY=query.StartY;
  float angle[2];query.Cos=Degrees_To_Cos_Sin_LB_Entry(&s->Rotation,angle)[0];query.Sin=Degrees_To_Cos_Sin_LB_Entry(&s->Rotation,angle)[1];query.ObjectId=s->Id;
  query.TimeStart=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.TimeEnd=query.TimeStart;query.Mask=0x3fffff;query.Zero=0;query.Output=&ids;Query_Swept_Ellipse_YW(storm,&query);
  for(std::uint32_t i=0;i<ids.size();++i){auto* registry=(*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>())->Registry;auto* target=static_cast<Audio_Object_ZZ*>(collision::Find_Object_By_Id(registry,ids.First[i]));if(static_cast<Storm_Type_ZZ*>(target->Type)->Storm){Debug_Printf("Object %s entered Ion Storm\012",static_cast<Storm_Type_ZZ*>(s->Type)->Name.c_str());hit=true;combat->LastStormFrame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();break;}}
  if(ids.First)game_stl::Free_Storage(&ids);
 }
 if(!hit)combat->LastStormFrame=-1;return 0x650000;
}
REIMPL_REPLACE(0x1405495e0,leaf::Update_Ion_Storm_ZZ);
void Copy_Hardpoint_State_ZZ(void*,void* source,void* target){
 for(std::int32_t i=0;i<gameobject::Hardpoint_Count(source);++i){auto* from=static_cast<Hardpoint_ZZ*>(Vector_Element_Or_Null(source,i));if(!from)continue;auto* to=static_cast<Hardpoint_ZZ*>(Vector_Element_Or_Null(target,i));if(!to)continue;
  if(Byte_6f_Or_Id_Contained_LH(from,-1)==1){Set_Hardpoint_Disabled_ZW(to,1);Set_Clamped_Scalar_0_To_Limit(to,from->Health);for(std::int32_t j=0;j<from->Count;++j)Set_Id_Membership_CB(to,1,from->Ids[j]);}
  else if((from->Type && static_cast<Hardpoint_Type_ZZ*>(from->Type)->Destroyed==1 && from->Health<=0.0f) || from->Disabled==1){Set_Hardpoint_Disabled_ZW(to,1);Set_Clamped_Scalar_0_To_Limit(to,0.1f);}
  if(static_cast<Hardpoint_Type_ZZ*>(to->Type)->SpecialWeapon!=1)continue;
  void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Owner_Index_ZZ*>(target)->Owner);if(!owner)continue;
  for(std::int32_t j=0;j<Player_Count_ZZ();++j){auto* player=::players::Native_Index_Lookup<Player_Name_ZZ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),j);if(!player || !Flag_Table_Is_Clear_For_Entry(owner,player))continue;
   void* game=*engine::modes::Manager_Field<void*,0x38>();
   // Signature from call site 14070ee12: RCX game, EDX player id, slot 68, RAX pointer; R8 only vtable scratch.
   auto* state=static_cast<Weapon_Player_ZZ*>((*reinterpret_cast<void*(***)(void*,std::uint32_t)>(game))[68](game,player->Id));if(!state)continue;
   state->RequiredHardpoint=to->Disabled==0;
   Debug_Printf("SpecialWeaponRequiredHardpointEnabled flag set to %s for player %S\012",reimpl::at<const char>(to->Disabled?0x1408043c8:0x1408043c0),player->Name.c_str());
  }
 }
}
REIMPL_REPLACE(0x14070ec70,leaf::Copy_Hardpoint_State_ZZ);
}

#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
namespace {
struct Flight_Locomotor_ZZ { std::uint8_t Pad[0x14]; Vec3_ZZ Delta; std::uint8_t Pad20[0x28]; std::int32_t State; std::uint8_t Pad4c[0xa0]; float Distance; std::uint8_t Padf0[0xf8]; float Elapsed; void* Plan; };
FIELD(Flight_Locomotor_ZZ,Delta,0x14);FIELD(Flight_Locomotor_ZZ,State,0x48);FIELD(Flight_Locomotor_ZZ,Distance,0xec);FIELD(Flight_Locomotor_ZZ,Elapsed,0x1e8);FIELD(Flight_Locomotor_ZZ,Plan,0x1f0);
struct Flight_Type_ZZ { std::uint8_t Pad[0x3b8]; float Maximum; };FIELD(Flight_Type_ZZ,Maximum,0x3b8);
struct Flight_Object_ZZ { std::uint8_t Pad[0x78]; Vec3_ZZ Position,Rotation; std::uint8_t Pad90[0x18]; Flight_Locomotor_ZZ* Locomotor; std::uint8_t Padb0[0x1e8]; Flight_Type_ZZ* Type; };
FIELD(Flight_Object_ZZ,Position,0x78);FIELD(Flight_Object_ZZ,Rotation,0x84);FIELD(Flight_Object_ZZ,Locomotor,0xa8);FIELD(Flight_Object_ZZ,Type,0x298);
struct Flight_Behavior_ZZ { void* VTable; std::uint8_t Pad08[0x20]; Flight_Object_ZZ* Owner; };FIELD(Flight_Behavior_ZZ,Owner,0x28);
struct Flight_Path_ZZ { std::uint8_t Pad[0x6d]; std::uint8_t Updating; };FIELD(Flight_Path_ZZ,Updating,0x6d);
struct Movement_Order_ZZ { Vec3_ZZ Position,Facing,Offset; std::uint32_t Kind; void* Target; std::uint64_t Auxiliary; std::uint32_t Value; Vec3_ZZ Direction; std::uint32_t Flags,Unknown4c,Unknown50; float Weight; std::uint32_t Unknown58; std::uint8_t Options[8]; std::uint32_t Padding; };
FIELD(Movement_Order_ZZ,Position,0);FIELD(Movement_Order_ZZ,Facing,0xc);FIELD(Movement_Order_ZZ,Offset,0x18);FIELD(Movement_Order_ZZ,Kind,0x24);FIELD(Movement_Order_ZZ,Target,0x28);FIELD(Movement_Order_ZZ,Auxiliary,0x30);FIELD(Movement_Order_ZZ,Value,0x38);FIELD(Movement_Order_ZZ,Direction,0x3c);FIELD(Movement_Order_ZZ,Flags,0x48);FIELD(Movement_Order_ZZ,Unknown4c,0x4c);FIELD(Movement_Order_ZZ,Unknown50,0x50);FIELD(Movement_Order_ZZ,Weight,0x54);FIELD(Movement_Order_ZZ,Unknown58,0x58);FIELD(Movement_Order_ZZ,Options,0x5c);static_assert(sizeof(Movement_Order_ZZ)==0x68);
bool Equal_Vector_ZZ(const Vec3_ZZ& a,const Vec3_ZZ& b){return a.X==b.X && a.Y==b.Y && a.Z==b.Z;}
}
namespace leaf {
std::uint8_t Advance_Ground_Movement_ZZ(void* self){
 auto* s=static_cast<Flight_Behavior_ZZ*>(self);auto* object=s->Owner;Vec3_ZZ position=object->Position,oldPosition=object->Position,oldRotation=object->Rotation,rotation=object->Rotation;auto* locomotor=object->Locomotor;
 void* path=collision::Collision_Last_Ticket(locomotor);
 if(Check_Path_Overrun_YX(self,path,&position.X)){
  behaviors::Set_Locomotor_Path_To_Last(path);
  if(locomotor->Plan && Vec104_Count_Is_One(locomotor->Plan) && !Find_Queued_Target_CF(locomotor->Plan,nullptr,-1) && reinterpret_cast<void*>(tiny::Get_Qword_Field<0x220>(locomotor->Plan))){
   Movement_Order_ZZ order;order.Position=position;order.Facing={0,0,0};order.Offset={1.0e18f,1.0e18f,1.0e18f};order.Kind=1;order.Target=nullptr;order.Auxiliary=0;order.Value=0;order.Direction={0,0,0};order.Flags=0;order.Unknown4c=0x3f;order.Unknown50=0;order.Weight=1.0e18f;order.Unknown58=0;order.Options[0]=0;order.Options[1]=0;order.Options[2]=0;order.Options[3]=0;order.Options[4]=1;order.Options[5]=0;order.Options[6]=0;order.Options[7]=1;
   Set_Movement_Destination_ZL(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x220>(locomotor->Plan)),&order);
  }Advance_Locomotor_Position_ZS(self);return 0;
 }
 std::uint64_t output;
 // Signature from call site 14064554e: RCX self,RDX path,R8D step,R9 oldPosition; stack oldRotation,position,rotation,output. Slot 97.
 (*reinterpret_cast<void(***)(void*,void*,std::int32_t,const Vec3_ZZ*,const Vec3_ZZ*,Vec3_ZZ*,Vec3_ZZ*,std::uint64_t*)>(self))[97](self,path,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),&oldPosition,&oldRotation,&position,&rotation,&output);
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Owner),&position.X,0);Set_Object_Position_Pair(s->Owner,&rotation.X);
 Vec3_Output_ZZ velocity;
 // Signature from call site 14064557b: RCX self,RDX output vector; slot 61, RAX pointer.
 void* value=(*reinterpret_cast<void*(***)(void*,Vec3_Output_ZZ*)>(self))[61](self,&velocity);leaf::Set_Secondary_Orientation_AA(s->Owner,value);
 if(!Equal_Vector_ZZ(oldPosition,position)){locomotor->Delta.Z=position.Z-oldPosition.Z;locomotor->Delta.Y=position.Y-oldPosition.Y;locomotor->Delta.X=position.X-oldPosition.X;}
 float elapsed=locomotor->Elapsed+*engine::config::Game_Constants_Field<float,0x144c>(),maximum=s->Owner->Type->Maximum;locomotor->Elapsed=elapsed<maximum?elapsed:maximum;
 return !Equal_Vector_ZZ(oldPosition,position)||!Equal_Vector_ZZ(oldRotation,rotation);
}
REIMPL_REPLACE(0x140645370,leaf::Advance_Ground_Movement_ZZ);
std::uint32_t Update_Flying_Movement_ZZ(void* self,void* object,std::int32_t frame){
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* s=static_cast<Flight_Behavior_ZZ*>(self);
 // Signature from call site 14063d80e: RCX self, slot 66, AL bool.
 if((*reinterpret_cast<std::uint8_t(***)(void*)>(self))[66](self))return 0x650000;
 void* game=*engine::modes::Manager_Field<void*,0x38>();std::int32_t mode;
 // Signature from call site 14063d833: RCX game, slot 28, EAX mode.
 if(game)mode=(*reinterpret_cast<std::int32_t(***)(void*)>(game))[28](game);else mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(mode!=1)return 0x650000;
 auto* locomotor=s->Owner->Locomotor;if(!locomotor)return 0x80650001;
 auto state=static_cast<std::uint32_t>(locomotor->State);if(state>0x27 || !(0xc000480001ULL>>state&1))return 0x80650002;if(!s->Owner->Type)return 0x80650001;
 for(;;){switch(locomotor->State){
 case 0:if(!s->Owner->Locomotor)return 0x650000;tiny::Set_Dword_Field<0x48>(s->Owner->Locomotor,0x13);break;
 case 0x13:{
  auto* data=s->Owner->Locomotor;if(!data || !s->Owner->Type)return 0x650000;auto* path=static_cast<Flight_Path_ZZ*>(collision::Collision_Last_Ticket(data));
  if(!path){tiny::Set_Dword_Field<0x48>(data,0x27);break;}path->Updating=1;
  Vec3_ZZ oldPosition=s->Owner->Position,position=oldPosition,oldRotation=s->Owner->Rotation,rotation=oldRotation;auto* current=s->Owner->Locomotor;void* currentPath=collision::Collision_Last_Ticket(current);auto step=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();float distance;
  // Signature from call site 14063da1c: RCX self,RDX path,R8D step,R9 oldPosition; stack oldRotation,distance,position,rotation,outDistance. Slot 59.
  (*reinterpret_cast<void(***)(void*,void*,std::int32_t,const Vec3_ZZ*,const Vec3_ZZ*,float,Vec3_ZZ*,Vec3_ZZ*,float*)>(self))[59](self,currentPath,step,&oldPosition,&oldRotation,current->Distance,&position,&rotation,&distance);
  Predict_Flight_Height_ZN(self,step,&position.X,&rotation.X,distance,1);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Owner),&position.X,0);Set_Object_Position_Pair(s->Owner,&rotation.X);current->Distance=distance;
  if(!Equal_Vector_ZZ(oldPosition,position)){current->Delta.Z=position.Z-oldPosition.Z;current->Delta.Y=position.Y-oldPosition.Y;current->Delta.X=position.X-oldPosition.X;}current->Distance=distance;
  if(leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path)))reinterpret_cast<LocomotorDataPackClass*>(data)->Pop_Last_Queued_Element(s->Owner);
  if(!collision::Collision_Last_Ticket(data))tiny::Set_Dword_Field<0x48>(data,0x27);return 0x650000;
 }
 case 0x16:return 0x650000;
 case 0x26:if(Advance_Flying_Locomotor_NE(self))return 0x650000;break;
 case 0x27:if(Update_Banked_Movement_ZX(self))return 0x650000;break;
 default:break;
 }}
}
REIMPL_REPLACE(0x14063d7f0,leaf::Update_Flying_Movement_ZZ);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include <bit>
#include <xmmintrin.h>
namespace {
struct Conflict_ZZ { std::uint32_t Id,FirstOwner,SecondOwner; };FIELD(Conflict_ZZ,Id,0);FIELD(Conflict_ZZ,FirstOwner,4);FIELD(Conflict_ZZ,SecondOwner,8);
struct Conflict_Registry_ZZ { std::uint8_t Pad[0x478]; std::int32_t Count; };FIELD(Conflict_Registry_ZZ,Count,0x478);
struct Assassinate_Behavior_ZZ { std::uint8_t Pad[0x17a]; std::uint8_t SecondOnly; };FIELD(Assassinate_Behavior_ZZ,SecondOnly,0x17a);
struct Conflict_Context_ZZ { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x64]; void* Data; };FIELD(Conflict_Context_ZZ,Id,0x50);FIELD(Conflict_Context_ZZ,Data,0xb8);
struct Conflict_Data_ZZ { std::uint8_t Pad[0xc0]; Dynamic_Pointers_ZZ Fleets; };FIELD(Conflict_Data_ZZ,Fleets,0xc0);
struct Terrain_Type_ZZ { std::uint8_t Pad[0x94]; std::uint8_t UseModel; };FIELD(Terrain_Type_ZZ,UseModel,0x94);
struct Terrain_Mode_ZZ { std::uint8_t Pad[0x20]; void* Tactical; };FIELD(Terrain_Mode_ZZ,Tactical,0x20);
struct Terrain_Object_ZZ { std::uint8_t Pad[0x78]; Vec3_ZZ Position,Rotation; std::uint8_t Pad90[0x208]; Terrain_Type_ZZ* Type; void* Render; std::uint8_t Pad2a8[0x10]; Terrain_Mode_ZZ* Mode; };
FIELD(Terrain_Object_ZZ,Position,0x78);FIELD(Terrain_Object_ZZ,Rotation,0x84);FIELD(Terrain_Object_ZZ,Type,0x298);FIELD(Terrain_Object_ZZ,Render,0x2a0);FIELD(Terrain_Object_ZZ,Mode,0x2b8);
struct Terrain_Cell_ZZ { std::uint8_t Data[0x1c]; };static_assert(sizeof(Terrain_Cell_ZZ)==0x1c);
struct Terrain_Grid_ZZ { std::int32_t Width,Height;float CellWidth,CellHeight,OriginX,OriginY;Terrain_Cell_ZZ* Cells; };
FIELD(Terrain_Grid_ZZ,Width,0);FIELD(Terrain_Grid_ZZ,Height,4);FIELD(Terrain_Grid_ZZ,CellWidth,8);FIELD(Terrain_Grid_ZZ,CellHeight,0xc);FIELD(Terrain_Grid_ZZ,OriginX,0x10);FIELD(Terrain_Grid_ZZ,OriginY,0x14);FIELD(Terrain_Grid_ZZ,Cells,0x18);
#pragma pack(push,4)
struct Ray_Hit_ZZ {std::uint8_t Hit,Flag;std::uint16_t Pad;float Fraction,Zero;float Normal[4];std::uint64_t Object;};
#pragma pack(pop)
FIELD(Ray_Hit_ZZ,Hit,0);FIELD(Ray_Hit_ZZ,Flag,1);FIELD(Ray_Hit_ZZ,Fraction,4);FIELD(Ray_Hit_ZZ,Zero,8);FIELD(Ray_Hit_ZZ,Normal,0xc);FIELD(Ray_Hit_ZZ,Object,0x1c);
struct Ray_Query_ZZ {Ray_Hit_ZZ* Hit;void* Object;std::uint8_t Flag,Pad11[3];std::uint32_t Mode;Vec3_ZZ Start,End,Delta,Direction;float Squared,Length;};
FIELD(Ray_Query_ZZ,Hit,0);FIELD(Ray_Query_ZZ,Object,8);FIELD(Ray_Query_ZZ,Flag,0x10);FIELD(Ray_Query_ZZ,Mode,0x14);FIELD(Ray_Query_ZZ,Start,0x18);FIELD(Ray_Query_ZZ,End,0x24);FIELD(Ray_Query_ZZ,Delta,0x30);FIELD(Ray_Query_ZZ,Direction,0x3c);FIELD(Ray_Query_ZZ,Squared,0x48);FIELD(Ray_Query_ZZ,Length,0x4c);static_assert(sizeof(Ray_Query_ZZ)==0x50);
}
namespace leaf {
std::uint8_t Assassinate_Conflict_Target_ZZ(void* self,void* source,void* context){
 // Signature from call site 1407022ef: RCX self, untouched RDX source/R8 context, slot 5, AL bool.
 if(!(*reinterpret_cast<std::uint8_t(***)(void*,void*,void*)>(self))[5](self,source,context))return 0;
 auto* game=*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>();auto* registry=static_cast<Conflict_Registry_ZZ*>(game->Registry);if(registry->Count<=0)return 0;
 auto* conflict=static_cast<Conflict_ZZ*>(Get_Item_470_If_Count_Positive_Entry(registry));auto* s=static_cast<Conflict_Context_ZZ*>(context);if(!conflict || conflict->Id!=s->Id)return 0;
 auto owner=static_cast<Owner_Index_ZZ*>(source)->Owner;auto second=conflict->SecondOwner;
 if(second==static_cast<std::uint32_t>(owner)){if(conflict->FirstOwner==static_cast<std::uint32_t>(owner))return 0;}else if(conflict->FirstOwner!=static_cast<std::uint32_t>(owner))return 0;
 if(static_cast<Assassinate_Behavior_ZZ*>(self)->SecondOnly==1 && second!=static_cast<std::uint32_t>(owner))return 0;
 game_stl::Vector<std::uint64_t> first{nullptr,nullptr,nullptr},other{nullptr,nullptr,nullptr};bool result=false;
 auto* data=static_cast<Conflict_Data_ZZ*>(s->Data);
 if(data && reinterpret_cast<std::uintptr_t>(data)!=std::uintptr_t{0}-0xc0){
  for(std::int32_t i=0;i<data->Fleets.Count;++i){void* fleet=data->Fleets.Data[i];if(!fleet)continue;
   Dynamic_Pointers_ZZ objects;reimpl::use_original_vtable(&objects,0x140800488);objects.Data=nullptr;objects.Count=0;objects.CapacityFlags=0;
   Append_Contained_Objects_CF(fleet,&objects,1);
   for(std::int32_t j=0;j<objects.Count;++j){void* item=objects.Data[j];if(!item)continue;auto id=static_cast<std::uint32_t>(static_cast<Owner_Index_ZZ*>(item)->Owner);game_stl::Vector<std::uint64_t>* destination=nullptr;
    if(id==conflict->FirstOwner)destination=&first;else if(id==conflict->SecondOwner)destination=&other;
    if(destination){auto value=reinterpret_cast<std::uint64_t>(item);if(destination->Last==destination->End)Insert_Qword_Vector_TB(destination,destination->Last,&value);else *destination->Last++=value;}
   }
   reimpl::use_original_vtable(&objects,0x140800488);
   if(objects.Data){if(objects.CapacityFlags&0x80000000){auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,objects.Data);}else game_stl::Game_Delete(objects.Data,0);}
  }
  if(first.First!=first.Last && other.First!=other.Last){auto* candidates=second==static_cast<std::uint32_t>(owner)?&first:&other;void* target=Choose_Random_Eligible_Target_CX(self,candidates);if(target)result=Assassinate_Target_ZU(self,source,target,context);}
 }
 if(other.First)game_stl::Free_Storage(&other);if(first.First)game_stl::Free_Storage(&first);return result;
}
REIMPL_REPLACE(0x1407022c0,leaf::Assassinate_Conflict_Target_ZZ);
void Mark_Terrain_Footprint_ZZ(void*,void* object){
 auto* s=static_cast<Terrain_Object_ZZ*>(object);const float baseX=s->Position.X,baseY=s->Position.Y;void* tactical=nullptr;if(*engine::modes::Manager_Field<std::uint8_t,0xb0>())tactical=s->Mode->Tactical;
 float width=Get_Model_Width_YW(s->Type),height=Get_Scaled_Model_Radius_YV(s->Type),left=Get_Type_Height_YX(s->Type),bottom=Get_Type_Minimum_Extent_YZ(s->Type);
 const float step=*reimpl::at<const float>(0x1408007e8)/ *reimpl::at<const float>(0x1408007d4);
 if(width>0.0f){float x=0;do{if(height>0.0f){float y=0;const float localX=x+left;do{
  float angle=((*reimpl::at<const float>(0x1408007dc)* *reimpl::at<const float>(0x1408007d4))/ *reimpl::at<const float>(0x1408007f4))*s->Rotation.Z;
  auto bits=std::bit_cast<std::uint32_t>(angle)&0x7f800000;float c=bits>0x1d000000?foundation::Cosine(angle):1.0f;float sine=bits>0x1d000000?foundation::Sine(angle):angle;
  float localY=y+bottom;float pointY=baseY+(localX*sine+localY*c),pointX=baseX+(localX*c-localY*sine);bool passed=true;
  if(s->Type->UseModel){void* model=game::Get_Hierarchy_Model(s->Render);
   Ray_Hit_ZZ hit;hit.Hit=1;hit.Flag=0;hit.Fraction=1;hit.Zero=0;hit.Normal[0]=0;hit.Normal[1]=0;hit.Normal[2]=1;hit.Normal[3]=0;hit.Object=0;
   Ray_Query_ZZ query;query.Hit=&hit;query.Object=nullptr;query.Flag=0;query.Mode=1;query.Start={pointX,pointY,-1.0e18f};query.End={pointX,pointY,1.0e18f};query.Delta={pointX-pointX,pointY-pointY,1.0e18f-(-1.0e18f)};
   query.Squared=(query.Delta.Y*query.Delta.Y+query.Delta.X*query.Delta.X)+query.Delta.Z*query.Delta.Z;query.Length=foundation::Square_Root(query.Squared);float inverse=1.0f/query.Length;query.Direction={query.Delta.X*inverse,query.Delta.Y*inverse,query.Delta.Z*inverse};
   // Signature from call site 140629175, rule 14: RCX model,RDX query. XMM1/XMM2/XMM3 are consumed into Direction before the call. Slot 16, AL bool.
   passed=(*reinterpret_cast<std::uint8_t(***)(void*,Ray_Query_ZZ*)>(model))[16](model,&query)!=0;
  }
  if(passed){auto* grid=reinterpret_cast<Terrain_Grid_ZZ*>(&engine::modes::Terrain_Grid());auto ix=_mm_cvttss_si32(_mm_set_ss((pointX+grid->OriginX)/grid->CellWidth)),iy=_mm_cvttss_si32(_mm_set_ss((pointY+grid->OriginY)/grid->CellHeight));
   if(ix>=0 && ix<grid->Width && iy>=0 && iy<grid->Height){auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(iy)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(ix));auto* cell=grid->Cells+index;if(cell && !reimpl::original<bool(*)(void*,void*)>(0x14059efa0)(cell,object)){
    Append_Owner_Value_QF(cell,reinterpret_cast<std::uint64_t>(object));if(tactical){float color[4];engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1,0,1,1);Set_Terrain_Cell_Color_RO(tactical,cell,1,color);}
   }}
  }
  y+=step;
 }while(height>y);}x+=step;}while(width>x);}
}
REIMPL_REPLACE(0x140628e60,leaf::Mark_Terrain_Footprint_ZZ);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
namespace {
struct Camera_Track_ZZ { std::uint8_t Pad[0x14c]; std::uint32_t Curve[2];std::uint32_t Counter;std::uint8_t Pad158[8];void* Game;std::uint8_t Pad168[0x10];float Distance,Offset;Vec3_ZZ Origin,Position,Direction;std::uint8_t Pad1a4[0x19];std::uint8_t Flag;std::uint8_t Pad1be[0x15a];void* Object; };
FIELD(Camera_Track_ZZ,Curve,0x14c);FIELD(Camera_Track_ZZ,Counter,0x154);FIELD(Camera_Track_ZZ,Game,0x160);FIELD(Camera_Track_ZZ,Distance,0x178);FIELD(Camera_Track_ZZ,Offset,0x17c);FIELD(Camera_Track_ZZ,Origin,0x180);FIELD(Camera_Track_ZZ,Position,0x18c);FIELD(Camera_Track_ZZ,Direction,0x198);FIELD(Camera_Track_ZZ,Flag,0x1bd);FIELD(Camera_Track_ZZ,Object,0x318);
struct Camera_Registry_ZZ { std::uint8_t Pad[0x624];std::uint32_t ObjectId;Vec3_ZZ Position; };FIELD(Camera_Registry_ZZ,ObjectId,0x624);FIELD(Camera_Registry_ZZ,Position,0x628);
struct Camera_Matrix_ZZ { std::uint8_t Pad[0xd4];float X;std::uint8_t Padd8[0xc];float Y;std::uint8_t Pade8[0xc];float Z; };FIELD(Camera_Matrix_ZZ,X,0xd4);FIELD(Camera_Matrix_ZZ,Y,0xe4);FIELD(Camera_Matrix_ZZ,Z,0xf4);
}
#pragma warning(push)
#pragma warning(disable:4700 4701)
namespace leaf {
std::uint8_t Start_Battle_Camera_ZZ(void* self,void* game){
 auto* s=static_cast<Camera_Track_ZZ*>(self);Reset_Camera_Track_PU(self);s->Game=game;
 auto* related=static_cast<Registry_Holder_ZZ*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),game));auto* conflict=related && related->Registry?static_cast<Conflict_ZZ*>(Get_Item_470_If_Count_Positive_Entry(related->Registry)):nullptr;
 Initialize_Motion_Curve_OL(self);Vec3_ZZ camera;
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())){
  // Signature from call site 14049ec25: RCX game, slot 61, RAX camera; RDX only vtable scratch.
  void* controller=(*reinterpret_cast<void*(***)(void*)>(s->Game))[61](s->Game);Update_Camera_Transition_ZX(controller,5.0f);TacticalCameraControllerClass_Update_Transform_NX(controller);auto* matrix=static_cast<Camera_Matrix_ZZ*>(controller);camera={matrix->X,matrix->Y,matrix->Z};
 }
 auto* registry=static_cast<Camera_Registry_ZZ*>(static_cast<Registry_Holder_ZZ*>(s->Game)->Registry);auto* object=static_cast<Storm_Object_ZZ*>(collision::Find_Object_By_Id(registry,registry->ObjectId));if(!object)return 0;
 s->Origin=registry->Position;float yaw=object->Rotation.Y,pitch=object->Rotation.Z;s->Direction={-1,0,0};
 float radians=(3.1415927410125732f* 2.0f)/ 360.0f;
 Rotate_Float_Pair_By_Angle_Approx_MD_Entry(&s->Direction.X,radians*yaw);reimpl::original<void(*)(float*,float)>(0x1402bab90)(&s->Direction.X,radians*pitch);
 s->Position=s->Direction;float length=s->Offset+s->Distance;float y=length*s->Position.Y;s->Position.X=length*s->Position.X;s->Position.Z=length*s->Position.Z;s->Position.Y=y;s->Position.Z+=s->Origin.Z;s->Position.X=s->Origin.X+s->Position.X;s->Position.Y=y+s->Origin.Y;
 if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())==1)return 0;
 void* deathType=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),"Death_Star");void* deathObject=nullptr;void* opposite=nullptr;void* weapon=nullptr;
 if(deathType){auto* list=static_cast<Dynamic_Pointers_ZZ*>(Collect_Objects_Of_Type_BQ(registry,deathType,nullptr));if(list->Count!=0){deathObject=list->Data[0];if(deathObject && static_cast<Owner_Index_ZZ*>(deathObject)->Owner==static_cast<std::int32_t>(conflict->FirstOwner)){
  // Signature from call site 14049ee47: RCX object, EDX=2c, slot 2, RAX interface.
  weapon=(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(deathObject))[2](deathObject,0x2c);if(weapon)opposite=Nearest_Other_Faction_Object_QK(weapon);
 }}}
 if(deathObject && opposite){if(*engine::camera::Motion_Field<std::uint8_t,0x34f>())return 0;float destination[12];if(Position_Beside_Other_Faction_QP(weapon,destination))Set_Camera_Transition_Keys_SP(self,deathObject,opposite,destination,&camera.X);}
 else {
  if(static_cast<std::int32_t>(conflict->FirstOwner)==Current_Pointer_Field_4C(::players::Primary_Field<void>())){if(*engine::camera::Motion_Field<std::uint8_t,0x34f>())return 0;Add_Track_Transition_OL(self,&s->Position.X,&s->Origin.X,&camera.X);}
  else {camera={0,0,0};auto* objects=static_cast<Dynamic_Pointers_ZZ*>(Filter_Objects_KX((*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>())->Registry,0x5c,static_cast<std::int32_t>(conflict->SecondOwner),-1,&camera.X,0,0x7fffffff,-1));void* target=objects && objects->Count>0?objects->Data[0]:nullptr;Add_Camera_Transition_RJ(self,target);}
 }
 Set_Registry_Value_And_Scaled(s->Curve,5);s->Counter=0;Set_Tactical_Modal_Pause_XL(self,0);s->Flag=0;
 void* target=opposite && deathObject?deathObject:object;if(s->Object!=target){if(s->Object)Update_Cinematic_Movement_Sounds(s->Object,0);s->Object=target;Update_Cinematic_Movement_Sounds(target,1);}return 1;
}
REIMPL_REPLACE(0x14049ebb0,leaf::Start_Battle_Camera_ZZ);
}
#pragma warning(pop)

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
namespace {
struct Beam_Behavior_ZZ {std::uint8_t Pad[0x180];std::uint32_t Cause;float Damage,Angle,EndTime,StartTime;std::uint8_t Pad194[4];game_stl::String Bone;};
FIELD(Beam_Behavior_ZZ,Cause,0x180);FIELD(Beam_Behavior_ZZ,Damage,0x184);FIELD(Beam_Behavior_ZZ,Angle,0x188);FIELD(Beam_Behavior_ZZ,EndTime,0x18c);FIELD(Beam_Behavior_ZZ,StartTime,0x190);FIELD(Beam_Behavior_ZZ,Bone,0x198);
struct Beam_Ability_ZZ {std::uint8_t Pad[0x134];std::int32_t Frame;};FIELD(Beam_Ability_ZZ,Frame,0x134);
struct Beam_Object_ZZ {std::uint8_t Pad[0x58];std::uint32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_ZZ Position;std::uint8_t Pad84[0x7c];Beam_Ability_ZZ* Ability;std::uint8_t Pad108[0x198];void* Model;std::uint8_t Pad2a8[0xf8];std::uint8_t Flags,Flags2;};
FIELD(Beam_Object_ZZ,Owner,0x58);FIELD(Beam_Object_ZZ,Position,0x78);FIELD(Beam_Object_ZZ,Ability,0x100);FIELD(Beam_Object_ZZ,Model,0x2a0);FIELD(Beam_Object_ZZ,Flags,0x3a0);FIELD(Beam_Object_ZZ,Flags2,0x3a1);
struct Descriptor_ZZ {std::uintptr_t Id;Descriptor_ZZ* Parent;};FIELD(Descriptor_ZZ,Parent,8);
struct Matrix_ZZ {float Values[12];};static_assert(sizeof(Matrix_ZZ)==0x30);
}
namespace leaf {
std::uint32_t Apply_Beam_Damage_ZZ(void* self,void* source,void* target){
 auto* s=static_cast<Beam_Behavior_ZZ*>(self);auto* from=static_cast<Beam_Object_ZZ*>(source);Vec3_ZZ origin=from->Position,point=static_cast<Beam_Object_ZZ*>(target)->Position;
 float time=s->EndTime-static_cast<float>(from->Ability->Frame)* *engine::simulation::Synchronizer_Field<float,0x24>();bool includeTarget=time>s->StartTime;
 float damage=s->Damage/((s->EndTime-s->StartTime)*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
 if(from->Model){void* model=game::Get_Hierarchy_Model(from->Model);auto index=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,s->Bone.c_str()));if(index>0){void* part=Pair16_Value_At(model,index);
  if(part){
   // Signature from call site 140705711: RCX part, slot 4, RAX descriptor.
   auto* descriptor=(*reinterpret_cast<Descriptor_ZZ*(***)(void*)>(part))[4](part);while(descriptor && descriptor!=engine::graphics::Emitter_Type<Descriptor_ZZ>())descriptor=descriptor->Parent;if(!descriptor)part=nullptr;
  }
  float dx=origin.X-point.X,dy=origin.Y-point.Y,dz=origin.Z-point.Z;float length=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
  // Signature from call site 140705774: RCX part, slot 12, RAX transform; null still dereferenced as in original.
  const auto* matrix=(*reinterpret_cast<const Matrix_ZZ*(***)(void*)>(part))[12](part);float x=matrix->Values[3]-origin.X,y=matrix->Values[7]-origin.Y,z=matrix->Values[11]-origin.Z;float squared=(y*y+x*x)+z*z;
  if(squared>0){float half=squared*0.5f;float inverse=std::bit_cast<float>(std::uint32_t{0x5f375a86}-(std::bit_cast<std::int32_t>(squared)>>1));inverse=inverse*(1.5f-(half*inverse)*inverse);inverse=(1.5f-(half*inverse)*inverse)*inverse;x*=inverse;y*=inverse;z*=inverse;}
  point={origin.X+x*length,origin.Y+y*length,origin.Z+z*length};
 }}
 Vec3_ZZ center{(point.X+origin.X)*0.5f,(point.Y+origin.Y)*0.5f,(point.Z+origin.Z)*0.5f};float dx=origin.X-point.X,dy=origin.Y-point.Y,dz=origin.Z-point.Z;float radius=foundation::Square_Root((dy*dy+dx*dx)+dz*dz)*2.0f;
 auto* list=static_cast<Dynamic_Pointers_ZZ*>(Filter_Objects_KX((*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>())->Registry,-1,-1,static_cast<std::int32_t>(from->Owner),&center.X,radius,0x7fffffff,-1));if(!list)return 0;
 float angle=((*reimpl::at<const float>(0x1408007dc)*2.0f)/ *reimpl::at<const float>(0x1408007f4))*s->Angle;
 float cosine=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000?foundation::Cosine(angle):1.0f;
 Matrix_ZZ matrix,inverse;Look_At_Matrix_CH(matrix.Values,&origin.X,&point.X,0);Invert_Affine_Matrix_RC(&matrix,&inverse);matrix=inverse;std::uint32_t result=0;
 for(std::int32_t i=0;i<list->Count;++i){auto* object=static_cast<Beam_Object_ZZ*>(list->Data[i]);if(!object)continue;
  // Signature from call site 140705a2d: RCX self,RDX source,R8 candidate; slot 5, AL bool.
  if(!(*reinterpret_cast<std::uint8_t(***)(void*,void*,void*)>(self))[5](self,source,object) || (object->Flags&0xc2) || (object==target && !includeTarget) || (object->Flags2&2))continue;
  auto& p=object->Position;float x=((matrix.Values[0]*p.X+matrix.Values[1]*p.Y)+matrix.Values[2]*p.Z)+matrix.Values[3];float z=((matrix.Values[8]*p.X+matrix.Values[9]*p.Y)+matrix.Values[10]*p.Z)+matrix.Values[11];float length=foundation::Square_Root(x*x+z*z);float direction=-z*(1.0f/length);
  if(cosine>direction)continue;result=1;Take_Damage_ZT(object,s->Cause,damage,source,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
 }return result;
}
REIMPL_REPLACE(0x140705590,leaf::Apply_Beam_Damage_ZZ);
}

#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
template<class F> F Slot_ZZ(void* object,std::size_t slot){return (*static_cast<F**>(object))[slot];}
struct Bomb_Mode_ZZ {std::uint8_t Pad[0x10];std::uint32_t Frame;std::uint32_t Pad14;void* Registry;};
FIELD(Bomb_Mode_ZZ,Frame,0x10);FIELD(Bomb_Mode_ZZ,Registry,0x18);
struct Bomb_Entry_ZZ {std::uint8_t Active,Available;std::uint8_t Pad2[0xa];std::uint32_t Frame;std::uint8_t Pad10[0x10];void* Type;std::uint8_t Requested;std::uint8_t Pad29[7];Dynamic_Pointers_ZZ Bombers,Markers,Values;};
FIELD(Bomb_Entry_ZZ,Available,1);FIELD(Bomb_Entry_ZZ,Frame,0xc);FIELD(Bomb_Entry_ZZ,Type,0x20);FIELD(Bomb_Entry_ZZ,Requested,0x28);FIELD(Bomb_Entry_ZZ,Bombers,0x30);FIELD(Bomb_Entry_ZZ,Markers,0x48);FIELD(Bomb_Entry_ZZ,Values,0x60);static_assert(sizeof(Bomb_Entry_ZZ)==0x78);
struct Bomb_Manager_ZZ {std::uint8_t Enabled;std::uint8_t Pad1[7];Bomb_Mode_ZZ* Mode;std::uint32_t MarkerOwner;std::uint8_t Pad14[0xc];Bomb_Entry_ZZ* Entries;};
FIELD(Bomb_Manager_ZZ,Enabled,0);FIELD(Bomb_Manager_ZZ,Mode,8);FIELD(Bomb_Manager_ZZ,MarkerOwner,0x10);FIELD(Bomb_Manager_ZZ,Entries,0x20);
struct Ref_List_ZZ {void* VTable;Object_Ring_Node_ZZ Head;void* Unknown28;std::int32_t Count,One,Tag;std::uint32_t Padding;void* Tail;};
FIELD(Ref_List_ZZ,Head,8);FIELD(Ref_List_ZZ,Count,0x30);static_assert(sizeof(Ref_List_ZZ)==0x48);
struct Object_Member_ZZ {std::uint8_t Pad[0x18];std::uint8_t Member[0x20];};FIELD(Object_Member_ZZ,Member,0x18);
struct Bomb_Player_ZZ {std::uint8_t Pad[0x68];void* Type;std::uint8_t Pad70[0x2f0];void* Controller;};FIELD(Bomb_Player_ZZ,Type,0x68);FIELD(Bomb_Player_ZZ,Controller,0x360);
struct Bomb_Child_ZZ {std::uint8_t Pad[0x50];void* State;};FIELD(Bomb_Child_ZZ,State,0x50);
struct Bomb_State_ZZ {std::uint8_t Pad[0x38];void* Receiver;};FIELD(Bomb_State_ZZ,Receiver,0x38);
struct Bomb_Type_ZZ {std::uint8_t Pad[0x2010];void* Sound;};FIELD(Bomb_Type_ZZ,Sound,0x2010);
void Append_Pointer_ZZ(Dynamic_Pointers_ZZ& vector,void* object){
 auto capacity=static_cast<std::int32_t>(vector.CapacityFlags<<1)>>1;
 if(vector.Count>=capacity)leaf::Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity+((capacity/10<10)?10:capacity/10)),0,1);
 vector.Data[vector.Count]=object;++vector.Count;
}
void Drain_Bomb_References_ZZ(Ref_List_ZZ& list,const Vec3_ZZ* offset){
 while(list.Head.Next!=&list.Head){auto* member=list.Head.Next->ObjectMember;if(!member || reinterpret_cast<std::uintptr_t>(member)==0x18)break;void* out;void* taken=leaf::Take_First_Membership(&list,&out);
  if(taken && reinterpret_cast<std::uintptr_t>(taken)!=0x18){void* object=static_cast<std::uint8_t*>(taken)-0x18;
   // Signature from call sites 1404930c8 / 1404935b2: slot 1, RCX object; first site additionally defines RDX address of formation Z after Take_First_Membership.
   if(offset)Slot_ZZ<void(*)(void*,const float*)>(object,1)(object,&offset->Z);else Slot_ZZ<void(*)(void*)>(object,1)(object);
  }
 }
}
}
namespace leaf {
void Request_Bombing_Run_ZZ(void* self,std::int32_t player,const float* target){
 auto* s=static_cast<Bomb_Manager_ZZ*>(self);if(!s->Enabled || !Position_Is_Outside_Protection_OR(self,player,target))return;
 if(!Entry_Slot_Active_Entry(self,player)){
  auto* record=::players::Native_Index_Lookup<Player_Name_ZZ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player);
  Debug_Printf_RZ("Warning: Player %S(%d) cannot intiate a bombing run yet\012",record?record->Name.c_str():reimpl::at<const wchar_t>(0x140875888),player);
  if(player==Current_Pointer_Field_4C(::players::Primary_Field<void>()))Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);return;
 }
 auto* entry=s->Entries+player;void* game=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 140492eac: slot 76, RCX game, EDX/R8D zero, return unused.
 Slot_ZZ<void(*)(void*,std::uint32_t,std::uint32_t)>(game,76)(game,0,0);
 entry->Available=0;entry->Requested=1;entry->Frame=s->Mode->Frame;
 Vec3_Output_ZZ startOutput,finishOutput,angles;auto& start=startOutput.Value;auto& finish=finishOutput.Value;Bombing_Run_End_Points_NC(self,target,&start.X,&finish.X);Direction_To_Euler_BV(&angles,&start,&finish);Vec3_ZZ orientation{0,0,angles.Value.Z};
 float angle=((*reimpl::at<const float>(0x1408007dc)* *reimpl::at<const float>(0x1408007d4))/ *reimpl::at<const float>(0x1408007f4))*angles.Value.Z;
 auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000;float sine=exponent>0x1d000000?foundation::Sine(angle):angle;float cosine=exponent>0x1d000000?foundation::Cosine(angle):1.0f;
 Ref_List_ZZ list;reimpl::use_original_vtable(&list,0x14085b948);list.Head.Previous=&list.Head;list.Head.Next=&list.Head;list.Head.Chain=nullptr;list.Head.ObjectMember=nullptr;list.Unknown28=nullptr;list.Count=0;list.One=1;list.Tag=-999;list.Tail=nullptr;
 const Vec3_ZZ formation[3]={{0,0,0},{-70,70,0},{-70,-70,0}};
 void* markerType=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reimpl::at<const char>(0x1408758d8));
 auto* record=::players::Native_Index_Lookup<Bomb_Player_ZZ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player);
 for(std::int32_t i=0;i<3;++i){const auto& off=formation[i];Drain_Bomb_References_ZZ(list,&off);
  float x=(((cosine*0.0f-sine)*off.Y+(sine*0.0f+cosine)*off.X)+off.Z*0.0f)+0.0f;
  float y=(((cosine-sine*0.0f)*off.Y+(cosine*0.0f+sine)*off.X)+off.Z*0.0f)+0.0f;
  float z=(((cosine*0.0f-sine*0.0f)*off.Y+(cosine*0.0f+sine*0.0f)*off.X)+off.Z)+0.0f;
  Vec3_ZZ position{x+start.X,start.Y+y,start.Z+z};void* bomber=Create_Object_ZI(s->Mode->Registry,entry->Type,player,&position,&orientation,1,0);Append_Pointer_ZZ(entry->Bombers,bomber);
  if(record &&  ::players::Control_Source_Present<bool, void*>(record) && record->Controller){auto* child=static_cast<Bomb_Child_ZZ*>(Find_Current_Global_Child_ST(record->Controller,1));if(child && child->State){void* receiver=static_cast<Bomb_State_ZZ*>(child->State)->Receiver;if(receiver){
   // Signature from call site 14049323a: slot 20, RCX receiver,RDX bomber, return ignored.
   Slot_ZZ<void(*)(void*,void*)>(receiver,20)(receiver,bomber);
  }}}
  position={x+target[0],y+target[1],z+target[2]};void* marker=Create_Object_ZI(s->Mode->Registry,markerType,s->MarkerOwner,&position,&orientation,1,0);Append_Pointer_ZZ(entry->Markers,marker);
  auto& values=entry->Values;auto capacity=static_cast<std::int32_t>(values.CapacityFlags<<1)>>1;if(values.Count>=capacity)foundation::set_dword_vector_capacity(&values,static_cast<std::uint32_t>(capacity+((capacity/10<10)?10:capacity/10)),0,1);reinterpret_cast<std::uint32_t*>(values.Data)[values.Count]=0;++values.Count;
  if(Attach_Intrusive_Membership_BP(&list,bomber?static_cast<Object_Member_ZZ*>(bomber)->Member:nullptr,1)==1){
   // Signature from call site 140493364: slot 0, RCX bomber only, return ignored.
   Slot_ZZ<void(*)(void*)>(bomber,0)(bomber);
  }
  Movement_Order_ZZ order;order.Position={finish.X+x,finish.Y+y,finish.Z+z};order.Facing={0,0,0};order.Offset={1.0e18f,1.0e18f,1.0e18f};order.Kind=1;order.Target=nullptr;order.Auxiliary=0;order.Value=0;order.Direction={0,0,0};order.Flags=0;order.Unknown4c=0x3f;order.Unknown50=0;order.Weight=1.0e18f;order.Unknown58=0;order.Options[0]=0;order.Options[1]=0;order.Options[2]=0;order.Options[3]=0;order.Options[4]=1;order.Options[5]=0;order.Options[6]=0;order.Options[7]=1;
  Vec3_ZZ destination=order.Position;Move_Object_List_ZL(s->Mode->Registry,&list,&destination.X,&order,0,0);
  // Signature from call sites 140493430,14049344c: slot 2 RCX bomber,EDX 9 -> RAX interface; interface slot 26 RCX interface,RDX marker,R8D/R9D zero,stack byte zero.
  void* ability=Slot_ZZ<void*(*)(void*,std::uint32_t)>(bomber,2)(bomber,9);if(ability)Slot_ZZ<void(*)(void*,void*,std::uint32_t,std::uint32_t,std::uint8_t)>(ability,26)(ability,marker,0,0,0);
 }
 void* first=entry->Bombers.Data[0];if(first){auto owner=static_cast<Owner_Index_ZZ*>(first)->Owner;void* playerRecord=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner);void* current=Current_Pointer(::players::Primary_Field<void>());if(Flag_Table_Is_Clear_For_Entry(playerRecord,current)==1){auto* ownerRecord=::players::Native_Index_Lookup<Bomb_Player_ZZ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Owner_Index_ZZ*>(first)->Owner);void* sound=static_cast<Bomb_Type_ZZ*>(ownerRecord->Type)->Sound;if(sound)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,first,0,0);}}
 reimpl::use_original_vtable(&list,0x14085b948);Drain_Bomb_References_ZZ(list,nullptr);Set_Generic_Multi_Linked_List_Vtable_RW(&list);
}
REIMPL_REPLACE(0x140492d60,leaf::Request_Bombing_Run_ZZ);
}

#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/statics/singletons.hpp"
#include <limits>
namespace {
// LuaUserVar descendants: LuaString (descriptor a157d0), LuaBool (a157b0),
// GameObjectWrapper (a43b18), AITargetLocationWrapper (a44280).
struct Ability_Wrapper_ZZ {std::uint8_t Pad[0x38];void* Location;std::uint8_t Pad40[0x20];void* Object;};FIELD(Ability_Wrapper_ZZ,Location,0x38);FIELD(Ability_Wrapper_ZZ,Object,0x60);
struct Lua_Arguments_ZZ {std::uint8_t Pad[0x10];void** First;void** Last;};FIELD(Lua_Arguments_ZZ,First,0x10);FIELD(Lua_Arguments_ZZ,Last,0x18);
struct Lua_String_ZZ {std::uint8_t Pad[0x10];game_stl::String Text;};FIELD(Lua_String_ZZ,Text,0x10);
struct Lua_Bool_ZZ {std::uint8_t Pad[0x10];std::uint8_t Value;};FIELD(Lua_Bool_ZZ,Value,0x10);
struct Ability_State_ZZ {std::uint8_t Pad[0x150];std::int32_t Mode;};FIELD(Ability_State_ZZ,Mode,0x150);
struct Ability_Object_ZZ {std::uint8_t Pad[0x38];std::uint8_t Signal[0x18];std::uint32_t Id;std::uint32_t Unknown54;std::uint32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_ZZ Position;std::uint8_t Pad84[0x6c];Ability_State_ZZ* State;std::uint8_t Padf8[0x18];void* Team;std::uint8_t Pad118[0x180];void* Type;std::uint8_t Pad2a0[0x93];std::int8_t Locomotor;std::uint8_t Pad334[0x14];std::int8_t TeamIndex;};
FIELD(Ability_Object_ZZ,Signal,0x38);FIELD(Ability_Object_ZZ,Id,0x50);FIELD(Ability_Object_ZZ,Owner,0x58);FIELD(Ability_Object_ZZ,Position,0x78);FIELD(Ability_Object_ZZ,State,0xf0);FIELD(Ability_Object_ZZ,Team,0x110);FIELD(Ability_Object_ZZ,Type,0x298);FIELD(Ability_Object_ZZ,Locomotor,0x333);FIELD(Ability_Object_ZZ,TeamIndex,0x348);
struct Ability_Type_ZZ {std::uint8_t Pad[0xf8];game_stl::String Name;};FIELD(Ability_Type_ZZ,Name,0xf8);
// Both stack event variants occupy rsp+70..rsp+2d7. Base cleanup at rsp+a0
// is member +30. SetUnitAbilityModeEvent ctor writes through +263.
struct Ability_Event_ZZ {void* VTable;std::uint8_t Pad8[0x1c];std::uint32_t Owner;std::uint8_t Pad28[8];std::uint8_t Members[0x22d];std::uint8_t NetworkFlag;std::uint8_t Pad25e[0xa];};
FIELD(Ability_Event_ZZ,Owner,0x24);FIELD(Ability_Event_ZZ,Members,0x30);FIELD(Ability_Event_ZZ,NetworkFlag,0x25d);static_assert(sizeof(Ability_Event_ZZ)==0x268);
// Private borrowed-object scratch: native CRT initialization and owned storage.
// Consumers read only Data/Count; no polymorphic vector methods are invoked.
Dynamic_Pointers_ZZ& Ability_Objects_ZZ(){
 struct Scratch {
  Dynamic_Pointers_ZZ Value{};
  ~Scratch(){foundation::free_dynamic_vector_storage(&Value);}
 };
 static Scratch scratch;
 return scratch.Value;
}
void Append_Ability_Object_ZZ(void* object){
 auto& v=Ability_Objects_ZZ();
 const auto capacity=static_cast<std::int32_t>(v.CapacityFlags&0x7fffffff);
 if(v.Count>=capacity)leaf::Resize_Pointer_Vector_BV(&v,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
 v.Data[v.Count++]=object;
}
bool Lua_Type_ZZ(void* object,std::uintptr_t descriptor){
 if(!object)return false;
 // Signature from call sites 140570d80/1405719a9/etc: LuaUserVar slot 4, RCX object, RAX descriptor.
 auto* type=Slot_ZZ<Descriptor_ZZ*(*)(void*)>(object,4)(object);while(type){if(engine::lua::Type_Matches(type,descriptor))return true;type=type->Parent;}return false;
}
void Lua_Addref_ZZ(void* object){
 // Signature from call sites 140570b63,140570dce,140571a32: slot 0, RCX only; RAX unused.
 Slot_ZZ<void(*)(void*)>(object,0)(object);
}
void Lua_Release_ZZ(void* object){if(object){
 // Signature from call sites 140570b28,14057198a,140571daa: slot 1, RCX only; RAX unused, RDX is vtable scratch.
 Slot_ZZ<void(*)(void*)>(object,1)(object);
}}
void Cleanup_Ability_Event_ZZ(Ability_Event_ZZ& event){::engine::modes::Destroy_Indices(event.Members);}
void Send_Mode_Event_ZZ(Ability_Event_ZZ& event,Ability_Wrapper_ZZ* wrapper,std::int32_t ability,const Vec3_ZZ& position,std::uint32_t id=0x3fffff){
 leaf::Initialize_Object_Command_BU(&event,&Ability_Objects_ZZ(),static_cast<std::uint32_t>(ability),static_cast<Ability_Object_ZZ*>(wrapper->Object)->Owner,&position,1,id);event.NetworkFlag=0;leaf::Dispatch_Unit_Ability_Event_ZM(&event);
}
void* Ability_Interface_ZZ(void* object,std::uint32_t id){
 // Signature from call sites 140570cd8 / 140572798: GameObject slot 2, RCX object,EDX interface index, RAX pointer.
 return Slot_ZZ<void*(*)(void*,std::uint32_t)>(object,2)(object,id);
}
void Signal_Ability_ZZ(void* object){leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?static_cast<Ability_Object_ZZ*>(object)->Signal:nullptr,0xb,0);}
}
namespace leaf {
std::uint32_t Activate_Ability_ZZ(void* self,void* script,void* arguments){
 auto* wrapper=static_cast<Ability_Wrapper_ZZ*>(self);if(!wrapper->Object)return 0;auto* args=static_cast<Lua_Arguments_ZZ*>(arguments);auto count=args->Last-args->First;
 if(count!=2){Script_Error_VR(script,"GameObjectWrapper::Activate_Ability -- invalid number of parameters.  Expected 2, got %d.",count);return 0;}
 void* name=args->First[0];bool isString=false;if(name){
  // Signature from call site 140570ae8: slot 4; RCX value, entry RDX script and computed R8 count=2 remain defined; RAX descriptor.
  auto* type=Slot_ZZ<Descriptor_ZZ*(*)(void*,void*,std::uint64_t)>(name,4)(name,script,2);while(type){if(engine::lua::Type_Matches(type,0x140a157d0)){isString=true;break;}type=type->Parent;}
 }
 if(!isString){Script_Error_VR(script,"GameObjectWrapper::Activate_Ability -- invalid type for ability 1.  Expected string.");return 0;}
 Lua_Addref_ZZ(name);auto* text=&static_cast<Lua_String_ZZ*>(name)->Text;std::int32_t ability=0;std::uint32_t result=0;
 void* converter=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
 // Signature from call site 140570b87: enum converter slot 4, RCX converter,RDX string,R8 int output, AL bool.
 if(!Slot_ZZ<std::uint8_t(*)(void*,const game_stl::String*,std::int32_t*)>(converter,4)(converter,text,&ability)){Script_Error_VR(script,"GameObjectWrapper::Activate_Ability -- unknown ability %s.",text->c_str());Lua_Release_ZZ(name);return 0;}
 if(!Has_Unit_Ability_VO(wrapper->Object,ability)){Lua_Warning_WA(script,"GameObjectWrapper::Activate_Ability -- Object %s does not have ability %s.",static_cast<Ability_Type_ZZ*>(static_cast<Ability_Object_ZZ*>(wrapper->Object)->Type)->Name.c_str(),text->c_str());Lua_Release_ZZ(name);return 0;}
 if(!Object_Owner_Permitted_NF(wrapper->Object,ability) || !Can_Perform_Object_Action_VN(wrapper->Object,ability,1,1)){Lua_Release_ZZ(name);return 0;}
 Ability_Objects_ZZ().Count=0;
 switch(ability){case 2:case 3:case 5:case 6:case 0xd:case 0xf:case 0x10:case 0x11:case 0x12:case 0x14:case 0x15:case 0x16:case 0x1b:case 0x1f:case 0x20:case 0x22:case 0x25:case 0x26:case 0x27:case 0x29:case 0x2d:case 0x2e:case 0x32:case 0x33:case 0x34:case 0x35:case 0x37:case 0x3a:case 0x3b:case 0x40:case 0x42:case 0x43:case 0x45:case 0x47:case 0x49:case 0x4a:{
  Signal_Ability_ZZ(wrapper->Object);if(static_cast<Ability_Object_ZZ*>(wrapper->Object)->TeamIndex!=-1){void* team=Ability_Interface_ZZ(wrapper->Object,0x16);for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i){void* member=collision::Interface_Member_At(team,i);Signal_Ability_ZZ(member);}}break;
 }default:break;}
 auto error=[&](std::uintptr_t format){Script_Error_VR(script,reimpl::at<const char>(format),text->c_str());};
 auto current=[&](){return static_cast<Ability_Object_ZZ*>(wrapper->Object);};
 auto appendCurrent=[&](bool team){void* object=wrapper->Object;if(team && current()->TeamIndex!=-1)object=Get_First_Node_Link(current()->Team);Append_Ability_Object_ZZ(object);};
 switch(ability){
 case 1:case 3:case 7:case 9:case 0xb:case 0x1d:case 0x20:case 0x21:case 0x27:case 0x28:case 0x2b:case 0x30:case 0x34:case 0x36:case 0x38:case 0x3c:case 0x3e:case 0x3f:case 0x41:case 0x44:case 0x45:case 0x46:
 case 2:case 6:case 0xa:case 0xc:{
  void* value=args->First[1];if(!Lua_Type_ZZ(value,0x140a157b0)){error(0x14089e150);break;}Lua_Addref_ZZ(value);auto flag=static_cast<Lua_Bool_ZZ*>(value)->Value;
  if(ability==2 && flag==static_cast<std::uint8_t>(Is_Unit_Ability_Enabled_VU(wrapper->Object,2,1))){Lua_Release_ZZ(value);break;}
  appendCurrent(ability==6 || ability==0xa || ability==0xc);Ability_Event_ZZ event;Construct_SetUnitAbilityModeEvent_Entry(&event,(ability==2 || ability==6 || ability==0xa || ability==0xc)?1:flag);Vec3_ZZ position{0,0,0};Send_Mode_Event_ZZ(event,wrapper,ability,position);reinterpret_cast<SetUnitAbilityModeEventClass*>(&event)->~SetUnitAbilityModeEventClass();Lua_Release_ZZ(value);if(ability==2)result=1;break;
 }
 case 5:case 0x1a:case 0x1c:case 0x2a:{
  Vec3_ZZ position;if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(args->First[1],&position,nullptr))){error(0x14089e1c0);break;}appendCurrent(false);Ability_Event_ZZ event;Construct_SetUnitAbilityModeEvent_Entry(&event,1);Vec3_ZZ copy=position;Send_Mode_Event_ZZ(event,wrapper,ability,copy);Cleanup_Ability_Event_ZZ(event);break;
 }
 case 0xd:case 0xf:case 0x10:case 0x12:case 0x14:case 0x15:case 0x16:case 0x1b:case 0x1e:case 0x1f:case 0x22:case 0x25:case 0x29:case 0x2d:case 0x33:case 0x35:case 0x37:case 0x3a:case 0x3b:case 0x40:case 0x42:
 case 0x13:{
  void* value=args->First[1];void* objectWrapper=nullptr;void* locationWrapper=nullptr;if(Lua_Type_ZZ(value,0x140a43b18)){Lua_Addref_ZZ(value);objectWrapper=value;}value=args->First[1];if(Lua_Type_ZZ(value,0x140a44280)){Lua_Addref_ZZ(value);locationWrapper=value;}
  void* target=nullptr;bool valid=true;
  if(!objectWrapper && !locationWrapper){error(0x14089e230);valid=false;}
  else {
   if(objectWrapper && !static_cast<Ability_Wrapper_ZZ*>(objectWrapper)->Object)valid=false;
   if(valid && locationWrapper){void* location=static_cast<Ability_Wrapper_ZZ*>(locationWrapper)->Location;
    // Signature from call sites 140571a5f/140571a77/140571e92/140571eaa: location slot 6, RCX location only, RAX object.
    if(!location || !Slot_ZZ<void*(*)(void*)>(location,6)(location))valid=false;else if(!objectWrapper)target=Slot_ZZ<void*(*)(void*)>(static_cast<Ability_Wrapper_ZZ*>(locationWrapper)->Location,6)(static_cast<Ability_Wrapper_ZZ*>(locationWrapper)->Location);
   }
   if(valid && objectWrapper)target=static_cast<Ability_Wrapper_ZZ*>(objectWrapper)->Object;
   if(!valid)Lua_Warning_WA(script,"GameObjectWrapper::Activate_Ability -- target object is already dead.");
  }
  if(valid){if(ability==0x13){appendCurrent(false);Ability_Event_ZZ event;Construct_SetUnitAbilityModeEvent_Entry(&event,1);auto* object=static_cast<Ability_Object_ZZ*>(target);Vec3_ZZ position=object->Position;Send_Mode_Event_ZZ(event,wrapper,ability,position,object->Id);Cleanup_Ability_Event_ZZ(event);}
   else {auto index=static_cast<std::int32_t>(collision::Type_Behavior_Index(current()->Type,static_cast<std::int32_t>(0)));auto mode=Value_At_Index(current()->Type,ability!=index);if(!mode){Script_Error_VR(script,"GameObjectWrapper::Activate_Ability -- unit ability %s is not hooked up to special ability logic for unit %s.  Check the GUI_Activated_Ability XML entry.",text->c_str(),static_cast<Ability_Type_ZZ*>(current()->Type)->Name.c_str());}
    else{appendCurrent(false);TacticalSpecialAbilityEventClass event;event.PlayerID=current()->Owner;Capture_Command_Object_IDs_CR(&event,&Ability_Objects_ZZ(),target,mode,ability,0);event.Execute();auto* state=current()->State;result=state && state->Mode==static_cast<std::int32_t>(mode);}
   }
  }
  Lua_Release_ZZ(locationWrapper);Lua_Release_ZZ(objectWrapper);break;
 }
 case 0xe:case 0x17:case 0x18:case 0x19:case 0x23:case 0x24:case 0x26:case 0x2c:case 0x2e:case 0x31:case 0x39:case 0x3d:case 0x48:{appendCurrent(true);Ability_Event_ZZ event;Construct_SetUnitAbilityModeEvent_Entry(&event,1);Vec3_ZZ position{0,0,0};Send_Mode_Event_ZZ(event,wrapper,ability,position);Cleanup_Ability_Event_ZZ(event);break;}
 case 0x11:{
  Vec3_ZZ position;if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(args->First[1],&position,nullptr))){error(0x14089e1c0);break;}if(!Scan_Records_From_Index_Entry(wrapper->Object,ability)){error(0x14089e390);break;}
  appendCurrent(false);Ability_Event_ZZ event;Construct_SetUnitAbilityModeEvent_Entry(&event,1);Vec3_ZZ copy=position;Send_Mode_Event_ZZ(event,wrapper,ability,copy);
  if(current()->Locomotor!=-1){void* locomotor=Ability_Interface_ZZ(wrapper->Object,1);if(locomotor){
   // Signature from call site 1405727aa: locomotor slot 96, RCX receiver only (RDX vtable scratch), AL bool.
   if(!Slot_ZZ<std::uint8_t(*)(void*)>(locomotor,96)(locomotor))result=1;
  }}Cleanup_Ability_Event_ZZ(event);break;
 }
 case 0x32:case 0x43:case 0x47:case 0x49:case 0x4a:{
  Vec3_ZZ position;if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(args->First[1],&position,nullptr))){error(0x14089e1c0);break;}void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),"Dummy_Barrage_Target");Vec3_ZZ orientation{0,0,0};void* target=Create_Object_ZI((*engine::modes::Manager_Field<Registry_Holder_ZZ*,0x38>())->Registry,type,current()->Owner,&position,&orientation,1,0);
  auto index=static_cast<std::int32_t>(collision::Type_Behavior_Index(current()->Type,static_cast<std::int32_t>(0)));auto mode=Value_At_Index(current()->Type,ability!=index);if(!mode){Script_Error_VR(script,"GameObjectWrapper::Activate_Ability -- unit ability %s is not hooked up to special ability logic for unit %s.  Check the GUI_Activated_Ability XML entry.",text->c_str(),static_cast<Ability_Type_ZZ*>(current()->Type)->Name.c_str());break;}
  TacticalSpecialAbilityEventClass event;event.PlayerID=current()->Owner;appendCurrent(false);Capture_Command_Object_IDs_CR(&event,&Ability_Objects_ZZ(),target,mode,ability,0);event.Execute();result=1;break;
 }
 default:error(0x14089e3f0);break;
 }
 Lua_Release_ZZ(name);return result;
}
REIMPL_REPLACE(0x140570a50,leaf::Activate_Ability_ZZ);
}
