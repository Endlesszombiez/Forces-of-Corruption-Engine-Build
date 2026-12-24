#pragma once
#include <cstdint>

namespace leaf {
void* Destroy_Terrain_Decal_NH(void* self); // 0x14014ef40
std::uint32_t Query_Mesh_Triangles_NH(void* self, void* query); // 0x140188630
void Emit_Render_Layers_NH(void* self, void* unused, const std::uint32_t* source); // 0x140191b10
void Classify_Terrain_Renderables_NH(void* self, const void* const* view, std::uint32_t* totals); // 0x140191d90
void* Construct_Al_Scene_NH(void* self); // 0x140199480
std::uint32_t Query_Terrain_Patches_NH(void* self, const float* ray, void* hit); // 0x1401b7060
void Set_Terrain_Camera_Bounds_NH(void* self, const float* first, const float* second); // 0x1401b73a0
void Get_Terrain_Patch_Bounds_NH(void* self, float* horizontal, float* vertical); // 0x1401b74e0
std::uint32_t Construct_Perspective_Frustum_NH(void* self, const void* transform, const float* first, const float* second, float near_distance, float far_distance); // 0x140232c50
float Evaluate_Real_SH_NH(std::int32_t degree, std::int32_t order, float theta, float phi); // 0x140236060
void Evaluate_SH_Angles_NH(const float* coefficients, float theta, float phi, float* color); // 0x140237330
bool Intersect_Triangle_Segment_NH(const void* self, const void* ray, float* point, float* fraction); // 0x140237ed0
void* Construct_Identity_Work_NH(void* self); // 0x1402d1b60
void Destroy_Deferred_Map_Pairs_NH(void* self); // 0x1403bc7c0
bool Check_Cached_File_Date_NH(const void* filename); // 0x1404748d0
}
