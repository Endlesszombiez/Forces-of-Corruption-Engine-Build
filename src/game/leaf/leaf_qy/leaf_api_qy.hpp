#pragma once
#include <cstdint>
namespace leaf {
bool GameForcePerceptualEvaluatorClass_Load_QY(void* self,void* input); // 0x1406e3fd0
bool CableAttackAbilityClass_Can_Target_QY(void* self,void* source,void* target); // 0x1406f2b40
void* AttackActionClass_Clone_QY(void* self); // 0x14071eb30
float LocomotorCommonClass_Acceleration_QY(void* self); // 0x14042c400
std::uint8_t TacticalObjectPerceptualEvaluatorClass_Save_QY(void* self,void* output,std::uint8_t mode); // 0x1406d8250
bool GrenadeAttackAbilityClass_Can_Target_QY(void* self,void* source,void* target); // 0x140700c10
std::uintptr_t ProximityMinesAbilityClass_Validate_QY(void* self); // 0x14071a9a0
void TargetingBehaviorClass_Replace_Target_QY(void* self,void* previous,void* replacement); // 0x140569310
std::uintptr_t Dialog_Button_Event_QY(void* self); // 0x14009acf0
std::uintptr_t ForceHealingAbilityClass_Validate_QY(void* self); // 0x1406fc980
std::uint8_t StoryEventDestroyClass_Save_QY(void* self,void* output); // 0x140463480
void* GUIGadgetComboboxClass_Delete_QY(void* self,std::uint32_t flags); // 0x1401e7920
float LocomotorCommonClass_Deceleration_QY(void* self); // 0x14042c4c0
std::uint32_t LandRetreatCoordinatorClass_Status_QY(void* self,std::int32_t owner); // 0x1405354d0
std::uint32_t LandModeClass_Save_Collections_QY(void* self,void* output,std::uint8_t skip); // 0x1403ba070
bool StoryEventEnterClass_Matches_QY(void* self,void* source,void* target); // 0x140452400
std::uintptr_t BattlefieldModifierAbilityClass_Validate_QY(void* self); // 0x1406f1850
void* alBlob_Clone_QY(void* self); // 0x14013b220
std::uintptr_t DrainLifeAbilityClass_Validate_QY(void* self); // 0x14071be70
std::uintptr_t IncomeStreamAbilityClass_Validate_QY(void* self); // 0x140703d00
}
