#pragma once
#include "renderable_mesh.hpp"
#include <array>
namespace engine::graphics {
// Exact144-byte general vertex input consumed by the existing mesh packers.
struct Benchmark_Vertex {float Position[3],Normal[3],Coordinates[8],Color[4],Tangent[2];std::byte Tail[64];};
static_assert(sizeof(Benchmark_Vertex)==144&&offsetof(Benchmark_Vertex,Coordinates)==0x18&&offsetof(Benchmark_Vertex,Color)==0x38&&offsetof(Benchmark_Vertex,Tangent)==0x48);
std::array<Benchmark_Vertex,4> Fill_Benchmark_Vertices() noexcept;
std::array<Benchmark_Vertex,3> Vertex_Benchmark_Vertices() noexcept;
// Return reference-count-zero renderables, matching the existing engine factory.
// Material and texture are borrowed; each published submesh retains a reference.
Renderable_Mesh* Create_Fill_Benchmark(std::int32_t quads,alD3dEffectInstance&,void* texture);
Renderable_Mesh* Create_Vertex_Benchmark(std::int32_t triangles,std::int32_t layers,alD3dEffectInstance&,void* texture);
}
