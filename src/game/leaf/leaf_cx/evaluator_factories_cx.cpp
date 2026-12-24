#include "game/ai/land_evaluators.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstdint>
#include <exception>
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
namespace {
struct EvaluatorHeaderCX {void** Primary;std::uint8_t Gap8[0x10];void* Secondary;std::uint8_t Gap20[0x68];void* Listener;};
static_assert(offsetof(EvaluatorHeaderCX,Secondary)==0x18 && offsetof(EvaluatorHeaderCX,Listener)==0x88);
void RefreshEvaluatorCX(void* self) {
    auto** table=static_cast<EvaluatorHeaderCX*>(self)->Primary;
    reinterpret_cast<void(*)(void*,void*)>(table[0x40/8])(self,table);
}
void BindEvaluatorCX(void* self,void* value,std::size_t slot) {
    auto** table=static_cast<EvaluatorHeaderCX*>(self)->Primary;
    reinterpret_cast<void(*)(void*,void*,void*)>(table[slot/8])(self,value,table);
}
template<bool Land>void* NewPlayerEvaluatorCX(void* player) {
    auto* self=game_stl::Game_New(0xa8);
    if(self) {
        leaf::Construct_PlayerPerceptualEvaluator(self,player);
        engine::ai::Install_Tactical_Player_Evaluator_Tables(self);
        engine::ai::Install_Derived_Player_Evaluator_Tables(self,Land);
    }
    return self;
}
}
namespace leaf {
// Native factory allocation failures deliberately flow into the following
// binding/virtual calls. There is no extra graceful-null path in these entries.
void* Create_Space_Location_Evaluator_CX(void* location) {
    auto* self=game_stl::Game_New(0x108);
    try {leaf::Construct_Tactical_Location_Evaluator_LB(self);}
    catch(...) {game_stl::Game_Delete(self,0x108);throw;}
    engine::ai::Install_Location_Evaluator_Tables(self,true);
    try {
        leaf::Set_Callback_And_Reset_State_SA(self,location);
        RefreshEvaluatorCX(self);
    } catch(...) {
        auto failure=std::current_exception();
        try {engine::ai::Delete_Location_Evaluator(self,1);}catch(...) {}
        std::rethrow_exception(failure);
    }
    return self;
}
REIMPL_REPLACE(0x1406d1c90,Create_Space_Location_Evaluator_CX);
void* Create_Space_Unit_Evaluator_CX(void* object) {
    if(!object)return nullptr;auto* self=reimpl::call<void*>(0x140769c58,std::uint64_t{0x1f0});
    if(self)self=static_cast<void*>(leaf::Construct_Space_Ship_Evaluator_KN(self,object,0,0));
    RefreshEvaluatorCX(self);return self;
}
REIMPL_REPLACE(0x1406d2790,Create_Space_Unit_Evaluator_CX);
void* Create_Space_Player_Evaluator_CX(void* player) {
    auto* self=NewPlayerEvaluatorCX<false>(player);RefreshEvaluatorCX(self);return self;
}
REIMPL_REPLACE(0x1406d3440,Create_Space_Player_Evaluator_CX);
void* Create_Space_Player_Evaluator_For_Target_CX(void* target,void* player) {
    if(!target)return nullptr;auto* self=NewPlayerEvaluatorCX<false>(player);BindEvaluatorCX(self,target,0x60);RefreshEvaluatorCX(self);return self;
}
REIMPL_REPLACE(0x1406d34b0,Create_Space_Player_Evaluator_For_Target_CX);
void* Create_Land_Player_Evaluator_CX(void* player) {
    auto* self=NewPlayerEvaluatorCX<true>(player);RefreshEvaluatorCX(self);return self;
}
REIMPL_REPLACE(0x1406d3ee0,Create_Land_Player_Evaluator_CX);
void* Create_Land_Player_Evaluator_For_Target_CX(void* target,void* player) {
    if(!target)return nullptr;auto* self=NewPlayerEvaluatorCX<true>(player);BindEvaluatorCX(self,target,0x60);RefreshEvaluatorCX(self);return self;
}
REIMPL_REPLACE(0x1406d3f50,Create_Land_Player_Evaluator_For_Target_CX);
void* Create_Land_Location_Evaluator_CX(void* location) {
    auto* self=reimpl::call<void*>(0x140769c58,std::uint64_t{0x108});
    if(self) {leaf::Construct_Tactical_Location_Evaluator_LB(self);engine::ai::Install_Land_Location_Tables(self);}
    BindEvaluatorCX(self,location,0x68);RefreshEvaluatorCX(self);return self;
}
REIMPL_REPLACE(0x1406d55a0,Create_Land_Location_Evaluator_CX);
// During load the object reference is resolved later by the chunk reader.
void* Create_Unbound_Land_Unit_CX(void* owner) {
    if(!owner)return nullptr;
    auto* self=game_stl::Game_New(0xb8);
    try {
        engine::ai::Construct_Tactical_Unit_Evaluator(self,owner);
    }catch(...) {game_stl::Game_Delete(self,0xb8);throw;}
    engine::ai::Install_Land_Unit_Tables(self);
    RefreshEvaluatorCX(self);
    return self;
}
REIMPL_REPLACE(0x1406d7050,Create_Unbound_Land_Unit_CX);
void* Create_Land_Unit_Evaluator_CX(void* object,void* target) {
    if(!target||!object)return nullptr;
    auto* self=Create_Unbound_Land_Unit_CX(object);
    BindEvaluatorCX(self,target,0x48);
    return self;
}
REIMPL_REPLACE(0x1406d70d0,Create_Land_Unit_Evaluator_CX);
}
