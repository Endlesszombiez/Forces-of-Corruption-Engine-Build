#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Resolve_Tactical_Battle_MX(); // 0x1400dc8b0
std::intptr_t Center_Dialog_Procedure_MX(void* window, std::uint32_t message, std::uintptr_t, std::intptr_t parameter); // 0x140065920
void* alEmitter_Copy_MX(void* self, const void* source); // 0x14013b960
void* alEmitter_Clone_MX(void* self); // 0x14013be90
std::uint32_t Copy_Bink_To_Backbuffer_MX(void* movie); // 0x140179000
std::uintptr_t alD3dTransitionEffectLinearWipe_Destroy_MX(void* self); // 0x1401b1c10
std::uintptr_t GUIGadgetPushbuttonClass_Set_Enabled_MX(void* self,std::uint8_t enabled); // 0x1401f0110
std::uint8_t Translate_Key_MX(std::uint32_t key,std::int32_t state,void* layout); // 0x14020e0f0
std::uint32_t LuaScriptWrapper_Equals_MX(void* self,void* other); // 0x1402585f0
std::uintptr_t TeletypeTextClass_Set_Color_MX(void* self,const float* color); // 0x140278ad0
void* AILearningSystemDiagnosticsNodeClass_Delete_MX(void* self,std::uint32_t flags); // 0x1405865d0
std::uint32_t PlayerWrapper_Equals_MX(void* self,void* other); // 0x140602400
void* BlackMarketAbilityClass_Delete_MX(void* self,std::uint32_t flags); // 0x14061a2d0
std::uint32_t TeamLocomotorBehaviorClass_All_Slot57_MX(void* self); // 0x14062fb90
std::uint32_t TeamLocomotorBehaviorClass_All_Slot51_MX(void* self); // 0x140630060
std::uintptr_t TeamLocomotorBehaviorClass_Clear_Queued_MX(void* self,std::int32_t force); // 0x14062ffa0
std::uint32_t CombatantBehaviorClass_Apply_Rate_MX(void* self,void* target,float duration); // 0x140638590
void* ProductionBlockStatus_Delete_MX(void* self,std::uint32_t flags); // 0x140696710
void* SpaceMovementBlockStatus_Delete_MX(void* self,std::uint32_t flags); // 0x1407388e0
void* LandMovementBlockStatus_Delete_MX(void* self,std::uint32_t flags); // 0x14073bb70
} // namespace leaf
