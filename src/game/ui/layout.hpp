#pragma once
#include <cstdint>
namespace engine::ui {
// Shared GUI coordinate convention. Zero uses the resource's 1024x768 reference;
// every nonzero byte selects the current renderer dimensions. GUI load resets it.
std::uint8_t& Layout_Mode() noexcept;
std::int32_t Layout_Render_Width();
std::int32_t Layout_Render_Height();
// Recovered static quotients, available before any GUI initialization.
inline constexpr float Button_Press_X=1.f/1024.f;
inline constexpr float Button_Press_Y=1.f/768.f;
inline constexpr float Button_Caption_Margin=10.f/1024.f;
}
