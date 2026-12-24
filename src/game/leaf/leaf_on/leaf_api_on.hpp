#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t alAssetManager_Clear_ON(void* self); // 0x140141e30
void* alLightSource_Destroy_ON(void* self); // 0x14014a840
void* alD3dEffectInstance_Destroy_ON(void* self); // 0x14018b270
void* alD3dEffectInstance_Delete_ON(void* self, std::uint32_t flags); // 0x14018c7a0
std::uint32_t alSimpleScene_Query_ON(void* self, void* query); // 0x1401b2950
std::uint32_t Lua_User_Value_Callback_ON(void* state, std::int32_t mode, std::uintptr_t unused, void* value, std::uint64_t bytes, void* script); // 0x14024bce0
std::uintptr_t TeletypeTextClass_Set_Color_ON(void* self, const void* color); // 0x140278b90
std::uint32_t Player_Modifier_State_ON(void* self); // 0x1402825e0
std::uintptr_t ModelComponentClass_Update_Screen_Bounds_ON(void* self); // 0x14034fb10
bool Evaluate_Recharge_Remaining_ON(void* self, void* argument, double* result); // 0x14065b800
bool Evaluate_Object_Group_Count_ON(void* self, void* argument, double* result); // 0x14065b920
bool Evaluate_Type_Count_ON(void* self, void* argument, double* result); // 0x14065c420
std::uint8_t RootLookupPerceptualEvaluatorClass_Save_ON(void* self, void* writer, std::uint8_t mode); // 0x1406df910
bool CableAttackAbilityClass_Activate_ON(void* self, void* source, void* target); // 0x1406f2850
}
