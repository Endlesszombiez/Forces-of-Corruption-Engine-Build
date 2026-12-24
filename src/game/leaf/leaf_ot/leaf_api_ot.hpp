#pragma once
#include <cstdint>
namespace leaf {
void* Assign_Overlay_Record_OT(void* destination, const void* source); // 0x140046bd0
std::uint32_t Lua_Userdata_Clear_Native_OT(void* state); // 0x14024a7f0
void* Copy_Reference_Pointers_OT(void* first, void* last, void* destination); // 0x1402509f0
std::uintptr_t TextureRectClass_Reload_OT(void* object); // 0x1402605d0
std::uintptr_t CommandBar_Set_Selection_OT(void* object, std::int32_t selection, std::uintptr_t context); // 0x140307860
bool GameObject_Can_Move_OT(void* object); // 0x14039a390
bool GameObject_Shares_Hero_Clash_OT(void* object, void* other); // 0x14039a540
std::uintptr_t GameObject_Remove_Mode_Reference_OT(void* object); // 0x1403a5630
std::uintptr_t LocomotorCommonClass_Face_Object_OT(void* object, void* target); // 0x14042d7b0
void* Copy_Build_Task_Pointers_OT(void* first, void* last, void* destination); // 0x1404d10f0
float Get_Mode_Scaled_Value_OT(void* object); // 0x140540070
std::uintptr_t Object_Targeting_Query_OT(void* object, void* other, std::uintptr_t context); // 0x140567350
std::uintptr_t TaskForceClass_Set_Definition_OT(void* object, void* definition, std::uintptr_t context); // 0x1405fd2c0
void* Create_Space_Location_Evaluator_OT(); // 0x1406d1d00
void* Create_Space_Ship_Evaluator_OT(void* owner, void* target); // 0x1406d27f0
void* Create_Space_Game_Evaluator_OT(); // 0x1406d3690
}
