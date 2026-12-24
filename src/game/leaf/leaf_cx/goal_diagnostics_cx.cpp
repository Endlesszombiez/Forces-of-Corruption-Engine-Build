#include "game/ai/goal_system.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/identity_map.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_qg/leaf_api_qg.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
namespace {
struct GoalSystemCX {void* Vtable;std::uint8_t Gap8[0x298];void* Begin;void* End;void* Capacity;};
struct CategoryLinkCX {CategoryLinkCX* Next;CategoryLinkCX* Previous;std::uint32_t ID;};
struct CategoryRegistryCX {std::uint8_t Gap0[0x10];CategoryLinkCX* Head;};
struct CategoryNodeCX {void* Vtable;void* Manager;std::uint32_t ID;std::uint32_t Unwritten14;};
struct DiagnosticOwnerCX {void* Vtable;void** Begin;void** End;void** Capacity;void* Unwritten20;void* Manager;};
struct CategoryIDsCX {std::uint32_t* Begin;std::uint32_t* End;std::uint32_t* Capacity;};
struct HintEvaluatorCX {std::uint8_t Base[0x88];std::string Name;foundation::IdentityMap Weights;};
struct HintInputNodeCX {HintInputNodeCX* Next;HintInputNodeCX* Previous;std::string Name;std::uint32_t WeightBits;};
struct HintInputCX {std::uint64_t Unknown;HintInputNodeCX* Head;};
struct HintPairCX {std::int32_t Index;std::uint32_t WeightBits;};
static_assert(offsetof(GoalSystemCX,Begin)==0x2a0 && sizeof(GoalSystemCX)==0x2b8);
static_assert(sizeof(CategoryNodeCX)==0x18 && offsetof(CategoryRegistryCX,Head)==0x10 && offsetof(CategoryLinkCX,ID)==0x10);
static_assert(offsetof(DiagnosticOwnerCX,End)==0x10 && offsetof(DiagnosticOwnerCX,Manager)==0x28);
static_assert(offsetof(HintEvaluatorCX,Name)==0x88 && offsetof(HintEvaluatorCX,Weights)==0xa8 && sizeof(HintEvaluatorCX)==0xe8);
static_assert(offsetof(HintInputNodeCX,Name)==0x10 && offsetof(HintInputNodeCX,WeightBits)==0x30 && sizeof(HintPairCX)==8);
void FreeAlignedCX(void* begin,std::uint64_t bytes) {
    void* allocation=begin;
    if(bytes>=0x1000) {
        allocation=reinterpret_cast<void**>(begin)[-1];bytes+=0x27;
        if(std::uintptr_t(begin)-std::uintptr_t(allocation)-8U>0x1f)reimpl::call<void>(0x1407711cc);
    }
    reimpl::call<void>(0x140769c94,allocation,bytes);
}
}
namespace leaf {
void Destroy_AI_Goal_System_CX(void* self) {
    auto* object=static_cast<GoalSystemCX*>(self);auto* bytes=static_cast<std::uint8_t*>(self);
    engine::ai::Install_Goal_Table(object);
    leaf::AIBudgetClass_Clear_Categories_OY(bytes+0x190);
    leaf::Clear_Goal_Reference_Maps_ABR(bytes+0x38);leaf::Clear_Goal_Reference_Maps_ABR(bytes+0xd8);
    if(object->Begin) {
        game_stl::Deallocate_Bytes(object->Begin,(std::uintptr_t(object->Capacity)-std::uintptr_t(object->Begin))&~std::uint64_t{7});
        object->Begin=nullptr;object->End=nullptr;object->Capacity=nullptr;
    }
    statics::Destroy_Hash_Map_Trivial<0x20>(bytes+0x260);statics::Destroy_Hash_Map_Trivial<0x20>(bytes+0x220);
    leaf::Destroy_AI_Budget_WJ(bytes+0x190,0,0,0);
    leaf::Destroy_Goal_Reference_Storage_ABX(bytes+0xd8);leaf::Destroy_Goal_Reference_Storage_ABX(bytes+0x38);
    leaf::Destroy_Serviced_AI_System_WL(self,0,0,0);
}
REIMPL_REPLACE(0x1406c7a30,Destroy_AI_Goal_System_CX);
void Build_Category_Diagnostic_Children_CX(void* self) {
    auto* owner=static_cast<DiagnosticOwnerCX*>(self);CategoryIDsCX ids{};
    auto* registry=*reinterpret_cast<CategoryRegistryCX**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));auto* node=registry->Head->Next;
    while(node!=registry->Head) {
        if(ids.End==ids.Capacity)leaf::Insert_Dword_SW(&ids,ids.End,&node->ID);
        else {*ids.End=node->ID;++ids.End;}
        node=node->Next;
    }
    auto* begin=ids.Begin;
    const auto count=std::uint64_t(std::bit_cast<std::int64_t>(std::uintptr_t(ids.End)-std::uintptr_t(begin))>>2);
    for(std::uint32_t index=0;std::uint64_t(index)<count;++index) {
        const auto id=begin[index];auto* child=reimpl::call<CategoryNodeCX*>(0x140769c58,std::uint64_t{0x18});
        if(child) {child->Manager=owner->Manager;child->Vtable=reimpl::at<void>(0x1408bf650);child->ID=id;}
        auto* storage=reimpl::call<void*>(0x140769c58,std::uint64_t{0x28});void* wrapper=nullptr;
        if(storage)wrapper=static_cast<void*>(leaf::Construct_AIDiagnostics_Two_Extras(storage,nullptr,child));
        auto* end=owner->End;
        if(end==owner->Capacity)leaf::Insert_Qword_SV(&owner->Begin,end,&wrapper);
        else {*end=wrapper;++owner->End;}
    }
    if(begin)FreeAlignedCX(begin,(std::uintptr_t(ids.Capacity)-std::uintptr_t(begin))&~std::uint64_t{3});
}
REIMPL_REPLACE(0x1406c8510,Build_Category_Diagnostic_Children_CX);
void* Create_Hint_Evaluator_CX(const std::string* name,void* input) {
    auto* storage=reimpl::call<void*>(0x140769c58,std::uint64_t{0xe8});if(!storage)return nullptr;
    auto* self=static_cast<HintEvaluatorCX*>(leaf::Construct_HintPerceptualEvaluatorClass_QG(storage));if(!self)return nullptr;
    if(&self->Name!=name)self->Name.assign(name->data(),name->size());
    foundation::clear_identity_map(&self->Weights);
    auto* source=static_cast<HintInputCX*>(input);auto* node=source->Head->Next;
    while(node!=source->Head) {
        std::int32_t index=-1;auto* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));auto** table=*static_cast<void***>(registry);
        const auto found=reinterpret_cast<std::uint8_t(*)(void*,const std::string*,std::int32_t*)>(table[0x20/8])(registry,&node->Name,&index);
        if(found) {
            std::uint64_t scratch;
            if(static_cast<std::uint8_t>(leaf::Find_Global_Name_Int_Value_KS(&self->Name,index,&scratch))) {
                HintPairCX pair{index,node->WeightBits};std::uint8_t result[24];
                leaf::Insert_Signed_Float_MV(&self->Weights,result,&pair);
            }
        }
        node=node->Next;
    }
    return self;
}
REIMPL_REPLACE(0x1406deb90,Create_Hint_Evaluator_CX);
}
