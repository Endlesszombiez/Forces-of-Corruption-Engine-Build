#pragma once
#include <cstdint>
namespace leaf {
float* Interpolate_Effect_Anchors_CM(void* self, const void* first, const void* second, float fraction, float* result, std::uint8_t alternate); // 0x14049a4b0
bool Has_Object_Theater_Entry_CM(void* self, void* object, std::uint8_t land); // 0x1404471b0
float Sample_Minimum_Path_Clearance_CM(void* self, const float* start, const float* end); // 0x1405a1490
bool Segment_Has_Path_Clearance_CM(void* self, const float* start, const float* end); // 0x14059fd90
bool Check_Path_Segment_CM(void* self, const float* start, const float* end, float distance, float* clear_distance); // 0x1405a50d0
float Probe_Perpendicular_Path_Clearance_CM(void* self, const float* position, const float* direction); // 0x1405a1660
void Offset_Endpoints_By_Model_Extent_CM(void* self, void* first, void* second, float* first_point, float* second_point); // 0x140569d50
float* Get_Offset_Bone_Position_CM(void* self, float* result, void* object); // 0x140443a90
float Path_Cell_Threat_Multiplier_CM(void* self, const std::int32_t* cell); // 0x1405a37d0
void Set_Muzzle_Flash_Visibility_CM(void* self, std::uint8_t visible); // 0x14071f050
float Interpolate_Wrapped_Angle_CM(float first, float second, float fraction); // 0x14063efd0
float* Interpolate_Wrapped_Angles_CM(float* result, float* first, float* second, float fraction); // 0x14063ea50
bool Region_Cell_Is_Passable_CM(void* self, const float* position, std::int32_t passability, std::int32_t region); // 0x14050e180
bool Collect_Group_Player_Objects_CM(void* self, void* player, void* output); // 0x140523810
float* Two_Object_Separation_CM(void* self, float* result, void* object, std::uint64_t context, float scale); // 0x1405c6ca0
}
