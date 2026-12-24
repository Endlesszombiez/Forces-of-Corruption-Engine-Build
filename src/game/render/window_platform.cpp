#include "game/application/development_session.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/window_state.hpp"
#include "core/hook.hpp"
#include "game/profile/player_profile.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include <bit>
namespace engine::graphics {
Monitor_Selection_State& Monitor_Selection() noexcept {return Window_Platform().Startup;}
void Record_Startup_Monitor(const Monitor_Measurements& monitor) {
    auto& state=Monitor_Selection();bool update;
    if(state.Requested_Index==-1) {
        update=monitor.Bounds.left==0 && monitor.Bounds.top==0;
        if(update)state.Requested_Index=std::bit_cast<std::int32_t>(state.Enumeration_Cursor);
    } else update=std::bit_cast<std::uint32_t>(state.Requested_Index)==state.Enumeration_Cursor;
    if(update) {
        state.Selected_Monitor=monitor.Monitor;state.Bounds=monitor.Bounds;
        constexpr float fallback=4.0f/3.0f;
        float pixels=fallback,physical=fallback;
        if(monitor.Pixels_X && monitor.Pixels_Y)pixels=static_cast<float>(monitor.Pixels_X)/static_cast<float>(monitor.Pixels_Y);
        if(monitor.Millimeters_X && monitor.Millimeters_Y)physical=static_cast<float>(monitor.Millimeters_X)/static_cast<float>(monitor.Millimeters_Y);
        const float aspect=physical>pixels?physical:pixels;
        if(aspect>1.4f) {
            state.Aspect=aspect;state.Widescreen=1;
            if(player_profile::Aspect_Ratio()==0.0f) {
                *player_profile::Field<float>(&PlayerProfileClass::WidescreenAspectRatio)=aspect;
                *player_profile::Field<std::uint8_t>(&PlayerProfileClass::WidescreenMonitor)=1;
            }
        } else {state.Aspect=fallback;state.Widescreen=0;}
    }
    ++state.Enumeration_Cursor;
}
BOOL Enumerate_Startup_Monitors() {
    Monitor_Selection().Enumeration_Cursor=0;
    return EnumDisplayMonitors(nullptr,nullptr,leaf::Monitor_Aspect_Callback_NW,0);
}
Window_Platform_State& Window_Platform() noexcept {static Window_Platform_State state;return state;}
void Initialize_Window_Platform(HMONITOR monitor) noexcept {
    // Recovered startup resets the detached-menu slot and monitor selection.
    // Window style is captured after enumeration; monitor bounds persist until matched.
    auto& state=Window_Platform();state.Saved_Menu=nullptr;state.Monitor=monitor;
}
void Capture_Window_Style() noexcept {
    Window_Platform().Saved_Style=GetWindowLongA(*Window_Main_Field<HWND>(),GWL_STYLE);
}
std::uint64_t Switch_Window_Style_And_Menu() noexcept {
    const HWND window=*Window_Main_Field<HWND>();auto& state=Window_Platform();
    if(!*Windowed_Field()) {
        SetWindowLongA(window,GWL_STYLE,engine::development::Window_Style(static_cast<LONG>(0x90080000u)));
        if(!state.Saved_Menu){state.Saved_Menu=GetMenu(window);SetMenu(window,nullptr);}
    } else {
        SetWindowLongA(window,GWL_STYLE,engine::development::Window_Style(state.Saved_Style));
        if(state.Saved_Menu){SetMenu(window,state.Saved_Menu);state.Saved_Menu=nullptr;}
    }
    return 0;
}
BOOL CALLBACK Capture_Matching_Monitor_Rect(HMONITOR monitor,HDC,LPRECT rect,LPARAM) noexcept {
    auto& state=Window_Platform();if(monitor!=state.Monitor)return TRUE;
    state.Monitor_Bounds=*rect;return FALSE;
}
BOOL Restore_Display_Window_Position() noexcept {
 const auto rectangle=*Window_Main_Field<RECT,0x10>();
 return SetWindowPos(*Window_Main_Field<HWND>(),HWND_NOTOPMOST,rectangle.left,rectangle.top,
  rectangle.right-rectangle.left,rectangle.bottom-rectangle.top,engine::development::Window_Position_Flags(SWP_SHOWWINDOW));
}
BOOL Refresh_Monitor_Bounds() noexcept {return EnumDisplayMonitors(nullptr,nullptr,Capture_Matching_Monitor_Rect,0);}
REIMPL_REPLACE(0x14017a180,engine::graphics::Switch_Window_Style_And_Menu);
REIMPL_REPLACE(0x14017ac80,engine::graphics::Capture_Matching_Monitor_Rect);
}
namespace leaf {
BOOL CALLBACK Monitor_Aspect_Callback_NW(HMONITOR monitor,HDC,LPRECT rectangle,LPARAM) {
    engine::graphics::Monitor_Measurements measured;measured.Monitor=monitor;measured.Bounds=*rectangle;
    MONITORINFOEXA info{};info.cbSize=sizeof info;
    if(GetMonitorInfoA(monitor,&info)) {
        HDC dc=CreateDCA(nullptr,info.szDevice,nullptr,nullptr);
        if(dc) {
            measured.Millimeters_X=GetDeviceCaps(dc,HORZSIZE);
            measured.Millimeters_Y=GetDeviceCaps(dc,VERTSIZE);
            measured.Pixels_X=info.rcMonitor.right-info.rcMonitor.left;
            measured.Pixels_Y=info.rcMonitor.bottom-info.rcMonitor.top;
            DeleteDC(dc);
        }
    }
    engine::graphics::Record_Startup_Monitor(measured);return TRUE;
}
}
REIMPL_REPLACE(0x140065ad0,leaf::Monitor_Aspect_Callback_NW);
