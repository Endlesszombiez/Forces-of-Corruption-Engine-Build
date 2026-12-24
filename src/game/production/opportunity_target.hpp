#pragma once
#include <cstddef>
namespace engine::production {
// OpportunityTargetAcquiredDataClass: borrowed target/weapon; table865dd0.
struct Opportunity_Target {const void* Table;void* Target;void* Weapon;};
static_assert(sizeof(Opportunity_Target)==0x18&&offsetof(Opportunity_Target,Target)==8&&offsetof(Opportunity_Target,Weapon)==0x10);
const void* Opportunity_Target_Type() noexcept;
const void* Opportunity_Target_Descriptor(void*) noexcept;
const void* Opportunity_Target_Table() noexcept;
}
