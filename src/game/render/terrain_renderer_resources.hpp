#pragma once
#include "terrain_queries.hpp"
#include "terrain_geometry.hpp"
#include "effect_loading.hpp"
#include "effect_object.hpp"
#include "texture.hpp"
#include <d3d9.h>
namespace engine::graphics {
// Views into alD3dTerrainRender. The surrounding virtual interface, patches,
// shared patch index buffer, tree, draw queues and targets have separate owners.
struct Terrain_Renderer_Grid {
 void* VTable;Terrain_Query_Data* Terrain;std::byte Gap10[0x30];
 std::int32_t Triangle_Count,Vertex_Count;std::uint32_t Format,Stride;
 IDirect3DIndexBuffer9* Indices;IDirect3DVertexBuffer9* Vertices;
};
struct Terrain_Renderer_Effects {
 void* VTable;Terrain_Query_Data* Terrain;std::byte Gap10[0x50];
 alD3dEffect* Water;std::uint32_t Water_Generation;std::int32_t Reflection,Refraction,Bump0,Bump1,Base;
 std::uint64_t Water_Identity;alD3dTexture2D* Water_Copy;
 alD3dEffect* Lava;std::uint32_t Lava_Generation;std::int32_t Lava_Base,Lava_Crust,Lava_Bump;
 alD3dEffect* Ice;std::uint32_t Ice_Generation;std::int32_t Ice_Base,Ice_Reflection,Ice_Bump;
 alD3dEffect* Bump;std::uint32_t Bump_Generation;std::int32_t Diffuse,Blend,Normal;
 std::byte GapD8[0x20];alD3dEffect* Dual;alD3dEffect* Passability;alD3dEffect* Fog;
 std::uint32_t Fog_Generation;std::byte Gap114[0x2f4];alD3dEffect* Baked;
};
static_assert(sizeof(Terrain_Renderer_Grid)==0x60&&offsetof(Terrain_Renderer_Grid,Indices)==0x50&&offsetof(Terrain_Renderer_Grid,Vertices)==0x58);
static_assert(sizeof(Terrain_Renderer_Effects)==0x410&&offsetof(Terrain_Renderer_Effects,Water)==0x60&&offsetof(Terrain_Renderer_Effects,Water_Copy)==0x88);
static_assert(offsetof(Terrain_Renderer_Effects,Lava)==0x90&&offsetof(Terrain_Renderer_Effects,Ice)==0xa8&&offsetof(Terrain_Renderer_Effects,Bump)==0xc0);
static_assert(offsetof(Terrain_Renderer_Effects,Dual)==0xf8&&offsetof(Terrain_Renderer_Effects,Fog)==0x108&&offsetof(Terrain_Renderer_Effects,Baked)==0x408);
struct Terrain_Renderer_Tree {
 void* VTable;Terrain_Query_Data* Terrain;std::byte Gap10[0x108];Terrain_Query_Tree* Tree;
};
static_assert(offsetof(Terrain_Renderer_Tree,Tree)==0x118);
std::uint32_t Initialize_Terrain_Renderer_Tree(void*);
const char* Terrain_Shader_Name(unsigned index);
void Build_Terrain_Renderer_Grid(void*);
void Refresh_Terrain_Renderer_Effects(void*,int water_level);
void Refresh_Terrain_Renderer_Shaders(void*,const Effect_Load_Options&,bool may_load);
void Clear_Terrain_Renderer_Effects(void*) noexcept;
// End the renderer lifetime after queued work has been drained. Borrowed source
// terrain survives. Releases all renderer-owned resources and clears the dead
// interface pointer; no virtual call is valid after this operation.
void Destroy_Terrain_Renderer(void*) noexcept;
void* Delete_Terrain_Renderer(void*,std::uint32_t flags) noexcept;
}
