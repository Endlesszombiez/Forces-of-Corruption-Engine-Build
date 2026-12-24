#pragma once
#include <windows.h>
namespace engine::graphics {
// Early display publication precedes asset allocation and renderer HWND initialization.
HWND Startup_Display_Window() noexcept;
void Publish_Startup_Display_Window(HWND) noexcept;
}
