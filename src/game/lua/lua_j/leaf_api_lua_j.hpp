#pragma once

#include "game/lua/lua50.hpp"

namespace leaf {
int luaB_print(lua50::lua_State* L);  // 0x1407cef30
int luaB_tonumber(lua50::lua_State* L);  // 0x1407cf050
int luaB_error(lua50::lua_State* L);  // 0x1407cf180
int luaB_getmetatable(lua50::lua_State* L);  // 0x1407cf220
int luaB_setmetatable(lua50::lua_State* L);  // 0x1407cf280
int luaB_rawequal(lua50::lua_State* L);  // 0x1407cf480
int luaB_rawget(lua50::lua_State* L);  // 0x1407cf4d0
int luaB_rawset(lua50::lua_State* L);  // 0x1407cf510
int luaB_gcinfo(lua50::lua_State* L);  // 0x1407cf560
int luaB_collectgarbage(lua50::lua_State* L);  // 0x1407cf5b0
int luaB_type(lua50::lua_State* L);  // 0x1407cf5e0
int luaB_next(lua50::lua_State* L);  // 0x1407cf620
int luaB_pairs(lua50::lua_State* L);  // 0x1407cf680
int luaB_assert(lua50::lua_State* L);  // 0x1407cf920
int luaB_unpack(lua50::lua_State* L);  // 0x1407cf990
int luaB_tostring(lua50::lua_State* L);  // 0x1407cfae0
int luaB_coresume(lua50::lua_State* L);  // 0x1407cffb0
int luaB_cocreate(lua50::lua_State* L);  // 0x1407d0050
int luaB_cowrap(lua50::lua_State* L);  // 0x1407d00d0
int luaB_yield(lua50::lua_State* L);  // 0x1407d0160
int luaB_costatus(lua50::lua_State* L);  // 0x1407d0180
int auxresume(lua50::lua_State* L, lua50::lua_State* co, int narg);  // 0x1407d0220
int auxwrap(lua50::lua_State* L);  // 0x1407d0430
}  // namespace leaf
