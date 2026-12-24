#include "game/ability/permanent_weapon_swap_runtime.hpp"
#include "game/ability/corrupt_systems_runtime.hpp"
#include "game/ability/shield_flare_runtime.hpp"
#include "game/ability/force_sight_runtime.hpp"
#include "game/ability/berserker_runtime.hpp"
#include "game/ability/weatherproof_runtime.hpp"
#include "game/ability/tech_price_runtime.hpp"
#include "game/ability/reduce_time_runtime.hpp"
#include "game/ability/planet_gambling_runtime.hpp"
#include "game/ability/vehicle_thief_runtime.hpp"
#include "game/ability/siphon_credits_runtime.hpp"
#include "game/ability/transition_bonus_runtime.hpp"
#include "game/ability/reduce_price_runtime.hpp"
#include "game/ability/system_spy_runtime.hpp"
#include "game/ability/tractor_runtime.hpp"
#include "game/ability/redirect_runtime.hpp"
#include "game/leaf/leaf_api.hpp"
#include "leaf_api_cy.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// Nonpolymorphic views preserve both original virtual tables. No compiled
// virtual table or C++ constructor/destructor is introduced for these views.
struct AbilityBase { void* PrimaryVTable; void* SecondaryVTable;
    std::uint8_t Unknown10[0x2c]; std::uint32_t TargetMode;
    std::uint16_t ActivationFlags; std::uint8_t Unknown42[0x136]; };
static_assert(sizeof(AbilityBase)==0x178);
static_assert(offsetof(AbilityBase,SecondaryVTable)==8);
static_assert(offsetof(AbilityBase,TargetMode)==0x3c);
static_assert(offsetof(AbilityBase,ActivationFlags)==0x40);
struct PlanetIncomeGamblingAbilityView { AbilityBase Base;
    std::uint64_t GamblingParameters;
    std::uint64_t GamblingState;
};
static_assert(offsetof(PlanetIncomeGamblingAbilityView,GamblingParameters)==0x178);
static_assert(offsetof(PlanetIncomeGamblingAbilityView,GamblingState)==0x180);
struct PoliticalControlBonusAbilityView { AbilityBase Base;
    std::uint64_t ControlBonus;
};
static_assert(offsetof(PoliticalControlBonusAbilityView,ControlBonus)==0x178);
struct PoliticalTransitionBonusAbilityView { AbilityBase Base;
    std::uint64_t TransitionBonus;
};
static_assert(offsetof(PoliticalTransitionBonusAbilityView,TransitionBonus)==0x178);
struct RedirectBlasterAbilityView { AbilityBase Base;
    std::uint64_t RedirectState;
    std::uint32_t RedirectCount;
    float RedirectAngle;
    std::uint8_t RedirectActive;
};
static_assert(offsetof(RedirectBlasterAbilityView,RedirectState)==0x178);
static_assert(offsetof(RedirectBlasterAbilityView,RedirectCount)==0x180);
static_assert(offsetof(RedirectBlasterAbilityView,RedirectAngle)==0x184);
static_assert(offsetof(RedirectBlasterAbilityView,RedirectActive)==0x188);
struct ReduceProductionPriceAbilityView { AbilityBase Base;
    std::uint64_t ReductionParameters;
    std::uint8_t ReductionActive;
};
static_assert(offsetof(ReduceProductionPriceAbilityView,ReductionParameters)==0x178);
static_assert(offsetof(ReduceProductionPriceAbilityView,ReductionActive)==0x180);
struct ReduceProductionTimeAbilityView { AbilityBase Base;
    std::uint64_t ReductionParameters;
    std::uint8_t ReductionActive;
};
static_assert(offsetof(ReduceProductionTimeAbilityView,ReductionParameters)==0x178);
static_assert(offsetof(ReduceProductionTimeAbilityView,ReductionActive)==0x180);
struct ReduceTechnologyPriceAbilityView { AbilityBase Base;
    std::uint32_t PriceReduction;
};
static_assert(offsetof(ReduceTechnologyPriceAbilityView,PriceReduction)==0x178);
struct RetreatProtectionAbilityView { AbilityBase Base;
    std::uint64_t ProtectionParameters;
};
static_assert(offsetof(RetreatProtectionAbilityView,ProtectionParameters)==0x178);
struct SabotagePoliticalControlAbilityView { AbilityBase Base;
    std::int32_t ControlAmount;
    float ControlScale;
    float Duration;
};
static_assert(offsetof(SabotagePoliticalControlAbilityView,ControlAmount)==0x178);
static_assert(offsetof(SabotagePoliticalControlAbilityView,ControlScale)==0x17c);
static_assert(offsetof(SabotagePoliticalControlAbilityView,Duration)==0x180);
struct SiphonCreditsAbilityView { AbilityBase Base;
    std::uint64_t SiphonParameters;
    std::uint32_t SiphonState;
};
static_assert(offsetof(SiphonCreditsAbilityView,SiphonParameters)==0x178);
static_assert(offsetof(SiphonCreditsAbilityView,SiphonState)==0x180);
struct SystemSpyAbilityView { AbilityBase Base;
    std::uint64_t SpyDurationParameters;
    std::uint64_t SpyTarget;
    std::uint64_t SpyState;
};
static_assert(offsetof(SystemSpyAbilityView,SpyDurationParameters)==0x178);
static_assert(offsetof(SystemSpyAbilityView,SpyTarget)==0x180);
static_assert(offsetof(SystemSpyAbilityView,SpyState)==0x188);
struct TractorBeamAttackAbilityView { AbilityBase Base;
    std::uint64_t BeamParameters;
    std::uint64_t BeamTarget;
};
static_assert(offsetof(TractorBeamAttackAbilityView,BeamParameters)==0x178);
static_assert(offsetof(TractorBeamAttackAbilityView,BeamTarget)==0x180);
struct VehicleThiefAbilityView { AbilityBase Base;
    std::uint64_t TheftParameters;
    std::uint32_t TheftState;
};
static_assert(offsetof(VehicleThiefAbilityView,TheftParameters)==0x178);
static_assert(offsetof(VehicleThiefAbilityView,TheftState)==0x180);
struct WeatherproofAbilityView { AbilityBase Base;
    std::uint8_t WeatherproofActive;
};
static_assert(offsetof(WeatherproofAbilityView,WeatherproofActive)==0x178);
struct BerserkerAbilityView { AbilityBase Base;
    std::uint64_t BerserkerParameters;
    std::uint64_t BerserkerTarget;
    std::uint64_t BerserkerState;
};
static_assert(offsetof(BerserkerAbilityView,BerserkerParameters)==0x178);
static_assert(offsetof(BerserkerAbilityView,BerserkerTarget)==0x180);
static_assert(offsetof(BerserkerAbilityView,BerserkerState)==0x188);
struct ForceSightAbilityView { AbilityBase Base;
    std::uint32_t SightState;
};
static_assert(offsetof(ForceSightAbilityView,SightState)==0x178);
struct ShieldFlareAbilityView { AbilityBase Base;
    std::uint64_t FlareParameters;
    std::uint32_t FlareState;
};
static_assert(offsetof(ShieldFlareAbilityView,FlareParameters)==0x178);
static_assert(offsetof(ShieldFlareAbilityView,FlareState)==0x180);
struct CorruptSystemsAbilityView { AbilityBase Base;
    std::uint64_t CorruptionParameters;
    std::uint64_t CorruptionTarget;
    std::uint32_t CorruptionState;
};
static_assert(offsetof(CorruptSystemsAbilityView,CorruptionParameters)==0x178);
static_assert(offsetof(CorruptSystemsAbilityView,CorruptionTarget)==0x180);
static_assert(offsetof(CorruptSystemsAbilityView,CorruptionState)==0x188);
struct PermanentWeaponSwapAbilityView { AbilityBase Base;
    std::uint32_t WeaponSwapState;
};
static_assert(offsetof(PermanentWeaponSwapAbilityView,WeaponSwapState)==0x178);
}
namespace leaf {
// RTTI identities are original. Member names are descriptive; qword
// parameters preserve the full native initialized range, including high dwords.
void* Construct_PlanetIncomeGambling_Ability_CY(void* self) {
    auto* ability=static_cast<PlanetIncomeGamblingAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Planet_Gambling_Table(self);
    ability->GamblingParameters=0;
    ability->GamblingState=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=3;
    return self;
}
REIMPL_REPLACE(0x1407081b0,Construct_PlanetIncomeGambling_Ability_CY);
void* Construct_PoliticalControlBonus_Ability_CY(void* self) {
    auto* ability=static_cast<PoliticalControlBonusAbilityView*>(self);
    game::Construct_Special_Ability(self);
    reimpl::use_original_vtable(&ability->Base.PrimaryVTable,0x1408c9b18);
    reimpl::use_original_vtable(&ability->Base.SecondaryVTable,0x1408c9c20);
    ability->ControlBonus=1;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=3;
    return self;
}
REIMPL_REPLACE(0x1407089d0,Construct_PoliticalControlBonus_Ability_CY);
void* Construct_PoliticalTransitionBonus_Ability_CY(void* self) {
    auto* ability=static_cast<PoliticalTransitionBonusAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Transition_Bonus_Table(self);
    ability->TransitionBonus=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=3;
    return self;
}
REIMPL_REPLACE(0x140709590,Construct_PoliticalTransitionBonus_Ability_CY);
void* Construct_RedirectBlaster_Ability_CY(void* self) {
    auto* ability=static_cast<RedirectBlasterAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Redirect_Table(self);
    ability->RedirectState=0;
    ability->RedirectCount=0;
    ability->RedirectAngle=180.0f;
    ability->RedirectActive=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=10;
    return self;
}
REIMPL_REPLACE(0x140709bc0,Construct_RedirectBlaster_Ability_CY);
void* Construct_ReduceProductionPrice_Ability_CY(void* self) {
    auto* ability=static_cast<ReduceProductionPriceAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Reduce_Price_Table(self);
    ability->ReductionParameters=0;
    ability->ReductionActive=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=3;
    return self;
}
REIMPL_REPLACE(0x14070a280,Construct_ReduceProductionPrice_Ability_CY);
void* Construct_ReduceProductionTime_Ability_CY(void* self) {
    auto* ability=static_cast<ReduceProductionTimeAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Reduce_Time_Table(self);
    ability->ReductionParameters=0;
    ability->ReductionActive=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=3;
    return self;
}
REIMPL_REPLACE(0x14070b040,Construct_ReduceProductionTime_Ability_CY);
void* Construct_ReduceTechnologyPrice_Ability_CY(void* self) {
    auto* ability=static_cast<ReduceTechnologyPriceAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Tech_Price_Table(self);
    ability->PriceReduction=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=3;
    return self;
}
REIMPL_REPLACE(0x14070bd00,Construct_ReduceTechnologyPrice_Ability_CY);
void* Construct_RetreatProtection_Ability_CY(void* self) {
    auto* ability=static_cast<RetreatProtectionAbilityView*>(self);
    game::Construct_Special_Ability(self);
    reimpl::use_original_vtable(&ability->Base.PrimaryVTable,0x1408ca9b8);
    reimpl::use_original_vtable(&ability->Base.SecondaryVTable,0x1408caac0);
    ability->ProtectionParameters=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=2;
    return self;
}
REIMPL_REPLACE(0x14070d580,Construct_RetreatProtection_Ability_CY);
void* Construct_SabotagePoliticalControl_Ability_CY(void* self) {
    auto* ability=static_cast<SabotagePoliticalControlAbilityView*>(self);
    game::Construct_Special_Ability(self);
    reimpl::use_original_vtable(&ability->Base.PrimaryVTable,0x1408cab28);
    reimpl::use_original_vtable(&ability->Base.SecondaryVTable,0x1408cac30);
    ability->ControlAmount=1;
    ability->ControlScale=1.0f;
    ability->Duration=120.0f;
    ability->Base.ActivationFlags=0x101;
    ability->Base.TargetMode=6;
    return self;
}
REIMPL_REPLACE(0x14070dbb0,Construct_SabotagePoliticalControl_Ability_CY);
void* Construct_SiphonCredits_Ability_CY(void* self) {
    auto* ability=static_cast<SiphonCreditsAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Siphon_Credits_Table(self);
    ability->SiphonParameters=0;
    ability->SiphonState=0;
    return self;
}
REIMPL_REPLACE(0x14070e390,Construct_SiphonCredits_Ability_CY);
void* Construct_SystemSpy_Ability_CY(void* self) {
    auto* ability=static_cast<SystemSpyAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_System_Spy_Table(self);
    ability->SpyDurationParameters=0x41f00000ULL;
    ability->SpyTarget=0;
    ability->SpyState=0;
    ability->Base.ActivationFlags=0x101;
    ability->Base.TargetMode=6;
    return self;
}
REIMPL_REPLACE(0x14070f3d0,Construct_SystemSpy_Ability_CY);
void* Construct_TractorBeamAttack_Ability_CY(void* self) {
    auto* ability=static_cast<TractorBeamAttackAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Tractor_Table(self);
    ability->BeamParameters=0;
    ability->BeamTarget=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=9;
    return self;
}
REIMPL_REPLACE(0x140710080,Construct_TractorBeamAttack_Ability_CY);
void* Construct_VehicleThief_Ability_CY(void* self) {
    auto* ability=static_cast<VehicleThiefAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Vehicle_Thief_Table(self);
    ability->TheftParameters=0;
    ability->TheftState=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=9;
    return self;
}
REIMPL_REPLACE(0x140711230,Construct_VehicleThief_Ability_CY);
void* Construct_Weatherproof_Ability_CY(void* self) {
    auto* ability=static_cast<WeatherproofAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Weatherproof_Table(self);
    ability->WeatherproofActive=0;
    ability->Base.ActivationFlags=0x1;
    ability->Base.TargetMode=5;
    return self;
}
REIMPL_REPLACE(0x140711680,Construct_Weatherproof_Ability_CY);
void* Construct_Berserker_Ability_CY(void* self) {
    auto* ability=static_cast<BerserkerAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Berserker_Table(self);
    ability->BerserkerParameters=0;
    ability->BerserkerTarget=0;
    ability->BerserkerState=0;
    return self;
}
REIMPL_REPLACE(0x140712d20,Construct_Berserker_Ability_CY);
void* Construct_ForceSight_Ability_CY(void* self) {
    auto* ability=static_cast<ForceSightAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Force_Sight_Table(self);
    ability->SightState=0;
    return self;
}
REIMPL_REPLACE(0x1407139f0,Construct_ForceSight_Ability_CY);
void* Construct_ShieldFlare_Ability_CY(void* self) {
    auto* ability=static_cast<ShieldFlareAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Shield_Flare_Table(self);
    ability->FlareParameters=0;
    ability->FlareState=0;
    return self;
}
REIMPL_REPLACE(0x14071c820,Construct_ShieldFlare_Ability_CY);
void* Construct_CorruptSystems_Ability_CY(void* self) {
    auto* ability=static_cast<CorruptSystemsAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Corrupt_Systems_Table(self);
    ability->CorruptionParameters=0;
    ability->CorruptionTarget=0;
    ability->CorruptionState=0;
    return self;
}
REIMPL_REPLACE(0x14071d2d0,Construct_CorruptSystems_Ability_CY);
void* Construct_PermanentWeaponSwap_Ability_CY(void* self) {
    auto* ability=static_cast<PermanentWeaponSwapAbilityView*>(self);
    game::Construct_Special_Ability(self);
    engine::abilities::Install_Permanent_Weapon_Swap_Table(self);
    ability->WeaponSwapState=0;
    return self;
}
REIMPL_REPLACE(0x14071e710,Construct_PermanentWeaponSwap_Ability_CY);
}
