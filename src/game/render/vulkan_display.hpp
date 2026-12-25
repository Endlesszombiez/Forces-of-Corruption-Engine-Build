#pragma once
#include <Windows.h>

namespace engine::graphics {
inline constexpr int UHD_Width = 3840, UHD_Height = 2160;
// Select once before window creation. Applied changes take effect on restart.
void Prepare_Renderer() noexcept;
void Select_Native_4K(const RECT& monitor) noexcept;
bool Native_4K_Active() noexcept;
float Interface_Scale() noexcept;
bool Vulkan_Active() noexcept;
}
