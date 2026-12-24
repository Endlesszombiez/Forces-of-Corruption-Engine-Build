#pragma once
#include <cstdint>

namespace leaf {
void* Construct_Line_Holder_OY(void* self,std::uint32_t kind); // 0x140046350
bool Copy_2D_Texture_OY(void* self,void* destination); // 0x14013e310
std::uintptr_t Clone_Material_Shader_OY(void* self,std::int32_t index); // 0x14014d4a0
std::uintptr_t Run_Global_Effect_OY(); // 0x140180d20
std::int32_t alD3dEffect_Set_Texture_OY(void* self,const char* parameter,void* texture); // 0x1401b0280
std::uintptr_t GUIGadgetComboboxClass_Reset_OY(void* self); // 0x1401e8340
std::uintptr_t GUIGadgetPushbuttonClass_Set_Opacity_OY(void* self,float alpha); // 0x1401f00b0
std::uintptr_t GUIGadgetCheckboxClass_Reset_OY(void* self); // 0x1401f0b80
void* Initialize_Timer_OY(void* self); // 0x1401fe220
std::uintptr_t Wait_For_Pending_OY(void* self,std::uint32_t timeout); // 0x140223e40
std::uint32_t ThreadClass_Entry_OY(void* argument); // 0x14022e400
std::uintptr_t SceneClass_Add_Model_OY(void* self,void* model); // 0x140266c80
std::uintptr_t SceneClass_Remove_Model_OY(void* self,void* model); // 0x140267c10
std::uintptr_t DrawRectClass_Queue_OY(void* self); // 0x14026c960
bool Is_Tactical_Mode_Ready_OY(void* self); // 0x14028ae40
void DynamicVectorRefClass_Clear_OY(void* self); // 0x14029c770
std::uintptr_t IconComponentClass_Destroy_OY(void* self); // 0x14034aed0
std::uintptr_t Set_Behavior_Enabled_OY(void* self,std::int32_t id,std::uint8_t enabled); // 0x140393570
std::uintptr_t Attach_Pending_Scene_OY(void* self); // 0x1403dd790
void Dispatch_Story_Dialog_OY(void* value,std::uint32_t number); // 0x14047e2c0
std::uintptr_t HeroClashManagerClass_Remove_Object_OY(void* self,void* object); // 0x14056c4c0
std::uintptr_t AIBudgetClass_Clear_Categories_OY(void* self); // 0x140615680
std::uintptr_t StunnableBehaviorClass_Clear_Flag_OY(void* self); // 0x140647170
void* MovementBlockStatus_Delete_OY(void* self,std::uint32_t flags); // 0x1406aeb70
} // namespace leaf
