#pragma once
#include <cstdint>
namespace engine::ui {
struct Ingame_Options_State {std::int32_t Dialog=-1;std::uint8_t Audio_Paused=0,Saved_Tutorial=0;};
inline Ingame_Options_State& Ingame_Options() noexcept {static constinit Ingame_Options_State state;return state;}
struct Auto_Resolve_Result_State {bool Active=false;std::int32_t Dialog=-1;};
inline Auto_Resolve_Result_State& Auto_Resolve_Result() noexcept {static constinit Auto_Resolve_Result_State state;return state;}
void Close_Auto_Resolve_Result();
}
