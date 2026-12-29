#pragma once
#include <Windows.h>

namespace engine::enhancements { struct Preferences; }
namespace engine::graphics {
enum class Display_Status { Active, Restart, Vulkan_Unavailable, UHD_Unavailable };
bool Restart_Required(const enhancements::Preferences& draft) noexcept;
Display_Status Display_State(const enhancements::Preferences& draft) noexcept;
inline constexpr int UHD_Width = 3840, UHD_Height = 2160;
// Select once before window creation. Applied changes take effect on restart.
void Prepare_Renderer() noexcept;
void Select_Native_4K(const RECT& monitor) noexcept;
bool Native_4K_Active() noexcept;
float Interface_Scale() noexcept;
unsigned Active_Samples() noexcept;
float Detail_Bias() noexcept;
bool HD_Units_Active() noexcept;
bool Enhanced_Water() noexcept;
bool Enhanced_Lighting() noexcept;
bool Vulkan_Active() noexcept;
}
