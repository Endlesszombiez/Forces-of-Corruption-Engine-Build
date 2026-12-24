#pragma once
#include <cstdint>
namespace engine::graphics {
class Terrain_Ribbon;
void* Construct_Dynamic_Terrain_Track(void*);
void* Destroy_Dynamic_Terrain_Track(void*);
void* Delete_Dynamic_Terrain_Track(void*,std::uint32_t);
void* Delete_Dynamic_Terrain_Track_Secondary(void*,std::uint32_t);
void Reset_Dynamic_Terrain_Track(Terrain_Ribbon&);
// Raw record is44 bytes;spacing entry accepts XYZ. Both stage all ownership
// and geometry before publishing. Requires terrain for spaced emission.
void Append_Dynamic_Terrain_Track_Record(Terrain_Ribbon&,const void*);
void Emit_Dynamic_Terrain_Track_Point(Terrain_Ribbon&,const float*);
}
