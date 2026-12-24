#include "game/gameobject/registry_resources.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/render/camera_geometry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_dc/leaf_api_dc.hpp"
#include "game/leaf/leaf_fa/leaf_api_fa.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/video/playback.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/audio/speech_database.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/net/connection.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Indirect-call recovery group pq. Original names unknown where descriptive.
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_compare.hpp"
#include "leaf_api_pq.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/net/bit_stream.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include <bit>
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t slot) { return (*reinterpret_cast<F* const*>(p))[slot]; }
// RefCountClass slots 0/1, 1401f92b0/1401f92c0, uint32(this).
std::uint32_t Add(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
HANDLE Heap() { return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Heap_Free(void* p) { (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(Heap(),0,p); }
void* Heap_Allocate(std::size_t n) { return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,n); }
void* Heap_Reallocate(void* p,std::size_t n) { return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,p,n); }
void Free(void* p,std::uint32_t flags) { if(flags&0x80000000U) Heap_Free(p); else reimpl::call<void>(0x140769c94,p); }
template<class T> struct Dynamic { void* VTable; T* Data; std::int32_t Count; std::uint32_t Flags; };
using Pointers=Dynamic<void*>;
FIELD(Pointers,VTable,0); FIELD(Pointers,Data,8); FIELD(Pointers,Count,0x10); FIELD(Pointers,Flags,0x14); static_assert(sizeof(Pointers)==0x18);
template<class T> std::int32_t Capacity(const Dynamic<T>* v) { return static_cast<std::int32_t>(v->Flags<<1)>>1; }
template<class T> void Set_Capacity(Dynamic<T>* v,std::int32_t n) { v->Flags=(v->Flags&0x80000000U)|(static_cast<std::uint32_t>(n)&0x7fffffffU); }
std::size_t Allocation_Bytes(std::uint64_t count,std::uint64_t stride,std::uint64_t cookie=0) {
    constexpr auto maximum=std::numeric_limits<std::uint64_t>::max();
    if(count>maximum/stride) return maximum;
    auto bytes=count*stride; return bytes>maximum-cookie ? maximum : bytes+cookie;
}
struct Cookie { std::uint64_t Count; }; FIELD(Cookie,Count,0);
void Destroy_Pointers(Pointers& v) {gameobject::Destroy_Registry_Vector(&v,gameobject::Registry_Vector::Pointers);}
struct Owned_Pointers : Pointers {
    Owned_Pointers(){Data=nullptr;Count=0;Flags=0;gameobject::Install_Registry_Vector_Table(this,gameobject::Registry_Vector::Pointers);}
    ~Owned_Pointers(){Destroy_Pointers(*this);}
};
static_assert(sizeof(Owned_Pointers)==0x18);
void Init_Guard(std::uintptr_t address,std::uintptr_t destructor) {
    auto** blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    struct Epoch { std::uint8_t Padding[0xd4]; std::int32_t Value; }; FIELD(Epoch,Value,0xd4);
    if(*reimpl::at<std::int32_t>(address)<=reinterpret_cast<Epoch*>(blocks[index])->Value) return;
    reimpl::call<void>(0x14076a054,reimpl::at<void>(address));
    if(*reimpl::at<std::int32_t>(address)==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor)); reimpl::call<void>(0x140769ff4,reimpl::at<void>(address)); }
}
// Render vertex/index batch; all fields from 140157800.
// Separate trailing layout avoids a zero-length array.
struct RenderBatchFull { std::uint8_t Gap[0x168]; void* Vertices; void* Indices; std::int32_t VertexCount,IndexCount; std::uint8_t Gap180[0x70]; float Transform[12]; void* Texture; std::uint8_t Gap228[0x48]; std::uint8_t FirstSampler,SecondSampler; };
FIELD(RenderBatchFull,Vertices,0x168); FIELD(RenderBatchFull,Indices,0x170); FIELD(RenderBatchFull,VertexCount,0x178); FIELD(RenderBatchFull,IndexCount,0x17c); FIELD(RenderBatchFull,Transform,0x1f0); FIELD(RenderBatchFull,Texture,0x220); FIELD(RenderBatchFull,FirstSampler,0x270); FIELD(RenderBatchFull,SecondSampler,0x271);
// alD3dTerrainRenderer effect caches, 140190070/14018fe80.
struct WaterTexture { std::uint8_t Gap[0x40]; void* Identity; }; FIELD(WaterTexture,Identity,0x40);
struct TerrainSource { std::uint8_t Gap[0x208]; WaterTexture* Water; }; FIELD(TerrainSource,Water,0x208);
struct TerrainEffects { void* VTable; TerrainSource* Source; std::uint8_t Gap10[0x50]; void* WaterEffect; std::uint32_t WaterVersion; std::int32_t Reflection,Refraction,Bump0,Bump1,Base; void* WaterIdentity; void* WaterCopy; void* CrustEffect; std::uint32_t CrustVersion; std::int32_t CrustBase,Crust,CrustBump; void* IceEffect; std::uint32_t IceVersion; std::int32_t Ice,IceReflection,IceBump; void* DiffuseEffect; std::uint32_t DiffuseVersion; std::int32_t Diffuse,Blend,Normal; std::uint8_t GapD8[0x30]; void* ExtraEffect; std::uint32_t ExtraVersion; };
FIELD(TerrainEffects,Source,8); FIELD(TerrainEffects,WaterEffect,0x60); FIELD(TerrainEffects,WaterVersion,0x68); FIELD(TerrainEffects,Reflection,0x6c); FIELD(TerrainEffects,Refraction,0x70); FIELD(TerrainEffects,Bump0,0x74); FIELD(TerrainEffects,Bump1,0x78); FIELD(TerrainEffects,Base,0x7c); FIELD(TerrainEffects,WaterIdentity,0x80); FIELD(TerrainEffects,WaterCopy,0x88); FIELD(TerrainEffects,CrustEffect,0x90); FIELD(TerrainEffects,CrustVersion,0x98); FIELD(TerrainEffects,CrustBase,0x9c); FIELD(TerrainEffects,Crust,0xa0); FIELD(TerrainEffects,CrustBump,0xa4); FIELD(TerrainEffects,IceEffect,0xa8); FIELD(TerrainEffects,IceVersion,0xb0); FIELD(TerrainEffects,Ice,0xb4); FIELD(TerrainEffects,IceReflection,0xb8); FIELD(TerrainEffects,IceBump,0xbc); FIELD(TerrainEffects,DiffuseEffect,0xc0); FIELD(TerrainEffects,DiffuseVersion,0xc8); FIELD(TerrainEffects,Diffuse,0xcc); FIELD(TerrainEffects,Blend,0xd0); FIELD(TerrainEffects,Normal,0xd4); FIELD(TerrainEffects,ExtraEffect,0x108); FIELD(TerrainEffects,ExtraVersion,0x110);
// alD3dEffect / alD3dEffectInstance slot 13: 1401b15a0/14018ce90, uint32(this).
std::uint32_t Version(void* p) { return Slot<std::uint32_t(*)(void*)>(p,13)(p); }
// Packet state map node, 64-byte state record, vector owner; 14024f780.
struct StateRecord { std::uint8_t Gap[0x10]; game_stl::String Name; std::uint8_t Rest[0x10]; }; FIELD(StateRecord,Name,0x10); static_assert(sizeof(StateRecord)==0x40);
struct StateOwner { std::uint8_t Gap[0x40]; StateRecord* First; StateRecord* Last; }; FIELD(StateOwner,First,0x40); FIELD(StateOwner,Last,0x48);
struct StateNode { StateNode* Next; StateNode* Previous; std::int32_t Key; std::uint8_t Gap[4]; StateOwner* Value; }; FIELD(StateNode,Previous,8); FIELD(StateNode,Key,0x10); FIELD(StateNode,Value,0x18);
struct Bucket { StateNode* First; StateNode* Last; }; FIELD(Bucket,First,0); FIELD(Bucket,Last,8); static_assert(sizeof(Bucket)==16);
struct ConnectionOwner { void* Unknown; void* Connection; }; FIELD(ConnectionOwner,Connection,8);
std::int32_t State_Count(StateOwner* p) { return static_cast<std::int32_t>(p->Last-p->First); }
// SceneClass's intrusive membership list (ModelClass member at +10).
struct ModelMember { void* VTable; std::uint8_t Gap[8]; void* Membership; }; FIELD(ModelMember,Membership,0x10);
struct ModelLink { ModelLink* Next; ModelLink* Previous; void* Owner; void* Member; }; FIELD(ModelLink,Previous,8); FIELD(ModelLink,Member,0x18);
struct Scene { std::uint8_t Gap[0x20]; ModelLink Sentinel; }; FIELD(Scene,Sentinel,0x20);
void Append_Model(Pointers* v,void* p) {
    if(v->Count>=Capacity(v)) {
        auto capacity=Capacity(v); auto step=std::max(capacity/10,10);
        auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(step));
        auto* old=v->Data;
        if(!count) { if(old) { Free(old,v->Flags); v->Data=nullptr; v->Flags&=0x80000000U; v->Count=0; } }
        else {
            const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count)); void** data;
            if(v->Flags&0x80000000U) data=static_cast<void**>(old?Heap_Reallocate(old,n*8):Heap_Allocate(n*8));
            else { data=reimpl::call<void**>(0x140769c9c,Allocation_Bytes(n,8)); if(old) { auto limit=std::min(count,Capacity(v)); for(std::int32_t i=0;i<limit;++i) data[i]=v->Data[i]; reimpl::call<void>(0x140769c94,v->Data); } }
            v->Data=data; Set_Capacity(v,count); if(!old) v->Count=0; else if(v->Count>=count) v->Count=count;
        }
    }
    v->Data[v->Count]=p; ++v->Count;
}
// Selection record and nested DynamicVectorClass<int>, 1402b6fa0.
struct SelectionRecord { std::int32_t ObjectID,Index,Kind; std::uint8_t Gap[4]; Dynamic<std::int32_t> Values; std::int32_t TargetID; std::uint8_t Gap2C[4]; game_stl::String Name; std::uint8_t Enabled; std::uint8_t Tail[7]; };
FIELD(SelectionRecord,ObjectID,0); FIELD(SelectionRecord,Index,4); FIELD(SelectionRecord,Kind,8); FIELD(SelectionRecord,Values,0x10); FIELD(SelectionRecord,TargetID,0x28); FIELD(SelectionRecord,Name,0x30); FIELD(SelectionRecord,Enabled,0x50); static_assert(sizeof(SelectionRecord)==0x58);
using SelectionVector=Dynamic<SelectionRecord>;
void Construct(SelectionRecord& r) { engine::modes::Install_Vector_Table(&r.Values,engine::modes::Vector_Kind::Indices); r.Values.Data=nullptr; r.Values.Count=0; r.Values.Flags=0x80000000U; r.ObjectID=0x3fffff; r.Index=-1; r.Kind=-1; r.TargetID=0x3fffff; game_stl::Construct_Empty(&r.Name); r.Enabled=0; }
using NestedVector=Dynamic<Pointers>;
// Mode owner/registry, GameObjectClass type and container pointers.
struct ModeRecord { std::uint32_t ID; }; FIELD(ModeRecord,ID,0);
struct Mode { std::uint8_t Gap[0x18]; void* Registry; }; FIELD(Mode,Registry,0x18);
struct ObjectType;
struct ObjectListOwner { std::uint8_t Gap[8]; Pointers Objects; }; FIELD(ObjectListOwner,Objects,8);
struct Object { std::uint8_t Gap[0xb8]; void* Lists; std::uint8_t GapC0[8]; ObjectListOwner* Container; std::uint8_t GapD0[0x1c8]; ObjectType* Type; std::uint8_t Gap2A0[0x95]; std::uint8_t CombatInterface; std::uint8_t Gap336[0x6a]; std::uint8_t Flags; };
FIELD(Object,Lists,0xb8); FIELD(Object,Container,0xc8); FIELD(Object,Type,0x298); FIELD(Object,CombatInterface,0x335); FIELD(Object,Flags,0x3a0);
struct ModeObjects { std::uint8_t Gap[0xc0]; Pointers Objects; }; FIELD(ModeObjects,Objects,0xc0);
// 140452170's source strings at +390; object type's name at +f8.
struct NamedType { std::uint8_t Gap[0xf8]; game_stl::String Name; }; FIELD(NamedType,Name,0xf8);
struct NameFilter { std::uint8_t Gap[0x390]; game_stl::Vector<game_stl::String> Names; }; FIELD(NameFilter,Names,0x390);
struct FlaggedType { std::uint8_t Gap[0x1f]; std::uint8_t Flag; }; FIELD(FlaggedType,Flag,0x1f);
struct TypeEntry { std::uintptr_t Key; FlaggedType* Type; }; FIELD(TypeEntry,Type,8); static_assert(sizeof(TypeEntry)==16);
struct CombatType { std::uint8_t Gap[0x958]; TypeEntry* First; std::int32_t FirstCount; std::uint8_t Gap964[0x14]; TypeEntry* Second; std::int32_t SecondCount; };
FIELD(CombatType,First,0x958); FIELD(CombatType,FirstCount,0x960); FIELD(CombatType,Second,0x978); FIELD(CombatType,SecondCount,0x980);
struct CombatSide { std::uint8_t Gap[0x30]; void* Special; void* Flagged; std::uint8_t Gap40[0x18]; game_stl::Vector<void*> Objects; std::uint8_t Tail[0x48]; }; FIELD(CombatSide,Special,0x30); FIELD(CombatSide,Flagged,0x38); FIELD(CombatSide,Objects,0x58); static_assert(sizeof(CombatSide)==0xb8);
struct CombatOwner { std::uint8_t Gap[0x80]; CombatSide Sides[2]; }; FIELD(CombatOwner,Sides,0x80);
void Assign_Reference(void** target,void** source) { if(target!=source) { if(*target) Release(*target); void* p=*source; *target=p; if(p) Add(p); } }
// BaseCombatantClass/CombatantBehaviorClass slot 46 1406021a0 -> object;
// slot 29 14025b990/140638930/1406cc0b0 -> type, all pointer(this).
void* Combat_Object(void* p) { return Slot<void*(*)(void*)>(p,46)(p); }
void* Combat_Type(void* p) { return Slot<void*(*)(void*)>(p,29)(p); }

// MSVC partition loop. Keep predicate calls/swaps in original order, including
// the three-way rotation when the right scan reaches the end.
template<class Compare> void Partition(void*** result,void** first,void** last,void** pivot,Compare compare) {
    auto* high=pivot+1;
    while(first<pivot) { if(compare(pivot[-1],*pivot)||compare(*pivot,pivot[-1])) break; --pivot; }
    while(high<last) { if(compare(*high,*pivot)||compare(*pivot,*high)) break; ++high; }
    auto* right=high; auto* left=pivot;
    for(;;) {
        while(right<last) {
            if(compare(*pivot,*right)) { ++right; continue; }
            if(compare(*right,*pivot)) break;
            if(high!=right) std::swap(*high,*right);
            ++high; ++right;
        }
        while(first<left) {
            auto* previous=left-1;
            if(compare(*previous,*pivot)) { --left; continue; }
            if(compare(*pivot,*previous)) break;
            --pivot; if(pivot!=previous) std::swap(*pivot,*previous);
            --left;
        }
        if(left==first) {
            if(right==last) { result[0]=pivot; result[1]=high; return; }
            if(high!=right) std::swap(*pivot,*high);
            ++high; std::swap(*pivot,*right); ++pivot; ++right;
        } else {
            --left;
            if(right==last) {
                --pivot;
                if(left==pivot) { --high; std::swap(*pivot,*high); }
                else { const auto value=*left; *left=*pivot; *pivot=value; --high; *pivot=*high; *high=value; }
            } else { std::swap(*right,*left); ++right; }
        }
    }
}

// Tactical GUI pause state and BaseComponentClass fields, 14031fcd0.
struct PauseGUI { std::uint8_t Gap[0x2968]; std::int32_t State; }; FIELD(PauseGUI,State,0x2968);
struct PauseComponent { std::uint8_t Gap[0xac]; std::int32_t Timer; std::uint8_t GapB0[4]; std::int32_t Duration; std::uint8_t GapB8[8]; std::uint8_t Flags; };
FIELD(PauseComponent,Timer,0xac); FIELD(PauseComponent,Duration,0xb4); FIELD(PauseComponent,Flags,0xc0);
// Small signed-byte vector and GameObjectClass behavior dispatch indexes.
struct SmallBehaviors { BehaviorClass** Data; std::uint64_t Unknown; std::int8_t Count,Capacity; std::uint8_t Gap[6]; };
FIELD(SmallBehaviors,Data,0); FIELD(SmallBehaviors,Count,0x10); FIELD(SmallBehaviors,Capacity,0x11); static_assert(sizeof(SmallBehaviors)==0x18);
struct BehaviorOwner { std::uint8_t Gap[0x278]; SmallBehaviors Behaviors; std::int32_t PeriodicCount; std::uint8_t Gap294[0x24]; void* Registry; std::uint8_t Gap2C0[0x71]; std::uint8_t InterfaceIndexes[107]; std::uint8_t Gap39C[2]; std::uint8_t Registered; };
FIELD(BehaviorOwner,Behaviors,0x278); FIELD(BehaviorOwner,PeriodicCount,0x290); FIELD(BehaviorOwner,Registry,0x2b8); FIELD(BehaviorOwner,InterfaceIndexes,0x331); FIELD(BehaviorOwner,Registered,0x39e);
// PlanetForcePerceptualEvaluatorClass callback owner, ctor 1406d7e50,
// subclasses constructed by 1406d8e60/1406d8ef0.
struct ForceEvaluator { void* VTable; std::uint8_t Gap[0x90]; Object* Planet; }; FIELD(ForceEvaluator,Planet,0x98);
struct PerceptionContext { std::uint8_t Gap[0x50]; void* Player; }; FIELD(PerceptionContext,Player,0x50);
struct Perception { std::uint8_t Gap[0x58]; PerceptionContext* Context; }; FIELD(Perception,Context,0x58);
struct PlanetLists { std::uint8_t Gap[0x158]; Object** Planets; std::int32_t Count; }; FIELD(PlanetLists,Planets,0x158); FIELD(PlanetLists,Count,0x160);
struct Player { std::uint8_t Gap[0x84]; std::uint32_t ID; }; FIELD(Player,ID,0x84);
struct ForceEntry { std::uintptr_t Key; ObjectType* Type; std::int32_t Count; std::uint8_t Tail[4]; }; FIELD(ForceEntry,Type,8); FIELD(ForceEntry,Count,0x10); static_assert(sizeof(ForceEntry)==0x18);
struct ForceTypes { std::uint8_t Gap[0x1648]; std::uint64_t Categories; std::uint8_t Gap1650[0xa78]; ForceEntry* First; ForceEntry* Last; };
FIELD(ForceTypes,Categories,0x1648); FIELD(ForceTypes,First,0x20c8); FIELD(ForceTypes,Last,0x20d0);
bool Force_Matches(void* self,std::size_t slot,void* object,void* player) {
    // PlanetEnemy/FriendlyForcePerceptualEvaluatorClass slot 11:
    // 1406de1f0/1406de210; slot 12: 1406de230/1406de2d0.
    // Both take (this,object/type,player) and return a predicate in AL.
    return Slot<bool(*)(void*,void*,void*)>(self,slot)(self,object,player);
}
// Swept object bounds, 1406b3b00. Three input vectors, then the two
// endpoint squares and their union; the record allocated by 1406b4810 is 0x5c.
struct Vec2 { float X,Y; }; FIELD(Vec2,X,0); FIELD(Vec2,Y,4); static_assert(sizeof(Vec2)==8);
struct Vec3 { float X,Y,Z; }; FIELD(Vec3,X,0); FIELD(Vec3,Y,4); FIELD(Vec3,Z,8);
struct Rect { float X,Y,Width,Height; }; FIELD(Rect,X,0); FIELD(Rect,Y,4); FIELD(Rect,Width,8); FIELD(Rect,Height,12); static_assert(sizeof(Rect)==16);
struct Sweep { std::uint32_t Kind; Vec2 Start,End; float Radius,Width,Height; Vec2 Direction; Rect Bounds,StartBounds,EndBounds; std::uint32_t ID; };
FIELD(Sweep,Kind,0); FIELD(Sweep,Start,4); FIELD(Sweep,End,0xc); FIELD(Sweep,Radius,0x14); FIELD(Sweep,Width,0x18); FIELD(Sweep,Height,0x1c); FIELD(Sweep,Direction,0x20); FIELD(Sweep,Bounds,0x28); FIELD(Sweep,StartBounds,0x38); FIELD(Sweep,EndBounds,0x48); FIELD(Sweep,ID,0x58); static_assert(sizeof(Sweep)==0x5c);
struct SweepObject { std::uint8_t Gap[0x8c]; float Facing; std::uint8_t Gap90[0x208]; void* Type; std::uint8_t Gap2A0[0xde]; std::uint8_t Interface; }; FIELD(SweepObject,Facing,0x8c); FIELD(SweepObject,Type,0x298); FIELD(SweepObject,Interface,0x37e);
struct SweepType { std::uint8_t Gap[0x54]; std::uint8_t Flag4,Flag32,Flag8,Flag16; std::uint8_t Gap58[0x168c]; float OffsetX,OffsetY; };
FIELD(SweepType,Flag4,0x54); FIELD(SweepType,Flag32,0x55); FIELD(SweepType,Flag8,0x56); FIELD(SweepType,Flag16,0x57); FIELD(SweepType,OffsetX,0x16e4); FIELD(SweepType,OffsetY,0x16e8);
struct SweepTransform { float AxisX[2]; float AxisY[2]; Vec2 Position; Vec2 Extents; }; FIELD(SweepTransform,AxisX,0); FIELD(SweepTransform,AxisY,8); FIELD(SweepTransform,Position,0x10); FIELD(SweepTransform,Extents,0x18); static_assert(sizeof(SweepTransform)==0x20);

#undef FIELD
}
namespace leaf {
std::uint64_t Submit_Render_Batch_PQ(void* self) {
    auto* batch=static_cast<RenderBatchFull*>(self);
    auto thread=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if(thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return thread;
    void* vertices; void* indices;
    reimpl::original<std::uint8_t(*)(std::int32_t,void**,std::uint32_t,void**)>(0x14013d5a0)(batch->VertexCount,&vertices,static_cast<std::uint32_t>(batch->IndexCount),&indices);
    std::memmove(vertices,batch->Vertices,static_cast<std::size_t>(static_cast<std::int64_t>(batch->VertexCount)*36));
    std::memmove(indices,batch->Indices,static_cast<std::size_t>(static_cast<std::int64_t>(batch->IndexCount)*2));
    Set_Global_Stage_Transform_PP(0,1,batch->Transform);
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,batch->Texture,batch->FirstSampler,batch->SecondSampler);
    reimpl::original<std::uint8_t(*)(std::uint64_t,std::uint64_t,std::uint64_t,std::uint64_t)>(0x14013d5e0)(0,7,0,0);
    return Set_Global_Stage_Transform_PP(0,0,nullptr);
}
REIMPL_REPLACE(0x140157800,leaf::Submit_Render_Batch_PQ);

bool Send_State_Records_PQ(void* /*unused*/,void* self,void* input) {
    auto key=static_cast<BitStreamClass*>(input)->Read_Bits(32);
    auto seed=(key^0xdeadbeefU)&0x7fffffffU;
    auto hash=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    if(hash<0) hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffffU);
    auto* sentinel=*engine::lua::Instance_Registry_Field<StateNode*,0x8>();
    auto* buckets=*engine::lua::Instance_Registry_Field<Bucket*,0x18>();
    auto& bucket=buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&*engine::lua::Instance_Registry_Field<std::uint64_t,0x30>()];
    auto* node=bucket.Last;
    if(node!=sentinel) {
        while(node->Key>static_cast<std::int32_t>(key)) { if(node==bucket.First) { node=sentinel; break; } node=node->Previous; }
        if(node!=sentinel && node->Key<static_cast<std::int32_t>(key)) node=sentinel;
    }
    auto bits=(static_cast<std::uint32_t>(State_Count(node->Value))+4U)*64U;
    auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),static_cast<std::int32_t>(bits)));
    if(!packet) return false;
    // PacketClass slot 0 Reset, 14023bf90 (void(this)).
    Slot<void(*)(void*)>(packet,0)(packet);
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
    packet->Write_Bits(0x19,32);
    std::uint32_t count=0;
    if(node!=*engine::lua::Instance_Registry_Field<StateNode*,0x8>() && node->Value) count=reimpl::original<std::uint32_t(*)(void*)>(0x140245650)(node->Value);
    packet->Write_Bits(key,32); packet->Write_Bits(count,32);
    for(std::int32_t i=0;i<State_Count(node->Value);++i) {
        auto* record=static_cast<game_stl::String*>(Get_Record64_Payload(node->Value,i));
        if(record->Size) { packet->Write_Bits(static_cast<std::uint32_t>(i),32); auto* value=Get_Record64_Payload(node->Value,i); reimpl::original<bool(*)(void*,const void*)>(0x140204e20)(packet,value); }
    }
    // Query_Typed_Ref 140209ef0 returns the predicate in AL.
    return leaf::Query_Connection_Reliable(static_cast<ConnectionOwner*>(self)->Connection,packet,nullptr);
}
REIMPL_REPLACE(0x14024f780,leaf::Send_State_Records_PQ);
void* SceneClass_Collect_Visible_Models_PQ(void* self,void* planes) {
    Init_Guard(0x140b0a180,0x1407ee780);
    auto* output=reimpl::at<Pointers>(0x140a16c90); output->Count=0;
    auto* scene=static_cast<Scene*>(self);
    for(auto* link=scene->Sentinel.Previous;link!=&scene->Sentinel;link=link->Previous) {
        auto* member=static_cast<ModelMember*>(link->Member);
        auto* model=member?reinterpret_cast<ModelMember*>(reinterpret_cast<std::uintptr_t>(member)-offsetof(ModelMember,Membership)):nullptr;
        if(model) { alignas(16) std::uint8_t bounds[0x20]; std::uint32_t mask=0; ModelClass_World_Bounds_OV(model,bounds);
            if(::engine::graphics::Classify_Frustum_Box(planes,bounds,&mask)!=1) Append_Model(output,model);
        }
    }
    return output;
}
REIMPL_REPLACE(0x140267360,leaf::SceneClass_Collect_Visible_Models_PQ);
void** Partition_Pointer_Callback_PQ(void*** result,void** first,void** last,std::uintptr_t(*compare)(const void*,const void*)) {
    auto* middle=first+((last-first)>>1); auto* end=last-1;
    if(end-first>40) { auto step=(end-first+1)>>3; Median_Of_Three_Pointers_OV(first,first+step,first+2*step,compare); Median_Of_Three_Pointers_OV(middle-step,middle,middle+step,compare); Median_Of_Three_Pointers_OV(end-2*step,end-step,end,compare); Median_Of_Three_Pointers_OV(first+step,middle,end-step,compare); }
    else Median_Of_Three_Pointers_OV(first,middle,end,compare);
    Partition(result,first,last,middle,[compare](void* a,void* b) { return static_cast<std::uint8_t>(compare(a,b))!=0; });
    return reinterpret_cast<void**>(result);
}
REIMPL_REPLACE(0x140298e80,leaf::Partition_Pointer_Callback_PQ);
void Resize_Selection_Records_PQ(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    auto* v=static_cast<SelectionVector*>(self);
    if(!count) reimpl::original<void(*)(void*)>(0x14029c710)(self);
    else {
        auto* old=v->Data; SelectionRecord* data; const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        if(v->Flags&0x80000000U) data=static_cast<SelectionRecord*>(old?Heap_Reallocate(old,n*0x58):Heap_Allocate(n*0x58));
        else { auto* block=reimpl::call<Cookie*>(0x140769c9c,Allocation_Bytes(n,0x58,8)); data=nullptr;
            if(block) { block->Count=n; data=reinterpret_cast<SelectionRecord*>(block+1); for(std::uint64_t i=0;i<n;++i) Construct(data[i]); }
            if(old) { if(copyOld) { const auto limit=std::min(count,Capacity(v)); for(std::int32_t i=0;i<limit;++i) reimpl::original<void*(*)(void*,void*)>(0x14029b350)(data+i,v->Data+i); } if(v->Data) Delete_Selection_Records_OU(v->Data,3); }
        }
        v->Data=data; Set_Capacity(v,count); if(!old) v->Count=0; else if(v->Count>=count) v->Count=count;
    }
    if(setCount) v->Count=Capacity(v);
}
REIMPL_REPLACE(0x1402b6fa0,leaf::Resize_Selection_Records_PQ);

void* Find_Mode_Object_Type_PQ(void* key,void* type) {
    if(!type) return nullptr;
    auto* record=static_cast<ModeRecord*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>())); if(!record) return nullptr;
    auto* mode=static_cast<Mode*>(leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),key)); if(!mode) return nullptr;
    // GameModeClass slot 31: galactic 14017dc70 true, land/space 14013b7d0 false, bool(this).
    if(!Slot<bool(*)(void*)>(mode,31)(mode) || !mode->Registry) return nullptr;
    auto* object=static_cast<Object*>(collision::Find_Object_By_Id(mode->Registry,record->ID)); if(!object || !object->Lists) return nullptr;
    auto* lists=static_cast<ModeObjects*>(object->Lists);
    if(reinterpret_cast<std::uintptr_t>(&lists->Objects)==0) return nullptr;
    for(std::int32_t i=0;i<lists->Objects.Count;++i) { auto* item=lists->Objects.Data[i]; if(!item) continue;
        Owned_Pointers children;
        Append_Contained_Objects_CF(item,&children,1); void* found=nullptr;
        const auto count=children.Count;
        for(std::int32_t j=0;j<count && !found;++j) { auto* candidate=static_cast<Object*>(children.Data[j]); if(!candidate) continue;
            if(candidate->Type==type) { found=candidate; break; }
            auto* owner=candidate->Container;
            if(owner && reinterpret_cast<std::uintptr_t>(&owner->Objects)!=0) { const auto nestedCount=owner->Objects.Count; for(std::int32_t k=0;k<nestedCount;++k) { auto* nested=static_cast<Object*>(owner->Objects.Data[k]); if(nested && nested->Type==type) { found=nested; break; } } }
        }
        if(found) return found;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14035d930,leaf::Find_Mode_Object_Type_PQ);
std::uint32_t Matches_Contained_Type_Name_PQ(void* self,void* object) {
    auto* s=static_cast<NameFilter*>(self);
    if(!object || s->Names.First==s->Names.Last) return 1;
    Owned_Pointers sources,children;
    // GameObjectClass slot 2 Get_Interface, 140395ac0, pointer(this,int32).
    auto* fleet=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,3);
    for(std::int32_t i=0;i<=2;++i) reimpl::original<void(*)(void*,void*,std::int32_t,void*)>(0x1403f9370)(fleet,object,i,&sources);
    bool found=false;
    for(std::int32_t i=0;i<sources.Count && !found;++i) { children.Count=0; Append_Contained_Objects_CF(sources.Data[i],&children,1);
        for(std::int32_t j=0;j<children.Count && !found;++j) for(std::uint32_t k=0;k<static_cast<std::uint64_t>(s->Names.Last-s->Names.First);++k) {
            auto* type=reimpl::original<NamedType*(*)(void*)>(0x1403973b0)(children.Data[j]); const auto& name=s->Names.First[k];
            if(name.Size==type->Name.Size && foundation::Compare_Byte_Spans(name.c_str(),type->Name.c_str(),name.Size)==0) { found=true; break; }
        }
    }
    return found?1U:0U;
}
REIMPL_REPLACE(0x140452170,leaf::Matches_Contained_Type_Name_PQ);
void** Partition_Collisions_PQ(void*** result,void** first,void** last,std::uint8_t /*unused*/) {
    auto* middle=first+((last-first)>>1); auto* end=last-1;
    if(end-first>40) { auto step=(end-first+1)>>3; Sort_Three_Collisions_PN(first,first+step,first+2*step); Sort_Three_Collisions_PN(middle-step,middle,middle+step); Sort_Three_Collisions_PN(end-2*step,end-step,end); Sort_Three_Collisions_PN(first+step,middle,end-step); }
    else Sort_Three_Collisions_PN(first,middle,end);
    // CollisionClass slot 12 1405c7700, float(this). JA implements strict
    // greater-than and treats unordered values as equivalent in this partition.
    Partition(result,first,last,middle,[](void* a,void* b) { auto* saved=b; float left=Slot<float(*)(void*)>(a,12)(a); float right=Slot<float(*)(void*)>(saved,12)(saved); return right>left; });
    return reinterpret_cast<void**>(result);
}
REIMPL_REPLACE(0x140503af0,leaf::Partition_Collisions_PQ);
std::uint32_t Select_Combat_Representatives_PQ(void* self,std::int32_t index) {
    auto* side=static_cast<CombatOwner*>(self)->Sides+index;
    auto count=static_cast<std::int32_t>(side->Objects.Last-side->Objects.First);
    for(std::int32_t i=0;i<count;++i) {
        auto* object=static_cast<Object*>(Combat_Object(side->Objects.First[i]));
        auto* type=static_cast<CombatType*>(object->CombatInterface==0xff ? reimpl::original<void*(*)(void*)>(0x1403973b0)(object) : Combat_Type(side->Objects.First[i]));
        void* target=Resolve_Target_Or_Self_Entry(type);
        if(reimpl::original<bool(*)(void*)>(0x140375270)(target)) Assign_Reference(&side->Special,side->Objects.First+i);
        bool flagged=false;
        const auto firstCount=type->FirstCount;
        for(std::int32_t j=0;j<firstCount;++j) if(type->First[j].Type->Flag) { flagged=true; break; }
        if(!flagged) { const auto secondCount=type->SecondCount; for(std::int32_t j=0;j<secondCount;++j) if(type->Second[j].Type->Flag) { flagged=true; break; } }
        if(flagged) Assign_Reference(&side->Flagged,side->Objects.First+i);
        count=static_cast<std::int32_t>(side->Objects.Last-side->Objects.First);
    }
    return static_cast<std::uint32_t>(count);
}
REIMPL_REPLACE(0x14060c3b0,leaf::Select_Combat_Representatives_PQ);

std::uintptr_t Enter_Paused_GUI_PQ(void* self) {
    auto* s=static_cast<PauseGUI*>(self);
    if(s->State==1) return 0;
    auto* manager=engine::modes::Manager_Field<void,0x0>();
    if(leaf_c::Kind_Is_1_2_Or_4(reinterpret_cast<leaf_c::Kind18Object*>(manager))) return 0;
    // 1402f4a80 leaves residual integer RAX; pass it through per indirect rule 5.
    if(s->State==2) return reimpl::original<std::uintptr_t(*)(void*)>(0x1402f4a80)(self);
    s->State=1;
    auto* mode=game::Active_Game_Mode();
    const auto kind=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(!kind) Decrement_Pause_Count_BT(manager,1);
    else if(*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) { *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=0; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0; }
    Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),0);
    Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>()); Resume_Ready_Samples(audio::Primary_Audio_Field<void,0x68>()); Resume_Streams_After_Pause_BW(audio::Primary_Audio_Field<void,0xf40>());
    Decrement_Count_Clamped(audio::Speech_Field<void,0x0>()); Decrement_Count_Clamped(static_cast<void*>(&audio::Weather_Audio()));
    mode=game::Active_Game_Mode(); bool tactical=mode&&mode->Is_Tactical();
    auto* component=reinterpret_cast<PauseComponent*>(leaf_c::Global_Table72_Value(tactical?0x26d:0x26a));
    if(component) { component->Flags&=0xef; component->Duration=0; component->Timer=0;
        // BaseComponentClass slot 19: button 140355190, others 14001fa90, void(this).
        Slot<void(*)(void*)>(component,19)(component);
    }
    mode=game::Active_Game_Mode(); tactical=mode&&mode->Is_Tactical();
    component=reinterpret_cast<PauseComponent*>(leaf_c::Global_Table72_Value(tactical?0x26c:0x26b));
    if(component) {
        // Slot 16 14034b7c0/14034b7e0/14034b8b0, (this,uint8).
        Slot<void(*)(void*,std::uint8_t)>(component,16)(component,0);
        float color[4]; engine::graphics::Color_Constructor<void*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,255);
        // Slot 2 140351750/140351930/140351600 accepts a float RGBA pointer.
        Slot<void(*)(void*,const float*)>(component,2)(component,color);

    }
    component=reinterpret_cast<PauseComponent*>(leaf_c::Global_Table72_Value(0x2ab));
    // Slot 15 14034cda0/14034cdb0: preserve residual RAX on the tail.
    return component?Slot<std::uintptr_t(*)(void*,std::uint8_t)>(component,15)(component,1):0;
}
REIMPL_REPLACE(0x14031fcd0,leaf::Enter_Paused_GUI_PQ);
void* Attach_Named_Behaviors_PQ(void* self,void* input,std::uint8_t deferAttach) {
    auto* owner=static_cast<BehaviorOwner*>(self); auto* names=static_cast<Dynamic<game_stl::String>*>(input);
    for(std::int32_t i=0;i<names->Count;++i) {
        auto* behavior=static_cast<BehaviorClass*>(Create_Named_Behavior_NL(names->Data+i)); if(!behavior) continue;
        Attach_Behavior_PU(self,behavior,deferAttach);
    }
    return input; // RAX reloaded from the saved vector after every iteration.
}
REIMPL_REPLACE(0x14038cb30,leaf::Attach_Named_Behaviors_PQ);
bool Evaluate_Planet_Force_PQ(void* self,void* perception,double* output) {
    auto* s=static_cast<ForceEvaluator*>(self);
    // GameObjectClass slot 2, Get_Interface (140395ac0).
    if(!s->Planet || !Slot<void*(*)(void*,std::int32_t)>(s->Planet,2)(s->Planet,3)) return false;
    auto* members=static_cast<Pointers*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(s->Planet)); if(!members) return false;
    std::uint64_t mask=UINT64_MAX; Lookup_Lua_Pointer_Bits_NL(perception,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
    auto* player=static_cast<Perception*>(perception)->Context->Player; *output=0.0;
    for(std::int32_t i=0;i<members->Count;++i) {
        auto* object=static_cast<Object*>(members->Data[i]);
        if(object && !(object->Flags&2) && Force_Matches(self,11,object,player)) {
            auto* type=reimpl::original<ForceTypes*(*)(void*)>(0x1403973b0)(object);
            if(mask&type->Categories) *output=static_cast<double>(Get_Type_Scaled_Value_MC(type))+*output;
        }
    }
    if(Force_Matches(self,11,s->Planet,player)) {
        auto* lists=static_cast<PlanetLists*>(s->Planet->Lists); if(!lists) return false;
        for(std::int32_t i=0;i<lists->Count;++i) { auto* planet=lists->Planets[i]; if(!planet) continue;
            // GameObjectClass owning-player index is +58.
            struct Owned { std::uint8_t Gap[0x58]; std::uint32_t Owner; }; static_assert(offsetof(Owned,Owner)==0x58);
            auto* owner=::players::Native_Index_Lookup<Player*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),reinterpret_cast<Owned*>(planet)->Owner); if(!owner) continue;
            const auto id=owner->ID; auto count=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140373f40)(planet->Type,id);
            for(std::int32_t j=0;j<count;++j) {
                auto* type=static_cast<ForceTypes*>(Category_Value_With_Fallback_BZ(planet->Type,id,j));
                if(type && (mask&type->Categories)) {
                    auto amount=Find_Tier_Value_BW(planet->Type,id,type);
                    const float units=static_cast<float>(static_cast<std::int32_t>(amount));
                    *output=static_cast<double>(Get_Type_Scaled_Value_MC(type)*units)+*output;
                }
            }
        }
    }
    // PlanetEnemy/Friendly slot 16, 14017dc70/14013b7d0, bool(this).
    if(*output>0.0 && Slot<bool(*)(void*)>(self,16)(self)) {
        auto* type=reinterpret_cast<ForceTypes*>(s->Planet->Type); const auto count=static_cast<std::int32_t>(type->Last-type->First);
        for(std::int32_t i=0;i<count;++i) { auto* entry=reinterpret_cast<ForceTypes*>(reinterpret_cast<ForceTypes*>(s->Planet->Type)->First[i].Type);
            if(entry && Force_Matches(self,12,entry,player) && (mask&entry->Categories)) {
                const auto value=reinterpret_cast<ForceTypes*>(s->Planet->Type)->First[i].Count;
                *output=static_cast<double>(static_cast<float>(value))+*output;
            }
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406d95d0,leaf::Evaluate_Planet_Force_PQ);
std::uintptr_t Build_Swept_Object_Bounds_PQ(void* self,std::uint32_t id,const void* start,const void* end,const void* fallback,float expansion,bool(*callback)(void*,void*,void*)) {
    auto* s=static_cast<Sweep*>(self); s->ID=id;
    auto* mode=static_cast<Mode*>(static_cast<void*>(game::Active_Game_Mode()));
    auto* object=static_cast<SweepObject*>(collision::Find_Object_By_Id(mode->Registry,id)); if(!object) return 0;
    auto* type=static_cast<SweepType*>(object->Type); if(!type) return 0;
    auto* a=static_cast<const Vec3*>(start); auto* b=static_cast<const Vec3*>(end);
    if(game::Active_Game_Mode()->Get_Sub_Mode_Type()==game::SubGameModeType::Space) s->Kind=(a->X==b->X && a->Y==b->Y && a->Z==b->Z)?2U:1U;
    else {
        s->Kind=2;
        auto* locomotor=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,1);
        // LocomotorInterface slot 53, 14042cc60 / Fleet 14013b7d0, bool(this).
        if(locomotor && Slot<bool(*)(void*)>(locomotor,53)(locomotor)) s->Kind=1;
    }
    if(type->Flag4) s->Kind=4; else if(type->Flag8) s->Kind=8; else if(type->Flag16) s->Kind=16; else if(type->Flag32) s->Kind=32;
    // The local is exactly 0x20 bytes (rsp+20 .. rsp+40 in the original).
    SweepTransform local;
    if(object->Interface!=0xff) {
        s->Radius=GameObject_Get_Bounds_Radius_OV(object); s->Width=s->Radius; s->Height=s->Radius; s->Direction={1.0f,0.0f};
        // Original single-precision order: (pi * 2 / 360) * facing.
        float angle=(3.1415927410125732421875f*2.0f)/360.0f; // 1408007dc, 1408007d4, 1408007f4
        angle=angle*object->Facing;
        const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000U;
        float cosine=exponent>0x1d000000U?foundation::Cosine(angle):1.0f;
        float sine=exponent>0x1d000000U?foundation::Sine(angle):angle;
        float x=cosine*type->OffsetX-sine*type->OffsetY;
        float y=cosine*type->OffsetY+sine*type->OffsetX;
        s->Start={x+a->X,y+a->Y}; s->End={x+b->X,y+b->Y};
        s->StartBounds={(x+a->X)-s->Radius,(y+a->Y)-s->Radius,s->Radius*2.0f,s->Radius*2.0f};
        s->EndBounds={(x+b->X)-s->Radius,(y+b->Y)-s->Radius,s->Radius*2.0f,s->Radius*2.0f};
    } else if(callback) {
        reimpl::original<void*(*)(void*)>(0x14020cfb0)(&local);
        // Callback forwarded by 1406b4810/1406b5cb0: (object,32-byte transform,sweep), AL predicate.
        if(callback(object,&local,self)) {
            local.Extents.X=local.Extents.X+expansion; local.Extents.Y=local.Extents.Y+expansion;
            s->Width=local.Extents.X; s->Height=local.Extents.Y;
            float radius=foundation::Square_Root(local.Extents.Y*local.Extents.Y+local.Extents.X*local.Extents.X);
            s->Direction={local.AxisX[0],local.AxisX[1]}; s->Start=local.Position; s->End=local.Position; s->Radius=radius;
            s->EndBounds={local.Position.X-radius,local.Position.Y-radius,radius*2.0f,radius*2.0f}; s->StartBounds=s->EndBounds;
        }
    } else {
        float offsetX=tiny::Float_Field_Product<0x658,0x16c4>(type);
        float offsetY=tiny::Float_Field_Product<0x658,0x16c8>(type);
        s->Radius=leaf_fa::Length_Of_Float_Pair_Entry(object,&s->Width,&s->Height);
        s->Height=expansion+s->Height; s->Width=expansion+s->Width;
        s->Start={a->X,a->Y}; s->End={b->X,b->Y}; s->Direction={s->End.X-s->Start.X,s->End.Y-s->Start.Y};
        Normalize_Vec2_In_Place_DC_Entry(&s->Direction);
        float length=foundation::Square_Root(s->Direction.X*s->Direction.X+s->Direction.Y*s->Direction.Y);
        if(length==0.0f) s->Direction=*static_cast<const Vec2*>(fallback);
        float y=offsetX*s->Direction.Y+offsetY*s->Direction.X;
        float x=offsetY*(-s->Direction.Y)+offsetX*s->Direction.X;
        s->Start.Y=y+s->Start.Y; s->Start.X=x+s->Start.X;
        s->End.X=x+s->End.X; s->End.Y=y+s->End.Y;
        s->EndBounds={s->End.X-s->Radius,s->End.Y-s->Radius,s->Radius*2.0f,s->Radius*2.0f};
        s->StartBounds={s->Start.X-s->Radius,s->Start.Y-s->Radius,s->Radius*2.0f,s->Radius*2.0f};
    }
    auto* united=reinterpret_cast<Rect*>(Union_Positive_Rectangles_CA(reinterpret_cast<float*>(&local),reinterpret_cast<const float*>(&s->StartBounds),reinterpret_cast<const float*>(&s->EndBounds)));
    s->Bounds=*united; return reinterpret_cast<std::uintptr_t>(united);
}
REIMPL_REPLACE(0x1406b3b00,leaf::Build_Swept_Object_Bounds_PQ);

} // namespace leaf

namespace engine::ai {
bool Planet_Callback_6d95d0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Force_PQ(self,context,const_cast<double*>(output)))!=0;}
}
