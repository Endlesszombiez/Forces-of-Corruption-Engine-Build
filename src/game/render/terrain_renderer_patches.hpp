#pragma once
#include "terrain_renderer_updates.hpp"
#include "terrain_patch.hpp"
#include <d3d9.h>
namespace engine::graphics {
// View of the renderer fields owned by patch-grid construction. The renderer
// interface and all shader, grid, tree, queue and target resources remain separate.
struct Terrain_Renderer_Patches {
 void* VTable=nullptr;Terrain_Query_Data* Terrain=nullptr;std::int32_t Columns=0,Rows=0;
 foundation::OwnedTrivialVector<Terrain_Patch*> Patches;
 std::uint32_t Vertex_Format=0,Reserved34=0;IDirect3DIndexBuffer9* Indices=nullptr;
 std::byte Gap40[0xd8]{};Terrain_Query_Tree* Tree=nullptr;
};
static_assert(sizeof(Terrain_Renderer_Patches)==0x120&&offsetof(Terrain_Renderer_Patches,Patches)==0x18&&offsetof(Terrain_Renderer_Patches,Indices)==0x38&&offsetof(Terrain_Renderer_Patches,Tree)==0x118);
// Requires terrain cells/materials/normal indices and a built patch tree. Borrow
// terrain/tree, own patches, their resources, pointer-array storage and shared IB.
// Failure leaves the existing grid intact; successful replacement releases it.
void Build_Terrain_Renderer_Patches(void*);
void Clear_Terrain_Renderer_Patches(void*) noexcept;
}
