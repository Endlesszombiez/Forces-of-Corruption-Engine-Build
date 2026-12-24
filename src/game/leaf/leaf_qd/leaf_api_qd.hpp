#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Sound_Defaults_QD(); // 0x140014d60
std::int32_t Initialize_Motion_Defaults_QD(); // 0x140017400
void Reset_Mode_Selection_QD(); // 0x140037c30
bool Has_Inactive_Local_Object_QD(); // 0x14003afe0
void Swap_Inspection_Records_QD(void* first, void* second); // 0x14010dff0
std::uintptr_t Set_Model_Bounds_QD(void* self, const std::uint32_t* minimum, const std::uint32_t* maximum); // 0x14012db90
void* Create_Render_Target_QD(float x, float y); // 0x14013d0c0
void* Create_Depth_Buffer_QD(float x, float y); // 0x14013d1e0
void* Destroy_Particle_Group_QD(void* self); // 0x1401710c0
float Adjust_Timer_Nesting_QD(std::uint8_t enter); // 0x14017ac00
std::uint64_t Update_Preview_Back_Buffer_QD(void* self); // 0x140183990
std::uintptr_t Set_Render_Color_QD(const float* color); // 0x140196a70
bool Read_Aligned_Records_QD(void* self, void* source); // 0x14019eed0
std::uint32_t Create_Texture_From_Media_QD(void* device, const char* filename, void* output, std::uint32_t usage); // 0x1401aa1b0
std::uint32_t Copy_Art_Maps_QD(const void* source, const void* destination); // 0x1401bd210
void* Construct_Checkbox_QD(void* self); // 0x1401f0590
void* Construct_Progressbar_QD(void* self); // 0x1401f2250
void Clear_Connections_QD(void* self); // 0x140207c70
void Move_Keyed_Text_Range_QD(void* owner, void* begin, void* end, void* destination); // 0x1402506a0
void Tidy_Reference_Lists_QD(void* self); // 0x140259f90
std::int32_t Update_Player_Population_QD(void* self); // 0x140289010
std::uintptr_t Set_Local_Player_Values_QD(void* self, std::uint8_t detail); // 0x14028c600
float Effect_Visibility_QD(void* unused, void* effect); // 0x1402d4b00
} // namespace leaf
