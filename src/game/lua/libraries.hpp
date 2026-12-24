#pragma once
#include "game/lua/lua50.hpp"
namespace leaf {
int luaopen_string(lua50::lua_State* L);
int luaopen_table(lua50::lua_State* L);
int luaopen_security(lua50::lua_State* L);
}
