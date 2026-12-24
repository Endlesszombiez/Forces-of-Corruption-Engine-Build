#include "game/gameobject/registry_resources.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/definition_scale.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/players/control_source_query.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/modes/manager.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/benchmark_timing.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/render/device_state.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <string>

namespace {
template<class F> F Slot_AAL(void* object,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
// Original names unknown. Layouts follow the fields read by the assigned routines.
struct Mode_AAL { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Mode_AAL,Registry)==0x18);
void* Registry_AAL(){return (*engine::modes::Manager_Field<Mode_AAL*,0x38>())->Registry;}
void* Lookup_AAL(std::uint32_t id){return collision::Find_Object_By_Id(Registry_AAL(),id);}
struct Effects_AAL { std::uint8_t Pad[0xe0]; float Radius; float Accumulated; std::uint8_t Active; };
static_assert(offsetof(Effects_AAL,Radius)==0xe0);
static_assert(offsetof(Effects_AAL,Accumulated)==0xe4);
static_assert(offsetof(Effects_AAL,Active)==0xe8);
struct Effects_Object_AAL { std::uint8_t Pad[0x100]; Effects_AAL* Effects; };
static_assert(offsetof(Effects_Object_AAL,Effects)==0x100);
struct Radius_Behavior_AAL { std::uint8_t Pad[0x1ac]; float Limit; };
static_assert(offsetof(Radius_Behavior_AAL,Limit)==0x1ac);
struct Modifier_Reference_AAL { std::uint8_t Pad[8]; void* Object; };
static_assert(offsetof(Modifier_Reference_AAL,Object)==8);
struct Modifier_Behavior_AAL { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x138]; Modifier_Reference_AAL* Reference; };
static_assert(offsetof(Modifier_Behavior_AAL,Name)==0x18);
static_assert(offsetof(Modifier_Behavior_AAL,Reference)==0x170);
struct Id_AAL { std::uint8_t Pad[0x10]; std::uint32_t Id; };
static_assert(offsetof(Id_AAL,Id)==0x10);
struct Named_List_AAL { Id_AAL** First; std::uint64_t Size; };
static_assert(offsetof(Named_List_AAL,First)==0);
static_assert(offsetof(Named_List_AAL,Size)==8);
struct Charged_State_AAL { std::uint8_t Pad[0x394]; std::int32_t Frames; std::uint32_t Effect; };
static_assert(offsetof(Charged_State_AAL,Frames)==0x394);
static_assert(offsetof(Charged_State_AAL,Effect)==0x398);
struct Charged_Object_AAL { std::uint8_t Pad[0x100]; Charged_State_AAL* State; };
static_assert(offsetof(Charged_Object_AAL,State)==0x100);
struct Charged_Behavior_AAL { std::uint8_t Pad[0x188]; void* Type; };
static_assert(offsetof(Charged_Behavior_AAL,Type)==0x188);
struct Object_Id_AAL { std::uint8_t Pad[0x50]; std::uint32_t Id; };
static_assert(offsetof(Object_Id_AAL,Id)==0x50);
struct Campaign_Mode_AAL { std::uint8_t Pad[0x44]; std::int32_t Kind; };
static_assert(offsetof(Campaign_Mode_AAL,Kind)==0x44);
struct Campaign_UI_AAL { std::uint8_t Pad[0xfa8]; void* Model; std::uint8_t PadFB0[0x11a0]; void* Selection; std::uint8_t Pad2158[0x8dc]; std::uint8_t Modal; };
static_assert(offsetof(Campaign_UI_AAL,Model)==0xfa8);
static_assert(offsetof(Campaign_UI_AAL,Selection)==0x2150);
static_assert(offsetof(Campaign_UI_AAL,Modal)==0x2a34);
}
namespace leaf {
void Update_Object_Target_Effects_Thunk_AAL(void* self){Update_Object_Target_Effects_AAB(self);}
REIMPL_REPLACE(0x140298310,leaf::Update_Object_Target_Effects_Thunk_AAL);
void Advance_Area_Damage_Radius_AAL(void* self,void* object){
 if(!object)return; auto* effect=static_cast<Effects_Object_AAL*>(object)->Effects;
 if(!effect||effect->Active!=1)return;
 auto* behavior=static_cast<Radius_Behavior_AAL*>(self);
 const float sum=effect->Radius+effect->Accumulated;
 // MINSS selects the second operand on unordered comparisons.
 const float radius=behavior->Limit<sum?behavior->Limit:sum;
 if(Apply_Area_Damage_ZZ(self,object,radius)==1 && !(radius>=behavior->Limit)){effect->Accumulated=radius;return;}
 statics::Reset_And_Copy<0xe0,0xe8,0xf0,0xf8>(reinterpret_cast<std::uint8_t*>(effect));
}
REIMPL_REPLACE(0x1406fef80,leaf::Advance_Area_Damage_Radius_AAL);
std::uint32_t Load_Modifier_State_AAL(void* self,void* source){
 auto* reader=static_cast<ChunkReaderClass*>(source);std::uint8_t success=1;
 while(reader->Open_Chunk()){
  const auto id=reader->Cur_Chunk_Id();
  if(id==0){while(reader->Open_Micro_Chunk()){
   if(reader->Cur_Micro_Chunk_Id()==1){std::uint64_t saved=0;success &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));}
   reader->Close_Micro_Chunk();
  }}else if(id==2)success &= static_cast<std::uint8_t>(Load_Saved_Script_State_AAC(self,source));
  reader->Close_Chunk();
 }return success;
}
REIMPL_REPLACE(0x140690690,leaf::Load_Modifier_State_AAL);
bool Apply_Modifier_To_Target_AAL(void* self,void* object,void* target,std::uintptr_t pass_r9){
 // Signature from call site 0x14070633b: RCX/RDX/R8 are incoming parameters;
 // R9 is untouched. AL is tested. Slot 5 of the modifier behavior.
 if(!Slot_AAL<bool(*)(void*,void*,void*,std::uintptr_t)>(self,5)(self,object,target,pass_r9))return false;
 auto* owner=static_cast<Effects_Object_AAL*>(object);
 if(!owner->Effects)return false;
 // Signature from call site 0x14070635f: RCX object, EDX interface 9; RAX used.
 if(!Slot_AAL<void*(*)(void*,std::uint32_t)>(object,2)(object,9))return false;
 auto* behavior=static_cast<Modifier_Behavior_AAL*>(self);
 if(owner->Effects){
  auto* list=static_cast<Named_List_AAL*>(Find_Crc_Keyed_Entry(owner->Effects,*reinterpret_cast<const std::string*>(&behavior->Name)));
  if(list->Size){void* old=Lookup_AAL((*list->First)->Id);if(old){if(old==target)return true;Cancel_Ability_Effect_AAE(self,object,old);}}
 }
 Apply_Combat_Modifier_ZS(self,object,target,behavior->Reference->Object);return true;
}
REIMPL_REPLACE(0x140706320,leaf::Apply_Modifier_To_Target_AAL);
void Update_Charged_Effect_AAL(void* self,void* object){
 if(!object)return;auto* state=static_cast<Charged_Object_AAL*>(object)->State;if(!state)return;
 auto remove=[&]{if(state->Effect!=0x3fffff && state->Effect){if(void* effect=Lookup_AAL(state->Effect))Destroy_Object_ZI(effect,1);}};
 auto hide=[&](const char* name,std::uint8_t flag){reimpl::original<void(*)(void*,const char*,std::uint8_t)>(0x1403a8280)(object,name,flag);};
 if(state->Frames>0){
  state->Frames=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Frames)-1);if(state->Frames)return;
  remove();hide(engine::graphics::model_names::Buildup,1);hide(engine::graphics::model_names::Charged,0);
  auto* effect=static_cast<Object_Id_AAL*>(Create_Attached_Object_AAD(object,static_cast<Charged_Behavior_AAL*>(self)->Type));
  state->Effect=effect?effect->Id:0;
  state->Frames=static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140397c10)(object,10)));
 }else if(state->Frames==0 && state->Effect!=0x3fffff){remove();state->Effect=0x3fffff;hide(engine::graphics::model_names::Buildup,1);hide(engine::graphics::model_names::Charged,1);}
}
REIMPL_REPLACE(0x14071c190,leaf::Update_Charged_Effect_AAL);
void Select_Campaign_Object_AAL(void* self){
 auto* ui=static_cast<Campaign_UI_AAL*>(self);if(!ui->Selection)return;
 game_stl::String text;*reinterpret_cast<std::uint64_t*>(&text)=0;text.Size=0;text.Capacity=15;
 if(Story_Event_Allowed_CF(engine::tutorial::Field<void>(0x0),4,&text,&text)){
  auto* mode=engine::graphics::Galactic_Camera<Campaign_Mode_AAL>();
  if(mode->Kind==3 && ui->Modal)Close_Campaign_Modal_AAC(self);
  else{
   if(!reimpl::original<bool(*)(void*)>(0x1403d4130)(self)&&mode->Kind==3){
    Stop_Planet_Zoom_CQ(mode);
    if(ui->Model)Set_Model_Animation_State_RO(ui->Model,5,0,0,0.0f,(0x1.8p+0f),static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),0);
   }
   Unselect_Campaign_Components_TE(self);Select_Component_UC(self,nullptr,0,0);
  }
 }
 if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x1403e48a0,leaf::Select_Campaign_Object_AAL);
}

#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
namespace {
struct Garrison_Request_AAL { std::uint8_t Pad[0x48]; std::uint32_t Owner;std::uint32_t Target; };
static_assert(offsetof(Garrison_Request_AAL,Owner)==0x48);
static_assert(offsetof(Garrison_Request_AAL,Target)==0x4c);
struct Garrison_Object_AAL { std::uint8_t Pad[0x381];std::int8_t Transport;std::int8_t Garrison;std::int8_t Linked;std::uint8_t Pad384[4];std::int8_t Infantry; };
static_assert(offsetof(Garrison_Object_AAL,Transport)==0x381);
static_assert(offsetof(Garrison_Object_AAL,Garrison)==0x382);
static_assert(offsetof(Garrison_Object_AAL,Linked)==0x383);
static_assert(offsetof(Garrison_Object_AAL,Infantry)==0x388);
struct Pointer_Array_AAL {void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Pointer_Array_AAL,Data)==8);static_assert(offsetof(Pointer_Array_AAL,Count)==0x10);static_assert(offsetof(Pointer_Array_AAL,Capacity)==0x14);
struct Deployment_AAL { std::uint8_t Pad[0x10];Pointer_Array_AAL Units;Pointer_Array_AAL Other;std::uint8_t Pad40[8];Pointer_Array_AAL Pending; };
static_assert(offsetof(Deployment_AAL,Units)==0x10);static_assert(offsetof(Deployment_AAL,Other)==0x28);static_assert(offsetof(Deployment_AAL,Pending)==0x48);
struct Deployment_Object_AAL { std::uint8_t Pad[0x1f0];Deployment_AAL* Deployment;};
static_assert(offsetof(Deployment_Object_AAL,Deployment)==0x1f0);
struct Listener_AAL { std::uint8_t Pad[0x10];Deployment_Object_AAL* Owner;};
static_assert(offsetof(Listener_AAL,Owner)==0x10);
struct Scene_AAL {std::uint8_t Pad[0x280];void* Light;};static_assert(offsetof(Scene_AAL,Light)==0x280);
struct Model_Object_AAL {std::uint8_t Pad[0x2a0];void* Model;};static_assert(offsetof(Model_Object_AAL,Model)==0x2a0);
struct Scene_Mode_AAL {std::uint8_t Pad[0x18];void* Registry;std::uint8_t Pad20[0x1b0];std::uint32_t ObjectA;std::uint32_t ObjectB;std::uint8_t Pad1d8[0x150];void* Scene;};
static_assert(offsetof(Scene_Mode_AAL,Registry)==0x18);static_assert(offsetof(Scene_Mode_AAL,ObjectA)==0x1d0);static_assert(offsetof(Scene_Mode_AAL,ObjectB)==0x1d4);static_assert(offsetof(Scene_Mode_AAL,Scene)==0x328);
struct Base_Picker_AAL {std::uint8_t Pad[0x1040];void* Bases[16];std::uint8_t Pad10c0[0x105c];std::int32_t State;std::uint8_t Pad2120[0xc];float X;float Y;std::uint8_t Pad2134[0x5d4];game_stl::String Names[3];};
static_assert(offsetof(Base_Picker_AAL,Bases)==0x1040);static_assert(offsetof(Base_Picker_AAL,State)==0x211c);static_assert(offsetof(Base_Picker_AAL,X)==0x212c);static_assert(offsetof(Base_Picker_AAL,Y)==0x2130);static_assert(offsetof(Base_Picker_AAL,Names)==0x2708);
struct Picker_Mode_AAL {std::uint8_t Pad[0x90];void* Player;};static_assert(offsetof(Picker_Mode_AAL,Player)==0x90);
bool Contains_AAL(const Pointer_Array_AAL& a,void* p){if(a.Data)for(std::int32_t i=0;i<a.Count;++i)if(a.Data[i]==p)return true;return false;}
}
namespace leaf {
void Eject_Requested_Garrison_AAL(void* self){
 auto* r=static_cast<Garrison_Request_AAL*>(self);
 if(r->Target!=0x3fffff){void* o=Lookup_AAL(r->Target);if(static_cast<Garrison_Object_AAL*>(o)->Linked!=-1){
  // Signature from call site 0x140440b47: RCX object, EDX interface 0x51, RAX read; R8 is vtable scratch.
  Begin_Linked_Garrison_Action_NM(Slot_AAL<void*(*)(void*,std::uint32_t)>(o,2)(o,0x51));
 }return;}
 void* o=Lookup_AAL(r->Owner);if(!o)return;auto* state=static_cast<Garrison_Object_AAL*>(o);
 std::uint32_t kind=state->Garrison!=-1?0x50:state->Transport!=-1?0x4f:0x56;
 if(state->Garrison==-1&&state->Transport==-1&&state->Infantry==-1)return;
 // Signature from call site 0x140440bab: RCX object, EDX kind; RAX read.
 if(void* b=Slot_AAL<void*(*)(void*,std::uint32_t)>(o,2)(o,kind))Eject_Garrison_Members_AAB(b,o,0);
}
REIMPL_REPLACE(0x140440b10,leaf::Eject_Requested_Garrison_AAL);
std::uintptr_t Deployment_Receive_Signal_AAL(void* self,void* generator,std::uint32_t signal,std::uintptr_t data){
 if(signal!=0x28){reimpl::original<void(*)(void*,void*,std::int32_t,std::uintptr_t)>(0x1404c30c0)(self,generator,static_cast<std::int32_t>(signal),data);return 0;}
 auto* owner=static_cast<Listener_AAL*>(self)->Owner;auto* d=owner->Deployment;
 void* object=generator?static_cast<std::uint8_t*>(generator)-0x38:nullptr;
 if(object==owner)Clear_Deployment_AAF(static_cast<std::uint8_t*>(self)-0x18,owner);
 else if(Contains_AAL(d->Pending,object))reimpl::original<bool(*)(void*,std::uintptr_t)>(0x140563330)(d,reinterpret_cast<std::uintptr_t>(object));
 else if(Contains_AAL(d->Units,object))Remove_First_Vector_Pointer_BV(&d->Units,&object);
 else if(Contains_AAL(d->Other,object))Remove_First_Vector_Pointer_BV(&d->Other,&object);
 // The original retains the listener pointer (not the containing behavior).
 return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,reinterpret_cast<std::uintptr_t>(self)==0x18?nullptr:self,0x28);
}
REIMPL_REPLACE(0x140591900,leaf::Deployment_Receive_Signal_AAL);
std::uint32_t Measure_Render_Effect_AAL(void* self,void* argument,void* provider,std::int32_t index){
 // Measurement reads owned WaterLOD; frame start still uses its production adapter.
 auto begin=+[](){return Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0);};
 return engine::graphics::Measure_Render_Effect_With_Frame(self,argument,*static_cast<engine::graphics::Renderable_Mesh*>(provider),index,engine::graphics::Water_Quality(),begin);
}
REIMPL_REPLACE(0x140184980,leaf::Measure_Render_Effect_AAL);
double Measure_Render_Effect_Precise_AAL(void* self,void* argument,void* provider,std::int32_t index){
 auto begin=+[](){return Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0);};
 return engine::graphics::Measure_Render_Effect_Milliseconds_With_Frame(self,argument,*static_cast<engine::graphics::Renderable_Mesh*>(provider),index,engine::graphics::Water_Quality(),begin);
}
void Build_Preview_Scene_AAL(void* self){
 auto* mode=static_cast<Scene_Mode_AAL*>(self);auto* storage=reimpl::call<void*>(0x140769c58,std::uint64_t{0x288});
 void* scene=storage?alSimpleScene_Construct_OJ(storage):nullptr;
 // Signatures from call sites 0x1403bc5c7/5de: RCX receiver only; slot 0 result ignored, slot 15 full RAX.
 if(scene)Slot_AAL<void(*)(void*)>(scene,0)(scene);
 void* light=static_cast<Scene_AAL*>(scene)->Light;
 auto* original=static_cast<Scene_AAL*>(Slot_AAL<void*(*)(void*)>(mode->Scene,15)(mode->Scene));Assign_Light_Context_CT(light,original->Light);
 auto add=[&](std::uint32_t id){auto* o=static_cast<Model_Object_AAL*>(::collision::Find_Object_By_Id(mode->Registry,id));if(!o||!o->Model)return;
  void* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(o->Model));if(!render)return;
  // Signature from call sites 0x1403bc620/699: RCX receiver, RDX vtable scratch, RAX read.
  void* clone=Slot_AAL<void*(*)(void*)>(render,5)(render);
  float identity[12];std::memcpy(identity,engine::math::Identity_Affine_Data<0>(),sizeof identity);
  // Signature from call sites 0x1403bc655/6ce: RCX clone, RDX matrix; XMM temporaries stored (rule 14).
  Slot_AAL<void(*)(void*,const float*)>(clone,11)(clone,identity);
  // Signature from call sites 0x1403bc662/6db: RCX scene, RDX clone, result ignored.
  Slot_AAL<void(*)(void*,void*)>(scene,21)(scene,clone);
 };
 add(mode->ObjectA);add(mode->ObjectB);
 Store_Packed_Rgb_Color_Components(reimpl::original<const float*(*)(void*,std::int32_t)>(0x1402733e0)(mode->Scene,-1));
 float position[3]{0,0,0};Render_Cube_If_Ready_ZZ(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube),*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube_Depth),scene,position);
 // Signature from call site 0x1403bc72d: RCX scene, slot 1, result ignored.
 Slot_AAL<void(*)(void*)>(scene,1)(scene);
 engine::graphics::Startup_Cube_Generation()=engine::graphics::Render_Target_Generation(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube));
}
REIMPL_REPLACE(0x1403bc590,leaf::Build_Preview_Scene_AAL);
bool Pick_Campaign_Star_Base_AAL(void* self){
 auto* ui=static_cast<Base_Picker_AAL*>(self);
 if(ui->State!=1||(engine::graphics::Galactic_Camera<Campaign_Mode_AAL>())->Kind!=3||reimpl::original<bool(*)(void*)>(0x14030a6a0)(self))return false;
 const float x=ui->X/static_cast<float>(Read_First_Of_Zeroed_Pair());const float y=ui->Y/static_cast<float>(Read_Second_Of_Zeroed_Pair());
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1403cb51c: RCX mode, slot 32, full RAX used.
 void* picker=Slot_AAL<void*(*)(void*)>(mode,32)(mode);
 // Signature from call site 0x1403cb548: RCX picker, XMM1/XMM2 normalized coordinates,
 // R9 player; two zero qword stack arguments. RDX holds only vtable scratch.
 void* picked=Slot_AAL<void*(*)(void*,float,float,void*,std::uint64_t,std::uint64_t)>(picker,11)(picker,x,y,(*engine::modes::Manager_Field<Picker_Mode_AAL*,0x38>())->Player,0,0);
 if(!picked)return false;for(std::int32_t i=0;i<16;++i)if(ui->Bases[i]==picked){
  char name[64];if(i>=15)Format_Narrow_Unbounded_Flagged_IY(name,"Pirate_Asteroid_Base");
  else{const auto group=i/5;Format_Narrow_Unbounded_Flagged_IY(name,"%s_Star_Base_%d",ui->Names[group].c_str(),i-group*5+1);}
  void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);if(!type)return false;Select_Object_And_Layout_AAD(self,type);return true;
 }return false;
}
REIMPL_REPLACE(0x1403cb4a0,leaf::Pick_Campaign_Star_Base_AAL);
}

#include "game/core/debug.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include <algorithm>
#include <cmath>
namespace {
// Shared game-object slice; offsets verified in the assigned call sites.
struct Object_AAL {
 std::uint8_t Pad[0x18];std::uint8_t Reference[0x20];std::uint8_t Signals[0x18];std::uint32_t Id;std::uint32_t Controller;std::int32_t Player;
 std::uint8_t Pad5c[0x1c];float Position[3];float Facing[3];std::uint8_t Pad90[0x18];void* Locomotor;std::uint8_t PadB0[8];void* Production;void* Fleet;std::uint8_t PadC8[0x48];void* Team;void* Effect;void* Squadron;std::uint8_t Pad128[0x170];void* Type;
};
static_assert(offsetof(Object_AAL,Reference)==0x18);static_assert(offsetof(Object_AAL,Signals)==0x38);static_assert(offsetof(Object_AAL,Id)==0x50);static_assert(offsetof(Object_AAL,Controller)==0x54);static_assert(offsetof(Object_AAL,Player)==0x58);static_assert(offsetof(Object_AAL,Position)==0x78);static_assert(offsetof(Object_AAL,Facing)==0x84);static_assert(offsetof(Object_AAL,Locomotor)==0xa8);static_assert(offsetof(Object_AAL,Production)==0xb8);static_assert(offsetof(Object_AAL,Fleet)==0xc0);static_assert(offsetof(Object_AAL,Team)==0x110);static_assert(offsetof(Object_AAL,Squadron)==0x120);static_assert(offsetof(Object_AAL,Type)==0x298);
struct Player_Type_AAL {std::uint8_t Pad[0x378];std::uint8_t AIName[0x20];std::uint8_t Pad398[0x3c8];void* PurchaseSound;};
static_assert(offsetof(Player_Type_AAL,AIName)==0x378);static_assert(offsetof(Player_Type_AAL,PurchaseSound)==0x760);
struct Player_AAL {std::uint8_t Pad[0x28];game_stl::WString Name;std::uint8_t Pad48[4];std::int32_t Id;std::uint8_t Pad50[0x12];std::uint8_t Human;std::uint8_t Pad63[5];Player_Type_AAL* Type;float Credits;std::uint8_t Pad74[0x10c];std::uint8_t Active;};
static_assert(offsetof(Player_AAL,Name)==0x28);static_assert(offsetof(Player_AAL,Id)==0x4c);static_assert(offsetof(Player_AAL,Human)==0x62);static_assert(offsetof(Player_AAL,Type)==0x68);static_assert(offsetof(Player_AAL,Credits)==0x70);static_assert(offsetof(Player_AAL,Active)==0x180);
struct Player_List_AAL {std::uint8_t Pad[0x20];Player_AAL** Players;std::int32_t Count;};static_assert(offsetof(Player_List_AAL,Players)==0x20);static_assert(offsetof(Player_List_AAL,Count)==0x28);
Player_AAL* Player_AAL_At(std::int32_t id){return ::players::Native_Index_Lookup<Player_AAL*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
struct Production_AAL {std::uint8_t Pad[0x130];std::uint32_t GroundLimit;std::uint8_t Pad134[0x14];std::uint32_t SpaceLimit;std::uint8_t Pad14c[4];Pointer_Array_AAL Ground;Pointer_Array_AAL Space;std::uint8_t Pad180[0x1d0];std::uint32_t Purchased;};
static_assert(offsetof(Production_AAL,GroundLimit)==0x130);static_assert(offsetof(Production_AAL,SpaceLimit)==0x148);static_assert(offsetof(Production_AAL,Ground)==0x150);static_assert(offsetof(Production_AAL,Space)==0x168);static_assert(offsetof(Production_AAL,Purchased)==0x350);
struct Squadron_AAL {void* Vtable;Pointer_Array_AAL Members;};static_assert(offsetof(Squadron_AAL,Members)==8);
struct Squadron_Type_AAL {std::uint8_t Pad[0xc18];std::uint32_t Count;std::uint8_t PadC1c[0x14];void* TeamType;};static_assert(offsetof(Squadron_Type_AAL,Count)==0xc18);static_assert(offsetof(Squadron_Type_AAL,TeamType)==0xc30);
struct Team_Flag_AAL {std::uint8_t Pad[0x3a2];std::uint8_t Flags;};static_assert(offsetof(Team_Flag_AAL,Flags)==0x3a2);
struct Story_Manager_AAL {std::uint8_t Pad[0x40];void* Mode;std::uint8_t Pad48[0x18];std::uint8_t Map[0x78];void* Current;void* Opponent;};static_assert(offsetof(Story_Manager_AAL,Mode)==0x40);static_assert(offsetof(Story_Manager_AAL,Map)==0x60);static_assert(offsetof(Story_Manager_AAL,Current)==0xd8);static_assert(offsetof(Story_Manager_AAL,Opponent)==0xe0);
struct Subplot_AAL {std::uint8_t Pad[0x630];void* Manager;void* Player;std::uint8_t Pad640[0x20];std::uint8_t Sandbox;};static_assert(offsetof(Subplot_AAL,Manager)==0x630);static_assert(offsetof(Subplot_AAL,Player)==0x638);static_assert(offsetof(Subplot_AAL,Sandbox)==0x660);
struct Story_Node_AAL {std::uint8_t Pad[0x18];void* Subplot;};static_assert(offsetof(Story_Node_AAL,Subplot)==0x18);
}
namespace leaf {
std::uint32_t Deactivate_Player_AAL(void* self,void* object,std::uint8_t allow_ai){
 auto* list=static_cast<Player_List_AAL*>(self);auto* player=static_cast<Player_AAL*>(object);if(!player)return 0;
 std::int32_t found=-1;for(std::int32_t i=0;i<list->Count;++i)if(list->Players[i]==player){found=i;break;}if(found<0)return 0;
 list->Players[found]->Active=0;Debug_Printf("PlayerListClass::Deactivate - deactivated player %ls\012",player->Name.c_str());
 if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))return 0;
 Player_AAL* recipient=nullptr;
 for(std::int32_t i=0;i<list->Count;++i){auto* p=list->Players[i];if(p!=player&&p->Human&&p->Active&&Flag_Table_Is_Clear_For_Entry(p,player)){recipient=p;break;}}
 if(!recipient){if(!allow_ai)return 1;for(std::int32_t i=0;i<list->Count;++i){auto* p=list->Players[i];if(p!=player&&p->Active&& ::players::Control_Source_Present<bool, void*>(p)&&Flag_Table_Is_Clear_For_Entry(p,player)){recipient=p;break;}}}
 if(!recipient){Set_AI_Player_Name_AAB(player,&player->Type->AIName);return 0;}
 Debug_Printf("Turning %ls units over to %ls\012",player->Name.c_str(),recipient->Name.c_str());float position[3]{0,0,0};
 auto* objects=static_cast<Pointer_Array_AAL*>(Filter_Objects_KX(Registry_AAL(),-1,player->Id,-1,position,0.0f,0x7fffffff,-1));
 if(objects)for(std::int32_t i=0;i<objects->Count;++i)Change_Object_Owner_ZH(objects->Data[i],recipient->Id,nullptr);return 0;
}
REIMPL_REPLACE(0x1402940c0,leaf::Deactivate_Player_AAL);
bool Purchase_Production_Entry_AAL(void* entry,float cost,float delay,std::uint32_t payer_id,void* object,std::uint8_t free){
 if(!entry||!object||cost<0.0f)return false;Object_AAL* payer=nullptr;
 if(!free){payer=static_cast<Object_AAL*>(Lookup_AAL(payer_id));if(!payer)return false;if(cost>Player_AAL_At(payer->Player)->Credits)return false;}
 auto* p=static_cast<Production_AAL*>(static_cast<Object_AAL*>(object)->Production);if(!p)return false;
 bool ground=false;bool found=false;for(std::int32_t i=0;i<p->Ground.Count;++i)if(p->Ground.Data[i]==entry){found=true;ground=true;break;}
 if(!found)for(std::int32_t i=0;i<p->Space.Count;++i)if(p->Space.Data[i]==entry){found=true;break;}if(!found)return false;
 const std::int32_t owner=free?-1:payer->Player;
 const bool success=ground?static_cast<std::uint8_t>(Set_Sub_150_Object_Value(p,entry,object,owner))!=0:Set_Sub_168_Object_Value(p,entry,object,owner);
 // Signature from call sites 0x1405b22ef/337: RCX object, EDX interface 6; RAX used, R8 scratch.
 void* production=Slot_AAL<void*(*)(void*,std::uint32_t)>(object,2)(object,6);
 if(production){if(ground)Reevaluate_Ground_Production_UT(production,object,p->GroundLimit);else Reevaluate_Space_Production_UU(production,object,p->SpaceLimit);}
 if(!success)return false;
 struct Story_Field_AAL {std::uint8_t Pad[0xa0];std::uint8_t Story[8];};static_assert(offsetof(Story_Field_AAL,Story)==0xa0);
 reimpl::original<void(*)(void*,void*)>(0x140327c30)((*engine::modes::Manager_Field<Story_Field_AAL*,0x38>())->Story,entry);
 if(!free){Player_Add_Credits_NF(Player_AAL_At(payer->Player),-cost,0);if(delay>=0.0f)Schedule_Hero_Respawn_ZI(payer,object,delay,1);reimpl::original<void(*)(void*)>(0x14048cf20)(payer);}
 if(void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),engine::config::Game_Constants_Field<std::string,0x12050>()))Create_Attached_Effect_AAA(object,type,nullptr);
 if(!free){auto* player=Player_AAL_At(payer->Player);auto* type=player?player->Type:nullptr;if(type->PurchaseSound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->PurchaseSound,0.0f,0,0);}
 ++p->Purchased;return true;
}
REIMPL_REPLACE(0x1405b21a0,leaf::Purchase_Production_Entry_AAL);
void Spawn_Squadron_Team_AAL(void* self,void* object){
 auto* source=static_cast<Object_AAL*>(object);auto* squad=static_cast<Squadron_AAL*>(source->Squadron);float point[3]{0,0,0};
 const auto count=static_cast<Squadron_Type_AAL*>(source->Type)->Count;
 auto* first=static_cast<Object_AAL*>(Spawn_Near_Object_ZW(self,object,0,point));if(!first)return;
 reimpl::original<void(*)(void*,void*)>(0x140531000)(squad,first);
 void* listener=self?&static_cast<Modifier_Behavior_AAL*>(self)->Name:nullptr;
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),&first->Signals,listener,0x28);
 for(std::uint32_t i=1;i<count;++i){std::memcpy(point,first->Position,sizeof point);auto* spawned=static_cast<Object_AAL*>(Spawn_Near_Object_ZW(self,object,1,point));if(!spawned)continue;
  auto& members=squad->Members;const auto cap=static_cast<std::int32_t>(members.Capacity<<1)>>1;
  if(members.Count>=cap)Resize_Pointer_Vector_BV(&members,static_cast<std::uint32_t>(cap+std::max(cap/10,10)),0,1);
  members.Data[members.Count]=spawned;++members.Count;
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),&spawned->Signals,listener,0x28);
 }
 void* type=static_cast<Squadron_Type_AAL*>(source->Type)->TeamType;if(!type)type=first->Type;
 auto* team=static_cast<Object_AAL*>(Create_Team_ZI(Registry_AAL(),&squad->Members,type,1,nullptr,0));if(!team)return;
 static_cast<Team_Flag_AAL*>(static_cast<void*>(team))->Flags|=0x10;std::memcpy(point,team->Position,sizeof point);Move_Squad_To_Point_AAC(Get_First_Node_Link(team->Team),point);
}
REIMPL_REPLACE(0x140531eb0,leaf::Spawn_Squadron_Team_AAL);
void Create_Sandbox_Subplot_AAL(void* self,void* opponent){
 auto* manager=static_cast<Story_Manager_AAL*>(self);if(!manager->Mode)return;
 void* player=Current_Pointer(::players::Primary_Field<void>());const char* filename="sandbox_standard.xml";
 // Signature from call site 0x1403295a5: RCX mode only, RDX vtable scratch, EAX mode id.
 if(opponent!=player&&Slot_AAL<std::int32_t(*)(void*)>(manager->Mode,28)(manager->Mode)!=2){
  if(void* table=*engine::tutorial::Field<void*>(0x220))filename=leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(table),0x3d,-1)?"sandbox_land_capture.xml":"sandbox_land_destroy.xml";
 }
 game_stl::String name;game_stl::Construct_Empty(&name);
 // The inlined original assignment allocates capacity 31 for every selected filename.
 name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=std::strlen(filename);name.Capacity=31;std::memcpy(name.Pointer,filename,name.Size);name.Pointer[name.Size]=0;
 void* storage=game_stl::Game_New(0x668);auto* subplot=static_cast<Subplot_AAL*>(storage?Construct_Story_Subplot_WJ(storage,name.c_str(),1):nullptr);
 subplot->Manager=self;subplot->Sandbox=1;subplot->Player=player;
 const auto crc=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);
 struct Insert_Result_AAL {Story_Node_AAL* Node;std::uint64_t Inserted;};Insert_Result_AAL result;
 Insert_Unsigned_Zero_QP(manager->Map,&result,&crc);result.Node->Subplot=subplot;manager->Current=subplot;manager->Opponent=opponent;
 game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140329530,leaf::Create_Sandbox_Subplot_AAL);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
namespace {
struct Deployment_State_AAL {std::uint8_t Pad[8];std::int32_t State;std::uint8_t PadC[0xc];void** Units;std::int32_t Count;};
static_assert(offsetof(Deployment_State_AAL,State)==8);static_assert(offsetof(Deployment_State_AAL,Units)==0x18);static_assert(offsetof(Deployment_State_AAL,Count)==0x20);
struct Deploy_Object_AAL {std::uint8_t Pad[0x1f0];Deployment_State_AAL* Deployment;};static_assert(offsetof(Deploy_Object_AAL,Deployment)==0x1f0);
struct Behavior_Owner_AAL {std::uint8_t Pad[0x28];void* Owner;};static_assert(offsetof(Behavior_Owner_AAL,Owner)==0x28);
struct Clash_Data_AAL {std::uint8_t Pad[0x6c];float Distance;std::uint8_t Pad70[0x78];void* FirstEvent;std::uint8_t PadF0[0x20];void* SecondEvent;};
static_assert(offsetof(Clash_Data_AAL,Distance)==0x6c);static_assert(offsetof(Clash_Data_AAL,FirstEvent)==0xe8);static_assert(offsetof(Clash_Data_AAL,SecondEvent)==0x110);
struct Clash_AAL {void* Vtable;void* Owner;Clash_Data_AAL* Data;Object_AAL* First;Object_AAL* Second;std::uint8_t Pad28[0x18];std::uint32_t State;std::uint8_t Pad44[4];void* Winner;};
static_assert(offsetof(Clash_AAL,Owner)==8);static_assert(offsetof(Clash_AAL,Data)==0x10);static_assert(offsetof(Clash_AAL,First)==0x18);static_assert(offsetof(Clash_AAL,Second)==0x20);static_assert(offsetof(Clash_AAL,State)==0x40);static_assert(offsetof(Clash_AAL,Winner)==0x48);
struct Clash_Object_AAL {std::uint8_t Pad[0x333];std::int8_t Move;std::uint8_t Pad334[5];std::int8_t Attack;std::uint8_t Pad33A;std::int8_t Special;std::uint8_t Pad33c[0x78];std::uint8_t Fighting;};
static_assert(offsetof(Clash_Object_AAL,Move)==0x333);static_assert(offsetof(Clash_Object_AAL,Attack)==0x339);static_assert(offsetof(Clash_Object_AAL,Special)==0x33b);static_assert(offsetof(Clash_Object_AAL,Fighting)==0x3b4);
struct Battle_Controller_AAL {std::uint8_t Pad[0x18];std::int32_t State;std::int32_t Player;std::int32_t Frame;std::int32_t Countdown;std::int32_t Delay;std::uint8_t Pad2c[4];Pointer_Array_AAL Objects;std::uint8_t Pad48[0x18];void* PendingA;void* PendingB;};
static_assert(offsetof(Battle_Controller_AAL,State)==0x18);static_assert(offsetof(Battle_Controller_AAL,Player)==0x1c);static_assert(offsetof(Battle_Controller_AAL,Frame)==0x20);static_assert(offsetof(Battle_Controller_AAL,Countdown)==0x24);static_assert(offsetof(Battle_Controller_AAL,Delay)==0x28);static_assert(offsetof(Battle_Controller_AAL,Objects)==0x30);static_assert(offsetof(Battle_Controller_AAL,PendingA)==0x60);static_assert(offsetof(Battle_Controller_AAL,PendingB)==0x68);
struct Locomotor_Active_AAL {std::uint8_t Pad[0xd0];std::uint8_t Active;};static_assert(offsetof(Locomotor_Active_AAL,Active)==0xd0);
struct Formation_Locomotor_AAL {std::uint8_t Pad[0x160];std::uint8_t Ready;std::uint8_t Pad161[0x8f];void* Formation;};static_assert(offsetof(Formation_Locomotor_AAL,Ready)==0x160);static_assert(offsetof(Formation_Locomotor_AAL,Formation)==0x1f0);
struct Order_AAL {std::uint8_t Pad[0x24];std::uint32_t Kind;std::uint8_t Pad28[0x30];std::uint32_t Expiry;std::uint8_t Pad5c[5];std::uint8_t Timed;std::uint8_t Final;std::uint8_t Pad63[5];};
static_assert(sizeof(Order_AAL)==0x68);static_assert(offsetof(Order_AAL,Kind)==0x24);static_assert(offsetof(Order_AAL,Expiry)==0x58);static_assert(offsetof(Order_AAL,Timed)==0x61);static_assert(offsetof(Order_AAL,Final)==0x62);
struct Formation_AAL {std::uint8_t Pad[0x10];Object_AAL** First;Object_AAL** Last;std::uint8_t Pad20[0xd8];Order_AAL* Orders;Order_AAL* End;std::uint8_t Pad108[0xc8];std::uint32_t State;};
static_assert(offsetof(Formation_AAL,First)==0x10);static_assert(offsetof(Formation_AAL,Last)==0x18);static_assert(offsetof(Formation_AAL,Orders)==0xf8);static_assert(offsetof(Formation_AAL,End)==0x100);static_assert(offsetof(Formation_AAL,State)==0x1d0);
void* Interface_AAL(void* o,std::uint32_t id){return Slot_AAL<void*(*)(void*,std::uint32_t)>(o,2)(o,id);}
}
namespace leaf {
std::uint32_t Update_Deployment_AAL(void* self,void* object,std::int32_t frame){
 if(Has_Positive_Count_SB(self))return 0x650000;
 static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), frame);
 auto* state=static_cast<Deploy_Object_AAL*>(object)->Deployment;if(!state)return 0x80650001;
 // Switch table at 0x140591ea0 decoded; cases 0..10 match this state machine.
 // Signatures from call sites 0x140591b17/c6a/c3b: RCX object, EDX interface id, RAX read.
 // Calls 0x140591b2c/b3c/b4c/c87/c97 use RCX locomotor and test AL (slots 53/54/55/38/36).
 // Calls 0x140591b66 use RCX locomotor, EDX zero, AL tested (slot 56).
 // Calls 0x140591c44/e0c/e81 use RCX only, results ignored (slots 23/24).
 auto test=[](void* o,std::size_t slot){return Slot_AAL<bool(*)(void*)>(o,slot)(o);};
 auto reset=[&]{float zero[3]{0,0,0};Perform_Ability_ZH(object,0x26,0,zero,-1,0x3fffff);if(!Has_Positive_Count_SB(self))Slot_AAL<void(*)(void*)>(self,24)(self);};
 for(;;){switch(state->State){
 case 0:reset();return 0x650000;
 case 1:{void* move=Interface_AAL(object,1);if(!move){state->State=10;return 0x650000;}
  const bool busy=test(move,53)||test(move,54)||test(move,55);const auto active=Slot_AAL<std::uint8_t(*)(void*,std::uint32_t)>(move,56)(move,0);
  if(active||busy)return 0x650000;GameObject_Stop_Locomotor_OP(static_cast<Behavior_Owner_AAL*>(self)->Owner);state->State=2;continue;}
 case 2:{void* move=Interface_AAL(object,1);if(!move){state->State=10;return 0x650000;}if(!test(move,38)&&!test(move,36))state->State=1;
  if(!GameObject_Can_Move_OT(object))return 0x650000;Change_Object_Animation_YF(object,0x61,0xffff,0,0.0f,1.0f,0,0,0,0);state->State=3;return 0x650000;}
 case 3:if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))!=0x61){state->State=10;return 1;}if(Is_Animation_At_End_ST(object))state->State=4;return 0x650000;
 case 4:if(Deploy_Objects_At_Bones_ZW(self,object))continue;return 0x650000;
 case 5:{auto* d=static_cast<Deploy_Object_AAL*>(object)->Deployment;if(!d)return 0x650000;
  if(d->Count!=0){if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))!=0x5e){d->State=10;continue;}if(!Is_Animation_At_End_ST(object))return 0x650000;
   const auto count=d->Count;for(std::int32_t i=0;i<count;++i){void* unit=d->Units[i];Detach_Object_Preserving_Transform_XM(unit);void* behavior=Interface_AAL(unit,0x1e);Slot_AAL<void(*)(void*)>(behavior,23)(behavior);}}
  d->State=6;return 0x650000;}
 case 6:if(Activate_Troop_Groups_ZY(self,object))continue;return 0x650000;
 case 7:if(reimpl::original<bool(*)(void*,void*,std::uint8_t)>(0x14058fb80)(self,object,1))continue;return 0x650000;
 case 8:if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))!=0x62){state->State=10;return 1;}
  if(Is_Animation_At_End_ST(object)){
   Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x26);float zero[3]{0,0,0};Perform_Ability_ZH(object,0x26,0,zero,-1,0x3fffff);
   if(!Is_Unit_Ability_Enabled_VU(object,0x2d,1)){Set_Movement_Threshold_PG(object,0.0f);state->State=9;}
   else{state->State=0;Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x26);reset();}
  }[[fallthrough]];
 case 9:if(GameObject_Can_Move_OT(object))return 0x650000;state->State=0;Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x26);reset();return 0x650000;
 case 10:if(Clear_Deployment_AAF(self,object))continue;return 0x650000;
 default:return 0x650000;
 }}
}
REIMPL_REPLACE(0x140591a90,leaf::Update_Deployment_AAL);
std::uintptr_t Update_Hero_Clash_State_AAL(void* self,std::int32_t frame,std::uintptr_t pass_r8,std::uintptr_t pass_r9){
 auto* clash=static_cast<Clash_AAL*>(self);auto* winner=clash->First;
 // Interface slot 2 signatures from call sites 0x1406acd03/26/53/da2/dc6/dec/e0f/e3c/eb1/ee0:
 // RCX object, EDX id; full RAX read. Slot 23 calls immediately after use RCX only.
 auto cleanup=[](Object_AAL* o,std::uint32_t state){auto* flags=static_cast<Clash_Object_AAL*>(static_cast<void*>(o));
  auto end=[&](std::int8_t enabled,std::uint32_t id){if(enabled!=-1){void* b=Interface_AAL(o,id);Slot_AAL<void(*)(void*)>(b,23)(b);}};
  if(state==3||state==4){end(flags->Attack,7);end(flags->Move,1);}else if(state!=1)return;
  Lock_Current_Orders_ZH(o,0);end(flags->Special,9);flags->Fighting=0;
 };
 if(!winner){winner=clash->Second;Unlock_Object_Orders_ZX(self,nullptr,clash->State);Unlock_Object_Orders_ZX(self,clash->Second,clash->State);clash->Winner=winner;clash->State=4;}
 else if(clash->Second){
  if(clash->State==1){void* a=Interface_AAL(winner,1);if(a){
   // Signature from call sites 0x1406acec5/ef4: RCX locomotor, EDX zero, AL tested.
   if(Slot_AAL<std::uint8_t(*)(void*,std::uint32_t)>(a,56)(a,0)==1)return 0;
   void* b=Interface_AAL(clash->Second,1);if(b){if(Slot_AAL<std::uint8_t(*)(void*,std::uint32_t)>(b,56)(b,0)==1)return 0;
    const float dy=clash->First->Position[1]-clash->Second->Position[1];const float dx=clash->First->Position[0]-clash->Second->Position[0];const float dz=clash->First->Position[2]-clash->Second->Position[2];
    const float distance=clash->Data->Distance;if(std::fabs(((dx*dx+dy*dy)+dz*dz)-distance*distance)>0.5f)return Begin_Paired_Transition_LB(self,static_cast<std::uint32_t>(frame));}}
   Begin_Hero_Combat_RJ(self);
  }else if(clash->State==2){Advance_Hero_Motion_RL(self,frame);}else if(clash->State==3)Update_Hero_Clash_AAB(self);return 0;
 }else{cleanup(winner,clash->State);if(clash->Second)cleanup(clash->Second,clash->State);clash->State=4;clash->Winner=winner;}
 if(winner){void* event=winner==clash->First?clash->Data->FirstEvent:winner==clash->Second?clash->Data->SecondEvent:nullptr;if(event)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);}
 // Signature from tail site 0x1406accce: RCX owner, RDX clash. R8/R9 are pass-throughs
 // only on the no-call path; after calls their volatile values are don't-care.
 return Slot_AAL<std::uintptr_t(*)(void*,void*,std::uintptr_t,std::uintptr_t)>(clash->Owner,1)(clash->Owner,self,pass_r8,pass_r9);
}
REIMPL_REPLACE(0x1406acc30,leaf::Update_Hero_Clash_State_AAL);
void Update_Battle_Retreat_AAL(void* self,std::int32_t frame){
 if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1)return;
 auto* battle=static_cast<Battle_Controller_AAL*>(self);const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-static_cast<std::uint32_t>(battle->Frame));battle->Frame=frame;
 if(battle->Delay>0){battle->Delay=static_cast<std::int32_t>(static_cast<std::uint32_t>(battle->Delay)-static_cast<std::uint32_t>(elapsed));if(battle->Delay>0)return;battle->Delay=0;}
 if(battle->State<=0)return;
 // Signatures from 0x1405338b9/8cc: RCX self, EDX player, EAX status;
 // slot 15 also R8D zero, result ignored. 0x1405339ad/874: RCX only, slots 12/11.
 if(battle->State==1){
  const auto reason=Slot_AAL<std::int32_t(*)(void*,std::int32_t)>(self,9)(self,battle->Player);
  if(reason!=0){
   const auto player=battle->Player,remaining=battle->Countdown,members=battle->Objects.Count;
   Slot_AAL<void(*)(void*,std::int32_t,std::uint32_t)>(self,15)(self,player,0);
   engine::application::Observe_Retreat_Recheck(self,player,reason,remaining,members);
   return;
  }
  if(battle->Countdown<=0)return;battle->Countdown=static_cast<std::int32_t>(static_cast<std::uint32_t>(battle->Countdown)-static_cast<std::uint32_t>(elapsed));if(battle->Countdown>0)return;battle->Countdown=0;
  if(battle->Objects.Count>0){for(auto i=battle->Objects.Count-1;i>=0;--i){auto* object=static_cast<Object_AAL*>(battle->Objects.Data[i]);if(!object)continue;
   const bool disabled=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140397b00)(object,0)>0&&reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140397c10)(object,0)<1;
   if(((object->Locomotor&&!static_cast<Locomotor_Active_AAL*>(object->Locomotor)->Active)||disabled)&&i<battle->Objects.Count){Move_Qword_Range_JK(&battle->Objects,i,i+1,static_cast<std::uint32_t>(battle->Objects.Count-i-1));--battle->Objects.Count;}}
   Slot_AAL<void(*)(void*)>(self,12)(self);
  }
  tiny::Set_Dword_Field<0x18>(self,2);float zero[3]{0,0,0};auto* objects=static_cast<Pointer_Array_AAL*>(Filter_Objects_KX(Registry_AAL(),0x5c,battle->Player,-1,zero,0.0f,0x7fffffff,-1));void* first=objects&&objects->Count>0?objects->Data[0]:nullptr;
  if(battle->Objects.Count>0){Initialize_Mode_Camera_YB(engine::camera::Motion_Field<void,0x0>(),first);Arrange_Attacker_Entry_ZT(self);}else if(first)Select_Camera_Tracks_YD(engine::camera::Motion_Field<void,0x0>(),first);
  battle->PendingA=nullptr;battle->PendingB=nullptr;reimpl::original<void(*)(void*)>(0x140340480)(self);Increment_Player_Behavior_Counters_PF();
  // Signature from call site 0x140533a92: RCX mode, slot 69, full RAX used.
  void* mode=*engine::modes::Manager_Field<void*,0x38>();Clear_Formation_Vector_AAB(Slot_AAL<void*(*)(void*)>(mode,69)(mode));return;
 }
 if(battle->State==2){if(Update_Space_Retreat_ZW(self,elapsed)!=1)return;if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())){tiny::Set_Dword_Field<0x18>(self,4);return;}}
 else if(battle->State!=4||!Clear_Pending_Battle_Objects_AAA(self))return;
 tiny::Set_Dword_Field<0x18>(self,3);if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())){Complete_Retreat_ZG(self);Slot_AAL<void(*)(void*)>(self,11)(self);engine::application::Observe_Space_Player_Retreat_Completion(self);}
}
REIMPL_REPLACE(0x1405337c0,leaf::Update_Battle_Retreat_AAL);
bool Update_Formation_Order_AAL(void* self){
 auto* f=static_cast<Formation_AAL*>(self);Update_Formation_Speeds_AAE(self);bool timed=false,expired=false;
 if(static_cast<std::int32_t>(f->End-f->Orders)!=0){auto* last=f->End==f->Orders?static_cast<Order_AAL*>(foundation::Last_Formation_Order_Fallback()):f->End-1;if(last->Timed){expired=last->Expiry<=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();timed=true;}}
 bool ready=true;
 // Signatures from call sites 0x140423860/885/895/8c3/8dc/8ee:
 // interface slot 2 RCX object, EDX 1, RAX read; locomotor slots 52/51/42 RCX only, AL;
 // slots 41/56 RCX locomotor, EDX zero, slot 56 AL read.
 for(std::uint32_t i=0;i<static_cast<std::uint32_t>(f->Last-f->First);++i){auto* object=f->First[i];void* move=Interface_AAL(object,1);auto* data=static_cast<Formation_Locomotor_AAL*>(object->Locomotor);if(!move||!data)continue;
  if(Slot_AAL<bool(*)(void*)>(move,52)(move)){
   const bool special=Slot_AAL<bool(*)(void*)>(move,51)(move);
   if(!special || (object->Locomotor&&static_cast<Formation_Locomotor_AAL*>(object->Locomotor)->Formation==self)){
    if(special)data->Ready=1;Slot_AAL<void(*)(void*,std::uint32_t)>(move,41)(move,0);
   }
  }
  if(timed)ready=expired;else if(!Slot_AAL<bool(*)(void*)>(move,42)(move)||Slot_AAL<bool(*)(void*,std::uint32_t)>(move,56)(move,0))ready=false;
  if(expired)reinterpret_cast<::LocomotorDataPackClass*>(data)->Clear_Queued_Elements(nullptr,0);
 }
 if(!ready)return true;const auto count=static_cast<std::uint32_t>(f->End-f->Orders);
 if(count>1){auto* last=f->End==f->Orders?static_cast<Order_AAL*>(foundation::Last_Formation_Order_Fallback()):f->End-1;
  if(Has_Mask_Bits_SD(last,4)||last->Kind==3){auto* previous=count-2<static_cast<std::uint64_t>(f->End-f->Orders)?f->Orders+count-2:static_cast<Order_AAL*>(foundation::Movement_Order_Fallback());
   if(!Has_Mask_Bits_SD(previous,8)||last->Kind==3){f->State=3;return false;}}
  const bool final=Has_Mask_Bits_SD(last,0x10);Pop_Movement_Order_ZL(&f->First);if(final&&last->Final)f->State=3;return false;
 }
 if(count!=1||f->State!=1)return true;
 for(auto i=static_cast<std::int32_t>(f->Last-f->First);i>=0;--i){if(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(f->Last-f->First)&&f->First[i])Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&f->First[i]->Signals,10,0);}
 f->State=3;return false;
}
REIMPL_REPLACE(0x140423760,leaf::Update_Formation_Order_AAL);
}

#include "game/gameobject/game_object.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include <vector>
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
struct Fleet_Type_Entry_AAL {std::uint64_t Key;void* Type;};static_assert(sizeof(Fleet_Type_Entry_AAL)==0x10);static_assert(offsetof(Fleet_Type_Entry_AAL,Type)==8);
struct Fleet_Type_AAL {std::uint8_t Pad[0x978];Fleet_Type_Entry_AAL* Members;std::int32_t Count;};static_assert(offsetof(Fleet_Type_AAL,Members)==0x978);static_assert(offsetof(Fleet_Type_AAL,Count)==0x980);
struct Object_Flags_AAL {std::uint8_t Pad[0x336];std::int8_t Fleet;std::int8_t Unit;std::uint8_t Pad338[0x68];std::uint8_t Dead;};static_assert(offsetof(Object_Flags_AAL,Fleet)==0x336);static_assert(offsetof(Object_Flags_AAL,Unit)==0x337);static_assert(offsetof(Object_Flags_AAL,Dead)==0x3a0);
void Free_Pointers_AAL(Pointer_Array_AAL& v){if(v.Data){if(v.Capacity&0x80000000){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Data);}else reimpl::call<void>(0x140769c94,v.Data,std::uint64_t{0});}}
Pointer_Array_AAL Empty_Pointers_AAL(){Pointer_Array_AAL v;engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);v.Data=nullptr;v.Count=0;v.Capacity=0;return v;}
struct Owner_Field_AAL {std::uint8_t Pad[0x28];void* Owner;};static_assert(offsetof(Owner_Field_AAL,Owner)==0x28);
void* Owner_AAL(void* b){return static_cast<Owner_Field_AAL*>(b)->Owner;}
struct Dword_Array_AAL {void* Vtable;std::uint32_t* Data;std::int32_t Count;std::uint32_t Capacity;};static_assert(offsetof(Dword_Array_AAL,Data)==8);static_assert(offsetof(Dword_Array_AAL,Count)==0x10);static_assert(offsetof(Dword_Array_AAL,Capacity)==0x14);
void Append_Dword_AAL(Dword_Array_AAL& v,std::uint32_t value){const auto cap=static_cast<std::int32_t>(v.Capacity<<1)>>1;if(cap<=v.Count)foundation::set_dword_vector_capacity(&v,static_cast<std::uint32_t>(cap+std::max(cap/10,10)),0,1);v.Data[v.Count]=value;++v.Count;}
struct Persistent_Record_AAL {std::uint8_t Pad[0x18];Dword_Array_AAL Units;};static_assert(offsetof(Persistent_Record_AAL,Units)==0x18);
struct Persistent_Insert_AAL {Persistent_Record_AAL* Node;std::uint64_t Inserted;};static_assert(sizeof(Persistent_Insert_AAL)==0x10);
struct Transfer_AAL {std::uint32_t Planet;std::int32_t To;std::int32_t From;std::uint8_t PadC[4];Dword_Array_AAL Units;std::uint8_t Pad28[0x28];std::uint8_t Combined;};static_assert(offsetof(Transfer_AAL,Planet)==0);static_assert(offsetof(Transfer_AAL,To)==4);static_assert(offsetof(Transfer_AAL,From)==8);static_assert(offsetof(Transfer_AAL,Units)==0x10);static_assert(offsetof(Transfer_AAL,Combined)==0x50);
struct Battle_Registry_AAL {std::uint8_t Pad[0x488];Transfer_AAL* Transfer;std::int32_t Count;std::uint8_t Pad494[4];std::uint8_t MapA[0x40];std::uint8_t MapB[0x40];void* Planet;std::uint64_t Snapshot[3];};static_assert(offsetof(Battle_Registry_AAL,Transfer)==0x488);static_assert(offsetof(Battle_Registry_AAL,Count)==0x490);static_assert(offsetof(Battle_Registry_AAL,MapA)==0x498);static_assert(offsetof(Battle_Registry_AAL,MapB)==0x4d8);static_assert(offsetof(Battle_Registry_AAL,Planet)==0x518);static_assert(offsetof(Battle_Registry_AAL,Snapshot)==0x520);
struct Production_Snapshot_AAL {std::uint8_t Pad[0x120];std::uint64_t Data[3];};static_assert(offsetof(Production_Snapshot_AAL,Data)==0x120);
Dword_Array_AAL* Persistent_Units_AAL(void* map,std::int32_t player){Persistent_Insert_AAL result;leaf::Insert_Persistent_Units_QP(map,&result,&player);return &result.Node->Units;}
}
namespace leaf {
namespace {
int Living_Squadron_Members_AAL(const GameObjectClass* object) {
 const auto* data=object->FleetData;
 if(!data||!data->Objects.Vector)return 0;
 int living=0;
 for(int i=0;i<data->Objects.Count();++i){
  const auto* member=data->Objects[i];
  if(member&&!(member->Flags3A0&2))++living;
 }
 return living;
}
}

std::int32_t Fill_Squadron_From_Donors_AAL(void* target,void* fleet,void** candidates,std::int32_t count){
 auto* object=static_cast<GameObjectClass*>(target);
 if(!object||!fleet||!object->FleetData||!object->FleetData->Type||(object->Flags3A0&2))return 0;
 const auto* type=object->FleetData->Type;
 const int expected=reinterpret_cast<const Fleet_Type_AAL*>(type)->Count;
 int living=Living_Squadron_Members_AAL(object);
 if(!living||living>=expected)return living;
 for(int j=0;j<count;++j){
  auto* other=static_cast<GameObjectClass*>(candidates[j]);
  if(!other||other==object||(other->Flags3A0&2)||other->OwnerIndex!=object->OwnerIndex||
     !other->FleetData||other->FleetData->Type!=type)continue;
  auto* donor=Interface_AAL(other,4);
  if(!donor||Owner_AAL(donor)!=other)continue;
  const auto available=other->FleetData->Objects.Count();
  if(available<=0||available>=expected)continue;
  // Removal deletes every duplicate entry. Recheck the shrinking list
  // and retire the candidate before the last removal can destroy it.
  for(int k=available-1;k>=0;--k){
   if(!other->FleetData||(other->Flags3A0&2))break;
   const auto& members=other->FleetData->Objects;
   if(!members.Vector||k>=members.Count())continue;
   auto* unit=members[k];
   if(!unit||(unit->Flags3A0&2)||unit->Unknown2B0!=other)continue;
   const bool last=std::all_of(members.Vector,members.Vector+members.Count(),[&](auto* item){return item==unit;});
   if(last)candidates[j]=nullptr;
   Remove_Fleet_Contained_Object_AAF(donor,other,unit);
   if(!unit->Unknown2B0)Attach_Team_Member_WE(fleet,object,unit);
   living=Living_Squadron_Members_AAL(object);
   if(living>=expected)return living;
   if(last)break;
  }
 }
 return living;
}

void Consolidate_Fleet_Squadrons_AAL(void* registry,std::uintptr_t unused,void* planet){
 (void)unused;
 if(!planet)return;
 auto* children=static_cast<Pointer_Array_AAL*>(::statics::Field_Subobject_Or_Null<0xb8,0xc0>(planet));
 if(!children||!children->Data)return;
 // Collect before transferring anything. A transfer can remove a squadron
 // from its fleet, so the fleet's iteration order must be captured first.
 std::vector<void*> candidates;
 for(int i=0;i<children->Count;++i){
  auto* root=static_cast<GameObjectClass*>(children->Data[i]);
  if(!root||(root->Flags3A0&2)||!root->FleetData)continue;
  const auto& members=root->FleetData->Objects;
  for(int j=0;members.Vector&&j<members.Count();++j){
   void* unit=members[j];
   if(!unit||(static_cast<Object_Flags_AAL*>(unit)->Dead&2)||static_cast<Object_Flags_AAL*>(unit)->Fleet==-1)continue;
   if(std::find(candidates.begin(),candidates.end(),unit)==candidates.end())candidates.push_back(unit);
  }
 }
 for(std::size_t i=0;i<candidates.size();++i){
  auto* squad=static_cast<GameObjectClass*>(candidates[i]);
  if(!squad||(squad->Flags3A0&2)||!squad->FleetData||!squad->FleetData->Type)continue;
  auto* fleet=Interface_AAL(squad,4);
  if(!fleet||Owner_AAL(fleet)!=squad)continue;
  auto* object=static_cast<Object_AAL*>(candidates[i]);
  const auto* type=reinterpret_cast<const Fleet_Type_AAL*>(squad->FleetData->Type);
  const int expected=type->Count;
  const bool trace=engine::application::Restoring_Byss_Battle();
  const int prior=trace?Living_Squadron_Members_AAL(squad):0;
  const auto living=Fill_Squadron_From_Donors_AAL(squad,fleet,candidates.data()+i+1,static_cast<int>(candidates.size()-i-1));
  if(trace)std::fprintf(stderr,"Fork retreat squadron: id=%u owner=%d before=%d living=%d expected=%d threshold=%.4f\n",
    static_cast<unsigned>(squad->Unknown50),squad->OwnerIndex,prior,living,expected,*engine::config::Game_Constants_Field<float,0x1171c>());
  if(!living||living>=expected)continue;
  // Preserve the native threshold, including the unordered replenish path.
  if(*engine::config::Game_Constants_Field<float,0x1171c>()>static_cast<float>(living)/static_cast<float>(expected)){
   Remove_Contained_Heroes_AAA(fleet,object);
   Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&object->Signals,0x25,0);
  }else if(type->Members){
   for(int k=0;k<expected-living;++k){
    void* unit=Create_Object_ZI(registry,type->Members[k].Type,object->Player,object->Position,object->Facing,1,0);
    if(unit)Attach_Team_Member_WE(fleet,object,unit);
   }
  }
 }
}
REIMPL_REPLACE(0x1402b4660,leaf::Consolidate_Fleet_Squadrons_AAL);
void Prepare_Persistent_Battle_Units_AAL(void* self,std::uint8_t humans_only,void* preferred_type){
 auto* registry=static_cast<Battle_Registry_AAL*>(self);if(registry->Count<1)return;
 reimpl::original<void(*)(void*)>(0x1404f2fb0)(registry->MapA);registry->Transfer->Combined=0;auto* transfer=registry->Transfer;
 auto* planet=static_cast<Object_AAL*>(::collision::Find_Object_By_Id(self,transfer->Planet));if(!planet)return;
 auto* attackers=static_cast<Pointer_Array_AAL*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(planet));auto* children=static_cast<Pointer_Array_AAL*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));if(!children||!attackers)return;
 auto* from=Player_AAL_At(transfer->From);
 if(from&&(!humans_only||from->Human)){auto* units=Persistent_Units_AAL(registry->MapA,transfer->From);for(std::int32_t i=0;i<attackers->Count;++i)Append_Dword_AAL(*units,static_cast<Object_AAL*>(attackers->Data[i])->Id);}
 auto* to=Player_AAL_At(transfer->To);
 if(to&&(!humans_only||to->Human)){
  auto* keep=Persistent_Units_AAL(registry->MapA,transfer->To);auto* remove=Persistent_Units_AAL(registry->MapB,transfer->To);
  // The containing fleet is the object's +0x2b0 link. The +0xb8 data
  // pack belongs to planets, and cannot identify the transport's fleet.
  auto parent_of=[](Object_AAL* unit)->void*{
   return reinterpret_cast<GameObjectClass*>(unit)->Unknown2B0;
  };
  auto detach=[&](Object_AAL* unit)->void*{
   auto* parent=parent_of(unit);
   auto* fleet=parent?Interface_AAL(parent,4):nullptr;
   if(fleet)Remove_Fleet_Contained_Object_AAF(fleet,Owner_AAL(fleet),unit);
   return fleet;
  };
  std::uint32_t selected=0x3fffff;Object_AAL* chosen=nullptr;bool combined=false;
  if(transfer->Units.Count>0){selected=Select_Preferred_Object_PR(self,&transfer->Units,preferred_type);chosen=static_cast<Object_AAL*>(::collision::Find_Object_By_Id(self,selected));
   if(chosen){auto* parent=parent_of(chosen);void* fleet=nullptr;
    // Signature from call sites 0x1402bc91f/9da/a4f/c27: RCX object, EDX interface 4/5; RAX read.
    if(parent&&static_cast<Object_Flags_AAL*>(parent)->Fleet!=-1){fleet=Interface_AAL(parent,4);
     if(fleet&&Selection_Matches_Masks_OW(fleet,Owner_AAL(fleet))&&reimpl::original<void*(*)(void*,void*)>(0x140432c50)(fleet,Owner_AAL(fleet))==planet){
      combined=true;registry->Transfer->Combined=1;transfer->Combined=1;
      for(std::int32_t i=0;i<transfer->Units.Count;++i){const auto id=transfer->Units.Data[i];Append_Dword_AAL(*keep,id);auto* unit=static_cast<Object_AAL*>(::collision::Find_Object_By_Id(self,id));if(!unit)continue;
       void* old_fleet=detach(unit);
       if(void* transport=Interface_AAL(unit,5)){if(!Attach_Unowned_Object_WI(transport,Owner_AAL(transport),planet)&&old_fleet)Attach_Team_Member_WE(old_fleet,Owner_AAL(old_fleet),unit);}
      }
     }
    }
    if(!combined){Append_Dword_AAL(*keep,selected);if(void* transport=Interface_AAL(chosen,5)){
     void* old_fleet=detach(chosen);
     if(!Attach_Unowned_Object_WI(transport,Owner_AAL(transport),planet)&&old_fleet)Attach_Team_Member_WE(old_fleet,Owner_AAL(old_fleet),chosen);
    }}
   }
  }
  if(combined)selected=0x3fffff;
  for(std::int32_t i=0;i<children->Count;++i){auto* child=static_cast<Object_AAL*>(children->Data[i]);if(Player_AAL_At(child->Player)!=to||static_cast<Object_Flags_AAL*>(static_cast<void*>(child))->Fleet==-1)continue;
   auto units=Empty_Pointers_AAL();Append_Contained_Objects_CF(child,&units,0);
   for(std::int32_t j=0;j<units.Count;++j){auto* unit=static_cast<Object_AAL*>(units.Data[j]);if(Player_AAL_At(unit->Player)!=to||static_cast<Object_Flags_AAL*>(static_cast<void*>(unit))->Unit==-1)continue;const auto id=unit->Id;
    if(combined){bool present=false;if(transfer->Units.Data)for(std::int32_t k=0;k<transfer->Units.Count;++k)if(transfer->Units.Data[k]==id){present=true;break;}if(present)continue;}
    else if(chosen&&id==selected)continue;Append_Dword_AAL(*remove,id);
   }
   engine::modes::Install_Vector_Table(&units,engine::modes::Vector_Kind::Object_Pointers);Free_Pointers_AAL(units);
  }
 }
 registry->Planet=planet;if((!humans_only||from->Human)&&planet->Production)std::memcpy(registry->Snapshot,static_cast<Production_Snapshot_AAL*>(planet->Production)->Data,sizeof registry->Snapshot);
}
REIMPL_REPLACE(0x1402bc6a0,leaf::Prepare_Persistent_Battle_Units_AAL);
}

#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
namespace {
struct Fleet_Journey_AAL {std::uint8_t Pad[0x10];Object_AAL** Members;std::int32_t Count;std::uint8_t Pad1c[0x24];void* Location;std::uint8_t Pad48[8];void* Destination;std::uint8_t Pad58[0xc];float BaseSpeed;float Speed;};
static_assert(offsetof(Fleet_Journey_AAL,Members)==0x10);static_assert(offsetof(Fleet_Journey_AAL,Count)==0x18);static_assert(offsetof(Fleet_Journey_AAL,Location)==0x40);static_assert(offsetof(Fleet_Journey_AAL,Destination)==0x50);static_assert(offsetof(Fleet_Journey_AAL,BaseSpeed)==0x64);static_assert(offsetof(Fleet_Journey_AAL,Speed)==0x68);
struct Journey_Object_AAL {std::uint8_t Pad[0x2a0];void* Model;std::uint8_t Pad2a8[8];Object_AAL* Location;void* Mode;};static_assert(offsetof(Journey_Object_AAL,Model)==0x2a0);static_assert(offsetof(Journey_Object_AAL,Location)==0x2b0);static_assert(offsetof(Journey_Object_AAL,Mode)==0x2b8);
struct Journey_Type_AAL {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x298];float SpeedFactor;std::uint8_t Pad3b4[0x5dc];std::int32_t Holds;};static_assert(offsetof(Journey_Type_AAL,Name)==0xf8);static_assert(offsetof(Journey_Type_AAL,SpeedFactor)==0x3b0);static_assert(offsetof(Journey_Type_AAL,Holds)==0x990);
struct Journey_Mode_AAL {std::uint8_t Pad[0x20];void* Rules;};static_assert(offsetof(Journey_Mode_AAL,Rules)==0x20);
struct Journey_Rules_AAL {std::uint8_t Pad[0x230];float Speed;};static_assert(offsetof(Journey_Rules_AAL,Speed)==0x230);
struct Piracy_Type_AAL {std::uint8_t Pad[0x235c];float Credits;};static_assert(offsetof(Piracy_Type_AAL,Credits)==0x235c);
struct Piracy_Account_AAL {std::uint8_t Pad[0x2a4];float Credits;};static_assert(offsetof(Piracy_Account_AAL,Credits)==0x2a4);
struct List_Entry_AAL {List_Entry_AAL* Next;List_Entry_AAL* Previous;void* Object;};static_assert(sizeof(List_Entry_AAL)==0x18);static_assert(offsetof(List_Entry_AAL,Next)==0);static_assert(offsetof(List_Entry_AAL,Previous)==8);static_assert(offsetof(List_Entry_AAL,Object)==0x10);
struct Empty_Tree_Node_AAL {void* Left;void* Parent;void* Right;std::uint16_t Flags;std::uint8_t Pad[0x16];};static_assert(sizeof(Empty_Tree_Node_AAL)==0x30);static_assert(offsetof(Empty_Tree_Node_AAL,Left)==0);static_assert(offsetof(Empty_Tree_Node_AAL,Parent)==8);static_assert(offsetof(Empty_Tree_Node_AAL,Right)==0x10);static_assert(offsetof(Empty_Tree_Node_AAL,Flags)==0x18);
}
namespace leaf {
std::uint32_t Start_Fleet_Journey_AAL(void* self,void* object,void* destination){
 auto* fleet_object=static_cast<Object_AAL*>(object);auto* journey=static_cast<Fleet_Journey_AAL*>(fleet_object->Fleet);
 if(engine::development::Background()&&engine::development::Environment("EAW_FORK_MOVE_FLEET")=="1"){std::fprintf(stderr,"Fork journey gates: id=%u location=%p destination=%p members=%d\n",fleet_object->Id,journey->Location,journey->Destination,journey->Count);std::fflush(stderr);}
 if(!journey->Location||journey->Destination)return 0;std::uint32_t success=0;
 if(journey->Location!=destination){
  auto* location=static_cast<Journey_Object_AAL*>(object)->Location;std::uint32_t holds=0;
  const auto members=journey->Count;for(std::int32_t i=0;i<members;++i){auto* member=journey->Members[i];if(static_cast<Object_Flags_AAL*>(static_cast<void*>(member))->Fleet==-1){const auto n=static_cast<Journey_Type_AAL*>(member->Type)->Holds;if(n>0)holds+=static_cast<std::uint32_t>(n);}}
  auto* head=static_cast<List_Entry_AAL*>(game_stl::Game_New(0x18));head->Next=head;head->Previous=head;
  struct Excluded_List_AAL {List_Entry_AAL* Head;std::uint64_t Count;};Excluded_List_AAL excluded{head,0};
  if(holds){
   // 0x140431d4f..d96 constructs two empty trees. Neither receives an insertion:
   // size A at rsp+0x60 and size B at rbp-0x80 stay zero. The simulation loop
   // exits at 0x140431da4, and only the two sentinel deallocations are reachable.
   auto make=[](){auto* n=static_cast<Empty_Tree_Node_AAL*>(game_stl::Game_New(0x30));n->Left=n;n->Parent=n;n->Right=n;n->Flags=0x101;return n;};
   auto* a=make();auto* b=make();reimpl::call<void>(0x140769c94,b,std::uint64_t{0x30});reimpl::call<void>(0x140769c94,a,std::uint64_t{0x30});
  }
  if(static_cast<std::uint32_t>(static_cast<Fleet_Journey_AAL*>(fleet_object->Fleet)->Count)>0){
   float speed=reimpl::original<float(*)(void*,void*,const void*)>(0x140431950)(self,object,&excluded);
   auto* player=Player_AAL_At(fleet_object->Player);auto* type=player?static_cast<Journey_Type_AAL*>(static_cast<void*>(player->Type)):nullptr;
   speed=speed*type->SpeedFactor;auto* mode=static_cast<Journey_Mode_AAL*>(static_cast<Journey_Object_AAL*>(object)->Mode);speed=speed*static_cast<Journey_Rules_AAL*>(mode->Rules)->Speed;
   static_cast<Fleet_Journey_AAL*>(fleet_object->Fleet)->BaseSpeed=speed;
   if(engine::development::Background()&&engine::development::Environment("EAW_FORK_MOVE_FLEET")=="1"){std::fprintf(stderr,"Fork journey speed: id=%u speed=%g faction_factor=%g rules_factor=%g\n",fleet_object->Id,double(speed),double(type->SpeedFactor),double(static_cast<Journey_Rules_AAL*>(mode->Rules)->Speed));std::fprintf(stderr,"Fork journey scale inputs: manager=%g definition=%g mode_time=%g mode=%p registry_mode=%p\n",double(*engine::modes::Manager_Field<float,0x98>()),double(engine::gameobject::Definition_Scale()),double(*reinterpret_cast<float*>(static_cast<char*>(mode->Rules)+0x234)),*engine::modes::Manager_Field<void*,0x38>(),mode->Rules);std::fflush(stderr);}
   if(speed>0.0f){player=Player_AAL_At(fleet_object->Player);void* options=player?player->Type:nullptr;
    const float modifier=Get_Object_Pair_Modifier_MC(object,options,location,destination);
    Debug_Printf("Fleet HS trade route speed factor (%s to %s) = %.2f\012",static_cast<Journey_Type_AAL*>(location->Type)->Name.c_str(),static_cast<Journey_Type_AAL*>(static_cast<Object_AAL*>(destination)->Type)->Name.c_str(),static_cast<double>(modifier));
    static_cast<Fleet_Journey_AAL*>(fleet_object->Fleet)->Speed=speed*modifier;Detach_Fleet_At_Planet_ZE(self,object,location);
    if(fleet_object->Fleet)static_cast<Fleet_Journey_AAL*>(fleet_object->Fleet)->Destination=destination;
    auto count=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);};
    for(std::int32_t i=0;i<count();++i)if(void* p=Player_AAL_At(i))Warn_Enemy_Fleet_YF(p,object,destination,1);
    if(Int32_2F4_Of_Sub_B8_Or_Minus1(location)==1){void* underworld=reimpl::original<void*(*)(void*)>(0x1402948d0)(::players::Primary_Field<void>());
     if(underworld&&Flag_Table_Is_Clear(underworld,fleet_object->Player)!=1&&Get_Object_Gate(object)!=1){
      auto pirates=Empty_Pointers_AAL();
      pirates.Capacity=0x80000000;
      Append_Contained_Objects_CF(static_cast<Behavior_Owner_AAL*>(self)->Owner,&pirates,0);
      const auto pirate_count=pirates.Count;
      float credits=0;
      for(std::int32_t i=0;i<pirate_count;++i){
       if(void* pirate=pirates.Data[i])
        credits+=static_cast<Piracy_Type_AAL*>(GameObject_Get_Effective_Type_OV(pirate))->Credits;
      }
      // The stack vector owns its pointer buffer, never the fleet members.
      engine::modes::Delete_Object_Pointers(&pirates,0);
      if(engine::development::Background()&&engine::development::Environment("EAW_FORK_CORELLIA_RESTORE")=="1"){
       std::fprintf(stderr,"Fork piracy departure: planet=%u fleet=%u members=%d credits=%.2f released=%u\n",
        location->Id,fleet_object->Id,pirate_count,credits,unsigned(!pirates.Data&&!pirates.Count));
       std::fflush(stderr);
      }
      // COMISS zero, credits; unordered follows the award path (JAE is false).
      if(!(0.0f>=credits)&&location->Production){auto* account=static_cast<Piracy_Account_AAL*>(location->Production);account->Credits=credits+account->Credits;
       auto* p=Player_AAL_At(fleet_object->Player);auto* name=p?static_cast<game_stl::String*>(static_cast<void*>(p->Type)):nullptr;
       Debug_Printf("Piracy: Underworld gaining %g credits via %s fleet leaving %s\012",static_cast<double>(credits),name->c_str(),static_cast<Journey_Type_AAL*>(location->Type)->Name.c_str());
      }
     }
    }
    success=1;
   }
  }
  head->Previous->Next=nullptr;for(auto* node=head->Next;node;){auto* next=node->Next;reimpl::call<void>(0x140769c94,node,std::uint64_t{0x18});node=next;}head->Previous=head;head->Next=nullptr;reimpl::call<void>(0x140769c94,head,std::uint64_t{0x18});
 }
 if(void* model=static_cast<Journey_Object_AAL*>(object)->Model){auto* p=Player_AAL_At(fleet_object->Player);float color[4];Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(p->Type,0)));float rgb[3]{color[0],color[1],color[2]};Set_Model_Color_WL(model,rgb,0);}
 return success;
}
REIMPL_REPLACE(0x140431c80,leaf::Start_Fleet_Journey_AAL);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
namespace {
struct Spawn_Data_AAL {std::uint8_t Pad[0x48];void* Type;std::int32_t State;std::uint8_t Pad54[0xc];std::uint64_t Timer;std::int32_t Index;std::uint8_t Pad6c[0xc];float (*Offsets)[3];std::uint8_t Pad80[0x10];std::int32_t OffsetIndex;std::uint8_t Pad94[0xc];Pointer_Array_AAL Spawned;std::uint8_t PadB8[4];std::uint8_t AttachToPlayer;};
static_assert(offsetof(Spawn_Data_AAL,Type)==0x48);static_assert(offsetof(Spawn_Data_AAL,State)==0x50);static_assert(offsetof(Spawn_Data_AAL,Timer)==0x60);static_assert(offsetof(Spawn_Data_AAL,Index)==0x68);static_assert(offsetof(Spawn_Data_AAL,Offsets)==0x78);static_assert(offsetof(Spawn_Data_AAL,OffsetIndex)==0x90);static_assert(offsetof(Spawn_Data_AAL,Spawned)==0xa0);static_assert(offsetof(Spawn_Data_AAL,AttachToPlayer)==0xbc);
struct Spawn_Owner_AAL {std::uint8_t Pad[0xc8];Spawn_Data_AAL* Data;};static_assert(offsetof(Spawn_Owner_AAL,Data)==0xc8);
struct Spawn_Type_AAL {std::uint8_t Pad[0x67];std::uint8_t Squadron;std::uint8_t Pad68[0x6c];std::uint8_t Mobile;std::uint8_t PadD5[0x883];Fleet_Type_Entry_AAL* Entries;std::int32_t Count;std::uint8_t Pad964[0xd24];std::uint32_t Range;std::uint8_t Pad168c[0x4d4];void* Transport;std::uint8_t Pad1b68[0x2dc];std::int32_t Batch;};
static_assert(offsetof(Spawn_Type_AAL,Squadron)==0x67);static_assert(offsetof(Spawn_Type_AAL,Mobile)==0xd4);static_assert(offsetof(Spawn_Type_AAL,Entries)==0x958);static_assert(offsetof(Spawn_Type_AAL,Count)==0x960);static_assert(offsetof(Spawn_Type_AAL,Range)==0x1688);static_assert(offsetof(Spawn_Type_AAL,Transport)==0x1b60);static_assert(offsetof(Spawn_Type_AAL,Batch)==0x1e44);
struct Spawn_Flag_AAL {std::uint8_t Pad[0x30];std::uint8_t Flag;};static_assert(offsetof(Spawn_Flag_AAL,Flag)==0x30);
struct Spawn_Sub_AAL {std::uint8_t Pad[0x38];std::uint8_t Flag;};static_assert(offsetof(Spawn_Sub_AAL,Flag)==0x38);
struct Spawn_Object_AAL {std::uint8_t Pad[0xb0];Spawn_Sub_AAL* Sub;std::uint8_t PadB8[0x293];std::int8_t InterfaceIndex;};static_assert(offsetof(Spawn_Object_AAL,Sub)==0xb0);static_assert(offsetof(Spawn_Object_AAL,InterfaceIndex)==0x34b);
struct Spawn_Interface_AAL {std::uint8_t Pad[0x40];std::uint64_t Target;std::uint32_t State;};static_assert(offsetof(Spawn_Interface_AAL,Target)==0x40);static_assert(offsetof(Spawn_Interface_AAL,State)==0x48);
struct Reference_Node_AAL {Reference_Node_AAL* Next;Reference_Node_AAL* Previous;void* Owner;void* Reference;};static_assert(offsetof(Reference_Node_AAL,Previous)==8);static_assert(offsetof(Reference_Node_AAL,Reference)==0x18);
// ReferenceListClass<GameObjectClass>, constructed at 0x140644524..563.
struct Spawn_List_AAL {void* Vtable;Reference_Node_AAL Sentinel;std::uint64_t Unknown;std::int32_t Count;std::int32_t Unique;std::int32_t Tag;std::uint32_t Padding;void* Tail;};static_assert(offsetof(Spawn_List_AAL,Sentinel)==8);static_assert(offsetof(Spawn_List_AAL,Unknown)==0x28);static_assert(offsetof(Spawn_List_AAL,Count)==0x30);static_assert(offsetof(Spawn_List_AAL,Unique)==0x34);static_assert(offsetof(Spawn_List_AAL,Tag)==0x38);static_assert(offsetof(Spawn_List_AAL,Tail)==0x40);static_assert(sizeof(Spawn_List_AAL)==0x48);
struct Spawn_Order_AAL {float Position[3];std::uint32_t Zero;std::uint32_t Fields[13];float Heading;std::uint32_t Flags;std::uint32_t More[6];};static_assert(offsetof(Spawn_Order_AAL,Heading)==0x48-4);static_assert(offsetof(Spawn_Order_AAL,Flags)==0x48);static_assert(sizeof(Spawn_Order_AAL)==0x64);
Spawn_Order_AAL Spawn_Order_Make_AAL(const float* position){Spawn_Order_AAL order{};std::memcpy(order.Position,position,12);auto* d=order.Fields;d[2]=0x5d5e0b6b;d[3]=0x5d5e0b6b;d[4]=0x5d5e0b6b;d[5]=1;order.Flags=0x20;order.More[0]=0x3f;order.More[2]=0x5d5e0b6b;order.More[5]=0x1000001;return order;}
Object_AAL* Reference_Object_AAL(void* reference){return reference?reinterpret_cast<Object_AAL*>(static_cast<std::uint8_t*>(reference)-0x18):nullptr;}
void Spawn_List_Clear_AAL(Spawn_List_AAL& list){gameobject::Install_Registry_Reference_List_Table(&list);while(list.Sentinel.Previous!=&list.Sentinel){if(!Reference_Object_AAL(list.Sentinel.Previous->Reference))break;void* scratch;void* reference=leaf::Take_First_Membership(&list,&scratch);if(auto* object=Reference_Object_AAL(reference)){
 // Signature from call sites 0x14064472e/90b: slot 1, RCX removed object only, result ignored.
 Slot_AAL<void(*)(void*)>(object,1)(object);}}leaf::Set_Generic_Multi_Linked_List_Vtable_RW(&list);}
void Clear_Spawn_Sub_AAL(Object_AAL* object){if(auto* sub=static_cast<Spawn_Object_AAL*>(static_cast<void*>(object))->Sub)sub->Flag=0;}
void Clear_Spawn_Interface_AAL(Object_AAL* object){if(static_cast<Spawn_Object_AAL*>(static_cast<void*>(object))->InterfaceIndex!=-1)if(auto* state=static_cast<Spawn_Interface_AAL*>(Interface_AAL(object,0x19))){state->Target=0;state->State=0;}}
void Lock_Spawn_AAL(Object_AAL* object){if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object)))leaf::Lock_Current_Orders_ZH(static_cast<Journey_Object_AAL*>(static_cast<void*>(object))->Location,1);leaf::Lock_Current_Orders_ZH(object,1);}
}
namespace leaf {
void Spawn_Deployment_Objects_AAL(void* self){
 auto owner=[&](){return static_cast<Object_AAL*>(Owner_AAL(self));};auto* data=static_cast<Spawn_Owner_AAL*>(static_cast<void*>(owner()))->Data;if(!data)return;
 auto mode=[](){return *engine::modes::Manager_Field<void*,0x38>();};
 // Signature from call site 0x14064437a: mode slot 68, RCX mode, EDX player, pointer result.
 void* controller=Slot_AAL<void*(*)(void*,std::int32_t)>(mode(),68)(mode(),owner()->Player);
 void* extra=*reinterpret_cast<void**>(static_cast<unsigned char*>(mode())+0x1f0);bool special=false;if(extra)special=static_cast<Spawn_Flag_AAL*>(*reinterpret_cast<void**>(static_cast<unsigned char*>(mode())+0x1f0))->Flag!=0;
 auto* type=static_cast<Spawn_Type_AAL*>(data->Type);Object_AAL* alternate=nullptr;
 if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())&&owner()->Controller!=0x3fffff){alternate=reimpl::original<Object_AAL*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),mode(),owner()->Controller);type=static_cast<Spawn_Type_AAL*>(GameObject_Get_Effective_Type_OV(alternate));}
 if(!type)return;const auto count=type->Count;if(data->Index>=count){Transfer_Objects_And_Notify_AAD(self,data);data->State=3;Change_Object_Animation_YF(owner(),0x2c,0,0,0,(0x1.266666p+0f),0,0,0,0);return;}
 auto* entry=static_cast<Spawn_Type_AAL*>(type->Entries[data->Index].Type);float zero[3]{};float orientation[3];Direction_To_Euler_BV(orientation,zero,data->Offsets[data->OffsetIndex]);
 auto position=[&](float* out){for(int k=0;k<3;++k)out[k]=owner()->Position[k]+data->Offsets[data->OffsetIndex][k];};
 auto connect=[&](Object_AAL* object){Dynamic_Vector_Add_Pointer(&data->Spawned,&object);Attach_Signal_If_Present_QP(statics::Signal_Generator(),&object->Signals,&static_cast<Modifier_Behavior_AAL*>(self)->Name,0x28);};
 if(entry->Squadron){const auto batch=std::min(std::min(count,type->Batch),count-data->Index);if(!data->OffsetIndex)std::memcpy(orientation,owner()->Facing,12);
  Spawn_List_AAL list{};gameobject::Install_Registry_Reference_List_Table(&list);list.Sentinel.Next=&list.Sentinel;list.Sentinel.Previous=&list.Sentinel;list.Unique=1;list.Tag=-999;
  for(std::int32_t i=0;i<batch;++i){auto* object=static_cast<Object_AAL*>(Create_Object_ZI(Registry_AAL(),type->Entries[data->Index+i].Type,owner()->Player,owner()->Position,orientation,1,0));if(!object){Spawn_List_Clear_AAL(list);return;}Update_Object_Transform_XK(object,1);Clear_Spawn_Interface_AAL(object);if(!controller||Inverted_Boolean_Calculation_QQ(controller)==1)Add_Mode_Timed_Modifier_UQ(object);Clear_Spawn_Sub_AAL(object);connect(object);
   // Signature from 0x140644669: slot 0, RCX object only, no result read.
   if(Attach_Intrusive_Membership_BP(&list,&object->Reference,1))Slot_AAL<void(*)(void*)>(object,0)(object);
   if(alternate)object->Controller=alternate->Id;if(data->AttachToPlayer)Attach_Player_Object_List_NM(Registry_AAL(),owner()->Player,object);
  }
  auto* team=static_cast<Object_AAL*>(Create_Team_From_List_ZL(Registry_AAL(),&list,type,0,nullptr));if(!team){Spawn_List_Clear_AAL(list);return;}Clear_Spawn_Sub_AAL(team);
  if(!special){float point[3];position(point);auto order=Spawn_Order_Make_AAL(point);Move_Object_List_ZL(Registry_AAL(),&list,order.Position,&order,0,0);for(auto* node=list.Sentinel.Previous;node!=&list.Sentinel;node=node->Previous)Lock_Spawn_AAL(Reference_Object_AAL(node->Reference));}
  data->Index+=batch;Spawn_List_Clear_AAL(list);
 }else{
  auto create=[&](void* t){return static_cast<Object_AAL*>(Create_Object_ZI(Registry_AAL(),t,owner()->Player,owner()->Position,orientation,1,0));};Object_AAL* object;
  if(!entry->Transport)object=create(entry);else{object=create(entry->Transport);if(!object)return;auto* child=create(entry);if(!child)return;auto* attachment=static_cast<Spawn_Flag_AAL*>(reimpl::original<void*(*)(void*)>(0x140390740)(object));if(!attachment)return;attachment->Flag=0;Attach_And_Detach_Object_RS(attachment,object,child,0);if(alternate)child->Controller=alternate->Id;}
  if(!object)return;Clear_Spawn_Sub_AAL(object);Update_Object_Transform_XK(object,1);Clear_Spawn_Interface_AAL(object);Add_Mode_Timed_Modifier_UQ(object);connect(object);if(alternate)object->Controller=alternate->Id;
  if(!special){void* move=Interface_AAL(object,1);bool fallback=!move;if(move){
   // Signature from 0x140644b44/b50: mode slot 28 returns EAX; locomotor slot 71 returns EAX, RCX only.
   auto player=mode()?Slot_AAL<std::int32_t(*)(void*)>(mode(),28)(mode()):*engine::modes::Manager_Field<std::int32_t,0x1c>();fallback=Slot_AAL<std::int32_t(*)(void*)>(move,71)(move)!=player||!static_cast<Spawn_Type_AAL*>(object->Type)->Mobile;}
   if(fallback){float point[3];position(point);Move_Object_And_Children_XN(object,point);Set_Object_Position_Pair(object,owner()->Facing);Lock_Current_Orders_ZH(object,1);}
   else{
    // Signature from 0x140644b7a: mode slot 69, RCX mode, pointer return.
    void* system=Slot_AAL<void*(*)(void*)>(mode(),69)(mode());void* coordinator=system?Create_Movement_Coordinator_UA(system):nullptr;
    if(coordinator&&Can_Move_Object_PU(system,object)){Remove_Object_From_Coordinators_NM(system,object);
     // Signature from 0x140644bb5: coordinator slot 3, RCX coordinator, RDX object, R8D zero.
     Slot_AAL<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,object,0);float point[3];position(point);auto order=Spawn_Order_Make_AAL(point);order.Flags=0;std::uint32_t out=0;void* finder=engine::modes::Land_Pathfinder();
     if(!reimpl::original<bool(*)(void*,const float*,void*,std::uint32_t,std::uint32_t*)>(0x1405a4c10)(finder,object->Position,&order,static_cast<Spawn_Type_AAL*>(object->Type)->Range,&out))std::memcpy(order.Position,object->Position,12);
     order.More[4]=1;order.Heading=owner()->Facing[2];order.Flags=0x20;Set_Movement_Destination_ZL(coordinator,&order);Lock_Spawn_AAL(object);
    }
   }
  }++data->Index;
 }
 ++data->OffsetIndex;float factor=1;if(controller){void* compare=engine::modifiers::Float_Greater_Table();void* combine=engine::modifiers::Float_Plus_Table();struct Modifiers_AAL {std::uint8_t Pad[0x2a8];std::uint8_t Values[1];};static_assert(offsetof(Modifiers_AAL,Values)==0x2a8);factor=Reduce_Float_Modifiers_OV(static_cast<Modifiers_AAL*>(controller)->Values,&combine,&compare)+1;}Set_Registry_Value_And_Scaled(&data->Timer,factor*2);
}
REIMPL_REPLACE(0x140644330,leaf::Spawn_Deployment_Objects_AAL);
}
