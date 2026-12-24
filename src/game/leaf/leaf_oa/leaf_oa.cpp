#include "game/gameobject/type_lifetime.hpp"
#include <cstdio>
#include "game/application/content_title.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/modes/manager.hpp"
// Recovery group oa; original names unknown except RTTI classes named below.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_oa.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
// DynamicVectorClass layout, confirmed by the allocator branches in the assigned routines.
template<class T> struct VectorOA { void* Vtable; T* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(sizeof(VectorOA<int>)==0x18);
static_assert(offsetof(VectorOA<int>,Vtable)==0);
static_assert(offsetof(VectorOA<int>,Data)==8);
static_assert(offsetof(VectorOA<int>,Count)==0x10);
static_assert(offsetof(VectorOA<int>,Flags)==0x14);
std::int32_t Capacity(std::uint32_t flags) { return std::bit_cast<std::int32_t>(flags<<1)>>1; }
std::uint32_t Growth(std::uint32_t flags) {
    auto n=Capacity(flags);
    return std::uint32_t(n)+std::uint32_t(std::max(n/10,10));
}
HANDLE Process_Heap() { return GetProcessHeap(); }
void Free_Array(void* data,bool heap) {
    if(heap) HeapFree(Process_Heap(),0,data);
    else reimpl::call<void>(0x140769c94,data);
}
template<class T> void Clear_Vector(VectorOA<T>* v) {
    if(v->Data) {
        Free_Array(v->Data,(v->Flags>>31)!=0);
        v->Flags&=0x80000000u; v->Data=nullptr; v->Count=0;
    }
}
void* Allocate_Array(std::int32_t count,std::uint64_t stride,bool heap,void* old) {
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    if(heap) {
        auto h=Process_Heap();
        if(old) return HeapReAlloc(h,0,old,n*stride);
        return HeapAlloc(h,0,n*stride);
    }
    return reimpl::call<void*>(0x140769c9c,n>std::numeric_limits<std::uint64_t>::max()/stride ? ~std::uint64_t{0} : n*stride);
}
// Key/value records in 140212a10. Default initialization occurs only on the new[] path.
struct KeyValue { std::int32_t Key; std::uint32_t Value; };
static_assert(sizeof(KeyValue)==8);
static_assert(offsetof(KeyValue,Key)==0 && offsetof(KeyValue,Value)==4);
void Initialize(KeyValue& r) { r.Key=-1; r.Value=0; }
void Initialize(std::int32_t&) {}
// Persistent trade route record. Padding at +4/+14 is not initialized by its constructor.
struct TradeRoute { std::uint32_t Destination; std::uint32_t Padding04; void* Object; std::int32_t Source; std::uint32_t Padding14; void* Link; };
static_assert(sizeof(TradeRoute)==0x20);
static_assert(offsetof(TradeRoute,Destination)==0 && offsetof(TradeRoute,Object)==8);
static_assert(offsetof(TradeRoute,Source)==0x10 && offsetof(TradeRoute,Link)==0x18);
void Initialize(TradeRoute& r) { r.Destination=0; r.Object=nullptr; r.Source=-1; r.Link=nullptr; }
// Inlined DynamicVector growth: copy the old CAPACITY, not just the active prefix.
template<class T> std::int32_t Ensure_Space(VectorOA<T>* v) {
    auto index=v->Count;
    if(index<Capacity(v->Flags)) return index;
    auto requested=std::bit_cast<std::int32_t>(Growth(v->Flags));
    if(!requested) {
        if(v->Data) { Clear_Vector(v); index=0; }
        return index;
    }
    auto* old=v->Data;
    const bool heap=(v->Flags>>31)!=0;
    auto* fresh=static_cast<T*>(Allocate_Array(requested,sizeof(T),heap,old));
    if(!heap) {
        if(fresh) for(std::uint64_t i=0,n=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));i<n;++i) Initialize(fresh[i]);
        if(old) {
            for(std::int32_t i=0,n=std::min(requested,Capacity(v->Flags));i<n;++i) fresh[i]=v->Data[i];
            Free_Array(v->Data,false);
        }
    }
    v->Data=fresh;
    v->Flags=(v->Flags&0x80000000u)|(std::uint32_t(requested)&0x7fffffffu);
    index=old ? std::min(v->Count,requested) : 0;
    return index;
}
template<class F> F Slot(void* object,std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
// Lobby entry stride and comparisons are evidenced by 1400fe5a4 / 1400fe6d9.
struct LobbyRecord { std::uint8_t Pad00[0x98]; std::int32_t Player; std::uint8_t Pad9c[0x9c]; std::int32_t Team; std::uint8_t Pad13c[0x9c]; };
static_assert(sizeof(LobbyRecord)==0x1d8);
static_assert(offsetof(LobbyRecord,Player)==0x98 && offsetof(LobbyRecord,Team)==0x138);
// Owner's trade vector starts at +0x50, evidenced by 1404ba3dd.
struct RouteOwner { std::uint8_t Pad00[0x50]; VectorOA<TradeRoute> Routes; };
static_assert(offsetof(RouteOwner,Routes)==0x50);
}
namespace leaf {
bool Validate_Lobby_Teams_OA(void* first,void* second,std::int32_t* reason) {
    auto* a=static_cast<VectorOA<LobbyRecord>*>(first);
    if(static_cast<VectorOA<LobbyRecord>*>(second)->Count!=0) { *reason=3; return false; }
    const bool sharedTeams=*reimpl::at<std::int32_t>(0x140a11f8c)==1;
    VectorOA<std::int32_t> teams;
    reimpl::original<void*(*)(void*,bool,std::int32_t)>(0x14001e520)(&teams,true,a->Count);
    if(sharedTeams) {
        bool missing=false;
        for(std::int32_t i=0;i<a->Count;++i) {
            const auto team=a->Data[i].Team;
            if(team==-1) { missing=true; continue; }
            bool found=false;
            if(teams.Data) for(std::int32_t j=0;j<teams.Count;++j) if(teams.Data[j]==team) { found=true; break; }
            if(found) continue;
            if(teams.Count>=Capacity(teams.Flags)) foundation::set_dword_vector_capacity(&teams,Growth(teams.Flags),0,1);
            teams.Data[teams.Count++]=team;
        }
        const bool result=teams.Count>1;
        if(!result) *reason=missing ? 2 : 1;
        if(teams.Data) Free_Array(teams.Data,(teams.Flags>>31)!=0);
        return result;
    }
    const std::int64_t count=a->Count;
    for(std::int64_t i=0;i<count;++i) {
        auto& entry=a->Data[i];
        if(entry.Team==-1) { *reason=2; if(teams.Data) Free_Array(teams.Data,(teams.Flags>>31)!=0); return false; }
        for(std::int64_t j=i+1;j<count;++j) {
            const auto& other=a->Data[j];
            if(entry.Player==other.Player) {
                if(entry.Team!=other.Team) { *reason=0; if(teams.Data) Free_Array(teams.Data,(teams.Flags>>31)!=0); return false; }
            } else if(entry.Team==other.Team) { *reason=1; if(teams.Data) Free_Array(teams.Data,(teams.Flags>>31)!=0); return false; }
        }
    }
    if(teams.Data) Free_Array(teams.Data,(teams.Flags>>31)!=0);
    return true;
}
REIMPL_REPLACE(0x1400fe510,leaf::Validate_Lobby_Teams_OA);

void Reallocate_Dword_Vector_Empty_OA(void* object) {
    auto* v=static_cast<VectorOA<std::int32_t>*>(object);
    const auto capacity=Capacity(v->Flags);
    Clear_Vector(v);
    if(capacity!=0) {
        v->Data=static_cast<std::int32_t*>(Allocate_Array(capacity,4,(v->Flags>>31)!=0,nullptr));
        v->Flags=(v->Flags&0x80000000u)|(std::uint32_t(capacity)&0x7fffffffu);
        v->Count=0;
    }
}
REIMPL_REPLACE(0x140138f90,leaf::Reallocate_Dword_Vector_Empty_OA);

bool Load_Key_Value_Vector_OA(void* object,void* input) {
    auto* v=static_cast<VectorOA<KeyValue>*>(object);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::int32_t version=0;
    Clear_Vector(v);
    KeyValue record{-1,0};
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            reader->Open_Micro_Chunk();
            if(reader->Cur_Micro_Chunk_Id()==0) reader->Read(&version,4,nullptr);
            reader->Close_Micro_Chunk();
        } else if(id==1) {
            while(reader->Open_Micro_Chunk()) {
                const auto micro=reader->Cur_Micro_Chunk_Id();
                if(micro==1) reader->Read(&record.Key,4,nullptr);
                else if(micro==2) reader->Read(&record.Value,4,nullptr);
                reader->Close_Micro_Chunk();
            }
            auto index=Ensure_Space(v);
            v->Count=static_cast<std::int32_t>(std::uint32_t(index)+1);
            v->Data[index].Key=record.Key; v->Data[index].Value=record.Value;
        } else if(id==2) { reader->Close_Chunk(); return true; }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x140212a10,leaf::Load_Key_Value_Vector_OA);

void Append_Global_Dword_Vector_OA(const std::int32_t* values,std::int32_t count) {
    auto* v=reinterpret_cast<VectorOA<std::int32_t>*>(events::Pending_Landing_Unit_Ids());
    if(!values || !count) { Clear_Vector(v); return; }
    for(std::int64_t i=0;i<count;++i) {
        const auto index=Ensure_Space(v);
        v->Count=index;
        v->Data[index]=values[i];
        v->Count=static_cast<std::int32_t>(std::uint32_t(v->Count)+1);
    }
}
REIMPL_REPLACE(0x14032ba40,leaf::Append_Global_Dword_Vector_OA);

bool Load_Trade_Route_Links_OA(void* object,void* input) {
    auto* owner=static_cast<RouteOwner*>(object);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    Clear_Vector(&owner->Routes);
    // The original copies uninitialized padding in the two stack records.
    // Keep those bytes as padding rather than inventing game fields.
    TradeRoute record;
    std::int32_t count;
    reader->Open_Micro_Chunk(); reader->Read_Dword(&count,nullptr); reader->Close_Micro_Chunk();
    for(std::int32_t i=0;i<count;++i) {
        reader->Open_Micro_Chunk(); record.Source=0; reader->Read_Dword(&record.Source,nullptr); reader->Close_Micro_Chunk();
        reader->Open_Micro_Chunk(); record.Destination=0; reader->Read_Dword(&record.Destination,nullptr); reader->Close_Micro_Chunk();
        record.Object=nullptr; record.Link=nullptr;
        const auto index=Ensure_Space(&owner->Routes);
        owner->Routes.Count=index;
        std::memcpy(&owner->Routes.Data[index],&record,sizeof record);
        ++owner->Routes.Count;
    }
    return true;
}
REIMPL_REPLACE(0x1404ba3d0,leaf::Load_Trade_Route_Links_OA);
} // namespace leaf

namespace {
// TacticalAIManagerClass, constructor 1405f4be0 installs vtable 1408a8948.
struct TacticalManager {
    void* Vtable; std::uint8_t Diagnostics[0x20]; void* Player;
    std::int32_t Index; std::int32_t Mode;
    void* Systems[6]; std::uint8_t Flag68; std::uint8_t Loaded;
};
static_assert(offsetof(TacticalManager,Vtable)==0);
static_assert(offsetof(TacticalManager,Player)==0x28);
static_assert(offsetof(TacticalManager,Index)==0x30 && offsetof(TacticalManager,Mode)==0x34);
static_assert(offsetof(TacticalManager,Systems)==0x38);
static_assert(offsetof(TacticalManager,Flag68)==0x68 && offsetof(TacticalManager,Loaded)==0x69);
// Tree/list headers used by PlanetaryDataPackClass and the AI scoring owner.
struct Tree { statics::TreeNodeLayout* Head; std::uint64_t Size; };
static_assert(offsetof(Tree,Head)==0 && offsetof(Tree,Size)==8);
struct TaggedTree { Tree Nodes; std::uint64_t Extra; std::uint16_t Flags; std::uint8_t Padding[6]; };
static_assert(sizeof(TaggedTree)==0x20);
static_assert(offsetof(TaggedTree,Nodes)==0 && offsetof(TaggedTree,Extra)==0x10 && offsetof(TaggedTree,Flags)==0x18);
// AI scoring owner, original name unknown: map offsets confirmed in 1406946c0.
#pragma pack(push,4)
struct ScoreOwner {
    void* Object; std::uint32_t Mask; std::int32_t Index; std::uint32_t State; std::uint8_t Pad14[4];
    TaggedTree First; TaggedTree Second; std::uint32_t Count; std::uint8_t Pad5c[4]; TaggedTree Third;
    std::int32_t TargetIndex; std::uint64_t Result; std::uint8_t Pad8c[4]; Tree Values;
    VectorOA<float> FirstFloats; VectorOA<float> SecondFloats;
};
#pragma pack(pop)
static_assert(offsetof(ScoreOwner,Object)==0 && offsetof(ScoreOwner,Mask)==8 && offsetof(ScoreOwner,Index)==0xc);
static_assert(offsetof(ScoreOwner,State)==0x10 && offsetof(ScoreOwner,First)==0x18 && offsetof(ScoreOwner,Second)==0x38);
static_assert(offsetof(ScoreOwner,Count)==0x58 && offsetof(ScoreOwner,Third)==0x60);
static_assert(offsetof(ScoreOwner,TargetIndex)==0x80 && offsetof(ScoreOwner,Result)==0x84 && offsetof(ScoreOwner,Values)==0x90);
static_assert(offsetof(ScoreOwner,FirstFloats)==0xa0 && offsetof(ScoreOwner,SecondFloats)==0xb8);
void Clear_Score_Tree(Tree* tree) {
    auto* head=tree->Head;
    (+[](void* tree,void* allocator,statics::TreeNodeLayout* node)->void{::engine::modifiers::Erase_Modifier_Tree(tree,allocator,static_cast<void*>(node));})(tree,tree,head->Parent);
    head->Parent=head; head->Left=head; head->Right=head; tree->Size=0;
}
void Destroy_Score_Tree(TaggedTree* tree) {
    Clear_Score_Tree(&tree->Nodes);
    tree->Extra=0; tree->Flags=0;
    (+[](void* tree,void* allocator,statics::TreeNodeLayout* node)->void{::engine::modifiers::Erase_Modifier_Tree(tree,allocator,static_cast<void*>(node));})(&tree->Nodes,&tree->Nodes,tree->Nodes.Head->Parent);
    reimpl::call<void>(0x140769c94,tree->Nodes.Head,std::uint64_t{0x40});
}
}
namespace leaf {
std::uint32_t TacticalAIManager_Load_OA(void* object,void* input,std::uint8_t flag) {
    auto* self=static_cast<TacticalManager*>(object);
    (void)flag; // 14064c2e0 does not read r8; its published entry has two parameters.
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1;
    // Slots 4..9, 1405f52e0/1405f5230/1405f5360/1405f51e0/1405f52b0/1405f5390:
    // all are factories taking only this and returning a ServicedAISystemClass*.
    // Slot 10 (1405f55f0) takes (this,int32,AIPlayerClass*) and returns AL.
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                    case 0: reader->Read(&self->Loaded,1,nullptr); break;
                    case 1: reader->Read(&self->Mode,4,nullptr); break;
                    case 2: reader->Read(&self->Index,4,nullptr); break;
                    case 7: reader->Read(&self->Flag68,1,nullptr); break;
                    default: break;
                }
                reader->Close_Micro_Chunk();
            }
            success&=1;
        } else if(id<=6) {
            auto* system=Slot<void*(*)(void*)>(self,id+3)(self);
            self->Systems[id-1]=system;
            if(system){
                const auto loaded=ServicedAISystem_Load_Chunks_NS(system,reader);
                if(!loaded)std::fprintf(stderr,"Fork AI load failed: mode=%d system=%u\n",self->Mode,unsigned(id));
                success&=static_cast<std::uint8_t>(loaded);
            }
        }
        reader->Close_Chunk();
    }
    if(!self->Loaded) Slot<bool(*)(void*,std::int32_t,void*)>(self,10)(self,self->Mode,self->Player);
    return success;
}
REIMPL_REPLACE(0x1405f5680,leaf::TacticalAIManager_Load_OA);

void Destroy_Score_Owner_OA(void* object) {
    auto* self=static_cast<ScoreOwner*>(object);
    self->Mask=0x3fffff; self->Index=-1; self->Object=nullptr; self->State=0;
    Clear_Score_Tree(&self->First.Nodes); Clear_Score_Tree(&self->Second.Nodes);
    self->Count=0; Clear_Score_Tree(&self->Third.Nodes); self->TargetIndex=-1;
    reimpl::original<void(*)(void*)>(0x140695440)(&self->Values);
    self->Result=0;
    Clear_Vector(&self->SecondFloats); Clear_Vector(&self->FirstFloats);
    gameobject::Install_Type_Vector_Table(&self->SecondFloats, gameobject::Type_Vector_Kind::Floats); Clear_Vector(&self->SecondFloats);
    gameobject::Install_Type_Vector_Table(&self->FirstFloats, gameobject::Type_Vector_Kind::Floats); Clear_Vector(&self->FirstFloats);
    auto* head=self->Values.Head;
    for(auto* node=head->Parent;node->IsNil==0;) {
        reimpl::original<void(*)(void*,void*,statics::TreeNodeLayout*)>(0x1401b9a80)(&self->Values,&self->Values,node->Right);
        auto* left=node->Left;
        reimpl::call<void>(0x140769c94,node,std::uint64_t{0x20}); node=left;
    }
    reimpl::call<void>(0x140769c94,self->Values.Head,std::uint64_t{0x20});
    Destroy_Score_Tree(&self->Third); Destroy_Score_Tree(&self->Second); Destroy_Score_Tree(&self->First);
}
REIMPL_REPLACE(0x1406946c0,leaf::Destroy_Score_Owner_OA);
} // namespace leaf

namespace {
// BaseComponentClass: alpha setters (slot 4) and renderers (slot 13) in
// Icon/Button/Text/Bar components; table entries from 140347b50 share this base.
struct Component { void* Vtable; std::uint8_t Pad08[0x80]; void* Model; std::uint8_t Pad90[0x10]; std::int32_t ModelIndex; std::uint8_t Pada4[0x18]; std::int32_t Layer; };
static_assert(offsetof(Component,Vtable)==0 && offsetof(Component,Model)==0x88);
static_assert(offsetof(Component,ModelIndex)==0xa0 && offsetof(Component,Layer)==0xbc);
// Tactical GUI state, offsets read in 140300a00 and 140314360.
struct GUIState {
    std::uint8_t Pad00[0x560]; VectorOA<Component*> Lines;
    Component* Left; Component* Middle; Component* Right;
    std::uint8_t Pad590[8]; std::int32_t Timer; std::int32_t Duration;
    std::uint8_t Shown; std::uint8_t Dirty; std::uint8_t Pad5a2[0x1e];
    float Opacity; std::uint16_t FadeState; std::uint8_t Pad5c6[0xa];
    std::uint8_t OverrideLayer; std::uint8_t Pad5d1[0x1b4b]; std::int32_t Mode;
    std::uint8_t Pad2120[0x591]; std::uint8_t AnimationActive;
    std::uint8_t Pad26b2[6]; game_stl::String Animation;
    std::uint8_t Pad26d8[0x40d]; std::uint8_t ProgressVisible;
};
static_assert(offsetof(GUIState,Lines)==0x560);
static_assert(offsetof(GUIState,Left)==0x578 && offsetof(GUIState,Middle)==0x580 && offsetof(GUIState,Right)==0x588);
static_assert(offsetof(GUIState,Timer)==0x598 && offsetof(GUIState,Duration)==0x59c);
static_assert(offsetof(GUIState,Shown)==0x5a0 && offsetof(GUIState,Dirty)==0x5a1);
static_assert(offsetof(GUIState,Opacity)==0x5c0 && offsetof(GUIState,FadeState)==0x5c4 && offsetof(GUIState,OverrideLayer)==0x5d0);
static_assert(offsetof(GUIState,Mode)==0x211c && offsetof(GUIState,AnimationActive)==0x26b1 && offsetof(GUIState,Animation)==0x26b8);
static_assert(offsetof(GUIState,ProgressVisible)==0x2ae5);
struct ModeOwner { std::uint8_t Pad00[0x40]; void* Progress; };
static_assert(offsetof(ModeOwner,Progress)==0x40);
void Set_Alpha(Component* self,std::int32_t alpha) {
    // Slot 4: Icon 1403549f0, Button 1403549a0, Text 140354a50,
    // TextButton 140354a00, Bar 140354880: (this,int32), no semantic return.
    Slot<void(*)(void*,std::int32_t)>(self,4)(self,alpha);
}
std::uintptr_t Render(Component* self) {
    // Slot 13: 14034edd0, 14034e280, 14034f8f0, 14034f160, 14034da70,
    // 14034f140 take only this; integer/residual RAX passes through (INDIRECT 5).
    return Slot<std::uintptr_t(*)(void*)>(self,13)(self);
}
}
namespace leaf {
std::uintptr_t Render_GUI_Lines_OA(void* object) {
    auto* self=static_cast<GUIState*>(object);
    if(self->Lines.Count==0) return 0;
    if(self->AnimationActive) {
        const char* text=self->Animation.c_str();
        if(self->Animation.Size!=10) return 0;
        std::uint64_t prefix; std::uint16_t suffix;
        std::memcpy(&prefix,text,8); std::memcpy(&suffix,text+8,2);
        if(prefix!=0x6f4c5f746867694cull || suffix!=0x706f) return 0;
    }
    if((!self->Shown || self->Dirty) && self->Left && self->Middle && self->Right) {
        auto layer=statics::Field_Of_Member_Or_Zero<0x80,0x3b4>(reinterpret_cast<const std::uint8_t*>(self->Right));
        const auto opacity=self->Opacity;
        if(self->OverrideLayer) layer=12;
        self->Right->Layer=static_cast<std::int32_t>(layer);
        ++layer;
        const auto alpha=_mm_cvttss_si32(_mm_set_ss(opacity*255.0f)); // .rdata 1408054e8 = 255
        Set_Alpha(self->Right,alpha); auto result=Render(self->Right);
        self->Middle->Layer=static_cast<std::int32_t>(layer);
        Set_Alpha(self->Middle,alpha); result=Render(self->Middle);
        self->Left->Layer=static_cast<std::int32_t>(layer);
        Set_Alpha(self->Left,alpha); result=Render(self->Left);
        for(std::int32_t i=0;i<self->Lines.Count;++i) {
            self->Lines.Data[i]->Layer=static_cast<std::int32_t>(layer);
            Set_Alpha(self->Lines.Data[i],alpha); result=Render(self->Lines.Data[i]);
        }
        self->Shown=1; return result;
    }
    const auto result=static_cast<std::uint32_t>(self->Duration);
    self->Timer=self->Duration; self->FadeState=0x100; return result;
}
REIMPL_REPLACE(0x140300a00,leaf::Render_GUI_Lines_OA);

void Update_GUI_Progress_OA(void* object) {
    auto* self=static_cast<GUIState*>(object);
    auto* first=reinterpret_cast<Component*>(leaf_c::Global_Table72_Value(0x379));
    auto* second=reinterpret_cast<Component*>(leaf_c::Global_Table72_Value(0x37a));
    self->ProgressVisible=0;
    // The EaW tactical HUD can omit the paired progress controls. There
    // is then no model to position or update, even during a selection.
    if(engine::application::Base_Title() && (!first || !second)) return;
    auto* model=first->Model; const auto firstIndex=first->ModelIndex; const auto secondIndex=second->ModelIndex;
    bool visible=false;
    if(self->Mode==3) {
        auto* progress=(*engine::modes::Manager_Field<ModeOwner*,0x38>())->Progress;
        auto index=leaf_c::Current_Pointer_Field_4C(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
        if(progress) {
            self->ProgressVisible=static_cast<std::uint8_t>(reimpl::original<std::uint32_t(*)(void*,std::int32_t)>(0x140528a10)(progress,index));
            if(self->ProgressVisible) {
                visible=true;
                // BaseComponentClass slot 15: 14034cda0 and Shell override 14034cdb0 (this,uint8).
                Slot<void(*)(void*,std::uint8_t)>(first,15)(first,0);
                Slot<void(*)(void*,std::uint8_t)>(second,15)(second,0);
                const bool permitted=reimpl::original<bool(*)(void*,std::int32_t)>(0x140528970)(progress,index);
                // Capture slot 20 before the string getter, as the original does.
                const auto change=Slot<std::uintptr_t(*)(void*,const char*,void*)>(first,20);
                const char* text=permitted ? statics::String_Element_Or_Null<0x90>(reinterpret_cast<std::uint8_t*>(first),0) : statics::String_Field_Or_Null<0x70>(reinterpret_cast<std::uint8_t*>(first));
                // Slot 20: Icon/Button/TextButton 140352d80 (this,char*,color*),
                // remaining base/subclasses 14013b7d0 (false folded stub).
                change(first,text,nullptr);
                // Slot 16: 14034b7c0 / 14034b7e0 / 14034b8b0, all (this,uint8).
                Slot<void(*)(void*,std::uint8_t)>(first,16)(first,static_cast<std::uint8_t>(!permitted));
                Set_Component_Progress_CB(second,Get_Record_Progress_NT(progress,index));
            }
        }
    }
    if(!visible) {
        Slot<void(*)(void*,std::uint8_t)>(first,15)(first,1);
        Slot<void(*)(void*,std::uint8_t)>(second,15)(second,1);
    }
    // Each matrix occupies 0x30 bytes in the source frame. All twelve floats are initialized.
    float matrix[12]={1,0,0,0, 0,1,0,0, 0,0,1,visible ? 8.0f : -10.0f};
    leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,firstIndex,1);
    leaf::Store_Record_Via_Field_C8_R(model,firstIndex,matrix);
    leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,secondIndex,1);
    leaf::Store_Record_Via_Field_C8_R(model,secondIndex,matrix);
}
REIMPL_REPLACE(0x140314360,leaf::Update_GUI_Progress_OA);
} // namespace leaf

namespace {
// PlanetaryDataPackClass (RTTI 140876760); fields and container sizes from
// constructor 1404b5700. Padding is intentionally left untouched.
#pragma pack(push,4)
struct PlanetaryDataPack {
    void* Vtable;
    VectorOA<void*> BuiltObjects;
    VectorOA<void*> Upgrades;
    VectorOA<void*> LineLinks;
    VectorOA<TradeRoute> TradeRoutes;
    std::uint8_t NodeHolder[0x30];
    std::uint64_t TreeAllocator;
    TaggedTree ObjectsById;
    VectorOA<void*> GroundObjects;
    VectorOA<void*> SpaceObjects;
    VectorOA<void*> OtherObjects;
    VectorOA<void*> Types;
    std::int64_t FirstPersistentId;
    void* FirstPersistentObject;
    std::uint32_t FirstPersistentState;
    std::uint8_t Pad134[0x4];
    std::int64_t SecondPersistentId;
    void* SecondPersistentObject;
    std::uint32_t SecondPersistentState;
    std::uint8_t Pad14c[0x4];
    VectorOA<void*> FirstPending;
    VectorOA<void*> SecondPending;
    std::uint64_t PendingState[5];
    std::uint32_t PendingCount;
    std::uint8_t Pad1ac[0x4];
    VectorOA<void*> VisibilityModifiers;
    std::uint16_t VisibilityFlags;
    std::uint8_t Pad1ca[0x6];
    void* VisibilityObject;
    std::uint32_t VisibilityState;
    std::uint8_t Pad1dc[0x4];
    game_stl::String Name;
    std::int32_t OwnerIndex;
    std::uint64_t PositionXY;
    std::uint32_t PositionZ;
    std::uint8_t PositionValid;
    std::uint8_t Pad211[0x7];
    void* FirstOwnerObject;
    void* SecondOwnerObject;
    std::uint32_t Argument1;
    std::uint32_t Argument2;
    std::uint32_t Argument3;
    std::uint32_t Argument4;
    std::uint32_t Argument5;
    std::uint8_t Pad23c[0x4];
    Tree FirstList;
    Tree SecondList;
    std::uint32_t ListState;
    std::uint8_t Pad264[0x4];
    Tree ThirdList;
    std::uint64_t ThirdListExtra;
    std::uint16_t ThirdListFlags;
    std::uint8_t Pad282[0x6];
    Tree FourthList;
    std::uint32_t FourthListState;
    std::uint8_t Pad29c[0x4];
    float Scale;
    std::uint32_t ScaleState;
    TaggedTree Modifiers;
    std::uint16_t ModifierFlags;
    std::uint8_t Pad2ca[0x2];
    std::uint32_t ModifierState;
    Tree FinalTree;
    std::uint32_t FinalFlags;
    std::uint8_t Enabled;
    std::uint8_t Pad2e5[0x3];
    void* FinalObject;
    std::uint32_t FinalState;
    std::uint64_t FinalIds;
    std::uint8_t Pad2fc[0x4];
    void* TransformOwner;
    float Factors[6];
    std::uint64_t TailState[6];
    std::uint32_t TailCount;
    std::int32_t TailIndex;
};
#pragma pack(pop)
static_assert(offsetof(PlanetaryDataPack,Vtable)==0x0);
static_assert(offsetof(PlanetaryDataPack,BuiltObjects)==0x8);
static_assert(offsetof(PlanetaryDataPack,Upgrades)==0x20);
static_assert(offsetof(PlanetaryDataPack,LineLinks)==0x38);
static_assert(offsetof(PlanetaryDataPack,TradeRoutes)==0x50);
static_assert(offsetof(PlanetaryDataPack,NodeHolder)==0x68);
static_assert(offsetof(PlanetaryDataPack,TreeAllocator)==0x98);
static_assert(offsetof(PlanetaryDataPack,ObjectsById)==0xa0);
static_assert(offsetof(PlanetaryDataPack,GroundObjects)==0xc0);
static_assert(offsetof(PlanetaryDataPack,SpaceObjects)==0xd8);
static_assert(offsetof(PlanetaryDataPack,OtherObjects)==0xf0);
static_assert(offsetof(PlanetaryDataPack,Types)==0x108);
static_assert(offsetof(PlanetaryDataPack,FirstPersistentId)==0x120);
static_assert(offsetof(PlanetaryDataPack,FirstPersistentObject)==0x128);
static_assert(offsetof(PlanetaryDataPack,FirstPersistentState)==0x130);
static_assert(offsetof(PlanetaryDataPack,SecondPersistentId)==0x138);
static_assert(offsetof(PlanetaryDataPack,SecondPersistentObject)==0x140);
static_assert(offsetof(PlanetaryDataPack,SecondPersistentState)==0x148);
static_assert(offsetof(PlanetaryDataPack,FirstPending)==0x150);
static_assert(offsetof(PlanetaryDataPack,SecondPending)==0x168);
static_assert(offsetof(PlanetaryDataPack,PendingState)==0x180);
static_assert(offsetof(PlanetaryDataPack,PendingCount)==0x1a8);
static_assert(offsetof(PlanetaryDataPack,VisibilityModifiers)==0x1b0);
static_assert(offsetof(PlanetaryDataPack,VisibilityFlags)==0x1c8);
static_assert(offsetof(PlanetaryDataPack,VisibilityObject)==0x1d0);
static_assert(offsetof(PlanetaryDataPack,VisibilityState)==0x1d8);
static_assert(offsetof(PlanetaryDataPack,Name)==0x1e0);
static_assert(offsetof(PlanetaryDataPack,OwnerIndex)==0x200);
static_assert(offsetof(PlanetaryDataPack,PositionXY)==0x204);
static_assert(offsetof(PlanetaryDataPack,PositionZ)==0x20c);
static_assert(offsetof(PlanetaryDataPack,PositionValid)==0x210);
static_assert(offsetof(PlanetaryDataPack,FirstOwnerObject)==0x218);
static_assert(offsetof(PlanetaryDataPack,SecondOwnerObject)==0x220);
static_assert(offsetof(PlanetaryDataPack,Argument1)==0x228);
static_assert(offsetof(PlanetaryDataPack,Argument2)==0x22c);
static_assert(offsetof(PlanetaryDataPack,Argument3)==0x230);
static_assert(offsetof(PlanetaryDataPack,Argument4)==0x234);
static_assert(offsetof(PlanetaryDataPack,Argument5)==0x238);
static_assert(offsetof(PlanetaryDataPack,FirstList)==0x240);
static_assert(offsetof(PlanetaryDataPack,SecondList)==0x250);
static_assert(offsetof(PlanetaryDataPack,ListState)==0x260);
static_assert(offsetof(PlanetaryDataPack,ThirdList)==0x268);
static_assert(offsetof(PlanetaryDataPack,ThirdListExtra)==0x278);
static_assert(offsetof(PlanetaryDataPack,ThirdListFlags)==0x280);
static_assert(offsetof(PlanetaryDataPack,FourthList)==0x288);
static_assert(offsetof(PlanetaryDataPack,FourthListState)==0x298);
static_assert(offsetof(PlanetaryDataPack,Scale)==0x2a0);
static_assert(offsetof(PlanetaryDataPack,ScaleState)==0x2a4);
static_assert(offsetof(PlanetaryDataPack,Modifiers)==0x2a8);
static_assert(offsetof(PlanetaryDataPack,ModifierFlags)==0x2c8);
static_assert(offsetof(PlanetaryDataPack,ModifierState)==0x2cc);
static_assert(offsetof(PlanetaryDataPack,FinalTree)==0x2d0);
static_assert(offsetof(PlanetaryDataPack,FinalFlags)==0x2e0);
static_assert(offsetof(PlanetaryDataPack,Enabled)==0x2e4);
static_assert(offsetof(PlanetaryDataPack,FinalObject)==0x2e8);
static_assert(offsetof(PlanetaryDataPack,FinalState)==0x2f0);
static_assert(offsetof(PlanetaryDataPack,FinalIds)==0x2f4);
static_assert(offsetof(PlanetaryDataPack,TransformOwner)==0x300);
static_assert(offsetof(PlanetaryDataPack,Factors)==0x308);
static_assert(offsetof(PlanetaryDataPack,TailState)==0x320);
static_assert(offsetof(PlanetaryDataPack,TailCount)==0x350);
static_assert(offsetof(PlanetaryDataPack,TailIndex)==0x354);
static_assert(sizeof(PlanetaryDataPack)==0x358);
struct ModifierList { Tree Nodes; std::uint64_t Extra; std::uint16_t Flags; };
static_assert(offsetof(ModifierList,Nodes)==0 && offsetof(ModifierList,Extra)==0x10 && offsetof(ModifierList,Flags)==0x18);
statics::TreeNodeLayout* New_Tree_Head(std::uint64_t bytes) {
    auto* head=static_cast<statics::TreeNodeLayout*>(game_stl::Game_New(bytes));
    head->Left=head; head->Parent=head; head->Right=head;
    head->Color=1; head->IsNil=1; return head;
}
statics::TreeNodeLayout* New_List_Head(std::uint64_t bytes) {
    auto* head=static_cast<statics::TreeNodeLayout*>(game_stl::Game_New(bytes));
    head->Left=head; head->Parent=head; return head;
}
template<class T> void Construct_Vector(VectorOA<T>* v,leaf::Planetary_Vector_Kind_OA kind,std::uint32_t flags) {
    leaf::Install_Planetary_Vector_Table_OA(v,kind); v->Data=nullptr; v->Count=0; v->Flags=flags;
}
}
namespace leaf {
void* PlanetaryDataPack_Construct_OA(void* object,std::uint32_t a,std::uint32_t b,std::uint32_t c,std::uint32_t d,std::uint32_t e) {
    auto* self=static_cast<PlanetaryDataPack*>(object);
    self->BuiltObjects.Flags=0x80000000u;
    leaf::Install_Planetary_Data_Table_OA(self);
    Construct_Vector(&self->BuiltObjects,leaf::Planetary_Vector_Kind_OA::Built,0x80000000u);
    Construct_Vector(&self->Upgrades,leaf::Planetary_Vector_Kind_OA::Upgrades,0x80000000u);
    Construct_Vector(&self->LineLinks,leaf::Planetary_Vector_Kind_OA::Lines,0x80000000u);
    Construct_Vector(&self->TradeRoutes,leaf::Planetary_Vector_Kind_OA::Trade,0x80000000u);
    Construct_Node_Holder_Entry(self->NodeHolder);
    self->TreeAllocator=0; self->ObjectsById.Nodes.Head=nullptr; self->ObjectsById.Nodes.Size=0;
    self->ObjectsById.Nodes.Head=New_Tree_Head(0x40);
    self->ObjectsById.Extra=0; self->ObjectsById.Flags=0;
    Construct_Vector(&self->GroundObjects,leaf::Planetary_Vector_Kind_OA::ObjectPointers,0x80000000u);
    Construct_Vector(&self->SpaceObjects,leaf::Planetary_Vector_Kind_OA::ObjectPointers,0x80000000u);
    Construct_Vector(&self->OtherObjects,leaf::Planetary_Vector_Kind_OA::ObjectPointers,0x80000000u);
    Construct_Vector(&self->Types,leaf::Planetary_Vector_Kind_OA::TypePointers,0);
    self->FirstPersistentState=0; self->FirstPersistentId=-1; self->FirstPersistentObject=nullptr;
    self->SecondPersistentState=0; self->SecondPersistentId=-1; self->SecondPersistentObject=nullptr;
    Construct_Vector(&self->FirstPending,leaf::Planetary_Vector_Kind_OA::ObjectPointers,0);
    Construct_Vector(&self->SecondPending,leaf::Planetary_Vector_Kind_OA::ObjectPointers,0);
    for(auto& value:self->PendingState) value=0;
    self->PendingCount=0;
    Construct_Vector(&self->VisibilityModifiers,leaf::Planetary_Vector_Kind_OA::Visibility,0x80000000u);
    // String construction writes the full first qword, not just its first character.
    self->Name.Pointer=nullptr; self->Name.Capacity=15; self->Name.Size=0;
    self->VisibilityFlags=0; self->VisibilityObject=nullptr; self->VisibilityState=0;
    self->Argument4=d; self->Argument5=e; self->OwnerIndex=-1;
    self->PositionXY=0; self->PositionZ=0; self->PositionValid=0;
    self->FirstOwnerObject=nullptr; self->SecondOwnerObject=nullptr;
    self->Argument1=a; self->Argument2=b; self->Argument3=c;
    self->FirstList.Head=nullptr; self->FirstList.Size=0; self->FirstList.Head=New_List_Head(0x28);
    self->SecondList.Head=nullptr; self->SecondList.Size=0; self->SecondList.Head=New_List_Head(0x40);
    self->ListState=0;
    self->ThirdList.Head=nullptr; self->ThirdList.Size=0; self->ThirdList.Head=New_List_Head(0x40);
    self->ThirdListExtra=0; self->ThirdListFlags=0;
    self->FourthList.Head=nullptr; self->FourthList.Size=0; self->FourthList.Head=New_List_Head(0x40);
    self->FourthListState=0; self->Scale=1.0f; self->ScaleState=0;
    self->Modifiers.Nodes.Head=nullptr; self->Modifiers.Nodes.Size=0; self->Modifiers.Nodes.Head=New_Tree_Head(0x40);
    self->Modifiers.Extra=0; self->Modifiers.Flags=0; self->ModifierFlags=0; self->ModifierState=0;
    self->FinalTree.Head=nullptr; self->FinalTree.Size=0; self->FinalTree.Head=New_Tree_Head(0x28);
    self->FinalFlags=0x100; self->Enabled=1; self->FinalObject=nullptr; self->FinalState=0; self->FinalIds=~std::uint64_t{0};
    self->TransformOwner=nullptr;
    for(auto& factor:self->Factors) factor=1.0f;
    for(auto& value:self->TailState) value=0;
    self->TailCount=0; self->TailIndex=-1;
    self->FirstPersistentState=0; self->FirstPersistentId=-1; self->FirstPersistentObject=nullptr;
    self->SecondPersistentState=0; self->SecondPersistentId=-1; self->SecondPersistentObject=nullptr;
    Clear_Vector(&self->FirstPending); Clear_Vector(&self->SecondPending); Clear_Vector(&self->Types);
    auto count=[] { return static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); };
    for(std::int32_t i=0;i<count();++i) {
        auto* list=static_cast<ModifierList*>(game_stl::Game_New(std::uint64_t{0x20}));
        if(list) {
            list->Nodes.Head=nullptr; list->Nodes.Size=0;
            list->Nodes.Head=New_List_Head(0x40); list->Extra=0; list->Flags=0;
        }
        auto& vector=self->VisibilityModifiers;
        if(vector.Count>=Capacity(vector.Flags)) Resize_Pointer_Vector_BV(&vector,Growth(vector.Flags),0,1);
        vector.Data[vector.Count]=list; ++vector.Count;
    }
    return self;
}
REIMPL_REPLACE(0x1404b5700,leaf::PlanetaryDataPack_Construct_OA);
} // namespace leaf

namespace {
// Recovered from all chained ranges of 1404b8c70; the final159 bytes are switch data.
struct PackBuiltRecord_OA {std::uint32_t Kind;float Position[3];std::uint32_t Value,Flags;};
struct PackUpgradeRecord_OA {void* Type;std::uint32_t Value,Flags;};
struct PackSavedValue_OA {std::uint64_t Identity;std::uint32_t Value,Flags;};
struct PackSavedRecord_OA {std::uint64_t Identity;std::uint32_t Value,Flags,Extra;std::uint8_t State,Padding[3];};
static_assert(sizeof(PackBuiltRecord_OA)==24 && offsetof(PackBuiltRecord_OA,Flags)==20);
static_assert(sizeof(PackUpgradeRecord_OA)==16 && offsetof(PackUpgradeRecord_OA,Value)==8);
static_assert(sizeof(PackSavedValue_OA)==16 && sizeof(PackSavedRecord_OA)==24);
template<class T> T& Pack_Field_OA(void* self,std::size_t offset) {return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(self)+offset);}
}
namespace leaf {
std::uint32_t Load_Planetary_Data_OA(void* self,void* input) {
    auto* pack=static_cast<PlanetaryDataPack*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1;
    std::int32_t built_index=0,upgrade_index=0;
    std::uint64_t upgrade_offset=0;
    std::size_t loaded_links=0;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: success&=static_cast<std::uint8_t>(Read_Planetary_Object_References_JX(self,reader));break;
        case 1: success&=static_cast<std::uint8_t>(Load_Micro_Owner_OC(self,reader));break;
        case 2: success&=static_cast<std::uint8_t>(Load_Trade_Route_Links_OA(self,reader));break;
        case 3: success&=static_cast<std::uint8_t>(Load_History_Map_TN(&pack->ObjectsById,reader));break;
        case 4: success&=static_cast<std::uint8_t>(Load_Record_Lists_OB(self,reader));break;
        case 7: success&=static_cast<std::uint8_t>(Read_Planetary_Chunk_Records_JU(self,reader));break;
        case 9: success&=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&pack->SecondList,reader));break;
        case 10:success&=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&pack->FourthList,reader));break;
        case 11:success&=static_cast<std::uint8_t>(Load_Word_Key_List_KX(&pack->ThirdList,reader));break;
        case 12:success&=Load_Keyed_Records_TK(&pack->Modifiers,reader);break;
        case 13: {
            if(built_index>=pack->BuiltObjects.Count) {success=0;break;}
            auto* record=reinterpret_cast<PackBuiltRecord_OA*>(pack->BuiltObjects.Data)+built_index;
            built_index=static_cast<std::int32_t>(static_cast<std::uint32_t>(built_index)+1u);
            std::uint8_t valid=1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x37:reader->Read(&record->Kind,4,nullptr);break;
                case 0x38:
                    valid&=static_cast<std::uint8_t>(reader->Read(&record->Position[0],4,nullptr));
                    valid&=static_cast<std::uint8_t>(reader->Read(&record->Position[1],4,nullptr));
                    valid&=static_cast<std::uint8_t>(reader->Read(&record->Position[2],4,nullptr));break;
                case 0x39:reader->Read(&record->Value,4,nullptr);break;
                case 0x3a:reader->Read(&record->Flags,4,nullptr);break;
                default:break;
                }
                reader->Close_Micro_Chunk();
            }
            success&=valid;break;
        }
        case 14: {
            // 1404b8d90..e20 ignores read/close returns; a zero key is omitted.
            while(reader->Open_Chunk()) {
                if(reader->Cur_Chunk_Id()==15) {
                    std::uint32_t key=0;float value=-1.0f;
                    while(reader->Open_Micro_Chunk()) {
                        const auto tag=reader->Cur_Micro_Chunk_Id();
                        if(tag==0x43)reader->Read(&key,4,nullptr);
                        else if(tag==0x44)reader->Read(&value,4,nullptr);
                        reader->Close_Micro_Chunk();
                    }
                    if(key) {auto* destination=Get_Or_Insert_Uint_SU(&pack->FinalTree,&key);std::memcpy(destination,&value,4);}
                }
                reader->Close_Chunk();
            }
            break;
        }
        case 16: {
            if(upgrade_index>=pack->Upgrades.Count) {success=0;break;}
            auto* record=reinterpret_cast<PackUpgradeRecord_OA*>(reinterpret_cast<std::uint8_t*>(pack->Upgrades.Data)+upgrade_offset);
            upgrade_index=static_cast<std::int32_t>(static_cast<std::uint32_t>(upgrade_index)+1u);upgrade_offset+=16;
            std::uint8_t valid=1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x49: {
                    std::uint32_t id=~std::uint32_t{0};
                    valid&=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
                    record->Type=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id):nullptr;break;
                }
                case 0x4b:reader->Read(&record->Value,4,nullptr);break;
                case 0x4f:reader->Read(&record->Flags,4,nullptr);break;
                default:break;
                }
                valid&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
            }
            success&=valid;break;
        }
        case 0x5e: {
            auto& values=Pack_Field_OA<game_stl::Vector<PackSavedValue_OA>>(self,0x338);
            values.Last=values.First;
            // The recovered body ignores these reader results and does not initialize count.
            std::int32_t count;
            reader->Open_Micro_Chunk();reader->Read_Dword(&count,nullptr);reader->Close_Micro_Chunk();
            for(std::uint32_t n=0;static_cast<std::int32_t>(n)<count;++n) {
                std::uint32_t value=0;
                reader->Open_Micro_Chunk();reader->Read_Dword(&value,nullptr);reader->Close_Micro_Chunk();
                PackSavedValue_OA record{0,value,0};
                if(values.Last!=values.End) {std::memcpy(values.Last,&record,sizeof(record));++values.Last;}
                else Insert_Record16_SX(&values,values.Last,&record);
            }
            success&=1;break;
        }
        case 17: {
            auto& records=Pack_Field_OA<game_stl::Vector<PackSavedRecord_OA>>(self,0x320);
            const auto capacity=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(records.End)-reinterpret_cast<std::intptr_t>(records.First))/24);
            if(capacity<16)Reserve_Records24_KL(&records,16);
            PackSavedRecord_OA record; // Recovered three tail padding bytes remain unwritten.
            record.Identity=0;record.Value=0x3fffff;record.Flags=0;record.Extra=0;record.State=0;
            if(records.Last!=records.End) {std::memcpy(records.Last,&record,sizeof(record));++records.Last;}
            else Insert_Record24_SX(&records,records.Last,&record);
            ++loaded_links;
            auto* current=records.Last-1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x61:
                    success&=static_cast<std::uint8_t>(reader->Read(&current->Identity,8,nullptr));
                    break;
                case 0x62:reader->Read(&current->Value,4,nullptr);break;
                case 0x63:reader->Read(&current->Flags,4,nullptr);break;
                case 0x64:reader->Read(&current->Extra,4,nullptr);break;
                default:break;
                }
                success&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
            }
            break;
        }
        default:break;
        }
        reader->Close_Chunk();
    }
    // Link 17 can move the entire vector. Queue destinations only after the
    // final append so earlier emitters are patched in live storage.
    if(loaded_links) {
        auto& records=Pack_Field_OA<game_stl::Vector<PackSavedRecord_OA>>(self,0x320);
        for(auto* link=records.Last-loaded_links;link!=records.Last;++link) {
            if(link->Identity)
                foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&link->Identity),link->Identity,0,0);
        }
    }
    return success;
}
REIMPL_REPLACE(0x1404b8c70,leaf::Load_Planetary_Data_OA);
}
namespace {
using PlanetVectorKind_OA=leaf::Planetary_Vector_Kind_OA;
template<PlanetVectorKind_OA Kind> void Destroy_Planetary_Vector_OA(void* self) {
    leaf::Install_Planetary_Vector_Table_OA(self,Kind);
    foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(self),nullptr);
}
template<PlanetVectorKind_OA Kind> void* Delete_Planetary_Vector_OA(void* self,std::uint32_t flags) {
    Destroy_Planetary_Vector_OA<Kind>(self);
    if(flags&1)foundation::Deallocate_Sized(self,0x18);
    return self;
}
struct PlanetaryVectorTable_OA {void*(*Delete)(void*,std::uint32_t);};
template<PlanetVectorKind_OA Kind> const PlanetaryVectorTable_OA PlanetaryVectorTableValue_OA{Delete_Planetary_Vector_OA<Kind>};
struct PlanetaryPackTable_OA {std::uint32_t(*Save)(void*,void*);std::uint32_t(*Load)(void*,void*);};
const PlanetaryPackTable_OA PlanetaryPackTableValue_OA{leaf::PlanetaryDataPackClass_Save_RM,leaf::Load_Planetary_Data_OA};
static_assert(sizeof(PlanetaryVectorTable_OA)==8 && sizeof(PlanetaryPackTable_OA)==16);
}
namespace leaf {
void Install_Planetary_Data_Table_OA(void* self) noexcept {*static_cast<void**>(self)=const_cast<PlanetaryPackTable_OA*>(&PlanetaryPackTableValue_OA);}
void Install_Planetary_Vector_Table_OA(void* self,Planetary_Vector_Kind_OA kind) noexcept {
    switch(kind) {
    case Planetary_Vector_Kind_OA::Built:*static_cast<void**>(self)=const_cast<PlanetaryVectorTable_OA*>(&PlanetaryVectorTableValue_OA<PlanetVectorKind_OA::Built>);break;
    case Planetary_Vector_Kind_OA::Upgrades:*static_cast<void**>(self)=const_cast<PlanetaryVectorTable_OA*>(&PlanetaryVectorTableValue_OA<PlanetVectorKind_OA::Upgrades>);break;
    case Planetary_Vector_Kind_OA::Lines:*static_cast<void**>(self)=const_cast<PlanetaryVectorTable_OA*>(&PlanetaryVectorTableValue_OA<PlanetVectorKind_OA::Lines>);break;
    case Planetary_Vector_Kind_OA::Trade:*static_cast<void**>(self)=const_cast<PlanetaryVectorTable_OA*>(&PlanetaryVectorTableValue_OA<PlanetVectorKind_OA::Trade>);break;
    case Planetary_Vector_Kind_OA::Visibility:*static_cast<void**>(self)=const_cast<PlanetaryVectorTable_OA*>(&PlanetaryVectorTableValue_OA<PlanetVectorKind_OA::Visibility>);break;
    case Planetary_Vector_Kind_OA::ObjectPointers:engine::modes::Install_Vector_Table(self,engine::modes::Vector_Kind::Object_Pointers);break;
    case Planetary_Vector_Kind_OA::TypePointers:foundation::Install_Type_Pointer_Vector_Table(self);break;
    }
}
}
REIMPL_REPLACE(0x1404b5df0,(Destroy_Planetary_Vector_OA<PlanetVectorKind_OA::Lines>));
REIMPL_REPLACE(0x1404b6b50,(Delete_Planetary_Vector_OA<PlanetVectorKind_OA::Lines>));
REIMPL_REPLACE(0x1404b5e60,(Destroy_Planetary_Vector_OA<PlanetVectorKind_OA::Built>));
REIMPL_REPLACE(0x1404b6b90,(Delete_Planetary_Vector_OA<PlanetVectorKind_OA::Built>));
REIMPL_REPLACE(0x1404b5ed0,(Destroy_Planetary_Vector_OA<PlanetVectorKind_OA::Upgrades>));
REIMPL_REPLACE(0x1404b6bd0,(Delete_Planetary_Vector_OA<PlanetVectorKind_OA::Upgrades>));
REIMPL_REPLACE(0x1404b5f40,(Destroy_Planetary_Vector_OA<PlanetVectorKind_OA::Trade>));
REIMPL_REPLACE(0x1404b6c10,(Delete_Planetary_Vector_OA<PlanetVectorKind_OA::Trade>));
REIMPL_REPLACE(0x1404b5d80,(Destroy_Planetary_Vector_OA<PlanetVectorKind_OA::Visibility>));
REIMPL_REPLACE(0x1404b6b10,(Delete_Planetary_Vector_OA<PlanetVectorKind_OA::Visibility>));
