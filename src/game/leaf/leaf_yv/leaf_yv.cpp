#include "game/ui/battle_load.hpp"
#include "game/leaf/leaf_hq/leaf_api_hq.hpp"
#include "game/leaf/leaf_on/leaf_api_on.hpp"
#include "game/render/game_scene.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/thread_command.hpp"
#include "game/lua/temporary_roots.hpp"
#include "game/lua/protected_calls.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_s/leaf_api_lua_s.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include <windows.h>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown; layouts follow the member accesses in the assigned bodies.
struct ScriptOwner_YV { std::uint8_t Pad[0x80]; void* Script; };
static_assert(offsetof(ScriptOwner_YV, Script)==0x80);
struct Curve_YV { std::uint64_t Begin, Cursor; std::uint8_t Pad10[0x1c]; std::uint8_t Samples[0x20]; };
static_assert(offsetof(Curve_YV, Begin)==0); static_assert(offsetof(Curve_YV, Cursor)==8); static_assert(offsetof(Curve_YV, Samples)==0x2c);
struct ParticleData_YV { std::uint8_t Pad[0x5e8]; Curve_YV Curve; std::uint8_t Gap[0x87f-0x638]; std::uint8_t Refresh; };
static_assert(offsetof(ParticleData_YV, Curve)==0x5e8); static_assert(offsetof(ParticleData_YV, Refresh)==0x87f);
struct ParticleOwner_YV { std::uint8_t Pad[0x118]; ParticleData_YV* Data; std::uint8_t Gap[0x268-0x120]; std::uint8_t Refresh; };
static_assert(offsetof(ParticleOwner_YV,Data)==0x118); static_assert(offsetof(ParticleOwner_YV,Refresh)==0x268);
struct TypeRadius_YV { std::uint8_t Pad[0x658]; float Scale; std::uint8_t Gap[0x1630-0x65c]; float Radius; };
static_assert(offsetof(TypeRadius_YV,Scale)==0x658); static_assert(offsetof(TypeRadius_YV,Radius)==0x1630);
struct Bounds_YV { float Center[3]; float Radius; std::uint8_t Tail[0x10]; };
static_assert(offsetof(Bounds_YV,Radius)==0xc); static_assert(sizeof(Bounds_YV)==0x20);
struct Pair_YV { std::int32_t Low, High; };
struct DeferredPairs_YV { std::uint8_t Pad[8]; std::uint8_t Conditions[0x18]; std::uint8_t Single; std::uint8_t Gap21[7]; std::int32_t High,Low; std::uint8_t Gap30[0x2c]; std::int32_t Depth; std::uint8_t Gap60[8]; Pair_YV* Pairs; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(DeferredPairs_YV,Conditions)==8); static_assert(offsetof(DeferredPairs_YV,Single)==0x20); static_assert(offsetof(DeferredPairs_YV,High)==0x28); static_assert(offsetof(DeferredPairs_YV,Low)==0x2c); static_assert(offsetof(DeferredPairs_YV,Depth)==0x5c); static_assert(offsetof(DeferredPairs_YV,Pairs)==0x68); static_assert(offsetof(DeferredPairs_YV,Count)==0x70); static_assert(offsetof(DeferredPairs_YV,Capacity)==0x74);
void Flush_Deferred_Pairs_YV(DeferredPairs_YV* s) {
    const std::int64_t count=s->Count;
    for(std::int64_t i=0;i<count;++i) {
        const auto pair=s->Pairs[i];
        if(s->Depth>0) leaf::Add_Unique_Pair_BZ(s,pair.High,pair.Low);
        else if(s->Single==1) { if(s->High==pair.High && s->Low==pair.Low) break; }
        else if(leaf::Evaluate_Victory_YR(s,&s->Conditions,pair.High,pair.Low)==1) break;
    }
    auto* memory=s->Pairs;
    if(memory) {
        if(s->Capacity&0x80000000u) {
            const auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,memory);
        } else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(memory,0);
        s->Capacity&=0x80000000u; s->Pairs=nullptr; s->Count=0;
    }
}
struct TimedValue_YV { void* Value; float Time; std::uint32_t Padding; };
static_assert(sizeof(TimedValue_YV)==0x10); static_assert(offsetof(TimedValue_YV,Value)==0); static_assert(offsetof(TimedValue_YV,Time)==8);
struct TimedValues_YV { std::uint8_t Pad[0x28]; game_stl::Vector<TimedValue_YV> Values; };
static_assert(offsetof(TimedValues_YV,Values)==0x28);
struct ValueNode_YV { ValueNode_YV* Next; ValueNode_YV* Prev; void* Value; };
static_assert(offsetof(ValueNode_YV,Next)==0); static_assert(offsetof(ValueNode_YV,Value)==0x10);
struct ValueList_YV { ValueNode_YV* Head; std::int32_t Count; std::uint32_t Pad; };
static_assert(offsetof(ValueList_YV,Head)==0); static_assert(offsetof(ValueList_YV,Count)==8); static_assert(sizeof(ValueList_YV)==0x10);
struct ListPair_YV { std::uint8_t Pad[0x28]; game_stl::Vector<ValueList_YV> First; game_stl::Vector<ValueList_YV> Second; };
static_assert(offsetof(ListPair_YV,First)==0x28); static_assert(offsetof(ListPair_YV,Second)==0x40);
struct SavedCommand_YV { std::uint8_t Pad[0x30]; std::uint8_t Identity[0x10]; std::uint8_t Flag40,Flag41; std::uint8_t Gap[6]; void* First; void* Second; std::uint64_t Value; };
static_assert(offsetof(SavedCommand_YV,Identity)==0x30); static_assert(offsetof(SavedCommand_YV,Flag40)==0x40); static_assert(offsetof(SavedCommand_YV,Flag41)==0x41); static_assert(offsetof(SavedCommand_YV,First)==0x48); static_assert(offsetof(SavedCommand_YV,Second)==0x50); static_assert(offsetof(SavedCommand_YV,Value)==0x58);
// Every result is ANDed without short-circuiting, preserving failed-write side effects.
void Save_Field_YV(ChunkWriterClass* w,std::uint8_t id,const void* data,std::int32_t bytes,std::uint8_t& result) {
    result&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(id)); result&=static_cast<std::uint8_t>(w->Write(data,bytes,nullptr)); result&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
}
}
namespace leaf {
void Shutdown_Owned_Script_YV(void* self) {
    auto* s=static_cast<ScriptOwner_YV*>(self);
    if(s->Script) {
        Shutdown_Script_YQ(s->Script);
        if(s->Script) {
            // Signature from call site 0x1404d6429: rcx receiver; slot 1 release, result ignored.
            (*static_cast<void(***)(void*)>(s->Script))[1](s->Script);
            s->Script=nullptr;
        }
    }
}
REIMPL_REPLACE(0x1404d6400,leaf::Shutdown_Owned_Script_YV);
std::uintptr_t Sample_And_Refresh_Particles_YV(void* self) {
    auto* s=static_cast<ParticleOwner_YV*>(self); auto& curve=s->Data->Curve;
    curve.Cursor=curve.Begin;
    Sample_Byte_Curve_KV(&curve,curve.Samples,0x20);
    if(s->Refresh || s->Data->Refresh) return Refresh_Particles_YI(self,1);
    // The no-refresh path leaves the reloaded Data pointer in rax.
    return reinterpret_cast<std::uintptr_t>(s->Data);
}
REIMPL_REPLACE(0x1401628a0,leaf::Sample_And_Refresh_Particles_YV);
void Update_Income_Summary_YV(void* self,std::int32_t frame) {
    if(!*reimpl::at<std::uint8_t>(0x140a62558) || !self) return;
    // Signature from call site 0x140110450: rcx self, edx incoming frame; eax predicate.
    const auto active=(*static_cast<std::int32_t(***)(void*,std::int32_t)>(self))[28](self,frame);
    if(active) { Close_Planet_Income_Dialog(); return; }
    const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-*reimpl::at<std::uint32_t>(0x140a6255c));
    if(elapsed>=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) {
        *reimpl::at<std::int32_t>(0x140a6255c)=frame; Populate_Income_Summary_YT(self);
    }
    // The close/populate callees return void; this callback's residual rax is not a result.
}
REIMPL_REPLACE(0x140110430,leaf::Update_Income_Summary_YV);
float Get_Scaled_Model_Radius_YV(void* self) {
    auto* s=static_cast<TypeRadius_YV*>(self);
    if(s->Radius!=0.0f) return s->Radius;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x140372d17: only rcx defined, eax mode.
    const auto kind=mode?(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto* model=Get_Type_Model_YP(self,kind,nullptr);
    if(!model) return 0.0f;
    Bounds_YV bounds;
    // Signature from call site 0x140372d4b: rcx model, rdx full 0x20-byte stack output.
    (*static_cast<void(***)(void*,Bounds_YV*)>(model))[11](model,&bounds);
    const auto radius=static_cast<float>(foundation::Absolute(static_cast<double>(bounds.Radius)));
    return (radius*2.0f)*s->Scale; // 0x1408007d4 = 2.0f.
}
REIMPL_REPLACE(0x140372ce0,leaf::Get_Scaled_Model_Radius_YV);
void Flush_Ready_Victory_Checks_YV(void* self) {
    auto* state=static_cast<DeferredPairs_YV*>(self);
    if(!state->Depth) Flush_Deferred_Pairs_YV(state);
}
void End_Deferred_Pairs_YV(void* self,std::uint8_t flush) {
    auto* s=static_cast<DeferredPairs_YV*>(self);
    const auto depth=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Depth)-1u);
    if(depth>0) { s->Depth=depth; return; }
    s->Depth=0; if(flush==1) Flush_Deferred_Pairs_YV(s);
}
REIMPL_REPLACE(0x1403440a0,leaf::End_Deferred_Pairs_YV);
void End_All_Deferred_Pairs_YV(void* self,std::uint8_t flush) {
    auto* s=static_cast<DeferredPairs_YV*>(self);
    while(s->Depth>0) End_Deferred_Pairs_YV(self,flush);
}
REIMPL_REPLACE(0x140343f80,leaf::End_All_Deferred_Pairs_YV);
std::uint32_t Save_Timed_Values_YV(void* self,void* script,void* writer) {
    auto* s=static_cast<TimedValues_YV*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    auto count=static_cast<std::int32_t>(s->Values.Last-s->Values.First);
    std::uint8_t ok=1; ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0)); Save_Field_YV(w,1,&count,4,ok); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    for(std::int32_t i=0;i<count;++i) {
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(2)); ok&=static_cast<std::uint8_t>(w->Begin_Chunk(3));
        ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->Values.First[i].Value,script)); ok&=static_cast<std::uint8_t>(w->End_Chunk());
        float delta=s->Values.First[i].Time;
        if(i!=0) delta-=s->Values.First[i-1].Time;
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(4)); Save_Field_YV(w,5,&delta,4,ok); ok&=static_cast<std::uint8_t>(w->End_Chunk()); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1406a40f0,leaf::Save_Timed_Values_YV);
std::uint32_t Save_Value_List_Pair_YV(void* self,void* script,void* writer) {
    auto* s=static_cast<ListPair_YV*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    auto count=static_cast<std::int32_t>(s->First.Last-s->First.First);
    std::uint8_t ok=1; ok&=static_cast<std::uint8_t>(w->Begin_Chunk(1)); Save_Field_YV(w,0,&count,4,ok);
    for(std::int32_t i=0;i<count;++i) {
        auto first=s->First.First[i].Count; Save_Field_YV(w,2,&first,4,ok);
        auto second=s->Second.First[i].Count; Save_Field_YV(w,4,&second,4,ok);
    }
    ok&=static_cast<std::uint8_t>(w->End_Chunk());
    for(std::int32_t i=0;i<count;++i) {
        auto* node=s->First.First[i].Head->Next;
        auto size=s->First.First[i].Count;
        for(std::int32_t j=0;j<size;++j) { ok&=static_cast<std::uint8_t>(w->Begin_Chunk(3)); ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,node->Value,script)); ok&=static_cast<std::uint8_t>(w->End_Chunk()); node=node->Next; }
        node=s->Second.First[i].Head->Next; size=s->Second.First[i].Count;
        for(std::int32_t j=0;j<size;++j) { ok&=static_cast<std::uint8_t>(w->Begin_Chunk(5)); ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,node->Value,script)); ok&=static_cast<std::uint8_t>(w->End_Chunk()); node=node->Next; }
    }
    return ok;
}
REIMPL_REPLACE(0x14025a950,leaf::Save_Value_List_Pair_YV);
std::uint8_t Save_Command_References_YV(void* self,void* script,void* writer) {
    auto* s=static_cast<SavedCommand_YV*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok=1; ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0)); ok&=Write_Chunk_With_Callback(self,script,writer); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(1)); Save_Field_YV(w,2,&s->Flag41,1,ok); Save_Field_YV(w,3,&s->Flag40,1,ok);
    auto identity=reinterpret_cast<std::uint64_t>(self?&s->Identity:nullptr);
    Save_Field_YV(w,6,&identity,8,ok); foundation::note_saved_identity(identity);
    Save_Field_YV(w,7,&s->Value,8,ok); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(4)); ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->First,script)); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(5)); ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->Second,script)); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x14071ff50,leaf::Save_Command_References_YV);
}
namespace {
struct ParticleTransition_YV {
    std::uint8_t Pad[0x2a8]; float StartSize,TargetSize,SizeElapsed,SizeDuration,SizeRate;
    float StartPhase,TargetPhase,PhaseElapsed; std::uint8_t Gap2c8[8];
    float StartOpacity,TargetOpacity,OpacityElapsed,OpacityDuration,OpacityRate;
    float StartColor[4],TargetColor[4]; std::uint8_t Gap304[0x10]; float ColorDuration,ColorRate;
};
static_assert(offsetof(ParticleTransition_YV,StartSize)==0x2a8); static_assert(offsetof(ParticleTransition_YV,TargetSize)==0x2ac); static_assert(offsetof(ParticleTransition_YV,SizeDuration)==0x2b4); static_assert(offsetof(ParticleTransition_YV,SizeRate)==0x2b8);
static_assert(offsetof(ParticleTransition_YV,StartPhase)==0x2bc); static_assert(offsetof(ParticleTransition_YV,TargetPhase)==0x2c0); static_assert(offsetof(ParticleTransition_YV,PhaseElapsed)==0x2c4);
static_assert(offsetof(ParticleTransition_YV,StartOpacity)==0x2d0); static_assert(offsetof(ParticleTransition_YV,TargetOpacity)==0x2d4); static_assert(offsetof(ParticleTransition_YV,OpacityDuration)==0x2dc); static_assert(offsetof(ParticleTransition_YV,OpacityRate)==0x2e0);
static_assert(offsetof(ParticleTransition_YV,StartColor)==0x2e4); static_assert(offsetof(ParticleTransition_YV,TargetColor)==0x2f4); static_assert(offsetof(ParticleTransition_YV,ColorDuration)==0x314); static_assert(offsetof(ParticleTransition_YV,ColorRate)==0x318);
struct Widget_YV { void** Vtable; std::uint8_t Pad08[0x78]; void* Factory; std::uint8_t Gap88[0x10]; std::uint64_t Attribute; std::uint8_t Gapa0[8]; std::uint32_t Flags; };
static_assert(offsetof(Widget_YV,Vtable)==0); static_assert(offsetof(Widget_YV,Factory)==0x80); static_assert(offsetof(Widget_YV,Attribute)==0x98); static_assert(offsetof(Widget_YV,Flags)==0xa8);
struct WidgetHolder_YV { Widget_YV* Widget; std::uint64_t Value; std::uint8_t Enabled; std::uint8_t Padding[7]; };
static_assert(offsetof(WidgetHolder_YV,Widget)==0); static_assert(offsetof(WidgetHolder_YV,Value)==8); static_assert(offsetof(WidgetHolder_YV,Enabled)==0x10); static_assert(sizeof(WidgetHolder_YV)==0x18);
struct WidgetOwner_YV { std::uint8_t Pad[0x2028]; WidgetHolder_YV* Holder; };
static_assert(offsetof(WidgetOwner_YV,Holder)==0x2028);
struct ShieldState_YV { std::uint8_t Pad[0x10]; std::uint32_t Frame; };
static_assert(offsetof(ShieldState_YV,Frame)==0x10);
struct ShieldType_YV { std::uint8_t Pad[0x8c]; std::uint8_t RequiresQuery; std::uint8_t Gap[0xe1-0x8d]; std::uint8_t Disabled; };
static_assert(offsetof(ShieldType_YV,RequiresQuery)==0x8c); static_assert(offsetof(ShieldType_YV,Disabled)==0xe1);
struct ShieldObject_YV { std::uint8_t Pad[0x58]; std::int32_t Player; float Health; std::uint8_t Gap60[0x168]; ShieldState_YV* State; std::uint8_t Gap1d0[0xc8]; ShieldType_YV* Type; std::uint8_t Gap2a0[0x100]; std::uint8_t Flags,Flags2; };
static_assert(offsetof(ShieldObject_YV,Player)==0x58); static_assert(offsetof(ShieldObject_YV,Health)==0x5c); static_assert(offsetof(ShieldObject_YV,State)==0x1c8); static_assert(offsetof(ShieldObject_YV,Type)==0x298); static_assert(offsetof(ShieldObject_YV,Flags)==0x3a0); static_assert(offsetof(ShieldObject_YV,Flags2)==0x3a1);
struct ShieldOwner_YV { std::uint8_t Pad[0x28]; ShieldObject_YV* Object; };
static_assert(offsetof(ShieldOwner_YV,Object)==0x28);
struct ShieldPlayer_YV { std::uint8_t Pad[0x1b0]; engine::calculation::ByteCalculation Shield; };
static_assert(offsetof(ShieldPlayer_YV,Shield)==0x1b0);
struct PlayerEntry_YV { std::uint8_t Pad[0x68]; void* Player; };
static_assert(offsetof(PlayerEntry_YV,Player)==0x68);
struct PlayerDisabled_YV { std::uint8_t Pad[0x108]; std::uint8_t Disabled; };
static_assert(offsetof(PlayerDisabled_YV,Disabled)==0x108);
}
namespace leaf {
void Set_Particle_Transition_YV(void* self,std::uint32_t kind,const float* value,float duration) {
    if((*reimpl::at<DWORD(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    if(kind>5) return;
    auto* s=static_cast<ParticleTransition_YV*>(self);
    // ucomiss/jne regards unordered duration as zero, matching the original NaN path.
    const float scalar=kind<3?*value:0.0f;
    float colors[4]; if(kind==3 || kind==4) for(int i=0;i<4;++i) colors[i]=value[i];
    const bool immediate=!(duration!=0.0f && !std::isnan(duration));
    switch(kind) {
    case 0:
        if(immediate) { duration=0.01f; s->StartOpacity=scalar; }
        s->TargetOpacity=scalar; s->OpacityDuration=duration; s->OpacityRate=1.0f/duration;
        engine::graphics::Refresh_Particle_Activation(self); break;
    case 1:
        s->TargetSize=scalar; if(immediate) { duration=0.01f; s->StartSize=scalar; }
        s->SizeDuration=duration; s->SizeRate=1.0f/duration; break;
    case 2: s->StartPhase=scalar; s->TargetPhase=scalar; s->PhaseElapsed=0; break;
    case 4:
        if(immediate) { duration=0.01f; for(int i=0;i<4;++i) s->StartColor[i]=colors[i]; }
        for(int i=0;i<4;++i) s->TargetColor[i]=colors[i];
        s->ColorDuration=duration; s->ColorRate=1.0f/duration; break;
    default: break;
    }
    Update_Particle_Detail_YR(self,kind);
}
REIMPL_REPLACE(0x140173220,leaf::Set_Particle_Transition_YV);
void Ensure_Command_Widget_YV(void* self) {
    auto* s=static_cast<WidgetOwner_YV*>(self); if(s->Holder) return;
    s->Holder=static_cast<WidgetHolder_YV*>(game_stl::Game_New(0x18));
    auto* source=reinterpret_cast<Widget_YV*>(leaf_c::Global_Table72_Value(0x231));
    s->Holder->Widget=static_cast<Widget_YV*>(Create_Component_YP(source->Factory));
    // Signature from call sites 0x1402e9764 / 0x1402e9777: rcx widget, edx zero;
    // r8 is only vtable scratch. BaseComponentClass slots 1 / 15.
    reinterpret_cast<void(*)(void*,std::uint32_t)>(s->Holder->Widget->Vtable[1])(s->Holder->Widget,0);
    reinterpret_cast<void(*)(void*,std::uint32_t)>(s->Holder->Widget->Vtable[15])(s->Holder->Widget,0);
    s->Holder->Widget->Attribute=source->Attribute;
    s->Holder->Widget->Flags=source->Flags;
    auto* table=s->Holder->Widget->Vtable;
    const char* texture=::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(source));
    // Signature from call site 0x1402e97ce: rcx widget, rdx texture, r8d zero.
    reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(table[20])(s->Holder->Widget,texture,0);
    s->Holder->Value=0; s->Holder->Enabled=1;
}
REIMPL_REPLACE(0x1402e9700,leaf::Ensure_Command_Widget_YV);
std::uint8_t Update_Shield_State_YV(void* self,void* object,std::uint8_t force) {
    auto* s=static_cast<ShieldObject_YV*>(object); auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x14056bb22: rcx game mode, edx object's player ID; rax player.
    auto* player=(*static_cast<ShieldPlayer_YV*(***)(void*,std::int32_t)>(mode))[68](mode,s->Player);
    if(!player || !s->State || !s->Type) return 0;
    std::uint8_t enabled=1;
    if(s->Type->RequiresQuery) enabled=static_cast<std::uint8_t>(engine::calculation::Player_Eligibility(player));
    if((s->Flags&0x40) || (0.0f>=s->Health)) enabled=0;
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()) enabled=1;
    else {
        auto lookup=[&] { return ::players::Native_Index_Lookup<PlayerEntry_YV*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),s->Player); };
        auto* entry=lookup(); bool disabled=false;
        if(entry && entry->Player) { entry=lookup(); auto* p=entry?static_cast<PlayerDisabled_YV*>(entry->Player):nullptr; disabled=p->Disabled==1; }
        if(disabled || s->Type->Disabled==1) enabled=0;
    }
    if(static_cast<ShieldOwner_YV*>(self)->Object->Flags2&4) enabled=0;
    const auto folded=static_cast<std::uint8_t>(engine::calculation::And_Values(&player->Shield));
    if(!enabled) s->State->Frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    Set_Shield_State_YN(self,object,enabled,folded,force);
    return enabled;
}
REIMPL_REPLACE(0x14056bb00,leaf::Update_Shield_State_YV);
}
namespace {
// Primary RefCountClass slots 0 / 1; signatures from the rcx-only calls in
// 0x140244740 and 0x1406006b0. Vtable-address scratch is never an argument.
void Add_Reference_YV(void* p) { (*static_cast<void(***)(void*)>(p))[0](p); }
void Release_Reference_YV(void* p) { (*static_cast<void(***)(void*)>(p))[1](p); }
struct ThreadRecord_YV { lua50::lua_State* State; void* Function; game_stl::String Name; std::uint32_t StackIndex; std::uint32_t Pad34; void* Argument; };
static_assert(offsetof(ThreadRecord_YV,State)==0); static_assert(offsetof(ThreadRecord_YV,Function)==8); static_assert(offsetof(ThreadRecord_YV,Name)==0x10); static_assert(offsetof(ThreadRecord_YV,StackIndex)==0x30); static_assert(offsetof(ThreadRecord_YV,Argument)==0x38); static_assert(sizeof(ThreadRecord_YV)==0x40);
struct ScriptThreads_YV { std::uint8_t Pad[0x28]; std::uint8_t Identity[0x18]; game_stl::Vector<ThreadRecord_YV> Threads; lua50::lua_State* State; std::uint8_t Gap60[0x70]; void* Writer; void* Value; std::uint8_t Gape0[0x54]; std::uint32_t Debug; };
static_assert(offsetof(ScriptThreads_YV,Identity)==0x28); static_assert(offsetof(ScriptThreads_YV,Threads)==0x40); static_assert(offsetof(ScriptThreads_YV,State)==0x58); static_assert(offsetof(ScriptThreads_YV,Writer)==0xd0); static_assert(offsetof(ScriptThreads_YV,Value)==0xd8); static_assert(offsetof(ScriptThreads_YV,Debug)==0x134);
struct TypeInfo_YV { std::uint64_t Tag; TypeInfo_YV* Parent; };
static_assert(offsetof(TypeInfo_YV,Parent)==8);
struct CommandTable_YV { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(CommandTable_YV,Values)==0x10);
struct CommandRender_YV { std::uint8_t Pad[0x90]; void* Commands; };
static_assert(offsetof(CommandRender_YV,Commands)==0x90);
struct CommandOwner_YV { std::uint8_t Pad[0xf0]; CommandRender_YV* Render; std::int32_t Index; };
static_assert(offsetof(CommandOwner_YV,Render)==0xf0); static_assert(offsetof(CommandOwner_YV,Index)==0xf8);
struct CommandScript_YV { std::uint8_t Pad[0xd8]; void* Queue; std::uint8_t Gape0[0x41]; std::uint8_t Disabled; };
static_assert(offsetof(CommandScript_YV,Queue)==0xd8); static_assert(offsetof(CommandScript_YV,Disabled)==0x121);
}
namespace leaf {
std::int32_t Create_Script_Thread_YV(void* self,const char* name,void* argument,std::uint8_t allow_missing) {
    auto* s=static_cast<ScriptThreads_YV*>(self);
    struct Pending {ScriptThreads_YV* Script;std::ptrdiff_t Top;void* Function;void* Typed;lua50::lua_State* Thread;lua50::Table* Roots;std::uint64_t Index;bool Appended,Committed;engine::lua::Temporary_Root Root,ThreadRoot;} pending{s,s->State->top-s->State->stack};
    try {return engine::lua::With_Cleanup(&pending,+[](void* raw) noexcept {
        auto& p=*static_cast<Pending*>(raw);
        if(!p.Committed){
            // Rollback mutates only an existing native hash value: no Lua calls,
            // allocation, metamethods or independent coroutine destruction.
            if(p.Roots && p.Thread){for(std::size_t i=0;i<(std::size_t{1}<<p.Roots->lsizenode);++i){auto& n=p.Roots->node[i];if(n.i_key.tt==lua50::LUA_TTHREAD && n.i_key.value.p==p.Thread)n.i_val.tt=lua50::LUA_TNIL;}}
            if(p.Appended){auto& records=p.Script->Threads;if(p.Index<records.size() && records.First[p.Index].State==p.Thread){leaf::Destroy_Lua_Record_RI(records.First+p.Index);auto& r=records.First[p.Index];r.State=nullptr;r.Function=nullptr;game_stl::Construct_Empty(&r.Name);r.StackIndex=0;*reinterpret_cast<std::uint8_t*>(reinterpret_cast<char*>(&r)+0x34)=0;r.Argument=nullptr;if(records.size()==p.Index+1)records.Last=records.First+p.Index;}}
        }
        if(p.Typed)Release_Reference_YV(p.Typed);
        if(p.Function)Release_Reference_YV(p.Function);
        engine::lua::Cancel_Temporary_Root(&p.Root);engine::lua::Cancel_Temporary_Root(&p.ThreadRoot);
    },[&]() -> std::int32_t {
    lua_pushstring(s->State,name); lua_gettable(s->State,-10001);
    void* function=Read_Lua_Value_YJ(s->State,0,1,0); void* typed=nullptr;
    if(function) {
        Add_Reference_YV(function);pending.Function=function;
        // Signature from call site 0x1402447a7: rcx function, slot 4 returns RTTI chain.
        auto* type=(*static_cast<TypeInfo_YV*(***)(void*)>(function))[4](function);
        for(;type;type=type->Parent) if(engine::lua::Type_Matches(type,0x140a15820)) { typed=function; Add_Reference_YV(function);pending.Typed=typed; break; }
    }
    std::int32_t index=-1;
    if(typed || allow_missing) {
        lua_checkstack(s->State,1); auto* thread=lua_newthread(s->State);pending.Thread=thread;engine::lua::Register_Temporary_Root(&pending.ThreadRoot,s->State,thread);
        lua_pushlstring(s->State,"LuaThreadTable",14); lua_gettable(s->State,-10001);
        if(lua_type(s->State,-1)!=5) { lua_settop(s->State,-2); lua_newtable(s->State); }
        pending.Roots=static_cast<lua50::Table*>(const_cast<void*>(lua_topointer(s->State,-1)));engine::lua::Register_Temporary_Root(&pending.Root,s->State,pending.Roots);
        lua_pushvalue(s->State,-2); lua_pushboolean(s->State,1); lua_settable(s->State,-3);
        lua_pushlstring(s->State,"LuaThreadTable",14); lua_pushvalue(s->State,-2); lua_settable(s->State,-10001); lua_settop(s->State,-3);
        engine::lua::Initialize_Thread_Handler(s->State,thread);
        const auto stack= savestack_index(thread,1);
        pending.Index=s->Threads.size();
        Resize_Reference_String_Records_CU(&s->Threads,static_cast<std::uint64_t>(s->Threads.Last-s->Threads.First)+1);
        pending.Appended=true;
        s->Threads.Last[-1].State=thread;
        std::uint64_t length=0; while(name[length]) ++length;
        Assign_String_TA(&s->Threads.Last[-1].Name,name,length);
        auto* record=s->Threads.Last-1;
        if(record->Function!=function) { if(record->Function) Release_Reference_YV(record->Function); record->Function=function; if(function) Add_Reference_YV(function); }
        s->Threads.Last[-1].StackIndex=static_cast<std::uint32_t>(stack);
        record=s->Threads.Last-1;
        if(record->Argument!=argument) { if(record->Argument) Release_Reference_YV(record->Argument); record->Argument=argument; if(argument) Add_Reference_YV(argument); }
        if(s->Debug) Lua_Set_Hook_CU(s->Threads.Last[-1].State,reinterpret_cast<void*>(&leaf::Lua_Debug_Hook_YC),4,0);
        index=static_cast<std::int32_t>(s->Threads.Last-s->Threads.First)-1;
    }
    pending.Committed=true;
    return index;
    });}catch(...){s->State->top=s->State->stack+pending.Top;throw;}
}
REIMPL_REPLACE(0x140244740,leaf::Create_Script_Thread_YV);
std::uint8_t Save_Script_Threads_YV(void* self,void* writer) {
    auto* s=static_cast<ScriptThreads_YV*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    auto count=static_cast<std::int32_t>(s->Threads.Last-s->Threads.First); std::int32_t last=-1;
    lua_setgcthreshold(s->State,0);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Threads.Last-s->Threads.First);++i) if(s->Threads.First[i].State) lua_setgcthreshold(s->Threads.First[i].State,0);
    std::uint8_t ok=1; ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0)); Save_Field_YV(w,3,&count,4,ok);
    auto identity=reinterpret_cast<std::uint64_t>(self); Save_Field_YV(w,1,&identity,8,ok); foundation::note_saved_identity(identity);
    identity=reinterpret_cast<std::uint64_t>(&s->Identity); Save_Field_YV(w,8,&identity,8,ok); foundation::note_saved_identity(identity);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Threads.Last-s->Threads.First);++i) {
        if(s->Threads.First[i].State) last=i;
        ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5)); ok&=static_cast<std::uint8_t>(w->Write_String(s->Threads.First[i].Name.c_str(),nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
        Save_Field_YV(w,7,&s->Threads.First[i].StackIndex,4,ok);
    }
    ok&=static_cast<std::uint8_t>(w->End_Chunk()); ok&=static_cast<std::uint8_t>(w->Begin_Chunk(2));
    ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->Value,self)); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    bool saved=false;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Threads.Last-s->Threads.First);++i) if(s->Threads.First[i].State) {
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(4)); s->Writer=writer;
        Petroglyph_Save_Game_Call(s->Threads.First[i].State,leaf::Script_Save_Writer_Callback_HQ(),self,reinterpret_cast<void*>(&leaf::Lua_User_Value_Callback_ON),last==i);
        s->Writer=nullptr; ok&=static_cast<std::uint8_t>(w->End_Chunk()); saved=true;
    }
    if(!saved) {
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(6)); s->Writer=writer;
        Petroglyph_Save_Game_Call(s->State,leaf::Script_Save_Writer_Callback_HQ(),self,reinterpret_cast<void*>(&leaf::Lua_User_Value_Callback_ON),1);
        s->Writer=nullptr; ok&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x140247e50,leaf::Save_Script_Threads_YV);
void Invoke_GUI_Command_YV(void* self,std::int32_t command,void* arguments,std::uint8_t queued) {
    auto* s=static_cast<CommandOwner_YV*>(self);
    auto* callback=Get_Indexed_Entry(s->Render->Commands,self,command); if(!callback) return;
    if(!reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Render))) return;
    if(static_cast<CommandScript_YV*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Render)))->Disabled) return;
    auto* table=reinterpret_cast<CommandTable_YV*>(luascript::Alloc_Lua_Table()); if(table) Add_Reference_YV(table);
    if(arguments && &table->Values!=&static_cast<CommandTable_YV*>(arguments)->Values) {
        const auto& source=static_cast<CommandTable_YV*>(arguments)->Values;
        Assign_Reference_Vector_SQ(&table->Values,source.First,source.Last);
    }
    void* temporary=self; Add_Reference_YV(self);
    auto& values=table->Values; auto* first=values.First; auto* last=values.Last;
    if(last==values.End) Insert_Ref_Vector_TB(&values,first,&temporary);
    else if(first==last) { *last=self; Add_Reference_YV(self); ++values.Last; }
    else {
        temporary=&values; void* extra=self; Add_Reference_YV(self);
        *last=last[-1]; if(*last) Add_Reference_YV(*last); ++values.Last;
        for(auto* p=last-1;p!=first;) {
            auto* old=*p; --p; auto* next=*p;
            if(old!=next) { if(old) Release_Reference_YV(old); next=*p; p[1]=next; if(next) Add_Reference_YV(next); }
        }
        auto* old=*first;
        if(old!=self) { if(old) Release_Reference_YV(old); *first=self; if(self) Add_Reference_YV(self); else goto inserted; }
        if(extra) Release_Reference_YV(extra);
    }
inserted:
    Release_Reference_YV(self);
    auto* script=static_cast<CommandScript_YV*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Render)));
    if(queued) Append_Reference_Pair_UM(script->Queue,callback,s->Index,table);
    else { Invoke_Script_Callback_YQ(script,&temporary,callback,table,0); if(temporary) Release_Reference_YV(temporary); }
    Queue_Sole_Reference_UQ(&table,0,0,0); if(table) Release_Reference_YV(table);
}
REIMPL_REPLACE(0x1406006b0,leaf::Invoke_GUI_Command_YV);
}

namespace {
struct MotionData_YV { std::uint8_t Pad[0x48]; std::uint32_t State; std::uint8_t Gap4c[0x98]; std::int32_t Delay; float Turn,Remaining,Initial; std::uint8_t Gapf4[0x104]; float Bank; };
static_assert(offsetof(MotionData_YV,State)==0x48); static_assert(offsetof(MotionData_YV,Delay)==0xe4); static_assert(offsetof(MotionData_YV,Turn)==0xe8); static_assert(offsetof(MotionData_YV,Remaining)==0xec); static_assert(offsetof(MotionData_YV,Initial)==0xf0); static_assert(offsetof(MotionData_YV,Bank)==0x1f8);
struct MotionType_YV { std::uint8_t Pad[0x39c]; float MaxBank; };
static_assert(offsetof(MotionType_YV,MaxBank)==0x39c);
struct Formation_YV { std::uint8_t Pad[0x10]; void** Members; std::int32_t Count; };
static_assert(offsetof(Formation_YV,Members)==0x10); static_assert(offsetof(Formation_YV,Count)==0x18);
struct MotionObject_YV { std::uint8_t Pad[0x78]; float Position[3],Angles[3]; std::uint8_t Gap90[0x18]; MotionData_YV* Motion; std::uint8_t Gapb0[0x60]; Formation_YV* Formation; std::uint8_t Gap118[0x180]; MotionType_YV* Type; std::uint8_t Gap2a0[0x10]; MotionObject_YV* Parent; };
static_assert(offsetof(MotionObject_YV,Position)==0x78); static_assert(offsetof(MotionObject_YV,Angles)==0x84); static_assert(offsetof(MotionObject_YV,Motion)==0xa8); static_assert(offsetof(MotionObject_YV,Formation)==0x110); static_assert(offsetof(MotionObject_YV,Type)==0x298); static_assert(offsetof(MotionObject_YV,Parent)==0x2b0);
struct MotionBehavior_YV { std::uint8_t Pad[0x28]; MotionObject_YV* Object; };
static_assert(offsetof(MotionBehavior_YV,Object)==0x28);
struct MotionPath_YV { std::uint8_t Pad[0x60]; std::uint32_t Index; std::uint8_t Gap[9]; std::uint8_t Finished; };
static_assert(offsetof(MotionPath_YV,Index)==0x60); static_assert(offsetof(MotionPath_YV,Finished)==0x6d);
std::int32_t Animation_Group_YV(void* object) { return ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object)); }
void Set_Motion_State_YV(void* data,std::uint32_t state) { tiny::Set_Dword_Field<0x48>(data,state); }
MotionPath_YV* Motion_Path_YV(void* data) { return static_cast<MotionPath_YV*>(collision::Collision_Last_Ticket(data)); }
void Update_Formation_Audio_YV(MotionBehavior_YV* s,bool moving) {
    if(!s->Object || !s->Object->Parent || !s->Object->Parent->Formation) return;
    auto* group=s->Object->Parent->Formation; const std::int64_t count=group->Count;
    for(std::int64_t i=0;i<count;++i) if(static_cast<std::int32_t>(i)<group->Count) {
        void* object=group->Members[i]; if(object) {
            if(moving) { leaf::Set_Engine_Moving_Audio_BU(object,1); leaf::Set_Engine_Idle_Audio_XJ(object,0); }
            else { leaf::Set_Engine_Idle_Audio_XJ(object,1); leaf::Set_Engine_Moving_Audio_BU(object,0); }
        }
    }
}
}
namespace leaf {
std::uint32_t Update_Parent_Offset_Movement_YV(void* self,void* object,std::int32_t frame) {
    auto* s=static_cast<MotionBehavior_YV*>(self);
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
    // Signature from call site 0x14062ca2f: rcx behavior, slot 66, al predicate.
    if((*static_cast<bool(***)(void*)>(self))[66](self)) return 0x650000;
    auto* data=s->Object->Motion; if(!data) return 0x80650001;
    if(data->State>0x2a || !(0x60000190001ull&(1ull<<data->State))) return 0x80650002;
    if(!s->Object->Type) return 0x80650001;
    if(s->Object->Parent && s->Object->Parent->Motion) {
        std::uint32_t state=0;
        switch(s->Object->Parent->Motion->State) {
        case 0: case 0x15: case 0x16: state=Classify_Parent_Offset_Move_PZ(self); break;
        case 0x10: state=0x10; break; case 0x13: state=0x13; break; case 0x14: state=0x14; break;
        default: break;
        }
        Set_Motion_State_YV(data,state);
    }
    std::uint32_t status=0x650000;
    switch(data->State) {
    case 0: {
        auto* current=s->Object->Motion; if(!current) return 0x80650001;
        current->Turn=0; current->Remaining=0;
        const auto group=Animation_Group_YV(s->Object);
        if(group==2 || group==0x42 || group==0x43) {
            reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b70)(s->Object,1.0f,0);
            const auto dominant=Get_Dominant_Relation_WC(s->Object);
            Change_Object_Animation_YF(s->Object,dominant,0xffff,0,*engine::config::Game_Constants_Field<float,0x1520>(),1.0f,0,0,0,0);
        }
        Update_Formation_Audio_YV(s,false); break;
    }
    case 0x10: {
        auto* current=s->Object->Motion; if(!current) break;
        if(current->Delay) { current->Delay=static_cast<std::int32_t>(static_cast<std::uint32_t>(current->Delay)-1); break; }
        float angles[3]={s->Object->Angles[0],s->Object->Angles[1],s->Object->Angles[2]}; float target[4]={0,0,0};
        Compute_Formation_Steering_UC(self,target); Play_Turn_Animation_YL(self,target,angles); break;
    }
    case 0x13: {
        auto* current=s->Object->Motion; if(!current) break;
        if(current->Delay) { current->Delay=static_cast<std::int32_t>(static_cast<std::uint32_t>(current->Delay)-1); break; }
        float target[4]={0,0,0}; Compute_Formation_Steering_UC(self,target); Update_Movement_Animation_YL(self); Update_Formation_Audio_YV(s,true); break;
    }
    case 0x14: { float target[4]={0,0,0}; Compute_Formation_Steering_UC(self,target); Update_Movement_Animation_YL(self); break; }
    case 0x29: {
        auto* current=s->Object->Motion; if(!current) break; if(!s->Object->Type) return 0x80650001;
        current->Remaining=0; float speed=Scaled_Field_38C_By_Mode(s->Object->Type);
        if(::collision::Object_Component_State_Is_Seven(s->Object)) speed*=*engine::config::Game_Constants_Field<float,0x150c>();
        float start[4]={s->Object->Position[0],s->Object->Position[1],s->Object->Position[2]};
        float finish[4]={start[0],start[1],start[2]}; if(!Locomotor_Parent_Offset_Position_OR(self,finish)) break;
        float angles[4]={s->Object->Angles[0],s->Object->Angles[1],s->Object->Angles[2]}; float direction[8];
        Direction_To_Euler_BV(direction,start,finish); Turn_Owner_Heading_JM(self,direction,&speed); Play_Turn_Animation_YL(self,direction,angles); break;
    }
    case 0x2a: Follow_Parent_Offset_YS(self,&status); break;
    default: break;
    }
    return status;
}
REIMPL_REPLACE(0x14062ca10,leaf::Update_Parent_Offset_Movement_YV);
std::uint32_t Update_Path_Movement_YV(void* self,void* object,std::int32_t frame) {
    auto* s=static_cast<MotionBehavior_YV*>(self); if(!s->Object) return 0x80650001;
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
    // Signature from call sites 0x140639edb, 0x140639f00: rcx receiver,
    // slot 66 bool / game-mode slot 28 int32. Other volatile registers are undefined.
    if((*static_cast<bool(***)(void*)>(self))[66](self)) return 0x650000;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    const auto kind=mode?(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=1) return 0x650000;
    auto* initial=s->Object->Motion; if(!initial || !s->Object->Type) return 0x80650001;
    if(initial->State!=0 && initial->State-0x20u>5) return 0x80650002;
    std::uint32_t status=0x650000;
    for(;;) {
        bool advance=false;
        switch(initial->State) {
        case 0: advance=Check_Path_Heading_UH(self,&status); break;
        case 0x20: {
            auto* data=s->Object->Motion; if(!data) return 0x80650001;
            float turn=data->Turn; if(!(turn>0)) turn=Scaled_Field_38C_By_Mode(s->Object->Type);
            float target[4]={0,0,0}; float steering[4]; auto* path=Motion_Path_YV(s->Object->Motion);
            if(path) Compute_Path_Heading_UA(self,path,path->Index,s->Object->Position,1,0,target,steering);
            else { for(int i=0;i<3;++i) target[i]=s->Object->Angles[i]; for(int i=0;i<3;++i) steering[i]=0; }
            Advance_Turn_Toward_Target_YL(self,target,&turn);
            if(!(turn>0)) { advance=true; break; }
            Set_Motion_State_YV(data,Motion_Path_YV(data)?0x21:0x24); continue;
        }
        case 0x21: {
            auto* data=s->Object->Motion; if(!data || !s->Object->Type) return 0x80650001;
            auto* path=Motion_Path_YV(data);
            if(!path || leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) Set_Motion_State_YV(data,0x23);
            else if(path->Finished) {
                if(Animation_Group_YV(s->Object)!=0x10) { Change_Object_Animation_YF(s->Object,0x10,0xffff,0,(0.03333f*15.0f),1.0f,0,0,0,0); data->Remaining=0; }
                else if(Is_Animation_At_End_ST(s->Object)) Set_Motion_State_YV(data,0x22);
                Advance_Path_Movement_YS(self); advance=true; break;
            } else Set_Motion_State_YV(data,Animation_Group_YV(s->Object)!=0x10?0x24:0x23);
            continue;
        }
        case 0x22: {
            if(!s->Object->Motion || !s->Object->Type) { status=0x80650001; advance=true; break; }
            if(static_cast<std::uint32_t>(Animation_Group_YV(s->Object)-2)>2) Change_Object_Animation_YF(s->Object,2,0xffff,1,(0.03333f*15.0f),1.0f,0,0,0,0);
            Advance_Path_Movement_YS(self); advance=true; break;
        }
        case 0x23: {
            auto* data=s->Object->Motion; if(!data || !s->Object->Type) { status=0x80650001; advance=true; break; }
            const float remaining=data->Remaining;
            const float speed=collision::Collision_Type_Speed(s->Object->Type,s->Object);
            if(data->Initial==0) data->Initial=remaining;
            // Bike braking animation lead time, binary32 at 0x140a44324.
            constexpr float brake_lead_time=0.55f;
            if(Animation_Group_YV(s->Object)!=0x11 && remaining<speed*brake_lead_time) {
                std::int32_t transition=1;
                if(gameobject::Model_Flag_108(s->Object) && reimpl::original<std::int32_t(*)(void*)>(0x140395b10)(s->Object)==2) transition=3;
                Change_Object_Animation_YF(s->Object,0x11,0xffff,0,(0.03333f*15.0f),1.0f,0,transition,0,0);
            }
            Advance_Path_Movement_YS(self);
            // Signature from call site 0x14063a287: rcx self, slot 92 float in xmm0.
            const float step=(*static_cast<float(***)(void*)>(self))[92](self)+0.0001f;
            if(step>data->Remaining) Set_Motion_State_YV(data,0x24);
            advance=true; break;
        }
        case 0x24: advance=Finish_Path_YM(self,&status); break;
        case 0x25: {
            auto* data=s->Object->Motion; if(!data) return 0x80650001;
            data->Initial=0; auto* path=Motion_Path_YV(data);
            if(!path) { advance=true; break; }
            if(!path->Finished) { path->Finished=1; Set_Motion_State_YV(data,0); }
            else Set_Motion_State_YV(data,0x24);
            continue;
        }
        default: continue;
        }
        if(status!=0x650000) return status; if(!advance) continue;
        auto* data=s->Object->Motion; const float previous=data->Bank;
        const float rate=Scale_By_Mode_Table_KT_Entry(s->Object->Type); float bank=previous;
        const auto group=Animation_Group_YV(s->Object);
        if(group==3) bank-=rate;
        else if(group==4) bank+=rate;
        else if(previous>0) { const float next=previous-rate; bank=next>0?next:0; if(std::isnan(next)) bank=next; }
        else if(previous<0) { const float next=rate+previous; bank=next<0?next:0; if(std::isnan(next)) bank=next; }
        const float limit=s->Object->Type->MaxBank;
        float clamped=-limit;
        if(!(clamped>bank)) { clamped=limit<bank?limit:bank; }
        data->Bank=clamped;
        // Signature from call site 0x14063a44b: rcx behavior, rdx Position, slot 95 void.
        (*static_cast<void(***)(void*,float*)>(self))[95](self,s->Object->Position);
        float angles[4]={s->Object->Angles[0]+clamped,s->Object->Angles[1],s->Object->Angles[2]}; Set_Object_Position_Pair(s->Object,angles);
        if(initial->State==0x25) { Set_Engine_Moving_Audio_BU(object,0); Set_Engine_Idle_Audio_XJ(object,1); }
        else if(initial->State==0x22) { Set_Engine_Moving_Audio_BU(object,1); Set_Engine_Idle_Audio_XJ(object,0); }
        return 0x650000;
    }
}
REIMPL_REPLACE(0x140639e90,leaf::Update_Path_Movement_YV);
}
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/core/debug.hpp"
namespace {
struct FogManager_YV { std::uint8_t Pad[0x10]; void* Scene; void* Mode; };
static_assert(offsetof(FogManager_YV,Scene)==0x10); static_assert(offsetof(FogManager_YV,Mode)==0x18);
struct FogObject_YV { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Gap5c[0x23c]; void* Type; void* Render; std::uint8_t Gap2a8[0xc3]; std::uint8_t Shield; std::uint8_t Gap36c[3]; std::uint8_t Animation; };
static_assert(offsetof(FogObject_YV,Player)==0x58); static_assert(offsetof(FogObject_YV,Type)==0x298); static_assert(offsetof(FogObject_YV,Render)==0x2a0); static_assert(offsetof(FogObject_YV,Shield)==0x36b); static_assert(offsetof(FogObject_YV,Animation)==0x36f);
struct FogType_YV { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(FogType_YV,Name)==0xf8);
struct FogRecord_YV { void* Model; game_stl::Vector<void*> Bounds; std::int32_t ID; std::uint8_t Gap24[4]; FogType_YV* Type; std::uint8_t Gap30[4]; std::uint8_t Visible; };
static_assert(offsetof(FogRecord_YV,Model)==0); static_assert(offsetof(FogRecord_YV,Bounds)==8); static_assert(offsetof(FogRecord_YV,ID)==0x20); static_assert(offsetof(FogRecord_YV,Type)==0x28); static_assert(offsetof(FogRecord_YV,Visible)==0x34);
struct FogRender_YV { std::uint8_t Pad[0x58]; float Color[3]; };
static_assert(offsetof(FogRender_YV,Color)==0x58);
struct FogHierarchy_YV { std::uint8_t Pad[0xc4]; std::uint32_t Visibility; std::uint8_t Gapc8[0x74]; float Color[4]; };
static_assert(offsetof(FogHierarchy_YV,Visibility)==0xc4); static_assert(offsetof(FogHierarchy_YV,Color)==0x13c);
}
namespace leaf {
void Create_Fogged_Model_YV(void* self,void* object) {
    auto* s=static_cast<FogManager_YV*>(self); auto* o=static_cast<FogObject_YV*>(object);
    if(!o || !s->Mode || !s->Scene) return;
    auto* render=o->Render; if(!render || (+[](void* self)->std::uint8_t{return static_cast<std::uint8_t>(::leaf::Target48_Flag30_Or_True_J_Entry(self));})(render)==1) return;
    auto* source=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(render)); if(!source || !engine::graphics::Find_Renderable_Scene_As<>(source)) return;
    auto* record=static_cast<FogRecord_YV*>(Get_Object_Vector_Cache_TA(self,object)); if(!record || !record->Visible || record->Model) return;
    Append_Rotated_Bounds_LS(s->Mode,object,&record->Bounds);
    auto* player=::players::Native_Index_Lookup<PlayerEntry_YV*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),o->Player);
    // The lookup is performed even though Get_Type_Model_YP ignores r9.
    (void)player;
    // Signatures from call sites 0x1404eb109/12b/145/159/167/170/1d9/2cb:
    // mode slot28 -> eax; model slot4(rcx,edx=0) -> rax; refcount slots1/0;
    // render slot7 -> matrix; clone slot5(rcx,rdx matrix); object slot2(edx=0x3d);
    // scene slot5(rcx,rdx clone). No other argument registers are defined.
    auto kind=(*static_cast<std::int32_t(***)(void*)>(s->Mode))[28](s->Mode);
    auto* model=Get_Type_Model_YP(o->Type,kind,object);
    auto* created=(*static_cast<void*(***)(void*,std::uint32_t)>(model))[4](model,0);
    if(record->Model!=created) { if(record->Model) Release_Reference_YV(record->Model); record->Model=created; if(created) Add_Reference_YV(created); }
    created=record->Model;
    auto setMatrix=(*static_cast<void(***)(void*,void*)>(created))[5];
    auto* matrix=(*static_cast<void*(***)(void*)>(render))[7](render); setMatrix(created,matrix);
    Set_Model_Color_WL(created,static_cast<FogRender_YV*>(render)->Color,0);
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(created)),0); Set_Flag_Pair(created,0);
    if(o->Animation!=0xff) {
        std::int32_t group=-1; std::uint32_t animation=0xffff; float color[4]; color[0]=color[1]=color[2]=0;
        auto* behavior=(*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,0x3d);
        reimpl::original<void(*)(void*,std::int32_t*,std::uint32_t*,float*)>(0x140501300)(behavior,&group,&animation,color);
        Set_Model_Animation_State_RO(created,group,animation,1,0,1,0,0); Set_Model_Color_WL(created,color,0);
    }
    if(o->Shield!=0xff) reimpl::original<void(*)(void*,std::int32_t,std::int32_t)>(0x14056b470)(created,2,0);
    auto* hierarchy=static_cast<FogHierarchy_YV*>(game::Get_Hierarchy_Model(created));
    if(hierarchy) { hierarchy->Color[0]=hierarchy->Color[1]=hierarchy->Color[2]=0.5f; hierarchy->Color[3]=1;
        if(game::Get_Hierarchy_Model(render)) { hierarchy->Visibility=static_cast<FogHierarchy_YV*>(game::Get_Hierarchy_Model(render))->Visibility; Force_Model_Child_Visibility_SF(hierarchy); }
    }
    (*static_cast<void(***)(void*,void*)>(s->Scene))[5](s->Scene,created);
    Debug_Printf("FoggedModelManager - Adding fogged model to the scene (ObjectID=%d, Type=%s)\012",record->ID,record->Type->Name.c_str());
}
REIMPL_REPLACE(0x1404eb020,leaf::Create_Fogged_Model_YV);
}
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/foundation/random_hash.hpp"
#include <intrin.h>
#include <cstring>
namespace {
struct RefitStrategy_YV { std::uint8_t Pad[0x38]; void* Players; std::uint8_t Gap40[0x10]; void* Builder; };
static_assert(offsetof(RefitStrategy_YV,Players)==0x38); static_assert(offsetof(RefitStrategy_YV,Builder)==0x50);
struct RefitChild_YV { std::uint8_t Pad[0x28]; RefitStrategy_YV* Strategy; };
static_assert(offsetof(RefitChild_YV,Strategy)==0x28);
struct CategoryScore_YV { std::uint32_t Category; float Cumulative; };
static_assert(sizeof(CategoryScore_YV)==8); static_assert(offsetof(CategoryScore_YV,Category)==0); static_assert(offsetof(CategoryScore_YV,Cumulative)==4);
struct RefitWorld_YV { std::uint8_t Pad[0x68]; void* Owner; std::uint8_t Gap70[0x14]; std::int32_t Tech; };
static_assert(offsetof(RefitWorld_YV,Owner)==0x68); static_assert(offsetof(RefitWorld_YV,Tech)==0x84);
struct RefitContextData_YV { std::uint8_t Pad[0x2c]; std::uint32_t Category; };
static_assert(offsetof(RefitContextData_YV,Category)==0x2c);
struct RefitContext_YV { std::uint8_t Pad[0x48]; RefitContextData_YV** Data; };
static_assert(offsetof(RefitContext_YV,Data)==0x48);
struct RefitPlan_YV { std::uint8_t Pad[0x88]; RefitContext_YV* Context; };
static_assert(offsetof(RefitPlan_YV,Context)==0x88);
struct Refit_YV { std::uint8_t Pad[0xe8]; void* Categories; RefitPlan_YV* Plan; };
static_assert(offsetof(Refit_YV,Categories)==0xe8); static_assert(offsetof(Refit_YV,Plan)==0xf0);
struct RefitType_YV { std::uint8_t Pad[0x89c]; std::int32_t Requirement; };
static_assert(offsetof(RefitType_YV,Requirement)==0x89c);
struct Epoch_YV { std::uint8_t Pad[0xd4]; std::int32_t Value; };
static_assert(offsetof(Epoch_YV,Value)==0xd4);
}
namespace leaf {
void Refit_Weighted_Categories_YV(void* self,float budget,void* player,void* counts,float divisor,std::int32_t maximum,void* output) {
    auto* s=static_cast<Refit_YV*>(self); auto* quantities=static_cast<game_stl::Vector<std::int32_t>*>(counts);
    auto* tls=reinterpret_cast<Epoch_YV**>(__readgsqword(0x58)); auto* guard=reimpl::at<std::int32_t>(0x140b3a8a8);
    if(*guard>tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Value) { reimpl::call<void>(0x14076a054,guard); if(*guard==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407f97d0)); reimpl::call<void>(0x140769ff4,guard); } }
    auto* scores=reimpl::at<game_stl::Vector<CategoryScore_YV>>(0x140b3a890); if(scores->size()) scores->Last=scores->First;
    auto* child=static_cast<RefitChild_YV*>(Get_Target_Child_Value_UB(s->Plan)); void* builder=child->Strategy->Builder;
    // Signature from call sites 0x1406cd9fe/da29/da36: player slot2(rcx,edx=3)
    // returns component; players slot8(rcx) returns vector; player slot7(rcx) returns query.
    auto* component=(*static_cast<void*(***)(void*,std::uint32_t)>(player))[2](player,3);
    child=static_cast<RefitChild_YV*>(Get_Target_Child_Value_UB(s->Plan)); void* players=child->Strategy->Players;
    auto id=gameobject::Planetary_Index(component);
    auto* list=(*static_cast<game_stl::Vector<void*>*(***)(void*)>(players))[8](players);
    void* selectedPlayer=list->First[id]; void* query=(*static_cast<void*(***)(void*)>(selectedPlayer))[7](selectedPlayer);
    auto* world=reimpl::original<RefitWorld_YV*(*)(void*)>(0x1405f7020)(s->Plan); void* owner=world->Owner;
    for(std::uint32_t i=0;i<quantities->size();++i) {
        auto n=Pointer_Table_Item_Field_18_Entry(s->Categories,static_cast<std::int32_t>(i)); auto current=quantities->First[i];
        float weight=static_cast<float>(n)/divisor+1.0f; if(current>0) weight-=static_cast<float>(current)/static_cast<float>(maximum);
        // COMISS zero,weight / JAE admits unordered weights.
        if(!(0.0f>=weight)) { auto nscore=static_cast<std::int32_t>(scores->size()); CategoryScore_YV score{i,(nscore?scores->First[static_cast<std::uint32_t>(nscore-1)].Cumulative:0.0f)+weight};
            if(scores->Last==scores->End) Insert_Qword_SU(scores,scores->Last,&score); else { *scores->Last=score; ++scores->Last; }
        }
    }
    while(budget>0.0f) {
        std::uint32_t category=0; auto n=static_cast<std::uint32_t>(scores->size());
        if(n && !(0.0f>=scores->First[n-1].Cumulative)) {
            const double sample=leaf_h::Random_Float_Between(0,scores->First[n-1].Cumulative);
            std::uint32_t low=0,high=static_cast<std::uint32_t>(scores->size())-1,last=high;
            for(;;) { auto mid=(low+high)>>1; const double previous=mid?scores->First[mid-1].Cumulative:0.0f;
                // JB on previous,sample takes unordered into the upper interval check.
                if(previous>=sample) { if(!mid) { category=scores->First[0].Category; break; } high=mid-1; }
                else if(!(sample>scores->First[mid].Cumulative)) { category=scores->First[mid].Category; break; }
                else if(mid>=last) { category=scores->First[last].Category; break; } else low=mid+1;
            }
        }
        auto* pool=static_cast<game_stl::Vector<void*>*>(Item_Body_At_Index_Entry(s->Categories,static_cast<std::int32_t>(category)));
        const auto count=pool->size(); if(count>0x1fffffffffffffffULL) Throw_Bad_Array_New_Length_Entry();
        game_stl::Vector<void*> candidates{};
        if(count) { candidates.First=static_cast<void**>(game_stl::Allocate_Bytes(count*8)); candidates.Last=candidates.End=candidates.First+count; std::memmove(candidates.First,pool->First,count*8); }
        void* selected;
        for(;;) {
            if(!candidates.size()) { if(candidates.First) game_stl::Free_Storage(&candidates); return; }
            const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(candidates.size())-1); selected=candidates.First[index];
            bool valid=List_Contains_Pointer(selected,owner) && static_cast<std::int32_t>(Get_Type_Cost_VS(selected,nullptr))>0;
            if(valid) { world=reimpl::original<RefitWorld_YV*(*)(void*)>(0x1405f7020)(s->Plan); valid=static_cast<RefitType_YV*>(selected)->Requirement<=world->Tech;
                if(valid) valid=Average_Production_Time_YO(query,selected,(*s->Plan->Context->Data)->Category,1)!=1e18f;
            }
            if(valid) break;
            std::memmove(candidates.First+index,candidates.First+index+1,static_cast<std::size_t>(candidates.Last-(candidates.First+index+1))*8); --candidates.Last;
        }
        const float cost=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(selected,nullptr)));
        if(cost>budget) { if(candidates.First) game_stl::Free_Storage(&candidates); return; }
        budget-=cost; auto* task=Create_Build_Task_PN(builder,selected,player,self,category,0); Append_Referenced_Object_UA(output,task); Append_Type_And_Value_YK(self,selected,category);
        if(candidates.First) game_stl::Free_Storage(&candidates);
    }
}
REIMPL_REPLACE(0x1406cd950,leaf::Refit_Weighted_Categories_YV);
}
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/io/file_class.hpp"
#include <cwchar>
#include <new>
namespace {
// GameObjectTypeClass fields read by 0x14008f6c0.
struct PreviewType_YV {
    std::uint8_t Pad[0x140]; game_stl::WString Name; std::uint8_t Gap160[0x4f8]; float Scale;
    std::uint8_t Gap65c[0x14]; game_stl::String SpaceMap,LandMap;
    std::uint8_t Gap6b0[0x1220]; game_stl::String Weather;
    std::uint8_t Gap18f0[0xa0]; game_stl::String NativeIcon;
    std::uint8_t Gap19b0[0x1f8]; game_stl::String Description[7];
};
static_assert(offsetof(PreviewType_YV,Name)==0x140); static_assert(offsetof(PreviewType_YV,Scale)==0x658); static_assert(offsetof(PreviewType_YV,SpaceMap)==0x670); static_assert(offsetof(PreviewType_YV,LandMap)==0x690); static_assert(offsetof(PreviewType_YV,Weather)==0x18d0); static_assert(offsetof(PreviewType_YV,NativeIcon)==0x1990); static_assert(offsetof(PreviewType_YV,Description)==0x1ba8);
struct PreviewObject_YV { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Gap5c[0x23c]; PreviewType_YV* Type; void* Render; std::uint8_t Gap2a8[0x8d]; std::uint8_t Planet; };
static_assert(offsetof(PreviewObject_YV,Player)==0x58); static_assert(offsetof(PreviewObject_YV,Type)==0x298); static_assert(offsetof(PreviewObject_YV,Render)==0x2a0); static_assert(offsetof(PreviewObject_YV,Planet)==0x335);
struct PreviewScene_YV { void* Scene; std::uint8_t Gap08[0x16]; std::uint8_t Flag1e,Flag1f; };
static_assert(offsetof(PreviewScene_YV,Scene)==0); static_assert(offsetof(PreviewScene_YV,Flag1e)==0x1e); static_assert(offsetof(PreviewScene_YV,Flag1f)==0x1f);
struct PreviewFaction_YV { std::uint8_t Pad[0x68]; game_stl::WString Name; std::uint8_t Gap88[0x30]; float Color[4]; };
static_assert(offsetof(PreviewFaction_YV,Name)==0x68); static_assert(offsetof(PreviewFaction_YV,Color)==0xb8);
struct PreviewIncome_YV { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(PreviewIncome_YV,Object)==0x28);
struct PreviewBounds_YV { float Center[3]; float Extent[3]; };
static_assert(offsetof(PreviewBounds_YV,Center)==0); static_assert(offsetof(PreviewBounds_YV,Extent)==0xc); static_assert(sizeof(PreviewBounds_YV)==0x18);
void* Preview_GUI_YV() { return engine::ui::Primary_GUI_Field<void,0>(); }
std::int32_t Preview_Dialog_YV() { return *engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog); }
const std::string* Text_Key_YV(const game_stl::String* text) { return reinterpret_cast<const std::string*>(text); }
const std::wstring* Wide_Key_YV(const game_stl::WString* text) { return reinterpret_cast<const std::wstring*>(text); }
void Preview_Name_YV(game_stl::String* text,const char* name,std::uint64_t length) { game_stl::Construct_Empty(text); leaf::Assign_String_TA(text,name,length); }
void Empty_Wide_YV(game_stl::WString* text) { text->Pointer=nullptr; text->Size=0; text->Capacity=7; }
void Copy_Wide_YV(game_stl::WString* text,const game_stl::WString* other) { if(text!=other) leaf::Assign_Wide_Text_TC(text,other->c_str(),other->Size); }
void* Preview_White_YV() { return engine::graphics::Palette_Color(1); }
void Preview_Action_YV(engine::ui::Named_Custom_Image_Action action,const char* name,std::uint64_t length) {
    game_stl::String key; Preview_Name_YV(&key,name,length);
    action(Preview_GUI_YV(),Preview_Dialog_YV(),&key); game_stl::Tidy(&key);
}
void Preview_Visible_YV(std::uint8_t visible) {
    game_stl::String key; Preview_Name_YV(&key,"IDC_MAP_ICON",12); leaf::Set_Gadget_Visible_NY(Preview_GUI_YV(),Preview_Dialog_YV(),Text_Key_YV(&key),visible); game_stl::Tidy(&key);
}
float* Preview_Color_YV(float* color,std::uint32_t r,std::uint32_t g,std::uint32_t b,std::uint32_t a) {
    return engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,r,g,b,a);
}
void Preview_Image_YV(game_stl::String* key,const game_stl::String* image,std::int32_t kind) {
    float color[4]; auto* value=Preview_Color_YV(color,255,255,255,255);
    leaf::Set_Gadget_Image_By_Name_BS(Preview_GUI_YV(),Preview_Dialog_YV(),Text_Key_YV(key),Text_Key_YV(image),value,kind,1);

}
void Preview_Label_YV(const char* address,std::uint64_t length,const game_stl::WString* text,const float* color) {
    game_stl::WString copy; Empty_Wide_YV(&copy); leaf::Assign_Wide_Text_TC(&copy,text->c_str(),std::wcslen(text->c_str()));
    game_stl::String key; Preview_Name_YV(&key,address,length); if(!color) color=static_cast<const float*>(Preview_White_YV());
    leaf::Set_Gadget_Text_Color_By_Name_BS(Preview_GUI_YV(),Preview_Dialog_YV(),Text_Key_YV(&key),Wide_Key_YV(&copy),color);
    game_stl::Tidy(&key); game_stl::Tidy(&copy);
}
std::uint64_t Find_Four_YV(const game_stl::String& text,const char* key) {
    if(text.Size<4) return UINT64_MAX;
    const auto* start=text.c_str(); auto* p=static_cast<const char*>(std::memchr(start,*key,text.Size-3));
    while(p) { if(std::memcmp(p,key,4)==0) return static_cast<std::uint64_t>(p-start); ++p; p=static_cast<const char*>(std::memchr(p,*key,text.Size-3-static_cast<std::uint64_t>(p-start))); }
    return UINT64_MAX;
}
// Inlined string prefix constructor uses capacity max((size|15),22).
void Prefix_Load_YV(game_stl::String* result,const game_stl::String& text) {
    if(0x7fffffffffffffffULL-text.Size<4) leaf::Throw_Vector_Too_Long_RW();
    result->Pointer=nullptr; result->Size=text.Size+4; result->Capacity=15;
    if(result->Size>15) { auto capacity=result->Size|15; if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL; if(capacity<22) capacity=22; result->Capacity=capacity; result->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); }
    char* destination=result->Capacity>=16?result->Pointer:result->Buffer;
    std::memcpy(destination,"load",4); std::memmove(destination+4,text.c_str(),text.Size); destination[result->Size]=0;
}
}
namespace leaf {
void Populate_Tactical_Preview_YV() {
    auto object=[] { return *engine::ui::Battle_Load_Field<PreviewObject_YV*>(engine::ui::Battle_Load().Object); };
    auto scene=[] { return *engine::ui::Battle_Load_Field<PreviewScene_YV*>(engine::ui::Battle_Load().Preview); };
    auto* type=*engine::ui::Battle_Load_Field<PreviewType_YV*>(engine::ui::Battle_Load().Context);
    if(object()?object()->Planet==0xff:!type) return;
    PreviewFaction_YV* faction=nullptr;
    if(object()) { type=object()->Type; auto* entry=::players::Native_Index_Lookup<PlayerEntry_YV*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object()->Player); if(entry) faction=static_cast<PreviewFaction_YV*>(entry->Player); }
    void* model=nullptr;
    // Signatures from call sites 0x14008f7dd/7ee/814/826/8d9/8e9/faeb/90ee1:
    // model slot4 rcx+edx zero -> rax; addref slot0 rcx only; scene slot9 rcx
    // -> camera; model slot7 rcx -> matrix, slot5 rcx+rdx matrix; object slot2 edx3.
    if(object()) { auto* render=object()->Render; auto* clone=(*static_cast<void*(***)(void*,std::uint32_t)>(render))[4](render,0); if(clone) { Add_Reference_YV(clone); model=clone; } }
    else if(auto* source=*engine::ui::Battle_Load_Field<PreviewType_YV*>(engine::ui::Battle_Load().Context)) {
        auto* render=Get_Type_Model_YP(source,0,nullptr);
        if(render) { auto* clone=(*static_cast<void*(***)(void*,std::uint32_t)>(render))[4](render,0); if(clone) { Add_Reference_YV(clone); model=clone; } Set_Renderable_Scale_PB(model,(*engine::ui::Battle_Load_Field<PreviewType_YV*>(engine::ui::Battle_Load().Context))->Scale); }
    }
    Set_Model_Animation_State_RO(model,0,0,1,0,0,0,0);
    auto* hierarchy=static_cast<FogHierarchy_YV*>(game::Get_Hierarchy_Model(model)); hierarchy->Visibility=1; for(float& c:hierarchy->Color) c=1;
    Initialize_Scene_Preview_UV(scene(),model,0); scene()->Flag1f=1;
    void* camera=scene()->Scene?(*static_cast<void*(***)(void*)>(scene()->Scene))[9](scene()->Scene):nullptr;
    float transform[12]; std::memcpy(transform,(*static_cast<const float*(***)(void*)>(model))[7](model),sizeof transform);
    // Checked RIP constants: pi=0x1408007dc, 2=0x1408007d4,
    // 360=0x1408007f4, 150=0x1408054e0, half=0x1408007c0.
    const float pi=3.1415927410125732f; const float angle=((pi*2.0f)/360.0f)*150.0f;
    const float sine=foundation::Sine(angle); const float cosine=foundation::Cosine(angle);
    for(int row=0;row<3;++row) { float x=transform[row*4],y=transform[row*4+1]; transform[row*4]=cosine*x+sine*y; transform[row*4+1]=cosine*y-x*sine; }
    float center[3]={transform[3],transform[7],transform[11]}; (*static_cast<void(***)(void*,const float*)>(model))[5](model,transform);
    PreviewBounds_YV bounds{{0,0,0},{1,1,1}}; auto* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(model)); if(render) Update_Renderable_Bounds_OW(render,&bounds);
    float fov[2]; Read_Sub_Words_48_4c_Entry(camera,reinterpret_cast<std::uint32_t*>(fov),nullptr);
    const float diagonal=foundation::Square_Root((bounds.Extent[1]*bounds.Extent[1]+bounds.Extent[0]*bounds.Extent[0])+bounds.Extent[2]*bounds.Extent[2]);
    const float dx=*engine::config::Game_Constants_Field<float,0x11884>(),dy=*engine::config::Game_Constants_Field<float,0x11888>(),dz=*engine::config::Game_Constants_Field<float,0x1188c>();
    const float tangent=std::tan(fov[0]*0.5f); const float distance=(diagonal*0.5f)/tangent;
    float start[4]={dx*distance+center[0],dy*distance+center[1],dz*distance+center[2]}; Translate_Camera_Local_BT(camera,start);
    float lookAt[14]; Look_At_Matrix_CH(lookAt,start,center,0); Copy_Block48_LS_Entry(camera,reinterpret_cast<const std::uint32_t*>(lookAt));
    void* environment=scene()->Scene;
    engine::graphics::Set_Game_Scene_Light_Intensity(environment,0,0.5f,-1);
    engine::graphics::Set_Game_Scene_Light_Intensity(environment,1,0,-1);
    engine::graphics::Set_Game_Scene_Light_Intensity(environment,2,0,-1);
    float ambient[3]={*engine::config::Game_Constants_Field<float,0x11890>(),*engine::config::Game_Constants_Field<float,0x11894>(),*engine::config::Game_Constants_Field<float,0x11898>()};
    engine::graphics::Set_Game_Scene_Ambient(environment,ambient,-1);
    Set_Light_Direction_Angles_BW(environment,0,((pi*2.0f)/360.0f)*-30.0f,((pi*2.0f)/360.0f)*45.0f,-1);
    reimpl::original<void(*)(void*,float,float,float,float)>(0x140271a00)(scene(),*engine::config::Game_Constants_Field<float,0x11850>(),*engine::config::Game_Constants_Field<float,0x11854>(),*engine::config::Game_Constants_Field<float,0x11858>(),*engine::config::Game_Constants_Field<float,0x1185c>());
    reimpl::original<void(*)(void*,float,float,float,float,float,float)>(0x1402719f0)(scene(),-0.25f,0.25f,0.25f,-0.25f,1,10000);
    scene()->Flag1e=0; Clear_Target_Flag_LK_Entry(scene(),0,1,0,1); Render_Global_Planet_Icon_PW();
    game_stl::String weather; Copy_String_Construct(&weather,&type->Weather);
    if(Find_Four_YV(weather,"i_pa")<weather.Size) {
        auto removed=weather.Size<4?weather.Size:4; char* p=weather.Capacity>=16?weather.Pointer:weather.Buffer; weather.Size-=removed; std::memmove(p,p+removed,weather.Size+1);
        game_stl::String prefixed; Prefix_Load_YV(&prefixed,weather); game_stl::Tidy(&weather); weather=prefixed;
    }
    game_stl::String key; Preview_Name_YV(&key,"IDC_WEATHER_ICON",16); Preview_Image_YV(&key,&weather,2); game_stl::Tidy(&key); Preview_Action_YV(&engine::ui::Clear_Named_Custom_Image_Border_Color,"IDC_WEATHER_ICON",16);
    game_stl::String map; Copy_String_Construct(&map,engine::ui::Battle_Load_Field<game_stl::String>(engine::ui::Battle_Load().Map));
    if(!map.Size) { auto* source=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Kind)==1?&type->LandMap:&type->SpaceMap; Assign_String_TA(&map,source->c_str(),source->Size); }
    else { auto* p=map.Capacity>=16?map.Pointer:map.Buffer; std::uint64_t slash=UINT64_MAX; for(auto i=map.Size;i>0;--i) if(p[i-1]=='\\') { slash=i-1; break; } if(slash<map.Size) { map.Size-=slash; std::memmove(p,p+slash,map.Size+1); } }
    auto dot=Find_Four_YV(map,".ted"); if(dot>=map.Size) dot=Find_Four_YV(map,".TED"); if(dot<map.Size) Replace_String_Range_SW(&map,dot,4,".dds",4);
    game_stl::String path; Preview_Name_YV(&path,"data\\art\\textures",17);
    if(!std::memchr(map.c_str(),'\\',map.Size)) Append_String_TY(&path,"\\",1);
    Append_String_TY(&path,map.c_str(),map.Size); auto* upper=static_cast<game_stl::String*>(Uppercase_Thread_String_UB(&path)); if(&path!=upper) Assign_String_TA(&path,upper->c_str(),upper->Size);
    // Original file local: rbp+0x220 through +0x348, 0x128 bytes.
    alignas(FileClass) std::uint8_t fileStorage[0x128]; auto* file=new(fileStorage) FileClass(*Text_Key_YV(&path));
    if(file->FileClass::Open(0,false)) { Preview_Name_YV(&key,"IDC_MAP_ICON",12); Preview_Image_YV(&key,&map,0); game_stl::Tidy(&key); Preview_Action_YV(&engine::ui::Restore_Named_Custom_Image_Border_Color,"IDC_MAP_ICON",12); Preview_Visible_YV(1); }
    else Preview_Visible_YV(0);
    Preview_Name_YV(&key,"IDC_NATIVE_ICON",15); game_stl::String native; Copy_String_Construct(&native,&type->NativeIcon);
    float nativeColor[4]; auto* nativeValue=Preview_Color_YV(nativeColor,255,255,255,255);
    Set_Gadget_Image_By_Name_BS(Preview_GUI_YV(),Preview_Dialog_YV(),Text_Key_YV(&key),Text_Key_YV(&native),nativeValue,2,1);
    game_stl::Tidy(&native);  game_stl::Tidy(&key); Preview_Action_YV(&engine::ui::Clear_Named_Custom_Image_Border_Color,"IDC_NATIVE_ICON",15);
    game_stl::String overlay; Preview_Name_YV(&overlay,"load_overlay.tga",16); Preview_Name_YV(&key,"IDC_PLANET_OVERLAY",18); Preview_Image_YV(&key,&overlay,2); game_stl::Tidy(&key); game_stl::Tidy(&overlay); Preview_Action_YV(&engine::ui::Clear_Named_Custom_Image_Border_Color,"IDC_PLANET_OVERLAY",18);
    game_stl::WString text,title; Empty_Wide_YV(&text); Empty_Wide_YV(&title); Assign_Wide_Text_TC(&title,L"",0);
    if(!*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Script_Override)) { auto mode=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Kind); if(mode==1 || mode==2) Copy_Wide_YV(&title,static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),(mode==1?"TEXT_PREPARE_FOR_LAND_BATTLE":"TEXT_PREPARE_FOR_SPACE_BATTLE")))); }
    float color[4]; engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1,1,1,1); if(faction) std::memcpy(color,faction->Color,sizeof color);
    Format_Wide_String_TZ(&text,L"%s %s",title.c_str(),type->Name.c_str()); Preview_Label_YV("IDC_STATIC_PLANET_NAME",22,&text,color);
    if(faction) { Copy_Wide_YV(&text,&faction->Name); Preview_Label_YV("IDC_STATIC_FACTION",18,&text,color); }
    if(object()) { auto* behavior=(*reinterpret_cast<PreviewIncome_YV*(***)(void*,std::uint32_t)>(object()))[2](object(),3); auto income=reimpl::original<float(*)(void*,void*)>(0x1403f8a60)(behavior,behavior->Object); Format_Wide_String_TZ(&text,L"%4.0f",static_cast<double>(income)); Preview_Label_YV("IDC_STATIC_CREDIT",17,&text,nullptr); }
    else { game_stl::WString credit; Empty_Wide_YV(&credit); Assign_Wide_Text_TC(&credit,L"0",1); Preview_Name_YV(&key,"IDC_STATIC_CREDIT",17); auto* creditColor=static_cast<const float*>(Preview_White_YV()); Set_Gadget_Text_Color_By_Name_BS(Preview_GUI_YV(),Preview_Dialog_YV(),Text_Key_YV(&key),Wide_Key_YV(&credit),creditColor); game_stl::Tidy(&key); game_stl::Tidy(&credit); }
    game_stl::String description; game_stl::Construct_Empty(&description);
    auto localize=[&](int i) { Assign_String_TA(&description,type->Description[i].c_str(),type->Description[i].Size); Copy_Wide_YV(&text,static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&description,1))); };
    const char* labels[]={"IDC_STATIC_NATIVE","IDC_STATIC_WILDLIFE","IDC_STATIC_TERRAIN","IDC_STATIC_WEATHER"}; const std::uint64_t lengths[]={17,19,18,18};
    for(int i=0;i<4;++i) { localize(i); Preview_Label_YV(labels[i],lengths[i],&text,nullptr); }
    if(!*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map)) { localize(4); float tacticalColor[4]; auto* c=Preview_Color_YV(tacticalColor,50,200,255,255); Populate_Wrapped_Dialog_TI("IDC_LIST_TACTICAL",Wide_Key_YV(&text),c);  localize(5); Populate_Wrapped_Dialog_TI("IDC_LIST_ADVANTAGE",Wide_Key_YV(&text),Preview_White_YV()); }
    localize(6); Populate_Wrapped_Dialog_TI("IDC_LIST_REFERENCE",Wide_Key_YV(&text),Preview_White_YV());
    for(auto name:{"IDC_LIST_TACTICAL","IDC_LIST_ADVANTAGE","IDC_LIST_REFERENCE"}) { Preview_Name_YV(&key,name,std::strcmp(name,"IDC_LIST_TACTICAL")==0?17:18); engine::ui::Set_Named_Control_Active_By_Id(Preview_GUI_YV(),Preview_Dialog_YV(),&key,0); game_stl::Tidy(&key); }
    if(*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Script_Override)) {
        char mission[256]; const char* source=engine::ui::Battle_Load_Field<game_stl::String>(engine::ui::Battle_Load().Map)->c_str(); char* dest=mission; do { *dest=*source; ++dest; } while(*source++);
        foundation::Uppercase(mission); if(auto* extension=foundation::Find_Substring(mission,".TED")) *extension=0;
        game_stl::String missionKey; game_stl::Construct_Empty(&missionKey);
        auto missionText=[&](const char* prefix) { Assign_String_TA(&missionKey,prefix,2); Append_String_TY(&missionKey,mission,std::strlen(mission)); if(!Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&missionKey,&text,1)) { game_stl::WString converted; Construct_Wide_From_UTF8_BP(&converted,Text_Key_YV(&missionKey)); Move_Assign_WString_IY(&text,&converted); game_stl::Tidy(&converted); } };
        missionText("MT"); Preview_Label_YV("IDC_MISSION_STATIC",18,&text,nullptr); missionText("MB"); Populate_Wrapped_Dialog_TI("IDC_MISSION_LIST",Wide_Key_YV(&text),Preview_White_YV()); game_stl::Tidy(&missionKey);
    }
    game_stl::Tidy(&description);  game_stl::Tidy(&title); game_stl::Tidy(&text); file->FileClass::~FileClass(); game_stl::Tidy(&path); game_stl::Tidy(&map); game_stl::Tidy(&weather);
    // Signature from call site 0x140091e2c: slot1 release, rcx model only.
    Release_Reference_YV(model);
}
REIMPL_REPLACE(0x14008f6c0,leaf::Populate_Tactical_Preview_YV);
}
