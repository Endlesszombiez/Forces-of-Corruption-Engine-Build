#pragma once
#include "game/application/development_session.hpp"
#include <Windows.h>
namespace engine::application {
// Window dispatch and cursor sampling share the engine thread. A thread-local
// cache prevents other threads from consuming its private pointer coordinates.
struct Background_Pointer_State {
    HWND Window=nullptr;
    POINT Position{};
};
inline Background_Pointer_State& Background_Pointer(){
    static thread_local Background_Pointer_State state;return state;
}
inline void Observe_Background_Pointer(HWND window,HWND owned,UINT message,LPARAM coordinates){
    if(!engine::development::Background())return;
    auto& state=Background_Pointer();
    if(message==WM_NCDESTROY){if(state.Window==window)state={};return;}
    if(!window || window!=owned)return;
    switch(message){
    case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN:case WM_LBUTTONUP:case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDOWN:case WM_RBUTTONUP:case WM_RBUTTONDBLCLK:
    case WM_MBUTTONDOWN:case WM_MBUTTONUP:case WM_MBUTTONDBLCLK:
    case WM_XBUTTONDOWN:case WM_XBUTTONUP:case WM_XBUTTONDBLCLK:
        state.Window=window;
        state.Position={static_cast<short>(LOWORD(coordinates)),static_cast<short>(HIWORD(coordinates))};
        break;
    default:break; // Wheel and nonclient messages contain screen coordinates.
    }
}
// Commands may arrive before cursor rendering has sampled the client pixel.
// Only a message from this window can supersede the last rendered position.
inline bool Read_Observed_Background_Pointer(HWND window,POINT& position){
    if(!window || !engine::development::Background())return false;
    const auto& state=Background_Pointer();
    if(state.Window!=window)return false;
    position=state.Position;
    return true;
}
inline bool Read_Background_Pointer(HWND window,POINT& position){
    if(!engine::development::Background())return false;
    if(!Read_Observed_Background_Pointer(window,position))position=POINT{};
    return true; // Before the first private message, use the client origin.
}
}
