#include "game/render/terrain_rendering.hpp"
#include "game/render/render_statistics.hpp"
#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
namespace {
struct TerrainEffectSetCT {std::uint8_t Gap0[0xc0];void* BlendEffect;};
static_assert(offsetof(TerrainEffectSetCT,BlendEffect)==0xc0);
struct TerrainBlendsCT {std::uint8_t Gap0[8];TerrainEffectSetCT* Effects;std::uint8_t Gap10[4];std::uint32_t Stride,Format;std::uint8_t Gap1c[4];void* Buffer;std::uint8_t Gap28[0x28];float Offset[2],Scale[2];std::uint8_t Gap60[0x10];void** Blends;std::int32_t Count;};
static_assert(offsetof(TerrainBlendsCT,Stride)==0x14 && offsetof(TerrainBlendsCT,Format)==0x18 && offsetof(TerrainBlendsCT,Buffer)==0x20);
static_assert(offsetof(TerrainBlendsCT,Offset)==0x50 && offsetof(TerrainBlendsCT,Scale)==0x58 && offsetof(TerrainBlendsCT,Blends)==0x70 && offsetof(TerrainBlendsCT,Count)==0x78);
struct BlendStatsCT {float Count;std::uint8_t Gap4[0x2c];};
static_assert(sizeof(BlendStatsCT)==0x30);
}
namespace leaf {
// Original name unknown. Bind the blend stream/effect, render every entry.
void Render_Terrain_Blends_CT(void* self) {
    engine::graphics::Render_Terrain_Layers(self);
}
}
