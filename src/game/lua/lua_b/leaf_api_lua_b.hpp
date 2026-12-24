#pragma once

// lapi.c (Lua 5.0.2) middle section, recovered from 0x1407b8ef0-0x1407b9540.

#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
int lua_gettop(lua50::lua_State* L);  // 0x1407b8ef0
void lua_insert(lua50::lua_State* L, int idx);  // 0x1407b8f00
int lua_iscfunction(lua50::lua_State* L, int idx);  // 0x1407b8f60
int lua_isnumber(lua50::lua_State* L, int idx);  // 0x1407b8fb0
int lua_isstring(lua50::lua_State* L, int idx);  // 0x1407b9010
int lua_lessthan(lua50::lua_State* L, int index1, int index2);  // 0x1407b9060
int lua_load(lua50::lua_State* L, lua50::lua_Chunkreader reader, void* data, const char* chunkname);  // 0x1407b90f0
void lua_newtable(lua50::lua_State* L);  // 0x1407b9140
lua50::lua_State* lua_newthread(lua50::lua_State* L);  // 0x1407b9190
void* lua_newuserdata(lua50::lua_State* L, std::size_t size);  // 0x1407b91d0
int lua_next(lua50::lua_State* L, int idx);  // 0x1407b9220
int lua_pcall(lua50::lua_State* L, int nargs, int nresults, int errfunc);  // 0x1407b9280
void lua_pushboolean(lua50::lua_State* L, int b);  // 0x1407b9320
void lua_pushcclosure(lua50::lua_State* L, lua50::lua_CFunction fn, int n);  // 0x1407b9340
const char* lua_pushfstring(lua50::lua_State* L, const char* fmt, ...);  // 0x1407b93f0
void petroglyph_push_userdata_data(lua50::lua_State* L, void* data);  // 0x1407b9440
void lua_pushlstring(lua50::lua_State* L, const char* s, std::size_t len);  // 0x1407b94a0
void lua_pushnil(lua50::lua_State* L);  // 0x1407b9510
void lua_pushnumber(lua50::lua_State* L, lua50::lua_Number n);  // 0x1407b9520
void lua_pushstring(lua50::lua_State* L, const char* s);  // 0x1407b9540
}  // namespace leaf
