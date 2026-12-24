#pragma once
#include <cstdint>

namespace leaf {
void* Delete_Renderable_Plane_ACM(void* self, std::uint32_t flags); // 0x1407df410
void* Delete_Renderable_Plane_Cull_ACM(void* self, std::uint32_t flags); // 0x1407df400
void* Delete_Renderable_Plane_Links_ACM(void* self, std::uint32_t flags); // 0x1407df3f4
void Reserve_Plane_Vertices_ACM(void* self, std::uint64_t capacity); // 0x1407dffe0
void* Construct_Plane_Vectors_ACM(void* self); // 0x1407df380
void* Construct_Renderable_Plane_ACM(void* self); // 0x1407ddfc0
void Assign_Cable_Description_ACM(void* self, const void* source); // 0x1407b3a30
void* Copy_Construct_Renderable_Plane_ACM(void* self, const void* source); // 0x1407de070
void* Clone_Renderable_Plane_ACM(void* self); // 0x1407de280
void Grow_Plane_Vertices_ACM(void* self, std::uint64_t count); // 0x1407df1f0
void Compute_Cable_Bounds_ACM(void* self, void* output); // 0x1407b1e00
void Build_Color_Blend_Table_ACM(const std::uint32_t* first, const std::uint32_t* second, std::uint32_t* output); // 0x1407db510
void* Construct_Fog_Grid_ACM(void* self); // 0x1407da510
std::uint32_t Save_Cable_ACM(void* self, void* writer); // 0x1407b0590
}
