#include "game/ai/selection_cache.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
namespace {
struct PlanPolicyCW {std::uint8_t Gap0[0xaa];std::uint8_t SuppressRanges;};
static_assert(offsetof(PlanPolicyCW,SuppressRanges)==0xaa);
struct PlanRecordCW {std::uint8_t Gap0[0x40];void* Value;std::uint8_t Gap48[8];};
static_assert(sizeof(PlanRecordCW)==0x50 && offsetof(PlanRecordCW,Value)==0x40);
struct OpaqueRangeCW {std::uintptr_t Begin,End,Capacity;};
static_assert(sizeof(OpaqueRangeCW)==0x18);
struct PlanCW {
    std::uint8_t Gap0[0x4c];std::uint8_t Enabled;std::uint8_t Gap4d[3];PlanPolicyCW* Policy;
    std::uint8_t Gap58[0x90];PlanRecordCW* Records;PlanRecordCW* RecordsEnd;PlanRecordCW* RecordsCapacity;
    std::uint8_t Gap100[8];void** Slots;void** SlotsEnd;std::uint8_t Gap118[0x88];
    std::uint8_t Constraint0,Constraint1;std::uint8_t Gap1a2[0xe];
    OpaqueRangeCW Third,Fourth,First,Second;
};
static_assert(offsetof(PlanCW,Policy)==0x50 && offsetof(PlanCW,Records)==0xe8 && offsetof(PlanCW,Slots)==0x108 && offsetof(PlanCW,SlotsEnd)==0x110);
static_assert(offsetof(PlanCW,Constraint0)==0x1a0 && offsetof(PlanCW,Constraint1)==0x1a1 && offsetof(PlanCW,Third)==0x1b0 && offsetof(PlanCW,Fourth)==0x1c8 && offsetof(PlanCW,First)==0x1e0 && offsetof(PlanCW,Second)==0x1f8);
std::int64_t ByteDistanceCW(const void* first,const void* last) {return std::bit_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(first));}
std::int32_t LowSignedCW(std::int64_t value) {return std::bit_cast<std::int32_t>(std::uint32_t(value));}
}
namespace leaf {
// Original names unknown. Constraint tolerance is dynamic native state.
bool Check_AI_Plan_Constraints_CW(void* self,void* first,void* second) {
    auto* plan=static_cast<PlanCW*>(self);
    if(plan->Constraint0 && !static_cast<bool>(leaf::Compare_Weighted_Ratio_OF(first,second,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),std::uint8_t{0}))) return false;
    if(plan->Constraint1 && !static_cast<bool>(leaf::Compare_Weighted_Ratio_OF(first,second,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),std::uint8_t{1}))) return false;
    return true;
}
REIMPL_REPLACE(0x1406bff00,Check_AI_Plan_Constraints_CW);
bool Query_AI_Plan_Ranges_CW(void* self,void** first,void** second,void** third,void** fourth) {
    auto* plan=static_cast<PlanCW*>(self);
    if(plan->Enabled && !plan->Policy->SuppressRanges) {
        *first=&plan->First;*second=&plan->Second;*third=&plan->Third;*fourth=&plan->Fourth;return true;
    }
    return false;
}
REIMPL_REPLACE(0x1406bff90,Query_AI_Plan_Ranges_CW);
bool Has_Unfilled_AI_Plan_Slot_CW(void* self) {
    auto* plan=static_cast<PlanCW*>(self);auto** current=plan->Slots;
    const auto count=LowSignedCW(ByteDistanceCW(current,plan->SlotsEnd)>>3);
    for(std::int32_t index=0;index<count;++index,++current) if(!*current) return true;
    return false;
}
REIMPL_REPLACE(0x1406bffe0,Has_Unfilled_AI_Plan_Slot_CW);
void* Query_AI_Plan_Record_CW(void* self,std::int32_t index) {
    auto* plan=static_cast<PlanCW*>(self);auto* begin=plan->Records;
    const auto count=LowSignedCW(ByteDistanceCW(begin,plan->RecordsEnd)/0x50);
    // Native checks only the signed upper bound and permits negative indices.
    if(index>=count) return nullptr;
    return begin[index].Value;
}
REIMPL_REPLACE(0x1406c09b0,Query_AI_Plan_Record_CW);
}
