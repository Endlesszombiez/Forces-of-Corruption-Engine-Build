#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace engine::graphics {
// Consume the already open cell chunk (1: legacy, 5: current). The caller owns
// chunk closure and must serialize renderer recreation before drawing. Header
// count is used only by format 5. Invalid sizes/short input return false without
// publishing cells or normals; allocation failure propagates with the same guarantee.
// Legacy records retain height/material and default flags to ff (the old CRT
// path); process-heap flags now receive that same defined value. Current records
// preserve all four bytes. Source vector tables and allocation flags survive.
bool Load_Terrain_Cell_Chunk(void*,ChunkReaderClass&,std::int32_t header_count);
}
