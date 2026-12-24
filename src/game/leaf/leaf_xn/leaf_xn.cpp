#include "game/net/packet_port.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/camera/effect_parameters.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/render/scene_root.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/modal.hpp"
#include "game/ui/modal_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/camera/random.hpp"
#include "game/foundation/random_state.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/net/nat_utility.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "leaf_api_xn.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
namespace {
// Game mode's registry, as loaded by SwitchSidesCommand slot 3.
struct Mode_XN {std::uint8_t Pad[0x18];void* Registry;};
static_assert(offsetof(Mode_XN,Registry)==0x18);
// PersonalityClass: fields initialized by 14060f400, destructor 14060f160.
struct Personality_XN {
 game_stl::String Name;
 float Probability[2];
 game_stl::Vector<game_stl::String> Names;
 std::uint64_t Members[18];
 game_stl::Vector<void*> Tail;
 std::uint32_t Mode;
 std::uint8_t Padding[4];
};
static_assert(offsetof(Personality_XN,Name)==0);
static_assert(offsetof(Personality_XN,Probability)==0x20);
static_assert(offsetof(Personality_XN,Names)==0x28);
static_assert(offsetof(Personality_XN,Members)==0x40);
static_assert(offsetof(Personality_XN,Tail)==0xd0);
static_assert(offsetof(Personality_XN,Mode)==0xe8);
static_assert(sizeof(Personality_XN)==0xf0);
struct Scale_Override_XN {std::uint8_t Pad[0x40];float Scale;};
struct Object_Type_XN {std::uint8_t Pad[0x658];float Scale;std::uint8_t Gap[0x1d90];float Attachment_Count_Factor;};
struct Parent_Object_XN {
 std::uint8_t Pad[0x240];Scale_Override_XN* Override;
 std::uint8_t Gap248[0x50];Object_Type_XN* Type;void* Render_Model;
 std::uint8_t Gap2a8[0x38];void* Parent;
 std::uint8_t Gap2e8[8];std::uint32_t Bone;
 std::uint8_t Gap2f4[0x34];std::uint32_t Attachment_Count;
};
static_assert(offsetof(Scale_Override_XN,Scale)==0x40);
static_assert(offsetof(Object_Type_XN,Scale)==0x658);
static_assert(offsetof(Object_Type_XN,Attachment_Count_Factor)==0x23ec);
static_assert(offsetof(Parent_Object_XN,Override)==0x240);
static_assert(offsetof(Parent_Object_XN,Type)==0x298);
static_assert(offsetof(Parent_Object_XN,Render_Model)==0x2a0);
static_assert(offsetof(Parent_Object_XN,Parent)==0x2e0);
static_assert(offsetof(Parent_Object_XN,Bone)==0x2f0);
static_assert(offsetof(Parent_Object_XN,Attachment_Count)==0x328);
}
namespace leaf {
// RIP target: 140037497 + a29959 = a60df0; the target returns bool AL.
bool Select_All_Command_XN() {return Select_All_Eligible_Objects_XL(engine::ui::HUD_Field<void,0x0>());}
REIMPL_REPLACE(0x140037490,leaf::Select_All_Command_XN);
// SwitchSidesCommand slot 3: target 1402b59b0 is void; no meaningful RAX.
void Switch_Sides_Command_XN() {
 if(*events::Scheduled_Field<std::uint8_t,0xbe>() && *engine::modes::Manager_Field<void*,0x38>() &&
    !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
  Switch_Player_Side_XK(::players::Primary_Field<void>());
  Refresh_List_Visibility_VZ((*engine::modes::Manager_Field<Mode_XN*,0x38>())->Registry);
 }
}
REIMPL_REPLACE(0x14001fb30,leaf::Switch_Sides_Command_XN);
bool Load_Ability_Children_XN(void* cursor,void* output) {return engine::modes::Load_Action_Children(cursor,*static_cast<game_stl::Vector<void*>*>(output));}
REIMPL_REPLACE(0x140517990,leaf::Load_Ability_Children_XN);
void* Create_Personality_XN(void* cursor) {
 if(!cursor)return nullptr;
 auto* p=static_cast<engine::ai::Personality*>(game_stl::Game_New(0xf0));
 *p={};p->Name.Capacity=15;p->ExtensionSize=2;Initialize_Negative_Pair_SF(p->Probability);
 try{Grow_String_Vector_ST(&p->Scripts,3);
  if((Load_Personality_WN(p,cursor)&0xff)&&Validate_Probability_Pair_CX(p->Probability))return p;
 }catch(...){engine::ai::Destroy_Personality(p);throw;}
 engine::ai::Destroy_Personality(p);return nullptr;
}

REIMPL_REPLACE(0x14060f400,leaf::Create_Personality_XN);
void Attach_To_Parent_XN(void* self,void* parent,std::uint32_t bone,const float* translation) {
 if(parent==self)return;
 auto* object=static_cast<Parent_Object_XN*>(self);
 auto* target=static_cast<Parent_Object_XN*>(parent);
 if(object->Render_Model && game::Get_Hierarchy_Model(object->Render_Model)) {
  float parent_scale=target->Type->Scale;
  if(target->Override)parent_scale=target->Override->Scale;
  if(parent_scale!=0.0f) {
   float scale=object->Type->Scale;
   if(object->Override)scale=object->Override->Scale;
   scale=scale/parent_scale;
   const float zero=scale*0.0f;
   const float x=translation[0],y=translation[1],z=translation[2];
   float matrix[12]={scale,zero,zero,((zero*y+scale*x)+zero*z)+0.0f,
                     zero,scale,zero,((scale*y+zero*x)+zero*z)+0.0f,
                     zero,zero,scale,((zero*y+zero*x)+scale*z)+0.0f};
   Set_Parent_Transform_RO(game::Get_Hierarchy_Model(object->Render_Model),matrix);
  }
 }
 Update_Object_Transform_XK(self,0);Remove_Attached_Model_PT(self);
 object->Parent=parent;object->Bone=bone;Attach_Object_Render_Model_UQ(self);
 if(object->Type->Attachment_Count_Factor>0.0f && target)++target->Attachment_Count;
}
REIMPL_REPLACE(0x14038d320,leaf::Attach_To_Parent_XN);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
namespace {
template<class Fn> Fn Slot_XN(void* self,std::size_t slot) {return (*static_cast<Fn**>(self))[slot];}
struct Formation_XN {
 game_stl::Vector<void*> Objects;
 std::uint8_t Gap18[0x40];std::uint8_t Path[0x30];std::uint32_t Angular_Mode;
 std::uint8_t Gap8c[0x74];foundation::IdentityMap First_Map,Second_Map;
 std::uint8_t Gap180[0x40];std::uint32_t State;
};
static_assert(offsetof(Formation_XN,Objects)==0);
static_assert(offsetof(Formation_XN,Path)==0x58);
static_assert(offsetof(Formation_XN,Angular_Mode)==0x88);
static_assert(offsetof(Formation_XN,First_Map)==0x100);
static_assert(offsetof(Formation_XN,Second_Map)==0x140);
static_assert(offsetof(Formation_XN,State)==0x1c0);
struct Signal_Object_XN {std::uint8_t Pad[0x38];std::uint8_t Signal[8];};
static_assert(offsetof(Signal_Object_XN,Signal)==0x38);
#pragma pack(push,1)
struct Position_State_XN {
 std::uint8_t Pad[8];float Position[3];std::uint8_t Gap14[0x1b0];
 std::uint64_t Cell[2];
};
#pragma pack(pop)
static_assert(offsetof(Position_State_XN,Position)==8);
static_assert(offsetof(Position_State_XN,Cell)==0x1c4);
struct Group_Position_XN {std::uint8_t Pad[0xa4];float Previous[3],Current[3];};
static_assert(offsetof(Group_Position_XN,Previous)==0xa4);
static_assert(offsetof(Group_Position_XN,Current)==0xb0);
struct Movement_Object_XN {
 void* VTable;std::uint8_t Gap08[0x30];std::uint8_t Signal[8];
 std::uint8_t Gap40[0x38];float Position[3];std::uint8_t Gap84[0x24];
 Position_State_XN* State;std::uint8_t Gapb0[0x60];Group_Position_XN* Group;
 std::uint8_t Gap118[0x230];std::uint8_t Group_Marker;
};
static_assert(offsetof(Movement_Object_XN,Signal)==0x38);
static_assert(offsetof(Movement_Object_XN,Position)==0x78);
static_assert(offsetof(Movement_Object_XN,State)==0xa8);
static_assert(offsetof(Movement_Object_XN,Group)==0x110);
static_assert(offsetof(Movement_Object_XN,Group_Marker)==0x348);
struct Height_Type_XN {std::uint8_t Pad[0xdfc];float Height;};
static_assert(offsetof(Height_Type_XN,Height)==0xdfc);
struct Spatial_Record_XN {std::uint8_t Storage[0x38];};
static_assert(sizeof(Spatial_Record_XN)==0x38);
struct Spatial_Mode_XN {
 std::uint8_t Pad[0x18];std::int32_t Count;std::uint8_t Gap1c[4];void* Mode;
 std::uint8_t Gap28[0xa8];Spatial_Record_XN* Cells;void* First;void* Second;
 std::uint8_t Gape8[0x470];void* Third;
};
static_assert(offsetof(Spatial_Mode_XN,Count)==0x18);
static_assert(offsetof(Spatial_Mode_XN,Mode)==0x20);
static_assert(offsetof(Spatial_Mode_XN,Cells)==0xd0);
static_assert(offsetof(Spatial_Mode_XN,First)==0xd8);
static_assert(offsetof(Spatial_Mode_XN,Second)==0xe0);
static_assert(offsetof(Spatial_Mode_XN,Third)==0x558);
}
namespace leaf {
std::uint32_t Place_Formation_XN(void* self,std::uint32_t orders,std::uint8_t retry) {
 auto* formation=static_cast<Formation_XN*>(self);
 Compute_Formation_Angular_Rate_QO(self);
 if(!formation->Angular_Mode)formation->Angular_Mode=1;
 if(orders>1) {
  game_stl::Vector<std::uint32_t> widths{};Build_Formation_Path_Widths_TZ(self,&widths);
  if(widths.First)game_stl::Deallocate_Bytes(widths.First,(std::uintptr_t(widths.End)-std::uintptr_t(widths.First))&~std::uintptr_t(3));
 }
 // Stack local starts at rsp+38; next saved register is rsp+70: 0x38 available.
 float frame[14];collision::Initialize_Collision_Bounds(frame);
 if(!Compute_Oriented_Formup_Box_QO(self,frame))return 0;
 foundation::clear_identity_map(&formation->Second_Map);
 foundation::clear_identity_map(&formation->First_Map);
 auto placed=static_cast<std::uint8_t>(Place_Formation_Rows_XA(self,frame,0,orders));
 if(orders<=1)return placed;
 leaf::Copy_Formation_Id_Values_JU(self);
 if(placed) {
  Rebuild_Formation_Path_XK(self);Build_Formation_Neighbors_WS(self);
  if(retry && Trim_Path_Before_Obstacles_XL(self) && Compute_Path_Length_BU(formation->Path)>0.0f)Place_Formation_XN(self,orders,0);
  return 1;
 }
 auto remaining=static_cast<std::uint32_t>((std::intptr_t(formation->Objects.Last)-std::intptr_t(formation->Objects.First))>>3);
 for(std::uint64_t i=0;remaining;--remaining,++i) {
  const auto count=static_cast<std::uint64_t>((std::intptr_t(formation->Objects.Last)-std::intptr_t(formation->Objects.First))>>3);
  if(i<count && formation->Objects.First[i]) {
   auto* object=static_cast<Signal_Object_XN*>(formation->Objects.First[i]);
   Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signal,10,0);
  }
 }
 formation->State=3;return 0;
}
REIMPL_REPLACE(0x14040eb90,leaf::Place_Formation_XN);
void Move_Object_And_Children_XN(void* self,const float* destination) {
 auto* object=static_cast<Movement_Object_XN*>(self);
 // Signature from call site 1403abba3: RCX receiver, EDX=1, RAX consumed as pointer.
 void* movement=Slot_XN<void*(*)(void*,std::uint32_t)>(self,2)(self,1);
 if(movement) {
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  // Signature from call site 1403abbb8: only RCX defined; R8 is vtable scratch.
  void* coordinator=Slot_XN<void*(*)(void*)>(mode,0x228/8)(mode);
  if(!coordinator)return;
  Remove_Object_From_Coordinators_NM(coordinator,self);
  Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signal,11,0);
  auto get=Slot_XN<std::uint32_t(*)(void*)>(movement,0x188/8);
  auto set=Slot_XN<void(*)(void*,std::uint32_t)>(movement,0x138/8);
  // Signature from call sites 1403abbf1/1403abbfc: RCX; then RCX and EDX=EAX.
  const auto value=get(movement);set(movement,value);
 }
 float position[3]={destination[0],destination[1],destination[2]};
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 1403abc39: RCX only, EAX compared with 2.
 const auto kind=mode?Slot_XN<std::uint32_t(*)(void*)>(mode,0xe0/8)(mode):*engine::modes::Manager_Field<std::uint32_t,0x1c>();
 if(kind==2)position[2]+=static_cast<Height_Type_XN*>(GameObject_Get_Effective_Type_OV(self))->Height;
 if(object->Group_Marker!=255) {
  // Signature from call site 1403abc78: RCX, EDX=0x16; RAX pointer.
  void* team=Slot_XN<void*(*)(void*,std::uint32_t)>(self,2)(self,0x16);
  if(!team)return;
  for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
   auto* child=static_cast<Movement_Object_XN*>(collision::Interface_Member_At(team,i));
   if(child) {
    float child_position[3]={position[0]+(child->Position[0]-object->Position[0]),position[1]+(child->Position[1]-object->Position[1]),(child->Position[2]-object->Position[2])+position[2]};
    Move_Object_And_Children_XN(child,child_position);
   }
  }
  for(std::size_t i=0;i<3;++i)object->Group->Current[i]=position[i];
  for(std::size_t i=0;i<3;++i)object->Group->Previous[i]=position[i];
 }
 if(!movement) {
  object->Position[0]=position[0];object->Position[2]=position[2];object->Position[1]=position[1];Update_Object_Transform_XK(self,1);
 } else {
  // Signature from call site 1403abd8c: RCX receiver, RDX points at the 3 floats.
  Slot_XN<void(*)(void*,const float*)>(movement,0x2f8/8)(movement,position);
  Update_Object_Transform_XK(self,1);
  for(std::size_t i=0;i<3;++i)object->State->Position[i]=object->Position[i];
  object->State->Cell[0]=~std::uint64_t(0);object->State->Cell[1]=~std::uint64_t(0);
  Ensure_Movement_Coordinator_UQ(self);
 }
}
REIMPL_REPLACE(0x1403abb80,leaf::Move_Object_And_Children_XN);
void Update_Spatial_Cell_Sizes_XN(void* self) {
 auto* owner=static_cast<Spatial_Mode_XN*>(self);
 // Signature from call site 1402af52c: RCX mode, RDX out box (six floats).
 float box[6];Slot_XN<void(*)(void*,float*)>(owner->Mode,0x1f8/8)(owner->Mode,box);
 bool empty=true;for(float value:box)if(value!=0.0f)empty=false;
 if(empty) {
  for(std::int32_t i=0;i<owner->Count;++i)Reset_Spatial_Cell_Size_XK(owner->Cells+i);
  Reset_Spatial_Cell_Size_XK(owner->First);Reset_Spatial_Cell_Size_XK(owner->Second);
  // Signature from call sites 1402af5cb/1402af72f: RCX only, EAX mode kind.
  if(Slot_XN<std::uint32_t(*)(void*)>(owner->Mode,0xe0/8)(owner->Mode)==2)Reset_Spatial_Cell_Size_XK(owner->Third);
  return;
 }
 const float low[3]={box[0]-box[3]*1.1f,box[1]-box[4]*1.1f,box[2]-box[5]*1.1f};
 const float high[3]={box[3]*1.1f+box[0],box[1]+box[4]*1.1f,box[2]+box[5]*1.1f};
 const float height=high[2]-low[2];
 // Signature from call sites 1402af665/675/741/751: RCX; result in XMM0.
 auto value=[&](std::size_t slot) {return Slot_XN<float(*)(void*)>(owner->Mode,slot)(owner->Mode);};
 const float first=value(0x120/8),second=value(0x128/8);
 auto set=[&](void* cell,float width,float size) {
  float dimensions[3]={width,width,height};
  Set_Spatial_Cell_Size_XK(cell,reinterpret_cast<std::uintptr_t>(low),reinterpret_cast<std::uintptr_t>(high),reinterpret_cast<std::uintptr_t>(dimensions),size);
 };
 for(std::int32_t i=0;i<owner->Count;++i)set(owner->Cells+i,first,second);
 set(owner->First,first,second);set(owner->Second,first,second);
 if(Slot_XN<std::uint32_t(*)(void*)>(owner->Mode,0xe0/8)(owner->Mode)==2) {
  const float third=value(0x130/8),fourth=value(0x138/8);set(owner->Third,third,fourth);
 }
}
REIMPL_REPLACE(0x1402af4f0,leaf::Update_Spatial_Cell_Sizes_XN);
}

#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/foundation/random_hash.hpp"
#include <cmath>
namespace {
struct Modal_XN {
 std::uint8_t Enabled,Flag1,Black_Attached,Pad3;
 float Black_Duration,Black_Remaining;
 std::uint8_t Black_Out,Black_Fading,Wait_Prepare,Wait_Black;
 std::uint8_t Gap10[4];float Fade_Duration,Fade_Remaining,Fade_Amount;
 std::uint8_t Fade_Out,Fade_Active,Fade_Attached;std::uint8_t Gap23[5];
 void* Renderer;void* Camera;void* Black_Quad;void* First_Quad;void* Second_Quad;
 std::uint8_t Gap50[0x19];std::uint8_t Track_Active;std::uint8_t Gap6a[6];
 float Angle_Delta,Angle_Start,Angle_Duration,Angle_Elapsed;
 std::uint8_t Angle_Active,Flag81,Flag82,Reset_Black;
};
static_assert(offsetof(Modal_XN,Enabled)==0);
static_assert(offsetof(Modal_XN,Black_Attached)==2);
static_assert(offsetof(Modal_XN,Black_Duration)==4);
static_assert(offsetof(Modal_XN,Black_Remaining)==8);
static_assert(offsetof(Modal_XN,Black_Out)==0xc);
static_assert(offsetof(Modal_XN,Black_Fading)==0xd);
static_assert(offsetof(Modal_XN,Wait_Prepare)==0xe);
static_assert(offsetof(Modal_XN,Wait_Black)==0xf);
static_assert(offsetof(Modal_XN,Fade_Duration)==0x14);
static_assert(offsetof(Modal_XN,Fade_Remaining)==0x18);
static_assert(offsetof(Modal_XN,Fade_Amount)==0x1c);
static_assert(offsetof(Modal_XN,Fade_Out)==0x20);
static_assert(offsetof(Modal_XN,Fade_Active)==0x21);
static_assert(offsetof(Modal_XN,Fade_Attached)==0x22);
static_assert(offsetof(Modal_XN,Renderer)==0x28);
static_assert(offsetof(Modal_XN,Camera)==0x30);
static_assert(offsetof(Modal_XN,Black_Quad)==0x38);
static_assert(offsetof(Modal_XN,First_Quad)==0x40);
static_assert(offsetof(Modal_XN,Second_Quad)==0x48);
static_assert(offsetof(Modal_XN,Track_Active)==0x69);
static_assert(offsetof(Modal_XN,Angle_Delta)==0x70);
static_assert(offsetof(Modal_XN,Angle_Start)==0x74);
static_assert(offsetof(Modal_XN,Angle_Duration)==0x78);
static_assert(offsetof(Modal_XN,Angle_Elapsed)==0x7c);
static_assert(offsetof(Modal_XN,Angle_Active)==0x80);
static_assert(offsetof(Modal_XN,Reset_Black)==0x83);
struct Camera_Angles_XN {std::uint8_t Pad[0x14];float Angle;};
static_assert(offsetof(Camera_Angles_XN,Angle)==0x14);
struct Decal_Choice_XN {float First,Second;};
static_assert(sizeof(Decal_Choice_XN)==8);
struct Decal_Emitter_XN {
 std::uint8_t Pad[0x20];game_stl::String Render_Mode,Unused_Name;
 float Scale,Width,Height,Angle,Age;
 std::uint8_t Flag,Gap75[3];std::int32_t Option;
 std::uint8_t Random_Angle,Gap7d[3];float Variation;std::uint8_t Gap84[4];
 game_stl::Vector<Decal_Choice_XN> Choices;
};
static_assert(offsetof(Decal_Emitter_XN,Render_Mode)==0x20);
static_assert(offsetof(Decal_Emitter_XN,Unused_Name)==0x40);
static_assert(offsetof(Decal_Emitter_XN,Scale)==0x60);
static_assert(offsetof(Decal_Emitter_XN,Width)==0x64);
static_assert(offsetof(Decal_Emitter_XN,Height)==0x68);
static_assert(offsetof(Decal_Emitter_XN,Angle)==0x6c);
static_assert(offsetof(Decal_Emitter_XN,Age)==0x70);
static_assert(offsetof(Decal_Emitter_XN,Flag)==0x74);
static_assert(offsetof(Decal_Emitter_XN,Option)==0x78);
static_assert(offsetof(Decal_Emitter_XN,Random_Angle)==0x7c);
static_assert(offsetof(Decal_Emitter_XN,Variation)==0x80);
static_assert(offsetof(Decal_Emitter_XN,Choices)==0x88);
struct Decal_XN {
 std::uint8_t Pad[0xe4];std::uint8_t Expired;std::uint8_t Gape5[0x6b];
 float Age;std::uint8_t Gap154[0xc8];std::uint32_t Render_Mode;
 std::uint32_t Option;std::uint8_t Flag;
};
static_assert(offsetof(Decal_XN,Expired)==0xe4);
static_assert(offsetof(Decal_XN,Age)==0x150);
static_assert(offsetof(Decal_XN,Render_Mode)==0x21c);
static_assert(offsetof(Decal_XN,Option)==0x220);
static_assert(offsetof(Decal_XN,Flag)==0x224);
struct Terrain_XN {std::uint8_t Pad[0x130];Decal_XN** Decals;std::int32_t Count;};
static_assert(offsetof(Terrain_XN,Decals)==0x130);
static_assert(offsetof(Terrain_XN,Count)==0x138);
}
namespace leaf {
void Update_Modal_Effects_XN(void* self,float delta) {
 auto* modal=static_cast<Modal_XN*>(self);
 if(!modal->Enabled)return;
 // Signature from call sites 14044bcbc/14044bd1e: RCX camera, AL tested.
 auto waiting=[&] {return Slot_XN<bool(*)(void*)>(modal->Camera,9)(modal->Camera);};
 if(modal->Wait_Prepare && modal->Camera) {
  if(waiting())return;Prepare_Transition_XK(self);modal->Wait_Prepare=0;
 }
 if(!modal->Wait_Black) {
  if(modal->Reset_Black) {
   std::uint8_t wait=0;
   if(modal->Enabled) {Fade_To_Black_NS(self);wait=modal->Wait_Black;modal->Black_Out=1;modal->Black_Fading=1;modal->Black_Duration=1.0f;modal->Black_Remaining=1.0f;}
   modal->Reset_Black=0;
   if(wait && modal->Camera) {if(waiting())return;Fade_To_Black_NS(self);modal->Wait_Black=0;}
  }
 } else if(modal->Camera) {if(waiting())return;Fade_To_Black_NS(self);modal->Wait_Black=0;}
 if(modal->Black_Fading) {
  modal->Black_Remaining-=delta;
  float alpha;
  bool apply=true;
  void* table=nullptr;
  if(modal->Black_Remaining>0.0f || std::isnan(modal->Black_Remaining)) {
   // COMISS zero,remaining; JB takes the positive/NaN path.
   alpha=modal->Black_Remaining/modal->Black_Duration;
   if(!modal->Black_Out)alpha=1.0f-alpha;
   table=*static_cast<void**>(modal->Black_Quad);
  } else {
   modal->Black_Fading=0;modal->Black_Duration=0;modal->Black_Remaining=0;
   if(modal->Black_Out) {Remove_From_Six_Render_Lists_CE(modal->Renderer,modal->Black_Quad);modal->Black_Attached=0;apply=false;}
   alpha=1.0f;if(apply)table=*static_cast<void**>(modal->Black_Quad);
  }
  if(apply) {
   float color[4];void* value=engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(color,0,0,0,alpha);
   // Signature from call site 14044bde8: RCX quad, RDX color; table captured before constructor.
   reinterpret_cast<void(*)(void*,void*)>(static_cast<void**>(table)[5])(modal->Black_Quad,value);

  }
 }
 if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
 if(modal->Fade_Active) {
  modal->Fade_Remaining-=delta;
  if(modal->Fade_Remaining>0.0f || std::isnan(modal->Fade_Remaining)) {
   float amount=modal->Fade_Remaining/modal->Fade_Duration;
   modal->Fade_Amount=engine::config::Current_Modal_Configuration().Letterbox_Height;
   if(modal->Fade_Out)amount=1.0f-amount;
   modal->Fade_Amount=engine::config::Current_Modal_Configuration().Letterbox_Height*amount;
   // Signature from call sites 14044becb/14044bede: RCX, XMM1=1, XMM2=amount.
   Slot_XN<void(*)(void*,float,float)>(modal->First_Quad,4)(modal->First_Quad,1.0f,modal->Fade_Amount);
   Slot_XN<void(*)(void*,float,float)>(modal->Second_Quad,4)(modal->Second_Quad,1.0f,modal->Fade_Amount);
   // Signature from call sites 14044beee/14044bf05: RCX, XMM1=0, XMM2=0 / 1-amount.
   Slot_XN<void(*)(void*,float,float)>(modal->First_Quad,2)(modal->First_Quad,0,0);
   Slot_XN<void(*)(void*,float,float)>(modal->Second_Quad,2)(modal->Second_Quad,0,1.0f-modal->Fade_Amount);
  } else {
   modal->Fade_Active=0;modal->Fade_Duration=0;modal->Fade_Remaining=0;
   if(!modal->Fade_Out) {Remove_From_Six_Render_Lists_CE(modal->Renderer,modal->First_Quad);Remove_From_Six_Render_Lists_CE(modal->Renderer,modal->Second_Quad);modal->Fade_Attached=0;Set_Modal_Suspension_CA(self,false);modal->Fade_Amount=0;}
   else {Prepare_Transition_XK(self);modal->Fade_Amount=engine::config::Current_Modal_Configuration().Letterbox_Height;}
  }
 }
 if(modal->Track_Active) {if(!modal->Camera)return;Advance_Camera_Track_QH(self);}
 if(modal->Angle_Active && modal->Camera) {
  // Signature from call site 14044bf35: RCX only; RAX points at camera angles.
  auto* angles=Slot_XN<Camera_Angles_XN*(*)(void*)>(modal->Camera,0x1e8/8)(modal->Camera);
  modal->Angle_Elapsed+=delta;
  float start=modal->Angle_Start,change=modal->Angle_Delta;
  if(modal->Angle_Elapsed<modal->Angle_Duration || std::isnan(modal->Angle_Elapsed) || std::isnan(modal->Angle_Duration))change=(modal->Angle_Elapsed/modal->Angle_Duration)*change;
  else {modal->Angle_Active=0;modal->Angle_Delta=0;modal->Angle_Start=0;modal->Angle_Duration=0;modal->Angle_Elapsed=0;}
  float angle=start+change;while(angle<0)angle+=360.0f;while(angle>=360.0f)angle-=360.0f;angles->Angle=angle;
 }
}
REIMPL_REPLACE(0x14044bc90,leaf::Update_Modal_Effects_XN);
bool Emit_Terrain_Decal_XN(void* self,const float* matrix) {
 auto* emitter=static_cast<Decal_Emitter_XN*>(self);
 auto count=static_cast<std::int32_t>((std::intptr_t(emitter->Choices.Last)-std::intptr_t(emitter->Choices.First))>>3);
 if(!count)return false;
 float point[3]={matrix[3],matrix[7],matrix[11]};void* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return false;
 // Signature from call sites 1405f0dbb/1405f0dd0: RCX receiver, RAX pointer; RDX is vtable scratch at second call.
 void* scene=Slot_XN<void*(*)(void*)>(mode,0x100/8)(mode);if(!scene)return false;
 void* world=Slot_XN<void*(*)(void*)>(scene,0x78/8)(scene);
 auto* terrain=engine::graphics::Scene_Root<Terrain_XN*>(world);if(!terrain)return false;
 const float original_z=point[2];Sample_Terrain_SK(terrain,point[0],point[1],point,nullptr);
 const float size=emitter->Width>emitter->Height?emitter->Width:emitter->Height;
 // Constants checked at 1408a8890 (.53) and 140800908 (.3).
 if(std::fabs(original_z-point[2])>size*0.53f)return false;
 const auto decals=terrain->Count;std::int32_t matches=0;
 for(std::int32_t i=0;i<decals;++i) {
  auto* decal=terrain->Decals[i];const auto flag=decal->Flag;Update_Terrain_Decal_Age(decal);const auto expired=decal->Expired;
  const auto opacity=reimpl::original<float(*)(void*)>(0x14014f870)(decal);
  if((static_cast<std::uint8_t>(opacity>=0.3f)&(static_cast<std::uint8_t>(expired==0)|flag))!=0) {
   float copy[3]={point[0],point[1],point[2]};if(Point_In_Quad_QI(decal,copy)&&++matches>1)return false;
  }
 }
 auto* random=foundation::Free_Random_State_Field<std::uint32_t>();
 if(emitter->Random_Angle)emitter->Angle=foundation::random_range(random,-6.2831854820251465f,6.2831854820251465f);
 else {
  float x=matrix[0],y=matrix[4];const float length=foundation::Square_Root((x*x+y*y)+matrix[8]*matrix[8]);
  if(length>0) {const float scale=1.0f/length;x*=scale;y*=scale;}
  emitter->Angle=reimpl::original<float(*)(float)>(0x1407823c8)(x);if(y<0)emitter->Angle=-emitter->Angle;
 }
 void* memory=game_stl::Game_New(0x248);auto* decal=memory?static_cast<Decal_XN*>(Construct_Terrain_Decal_UT(memory)):nullptr;
 auto choice=foundation::random_integer(random,0,count-1);
 const float scale=foundation::random_range(random,1.0f-emitter->Variation,emitter->Variation+1.0f);
 float dimensions[2]={scale*emitter->Width,scale*emitter->Height};float copy[3]={point[0],point[1],point[2]};
 Set_Terrain_Shadow_XL(decal,terrain,copy,emitter->Angle,dimensions,emitter->Scale,static_cast<std::int32_t>(emitter->Choices.First[choice].First),static_cast<std::int32_t>(emitter->Choices.First[choice].Second),*engine::config::Game_Constants_Field<std::int32_t,0x121f8>(),emitter->Option);
 decal->Age=emitter->Age;
 game_stl::String text;leaf::Copy_String_Construct(&text,&emitter->Render_Mode);
 decal->Render_Mode=Consume_Render_Mode_CF(&text);
 leaf::Copy_String_Construct(&text,&emitter->Unused_Name);Tidy_String_Member_Entry(&text);
 decal->Option=0;decal->Flag=emitter->Flag;Append_Renderable_Reference_NY(terrain,decal);return true;
}
REIMPL_REPLACE(0x1405f0d40,leaf::Emit_Terrain_Decal_XN);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <cstring>
namespace {
// Cinematic track key, stride 0x54 in 140499c60/140499dd0.
struct Camera_Key_XN {
 float Position[3],Auxiliary[3],Offset[3];
 std::int32_t Frame,Mode,Object_Id,Other_Id,Flags;
 float Tension,Parameter3c,Parameter40,Ease_In,Ease_Out;
 std::int32_t Duration;std::uint8_t Flag0,Flag1,Flag2,Padding;
};
static_assert(sizeof(Camera_Key_XN)==0x54);
static_assert(offsetof(Camera_Key_XN,Position)==0);
static_assert(offsetof(Camera_Key_XN,Auxiliary)==0xc);
static_assert(offsetof(Camera_Key_XN,Offset)==0x18);
static_assert(offsetof(Camera_Key_XN,Frame)==0x24);
static_assert(offsetof(Camera_Key_XN,Mode)==0x28);
static_assert(offsetof(Camera_Key_XN,Object_Id)==0x2c);
static_assert(offsetof(Camera_Key_XN,Other_Id)==0x30);
static_assert(offsetof(Camera_Key_XN,Flags)==0x34);
static_assert(offsetof(Camera_Key_XN,Tension)==0x38);
static_assert(offsetof(Camera_Key_XN,Parameter3c)==0x3c);
static_assert(offsetof(Camera_Key_XN,Parameter40)==0x40);
static_assert(offsetof(Camera_Key_XN,Ease_In)==0x44);
static_assert(offsetof(Camera_Key_XN,Ease_Out)==0x48);
static_assert(offsetof(Camera_Key_XN,Duration)==0x4c);
static_assert(offsetof(Camera_Key_XN,Flag0)==0x50);
static_assert(offsetof(Camera_Key_XN,Flag1)==0x51);
static_assert(offsetof(Camera_Key_XN,Flag2)==0x52);
struct Key_Vector_XN {void* VTable;Camera_Key_XN* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Key_Vector_XN)==0x18);
struct Camera_Track_XN {
 Key_Vector_XN Position_Keys,Rotation_Keys;
 std::uint8_t Gap30[0x60];float Rotation[3],Position[3],Old_Rotation[3],Old_Position[3];
 std::uint8_t Gapc0[0x8c];std::uint32_t Time[2],Frame;
 std::uint8_t Gap158[8];void* Mode;
 std::uint8_t Gap168[0x3c];float Object_Size,Zoom;
 std::uint8_t Gap1ac[8];float Yaw,Pitch;std::uint8_t Gap1bc;std::uint8_t Flag1bd;
 std::uint8_t Gap1be[0xb2];float Blend;
 std::uint8_t Gap274[4];std::uint8_t Shake[0x9c];std::uint8_t Flag314,Selection,Flag316,Flag317;
 void* Sound_Object;std::uint8_t Gap320[0xc];std::uint8_t Flag32c;
};
static_assert(offsetof(Camera_Track_XN,Position_Keys)==0);
static_assert(offsetof(Camera_Track_XN,Rotation_Keys)==0x18);
static_assert(offsetof(Camera_Track_XN,Rotation)==0x90);
static_assert(offsetof(Camera_Track_XN,Position)==0x9c);
static_assert(offsetof(Camera_Track_XN,Old_Rotation)==0xa8);
static_assert(offsetof(Camera_Track_XN,Old_Position)==0xb4);
static_assert(offsetof(Camera_Track_XN,Time)==0x14c);
static_assert(offsetof(Camera_Track_XN,Frame)==0x154);
static_assert(offsetof(Camera_Track_XN,Mode)==0x160);
static_assert(offsetof(Camera_Track_XN,Object_Size)==0x1a4);
static_assert(offsetof(Camera_Track_XN,Zoom)==0x1a8);
static_assert(offsetof(Camera_Track_XN,Yaw)==0x1b4);
static_assert(offsetof(Camera_Track_XN,Pitch)==0x1b8);
static_assert(offsetof(Camera_Track_XN,Flag1bd)==0x1bd);
static_assert(offsetof(Camera_Track_XN,Blend)==0x270);
static_assert(offsetof(Camera_Track_XN,Shake)==0x278);
static_assert(offsetof(Camera_Track_XN,Selection)==0x315);
static_assert(offsetof(Camera_Track_XN,Sound_Object)==0x318);
static_assert(offsetof(Camera_Track_XN,Flag32c)==0x32c);
struct Camera_Object_XN {
 std::uint8_t Pad[0x28];void* Bounds_VTable;std::uint8_t Gap30[0x20];std::int32_t Id;
 std::uint8_t Gap54[4];std::int32_t Owner;std::uint8_t Gap5c[0x1c];float Position[3];
 std::uint8_t Gap84[8];float Heading;std::uint8_t Gap90[0x208];void* Type;void* Model;
 std::uint8_t Gap2a8[0x8e];std::uint8_t Team_Marker;std::uint8_t Gap337[0x69];
 std::uint8_t Flags;
};
static_assert(offsetof(Camera_Object_XN,Bounds_VTable)==0x28);
static_assert(offsetof(Camera_Object_XN,Id)==0x50);
static_assert(offsetof(Camera_Object_XN,Owner)==0x58);
static_assert(offsetof(Camera_Object_XN,Position)==0x78);
static_assert(offsetof(Camera_Object_XN,Heading)==0x8c);
static_assert(offsetof(Camera_Object_XN,Type)==0x298);
static_assert(offsetof(Camera_Object_XN,Model)==0x2a0);
static_assert(offsetof(Camera_Object_XN,Team_Marker)==0x336);
static_assert(offsetof(Camera_Object_XN,Flags)==0x3a0);
struct Bounds_XN {float Center[3],Extent[3];};
static_assert(sizeof(Bounds_XN)==0x18);
Camera_Key_XN Default_Key_XN() {Camera_Key_XN key{};key.Other_Id=-1;key.Tension=0.5f;key.Duration=300;return key;}
std::int32_t Random_Camera_XN(std::int32_t first,std::int32_t last) {return foundation::random_integer((&engine::camera::Random_State()),first,last);}
Camera_Object_XN* Lookup_Camera_XN(Camera_Track_XN* track,void* mode,std::uint32_t id) {
 track->Mode=mode;void* registry=mode?static_cast<Mode_XN*>(mode)->Registry:nullptr;
 if(mode && !registry)return nullptr;
 return static_cast<Camera_Object_XN*>(collision::Find_Object_By_Id(registry,id));
}
Bounds_XN* Object_Bounds_XN(Camera_Object_XN* object) {
 // Signature from call sites 1404a08a7,14049f903,1404a278a: RCX = object+28, RAX bounds pointer.
 void* bounds=&object->Bounds_VTable;return Slot_XN<Bounds_XN*(*)(void*)>(bounds,1)(bounds);
}
void Sound_Target_XN(Camera_Track_XN* track,void* object) {
 if(track->Sound_Object!=object) {
  if(track->Sound_Object)leaf::Update_Cinematic_Movement_Sounds(track->Sound_Object,0);
  track->Sound_Object=object;leaf::Update_Cinematic_Movement_Sounds(object,1);
 }
}
void Finish_Camera_XN(Camera_Track_XN* track,std::int32_t frames,float fade) {
 leaf::Set_Registry_Value_And_Scaled(track->Time,static_cast<float>(frames)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
 track->Frame=0;leaf::Start_Modal_Transition_XL(engine::ui::Modal_State(),fade);leaf::Set_Tactical_Modal_Pause_XL(track,0);
}
float Length_XN(float x,float y,float z) {return foundation::Square_Root((x*x+y*y)+z*z);}
void Transform_Point_XN(float* out,const float* m,float x,float y,float z) {
 out[0]=((x*m[0]+m[1]*y)+z*m[2])+m[3];
 out[1]=((x*m[4]+m[5]*y)+z*m[6])+m[7];
 out[2]=((x*m[8]+m[9]*y)+z*m[10])+m[11];
}
}
namespace leaf {
bool Initialize_Distant_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);
 auto* object=Lookup_Camera_XN(track,mode,id);if(!object)return false;
 auto* bounds=Object_Bounds_XN(object);float size=Length_XN(bounds->Extent[0],bounds->Extent[1],bounds->Extent[2]);
 const float z=bounds->Extent[2];float factor=0;
 // Constants checked against 1404a08d5..1404a094c.
 if(!(30.0f>=size)) {if(!(size<500.0f))factor=1;else {const float t=(size-30.0f)/(500.0f-30.0f);factor=(3.0f-t*2.0f)*(t*t);}}
 const auto frames=90-static_cast<std::int32_t>(factor*-180.0f);
 auto rotation=Default_Key_XN();rotation.Object_Id=static_cast<std::int32_t>(id);rotation.Ease_In=0.25f;rotation.Flag1=1;rotation.Duration=600;
 size*=2.0f;if(Random_Camera_XN(0,1)==1)size=-size;
 rotation.Flag0=Random_Camera_XN(0,1)==1;
 auto position=Default_Key_XN();position.Offset[0]=size;position.Offset[2]=z*1.25f;position.Mode=3;position.Object_Id=static_cast<std::int32_t>(id);
 position.Ease_In=0.25f;position.Duration=600;position.Flag0=rotation.Flag0;position.Flag1=1;
 Insert_Position_Key(self,&position);rotation.Mode=2;Insert_Rotation_Key(self,&rotation);
 Finish_Camera_XN(track,frames,0.5f);Sound_Target_XN(track,object);track->Blend=0.9f;return true;
}
REIMPL_REPLACE(0x1404a0830,leaf::Initialize_Distant_Camera_XN);
bool Initialize_Model_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);
 auto* object=Lookup_Camera_XN(track,mode,id);if(!object || !object->Model)return false;
 // Signature from call site 1404a2475: RCX model, RDX 0x18-byte bounds; R8 is vtable scratch.
 Bounds_XN bounds;Slot_XN<void(*)(void*,void*)>(object->Model,12)(object->Model,&bounds);
 auto frames=Random_Camera_XN(60,90);const float sign=Random_Camera_XN(0,1)==0?1.0f:-1.0f;
 // Signature from call site 1404a24d0: RCX model, RAX matrix pointer.
 const float* matrix=Slot_XN<const float*(*)(void*)>(object->Model,7)(object->Model);
 float point[3];Transform_Point_XN(point,matrix,bounds.Extent[0]*sign,-bounds.Extent[1],bounds.Extent[2]);
 auto rotation=Default_Key_XN();for(int i=0;i<3;++i)rotation.Position[i]=point[i];
 auto position=Default_Key_XN();for(int i=0;i<3;++i)position.Position[i]=point[i];position.Mode=2;position.Object_Id=-1;
 Insert_Position_Key(self,&position);rotation.Mode=2;rotation.Object_Id=static_cast<std::int32_t>(id);rotation.Ease_In=0.25f;Insert_Rotation_Key(self,&rotation);
 Finish_Camera_XN(track,frames,0.5f);Sound_Target_XN(track,object);track->Flag1bd=1;return true;
}
REIMPL_REPLACE(0x1404a23d0,leaf::Initialize_Model_Camera_XN);
bool Initialize_Target_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);
 auto* object=Lookup_Camera_XN(track,mode,id);if(!object)return false;
 auto* bounds=Object_Bounds_XN(object);const float x=bounds->Extent[0],y=bounds->Extent[1],z=bounds->Extent[2];
 const auto frames=Random_Camera_XN(60,90);const float signx=Random_Camera_XN(0,1)==0?1.0f:-1.0f,signy=Random_Camera_XN(0,1)==0?1.0f:-1.0f;
 auto rotation=Default_Key_XN();rotation.Object_Id=static_cast<std::int32_t>(id);rotation.Ease_In=0.25f;Insert_Rotation_Key(self,&rotation);
 auto* target=static_cast<Camera_Object_XN*>(Find_Attached_Target_BQ(object,nullptr));std::int32_t multiplier=1;
 if(target) {rotation.Object_Id=target->Id;rotation.Frame=frames;Insert_Rotation_Key(self,&rotation);multiplier=2;}
 auto position=rotation;position.Object_Id=static_cast<std::int32_t>(id);position.Mode=0;position.Frame=0;
 position.Offset[0]=x*signx;position.Offset[1]=y*signy;position.Offset[2]=z*2;position.Ease_In=0.25f;position.Ease_Out=0.25f;Insert_Position_Key(self,&position);
 position.Offset[0]=signx*2.0f*x;position.Offset[1]=signy*2.0f*y;position.Offset[2]=z*3.0f;position.Frame=frames;Insert_Position_Key(self,&position);
 Finish_Camera_XN(track,multiplier*frames,0.5f);Sound_Target_XN(track,object);return true;
}
REIMPL_REPLACE(0x14049f880,leaf::Initialize_Target_Camera_XN);
}

namespace leaf {
bool Initialize_Flyby_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);
 auto* object=Lookup_Camera_XN(track,mode,id);if(!object || !object->Model)return false;
 auto* bounds=Object_Bounds_XN(object);const float x=bounds->Extent[0],y=bounds->Extent[1],z=bounds->Extent[2];
 const auto frames=Random_Camera_XN(60,90);const float sign=Random_Camera_XN(0,1)==0?1.0f:-1.0f;
 // Signature from call site 1404a6f03: RCX model, RAX matrix; copy before later calls.
 float matrix[12];std::memcpy(matrix,Slot_XN<const float*(*)(void*)>(object->Model,7)(object->Model),sizeof matrix);
 float height=50.0f;if(!(50.0f>z*5.0f))height=std::fmin(125.0f,z*5.0f);
 auto rotation=Default_Key_XN();rotation.Object_Id=static_cast<std::int32_t>(id);
 auto position=Default_Key_XN();position.Object_Id=-1;
 const auto choice=Random_Camera_XN(0,2);
 auto transform=[&](float* out,float xx,float yy,float zz,bool y_first) {
  out[0]=((matrix[1]*yy+xx*matrix[0])+matrix[2]*zz)+matrix[3];
  out[1]=((y_first?matrix[5]*yy+xx*matrix[4]:xx*matrix[4]+matrix[5]*yy)+matrix[6]*zz)+matrix[7];
  out[2]=((matrix[9]*yy+xx*matrix[8])+matrix[10]*zz)+matrix[11];
 };
 if(choice==2) {
  transform(position.Position,sign*2.0f*x,y*-3.0f,7.0f,true);Insert_Position_Key(self,&position);
  position.Frame=frames*2;position.Ease_Out=0.25f;transform(position.Position,(sign*2.0f)*x,y*-2.0f,7.0f,true);Insert_Position_Key(self,&position);
  rotation.Object_Id=-1;rotation.Ease_In=0.25f;transform(rotation.Position,0,0,30.0f,true);Insert_Rotation_Key(self,&rotation);
  transform(rotation.Position,0,0,20.0f,true);rotation.Ease_In=0.25f;
 } else {
  transform(position.Position,sign*3.0f*x,y*(choice==1?-3.0f:2.0f),height,true);Insert_Position_Key(self,&position);
  position.Frame=frames*2;position.Ease_Out=0.25f;
  transform(position.Position,sign*2.0f*x,choice==1?y*-1.0f:0.0f,z,false);Insert_Position_Key(self,&position);
  for(int i=0;i<3;++i)rotation.Position[i]=position.Position[i];
  rotation.Ease_In=0.25f;
  if(choice==1)rotation.Offset[1]=-y;
  Insert_Rotation_Key(self,&rotation);
  rotation.Offset[0]=0;rotation.Offset[1]=choice==1?0:y*-3.0f;rotation.Offset[2]=0;rotation.Ease_In=0;rotation.Ease_Out=0.25f;
 }
 rotation.Frame=frames*2;rotation.Mode=0;Insert_Rotation_Key(self,&rotation);
 Finish_Camera_XN(track,frames*2,0.5f);Sound_Target_XN(track,object);return true;
}
REIMPL_REPLACE(0x1404a6dd0,leaf::Initialize_Flyby_Camera_XN);
}

#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
namespace leaf {
bool Initialize_Shake_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);
 auto* object=Lookup_Camera_XN(track,mode,id);if(!object)return false;
 Bounds_XN bounds;
 // Signature from call site 1404a01d0: model in RCX, bounds in RDX.
 if(object->Model)Slot_XN<void(*)(void*,void*)>(object->Model,12)(object->Model,&bounds);
 else {auto* source=GameObject_Get_Bounds_PA(object);std::memcpy(bounds.Extent,static_cast<const float*>(source)+3,12);std::memset(bounds.Center,0,12);}
 const float size=foundation::Square_Root((bounds.Extent[1]*bounds.Extent[1]+bounds.Extent[0]*bounds.Extent[0])+bounds.Extent[2]*bounds.Extent[2]);
 const auto side=Random_Camera_XN(0,1);const auto angle=side?Random_Camera_XN(-45,45):Random_Camera_XN(135,225);
 const float radians=static_cast<float>(angle)*((3.1415927410125732f*2.0f)/360.0f);
 std::uint32_t bits;std::memcpy(&bits,&radians,4);
 const float cosine=(bits&0x7f800000)<=0x1d000000?1.0f:foundation::Cosine(radians);
 const float sine=(bits&0x7f800000)<=0x1d000000?radians:foundation::Sine(radians);
 const auto fps=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
 auto rotation=Default_Key_XN();rotation.Object_Id=static_cast<std::int32_t>(id);
 auto position=Default_Key_XN();position.Object_Id=static_cast<std::int32_t>(id);position.Ease_In=0.1f;
 auto* random=(&engine::camera::Random_State());std::int32_t frames;
 if(Random_Camera_XN(0,1)==0) {
  frames=Random_Camera_XN(2*fps,4*fps);const float sign=Random_Camera_XN(0,1)?-1.0f:1.0f;
  position.Offset[1]=(foundation::random_range(random,3.0f,7.0f)*sign)*size;
  position.Offset[0]=(size*6.0f)*cosine;position.Offset[2]=(size*6.0f)*sine;rotation.Ease_In=0.1f;
  Insert_Position_Key(self,&position);position.Offset[1]=(foundation::random_range(random,2.0f,9.0f)*sign)*size;
 } else {
  frames=4*fps;position.Offset[1]=-foundation::random_range(random,6.0f,8.0f)*size;
  position.Offset[0]=(size*3.0f)*cosine;position.Offset[2]=(size*3.0f)*sine;rotation.Ease_In=0.1f;
  Insert_Position_Key(self,&position);position.Offset[1]=foundation::random_range(random,2.0f,4.0f)*size;
 }
 position.Frame=frames;Insert_Position_Key(self,&position);track->Flag1bd=0;track->Blend=0.99f;
 rotation.Mode=2;Insert_Rotation_Key(self,&rotation);Finish_Camera_XN(track,frames,0.5f);Restart_Camera_Shake_PN(self,frames);
 void* effect=Create_Camera_Effect_KF(1);
 struct Effect_XN {std::uint8_t Gap[0x10];std::uint8_t Parameters[0x48];};
 struct Parameter_XN {std::uint8_t Gap[0x20];float Value;};
 static_assert(offsetof(Effect_XN,Parameters)==0x10);static_assert(offsetof(Parameter_XN,Value)==0x20);
 const std::uintptr_t names[]={0x14085c330,0x14085c350,0x14085c360,0x140875bd8,0x14085c380,0x14085c388};
 const float values[]={0.001f,size*10.0f,size,size*10.0f,0,0};
 for(int i=0;i<6;++i) {
  void* list=static_cast<Effect_XN*>(effect)->Parameters;
  auto index=Find_Parameter_ACH(list,engine::camera::Camera_Parameter_Literal(names[i]));
  auto* parameter=static_cast<Parameter_XN*>(engine::camera::Parameter_At(list,index));parameter->Value=values[i];
 }
 if(effect)Create_Camera_Effect_Tracker(track->Shake,effect,track->Frame,static_cast<std::uint32_t>(frames));
 Sound_Target_XN(track,object);return true;
}
REIMPL_REPLACE(0x1404a0140,leaf::Initialize_Shake_Camera_XN);
}

#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
namespace {
struct Selection_Node_XN {void* Previous;Selection_Node_XN* Next;void* Gap10;std::uint8_t* Object_Member;};
struct Selection_List_XN {std::uint8_t Gap0[0x10];Selection_Node_XN* First;std::uint8_t Gap18[0x18];std::int32_t Count;std::uint32_t Gap34;std::int32_t Index;std::uint32_t Gap3c;Selection_Node_XN* Current;};
static_assert(offsetof(Selection_Node_XN,Next)==8);static_assert(offsetof(Selection_Node_XN,Object_Member)==0x18);
static_assert(offsetof(Selection_List_XN,First)==0x10);static_assert(offsetof(Selection_List_XN,Count)==0x30);
static_assert(offsetof(Selection_List_XN,Index)==0x38);static_assert(offsetof(Selection_List_XN,Current)==0x40);
}
namespace leaf {
bool Initialize_Selected_Camera_XN(void* self,void* mode,std::int32_t view) {
 auto* selected=*engine::camera::Motion_Field<Camera_Object_XN*,0x388>();
 if(!selected) {
  auto index=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  auto* active=*engine::modes::Manager_Field<Mode_XN*,0x38>();
  auto* list=reimpl::original<Selection_List_XN*(*)(void*,std::int32_t)>(0x1402ad080)(active->Registry,index);
  if(!list || list->Count<=0)return false;
  if(list->Index==-1) {list->Index=0;list->Current=list->Current->Next;}
  else if(list->Index!=0) {list->Current=list->First;list->Index=0;}
  auto* member=list->Current->Object_Member;selected=member?reinterpret_cast<Camera_Object_XN*>(member-0x18):nullptr;
  if(!selected)return false;
 }
 const auto id=selected->Id;if(id==-1)return false;
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);track->Selection=1;
 auto* object=Lookup_Camera_XN(track,mode,static_cast<std::uint32_t>(id));
 if(object && object->Owner!=Current_Pointer_Field_4C(::players::Primary_Field<void>()))return false;
 if(!track->Sound_Object || track->Sound_Object!=object) {
  if(track->Sound_Object)Update_Cinematic_Movement_Sounds(track->Sound_Object,0);
  track->Sound_Object=object;Update_Cinematic_Movement_Sounds(object,1);
 }
 if(!object)return false;
 object=static_cast<Camera_Object_XN*>(track->Sound_Object);Bounds_XN bounds;
 // Signature from call site 1404a692b: RCX model, RDX bounds output.
 if(object->Model)Slot_XN<void(*)(void*,void*)>(object->Model,12)(object->Model,&bounds);
 else std::memcpy(&bounds,GameObject_Get_Bounds_PA(object),sizeof bounds);
 const float x=bounds.Extent[0],y=bounds.Extent[1],z=bounds.Extent[2];
 track->Object_Size=(((y+x)+z)/3.0f)*3.0f;
 float distance=foundation::Square_Root((y*y+x*x)+z*z)*3.0f;
 const float maximum=foundation::Square_Root((y*y+x*x)+z*z)*10.0f;
 auto rotation=Default_Key_XN();rotation.Object_Id=id;
 switch(view) {case 0:track->Yaw=0;break;case 1:track->Yaw=315;break;case 2:track->Yaw=270;break;case 3:track->Yaw=225;break;case 4:track->Yaw=180;break;case 5:track->Yaw=135;break;case 6:track->Yaw=90;break;case 7:track->Yaw=45;break;default:break;}
 const float desired=track->Zoom*track->Object_Size;
 // Signature from call site 1404a6ae0: only RCX defined, EAX mode kind.
 const auto kind=Slot_XN<std::int32_t(*)(void*)>(mode,0xe0/8)(mode);
 if(!(distance>desired))distance=(maximum<desired)?maximum:desired;
 track->Pitch=kind==2?30.0f:45.0f;
 float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
 const float radians=(2.0f*3.1415927410125732f)/360.0f;
 Rotate_Transform_X_BW(matrix,radians*90.0f);Rotate_Matrix_Y_BT(matrix,radians*track->Yaw);Rotate_Transform_X_BW(matrix,radians*track->Pitch);
 auto position=Default_Key_XN();position.Mode=1;position.Object_Id=id;
 position.Offset[0]=matrix[3]+((matrix[1]*0.0f+matrix[0]*0.0f)+matrix[2]*-distance);
 position.Offset[1]=matrix[7]+((matrix[5]*0.0f+matrix[4]*0.0f)+matrix[6]*-distance);
 position.Offset[2]=matrix[11]+((matrix[9]*0.0f+matrix[8]*0.0f)+matrix[10]*-distance);
 Insert_Position_Key(self,&position);rotation.Mode=1;Insert_Rotation_Key(self,&rotation);
 Set_Registry_Value_And_Scaled(track->Time,1073741824.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
 track->Frame=0;Start_Modal_Transition_XL(engine::ui::Modal_State(),0.5f);Set_Tactical_Modal_Pause_XL(self,0);
 Restart_Camera_Shake_PN(self,0x3fffffff);track->Blend=0.9f;return true;
}
REIMPL_REPLACE(0x1404a6790,leaf::Initialize_Selected_Camera_XN);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
namespace {
struct Pointer_Vector_XN {void* VTable;Camera_Object_XN** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Pointer_Vector_XN,Data)==8);static_assert(offsetof(Pointer_Vector_XN,Count)==0x10);static_assert(offsetof(Pointer_Vector_XN,Capacity)==0x14);
struct Chase_Mode_XN {std::uint8_t Gap[0x38];struct Chase_Scene_XN* Scene;};
struct Chase_Player_XN {std::uint8_t Gap[0x30];Pointer_Vector_XN Objects,Targets;std::uint8_t Gap60[0x18];};
struct Chase_Scene_XN {std::uint8_t Active;std::uint8_t Gap[0x1f];Chase_Player_XN* Players;};
struct Chase_Object_XN {std::uint8_t Gap[0xa8];struct Chase_State_XN* State;};
struct Chase_State_XN {std::uint8_t Gap[0x14];float Velocity[3];};
static_assert(offsetof(Chase_Mode_XN,Scene)==0x38);static_assert(offsetof(Chase_Scene_XN,Players)==0x20);
static_assert(sizeof(Chase_Player_XN)==0x78);static_assert(offsetof(Chase_Player_XN,Objects)==0x30);static_assert(offsetof(Chase_Player_XN,Targets)==0x48);
static_assert(offsetof(Chase_Object_XN,State)==0xa8);static_assert(offsetof(Chase_State_XN,Velocity)==0x14);
void Free_Pointer_Vector_XN(Pointer_Vector_XN& vector) {
 if(vector.Capacity&0x80000000) {
  void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
  (*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Data);
 } else reimpl::original<void(*)(void*,std::size_t)>(0x140769c94)(vector.Data,0);
}
}
namespace leaf {
bool Initialize_Chase_Camera_XN(void* self,void* mode) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);if(!mode)return false;
 // Signature from call site 14049f39b: RCX mode, EAX kind.
 if(Slot_XN<std::int32_t(*)(void*)>(mode,0xe0/8)(mode)!=1)return false;
 auto* scene=static_cast<Chase_Mode_XN*>(mode)->Scene;
 if(!scene || !scene->Active || !reimpl::original<bool(*)(void*)>(0x140494480)(scene))return false;
 Pointer_Vector_XN objects;auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 Copy_Pointer_Vector_BS(&objects,&scene->Players[player].Objects);auto* object=*objects.Data;
 if(!object) {Free_Pointer_Vector_XN(objects);return false;}
 Pointer_Vector_XN targets;player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 Copy_Pointer_Vector_BS(&targets,&scene->Players[player].Targets);auto* target=*targets.Data;
 bool result=false;
 if(!(object->Flags&2)) {
  // Signature from call site 14049f468: RCX object, EDX behavior kind 9, RAX pointer.
  void* behavior=Slot_XN<void*(*)(void*,std::uint32_t)>(object,2)(object,9);
  if(behavior) {
   // Signature from call site 14049f492: RCX behavior; RDX is vtable scratch, XMM0 range.
   const float range=Slot_XN<float(*)(void*)>(behavior,0x140/8)(behavior);
   const auto* velocity=reinterpret_cast<Chase_Object_XN*>(object)->State->Velocity;
   const float speed=foundation::Square_Root((velocity[1]*velocity[1]+velocity[0]*velocity[0])+velocity[2]*velocity[2]);
   float delta[3]={target->Position[0]-object->Position[0],target->Position[1]-object->Position[1],target->Position[2]-object->Position[2]};
   const float length=normalize_constraint_vector(delta);track->Mode=mode;
   const auto seconds=static_cast<std::int32_t>(length/speed),travel=static_cast<std::int32_t>((length-range)/speed);
   const auto choice=Random_Camera_XN(0,1);
   if(choice==0 || choice==1) {
    auto position=Default_Key_XN();position.Offset[0]=15;position.Offset[1]=60;position.Offset[2]=30;position.Mode=1;position.Object_Id=object->Id;
    Insert_Position_Key(self,&position);position.Frame=travel-30;Insert_Position_Key(self,&position);
    auto rotation=Default_Key_XN();std::memcpy(rotation.Position,target->Position,12);rotation.Frame=travel-30;rotation.Mode=1;rotation.Object_Id=-1;
    Insert_Rotation_Key(self,&rotation);position=rotation;position.Offset[0]=300;position.Offset[1]=300;position.Offset[2]=250;
    position.Frame=travel;position.Mode=3;position.Object_Id=target->Id;position.Duration=600;position.Flag0=1;Insert_Position_Key(self,&position);
   }
   Set_Registry_Value_And_Scaled(track->Time,600.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())+static_cast<float>(seconds));
   track->Frame=0;Start_Modal_Transition_XL(engine::ui::Modal_State(),0.5f);Set_Tactical_Modal_Pause_XL(self,0);
   track->Blend=0;track->Flag1bd=0;track->Flag32c=1;result=true;
  }
 }
 Free_Pointer_Vector_XN(targets);Free_Pointer_Vector_XN(objects);return result;
}
REIMPL_REPLACE(0x14049f370,leaf::Initialize_Chase_Camera_XN);
}

#include "game/io/file_class.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/application/development_session.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include <new>
namespace {
struct Cinematic_Type_XN {std::uint8_t Gap[0x21b8];game_stl::Vector<game_stl::String> Files;};
static_assert(offsetof(Cinematic_Type_XN,Files)==0x21b8);
}
namespace leaf {
bool Initialize_File_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);track->Selection=0;
 auto* object=Lookup_Camera_XN(track,mode,id);if(!object || !object->Type)return false;
 auto& files=static_cast<Cinematic_Type_XN*>(object->Type)->Files;
 if(files.First==files.Last)return false;
 const auto index=Random_Camera_XN(0,static_cast<std::int32_t>(files.size())-1);
 const auto& name=files.First[index];
 std::string path=".\\Data\\Art\\Cinematics\\";
 path.append(name.c_str(),name.Size);
 FileClass file(path);
 if(!file.Open(FILE_ACCESS_READ,false))return false;
 Reset_Camera_Track_PU(self);
 {
  ChunkReaderClass reader(&file);
  if(!Load_Shape_Collection_SR(self,&reader))return false;
 }
 file.Close();
 const auto position_count=track->Position_Keys.Count;float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
 // Signature from call site 1404a3dd8: RCX model, RAX transform pointer; slot 7.
 if(object->Model)std::memcpy(matrix,Slot_XN<const float*(*)(void*)>(object->Model,7)(object->Model),sizeof matrix);
 std::int32_t last_frame=0;
 auto transform=[&](Key_Vector_XN& keys,std::int32_t size) {
  for(std::int32_t i=0;i<size;++i) {
   keys.Data[i].Object_Id=static_cast<std::int32_t>(id);keys.Data[i].Flag1=1;
   auto& key=keys.Data[i];const float x=key.Offset[0],y=key.Offset[1],z=key.Offset[2];
   key.Offset[0]=(x*matrix[0]+y*matrix[1])+z*matrix[2];
   key.Offset[1]=(y*matrix[5]+x*matrix[4])+z*matrix[6];
   key.Offset[2]=(y*matrix[9]+x*matrix[8])+z*matrix[10];
   if(last_frame<keys.Data[i].Frame)last_frame=keys.Data[i].Frame;
  }
 };
 transform(track->Position_Keys,position_count);transform(track->Rotation_Keys,track->Rotation_Keys.Count);
 std::memset(track->Rotation,0,12);
 if(track->Rotation_Keys.Count>0 && track->Rotation_Keys.Data)Resolve_Object_Location_SK(self,track->Rotation_Keys.Data,track->Rotation,false);
 std::memcpy(track->Old_Rotation,track->Rotation,12);std::memset(track->Position,0,12);
 if(track->Position_Keys.Count>0 && track->Position_Keys.Data)Resolve_Object_Location_SK(self,track->Position_Keys.Data,track->Position,true);
 std::memcpy(track->Old_Position,track->Position,12);float rotation[3];std::memcpy(rotation,track->Rotation,12);
 Reset_Rotation_Segments_KS(self,rotation);Rebuild_Camera_Shake_Sequence_OR(self);
 Set_Registry_Value_And_Scaled(track->Time,static_cast<float>(last_frame)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
 track->Frame=0;if(!*engine::ui::Modal_Field<std::uint8_t,0x20>())Start_Modal_Transition_XL(engine::ui::Modal_State(),0.5f);
 Set_Tactical_Modal_Pause_XL(self,0);Sound_Target_XN(track,object);track->Blend=0;track->Flag1bd=0;
 if(engine::development::Background() && engine::development::Environment("EAW_FORK_MENU_CAMERA_SOAK")=="1")
  std::fprintf(stderr,"Cinematic track loaded: object=%u positions=%d rotations=%d last=%d file=%s\n",
               id,position_count,track->Rotation_Keys.Count,last_frame,path.c_str());
 return true;
}
REIMPL_REPLACE(0x1404a3b40,leaf::Initialize_File_Camera_XN);
}

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
namespace {
float Camera_Sine_XN(float angle) {std::uint32_t bits;std::memcpy(&bits,&angle,4);return (bits&0x7f800000)<=0x1d000000?angle:foundation::Sine(angle);}
float Camera_Cosine_XN(float angle) {std::uint32_t bits;std::memcpy(&bits,&angle,4);return (bits&0x7f800000)<=0x1d000000?1.0f:foundation::Cosine(angle);}
struct Heading_Record_XN {std::uint8_t Gap[0x84];float Heading[3];};
static_assert(offsetof(Heading_Record_XN,Heading)==0x84);
}
namespace leaf {
bool Initialize_Approach_Camera_XN(void* self,void* mode,std::uint32_t id) {
 auto* track=static_cast<Camera_Track_XN*>(self);Reset_Camera_Track_PU(self);auto* object=Lookup_Camera_XN(track,mode,id);if(!object)return false;
 const auto* bounds=Object_Bounds_XN(object);const float x=bounds->Extent[0],z=bounds->Extent[2],y=bounds->Extent[1];
 const float size=x>z?x:z;const auto frames=Random_Camera_XN(90,120);
 const float start_y=static_cast<float>(Random_Camera_XN(5,10))*y;
 const float end_y=static_cast<float>(-Random_Camera_XN(5,10))*y;
 const float radians=(3.1415927410125732f*2.0f)/360.0f;float cosine[3],sine[3];
 for(int i=0;i<3;++i) {const float angle=(static_cast<float>(Random_Camera_XN(0,360))*radians)*radians;cosine[i]=Camera_Cosine_XN(angle);sine[i]=Camera_Sine_XN(angle);}
 auto rotation=Default_Key_XN();rotation.Object_Id=static_cast<std::int32_t>(id);
 const auto random_z=Random_Camera_XN(1,7);const float first_z=(static_cast<float>(random_z)*size)*cosine[0];
 const auto random_x=Random_Camera_XN(1,7);
 auto position=Default_Key_XN();position.Object_Id=static_cast<std::int32_t>(id);position.Ease_In=0.25f;
 position.Offset[0]=(static_cast<float>(random_x)*size)*sine[0];position.Offset[1]=start_y;position.Offset[2]=first_z;
 Insert_Position_Key(self,&position);rotation.Ease_In=0.25f;Insert_Rotation_Key(self,&rotation);
 auto* target=static_cast<Camera_Object_XN*>(Find_Attached_Target_BQ(object,nullptr));std::int32_t target_id=-1,multiplier=1;
 if(target) {
  if(target->Team_Marker==0xff) {if(target->Model)target_id=target->Id;}
  else {
   Pointer_Vector_XN children{};reimpl::use_original_vtable(&children,0x140800488);
   Append_Contained_Objects_CF(target,&children,1);const auto count=children.Count;
   for(std::int32_t i=0;i<count;++i) {auto index=Random_Camera_XN(0,count-1);auto* child=children.Data[index];if(target->Model) {target_id=child->Id;break;}}
   reimpl::use_original_vtable(&children,0x140800488);if(children.Data)Free_Pointer_Vector_XN(children);
  }
 }
 bool approach=false;
 if(target_id!=-1) {
  float dy=target->Position[1]-object->Position[1],dx=target->Position[0]-object->Position[0];
  const float angle=radians*object->Heading;float sn=Camera_Sine_XN(angle),cs=Camera_Cosine_XN(angle);
  float length=foundation::Square_Root(dy*dy+dx*dx);
  if(length>0) {const float inverse=1.0f/length;dx*=inverse;dy=inverse*dy;}
  length=foundation::Square_Root(cs*cs+sn*sn);
  if(length>0) {const float inverse=1.0f/length;sn=inverse*sn;cs=inverse*cs;}
  const float dot=sn*dy+cs*dx;
  const bool heading_close=Heading_Difference_Within(reinterpret_cast<Heading_Record_XN*>(object)->Heading,reinterpret_cast<Heading_Record_XN*>(target)->Heading,80.0f);
  if(!heading_close) {const float threshold=Camera_Cosine_XN(((3.1415927410125732f*2.0f)/360.0f)*30.0f);approach=!(threshold>dot);}
 }
 if(approach) {
  const auto* target_bounds=Object_Bounds_XN(target);const float target_y=target_bounds->Extent[1],target_z=target_bounds->Extent[2];
  position=rotation;position.Offset[0]=sine[1]*x;position.Offset[1]=(end_y+start_y)*0.5f;position.Offset[2]=cosine[1]*z;
  position.Frame=frames;position.Mode=0;position.Ease_In=0;position.Ease_Out=0;Insert_Position_Key(self,&position);
  position=rotation;position.Offset[0]=0;position.Offset[1]=target_y*-1.5f;position.Offset[2]=target_z*2.0f;
  position.Frame=frames*2;position.Mode=0;position.Object_Id=target_id;position.Ease_In=0;position.Ease_Out=0.5f;Insert_Position_Key(self,&position);
  rotation.Object_Id=target_id;rotation.Frame=frames*2;rotation.Mode=0;rotation.Ease_In=0;rotation.Ease_Out=0.25f;Insert_Rotation_Key(self,&rotation);multiplier=2;
 } else {
  position=rotation;position.Offset[0]=sine[0]*size;position.Offset[1]=0;position.Offset[2]=cosine[0]*size;
  position.Frame=frames;position.Mode=0;position.Ease_In=0;position.Ease_Out=0.25f;Insert_Position_Key(self,&position);
  rotation.Offset[0]=0;rotation.Offset[1]=end_y*5.0f;rotation.Offset[2]=0;rotation.Frame=frames;rotation.Mode=0;rotation.Ease_In=0;rotation.Ease_Out=0.25f;Insert_Rotation_Key(self,&rotation);
  return false;
 }
 Finish_Camera_XN(track,frames*multiplier,0.5f);Restart_Camera_Shake_PN(self,frames*multiplier);Sound_Target_XN(track,object);
 track->Blend=0.9f;track->Flag1bd=1;return true;
}
REIMPL_REPLACE(0x1404a26f0,leaf::Initialize_Approach_Camera_XN);
}

#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
struct Network_Message_XN {std::uint32_t Event,Gap;game_stl::String Name;};
static_assert(offsetof(Network_Message_XN,Name)==8);
void Network_Key_XN(game_stl::String& key,const char* text) {
 game_stl::Construct_Empty(&key);leaf::Assign_String_TA(&key,text,std::strlen(text));
}
std::int32_t Network_Dialog_XN() {return *reimpl::at<std::int32_t>(0x140a11b38);}
std::uint8_t Network_Checked_XN(const char* text) {
 game_stl::String key;Network_Key_XN(key,text);
 auto checked=engine::ui::Named_Checkbox_State(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN(),&key);
 game_stl::Tidy(&key);return checked;
}
void Network_Check_XN(const char* text,std::uint8_t checked) {
 game_stl::String key;Network_Key_XN(key,text);leaf::Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN(),reinterpret_cast<const std::string*>(&key),checked);game_stl::Tidy(&key);
}
void Network_Read_XN(game_stl::WString& value) {
 game_stl::String key;Network_Key_XN(key,"IDC_NETWORK_PORT_NUMBER");leaf::Get_Gadget_Wide_Name_TY(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN(),reinterpret_cast<const std::string*>(&key),&value);game_stl::Tidy(&key);
}
void Network_Write_XN(const game_stl::WString& value) {
 game_stl::String key;Network_Key_XN(key,"IDC_NETWORK_PORT_NUMBER");leaf::Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN(),&key,&value);game_stl::Tidy(&key);
}
std::int32_t Network_Selected_XN(const char* text) {
 game_stl::String key;Network_Key_XN(key,text);auto value=engine::ui::Named_Control_Selection_Index_Signed(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN(),&key);game_stl::Tidy(&key);return value;
}
std::uint32_t Network_Combo_XN(const char* text,game_stl::WString& value,float* color) {
 game_stl::String key;Network_Key_XN(key,text);const auto result=leaf::Get_Dialog_Current_Text_US(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN(),reinterpret_cast<const std::string*>(&key),&value,color,color);game_stl::Tidy(&key);return static_cast<std::uint32_t>(result);
}
void Save_Network_XN() {network_profile::Global().Save();}
void Return_Network_XN() {
 leaf::Disable_Nat_Utility_UR();auto* backup=&network_profile::Dialog();
 if(!backup->In_Game) {if(backup->Multiplayer)leaf::Show_Multiplayer_Dialog_VE();else leaf::Initialize_Options_Dialog_VB();}
}
void Restore_Network_XN() {
 network_profile::Restore_Options();
 Return_Network_XN();
}
game_stl::WString Empty_Wide_XN() {game_stl::WString value{};value.Capacity=7;return value;}
}
namespace leaf {
void Network_Options_Message_XN(void* message) {
 if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),Network_Dialog_XN()))return;
 auto* event=static_cast<Network_Message_XN*>(message);auto* options=&network_profile::Global();auto* backup=&network_profile::Dialog();
 auto matches=[&](const char* text) {const auto length=std::strlen(text);return event->Name.Size==length && std::memcmp(event->Name.c_str(),text,length)==0;};
 std::int32_t faction=options->QuickmatchFaction;
 // Jump table 1400d0e94 decoded: 0,1,3,6,7,12,16 have bodies; all other 0..16 re-store faction.
 switch(event->Event) {
 case 0:Restore_Network_XN();faction=options->QuickmatchFaction;break;
 case 1:
  if(matches("IDC_BACK"))Restore_Network_XN();
  if(matches("IDC_SET_DEFAULT")) {Reset_Network_Port_UW();options->ConnectionSpeed=0;options->AllowUPnP=1;options->AllowWindowsFirewall=1;options->AllowNAT=1;options->QuickMatchDefault=1;Save_Network_XN();Populate_Network_Options_UZ();}
  if(matches("IDC_OK")) {
   options->AllowNAT=Network_Checked_XN("IDC_ALLOW_NAT_NEGOTIATION");auto port=Empty_Wide_XN();
   if(Network_Checked_XN("IDC_CHECK_USE_DEFAULT_PORT"))Reset_Network_Port_UW();
   else {Network_Read_XN(port);std::uint32_t number=0;if(port.Size)number=static_cast<std::uint32_t>(reimpl::original<std::int32_t(*)(const wchar_t*)>(0x140775f58)(port.c_str()));if(number<=0xffff)options->InternetPort=static_cast<std::uint16_t>(number);}
   auto text=Empty_Wide_XN();float color[4];engine::graphics::Color_White<void*(*)(void*)>(color);
   options->ConnectionSpeed=static_cast<std::int32_t>(Network_Combo_XN("IDC_INTERNET_CONNECTION_SPEED_COMBO",text,color));
   auto locale=Network_Combo_XN("IDC_INTERNET_PREFERRED_LOCALE",text,color);if(locale<9)options->LobbyLocale=static_cast<std::int32_t>(locale);
   Save_Network_XN();if(backup->Firewall && !options->AllowWindowsFirewall) {Initialize_Firewall_TY(&net::Primary_Nat_Utility());Close_Firewall_Ports_TS(&net::Primary_Nat_Utility(),1);}
   Return_Network_XN();game_stl::Tidy(&text);game_stl::Tidy(&port);
  }
  if(matches("IDC_REFRESH_INFO_BUTTON") && !net::Primary_Nat_Utility().Snapshot().Busy) {Ensure_Object_50_And_Test(&net::Primary_Nat_Utility());Queue_NAT_Reset(&net::Primary_Nat_Utility());}
  if(matches("IDC_UPNP_DETAILS_BUTTON"))Show_UPnP_Details_XK();faction=options->QuickmatchFaction;break;
 case 3:
  if(matches("IDC_CHECK_USE_DEFAULT_PORT")) {if(Network_Checked_XN("IDC_CHECK_USE_DEFAULT_PORT"))Reset_Network_Port_UW();else Network_Check_XN("IDC_CHECK_USE_DEFAULT_PORT",1);Save_Network_XN();}
  if(matches("IDC_ALLOW_NAT_NEGOTIATION")) {if(Network_Checked_XN("IDC_ALLOW_NAT_NEGOTIATION"))Reset_Network_Port_UW();Save_Network_XN();}
  if(matches("IDC_ALLOW_UPNP")) {options->AllowUPnP=Network_Checked_XN("IDC_ALLOW_UPNP");Save_Network_XN();}
  if(matches("IDC_ALLOW_WINDOWS_FIREWALL_BYPASS")) {options->AllowWindowsFirewall=Network_Checked_XN("IDC_ALLOW_WINDOWS_FIREWALL_BYPASS");Save_Network_XN();}
  faction=options->QuickmatchFaction;break;
 case 6:
  if(matches("IDC_NETWORK_PORT_NUMBER")) {
   auto port=Empty_Wide_XN();Network_Read_XN(port);std::uint8_t invalid=1;std::uint32_t number;
   if(!port.Size) {
    auto* translated=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_DEFAULT_VALUE"));
    if(&port!=translated)reimpl::original<void*(*)(void*,const wchar_t*,std::size_t)>(0x1400228a0)(&port,translated->c_str(),translated->Size);
    Network_Write_XN(port);Network_Check_XN("IDC_CHECK_USE_DEFAULT_PORT",1);number=net::Packet_Port();invalid=0;options->InternetPort=static_cast<std::uint16_t>(number);
   } else {number=static_cast<std::uint32_t>(reimpl::original<std::int32_t(*)(const wchar_t*)>(0x140775f58)(port.c_str()));if(number<0x10000) {invalid=0;options->InternetPort=static_cast<std::uint16_t>(number);}}
   options->DefaultInternetPort=invalid;Save_Network_XN();game_stl::Tidy(&port);faction=options->QuickmatchFaction;
  } break;
 case 7:
  if(matches("IDC_NETWORK_QUICKMATCH_DEFAULT")) {options->QuickMatchDefault=Network_Selected_XN("IDC_NETWORK_QUICKMATCH_DEFAULT");Save_Network_XN();}
  faction=options->QuickmatchFaction;if(matches("IDC_INTERNET_PREFERRED_QUICKMATCH_FACTION"))faction=Network_Selected_XN("IDC_INTERNET_PREFERRED_QUICKMATCH_FACTION");break;
 case 12: {
  const auto now=engine::timing::Clock_Ticks();faction=options->QuickmatchFaction;
  if((now-engine::timing::Clock_Origin())-backup->Last_Update>1000) {Update_Network_Diagnostics_VA();const auto updated=engine::timing::Clock_Ticks();backup->Last_Update=updated-engine::timing::Clock_Origin();faction=options->QuickmatchFaction;}break;
 }
 case 16:
  if(matches("IDC_NETWORK_PORT_NUMBER")) {
   if(options->InternetPort==net::Packet_Port()) {
    auto text=Empty_Wide_XN();Network_Read_XN(text);game_stl::WString translated;
    Copy_Construct_WString(&translated,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_DEFAULT_VALUE"));
    if(text.Size==translated.Size && (!text.Size || std::memcmp(text.c_str(),translated.c_str(),text.Size*2)==0)) {
     auto empty=Empty_Wide_XN();reimpl::original<void*(*)(void*,const wchar_t*,std::size_t)>(0x1400228a0)(&empty,reimpl::at<wchar_t>(0x1407ff7e8),0);
     Network_Write_XN(empty);game_stl::Tidy(&empty);Network_Check_XN("IDC_CHECK_USE_DEFAULT_PORT",0);
    }
    Tidy_WString_Member_Entry(&translated);game_stl::Tidy(&text);
   }
   Save_Network_XN();faction=options->QuickmatchFaction;
  }break;
 case 2:case 4:case 5:case 8:case 9:case 10:case 11:case 13:case 14:case 15:break;
 default:return;
 }
 options->QuickmatchFaction=faction;
}
REIMPL_REPLACE(0x1400cfb70,leaf::Network_Options_Message_XN);
}
