#pragma once
#include <cstdint>
class PlayerProfileClass;

namespace engine::application
{
struct Launch_Display_Mode
{
    std::int32_t Width = 0, Height = 0, Refresh = 0;
};
struct Launch_Display_Settings
{
    Launch_Display_Mode Mode{640, 480, 60};
    // Zero selects the profile value independently for each field.
    Launch_Display_Mode Overrides;
    void Set_Width(std::int32_t value) noexcept;
    void Set_Height(std::int32_t value) noexcept;
    void Resolve(const PlayerProfileClass &profile, bool windowed) noexcept;
};
// Startup configuration, distinct from the renderer's requested/selected mode.
Launch_Display_Settings &Launch_Display() noexcept;
} // namespace engine::application
