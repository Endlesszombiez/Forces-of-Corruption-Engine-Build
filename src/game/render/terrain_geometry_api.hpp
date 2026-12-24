#pragma once
#include <cstdint>
namespace engine::graphics {
std::uint32_t Terrain_Stored_Color(void*,std::int32_t,std::int32_t);
void Build_Terrain_Layer(void*,void*,std::int32_t,std::int32_t,std::int32_t);
void Build_Terrain_Blend(void*,void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t);
void Rebuild_Terrain_Patch(void*,void*,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t);
}
