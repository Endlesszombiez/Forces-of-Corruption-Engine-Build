#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Load_Environment_Micros_MZ(void* object, void* input); // 0x1402cea90
std::uint32_t Load_Reference_Micros_MZ(void* object, void* input); // 0x140583f70
std::uint32_t Load_Registered_Micros_MZ(void* object, void* input); // 0x1406b4360
std::uint32_t Load_Record52_MZ(void* object, void* input); // 0x1402b1ad0
std::uint32_t Load_Indexed_Reference_Micros_MZ(void* object, void* input); // 0x1404edaa0
void* Construct_Cell_Mask_MZ(void* object, std::uint32_t kind, const float* top_left, const float* bottom_right, float width, float height); // 0x1404c0890
void Rebuild_Mode_Shared_Mask_MZ(void* object); // 0x14035e870
std::uint32_t Compare_Resolve_Strength_MZ(void* object, void* first_records, void* second_records); // 0x14060c010
void Destroy_Story_Members_MZ(void* object); // 0x140325f60
void Copy_Parameter_Bindings_MZ(void* object, void* first, void* last); // 0x14064c5c0
std::uint32_t Query_Terrain_Ray_Cache_MZ(void* object, std::int32_t x, std::int32_t y, const float* matrix, void* scene); // 0x140137560
} // namespace leaf
