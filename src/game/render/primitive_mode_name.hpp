#pragma once
#include <cstdint>
#include <string_view>
namespace engine::graphics {
// Recovered primitive mode IDs differ from Primitive_Effect slot indices.
inline std::uint32_t Primitive_Mode_From_Name(std::string_view name) noexcept {
 if(name=="ADDITIVE")return 1;if(name=="ALPHA")return 2;
 if(name=="MODULATE")return 3;if(name=="DEPTHSPRITE_ADDITIVE")return 4;
 if(name=="DEPTHSPRITE_ALPHA")return 5;if(name=="DEPTHSPRITE_MODULATE")return 6;
 if(name=="DIFFUSE_ALPHA")return 7;if(name=="STENCIL_DARKEN")return 8;
 if(name=="DECAL_BUMP_ALPHA")return 12;return 0;
}
}
