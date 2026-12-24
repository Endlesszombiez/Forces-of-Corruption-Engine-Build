#pragma once
#include <cstdint>

namespace leaf {
// Original function-local query atb39420; borrowed process-wide0x48 storage.
void* Space_Path_Search_Query_ZK();
std::uint32_t Query_Braking_Segment_ZK(void* self, void* query, std::int32_t move, float speed); // 0x14059a630
bool Adjust_Path_Cost_ZK(void* self, float* cost, std::int32_t move, void* query, float speed); // 0x140599380
void Draw_Debug_Path_ZK(void* self, void* path); // 0x140599b60
std::uint32_t Reconstruct_Path_ZK(void* self, void* chain, void* output); // 0x140597dc0
bool Search_Path_ZK(void* self, void* request, void* output, std::uint32_t* progress); // 0x14059a900
bool Build_Coordinator_Path_ZK(void* self, void* reference, const float* position, std::uint32_t orders); // 0x140417520
}
