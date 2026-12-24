#pragma once
#include <cstdint>
namespace leaf {
void* Select_Type_With_Objects_CD(void* self); // 0x1405235b0
float Path_Length_After_CD(void* self, std::uint32_t index); // 0x14054f700
float Path_Length_Before_CD(void* self, std::uint32_t index); // 0x14054f870
void Release_Three_Dynamic_Buffers_CD(void* self); // 0x14055e1e0
void Refresh_Effect_Index_CD(void* self, std::int32_t index); // 0x1405c32a0
void Advance_Path_Distance_CD(void* self, float distance); // 0x1405c4760
bool Get_Path_Position_And_Direction_CD(void* self, float* position, float* direction); // 0x1405c4ee0
float Sum_Adjusted_Type_Cost_CD(void* self); // 0x1406c0450
float* Least_Threat_Cell_Position_CD(void* self, float* output, void* cells, std::uint64_t mask, void* player); // 0x1406552a0
}
