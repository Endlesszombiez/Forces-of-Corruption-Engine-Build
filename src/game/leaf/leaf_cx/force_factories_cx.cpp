#include "game/ai/galactic_evaluators.hpp"
#include "game/ai/force_evaluator.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include <memory>
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
namespace {
struct ForceEvaluatorCX {void* Primary;std::uint8_t Gap8[0x10];void* Secondary;std::uint8_t Gap20[0x68];void* Listener;std::uint8_t Gap90[0x18];void* ObjectsVtable;void* Objects;std::uint64_t CountCapacity;};
struct LookupEvaluatorCX {void* Primary;std::uint8_t Gap8[0x10];void* Secondary;std::uint8_t Gap20[0x68];std::int32_t Index;std::uint8_t Unwritten8c[4];std::string Name;};
struct GameForceEvaluatorCX {void* Primary;std::uint8_t Gap8[0x10];void* Secondary;std::uint8_t Gap20[0x68];std::int32_t First,Second;};
static_assert(sizeof(ForceEvaluatorCX)==0xc0 && offsetof(ForceEvaluatorCX,Listener)==0x88 && offsetof(ForceEvaluatorCX,ObjectsVtable)==0xa8);
static_assert(sizeof(LookupEvaluatorCX)==0xb0 && offsetof(LookupEvaluatorCX,Index)==0x88 && offsetof(LookupEvaluatorCX,Name)==0x90);
static_assert(sizeof(GameForceEvaluatorCX)==0x90 && offsetof(GameForceEvaluatorCX,First)==0x88);
template<bool Friendly>void* NewPlanetForceCX(void* object) {
    auto* self=static_cast<ForceEvaluatorCX*>(game_stl::Game_New(0xc0));if(!self)return nullptr;
    engine::ai::Construct_Force_Evaluator_Header(self,object,Friendly);
    leaf::Register_Planet_Force_Evaluators_ZP(self);return self;
}
LookupEvaluatorCX* NewLookupEvaluatorCX() {
    auto* self=static_cast<LookupEvaluatorCX*>(engine::ai::New_Root_Lookup_Evaluator());
    // Native clears only the low SSO qword; preserve the upper storage bytes.
    std::uint64_t untouched;std::memcpy(&untouched,reinterpret_cast<std::uint8_t*>(&self->Name)+8,8);
    new (&self->Name) std::string;std::memcpy(reinterpret_cast<std::uint8_t*>(&self->Name)+8,&untouched,8);
    std::memset(&self->Name,0,8);return self;
}
}
namespace leaf {
void* Create_Planet_Enemy_Force_Evaluator_CX(void* object) {return NewPlanetForceCX<false>(object);}
REIMPL_REPLACE(0x1406d8e60,Create_Planet_Enemy_Force_Evaluator_CX);
void* Create_Planet_Friendly_Force_Evaluator_CX(void* object) {return NewPlanetForceCX<true>(object);}
REIMPL_REPLACE(0x1406d8ef0,Create_Planet_Friendly_Force_Evaluator_CX);
void* Create_Root_Lookup_By_Name_CX(const std::string* name) {
    auto* self=NewLookupEvaluatorCX();
    auto release=[](LookupEvaluatorCX* p){engine::ai::Delete_Root_Lookup_Evaluator(p,1);};
    std::unique_ptr<LookupEvaluatorCX,decltype(release)> pending(self,release);
    // Native continues through lookup even after a null allocation.
    auto* destination=&self->Name;if(destination!=name)destination->assign(name->data(),name->size());
    auto* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));auto** table=*static_cast<void***>(registry);
    reinterpret_cast<void(*)(void*,const std::string*,std::int32_t*,void*)>(table[0x20/8])(registry,destination,&self->Index,table);return pending.release();
}
REIMPL_REPLACE(0x1406df650,Create_Root_Lookup_By_Name_CX);
void* Create_Root_Lookup_By_Index_CX(std::int32_t index) {
    auto* self=NewLookupEvaluatorCX();engine::ai::Set_Root_Lookup_Id(self,static_cast<std::uint32_t>(index));return self;
}
REIMPL_REPLACE(0x1406df710,Create_Root_Lookup_By_Index_CX);
void* Create_Game_Force_Evaluator_CX(std::int32_t first,std::int32_t second) {
    if(first==-1 || second==-1)return nullptr;
    auto* self=static_cast<GameForceEvaluatorCX*>(game_stl::Game_New(0x90));if(!self)return nullptr;
    game::Construct_Perceptual_Evaluator(self);self->First=first;self->Second=second;engine::ai::Install_Game_Force_Evaluator_Tables(self);leaf::Register_Game_Force_Evaluators_XU(self);return self;
}
REIMPL_REPLACE(0x1406e35e0,Create_Game_Force_Evaluator_CX);
}
