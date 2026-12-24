#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/collision/object_extents.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_access.hpp"
// Recovery group nv. Original names are unknown except RTTI class names.
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_api.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <cmath>
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"

namespace {
template<class F> F Import(reimpl::Import va) { return *reimpl::at<F>(va); }
HANDLE Process_Heap() { return Import<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap)(); }
void Heap_Free(void* p) { Import<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree)(Process_Heap(),0,p); }
void* Heap_Allocate(std::size_t n) { return Import<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc)(Process_Heap(),0,n); }
void* Heap_Reallocate(void* p,std::size_t n) { return Import<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc)(Process_Heap(),0,p,n); }
struct Record16 { std::uint64_t Words[2]; };
struct Record24 { std::uint32_t Words[6]; };
static_assert(offsetof(Record24,Words)==0);
static_assert(sizeof(Record16)==16);
static_assert(sizeof(Record24)==24);
template<class T> struct Vector { void* Vtable; T* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Vector<Record16>)==0x18);
static_assert(offsetof(Vector<Record16>,Vtable)==0);
static_assert(offsetof(Vector<Record16>,Data)==8);
static_assert(offsetof(Vector<Record16>,Count)==0x10);
static_assert(offsetof(Vector<Record16>,Capacity)==0x14);
std::int32_t Capacity(std::uint32_t c) { return static_cast<std::int32_t>(c<<1)>>1; }
template<class T> T* Allocate(std::int32_t n) {
    auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(n));
    auto bytes=count>std::numeric_limits<std::size_t>::max()/sizeof(T)?std::numeric_limits<std::size_t>::max():count*sizeof(T);
    return reimpl::call<T*>(0x140769c9c,bytes);
}
// Both vector specializations copy capacity elements, not active count.
template<class T> void Resize(Vector<T>* v,std::int32_t count,bool setCount,bool copyOld,bool initialize) {
    if(count==0) {
        foundation::free_dynamic_vector_storage(v);
    } else {
        T* old=v->Data;
        bool heap=(v->Capacity&0x80000000u)!=0;
        T* data;
        if(heap) {
            auto bytes=static_cast<std::size_t>(static_cast<std::int64_t>(count))*sizeof(T);
            data=static_cast<T*>(old?Heap_Reallocate(old,bytes):Heap_Allocate(bytes));
        } else {
            data=Allocate<T>(count);
            if(initialize && data) {
                for(std::int64_t i=0;i<static_cast<std::int64_t>(count);++i) {
                    std::memset(&data[i],0,sizeof(T));
                    // The 24-byte record's last dword is its invalid index.
                    reinterpret_cast<Record24*>(data)[i].Words[5]=0xffffffffu;
                }
            }
            if(old) {
                if(copyOld) {
                    auto limit=Capacity(v->Capacity);
                    if(count<limit) limit=count;
                    for(std::int32_t i=0;i<limit;++i) data[i]=v->Data[i];
                }
                reimpl::call<void>(0x140769c94,v->Data);
            }
        }
        v->Data=data;
        v->Capacity=(v->Capacity&0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
        if(!old) v->Count=0;
        else if(v->Count>count) v->Count=count;
    }
    if(setCount) v->Count=Capacity(v->Capacity);
}
struct AudioSystem { std::uint8_t Pad[0xff0]; void* Driver; };
static_assert(offsetof(AudioSystem,Driver)==0xff0);
struct StreamRecord { std::int32_t Id; std::uint32_t Padding; void* Stream; float Volume; float Target; float Rate; float Pan; std::uint32_t Time; std::int32_t Priority; std::uint16_t Flags; std::uint8_t Tail[6]; };
static_assert(sizeof(StreamRecord)==0x30);
static_assert(offsetof(StreamRecord,Id)==0);
static_assert(offsetof(StreamRecord,Stream)==8);
static_assert(offsetof(StreamRecord,Volume)==0x10);
static_assert(offsetof(StreamRecord,Target)==0x14);
static_assert(offsetof(StreamRecord,Rate)==0x18);
static_assert(offsetof(StreamRecord,Pan)==0x1c);
static_assert(offsetof(StreamRecord,Time)==0x20);
static_assert(offsetof(StreamRecord,Priority)==0x24);
static_assert(offsetof(StreamRecord,Flags)==0x28);
struct StreamNode { StreamNode* Next; StreamNode* Prev; StreamRecord* Value; };
static_assert(offsetof(StreamNode,Next)==0);
static_assert(offsetof(StreamNode,Prev)==8);
static_assert(offsetof(StreamNode,Value)==0x10);
struct StreamManager { AudioSystem* System; std::uint8_t Enabled; std::uint8_t Pad9[3]; std::int32_t Paused; std::uint8_t Pad10[8]; StreamNode* Head; std::uint64_t Size; std::int32_t Count; std::uint32_t NextId; };
static_assert(offsetof(StreamManager,System)==0);
static_assert(offsetof(StreamManager,Enabled)==8);
static_assert(offsetof(StreamManager,Paused)==0xc);
static_assert(offsetof(StreamManager,Head)==0x18);
static_assert(offsetof(StreamManager,Size)==0x20);
static_assert(offsetof(StreamManager,Count)==0x28);
static_assert(offsetof(StreamManager,NextId)==0x2c);
}
namespace leaf {
void Resize_Records16_NV(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    Resize(static_cast<Vector<Record16>*>(self),count,setCount!=0,copyOld!=0,false);
}
REIMPL_REPLACE(0x1403fdcb0,leaf::Resize_Records16_NV);
void Resize_Records24_NV(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    Resize(static_cast<Vector<Record24>*>(self),count,setCount!=0,copyOld!=0,true);
}
REIMPL_REPLACE(0x1404bb730,leaf::Resize_Records24_NV);

}


namespace {
template<class F> F Virtual(void* object,std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
struct TypeNode { void* Identity; TypeNode* Base; };
static_assert(offsetof(TypeNode,Base)==8);
struct Pair { std::uint64_t Key; void* Value; };
static_assert(sizeof(Pair)==16);
static_assert(offsetof(Pair,Value)==8);
// alRenderableMesh: RTTI descriptor returned by 0x14014e0f0 is 0x140a12540.
struct RenderableMesh { void* Vtable; std::uint8_t Pad8[0xe8]; Pair* Shaders; std::int32_t Count; };
static_assert(offsetof(RenderableMesh,Vtable)==0);
static_assert(offsetof(RenderableMesh,Shaders)==0xf0);
static_assert(offsetof(RenderableMesh,Count)==0xf8);
struct HierarchyObject { std::uint8_t Pad[0x2a0]; void* Hierarchy; };
static_assert(offsetof(HierarchyObject,Hierarchy)==0x2a0);
struct BehaviorOwner { std::uint8_t Pad[0x28]; HierarchyObject* Owner; };
static_assert(offsetof(BehaviorOwner,Owner)==0x28);
std::uintptr_t Update_Shader_Parameters(void* model,const void* value,const char* wanted,const char* parameter,bool prefix) {
    const std::size_t length=prefix?std::strlen(wanted):0;
    std::uintptr_t result=0;
    auto count=[&](void* m) { result=static_cast<std::uintptr_t>(engine::graphics::Hierarchy_Count_As<std::int64_t>(m));return static_cast<std::int32_t>(result); };
    for(std::int32_t i=0;i<count(model);++i) {
        void* entry=leaf::Pair16_Value_At(model,i);if(!entry)continue;
        // alRenderObject slot 4 -> type descriptor (alRenderableMesh: 0x14014e0f0;
        // alHModel: 0x14012ef90). Both take this and return a pointer.
        auto* type=Virtual<TypeNode*(*)(void*)>(entry,4)(entry);
        for(;type;type=type->Base) {
            if(type!=engine::graphics::Mesh_Type<TypeNode>())continue;
            auto* mesh=static_cast<RenderableMesh*>(entry);
            for(std::int32_t k=0;k<mesh->Count;++k) {
                void* shader=mesh->Shaders[k].Value;if(!shader)continue;
                // alShaderInstance slots 6/17/15/20. Implementations checked:
                // alD3dEffect 1401b1580/1401b5640/14018cea0/1401b56e0;
                // alD3dEffectInstance 14018ce50/14018b7d0/14018b730/14018b8d0.
                const char* name=Virtual<const char*(*)(void*)>(shader,6)(shader);
                auto same=prefix?foundation::Compare_Case_Insensitive_Bounded(name,wanted,length):foundation::Compare_Case_Insensitive(name,wanted);
                if(same)continue;
                auto index=Virtual<std::int32_t(*)(void*,const char*)>(shader,17)(shader,parameter);
                if(index==-1)continue;
                if(Virtual<std::int32_t(*)(void*,std::int32_t)>(shader,15)(shader,index)!=3)continue;
                Virtual<std::uintptr_t(*)(void*,std::int32_t,const void*)>(shader,20)(shader,index,value);
            }
            break;
        }
    }
    return result;
}
}
namespace leaf {
std::uintptr_t Set_Additive_UV_Offset_NV(void* self,float amount) {
    auto* object=static_cast<BehaviorOwner*>(self)->Owner;
    if(!object->Hierarchy)return 0;
    void* model=game::Get_Hierarchy_Model(object->Hierarchy);if(!model)return 0;
    float value[4]={0,amount*0.5f,0,0};
    return Update_Shader_Parameters(model,value,"MeshAdditiveOffset","UVOffset",true);
}
REIMPL_REPLACE(0x1405023a0,leaf::Set_Additive_UV_Offset_NV);
std::uintptr_t Set_Shield_Shader_Color_NV(void*,void* object,const void* color) {
    auto* owner=static_cast<HierarchyObject*>(object);
    if(!owner || !owner->Hierarchy)return 0;
    if(!game::Get_Hierarchy_Model(owner->Hierarchy))return 0;
    void* model=game::Get_Hierarchy_Model(owner->Hierarchy);
    return Update_Shader_Parameters(model,color,"MeshShield","Color",false);
}
REIMPL_REPLACE(0x14056b2d0,leaf::Set_Shield_Shader_Color_NV);
}

namespace {
struct Matrix34 { float Row[3][4]; };
static_assert(offsetof(Matrix34,Row)==0);
struct RayResult { std::uint8_t PointValid;std::uint8_t Pad1[0xb];float Normal[3];float Point[3]; };
static_assert(offsetof(RayResult,PointValid)==0);
static_assert(offsetof(RayResult,Normal)==0xc);
static_assert(offsetof(RayResult,Point)==0x18);
struct RayQuery { RayResult* Result;void* Hit;std::uint8_t Mode;std::uint8_t Pad11[7];float Start[3];float End[3]; };
static_assert(offsetof(RayQuery,Result)==0);
static_assert(offsetof(RayQuery,Hit)==8);
static_assert(offsetof(RayQuery,Mode)==0x10);
static_assert(offsetof(RayQuery,Start)==0x18);
static_assert(offsetof(RayQuery,End)==0x24);
struct HModel { void* Vtable;std::uint8_t Pad8[0x28];std::int8_t Flags;std::uint8_t Pad31[0xbf];Pair* First;Pair* Last;std::uint8_t Pad100[8];float Box[6]; };
static_assert(offsetof(HModel,Vtable)==0);
static_assert(offsetof(HModel,Flags)==0x30);
static_assert(offsetof(HModel,First)==0xf0);
static_assert(offsetof(HModel,Last)==0xf8);
static_assert(offsetof(HModel,Box)==0x108);
}
namespace leaf {
std::uint32_t alHModel_Intersect_Ray_NV(void* self,void* query) {return engine::graphics::Intersect_Hierarchy(self,query);}

}

namespace {
struct Scene2d { std::uint8_t Pad[0x10];Vector<void*> Primitives[6]; };
static_assert(offsetof(Scene2d,Primitives)==0x10);
// DrawPrimitiveClass destructor slot 0 (14026ee80; DrawRect 14026c710,
// DrawLineSegment 140277dd0, DrawText 14025b4e0, FillRect 1402682c0,
// TextureRect 1401cb4a0, TeletypeText 140278360 return this). Scalar deleting
// destructors with flags=1, confirmed by Scene2d ctor 0x14025be50's vector RTTI.
}
namespace leaf {

}
namespace {
struct ControlPoint {float X,Y;};
struct LinearTrack {void* Vtable;std::uint8_t Enabled;std::uint8_t Pad9[7];game_stl::Vector<ControlPoint> Points;};
static_assert(sizeof(LinearTrack)==0x28);
static_assert(offsetof(LinearTrack,Vtable)==0);
static_assert(offsetof(LinearTrack,Enabled)==8);
static_assert(offsetof(LinearTrack,Points)==0x10);
struct NeutralizeAbility {std::uint8_t Pad0[0x18];game_stl::String Name;std::uint8_t Pad38[0x140];LinearTrack Tracks[3];float MinorCost,MajorCost;std::uint8_t Pad1f8[0x10];std::uint8_t MinorEnabled,MajorEnabled;};
static_assert(offsetof(NeutralizeAbility,Name)==0x18);
static_assert(offsetof(NeutralizeAbility,Tracks)==0x178);
static_assert(offsetof(NeutralizeAbility,MinorCost)==0x1f0);
static_assert(offsetof(NeutralizeAbility,MajorCost)==0x1f4);
static_assert(offsetof(NeutralizeAbility,MinorEnabled)==0x208);
static_assert(offsetof(NeutralizeAbility,MajorEnabled)==0x209);
}
namespace leaf {
std::uintptr_t NeutralizeHeroAbilityClass_Validate_NV(void* self) {
    auto* ability=static_cast<NeutralizeAbility*>(self);
    auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format) {
        engine::abilities::Warn(format,ability->Name.c_str());
        return std::uintptr_t{0}; // Native validator has no consumed return value.
    };
    constexpr const char* formats[]={
        "Error: (%s) Cost_Mod_By_Base_Level must have at least two control points!",
        "Error: (%s) Cost_Mod_By_Previous_Neutralizations must have at least two control points!",
        "Error: (%s) Cost_Mod_By_Planetary_Corruption_Level must have at least two control points!"};
    constexpr float ends[]={5.0f,1000.0f,1000.0f};
    for(int i=0;i<3;++i) {
        auto& track=ability->Tracks[i];
        result=track.Points.First?static_cast<std::uintptr_t>(track.Points.Last-track.Points.First):0;
        if(static_cast<std::int32_t>(result)<2) {
            warn(formats[i]);track.Points.Last=track.Points.First;track.Enabled=0;
            // The owned slot 1 appends one (x,y) control point and returns void.
            Virtual<void(*)(void*,float,float)>(&track,1)(&track,0.0f,1.0f);
            Virtual<void(*)(void*,float,float)>(&track,1)(&track,ends[i],1.0f);
            result=0;
        }
    }
    if(0.0f>=ability->MinorCost) {result=warn("Error: (%s) General_Minor_Hero_Cost_Mod must be greater than zero!");ability->MinorCost=1.0f;}
    if(0.0f>=ability->MajorCost) {result=warn("Error: (%s) General_Major_Hero_Cost_Mod must be greater than zero!");ability->MajorCost=1.0f;}
    if(!ability->MinorEnabled && !ability->MajorEnabled)result=warn("Warning: (%s) You should set either Can_Neutralize_Minor_Heroes or\n Can_Neutralize_Major_Heroes to \"Yes\", otherwise this ability won't do anything!");
    return result;
}
REIMPL_REPLACE(0x140617f70,leaf::NeutralizeHeroAbilityClass_Validate_NV);
}

namespace {
// MovingVsMovingCollisionClass and the object fields used by its collision query.
struct MovingCollision {std::uint8_t Pad0[0x38];std::int32_t Ticket;std::uint8_t Pad3c[0x1c];float EndX,EndY;std::uint8_t Pad60[0x18];std::int32_t State;std::uint32_t FirstId,SecondId;std::uint8_t Pad84[0x38];std::uint8_t Enabled;};
#define NV_OFFSET(T,F,O) static_assert(offsetof(T,F)==O)
NV_OFFSET(MovingCollision,Ticket,0x38);NV_OFFSET(MovingCollision,EndX,0x58);NV_OFFSET(MovingCollision,EndY,0x5c);
NV_OFFSET(MovingCollision,State,0x78);NV_OFFSET(MovingCollision,FirstId,0x7c);NV_OFFSET(MovingCollision,SecondId,0x80);NV_OFFSET(MovingCollision,Enabled,0xbc);
struct CollisionObject {void* Vtable;std::uint8_t Pad8[0x48];std::uint32_t Id;std::uint8_t Pad54[0x24];float X,Y;std::uint8_t Pad80[4];float Angle;std::uint8_t Pad88[0x20];LocomotorDataPackClass* LocomotorData;};
NV_OFFSET(CollisionObject,Id,0x50);NV_OFFSET(CollisionObject,X,0x78);NV_OFFSET(CollisionObject,Y,0x7c);NV_OFFSET(CollisionObject,Angle,0x84);NV_OFFSET(CollisionObject,LocomotorData,0xa8);
struct CollisionMode {void* Vtable;std::uint8_t Pad8[0x10];void* Registry;};
NV_OFFSET(CollisionMode,Vtable,0);NV_OFFSET(CollisionMode,Registry,0x18);
struct CollisionQuery {float Width,Height,DirectionX,DirectionY,StartX,StartY,EndX,EndY,TimeStart,TimeEnd;std::uint32_t FirstId,SecondId;std::uint64_t Zero30;std::uint32_t Type;std::uint8_t Padding[4];game_stl::Vector<std::uint32_t>* Result;};
static_assert(sizeof(CollisionQuery)==0x48);
NV_OFFSET(CollisionQuery,Width,0);NV_OFFSET(CollisionQuery,Height,4);NV_OFFSET(CollisionQuery,DirectionX,8);NV_OFFSET(CollisionQuery,DirectionY,0xc);
NV_OFFSET(CollisionQuery,StartX,0x10);NV_OFFSET(CollisionQuery,StartY,0x14);NV_OFFSET(CollisionQuery,EndX,0x18);NV_OFFSET(CollisionQuery,EndY,0x1c);
NV_OFFSET(CollisionQuery,TimeStart,0x20);NV_OFFSET(CollisionQuery,TimeEnd,0x24);NV_OFFSET(CollisionQuery,FirstId,0x28);NV_OFFSET(CollisionQuery,SecondId,0x2c);NV_OFFSET(CollisionQuery,Type,0x38);NV_OFFSET(CollisionQuery,Result,0x40);
CollisionMode* Active_Mode_NV(){return *engine::modes::Manager_Field<CollisionMode*,0x38>();}
#undef NV_OFFSET
}
namespace leaf {
std::uint32_t MovingVsMovingCollisionClass_Try_Clear_NV(void* self) {
    auto* c=static_cast<MovingCollision*>(self);if(!c->Enabled)return 0;
    auto* first=static_cast<CollisionObject*>(collision::Find_Object_By_Id(Active_Mode_NV()->Registry,c->FirstId));
    auto* second=static_cast<CollisionObject*>(collision::Find_Object_By_Id(Active_Mode_NV()->Registry,c->SecondId));
    if(!first || !second){c->State=0;return 0;}
    // GameObjectClass slot 2, Get_Interface(1), is LocomotorBehaviorClass.
    void* locomotor=Virtual<void*(*)(void*,std::int32_t)>(second,2)(second,1);if(!locomotor)return 0;
    auto* mode=Active_Mode_NV();
    // GameModeClass slots 70/71: Land 1403b7f20/1403b8080,
    // Space 14017d070/1403b8070, Galactic 14017d070/14017d070.
    void* collisionSystem=Virtual<void*(*)(void*)>(mode,70)(mode);if(!collisionSystem)return 0;
    float width=collision::Collision_Object_Width(second);
    width=width+collision::Collision_Object_Width(first);
    float firstY=first->Y,firstX=first->X,heading[2];
    float* direction=Degrees_To_Cos_Sin_LB_Entry(&first->Angle,heading);
    float x=direction[0],y=direction[1];float length=std::sqrt(x*x+y*y);
    if(static_cast<double>(length)>0.0){float reciprocal=1.0f/length;x=x*reciprocal;y=y*reciprocal;}
    float dy=second->Y-firstY,dx=second->X-firstX;
    if(!(-width>(dy*y+dx*x)))return 0;
    auto* data=second->LocomotorData;
    // Locomotor slot 46 (14042cba0, Fleet 14017dc70) consumes ticket in edx.
    if(!Virtual<std::uint8_t(*)(void*,std::int32_t)>(locomotor,46)(locomotor,c->Ticket))return 0;
    float startX=second->X,startY=second->Y;
    game_stl::Vector<std::uint32_t> ids{nullptr,nullptr,nullptr};
    CollisionQuery query;
    leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.EndX=c->EndX;query.EndY=c->EndY;query.StartX=startX;query.StartY=startY;
    collision::Collision_Object_Dimensions(second,&query.Width,&query.Height);
    query.DirectionY=query.EndY-query.StartY;query.DirectionX=query.EndX-query.StartX;
    length=std::sqrt(query.DirectionY*query.DirectionY+query.DirectionX*query.DirectionX);
    const double norm=static_cast<double>(length);
    if(norm!=0.0){query.DirectionX=static_cast<float>(static_cast<double>(query.DirectionX)/norm);query.DirectionY=static_cast<float>(static_cast<double>(query.DirectionY)/norm);}
    query.FirstId=first->Id;query.SecondId=second->Id;
    const float now=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    query.Type=0x10;query.Result=&ids;query.TimeStart=now;query.TimeEnd=now;
    mode=Active_Mode_NV();void* obstacles=Virtual<void*(*)(void*)>(mode,71)(mode);
    bool result=false;
    if(obstacles) {
        bool blocked=false;
        void* hit=leaf::Find_Element_By_Key_From_Source_38_Entry(obstacles,&query);
        if(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(hit))!=0 && ids.Last!=ids.First) {
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids.Last-ids.First);++i) {
                void* object=collision::Find_Object_By_Id(Active_Mode_NV()->Registry,ids.First[i]);
                if(object && reimpl::original<bool(*)(void*,const void*,const void*)>(0x140504ed0)(collisionSystem,second,object)){blocked=true;break;}
            }
        }
        if(!blocked) {
            // Locomotor slot 48 (14042d060, Fleet 14001fa90), (this,ticket).
            Virtual<std::uintptr_t(*)(void*,std::int32_t)>(locomotor,48)(locomotor,c->Ticket);
            data->Remove_Marked_Queued_Elements();c->State=8;result=true;
        }
    }
    if(ids.First)game_stl::Deallocate_Bytes(ids.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(ids.End)-reinterpret_cast<std::uintptr_t>(ids.First))&~std::uint64_t{3});
    return result?1:0;
}
REIMPL_REPLACE(0x1406807e0,leaf::MovingVsMovingCollisionClass_Try_Clear_NV);
}
