#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t GalacticPlayerPerceptualEvaluatorClass_Save_RF(void* self, void* output, std::uint8_t mode); // 0x14066d5a0
std::uint32_t PlayerPerceptualEvaluatorClass_Load_RF(void* self, void* input); // 0x1406e0e70
std::uint32_t SpaceModeClass_Save_RF(void* self, void* output, std::uint8_t mode); // 0x1404d89a0
void* PlanDefinitionClass_Delete_RF(void* self, std::uint32_t flags); // 0x14066ed20
std::uint8_t StoryEventObjectiveTimeoutClass_Save_RF(void* self, void* output); // 0x140463910
std::uint8_t StoryEventConstructLevelClass_Save_RF(void* self, void* output); // 0x140463310
std::uint8_t StoryEventAINotificationClass_Save_RF(void* self, void* output); // 0x140462da0
std::uint8_t HintPerceptualEvaluatorClass_Save_RF(void* self, void* output, std::uint8_t mode); // 0x1406df180
void SpawnAbilityClass_Validate_RF(void* self); // 0x14071e5b0
void BerserkerAbilityClass_Validate_RF(void* self); // 0x140713850
void RedirectBlasterAbilityClass_Validate_RF(void* self); // 0x14070a0d0
void ArcSweepAttackAbilityClass_Validate_RF(void* self); // 0x1406ef580
std::uint32_t Codecvt_Utf8_Out_RF(void*, std::uint8_t* state, const std::uint16_t* first, const std::uint16_t* last, const std::uint16_t** next, std::uint8_t* output, std::uint8_t* output_end, std::uint8_t** output_next); // 0x140582920
std::uint32_t Codecvt_Utf8_In_RF(void*, std::uint8_t* state, const std::uint8_t* first, const std::uint8_t* last, const std::uint8_t** next, std::uint16_t* output, std::uint16_t* output_end, std::uint16_t** output_next); // 0x1405824a0
void* PlayerWrapper_Delete_RF(void* self, std::uint32_t flags); // 0x1406018a0
std::uint32_t AIFreeStoreClass_Remove_RF(void* self, void* argument); // 0x1404d5000
bool StoryEventHeroMoveClass_Matches_RF(void* self, void* source, void* target); // 0x140452bb0
bool TacticalUnitAITargetLocationClass_Matches_RF(void* self, std::uint32_t flags, void* argument); // 0x140724ef0
bool LandPlayerPerceptualEvaluatorClass_Count_RF(void* self, void*, double* result); // 0x1406d3ff0
bool TacticalPlayerPerceptualEvaluatorClass_Sum_RF(void* self, void* context, double* result); // 0x140736320
} // namespace leaf
