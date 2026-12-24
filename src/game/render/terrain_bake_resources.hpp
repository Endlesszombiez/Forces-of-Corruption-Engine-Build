#pragma once
#include <cstddef>
#include <cstdint>
class alD3dRenderTarget;
class alD3dDepthBuffer;
namespace engine::graphics {
struct Terrain_Bake_Resources {
    std::byte Prefix[0x3f0];
    std::uint32_t Resolution,Reserved;
    alD3dRenderTarget* Target;
    alD3dDepthBuffer* Depth;
};
static_assert(offsetof(Terrain_Bake_Resources,Target)==0x3f8&&offsetof(Terrain_Bake_Resources,Depth)==0x400);
Terrain_Bake_Resources& Terrain_Bake_Resources_For(void* object);
}
