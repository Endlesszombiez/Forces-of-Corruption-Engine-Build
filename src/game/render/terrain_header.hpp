#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace engine::graphics {
class Terrain_Source;class Texture_Cache;
struct Terrain_Load_Counts {std::int32_t Cells=0,Materials=0;};
struct Terrain_Header_Dimensions {std::int32_t Width=0,Height=0;};
// Reads inside already-open chunk0. Retains omitted source properties/counts;
// requires valid dimensions. Malformed input or allocation failure preserves
// all source fields, names and output counts/dimensions. Does not resize arrays
// or recreate the renderer: caller serializes those operations after success.
bool Load_Terrain_Header(Terrain_Source&,ChunkReaderClass&,Terrain_Load_Counts&,Terrain_Header_Dimensions&);
// Start-of-load reset keeps string capacities, matching the source loader.
void Reset_Terrain_Load_Textures(Terrain_Source&);
// Stage and retain every named/fallback texture before publication. Lookup or
// allocation failure leaves existing references and reciprocal unchanged. Cache
// entries can remain reusable after failure. Caller serializes renderer refresh.
void Resolve_Terrain_Load_Textures(Terrain_Source&,Texture_Cache&);
}
