#pragma once
#include "game/lua/lua50.hpp"

namespace leaf {
// Lua errors use native Windows jump buffers, independently of the game image.
int luaD_rawrunprotected(lua50::lua_State* L, void (*function)(lua50::lua_State*, void*), void* userdata);
[[noreturn]] void luaD_throw(lua50::lua_State* L, int status);
}
