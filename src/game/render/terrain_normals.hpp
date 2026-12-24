#pragma once
#include "direction_samples.hpp"
#include "terrain_queries.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::graphics {
DynamicVectorClass<std::uint8_t>* Terrain_Normal_Indices(void*)noexcept;
float Terrain_Smoothed_Normal(void*,std::int32_t,std::int32_t,float*);
void Rebuild_Terrain_Normal_Indices(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t);
void Terrain_Palette_Normal(void*,std::int32_t,std::int32_t,void*);
void Sample_Terrain_Surface(void*,float,float,float*,float*);
}
