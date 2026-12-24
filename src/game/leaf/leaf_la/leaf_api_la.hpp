#pragma once
#include <cstdint>

namespace leaf {
bool Add_Object_To_Grid_LA(void* self, void* object, std::int32_t x, std::int32_t y); // 0x1404fa540
void* Construct_Collision_System_LA(void* self); // 0x1405045e0
void* Erase_Buffer_Map_Range_LA(void* self, void* first, void* last); // 0x14050afe0
void Clear_Collision_Arrays_LA(void* self); // 0x14050e3b0
std::uint8_t Save_Object_Order_LA(void* self, void* stream); // 0x140523440
bool Prune_Coordinator_Lists_LA(void* self); // 0x140527dd0
void* Construct_Eleven_Tree_Settings_LA(void* self); // 0x140535cb0
bool Get_Path_Direction_LA(void* self, std::uint32_t id, std::int32_t step, float* out); // 0x140538510
float Minimum_Matching_Value_LA(void* self, void* key); // 0x14054dc00
void* Construct_Hint_State_LA(void* self); // 0x1405a6740
std::uint8_t Save_Hint_Flags_LA(void* writer, void* self, std::uint32_t chunk, std::uint32_t flags, void* context, std::uint32_t mode); // 0x1405a8370
void* Construct_AIHintZone_LA(void* self); // 0x1405a8cc0
float* Get_Collision_Facing_LA(void* self, float* out, void* object); // 0x1405c74b0
void Advance_Velocity_LA(void* self, float target, float* residual); // 0x1405c9360
void Advance_Pitch_Yaw_LA(void* self, float delta, float* residual); // 0x1405c95a0
bool Get_Steering_Point_LA(void* self, void* target, const float* position, const float* direction, bool use_path, float distance, float* out); // 0x1405ca860
bool Is_Point_Within_Facing_LA(void* self, const float* point, const float* origin, const float* angles, float yaw_limit, float pitch_limit, float range_squared, float* yaw, float* pitch); // 0x1405cb1f0
void Destroy_Seven_Strings_LA(void* self); // 0x1405ec090
double Average_Effect_Values_LA(void* key, void* owner, std::uint64_t id); // 0x1405f1f90

void Release_Byte_Buffer_Node_LA_Entry(void* list, void* node); // 0x1405039c0
void Prune_Eleven_Lists_LA_Entry(void* self); // 0x1405369e0
bool Copy_Next_Path_Point_LA_Entry(void* self, float* out); // 0x1405c54c0
}
