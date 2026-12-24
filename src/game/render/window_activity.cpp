#include "window_activity.hpp"
#include "game/application/background_cursor.hpp"
#include "window_state.hpp"
#include "window_platform.hpp"
#include "game/timing/application_timer.hpp"
#include "core/hook.hpp"
#include <windows.h>
namespace engine::graphics {
std::uint32_t& Display_Timer_Nesting() noexcept {static std::uint32_t count=0;return count;}
float Adjust_Display_Timer(std::uint8_t enter) noexcept {
    auto& count=Display_Timer_Nesting();
    auto value=count+(enter?1u:0xffffffffu);count=value;
    *Display_Field<std::uint8_t,0x91>()=value==0;
    float result=0.0f;
    if(enter && value==1 && *Display_Field<std::uint8_t,0x98>()) {
        result=timing::Application_Timer_Command(2);value=count;
    }
    if(value==0 && *Display_Field<std::uint8_t,0x98>()) return timing::Application_Timer_Command(1);
    return result;
}
std::uint32_t Enter_Display_Timer() noexcept {Adjust_Display_Timer(1);return 0;}
void Leave_Display_Timer() noexcept {Adjust_Display_Timer(0);}
bool Process_Activation(std::uintptr_t action) noexcept {
    const auto windowed=*Windowed_Field<std::uint8_t>();
    if(windowed && *Window_Main_Field<HWND>()) Capture_Window_Style();
    auto& active=*Display_Field<std::uint8_t,0x93>();
    auto& pending=*Display_Field<std::uint8_t,0x94>();
    if(action==1) {
        if(engine::application::Desktop_Cursor_Allowed() && *Display_Field<std::uint8_t,0x9b>() && !windowed) ClipCursor(nullptr);
        Enter_Display_Timer();active=1;pending=0;return false;
    }
    if(action==2) {
        if(active) Leave_Display_Timer();
        pending=1;
    } else {
        if(action!=0) return false;
        if(pending) {pending=0;return true;}
        if(!active) return false;
        Leave_Display_Timer();
    }
    active=0;return true;
}
REIMPL_REPLACE(0x14017ac00,engine::graphics::Adjust_Display_Timer);
REIMPL_REPLACE(0x1401772f0,engine::graphics::Enter_Display_Timer);
REIMPL_REPLACE(0x14013ef40,engine::graphics::Enter_Display_Timer);
}
