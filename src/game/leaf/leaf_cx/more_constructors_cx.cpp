#include "game/ability/infection_runtime.hpp"
#include "game/ability/garrison_upgrade_runtime.hpp"
#include "game/ability/hack_runtime.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/ability/galaxy_upgrade_runtime.hpp"
#include "game/ability/generic_runtime.hpp"
#include "game/ability/grenade_runtime.hpp"
#include "game/factions/record_runtime.hpp"
#include "leaf_api_cx.hpp"
#include "game/ability/ability_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
namespace {
struct HeaderMoreCX {void* Primary;void* Secondary;std::uint8_t Gap10[0x2c];std::uint32_t Kind;std::uint16_t Enabled;std::uint8_t Gap42[0x136];};
static_assert(sizeof(HeaderMoreCX)==0x178);
struct InlineStringMoreCX {std::uint8_t Storage[16];std::uint64_t Length,Capacity;};
struct PairMoreCX {std::uint64_t First,Second;};
struct InfectionTailCX {std::uint64_t First;std::uint32_t Index,Extra;InlineStringMoreCX Effect;std::uint32_t Value,Unwritten1ac;PairMoreCX Pair1b0;std::uint64_t First1c0,Second1c8;std::uint32_t Value1d0,Unwritten1d4;PairMoreCX Pair1d8;};
struct DemolitionTailCX {std::uint64_t First,Second;std::uint32_t Value,Unwritten18c;PairMoreCX Pair;std::uint64_t Enabled,Other,Last;};
struct HealingTailCX {std::uint64_t First,Second;std::uint8_t Flag,Unwritten189[7];InlineStringMoreCX Effect;std::uint32_t Color[4];};
struct UpgradeTailCX {PairMoreCX First,Second;};
struct GarrisonTailCX {std::uint8_t Flag,Unwritten179[7];std::uint8_t References[0x20];};
#pragma pack(push,1)
struct GenericTailCX {std::uint64_t Scale,Pair;std::uint32_t Extra,Enabled,Index;std::uint64_t Multiplier;std::uint32_t Unwritten19c;SFXEventReferenceClass Sound;};
#pragma pack(pop)
struct GrenadeTailCX {void* Vtable;std::uint8_t Flag,Unwritten181[7];std::uint64_t First,Second,Third,Fourth;std::uint8_t Enabled,Unwritten1a9[7];PairMoreCX Pair;std::uint32_t Index,Extra;InlineStringMoreCX Bone;std::uint32_t Last;};
struct HackTailCX {std::uint64_t First;std::string Effect;InlineStringMoreCX OtherEffect,Bone;std::uint32_t Count,Scale;PairMoreCX Pair;};
static_assert(offsetof(InfectionTailCX,Pair1b0)==0x38 && offsetof(InfectionTailCX,Pair1d8)==0x60);
static_assert(offsetof(DemolitionTailCX,Pair)==0x18 && offsetof(DemolitionTailCX,Enabled)==0x28);
static_assert(offsetof(HealingTailCX,Effect)==0x18 && offsetof(HealingTailCX,Color)==0x38);
static_assert(offsetof(GarrisonTailCX,References)==8 && offsetof(GenericTailCX,Sound)==0x28 && offsetof(GenericTailCX,Multiplier)==0x1c);
static_assert(offsetof(GrenadeTailCX,Pair)==0x38 && offsetof(GrenadeTailCX,Index)==0x48 && offsetof(GrenadeTailCX,Bone)==0x50 && offsetof(GrenadeTailCX,Last)==0x70);
static_assert(offsetof(HackTailCX,Effect)==8 && offsetof(HackTailCX,OtherEffect)==0x28 && offsetof(HackTailCX,Bone)==0x48 && offsetof(HackTailCX,Pair)==0x70);
template<class Tail>struct MoreAbilityCX {HeaderMoreCX Header;Tail Data;};
template<class Tail,std::uintptr_t Primary,std::uintptr_t Secondary>MoreAbilityCX<Tail>* StartMoreCX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<MoreAbilityCX<Tail>*>(self);result->Header.Primary=reimpl::at<void>(Primary);result->Header.Secondary=reimpl::at<void>(Secondary);return result;
}
void EmptyStringMoreCX(InlineStringMoreCX& text) {std::memset(text.Storage,0,8);text.Length=0;text.Capacity=15;}
}
namespace leaf {
void* Construct_Infection_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Infection_Table(self);auto* result=static_cast<MoreAbilityCX<InfectionTailCX>*>(self);auto& data=result->Data;
    data.First=0;data.Index=0xffffffff;data.Extra=0;EmptyStringMoreCX(data.Effect);data.Value=0;Clear_Pair16_Base(&data.Pair1b0);data.First1c0=0;data.Second1c8=0;data.Value1d0=0;Clear_Pair16_Base(&data.Pair1d8);return result;
}
REIMPL_REPLACE(0x1406cc4c0,Construct_Infection_CX);
void* Construct_Demolition_CX(void* self) {
    auto* result=StartMoreCX<DemolitionTailCX,0x1408c64f8,0x1408c6600>(self);auto& data=result->Data;
    data.First=0;data.Second=0;data.Value=0;Clear_Pair16_Base(&data.Pair);data.Enabled=1;data.Other=0;data.Last=0;result->Header.Enabled=1;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406f6500,Construct_Demolition_CX);
void* Construct_Force_Healing_CX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<MoreAbilityCX<HealingTailCX>*>(self);engine::abilities::Install_Healing_Table(self);auto& data=result->Data;
    data.First=0;data.Second=0;data.Flag=0;EmptyStringMoreCX(data.Effect);for(auto& color:data.Color)color=0x3f800000;result->Header.Enabled=1;result->Header.Kind=5;return result;
}
REIMPL_REPLACE(0x1406fb7d0,Construct_Force_Healing_CX);
void* Construct_Galaxy_Wide_Upgrade_CX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<MoreAbilityCX<UpgradeTailCX>*>(self);engine::abilities::Install_Galaxy_Upgrade_Table(self);Clear_Pair16_Base(&result->Data.First);Clear_Pair16_Base(&result->Data.Second);result->Header.Enabled=1;result->Header.Kind=3;return result;
}
REIMPL_REPLACE(0x1406ff460,Construct_Galaxy_Wide_Upgrade_CX);
void* Construct_Garrison_Upgrade_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Garrison_Upgrade_Table(self);auto* result=static_cast<MoreAbilityCX<GarrisonTailCX>*>(self);result->Data.Flag=0;try{Construct_NameRef_Vector_Register_Flag(result->Data.References);}catch(...){game::Destroy_Special_Ability(self);throw;}return result;
}
REIMPL_REPLACE(0x1406ffb40,Construct_Garrison_Upgrade_CX);
void* Construct_Generic_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<MoreAbilityCX<GenericTailCX>*>(self);engine::abilities::Install_Generic_Table(self);auto& data=result->Data;
    data.Scale=0x3f800000;data.Pair=0;data.Extra=0;data.Enabled=1;data.Index=0xffffffff;data.Multiplier=0x3f800000;try {new (&data.Sound) SFXEventReferenceClass;}catch(...){game::Destroy_Special_Ability(self);throw;}result->Header.Enabled=1;result->Header.Kind=9;return result;
}
REIMPL_REPLACE(0x1406ffff0,Construct_Generic_Attack_CX);
void* Construct_Grenade_Attack_CX(void* self) {
    game::Construct_Special_Ability(self);auto* result=static_cast<MoreAbilityCX<GrenadeTailCX>*>(self);engine::abilities::Install_Grenade_Table(self);auto& data=result->Data;
    engine::factions::Install_Interpolator_Table(&data);data.Flag=0;data.First=0;data.Second=0;data.Third=0;data.Fourth=0;data.Enabled=0;Clear_Pair16_Base(&data.Pair);EmptyStringMoreCX(data.Bone);data.Last=0;result->Header.Enabled=1;result->Header.Kind=9;data.Index=0xffffffff;data.Extra=0;return result;
}
REIMPL_REPLACE(0x140700680,Construct_Grenade_Attack_CX);
void* Construct_Hack_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Hack_Table(self);auto* result=static_cast<MoreAbilityCX<HackTailCX>*>(self);auto& data=result->Data;
    data.First=0;std::uint64_t preservedSSO;std::memcpy(&preservedSSO,reinterpret_cast<const std::uint8_t*>(&data.Effect)+8,8);new (&data.Effect) std::string;std::memcpy(reinterpret_cast<std::uint8_t*>(&data.Effect)+8,&preservedSSO,8);std::memset(&data.Effect,0,8);
    // The native misspelling is part of the effect's asset identifier.
    try{Assign_String_TA(&data.Effect,"Hack_Electicity_Zaps",20);}catch(...){data.Effect.~basic_string();game::Destroy_Special_Ability(self);throw;}
    EmptyStringMoreCX(data.OtherEffect);data.Bone.Capacity=15;data.Bone.Length=8;const std::uint64_t bone=0x7465727275545f42;std::memcpy(data.Bone.Storage,&bone,8);data.Bone.Storage[8]=0;data.Count=1;data.Scale=0x3f800000;Clear_Pair16_Base(&data.Pair);result->Header.Enabled=1;result->Header.Kind=11;return result;
}
REIMPL_REPLACE(0x140701150,Construct_Hack_CX);
}
