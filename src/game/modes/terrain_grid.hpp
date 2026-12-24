#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::modes {
// Recovered terrain/collision grid140b36b90. The allocation remains owned by
// Initialize_Collision_Cells_UA/Release_Buffer_And_Collisions_QQ.
struct Terrain_Cell {std::uint8_t Data[0x18];std::uint16_t X,Y;};
struct Terrain_Grid_Storage {std::int32_t Width,Height;float Cell_Width,Cell_Height,Offset_X,Offset_Y;Terrain_Cell* Cells;};
static_assert(sizeof(Terrain_Cell)==0x1c && offsetof(Terrain_Cell,X)==0x18);
static_assert(sizeof(Terrain_Grid_Storage)==0x20 && offsetof(Terrain_Grid_Storage,Cells)==0x18);
inline Terrain_Grid_Storage& Terrain_Grid() noexcept {static Terrain_Grid_Storage grid{};return grid;}
}
