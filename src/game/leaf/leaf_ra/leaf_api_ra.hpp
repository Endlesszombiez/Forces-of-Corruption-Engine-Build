#pragma once
#include <cstdint>
#include <string>

namespace leaf {
bool MovingVsMovingCollision_Has_Action_RA(void* self); // 0x1406811c0
void* ReduceTechnologyPriceAbility_Destroy_RA(void* self,std::uint32_t flags); // 0x14070bd50
float* StoppedVsStoppedCollision_Separation_RA(void* self,float* result,void* object,std::uint64_t context); // 0x140686f80
void Destroy_Connection_Owner_RA(void* self); // 0x140207ac0
void TextComponent_Clear_RA(void* self); // 0x140355020
void* GalacticSabotageAbility_Destroy_RA(void* self,std::uint32_t flags); // 0x1405b18b0
std::uintptr_t Notify_Planet_Listeners_RA(void* self,void* name); // 0x14052fa40
void* HeroAssassinAbility_Destroy_RA(void* self,std::uint32_t flags); // 0x140702250
void* GUIGadgetText_Destroy_RA(void* self,std::uint32_t flags); // 0x1401edea0
void* PlanetPerceptualEvaluator_Destroy_RA(void* self,std::uint32_t flags); // 0x140659fc0
std::uintptr_t Named_Control_Slot11_RA(void* self,std::int32_t id,const std::string* name); // 0x1401c2a40
std::uintptr_t Query_Small_Interface_Data_RA(void* self); // 0x140178c40
void* BattlefieldModifierAbility_Destroy_RA(void* self,std::uint32_t flags); // 0x1406f0240
void* DrawLineSegment_Destroy_RA(void* self,std::uint32_t flags); // 0x140277dd0
void* TacticalBribeAbility_Destroy_RA(void* self,std::uint32_t flags); // 0x1405b0740
std::uint32_t Read_Registered_Reference_RA(void* self,void** out); // 0x1405847f0
void* ArcSweepAttackAbility_Destroy_RA(void* self,std::uint32_t flags); // 0x1406eeba0
std::uintptr_t BountyOnFactionAbility_Validate_RA(void* self); // 0x1406f2250
std::uintptr_t Copy_Texture_Records_RA(void*,void* begin,void* end,void* output); // 0x14014ece0
std::uintptr_t ShieldFlareAbility_Validate_RA(void* self); // 0x14071cc50
} // namespace leaf
