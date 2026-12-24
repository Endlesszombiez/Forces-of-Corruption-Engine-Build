#include "game/ai/selection_cache.hpp"
#include "game/ai/property_lists.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
namespace {
struct PlanRangeEntryCX {std::uint8_t Gap0[0x4a];std::uint8_t Special;};
struct PlanPolicyCX {std::uint8_t Gap0[0x28];PlanRangeEntryCX** Begin;PlanRangeEntryCX** End;std::uint8_t Gap38[0x68];float Numerator,Denominator;std::uint8_t Gapa8[2];std::uint8_t Suppressed;std::uint8_t Gapab[0x29];float Multiplier;};
struct PlanRangeContextCX {std::uint8_t Gap0[0x58];void* Target;};
struct PlanRangeLookupCX {std::uint8_t Gap0[0x58];void* Solver;};
struct PlanRangeOwnerCX {std::uint8_t Gap0[0x20];PlanRangeContextCX* Context;void* Manager;std::uint8_t Gap30[0x20];PlanPolicyCX* Policy;std::uint8_t Gap58[0x140];std::int32_t Mode;};
struct PlanActivationContextCX {std::uint8_t Gap0[0x78];std::uint32_t First,Second;};
struct PlanActivationOwnerCX {std::uint8_t Gap0[0x20];PlanActivationContextCX* Context;std::uint8_t Gap28[0x1c];std::uint32_t First,Second;std::uint8_t Active;std::uint8_t Gap4d[0xb];void** Objects;void** End;std::uint8_t Gap68[0x98];std::uint8_t Refresh;std::uint8_t Gap101[0x97];std::int32_t Mode;std::uint8_t Gap19c[0xc];std::uint32_t Sum;};
static_assert(offsetof(PlanActivationOwnerCX,Active)==0x4c && offsetof(PlanActivationOwnerCX,Objects)==0x58 && offsetof(PlanActivationOwnerCX,Refresh)==0x100 && offsetof(PlanActivationOwnerCX,Mode)==0x198 && offsetof(PlanActivationOwnerCX,Sum)==0x1a8);
struct PlanRangeBufferCX {std::uint8_t Bytes[0x30];};
static_assert(offsetof(PlanPolicyCX,Numerator)==0xa0 && offsetof(PlanPolicyCX,Denominator)==0xa4 && offsetof(PlanPolicyCX,Suppressed)==0xaa && offsetof(PlanPolicyCX,Multiplier)==0xd4);
static_assert(offsetof(PlanRangeOwnerCX,Policy)==0x50 && offsetof(PlanRangeOwnerCX,Mode)==0x198 && offsetof(PlanRangeContextCX,Target)==0x58);
__declspec(noinline) float MulRangeCX(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float AddRangeCX(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float DivRangeCX(float a,float b) {return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float SubRangeCX(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
// Original name unknown. Rebuild the primary and optional special AI plan ranges.
void Update_AI_Plan_Ranges_CX(void* self) {
    auto* owner=static_cast<PlanRangeOwnerCX*>(self);auto* primary=engine::ai::Selection_Cache_Buffer<PlanRangeBufferCX>(engine::ai::Selection_Buffer::PrimaryValues);auto* secondary=engine::ai::Selection_Cache_Buffer<PlanRangeBufferCX>(engine::ai::Selection_Buffer::SecondaryValues);
    auto* special=engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special);auto* tolerance=engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance);
    if(!owner->Context->Target || owner->Policy->Suppressed) {
        *special=0;*tolerance=0.0f;leaf::Resize_Zero_Records24_UC(primary,std::uint64_t{0});leaf::Resize_Zero_Records24_UC(secondary,std::uint64_t{0});return;
    }
    auto* lookup=static_cast<PlanRangeLookupCX*>(leaf::Find_Current_Global_Child_ST(owner->Manager,owner->Mode));
    const auto count=static_cast<std::int32_t>(leaf::Count_Empty_Low_Target_Entries_OV(lookup->Solver,reinterpret_cast<std::uintptr_t>(owner->Policy),owner->Context->Target));
    auto* policy=owner->Policy;const float scaled=MulRangeCX(float(count),policy->Multiplier);
    const float denominator=AddRangeCX(scaled,policy->Denominator);const float numerator=AddRangeCX(scaled,policy->Numerator);
    *tolerance=SubRangeCX(1.0f,DivRangeCX(numerator,denominator));
    if(owner->Mode==0) {
        leaf::Build_Income_Records_AAE(owner->Manager,owner->Context->Target,owner->Policy,primary);
        leaf::Resize_Zero_Records24_UC(secondary,std::uint64_t{0});*special=0;return;
    }
    *special=0;leaf::Resize_Zero_Records24_UC(secondary,std::uint64_t{0});policy=owner->Policy;auto** begin=policy->Begin;auto** current=begin;std::uint32_t index=0;
    auto countEntries=[&]() {return std::bit_cast<std::int32_t>(std::uint32_t((std::intptr_t(policy->End)-std::intptr_t(begin))>>3));};
    if(countEntries()>0)do {
        if((*current)->Special) {*special=1;break;}++index;++current;
    }while(std::bit_cast<std::int32_t>(index)<countEntries());
    leaf::Build_Mode_Perception_Records_AAB(owner->Manager,owner->Context->Target,owner->Policy,primary,std::uint8_t{0});
    if(*special)leaf::Build_Mode_Perception_Records_AAB(owner->Manager,owner->Context->Target,owner->Policy,secondary,std::uint8_t{1});
}
REIMPL_REPLACE(0x1406c5de0,Update_AI_Plan_Ranges_CX);

std::uint32_t Refresh_AI_Plan_Activation_CX(void* self) {
    auto* owner=static_cast<PlanActivationOwnerCX*>(self);if(!owner->Active)return 0;
    if(owner->Refresh) {const auto active=static_cast<std::uint32_t>(leaf::Check_Goal_Reservations_TT(self,0,0,0));owner->Active=std::uint8_t(active);return active;}
    leaf::Initialize_Property_Lists_TK();engine::ai::Property_Estimate_Mode()=0;leaf::Select_Production_Candidates_YY(self);
    if(owner->Active) {
        owner->Context->Second=owner->Second;owner->Context->First=owner->First;auto** begin=owner->Objects;std::uint32_t index=0;
        auto count=[&]() {return std::uint64_t((std::intptr_t(owner->End)-std::intptr_t(begin))>>3);};
        if(count()!=0)do {
            if(void* object=begin[index])owner->Sum+=std::uint32_t(Field_Pair_By_Index(object,owner->Mode));
            begin=owner->Objects;++index;
        }while(std::uint64_t(index)<count());
    }
    return owner->Active;
}
REIMPL_REPLACE(0x1406c4a50,Refresh_AI_Plan_Activation_CX);
}
