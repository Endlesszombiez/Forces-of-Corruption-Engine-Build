#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::modes {
struct World_Callback {void(*Function)(void*,void*);void* Context;};
static_assert(sizeof(World_Callback)==16);
void Queue_World_Callback(World_Callback);
void Cancel_World_Callback(void(*)(void*,void*),void*) noexcept;
void Drain_World_Callbacks();
void Shutdown_World_Callbacks() noexcept;
const game_stl::Vector<World_Callback>& Peek_World_Callbacks() noexcept;
}
