#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t ForceConfuseAbility_Validate_RE(void* self); // 0x1407173d0
std::uintptr_t HeroAssassinAbility_Validate_RE(void* self); // 0x140702f20
std::uintptr_t ForceWhirlwindAbility_Validate_RE(void* self); // 0x1406ff020
std::uintptr_t ForceLightningAbility_Validate_RE(void* self); // 0x1406fdf50
std::uintptr_t BuzzDroidsAbility_Validate_RE(void* self); // 0x14071c670
std::uintptr_t EarthquakeAttackAbility_Validate_RE(void* self); // 0x1406f7870
std::uintptr_t GenericAttackAbility_Validate_RE(void* self); // 0x1406f8970
void Enable_Internet_Start_Button_RE(); // 0x14002b720
void* SpecialAbilityAction_Copy_RE(void* source); // 0x14071f3d0
void* TeletypeText_Copy_RE(void* source); // 0x1402783d0
void AIPlanningSystem_Initialize_Objects_RE(void* self); // 0x1406bb1a0
std::uint32_t ObjectPerceptualEvaluator_Load_RE(void* self,void* input); // 0x1406d8120
std::uint32_t LocationPerceptualEvaluator_Load_RE(void* self,void* input); // 0x14072fa10
std::uint8_t LocationPerceptualEvaluator_Save_RE(void* self,void* output,std::uint8_t mode); // 0x140730300
std::uint8_t PlanetAITargetLocation_Save_RE(void* self,void* output); // 0x140665d80
std::uint8_t StoryEventEnter_Save_RE(void* self,void* output); // 0x140463690
bool StoryEventHeroMove_Matches_RE(void* self,void* hero,void* destination); // 0x140452710
bool StoryEventEnter_Matches_RE(void* self,void* object,void* destination); // 0x1404529f0
void Set_Sampling_Projection_RE(void* self,std::int32_t x,std::int32_t y,std::int32_t samples,std::int32_t scale); // 0x14014fb60
std::uint32_t Utf8_Complete_Character_Bytes_RE(void*,std::uint8_t* state,const std::uint8_t* begin,const std::uint8_t* end,std::uint64_t count); // 0x1405826b0
} // namespace leaf
