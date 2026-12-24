#include "leaf_api_cw.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
namespace {
struct ReservationTargetCW {std::uint8_t Unknown00[0xd0];void* Routes;};
struct ReservationObjectCW {std::uint8_t Unknown00[0x86c];std::int32_t ActiveCount;std::uint8_t Unknown870[0x69c];std::uint32_t PendingOrders;};
struct ReservationPlanCW {
    std::uint8_t Unknown00[0x4e];std::uint8_t Released;std::uint8_t Unknown4f[9];
    ReservationObjectCW** Objects;std::uint8_t Unknown60[0xa0];std::uint8_t Enabled;
    std::uint8_t Unknown101[0x67];std::int32_t* Indices;std::int32_t* IndicesEnd;
    std::uint8_t Unknown178[8];ReservationTargetCW** Targets;
};
static_assert(offsetof(ReservationPlanCW,Released)==0x4e);
static_assert(offsetof(ReservationPlanCW,Objects)==0x58);
static_assert(offsetof(ReservationPlanCW,Enabled)==0x100);
static_assert(offsetof(ReservationPlanCW,Indices)==0x168);
static_assert(offsetof(ReservationPlanCW,IndicesEnd)==0x170);
static_assert(offsetof(ReservationPlanCW,Targets)==0x180);
static_assert(offsetof(ReservationTargetCW,Routes)==0xd0);
static_assert(offsetof(ReservationObjectCW,PendingOrders)==0xf0c);
std::int32_t ReservationCountCW(const ReservationPlanCW* plan) {
    const auto bytes=std::uintptr_t(plan->IndicesEnd)-std::uintptr_t(plan->Indices);
    return std::bit_cast<std::int32_t>(std::uint32_t(std::bit_cast<std::int64_t>(bytes)>>2));
}
}
namespace leaf {
// Original name unknown. Maintain separate native pointer offsets and the
// wrapping 32-bit loop counter, and reload the parallel arrays after callbacks.
void Release_AI_Plan_Reservations_CW(void* self) {
    auto* plan=static_cast<ReservationPlanCW*>(self);
    if(!plan->Enabled || plan->Released)return;
    plan->Released=1;
    std::uint64_t offset=0;std::uint32_t counter=0;
    while(std::bit_cast<std::int32_t>(counter)<ReservationCountCW(plan)) {
        const auto index=plan->Indices[offset];
        if(index!=-1) {
            auto* target=plan->Targets[offset];
            if(target->Routes) {
                auto* object=plan->Objects[offset];
                std::int32_t route=0;
                if(object->ActiveCount<=0 || (!object->PendingOrders && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(object),0x5f,-1)))route=1;
                auto* table=static_cast<void*>(leaf::Pointer_Pair_At_38(target->Routes,route));
                leaf::Set_Entry_Flag_If_Key_Matches(table,index,reinterpret_cast<std::uint64_t>(self),std::uint8_t{1});
            }
        }
        ++counter;++offset;
    }
    leaf::Clear_Reference_Ownership_YD(self);
}
REIMPL_REPLACE(0x1406c0be0,Release_AI_Plan_Reservations_CW);
}
