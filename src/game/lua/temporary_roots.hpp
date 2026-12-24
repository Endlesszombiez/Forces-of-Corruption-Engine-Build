#pragma once
#include "game/lua/lua50.hpp"
namespace engine::lua {
// Trivial scoped roots for native operations that can cross a Lua jump.
// The owner cancels these from its cleanup record before abandoning its frame.
struct Temporary_Root {Temporary_Root* Previous;lua50::global_State* Global;lua50::GCObject* Object;};
void Register_Temporary_Root(Temporary_Root*,lua50::lua_State*,void*) noexcept;
void Cancel_Temporary_Root(Temporary_Root*) noexcept;
void Visit_Temporary_Roots(lua50::global_State*,void*,void(*)(void*,lua50::GCObject*)) noexcept;
}
