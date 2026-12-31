#include "game/application/development_session.hpp"
#include "game/render/placement_region.hpp"
#include "game/render/placement_rays.hpp"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include "game/simulation/work_profile.hpp"
#include "game/production/saved_queue.hpp"
#include "game/production/construction_record.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/land_search.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/video/playback.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/subplot_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/lua_api.hpp"
#include <new>
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/lua/script/files.hpp"
#include "game/lua/libraries.hpp"
#include "game/render/particle_state.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown except the RTTI-named alTerrainTrack below.
struct Particle_Definition_ZA {
    std::uint8_t Pad0[0x410]; std::int32_t Id;
    std::uint8_t Pad414[0x1d4]; game_stl::Vector<void*> Curve;
    std::uint8_t Pad600[0x14]; std::uint8_t Samples[0x20];
    std::uint8_t Pad634[0x24b]; std::uint8_t Live_Update;
    std::uint8_t Pad880[0x887]; std::uint8_t Dependent;
    Particle_Definition_ZA* Dependencies[2];
};
static_assert(offsetof(Particle_Definition_ZA,Id)==0x410);
static_assert(offsetof(Particle_Definition_ZA,Curve)==0x5e8);
static_assert(offsetof(Particle_Definition_ZA,Samples)==0x614);
static_assert(offsetof(Particle_Definition_ZA,Live_Update)==0x87f);
static_assert(offsetof(Particle_Definition_ZA,Dependent)==0x1107);
static_assert(offsetof(Particle_Definition_ZA,Dependencies)==0x1108);
struct Particle_ZA {
    std::uint8_t Pad0[0x118]; Particle_Definition_ZA* Definition;
    std::uint8_t Pad120[0x148]; std::uint8_t Live_Update;
};
static_assert(offsetof(Particle_ZA,Definition)==0x118);
static_assert(offsetof(Particle_ZA,Live_Update)==0x268);
struct Particle_Manager_ZA { std::uint8_t Pad0[0xd0]; game_stl::Vector<Particle_ZA*> Particles; };
static_assert(offsetof(Particle_Manager_ZA,Particles)==0xd0);
struct Terrain_Track_ZA {
    void* Vtable; std::uint32_t References; std::uint8_t PadC[4];
    void* Secondary_Vtable; void* Secondary_Link;
    std::uint8_t Spline[0xe8]; std::uint8_t Geometry[0x60];
    void* Vertex_Buffer; void* Index_Buffer; std::uint8_t Pad178[0x20];
    std::uint64_t Invalid_Pair; std::int32_t Invalid_Index; std::uint8_t Pad1A4[0xc];
    void* Buffers[6]; std::uint8_t Pad1E0[0x40];
    void* Text_Prefix; game_stl::String Text; std::uint8_t Pad248[8];
    void* Tail_Buffers[3];
};
static_assert(offsetof(Terrain_Track_ZA,Vtable)==0);
static_assert(offsetof(Terrain_Track_ZA,References)==8);
static_assert(offsetof(Terrain_Track_ZA,Secondary_Vtable)==0x10);
static_assert(offsetof(Terrain_Track_ZA,Secondary_Link)==0x18);
static_assert(offsetof(Terrain_Track_ZA,Spline)==0x20);
static_assert(offsetof(Terrain_Track_ZA,Geometry)==0x108);
static_assert(offsetof(Terrain_Track_ZA,Vertex_Buffer)==0x168);
static_assert(offsetof(Terrain_Track_ZA,Index_Buffer)==0x170);
static_assert(offsetof(Terrain_Track_ZA,Invalid_Pair)==0x198);
static_assert(offsetof(Terrain_Track_ZA,Invalid_Index)==0x1a0);
static_assert(offsetof(Terrain_Track_ZA,Buffers)==0x1b0);
static_assert(offsetof(Terrain_Track_ZA,Text_Prefix)==0x220);
static_assert(offsetof(Terrain_Track_ZA,Text)==0x228);
static_assert(offsetof(Terrain_Track_ZA,Tail_Buffers)==0x250);
struct Scene_Model_Owner_ZA { std::uint8_t Pad0[0x2278]; void* Model; std::uint8_t Pending; };
static_assert(offsetof(Scene_Model_Owner_ZA,Model)==0x2278);
static_assert(offsetof(Scene_Model_Owner_ZA,Pending)==0x2280);
struct Swept_History_ZA {
    game_stl::Vector<void*> Regions; std::uint32_t First; std::uint32_t Start;
    std::uint8_t Pad20[4]; std::uint8_t Dirty; std::uint8_t Pad25[3];
    std::int32_t Interval; std::uint8_t Pad2C[4]; std::uint8_t ClampA,ClampB;
};
static_assert(offsetof(Swept_History_ZA,Regions)==0);
static_assert(offsetof(Swept_History_ZA,First)==0x18);
static_assert(offsetof(Swept_History_ZA,Start)==0x1c);
static_assert(offsetof(Swept_History_ZA,Dirty)==0x24);
static_assert(offsetof(Swept_History_ZA,Interval)==0x28);
static_assert(offsetof(Swept_History_ZA,ClampA)==0x30);
static_assert(offsetof(Swept_History_ZA,ClampB)==0x31);
struct Path_Parameters_ZA {
    float Position[6]; std::uint64_t Object; std::uint32_t Masks[4];
    float Radius; std::uint32_t Mode; std::uint8_t Flag; std::uint8_t Pad39[3];
    std::uint32_t Limits[2]; std::uint8_t Flag44,Flag45; std::uint8_t Pad46[2]; std::uint32_t Last;
};
static_assert(offsetof(Path_Parameters_ZA,Position)==0);
static_assert(offsetof(Path_Parameters_ZA,Object)==0x18);
static_assert(offsetof(Path_Parameters_ZA,Masks)==0x20);
static_assert(offsetof(Path_Parameters_ZA,Radius)==0x30);
static_assert(offsetof(Path_Parameters_ZA,Mode)==0x34);
static_assert(offsetof(Path_Parameters_ZA,Flag)==0x38);
static_assert(offsetof(Path_Parameters_ZA,Limits)==0x3c);
static_assert(offsetof(Path_Parameters_ZA,Flag44)==0x44);
static_assert(offsetof(Path_Parameters_ZA,Flag45)==0x45);
static_assert(offsetof(Path_Parameters_ZA,Last)==0x48);
struct Path_Finder_ZA { std::uint8_t Pad0[8]; std::uint8_t Path_State[0x13b]; std::uint8_t Retry; };
static_assert(offsetof(Path_Finder_ZA,Path_State)==8);
static_assert(offsetof(Path_Finder_ZA,Retry)==0x143);
struct Script_Callback_ZA {
    std::uint8_t Pad0[0x30]; std::uint8_t Identity[0x10]; std::uint8_t Enabled;
    std::uint8_t Pad41[7]; void* Value; std::uint64_t Token; std::uint32_t Kind;
};
static_assert(offsetof(Script_Callback_ZA,Identity)==0x30);
static_assert(offsetof(Script_Callback_ZA,Enabled)==0x40);
static_assert(offsetof(Script_Callback_ZA,Value)==0x48);
static_assert(offsetof(Script_Callback_ZA,Token)==0x50);
static_assert(offsetof(Script_Callback_ZA,Kind)==0x58);
struct Script_Table_ZA { game_stl::Vector<game_stl::Vector<void*>>* Rows; void* Context; };
static_assert(offsetof(Script_Table_ZA,Rows)==0);
static_assert(offsetof(Script_Table_ZA,Context)==8);
}
namespace leaf {
void Remove_Particle_Curve_Entry_ZA(void* self,std::int32_t index) {
    auto* p=static_cast<Particle_ZA*>(self); auto* d=p->Definition;
    void** at=d->Curve.First+index;
    reimpl::call<void*>(0x14076bd80,at,at+1,static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(d->Curve.Last)-reinterpret_cast<std::uintptr_t>(at+1)));
    --d->Curve.Last;
    Sample_Byte_Curve_KV(&d->Curve,d->Samples,0x20);
    if(p->Live_Update || p->Definition->Live_Update) Refresh_Particles_YI(self,1);
}
REIMPL_REPLACE(0x140162820,leaf::Remove_Particle_Curve_Entry_ZA);

void* Construct_Terrain_Track_ZA(void* self) {return engine::graphics::Construct_Terrain_Track(self);}
REIMPL_REPLACE(0x140153be0,leaf::Construct_Terrain_Track_ZA);

void Set_Scene_Model_ZA(void* self,const char* filename) {
    auto* p=static_cast<Scene_Model_Owner_ZA*>(self);
    if(p->Model){Detach_Scene_Model_OP(self);if(p->Model){
        // Signature from call site 0x1402fab0e: rcx only; rdx volatile after direct call.
        (*static_cast<void(***)(void*)>(p->Model))[1](p->Model);p->Model=nullptr;
    }}
    void* model=Load_Model_Animations_YP(filename,nullptr);
    if(!model)return;
    if(p->Model!=model){if(p->Model){
        // Signature from call site 0x1402fab42: rcx only, rdx is vtable scratch.
        (*static_cast<void(***)(void*)>(p->Model))[1](p->Model);
    }p->Model=model;
        // Signature from call site 0x1402fab52: rcx only (AddRef slot 0).
        (*static_cast<void(***)(void*)>(model))[0](model);
    }
    Set_Flag_Pair(model,1);leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(model)),0);p->Pending=0;
}
REIMPL_REPLACE(0x1402faae0,leaf::Set_Scene_Model_ZA);

bool Query_Swept_History_ZA(void* self,const float* rect,float time,std::int32_t skip_a,std::int32_t skip_b) {
    auto* p=static_cast<Swept_History_ZA*>(self);
    if(p->Dirty)Reset_Swept_Bounds_YN(self);
    const float start=static_cast<float>(p->Start);float sample=time;
    if(start>time){if(!p->ClampB&&!p->ClampA)return false;sample=start;}
    const float index_float=(sample-start)/static_cast<float>(p->Interval);
    std::uint32_t index=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(index_float)));
    const auto count=static_cast<std::uint64_t>(p->Regions.Last-p->Regions.First);
    if(index>=count)index=static_cast<std::uint32_t>(count)-1;
    const std::uint32_t slot=static_cast<std::uint32_t>((p->First+index)%count);
    void* region=p->Regions.First[slot];if(!region)return false;
    // addsd uses 0.5 (double at 0x140854fb0), then signed 64-bit conversion; r8d consumed.
    const auto t=static_cast<std::uint32_t>(_mm_cvttsd_si64(_mm_set_sd(static_cast<double>(time)+0.5)));
    return Region_Overlaps_At_Time_VX(region,rect,t,skip_a,skip_b);
}
REIMPL_REPLACE(0x1405d7b20,leaf::Query_Swept_History_ZA);



std::uintptr_t Update_Galactic_Summary_At_Time_ZA(void* self,std::int32_t time) {
    if(!*reimpl::at<std::uint8_t>(0x140a62590)||!self)return 0;
    // Signature from call site 0x140118b80: rcx and untouched incoming edx=time; eax read.
    if((*static_cast<std::int32_t(***)(void*,std::int32_t)>(self))[28](self,time)){
        return reimpl::original<std::uint64_t(*)()>(0x140118390)();
    }
    auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(time)-static_cast<std::uint32_t>(*reimpl::at<std::int32_t>(0x140a62594)));
    if(elapsed>=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()){
        *reimpl::at<std::int32_t>(0x140a62594)=time;Update_Galactic_Summary_YU(self);
    }return 0; // Remaining paths leave only a query/comparison or the void updater in rax.
}
REIMPL_REPLACE(0x140118b60,leaf::Update_Galactic_Summary_At_Time_ZA);

void Clear_Particle_Dependencies_ZA(void* self,std::int32_t index) {
    // IAT 0x1407fd358 checked: GetCurrentThreadId.
    if((*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>()&&*engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return;
    auto* m=static_cast<Particle_Manager_ZA*>(self);auto* d=m->Particles.First[index]->Definition;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(m->Particles.Last-m->Particles.First);++i){
        auto* p=m->Particles.First[i];
        if(Get_Particle_Linked_Definition(p,2)==d||Get_Particle_Linked_Definition(p,1)==d){
            if(p)Set_Spawn_Dependency_YR(p,nullptr,p->Definition->Dependencies[0]!=d?2:1);break;
        }
    }
    for(int slot=0;slot<2;++slot){if(d->Dependencies[slot]){
        d->Dependencies[slot]->Dependent=0;
        const auto count=static_cast<std::uint64_t>(m->Particles.Last-m->Particles.First);
        const std::int32_t id=d->Dependencies[slot]->Id;Particle_ZA* match=nullptr;
        for(std::uint32_t i=0;i<count;++i){auto* p=m->Particles.First[i];if(p->Definition->Id==id){match=p;break;}}
        Refresh_Particles_YI(match,1);d->Dependencies[slot]=nullptr;
    }}
}
REIMPL_REPLACE(0x1401748e0,leaf::Clear_Particle_Dependencies_ZA);

bool Find_Path_With_Retry_ZA(void* self,const void* parameters,void* output) {
    engine::pathfinding::Land_Search search(parameters);
    auto* p=static_cast<Path_Finder_ZA*>(self);p->Retry=0;
    reimpl::original<void(*)(void*)>(0x14054e720)(output);
    if(!Build_Obstacle_Path_YU(self))return false;
    Reset_Grid_Storage_UY(self);
    reimpl::original<void(*)(void*,void*)>(0x14001fa90)(output,p->Path_State);
    if(Find_Terrain_Graph_Path_VE(self,const_cast<void*>(parameters),output))return true;
    p->Retry=1;return Find_Terrain_Graph_Path_VE(self,const_cast<void*>(parameters),output);
}
REIMPL_REPLACE(0x14067b730,leaf::Find_Path_With_Retry_ZA);

std::uint8_t Save_Script_Callback_ZA(void* self,void* script,ChunkWriterClass* w) {
    auto* p=static_cast<Script_Callback_ZA*>(self);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0));
    ok&=static_cast<std::uint8_t>(Write_Chunk_With_Callback(self,script,w));ok&=static_cast<std::uint8_t>(w->End_Chunk());ok&=static_cast<std::uint8_t>(w->Begin_Chunk(1));
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2));ok&=static_cast<std::uint8_t>(w->Write(&p->Enabled,1,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5));ok&=static_cast<std::uint8_t>(w->Write(&p->Token,8,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(6));ok&=static_cast<std::uint8_t>(w->Write(&p->Kind,4,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    void* identity=p?p->Identity:nullptr;
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));ok&=static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(4));ok&=static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Script_Value_YQ(w,p->Value,script)));ok&=static_cast<std::uint8_t>(w->End_Chunk());return ok;
}
REIMPL_REPLACE(0x1406ae140,leaf::Save_Script_Callback_ZA);

std::uint32_t Save_Script_Table_ZA(void* self,ChunkWriterClass* w) {
    auto* p=static_cast<Script_Table_ZA*>(self);if(!p->Rows)return 1;
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0));
    auto count=static_cast<std::int32_t>(p->Rows->Last-p->Rows->First);void* identity=self;
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5));ok&=static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(4));ok&=static_cast<std::uint8_t>(w->Write(&count,4,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(w->End_Chunk());
    for(std::int32_t i=0;i<count;++i){auto* row=p->Rows->First+i;auto length=static_cast<std::int32_t>(row->Last-row->First);
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(1));ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(6));ok&=static_cast<std::uint8_t>(w->Write(&length,4,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(w->End_Chunk());
        for(std::int32_t j=0;j<length;++j){ok&=static_cast<std::uint8_t>(w->Begin_Chunk(7));void** first=row->First;
            void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(p->Context));
            ok&=static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Script_Value_YQ(w,first[j],context)));ok&=static_cast<std::uint8_t>(w->End_Chunk());
        }
    }return ok;
}
REIMPL_REPLACE(0x1406892e0,leaf::Save_Script_Table_ZA);
}

#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/ability/perceptual_evaluator.hpp"
namespace {
struct Particle_Group_ZA {
    std::uint8_t Pad0[0xd0];game_stl::Vector<void*> Particles;
    std::uint8_t PadE8[0x238];std::uint32_t Detail[6];
};
static_assert(offsetof(Particle_Group_ZA,Particles)==0xd0);
static_assert(offsetof(Particle_Group_ZA,Detail)==0x320);
struct Particle_Parent_ZA {std::uint8_t Pad0[0x100];void* Parent;};
static_assert(offsetof(Particle_Parent_ZA,Parent)==0x100);
struct Story_Vector_ZA {void* Vtable;void* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Story_Vector_ZA)==0x18);
static_assert(offsetof(Story_Vector_ZA,Vtable)==0);
static_assert(offsetof(Story_Vector_ZA,Data)==8);
static_assert(offsetof(Story_Vector_ZA,Count)==0x10);
static_assert(offsetof(Story_Vector_ZA,Capacity)==0x14);
struct Story_Subplot_ZA {
    void* Vtable;std::uint8_t Pad8[0x10];foundation::IdentityMap Events;
    Story_Vector_ZA By_Type[61];void* Script;Story_Vector_ZA Active;
    std::uint8_t Pad630[0x10];game_stl::String Name;
};
static_assert(offsetof(Story_Subplot_ZA,Vtable)==0);
static_assert(offsetof(Story_Subplot_ZA,Events)==0x18);
static_assert(offsetof(Story_Subplot_ZA,By_Type)==0x58);
static_assert(offsetof(Story_Subplot_ZA,Script)==0x610);
static_assert(offsetof(Story_Subplot_ZA,Active)==0x618);
static_assert(offsetof(Story_Subplot_ZA,Name)==0x640);
// Signatures from call sites in 0x14052e220 / 0x140370b80: Release uses rcx;
// scalar/vector deleting destructor uses rcx,edx flags and returns an unused pointer.
void Release_ZA(void* p){(*static_cast<void(***)(void*)>(p))[1](p);}
void Free_Process_Heap_ZA(void* p){
    void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,p);
}
void Clear_Story_Vector_ZA(Story_Vector_ZA& v){
    if(v.Data){if(v.Capacity&0x80000000)Free_Process_Heap_ZA(v.Data);else game_stl::Game_Delete(v.Data,0);
        v.Capacity&=0x80000000;v.Data=nullptr;v.Count=0;
    }
}
struct Mode_Owner_ZA {
    std::uint8_t Pad0[0x31];std::uint8_t Flags[4];std::uint8_t Pad35[0x203];std::int32_t Selected;
    std::uint8_t Pad23C[0x4c];void* References[7];void* Dynamic_Vtable;void** Dynamic_Data;std::int32_t Dynamic_Count;
    std::uint8_t Pad2D4[0x3fc];Story_Vector_ZA Names;
    std::uint8_t Pad6E8[0x13b0];game_stl::Vector<void*> Lists[2];
    std::uint8_t Pad1AC8[0x30];void* Script;std::uint8_t Pad1B00[0x8a0];void* Array;
};
static_assert(offsetof(Mode_Owner_ZA,Flags)==0x31);
static_assert(offsetof(Mode_Owner_ZA,Selected)==0x238);
static_assert(offsetof(Mode_Owner_ZA,References)==0x288);
static_assert(offsetof(Mode_Owner_ZA,Dynamic_Data)==0x2c8);
static_assert(offsetof(Mode_Owner_ZA,Dynamic_Count)==0x2d0);
static_assert(offsetof(Mode_Owner_ZA,Names)==0x6d0);
static_assert(offsetof(Mode_Owner_ZA,Lists)==0x1a98);
static_assert(offsetof(Mode_Owner_ZA,Script)==0x1af8);
static_assert(offsetof(Mode_Owner_ZA,Array)==0x23a0);
struct Secondary_Reference_ZA{void* Pad0;void* Reference_Vtable;};
static_assert(offsetof(Secondary_Reference_ZA,Reference_Vtable)==8);
struct Task_Type_ZA{std::uint8_t Pad0[0x11c];std::uint32_t Id;};
static_assert(offsetof(Task_Type_ZA,Id)==0x11c);
struct Task_Node_ZA{Task_Node_ZA* Next;Task_Node_ZA* Prev;Task_Type_ZA* Type;std::uint8_t Map[0x20];};
static_assert(offsetof(Task_Node_ZA,Next)==0);
static_assert(offsetof(Task_Node_ZA,Type)==0x10);
static_assert(offsetof(Task_Node_ZA,Map)==0x18);
struct Task_Lists_ZA{
    std::uint8_t Pad0[8];Story_Vector_ZA Lists[2];void* States[2];std::uint8_t Pad48[8];Task_Node_ZA* HeadA;
    std::uint8_t Pad58[0x38];Task_Node_ZA* HeadB;
};
static_assert(offsetof(Task_Lists_ZA,Lists)==8);
static_assert(offsetof(Task_Lists_ZA,States)==0x38);
static_assert(offsetof(Task_Lists_ZA,HeadA)==0x50);
static_assert(offsetof(Task_Lists_ZA,HeadB)==0x90);
}
namespace leaf {
void* Clone_Particle_Group_ZA(void* self){
    auto* s=static_cast<Particle_Group_ZA*>(self);void* allocation=game_stl::Game_New(0x340);
    auto* result=static_cast<Particle_Group_ZA*>(allocation?Construct_Particle_Group_QI(allocation):nullptr);
    try {
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Particles.Last-s->Particles.First);++i){
        auto* particle=static_cast<Particle_ZA*>(s->Particles.First[i]);void* definition=particle->Definition;
        const bool multiple=Has_Multiple_Items_SF(definition);
        particle=static_cast<Particle_ZA*>(s->Particles.First[i]);
        // Signature from call site 0x140171ca0: rcx only; rdx/r8/r9 volatile.
        void* item=multiple?leaf::First_Registered_Particle(definition):(*reinterpret_cast<void*(***)(void*)>(particle))[5](particle);
        void* previous_parent=static_cast<Particle_Parent_ZA*>(item)->Parent;
        static_cast<Particle_Parent_ZA*>(item)->Parent=result;
        // Signatures from 0x140171c54/69/85 and ca0/cb8/ccd/ce9: rcx only, refcount slots.
        (*static_cast<void(***)(void*)>(item))[0](item);
        try {
            if(result->Particles.Last==result->Particles.End)Insert_Reference_SV(&result->Particles,result->Particles.Last,&item);
            else{*result->Particles.Last=item;(*static_cast<void(***)(void*)>(item))[0](item);++result->Particles.Last;}
        } catch(...) {
            // A borrowed particle remains in its original membership list until
            // publication succeeds. Restore its parent before dropping our ref.
            if(multiple) static_cast<Particle_Parent_ZA*>(item)->Parent=previous_parent;
            Release_ZA(item);
            throw;
        }
        Release_ZA(item);if(multiple)Release_First_Particle_LZ(definition);
    }
    if((*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()!=*engine::threading::Main_Id_Field<std::uint32_t>()||!*engine::graphics::Render_Pass_Active_Field<std::uint8_t>()){
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(result->Particles.Last-result->Particles.First);++i)
            leaf::Relink_Inner_1108_1110(result->Particles.First[i]);
    }
    for(int i=0;i<6;++i)result->Detail[i]=s->Detail[i];Update_Particle_Detail_YR(result,2);return result;
    } catch(...) {
        // Failed clones were never published. Release their vector directly;
        // normal deletion would first allocate membership nodes to pool them.
        alParticleGroup_Clear_PA(result,0);
        alParticleGroup_Delete_QU(result,1);
        throw;
    }
}
REIMPL_REPLACE(0x140171bb0,leaf::Clone_Particle_Group_ZA);

void Destroy_Story_Subplot_ZA(void* self){
    auto* p=static_cast<Story_Subplot_ZA*>(self);engine::story::Install_Subplot_Table(p);
    engine::story::Destroy_Event_Vector(&p->Active);
    if(p->Script){Shutdown_Script_YQ(p->Script);if(p->Script){Release_ZA(p->Script);p->Script=nullptr;}}
    for(auto* n=p->Events.sentinel->next;n!=p->Events.sentinel;n=n->next){void* event=reinterpret_cast<void*>(n->value);
        if(event){Release_ZA(event);(*static_cast<void*(***)(void*,std::uint32_t)>(event))[0](event,1);}
    }
    foundation::clear_identity_map(&p->Events);
    for(auto& v:p->By_Type)engine::story::Destroy_Event_Vector(&v);
    game_stl::Tidy(&p->Name);
    engine::story::Destroy_Event_Vector(&p->Active);
    if(p->Script)Release_ZA(p->Script);
    for(int i=60;i>=0;--i)engine::story::Destroy_Event_Vector(&p->By_Type[i]);
    foundation::Destroy_Identity_Map(&p->Events);game::Destroy_Signal_Generator(self);
}
REIMPL_REPLACE(0x14052e220,leaf::Destroy_Story_Subplot_ZA);

void Reset_Mode_References_ZA(void* self){
    auto* p=static_cast<Mode_Owner_ZA*>(self);
    for(auto& ref:p->References)if(ref){Release_ZA(ref);ref=nullptr;}
    for(std::int32_t i=0;i<p->Dynamic_Count;++i){void** data=p->Dynamic_Data;if(data[i]){Release_ZA(data[i]);data[i]=nullptr;}}
    if(p->Names.Data){if(p->Names.Capacity&0x80000000)Free_Process_Heap_ZA(p->Names.Data);
        else{auto* first=static_cast<game_stl::String*>(p->Names.Data);const auto count=reinterpret_cast<std::uint64_t*>(first)[-1];
            for(auto i=count;i>0;--i)game_stl::Tidy(first+i-1);
            foundation::Deallocate_Sized(reinterpret_cast<std::uint64_t*>(first)-1,count*32+8);
        }
        p->Names.Capacity&=0x80000000;p->Names.Data=nullptr;p->Names.Count=0;
    }
    std::memset(p->Flags,0,4);p->Selected=-1;
    for(auto& list:p->Lists){void** end=list.Last;void** it=list.First;
        if(it!=end){for(;it!=end;++it){if(*it){auto* o=static_cast<Secondary_Reference_ZA*>(*it);Release_ZA(&o->Reference_Vtable);}}it=list.First;}
        list.Last=it;
    }
    if(p->Script){Shutdown_Script_YQ(p->Script);if(p->Script){Release_ZA(p->Script);p->Script=nullptr;}}
    if(p->Array){auto* cookie=static_cast<std::uint64_t*>(p->Array)-1;
        if(*cookie)(*static_cast<void*(***)(void*,std::uint32_t)>(p->Array))[0](p->Array,3);
        else foundation::Deallocate_Sized(cookie,8);p->Array=nullptr;
    }
}
REIMPL_REPLACE(0x140370b80,leaf::Reset_Mode_References_ZA);

std::uint32_t Save_Task_Lists_ZA(void* self,ChunkWriterClass* w){
    auto* p=static_cast<Task_Lists_ZA*>(self);
    engine::production::Saved_Queue queues[2];
    for(int side=0;side<2;++side){
        auto& q=queues[side];
        q.Count=p->Lists[side].Count;
        auto** records=static_cast<engine::production::Construction_Record**>(p->Lists[side].Data);
        if(!q.Valid_Count()||(q.Count&&!records))return 0;
        for(int i=0;i<q.Count;++i){
            auto* record=records[i];
            if(!record||!record->Type)return 0;
            q.Type[i]=static_cast<Task_Type_ZA*>(record->Type)->Id;
            q.Time[i]=record->Time;
            q.Span[i]=Pair_Span_Over_Global_Divisor(record->Clock);
            q.Player[i]=record->Player;
            q.Flags[i]=record->Flags;
            q.Remaining[i]=record->Remaining;
            q.Cost[i]=record->Cost;
            q.Building[i]=record->Building;
        }
    }
    std::uint8_t ok=1;
    auto add=[&](bool b){ok=static_cast<std::uint8_t>(ok&static_cast<std::uint8_t>(b));};
    for(auto state:p->States){add(w->Begin_Chunk(7));ok&=static_cast<std::uint8_t>(Save_Task_State_YU(state,w));add(w->End_Chunk());}
    for(int side=0;side<2;++side){
        if(!w->Begin_Chunk(14+side))return 0;
        add(queues[side].Write(*w));
        add(w->End_Chunk());
    }
    for(int side=0;side<2;++side){auto head=[&](){return side?p->HeadB:p->HeadA;};
        for(auto* n=head()->Next;n!=head();n=n->Next){add(w->Begin_Chunk(side?11:8));add(w->Begin_Chunk(side?12:9));
            auto id=n->Type->Id;add(w->Begin_Micro_Chunk(static_cast<std::uint8_t>(side?10:9)));add(w->Write(&id,4,nullptr));add(w->End_Micro_Chunk());add(w->End_Chunk());
            add(w->Begin_Chunk(side?13:10));add(Save_Timed_Record_Map_KX(n->Map,w));add(w->End_Chunk());add(w->End_Chunk());
        }
    }return ok;
}
REIMPL_REPLACE(0x14055ab30,leaf::Save_Task_Lists_ZA);
}
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_t/leaf_api_lua_t.hpp"
#include "game/lua/lua_u/leaf_api_lua_u.hpp"
namespace {
// Each instantiation supplies the exact call-site signature. Only a vtable pointer is read here.
template<std::size_t Slot,class R,class... A> R Virtual_ZA(void* self,A... args){
    using Fn=R(*)(void*,A...);return (*static_cast<Fn**>(self))[Slot](self,args...);
}
void* Control_ZA(std::int32_t id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
float* Control_Size_ZA(void* p){return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(p));}
struct Sabotage_UI_ZA{
    std::uint8_t Pad0[0x28e0];void* BlockingA;std::uint8_t Pad28E8[0x20];void* BlockingB;
    std::uint8_t Pad2910[0x20];void* BlockingC;std::uint8_t Pad2938[0x18];Story_Vector_ZA Text_Controls;
    std::uint8_t Pad2968[0xcc];std::uint8_t Busy;std::uint8_t Pad2A35[0xd3];std::uint8_t Sabotage;
    std::uint8_t Pad2B09[3];float Cost;std::int32_t Kind;std::uint8_t Pad2B14[4];void* Target;
    std::uint8_t Pad2B20[0x38];std::uint8_t Modal;std::uint8_t Pad2B59[0x17];std::uint8_t OtherModal;
};
static_assert(offsetof(Sabotage_UI_ZA,BlockingA)==0x28e0);
static_assert(offsetof(Sabotage_UI_ZA,BlockingB)==0x2908);
static_assert(offsetof(Sabotage_UI_ZA,BlockingC)==0x2930);
static_assert(offsetof(Sabotage_UI_ZA,Text_Controls)==0x2950);
static_assert(offsetof(Sabotage_UI_ZA,Busy)==0x2a34);
static_assert(offsetof(Sabotage_UI_ZA,Sabotage)==0x2b08);
static_assert(offsetof(Sabotage_UI_ZA,Cost)==0x2b0c);
static_assert(offsetof(Sabotage_UI_ZA,Kind)==0x2b10);
static_assert(offsetof(Sabotage_UI_ZA,Target)==0x2b18);
static_assert(offsetof(Sabotage_UI_ZA,Modal)==0x2b58);
static_assert(offsetof(Sabotage_UI_ZA,OtherModal)==0x2b70);
bool UI_Blocked_ZA(const Sabotage_UI_ZA* p){return p->Modal||p->BlockingB||p->Sabotage||p->BlockingA||p->BlockingC||p->Busy||p->OtherModal;}
void Set_Localized_Control_ZA(void* control,const char* key,bool flag=false){
    game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    leaf::Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&text);
    Virtual_ZA<41,void>(control,&text,std::uint8_t{1},std::uint32_t{0});
    if(flag)Virtual_ZA<52,void>(control,std::uint8_t{1});game_stl::Tidy(&text);
}
void Tidy_Wide_Vector_ZA(game_stl::Vector<game_stl::WString>& v){
    if(v.First){for(auto* p=v.First;p!=v.Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(&v);}
}
struct Story_Mode_ZA{std::uint8_t Pad0[0xa0];std::uint8_t Story[8];};
static_assert(offsetof(Story_Mode_ZA,Story)==0xa0);
struct Vertex_ZA{float Position[3];float Normal[3];std::uint64_t Empty18;std::uint64_t Empty20;std::uint64_t Empty28;std::uint64_t Empty30;float Uv[6];std::uint8_t Pad50[0x40];};
static_assert(sizeof(Vertex_ZA)==0x90);
static_assert(offsetof(Vertex_ZA,Position)==0);
static_assert(offsetof(Vertex_ZA,Normal)==0xc);
static_assert(offsetof(Vertex_ZA,Empty18)==0x18);
static_assert(offsetof(Vertex_ZA,Empty20)==0x20);
static_assert(offsetof(Vertex_ZA,Empty28)==0x28);
static_assert(offsetof(Vertex_ZA,Empty30)==0x30);
static_assert(offsetof(Vertex_ZA,Uv)==0x38);
struct Mesh_ZA{std::uint8_t Pad0[0xc8];game_stl::String Name;};
static_assert(offsetof(Mesh_ZA,Name)==0xc8);
struct Script_Init_ZA{std::uint8_t Pad0[0x58];lua50::lua_State* State;std::uint8_t Pad60[0xd0];std::int32_t Id;};
static_assert(offsetof(Script_Init_ZA,State)==0x58);
static_assert(offsetof(Script_Init_ZA,Id)==0x130);
struct Script_Path_ZA{void* Vtable;std::int32_t References;std::uint8_t PadC[4];game_stl::String Path;};
static_assert(offsetof(Script_Path_ZA,Vtable)==0);
static_assert(offsetof(Script_Path_ZA,References)==8);
static_assert(offsetof(Script_Path_ZA,Path)==0x10);
struct Script_Map_Node_ZA{std::uint8_t Pad0[0x18];void* Value;};
static_assert(offsetof(Script_Map_Node_ZA,Value)==0x18);
}
namespace leaf {
void Open_Sabotage_Menu_ZA(void* self,std::int32_t kind,float cost,void* target){
    auto* p=static_cast<Sabotage_UI_ZA*>(self);if(UI_Blocked_ZA(p))return;
    void* panel=Control_ZA(0x355);if(!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(panel)))return;
    // Signatures from 0x1403c839e/83ad: rcx,edx=0; vtable in r8 is scratch.
    Virtual_ZA<16,void>(panel,std::uint32_t{0});Virtual_ZA<15,void>(panel,std::uint32_t{0});
    p->Cost=cost;p->Kind=kind;p->Target=target;p->Sabotage=1;
    if(void* title=Control_ZA(0x357))Set_Localized_Control_ZA(title,"TEXT_SABOTAGE_BUILDING",true);
    if(void* icon=Control_ZA(0x356))Virtual_ZA<41,void>(icon,static_cast<void*>(nullptr),std::uint8_t{1},std::uint32_t{0});
    void* button=Control_ZA(0x358);Virtual_ZA<20,void>(button,std::uint32_t{0},std::uint32_t{0});Virtual_ZA<15,void>(button,std::uint8_t{1});
    if(void* cancel=Control_ZA(0x359))Set_Localized_Control_ZA(cancel,"TEXT_BUTTON_CANCEL");
    if(void* prototype=Control_ZA(0x35a)){
        game_stl::WString description;description.Pointer=nullptr;description.Size=0;description.Capacity=7;
        game_stl::Vector<game_stl::WString> lines{};
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),reimpl::at<const char>(0x140868298),&description);
        float* size=Control_Size_ZA(prototype);std::int32_t width=_mm_cvttss_si32(_mm_set_ss(size[0]));
        if(localization::Current_As<std::int32_t>()==5)width=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(width)**engine::config::Game_Constants_Field<float,0x2b8>()));
        Wrap_Wide_Text_TQ(self,&description,&lines,static_cast<std::uint32_t>(width));float position[3]={0,0,0};
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(lines.Last-lines.First);++i){
            void* line=Clone_Component_YP(prototype,0,nullptr,nullptr);
            // Signatures from 0x1403c864e/865f: text rcx,rdx,r8b=1,r9d=0; position rcx,rdx.
            Virtual_ZA<41,void>(line,lines.First+i,std::uint8_t{1},std::uint32_t{0});Virtual_ZA<70,void>(line,position);
            Attach_To_Named_Bone_CL(line,Control_ZA(0x355));Add_Vector_Pointer_BV(&p->Text_Controls,&line);position[1]-=size[1];
        }
        Tidy_Wide_Vector_ZA(lines);game_stl::Tidy(&description);
    }
    auto* mode=*engine::modes::Manager_Field<Story_Mode_ZA*,0x38>();
    Post_Generic_Story_Trigger_UR(mode->Story,reimpl::at<const char>(0x1408682b8));Refresh_Production_Choices_TS(self);
}
REIMPL_REPLACE(0x1403c82f0,leaf::Open_Sabotage_Menu_ZA);

bool Initialize_Script_State_ZA(void* self){
    auto* p=static_cast<Script_Init_ZA*>(self);
    const auto registration=engine::lua::Capture_Script_Registration(self);
    engine::lua::Script_Initialization_Hold hold(self);
    p->State=lua_open();if(!p->State)throw std::bad_alloc();
    struct Request {void* Script;bool Initialized;} request{self,false};
    try {
        const int status=leaf::luaD_rawrunprotected(p->State,+[](lua50::lua_State*,void* raw){
            auto& request=*static_cast<Request*>(raw);auto* p=static_cast<Script_Init_ZA*>(request.Script);void* self=request.Script;
            lua_atpanic(p->State,engine::lua::Panic_Handler());
            luaopen_base(p->State);luaopen_string(p->State);luaopen_table(p->State);luaopen_security(p->State);
            if(!lua_checkstack(p->State,16)){Script_Error_VR(self,"Initial Stack Allocation Failure!");return;}
            engine::lua::Publish_Alert(p->State);engine::lua::Install_Script_File_Hooks(p->State,self);
            auto* state=p->State;lua_pushstring(state,"Script");Push_Script_Value_WF(state,self);lua_settable(state,-10001);
            auto* path=static_cast<Script_Path_ZA*>(engine::lua::New_String_Copy(&engine::lua::Search_Path()));
            if(path)Virtual_ZA<0,void>(path);
            engine::lua::With_Reference(path,[&]{
                engine::lua::Publish_Search_Path(p->State,path);
                struct Pair{std::int32_t Id;std::uint8_t Pad4[4];void* Script;};Pair pair;pair.Id=p->Id;pair.Script=self;void* output[2];
                Insert_Integer_Pointer_QJ(engine::lua::Instance_Registry_Field<void>(),output,&pair);static_cast<Script_Map_Node_ZA*>(output[0])->Value=self;
                if(engine::lua::Script_Debug_Enabled())Enable_Lua_Debug_Hooks_CU(self,1);
            });
            request.Initialized=true;
        },&request);
        if(status)engine::lua::Throw_Script_Initialization_Error(p->State,status);
        if(!request.Initialized)Shutdown_Script_YQ(self);
        return request.Initialized;
    }catch(...){engine::lua::Rollback_Script_State(self,registration);throw;}
}
REIMPL_REPLACE(0x1402457f0,leaf::Initialize_Script_State_ZA);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
namespace {
struct Saved_UI_Item_ZA{
    std::uint8_t Enabled,Flag1,Flag2,Pad3;std::uint32_t Value;void* Control;game_stl::String Name;
    std::uint32_t Kind;std::int32_t Index;std::uint8_t Record[0x40];
};
static_assert(sizeof(Saved_UI_Item_ZA)==0x78);
static_assert(offsetof(Saved_UI_Item_ZA,Enabled)==0);
static_assert(offsetof(Saved_UI_Item_ZA,Flag1)==1);
static_assert(offsetof(Saved_UI_Item_ZA,Flag2)==2);
static_assert(offsetof(Saved_UI_Item_ZA,Value)==4);
static_assert(offsetof(Saved_UI_Item_ZA,Control)==8);
static_assert(offsetof(Saved_UI_Item_ZA,Name)==0x10);
static_assert(offsetof(Saved_UI_Item_ZA,Kind)==0x30);
static_assert(offsetof(Saved_UI_Item_ZA,Index)==0x34);
static_assert(offsetof(Saved_UI_Item_ZA,Record)==0x38);
struct Saved_Label_ZA{
    std::uint64_t Key;std::uint32_t Value;std::uint8_t PadC[4];game_stl::String Name;game_stl::WString Text;
    std::uint32_t Width,Height,Flags;std::uint8_t A,B;std::uint8_t Pad5E[2];float Color[4];
};
static_assert(sizeof(Saved_Label_ZA)==0x70);
static_assert(offsetof(Saved_Label_ZA,Key)==0);
static_assert(offsetof(Saved_Label_ZA,Value)==8);
static_assert(offsetof(Saved_Label_ZA,Name)==0x10);
static_assert(offsetof(Saved_Label_ZA,Text)==0x30);
static_assert(offsetof(Saved_Label_ZA,Width)==0x50);
static_assert(offsetof(Saved_Label_ZA,Height)==0x54);
static_assert(offsetof(Saved_Label_ZA,Flags)==0x58);
static_assert(offsetof(Saved_Label_ZA,A)==0x5c);
static_assert(offsetof(Saved_Label_ZA,B)==0x5d);
static_assert(offsetof(Saved_Label_ZA,Color)==0x60);
struct Saved_Control_ZA{void* Control;std::uint64_t Identity;std::uint32_t Values[4];std::uint8_t Flag;std::uint8_t Pad21[7];};
static_assert(sizeof(Saved_Control_ZA)==0x28);
static_assert(offsetof(Saved_Control_ZA,Control)==0);
static_assert(offsetof(Saved_Control_ZA,Identity)==8);
static_assert(offsetof(Saved_Control_ZA,Values)==0x10);
static_assert(offsetof(Saved_Control_ZA,Flag)==0x20);
struct Saved_UI_ZA{
    std::uint8_t Pad0[0x48];std::uint8_t Active,Flag49;std::uint8_t Pad4A[6];game_stl::String Name;
    std::uint8_t Flag70;std::uint8_t Pad71[7];Saved_UI_Item_ZA Items[10];
    Story_Vector_ZA Labels,Controls;std::uint32_t Value558;std::uint8_t Pad55C[0x1ae4];std::uint8_t Flag2040,Flag2041;
    std::uint8_t Pad2042[0x10e];std::uint64_t Identity;std::uint8_t Pad2158[0x54];std::uint8_t Flag21AC;
    std::uint8_t Pad21AD[0x17];std::uint32_t Value21C4;std::uint8_t Pad21C8[0x86a];std::uint8_t Flag2A32,Flag2A33;
    std::uint8_t Pad2A34[0xb1];std::uint8_t Flag2AE5;std::uint8_t Pad2AE6[0xa];std::uint8_t Flag2AF0;
};
static_assert(offsetof(Saved_UI_ZA,Active)==0x48);
static_assert(offsetof(Saved_UI_ZA,Flag49)==0x49);
static_assert(offsetof(Saved_UI_ZA,Name)==0x50);
static_assert(offsetof(Saved_UI_ZA,Flag70)==0x70);
static_assert(offsetof(Saved_UI_ZA,Items)==0x78);
static_assert(offsetof(Saved_UI_ZA,Labels)==0x528);
static_assert(offsetof(Saved_UI_ZA,Controls)==0x540);
static_assert(offsetof(Saved_UI_ZA,Value558)==0x558);
static_assert(offsetof(Saved_UI_ZA,Flag2040)==0x2040);
static_assert(offsetof(Saved_UI_ZA,Flag2041)==0x2041);
static_assert(offsetof(Saved_UI_ZA,Identity)==0x2150);
static_assert(offsetof(Saved_UI_ZA,Flag21AC)==0x21ac);
static_assert(offsetof(Saved_UI_ZA,Value21C4)==0x21c4);
static_assert(offsetof(Saved_UI_ZA,Flag2A32)==0x2a32);
static_assert(offsetof(Saved_UI_ZA,Flag2A33)==0x2a33);
static_assert(offsetof(Saved_UI_ZA,Flag2AE5)==0x2ae5);
static_assert(offsetof(Saved_UI_ZA,Flag2AF0)==0x2af0);
void Clear_String_ZA(game_stl::String& s){s.Size=0;const_cast<char*>(s.c_str())[0]=0;}
void Queue_Identity_ZA(std::uint64_t& value){if(value)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&value),value,0,0);}
std::int32_t Vector_Capacity_ZA(const Story_Vector_ZA& v){return static_cast<std::int32_t>(v.Capacity<<1)>>1;}
std::int32_t Growth_ZA(std::int32_t capacity){return capacity+(capacity/10<10?10:capacity/10);}
}
namespace leaf {
std::uint32_t Load_Interface_State_ZA(void* self,ChunkReaderClass* r){
    auto* p=static_cast<Saved_UI_ZA*>(self);std::int32_t reserve=0x80;std::uint8_t ok=1;
    p->Identity=0;p->Active=1;Clear_String_ZA(p->Name);
    for(auto& item:p->Items){item.Enabled=0;item.Control=nullptr;Clear_String_ZA(item.Name);item.Kind=0;item.Index=-1;}
    p->Labels.Count=0;p->Controls.Count=0;std::int32_t item_index=0;
    while(r->Open_Chunk()){
        switch(r->Cur_Chunk_Id()){
        case 0:
            while(r->Open_Micro_Chunk()){
                void* field=nullptr;std::int32_t bytes=1;
                switch(r->Cur_Micro_Chunk_Id()){
                case 1:field=&p->Flag49;break;
                case 9:r->Read_String(reinterpret_cast<std::string*>(&p->Name),nullptr);break;
                case 10:field=&p->Flag70;break;
                case 11:field=&p->Value21C4;bytes=4;break;
                case 0x21:field=&p->Flag2A32;break;
                case 0x22:field=&p->Flag2A33;break;
                case 0x23:ok&=static_cast<std::uint8_t>(r->Read(&p->Identity,8,nullptr));Queue_Identity_ZA(p->Identity);break;
                case 0x24:field=&p->Flag21AC;break;
                case 0x27:field=&p->Flag2040;break;
                case 0x28:field=&p->Flag2041;break;
                case 0x29:field=&p->Value558;bytes=4;break;
                case 0x2c:field=&p->Flag2AE5;break;
                case 0x2d:field=&p->Flag2AF0;break;
                default:break;
                }
                if(field)r->Read(field,bytes,nullptr);r->Close_Micro_Chunk();
            }break;
        case 2:{
            auto& item=p->Items[item_index];
            while(r->Open_Micro_Chunk()){
                switch(r->Cur_Micro_Chunk_Id()){
                case 3:r->Read(&item.Enabled,1,nullptr);break;
                case 4:r->Read(&item.Flag1,1,nullptr);break;
                case 5:r->Read(&item.Flag2,1,nullptr);break;
                case 6:r->Read(&item.Value,4,nullptr);break;
                case 7:{std::int32_t id;r->Read(&id,4,nullptr);item.Control=Control_ZA(id);break;}
                case 8:r->Read(item.Record,0x40,nullptr);break;
                case 0x19:r->Read_String(reinterpret_cast<std::string*>(&item.Name),nullptr);break;
                case 0x25:r->Read(&item.Kind,4,nullptr);break;
                case 0x26:r->Read(&item.Index,4,nullptr);break;
                default:break;
                }r->Close_Micro_Chunk();
            }++item_index;break;
        }
        case 0xc:{
            // The original leaves Key/Value/Width/Height/Flags/A/B unwritten unless present in the file.
            Saved_Label_ZA record;record.Name.Pointer=nullptr;record.Name.Size=0;record.Name.Capacity=15;
            record.Text.Pointer=nullptr;record.Text.Size=0;record.Text.Capacity=7;Float4_Set_One(record.Color);
            std::uint8_t colors[4]={255,255,255,255};
            while(r->Open_Micro_Chunk()){
                void* field=nullptr;std::int32_t bytes=4;auto id=r->Cur_Micro_Chunk_Id();
                switch(id){
                case 0xd:field=&record.Value;break;
                case 0xe:r->Read_String(reinterpret_cast<std::string*>(&record.Name),nullptr);break;
                case 0xf:r->Read_WString(reinterpret_cast<std::wstring*>(&record.Text),nullptr);break;
                case 0x10:field=&record.Width;break;case 0x11:field=&record.Height;break;case 0x12:field=&record.Flags;break;
                case 0x13:field=&record.A;bytes=1;break;case 0x14:field=&record.B;bytes=1;break;
                case 0x15:case 0x16:case 0x17:case 0x18:field=&colors[id-0x15];bytes=1;break;default:break;
                }if(field)r->Read(field,bytes,nullptr);r->Close_Micro_Chunk();
            }
            leaf_f::Float4_From_Byte_Args(record.Color,colors[0],colors[1],colors[2],colors[3]);
            auto capacity=Vector_Capacity_ZA(p->Labels);if(capacity<=p->Labels.Count)Resize_Dual_Names_UO(&p->Labels,Growth_ZA(capacity),0,1);
            auto* dest=static_cast<Saved_Label_ZA*>(p->Labels.Data)+p->Labels.Count++;
            dest->Key=record.Key;dest->Value=record.Value;
            if(&dest->Name!=&record.Name)Assign_String_TA(&dest->Name,record.Name.c_str(),record.Name.Size);
            if(&dest->Text!=&record.Text)Assign_Wide_Text_TC(&dest->Text,record.Text.c_str(),record.Text.Size);
            dest->Width=record.Width;dest->Height=record.Height;dest->Flags=record.Flags;dest->A=record.A;dest->B=record.B;std::memcpy(dest->Color,record.Color,16);
            game_stl::Tidy(&record.Text);
            if(record.Name.Capacity>=16)game_stl::Deallocate_Bytes(record.Name.Pointer,record.Name.Capacity+1);
            break;
        }
        case 0x1b:{
            if(Vector_Capacity_ZA(p->Controls)<reserve)Resize_Record40_PC(&p->Controls,reserve,0,1);
            Saved_Control_ZA record;record.Control=Clone_Component_YP(Control_ZA(0x20f),0,nullptr,nullptr);record.Identity=0;
            auto capacity=Vector_Capacity_ZA(p->Controls);if(capacity<=p->Controls.Count)Resize_Record40_PC(&p->Controls,Growth_ZA(capacity),0,1);
            auto* dest=static_cast<Saved_Control_ZA*>(p->Controls.Data)+p->Controls.Count;
            // Unwritten payload and padding are copied verbatim, as the two movups/movsd do.
            std::memcpy(dest,&record,sizeof(record));++p->Controls.Count;dest=static_cast<Saved_Control_ZA*>(p->Controls.Data)+p->Controls.Count-1;
            while(r->Open_Micro_Chunk()){
                auto id=r->Cur_Micro_Chunk_Id();if(id==0x1a){ok&=static_cast<std::uint8_t>(r->Read(&dest->Identity,8,nullptr));Queue_Identity_ZA(dest->Identity);}
                else if(id>=0x1c&&id<=0x1f)r->Read(&dest->Values[id-0x1c],4,nullptr);
                else if(id==0x20)r->Read(&dest->Flag,1,nullptr);r->Close_Micro_Chunk();
            }break;
        }
        case 0x2a:while(r->Open_Micro_Chunk()){if(r->Cur_Micro_Chunk_Id()==0x2b)r->Read(&reserve,4,nullptr);r->Close_Micro_Chunk();}break;
        default:break;
        }r->Close_Chunk();
    }return ok;
}
REIMPL_REPLACE(0x1402f9c60,leaf::Load_Interface_State_ZA);
}
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
namespace {
struct Control_Layout_ZA{std::uint8_t Pad0[0x14];float Width,Height;};
static_assert(offsetof(Control_Layout_ZA,Width)==0x14);
static_assert(offsetof(Control_Layout_ZA,Height)==0x18);
struct Control_Prototype_ZA{std::uint8_t Pad0[0x80];void* Owner;};
static_assert(offsetof(Control_Prototype_ZA,Owner)==0x80);
struct Control_Layer_ZA{std::uint8_t Pad0[0xbc];std::int32_t Layer;};
static_assert(offsetof(Control_Layer_ZA,Layer)==0xbc);
struct Popup_Context_ZA{std::uint8_t Pad0[0xa8];std::int32_t Id;};
static_assert(offsetof(Popup_Context_ZA,Id)==0xa8);
struct Popup_ZA{
    std::uint8_t Pad0[8];Story_Vector_ZA Controls;std::uint8_t Grid_Mode;std::uint8_t Pad21[3];float CellWidth,CellHeight;
    std::uint8_t Pad2C[4];void* Background;void* Frame;std::uint32_t Position[2];
    std::uint8_t Pad48[0xfb8];float Spacing[2];std::uint8_t Pad1008[0x1124];std::uint32_t CurrentPosition[2];
    std::uint8_t Pad2134[4];Popup_Context_ZA* Context;std::uint8_t Pad2140[0x5c8];game_stl::String Name;
};
static_assert(offsetof(Popup_ZA,Controls)==8);
static_assert(offsetof(Popup_ZA,Grid_Mode)==0x20);
static_assert(offsetof(Popup_ZA,CellWidth)==0x24);
static_assert(offsetof(Popup_ZA,CellHeight)==0x28);
static_assert(offsetof(Popup_ZA,Background)==0x30);
static_assert(offsetof(Popup_ZA,Frame)==0x38);
static_assert(offsetof(Popup_ZA,Position)==0x40);
static_assert(offsetof(Popup_ZA,Spacing)==0x1000);
static_assert(offsetof(Popup_ZA,CurrentPosition)==0x212c);
static_assert(offsetof(Popup_ZA,Context)==0x2138);
static_assert(offsetof(Popup_ZA,Name)==0x2708);
float Command_Width_ZA(void* self,void* image){return leaf::Count_Times_Scale_Fraction(self,image);}
void* Control_Image_ZA(void* control){return Virtual_ZA<78,void*>(control,std::uint8_t{1});}
void Append_Pointer_ZA(Story_Vector_ZA& v,void* value){
    auto capacity=Vector_Capacity_ZA(v);if(v.Count>=capacity)leaf::Resize_Pointer_Vector_BV(&v,static_cast<std::uint32_t>(Growth_ZA(capacity)),0,1);
    static_cast<void**>(v.Data)[v.Count]=value;++v.Count;
}
}
namespace leaf {
void Build_Popup_Frame_ZA(void* self){
    auto* p=static_cast<Popup_ZA*>(self);if(p->Controls.Count==0)return;float width=0,height=0;
    if(p->Grid_Mode){
        const float cell=p->Context->Id==0x1ff?52.0f:44.0f;std::uint8_t grid[36]{};
        for(std::int64_t i=static_cast<std::int64_t>(p->Controls.Count)-1;i>=0;--i)Allocate_Grid_Slot_SI(self,static_cast<void**>(p->Controls.Data)[i],grid);
        int columns=0,rows=0;for(int row=0;row<6;++row){int last=0;for(int column=0;column<6;++column)if(grid[row*6+column]==1)last=column+1;
            if(last>0){rows=row+1;if(last>columns)columns=last;}}
        width=static_cast<float>(columns)*cell;height=static_cast<float>(rows)*cell;p->CellWidth=cell;p->CellHeight=cell;
    }else{
        for(std::int32_t i=0;i<p->Controls.Count;++i){
            auto current=[&](){return static_cast<void**>(p->Controls.Data)[i];};
            float next=Command_Width_ZA(self,Control_Image_ZA(current()));
            // COMISS width,next; JA skips the repeated query (unordered takes the query).
            if(!(width>next))width=Command_Width_ZA(self,Control_Image_ZA(current()));
            height+=Scaled_Command_Image_Height(self,Control_Image_ZA(current()));if(i!=p->Controls.Count-1)height+=p->Spacing[1]*2.0f;
        }
    }
    width+=p->Spacing[0]*4.0f;height+=p->Spacing[1]*4.0f;std::int32_t layer=0;
    if(p->Controls.Count>0)layer=static_cast<Control_Layer_ZA*>(static_cast<void**>(p->Controls.Data)[0])->Layer;
    auto* prototype=static_cast<Control_Prototype_ZA*>(Control_ZA(0x1df));void* background=Create_Component_YP(prototype->Owner);
    // Signatures from 0x14030a48c/498: rcx,edx=0. 0x14030a4a2: rcx -> layout pointer.
    Virtual_ZA<1,void>(background,std::uint32_t{0});Virtual_ZA<15,void>(background,std::uint32_t{0});
    auto* layout=Virtual_ZA<77,Control_Layout_ZA*>(background);layout->Width=width;layout->Height=height;
    Append_Pointer_ZA(p->Controls,background);p->Background=background;if(layer==12)static_cast<Control_Layer_ZA*>(background)->Layer=11;
    void* frame=Create_Component_YP(prototype->Owner);Virtual_ZA<1,void>(frame,std::uint32_t{0});Virtual_ZA<15,void>(frame,std::uint32_t{0});Virtual_ZA<22,void>(frame,std::uint32_t{0});
    auto* list=::players::Primary_Field<leaf_c::PointerList>();
    if(static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3)!=0&&leaf_c::Current_Pointer(list))Find_Named_Element_Entry((&engine::factions::Primary()),&p->Name);
    auto resource=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(prototype), 0)));Virtual_ZA<20,void>(frame,resource,std::uint32_t{0});
    layout=Virtual_ZA<76,Control_Layout_ZA*>(frame);layout->Width=p->Spacing[0]*2.0f+width;layout->Height=p->Spacing[1]*2.0f+height;
    Append_Pointer_ZA(p->Controls,frame);if(layer==12)static_cast<Control_Layer_ZA*>(frame)->Layer=11;
    p->Frame=frame;p->Position[0]=p->CurrentPosition[0];p->Position[1]=p->CurrentPosition[1];
}
REIMPL_REPLACE(0x14030a210,leaf::Build_Popup_Frame_ZA);
}
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/render/box_batch.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include <cmath>
namespace {
struct Spatial_Node_ZA{void* Pad0;void* Object_Link;std::uint64_t Pad10;Spatial_Node_ZA* Next;};
static_assert(offsetof(Spatial_Node_ZA,Object_Link)==8);
static_assert(offsetof(Spatial_Node_ZA,Next)==0x18);
struct Spatial_Query_ZA{void* Pad0;Spatial_Node_ZA* First;};
static_assert(offsetof(Spatial_Query_ZA,First)==8);
struct Position_Search_ZA{std::uint8_t Pad0[0x20];void* Mode;std::uint8_t Pad28[0xb0];Spatial_Query_ZA* Query;};
static_assert(offsetof(Position_Search_ZA,Mode)==0x20);
static_assert(offsetof(Position_Search_ZA,Query)==0xd8);
struct Terrain_Mode_ZA{std::uint8_t Pad0[0x338];void* Terrain;};
static_assert(offsetof(Terrain_Mode_ZA,Terrain)==0x338);
struct Collision_Type_ZA{std::uint8_t Pad0[0x3b];std::uint8_t Flag3B;std::uint8_t Pad3C[2];std::uint8_t Flag3E;std::uint8_t Pad3F[0x169d];std::int32_t Kind;};
static_assert(offsetof(Collision_Type_ZA,Flag3B)==0x3b);
static_assert(offsetof(Collision_Type_ZA,Flag3E)==0x3e);
static_assert(offsetof(Collision_Type_ZA,Kind)==0x16dc);
struct Collision_Object_ZA{
    std::uint8_t Pad0[0x298];Collision_Type_ZA* Type;void* Model;std::uint8_t Pad2A8[0x92];std::uint8_t Flag33A;
    std::uint8_t Pad33B[0xb];std::uint8_t Flag346;std::uint8_t Pad347[0x21];std::uint8_t Flag368;std::uint8_t Pad369[0x37];std::uint8_t Flags;
};
static_assert(offsetof(Collision_Object_ZA,Type)==0x298);
static_assert(offsetof(Collision_Object_ZA,Model)==0x2a0);
static_assert(offsetof(Collision_Object_ZA,Flag33A)==0x33a);
static_assert(offsetof(Collision_Object_ZA,Flag346)==0x346);
static_assert(offsetof(Collision_Object_ZA,Flag368)==0x368);
static_assert(offsetof(Collision_Object_ZA,Flags)==0x3a0);
struct Box_ZA{float Center[3],Extent[3];};
static_assert(sizeof(Box_ZA)==0x18);
}
namespace leaf {
void Find_Free_Position_ZA(void* self,const float* position,float* output,void* type,float radius,float angle,void* excluded){
    using Profile=engine::simulation::Work_Profile;
    unsigned attempts=0;
    auto record=[&](unsigned outcome) {
        if (!Profile::Enabled()) return;
        Profile::Placement(attempts);
        Profile::Placement(outcome);
        for (int i=0;i<3;++i) Profile::Placement(std::bit_cast<unsigned>(output[i]));
    };
    output[0]=0;output[1]=0;output[2]=0;if(!type){record(0);return;}auto* p=static_cast<Position_Search_ZA*>(self);
    // Signature from call site 0x1402a96b5: incoming rdx/r8/r9 survive to the first mode query.
    bool space=Virtual_ZA<28,std::int32_t>(p->Mode,position,output,type)==2;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();std::int32_t mode_id=mode?Virtual_ZA<28,std::int32_t>(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* model=Get_Type_Model_YP(type,mode_id,nullptr);
    if(!model||(space&&static_cast<Collision_Type_ZA*>(type)->Kind==0x20)){std::memcpy(output,position,12);record(1);return;}
    Box_ZA bounds;
    // Signature from call site 0x1402a9768: rcx receiver,rdx points to the 24-byte bounds local.
    Virtual_ZA<11,void>(model,&bounds);
    float low[3],high[3];for(int i=0;i<3;++i){low[i]=bounds.Center[i]-bounds.Extent[i];high[i]=bounds.Extent[i]+bounds.Center[i];}
    if(space){low[2]-=1000.0f;high[2]+=1000.0f;}
    const float abs_y=static_cast<float>(foundation::Absolute(static_cast<double>(high[1]-low[1])));
    const float abs_x=static_cast<float>(foundation::Absolute(static_cast<double>(high[0]-low[0])));
    const float chosen=abs_y>abs_x?high[1]-low[1]:high[0]-low[0];
    const float step=static_cast<float>(foundation::Absolute(static_cast<double>(chosen)))*1.2f;
    if(!(radius>0.0f)){record(0);return;}const float end=angle+360.0f;
    struct Direction { float cosine, sine; };
    struct Candidate { float x,y,z; Box_ZA box; };
    Direction directions[17];
    unsigned cached = 0;
    unsigned width = 0;
    const unsigned controls = _mm_getcsr() & ~0x3fu;
    bool batch = space && std::isfinite(angle) && std::isfinite(end) &&
                 (controls & _MM_MASK_MASK) == _MM_MASK_MASK;
    const bool fused = batch && foundation::Fused_Trigonometry_Enabled();
    engine::graphics::Box_Batch queries;
    engine::graphics::Placement_Region region;
    static const auto mode_rays=[] {
        if (!engine::development::Background()) return 0;
        const auto setting=engine::development::Environment("EAW_FORK_PLACEMENT_RAYS");
        return setting=="1" ? 1 : setting=="verify" ? 2 : 0;
    }();
    engine::graphics::Placement_Rays rays;
    bool try_rays=mode_rays && batch && std::isfinite(step) && step>0;
    // Sample sparsely so the clocks do not dominate small placement tests.
    // A prime stride avoids locking onto the 17-angle or 136-query period.
    unsigned sample_index=0;
    const bool profile=Profile::Enabled();
    static const bool local = !engine::development::Background() ||
        engine::development::Environment("EAW_FORK_PLACEMENT_REGION") != "0";
    for(float distance=0.0f;distance<radius;distance+=step){
        if(!(end<angle)){
            float z_offset=distance*0.0f;
            // Keep the original repeated angle additions, including the endpoint.
            // Reuse only directions already evaluated at this ordinal in this search.
            auto candidate = [&](float current, unsigned index, float dist) {
                Direction ray;
                if (batch && index < cached) ray = directions[index];
                else {
                    const float radians=current*((3.1415927410125732f*2.0f)/360.0f);std::uint32_t bits;std::memcpy(&bits,&radians,4);
                    ray.cosine=(bits&0x7f800000)>0x1d000000?foundation::Cosine(radians):1.0f;
                    ray.sine=(bits&0x7f800000)>0x1d000000?foundation::Sine(radians):radians;
                    if (batch && index == cached && cached < 17) directions[cached++] = ray;
                }
                const float x=(ray.cosine-ray.sine*0.0f)*dist+position[0];
                const float y=(ray.cosine*0.0f+ray.sine)*dist+position[1];const float z=z_offset+position[2];
                Box_ZA box;
                box.Center[0]=((x+low[0])+(x+high[0]))*0.5f;box.Center[1]=((y+low[1])+(y+high[1]))*0.5f;box.Center[2]=((z+low[2])+(z+high[2]))*0.5f;
                box.Extent[0]=std::fabs((x+high[0])-(x+low[0]))*0.5f;box.Extent[1]=std::fabs((y+high[1])-(y+low[1]))*0.5f;box.Extent[2]=std::fabs((z+high[2])-(z+low[2]))*0.5f;
                return Candidate{x,y,z,box};
            };
            unsigned ordinal = 0;
            for(float current=angle;!(end<current);current+=22.5f,++ordinal){
                if (batch && ((_mm_getcsr() & ~0x3fu) != controls ||
                              foundation::Fused_Trigonometry_Enabled() != fused)) batch = false;
                ++attempts;
                Profile::Hit(Profile::PlaceAttempts);
                auto [x,y,z,box] = candidate(current, ordinal, distance);
                void* cell=nullptr;bool valid=space;bool checked=space;
                if(!space){const auto ix=_mm_cvttss_si32(_mm_set_ss((x+engine::modes::Terrain_Grid().Offset_X) / engine::modes::Terrain_Grid().Cell_Width));
                    const auto iy=_mm_cvttss_si32(_mm_set_ss((y+engine::modes::Terrain_Grid().Offset_Y) / engine::modes::Terrain_Grid().Cell_Height));
                    const auto columns=engine::modes::Terrain_Grid().Width;
                    if(ix>=0&&ix<columns&&iy>=0&&iy<engine::modes::Terrain_Grid().Height){
                        const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(iy)*static_cast<std::uint32_t>(columns)+static_cast<std::uint32_t>(ix));
                        cell=engine::modes::Terrain_Grid().Cells+index;
                        if(cell){checked=true;std::uint32_t result=0;valid=Match_Faction_Mask_UB(cell,&result,nullptr);}
                    }
                }
                bool ray_hit=false, dense=false;
                const bool sample=profile && ++sample_index==127;
                if (sample) sample_index=0;
                auto start=sample ? Profile::Clock::now() : Profile::Clock::time_point{};
                if (valid && batch && try_rays && width==cached && (width==16 || width==17)) {
                    auto& owner=*reinterpret_cast<engine::graphics::Cull_Query_Owner*>(p->Query);
                    if (!ordinal && !rays.Pending()) {
                        // Repeated float additions can put the last angle past
                        // the endpoint. Use only the completed ring's directions.
                        // The actual query is recomputed and byte-checked on use.
                        float boxes[8][17][6];
                        float ahead=distance;
                        bool complete=true;
                        for (auto& ring:boxes) {
                            if (!(ahead<radius)) { complete=false; break; }
                            for (unsigned i=0;i<width;++i) {
                                const auto future=candidate(angle,i,ahead);
                                std::memcpy(ring[i],&future.box,sizeof future.box);
                            }
                            ahead+=step;
                        }
                        if (complete) {
                            const auto* root=local ? region.Select_Rays(owner,boxes,position,step,width) : owner.Root;
                            try_rays=rays.Prepare(owner,boxes,root,width);
                            if (!try_rays) Profile::Hit(Profile::PlaceInvalid);
                        } else {
                            try_rays=false;
                            Profile::Hit(Profile::PlaceTail);
                        }
                    }
                    if (try_rays) {
                        ray_hit=rays.Publish(owner,&box);
                        if (ray_hit) {
                            if (width==16) Profile::Hit(Profile::PlaceShort);
                        } else if (rays.Overflowed()) {
                            // Only this query is too dense. Do not prime a
                            // four-angle batch across subsequent ray lanes.
                            dense=true;
                            Profile::Hit(Profile::PlaceDense);
                        } else {
                            try_rays=false;
                            Profile::Hit(Profile::PlaceInvalid);
                        }
                    }
                    if (ray_hit && mode_rays==2) {
                        if (!rays.Verify(owner,&box)) {
                            std::fprintf(stderr,"Fork placement mismatch attempt=%u ordinal=%u\n",attempts,ordinal);
                            std::fflush(stderr);
                            std::abort();
                        }
                        Profile::Hit(Profile::PlaceVerified);
                    }
                }
                Profile::Hit(ray_hit ? Profile::PlaceRays : Profile::PlaceFallback);
                if(valid){
                    // Keep the origin and first ring cheap. Later rings reuse four
                    // adjacent angles from that ring. Only the broad phase looks
                    // ahead. Every attempted candidate still publishes its own list
                    // and runs the model callbacks in the original order.
                    bool published = ray_hit;
                    if (!published && !dense && batch && distance > step) {
                        auto& owner = *reinterpret_cast<engine::graphics::Cull_Query_Owner*>(p->Query);
                        published = queries.Publish(owner, &box);
                        if (!published && ordinal < 14 && ordinal + 3 < cached) {
                            float boxes[4][6];
                            std::memcpy(boxes[0], &box, sizeof box);
                            float ahead = current;
                            for (unsigned lane = 1; lane < 4; ++lane) {
                                ahead += 22.5f;
                                const auto other = candidate(ahead, ordinal + lane, distance);
                                std::memcpy(boxes[lane], &other.box, sizeof other.box);
                            }
                            const auto* root = local ? region.Select(owner, boxes, position, step) : owner.Root;
                            if (queries.Prepare(owner, boxes, root)) published = queries.Publish(owner, &box);
                            else batch = false; // dense result, bounded scratch exhausted
                        }
                    }
                    if (!published) Query_Spatial_Bounds_VW(p->Query,&box);
                    if (sample) Profile::Add(Profile::PlaceQuerySample,Profile::Clock::now()-start);
                    bool collision=false;
                    for(auto* node=p->Query->First;node;node=node->Next){
                        auto* object=node->Object_Link?reinterpret_cast<Collision_Object_ZA*>(static_cast<std::uint8_t*>(node->Object_Link)-0x28):nullptr;
                        if(!object||(object->Flags&2)||object->Type->Flag3B||object->Type->Flag3E||object==excluded||object->Flag368!=255||object->Flag346!=255||object->Flag33A!=255||object->Type->Kind==0x20||!object->Model)continue;
                        Profile::Hit(Profile::PlaceBounds);
                        if (sample) start=Profile::Clock::now();
                        Box_ZA other;ModelClass_World_Bounds_OV(object->Model,&other);
                        if (sample) {
                            Profile::Add(Profile::PlaceBoundsSample,Profile::Clock::now()-start);
                            start=Profile::Clock::now();
                        }
                        // Original compares z center to itself. COMISS/JA treats unordered x/y as overlapping.
                        collision=!(std::fabs(other.Center[0]-box.Center[0])>other.Extent[0]+box.Extent[0])&&!(std::fabs(other.Center[1]-box.Center[1])>other.Extent[1]+box.Extent[1])&&!(std::fabs(box.Center[2]-box.Center[2])>other.Extent[2]+box.Extent[2]);
                        if (sample) Profile::Add(Profile::PlaceTestSample,Profile::Clock::now()-start);
                        if (collision) break;
                    }
                    if(!collision){output[2]=z;output[0]=x;output[1]=y;
                        if(Virtual_ZA<28,std::int32_t>(p->Mode)==1&&p->Mode){auto* terrain=static_cast<Terrain_Mode_ZA*>(p->Mode);if(terrain->Terrain)output[2]=Terrain_Bilinear_Height_CE(terrain->Terrain,output[0],output[1]);}record(2);return;
                    }
                }
                if(checked&&distance==0.0f)break;
            }
            width=ordinal;
        }
    }
    record(0);
}
REIMPL_REPLACE(0x1402a9670,leaf::Find_Free_Position_ZA);
}
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
namespace {
// Neutralize-dialog records: 0x68 stride, first qword is the hero/type key.
struct Hero_Key_ZA{std::uint8_t Pad0[0x13];std::uint8_t Primary,Secondary;};
static_assert(offsetof(Hero_Key_ZA,Primary)==0x13);
static_assert(offsetof(Hero_Key_ZA,Secondary)==0x14);
struct Hero_Record_ZA{Hero_Key_ZA* Key;std::uint8_t Payload[0x60];};
static_assert(offsetof(Hero_Record_ZA,Key)==0);
static_assert(sizeof(Hero_Record_ZA)==0x68);
struct Neutralize_UI_ZA{std::uint8_t Pad0[0x2910];game_stl::Vector<Hero_Record_ZA> Heroes;std::int32_t Kind;std::uint8_t Pad292C[4];void* Target;Story_Vector_ZA Lines;};
static_assert(offsetof(Neutralize_UI_ZA,Heroes)==0x2910);
static_assert(offsetof(Neutralize_UI_ZA,Kind)==0x2928);
static_assert(offsetof(Neutralize_UI_ZA,Target)==0x2930);
static_assert(offsetof(Neutralize_UI_ZA,Lines)==0x2938);
void Append_Hero_ZA(game_stl::Vector<Hero_Record_ZA>& v,const Hero_Record_ZA* item){
    if(v.Last==v.End)leaf::Insert_Key_List_Record_UL(&v,v.Last,item);
    else{leaf::Construct_Key_List_Copy_TZ(v.Last,item);++v.Last;}
}
}
namespace leaf {
void Open_Neutralize_Menu_ZA(void* self,void* records,std::int32_t kind,void* target){
    if(UI_Blocked_ZA(static_cast<Sabotage_UI_ZA*>(self)))return;
    void* panel=Control_ZA(0x242);if(!panel||!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(panel)))return;
    auto* input=static_cast<game_stl::Vector<Hero_Record_ZA>*>(records);auto* p=static_cast<Neutralize_UI_ZA*>(self);
    if(input->Last-input->First==0){Clear_Detail_UI_VU(self);return;}
    // Signature from call sites 0x1403c8e8b/99: rcx receiver, edx=0.
    Virtual_ZA<16,void>(panel,std::uint32_t{0});Virtual_ZA<15,void>(panel,std::uint32_t{0});
    const auto limit=static_cast<std::uint32_t>(Owned_Named_Category_Count(0x246));
    for(auto* record=p->Heroes.First;record!=p->Heroes.Last;++record)Destroy_List_Record_KL(record);
    p->Heroes.Last=p->Heroes.First;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(input->Last-input->First);++i)if(input->First[i].Key->Primary)Append_Hero_ZA(p->Heroes,input->First+i);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(input->Last-input->First);++i){auto* item=input->First+i;if(!item->Key->Secondary)continue;
        bool duplicate=false;for(std::uint32_t j=0;j<static_cast<std::uint64_t>(p->Heroes.Last-p->Heroes.First);++j)if(p->Heroes.First[j].Key==item->Key){duplicate=true;break;}
        if(duplicate)continue;Append_Hero_ZA(p->Heroes,item);if(static_cast<std::uint64_t>(p->Heroes.Last-p->Heroes.First)>=limit)break;
    }
    p->Kind=kind;p->Target=target;
    if(void* title=Control_ZA(0x243))Set_Localized_Control_ZA(title,"TEXT_NEUTRALIZE_HERO_DIALOG_TITLE");
    if(void* cancel=Control_ZA(0x244))Set_Localized_Control_ZA(cancel,"TEXT_BUTTON_CANCEL");
    if(void* prototype=Control_ZA(0x245)){
        game_stl::WString description;description.Pointer=nullptr;description.Size=0;description.Capacity=7;game_stl::Vector<game_stl::WString> lines{};
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_NEUTRALIZE_HERO_DIALOG_DESCRIPTION",&description);
        float* size=Control_Size_ZA(prototype);Wrap_Wide_Text_TQ(self,&description,&lines,static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(size[0]))));float position[3]={0,0,0};
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(lines.Last-lines.First);++i){void* line=Clone_Component_YP(prototype,0,nullptr,nullptr);
            // Signature from call sites 0x1403c9256/68: rcx,rdx text/position; r8b=1,r9d=0 for text.
            Virtual_ZA<41,void>(line,lines.First+i,std::uint8_t{1},std::uint32_t{0});Virtual_ZA<70,void>(line,position);
            Attach_To_Named_Bone_CL(line,Control_ZA(0x242));Append_Pointer_ZA(p->Lines,line);position[1]-=size[1];
        }Tidy_Wide_Vector_ZA(lines);game_stl::Tidy(&description);
    }Update_Trade_UI_WW(self);
}
REIMPL_REPLACE(0x1403c8d90,leaf::Open_Neutralize_Menu_ZA);
}
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct Sell_Type_ZA{std::uint8_t Pad0[0x13];std::uint8_t Unsellable;std::uint8_t Pad14[0x12c];game_stl::WString Name;std::uint8_t Pad160[0x27e8];std::int32_t Mode;};
static_assert(offsetof(Sell_Type_ZA,Unsellable)==0x13);
static_assert(offsetof(Sell_Type_ZA,Name)==0x140);
static_assert(offsetof(Sell_Type_ZA,Mode)==0x2948);
struct Sell_Object_ZA{
    std::uint8_t Pad0[0x298];Sell_Type_ZA* Type;std::uint8_t Pad2A0[0x97];std::uint8_t Transport;
};
static_assert(offsetof(Sell_Object_ZA,Type)==0x298);
static_assert(offsetof(Sell_Object_ZA,Transport)==0x337);
struct Sell_UI_ZA{std::uint8_t Pad0[0x1000];float ScaleX;std::uint8_t Pad1004[0x10cc];void* Button;std::uint8_t Pad20D8[0x44];std::int32_t Mode;std::uint8_t Pad2120[0x80];void* Selected;};
static_assert(offsetof(Sell_UI_ZA,ScaleX)==0x1000);
static_assert(offsetof(Sell_UI_ZA,Button)==0x20d0);
static_assert(offsetof(Sell_UI_ZA,Mode)==0x211c);
static_assert(offsetof(Sell_UI_ZA,Selected)==0x21a0);
struct Sell_Control_ZA{std::uint8_t Pad0[0x98];void* Metadata;};
static_assert(offsetof(Sell_Control_ZA,Metadata)==0x98);
void Make_Color_ZA(float* out,std::int32_t r,std::int32_t g,std::int32_t b,std::int32_t a){engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(out,r,g,b,a);}
bool Blocks_Sell_ZA(const Sell_Type_ZA* type){return type->Mode==0?type->Unsellable!=0:type->Mode==2;}

}
namespace leaf {
void Update_Sell_Button_ZA(void* self,void* object){
    auto* p=static_cast<Sell_UI_ZA*>(self);auto* obj=static_cast<Sell_Object_ZA*>(object);if(p->Mode!=1)return;
    if(p->Button){void* old=p->Button;BaseComponent_Destroy_SF(old);game_stl::Game_Delete(old,200);p->Button=nullptr;p->Selected=nullptr;}
    if(obj->Transport!=255){auto* children=static_cast<Story_Vector_ZA*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
        if(children){auto** child=static_cast<Sell_Object_ZA**>(children->Data);const std::int64_t count=children->Count;for(std::int64_t i=0;i<count;++i,++child)if(Blocks_Sell_ZA((*child)->Type))return;}}
    foundation::OwnedTrivialVector<void*> children;
    Append_Contained_Objects_CF(object,children.Storage(),1);
    for(int i=0;i<children.Count();++i)
        if(Blocks_Sell_ZA(static_cast<Sell_Object_ZA*>(children[i])->Type))return;
    if(obj->Type){if(obj->Type->Mode==0){if(obj->Type->Unsellable||Has_Super_Category_NF(obj->Type)){return;}}else if(obj->Type->Mode==2){return;}}
    auto* type=static_cast<Sell_Type_ZA*>(GameObject_Get_Effective_Type_OV(object));if(type&&type->Mode==2){return;}
    auto* prototype=static_cast<Control_Prototype_ZA*>(Control_ZA(0x73));if(!prototype)return;
    p->Button=Create_Component_YP(prototype->Owner);if(!p->Button)return;
    Set_Pointer_Slot_RX(p->Button,object,0);
    // Signature from call site 0x1402e9166: rcx receiver,edx=0.
    Virtual_ZA<15,void>(p->Button,std::uint32_t{0});static_cast<Sell_Control_ZA*>(p->Button)->Metadata=reinterpret_cast<Sell_Control_ZA*>(prototype)->Metadata;
    float position[2];auto* source=static_cast<float*>(leaf::Select_Subfield_300_Or_308_Entry(prototype));std::memcpy(position,source,8);Set_Component_Position_OQ(p->Button,position,nullptr,1);
    // Initial display and subsequent campaign updates share the same
    // production check, price, localization and button layout.
    Update_Sell_Button_WE(self);
}
REIMPL_REPLACE(0x1402e8fb0,leaf::Update_Sell_Button_ZA);
}
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
namespace {
struct Message_ZA{game_stl::WString Text;void* Sound;float Color[4];};
static_assert(offsetof(Message_ZA,Text)==0);
static_assert(offsetof(Message_ZA,Sound)==0x20);
static_assert(offsetof(Message_ZA,Color)==0x28);
struct Message_Queue_ZA{std::uint64_t Pad0;Message_ZA** Slots;std::uint64_t MapSize,Offset,Count;};
static_assert(sizeof(Message_Queue_ZA)==0x28);
static_assert(offsetof(Message_Queue_ZA,Slots)==8);
static_assert(offsetof(Message_Queue_ZA,MapSize)==0x10);
static_assert(offsetof(Message_Queue_ZA,Offset)==0x18);
static_assert(offsetof(Message_Queue_ZA,Count)==0x20);
struct Tooltip_UI_ZA{
    std::uint8_t Pad0[0xfc0];void* Projection;std::uint8_t PadFC8[0x38];float Spacing[2],Scale[2];
    std::uint8_t Pad1010[0x110c];std::int32_t Mode;std::uint8_t Pad2120[0x580];std::int32_t Pending;std::uint8_t Enabled;
    std::uint8_t Pad26A5[0xd];std::uint8_t Showing;std::uint8_t Pad26B3[0x1d5];void(*Callback)(Message_ZA*,float*,std::int32_t);
    std::uint8_t Pad2890[0x78];void* Blocking;std::uint8_t Pad2910[0x60];Message_Queue_ZA Queues[4];float Duration;
    std::uint8_t Pad2A14[4];Story_Vector_ZA Controls;std::uint8_t Pad2A30[4];std::uint8_t Busy;
};
static_assert(offsetof(Tooltip_UI_ZA,Projection)==0xfc0);
static_assert(offsetof(Tooltip_UI_ZA,Spacing)==0x1000);
static_assert(offsetof(Tooltip_UI_ZA,Scale)==0x1008);
static_assert(offsetof(Tooltip_UI_ZA,Mode)==0x211c);
static_assert(offsetof(Tooltip_UI_ZA,Pending)==0x26a0);
static_assert(offsetof(Tooltip_UI_ZA,Enabled)==0x26a4);
static_assert(offsetof(Tooltip_UI_ZA,Showing)==0x26b2);
static_assert(offsetof(Tooltip_UI_ZA,Callback)==0x2888);
static_assert(offsetof(Tooltip_UI_ZA,Blocking)==0x2908);
static_assert(offsetof(Tooltip_UI_ZA,Queues)==0x2970);
static_assert(offsetof(Tooltip_UI_ZA,Duration)==0x2a10);
static_assert(offsetof(Tooltip_UI_ZA,Controls)==0x2a18);
static_assert(offsetof(Tooltip_UI_ZA,Busy)==0x2a34);
struct Font_Size_ZA{std::uint8_t Pad0[0xc];std::int32_t Height;};
static_assert(offsetof(Font_Size_ZA,Height)==0xc);
Message_ZA* Front_Message_ZA(Tooltip_UI_ZA* p){auto& q=p->Queues[p->Mode];return q.Slots[(q.MapSize-1)&q.Offset];}
float* Control_Margin_ZA(void* control){return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(control));}
void Position_Control_ZA(void* control,const float* xy){leaf::Set_Component_Position_OQ(control,xy,nullptr,1);}
float Unsigned_Float_ZA(std::uint64_t value){if(value>>63){float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));return half+half;}return static_cast<float>(static_cast<std::int64_t>(value));}
}
namespace leaf {
void Show_Queued_Tooltip_ZA(void* self){
    auto* p=static_cast<Tooltip_UI_ZA*>(self);if(!p->Mode)return;if(p->Mode==1){if(!p->Enabled)return;}else if(p->Pending>0)return;
    if(*engine::video::Field<std::uintptr_t,0x140b30690>()||p->Busy||p->Blocking)return;
    void* prototype=Control_ZA(p->Mode==1?0x26e:0x26f);if(!prototype||!p->Queues[p->Mode].Count)return;
    p->Showing=1;Restart_Slot_Animation_RU(p->Mode==1?0:0xe1,0,0,0);
    if(void* sound=Front_Message_ZA(p)->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    // Signature from call site 0x1402e43df: rcx message,rdx color,r8d current mode; r9 is the call target.
    if(p->Callback){auto* msg=Front_Message_ZA(p);p->Callback(msg,msg->Color,p->Mode);}
    float* size=Control_Size_ZA(prototype);game_stl::Vector<game_stl::WString> lines{};
    Wrap_Wide_Text_TQ(self,&Front_Message_ZA(p)->Text,&lines,static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(size[0]))));
    if(lines.First==lines.Last||!lines.First->Size){Tidy_Wide_Vector_ZA(lines);return;}
    p->Duration=Unsigned_Float_ZA(Front_Message_ZA(p)->Text.Size)**engine::config::Game_Constants_Field<float,0x11e3c>();
    void* frame_prototype=Control_ZA(0x270);void* body=Clone_Component_YP(frame_prototype,0,nullptr,nullptr);
    // Signatures from call sites 0x1402e4513..475b: rcx receiver only for font/layout queries;
    // rcx,rdx for position, resource and color setters; edx=0 for slot 4.
    auto* font=Virtual_ZA<48,Font_Size_ZA*>(prototype);const float width=Control_Size_ZA(frame_prototype)[0];
    float height=Unsigned_Float_ZA(lines.size())*size[1]+Control_Margin_ZA(body)[1];
    auto* layout=Virtual_ZA<77,Control_Layout_ZA*>(body);layout->Width=width;layout->Height=height;
    float center[3];Virtual_ZA<10,void>(prototype,center);center[0]+=width/2.0f;center[1]+=height/2.0f;center[2]=0;
    float screen[2]={0,0};auto project=[&](){Project_World_Point_BW(p->Projection,center,&screen[0],&screen[1],nullptr);screen[0]*=p->Scale[0];screen[1]*=p->Scale[1];};
    project();Position_Control_ZA(body,screen);Virtual_ZA<4,void>(body,std::uint32_t{0});
    void* frame=Clone_Component_YP(frame_prototype,0,nullptr,nullptr);Position_Control_ZA(frame,screen);
    auto resource=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(frame_prototype), 0)));Virtual_ZA<22,void>(frame,resource);Virtual_ZA<4,void>(frame,std::uint32_t{0});
    layout=Virtual_ZA<77,Control_Layout_ZA*>(frame);layout->Height=p->Spacing[1]*2.0f+height;layout->Width=p->Spacing[0]*2.0f+width;
    void* shade=Clone_Component_YP(frame_prototype,0,nullptr,nullptr);Position_Control_ZA(shade,screen);Virtual_ZA<22,void>(shade,std::uint32_t{0});
    resource=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(frame_prototype), 1)));Virtual_ZA<26,void>(shade,resource);
    float color[4];Make_Color_ZA(color,128,128,128,128);Virtual_ZA<2,void>(shade,color);Virtual_ZA<4,void>(shade,std::uint32_t{0});
    layout=Virtual_ZA<81,Control_Layout_ZA*>(shade);layout->Height=p->Spacing[1]*16.0f+height;layout->Width=p->Spacing[0]*16.0f+width;
    Append_Pointer_ZA(p->Controls,shade);Append_Pointer_ZA(p->Controls,frame);Append_Pointer_ZA(p->Controls,body);
    float* margin=Control_Margin_ZA(frame_prototype);float y=(static_cast<float>(font->Height)*p->Spacing[1])/2.0f+margin[1];
    float position[3];position[0]=Control_Margin_ZA(frame_prototype)[0];position[1]=y;position[2]=0;
    float maximum=width-Control_Margin_ZA(frame_prototype)[0]*2.0f;
    for(std::int32_t i=static_cast<std::int32_t>(lines.size())-1;i>=0;--i){void* line=Clone_Component_YP(prototype,0,nullptr,nullptr);
        // Signatures from call sites 0x1402e4927..49ce: rcx receiver,rdx text/position;
        // r8b=1,r9d=0 for text; edx=0 slot4,dl=1 slots52/78.
        Virtual_ZA<41,void>(line,lines.First+i,std::uint8_t{1},std::uint32_t{0});Virtual_ZA<70,void>(line,position);Virtual_ZA<4,void>(line,std::uint32_t{0});
        Attach_To_Named_Bone_CL(line,Control_ZA(p->Mode==1?0:0xe1));Virtual_ZA<52,void>(line,std::uint8_t{1});Append_Pointer_ZA(p->Controls,line);
        float measured=Command_Width_ZA(self,Control_Image_ZA(line));maximum=measured>maximum?measured:maximum;position[1]+=size[1];
    }
    if(maximum>width-Control_Margin_ZA(frame_prototype)[0]*2.0f){const float expanded=Control_Margin_ZA(frame_prototype)[0]*2.0f+maximum;center[0]+=(expanded-width)/2.0f;
        project();Position_Control_ZA(body,screen);Position_Control_ZA(frame,screen);Position_Control_ZA(shade,screen);
        Virtual_ZA<81,Control_Layout_ZA*>(shade)->Width=p->Spacing[0]*16.0f+expanded;
        Virtual_ZA<77,Control_Layout_ZA*>(frame)->Width=p->Spacing[0]*2.0f+expanded;Virtual_ZA<77,Control_Layout_ZA*>(body)->Width=expanded;
    }
    auto mode=p->Mode;auto* message=Front_Message_ZA(p);Tidy_WString_Member_Entry(message);
    auto& q=p->Queues[mode];--q.Count;if(!q.Count)q.Offset=0;else ++q.Offset;
    Tidy_Wide_Vector_ZA(lines);
}
REIMPL_REPLACE(0x1402e4260,leaf::Show_Queued_Tooltip_ZA);
}
