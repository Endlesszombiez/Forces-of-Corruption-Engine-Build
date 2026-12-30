#include "game/ai/player_restore.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include <exception>
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/signals/generator.hpp"
#include "game/signals/registry.hpp"
#include "game/signals/map_resources.hpp"
#include "perceptual_evaluator.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
namespace {
struct GeneratorView { void* VTable; std::uint8_t Active,Unwritten09[3]; std::int32_t DispatchDepth; void* Signals; };
struct DiagnosticsView { void* VTable; void* Field08; void* Field10; void* Field18; std::uint8_t Flag20,Unwritten21[7]; };
struct EvaluatorMapView {
    std::uint8_t Flag,Unwritten01[3]; float LoadFactor;
    foundation::IdentityNode* Head; std::uint64_t Count;
    foundation::IdentityBucket* Begin; foundation::IdentityBucket* End; foundation::IdentityBucket* Capacity;
    std::uint64_t Mask,BucketCount;
};
struct EvaluatorView { GeneratorView Generator; DiagnosticsView Diagnostics; EvaluatorMapView Records; void* Context; };
static_assert(sizeof(GeneratorView)==0x18 && offsetof(GeneratorView,Signals)==0x10);
static_assert(sizeof(DiagnosticsView)==0x28 && offsetof(DiagnosticsView,Flag20)==0x20);
static_assert(sizeof(EvaluatorMapView)==0x40 && offsetof(EvaluatorMapView,Begin)==0x18);
static_assert(sizeof(EvaluatorView)==0x88 && offsetof(EvaluatorView,Diagnostics)==0x18 && offsetof(EvaluatorView,Records)==0x40 && offsetof(EvaluatorView,Context)==0x80);
}
namespace game {
void* Construct_Signal_Generator(void* self) {
    return engine::signals::Construct_Generator(self);
}
REIMPL_REPLACE(0x140240610,Construct_Signal_Generator);
void Destroy_Signal_Generator(void* self) {
    engine::signals::Destroy_Generator(self);
}
REIMPL_REPLACE(0x140240640,Destroy_Signal_Generator);
void* Construct_Perceptual_Evaluator(void* self) {
    auto* object=static_cast<EvaluatorView*>(self);
    Construct_Signal_Generator(self);leaf::Construct_AIDiagnostics_Object21(&object->Diagnostics);
    engine::ai::Install_Base_Evaluator_Tables(self);
    object->Records={};object->Context=nullptr;
    try{foundation::Initialize_Identity_Map(reinterpret_cast<foundation::IdentityMap*>(&object->Records));}
    catch(...){Destroy_Signal_Generator(self);throw;}
    return self;
}
REIMPL_REPLACE(0x14064c900,Construct_Perceptual_Evaluator);
void Destroy_Perceptual_Evaluator_Contents(void* self) {
    auto* object=static_cast<EvaluatorView*>(self);engine::ai::Install_Base_Evaluator_Tables(self);
    std::exception_ptr failure;auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
    auto* head=object->Records.Head;
    if(head){for(auto* node=head->next;node!=head;node=node->next){void* value=reinterpret_cast<void*>(node->value);node->value=0;
        if(value && !engine::ai::Player_Restore::Borrowed(value))
            protect([&]{(*static_cast<void*(***)(void*,std::uint32_t)>(value))[0](value,1);});
    }foundation::Destroy_Identity_Map(reinterpret_cast<foundation::IdentityMap*>(&object->Records));}
    auto& d=object->Diagnostics;engine::ai::Install_Diagnostics_Table(&d);
    // Membership removal must not initialize GUI/font state during teardown.
    if(auto* manager=engine::ai::Peek_Diagnostics_Manager())protect([&]{leaf::Remove_Diagnostics_Node_VX(manager,&d);});
    if(void* node=d.Field10){d.Field10=nullptr;protect([&]{(*static_cast<void*(***)(void*,std::uint32_t)>(node))[1](node,1);});}
    if(void* scene=d.Field18){d.Field18=nullptr;protect([&]{(*static_cast<void*(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(scene))[1](scene,0,0,0);});}
    protect([&]{engine::signals::Destroy_Owner_Generator(self,*static_cast<void**>(self),+[](void* p,bool remove){engine::ai::Delete_Base_Evaluator(p,remove?1u:0u);});});
    if(failure)std::rethrow_exception(failure);
}
void Destroy_Perceptual_Evaluator(void* self){engine::ai::Delete_Base_Evaluator(self,0);}
REIMPL_REPLACE(0x14064c9a0,Destroy_Perceptual_Evaluator);
}
