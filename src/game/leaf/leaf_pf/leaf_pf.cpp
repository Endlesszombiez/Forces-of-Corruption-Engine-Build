#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/render/skeleton_count.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/render/ref_count.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/execution_context.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_sync.hpp"
#include <mutex>
#include "game/platform/steam_context.hpp"
#include "game/render/scene_frame.hpp"
#include "game/render/mesh_support.hpp"
// Indirect-call recovery group pf. Descriptive names where original names are unknown.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_pf.hpp"
#include "core/hook.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <cstdint>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object, std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
// RefCountClass secondary interface: alD3dMesh/alD3dEffectInstance and LuaVar.
// Slots 0/1 are 1401f92b0/1401f92c0, both uint32_t(void*).
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
struct Vector { void* VTable; std::uint8_t* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Vector,VTable,0); FIELD(Vector,Data,8); FIELD(Vector,Count,0x10); FIELD(Vector,Capacity,0x14);
std::int32_t Capacity(const Vector* v) { return static_cast<std::int32_t>(v->Capacity << 1) >> 1; }
struct SubMesh { void* Mesh; void* Material; };
static_assert(sizeof(SubMesh)==0x10); FIELD(SubMesh,Mesh,0); FIELD(SubMesh,Material,8);
struct ArrayCookie { std::uint64_t Count; SubMesh Items[1]; };
FIELD(ArrayCookie,Count,0); FIELD(ArrayCookie,Items,8);
struct TextureData { std::uint32_t Kind; std::uint32_t Pad; void* Data; std::uint32_t Size; std::uint32_t Pad14; };
FIELD(TextureData,Kind,0); FIELD(TextureData,Data,8); FIELD(TextureData,Size,0x10);
struct Texture { std::uint8_t Pad00[0x40]; std::uint64_t Date; std::uint8_t Pad48[0x20]; std::uint8_t Managed; std::uint8_t Pad69[7]; TextureData* Source; };
FIELD(Texture,Date,0x40); FIELD(Texture,Managed,0x68); FIELD(Texture,Source,0x70);
struct BomberState { std::uint16_t Flags; std::uint8_t Pad02[2]; std::int32_t Index; std::int32_t Timeout; std::int32_t Target; std::uint8_t Pad10[0x10]; void* Owner; std::uint8_t Active; std::uint8_t Pad29[7]; Vector Objects; Vector Targets; Vector States; };
FIELD(BomberState,Flags,0); FIELD(BomberState,Index,4); FIELD(BomberState,Timeout,8); FIELD(BomberState,Target,0xc); FIELD(BomberState,Owner,0x20); FIELD(BomberState,Active,0x28); FIELD(BomberState,Objects,0x30); FIELD(BomberState,Targets,0x48); FIELD(BomberState,States,0x60);
struct LuaRecord { void* State; void* Function; game_stl::String Name; std::uint32_t Id; std::uint8_t Flag; std::uint8_t Pad35[3]; void* Argument; };
static_assert(sizeof(LuaRecord)==0x40); FIELD(LuaRecord,State,0); FIELD(LuaRecord,Function,8); FIELD(LuaRecord,Name,0x10); FIELD(LuaRecord,Id,0x30); FIELD(LuaRecord,Flag,0x34); FIELD(LuaRecord,Argument,0x38);
struct LuaOwner { std::uint8_t Pad[0x40]; LuaRecord* First; LuaRecord* Last; };
FIELD(LuaOwner,First,0x40); FIELD(LuaOwner,Last,0x48);
struct CellNode { CellNode* Next; CellNode* Prev; std::uint32_t Coordinates; };
FIELD(CellNode,Next,0); FIELD(CellNode,Coordinates,0x10);
struct CellList { void* Pad; CellNode* Head; }; FIELD(CellList,Head,8);
struct GridLayer { float* Values; std::uint8_t Pad[0x10]; }; static_assert(sizeof(GridLayer)==0x18); FIELD(GridLayer,Values,0);
struct Grid { std::uint8_t Pad00[0x28]; GridLayer* Primary; std::uint8_t Pad30[0x28]; GridLayer* Alternate; std::uint8_t Pad60[0x50]; std::uint32_t Width; };
FIELD(Grid,Primary,0x28); FIELD(Grid,Alternate,0x58); FIELD(Grid,Width,0xb0);
struct Policy { std::uint8_t Pad00[0x48]; std::int32_t Layer; std::uint8_t Pad4c[0x16]; std::uint8_t IgnoreGates; };
FIELD(Policy,Layer,0x48); FIELD(Policy,IgnoreGates,0x62);
// alHModel fields: animation references and blend state (14012d020).
struct Model { std::uint8_t Pad00[0x30]; std::uint8_t Flags; std::uint8_t Pad31[0xb7]; void* Skeleton; std::uint8_t Padef[0x80]; std::uint32_t AnimationMode; std::uint8_t Pad174[4]; void* Animation; float Blend; std::uint8_t Pad184[4]; void* OtherAnimation; std::uint64_t OtherBlend; };
FIELD(Model,Flags,0x30); FIELD(Model,Skeleton,0xe8); FIELD(Model,AnimationMode,0x170); FIELD(Model,Animation,0x178); FIELD(Model,Blend,0x180); FIELD(Model,OtherAnimation,0x188); FIELD(Model,OtherBlend,0x190);
// GameObjectClass primary fields used by 14039ad40; behavior interface 1 is LocomotorBehaviorClass.
struct Object { std::uint8_t Pad00[0x2b0]; Object* Parent; std::uint8_t Pad2b8[0x7b]; std::uint8_t Locomotor; std::uint8_t Pad334[0x14]; std::uint8_t ParentKind; std::uint8_t Pad349[0x5f]; std::int32_t ActiveCount; };
FIELD(Object,Parent,0x2b0); FIELD(Object,Locomotor,0x333); FIELD(Object,ParentKind,0x348); FIELD(Object,ActiveCount,0x3a8);
// Intrusive GenericMultiLinkedList (head sentinel embedded at +8).
struct Link { Link* Next; Link* Prev; void* Membership; };
FIELD(Link,Next,0); FIELD(Link,Prev,8); FIELD(Link,Membership,0x10);
struct MembershipList { void* VTable; Link Head; std::uint8_t Pad20[0x28]; };
static_assert(sizeof(MembershipList)==0x48); FIELD(MembershipList,Head,8);
struct Scene { std::uint8_t Pad00[0xc8]; MembershipList Pending; };
FIELD(Scene,Pending,0xc8);
struct PacketPool { void* VTable; MembershipList Free; MembershipList Used; void* Storage; CRITICAL_SECTION Lock; };
FIELD(PacketPool,Free,8); FIELD(PacketPool,Used,0x50); FIELD(PacketPool,Storage,0x98); FIELD(PacketPool,Lock,0xa0);
struct PacketMembership { void* VTable; std::uint8_t Pad08[8]; void* RefVTable; };
FIELD(PacketMembership,RefVTable,0x10);
struct BuildTask { void* VTable; std::int32_t State; std::int32_t NextState; std::uint8_t Pad10[0x18]; std::uint8_t Repeat; std::uint8_t Pad29[3]; float Time; std::uint8_t Pad30[0x58]; void* Parameter1; std::uint32_t Parameter4; std::uint8_t Pad94[4]; void* Parameter2; void* Parameter3; std::uint8_t Pada8[0x32]; std::uint8_t Flag; };
FIELD(BuildTask,State,8); FIELD(BuildTask,NextState,0xc); FIELD(BuildTask,Repeat,0x28); FIELD(BuildTask,Time,0x2c); FIELD(BuildTask,Parameter1,0x88); FIELD(BuildTask,Parameter4,0x90); FIELD(BuildTask,Parameter2,0x98); FIELD(BuildTask,Parameter3,0xa0); FIELD(BuildTask,Flag,0xda);
struct PlayerKey { std::uint8_t Pad[0x4c]; std::int32_t Id; }; FIELD(PlayerKey,Id,0x4c);
struct ModeSystems { std::uint8_t Pad[0x18]; void* Systems; }; FIELD(ModeSystems,Systems,0x18);
struct ObjectVector { void* VTable; void** Data; std::int32_t Count; }; FIELD(ObjectVector,Data,8); FIELD(ObjectVector,Count,0x10);

struct LightningNode { LightningNode* Left; LightningNode* Parent; LightningNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1a[6]; std::uint64_t Key; void* Effect; };
static_assert(sizeof(LightningNode)==0x30); FIELD(LightningNode,Left,0); FIELD(LightningNode,Parent,8); FIELD(LightningNode,Right,0x10); FIELD(LightningNode,Nil,0x19); FIELD(LightningNode,Key,0x20); FIELD(LightningNode,Effect,0x28);
struct LightningMap { LightningNode* Head; std::uint64_t Count; }; FIELD(LightningMap,Head,0); FIELD(LightningMap,Count,8);
struct LightningManager { game_stl::String Filename; std::uint8_t Pad20[8]; std::uint8_t Loaded; std::uint8_t Pad29[0xaf]; LightningMap Effects; };
FIELD(LightningManager,Filename,0); FIELD(LightningManager,Loaded,0x28); FIELD(LightningManager,Effects,0xd8);

struct Thread { void* VTable; std::uint8_t Started; std::uint8_t Stopping; std::uint8_t Pad0a[6]; const char* Name; std::uintptr_t Handle; std::uint32_t Id; };
FIELD(Thread,VTable,0); FIELD(Thread,Started,8); FIELD(Thread,Stopping,9); FIELD(Thread,Name,0x10); FIELD(Thread,Handle,0x18); FIELD(Thread,Id,0x20);
struct ThreadRecord { const char* Name; std::uint32_t Id; };
static_assert(sizeof(ThreadRecord)==0x10); FIELD(ThreadRecord,Name,0); FIELD(ThreadRecord,Id,8);
struct ThreadRegistry { void* VTable; ThreadRecord* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(ThreadRegistry,Data,8); FIELD(ThreadRegistry,Count,0x10); FIELD(ThreadRegistry,Capacity,0x14);

struct SteamContext { std::uint8_t Pad[0x40]; void* Networking; }; FIELD(SteamContext,Networking,0x40);
struct SteamSocket { std::uint8_t Pad[0x10]; LightningMap Peers; std::uint64_t LocalPeer; };
FIELD(SteamSocket,Peers,0x10); FIELD(SteamSocket,LocalPeer,0x20);
struct SetupManager { std::uint8_t Pad[0xc8]; void** First; void** Last; };
FIELD(SetupManager,First,0xc8); FIELD(SetupManager,Last,0xd0);
struct GUIOwner { std::uint8_t Pad[0x2b70]; std::uint8_t Active; }; FIELD(GUIOwner,Active,0x2b70);
struct GUIPlayer { std::uint8_t Pad[0x70]; float Threshold; }; FIELD(GUIPlayer,Threshold,0x70);

}
namespace leaf {
void Resize_Byte_Vector_PF(void* self, std::int32_t count, std::uint8_t setCount, std::uint8_t copyOld) {
    auto* v=static_cast<Vector*>(self);
    if(count==0) ::foundation::free_dynamic_vector_storage(self);
    else {
        auto* old=v->Data;
        const auto bytes=static_cast<std::size_t>(static_cast<std::int64_t>(count));
        std::uint8_t* data;
        if(v->Capacity & 0x80000000u) {
            auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            if(old) data=static_cast<std::uint8_t*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes));
            else data=static_cast<std::uint8_t*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
        } else {
            data=reimpl::call<std::uint8_t*>(0x140769c9c,bytes);
            if(old) {
                if(copyOld) { auto n=Capacity(v); if(count<n) n=count; for(std::int32_t i=0;i<n;++i) data[i]=v->Data[i]; }
                reimpl::call<void>(0x140769c94,v->Data);
            }
        }
        v->Data=data;
        v->Capacity=(v->Capacity & 0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
        if(!old) v->Count=0; else if(v->Count>=count) v->Count=count;
    }
    if(setCount) v->Count=Capacity(v);
}
REIMPL_REPLACE(0x140139880,leaf::Resize_Byte_Vector_PF);
void Clear_Submesh_Vector_PF(void* self) { engine::graphics::Clear_Submeshes(self); }
void* Initialize_Bomber_State_PF(void* self) {
    auto* s=static_cast<BomberState*>(self);
    s->Flags=0; s->Owner=nullptr; s->Active=0;
    engine::modes::Install_Vector_Table(&s->Objects,engine::modes::Vector_Kind::Object_Pointers); s->Objects.Data=nullptr; s->Objects.Count=0; s->Objects.Capacity=0;
    s->Index=-1; s->Timeout=3600; s->Target=-1;
    engine::modes::Install_Vector_Table(&s->Targets,engine::modes::Vector_Kind::Object_Pointers); s->Targets.Data=nullptr; s->Targets.Count=0; s->Targets.Capacity=0;
    engine::modes::Install_Vector_Table(&s->States,engine::modes::Vector_Kind::Bomber_States); s->States.Data=nullptr; s->States.Count=0; s->States.Capacity=0;
    // All three buffers were just cleared: the compiled cleanup branches are unreachable.
    return self;
}
REIMPL_REPLACE(0x140492340,leaf::Initialize_Bomber_State_PF);
void Clear_Lua_Thread_Record_PF(void* self, std::int32_t index) {
    auto* s=static_cast<LuaOwner*>(self);
    if(index>=static_cast<std::int32_t>(s->Last-s->First)||index<0||!s->First[index].State) return;
    // Private recovered helper; rdx is the loaded Lua thread state.
    engine::lua::Remove_Thread_Root(self,s->First[index].State);
    LuaRecord empty; empty.State=nullptr; empty.Function=nullptr; empty.Name.Pointer=nullptr; empty.Name.Size=0; empty.Name.Capacity=15; empty.Id=0; empty.Flag=0; empty.Argument=nullptr;
    Move_Lua_Thread_Record_PB(s->First+index,&empty);
    if(empty.Argument) Release(empty.Argument);
    if(empty.Name.Capacity>=16) game_stl::Deallocate_Bytes(empty.Name.Pointer,empty.Name.Capacity+1);
    if(empty.Function) Release(empty.Function);
}
REIMPL_REPLACE(0x140245d40,leaf::Clear_Lua_Thread_Record_PF);
float Sum_Threat_Cells_PF(void* self, void* cells, void* player) {
    auto* grid=static_cast<Grid*>(self); auto* list=static_cast<CellList*>(cells); auto* policy=static_cast<Policy*>(player);
    auto* node=list->Head->Next; float sum=0.0f; bool direct=false;
    if(!policy->IgnoreGates) {
        auto* mode=game::Active_Game_Mode(); auto kind=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        mode=game::Active_Game_Mode();
        if(kind==2 && !engine::config::AI_Uses_Fog_Of_War(2)) direct=true;
        else { kind=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>(); if(kind==1 && !engine::config::AI_Uses_Fog_Of_War(1)) direct=true; }
    }
    if(direct) {
        if(node!=list->Head) {
            auto width=grid->Width; auto* values=grid->Primary[policy->Layer].Values;
            do { auto coordinates=node->Coordinates; node=node->Next; auto index=static_cast<std::int32_t>((coordinates&0xffff)+(coordinates>>16)*width); sum=sum+values[index]; } while(node!=list->Head);
        }
    } else {
        while(node!=list->Head) {
            auto coordinates=node->Coordinates; auto x=coordinates&0xffff; auto y=coordinates>>16;
            auto* layers=Grid_Cell_Has_Disallowed_Obstacle_PA(self,static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),player)?grid->Primary:grid->Alternate;
            node=node->Next; auto index=static_cast<std::int32_t>(y*grid->Width+x); sum=sum+layers[policy->Layer].Values[index];
        }
    }
    return sum;
}
REIMPL_REPLACE(0x140653e90,leaf::Sum_Threat_Cells_PF);
}

namespace leaf {
void Set_Model_Animation_PF(void* self, void* animation, float blend) {
    auto* s=static_cast<Model*>(self);
    if(animation) {
        // alRawAnim/alQuantizedAnim slot 8: 14019f3d0/1401a1c70, count in eax/rax.
        const auto count=static_cast<std::uint32_t>(Slot<std::uintptr_t(*)(void*)>(animation,8)(animation));
        if(engine::graphics::Skeleton_Count(s->Skeleton)!=count+1u) animation=nullptr;
    }
    s->AnimationMode=animation?1u:0u;
    if(s->Animation!=animation) {
        if(s->Animation) Release(s->Animation);
        s->Animation=animation;
        if(animation) Slot<std::uint32_t(*)(void*)>(animation,0)(animation);
    }
    s->Blend=blend;
    if(s->OtherAnimation) { Release(s->OtherAnimation); s->OtherAnimation=nullptr; }
    s->Flags|=0x20; s->OtherBlend=0;
}
REIMPL_REPLACE(0x14012d020,leaf::Set_Model_Animation_PF);
bool GameObject_Has_Active_Locomotion_PF(void* self) {
    auto* s=static_cast<Object*>(self);
    if(s->ActiveCount>0) return true;
    // GameObjectClass slot 2 (140395ac0) gets behavior interface 1.
    using Query=void*(*)(void*,std::int32_t);
    // LocomotorBehaviorClass slot 58: 14042cbf0 (AL), slot 70: 14013b7d0/14017dc70.
    using Test=std::uint8_t(*)(void*);
    if(s->Locomotor!=0xff) { auto* locomotor=Slot<Query>(self,2)(self,1); if(locomotor && Slot<Test>(locomotor,58)(locomotor)) return true; }
    auto* parent=s->Parent;
    if(parent && parent->ParentKind!=0xff && parent->Locomotor!=0xff) {
        auto* locomotor=Slot<Query>(parent,2)(parent,1);
        if(locomotor && Slot<Test>(locomotor,70)(locomotor) && Slot<Test>(locomotor,58)(locomotor)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x14039ad40,leaf::GameObject_Has_Active_Locomotion_PF);
std::uintptr_t Drain_Scene_Pending_PF(void* self){return engine::graphics::Drain_Scene_Pending(self);}
REIMPL_REPLACE(0x140199f60,leaf::Drain_Scene_Pending_PF);
std::uintptr_t Initialize_Build_Task_PF(void* self, void* a, void* b, void* c, std::uint32_t value, std::uint8_t flag) {
    auto* s=static_cast<BuildTask*>(self);
    s->Parameter4=value; s->Flag=flag; s->Parameter1=a; s->Parameter2=b; s->Parameter3=c;
    s->Repeat=1; s->NextState=0x11;
    // AIBuildTaskClass primary slot 1, 14064aec0: bool(self,event,state).
    using Dispatch=std::uintptr_t(*)(void*,std::int32_t,std::int32_t);
    auto result=Slot<Dispatch>(self,1)(self,2,s->State);
    int remaining=50;
    if(s->Repeat) {
        const float divisor=(1000.0f);
        while(s->Repeat && --remaining>=0) {
            s->Repeat=0; Slot<Dispatch>(self,1)(self,3,s->State);
            s->State=s->NextState;
            auto now=engine::timing::Clock_Ticks();
            s->Time=static_cast<float>(now-engine::timing::Clock_Origin())/divisor;
            result=Slot<Dispatch>(self,1)(self,2,s->State);
        }
    }
    return result;
}
REIMPL_REPLACE(0x140649200,leaf::Initialize_Build_Task_PF);
void Increment_Player_Behavior_Counters_PF() {
    auto* key=First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* player=reimpl::original<PlayerKey*(*)(void*,void*)>(0x140294d30)(::players::Primary_Field<void>(),key);
    float point[3]={0,0,0};
    auto* mode=*engine::modes::Manager_Field<ModeSystems*,0x38>();
    auto* objects=static_cast<ObjectVector*>(Filter_Objects_KX(mode->Systems,-1,-1,player->Id,point,0.0f,0x7fffffff,-1));
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* object=objects->Data[i];
        if(object) {
            Clear_Byte_6c_For_Kinds_5_To_10_Entry(object);
            // GameObjectClass slot 2, 140395ac0; BehaviorClass slot 24, Count_Up.
            using Query=BehaviorClass*(*)(void*,std::int32_t);
            auto* first=Slot<Query>(object,2)(object,9); if(first) first->Count_Up();
            auto* second=Slot<Query>(object,2)(object,10); if(second) second->Count_Up();
        }
    }
}
REIMPL_REPLACE(0x14033fe40,leaf::Increment_Player_Behavior_Counters_PF);
}

namespace leaf {
void Adjust_Collision_Heap_PF(void** first, std::int64_t hole, std::uint64_t count, void** value) {
    // CollisionClass and subclasses slot 12: 1405c7700, float(self).
    // Both COMISS/SETBE and COMISS/JBE include unordered (NaN).
    using Score=float(*)(void*);
    auto current=hole; const auto half=static_cast<std::int64_t>(count-1)>>1;
    while(current<half) {
        const auto child=current*2;
        void* left=first[child+1]; void* right=first[child+2];
        const float rightScore=Slot<Score>(right,12)(right);
        const float leftScore=Slot<Score>(left,12)(left);
        const auto selected=child+1+static_cast<std::int64_t>(!(leftScore>rightScore));
        first[current]=first[selected]; current=selected;
    }
    if(current==half && !(count&1)) { first[current]=first[count-1]; current=static_cast<std::int64_t>(count-1); }
    while(hole<current) {
        void* object=*value; const auto parent=(current-1)>>1; void* parentObject=first[parent];
        const float parentScore=Slot<Score>(parentObject,12)(parentObject);
        const float objectScore=Slot<Score>(object,12)(object);
        if(!(objectScore>parentScore)) break;
        first[current]=first[parent]; current=parent;
    }
    first[current]=*value;
}
REIMPL_REPLACE(0x140503e00,leaf::Adjust_Collision_Heap_PF);
std::uintptr_t Move_Lightning_References_PF(void* self, std::int32_t destination, std::int32_t source, std::uint32_t count) {
    auto* vector=static_cast<Vector*>(self);
    if(!count) return 0;
    if(vector->Capacity&0x80000000u) {
        // Original tail forwards memcpy/memmove's destination pointer in rax.
        return reinterpret_cast<std::uintptr_t>(std::memmove(reinterpret_cast<void**>(vector->Data)+destination,reinterpret_cast<void**>(vector->Data)+source,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count))<<3)));
    }
    if(static_cast<std::int32_t>(count)<=0) return 0;
    std::int64_t to=destination, from=source, step=1;
    if(source<destination) {
        to=static_cast<std::int32_t>(static_cast<std::uint32_t>(destination)-1u+count);
        from=static_cast<std::int32_t>(static_cast<std::uint32_t>(source)-1u+count); step=-1;
    }
    std::uintptr_t result=0;
    do {
        auto** data=reinterpret_cast<void**>(vector->Data);
        result=reinterpret_cast<std::uintptr_t>(data);
        auto** target=data+to; auto** origin=data+from;
        void* old=*target; void* next=*origin;
        if(old!=next) {
            // SpecialAbilityDataPackClass::Effects_1a8 contains LightningEffectClass refs.
            // Primary slots 0/1: 1401f92b0/1401f92c0.
            if(old) { result=Release(old); next=*origin; }
            *target=next;
            if(next) result=Slot<std::uint32_t(*)(void*)>(next,0)(next);
        }
        to+=step; from+=step;
    } while(--count);
    return result;
}
REIMPL_REPLACE(0x1406fd720,leaf::Move_Lightning_References_PF);
}

namespace leaf {
void Clear_Lightning_Manager_PF(void* self) {
    auto* manager=static_cast<LightningManager*>(self);
    if(manager->Loaded!=1) return;
    while(manager->Effects.Count) {
        auto* node=manager->Effects.Head->Left;
        void* effect=node->Effect;
        // LightningEffectClass prototypes: 140481a00 constructs them via 1407dc420.
        // Primary RefCountClass slots 0/1, 1401f92b0/1401f92c0.
        if(effect) { Slot<std::uint32_t(*)(void*)>(effect,0)(effect); Release(effect); }
        auto* removed=static_cast<LightningNode*>(Extract_Tree_Node_LH(&manager->Effects,node));
        if(removed->Effect) Release(removed->Effect);
        game_stl::Game_Delete(removed,0x30);
    }
    manager->Filename.Size=0;
    if(manager->Filename.Capacity>=16) manager->Filename.Pointer[0]=0; else manager->Filename.Buffer[0]=0;
    manager->Loaded=0;
}
REIMPL_REPLACE(0x1404828d0,leaf::Clear_Lightning_Manager_PF);
}

namespace leaf {

}

namespace leaf {
void Close_Steam_Peer_PF(void* self, std::uint64_t peer) {
    static_cast<engine::steam::Steam_Socket*>(self)->Close_Peer(peer);
}
REIMPL_REPLACE(0x14006bc00,leaf::Close_Steam_Peer_PF);
void Detach_Setup_Models_Body_PF(void* self) {
    auto* manager=static_cast<SetupManager*>(self);
    auto** last=manager->Last; auto** first=manager->First;
    for(std::int32_t index=0;index<static_cast<std::int32_t>(last-first);++index) {
        void* model=first[index];
        if(model) {
            // ModelClass slot 10 (14025b990): GameObjectClass* Get_Owner().
            void* object=Slot<void*(*)(void*)>(model,10)(model);
            if(object) {
                Detach_Animated_Resource_NY(model);
                void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
                // SceneClass/SimpleSceneClass/RtsSceneClass slot 6, 140267c10: remove ModelClass*.
                if(scene) Slot<std::uintptr_t(*)(void*,void*)>(scene,6)(scene,model);
            }
        }
        last=manager->Last; first=manager->First;
    }
    if(last-first!=0) {
        for(auto** item=first;item!=last;++item) if(*item) {engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(*item));*item=nullptr;}
        manager->Last=first;
    }
}
void Detach_Setup_Models_PF(void* self){engine::modes::Clear_Setup_Models(self);}
REIMPL_REPLACE(0x1403be2a0,leaf::Detach_Setup_Models_PF);
std::uintptr_t Update_GUI_Threshold_Colors_PF(void* self) {
    if(!static_cast<GUIOwner*>(self)->Active) return 0;
    void* icon=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x3c3));
    void* label=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x3c2));
    auto* player=static_cast<GUIPlayer*>(leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>()));
    // BaseComponentClass slot 37: TextComponentClass 140354a90 and TextButtonComponentClass
    // 140354a60 tail-forward RGBA bytes to 1401f9470; other subclasses use 14001fa90.
    // Slot 16 Enable(byte): Base 14034b7c0, Button 14034b7e0, Shell 14034b8b0.
    using Color=std::uintptr_t(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t);
    using Enable=std::uintptr_t(*)(void*,std::uint8_t);
    const bool dim=*engine::config::Game_Constants_Field<float,0x12140>()>player->Threshold;
    // COMISS/JBE takes the bright path for unordered comparisons as well.
    const std::uint8_t labelColor=dim?0xa0:0xff;
    Slot<Color>(label,37)(label,labelColor,labelColor,labelColor,0xff,1);
    Slot<Enable>(icon,16)(icon,dim?1:0);
    const std::uint8_t iconColor=dim?0x40:0xff;
    return Slot<Color>(icon,37)(icon,iconColor,iconColor,iconColor,0xff,1);
}
REIMPL_REPLACE(0x1403e79b0,leaf::Update_GUI_Threshold_Colors_PF);
}
