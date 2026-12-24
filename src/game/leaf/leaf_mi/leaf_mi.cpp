#include "game/leaf/leaf_ee/leaf_api_ee.hpp"
#include "game/lua/script/markup_status.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/progressbar.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/terrain_decal.hpp"
#include "game/render/terrain_decal_loading.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <new>
#include <immintrin.h>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*reinterpret_cast<Fn* const*>(object))[index];
}
using DeleteFn = void* (*)(void*, std::uint32_t);
using ReleaseFn = std::uint32_t (*)(void*);
// Layout evidence: 0x14014f6b0 reads these fields as microchunks.
struct SavedProperties {
    std::uint8_t Pad00[0x98]; std::uint64_t Reference;
    std::uint32_t Kind; float Position[3]; std::uint32_t Flags;
    std::uint8_t PadB4[0x150-0xb4]; float Scale;
    std::uint32_t Value154; std::uint32_t Value158;
    std::uint8_t Pad15c[4]; std::uint32_t Value160;
    std::uint8_t Pad164[0x21c-0x164]; std::uint32_t Value21c;
    std::uint32_t Value220; std::uint8_t Flag224;
};
static_assert(offsetof(SavedProperties, Reference)==0x98);
static_assert(offsetof(SavedProperties, Kind)==0xa0);
static_assert(offsetof(SavedProperties, Position)==0xa4);
static_assert(offsetof(SavedProperties, Flags)==0xb0);
static_assert(offsetof(SavedProperties, Scale)==0x150);
static_assert(offsetof(SavedProperties, Value154)==0x154);
static_assert(offsetof(SavedProperties, Value158)==0x158);
static_assert(offsetof(SavedProperties, Value160)==0x160);
static_assert(offsetof(SavedProperties, Value21c)==0x21c);
static_assert(offsetof(SavedProperties, Value220)==0x220);
static_assert(offsetof(SavedProperties, Flag224)==0x224);
// Tagged bound, original name unknown; switch in 0x1401a59e0.
struct TaggedBound { std::uint32_t Kind; float Minimum[3]; float Maximum[3];
    float CubeRadius; float Radius; float Unused24; float CylinderRadius;
    float Unused2c; float CylinderHeight; float Unused34; float Extent[3]; };
static_assert(offsetof(TaggedBound, Kind)==0);
static_assert(offsetof(TaggedBound, Minimum)==4);
static_assert(offsetof(TaggedBound, Maximum)==0x10);
static_assert(offsetof(TaggedBound, CubeRadius)==0x1c);
static_assert(offsetof(TaggedBound, Radius)==0x20);
static_assert(offsetof(TaggedBound, CylinderRadius)==0x28);
static_assert(offsetof(TaggedBound, CylinderHeight)==0x30);
static_assert(offsetof(TaggedBound, Extent)==0x38);
// TextureRectClass: constructor 0x140260490, deleting destructor 0x1401cb4a0.
struct TextureRect { void* VTable; std::uint8_t Rest[0x88]; };
static_assert(sizeof(TextureRect)==0x90);
static_assert(offsetof(TextureRect,VTable)==0);
// GUIGadgetProgressbarClass, constructor 0x1401f2250.
struct Progressbar { std::uint8_t Pad00[0xa0]; TextureRect Background; TextureRect Fill;
    TextureRect* First; TextureRect* Last; };
static_assert(offsetof(Progressbar,Background)==0xa0);
static_assert(offsetof(Progressbar,Fill)==0x130);
static_assert(offsetof(Progressbar,First)==0x1c0);
static_assert(offsetof(Progressbar,Last)==0x1c8);
// AITargetPerceptionNodeClass: primary AIDiagnosticsNode, SignalListener at +8.
struct TargetNode { void* VTable; std::uint8_t Listener[0x20]; game_stl::Vector<void*> Entries; };
static_assert(offsetof(TargetNode,VTable)==0);
static_assert(offsetof(TargetNode,Listener)==8);
static_assert(offsetof(TargetNode,Entries)==0x28);
// AIProposedSetNodeClass: diagnostics children vector at +0x18.
struct ProposedNode { void* VTable; std::uint8_t Pad08[0x10]; game_stl::Vector<void*> Children; };
static_assert(offsetof(ProposedNode,VTable)==0);
static_assert(offsetof(ProposedNode,Children)==0x18);
// HeroClashManagerClass, list entries are HeroClashInterface* (0x14056c790).
struct ClashLink { ClashLink* Next; ClashLink* Prev; void* Clash; };
static_assert(offsetof(ClashLink,Next)==0);
static_assert(offsetof(ClashLink,Prev)==8);
static_assert(offsetof(ClashLink,Clash)==0x10);
struct ClashManager { void* VTable; ClashLink* Head; std::uint64_t Size; };
static_assert(offsetof(ClashManager,VTable)==0);
static_assert(offsetof(ClashManager,Head)==8);
static_assert(offsetof(ClashManager,Size)==0x10);
// AITargetLocationWrapper, +0x28 SignalListener identity, +0x38 refcounted target.
struct LocationWrapper { std::uint8_t Pad00[0x28]; std::uint8_t Listener[0x10];
    void* Target; void* Context; };
static_assert(offsetof(LocationWrapper,Listener)==0x28);
static_assert(offsetof(LocationWrapper,Target)==0x38);
static_assert(offsetof(LocationWrapper,Context)==0x40);
// MarkupBlockStatus (0x14069c930); targets have a double markup at +0x80.
struct MarkupTarget { std::uint8_t Pad00[0x80]; double Markup; };
static_assert(offsetof(MarkupTarget,Markup)==0x80);
struct MarkupStatus { std::uint8_t Pad00[0x28]; void* Reference;
    std::uint8_t Listener[0x10]; float Amount; std::uint8_t Pad44[4];
    game_stl::Vector<MarkupTarget*> Targets; };
static_assert(offsetof(MarkupStatus,Reference)==0x28);
static_assert(offsetof(MarkupStatus,Listener)==0x30);
static_assert(offsetof(MarkupStatus,Amount)==0x40);
static_assert(offsetof(MarkupStatus,Targets)==0x48);
// LandBomberLocomotorBehaviorClass's GameObject and type fields (0x140645a70).
struct BomberType { std::uint8_t Pad00[0x1e8]; float PredictionFrames; };
static_assert(offsetof(BomberType,PredictionFrames)==0x1e8);
struct BomberObject { std::uint8_t Pad00[0x50]; std::int32_t Id;
    std::uint8_t Pad54[0x78-0x54]; float Position[3]; float Angles[3];
    std::uint8_t Pad90[0x18]; BomberType* Type; };
static_assert(offsetof(BomberObject,Id)==0x50);
static_assert(offsetof(BomberObject,Position)==0x78);
static_assert(offsetof(BomberObject,Angles)==0x84);
static_assert(offsetof(BomberObject,Type)==0xa8);
struct BomberBehavior { std::uint8_t Pad00[0x28]; BomberObject* Object; };
static_assert(offsetof(BomberBehavior,Object)==0x28);
// GameObjectTypeClass flags needed by EliminateHeroAbilityClass.
struct HeroType { std::uint8_t Pad00[0x13]; std::uint8_t Flag13; std::uint8_t Flag14; };
static_assert(offsetof(HeroType,Flag13)==0x13);
static_assert(offsetof(HeroType,Flag14)==0x14);
struct HeroObject { std::uint8_t Pad00[0x58]; std::int32_t OwnerId;
    std::uint8_t Pad5c[0x298-0x5c]; HeroType* Type;
    std::uint8_t Pad2a0[0x335-0x2a0]; std::uint8_t Marker; };
static_assert(offsetof(HeroObject,OwnerId)==0x58);
static_assert(offsetof(HeroObject,Type)==0x298);
static_assert(offsetof(HeroObject,Marker)==0x335);
}
namespace leaf {
bool Load_Properties_MI(void* self, void* reader) {return engine::graphics::Load_Terrain_Decal_Properties(*static_cast<engine::graphics::Terrain_Decal*>(self),*static_cast<ChunkReaderClass*>(reader));}
REIMPL_REPLACE(0x14014f6b0, leaf::Load_Properties_MI);

float Bound_Radius_MI(const void* self) {
    const auto* s=static_cast<const TaggedBound*>(self);
    switch(s->Kind) {
    case 1: {
        float a[3];
        for(unsigned i=0;i<3;++i) a[i]=std::fabs(std::fabs(s->Minimum[i])>std::fabs(s->Maximum[i]) ? s->Minimum[i] : s->Maximum[i]);
        return std::sqrt((a[0]*a[0]+a[1]*a[1])+a[2]*a[2]);
    }
    case 2: { float v=s->CubeRadius*s->CubeRadius; return std::sqrt((v+v)+v); }
    case 3: return s->Radius;
    case 4: case 5: return std::sqrt(s->CylinderHeight*s->CylinderHeight+s->CylinderRadius*s->CylinderRadius);
    default: return std::sqrt((s->Extent[0]*s->Extent[0]+s->Extent[1]*s->Extent[1])+s->Extent[2]*s->Extent[2]);
    }
}
REIMPL_REPLACE(0x1401a59e0, leaf::Bound_Radius_MI);

void* GUIGadgetProgressbarClass_Clear_MI(void* self){return engine::ui::Clear_Progressbar(self);}
REIMPL_REPLACE(0x1401f2d40, leaf::GUIGadgetProgressbarClass_Clear_MI);

// Native Miles file callbacks: game/audio/miles_files.cpp.




std::uint32_t AITargetLocationWrapper_Load_MI(void* self, void* context, void* reader) {
    auto* s=static_cast<LocationWrapper*>(self); auto* r=static_cast<ChunkReaderClass*>(reader);
    std::uint8_t ok=1;
    while(r->Open_Micro_Chunk()) {
        switch(r->Cur_Micro_Chunk_Id()) {
        case 0: {
            // RefCountClass slot 1 Release, 0x1401f92c0, no flags parameter.
            if(s->Target) { Slot<ReleaseFn>(s->Target,1)(s->Target); s->Target=nullptr; }
            const bool read=r->Read(&s->Target,8,nullptr);
            if(s->Target) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(&s->Target),0x10,reinterpret_cast<std::uint64_t>(s->Target),0,0);
            ok &= static_cast<std::uint8_t>(read); break;
        }
        case 1: {
            std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(r->Read(&saved,8,nullptr));
            foundation::register_saved_identity(saved,self ? reinterpret_cast<std::uint64_t>(&s->Listener) : 0); break;
        }
        default: ok=0; break;
        }
        r->Close_Micro_Chunk();
    }
    s->Context=context;
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x14060df90)),self);
    return ok;
}
REIMPL_REPLACE(0x14060e760, leaf::AITargetLocationWrapper_Load_MI);

void* MarkupBlockStatus_Delete_MI(void* self,std::uint32_t flags){return engine::lua::Delete_Markup_Status(self,flags);}

REIMPL_REPLACE(0x14069c930, leaf::MarkupBlockStatus_Delete_MI);

void* LandBomberLocomotorBehaviorClass_Get_Angles_MI(void* self, void* output) {
    auto* s=static_cast<BomberBehavior*>(self); auto* out=static_cast<float*>(output);
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 71: land 0x1403b8080, space 0x1403b8070, galactic 0x14017d070; pointer/null.
    void* predictor=Slot<void*(*)(void*)>(mode,71)(mode);
    auto copy=[&] { auto* o=s->Object; out[0]=o->Angles[0];out[1]=o->Angles[1];out[2]=o->Angles[2];return output; };
    if(!predictor) return copy();
    auto* object=s->Object;
    const auto frames=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(object->Type->PredictionFrames)))+*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    float predicted[3];
    if(!reimpl::original<bool(*)(void*,std::int32_t,std::int32_t,void*)>(0x140538830)(predictor,object->Id,static_cast<std::int32_t>(frames),predicted)) return copy();
    object=s->Object;
    float position[3]={object->Position[0],object->Position[1],object->Position[2]};
    if(position[0]==predicted[0] && position[1]==predicted[1] && position[2]==predicted[2]) return copy();
    float angles[3]; Direction_To_Euler_BV(angles,position,predicted);
    const float first=s->Object->Angles[0]; out[1]=angles[1];out[2]=angles[2];out[0]=first;
    return output;
}
REIMPL_REPLACE(0x140645a70, leaf::LandBomberLocomotorBehaviorClass_Get_Angles_MI);

bool EliminateHeroAbilityClass_Can_Target_MI(void*, void* source, void* target) {
    if(!source || !target) return false;
    auto* a=static_cast<HeroObject*>(source); auto* b=static_cast<HeroObject*>(target);
    auto* goa=static_cast<GameObjectClass*>(source);auto* gob=static_cast<GameObjectClass*>(target);
    if(gameobject::Has_Type_Flags_13_14(gob)) {
        void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),a->OwnerId);
        if(Child_Id_Lookup_Then_Flag_Clear(target,owner,0)==true) return false;
        auto* chain=gameobject::Find_Chain_Object_With_Marker(goa);
        if(chain!=gameobject::Find_Chain_Object_With_Marker(gob)) return false;
        return !a->Type->Flag14 || !b->Type->Flag13;
    }
    if(b->Marker==0xff) return false;
    // GameObjectClass/IRootClass slot 2 Get_Interface, 0x140395ac0.
    if(!Slot<void*(*)(void*,std::int32_t)>(target,2)(target,3)) return false;
    if(gameobject::Find_Chain_Object_With_Marker(goa)!=gob) return false;
    void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),a->OwnerId);
    return Child_Id_Lookup_Then_Flag_Clear(target,owner,0);
}
REIMPL_REPLACE(0x1406f8d10, leaf::EliminateHeroAbilityClass_Can_Target_MI);
} // namespace leaf

namespace {
// Production queue listing used by 0x1404d3630 (original owner name unknown).
struct ProductionType { std::uint8_t Pad00[0x9f0]; void* Parent; };
static_assert(offsetof(ProductionType,Parent)==0x9f0);
struct ProductionLink { ProductionLink* Next; void* Prev; std::int32_t ObjectId;
    std::uint8_t Pad14[12]; ProductionType* Type; std::int32_t Kind; };
static_assert(offsetof(ProductionLink,Next)==0);
static_assert(offsetof(ProductionLink,ObjectId)==0x10);
static_assert(offsetof(ProductionLink,Type)==0x20);
static_assert(offsetof(ProductionLink,Kind)==0x28);
struct ProductionOwner { std::uint8_t Pad00[0xe8]; ProductionLink* Head; };
static_assert(offsetof(ProductionOwner,Head)==0xe8);
struct ActiveMode { std::uint8_t Pad00[0x18]; void* Registry; };
static_assert(offsetof(ActiveMode,Registry)==0x18);
struct TypedObject { std::uint8_t Pad00[0x298]; void* Type; };
static_assert(offsetof(TypedObject,Type)==0x298);
// SpaceModeClass FOW fields, read by 0x1404d8de0.
struct SceneOwner { std::uint8_t Pad00[0x40]; void* Scene; };
static_assert(offsetof(SceneOwner,Scene)==0x40);
struct FowRecord { void* Current; std::uint8_t Pad08[8]; void* Previous;
    std::uint8_t Pad18[12]; std::uint32_t Width; std::int32_t Height;
    std::uint8_t Pad2c[0x20]; std::int32_t UpdateRate; };
static_assert(offsetof(FowRecord,Current)==0);
static_assert(offsetof(FowRecord,Previous)==0x10);
static_assert(offsetof(FowRecord,Width)==0x24);
static_assert(offsetof(FowRecord,Height)==0x28);
static_assert(offsetof(FowRecord,UpdateRate)==0x4c);
struct FowFlags { std::uint8_t Pad00[0x30]; std::uint8_t Flags; };
static_assert(offsetof(FowFlags,Flags)==0x30);
struct SpaceMode { std::uint8_t Pad00[0x90]; SceneOwner* Scene;
    std::uint8_t Pad98[0x100]; FowRecord** Records; void* Fow;
    std::uint8_t Pad1a8[0x124]; std::uint8_t UseSampler; };
static_assert(offsetof(SpaceMode,Scene)==0x90);
static_assert(offsetof(SpaceMode,Records)==0x198);
static_assert(offsetof(SpaceMode,Fow)==0x1a0);
static_assert(offsetof(SpaceMode,UseSampler)==0x2cc);
struct SpaceSampler { const void* VTable; void* Mode; std::int32_t PlayerIndex; };
struct SpaceSamplerTable {std::uint32_t(*Sample)(void*,void*);};
const SpaceSamplerTable space_sampler_table{leaf_ee::SpaceReinforceFOWSampler_Helper_Result_Or_FF};
static_assert(offsetof(SpaceSampler,VTable)==0);
static_assert(offsetof(SpaceSampler,Mode)==8);
static_assert(offsetof(SpaceSampler,PlayerIndex)==0x10);
// PerceptualEvaluatorClass's map node and bucket layout from 0x14064d890.
struct EvaluationNode { EvaluationNode* Next; EvaluationNode* Prev; std::int32_t Key;
    std::uint8_t Pad14[4]; void* Evaluator; };
static_assert(offsetof(EvaluationNode,Prev)==8);
static_assert(offsetof(EvaluationNode,Key)==0x10);
static_assert(offsetof(EvaluationNode,Evaluator)==0x18);
struct EvaluationBucket { EvaluationNode* First; EvaluationNode* Last; };
static_assert(sizeof(EvaluationBucket)==0x10);
struct Evaluator { std::uint8_t Pad00[0x48]; EvaluationNode* End;
    std::uint8_t Pad50[8]; EvaluationBucket* Buckets;
    std::uint8_t Pad60[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Evaluator,End)==0x48);
static_assert(offsetof(Evaluator,Buckets)==0x58);
static_assert(offsetof(Evaluator,Mask)==0x70);
struct EvaluationContext { std::uint8_t Pad00[0x60]; std::int32_t* Current;
    std::int32_t* End; void* ParentEvaluator; };
static_assert(offsetof(EvaluationContext,Current)==0x60);
static_assert(offsetof(EvaluationContext,End)==0x68);
static_assert(offsetof(EvaluationContext,ParentEvaluator)==0x70);
std::int32_t Hash_Key(std::int32_t key) {
    std::uint32_t x=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    const auto hi=static_cast<std::uint32_t>((std::uint64_t{x}*0x69c16bdU)>>32);
    const auto q=(((x-hi)>>1)+hi)>>16;
    const std::uint32_t value=(x-q*0x1f31dU)*0x41a7U-q*0xb14U;
    return static_cast<std::int32_t>(value&0x80000000U ? value+0x7fffffffU : value);
}
}
namespace leaf {
std::int32_t Count_Production_Types_MI(void* self, void* type, std::int32_t kind) {
    auto* s=static_cast<ProductionOwner*>(self); std::int32_t count=0;
    for(auto* n=s->Head->Next;n!=s->Head;n=n->Next) {
        auto* entry=n->Type;
        if(type && entry && entry!=type && entry->Parent!=type) continue;
        if(entry) { if(kind==-1 || kind==n->Kind) ++count; continue; }
        auto* mode=*engine::modes::Manager_Field<ActiveMode*,0x38>();
        void* object=::collision::Find_Object_By_Id(mode->Registry,static_cast<std::uint32_t>(n->ObjectId));
        if(!object) continue;
        // GameObjectClass slot 2 Get_Interface, 0x140395ac0; id 0x29 is production.
        void* production=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,0x29);
        if(!production) continue;
        if(kind==-1 || kind==2) {
            auto* found=static_cast<TypedObject*>(gameobject::Tactical_Build_Reference(production,object));
            if(found && found->Type==type) ++count;
        }
        if(kind==-1 || kind==1) {
            auto* found=static_cast<TypedObject*>(gameobject::Tactical_Object_Reference(production,object));
            if(found && found->Type==type) ++count;
        }
    }
    return count;
}
REIMPL_REPLACE(0x1404d3630, leaf::Count_Production_Types_MI);

std::uintptr_t SpaceModeClass_Update_Fog_MI(void* self) {
    auto* s=static_cast<SpaceMode*>(self);
    if(s->Fow) {
        if(engine::graphics::Fog_Of_War_Rendering()) {
            auto* flags=static_cast<FowFlags*>(leaf::Get_Fog_Record_ACH(s->Fow));
            flags->Flags &= 0xfe;
            leaf::Set_Fog_Sub_104_Reset_100_Entry(s->Fow,*engine::config::Game_Constants_Field<float,0x11bc>(),0.0f);
            auto* owners=::players::Primary_Field<void>();
            const auto index=reimpl::original<std::int32_t(*)(void*)>(0x140294a70)(owners);
            void* scene=s->Scene->Scene;
            auto* record=s->Records[index];
            const auto width=record->Width;const auto height=record->Height;
            void* current=record->Current;void* previous=record->Previous;
            SpaceSampler sampler{&space_sampler_table,self,reimpl::original<std::int32_t(*)(void*)>(0x140294a70)(owners)};
            const bool use=*engine::config::Game_Constants_Field<std::uint8_t,0x11d4>() ? s->UseSampler!=0 : reimpl::original<bool(*)(void*)>(0x1402f9c30)(engine::ui::Command_Bar_At<void,0x140b27f60>());
            record=s->Records[index];
            const float rate=static_cast<float>(record->UpdateRate)/16.0f; // 0x1408526bc
            const auto gap=reimpl::original<std::int32_t(*)(void*)>(0x1404c0dc0)(record);
            if(use) reimpl::original<void(*)(void*,void*,std::uint32_t,std::int32_t,void*,void*,std::int32_t,std::uint32_t,float,void*)>(0x1407db250)(s->Fow,scene,width,height,current,previous,gap,3,rate,&sampler);
            else reimpl::original<void(*)(void*,void*,std::uint32_t,std::int32_t,void*,void*,std::int32_t,std::uint32_t,float)>(0x1407db070)(s->Fow,scene,width,height,current,previous,gap,0,rate);
        } else {
            auto* flags=static_cast<FowFlags*>(leaf::Get_Fog_Record_ACH(s->Fow)); flags->Flags |= 1;
        }
    }
    // SpaceModeClass and LandModeClass slot 88, 0x140365a80 (rax passthrough).
    return Slot<std::uintptr_t(*)(void*)>(self,88)(self);
}
REIMPL_REPLACE(0x1404d8de0, leaf::SpaceModeClass_Update_Fog_MI);

std::uintptr_t PerceptualEvaluatorClass_Evaluate_MI(void* self, void* context, void* result) {
    auto* s=static_cast<Evaluator*>(self);auto* c=static_cast<EvaluationContext*>(context);
    auto* current=c->Current;
    if(current==c->End || *current==-1) return 0;
    const auto key=*current;
    const auto& bucket=s->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Key(key)))&s->Mask];
    auto* node=bucket.Last;
    if(node==s->End) return 0;
    while(node->Key>key) { if(node==bucket.First) return 0; node=node->Prev; }
    if(node->Key<key) return 0;
    if(!node) node=s->End;
    if(node==s->End || !node->Evaluator) return 0;
    c->ParentEvaluator=self;c->Current=current+1;
    // PerceptualEvaluatorClass primary slot 1: 0x14064d890, 0x14064d740,
    // 0x14064f3e0, 0x140652040, 0x14065abc0, 0x14065a980, 0x14065aa20,
    // 0x1406dee80, 0x1406df800 all take (this, context, output), rax/al result.
    return Slot<std::uintptr_t(*)(void*,void*,void*)>(node->Evaluator,1)(node->Evaluator,context,result);
}
REIMPL_REPLACE(0x14064d890, leaf::PerceptualEvaluatorClass_Evaluate_MI);
}

namespace {
// ModelClass from Shell constructor 0x140349570 -> 0x14025ec10 -> 0x140263a20.
struct ShellFlags { std::uint8_t Pad00[0x3e1]; std::uint8_t TransformFlags; std::uint8_t VisibilityFlags; };
static_assert(offsetof(ShellFlags,TransformFlags)==0x3e1);
static_assert(offsetof(ShellFlags,VisibilityFlags)==0x3e2);
struct ShellModel { std::uint8_t Pad00[0x48]; void* Hierarchy; };
static_assert(offsetof(ShellModel,Hierarchy)==0x48);
struct Shell { std::uint8_t Pad00[0x80]; ShellFlags* Owner;
    std::uint8_t Pad88[0x40]; ShellModel* Model; std::uint8_t Hidden; };
static_assert(offsetof(Shell,Owner)==0x80);
static_assert(offsetof(Shell,Model)==0xc8);
static_assert(offsetof(Shell,Hidden)==0xd0);
// PlanetForcePerceptualEvaluatorClass parent bound by 0x1406dcb70 and
// invoked through EvaluationContext.ParentEvaluator by 0x14064d990.
struct ForceObject { std::uint8_t Pad00[0xb8]; void* Force; };
static_assert(offsetof(ForceObject,Force)==0xb8);
struct ForceEvaluator { std::uint8_t Pad00[0x98]; ForceObject* Object; };
static_assert(offsetof(ForceEvaluator,Object)==0x98);
struct PerceptionState { std::uint8_t Pad00[0x50]; void* Player; };
static_assert(offsetof(PerceptionState,Player)==0x50);
struct ForceContext { std::uint8_t Pad00[0x58]; PerceptionState* State; };
static_assert(offsetof(ForceContext,State)==0x58);
struct Force { std::uint8_t Pad00[0x158]; TypedObject** Objects; std::int32_t Count; };
static_assert(offsetof(Force,Objects)==0x158);
static_assert(offsetof(Force,Count)==0x160);
}
namespace leaf {
std::uintptr_t ShellComponentClass_Update_Transform_MI(void* self, const float* translation, const float* scale) {
    auto* s=static_cast<Shell*>(self); auto* model=s->Model;
    if(!model) return 0;
    float x=0,y=0,sx=1,sy=1;
    if(auto* owner=s->Owner) {
        if(owner->TransformFlags&0x20) x=translation[0];
        if(owner->TransformFlags&0x40) y=translation[1];
        if(owner->TransformFlags&0x80) sx=scale[0];
        if(owner->VisibilityFlags&1) sy=scale[1];
    }
    const float tx=std::floor(x)+0.5f;
    const float ty=std::floor(y)+0.5f;
    const float zero=0.0f;
    float transform[12]={sx,sy*zero,0,tx,sx*zero,sy,0,ty,sx*zero,sy*zero,1,0};
    // ModelClass slot 5 (0x140265fb0) forwards (this, matrix) to its hierarchy.
    Slot<std::uintptr_t(*)(void*,const float*)>(model,5)(model,transform);
    std::uint8_t visible=0;
    if(!s->Hidden) visible=s->Owner ? static_cast<std::uint8_t>((s->Owner->VisibilityFlags>>1)&1) : 1;
    auto* current=s->Model;
    // 0x140264670 loads +0x48 into rax and preserves it to ret, although its
    // existing replacement is declared void. Preserve that original return here.
    void* hierarchy=current->Hierarchy;
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(current)),visible);
    return reinterpret_cast<std::uintptr_t>(hierarchy);
}
REIMPL_REPLACE(0x140353730, leaf::ShellComponentClass_Update_Transform_MI);

void* AITargetPerceptionNodeClass_Delete_MI(void* self, std::uint32_t flags) {
    auto* s=static_cast<TargetNode*>(self);
    reimpl::use_original_vtable(s,0x1408796e8);reimpl::use_original_vtable(s->Listener,0x140879718);
    // 0x1404dbca0 constructs AIGoalTargetPerceptionFunctionNodeClass entries;
    // its slot 1 is deleting destructor 0x1404db060, (this, flags)->this.
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Entries.Last-s->Entries.First);++i)
        if(auto* item=s->Entries.First[i]) Slot<DeleteFn>(item,1)(item,1);
    if(s->Entries.First) game_stl::Free_Storage(&s->Entries);
    reimpl::use_original_vtable(s->Listener,0x140857a30);
    reimpl::original<void(*)(void*)>(0x14020a820)(s->Listener);
    reimpl::use_original_vtable(s,0x1408736f8);
    if(flags&1) reimpl::call<void>(0x140769c94,self,std::size_t{0x40});
    return self;
}
REIMPL_REPLACE(0x1404db2a0, leaf::AITargetPerceptionNodeClass_Delete_MI);

void* AIProposedSetNodeClass_Delete_MI(void* self, std::uint32_t flags) {
    auto* s=static_cast<ProposedNode*>(self);reimpl::use_original_vtable(s,0x1408bf610);
    // 0x1406c8290 creates each child with 0x1405f64f0 (AIDiagnosticsClass).
    // Slot 0 is deleting destructor 0x1405f65a0, (this, flags)->this.
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Children.Last-s->Children.First);++i)
        if(auto* item=s->Children.First[i]) Slot<DeleteFn>(item,0)(item,1);
    s->Children.Last=s->Children.First;
    if(s->Children.First) game_stl::Free_Storage(&s->Children);
    reimpl::use_original_vtable(s,0x1408736f8);
    if(flags&1) reimpl::call<void>(0x140769c94,self,std::size_t{0x30});
    return self;
}
REIMPL_REPLACE(0x1406c7d80, leaf::AIProposedSetNodeClass_Delete_MI);

bool Sum_Planet_Force_Value_MI(void* self, void* context, double* result) {
    auto* s=static_cast<ForceEvaluator*>(self);
    if(!s->Object) return false;
    *result=0;
    // The callback binds the parent evaluator through context+0x70 in
    // 0x14064d990. PlanetEnemyForce/PlanetFriendlyForce primary slot 11
    // (0x1406de1f0/0x1406de210) takes (this, object, player), al/rax result.
    auto* player=static_cast<ForceContext*>(context)->State->Player;
    const auto value=Slot<std::uintptr_t(*)(void*,void*,void*)>(self,11)(self,s->Object,player);
    if(static_cast<std::uint8_t>(value)==0) return true;
    auto* force=static_cast<Force*>(s->Object->Force);
    if(!force) return false;
    for(std::int32_t i=0;i<force->Count;++i) {
        if(auto* object=force->Objects[i]) {
            float value1=reimpl::original<float(*)(void*)>(0x140370e60)(object->Type);
            *result=static_cast<double>(value1)+*result;
        }
    }
    float value2=reimpl::original<float(*)(void*,std::uint64_t)>(0x1404b8000)(force,~std::uint64_t{0});
    *result=static_cast<double>(value2)+*result;
    return true;
}
REIMPL_REPLACE(0x1406d9470, leaf::Sum_Planet_Force_Value_MI);
}

namespace {
// ProductionDataPackClass constructor 0x140559680: two 0x18-byte vectors.
struct ConstructionVector { void* VTable; void** Items; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(sizeof(ConstructionVector)==0x18);
static_assert(offsetof(ConstructionVector,Items)==8);
static_assert(offsetof(ConstructionVector,Count)==0x10);
static_assert(offsetof(ConstructionVector,CapacityFlags)==0x14);
struct ProductionData { void* VTable; ConstructionVector Queues[2]; };
static_assert(offsetof(ProductionData,Queues)==8);
struct ProductionObject { std::uint8_t Pad00[0xd0]; ProductionData* Data; };
static_assert(offsetof(ProductionObject,Data)==0xd0);
// CollisionClass map built by 0x1405049e0; node value is a vector of IDs.
struct CollisionNode { CollisionNode* Next; CollisionNode* Prev;
    std::int32_t Key; std::uint8_t Pad14[4]; game_stl::Vector<std::uint32_t> Ids; };
static_assert(offsetof(CollisionNode,Prev)==8);
static_assert(offsetof(CollisionNode,Key)==0x10);
static_assert(offsetof(CollisionNode,Ids)==0x18);
struct CollisionBucket { CollisionNode* First; CollisionNode* Last; };
static_assert(sizeof(CollisionBucket)==0x10);
struct CollisionSystem { std::uint8_t Pad00[0x80]; CollisionNode* End;
    std::uint8_t Pad88[8]; CollisionBucket* Buckets;
    std::uint8_t Pad98[0x10]; std::uint64_t Mask; };
static_assert(offsetof(CollisionSystem,End)==0x80);
static_assert(offsetof(CollisionSystem,Buckets)==0x90);
static_assert(offsetof(CollisionSystem,Mask)==0xa8);
struct CollisionKeyObject { std::uint8_t Pad00[0x50]; std::int32_t Id; };
static_assert(offsetof(CollisionKeyObject,Id)==0x50);
}
namespace leaf {
void ProductionBehaviorClass_Clear_Queues_MI(void*, void* object) {
    auto* data=static_cast<ProductionObject*>(object)->Data;
    for(unsigned q=0;q<2;++q) {
        auto* v=&data->Queues[q];
        auto count=v->Count;
        while(count!=0) {
            const auto index=count-1;
            // ObjectUnderConstructionClass slot 1 deleting destructor 0x1403ffee0.
            if(void* item=v->Items[index]) Slot<DeleteFn>(item,1)(item,1);
            if(index>=0 && index<v->Count) {
                const auto remaining=v->Count-index-1;
                if(remaining!=0) {
                    if(v->CapacityFlags&0x80000000U) {
                        foundation::Move_Bytes(v->Items+index,v->Items+count,static_cast<std::size_t>(static_cast<std::int64_t>(remaining)*8));
                    } else if(remaining>0) {
                        // Source starts at old count, not at the newly read count.
                        for(std::int32_t i=0;i<remaining;++i) v->Items[index+i]=v->Items[count+i];
                    }
                }
                --v->Count;
            }
            count=v->Count;
        }
    }
}
REIMPL_REPLACE(0x140403240, leaf::ProductionBehaviorClass_Clear_Queues_MI);

bool Has_Moving_Collision_MI(void* self, void* object) {
    if(!object) return false;
    auto* s=static_cast<CollisionSystem*>(self); const auto key=static_cast<CollisionKeyObject*>(object)->Id;
    const auto& bucket=s->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Key(key)))&s->Mask];
    auto* node=bucket.Last;
    if(node==s->End) return false;
    while(node->Key>key) { if(node==bucket.First) return false;node=node->Prev; }
    if(node->Key<key) return false;
    if(!node) node=s->End;
    if(node==s->End) return false;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(node->Ids.Last-node->Ids.First);++i) {
        void* collision=Find_Int_Keyed_Value_JM(self,node->Ids.First[i]);
        if(!collision) continue;
        // CollisionClass primary slot 9: moving/moving 0x14001fc30 (4),
        // moving/stopped 0x14018ced0 (3), stopped/stopped 0x14018cec0 (2),
        // terrain 0x14018ceb0 (1), base 0x14017d070 (0), all uint32(this).
        if(Slot<std::uint32_t(*)(void*)>(collision,9)(collision)!=4) continue;
        if(reimpl::original<bool(*)(void*,void*)>(0x140680de0)(collision,object)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x140509210, leaf::Has_Moving_Collision_MI);
}

namespace engine::ai {
bool Planet_Callback_6d9470(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Sum_Planet_Force_Value_MI(self,context,const_cast<double*>(output)))!=0;}
}
