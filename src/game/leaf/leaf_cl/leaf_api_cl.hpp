#pragma once
#include <cstdint>
#include <string>
namespace leaf {
bool Find_Active_Type_Ability_CL(void* object, std::uint32_t* ability); // 0x14039af50
std::uint32_t Count_Destroyed_Level_Hardpoints_CL(void* object); // 0x14038e030
void* Nearest_Hardpoint_CL(void* object, const float* position, std::uint8_t include_destroyed, std::uint8_t include_inactive); // 0x140394a80
void* Station_Type_For_Remaining_Level_CL(void* object, std::int32_t* level); // 0x140397540
float* Average_Contained_Position_CL(void* behavior, float* result); // 0x140404aa0
void* Find_SFX_By_Alias_CL(void* registry, const std::string* name); // 0x1402d4a00
void* Find_Cinematic_By_Alias_CL(void* registry, const std::string* name); // 0x140320b90
bool Attach_To_Named_Bone_CL(void* controller, void* object); // 0x14034d3b0
void Set_Focused_Model_CL(void* state, void* object); // 0x1403c3ae0
bool Set_Object_Animation_CL(void* object, std::int32_t animation, std::uint32_t variation, float blend); // 0x1403a8ed0
bool Begin_Planet_Corruption_CL(void* context, void* planet, void* unused, float scale, std::int32_t owner); // 0x1403f6810
bool Planet_Corruption_Allows_Target_CL(void* unused, void* planet, void* target); // 0x1403fa270
}
