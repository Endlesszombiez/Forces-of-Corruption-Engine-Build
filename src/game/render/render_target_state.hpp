#pragma once
#include <cstdint>
namespace engine::graphics {
void** Active_Target_Storage() noexcept;
void** Active_Depth_Storage() noexcept;
bool Render_Target_Ready(void* self) noexcept;
void* Create_Render_Target(std::int32_t width,std::int32_t height);
void* Create_Depth_Buffer(std::int32_t width,std::int32_t height);
}
namespace engine::graphics {
void* Create_Cube_Render_Target(std::int32_t size);
void* Create_Relative_Render_Target(float x,float y);
void* Create_Depth_Buffer_Format(std::int32_t width,std::int32_t height,std::uint32_t format);
}

struct IDirect3DSurface9;
namespace engine::graphics {
// Select the window beneath any nested target binding. The bottom saved COM
// reference follows selection while the currently bound target remains active.
std::int32_t Set_Window_Surface(IDirect3DSurface9* surface);
}
