#pragma once
#include <windows.h>
#include <cstdint>
namespace engine::graphics {
// Startup monitor selection is distinct from the renderer's active monitor.
struct Monitor_Selection_State {
    std::int32_t Requested_Index=-1;
    std::uint32_t Enumeration_Cursor=0;
    HMONITOR Selected_Monitor=nullptr;
    RECT Bounds{};
    float Aspect=0;
    std::uint8_t Widescreen=0;
};
// Menu handles remain owned by the application/window; detaching does not destroy them.
struct Window_Platform_State {
    HMENU Saved_Menu=nullptr;
    LONG Saved_Style=0;
    HMONITOR Monitor=nullptr;
    RECT Monitor_Bounds{};
    Monitor_Selection_State Startup;
};
struct Monitor_Measurements {
    HMONITOR Monitor=nullptr;
    RECT Bounds{};
    std::int32_t Pixels_X=0,Pixels_Y=0,Millimeters_X=0,Millimeters_Y=0;
};
Monitor_Selection_State& Monitor_Selection() noexcept;
void Record_Startup_Monitor(const Monitor_Measurements& monitor);
BOOL Enumerate_Startup_Monitors();
Window_Platform_State& Window_Platform() noexcept;
void Initialize_Window_Platform(HMONITOR monitor) noexcept;
void Capture_Window_Style() noexcept;
std::uint64_t Switch_Window_Style_And_Menu() noexcept;
BOOL CALLBACK Capture_Matching_Monitor_Rect(HMONITOR monitor,HDC dc,LPRECT rect,LPARAM data) noexcept;
BOOL Refresh_Monitor_Bounds() noexcept;
BOOL Restore_Display_Window_Position() noexcept;
}
