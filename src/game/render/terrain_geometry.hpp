#pragma once
#include "terrain_patch.hpp"
#include "terrain_geometry_api.hpp"
#include <array>
namespace engine::graphics {
struct Terrain_Patch_Vertex {float Position[3],Normal[3];std::uint32_t Color;float U,V;};
static_assert(sizeof(Terrain_Patch_Vertex)==36&&offsetof(Terrain_Patch_Vertex,Color)==24&&offsetof(Terrain_Patch_Vertex,U)==28);
std::array<std::int32_t,4> Terrain_Patch_Rectangle(const Terrain_Query_Data&,std::int32_t,std::int32_t);
// Render-thread operations. Publish complete buffers, masks and pass lists;
// failed rebuilds keep old resources and retain dirty flags for retry.
}
