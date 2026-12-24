#pragma once
#include "mesh_support.hpp"
#include "effect_serialization.hpp"
#include <string>
class ChunkReaderClass;
namespace engine::graphics {
// View of the recovered alRenderableMesh fields; the prefix includes its real
// RefCountClass/Renderable bases. This view does not construct those bases.
struct Renderable_Mesh_Fields {
 std::byte Prefix[0x30];std::uint8_t Flags,Mesh_Flags;std::byte Gap32[0x92];
 std::int32_t Alternate;std::string Name;Mesh_Submeshes Submeshes;
 float Centre[3],Half_Extent[3];std::int32_t First_Bone,LOD;
};
static_assert(sizeof(Renderable_Mesh_Fields)==0x120&&offsetof(Renderable_Mesh_Fields,Name)==0xc8&&offsetof(Renderable_Mesh_Fields,Submeshes)==0xe8&&offsetof(Renderable_Mesh_Fields,Centre)==0x100&&offsetof(Renderable_Mesh_Fields,First_Bone)==0x118);
struct Model_Load_Options {Effect_Instance_Load_Options Material{};bool Low_Memory=false;};
// Inside a0x400 renderable chunk. S_OK publishes a complete replacement;
// S_FALSE accepts a worker snapshot for renderer Before completion. Worker
// targets must be live owned RefCountClass-derived renderables at offset0.
// Failures preserve the target; cache loads remain owned by their caches.
// Texture cache and diagnostic context must outlive accepted queued requests.
// A newer request supersedes older queued requests for the same target.
HRESULT Load_Renderable_Mesh(void*,ChunkReaderClass&,const Model_Load_Options&) noexcept;
}
namespace leaf {bool Load_Renderable_Mesh_WK(void*,void*);}
