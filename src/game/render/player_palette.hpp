#pragma once
#include <cstdint>
namespace engine::graphics {
struct Color_Palette { float Slot[26][4]; };
static_assert(sizeof(Color_Palette) == 0x1a0);
Color_Palette* Build_Color_Palette(Color_Palette* palette);
// Stable mutable entries. Signed indices are unchecked, as in the recovered accessor.
float* Palette_Color(std::int32_t index);
// Recovered startup entry initializes owned storage once, preserving later mutations.
std::int32_t Initialize_Color_Palette();
float* Pick_Palette_Color_By_Factor(float* output, float value);
}
