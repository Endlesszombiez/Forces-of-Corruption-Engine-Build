#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace engine::graphics {
class Terrain_Source;class Terrain_Decal;
void* Construct_Terrain_Decal(void*);
void* Destroy_Terrain_Decal(void*);
void* Delete_Terrain_Decal(void*,std::uint32_t);
// Opens/closes its own child10. Repeated fields overwrite, omitted fields retain
// old values; malformed input leaves all properties unchanged.
bool Load_Terrain_Decal_Properties(Terrain_Decal&,ChunkReaderClass&);
// Reads inside open container6. Stage new objects and pointer storage before
// appending to the source. Failure preserves old references/count/storage.
bool Load_Terrain_Decals(Terrain_Source&,ChunkReaderClass&);
}
