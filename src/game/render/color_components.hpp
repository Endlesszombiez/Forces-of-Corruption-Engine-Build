#pragma once
#include <cstdint>
namespace engine::graphics {
inline constexpr float Color_Channel_Divisor = 255.0f;
void Set_Color_Green(void* color, std::uint8_t value);
void Set_Color_Blue(void* color, std::uint8_t value);
void Set_Color_Alpha(void* color, std::uint8_t value);
}
