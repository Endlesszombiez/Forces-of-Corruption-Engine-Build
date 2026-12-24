#include "game/simulation/company_combatant.hpp"
#include "game/simulation/squadron_combatant.hpp"
#include "game/ability/energy_weapon_runtime.hpp"
#include "game/ability/force_whirlwind_runtime.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/ability/lightning_runtime.hpp"
#include "game/ability/eat_runtime.hpp"
#include "game/ability/cable_runtime.hpp"
#include "game/leaf/leaf_api.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
struct CombatHeaderCX {void* Vtable0;void* Vtable8;std::uint64_t Field10;void* Vtable18;std::uint64_t Field20;void* Object28;std::uint64_t Field30,Field38;void* Object40;void* Group48;void* Data50;};
static_assert(sizeof(CombatHeaderCX)==0x58 && offsetof(CombatHeaderCX,Object40)==0x40);
struct SquadronCombatCX {CombatHeaderCX Header;std::uint32_t Count;std::uint8_t Flag;};
struct CompanyCombatCX {CombatHeaderCX Header;std::uint64_t Count;std::uint8_t Flag;};
struct SquadronDataCX {std::uint8_t Gap[0x70];void* Data;};
struct CompanyDataCX {std::uint8_t Gap[0x48];void* Data;};
struct CombatObjectCX {std::uint8_t Gap[0xc0];SquadronDataCX* Squadron;CompanyDataCX* Company;};
struct AbilityBaseExtraCX {void* Vtable0;void* Vtable8;std::uint8_t Gap10[0x2c];std::uint32_t Kind;std::uint16_t Enabled;std::uint8_t Gap42[0x136];};
static_assert(sizeof(AbilityBaseExtraCX)==0x178);
struct EatTailCX {std::uint64_t Scale,Pair;std::uint32_t Extra,Enabled,Index,Multiplier;std::uint64_t Zeros[7];std::uint32_t LastIndex,Unwritten1d4;std::uint64_t Data,Unwritten1e0,Length,Capacity;std::uint32_t Last;};
static_assert(offsetof(EatTailCX,LastIndex)==0x58 && offsetof(EatTailCX,Length)==0x70 && offsetof(EatTailCX,Last)==0x80);
struct WhirlwindTailCX {void* Vtable;std::uint8_t Flag,Unwritten[7];std::uint64_t Zeros[5];std::uint32_t Last;};
static_assert(offsetof(WhirlwindTailCX,Zeros)==0x10 && offsetof(WhirlwindTailCX,Last)==0x38);
struct InlineStringCX {std::uint8_t Storage[16];std::uint64_t Length,Capacity;};static_assert(sizeof(InlineStringCX)==0x20);
struct CableTailCX {std::uint64_t Data;std::uint32_t Values[8];InlineStringCX Texture;std::uint32_t Mode;};
static_assert(offsetof(CableTailCX,Texture)==0x28 && offsetof(CableTailCX,Mode)==0x48);
struct LightningTailCX {std::uint64_t First,Second;std::uint32_t Extra,Unwritten18c;InlineStringCX Effect,SourceBone,TargetBone;std::uint32_t Count,Scale;};
static_assert(offsetof(LightningTailCX,Effect)==0x18 && offsetof(LightningTailCX,Count)==0x78);
struct EnergyTailCX {std::uint32_t Mode,FirstPair[2],Color[4],AfterColor[2],Unwritten19c;InlineStringCX Effect;};
static_assert(offsetof(EnergyTailCX,Color)==0xc && offsetof(EnergyTailCX,AfterColor)==0x1c && offsetof(EnergyTailCX,Effect)==0x28);
template<class Tail>struct ExtraAbilityCX {AbilityBaseExtraCX Header;Tail Data;};
template<class Tail,std::uintptr_t Primary,std::uintptr_t Secondary>ExtraAbilityCX<Tail>* StartExtraAbilityCX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<ExtraAbilityCX<Tail>*>(self);result->Header.Vtable0=reimpl::at<void>(Primary);result->Header.Vtable8=reimpl::at<void>(Secondary);return result;
}
}
namespace leaf {
void* Construct_Squadron_Combatant_CX(void* self,void* object) {
    return engine::simulation::Construct_Squadron_Combatant(self,object);
}
REIMPL_REPLACE(0x1406cba40,Construct_Squadron_Combatant_CX);
void* Construct_Company_Combatant_CX(void* self,void* object) {
    return engine::simulation::Construct_Company_Combatant(self,object);
}
REIMPL_REPLACE(0x1406cbee0,Construct_Company_Combatant_CX);
void* Construct_Eat_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Eat_Table(self);auto* result=static_cast<ExtraAbilityCX<EatTailCX>*>(self);auto& data=result->Data;data.Scale=0x3f800000;data.Pair=0;data.Extra=0;
    for(auto& zero:data.Zeros)zero=0;data.Data=0;data.Length=0;data.Last=0;data.Enabled=1;data.Index=0xffffffff;data.Multiplier=0x3f800000;data.LastIndex=0xffffffff;data.Capacity=15;result->Header.Enabled=1;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406f7a30,Construct_Eat_Attack_CX);
void* Construct_Force_Whirlwind_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Force_Whirlwind_Table(self);auto* result=static_cast<ExtraAbilityCX<WhirlwindTailCX>*>(self);auto& data=result->Data;result->Header.Enabled=1;engine::factions::Install_Interpolator_Table(&data);
    for(auto& zero:data.Zeros)zero=0;data.Last=0;data.Flag=0;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406fe780,Construct_Force_Whirlwind_CX);
void* Construct_Cable_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Cable_Table(self);auto* result=static_cast<ExtraAbilityCX<CableTailCX>*>(self);auto& data=result->Data;
    data.Values[0]=0x3f800000;data.Values[1]=0x43340000;data.Values[2]=0x43340000;data.Data=0;data.Values[3]=0x428c0000;data.Values[4]=0x3f000000;data.Values[5]=0x3f000000;data.Values[6]=0x40a00000;data.Values[7]=0x40a00000;
    std::memset(data.Texture.Storage,0,8);data.Texture.Capacity=15;data.Texture.Length=11;std::memcpy(data.Texture.Storage,"W_Cable.tga",11);data.Texture.Storage[11]=0;data.Mode=2;result->Header.Enabled=1;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406f22f0,Construct_Cable_Attack_CX);
void* Construct_Force_Lightning_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Lightning_Table(self);auto* result=static_cast<ExtraAbilityCX<LightningTailCX>*>(self);auto& data=result->Data;
    data.Effect.Capacity=15;data.Effect.Length=15;data.First=0;data.Second=0;data.Extra=0;std::memset(data.Effect.Storage,0,8);std::memcpy(data.Effect.Storage,"Force_Lightning",15);data.Effect.Storage[15]=0;
    data.SourceBone.Capacity=15;data.SourceBone.Length=8;const std::uint64_t source=0x4c5f444e41485f42;std::memcpy(data.SourceBone.Storage,&source,8);data.SourceBone.Storage[8]=0;
    data.TargetBone.Capacity=15;data.TargetBone.Length=8;const std::uint64_t target=0x5349564c45505f42;std::memcpy(data.TargetBone.Storage,&target,8);data.TargetBone.Storage[8]=0;
    data.Count=1;data.Scale=0x3f800000;result->Header.Enabled=1;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406fcab0,Construct_Force_Lightning_CX);
void* Construct_Energy_Weapon_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Energy_Weapon_Table(self);auto* result=static_cast<ExtraAbilityCX<EnergyTailCX>*>(self);auto& data=result->Data;
    data.Color[0]=0;data.Color[2]=0;data.Color[1]=0;data.Color[3]=0x3f800000;data.Effect.Capacity=15;data.AfterColor[0]=0;data.AfterColor[1]=0;std::memset(data.Effect.Storage,0,8);data.Effect.Length=0;data.FirstPair[0]=0;data.FirstPair[1]=0;data.Mode=0;result->Header.Enabled=1;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406f9980,Construct_Energy_Weapon_Attack_CX);
}
