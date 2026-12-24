#pragma once

#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
lua50::TObject* index2adr(lua50::lua_State* L, int idx); // 0x1407b9f20
void lua_pushvalue(lua50::lua_State* L, int idx); // 0x1407b9600
const char* lua_pushvfstring(lua50::lua_State* L, const char* fmt, void* argp); // 0x1407b9640
int lua_rawequal(lua50::lua_State* L, int index1, int index2); // 0x1407b9690
void lua_rawget(lua50::lua_State* L, int idx); // 0x1407b9720
void lua_rawgeti(lua50::lua_State* L, int idx, int n); // 0x1407b9770
void lua_rawset(lua50::lua_State* L, int idx); // 0x1407b97c0
void lua_rawseti(lua50::lua_State* L, int idx, int n); // 0x1407b9820
void lua_remove(lua50::lua_State* L, int idx); // 0x1407b9880
void lua_replace(lua50::lua_State* L, int idx); // 0x1407b98e0
int lua_setfenv(lua50::lua_State* L, int idx); // 0x1407b9930
void lua_setgcthreshold(lua50::lua_State* L, std::uint32_t limit); // 0x1407b9990
int lua_setmetatable(lua50::lua_State* L, int objindex); // 0x1407b99d0
void lua_settable(lua50::lua_State* L, int idx); // 0x1407b9a60
void lua_settop(lua50::lua_State* L, int idx); // 0x1407b9ab0
std::size_t lua_strlen(lua50::lua_State* L, int idx); // 0x1407b9b10
int lua_toboolean(lua50::lua_State* L, int idx); // 0x1407b9b70
lua50::lua_Number lua_tonumber(lua50::lua_State* L, int idx); // 0x1407b9bc0
const void* lua_topointer(lua50::lua_State* L, int idx); // 0x1407b9c20
const char* lua_tostring(lua50::lua_State* L, int idx); // 0x1407b9cc0
lua50::lua_State* lua_tothread(lua50::lua_State* L, int idx); // 0x1407b9d60
void* lua_touserdata(lua50::lua_State* L, int idx); // 0x1407b9da0
int lua_type(lua50::lua_State* L, int idx); // 0x1407b9e00
const char* lua_typename(lua50::lua_State* L, int t); // 0x1407b9e40
void lua_xmove(lua50::lua_State* from, lua50::lua_State* to, int n); // 0x1407b9ed0
void luaF_close(lua50::lua_State* L, lua50::StkId level); // 0x1407b9f90
}
