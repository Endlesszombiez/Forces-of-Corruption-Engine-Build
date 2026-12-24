#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <bit>
#include <cstddef>
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
namespace {
struct AbilityStateCI { std::uint8_t Pad0[0x1c]; std::uint8_t State; };
static_assert(offsetof(AbilityStateCI, State)==0x1c);
struct AbilityCountsCI { std::uint64_t Unknown; std::int32_t Counts[77]; };
static_assert(offsetof(AbilityCountsCI, Counts)==8);
struct AbilityObjectCI {
    std::uint8_t Pad0[0x58];
    std::int32_t Player;
    std::uint8_t Pad5c[0x1e8-0x5c];
    AbilityCountsCI* Abilities;
    std::uint8_t Pad1f0[0x298-0x1f0];
    void* Type;
    std::uint8_t Pad2a0[0x3a0-0x2a0];
    std::uint8_t Flags;
};
static_assert(offsetof(AbilityObjectCI, Player)==0x58);
static_assert(offsetof(AbilityObjectCI, Abilities)==0x1e8);
static_assert(offsetof(AbilityObjectCI, Type)==0x298);
static_assert(offsetof(AbilityObjectCI, Flags)==0x3a0);
struct AbilityBehaviorCI { std::uint8_t Pad0[0x28]; AbilityObjectCI* Owner; };
static_assert(offsetof(AbilityBehaviorCI, Owner)==0x28);
struct AbilityTargetCI { void* Target; std::int32_t Kind; };
static_assert(offsetof(AbilityTargetCI, Kind)==8);
}
namespace leaf {
// Original name unknown. Reissues both configured abilities in their saved state.
void Restore_Type_Ability_States_CI(void* object) {
    auto* self=static_cast<AbilityObjectCI*>(object);
    if (self->Flags & 2) return;
    for (std::int32_t i=0;i<2;++i) {
        const auto ability=collision::Type_Behavior_Index(self->Type,i);
        auto* state=static_cast<AbilityStateCI*>(leaf::Scan_Records_From_Index_Entry(self,ability));
        if (state && state->State) {
            AbilityTargetCI target{nullptr,0};
            leaf::Perform_Ability_ZH(self,ability,state->State,&target,self->Player,std::uint32_t{0x3fffff});
        }
    }
}
REIMPL_REPLACE(0x1403a82a0, Restore_Type_Ability_States_CI);

bool Type_Ability_Is_Available_CI(void* behavior,std::int32_t requested) {
    auto* self=static_cast<AbilityBehaviorCI*>(behavior);
    auto first=static_cast<std::uint32_t>(leaf::Value_At_Index(self->Owner->Type,std::int32_t{0}));
    void* type=self->Owner->Type;
    std::int32_t slot=0;
    if (static_cast<std::uint32_t>(requested)!=first) {
        slot=1;
        if (static_cast<std::uint32_t>(requested)!=static_cast<std::uint32_t>(leaf::Value_At_Index(type,std::int32_t{1}))) return true;
        type=self->Owner->Type;
    }
    const auto ability=std::bit_cast<std::int32_t>(collision::Type_Behavior_Index(type,slot));
    if (!ability) return true;
    if (ability<=0 || ability>=77 || !self->Owner || !self->Owner->Abilities) return false;
    return self->Owner->Abilities->Counts[ability]<=0;
}
REIMPL_REPLACE(0x14042f820, Type_Ability_Is_Available_CI);
}
