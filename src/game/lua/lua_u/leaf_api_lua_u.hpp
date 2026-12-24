#pragma once

#include "game/lua/lua50.hpp"

namespace leaf {
int lua_yield(lua50::lua_State* L, int nresults);  // 0x1407bc4b0
void resume(lua50::lua_State* L, void* ud);  // 0x1407bc5e0
void getfunc(lua50::lua_State* L);  // 0x1407d02e0
int luaB_getfenv(lua50::lua_State* L);  // 0x1407cf320
int luaB_setfenv(lua50::lua_State* L);  // 0x1407cf390
int luaB_ipairs(lua50::lua_State* L);  // 0x1407cf6e0
int luaB_loadstring(lua50::lua_State* L);  // 0x1407cf7d0
int luaB_loadfile(lua50::lua_State* L);  // 0x1407cf850
int luaB_dofile(lua50::lua_State* L);  // 0x1407cf8b0
int luaB_pcall(lua50::lua_State* L);  // 0x1407cfa10
int luaB_xpcall(lua50::lua_State* L);  // 0x1407cfa70
const char* getLuaPathSetting(lua50::lua_State* L);  // 0x1407d03b0
int luaB_newproxy(lua50::lua_State* L);  // 0x1407d04c0
int luaopen_base(lua50::lua_State* L);  // 0x1407d05c0
}  // namespace leaf
