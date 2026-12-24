#pragma once
#include "graphics_detail.hpp"
namespace engine::graphics {
// Apply requested render gates and particle/mesh fractions before the actual
// mip-cache reload. Resource gates can subsequently clear unavailable features.
// Returns the requested texture reduction (LOWRAM forces2), as used by the
// startup diagnostic. The texture setter separately clamps its stored level.
std::int32_t Apply_Graphics_Render_Options(const Graphics_Detail& detail);
}
