#pragma once
#include "game/application/development_session.hpp"
#include <Windows.h>
#include <array>
namespace engine::application {
// Private messages and the polling consumer share the engine thread. Hidden
// development windows have no OS keyboard focus; no global input is injected.
struct Background_Keyboard_State {
 HWND Window=nullptr;
 std::array<bool,256> Down{};
};
inline Background_Keyboard_State& Background_Keyboard(){static thread_local Background_Keyboard_State state;return state;}
inline void Observe_Background_Keyboard(HWND window,HWND owned,UINT message,WPARAM key){
 if(!engine::development::Background())return;
 auto& state=Background_Keyboard();
 if(message==WM_NCDESTROY||message==WM_KILLFOCUS||message==WM_CANCELMODE){if(state.Window==window)state={};return;}
 if(!window||window!=owned||key>=state.Down.size())return;
 if(message!=WM_KEYDOWN&&message!=WM_KEYUP&&message!=WM_SYSKEYDOWN&&message!=WM_SYSKEYUP)return;
 if(state.Window!=window){state={};state.Window=window;}
 state.Down[static_cast<unsigned>(key)]=message==WM_KEYDOWN||message==WM_SYSKEYDOWN;
}
inline bool Read_Background_Key(HWND window,int key,bool& down){
 if(!engine::development::Background()||key<0||key>=256)return false;
 const auto& state=Background_Keyboard();
 down=window&&state.Window==window?state.Down[static_cast<unsigned>(key)]:false;
 return true;
}
}
