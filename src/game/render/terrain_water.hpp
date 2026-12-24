#pragma once
#include "terrain_patch.hpp"
namespace engine::graphics {
struct Terrain_Water_Vertex {float Position[3],Normal[3];std::uint32_t Color,Extra;};
static_assert(sizeof(Terrain_Water_Vertex)==0x20&&offsetof(Terrain_Water_Vertex,Color)==0x18);
float Terrain_Water_Alpha(void*,float) noexcept;
// Render-thread operation. Empty output clears the previous buffers and returns
// false. Allocation exceptions or D3D failure preserve the previous mesh; callers
// must discard a pass when this function returns false. Rectangles use inclusive
// grid vertices, not cells, and must lie within the borrowed terrain.
bool Build_Terrain_Water_Mesh(void*,void*);
void Refresh_Terrain_Patch_Water(void*);
// Submit an existing native water mesh inside an active effect pass. Format is
// a vertex-type index, not an FVF. Empty patch water is a valid absent layer.
std::int32_t Draw_Terrain_Water_Pass(void*);
std::int32_t Draw_Terrain_Patch_Water(void*);
void Clear_Terrain_Water_Vertex_Scratch() noexcept;
void Clear_Terrain_Water_Index_Scratch() noexcept;
}
