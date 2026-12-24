#pragma once
#include "terrain_patch.hpp"
namespace engine::graphics::detail {
// Shared render-thread upload. Inputs are reviewed32x32 mask/16-bit index
// arrays. Replaces resources and counts only after both uploads succeed.
void Upload_Terrain_Layer(Terrain_Layer_Pass&,const std::uint16_t*,int,const std::uint16_t*,int);
}
