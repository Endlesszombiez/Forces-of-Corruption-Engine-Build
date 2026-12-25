#include "game/application/launch_display.hpp"
#include "game/profile/player_profile.hpp"
#include <bit>
#include "game/render/vulkan_display.hpp"
#include "game/render/window_platform.hpp"

namespace engine::application
{
Launch_Display_Settings &Launch_Display() noexcept
{
    static Launch_Display_Settings settings;
    return settings;
}
void Launch_Display_Settings::Set_Width(std::int32_t value) noexcept
{
    Mode.Width = Overrides.Width = value;
}
void Launch_Display_Settings::Set_Height(std::int32_t value) noexcept
{
    Mode.Height = Overrides.Height = value;
}
void Launch_Display_Settings::Resolve(const PlayerProfileClass &profile, bool windowed) noexcept
{
    // Preserve the original DWORD bits, including invalid signed dimensions;
    // window/device creation remains responsible for rejecting unusable modes.
    Mode.Width = Overrides.Width ? Overrides.Width
                                 : std::bit_cast<std::int32_t>(windowed ? profile.WindowWidth
                                                                        : profile.ScreenWidth);
    Mode.Height = Overrides.Height ? Overrides.Height
                                   : std::bit_cast<std::int32_t>(windowed ? profile.WindowHeight
                                                                          : profile.ScreenHeight);
    graphics::Prepare_Renderer();
    graphics::Enumerate_Startup_Monitors();
    graphics::Select_Native_4K(graphics::Monitor_Selection().Bounds);
    if (graphics::Native_4K_Active()) {
        Mode.Width = graphics::UHD_Width;
        Mode.Height = graphics::UHD_Height;
    }
    Mode.Refresh =
        Overrides.Refresh ? Overrides.Refresh : std::bit_cast<std::int32_t>(profile.ScreenRefresh);
}
} // namespace engine::application
