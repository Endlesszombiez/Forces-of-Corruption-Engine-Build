#pragma once
#include "game/foundation/hash_map_layout.hpp"
namespace engine::ai {
using Terrain_Weights=foundation::HashMapLayout<std::int32_t,double>;
using Terrain_Map=foundation::HashMapLayout<std::int32_t,Terrain_Weights>;
static_assert(sizeof(Terrain_Weights::Node)==0x20 && sizeof(Terrain_Map::Node)==0x58);
static_assert(offsetof(Terrain_Map::Node,Value)==0x18);
Terrain_Map& Terrain_Effectiveness();
void Initialize_Terrain_Effectiveness();
void Shutdown_Terrain_Effectiveness() noexcept;
bool Load_Terrain_Effectiveness();
}
