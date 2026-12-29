#include "game/ai/perception_tokens.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/ai/execution_path.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/light_source.hpp"
// Recovery group om. Layout evidence and virtual signatures are from the
// assigned routines and the implementations cited at each dispatch.
#include "core/hook.hpp"
#include "game/behaviors/planet_query.hpp"
#include "game/leaf/leaf_om/leaf_api_om.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <emmintrin.h>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// alLightSource: 14014ba30 resets its three base vptrs and destroys Name/Volume.
struct Light {
    void* VTable; std::uint8_t Pad08[8]; void* MemberVTable;
    std::uint8_t Pad18[8]; void* CullVTable; std::uint8_t Pad28[0xa0];
    game_stl::String Name; std::uint8_t Pade8[0x38]; void* Volume;
};
FIELD(Light,VTable,0); FIELD(Light,MemberVTable,0x10); FIELD(Light,CullVTable,0x20);
FIELD(Light,Name,0xc8); FIELD(Light,Volume,0x120);
// alRenderable's intrusive list interface is at +10; CullObjectClass at +20.
struct Renderable {
    void* VTable; std::uint8_t Pad08[8]; std::uint8_t Member[0x10];
    void* CullVTable; std::uint8_t Pad28[8]; std::uint8_t Flags[4]; std::uint32_t Mask;
};
FIELD(Renderable,VTable,0); FIELD(Renderable,Member,0x10); FIELD(Renderable,CullVTable,0x20);
FIELD(Renderable,Flags,0x30); FIELD(Renderable,Mask,0x34);
struct RenderLink { void* Unused; RenderLink* Next; void* Unused10; void* Member; };
FIELD(RenderLink,Next,8); FIELD(RenderLink,Member,0x18);
struct Scene {
    std::uint8_t Pad[0x228]; RenderLink Sentinel; std::uint8_t Pad248[0x28];
    void* FirstPartition; void* SecondPartition;
};
FIELD(Scene,Sentinel,0x228); FIELD(Scene,FirstPartition,0x270); FIELD(Scene,SecondPartition,0x278);
// Render context: camera frusta occupy +f4 and +1fc in the first pointed object.
struct RenderCamera { std::uint8_t Pad[0xf4]; std::uint8_t FirstFrustum[0x108]; std::uint8_t SecondFrustum[0x108]; };
FIELD(RenderCamera,FirstFrustum,0xf4); FIELD(RenderCamera,SecondFrustum,0x1fc);
struct RenderContext { RenderCamera* Camera; std::uint8_t Pad08[0x14]; std::uint32_t Mask; };
FIELD(RenderContext,Camera,0); FIELD(RenderContext,Mask,0x1c);
struct PrimitiveVector { void* VTable; void* Data; std::uint32_t Capacity; std::int32_t Count; };
static_assert(sizeof(PrimitiveVector)==0x18);
struct Scene2d { void* VTable; std::uint8_t Pad08[8]; PrimitiveVector Lists[6]; void* Camera; };
FIELD(Scene2d,VTable,0); FIELD(Scene2d,Lists,0x10); FIELD(Scene2d,Camera,0xa0);
// GameObjectClass interface table index bytes, as read by 1403ffe50/1405adec0.
struct Object {
    std::uint8_t Pad[0x335]; std::int8_t Planet; std::uint8_t Pad336[5];
    std::int8_t Render; std::uint8_t Pad33c[0xc]; std::int8_t Transport;
};
FIELD(Object,Planet,0x335); FIELD(Object,Render,0x33b); FIELD(Object,Transport,0x348);
struct OwnerValue { std::uint8_t Pad[4]; std::int32_t First; std::uint8_t Pad08[4]; std::int32_t Second; };
FIELD(OwnerValue,First,4); FIELD(OwnerValue,Second,0xc);
struct Player { std::uint8_t Pad[0x4c]; std::int32_t Value; };
FIELD(Player,Value,0x4c);
struct Diagnostics {
    std::uint8_t Pad[0x18]; std::uint8_t NodesById[0x40]; game_stl::Vector<void*> Nodes;
    std::uint8_t Pad70[0x10]; game_stl::String Text; std::uint8_t Pada0[8]; void* Root;
};
FIELD(Diagnostics,NodesById,0x18); FIELD(Diagnostics,Nodes,0x58); FIELD(Diagnostics,Text,0x80); FIELD(Diagnostics,Root,0xa8);
// AI execution owner links from 140524c10; mode selector is +34.
struct Link { std::uint8_t Pad[0x28]; void* Value; };
FIELD(Link,Value,0x28);
struct ExecutionMode { std::uint8_t Pad[0x28]; Link* State; std::uint8_t Pad30[4]; std::int32_t Kind; };
FIELD(ExecutionMode,State,0x28); FIELD(ExecutionMode,Kind,0x34);
struct Execution { std::uint8_t Pad[0x28]; ExecutionMode* Mode; std::uint8_t Pad30[0x18]; void* Finder; };
FIELD(Execution,Mode,0x28); FIELD(Execution,Finder,0x48);
struct GalacticFinder { std::uint8_t Pad[0xa8]; std::uint32_t Cost; };
FIELD(GalacticFinder,Cost,0xa8);
struct PathRecord { void* Node; std::uint32_t Weight; std::uint32_t Padding; };
static_assert(sizeof(PathRecord)==0x10);
struct Finder { void* VTable; PathRecord* First; PathRecord* Last; };
FIELD(Finder,First,8); FIELD(Finder,Last,0x10);
struct Retreat { std::uint8_t Pad[0x38]; void** Objects; std::int32_t Count; };
FIELD(Retreat,Objects,0x38); FIELD(Retreat,Count,0x40);
struct Behavior { std::uint8_t Pad[0x28]; void* Owner; };
FIELD(Behavior,Owner,0x28);
struct Evaluator { std::uint8_t Pad[0x98]; void* Object; };
FIELD(Evaluator,Object,0x98);
struct Mode { std::uint8_t Pad[0x10]; std::int32_t Tick; };
FIELD(Mode,Tick,0x10);
struct Perception { std::uint8_t Pad[0xd0]; std::uint8_t Identity[0x10]; game_stl::Vector<void*> Targets; };
FIELD(Perception,Identity,0xd0); FIELD(Perception,Targets,0xe0);
struct Region { std::uint8_t Pad[0x18]; std::int32_t Token; float Position[3]; std::uint8_t Pad28[8]; void* Reachability; };
FIELD(Region,Token,0x18); FIELD(Region,Position,0x1c); FIELD(Region,Reachability,0x30);
#undef FIELD
// GameObjectClass/IRootClass slot 2: 140395ac0 reads only (this,int32), returns RAX.
void* Query(void* object, std::int32_t id) {
    return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id);
}
// RefCountClass slot 1, 1401f92c0: this only, EAX refcount result.
void Release(void* object) { Slot<std::uint32_t(*)(void*)>(object,1)(object); }
Renderable* Render_Object(RenderLink* node) {
    return node->Member ? reinterpret_cast<Renderable*>(static_cast<std::uint8_t*>(node->Member)-offsetof(Renderable,Member)) : nullptr;
}
}
namespace leaf {
void* alLightSource_Delete_OM(void* self, std::uint32_t flags) {
 return engine::graphics::Delete_Light(self,flags);
}
std::uint32_t alSimpleScene_Cast_Ray_OM(void* self,void* query) {return engine::graphics::Cast_Simple_Scene_Ray(self,query);}
std::uintptr_t alSimpleScene_Render_OM(void* self,void* context) {return engine::graphics::Queue_Simple_Scene(self,context);}

bool Is_Unowned_Planet_OM(void* self) {
    if(!self || static_cast<Object*>(self)->Planet==-1) return false;
    if(static_cast<OwnerValue*>(Get_Cached_Owner_Value_KR(self))->First!=engine::planets::Current_Filter.Owner) return false;
    if(static_cast<OwnerValue*>(Get_Cached_Owner_Value_KR(self))->Second!=engine::planets::Current_Filter.Owner) return false;
    void* planet=Query(self,3); if(!planet) return false;
    auto* player=static_cast<Player*>(Planetary_Find_Owner_NF(planet));
    return !player || player->Value==engine::planets::Current_Filter.Owner;
}
REIMPL_REPLACE(0x1403ffe50,leaf::Is_Unowned_Planet_OM);
void* AIDiagnosticsManagerClass_Delete_OM(void* self, std::uint32_t flags) {return engine::ai::Delete_Diagnostics_Manager(self,flags);}
REIMPL_REPLACE(0x1404757a0,leaf::AIDiagnosticsManagerClass_Delete_OM);
std::uintptr_t Ensure_Execution_Pathfinder_OM(void* self) {
    auto* owner=static_cast<Execution*>(self); if(owner->Finder) return 0;
    auto* mode=owner->Mode; const std::int32_t kind=mode->Kind;
    if(kind!=0 && kind!=1) return reinterpret_cast<std::uintptr_t>(mode);
    void* finder=game_stl::Game_New(kind==0?0xb0:0xa8);
    if(finder) {
        if(kind==1) std::memset(finder,0,0xa8);
        Construct_Execution_Path_Finder_KN(finder);
        if(kind==0) static_cast<GalacticFinder*>(finder)->Cost=0;
        if(kind==0) engine::ai::Install_Galactic_Execution_Path_Table(finder);
        else engine::ai::Install_Land_Execution_Path_Table(finder);
    }
    owner->Finder=finder; if(!finder) return 0;
    if(kind==1) Slot<void(*)(void*,void*)>(finder,1)(finder,owner->Mode->State->Value);
    else Slot<void*(*)(void*,void*)>(finder,1)(finder,owner->Mode->State->Value);
    auto* paths=static_cast<Finder*>(owner->Finder);
    const auto count=static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(paths->Last)-reinterpret_cast<std::uintptr_t>(paths->First))>>4;
    if(kind==0) engine::ai::Build_Initial_Galactic_Paths(paths);
    else Build_Execution_Paths_NI(paths);
    // 140691456..461 return the count when nonpositive. For positive initial
    // count, 140691602 writes 4*count in RAX and no later instruction changes it.
    return static_cast<std::uintptr_t>(static_cast<std::int32_t>(count)>0 ? static_cast<std::int64_t>(static_cast<std::int32_t>(count))*4 : count);
}
REIMPL_REPLACE(0x140524c10,leaf::Ensure_Execution_Pathfinder_OM);
std::uintptr_t SpaceRetreatCoordinatorClass_Clear_OM(void* self) {
    auto* retreat=static_cast<Retreat*>(self); void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 69: Land 1403b8070, Space 1404d77d0,
    // Galactic/base 14017d070. All this-only, pointer/zero RAX.
    void* coordinators=Slot<void*(*)(void*)>(mode,69)(mode);
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(coordinators);
    for(std::int32_t i=0;i<retreat->Count;++i) {
        void* object=retreat->Objects[i]; if(!object) continue;
        if(coordinators) result=Remove_Object_From_Coordinators_NM(coordinators,object);
        void* locomotor=Query(object,1); result=reinterpret_cast<std::uintptr_t>(locomotor);
        if(locomotor) {
            // LocomotorBehaviorClass slot 40: 14042c920, 1405ad320,
            // 1405cb420, 140625410, 14062c970, 14062fad0, 140639a50,
            // 14063c210, 140640f40 all read (this,int32 flag); fleet
            // 14001fa90 reads nothing. All return through RAX, never XMM0;
            // mixed RAX return preserved under rule 5.
            result=Slot<std::uintptr_t(*)(void*,std::int32_t)>(locomotor,40)(locomotor,0);
        }
    }
    return result;
}
REIMPL_REPLACE(0x140534b20,leaf::SpaceRetreatCoordinatorClass_Clear_OM);
std::uintptr_t LandTeamContainerLocomotorBehaviorClass_Set_Target_OM(void* self, void* target) {
    auto* behavior=static_cast<Behavior*>(self); if(!behavior->Owner || !target) return 0;
    void* team=Query(behavior->Owner,0x16); if(!team) return 0;
    const auto count=static_cast<std::uint32_t>(collision::Interface_Member_Count(team));
    std::uintptr_t result=count; if(!count) return result;
    auto* object=static_cast<Object*>(target);
    if(object->Transport!=-1 && static_cast<Object*>(behavior->Owner)->Render!=-1) {
        void* transport=Query(behavior->Owner,9); result=reinterpret_cast<std::uintptr_t>(transport);
        if(transport) {
            void* resolved=Resolve_Transport_Target_NY(transport,target); result=reinterpret_cast<std::uintptr_t>(resolved);
            if(resolved) target=resolved;
        }
    }
    for(std::uint32_t i=0;i<count;++i) {
        void* member=collision::Interface_Member_At(team,static_cast<std::int32_t>(i));
        result=reinterpret_cast<std::uintptr_t>(member); if(!member) continue;
        void* locomotor=Query(member,1); result=reinterpret_cast<std::uintptr_t>(locomotor);
        if(locomotor) {
            // LocomotorBehaviorClass slot 93, 14042d7b0 and this override
            // 1405adec0: (this,GameObjectClass*), mixed integer RAX (rule 5).
            result=Slot<std::uintptr_t(*)(void*,void*)>(locomotor,93)(locomotor,target);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1405adec0,leaf::LandTeamContainerLocomotorBehaviorClass_Set_Target_OM);
bool Evaluate_Planet_Owner_Count_OM(void* self, void* context, double* output) {
    auto* evaluator=static_cast<Evaluator*>(self); if(!evaluator->Object) return false;
    std::uint64_t bits=0x3ff0000000000000;
    Lookup_Lua_Number_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df0>(),&bits);
    double number; std::memcpy(&number,&bits,8);
    const std::int32_t required=_mm_cvttsd_si32(_mm_set_sd(number+0.5));
    if(required<=0) return false;
    void* planet=Query(evaluator->Object,3);
    const auto count=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8,0x148>(planet,evaluator->Object));
    *output=count<required?0.0:1.0; return true;
}
REIMPL_REPLACE(0x14065c820,leaf::Evaluate_Planet_Owner_Count_OM);
std::uint8_t LandPerceptionSystemClass_Save_OM(void* self, void* output, std::uint8_t flag) {
    auto* system=static_cast<Perception*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t result=static_cast<std::uint8_t>(AIPerceptionSystemClass_Save_NO(self,output,flag));
    result&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x20000));
    result&=static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    void* identity=self?system->Identity:nullptr;
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
    result&=static_cast<std::uint8_t>(writer->Write(&identity,8,nullptr));
    result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    result&=static_cast<std::uint8_t>(writer->Begin_Chunk(3));
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<system->Targets.size();++i) {
        void* target=system->Targets.First[i];
        // TacticalUnit/RegionAITargetLocationClass, created by 140724b90 /
        // 140725310 in the matching loaders 1406b93a0/1406ba730.
        // Slot 6 = 1406021a0 (unit) / 14017d070 (region), this-only pointer.
        void* object=Slot<void*(*)(void*)>(target,6)(target);
        result&=static_cast<std::uint8_t>(writer->Begin_Chunk(object?4:5));
        target=system->Targets.First[i];
        // Slot 11 = 1407250a0 / 140725750: this,writer, optional byte
        // (both implementations ignore the flag), AL success.
        result&=Slot<std::uint8_t(*)(void*,void*,std::uint8_t)>(target,11)(target,output,flag);
        result&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1406b9840,leaf::LandPerceptionSystemClass_Save_OM);
std::uint32_t TacticalRegionAITargetLocationClass_Save_OM(void* self, void* output) {
    auto* target=static_cast<Region*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t result=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
    void* identity=self;
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
    result&=static_cast<std::uint8_t>(writer->Write(&identity,8,nullptr));
    result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2));
    game_stl::String text;
    // EnumConversionClass<PerceptionTokenType> slot 5, 1401dc0c0:
    // (this,String* result,int32 value) -> result, declared in shared header.
    auto* tokens=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    auto* name=tokens->Enum_To_String(&text,target->Token);
    result&=static_cast<std::uint8_t>(writer->Write_String(name->c_str(),nullptr));
    if(text.Capacity>=0x10) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
    result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
    result&=static_cast<std::uint8_t>(writer->Write(target->Position,12,nullptr));
    result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    if(target->Reachability) {
        result&=static_cast<std::uint8_t>(writer->Begin_Chunk(4));
        result&=static_cast<std::uint8_t>(Save_Animation_Collections_OL(target->Reachability,writer));
        result&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return result;
}
REIMPL_REPLACE(0x140725750,leaf::TacticalRegionAITargetLocationClass_Save_OM);
bool Evaluate_Object_Timer_OM(void* self, void* context, double* output) {
    auto* evaluator=static_cast<Evaluator*>(self); if(!evaluator->Object) return false;
    std::uint64_t bits=0; Lookup_Lua_Number_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43f50>(),&bits);
    double duration; std::memcpy(&duration,&bits,8);
    const double rate=static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    *output=0.0;
    const auto frames=_mm_cvttsd_si32(_mm_set_sd(rate*duration));
    void* behavior=Query(evaluator->Object,0x3e);
    if(behavior) {
        // Recovered private routine in leaf_di: this-only, EAX signed timer/-1.
        const auto timer=reimpl::original<std::int32_t(*)(void*)>(0x14058bb40)(behavior);
        const auto limit=static_cast<std::int32_t>(static_cast<std::uint32_t>(timer)+static_cast<std::uint32_t>(frames));
        if(timer!=-1 && (*engine::modes::Manager_Field<Mode*,0x38>())->Tick<=limit) *output=1.0;
    }
    return true;
}
REIMPL_REPLACE(0x140733730,leaf::Evaluate_Object_Timer_OM);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c820(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Owner_Count_OM(self,context,const_cast<double*>(output)))!=0;}
}
