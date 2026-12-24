#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t alSimpleScene_Remove_Renderable_MR(void* self,void* object); // 0x1401b3540
std::uintptr_t alSimpleScene_Clear_Culling_MR(void* self); // 0x1401b3c70
std::uintptr_t GUIGadgetTrackbarSliderClass_Set_Opacity_MR(void* self,float opacity); // 0x1401d7a10
std::uintptr_t GUIGadgetCustomImageClass_Set_Opacity_MR(void* self,float opacity); // 0x1401eb7e0
std::uintptr_t GUIGadgetProgressbarClass_Reset_Color_MR(void* self); // 0x1401f2a80
void* DrawRectClass_Delete_MR(void* self,std::uint32_t flags); // 0x14026c710
std::uintptr_t DrawRectClass_Set_Position_MR(void* self,float x,float y); // 0x14026c8c0
std::uintptr_t LandTeamContainerLocomotorBehaviorClass_Forward_Position_MR(void* self,const float* position); // 0x1405ade20
std::uint32_t TeamLocomotorBehaviorClass_Has_Active_Orders_MR(void* self); // 0x14062fa00
float CombatantBehaviorClass_Max_Ability_Value_MR(void* self); // 0x1406387a0
bool CombatantBehaviorClass_Any_Ability_Flag_MR(void* self); // 0x140638860
bool Evaluate_Planet_Max_Ratio_MR(void* self,void* context,double* out); // 0x14065aec0
bool Evaluate_Planet_Target_Flag_MR(void* self,void* context,double* out); // 0x14065bbd0
bool RetreatPreventionAbilityClass_Remove_Matching_MR(void* self,void* object,void* other); // 0x14070d460
void* SpaceAmbushBlockStatus_Delete_MR(void* self,std::uint32_t flags); // 0x14073a000
bool LocomotorCommonClass_Can_Replace_Collision_MR(void* self,std::uint32_t id); // 0x14042c7d0
}
