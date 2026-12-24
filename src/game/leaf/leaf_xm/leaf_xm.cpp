#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include <cmath>
#include <vector>
#include <algorithm>
#include "game/modes/collision_grid.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ge/membership_bridge.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/camera/random.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/terrain_loading.hpp"
#include "game/render/terrain_source_grid.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <intrin.h>
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <cstring>
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <bit>
#include <cstddef>
#include <cmath>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Terrain renderer ownership and shadow-source array, from 0x140133470.
struct Terrain { std::uint8_t Pad[0x10]; std::int32_t Width,Height; std::uint8_t Pad18[0xc0]; void* Renderer; std::uint8_t PadE0[0x50]; void** Shadows; std::int32_t ShadowCount; };
FIELD(Terrain,Width,0x10); FIELD(Terrain,Height,0x14); FIELD(Terrain,Renderer,0xd8); FIELD(Terrain,Shadows,0x130); FIELD(Terrain,ShadowCount,0x138);
// TheAIPlayerTypeManagerClass RTTI: 0x140879e68. Hash nodes own +0x30 values.
struct TypeNode { TypeNode* Next; std::uint8_t Pad[0x28]; void* Value; };
struct TypeManager { void* VTable; void* HashVtable; TypeNode* Head; };
FIELD(TypeNode,Next,0); FIELD(TypeNode,Value,0x30); FIELD(TypeManager,HashVtable,8); FIELD(TypeManager,Head,0x10);
// Scale behavior state: vector damp at +8, scalar damp at +0x40.
struct ScaleState { std::uint8_t Pad[8]; float VectorDamp[14]; float Scale,Target,Velocity; std::uint8_t Pad4c[4]; float Rate; std::int32_t Delay; std::uint8_t Initialized; };
FIELD(ScaleState,VectorDamp,8); FIELD(ScaleState,Scale,0x40); FIELD(ScaleState,Target,0x44); FIELD(ScaleState,Velocity,0x48); FIELD(ScaleState,Rate,0x50); FIELD(ScaleState,Delay,0x54); FIELD(ScaleState,Initialized,0x58);
struct ScaleObject { std::uint8_t Pad[0x240]; ScaleState* State; std::uint8_t Pad248[0x58]; void* Model; std::uint8_t Pad2a8[0x38]; void* Parent; };
FIELD(ScaleObject,State,0x240); FIELD(ScaleObject,Model,0x2a0); FIELD(ScaleObject,Parent,0x2e0);
struct FormationData { std::uint8_t Pad[0xe4]; std::int32_t Delay; std::uint8_t PadE8[4]; float Turn; };
FIELD(FormationData,Delay,0xe4); FIELD(FormationData,Turn,0xec);
struct FormationObject { void* VTable; std::uint8_t Pad[0xa0]; FormationData* Data; };
FIELD(FormationObject,Data,0xa8);
struct FormationBehavior { std::uint8_t Pad[0x28]; FormationObject* Object; };
FIELD(FormationBehavior,Object,0x28);
struct Path { std::uint8_t* First; std::uint8_t* Last; std::uint8_t Pad[0x20]; std::int32_t Kind; };
FIELD(Path,First,0); FIELD(Path,Last,8); FIELD(Path,Kind,0x30);
}
namespace leaf {
void Recreate_Terrain_Renderer_XM(void* self) {engine::graphics::Complete_Terrain_Load_With_Shared_Quality(self);}
REIMPL_REPLACE(0x140133470,leaf::Recreate_Terrain_Renderer_XM);
void* Destroy_AI_Player_Type_Manager_XM(void* self,std::uint32_t flags) {return engine::ai::Delete_Personality_Manager(self,flags);}
REIMPL_REPLACE(0x1404e99c0,leaf::Destroy_AI_Player_Type_Manager_XM);
std::uint32_t Update_Scale_Animation_XM(void* self,void* object) {
 auto* o=static_cast<ScaleObject*>(object); if(!o||!o->State) return 0x80650002;
 auto* s=o->State;
 // Signature from call site 0x140638132: RCX=this, RDX=object, slot 9.
 if(!s->Initialized) (*reinterpret_cast<void(***)(void*,void*)>(self))[9](self,object);
 if(s->Delay>0){--s->Delay;return 0x650000;}
 Smooth_Damp_Four_Components_CN(s->VectorDamp,*engine::simulation::Synchronizer_Field<float,0x24>());
 const float rate=s->Rate*2.0f, step=rate * *engine::simulation::Synchronizer_Field<float,0x24>();
 const float damping=1.0f/(((step*0.48f)*step+(step+1.0f))+((step*0.235f)*step)*step);
 const float difference=s->Scale-s->Target;
 const float delta=(difference*rate+s->Velocity)* *engine::simulation::Synchronizer_Field<float,0x24>();
 s->Scale=(delta+difference)*damping+s->Target; s->Velocity=(s->Velocity-delta*rate)*damping;
 if(!o->Parent) Update_Object_Transform_XK(object,0);
 else if(void* model=game::Get_Hierarchy_Model(o->Model)) {
  const float* matrix=static_cast<const float*>(::tiny::Field_Address<0x68>(model));
  float result[12]; for(int i=0;i<12;++i) result[i]=(i%4==3)?matrix[i]:matrix[i]*s->Scale;
  Set_Parent_Transform_RO(model,result);
 }
 return 0x650000;
}
REIMPL_REPLACE(0x140638100,leaf::Update_Scale_Animation_XM);
std::uintptr_t Set_Formation_Path_XM(void* self,void* input) {
 auto* object=static_cast<FormationBehavior*>(self)->Object; if(!object->Data)return 0;
 auto* path=static_cast<Path*>(input);
 if(path->Kind==1) {
  if(object->Data->Turn==0.0f&&object) {
   // Signature from call site 0x1405ad1ab: RCX receiver, EDX=0x16, slot 2.
   using Query=void*(*)(void*,std::uint32_t);
   if(void* team=(*reinterpret_cast<Query**>(object))[2](object,0x16)) {
    const auto count=collision::Interface_Member_Count(team);
    for(std::int32_t i=0;i<count;++i) {
     auto* member=static_cast<FormationObject*>(collision::Interface_Member_At(team,i));
     if(member&&member->Data) member->Data->Delay=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,*engine::config::Game_Constants_Field<std::int32_t,0x1538>());
    }
   }
  }
 } else if(static_cast<std::uint32_t>((path->Last-path->First)/0x34)>1) {
  auto* a=static_cast<float*>(Get_Entry_Clamped(input,0));auto* b=static_cast<float*>(Get_Entry_Clamped(input,1));
  float direction[2]={b[0]-a[0],b[1]-a[1]};const float length=std::sqrt(direction[0]*direction[0]+direction[1]*direction[1]);
  if(length>0){const float inverse=1.0f/length;direction[0]*=inverse;direction[1]=inverse*direction[1];}
  if(direction[1]*direction[1]+direction[0]*direction[0]>0) Orient_Formation_XK(self,0,direction);
 }
 return Set_Filtered_Locomotor_Path_UV(self,input);
}
REIMPL_REPLACE(0x1405ad140,leaf::Set_Formation_Path_XM);
}

namespace {
struct CursorObject { std::uint8_t Pad[0x78]; float Position[3]; };
FIELD(CursorObject,Position,0x78);
struct CursorOwner { std::uint8_t Pad[0x890]; CursorObject* Cursor; };
FIELD(CursorOwner,Cursor,0x890);
struct TacticalMode { void* VTable; std::uint8_t Pad[0x88]; void* Camera; };
FIELD(TacticalMode,Camera,0x90);
}
namespace leaf {
bool Project_Tactical_Cursor_XM(void* self,const float* pixel) {
 auto* o=static_cast<CursorOwner*>(self);if(!o->Cursor)return false;
 auto* mode=*engine::modes::Manager_Field<TacticalMode*,0x38>();std::int32_t kind;
 if(mode) {
  // Signature from call site 0x140040468: RCX mode; slot 28 returns EAX.
  kind=(*reinterpret_cast<std::int32_t(***)(void*)>(mode))[28](mode);
  mode=*engine::modes::Manager_Field<TacticalMode*,0x38>();
 }else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 const auto x=_mm_cvttss_si32(_mm_set_ss(pixel[0]));const auto y=_mm_cvttss_si32(_mm_set_ss(pixel[1]));
 float origin[3],direction[3],point[3],angles[4];
 if(kind==2) {
  Camera_Pixel_Ray_RY(mode->Camera,x,y,origin,direction);
  point[0]=((origin[0]+direction[0])-origin[0])/((direction[2]+origin[2])-origin[2])*(0.0f-origin[2])+origin[0];
  point[1]=((direction[1]+origin[1])-origin[1])/((direction[2]+origin[2])-origin[2])*(0.0f-origin[2])+origin[1];point[2]=0;
  Direction_To_Euler_BV(angles,o->Cursor->Position,point);Set_Object_Position_Pair(o->Cursor,angles);Update_Object_Transform_XK(o->Cursor,0);return true;
 }
 if(kind==1&&mode) {
  origin[0]=origin[1]=origin[2]=0;Screen_Terrain_Point_TA(mode,x,y,origin);origin[2]+=2.0f;
  Direction_To_Euler_BV(angles,o->Cursor->Position,origin);Set_Object_Position_Pair(o->Cursor,angles);Update_Object_Transform_XK(o->Cursor,0);
 }
 return false;
}
REIMPL_REPLACE(0x140040430,leaf::Project_Tactical_Cursor_XM);
}

namespace {
// Cinematic camera key, 84-byte stride verified in 0x140499ac0.
struct CameraKey { float Position[3]; float Orientation[3]; float Offset[3]; std::int32_t Time,Mode,Target,Secondary; std::uint32_t Flags; float Blend,Blend2,EaseIn,EaseOut,Extra; std::int32_t Limit; std::uint8_t Random,Relative,Flag52,Pad; };
FIELD(CameraKey,Position,0);FIELD(CameraKey,Orientation,0xc);FIELD(CameraKey,Offset,0x18);FIELD(CameraKey,Time,0x24);FIELD(CameraKey,Mode,0x28);FIELD(CameraKey,Target,0x2c);FIELD(CameraKey,Secondary,0x30);FIELD(CameraKey,Flags,0x34);FIELD(CameraKey,Blend,0x38);FIELD(CameraKey,Blend2,0x3c);FIELD(CameraKey,EaseIn,0x40);FIELD(CameraKey,EaseOut,0x44);FIELD(CameraKey,Extra,0x48);FIELD(CameraKey,Limit,0x4c);FIELD(CameraKey,Random,0x50);FIELD(CameraKey,Relative,0x51);FIELD(CameraKey,Flag52,0x52);static_assert(sizeof(CameraKey)==0x54);
struct CameraTrack { std::uint8_t Pad[0x14c]; std::uint32_t Timer[2]; std::uint32_t Elapsed; std::uint8_t Pad158[8]; void* Mode; std::uint8_t Pad168[0x10];float Near,Far;float Start[3],End[3],Direction[3];std::uint8_t Pad1a4[0x19]; std::uint8_t Tracking; std::uint8_t Pad1be[0xb2]; float Damping; std::uint8_t Pad274[0xa4]; void* SoundObject; std::int32_t ShakeTime,ShakeTarget,ShakeKind; };
FIELD(CameraTrack,Timer,0x14c);FIELD(CameraTrack,Elapsed,0x154);FIELD(CameraTrack,Mode,0x160);FIELD(CameraTrack,Tracking,0x1bd);FIELD(CameraTrack,Damping,0x270);FIELD(CameraTrack,SoundObject,0x318);FIELD(CameraTrack,ShakeTime,0x320);FIELD(CameraTrack,ShakeTarget,0x324);FIELD(CameraTrack,ShakeKind,0x328);
struct ModeRegistry { void* VTable;std::uint8_t Pad[0x10];void* Registry; };
FIELD(ModeRegistry,Registry,0x18);
struct CameraObject { std::uint8_t Pad[0x28]; void* BoundsVtable;std::uint8_t Pad30[0x20];std::int32_t Id,Pad54,Player;std::uint8_t Pad5c[0x23c];void* Type;void* Render;std::uint8_t Pad2a8[0xf8];std::uint8_t Flags; };
FIELD(CameraObject,BoundsVtable,0x28);FIELD(CameraObject,Id,0x50);FIELD(CameraObject,Player,0x58);FIELD(CameraObject,Type,0x298);FIELD(CameraObject,Render,0x2a0);FIELD(CameraObject,Flags,0x3a0);
struct ModelStatus {std::uint8_t Pad[0x30];std::uint8_t Flags;std::uint8_t Pad31[0x117];float Visibility;};
FIELD(ModelStatus,Flags,0x30);FIELD(ModelStatus,Visibility,0x148);
CameraKey Default_Key_XM(){CameraKey k{};k.Secondary=-1;k.Blend=0.5f;k.Limit=300;return k;}
void Set_Sound_Object_XM(CameraTrack* track,void* object){if(track->SoundObject!=object){if(track->SoundObject)leaf::Update_Cinematic_Movement_Sounds(track->SoundObject,0);track->SoundObject=object;leaf::Update_Cinematic_Movement_Sounds(object,1);}}
void Finish_Camera_XM(CameraTrack* t,float duration){leaf::Set_Registry_Value_And_Scaled(t->Timer,duration);t->Elapsed=0;leaf::Start_Modal_Transition_XL(engine::ui::Modal_State(),0.5f);leaf::Set_Tactical_Modal_Pause_XL(t,0);}
CameraObject* Lookup_Camera_Object_XM(void* mode,std::uint32_t id){return static_cast<CameraObject*>(collision::Find_Object_By_Id(mode?static_cast<ModeRegistry*>(mode)->Registry:nullptr,id));}
// Signature from call site 0x1404a1866: embedded bounds receiver RCX, slot 1.
const float* Object_Bounds_XM(CameraObject* o){using Fn=const float*(*)(void*);return (*reinterpret_cast<Fn**>(&o->BoundsVtable))[1](&o->BoundsVtable);}
std::int32_t Mode_Kind_XM(void* mode){using Fn=std::int32_t(*)(void*);return (*reinterpret_cast<Fn**>(mode))[28](mode);}
}
namespace leaf {
// Galactic flybys use seven-second legs. Build the full set of usable
// subjects before replacing a running track. A model can be absent while
// the galaxy is loading or when an object has no visible representation.
bool Start_Group_Track_XM(void* self,void* mode,void* const* objects,std::int32_t count) {
    if(!self || !mode || !objects || count<=0 || !static_cast<ModeRegistry*>(mode)->Registry) return false;
    const int rate=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    if(rate<=0 || rate>INT_MAX/21 || count>INT_MAX/(21*rate)) return false;
    struct Subject { CameraObject* Object; engine::graphics::Renderable_Bounds Box; float Radius; };
    std::vector<Subject> subjects;
    float low[3]{},high[3]{};
    for(int i=0;i<count;++i) {
        auto* object=static_cast<CameraObject*>(objects[i]);
        if(!object || !object->Render) continue;
        auto* model=static_cast<game::ModelHierarchyOwner*>(object->Render)->Model;
        if(!model) continue;
        engine::graphics::Renderable_Bounds box{};
        Update_Renderable_Bounds_OW(model,&box);
        bool valid=true;
        for(int axis=0;axis<3;++axis)
            if(!std::isfinite(box.Center[axis]) || !std::isfinite(box.Extent[axis]) || box.Extent[axis]<0) valid=false;
        const float radius=std::hypot(box.Extent[0],box.Extent[1],box.Extent[2]);
        if(!valid || !(radius>0) || !std::isfinite(radius)) continue;
        for(int axis=0;axis<3;++axis) {
            float a=box.Center[axis]-box.Extent[axis],b=box.Center[axis]+box.Extent[axis];
            low[axis]=subjects.empty()?a:std::min(low[axis],a);
            high[axis]=subjects.empty()?b:std::max(high[axis],b);
        }
        subjects.push_back({object,box,radius});
    }
    if(subjects.empty()) return false;
    float span=0.5f*std::hypot(high[0]-low[0],high[1]-low[1],high[2]-low[2]);
    if(!std::isfinite(span) || !(span>0)) return false;
    // Use only the camera stream. Leave the mode registry and simulation
    // random sequence unchanged when the player cycles the camera.
    auto draw=[](int a,int b){return foundation::random_integer(&engine::camera::Random_State(),a,b);};
    for(int i=1;i<static_cast<int>(subjects.size());++i)
        std::swap(subjects[i],subjects[draw(0,i)]);
    for(auto& subject:subjects) {
        if(gameobject::Has_Selection_Flag(reinterpret_cast<GameObjectClass*>(subject.Object))) {
            std::swap(subjects.front(),subject);
            break;
        }
    }
    auto* track=static_cast<CameraTrack*>(self);
    Reset_Camera_Track_PU(self);
    track->Mode=mode;
    const int leg=rate*7;
    int time=0;
    // Index zero is the anchor. For a single visible subject retain a
    // real flyby with enough clearance, instead of starting an empty timer.
    if(subjects.size()==1) span=subjects.front().Radius*10.0f;
    for(std::size_t i=subjects.size()>1?1:0;i<subjects.size();++i) {
        const auto& subject=subjects[i];
        const auto* center=subject.Box.Center;
        constexpr float rad=0.01745329252f;
        const float angle=draw(0,360)*rad, azimuth=angle+15*rad, elevation=draw(15,30)*rad;
        const float horizontal=std::cos(elevation)*span;
        const float delta[]={std::cos(azimuth)*horizontal,std::sin(azimuth)*horizontal,std::sin(elevation)*span};
        auto look=Default_Key_XM();
        look.Target=subject.Object->Id;
        look.EaseOut=look.Extra=0.25f;
        look.Time=time;
        Insert_Rotation_Key(self,&look);
        auto position=Default_Key_XM();
        position.Target=-1;
        position.Time=time;
        position.EaseOut=position.Extra=0.5f;
        for(int axis=0;axis<3;++axis) position.Position[axis]=center[axis]+delta[axis];
        Insert_Position_Key(self,&position);
        position.Time+=leg;
        position.EaseOut=position.Extra=0;
        position.Position[0]=center[0]+std::cos(angle)*subject.Radius*5;
        position.Position[1]=center[1]+std::sin(angle)*subject.Radius*5;
        position.Position[2]=center[2];
        Insert_Position_Key(self,&position);
        position.Time+=leg;
        for(int axis=0;axis<3;++axis) position.Position[axis]=center[axis]-delta[axis];
        Insert_Position_Key(self,&position);
        look.Time=position.Time;
        Insert_Rotation_Key(self,&look);
        time+=3*leg;
        span=-span;
    }
    Finish_Camera_XM(track,static_cast<float>(time)/rate);
    track->Damping=0;
    track->Tracking=0;
    return true;
}
bool Set_Object_Camera_Tracks_XM(void* self,void* mode,void* object){
 if(!mode||!object)return false;auto* t=static_cast<CameraTrack*>(self);auto* o=static_cast<CameraObject*>(object);
 Reset_Camera_Track_PU(self);t->Mode=mode;auto key=Default_Key_XM();key.Target=o->Id;key.Mode=2;key.Relative=1;Insert_Rotation_Key(self,&key);
 auto position=key;position.Offset[1]=-2000.0f;position.Offset[2]=2000.0f;Insert_Position_Key(self,&position);
 position=key;position.Offset[1]=-2000.0f;position.Offset[2]=2000.0f;position.Time=60;position.Mode=3;position.EaseOut=0.5f;position.Extra=0.5f;position.Limit=1000;Insert_Position_Key(self,&position);
 Set_Registry_Value_And_Scaled(t->Timer,10.0f);t->Tracking=0;if(t->SoundObject){Update_Cinematic_Movement_Sounds(t->SoundObject,0);t->SoundObject=nullptr;}
 t->Elapsed=0;Start_Modal_Transition_XL(engine::ui::Modal_State(),0.5f);Set_Tactical_Modal_Pause_XL(self,0);return true;
}
REIMPL_REPLACE(0x14049f000,leaf::Set_Object_Camera_Tracks_XM);
bool Set_Two_Object_Camera_XM(void* self,void* mode,std::uint32_t object_id,std::uint32_t selector,std::uint32_t target_id){
 auto* t=static_cast<CameraTrack*>(self);Reset_Camera_Track_PU(self);t->Mode=mode;if(mode&&!static_cast<ModeRegistry*>(mode)->Registry)return false;
 auto* target=Lookup_Camera_Object_XM(mode,target_id);if(!target)return false;
 if(Check_Mode_Grid_Points_PC(mode,Current_Pointer_Field_4C(::players::Primary_Field<void>()),target,0))return false;
 if(target->Render&&game::Get_Hierarchy_Model(target->Render)){
  auto* model=static_cast<ModelStatus*>(game::Get_Hierarchy_Model(target->Render));
  if(engine::graphics::Refresh_Renderable_Parent_Flag(model)||(model->Flags&0xd)||0.75f>model->Visibility)return false;
 }
 auto* object=Lookup_Camera_Object_XM(mode,object_id);if(!object)return false;
 if(!reimpl::original<void*(*)(void*,std::uint32_t)>(0x140396cb0)(object,selector))return false;
 auto rotation=Default_Key_XM();const auto time=foundation::random_integer((&engine::camera::Random_State()),120,180);
 auto position=Default_Key_XM();position.Offset[2]=200.0f;position.Mode=2;position.Target=static_cast<std::int32_t>(object_id);position.Secondary=static_cast<std::int32_t>(selector);Insert_Position_Key(self,&position);
 rotation.Mode=2;rotation.Target=static_cast<std::int32_t>(target_id);Insert_Rotation_Key(self,&rotation);
 t->ShakeKind=foundation::random_integer((&engine::camera::Random_State()),0,2);
 if(t->ShakeKind==0){t->ShakeTime=0;t->ShakeTarget=-1;}else if(t->ShakeKind==1){t->ShakeTarget=static_cast<std::int32_t>(target_id);t->ShakeTime=time/2;}else if(t->ShakeKind==2){t->ShakeTarget=static_cast<std::int32_t>(target_id);t->ShakeTime=time/2-5;}
 Set_Registry_Value_And_Scaled(t->Timer,static_cast<float>(time)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));t->Elapsed=0;Set_Tactical_Modal_Pause_XL(self,0);Restart_Camera_Shake_PN(self,time*2);Set_Sound_Object_XM(t,object);t->Damping=0.9f;return true;
}
REIMPL_REPLACE(0x1404a47d0,leaf::Set_Two_Object_Camera_XM);
bool Set_Random_Object_Orbit_XM(void* self,void* mode,std::uint32_t id){
 auto* t=static_cast<CameraTrack*>(self);Reset_Camera_Track_PU(self);t->Mode=mode;if(mode&&!static_cast<ModeRegistry*>(mode)->Registry)return false;
 auto* object=Lookup_Camera_Object_XM(mode,id);if(!object)return false;
 const auto* bounds=Object_Bounds_XM(object);const float ex=bounds[3],ey=bounds[4],ez=bounds[5];
 const float yaw=foundation::random_range((&engine::camera::Random_State()),0,360)*0.017453292f;
 float pitch=foundation::random_range((&engine::camera::Random_State()),20,45)*0.017453292f;
 if(Mode_Kind_XM(t->Mode)==2&&foundation::random_integer((&engine::camera::Random_State()),0,1))pitch=-pitch;
 const float sp=std::sin(pitch),sy=std::sin(yaw),cp=std::cos(pitch),cy=std::cos(yaw),cp2=std::cos(pitch);
 const float radius=std::sqrt(ey*ey+ex*ex+ez*ez);const float distance=foundation::random_range((&engine::camera::Random_State()),radius*2.0f,radius*4.0f);
 auto key=Default_Key_XM();for(int i=0;i<3;++i)key.Position[i]=bounds[i];key.Target=-1;key.Mode=2;Insert_Rotation_Key(self,&key);
 auto position=key;position.Position[0]=cp2*cy*distance+bounds[0];position.Position[1]=cp*sy*distance+bounds[1];position.Position[2]=sp*distance+bounds[2];Insert_Position_Key(self,&position);
 Finish_Camera_XM(t,60.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));Set_Sound_Object_XM(t,object);Restart_Camera_Shake_PN(self,60);return true;
}
REIMPL_REPLACE(0x1404a17c0,leaf::Set_Random_Object_Orbit_XM);
}

namespace leaf {
bool Set_Selected_Object_Camera_XM(void* self,void* mode,void* selection){
 auto* t=static_cast<CameraTrack*>(self);Reset_Camera_Track_PU(self);game_stl::Vector<CameraObject*> objects{};
 // Signature from call site 0x1404a4af5: RCX selection, RDX output vector, slot 6.
 using Collect=std::uintptr_t(*)(void*,void*);(*reinterpret_cast<Collect**>(selection))[6](selection,&objects);
 bool result=false;
 for(auto** current=objects.First;current!=objects.Last;++current){auto* o=*current;if((o->Flags&2)||Current_Pointer_Field_4C(::players::Primary_Field<void>())!=o->Player)continue;
 if(o){Reset_Camera_Track_PU(self);t->Mode=mode;const auto id=o->Id;const auto* box=Object_Bounds_XM(o);
 float extent=((box[4]+box[3]+box[5])/3.0f)*7.5f;
 float distance;if(Mode_Kind_XM(mode)==2){distance=250;if(distance<=extent){distance=1000;if(extent<=distance)distance=extent;}}else{distance=125;if(distance<=extent){distance=500;if(extent<=distance)distance=extent;}}
 auto rotation=Default_Key_XM();rotation.Target=id;
 auto key=Default_Key_XM();key.Offset[1]=distance;key.Offset[2]=distance*0.67f;key.Mode=2;key.Target=id;Insert_Position_Key(self,&key);
 rotation.Limit=600;rotation.Random=foundation::random_integer((&engine::camera::Random_State()),0,1)!=0;
 key=Default_Key_XM();key.Offset[1]=distance;key.Offset[2]=distance*0.67f;key.Time=45;key.Mode=3;key.Target=id;key.Limit=600;key.Random=rotation.Random;Insert_Position_Key(self,&key);
 rotation.Mode=2;Insert_Rotation_Key(self,&rotation);
 Finish_Camera_XM(t,1073741824.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));Restart_Camera_Shake_PN(self,0x3fffffff);Set_Sound_Object_XM(t,o);result=true;
 }break;
 }
 if(objects.First)game_stl::Deallocate_Bytes(objects.First,static_cast<std::uint64_t>(objects.End-objects.First)*8);
 return result;
}
REIMPL_REPLACE(0x1404a4ac0,leaf::Set_Selected_Object_Camera_XM);
bool Set_Object_Flyby_Camera_XM(void* self,void* mode,std::uint32_t id){
 auto* t=static_cast<CameraTrack*>(self);Reset_Camera_Track_PU(self);t->Mode=mode;if(mode&&!static_cast<ModeRegistry*>(mode)->Registry)return false;
 auto* o=Lookup_Camera_Object_XM(mode,id);if(!o||!o->Render)return false;
 const float* box=Object_Bounds_XM(o);const float ex=box[3],ey=box[4],ez=box[5];
 const auto duration=foundation::random_integer((&engine::camera::Random_State()),120,150);
 const float multiplier=static_cast<float>(foundation::random_integer((&engine::camera::Random_State()),30,40))/20.0f;
 const auto side=foundation::random_integer((&engine::camera::Random_State()),0,1)?1:-1;
 // Signature from call site: RCX render, slot 7 returns the 3x4 transform.
 using Matrix=const float*(*)(void*);const float* m=(*reinterpret_cast<Matrix**>(o->Render))[7](o->Render);
 float matrix[12];for(int i=0;i<12;++i)matrix[i]=m[i];
 auto key=Default_Key_XM();key.Target=-1;key.EaseOut=0.25f;
 for(int i=0;i<3;++i)key.Position[i]=matrix[i*4+1]*(ey*2.0f)+(static_cast<float>(side*2)*ex)*matrix[i*4]+matrix[i*4+2]*((multiplier*2.0f)*ez)+matrix[i*4+3];
 Insert_Position_Key(self,&key);
 float endpoint[3];for(int i=0;i<3;++i)endpoint[i]=matrix[i*4+1]*(ey*2.0f)+(static_cast<float>(side)*ex)*matrix[i*4]+matrix[i*4+2]*(multiplier*ez)+matrix[i*4+3];
 key=Default_Key_XM();for(int i=0;i<3;++i)key.Position[i]=endpoint[i];key.Time=duration;key.Target=-1;key.Extra=0.25f;Insert_Position_Key(self,&key);
 auto rotation=Default_Key_XM();for(int i=0;i<3;++i)rotation.Position[i]=endpoint[i];rotation.Offset[2]=(multiplier*0.25f)*ez;rotation.Target=static_cast<std::int32_t>(id);rotation.EaseOut=0.25f;Insert_Rotation_Key(self,&rotation);
 rotation.Offset[0]=0;rotation.Offset[1]=ey*-2.0f;rotation.Offset[2]=(multiplier*0.1f)*ez;rotation.Time=duration;rotation.EaseOut=0;rotation.Extra=0.25f;Insert_Rotation_Key(self,&rotation);
 Finish_Camera_XM(t,static_cast<float>(duration)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));Restart_Camera_Shake_PN(self,duration);t->Tracking=1;Set_Sound_Object_XM(t,o);return true;
}
REIMPL_REPLACE(0x1404a4e30,leaf::Set_Object_Flyby_Camera_XM);
}

namespace {
struct WidgetNode { WidgetNode* Left; WidgetNode* Parent; WidgetNode* Right; std::uint8_t Color,Nil;std::uint8_t Pad[6];std::uint32_t Hash;std::uint8_t Pad24[4];void* Widget; };
FIELD(WidgetNode,Left,0);FIELD(WidgetNode,Parent,8);FIELD(WidgetNode,Right,0x10);FIELD(WidgetNode,Nil,0x19);FIELD(WidgetNode,Hash,0x20);FIELD(WidgetNode,Widget,0x28);
struct Widget { void* VTable;std::uint8_t Pad[0x20];Widget* Parent;std::uint8_t Pad30[0x78];std::int32_t Kind;};
FIELD(Widget,Parent,0x28);FIELD(Widget,Kind,0xa8);
struct WidgetOwner {std::uint8_t Pad[0x640];WidgetNode* Head;std::uint8_t Pad648[0x1ae4];float Pixel[2];std::uint8_t Pad2134[0x55];std::uint8_t Disabled;std::uint8_t Pad218a[0x16];void* Selected;std::uint8_t Pad21a8[0x4f1];std::uint8_t Blocked;};
FIELD(WidgetOwner,Head,0x640);FIELD(WidgetOwner,Pixel,0x212c);FIELD(WidgetOwner,Disabled,0x2189);FIELD(WidgetOwner,Selected,0x21a0);FIELD(WidgetOwner,Blocked,0x2699);
}
namespace leaf {
void* Select_Named_Fleet_Widget_XM(void* self,const char* name){
 auto* o=static_cast<WidgetOwner*>(self);if(o->Blocked)return nullptr;Widget* widget=nullptr;
 if(name){const auto hash=crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);auto* best=o->Head;auto* node=best->Parent;
 while(!node->Nil){if(node->Hash<hash)node=node->Right;else{best=node;node=node->Left;}}
 if(!best->Nil&&best->Hash<=hash&&best!=o->Head)widget=static_cast<Widget*>(best->Widget);
 }
 game_stl::String key{},value{};game_stl::Construct_Empty(&key);game_stl::Construct_Empty(&value);
 leaf::Assign_String_TA(&key,name,std::strlen(name));
 if(!widget||!Story_Event_Allowed_CF(engine::tutorial::Field<void>(0x0),1,&key,&value)){
  widget=reinterpret_cast<Widget*>(leaf_c::Global_Table72_Value(0x27c));o->Selected=widget;
 }else if(!o->Disabled&&Can_Combine_Fleet_Components_XK(self,widget)){
  if(widget->Parent)widget=widget->Parent;
  if(!leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(widget))||!reimpl::original<std::uint8_t(*)(void*)>(0x14034ce90)(widget)){
   // Signature from call site 0x1402faffb: RCX widget, RDX pixel, slot 62.
   using Select=void(*)(void*,const float*);(*reinterpret_cast<Select**>(widget))[62](widget,o->Pixel);o->Selected=widget;
  }
  if(widget->Kind==0x4d||widget->Kind==0x2c2)if(void* picked=Pick_Fleet_Widget_SW(self,o->Pixel)){
   using Select=void(*)(void*,const float*);(*reinterpret_cast<Select**>(picked))[62](picked,o->Pixel);o->Selected=picked;widget=static_cast<Widget*>(picked);
  }
 }
 game_stl::Tidy(&value);game_stl::Tidy(&key);return widget;
}
REIMPL_REPLACE(0x1402fae90,leaf::Select_Named_Fleet_Widget_XM);
}

namespace {
struct AttachedType {std::uint8_t Pad[0x86];std::uint8_t Flags;};FIELD(AttachedType,Flags,0x86);
struct AttachedModel {std::uint8_t Pad[0x32];std::uint8_t Flags;};FIELD(AttachedModel,Flags,0x32);
struct AttachedObject {std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x214];AttachedType* Type;void* Model;std::uint8_t Pad2a8[0x10];void* Set;std::uint8_t Pad2c0[0x20];AttachedObject* Parent;std::uint8_t Pad2e8[8];std::int32_t Index;std::uint8_t Pad2f4[4];void* ParentModel;std::uint8_t Pad300[0x9e];std::uint8_t InSet;};
FIELD(AttachedObject,Position,0x78);FIELD(AttachedObject,Type,0x298);FIELD(AttachedObject,Model,0x2a0);FIELD(AttachedObject,Set,0x2b8);FIELD(AttachedObject,Parent,0x2e0);FIELD(AttachedObject,Index,0x2f0);FIELD(AttachedObject,ParentModel,0x2f8);FIELD(AttachedObject,InSet,0x39e);
}
namespace leaf {
void Detach_Object_Preserving_Transform_XM(void* self){
 auto* o=static_cast<AttachedObject*>(self);if(!o->Parent)return;
 float matrix[12];alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(o->Parent->Model),o->Index,matrix);Remove_Attached_Model_PT(self);o->Parent=nullptr;o->Index=0;
 void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(self));
 if(scene&&o->Model){auto* model=reinterpret_cast<AttachedModel*>(tiny::Get_Qword_Field<0x48>(o->Model));if(model)model->Flags^=(o->Type->Flags^model->Flags)&1;
  bool same=false;if(o->Parent)same=GameObjectClass_Get_Render_Scene_OZ(o->Parent)==GameObjectClass_Get_Render_Scene_OZ(self);
  if(same){if(o->Parent->Model){o->ParentModel=game::Get_Hierarchy_Model(o->Parent->Model);if(o->ParentModel)Attach_Indexed_Object_UA(o->ParentModel,reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(o->Model)),o->Index);}}
  else{
   // Signature from call site 0x140392287: RCX render scene, RDX model, slot 5.
   using Add=void(*)(void*,void*);(*reinterpret_cast<Add**>(scene))[5](scene,o->Model);
   if(o->Parent&&!o->InSet){Add_Item_To_Set_E8(o->Set,self);o->InSet=1;}
  }
 }
 if(o->Model&&game::Get_Hierarchy_Model(o->Model))Bake_Relative_Transform_RG(game::Get_Hierarchy_Model(o->Model));
 const float translation[3]={matrix[3],matrix[7],matrix[11]};Rotate_Matrix_Z_BP(matrix,-1.5707963705062866f);
 const float direction[3]={(matrix[1]*0.0f+matrix[0])+matrix[2]*0.0f,(matrix[5]*0.0f+matrix[4])+matrix[6]*0.0f,(matrix[9]*0.0f+matrix[8])+matrix[10]*0.0f};const float zero[3]={};float result[3];
 Set_Object_Position_Pair(self,static_cast<float*>(Direction_To_Euler_BV(result,zero,direction)));for(int i=0;i<3;++i)o->Position[i]=translation[i];Update_Object_Transform_XK(self,1);
}
REIMPL_REPLACE(0x140392160,leaf::Detach_Object_Preserving_Transform_XM);
}

namespace {
struct DialogEntry {std::int32_t Id;std::uint8_t Pad[4];game_stl::String Name;void* Context;std::uint32_t Position;std::uint8_t Flag;std::uint8_t Pad35[3];float Scale;std::uint8_t Pad3c[4];};
FIELD(DialogEntry,Id,0);FIELD(DialogEntry,Name,8);FIELD(DialogEntry,Context,0x28);FIELD(DialogEntry,Position,0x30);FIELD(DialogEntry,Flag,0x34);FIELD(DialogEntry,Scale,0x38);static_assert(sizeof(DialogEntry)==0x40);
struct Dialog {std::int32_t Id;std::uint8_t Pad[4];game_stl::String Name;std::uint8_t Pad28[0xc0];void* Context;std::uint8_t Flag;std::uint8_t PadF1[0xf];float Scale;std::uint32_t Position;};
FIELD(Dialog,Id,0);FIELD(Dialog,Name,8);FIELD(Dialog,Context,0xe8);FIELD(Dialog,Flag,0xf0);FIELD(Dialog,Scale,0x100);FIELD(Dialog,Position,0x104);
struct DialogNode {DialogNode* Next;DialogNode* Previous;Dialog* Value;};FIELD(DialogNode,Next,0);FIELD(DialogNode,Value,0x10);
struct DialogOwner {std::uint8_t Enabled;std::uint8_t Pad[7];std::string Source,Defines,Textures;std::uint64_t SourceTime,TextureTime;std::uint8_t Pad78[0x18];DialogNode* Head;std::uint32_t Count;std::uint8_t Pad9c[0x125c];std::uint64_t Context;};
FIELD(DialogOwner,Enabled,0);FIELD(DialogOwner,Source,8);FIELD(DialogOwner,Defines,0x28);FIELD(DialogOwner,Textures,0x48);FIELD(DialogOwner,SourceTime,0x68);FIELD(DialogOwner,TextureTime,0x70);FIELD(DialogOwner,Head,0x90);FIELD(DialogOwner,Count,0x98);FIELD(DialogOwner,Context,0x12f8);
}
namespace leaf {
bool Reload_Changed_GUI_XM(void* self){
 auto* o=static_cast<DialogOwner*>(self);FileClass source(o->Source);if(!source.FileClass::Open(0,false))return false;
 const auto source_time=source.FileClass::Get_Date_Time();source.FileClass::Close();FileClass textures(o->Textures);if(!textures.FileClass::Open(0,false))return false;
 const auto texture_time=textures.FileClass::Get_Date_Time();textures.FileClass::Close();if((source_time<=o->SourceTime&&texture_time<=o->TextureTime)||!o->Enabled)return false;
 game_stl::String source_name,defines_name,textures_name;
 leaf::Copy_String_Construct(&source_name,&o->Source);
 leaf::Copy_String_Construct(&defines_name,&o->Defines);
 leaf::Copy_String_Construct(&textures_name,&o->Textures);
 const auto count=o->Count;game_stl::Vector<DialogEntry> saved{};
 if(count)for(auto* n=o->Head->Next;n!=o->Head;n=n->Next){DialogEntry entry;entry.Id=n->Value->Id;game_stl::Construct_Empty(&entry.Name);
 leaf::Assign_String_TA(&entry.Name,n->Value->Name.c_str(),n->Value->Name.Size);entry.Context=n->Value->Context;entry.Position=n->Value->Position;entry.Flag=n->Value->Flag;entry.Scale=n->Value->Scale;
 if(saved.Last==saved.End)Insert_Named64_SH(&saved,saved.Last,&entry);
 else{saved.Last->Id=entry.Id;leaf::Copy_String_Construct(&saved.Last->Name,&entry.Name);saved.Last->Context=entry.Context;saved.Last->Position=entry.Position;saved.Last->Flag=entry.Flag;saved.Last->Scale=entry.Scale;++saved.Last;}
 game_stl::Tidy(&entry.Name);
 }
 Clear_Raster_Dialogs_SV(self);const auto result=static_cast<std::uint8_t>(Load_GUI_Definition_XK(self,source_name.c_str(),defines_name.c_str(),textures_name.c_str(),1,o->Context));
 for(std::uint32_t i=0;i<count;++i){auto& entry=saved.First[i];Create_Named_Dialog_UZ(self,&entry.Name,entry.Context,entry.Position,entry.Flag,entry.Scale,1);}
 if(saved.First){for(auto* entry=saved.First;entry!=saved.Last;++entry)foundation::Destroy_Value_String8(entry);game_stl::Deallocate_Bytes(saved.First,static_cast<std::uint64_t>(saved.End-saved.First)*sizeof(DialogEntry));}
 game_stl::Tidy(&textures_name);game_stl::Tidy(&defines_name);game_stl::Tidy(&source_name);return result!=0;
}
REIMPL_REPLACE(0x1401c1f40,leaf::Reload_Changed_GUI_XM);
}

namespace {
struct CameraType {std::uint8_t Pad[0xf8];game_stl::String Name;};FIELD(CameraType,Name,0xf8);
}
namespace leaf {
bool Set_Object_Sweep_Camera_XM(void* self,void* mode,std::uint32_t id){
 auto* t=static_cast<CameraTrack*>(self);Reset_Camera_Track_PU(self);t->Mode=mode;if(mode&&!static_cast<ModeRegistry*>(mode)->Registry)return false;
 auto* o=Lookup_Camera_Object_XM(mode,id);if(!o||!o->Render)return false;
 // Signature from call site: RCX render, RDX 24-byte bounds output, slot 12.
 float box[6];using Bounds=void(*)(void*,float*);(*reinterpret_cast<Bounds**>(o->Render))[12](o->Render,box);
 const float size=std::sqrt(box[3]*box[3]+box[4]*box[4]+box[5]*box[5]);const auto rate=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
 float amount=0;if(size>30.0f){if(size<500.0f){const float x=(size-30.0f)/470.0f;amount=((3.0f-x*2.0f)*x)*x;}else amount=1;}
 const float side=foundation::random_integer((&engine::camera::Random_State()),0,1)?-1.0f:1.0f;
 // Signature from call site: RCX render, slot 7 returns transform.
 using Matrix=const float*(*)(void*);const float* transform=(*reinterpret_cast<Matrix**>(o->Render))[7](o->Render);float m[12];for(int i=0;i<12;++i)m[i]=transform[i];
 auto rotation=Default_Key_XM();rotation.Target=static_cast<std::int32_t>(id);
 const bool alternate=foundation::random_integer((&engine::camera::Random_State()),0,1)==0;
 std::int32_t duration;
 if(alternate&&_stricmp(static_cast<CameraType*>(o->Type)->Name.c_str(),"Nebulon_B_Frigate")!=0&&_stricmp(static_cast<CameraType*>(o->Type)->Name.c_str(),"Alliance_Assault_Frigate")!=0&&Mode_Kind_XM(t->Mode)==2){
  auto key=Default_Key_XM();key.Offset[1]=box[4]*-0.6f;key.Offset[2]=-box[5];key.Target=static_cast<std::int32_t>(id);key.EaseOut=0.1f;
  duration=_mm_cvttss_si32(_mm_set_ss(((amount+1.0f)*8.0f)*static_cast<float>(rate)));Insert_Position_Key(self,&key);
  key=Default_Key_XM();key.Offset[1]=box[4]*3.0f;key.Offset[2]=box[5]*-1.5f;key.Time=duration;key.Target=static_cast<std::int32_t>(id);Insert_Position_Key(self,&key);rotation.Offset[1]=box[4]*-6.0f;
 }else{
  const float ex=box[3]*2.0f,ey=(side*2.0f)*box[4],ez=box[5]*2.0f;
  duration=_mm_cvttss_si32(_mm_set_ss((amount*4.0f+3.0f)*static_cast<float>(rate)));
  auto key=Default_Key_XM();key.Target=static_cast<std::int32_t>(id);key.Relative=1;key.EaseOut=0.25f;
  for(int i=0;i<3;++i)key.Offset[i]=(m[i*4+1]*ey+ex*m[i*4])+m[i*4+2]*ez;
  Insert_Position_Key(self,&key);
  box[3]*=2.0f;box[4]=(side*-2.0f)*box[4];box[5]*=2.0f;
  key=Default_Key_XM();key.Target=static_cast<std::int32_t>(id);key.Time=duration;key.Relative=1;key.Extra=0.25f;
  for(int i=0;i<3;++i)key.Offset[i]=(box[3]*m[i*4]+m[i*4+1]*box[4])+m[i*4+2]*box[5];
  Insert_Position_Key(self,&key);rotation.Extra=0.25f;
 }
 rotation.Mode=2;Insert_Rotation_Key(self,&rotation);Finish_Camera_XM(t,static_cast<float>(duration)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));Set_Sound_Object_XM(t,o);t->Damping=0.9f;t->Tracking=1;return true;
}
REIMPL_REPLACE(0x1404a1c90,leaf::Set_Object_Sweep_Camera_XM);
}

namespace {
FIELD(CameraTrack,Near,0x178);FIELD(CameraTrack,Far,0x17c);FIELD(CameraTrack,Start,0x180);FIELD(CameraTrack,End,0x18c);FIELD(CameraTrack,Direction,0x198);
struct ObjectList {std::uint8_t Pad[8];void** Data;std::int32_t Count;};FIELD(ObjectList,Data,8);FIELD(ObjectList,Count,0x10);
struct EntryObject {std::uint8_t Pad[0x78];float Position[3];float Angles[3];std::uint8_t Pad90[0x208];CameraType* Type;};FIELD(EntryObject,Position,0x78);FIELD(EntryObject,Angles,0x84);FIELD(EntryObject,Type,0x298);
}
namespace leaf {
void Set_Attacker_Entry_Camera_XM(void* self){
 auto* t=static_cast<CameraTrack*>(self);const float zero[3]={};auto* mode=*engine::modes::Manager_Field<ModeRegistry*,0x38>();
 auto* list=static_cast<ObjectList*>(Filter_Objects_KX(mode->Registry,17,-1,-1,zero,0,0x7fffffff,-1));const auto count=list->Count;
 for(std::int32_t i=0;i<count;++i){auto* o=static_cast<EntryObject*>(list->Data[i]);if(_stricmp(o->Type->Name.c_str(),"ATTACKER ENTRY POSITION"))continue;
 for(int j=0;j<3;++j)t->Start[j]=o->Position[j];const float pitch=o->Angles[1],yaw=o->Angles[2];t->Direction[0]=-1;t->Direction[1]=t->Direction[2]=0;
 Rotate_Float_Pair_By_Angle_Approx_MD_Entry(t->Direction,pitch*0.017453292f);reimpl::original<void(*)(float*,float)>(0x1402bab90)(t->Direction,yaw*0.017453292f);
 const float distance=t->Far+t->Near;for(int j=0;j<3;++j)t->End[j]=distance*t->Direction[j];t->End[2]+=t->Start[2];t->End[1]+=t->Start[1];t->End[0]+=t->Start[0];break;
 }
 // Signature from call site 0x14049e2fb: RCX mode, slot 61; return ignored.
 using Reset=void(*)(void*);(*reinterpret_cast<Reset**>(t->Mode))[61](t->Mode);
 float delta[3];for(int j=0;j<3;++j)delta[j]=(t->Start[j]-t->End[j])*0.25f;
 const float low[3]={t->Start[0]-delta[0],t->Start[1]-delta[1],t->Start[2]-delta[2]};const float high[3]={delta[0]+t->Start[0],delta[1]+t->Start[1],delta[2]+t->Start[2]};
 float x=delta[0],y=delta[1];const float length=std::sqrt(x*x+y*y+delta[2]*delta[2]);if(length>0){x=x*(1.0f/length);y=y*(1.0f/length);}
 if(x<0)y=-y;else x=-x;
 float z=0;const float side_length=std::sqrt(y*y+x*x+0.0f);if(side_length>0){const float inv=1.0f/side_length;y*=inv;x*=inv;z=inv*0.0f;}
 auto key=Default_Key_XM();key.Position[0]=high[0]+y*150.0f;key.Position[1]=high[1]+x*150.0f;key.Position[2]=(high[2]+z*150.0f)+70.0f;key.Mode=2;key.Target=-1;Insert_Position_Key(self,&key);
 auto rotation=Default_Key_XM();for(int j=0;j<3;++j)rotation.Position[j]=low[j];rotation.Mode=2;rotation.Target=-1;Insert_Rotation_Key(self,&rotation);
 t->Elapsed=0;Start_Modal_Transition_XL(engine::ui::Modal_State(),0.5f);Set_Tactical_Modal_Pause_XL(self,0);
}
REIMPL_REPLACE(0x14049e060,leaf::Set_Attacker_Entry_Camera_XM);
}

namespace {
struct FlightObject {std::uint8_t Pad[0x50];std::int32_t Id;std::uint8_t Pad54[0x24];float Position[3];std::uint8_t Pad84[0x1d0];float X;std::uint8_t Pad258[0xc];float Y;std::uint8_t Pad268[0xc];float Z;std::uint8_t Pad278[0x20];CameraType* Type;void* Render;};
FIELD(FlightObject,Id,0x50);FIELD(FlightObject,Position,0x78);FIELD(FlightObject,X,0x254);FIELD(FlightObject,Y,0x264);FIELD(FlightObject,Z,0x274);FIELD(FlightObject,Type,0x298);FIELD(FlightObject,Render,0x2a0);
}
namespace leaf {
bool Set_Battle_Flyby_Camera_XM(void* self,void* mode,void* first,void* second,std::int32_t kind){
 auto* t=static_cast<CameraTrack*>(self);Reset_Camera_Track_PU(self);t->Mode=mode;
 void* registry=mode?static_cast<ModeRegistry*>(mode)->Registry:nullptr;if((mode&&!registry)||!first||!second)return false;
 auto* a=static_cast<FlightObject*>(first);auto* b=static_cast<FlightObject*>(second);float bounds[6];
 if(a->Render){using Get=void(*)(void*,float*);(*reinterpret_cast<Get**>(a->Render))[12](a->Render,bounds);}else{auto* box=static_cast<float*>(GameObject_Get_Bounds_PA(a));bounds[0]=bounds[1]=bounds[2]=0;for(int i=0;i<3;++i)bounds[i+3]=box[i+3];}
 const float ex=bounds[3],ey=bounds[4],ez=bounds[5];const auto rate=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
 const float bx=b->X,by=b->Y,bz=b->Z;const float sumx=bx+a->X;const float midpoint[3]={sumx*0.5f,(by+a->Y)*0.5f,(bz+a->Z)*0.5f};
 auto rotation=Default_Key_XM();rotation.Target=-1;float duration=0;
 if(kind==0){auto key=Default_Key_XM();key.Offset[0]=ex;key.Offset[1]=ey*-0.75f;key.Offset[2]=ez*0.5f;key.Target=a->Id;key.EaseOut=0.25f;Insert_Position_Key(self,&key);
 key=Default_Key_XM();key.Offset[0]=ex;key.Offset[1]=ey*2.0f;key.Offset[2]=ez*0.5f;key.Target=a->Id;key.Time=rate*15;key.EaseOut=0.25f;Insert_Position_Key(self,&key);
 rotation.Extra=0.25f;rotation.Offset[0]=ex;rotation.Offset[1]=ey*-5.0f;rotation.Mode=2;rotation.Target=a->Id;Insert_Rotation_Key(self,&rotation);duration=static_cast<float>(rate*15)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 }else if(kind==1){
 const auto early=_mm_cvttsd_si32(_mm_set_sd(static_cast<double>(rate)*10.5));const auto late=_mm_cvttsd_si32(_mm_set_sd(static_cast<double>(rate)*25.5));
 auto key=Default_Key_XM();key.Offset[0]=ex*2.0f;key.Offset[1]=ey*-2.0f;key.Offset[2]=ez*2.0f;key.Target=a->Id;key.EaseOut=0.5f;Insert_Position_Key(self,&key);
 key=Default_Key_XM();key.Offset[0]=ex*1.5f;key.Offset[1]=ey*-1.5f;key.Offset[2]=ez*1.5f;key.Time=rate*10;key.Mode=2;key.Target=a->Id;key.Extra=0.25f;Insert_Position_Key(self,&key);
 key=Default_Key_XM();key.Offset[0]=ex*15.0f;key.Offset[1]=ey*-5.0f;key.Offset[2]=ez*5.0f;key.Time=early;key.Target=a->Id;key.EaseOut=0.5f;Insert_Position_Key(self,&key);rotation.Extra=0.5f;
 const float zero[3]={};auto* list=static_cast<ObjectList*>(Filter_Objects_KX(registry,17,-1,-1,zero,0,0x7fffffff,-1));
 if(list)for(std::int32_t i=0;i<list->Count;++i){auto* station=static_cast<FlightObject*>(list->Data[i]);if(_stricmp(station->Type->Name.c_str(),"SPACE STATION POSITION"))continue;
 const float dx=station->Position[0]-bx,dy=station->Position[1]-by,dz=station->Position[2]-bz;const float distance=std::sqrt(dx*dx+dy*dy+dz*dz),inverse=1.0f/distance;
 key=Default_Key_XM();key.Position[0]=(dx*inverse)*(distance+2000.0f)+station->Position[0];key.Position[1]=(inverse*dy)*(distance+2000.0f)+station->Position[1];key.Position[2]=(inverse*dz)*(distance+2000.0f)+station->Position[2];
 for(int j=0;j<3;++j)rotation.Position[j]=key.Position[j];key.Offset[0]=ex*15.0f;key.Offset[1]=ey*-5.0f;key.Offset[2]=ez*5.0f;key.Time=late;key.Target=-1;key.Relative=1;key.EaseOut=0.5f;Insert_Position_Key(self,&key);break;
 }
 rotation.Offset[2]=ez*0.15f;rotation.Offset[0]=0;rotation.Offset[1]=-ey;rotation.Mode=2;rotation.Target=a->Id;Insert_Rotation_Key(self,&rotation);
 for(int i=0;i<3;++i)rotation.Position[i]=midpoint[i];rotation.Time=early;rotation.Target=-1;Insert_Rotation_Key(self,&rotation);duration=static_cast<float>(early)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 }
 Set_Registry_Value_And_Scaled(t->Timer,duration);t->Elapsed=0;Set_Tactical_Modal_Pause_XL(self,0);
 auto* current=*engine::modes::Manager_Field<TacticalMode*,0x38>();if(current&&current->Camera){float x,y,z,p,q,r;
 reimpl::original<void(*)(void*,float*,float*,float*,float*,float*,float*)>(0x140261900)(current->Camera,&x,&y,&z,&p,&q,&r);
 Set_Interval_Ratio_And_Refresh(current->Camera,x,y,z,p,0.5f,r);
 }
 return true;
}
REIMPL_REPLACE(0x1404a5ef0,leaf::Set_Battle_Flyby_Camera_XM);
}

namespace {
struct MoveData {std::uint8_t Pad[0x48];std::int32_t State;std::uint8_t Pad4c[0xa0];float Speed;};FIELD(MoveData,State,0x48);FIELD(MoveData,Speed,0xec);
struct MoveObject {std::uint8_t Pad[0x78];float Position[3],Angles[3];std::uint8_t Pad90[0x18];MoveData* Data;std::uint8_t PadB0[0x1e8];void* Type;};FIELD(MoveObject,Position,0x78);FIELD(MoveObject,Angles,0x84);FIELD(MoveObject,Data,0xa8);FIELD(MoveObject,Type,0x298);
struct MoveBehavior {void* VTable;std::uint8_t Pad[0x20];MoveObject* Object;};FIELD(MoveBehavior,Object,0x28);
struct MovePath {std::uint8_t Pad[0x18];std::uint8_t LengthTable[0x34];std::uint8_t Pad4c[0x10];std::uint8_t Passable;std::uint8_t Pad5d[3];std::uint32_t Index;std::uint8_t Pad64[8];std::uint8_t Oriented,Valid;};FIELD(MovePath,LengthTable,0x18);FIELD(MovePath,Passable,0x5c);FIELD(MovePath,Index,0x60);FIELD(MovePath,Oriented,0x6c);FIELD(MovePath,Valid,0x6d);
float Fast_Inverse_XM(float squared){float x=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(squared)>>1));x=x*(1.5f-((squared*0.5f)*x)*x);return (1.5f-((squared*0.5f)*x)*x)*x;}
MovePath* First_Path_XM(MoveData* data){return static_cast<MovePath*>(collision::Collision_Last_Ticket(data));}
MovePath* Last_Path_XM(MoveData* data){return reimpl::original<MovePath*(*)(void*)>(0x140556960)(data);}
void Stop_Movement_XM(MoveData* data){tiny::Set_Dword_Field<0x48>(data,0x14);}
void Set_Move_Position_XM(void* self,const float* point){using Set=void(*)(void*,const float*);(*reinterpret_cast<Set**>(self))[95](self,point);}
}
namespace leaf {
void Advance_Team_Along_Path_XM(void* self){
 auto* behavior=static_cast<MoveBehavior*>(self);auto* data=behavior->Object->Data;auto* path=First_Path_XM(data);
 const float speed=collision::Collision_Type_Speed(behavior->Object->Type,behavior->Object);
 float turning=Scaled_Field_38C_By_Mode(behavior->Object->Type);if(::collision::Object_Component_State_Is_Seven(behavior->Object))turning*=*engine::config::Game_Constants_Field<float,0x150c>();
 // Signature from call site 0x1405ae044: RCX behavior, slot 92, XMM0 consumed.
 using Accel=float(*)(void*);const float acceleration=(*reinterpret_cast<Accel**>(self))[92](self);if(speed==0)return;
 if(path&&!path->Valid)Stop_Movement_XM(data);Update_Team_Movement_Speed_QH(self);float remaining=data->Speed;const float velocity=remaining;bool first=true,finished=false;
 for(;;){if(velocity==0)return;auto* object=behavior->Object;const float start_x=object->Position[0],start_y=object->Position[1];float point[3]={start_x,start_y,object->Position[2]};auto* last=Last_Path_XM(data);
 float segment[3],plane[5];
 for(;;){if(!path||leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))||!path->Valid){
 if(!last||!last->Valid||data->State==0x14){Stop_Movement_XM(data);const float angle=behavior->Object->Angles[2]*0.017453292f;float forward[3]={std::cos(angle),std::sin(angle),0};Normalize_Vector3_Fast_BP(forward);for(int i=0;i<3;++i)point[i]+=forward[i]*remaining;
 if((path&&path->Passable)||Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),behavior->Object,point,0)){Set_Move_Position_XM(self,point);return;}
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();using Get=void*(*)(void*);if(void* collision=(*reinterpret_cast<Get**>(mode))[70](mode))Create_Indexed_Collision_UC(collision,behavior->Object);return;
 }
 first=false;reimpl::original<void(*)(void*,void*)>(0x140557b10)(data,behavior->Object);path=last;
 }
 segment[0]=segment[1]=segment[2]=0;if(!Get_Path_Segment_Delta(path,path->Index,segment))return;segment[2]=0;const float n=segment[1]*segment[1]+segment[0]*segment[0]+0.0f;if(n>0){const float inv=Fast_Inverse_XM(n);for(float& c:segment)c*=inv;}
 behaviors::Locomotor_Path_Bisector(path,plane,behavior->Object);
 if(plane[2]*(start_x-plane[0])+plane[3]*(start_y-plane[1])<-0.001f)break;Advance_Progress_SG(path);
 }
 if(turning>0&&first){auto* current=First_Path_XM(behavior->Object->Data);float target[3];if(!current)for(int i=0;i<3;++i)target[i]=behavior->Object->Angles[i];else Path_Facing_Orientation_CG(self,target,current,current->Index,behavior->Object->Position,0);
 float angles[3];for(int i=0;i<3;++i)angles[i]=behavior->Object->Angles[i];float delta[3];Subtract_Euler_Once_CE(target,delta,angles);float turn=::Wrap_Degrees_180(delta[2]);float angle;
 if(turn>0){if(turn<=turning){turning-=turn;angle=angles[2]+turn;}else{angle=angles[2]+turning;turning=0;}}
 else if(-turn<=turning){turning+=turn;angle=angles[2]+turn;}else{angle=angles[2]-turning;turning=0;}
 const float orientation[3]={0,0,Wrap_Degrees_To_0_360(angle)};Set_Object_Position_Pair(behavior->Object,orientation);if(turning>0&&!path->Oriented)path->Oriented=1;
 }
 const float angle=behavior->Object->Angles[2]*0.017453292f;float fx=std::cos(angle),fy=std::sin(angle),fz=0;float square=fx*fx+fy*fy+0.0f;
 if(square>0){float inv=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(square)>>1));inv=inv*(1.5f-((inv*square)*0.5f)*inv);inv=(1.5f-((inv*square)*0.5f)*inv)*inv;fx=inv*fx;fy=inv*fy;fz=inv*0.0f;}
 float sx=segment[0],sy=segment[1];const float magnitude=std::sqrt(sx*sx+sy*sy);if(magnitude>0){sx*=1.0f/magnitude;sy*=1.0f/magnitude;}
 const float px=-plane[3],py=plane[2];if(static_cast<float>(std::fabs(static_cast<double>(plane[2]*sy+sx*px)))==1.0f||sx*py-sy*px==0){Advance_Progress_SG(path);continue;}
 const float parameter=((plane[0]-start_x)*sy-(plane[1]-start_y)*sx)/(sx*py-sy*px);const float dx=start_x-(plane[0]+parameter*px),dy=start_y-(plane[1]+parameter*py);const float distance=std::sqrt(dy*dy+dx*dx);
 const float alignment=segment[0]*fx+segment[1]*fy+fz*segment[2];if(alignment==0){Advance_Progress_SG(path);continue;}
 const float needed=static_cast<float>(std::fabs(static_cast<double>(distance/alignment)));const float travel=needed<remaining?needed:remaining;point[0]+=fx*travel;point[1]+=fy*travel;point[2]+=fz*travel;
 if(!path->Passable&&!Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),behavior->Object,point,0)){auto* mode=*engine::modes::Manager_Field<void*,0x38>();using Get=void*(*)(void*);if(void* collision=(*reinterpret_cast<Get**>(mode))[70](mode))Create_Indexed_Collision_UC(collision,behavior->Object);return;}
 if(remaining<=needed){const float overshoot=needed-remaining;finished=true;remaining=0;Set_Move_Position_XM(self,point);const float length=Path_Length_After_CD(path->LengthTable,path->Index+1);last=Last_Path_XM(data);if((velocity*velocity)/(acceleration*2.0f)<=length+overshoot)return;if(!last||!last->Valid){Stop_Movement_XM(data);return;}}
 else{Advance_Progress_SG(path);remaining-=needed;float direction[3];if(Get_Path_Segment_Delta(path,path->Index,direction)||(last&&last->Valid&&Get_Path_Segment_Delta(last,last->Index,direction))){float pair[2]={direction[0],direction[1]};Orient_Formation_XK(self,0,pair);}Set_Move_Position_XM(self,point);}
 if(finished)return;
 }
}
REIMPL_REPLACE(0x1405adfb0,leaf::Advance_Team_Along_Path_XM);
}
