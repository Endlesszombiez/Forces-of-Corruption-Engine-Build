#pragma once
#include <cstdint>
#include <string>
namespace leaf {
float Projected_Overlap_Ratio_BT(const void* first, const void* second, const float* direction); // 0x14020d830
void* Load_Texture_Wrapper_BT(const char* name, std::uint8_t allow_default, std::uint8_t option); // 0x14025e990
void* Construct_Camera_BT(void* self); // 0x140261470
void Translate_Camera_Local_BT(void* self, const float* offset); // 0x140261c90
std::int32_t Decrement_Pause_Count_BT(void* self, std::uint8_t reset); // 0x14028c720
void Collect_Players_With_Flag_BT(void* self, std::int32_t index, void* output); // 0x140294910
std::int32_t Count_Active_Players_BT(void* self); // 0x140294af0
void* Assign_Dword_Vector_BT(void* self, const void* source); // 0x14029b2c0
void Rotate_Matrix_Y_BT(void* self, float radians); // 0x1402cf9e0
void Story_Hero_Landed_BT(void* self, void* planet, void* hero); // 0x1403284c0
void Register_Named_Object_Effect_BT(void* self, const std::string* name, void* object); // 0x140355ca0
void Stop_Object_State_Sounds_BT(void* self, float fade); // 0x140392410
}
