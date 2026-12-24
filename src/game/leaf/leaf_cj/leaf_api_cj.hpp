#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Faction_Reference_CJ(void* self); // 0x1404c3830
float* Find_Least_Threat_Cell_CJ(void* self, float* result, const float* rectangle, std::uint64_t category_mask, void* player); // 0x140655070
void Update_Holster_Weapon_Transform_CJ(void* self, void* object); // 0x140635950
bool Check_Subdivided_Path_Segment_CJ(void* self, const float* start, std::int32_t start_region, const float* end, std::int32_t end_region, float distance, float* clear_distance); // 0x1405a5810
bool Target_In_Weapon_Angles_CJ(void* self, const float* target); // 0x140631a00
void Trim_Path_To_Distance_CJ(void* self, float distance); // 0x14054e780
}
