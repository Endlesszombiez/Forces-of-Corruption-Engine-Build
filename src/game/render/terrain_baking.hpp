#pragma once
#include <cstdint>
class alD3dRenderTarget;
class alD3dDepthBuffer;
namespace engine::graphics {
// Serialized render-thread owner, with recovered initial byte1. The legacy
// target refresh switch has no current source writer; preserve raw values.
std::uint8_t& Terrain_Bake_Target_Refresh() noexcept;
alD3dRenderTarget* Ensure_Terrain_Bake_Target(void* renderer);
alD3dDepthBuffer* Ensure_Terrain_Bake_Depth(void* renderer);
// Borrow terrain/materials/patch geometry. Renderer owns cached targets; patch
// owns its published texture reference. Call outside any active render scene.
// Publish only after draw/copy/mip generation and state restoration succeed.
bool Bake_Terrain_Patch_Texture(void* patch);
bool Bake_Terrain_Renderer_Textures(void* renderer);
}
