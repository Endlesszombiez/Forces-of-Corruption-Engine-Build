#include "game/modes/perception_grid_lists.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/players/index_lookup.hpp"
#include "game/render/scene_root.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ui/listbox.hpp"
#include "game/config/game_constants.hpp"
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ai/template_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/cleanup.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/foundation/path.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/layout.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/scanning.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/light_source.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/net/packet.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <type_traits>
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"

namespace {
using game_stl::Vector;
// Original class names unknown; layouts follow the pointer hops in 0x14020eba0.
struct CullRecords { std::uint8_t Pad[0x18]; Vector<void*> Records; };
struct CullTree { std::uint8_t Pad[0x10]; CullRecords* Storage; };
static_assert(offsetof(CullRecords,Records)==0x18);
static_assert(offsetof(CullTree,Storage)==0x10);
// Target/owner chain for range queries, from 0x14073f628-64a.
struct PathHolder { std::uint8_t Pad[0x48]; void* Path; };
struct PathDescriptor { std::uint8_t Pad[0x34]; std::uint32_t Kind; std::uint8_t Pad38[0x18]; PathHolder* Holder; };
struct PathContext { std::uint8_t Pad[0x28]; PathDescriptor* Descriptor; };
struct PathObject { void** Vtable; std::uint8_t Pad08[8]; PathContext* Context; };
struct PathQuery { std::uint8_t Pad[0x10]; PathObject* Object; };
static_assert(offsetof(PathHolder,Path)==0x48);
static_assert(offsetof(PathDescriptor,Kind)==0x34);
static_assert(offsetof(PathDescriptor,Holder)==0x50);
static_assert(offsetof(PathContext,Descriptor)==0x28);
static_assert(offsetof(PathObject,Vtable)==0);
static_assert(offsetof(PathObject,Context)==0x10);
static_assert(offsetof(PathQuery,Object)==0x10);
// Three pointer-vector groups; nested records are 0x18 bytes (0x140653cd0).
struct VectorGroup { Vector<void*> Objects; };
static_assert(sizeof(VectorGroup)==0x18);
struct ManagedGroups { std::uint8_t Pad00[0x10]; Vector<void*> Primary; std::uint8_t Pad28[0x18]; Vector<VectorGroup> Groups; Vector<VectorGroup> Extra58; Vector<VectorGroup> Extra70; Vector<void*> Tail; };
static_assert(offsetof(ManagedGroups,Primary)==0x10);
static_assert(offsetof(ManagedGroups,Groups)==0x40);
static_assert(offsetof(ManagedGroups,Extra58)==0x58);
static_assert(offsetof(ManagedGroups,Extra70)==0x70);
static_assert(offsetof(ManagedGroups,Tail)==0x88);
// Hash bucket range with descending signed integer keys, 0x140505490.
struct CollisionNode { CollisionNode* Next; CollisionNode* Previous; std::int32_t Key; std::uint8_t Pad14[4]; Vector<std::uint32_t> Ids; };
struct CollisionBucket { CollisionNode* First; CollisionNode* Last; };
struct CollisionIndex { std::uint8_t Pad00[0x80]; CollisionNode* Head; std::uint8_t Pad88[8]; CollisionBucket* Buckets; std::uint8_t Pad98[0x10]; std::uint64_t Mask; };
struct CollisionObject { std::uint8_t Pad00[0x50]; std::int32_t Id; };
static_assert(offsetof(CollisionNode,Previous)==8);
static_assert(offsetof(CollisionNode,Key)==0x10);
static_assert(offsetof(CollisionNode,Ids)==0x18);
static_assert(sizeof(CollisionBucket)==0x10);
static_assert(offsetof(CollisionIndex,Head)==0x80);
static_assert(offsetof(CollisionIndex,Buckets)==0x90);
static_assert(offsetof(CollisionIndex,Mask)==0xa8);
static_assert(offsetof(CollisionObject,Id)==0x50);
}
namespace leaf {
// CRT initializer-table callbacks; RIP strings checked in the image.
void Register_Unit_Ability_Cancelled_UE() { Set_Deferred_Callback_UB(21,const_cast<char*>("Unit_Ability_Cancelled")); }
REIMPL_REPLACE(0x14001b260,leaf::Register_Unit_Ability_Cancelled_UE);
void Register_Original_Target_Destroyed_UE() { Set_Deferred_Callback_UB(10,const_cast<char*>("Original_Target_Destroyed")); }
REIMPL_REPLACE(0x14001cd10,leaf::Register_Original_Target_Destroyed_UE);
float Forward_Production_Income_UE(void* self,void* object,std::uint8_t untaxed) { return Compute_Production_Income_UB(self,object,untaxed); }
REIMPL_REPLACE(0x1403f85d0,leaf::Forward_Production_Income_UE);
float* Compute_Equivalent_Path_Heading_UE(void* self,float* output,void* path,std::uint32_t index,const float* point,const float* current,std::uint8_t adjust,std::uint8_t force) {
    Compute_Path_Heading_UB(self,output,path,index,point,adjust,force,0,nullptr);
    const float sentinel=(0x1.bc16d6p+59f); // 1e18, bytes 6b0b5e5d
    if(output[0]!=sentinel || output[1]!=sentinel || output[2]!=sentinel) {
        float temporary[4];
        const float* selected=Select_Equivalent_Heading_LB(self,temporary,current,output);
        output[0]=selected[0]; output[1]=selected[1]; output[2]=selected[2];
    }
    return output;
}
REIMPL_REPLACE(0x14061dff0,leaf::Compute_Equivalent_Path_Heading_UE);
void Format_Tree_Cull_Statistics_UE(void* output) {
    auto* trees=reinterpret_cast<Vector<CullTree*>*>(&engine::graphics::Cull_Tree_Registry());
    std::uint32_t maximum=0;
    for(auto** tree=trees->First;tree!=trees->Last;++tree) {
        const auto count=(*tree)->Storage->Records.size();
        if(static_cast<std::uint64_t>(maximum)<=count) maximum=static_cast<std::uint32_t>(count);
    }
    auto* text=static_cast<game_stl::String*>(output);
    text->Size=0;
    const_cast<char*>(text->c_str())[0]=0;
    Format_String_UA(output,"TreeCull (%d) Ob(%d) Ry(%d) Bx(%d) Fr(%d) Ch(%d) ReB(%d) MaxD(%d) MaxR(%d)\012",trees->size(),engine::graphics::Cull_Statistics().Entries,engine::graphics::Cull_Statistics().Ray_Queries,engine::graphics::Cull_Statistics().Box_Queries,engine::graphics::Cull_Statistics().Frustum_Queries,engine::graphics::Cull_Statistics().Changes,engine::graphics::Cull_Statistics().Rebuilds,engine::graphics::Cull_Statistics().Maximum_Depth,maximum);
    engine::graphics::Cull_Statistics().Rebuilds=0; engine::graphics::Cull_Statistics().Changes=0; engine::graphics::Cull_Statistics().Frustum_Queries=0; engine::graphics::Cull_Statistics().Box_Queries=0; engine::graphics::Cull_Statistics().Ray_Queries=0;
}
REIMPL_REPLACE(0x14020eba0,leaf::Format_Tree_Cull_Statistics_UE);
float Query_Path_Range_UE(void* self,void* target,std::uint32_t kind) {
    auto* object=static_cast<PathObject*>(target);
    // Signature from call sites 0x14073f61c,65e,66a: rcx receiver only; rdx at the first call still holds target.
    using Query=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t);
    if(!object || !reinterpret_cast<Query>(object->Vtable[8])(object,reinterpret_cast<std::uintptr_t>(target),kind)) return (0x1.bc16d6p+59f);
    auto* descriptor=object->Context->Descriptor;
    if(descriptor->Kind!=1 || kind-6u>4 || !descriptor->Holder->Path) return (0x1.bc16d6p+59f);
    auto* source=static_cast<PathQuery*>(self)->Object;
    auto from=reinterpret_cast<std::uintptr_t(*)(void*)>(source->Vtable[8])(source);
    auto to=reinterpret_cast<std::uintptr_t(*)(void*)>(object->Vtable[8])(object);
    void* range=Reconstruct_Path_TX(descriptor->Holder->Path,to,from);
    float threshold=0;
    if(kind>=7 && kind<=9) threshold=engine::config::Game_Constants_Field<float,0x157c>()[kind-7];
    else if(kind==10) threshold=(0x1.bc16d6p+59f);
    if(reimpl::original<bool(*)(void*,float,std::uint32_t,std::uint32_t)>(0x1406913a0)(range,threshold,0,1000)) return reimpl::original<float(*)(void*)>(0x140691370)(range);
    return (0x1.bc16d6p+59f);
}
REIMPL_REPLACE(0x14073f5f0,leaf::Query_Path_Range_UE);


void Collect_Collision_Peers_UE(void* self,std::int32_t kind,void* object,void* output) {
    Resize_Qwords_Zero_TY(output,0);
    if(!object) return;
    auto* index=static_cast<CollisionIndex*>(self);
    const auto key=static_cast<CollisionObject*>(object)->Id;
    const std::uint32_t seed=(static_cast<std::uint32_t>(key)^0xdeadbeefu)&0x7fffffffu;
    const std::uint32_t raw=(seed%0x1f31du)*0x41a7u-(seed/0x1f31du)*0xb14u;
    const auto hash=static_cast<std::int32_t>(raw)<0 ? raw+0x7fffffffu:raw;
    auto& bucket=index->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)))&index->Mask];
    auto* node=bucket.Last;
    if(node==index->Head) return;
    while(node->Key>key) { if(node==bucket.First) return; node=node->Previous; }
    if(node->Key<key) return;
    if(!node) node=index->Head;
    if(node==index->Head) return;
    auto* out=static_cast<Vector<void*>*>(output);
    for(std::uint32_t i=0;i<node->Ids.size();++i) {
        void* item=Find_Int_Keyed_Value_JM(self,node->Ids.First[i]);
        if(!item) continue;
        // Signature from call site 0x1405055bd: slot 9, rcx only; eax is compared signed.
        if(kind && (*static_cast<std::int32_t(***)(void*)>(item))[9](item)!=kind) continue;
        void* peer=collision::Collision_Select_Peer(item,object);
        if(!peer) continue;
        if(out->Last==out->End) Insert_Qword_Vector_TB(out,out->Last,reinterpret_cast<const std::uint64_t*>(&peer));
        else { *out->Last=peer; ++out->Last; }
    }
}
REIMPL_REPLACE(0x140505490,leaf::Collect_Collision_Peers_UE);
}

namespace {
// Original names unknown; member widths and ordering from 0x1405226b0.
struct Configuration {
    game_stl::String Name; std::uint32_t Kind,Index; std::uint8_t Flags[8];
    game_stl::String Description; std::uint8_t Enabled; std::uint8_t Pad51[7];
    Vector<game_stl::String> Names[4]; std::uint8_t Options[3],PadBB;
    std::uint32_t Values[2]; std::uint8_t Switches[7],PadCB;
    std::uint32_t Parameters[5]; std::uint8_t Active,PadE1[7];
    game_stl::String Label; std::uint32_t Id,Pad10C;
    struct NamedKey { std::uint64_t Key; char* Name; } Key;
};
static_assert(offsetof(Configuration,Name)==0);
static_assert(offsetof(Configuration,Kind)==0x20);
static_assert(offsetof(Configuration,Index)==0x24);
static_assert(offsetof(Configuration,Flags)==0x28);
static_assert(offsetof(Configuration,Description)==0x30);
static_assert(offsetof(Configuration,Enabled)==0x50);
static_assert(offsetof(Configuration,Names)==0x58);
static_assert(offsetof(Configuration,Options)==0xb8);
static_assert(offsetof(Configuration,Values)==0xbc);
static_assert(offsetof(Configuration,Switches)==0xc4);
static_assert(offsetof(Configuration,Parameters)==0xcc);
static_assert(offsetof(Configuration,Active)==0xe0);
static_assert(offsetof(Configuration,Label)==0xe8);
static_assert(offsetof(Configuration,Id)==0x108);
static_assert(offsetof(Configuration,Key)==0x110);
struct FadeQuad { std::uint8_t Pad[0x20]; void* Texture; void* Renderer; std::uint32_t Handle; float Duration,Elapsed; };
struct QuadVertex { float X,Y,Z; std::uint32_t Color; float U,V; };
static_assert(offsetof(FadeQuad,Texture)==0x20);
static_assert(offsetof(FadeQuad,Renderer)==0x28);
static_assert(offsetof(FadeQuad,Handle)==0x30);
static_assert(offsetof(FadeQuad,Duration)==0x34);
static_assert(offsetof(FadeQuad,Elapsed)==0x38);
static_assert(sizeof(QuadVertex)==0x18);
static_assert(offsetof(QuadVertex,Color)==0xc);
static_assert(offsetof(QuadVertex,U)==0x10);
static_assert(offsetof(QuadVertex,V)==0x14);
struct AbilityCleanup { std::uint8_t Pad[0x180]; float Duration; };
struct AbilityData { std::uint8_t Pad[0x1a8]; void* Textures; void** Effects; std::int32_t Count; std::uint8_t Pad1BC[0xc]; void** Objects; std::uint8_t Pad1D0[0x1c0]; std::uint32_t State; std::int32_t Ticks; };
struct AbilityObject { std::uint8_t Pad[0x38]; std::uint8_t Signal[0xc8]; AbilityData* Data; };
static_assert(offsetof(AbilityCleanup,Duration)==0x180);
static_assert(offsetof(AbilityData,Textures)==0x1a8);
static_assert(offsetof(AbilityData,Effects)==0x1b0);
static_assert(offsetof(AbilityData,Count)==0x1b8);
static_assert(offsetof(AbilityData,Objects)==0x1c8);
static_assert(offsetof(AbilityData,State)==0x390);
static_assert(offsetof(AbilityData,Ticks)==0x394);
static_assert(offsetof(AbilityObject,Signal)==0x38);
static_assert(offsetof(AbilityObject,Data)==0x100);
}
namespace leaf {
void* Copy_Configuration_UE(void* self,const void* source) {
    auto* d=static_cast<Configuration*>(self); auto* s=static_cast<const Configuration*>(source);
    auto assign=[](game_stl::String& to,const game_stl::String& from) { if(&to!=&from) Assign_String_TA(&to,from.c_str(),from.Size); };
    assign(d->Name,s->Name); d->Kind=s->Kind; d->Index=s->Index;
    for(unsigned i=0;i<8;++i) d->Flags[i]=s->Flags[i];
    assign(d->Description,s->Description); d->Enabled=s->Enabled;
    // 0x14025cbc0 never reads the uninitialized fourth byte argument.
    for(unsigned i=0;i<4;++i) if(&d->Names[i]!=&s->Names[i]) Assign_String_Range_TZ(&d->Names[i],s->Names[i].First,s->Names[i].Last);
    for(unsigned i=0;i<3;++i) d->Options[i]=s->Options[i];
    for(unsigned i=0;i<2;++i) d->Values[i]=s->Values[i];
    for(unsigned i=0;i<7;++i) d->Switches[i]=s->Switches[i];
    for(unsigned i=0;i<5;++i) d->Parameters[i]=s->Parameters[i];
    d->Active=s->Active; assign(d->Label,s->Label); d->Id=s->Id;
    audio::Assign_SFX_Reference(&d->Key,&s->Key);
    return self;
}
REIMPL_REPLACE(0x1405226b0,leaf::Copy_Configuration_UE);
void Cleanup_Ability_Effects_UE(void* self,void* object,std::int32_t force) {
    SpecialAbilityClass_Visit_Targets_MB(self,object,force);
    auto* target=static_cast<AbilityObject*>(object);
    if(!target || !target->Data) return;
    auto* data=target->Data; data->State=0;
    const float duration=static_cast<AbilityCleanup*>(self)->Duration;
    if(duration>0) data->Ticks=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration));
    for(std::int32_t i=0;i<data->Count;++i) {
        if(data->Effects[i]) {
            reimpl::original<std::uintptr_t(*)(void*)>(0x1407dcd00)(data->Effects[i]);
            auto** effects=data->Effects;
            if(effects[i]) {
                // Signature from call site 0x14071bd78: slot 1, rcx only, result ignored.
                (*static_cast<void(***)(void*)>(effects[i]))[1](effects[i]); effects[i]=nullptr;
            }
        }
        if(data->Objects[i]) Count_Selected_Behaviors_PU(data->Objects[i],0,1);
    }
    Release_Three_Dynamic_Buffers_CD(data); Tidy_Texture_References_OU(&data->Textures);
    Count_Selected_Behaviors_PU(object,0,1);
    void* singleton=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(singleton,target->Signal,0x29,0);
}
REIMPL_REPLACE(0x14071bcc0,leaf::Cleanup_Ability_Effects_UE);
}

#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_api.hpp"
namespace {
// Story event layouts, from the three parameter parsers. Original names unknown.
struct StoryNames { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; Vector<game_stl::String> Heroes,Planets; std::uint32_t Hash; };
struct StoryPlanet { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; std::uint32_t Planet; std::uint8_t Pad364[4]; Vector<game_stl::String> Names; };
static_assert(offsetof(StoryNames,Name)==0x18);
static_assert(offsetof(StoryNames,Heroes)==0x360);
static_assert(offsetof(StoryNames,Planets)==0x378);
static_assert(offsetof(StoryNames,Hash)==0x390);
static_assert(offsetof(StoryPlanet,Name)==0x18);
static_assert(offsetof(StoryPlanet,Planet)==0x360);
static_assert(offsetof(StoryPlanet,Names)==0x368);
struct PlanetKeyNode { PlanetKeyNode *Left,*Parent,*Right; std::uint8_t Color,Nil,Pad1A[2]; std::uint32_t Key,Value; };
static_assert(offsetof(PlanetKeyNode,Left)==0);
static_assert(offsetof(PlanetKeyNode,Parent)==8);
static_assert(offsetof(PlanetKeyNode,Right)==0x10);
static_assert(offsetof(PlanetKeyNode,Nil)==0x19);
static_assert(offsetof(PlanetKeyNode,Key)==0x1c);
static_assert(offsetof(PlanetKeyNode,Value)==0x20);
void ParseNames(Vector<game_stl::String>* input,Vector<game_stl::String>* output,const game_stl::String* eventName,const char* error) {
    for(std::uint32_t i=0;i<input->size();++i) {
        if(!input->First[i].Size) continue;
        char buffer[256];std::strcpy(buffer,input->First[i].c_str());foundation::Uppercase(buffer);
        game_stl::String temporary{};game_stl::Construct_Empty(&temporary);
        engine::lua::With_Cleanup(&temporary,engine::lua::Tidy_String,[&]{
            leaf::Assign_String_TA(&temporary,buffer,std::strlen(buffer));
            if(output->Last==output->End)leaf::Insert_String_Copy_Reallocate_TD(output,output->Last,&temporary);
            else{leaf::Copy_String_Construct(output->Last,&temporary);++output->Last;}
            // Native copy parser commits each item before lookup/diagnostics.
            if(!leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),buffer))
                leaf::Story_Log_Printf_NL(error,eventName->c_str(),buffer);
        });
    }
}
}
namespace leaf {
void Parse_Story_Planet_Lists_UE(void* self,std::int32_t mode,void* input) {
    if(!input) return;
    auto* event=static_cast<StoryNames*>(self); Resize_Strings_UA(&event->Planets,0);
    auto* values=static_cast<Vector<game_stl::String>*>(input);
    auto* output=mode?&event->Heroes:&event->Planets;
    for(std::uint32_t i=0;i<values->size();++i) {
        if(values->size()<=i) Throw_Invalid_Vector_Subscript_RY();
        if(!values->First[i].Size) continue;
        char buffer[256]; const char* source=values->First[i].c_str(); std::size_t n=0;
        do { buffer[n]=source[n]; } while(source[n++]);
        foundation::Uppercase(buffer);
        game_stl::String temporary{}; game_stl::Construct_Empty(&temporary);
        engine::lua::With_Cleanup(&temporary,engine::lua::Tidy_String,[&]{
            Assign_String_TA(&temporary,buffer,std::strlen(buffer));
            if(output->Last==output->End) Insert_String_Move_Reallocate_TD(output,output->Last,&temporary);
            else {
                *output->Last++=temporary;
                // The vector owns the copied representation;cleanup may only see an empty local.
                temporary.Size=0;temporary.Capacity=15;temporary.Buffer[0]=0;
            }
            game_stl::Tidy(&temporary);
            if(!mode && !Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),buffer))
                Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid planet name %s\r\n",event->Name.c_str(),buffer);
        });
    }
}
REIMPL_REPLACE(0x140463ec0,leaf::Parse_Story_Planet_Lists_UE);
void Parse_Story_Planet_Selection_UE(void* self,std::int32_t mode,void* input) {
    auto* event=static_cast<StoryPlanet*>(self); auto* names=static_cast<Vector<game_stl::String>*>(input);
    if(mode==0) {
        Resize_Strings_UA(&event->Names,0);
        for(std::uint32_t i=0;i<names->size();++i) {
            if(!names->First[i].Size) continue;
            char buffer[256];std::strcpy(buffer,names->First[i].c_str());
            foundation::Uppercase(buffer);
            game_stl::String temporary{};game_stl::Construct_Empty(&temporary);
            engine::lua::With_Cleanup(&temporary,engine::lua::Tidy_String,[&]{
                Assign_String_TA(&temporary,buffer,std::strlen(buffer));
                if(event->Names.Last==event->Names.End) Insert_String_Copy_Reallocate_TD(&event->Names,event->Names.Last,&temporary);
                else {Copy_String_Construct(event->Names.Last,&temporary);++event->Names.Last;}
                if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),buffer))
                    Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid planet name %s\r\n",event->Name.c_str(),buffer);
            });
        }
    }
    else if(mode==1) {
        const char* text=names->First->c_str(); std::uint32_t value=0;
        if(text) {
            const auto key=crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0);
            auto* head=*engine::story::Name_Registry_As<PlanetKeyNode*>(); auto* best=head; auto* node=head->Parent;
            while(!node->Nil) { if(node->Key>=key) { best=node; node=node->Left; } else node=node->Right; }
            if(!best->Nil && key>=best->Key && best!=head) value=best->Value;
        }
        event->Planet=value;
    }
}
REIMPL_REPLACE(0x140464990,leaf::Parse_Story_Planet_Selection_UE);
void Parse_Story_Hero_Planet_Lists_UE(void* self,std::int32_t mode,void* input) {
    auto* event=static_cast<StoryNames*>(self); auto* names=static_cast<Vector<game_stl::String>*>(input);
    if(mode==0 || mode==1) {
        auto* out=mode?&event->Heroes:&event->Planets; Resize_Strings_UA(out,0);
        ParseNames(names,out,&event->Name,mode?"Error!  Story Mode - Event %s, invalid hero name %s\r\n":"Error!  Story Mode - Event %s, invalid planet name %s\r\n");
    } else if(mode==2) event->Hash=leaf_h::Hashed_Name_Value(names->First->c_str());
}
REIMPL_REPLACE(0x140466370,leaf::Parse_Story_Hero_Planet_Lists_UE);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/core/debug.hpp"
namespace {
struct SteamContext { std::uint8_t Pad[0x20]; void* Matchmaking; };
static_assert(offsetof(SteamContext,Matchmaking)==0x20);
void* Matchmaking() {
    // Checked IAT 0x1407fdc70: steam_api64!SteamInternal_ContextInit.
    using Init=SteamContext*(*)(void*);
    return engine::steam::Context_Call<Init>()->Matchmaking;
}
const char* LobbyValue(std::uint64_t lobby,const game_stl::String& key) {
    void* receiver=Matchmaking();
    // Signature from 0x140075f59 and repeated sites: slot 19, rcx receiver, rdx lobby, r8 key; returned rax string.
    return (*static_cast<const char*(***)(void*,std::uint64_t,const char*)>(receiver))[19](receiver,lobby,key.c_str());
}
bool ParseLobbyInteger(const char* text,std::uint64_t& number) {
    game_stl::String temporary{}; game_stl::Construct_Empty(&temporary);
    leaf::Assign_String_TA(&temporary,text,std::strlen(text)); number=0;
    const auto result=foundation::scanning::Narrow_Secure(temporary.c_str(),"%lld",&number);
    game_stl::Tidy(&temporary); return result==1;
}
struct LobbySeed { std::uint32_t Seed,FrameCRC,PlayerID,RequiredPlayers; };
static_assert(sizeof(LobbySeed)==16);
struct LobbyPlayer {
    game_stl::WString Name; std::uint8_t Pad20[0x40]; std::uint32_t Flags,Pad64; std::uint64_t SteamID;
    std::uint8_t Pad70[0x20]; std::uint32_t Color,Faction,Team,ID,Index,PlayersIndex;
    std::uint8_t PadA8[0x18]; std::uint8_t Flag1,PadC1[3],Flag0,Flag2; std::uint8_t PadC6[0x4e];
    std::uint32_t Ping,CPUSpeed,FPS; std::uint8_t Pad120[0x20]; Vector<LobbySeed> Seeds; std::uint32_t AIDifficulty;
};
static_assert(offsetof(LobbyPlayer,Name)==0);
static_assert(offsetof(LobbyPlayer,Flags)==0x60);
static_assert(offsetof(LobbyPlayer,SteamID)==0x68);
static_assert(offsetof(LobbyPlayer,Color)==0x90);
static_assert(offsetof(LobbyPlayer,Faction)==0x94);
static_assert(offsetof(LobbyPlayer,Team)==0x98);
static_assert(offsetof(LobbyPlayer,ID)==0x9c);
static_assert(offsetof(LobbyPlayer,Index)==0xa0);
static_assert(offsetof(LobbyPlayer,PlayersIndex)==0xa4);
static_assert(offsetof(LobbyPlayer,Flag1)==0xc0);
static_assert(offsetof(LobbyPlayer,Flag0)==0xc4);
static_assert(offsetof(LobbyPlayer,Flag2)==0xc5);
static_assert(offsetof(LobbyPlayer,Ping)==0x114);
static_assert(offsetof(LobbyPlayer,CPUSpeed)==0x118);
static_assert(offsetof(LobbyPlayer,FPS)==0x11c);
static_assert(offsetof(LobbyPlayer,Seeds)==0x140);
static_assert(offsetof(LobbyPlayer,AIDifficulty)==0x158);
}
namespace leaf {
void Clear_Steam_Player_Lobby_Data_UE(void*,std::uint64_t lobby,std::int32_t player) {
    game_stl::String key{}; game_stl::Construct_Empty(&key);
    Format_String_UA(&key,"P%d_ID",player);
    const char* id=LobbyValue(lobby,key);
    if(id && *id) {
        Format_String_UA(&key,"P%d_",player);
        void* match=Matchmaking();
        // Signature from 0x1400734ce: slot21, rcx matchmaking, rdx lobby; eax signed count.
        auto count=(*static_cast<std::int32_t(***)(void*,std::uint64_t)>(match))[21](match,lobby);
        for(std::int32_t i=0;i<count;++i) {
            char name[4096],value[4096]; match=Matchmaking();
            // Signature from 0x14007351c: slot22, rcx,rdx,r8d,r9 and three defined stack arguments.
            using Read=bool(*)(void*,std::uint64_t,std::uint32_t,char*,std::uint32_t,char*,std::uint32_t);
            if((*static_cast<Read**>(match))[22](match,lobby,static_cast<std::uint32_t>(i),name,4096,value,4096) && std::strstr(name,key.c_str())==name) {
                Debug_Printf("%s -- Deleting, idx: %d, key: %s, val: %s\012",reimpl::at<const char>(0x140803f58),i,name,value);
                match=Matchmaking();
                // Signature from 0x140073595: slot23, rcx matchmaking, rdx lobby, r8 key; ignored result.
                (*static_cast<void(***)(void*,std::uint64_t,const char*)>(match))[23](match,lobby,name);
            }
        }
    }
    game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x140073410,leaf::Clear_Steam_Player_Lobby_Data_UE);
std::uint32_t Load_Steam_Player_Lobby_Data_UE(void*,std::uint64_t lobby,std::uint32_t player,void* output) {
    auto* out=static_cast<LobbyPlayer*>(output); game_stl::String key{}; game_stl::Construct_Empty(&key);
    Format_String_UA(&key,"P%d_ID",player);
    const char* value=LobbyValue(lobby,key);
    if(!value || !*value) { game_stl::Tidy(&key); return 0; }
    out->Index=player;
    Format_String_UA(&key,"P%d_NAME",player); value=LobbyValue(lobby,key);
    if(value) {
        game_stl::String narrow{}; game_stl::Construct_Empty(&narrow); Assign_String_TA(&narrow,value,std::strlen(value));
        game_stl::WString wide;
        void* converted=Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));
        Move_Assign_WString_IY(output,converted); game_stl::Tidy(&wide); game_stl::Tidy(&narrow);
    }
    auto read=[&](std::uintptr_t format,auto& field) {
        Format_String_UA(&key,reimpl::at<const char>(format),player);
        const char* text=LobbyValue(lobby,key); std::uint64_t number;
        if(text && ParseLobbyInteger(text,number)) field=static_cast<std::remove_reference_t<decltype(field)>>(number);
    };
    read(0x140803e40,out->SteamID); read(0x140803e50,out->Flags); read(0x140803e60,out->Color);
    read(0x140803e70,out->Team); read(0x140803e80,out->Faction); read(0x140803e8c,out->ID);
    read(0x140803e98,out->PlayersIndex); read(0x140803eb0,out->AIDifficulty); read(0x140803ec8,out->Ping);
    read(0x140803ed8,out->CPUSpeed); read(0x140803ee8,out->FPS);
    out->Flag1=static_cast<std::uint8_t>((out->Flags>>1)&1); out->Flag0=static_cast<std::uint8_t>(out->Flags&1);
    out->Seeds.Last=out->Seeds.First; out->Flag2=static_cast<std::uint8_t>((out->Flags>>2)&1);
    for(std::uint64_t i=0;;++i) {
        Format_String_UA(&key,"P%d_SG%d_SEED",player,i); value=LobbyValue(lobby,key);
        if(!value || !*value) break;
        auto& seeds=out->Seeds; const auto count=seeds.size()+1;
        if(count<seeds.size()) seeds.Last=seeds.First+count;
        else if(count>seeds.size()) {
            if(count>seeds.capacity()) Grow_Zero_Vector16_TD(&seeds,count); // third stack-buffer argument is never read by 0x140057ec0.
            else { *seeds.Last={}; ++seeds.Last; }
        }
        std::uint64_t number;
        if(ParseLobbyInteger(value,number)) seeds.Last[-1].Seed=static_cast<std::uint32_t>(number);
        auto field=[&](std::uintptr_t format,std::uint32_t LobbySeed::* member) {
            Format_String_UA(&key,reimpl::at<const char>(format),player,i); const char* text=LobbyValue(lobby,key);
            if(text && ParseLobbyInteger(text,number)) seeds.Last[-1].*member=static_cast<std::uint32_t>(number);
        };
        field(0x140803f00,&LobbySeed::FrameCRC); field(0x140803f18,&LobbySeed::PlayerID); field(0x140803f30,&LobbySeed::RequiredPlayers);
    }
    game_stl::Tidy(&key); return 1;
}
REIMPL_REPLACE(0x140075ee0,leaf::Load_Steam_Player_Lobby_Data_UE);
}

#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
namespace {
struct ThreadEpoch { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(ThreadEpoch,Epoch)==0xd4);
void InitStatic(std::uintptr_t guardAddress,std::uintptr_t destructorAddress) {
    auto** tls=reinterpret_cast<ThreadEpoch**>(__readgsqword(0x58));
    auto* guard=reimpl::at<std::int32_t>(guardAddress);
    if(*guard>tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructorAddress));
            reimpl::call<void>(0x140769ff4,guard);
        }
    }
}
struct FormationOwner { std::uint8_t Pad[0x10]; Vector<void*> Formations,Objects; };
struct Formation { std::uint8_t Pad[0x10]; Vector<void*> Objects; std::uint8_t Pad28[0x1a8]; std::uint32_t State; std::uint8_t Pad1D4[0x48]; float Speed; std::uint8_t Pad220[0x68]; std::uint32_t Id; };
struct FormationMembership { std::uint8_t Pad[0x1f0]; void* Formation; };
struct FormationObject { void** Vtable; std::uint8_t Pad08[0x48]; std::int32_t Id; std::uint8_t Pad54[0x54]; FormationMembership* Membership; };
static_assert(offsetof(FormationOwner,Formations)==0x10);
static_assert(offsetof(FormationOwner,Objects)==0x28);
static_assert(offsetof(Formation,Objects)==0x10);
static_assert(offsetof(Formation,State)==0x1d0);
static_assert(offsetof(Formation,Speed)==0x21c);
static_assert(offsetof(Formation,Id)==0x288);
static_assert(offsetof(FormationMembership,Formation)==0x1f0);
static_assert(offsetof(FormationObject,Vtable)==0);
static_assert(offsetof(FormationObject,Id)==0x50);
static_assert(offsetof(FormationObject,Membership)==0xa8);
}
namespace leaf {
std::uintptr_t Remove_Formation_UE(void* self,void* target) {
    auto* owner=static_cast<FormationOwner*>(self); auto** position=owner->Formations.First;
    while(position!=owner->Formations.Last && *position!=target) ++position;
    if(position==owner->Formations.Last) return 0;
    auto* indices=&engine::modes::Formation_Retirement_Indices();
    if(indices->size()) indices->Last=indices->First;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Objects.size());++i) {
        if(Ptr_A8_Field_1f0_Equals(reinterpret_cast<std::uint64_t>(target),owner->Objects.First[i])) {
            const auto index=static_cast<std::uint32_t>(i);
            if(indices->Last==indices->End) Insert_Dword_Reallocate_TA(indices,indices->Last,&index);
            else *indices->Last++=index;
        }
    }
    for(std::int32_t i=static_cast<std::int32_t>(indices->size())-1;i>=0;--i) {
        auto** item=owner->Objects.First+static_cast<std::int32_t>(indices->First[i]);
        std::memmove(item,item+1,static_cast<std::size_t>(owner->Objects.Last-item-1)*8); --owner->Objects.Last;
    }
    Reset_Formation_TY(target);
    std::memmove(position,position+1,static_cast<std::size_t>(owner->Formations.Last-position-1)*8); --owner->Formations.Last;
    if(!target) return 0;
    // Signature from tail 0x1404f7ce5: deleting-destructor slot0, rcx target, edx=1; remaining registers are volatile leftovers.
    return (*static_cast<std::uintptr_t(***)(void*,std::uint32_t,std::uintptr_t,std::uintptr_t)>(target))[0](target,1,0,0);
}
REIMPL_REPLACE(0x1404f7b40,leaf::Remove_Formation_UE);
void Merge_Formation_UE(void* self,void* source,std::uint8_t preserve) {
    auto* dest=static_cast<Formation*>(self); auto* src=static_cast<Formation*>(source); FormationObject* last=nullptr;
    for(std::uint32_t i=0;i<static_cast<std::uint32_t>(src->Objects.size());++i) {
        last=i<src->Objects.size()?static_cast<FormationObject*>(src->Objects.First[i]):nullptr;
        if(last) {
            // Signature from 0x14041fafa: slot2, rcx object, edx=1; full rax tested.
            void* result=reinterpret_cast<void*(*)(void*,std::uint32_t)>(last->Vtable[2])(last,1);
            if(result) {
                auto** found=dest->Objects.First;
                while(found!=dest->Objects.Last && *found!=last) ++found;
                if(found==dest->Objects.Last) {
                    void* value=last;
                    if(dest->Objects.Last==dest->Objects.End) Insert_Qword_Vector_TB(&dest->Objects,dest->Objects.Last,reinterpret_cast<const std::uint64_t*>(&value));
                    else *dest->Objects.Last++=value;
                    if(dest->State) dest->State=2;
                    if(last->Membership) last->Membership->Formation=self;
                }
            }
        }
        // Original unconditionally dereferences this path, including null-object paths.
        last->Membership->Formation=source;
    }
    dest->Speed=Minimum_Selected_Speed_PC(&dest->Objects);
    void* global=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from 0x14041fbae: slot69, rcx only, full rax manager.
    void* manager=(*static_cast<void*(***)(void*)>(global))[69](global);
    if(!preserve) Reset_Formation_TY(source);
    const auto sourceId=src->Id;
    reimpl::original<void(*)(void*,void*)>(0x140426ce0)(manager,source);
    for(std::uint32_t i=0;i<static_cast<std::uint32_t>(dest->Objects.size());++i) {
        last=i<dest->Objects.size()?static_cast<FormationObject*>(dest->Objects.First[i]):nullptr;
        if(last->Membership) last->Membership->Formation=self;
    }
    reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(0x10,"Merge_Formation, FID: %u, OFID: %u, LOID: %d, OC: %d\n",dest->Id,sourceId,last?last->Id:-1,static_cast<std::uint32_t>(dest->Objects.size()));
}
REIMPL_REPLACE(0x14041fa90,leaf::Merge_Formation_UE);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
namespace {
struct PlanNode { PlanNode* Next; PlanNode* Previous; game_stl::String Name; void* Plan; };
struct PlanBucket { PlanNode* First; PlanNode* Last; };
struct PlanIndex { std::uint8_t Pad[8]; std::uint64_t Hasher; PlanNode* Head; std::uint8_t Pad18[8]; PlanBucket* Buckets; std::uint8_t Pad28[0x10]; std::uint64_t Mask; };
struct LoadedPlans { std::uint8_t Pad[0x28]; void* Target; std::uint8_t Pad30[8]; game_stl::List Plans; std::uint32_t Kind,Flags; void* Current; };
static_assert(offsetof(PlanNode,Previous)==8);
static_assert(offsetof(PlanNode,Name)==0x10);
static_assert(offsetof(PlanNode,Plan)==0x30);
static_assert(offsetof(PlanIndex,Hasher)==8);
static_assert(offsetof(PlanIndex,Head)==0x10);
static_assert(offsetof(PlanIndex,Buckets)==0x20);
static_assert(offsetof(PlanIndex,Mask)==0x38);
static_assert(offsetof(LoadedPlans,Target)==0x28);
static_assert(offsetof(LoadedPlans,Plans)==0x38);
static_assert(offsetof(LoadedPlans,Kind)==0x48);
static_assert(offsetof(LoadedPlans,Flags)==0x4c);
static_assert(offsetof(LoadedPlans,Current)==0x50);
void AppendList(game_stl::List& list,void* value,std::uintptr_t error) {
    if(list.Size==0xaaaaaaaaaaaaaaa) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(error));
    struct Node { game_stl::ListNode Links; void* Value; };
    static_assert(sizeof(Node)==0x18);
    auto* node=static_cast<Node*>(game_stl::Game_New(0x18)); node->Value=value; ++list.Size;
    node->Links.Next=list.Head; node->Links.Prev=list.Head->Prev; list.Head->Prev=&node->Links; node->Links.Prev->Next=&node->Links;
}
void* FindPlan(const game_stl::String* name) {
    auto* index=static_cast<PlanIndex*>(engine::ai::Template_Registry_Slot());
    const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&index->Hasher),reinterpret_cast<const std::string*>(name));
    auto& bucket=index->Buckets[static_cast<std::uint64_t>(hash)&index->Mask];
    auto* node=bucket.Last;
    auto compare=[](const game_stl::String& a,const game_stl::String& b) {
        auto len=a.Size<b.Size?a.Size:b.Size; int c=std::memcmp(a.c_str(),b.c_str(),static_cast<std::size_t>(len));
        if(c) return c; return a.Size<b.Size?-1:(a.Size>b.Size?1:0);
    };
    if(node!=index->Head) for(;;) {
        if(compare(*name,node->Name)>=0) return compare(node->Name,*name)>=0 && node?node->Plan:nullptr;
        if(node==bucket.First) break; node=node->Previous;
    }
    return nullptr;
}
struct ChunkObject {
    std::uint8_t Pad[0x10]; std::uint64_t Reference; Vector<void*> Group18,Group30,Group48;
    std::uint8_t Group60[0x30],Group90[0x90]; AnimationBits Bits120,Bits130,Bits140,Bits150;
    std::uint8_t Pad160[0x10]; AnimationBits Bits170; std::uint8_t Pad180[0x50]; std::uint64_t OtherReference;
    std::uint8_t Properties[0x2c]; std::uint8_t Flags[3];
};
static_assert(offsetof(ChunkObject,Reference)==0x10);
static_assert(offsetof(ChunkObject,Group18)==0x18);
static_assert(offsetof(ChunkObject,Group30)==0x30);
static_assert(offsetof(ChunkObject,Group48)==0x48);
static_assert(offsetof(ChunkObject,Group60)==0x60);
static_assert(offsetof(ChunkObject,Group90)==0x90);
static_assert(offsetof(ChunkObject,Bits120)==0x120);
static_assert(offsetof(ChunkObject,Bits130)==0x130);
static_assert(offsetof(ChunkObject,Bits140)==0x140);
static_assert(offsetof(ChunkObject,Bits150)==0x150);
static_assert(offsetof(ChunkObject,Bits170)==0x170);
static_assert(offsetof(ChunkObject,OtherReference)==0x1d0);
static_assert(offsetof(ChunkObject,Properties)==0x1d8);
static_assert(offsetof(ChunkObject,Flags)==0x204);
}
namespace leaf {
std::uint8_t Load_Plan_Micro_Chunks_UE(void* self,void* input) {
    auto* out=static_cast<LoadedPlans*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    game_stl::String text{}; game_stl::Construct_Empty(&text); std::uint8_t success=1;
    while(reader->Open_Micro_Chunk()) {
        auto id=reader->Cur_Micro_Chunk_Id();
        if(id==0 || id==1) reader->Read(id?&out->Flags:&out->Kind,4,nullptr);
        else if(id==2 || id==3) {
            const auto read=reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr);
            auto* upper=static_cast<const game_stl::String*>(Uppercase_Thread_String_UB(&text)); void* plan=FindPlan(upper);
            if(id==2) { out->Current=plan; success=plan?static_cast<std::uint8_t>(success&static_cast<std::uint8_t>(read)):0; }
            else if(!plan) success=0;
            else { Apply_Plan_Priorities_QO(plan,out->Target); AppendList(out->Plans,plan,0x1408182b0); success=static_cast<std::uint8_t>(success&static_cast<std::uint8_t>(read)); }
        } else success=0;
        reader->Close_Micro_Chunk();
    }
    game_stl::Tidy(&text); return success;
}
REIMPL_REPLACE(0x1406bc0e0,leaf::Load_Plan_Micro_Chunks_UE);
std::uint32_t Load_Reference_Chunks_UE(void* self,void* input) {
    auto* out=static_cast<ChunkObject*>(self); auto* reader=static_cast<ChunkReaderClass*>(input); std::uint8_t success=1;
    // Jump tables 0x140664b70 (18 image RVAs) / 0x140664bb8 (15), decoded and checked against all labels.
    auto bits=[&](AnimationBits* array) {
        while(reader->Open_Micro_Chunk()) {
            const auto id=reader->Cur_Micro_Chunk_Id();
            if(id==7) { std::int32_t count=0; success=static_cast<std::uint8_t>(success&static_cast<std::uint8_t>(reader->Read(&count,4,nullptr))); resize_animation_bits(array,count); }
            else if(id==8) { const auto bytes=animation_bits_bytes(array); void* data=animation_bits_data(array); success=static_cast<std::uint8_t>(success&static_cast<std::uint8_t>(reader->Read(data,bytes,nullptr))); }
            else success=0;
            reader->Close_Micro_Chunk();
        }
    };
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0:
            while(reader->Open_Micro_Chunk()) {
                const auto microId=reader->Cur_Micro_Chunk_Id();
                switch(microId) {
                case 1: { std::uint64_t saved=0; success=static_cast<std::uint8_t>(success&static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr))); foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self)); break; }
                case 2: case 3: { auto* ref=microId==2?&out->Reference:&out->OtherReference;
                    success=static_cast<std::uint8_t>(success&static_cast<std::uint8_t>(reader->Read(ref,8,nullptr)));
                    if(*ref) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(ref),*ref,0,0); break; }
                case 4: reader->Read(out->Properties,0x2c,nullptr); break;
                case 13: reader->Read(&out->Flags[0],1,nullptr); break;
                case 14: reader->Read(&out->Flags[1],1,nullptr); break;
                case 15: reader->Read(&out->Flags[2],1,nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            } break;
        case 5: success=static_cast<std::uint8_t>(success&Load_Qword_References_TY(reader,&out->Group18)); break;
        case 6: success=static_cast<std::uint8_t>(success&Load_Qword_References_TY(reader,&out->Group48)); break;
        case 7: success=static_cast<std::uint8_t>(success&Load_Qword_References_TY(reader,out->Group60)); break;
        case 8: success=static_cast<std::uint8_t>(success&Load_Qword_References_TY(reader,out->Group90)); break;
        case 16: success=static_cast<std::uint8_t>(success&Load_Qword_References_TY(reader,&out->Group30)); break;
        case 9: bits(&out->Bits120); break; case 10: bits(&out->Bits140); break; case 11: bits(&out->Bits150); break;
        case 12: bits(&out->Bits170); break; case 17: bits(&out->Bits130); break;
        default: break;
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140664620,leaf::Load_Reference_Chunks_UE);
}

namespace {
struct UIToken { UIToken* Next; std::uint8_t Pad08[8]; std::uint32_t Type,Pad14; game_stl::String Text; std::uint32_t Value; std::uint8_t Flag; };
struct Scrollbar { void** Vtable; std::uint32_t Id,Pad0C; game_stl::String Name; std::uint32_t Kind; std::int32_t Pixels[4]; float Normalized[4]; };
struct UIChildren { std::uint8_t Pad[0xc8]; game_stl::List Children; };
static_assert(offsetof(UIToken,Next)==0);
static_assert(offsetof(UIToken,Type)==0x10);
static_assert(offsetof(UIToken,Text)==0x18);
static_assert(offsetof(UIToken,Value)==0x38);
static_assert(offsetof(UIToken,Flag)==0x3c);
static_assert(offsetof(Scrollbar,Id)==8);
static_assert(offsetof(Scrollbar,Name)==0x10);
static_assert(offsetof(Scrollbar,Kind)==0x30);
static_assert(offsetof(Scrollbar,Pixels)==0x34);
static_assert(offsetof(Scrollbar,Normalized)==0x44);
static_assert(offsetof(UIChildren,Children)==0xc8);
struct ScoredRecord { void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String** Name; double Score; };
static_assert(offsetof(ScoredRecord,Vtable)==0);
static_assert(offsetof(ScoredRecord,Name)==0x18);
static_assert(offsetof(ScoredRecord,Score)==0x20);
void InitStaticString(std::uintptr_t guardAddress,std::uintptr_t stringAddress,std::uintptr_t destructorAddress) {
    auto** tls=reinterpret_cast<ThreadEpoch**>(__readgsqword(0x58)); auto* guard=reimpl::at<std::int32_t>(guardAddress);
    if(*guard>tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {
            auto* text=reimpl::at<game_stl::String>(stringAddress); text->Pointer=nullptr; text->Size=0; text->Capacity=15;
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructorAddress)); reimpl::call<void>(0x140769ff4,guard);
        }
    }
}
}
namespace leaf {
void Parse_Scrollbar_UE(void* self,void* owner,void* input) {
    auto** cursor=static_cast<UIToken**>(input); game_stl::String temporary{}; game_stl::Construct_Empty(&temporary);
    auto assign=[&] { Assign_String_TA(&temporary,(*cursor)->Text.c_str(),(*cursor)->Text.Size); };
    assign(); void* memory=game_stl::Game_New(0x370);
    auto* scroll=memory?static_cast<Scrollbar*>(Construct_Vertical_Scrollbar_UB(memory)):nullptr; scroll->Kind=13;
    *cursor=(*cursor)->Next; assign(); scroll->Id=(*cursor)->Value; Assign_String_TA(&scroll->Name,temporary.c_str(),temporary.Size);
    *cursor=(*cursor)->Next; Parse_Rectangle_TX(self,scroll->Pixels,scroll->Normalized,input,0); assign();
    auto type=(*cursor)->Type;
    if(type-33u<=8) {
        while(type-33u<=8 || type==7) {
            if(type==39 && temporary.Size==8 && std::memcmp(temporary.c_str(),"SBS_VERT",8)==0) scroll->Kind=14;
            *cursor=(*cursor)->Next; assign(); type=(*cursor)->Type;
        }
    }
    AppendList(static_cast<UIChildren*>(owner)->Children,scroll,0x1408182b0); game_stl::Tidy(&temporary);
}
REIMPL_REPLACE(0x1401dea50,leaf::Parse_Scrollbar_UE);
void* Format_Scored_Record_UE(void* self,void* output) {
    auto* record=static_cast<ScoredRecord*>(self);
    InitStaticString(0x140b319b0,0x140b31990,0x1407f3910); auto* number=reimpl::at<game_stl::String>(0x140b31990);
    if(record->Score==(0x1.bc16d6p+59)) Assign_String_TA(number,"Error!",6);
    else if(record->Score==(-0x1.bc16d6p+59)) Assign_String_TA(number,"Invalid target",14);
    else Format_String_UA(number,"%.5f",record->Score);
    InitStaticString(0x140b319d8,0x140b319b8,0x1407f38a0);
    const char* name=(*record->Name)->c_str(); const char* numeric=number->c_str(); game_stl::String local;
    // Signature from 0x1404ddfa2: slot4, rcx self and rdx local string result buffer, full rax string pointer.
    const auto* result=reinterpret_cast<game_stl::String*(*)(void*,void*)>(record->Vtable[4])(self,&local);
    auto* formatted=reimpl::at<game_stl::String>(0x140b319b8);
    Format_String_UA(formatted,"%20s %20s %15s",result->c_str(),name,numeric);
    game_stl::Tidy(&local); Copy_String_Construct(output,formatted); return output;
}
REIMPL_REPLACE(0x1404ddc70,leaf::Format_Scored_Record_UE);
}

#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/gameobject/go_a/go_a.hpp"
namespace {
struct StoryType { std::uint8_t Pad[0x13]; std::uint8_t Hero,Named; std::uint8_t Pad15[0x12]; std::uint8_t Shared; std::uint8_t Pad28[0xd0]; game_stl::String Name; std::uint8_t Pad118[0x8d8]; void* Base; };
struct StoryObject { std::uint8_t Pad[0x298]; StoryType* Type; std::uint8_t Pad2A0[0x10]; StoryObject* Alternate; std::uint8_t Pad2B8[0x7e]; std::uint8_t Player; };
static_assert(offsetof(StoryType,Hero)==0x13);
static_assert(offsetof(StoryType,Named)==0x14);
static_assert(offsetof(StoryType,Shared)==0x27);
static_assert(offsetof(StoryType,Name)==0xf8);
static_assert(offsetof(StoryType,Base)==0x9f0);
static_assert(offsetof(StoryObject,Type)==0x298);
static_assert(offsetof(StoryObject,Alternate)==0x2b0);
static_assert(offsetof(StoryObject,Player)==0x336);
struct RequiredPlayer { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x278]; void** Types; std::int32_t Count; std::uint8_t Pad2D4[0xcc]; void* Pending; };
struct RequiredContext { std::uint8_t Pad[0x98]; RequiredPlayer* Player; };
struct ObjectRegistry { std::uint8_t Pad[0x18]; void* Objects; };
struct RequiredObjectMember { std::uint8_t Pad[0x18]; std::uint8_t Membership; };
static_assert(offsetof(RequiredObjectMember,Membership)==0x18);
struct RequiredNode { std::uint8_t Pad[8]; RequiredNode* Next; std::uint8_t Pad10[8]; void* ObjectMember; };
struct RequiredList { std::uint8_t Pad[8]; RequiredNode Sentinel; };
static_assert(offsetof(RequiredPlayer,Id)==0x4c);
static_assert(offsetof(RequiredPlayer,Types)==0x2c8);
static_assert(offsetof(RequiredPlayer,Count)==0x2d0);
static_assert(offsetof(RequiredPlayer,Pending)==0x3a0);
static_assert(offsetof(RequiredContext,Player)==0x98);
static_assert(offsetof(ObjectRegistry,Objects)==0x18);
static_assert(offsetof(RequiredNode,Next)==8);
static_assert(offsetof(RequiredNode,ObjectMember)==0x18);
static_assert(offsetof(RequiredList,Sentinel)==8);
}
namespace leaf {
void Post_Landed_Story_Events_UE(void* self,void* planet,void* team) {
    auto* location=static_cast<StoryObject*>(planet); auto* unit=static_cast<StoryObject*>(team);
    Log_Format_JL("STORY - LANDED ON %s\015\012",location->Type->Name.c_str());
    auto* selected=unit->Alternate; if(!selected || selected->Player==255) selected=unit;
    Dispatch_Or_Queue_Story_Event_TY(self,2,nullptr,planet,selected);
    game_stl::String planetName; Copy_String_Construct(&planetName,&location->Type->Name);
    auto* type=static_cast<StoryType*>(GameObject_Get_Effective_Type_OV(team));
    if(type->Hero) {
        game_stl::String name; Copy_String_Construct(&name,&type->Name);
        Dispatch_Or_Queue_Story_Event_TY(self,12,nullptr,&name,planet);
        Log_Format_JL("STORY - HERO TEAM %s DEPLOYED ON %s\015\012",name.c_str(),planetName.c_str()); game_stl::Tidy(&name);
    }
    auto* objects=gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(team));
    for(std::int32_t i=0;i<objects->Count();++i) {
        auto* item=reinterpret_cast<StoryObject*>(objects->Vector[i]); auto* itemType=item->Type;
        if(!itemType->Hero && !itemType->Named) continue;
        game_stl::String name; Copy_String_Construct(&name,&itemType->Name);
        Log_Format_JL("STORY - HERO %s DEPLOYED ON %s\015\012",name.c_str(),planetName.c_str());
        Dispatch_Or_Queue_Story_Event_TY(self,12,nullptr,&name,planet); game_stl::Tidy(&name);
    }
    game_stl::Tidy(&planetName);
}
REIMPL_REPLACE(0x140328720,leaf::Post_Landed_Story_Events_UE);
bool Evaluate_Required_Objects_UE(void* self,void* parameters,double* output) {
    auto* context=static_cast<RequiredContext*>(self); if(!context->Player) return false;
     auto* names=(&engine::ai::Perception_Name_Scratch(0x140b3b368));
    if(names->size()) { for(auto* p=names->First;p!=names->Last;++p) game_stl::Tidy(p); names->Last=names->First; }
    Gather_Script_Strings_TX(parameters,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
    if(names->First==names->Last) return false;
    std::uint64_t bits=0; Lookup_Lua_Number_Bits_NL(parameters,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df8>(),&bits);
    double exactValue; std::memcpy(&exactValue,&bits,8); const bool exact=exactValue>0;
     auto* types=(&engine::ai::Perception_Type_Scratch(0x140b3b388));
    if(types->size()) types->Last=types->First;
    for(std::uint32_t i=0;i<names->size();++i) {
        void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&names->First[i]));
        if(type) { if(types->Last==types->End) Insert_Qword_SV(types,types->Last,&type); else *types->Last++=type; }
    }
    std::uint32_t requested=1; Lookup_Lua_Dword_NL(parameters,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df4>(),&requested);
    auto remaining=static_cast<std::int32_t>(requested); *output=0;
    auto list=[&](RequiredPlayer* player) { return static_cast<RequiredList*>(Record72_At_Index_Entry((*engine::modes::Manager_Field<ObjectRegistry*,0x38>())->Objects,player->Id)); };
    auto object=[](RequiredNode* node)->void* { return node->ObjectMember?static_cast<std::uint8_t*>(node->ObjectMember)-offsetof(RequiredObjectMember,Membership):nullptr; };
    auto matches=[&](void* obj,std::uint32_t i) {
        if(types->First[i]==GameObject_Get_Effective_Type_OV(obj)) return true;
        return !exact && types->First[i]==static_cast<StoryType*>(GameObject_Get_Effective_Type_OV(obj))->Base;
    };
    auto* own=list(context->Player);
    for(auto* node=own->Sentinel.Next;node!=&own->Sentinel && remaining>0;node=node->Next) {
        void* obj=object(node); if(!obj) continue;
        for(std::uint32_t i=0;i<types->size();++i) if(matches(obj,i)) { --remaining; break; }
    }
    auto* players=::players::Primary_Field<Vector<void*>>();
    if(remaining!=0) for(std::uint32_t i=0;i<types->size() && remaining>0;++i) {
        if(!static_cast<StoryType*>(types->First[i])->Shared) continue;
        for(std::int32_t j=0;j<static_cast<std::int32_t>(players->size()) && remaining>0;++j) {
            auto* other=static_cast<RequiredPlayer*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(players,j));
            if(!other || other==context->Player || !Flag_Table_Is_Clear_For_Entry(context->Player,other)) continue;
            auto* others=list(other);
            for(auto* node=others->Sentinel.Next;node!=&others->Sentinel && remaining>0;node=node->Next) {
                void* obj=object(node); if(obj && matches(obj,i)) { --remaining; break; }
            }
        }
    }
    auto* player=context->Player;
    for(std::int32_t i=0;i<player->Count && remaining>0;++i) for(std::uint32_t j=0;j<types->size();++j) if(types->First[j]==player->Types[i]) { --remaining; break; }
    if(!exact && player->Pending) for(std::uint32_t i=0;i<types->size() && remaining>0;++i)
        remaining-=reimpl::original<std::int32_t(*)(void*,void*)>(0x1404975b0)(context->Player->Pending,types->First[i]);
    *output=remaining<=0?1.0:0.0; return true;
}
REIMPL_REPLACE(0x1407357d0,leaf::Evaluate_Required_Objects_UE);
}

#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
namespace {
struct WeightedPair { void* Object; float Weight,Chance; };
struct Evaluator { void** Vtable; std::uint8_t Pad[0x20]; };
struct PairBuilder { std::uint8_t Pad[0x1a8]; Evaluator Bonus,Chance,Weight; float BonusChance,BonusWeight; };
struct WeightContext { std::uint8_t Pad[0x7d4]; float Chance,Weight; std::uint8_t Pad7DC[0xc]; struct Entry { std::uint64_t Key; void* Type; }* Types; std::int32_t Count; };
struct WeightData { std::uint8_t Pad[0x130]; std::int32_t Value130; std::uint8_t Pad134[0x14]; std::int32_t Value148; };
struct WeightObject { std::uint8_t Pad[0xb8]; WeightData* Data; std::uint8_t PadC0[0x1d8]; WeightContext* Context; };
struct WeightItem { std::uint8_t Pad[0x868]; float Weight; std::int32_t Kind; std::uint8_t Pad870[0x30]; std::int32_t Mode; std::uint8_t Pad8A4[0x668]; std::uint32_t FlagF0C,FlagF10; };
static_assert(sizeof(WeightedPair)==16);
static_assert(offsetof(WeightedPair,Weight)==8);
static_assert(offsetof(WeightedPair,Chance)==12);
static_assert(sizeof(Evaluator)==0x28);
static_assert(offsetof(PairBuilder,Bonus)==0x1a8);
static_assert(offsetof(PairBuilder,Chance)==0x1d0);
static_assert(offsetof(PairBuilder,Weight)==0x1f8);
static_assert(offsetof(PairBuilder,BonusChance)==0x220);
static_assert(offsetof(PairBuilder,BonusWeight)==0x224);
static_assert(offsetof(WeightContext,Chance)==0x7d4);
static_assert(offsetof(WeightContext,Weight)==0x7d8);
static_assert(offsetof(WeightContext,Types)==0x7e8);
static_assert(offsetof(WeightContext,Count)==0x7f0);
static_assert(offsetof(WeightContext::Entry,Type)==8);
static_assert(sizeof(WeightContext::Entry)==16);
static_assert(offsetof(WeightData,Value130)==0x130);
static_assert(offsetof(WeightData,Value148)==0x148);
static_assert(offsetof(WeightObject,Data)==0xb8);
static_assert(offsetof(WeightObject,Context)==0x298);
static_assert(offsetof(WeightItem,Weight)==0x868);
static_assert(offsetof(WeightItem,Kind)==0x86c);
static_assert(offsetof(WeightItem,Mode)==0x8a0);
static_assert(offsetof(WeightItem,FlagF0C)==0xf0c);
static_assert(offsetof(WeightItem,FlagF10)==0xf10);
struct MovementLists { std::uint8_t Pad[0x30]; std::uint8_t Listener[0x28]; void* Members; void* OtherMembers; };
struct MovementObjects { std::uint8_t Pad[0x78]; Vector<void*> Objects; };
struct MovementObject { void** Vtable; std::uint8_t Pad08[0x10]; std::uint8_t Member[0x20]; std::uint8_t Signal[0x310]; std::uint8_t Owner; };
// MultiLinkedListClass<GameObjectClass>, RTTI at vtable 0x14085b970.
struct MovementList { void** Vtable; void* First; void* Last; void* Field18; void* Field20; void* Field28; std::uint32_t Count,Enabled; std::int32_t Id; std::uint32_t Pad3C; void* Field40; };
static_assert(offsetof(MovementLists,Listener)==0x30);
static_assert(offsetof(MovementLists,Members)==0x58);
static_assert(offsetof(MovementLists,OtherMembers)==0x60);
static_assert(offsetof(MovementObjects,Objects)==0x78);
static_assert(offsetof(MovementObject,Vtable)==0);
static_assert(offsetof(MovementObject,Member)==0x18);
static_assert(offsetof(MovementObject,Signal)==0x38);
static_assert(offsetof(MovementObject,Owner)==0x348);
static_assert(sizeof(MovementList)==0x48);
static_assert(offsetof(MovementList,First)==8);
static_assert(offsetof(MovementList,Last)==0x10);
static_assert(offsetof(MovementList,Field18)==0x18);
static_assert(offsetof(MovementList,Field20)==0x20);
static_assert(offsetof(MovementList,Field28)==0x28);
static_assert(offsetof(MovementList,Count)==0x30);
static_assert(offsetof(MovementList,Enabled)==0x34);
static_assert(offsetof(MovementList,Id)==0x38);
static_assert(offsetof(MovementList,Field40)==0x40);
void* NewMovementList() {
    return engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects);
}
}
namespace leaf {
void Build_Weighted_Pairs_UE(void* self,void* input,void* output,void* object,void* modifiers) {
    auto* builder=static_cast<PairBuilder*>(self); auto* items=static_cast<Vector<void*>*>(input); auto* out=static_cast<Vector<WeightedPair>*>(output);
    if(items->size()>out->capacity()) { if(items->size()>0xfffffffffffffff) Throw_Container_Length_RX(); Reallocate_Pair64_Vector_TZ(out,items->size()); }
    auto* target=static_cast<WeightObject*>(object); if(!target || !target->Data || !modifiers) return;
    auto* data=target->Data;
    // Signatures from 0x140619820/8ce/8ed: slot2, rcx evaluator and xmm1 float; at 8ed rdx holds only vtable scratch.
    auto eval=[](Evaluator& evaluator,float value) { return reinterpret_cast<float(*)(void*,float)>(evaluator.Vtable[2])(&evaluator,value); };
    for(auto** p=items->First;p!=items->Last;++p) {
        auto* item=static_cast<WeightItem*>(*p); if(!item) continue;
        WeightedPair pair; Init_Pair_From_Value_LE_Entry(&pair,reinterpret_cast<std::uint64_t>(item));
        if(out->Last==out->End) Insert_Pair_Record_TK(out,out->Last,&pair);
        else { reimpl::original<void*(*)(void*,const void*)>(0x1404bdf00)(out->Last,&pair); ++out->Last; }
        Clear_Qword_Pair_RV(&pair); auto* context=target->Context; auto* record=out->Last-1;
        float bonusChance=0,bonusWeight=0;
        const auto count=context->Count;
        for(std::int64_t i=0;i<count;++i) if(context->Types[i].Type==item) { bonusChance=builder->BonusChance; bonusWeight=builder->BonusWeight; break; }
        const float itemWeight=item->Weight; const float evaluated=eval(builder->Weight,context->Weight);
        const float factor=Evaluate_Float_Modifiers_NT(modifiers); float weight=((evaluated+bonusWeight)*itemWeight)*factor;
        if(!(weight>0)) weight=0; record->Weight=weight;
        float bonus=0;
        if(item->Kind>0) {
            if(item->FlagF10>0 || (leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(item),0x5c,-1) && item->Mode==1)) bonus=eval(builder->Bonus,static_cast<float>(data->Value148));
            else if(item->Kind>0 && (item->FlagF0C>0 || leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(item),0x5f,-1))) bonus=eval(builder->Bonus,static_cast<float>(data->Value130));
        }
        float chance=((bonus+1.0f)+eval(builder->Chance,target->Context->Chance))+bonusChance;
        if(0>chance) chance=0; else if(1<chance) chance=1; record->Chance=chance;
    }
}
REIMPL_REPLACE(0x140619680,leaf::Build_Weighted_Pairs_UE);
void Setup_Movement_Signals_UE(void* self) {
    void* global=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from 0x14073c709: slot69, rcx only; rax manager.
    void* manager=(*static_cast<void*(***)(void*)>(global))[69](global); if(!manager) return;
    auto* state=static_cast<MovementLists*>(self); state->OtherMembers=NewMovementList(); state->Members=NewMovementList();
    auto* owner=static_cast<MovementObjects*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self)));
    auto attach=[&](MovementObject* obj) {
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),obj->Signal,11,0);
        for(auto key : {9,10,11,16,26}) Attach_Signal_If_Present_QP(statics::Signal_Generator(),obj->Signal,state->Listener,key);
        Attach_Intrusive_Membership_BP(state->Members,obj->Member,1);
    };
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Objects.size());++i) {
        void* temporary; auto* result=static_cast<void**>(Get_Entry_To_Out_Then_Slot0_Entry(owner,&temporary,static_cast<std::uint32_t>(i))); void* entry=*result;
        // Signature from 0x14073c846: slot1, rcx temporary, ignored return.
        if(temporary) (*static_cast<void(***)(void*)>(temporary))[1](temporary);
        if(!entry) continue;
        auto* obj=static_cast<MovementObject*>(::engine::lua::Wrapped_Object_Value<void*>(entry));
        if(!obj || GameObject_Has_Active_Locomotion_PF(obj)) continue;
        if(Can_Move_Object_PU(manager,obj)) attach(obj);
        else if(obj->Owner!=255) {
            // Signature from 0x14073c955: slot2, rcx object, edx=22, rax behavior.
            void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(obj->Vtable[2])(obj,22);
            if(behavior) for(std::int32_t j=0;j<collision::Interface_Member_Count(behavior);++j) {
                auto* child=static_cast<MovementObject*>(collision::Interface_Member_At(behavior,j)); if(child) attach(child);
            }
        }
    }
}
REIMPL_REPLACE(0x14073c6f0,leaf::Setup_Movement_Signals_UE);
}

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
namespace {
struct UIStyle { game_stl::WString Text; void* Probe; std::uint32_t Value; float Color[4],OtherColor[4]; std::uint8_t Flags[2],Pad4E[2]; float Scale; std::uint32_t Kind; };
struct ChildControl { void** Vtable; std::uint32_t Id,Pad0C; game_stl::String Name; std::uint32_t Kind; std::int32_t Pixels[4]; float Rectangle[4]; std::uint8_t Pad54[0x48]; std::int32_t Rows; union { float RowHeight; void* Parent; }; std::uint8_t PadA8[0x28]; ChildControl* Template; ChildControl* Scrollbar; std::uint8_t PadE0[4]; float BorderX,BorderY; };
static_assert(offsetof(UIStyle,Text)==0);
static_assert(offsetof(UIStyle,Probe)==0x20);
static_assert(offsetof(UIStyle,Value)==0x28);
static_assert(offsetof(UIStyle,Color)==0x2c);
static_assert(offsetof(UIStyle,OtherColor)==0x3c);
static_assert(offsetof(UIStyle,Flags)==0x4c);
static_assert(offsetof(UIStyle,Scale)==0x50);
static_assert(offsetof(UIStyle,Kind)==0x54);
static_assert(sizeof(UIStyle)==0x58);
static_assert(offsetof(ChildControl,Vtable)==0);
static_assert(offsetof(ChildControl,Id)==8);
static_assert(offsetof(ChildControl,Name)==0x10);
static_assert(offsetof(ChildControl,Kind)==0x30);
static_assert(offsetof(ChildControl,Pixels)==0x34);
static_assert(offsetof(ChildControl,Rectangle)==0x44);
static_assert(offsetof(ChildControl,Rows)==0x9c);
static_assert(offsetof(ChildControl,RowHeight)==0xa0);
static_assert(offsetof(ChildControl,Parent)==0xa0);
static_assert(offsetof(ChildControl,Template)==0xd0);
static_assert(offsetof(ChildControl,Scrollbar)==0xd8);
static_assert(offsetof(ChildControl,BorderX)==0xe4);
static_assert(offsetof(ChildControl,BorderY)==0xe8);
}
namespace leaf {
void Setup_Child_Scrollbar_UE(void* self,void* owner) {engine::ui::Attach_Listbox(self,owner);}
REIMPL_REPLACE(0x1401cfca0,leaf::Setup_Child_Scrollbar_UE);
}

#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include <cmath>
#include <bit>
namespace {
// alLightSource, RTTI checked for primary and both secondary vtables.
// Checked float constants 0x1408007b4=0.1, 0x1407ffaf8=1; ray normal at 0x140800840={0,0,1,0}.
struct LightCopy {
    void** Vtable; std::uint8_t Pad08[8]; void** Vtable10; std::uint8_t Pad18[8]; void** Vtable20;
    std::uint8_t Pad28[8]; std::uint8_t Flags; std::uint8_t Pad31[0xf]; float Transform[12];
    std::uint8_t Pad70[0x58]; game_stl::String Name; std::uint8_t Enabled,PadE9[3]; std::int32_t Mode;
    std::uint32_t Parameters[12]; void* Shadow; float Size; std::uint32_t Tail[4];
};
struct ShadowCopy { void** Vtable; std::uint8_t Pad08[0xb0]; float Color[4]; std::uint8_t PadC8[0x18]; std::uint32_t Enabled; };
struct LightIntersection { std::uint16_t Flags; std::uint8_t Pad02[2]; float Fraction; std::uint32_t Material; float Normal[3],Position[3]; };
static_assert(offsetof(LightCopy,Vtable)==0);
static_assert(offsetof(LightCopy,Vtable10)==0x10);
static_assert(offsetof(LightCopy,Vtable20)==0x20);
static_assert(offsetof(LightCopy,Flags)==0x30);
static_assert(offsetof(LightCopy,Transform)==0x40);
static_assert(offsetof(LightCopy,Name)==0xc8);
static_assert(offsetof(LightCopy,Enabled)==0xe8);
static_assert(offsetof(LightCopy,Mode)==0xec);
static_assert(offsetof(LightCopy,Parameters)==0xf0);
static_assert(offsetof(LightCopy,Shadow)==0x120);
static_assert(offsetof(LightCopy,Size)==0x128);
static_assert(offsetof(LightCopy,Tail)==0x12c);
static_assert(offsetof(ShadowCopy,Vtable)==0);
static_assert(offsetof(ShadowCopy,Color)==0xb8);
static_assert(offsetof(ShadowCopy,Enabled)==0xe0);
static_assert(offsetof(LightIntersection,Flags)==0);
static_assert(offsetof(LightIntersection,Fraction)==4);
static_assert(offsetof(LightIntersection,Material)==8);
static_assert(offsetof(LightIntersection,Normal)==0xc);
static_assert(offsetof(LightIntersection,Position)==0x18);
static_assert(sizeof(LightIntersection)==0x24);
void* LightTerrain(void* self) {
    void* chain=engine::graphics::Find_Renderable_Scene_As<>(self);
    return chain?engine::graphics::Scene_Root<void*>(chain):nullptr;
}
}
namespace leaf {
void* Copy_Light_Source_UE(void* self,const void* source) {
 return engine::graphics::Copy_Light(self,source);
}
}

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
namespace {
struct TransferQueue { std::uint8_t Pad[0x18]; std::int32_t Count; };
struct TransferPeer { std::int32_t Mode; std::uint8_t Pad04[0xc]; const char* Name; std::uint8_t Pad18[8]; TransferQueue* Queue; std::uint8_t Pad28[0x18]; std::uint32_t Address; std::uint16_t Port; };
struct FileTransfer { TransferPeer* Peer; void* Link; std::uint32_t Remaining,Compressed,Uncompressed,Pad1C; std::uint8_t* Outgoing; std::uint8_t* Incoming; std::uint32_t Index; std::uint8_t Send,Receive,Error,Pad37; game_stl::String Path; std::uint8_t File[0x88]; game_stl::String OverrideName,OverrideDirectory; };
static_assert(offsetof(TransferQueue,Count)==0x18);
static_assert(offsetof(TransferPeer,Mode)==0);
static_assert(offsetof(TransferPeer,Name)==0x10);
static_assert(offsetof(TransferPeer,Queue)==0x20);
static_assert(offsetof(TransferPeer,Address)==0x40);
static_assert(offsetof(FileTransfer,Peer)==0);
static_assert(offsetof(FileTransfer,Link)==8);
static_assert(offsetof(FileTransfer,Remaining)==0x10);
static_assert(offsetof(FileTransfer,Compressed)==0x14);
static_assert(offsetof(FileTransfer,Uncompressed)==0x18);
static_assert(offsetof(FileTransfer,Outgoing)==0x20);
static_assert(offsetof(FileTransfer,Incoming)==0x28);
static_assert(offsetof(FileTransfer,Index)==0x30);
static_assert(offsetof(FileTransfer,Send)==0x34);
static_assert(offsetof(FileTransfer,Receive)==0x35);
static_assert(offsetof(FileTransfer,Error)==0x36);
static_assert(offsetof(FileTransfer,Path)==0x38);
static_assert(offsetof(FileTransfer,File)==0x58);
static_assert(offsetof(FileTransfer,OverrideName)==0xe0);
static_assert(offsetof(FileTransfer,OverrideDirectory)==0x100);
std::uint8_t* TransferAllocate(std::uint64_t size) { return reimpl::call<std::uint8_t*>(0x140769c9c,size); }
BitStreamClass* PopTransfer(TransferPeer* peer,void* header) { return reinterpret_cast<BitStreamClass*>(leaf::Pop_Connection_Reliable_Value(peer,header)); }
bool TransferHeader(void* header,BitStreamClass* stream) { return net::Consume_Packet_Filter(header,stream); }
void ReleaseTransfer(void* packet) { net::Return_Packet(net::Primary_Packet_Pool(),packet); }
const char* TransferAddress(TransferPeer* peer) { return reimpl::original<char*(*)(const void*)>(0x140202430)(&peer->Address); }
}
namespace leaf {
void Service_File_Transfer_UE(void* self) {
    auto* state=static_cast<FileTransfer*>(self); if(!state->Peer || state->Peer->Mode!=4) return;
    void* header=net::Packet_Filter(net::PacketFilterId::FileTransfer); auto* file=reinterpret_cast<FileClass*>(state->File);
    if(state->Send) {
        const std::uint32_t payload=0x490u-net::kPacketHeaderBytes;
        auto* buffer=TransferAllocate(static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(payload))));
        if(state->Remaining) for(;;) {
            auto* peer=state->Peer;
            if(peer->Queue && peer->Queue->Count>=10) break;
            if(state->Link && reimpl::original<bool(*)(void*,std::uint32_t)>(0x14023c420)(state->Link,0x494)) break;
            const auto bytes=state->Remaining<payload?state->Remaining:payload;
            const auto offset=static_cast<std::int32_t>(payload*state->Index);
            std::memmove(buffer,state->Outgoing+offset,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(bytes))));
            auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));
            packet->Reset(); // BitStreamClass slot0, rdx at 0x14022f05c is vtable scratch.
            net::Write_Packet_Filter(header,packet);
            packet->Write_Bit_Block(buffer,static_cast<std::int32_t>(bytes*8));
            const char* address=TransferAddress(state->Peer);
            Debug_Printf("File Transfer: Sending chunk %d to %s (%s)\012",state->Index,state->Peer->Name,address);
            std::uint8_t blocked=0; leaf::Query_Connection_Reliable(state->Peer,packet,&blocked);
            state->Remaining-=bytes; ++state->Index;
            if(state->Remaining>state->Compressed || !state->Remaining || blocked) break;
        }
        game_stl::Game_Delete(buffer,0);
        if(!state->Remaining) { game_stl::Game_Delete(state->Outgoing,1); state->Outgoing=nullptr; }
    }
    if(!state->Receive) return;
    if(!state->Path.Size) {
        auto* packet=PopTransfer(state->Peer,header);
        if(packet) {
            if(TransferHeader(header,packet)) {
                state->Uncompressed=packet->Read_Bits(32); state->Compressed=packet->Read_Bits(32);
                if(packet->Read_String(*reinterpret_cast<std::string*>(&state->Path)) && state->Path.Size) {
                    state->Remaining=state->Compressed; char name[272],extension[272];
                    foundation::Split_Path(state->Path.c_str(),static_cast<char*>(nullptr),static_cast<char*>(nullptr),name,extension);
                    if(state->OverrideName.Size) Assign_String_UA(&state->Path,&state->OverrideName);
                    else {
                        if(state->OverrideDirectory.Size) {
                            Assign_String_UA(&state->Path,&state->OverrideDirectory);
                            const auto last=static_cast<std::int32_t>(state->Path.Size)-1;
                            if(state->Path.c_str()[last]!='\\') Append_String_TY(&state->Path,"\\",1);
                        }
                        // With no overrides the original appends the basename and extension to the complete incoming path.
                        Append_String_TY(&state->Path,name,std::strlen(name)); Append_String_TY(&state->Path,extension,std::strlen(extension));
                    }
                    Debug_Printf("FileTransferClass::Service -- Creating file %s\012",state->Path.c_str());
                    // FileClass virtual slots3 Open_String, 6 Write, 4 Close; exact signatures from the shared header.
                    if(!file->Open_String(*reinterpret_cast<std::string*>(&state->Path),1,false,false)) {
                        Debug_Printf("FileTransferClass::Service -- Error opening file %s\012",state->Path.c_str());
                        if(state->Path.Size==0x7fffffffffffffff) Throw_Vector_Too_Long_RW();
                        game_stl::String alternative{}; alternative.Size=state->Path.Size+1; alternative.Capacity=15;
                        if(alternative.Size>15) {
                            auto capacity=alternative.Size|15; if(capacity>0x7fffffffffffffff) capacity=0x7fffffffffffffff;
                            if(capacity<22) capacity=22; alternative.Capacity=capacity;
                            alternative.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
                        }
                        auto* text=const_cast<char*>(alternative.c_str()); std::memmove(text,state->Path.c_str(),static_cast<std::size_t>(state->Path.Size));
                        text[state->Path.Size]='_'; text[alternative.Size]=0;
                        if(!file->Open_String(*reinterpret_cast<std::string*>(&alternative),1,false,false)) {
                            Debug_Printf("FileTransferClass::Service -- Error opening file %s\012",alternative.c_str()); state->Error=1;
                        } else state->Incoming=TransferAllocate(state->Compressed);
                        game_stl::Tidy(&alternative);
                    } else if(!state->Incoming) state->Incoming=TransferAllocate(state->Compressed);
                }
            }
            ReleaseTransfer(packet);
        }
    }
    if(state->Error || !state->Path.Size) return;
    const std::uint32_t payload=0x490u-net::kPacketHeaderBytes;
    auto* buffer=TransferAllocate(static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(payload))));
    auto* packet=PopTransfer(state->Peer,header);
    while(packet) {
        if(TransferHeader(header,packet)) {
            const auto bytes=payload<state->Remaining?payload:state->Remaining;
            packet->Read_Bit_Block(buffer,static_cast<std::int32_t>(bytes*8));
            std::memmove(state->Incoming+static_cast<std::int32_t>(payload*state->Index),buffer,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(bytes))));
            const char* address=TransferAddress(state->Peer); Debug_Printf("File Transfer: Received chunk %d from %s (%s)\012",state->Index,state->Peer->Name,address);
            ++state->Index; ReleaseTransfer(packet); state->Remaining-=bytes;
            if(!state->Remaining || state->Remaining>state->Compressed) {
                auto* data=TransferAllocate(state->Uncompressed*2u); std::uint32_t capacity=state->Uncompressed*2u;
                const auto result=reimpl::call<std::int32_t>(0x1407a1570,data,&capacity,state->Incoming,state->Compressed);
                if(!result) file->Write(data,state->Uncompressed);
                game_stl::Game_Delete(data,0); game_stl::Game_Delete(state->Incoming,0); state->Incoming=nullptr; file->Close(); break;
            }
        }
        packet=PopTransfer(state->Peer,nullptr);
    }
    game_stl::Game_Delete(buffer,0);
}
REIMPL_REPLACE(0x14022ef80,leaf::Service_File_Transfer_UE);
}
