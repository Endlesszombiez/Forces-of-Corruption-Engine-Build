#pragma once
#include <cstdint>
namespace engine::graphics {
void Destroy_Terrain_Renderer_Patch_Vector(void*);
void* Delete_Terrain_Renderer_Patch_Vector(void*,std::uint32_t);
void Destroy_Terrain_Pass_Vector(void*);
void Destroy_Terrain_Dual_Vector(void*);
void Destroy_Terrain_Height_Vector(void*);
void* Delete_Terrain_Pass_Vector(void*,std::uint32_t);
void* Delete_Terrain_Dual_Vector(void*,std::uint32_t);
void* Delete_Terrain_Height_Vector(void*,std::uint32_t);
}
