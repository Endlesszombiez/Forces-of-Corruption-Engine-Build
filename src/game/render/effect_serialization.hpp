#pragma once
#include "game/render/effect_globals.hpp"
#include "game/render/effect_instance.hpp"
#include "game/render/texture_cache.hpp"
class ChunkReaderClass;
namespace engine::graphics {
struct Effect_Instance_Load_Options {
 Effect_Load_Options Shader{};bool May_Load=true;bool Low_Detail_Textures=false;
 const char* Low_Detail_Texture=nullptr;Texture_Cache* Textures=nullptr;
};
// Reader is inside the instance's enclosing chunk. Failure preserves the target;
// cache loads performed while staging remain owned by their native caches.
HRESULT Load_Effect_Instance(alD3dEffectInstance& target,ChunkReaderClass& reader,const Effect_Instance_Load_Options& options) noexcept;
HRESULT Create_Loaded_Effect_Instance(ChunkReaderClass& reader,const Effect_Instance_Load_Options& options,alD3dEffectInstance** output) noexcept;
void Load_Serialized_Numeric(alD3dEffectInstance& target,ChunkReaderClass& reader,Instance_Parameter_Kind kind);
void Load_Serialized_Texture(alD3dEffectInstance& target,ChunkReaderClass& reader,const Effect_Instance_Load_Options& options);
}
