#include "game/ability/bounty_on_faction_runtime.hpp"
#include "game/ability/enable_ability_runtime.hpp"
#include "game/ability/concentrate_fire_runtime.hpp"
#include "game/ability/enable_radar_runtime.hpp"
#include "game/ability/battlefield_modifier_runtime.hpp"
#include "game/ability/enhance_defense_runtime.hpp"
#include "game/ability/find_weakness_runtime.hpp"
#include "game/ability/force_telekinesis_runtime.hpp"
#include "game/ability/hero_protection_runtime.hpp"
#include "game/ability/earthquake_runtime.hpp"
#include "game/ability/absorb_blaster_runtime.hpp"
#include "game/ability/combat_bonus_runtime.hpp"
#include "game/ability/galactic_stealth_runtime.hpp"
#include "game/ability/income_stream_runtime.hpp"
#include "game/ability/arc_runtime.hpp"
#include "game/leaf/leaf_api.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// Native base SpecialAbility occupies0x178 bytes. Only recovered common fields exposed.
struct AbilityHeaderCX {void* PrimaryVtable;void* SecondaryVtable;std::uint8_t Gap10[0x2c];std::uint32_t Kind;std::uint16_t Enabled;std::uint8_t Gap42[0x136];};
static_assert(sizeof(AbilityHeaderCX)==0x178 && offsetof(AbilityHeaderCX,Kind)==0x3c && offsetof(AbilityHeaderCX,Enabled)==0x40);
struct ValueAndDwordCX {std::uint64_t Value;std::uint32_t Extra;};
struct ValueAndByteCX {std::uint64_t Value;std::uint8_t Flag;};
struct QwordCX {std::uint64_t Value;};struct DwordCX {std::uint32_t Value;};struct ByteCX {std::uint8_t Flag;};struct WordCX {std::uint16_t Flags;};
struct ThreeQwordsCX {std::uint64_t First,Second,Third;};
struct FourQwordsByteCX {std::uint64_t First,Second,Third,Fourth;std::uint8_t Flag;};
struct TwoDwordsCX {std::uint32_t First,Second;};
struct ArcSweepCX {std::uint64_t Speed,Pair;std::uint32_t Extra,Enabled,Index,Scale,OtherIndex,Angle,Distance,OtherAngle;std::uint64_t FinalPair;std::uint8_t Active;};
static_assert(offsetof(ArcSweepCX,FinalPair)==0x30 && offsetof(ArcSweepCX,Active)==0x38);
#pragma pack(push,1)
struct BattlefieldCX {std::uint32_t Mode,Values[4];std::uint64_t FinalPair;std::uint16_t Flags;std::uint8_t Enabled;};
#pragma pack(pop)
static_assert(offsetof(BattlefieldCX,FinalPair)==0x14 && offsetof(BattlefieldCX,Flags)==0x1c && offsetof(BattlefieldCX,Enabled)==0x1e);
struct CombatBonusCX {std::uint64_t Q0,Q1,Q2,Q3,Q4,Q5,Unwritten6,Q7,Capacity,Q9;};
static_assert(offsetof(CombatBonusCX,Q7)==0x38 && offsetof(CombatBonusCX,Capacity)==0x40 && offsetof(CombatBonusCX,Q9)==0x48);
struct StringByteCX {std::uint64_t StorageFirst,Unwritten,Length,Capacity;std::uint8_t Flag;};
struct HeroAssassinCX {std::uint16_t Flags;std::uint8_t Flag,Unwritten;std::uint32_t Pair[2];};
static_assert(offsetof(HeroAssassinCX,Pair)==4);
struct IncomeStreamCX {std::uint64_t Value;std::uint32_t Extra;std::uint16_t Flags;std::uint8_t Flag;};
static_assert(offsetof(IncomeStreamCX,Flags)==0xc && offsetof(IncomeStreamCX,Flag)==0xe);
template<class TailType> struct AbilityCX {AbilityHeaderCX Header;TailType Tail;};
static_assert(offsetof(AbilityCX<ArcSweepCX>,Tail)==0x178 && offsetof(AbilityCX<ByteCX>,Tail)==0x178);
template<class TailType,std::uintptr_t Primary,std::uintptr_t Secondary>
AbilityCX<TailType>* InitializeAbilityCX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<AbilityCX<TailType>*>(self);
    result->Header.PrimaryVtable=reimpl::at<void>(Primary);result->Header.SecondaryVtable=reimpl::at<void>(Secondary);return result;
}
}
namespace leaf {
// Native 6ee780: Absorb Blaster special ability constructor.
void* Construct_Absorb_Blaster_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Absorb_Blaster_Table(self);auto* owner=static_cast<AbilityCX<ValueAndDwordCX>*>(self);
    owner->Tail.Value=0;owner->Tail.Extra=0;
    owner->Header.Enabled=1;owner->Header.Kind=10;
    return owner;
}
REIMPL_REPLACE(0x1406ee780,Construct_Absorb_Blaster_CX);
// Native 6eeae0: Arc Sweep Attack special ability constructor.
void* Construct_Arc_Sweep_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Arc_Table(self);auto* owner=static_cast<AbilityCX<ArcSweepCX>*>(self);
    owner->Tail.Speed=0x3f800000;owner->Tail.Pair=0;owner->Tail.Extra=0;owner->Tail.Enabled=1;owner->Tail.Index=0xffffffff;owner->Tail.Scale=0x3f800000;owner->Tail.OtherIndex=0xffffffff;owner->Tail.Angle=0x42b40000;owner->Tail.Distance=0x41200000;owner->Tail.OtherAngle=0x42b40000;owner->Tail.FinalPair=0x3f800000;owner->Tail.Active=1;
    owner->Header.Enabled=1;owner->Header.Kind=9;
    return owner;
}
REIMPL_REPLACE(0x1406eeae0,Construct_Arc_Sweep_Attack_CX);
// Native 6ef7b0: Base Destruction special ability constructor.
void* Construct_Base_Destruction_CX(void* self) {
    auto* owner=InitializeAbilityCX<WordCX,0x1408c5200,0x1408c5308>(self);
    owner->Tail.Flags=0;
    owner->Header.Enabled=1;owner->Header.Kind=3;
    return owner;
}
REIMPL_REPLACE(0x1406ef7b0,Construct_Base_Destruction_CX);
// Native 6f01a0: Battlefield Modifier special ability constructor.
void* Construct_Battlefield_Modifier_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Battlefield_Modifier_Table(self);auto* owner=static_cast<AbilityCX<BattlefieldCX>*>(self);
    owner->Tail.Mode=0;owner->Tail.Values[0]=0x3f800000;owner->Tail.Values[1]=0x3f800000;owner->Tail.Values[2]=0x3f800000;owner->Tail.Values[3]=0x3f800000;owner->Tail.FinalPair=0x3f800000;owner->Tail.Flags=0;owner->Tail.Enabled=0;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1406f01a0,Construct_Battlefield_Modifier_CX);
// Native 6f19b0: Bounty On Faction special ability constructor.
void* Construct_Bounty_On_Faction_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Bounty_On_Faction_Table(self);auto* owner=static_cast<AbilityCX<FourQwordsByteCX>*>(self);
    owner->Tail.First=0;owner->Tail.Second=0;owner->Tail.Third=0;owner->Tail.Fourth=0;owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1406f19b0,Construct_Bounty_On_Faction_CX);
// Native 6f4140: Combat Bonus special ability constructor.
void* Construct_Combat_Bonus_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Combat_Bonus_Table(self);auto* owner=static_cast<AbilityCX<CombatBonusCX>*>(self);
    owner->Tail.Q0=0;owner->Tail.Q1=0;owner->Tail.Q2=0;owner->Tail.Q3=0;owner->Tail.Q4=0;owner->Tail.Q5=0;owner->Tail.Q7=0;owner->Tail.Q9=0;owner->Tail.Capacity=15;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1406f4140,Construct_Combat_Bonus_CX);
// Native 6f52c0: Concentrate Fire Attack special ability constructor.
void* Construct_Concentrate_Fire_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Concentrate_Fire_Table(self);auto* owner=static_cast<AbilityCX<ValueAndDwordCX>*>(self);
    owner->Tail.Value=0;owner->Tail.Extra=0;
    owner->Header.Enabled=1;owner->Header.Kind=9;
    return owner;
}
REIMPL_REPLACE(0x1406f52c0,Construct_Concentrate_Fire_Attack_CX);
// Native 6f6080: Corrupt Planet special ability constructor.
void* Construct_Corrupt_Planet_CX(void* self) {
    auto* owner=InitializeAbilityCX<TwoDwordsCX,0x1408c63b0,0x1408c64b8>(self);
    owner->Tail.First=0;owner->Tail.Second=0x41200000;
    return owner;
}
REIMPL_REPLACE(0x1406f6080,Construct_Corrupt_Planet_CX);
// Native 6f6ab0: Detect Hero special ability constructor.
void* Construct_Detect_Hero_CX(void* self) {
    auto* owner=InitializeAbilityCX<ValueAndByteCX,0x1408c6740,0x1408c6848>(self);
    owner->Tail.Value=0;owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=3;
    return owner;
}
REIMPL_REPLACE(0x1406f6ab0,Construct_Detect_Hero_CX);
// Native 6f7170: Earthquake Attack special ability constructor.
void* Construct_Earthquake_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Earthquake_Table(self);auto* owner=static_cast<AbilityCX<ThreeQwordsCX>*>(self);
    owner->Tail.First=0;owner->Tail.Second=0;owner->Tail.Third=0;
    owner->Header.Enabled=1;owner->Header.Kind=9;
    return owner;
}
REIMPL_REPLACE(0x1406f7170,Construct_Earthquake_Attack_CX);
// Native 6f8e50: Enable Ability special ability constructor.
void* Construct_Enable_Ability_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Enable_Ability_Table(self);auto* owner=static_cast<AbilityCX<StringByteCX>*>(self);
    owner->Tail.StorageFirst=0;owner->Tail.Length=0;owner->Tail.Capacity=15;owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1406f8e50,Construct_Enable_Ability_CX);
// Native 6f94a0: Enable Radar special ability constructor.
void* Construct_Enable_Radar_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Enable_Radar_Table(self);auto* owner=static_cast<AbilityCX<ByteCX>*>(self);
    owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=5;
    return owner;
}
REIMPL_REPLACE(0x1406f94a0,Construct_Enable_Radar_CX);
// Native 6fa860: Enhance Defense special ability constructor.
void* Construct_Enhance_Defense_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Enhance_Defense_Table(self);auto* owner=static_cast<AbilityCX<ValueAndByteCX>*>(self);
    owner->Tail.Value=0;owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1406fa860,Construct_Enhance_Defense_CX);
// Native 6fb0e0: Find Weakness special ability constructor.
void* Construct_Find_Weakness_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Find_Weakness_Table(self);auto* owner=static_cast<AbilityCX<QwordCX>*>(self);
    owner->Tail.Value=0;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1406fb0e0,Construct_Find_Weakness_CX);
// Native 6fe0e0: Force Telekinesis special ability constructor.
void* Construct_Force_Telekinesis_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Telekinesis_Table(self);auto* owner=static_cast<AbilityCX<ThreeQwordsCX>*>(self);
    owner->Tail.First=0;owner->Tail.Second=0;owner->Tail.Third=0;
    owner->Header.Enabled=1;owner->Header.Kind=9;
    return owner;
}
REIMPL_REPLACE(0x1406fe0e0,Construct_Force_Telekinesis_CX);
// Native 6ff1b0: Galactic Stealth special ability constructor.
void* Construct_Galactic_Stealth_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Galactic_Stealth_Table(self);auto* owner=static_cast<AbilityCX<DwordCX>*>(self);
    owner->Tail.Value=0;
    owner->Header.Enabled=1;owner->Header.Kind=3;
    return owner;
}
REIMPL_REPLACE(0x1406ff1b0,Construct_Galactic_Stealth_CX);
// Native 7021f0: Hero Assassin special ability constructor.
void* Construct_Hero_Assassin_CX(void* self) {
    auto* owner=InitializeAbilityCX<HeroAssassinCX,0x1408c8598,0x1408c86a0>(self);
    owner->Tail.Flags=0;owner->Tail.Pair[0]=0;owner->Tail.Pair[1]=0;owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=8;
    return owner;
}
REIMPL_REPLACE(0x1407021f0,Construct_Hero_Assassin_CX);
// Native 703090: Hero Protection special ability constructor.
void* Construct_Hero_Protection_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Hero_Protection_Table(self);auto* owner=static_cast<AbilityCX<QwordCX>*>(self);
    owner->Tail.Value=0x3f800000;
    owner->Header.Enabled=1;owner->Header.Kind=3;
    return owner;
}
REIMPL_REPLACE(0x140703090,Construct_Hero_Protection_CX);
// Native 7037d0: Income Stream special ability constructor.
void* Construct_Income_Stream_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Income_Stream_Table(self);auto* owner=static_cast<AbilityCX<IncomeStreamCX>*>(self);
    owner->Tail.Value=0;owner->Tail.Extra=0;owner->Tail.Flags=0;owner->Tail.Flag=0;
    owner->Header.Enabled=1;owner->Header.Kind=2;
    return owner;
}
REIMPL_REPLACE(0x1407037d0,Construct_Income_Stream_CX);
}
