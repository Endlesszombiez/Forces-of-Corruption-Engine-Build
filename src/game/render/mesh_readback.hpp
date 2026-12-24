#pragma once
#include "mesh_render.hpp"
#include <d3d9.h>
namespace engine::graphics {
struct Mesh_Point {float X,Y,Z;};
struct Mesh_CPU_Arrays {
 game_stl::Vector<Mesh_Point> Positions,Normals;
 game_stl::Vector<std::uint16_t> Indices;
};
struct Mesh_Readback_View {
 Mesh_Geometry Geometry;
 float Centre[3],Half_Extent[3];
 Mesh_CPU_Arrays CPU;
};
static_assert(sizeof(Mesh_Point)==12 && sizeof(Mesh_CPU_Arrays)==0x48);
static_assert(offsetof(Mesh_Readback_View,Centre)==0xa8 && offsetof(Mesh_Readback_View,Half_Extent)==0xb4 && offsetof(Mesh_Readback_View,CPU)==0xc0 && sizeof(Mesh_Readback_View)==0x108);
void Clear_Mesh_CPU_Arrays(void* arrays) noexcept;
void Update_Mesh_Bounds(void* mesh) noexcept;
// Decode and publish all CPU arrays and bounds together. A failed allocation,
// lock or unlock retains the previous arrays and bounds. Every acquired lock
// receives an unlock call; the service reports driver failures to its caller.
HRESULT Read_Mesh_CPU_Arrays(void* mesh);
// The recovered entry returns false even after successful extraction.
bool Read_Mesh_CPU_Arrays_Entry(void* mesh);
}
