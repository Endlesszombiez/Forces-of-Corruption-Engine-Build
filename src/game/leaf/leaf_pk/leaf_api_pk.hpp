#pragma once
#include <cstdint>
namespace leaf {
void* Sift_Inspect_Record_Up_PK(void* base, std::int64_t hole, std::int64_t top, void* value, bool (*compare)(void*, void*)); // 0x14010d930
std::uint32_t Selection_Contains_Required_Types_PK(void* self, void* object); // 0x140451e20
float LandRetreatCoordinatorClass_Weight_PK(void* self); // 0x140535240
bool Projectile_Intersect_Terrain_PK(void* unused, void* object, const float* start, const float* end, void* result); // 0x1404d0630
float* Resolve_Position_Reference_PK(void* self, float* output, void* object); // 0x140583680
float* Compute_Avoidance_Side_PK(float* output, void* object, void* other, const float* direction, float scale); // 0x1405c71a0
std::uintptr_t Add_Object_Record_PK(void* unused, void* records, std::uint32_t kind, void* key, void* object, std::int32_t tag); // 0x1402de9f0
std::uint32_t alRenderableMesh_Intersect_PK(void* self, void* query); // 0x14014c520
std::uintptr_t Cinematic_Adjust_Distance_PK(void* self, float delta); // 0x1404ac520
std::uint32_t TeamBehaviorClass_Update_Bounds_PK(void* self, void* object, std::uint32_t frame); // 0x140405b10
std::uintptr_t alBlob_Set_Transform_PK(void* self, const float* position, float angle, const float* scale, float alpha); // 0x14013a460
std::int32_t Story_Sum_Selected_Population_PK(void* self, void* selected); // 0x1403cb080
}
