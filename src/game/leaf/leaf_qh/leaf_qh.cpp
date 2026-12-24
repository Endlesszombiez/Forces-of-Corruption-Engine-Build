#include "game/modes/terrain_grid.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/foundation/name_references.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/event_runtime.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/render/transition_effects.hpp"
#include "game/render/render_target_state.hpp"
#include "game/render/device_state.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace {
// Type-selection record constructed by 140522d70; dynamic vector 140304540.
struct Selection { std::uint8_t Members[0x68]; };
static_assert(sizeof(Selection)==0x68);
struct SelectionVector { void* Vtable; Selection* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(SelectionVector,Data)==8);
static_assert(offsetof(SelectionVector,Count)==0x10);
static_assert(offsetof(SelectionVector,CapacityFlags)==0x14);
struct SelectionAllocation { std::uint64_t Count; Selection Items[1]; };
static_assert(offsetof(SelectionAllocation,Items)==8);
std::int32_t Capacity(SelectionVector* v) { return static_cast<std::int32_t>(v->CapacityFlags<<1)>>1; }
// TacticalAIManagerClass, constructor 1405f4be0; factories 1405f55f0.
struct AIManager { std::uint8_t Base[0x38]; void* Perception; void* Goals; void* Planning; void* Execution; void* Learning; void* Templates; };
static_assert(offsetof(AIManager,Perception)==0x38);
static_assert(offsetof(AIManager,Goals)==0x40);
static_assert(offsetof(AIManager,Planning)==0x48);
static_assert(offsetof(AIManager,Execution)==0x50);
static_assert(offsetof(AIManager,Learning)==0x58);
static_assert(offsetof(AIManager,Templates)==0x60);
template<class F> F Slot(void* object,std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
}
namespace leaf {
std::uintptr_t Resize_Type_Selection_Vector_QH(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t preserve) {
    auto* v=static_cast<SelectionVector*>(self);
    std::uintptr_t result=0;
    if(count==0) result=Clear_Type_Selection_Vector_PY(self);
    else {
        Selection* replacement=nullptr;
        Selection* old=v->Data;
        if(v->CapacityFlags&0x80000000u) {
            using GetHeap=HANDLE(WINAPI*)();
            HANDLE heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(count))*0x68;
            if(old) {
                using Reallocate=LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T);
                replacement=static_cast<Selection*>((*reimpl::at<Reallocate>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes));
            } else {
                using Allocate=LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T);
                replacement=static_cast<Selection*>((*reimpl::at<Allocate>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
            }
            result=reinterpret_cast<std::uintptr_t>(replacement);
        } else {
            const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
            const auto max=(std::numeric_limits<std::uint64_t>::max)();
            const auto bytes=n>(max-8)/0x68 ? max : n*0x68+8;
            auto* allocation=reimpl::original<SelectionAllocation*(*)(std::uint64_t)>(0x140769c9c)(bytes);
            result=reinterpret_cast<std::uintptr_t>(allocation);
            if(allocation) {
                allocation->Count=n; replacement=allocation->Items;
                for(std::uint64_t i=0;i<n;++i) result=reinterpret_cast<std::uintptr_t>(Init_Object_With_Two_Vectors_And_Name_LE_Entry(replacement+i));
            }
            if(old) {
                if(preserve) {
                    std::int32_t copy=Capacity(v); if(count<copy) copy=count;
                    for(std::int32_t i=0;i<copy;++i) Copy_Record_522(replacement+i,v->Data+i);
                }
                old=v->Data;
                if(old) {
                    auto* previous=reinterpret_cast<SelectionAllocation*>(reinterpret_cast<std::uintptr_t>(old)-8);
                    const auto size=previous->Count;
                    for(auto i=size;i!=0;--i) Clear_Type_Selection_PU(old+i-1);
                    reimpl::original<void(*)(void*,std::uint64_t)>(0x140769ca4)(previous,previous->Count*0x68+8);
                }
            }
        }
        v->Data=replacement;
        v->CapacityFlags=(v->CapacityFlags&0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
        if(old) {
            result=static_cast<std::uint32_t>(count)&0x7fffffffu;
            if(v->Count<count) count=v->Count;
            v->Count=count;
        } else v->Count=0;
    }
    if(activate) { const auto capacity=Capacity(v); v->Count=capacity; result=static_cast<std::uint32_t>(capacity); }
    return result;
}
REIMPL_REPLACE(0x140304540,leaf::Resize_Type_Selection_Vector_QH);
std::uintptr_t TacticalAIManagerClass_Clear_Systems_QH(void* self) {
    auto* manager=static_cast<AIManager*>(self); std::uintptr_t result=0;
    // Slots 7 of AIGoalSystem (1406cafb0/1406b8860), AIPlanningSystem
    // (1406bb7b0), AIExecutionSystem (140526730), AILearningSystem
    // (14001fa90), AIPerceptionSystem (1404e0220/1404e4520/1406b99b0):
    // self only, RAX propagated. Slot 0 is the scalar deleting destructor.
    auto clear=[&result](void*& field) {
        if(field) {
            result=Slot<std::uintptr_t(*)(void*)>(field,7)(field);
            if(field) result=reinterpret_cast<std::uintptr_t>(Slot<void*(*)(void*,std::uint32_t)>(field,0)(field,1));
            field=nullptr;
        }
    };
    clear(manager->Goals); clear(manager->Planning); clear(manager->Execution);
    clear(manager->Perception); clear(manager->Learning);
    if(manager->Templates) {
        result=reinterpret_cast<std::uintptr_t>(Clear_Target_List_QF(manager->Templates));
        if(manager->Templates) result=reinterpret_cast<std::uintptr_t>(Slot<void*(*)(void*,std::uint32_t)>(manager->Templates,0)(manager->Templates,1));
        manager->Templates=nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x1405f5d70,leaf::TacticalAIManagerClass_Clear_Systems_QH);
}

#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <cmath>
namespace {
// Registered string copies from 1404c3d60 and 1404c4130; stack sizes
// are 0x10 and 0x28 respectively in 14035db50.
struct RegisteredPointer { void* Registration; void* Value; };
static_assert(offsetof(RegisteredPointer,Value)==8);
struct RegisteredText { game_stl::String Text; void* Value; };
static_assert(offsetof(RegisteredText,Value)==0x20);
struct Rule { RegisteredPointer AnyA,AnyB,Excluded; RegisteredText Result; };
static_assert(sizeof(Rule)==0x58);
static_assert(offsetof(Rule,AnyA)==0);
static_assert(offsetof(Rule,AnyB)==0x10);
static_assert(offsetof(Rule,Excluded)==0x20);
static_assert(offsetof(Rule,Result)==0x30);
struct Rules { void* Vtable; Rule* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(sizeof(Rules)==0x18);
static_assert(offsetof(Rules,Data)==8);
static_assert(offsetof(Rules,Count)==0x10);
struct PlayerRules { std::uint8_t Pad[0x1ea0]; Rules Any[4]; Rules All[4]; };
static_assert(offsetof(PlayerRules,Any)==0x1ea0);
static_assert(offsetof(PlayerRules,All)==0x1f00);
struct Player { std::uint8_t Pad[0x68]; PlayerRules* Type; };
static_assert(offsetof(Player,Type)==0x68);
// Camera tracking owner 14044c7a0. Mode is GameModeClass; its slot 61
// is Land/Space 1403b8190, Galactic 14017d070, returning a camera or null.
struct CameraMode { void* Vtable; std::uint8_t Pad08[0x10]; void* Registry; std::uint8_t Pad20[0x1d8]; std::uint32_t TrackingID; };
static_assert(offsetof(CameraMode,Registry)==0x18);
static_assert(offsetof(CameraMode,TrackingID)==0x1f8);
struct TrackedObject { std::uint8_t Pad[0x50]; std::uint32_t ID; std::uint8_t Pad54[0x24]; float Position[3]; };
static_assert(offsetof(TrackedObject,ID)==0x50);
static_assert(offsetof(TrackedObject,Position)==0x78);
struct Camera { std::uint8_t Pad[0x18]; float Position[3]; };
static_assert(offsetof(Camera,Position)==0x18);
struct CameraTrack { std::uint8_t Enabled; std::uint8_t Pad01[0x2f]; CameraMode* Mode; std::uint8_t Pad38[0x24]; float Destination[3]; std::uint8_t Active,Moving; std::uint8_t Pad6a[2]; std::int32_t ObjectID; };
static_assert(offsetof(CameraTrack,Enabled)==0);
static_assert(offsetof(CameraTrack,Mode)==0x30);
static_assert(offsetof(CameraTrack,Destination)==0x5c);
static_assert(offsetof(CameraTrack,Active)==0x68);
static_assert(offsetof(CameraTrack,Moving)==0x69);
static_assert(offsetof(CameraTrack,ObjectID)==0x6c);
}
namespace leaf {
void* Find_Mode_Rule_Result_QH(void* self,void* player,std::uint8_t side) {
    if(!player) return nullptr;
    auto* type=static_cast<Player*>(player)->Type;
    if(!type) return nullptr;
    // GameModeClass slot 28: Land 14018ceb0 -> 1, Space 14018cec0 -> 2,
    // Galactic 14017d070 -> 0; no arguments beyond self, EAX return.
    const bool land=Slot<std::int32_t(*)(void*)>(self,28)(self)==1;
    if(!land && Slot<std::int32_t(*)(void*)>(self,28)(self)!=2) return nullptr;
    const std::size_t index=(land?0u:2u)+(side==1?0u:1u);
    auto lookup=[&](void* value)->void* {
        if(!value) return nullptr;
        return land?Find_Nested_Mode_Object_Type_PY(self,value):Find_Mode_Object_Type_PQ(self,value);
    };
    for(std::size_t pass=0;pass!=2;++pass) {
        Rules* rules=pass==0?&type->Any[index]:&type->All[index];
        if(!rules) return nullptr;
        const auto count=rules->Count;
        for(std::int32_t i=0;i<count;++i) {
            Rule* source=rules->Data+i;
            struct Rule_Guard {
                Rule Local{};bool Speech=false;
                ~Rule_Guard(){
                    if(Speech)Unregister_From_Registry_C_And_Clear_String(&Local.Result);
                    foundation::Destroy_Name_Reference(&Local.Excluded);
                    foundation::Destroy_Name_Reference(&Local.AnyB);
                    foundation::Destroy_Name_Reference(&Local.AnyA);
                }
            } pending;
            auto& local=pending.Local;
            Copy_Registered_String_QE(&local.AnyA,&source->AnyA);
            Copy_Registered_String_QE(&local.AnyB,&source->AnyB);
            Copy_Registered_String_QE(&local.Excluded,&source->Excluded);
            foundation::Copy_Speech_Reference(&local.Result,&source->Result);pending.Speech=true;
            void* a=lookup(local.AnyA.Value);
            void* b=lookup(local.AnyB.Value);
            void* excluded=lookup(local.Excluded.Value);
            void* result=nullptr;
            if((pass==0?(a||b):(a&&b)) && !excluded && local.Result.Value) result=local.Result.Value;
            if(result) return result;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14035db50,leaf::Find_Mode_Rule_Result_QH);
std::uintptr_t Advance_Camera_Track_QH(void* self) {
    auto* track=static_cast<CameraTrack*>(self);
    TrackedObject* target=nullptr;
    auto refresh=[&] {
        target=static_cast<TrackedObject*>(collision::Find_Object_By_Id(track->Mode->Registry,static_cast<std::uint32_t>(track->ObjectID)));
        if(target) for(int i=0;i<3;++i) track->Destination[i]=target->Position[i];
    };
    if(*engine::camera::Motion_Field<std::int32_t,0x37c>()==4) {
        if(track->ObjectID!=-1) { refresh(); track->ObjectID=-1; }
        track->Moving=0;
        return Set_Camera_Track_Destination_PW(engine::camera::Motion_Field<void,0x0>(),track->Destination,10.0f,target);
    }
    auto* camera=Slot<Camera*(*)(void*)>(track->Mode,61)(track->Mode);
    if(!camera) return 0;
    const float x=camera->Position[0],y=camera->Position[1],z=camera->Position[2];
    if(track->ObjectID!=-1) refresh();
    float dx=track->Destination[0]-x,dy=track->Destination[1]-y,dz=track->Destination[2]-z;
    float point[2];
    if(10.0f>std::sqrt((dx*dx+dy*dy)+dz*dz)) {
        point[0]=track->Destination[0]; point[1]=track->Destination[1]; track->Moving=0;
        if(target && track->Mode && track->Enabled) { track->Active=0; track->Mode->TrackingID=target->ID; }
        track->ObjectID=-1;
    } else {
        const float length=std::sqrt((dx*dx+dy*dy)+dz*dz);
        if(length>0.0f) { const float scale=1.0f/length; dx*=scale; dy*=scale; }
        point[0]=x+dx*10.0f; point[1]=y+dy*10.0f;
    }
    return reimpl::original<std::uintptr_t(*)(void*,const float*)>(0x1402d03d0)(camera,point);
}
REIMPL_REPLACE(0x14044c7a0,leaf::Advance_Camera_Track_QH);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
namespace {
// LandModeClass and SpaceModeClass save layouts, 1403bafd0/1404d9300.
struct Bounds { float Center[3],Extent[3]; };
static_assert(offsetof(Bounds,Center)==0);
static_assert(offsetof(Bounds,Extent)==0xc);
struct SaveMode { void* Vtable; std::uint8_t Pad08[0x320]; void* Scene; void* Camera; void* Terrain; };
static_assert(offsetof(SaveMode,Scene)==0x328);
static_assert(offsetof(SaveMode,Camera)==0x330);
static_assert(offsetof(SaveMode,Terrain)==0x338);
struct LandBounds { std::uint8_t Pad[0x418]; Bounds Play; };
static_assert(offsetof(LandBounds,Play)==0x418);
struct SpaceBounds { std::uint8_t Pad[0x390]; Bounds Play,Visible; };
static_assert(offsetof(SpaceBounds,Play)==0x390);
static_assert(offsetof(SpaceBounds,Visible)==0x3a8);
struct TerrainCell { std::uint8_t Pad[0x10]; std::uint32_t Value; std::uint8_t Pad14[8]; };
static_assert(sizeof(TerrainCell)==0x1c);
static_assert(offsetof(TerrainCell,Value)==0x10);
void Write_Bounds(ChunkWriterClass* writer,const Bounds& bounds,std::uint8_t first,std::uint8_t second,std::uint8_t& ok) {
    // Frame locals are two 0x10 slots; each payload is three floats.
    struct Triple { float Value[3]; float Padding; };
    Triple low,high;
    low.Value[2]=bounds.Center[2]-bounds.Extent[2];
    low.Value[1]=bounds.Center[1]-bounds.Extent[1];
    low.Value[0]=bounds.Center[0]-bounds.Extent[0];
    high.Value[2]=bounds.Extent[2]+bounds.Center[2];
    high.Value[1]=bounds.Extent[1]+bounds.Center[1];
    high.Value[0]=bounds.Extent[0]+bounds.Center[0];
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(first)); ok&=static_cast<std::uint8_t>(writer->Write(&low,12,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(second)); ok&=static_cast<std::uint8_t>(writer->Write(&high,12,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
}
}
namespace leaf {
std::uint32_t LandModeClass_Save_QH(void* self,void* stream) {
    auto* mode=static_cast<SaveMode*>(self); auto* w=static_cast<ChunkWriterClass*>(stream);
    // GameMode slots 60/59: 1403bac00/1403bc1c0; self only, RAX ignored.
    // Slot 12: 1403baf10 -> 140362f60 (self, writer, byte) -> AL.
    // Slot 47: 1403baf20 (self, writer) -> AL.
    Slot<std::uintptr_t(*)(void*)>(self,60)(self);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0x100))&1;
    Save_Parameter_Collections_CV(mode->Scene,w); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x101)); Save_Asset_State_PV(mode->Terrain,w); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10a));
    const auto height=engine::modes::Terrain_Grid().Height;
    const auto width=engine::modes::Terrain_Grid().Width;
    const auto cells=static_cast<std::int32_t>(static_cast<std::uint32_t>(height)*static_cast<std::uint32_t>(width));
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(cells));
    const auto max=(std::numeric_limits<std::uint64_t>::max)();
    auto* data=reimpl::original<std::uint32_t*(*)(std::uint64_t)>(0x140769c9c)(n>max/4?max:n*4);
    auto* out=data;
    for(std::int32_t x=0;x<width;++x) for(std::int32_t y=0;y<height;++y) {
        const auto* grid=reinterpret_cast<TerrainCell*>(engine::modes::Terrain_Grid().Cells);
        *out++=grid[static_cast<std::int64_t>(x)+static_cast<std::int64_t>(y)*width].Value;
    }
    w->Write(data,static_cast<std::int32_t>(static_cast<std::uint32_t>(cells)*4),nullptr);
    reimpl::original<void(*)(void*)>(0x140769c94)(data); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x102)); ok&=Slot<std::uint8_t(*)(void*,void*,std::uint8_t)>(self,12)(self,w,1); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x103)); Write_Bounds(w,static_cast<LandBounds*>(self)->Play,5,6,ok); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10b)); ok&=Slot<std::uint8_t(*)(void*,void*)>(self,47)(self,w); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10c)); Save_Properties_PZ(mode->Camera,w); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    Slot<std::uintptr_t(*)(void*)>(self,59)(self);
    return ok;
}
REIMPL_REPLACE(0x1403bafd0,leaf::LandModeClass_Save_QH);
std::uint32_t SpaceModeClass_Save_QH(void* self,void* stream) {
    auto* mode=static_cast<SaveMode*>(self); auto* w=static_cast<ChunkWriterClass*>(stream);
    // SpaceMode slots 60/59: 1403bac00/1404d98c0; self only, RAX ignored.
    // Slot 12 shares 1403baf10 with LandModeClass (writer, byte -> AL).
    Slot<std::uintptr_t(*)(void*)>(self,60)(self);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0x100))&1;
    Save_Parameter_Collections_CV(mode->Scene,w); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x102)); ok&=Slot<std::uint8_t(*)(void*,void*,std::uint8_t)>(self,12)(self,w,1); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x103));
    auto* bounds=static_cast<SpaceBounds*>(self);
    Write_Bounds(w,bounds->Play,4,5,ok); Write_Bounds(w,bounds->Visible,7,8,ok); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x105)); ok&=Save_Properties_PZ(mode->Camera,w); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    Slot<std::uintptr_t(*)(void*)>(self,59)(self);
    return ok;
}
REIMPL_REPLACE(0x1404d9300,leaf::SpaceModeClass_Save_QH);
}

#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
namespace {
// StoryEventClass base through +360 (1404501d0), with variant-specific
// payload layouts from the constructor switch in 140453310.
struct StoryBase { void* Vtable; std::uint8_t Pad08[0x30]; std::uint32_t Type; std::uint8_t Pad3c[0x324]; };
static_assert(sizeof(StoryBase)==0x360);
static_assert(offsetof(StoryBase,Type)==0x38);
using EventVector=game_stl::Vector<void*>;
struct ListsPayload { EventVector Parameters,Names,Types,Objects; std::uint32_t Count; };
static_assert(offsetof(ListsPayload,Parameters)==0);
static_assert(offsetof(ListsPayload,Names)==0x18);
static_assert(offsetof(ListsPayload,Types)==0x30);
static_assert(offsetof(ListsPayload,Objects)==0x48);
static_assert(offsetof(ListsPayload,Count)==0x60);
struct EnterPayload { EventVector Parameters,Names,Types; std::uint32_t Count; std::uint16_t Flags; std::uint8_t Enabled; };
static_assert(offsetof(EnterPayload,Count)==0x48);
static_assert(offsetof(EnterPayload,Flags)==0x4c);
static_assert(offsetof(EnterPayload,Enabled)==0x4e);
struct ComparisonPayload { std::uint32_t Count,Comparison; EventVector Names; std::uint32_t Owner; };
static_assert(offsetof(ComparisonPayload,Count)==0);
static_assert(offsetof(ComparisonPayload,Comparison)==4);
static_assert(offsetof(ComparisonPayload,Names)==8);
static_assert(offsetof(ComparisonPayload,Owner)==0x20);
struct TimerPayload { std::uint64_t Start; float Duration; std::uint8_t Started; };
static_assert(offsetof(TimerPayload,Start)==0);
static_assert(offsetof(TimerPayload,Duration)==8);
static_assert(offsetof(TimerPayload,Started)==0xc);
struct TextPayload { EventVector Parameters; game_stl::String Text; };
static_assert(offsetof(TextPayload,Parameters)==0);
static_assert(offsetof(TextPayload,Text)==0x18);
struct FogPayload { std::uint8_t Pad[0x10]; game_stl::String Text; };
static_assert(offsetof(FogPayload,Text)==0x10);
struct ObjectivePayload { TimerPayload Timer; game_stl::String Text; };
static_assert(offsetof(ObjectivePayload,Timer)==0);
static_assert(offsetof(ObjectivePayload,Text)==0x10);
struct BattlePayload { std::uint32_t Count; std::uint8_t Pad04[4]; std::uint64_t Mode; void* VectorVtable; std::uint64_t Data,Size,Capacity,OtherA,OtherB; };
static_assert(offsetof(BattlePayload,Count)==0);
static_assert(offsetof(BattlePayload,Mode)==8);
static_assert(offsetof(BattlePayload,VectorVtable)==0x10);
static_assert(offsetof(BattlePayload,Data)==0x18);
static_assert(offsetof(BattlePayload,Size)==0x20);
static_assert(offsetof(BattlePayload,Capacity)==0x28);
static_assert(offsetof(BattlePayload,OtherA)==0x30);
static_assert(offsetof(BattlePayload,OtherB)==0x38);
struct CountedLists { EventVector Parameters,Names; std::uint32_t Count; };
static_assert(offsetof(CountedLists,Count)==0x30);
struct FlagPayload { EventVector Parameters; std::uint32_t Value,Comparison; };
static_assert(offsetof(FlagPayload,Value)==0x18);
static_assert(offsetof(FlagPayload,Comparison)==0x1c);
struct CheckPayload { std::uint64_t Count; std::uint32_t Comparison; std::uint8_t Pad[4]; std::uint64_t Type; };
static_assert(offsetof(CheckPayload,Comparison)==8);
static_assert(offsetof(CheckPayload,Type)==0x10);
struct StoryEventStorage { StoryBase Base; union { EventVector Parameters; CountedLists Counted; FlagPayload Flag; CheckPayload Check; EnterPayload Enter; ListsPayload Lists; ComparisonPayload Comparison; TimerPayload Timer; TextPayload Text; FogPayload Fog; ObjectivePayload Objective; BattlePayload Battle; std::uint64_t Value; std::uint32_t Count; }; };
static_assert(offsetof(StoryEventStorage,Base)==0);
static_assert(offsetof(StoryEventStorage,Parameters)==0x360);
static_assert(offsetof(StoryEventStorage,Enter)==0x360);
static_assert(offsetof(StoryEventStorage,Lists)==0x360);
static_assert(offsetof(StoryEventStorage,Comparison)==0x360);
static_assert(offsetof(StoryEventStorage,Timer)==0x360);
static_assert(offsetof(StoryEventStorage,Text)==0x360);
static_assert(offsetof(StoryEventStorage,Fog)==0x360);
static_assert(offsetof(StoryEventStorage,Objective)==0x360);
static_assert(offsetof(StoryEventStorage,Battle)==0x360);
static_assert(offsetof(StoryEventStorage,Value)==0x360);
static_assert(offsetof(StoryEventStorage,Count)==0x360);
static_assert(offsetof(StoryEventStorage,Counted)==0x360);
static_assert(offsetof(StoryEventStorage,Flag)==0x360);
static_assert(offsetof(StoryEventStorage,Check)==0x360);
void Empty(EventVector& v) { v.First=nullptr; v.Last=nullptr; v.End=nullptr; }
}
namespace leaf {
void* Create_Story_Event_QH(std::uint32_t type) {
    if(type==34)return engine::story::New_Trigger_Event();
    if(type==48)return engine::story::New_Movie_Done_Event();
    if(type==31 || type==32)return engine::story::New_Fog_Event(type);
    if(type==45)return engine::story::New_Load_Tactical_Event();
    if(type==46 || type==47 || type==53)return engine::story::New_Faction_Event(type);
    if(type==7)return engine::story::New_Destroy_Base_Event();
    if(type==19 || type==20)return engine::story::New_Win_Battles_Event(type);
    if(type==37 || type==42)return engine::story::New_Paired_Name_Event(type);
    if(type==41)return engine::story::New_Guard_Unit_Event();
    if(type==54 || type==58 || type==59)return engine::story::New_Corruption_Event(type);
    if(type==26 || type==27 || type==28)return engine::story::New_Select_Planet_Event(type);
    if(type==35)return engine::story::New_AI_Notification_Event();
    if(type==24 || type==25)return engine::story::New_Start_Tactical_Event(type);
    switch(type){case 1:case 2:case 23:case 49:case 51:return engine::story::New_Enter_Event(type);default:break;}
    if(type==12 || type==13)return engine::story::New_Hero_Move_Event(type);
    if(type==6 || type==8)return engine::story::New_Destroy_Event(type);
    switch(type){case 3:case 4:case 17:case 18:case 22:case 36:case 38:case 39:case 40:case 55:return engine::story::New_Object_Counts_Event(type);default:break;}
    if(type==5)return engine::story::New_Construct_Level_Event();
    if(type==44)return engine::story::New_Flag_Event();
    if(type==52)return engine::story::New_Objective_Timeout_Event();
    if(type==16)return engine::story::New_Elapsed_Event();
    if(type==15)return engine::story::New_Conquer_Count_Event();
    if(type==14)return engine::story::New_Accumulate_Event();
    if(type==9 || type==10)return engine::story::New_Era_Event(type);
    if(type==21)return engine::story::New_Retreat_Event();
    if(type==43)return engine::story::New_Difficulty_Event();
    switch(type){case 29:case 30:case 33:case 50:case 56:case 57:case 60:return engine::story::New_String_Event(type);default:break;}
    return nullptr;
}
REIMPL_REPLACE(0x140453310,leaf::Create_Story_Event_QH);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"

namespace leaf {
void Destroy_Text_Record_QH(void* self) {
 engine::resources::Destroy_Hardpoint_Record(*static_cast<engine::resources::Hardpoint_Record*>(self));
}
REIMPL_REPLACE(0x14053ee10,leaf::Destroy_Text_Record_QH);
}

#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include <d3d9.h>
namespace {
struct QuadIndices { std::uint16_t A,B,C,D,E,F; };
static_assert(sizeof(QuadIndices)==12);
static_assert(offsetof(QuadIndices,A)==0);
static_assert(offsetof(QuadIndices,B)==2);
static_assert(offsetof(QuadIndices,C)==4);
static_assert(offsetof(QuadIndices,D)==6);
static_assert(offsetof(QuadIndices,E)==8);
static_assert(offsetof(QuadIndices,F)==10);
}
namespace leaf {
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
namespace {
// LandTeamContainerLocomotorBehaviorClass, identified by the caller
// 1405adfb0 <- slot method 1405ad690, vtable 1408a3630.
struct MotionState { std::uint8_t Pad[0x48]; std::int32_t State; std::uint8_t Pad4c[0xa0]; float Speed; std::uint8_t Padf0[0x68]; float RequestedSpeed; };
static_assert(offsetof(MotionState,State)==0x48);
static_assert(offsetof(MotionState,Speed)==0xec);
static_assert(offsetof(MotionState,RequestedSpeed)==0x158);
struct MovingObject { std::uint8_t Pad[0x78]; float Position[3],Orientation[3]; std::uint8_t Pad90[0x18]; MotionState* Motion; std::uint8_t Pada8[0x1e8]; void* Type; };
static_assert(offsetof(MovingObject,Position)==0x78);
static_assert(offsetof(MovingObject,Orientation)==0x84);
static_assert(offsetof(MovingObject,Motion)==0xa8);
static_assert(offsetof(MovingObject,Type)==0x298);
struct TeamMotion { void* Vtable; std::uint8_t Pad08[0x20]; MovingObject* Owner; };
static_assert(offsetof(TeamMotion,Owner)==0x28);
struct PathState { std::uint8_t Pad[0x60]; std::uint32_t Index; std::uint8_t Pad64[8]; std::uint8_t Turning,Enabled; };
static_assert(offsetof(PathState,Index)==0x60);
static_assert(offsetof(PathState,Turning)==0x6c);
static_assert(offsetof(PathState,Enabled)==0x6d);
struct PathSpeed { std::uint32_t Kind; float Scale; };
static_assert(offsetof(PathSpeed,Scale)==4);
float MinSS(float a,float b) { return a<b?a:b; }
}
namespace leaf {
float Update_Team_Movement_Speed_QH(void* self) {
    auto* team=static_cast<TeamMotion*>(self); auto* state=team->Owner->Motion;
    auto* path=static_cast<PathState*>(collision::Collision_Last_Ticket(state));
    const float maximum=collision::Collision_Type_Speed(team->Owner->Type,team->Owner);
    float turnRate=Scaled_Field_38C_By_Mode(team->Owner->Type);
    if(::collision::Object_Component_State_Is_Seven(team->Owner)) turnRate*=*engine::config::Game_Constants_Field<float,0x150c>();
    // LandTeamContainerLocomotorBehaviorClass slots 92 and 91 share
    // 1405ab540: self -> float. Slot 57 is 14042cc20: self -> AL.
    const float acceleration=Slot<float(*)(void*)>(self,92)(self);
    float desired=maximum;
    if(Slot<bool(*)(void*)>(self,57)(self)) {
        desired=state->RequestedSpeed;
        if(desired==0.0f) tiny::Set_Dword_Field<0x48>(state,20);
    }
    if(!path||!path->Enabled) desired=acceleration;
    std::uint8_t immediate=0;
    float speed=state->Speed;
    if(path) {
        float current[4]={team->Owner->Orientation[0],team->Owner->Orientation[1],team->Owner->Orientation[2],0};
        auto* last=static_cast<PathState*>(collision::Collision_Last_Ticket(team->Owner->Motion));
        float next[4];
        if(!last) { next[0]=team->Owner->Orientation[0];next[1]=team->Owner->Orientation[1];next[2]=team->Owner->Orientation[2]; }
        else Path_Facing_Orientation_CG(self,next,last,last->Index,team->Owner->Position,0);
        const bool close=reimpl::original<bool(*)(const float*,const float*,float)>(0x14020afe0)(current,next,turnRate);
        if(!path->Turning&&!close) {
            const auto* item=static_cast<PathSpeed*>(Gated_Vector_Element_JN(path,path->Index));
            const float factor=item->Scale;
            if(desired>factor*maximum) {
                if(!(factor*maximum>desired)) desired=factor*maximum;
                if(desired==0.0f) tiny::Set_Dword_Field<0x48>(state,20);
            }
        }
        const auto* item=static_cast<PathSpeed*>(Gated_Pointer_Element_QF(path,path->Index+1));
        const float nextSpeed=item->Scale*maximum;
        if(speed>nextSpeed) {
            const double stopDistance=static_cast<double>(speed*speed-nextSpeed*nextSpeed)/(static_cast<double>(acceleration)*2.0);
            // Original local at rsp+70 has 16 bytes through the next local.
            float bisector[4];
            behaviors::Locomotor_Path_Bisector(path,bisector,team->Owner);
            float direction[4]={0,0,0,0};
            if(Get_Path_Segment_Delta(path,path->Index,direction)) {
                direction[2]=0; Normalize_Vector3_Fast_BP(direction);
                float orientation[4];
                float* facing=Degrees_To_Cos_Sin_LB_Entry(team->Owner->Orientation,orientation);
                float normalized[4]={facing[0],facing[1],0,0};
                Normalize_Vector3_Fast_BP(normalized);
                float dx=direction[0],dy=direction[1];
                const float px=team->Owner->Position[0],py=team->Owner->Position[1];
                float length=std::sqrt(dx*dx+dy*dy);
                if(static_cast<double>(length)>0.0) { float scale=1.0f/length; dx*=scale;dy*=scale; }
                const float nx=bisector[2],ny=-bisector[3];
                const float parallel=static_cast<float>(std::fabs(static_cast<double>(nx*dy+dx*ny)));
                if(parallel!=1.0f) {
                    const float determinant=dx*nx-dy*ny;
                    if(determinant!=0.0f) {
                        const float distance=((bisector[0]-px)*dy-(bisector[1]-py)*dx)/determinant;
                        const float x=px-(bisector[0]+distance*ny),y=py-(bisector[1]+distance*nx);
                        const float toIntersection=std::sqrt(y*y+x*x);
                        if(stopDistance>=static_cast<double>(toIntersection)) {
                            if(!(nextSpeed>desired)) desired=nextSpeed;
                            if(desired==0.0f) tiny::Set_Dword_Field<0x48>(state,20);
                        }
                    }
                }
            }
        }
    }
    // GameModeClass slot 70: Land 1403b7f20 returns collision manager;
    // Space/Galactic 14017d070 return null. No arguments beyond self.
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    void* collisions=Slot<void*(*)(void*)>(mode,70)(mode);
    if(collisions) desired=MinSS(Minimum_Collision_Speed_OK(collisions,desired,team->Owner,&immediate),desired);
    float result=Team_Rear_Member_Speed_MJ(self);
    if(!(result>desired)) { result=Team_Rear_Member_Speed_MJ(self); desired=result; }
    if(state->State==20) desired=acceleration;
    if(desired>speed) {
        result=Slot<float(*)(void*)>(self,91)(self);
        result=MinSS(result,desired-speed); speed+=result;
    } else if(speed>desired) {
        if(immediate) speed=desired;
        else { result=speed-desired; speed-=MinSS(acceleration,result); }
    }
    state->Speed=0.0f>speed?0.0f:MinSS(maximum,speed);
    return result;
}
REIMPL_REPLACE(0x1405aaf70,leaf::Update_Team_Movement_Speed_QH);
}
