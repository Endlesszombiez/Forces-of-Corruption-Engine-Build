#pragma once

// Lua 5.0.2 lstate.c and the first part of lapi.c, recovered from 0x1407b8340-0x1407b8ef0.
// Implemented in lstate_a.cpp and lapi_a.cpp; shared helpers in lua_a_common.hpp.

#include "game/lua/lua50.hpp"

#include <cstddef>

namespace leaf {
void close_state(lua50::lua_State* L);  // 0x1407b8350
void f_luaopen(lua50::lua_State* L, void* ud);  // 0x1407b8430
lua50::lua_State* lua_open();  // 0x1407b8930
void lua_close(lua50::lua_State* L);  // 0x1407b8890
void luaE_freethread(lua50::lua_State* L, lua50::lua_State* L1);  // 0x1407b8620
lua50::lua_State* luaE_newthread(lua50::lua_State* L);  // 0x1407b8730
void stack_init(lua50::lua_State* L1, lua50::lua_State* L);  // 0x1407b8a20
int find_thread_index(lua50::lua_State* L, lua50::lua_State* L1);  // 0x1407b85e0
lua50::lua_State* thread_at_index(lua50::lua_State* L, int idx);  // 0x1407b8710
lua50::lua_State* get_main_thread(lua50::lua_State* L);  // 0x1407b8910
int same_global_state(lua50::lua_State* L, lua50::lua_State* L1);  // 0x1407b8920
void f_call(lua50::lua_State* L, void* ud);  // 0x1407b8ae0
void luaA_pushobject(lua50::lua_State* L, const lua50::TObject* o);  // 0x1407b8af0
std::ptrdiff_t savestack_index(lua50::lua_State* L, int idx);  // 0x1407b8b50
lua50::lua_CFunction lua_atpanic(lua50::lua_State* L, lua50::lua_CFunction panicf);  // 0x1407b8b90
void lua_call(lua50::lua_State* L, int nargs, int nresults);  // 0x1407b8ba0
int lua_checkstack(lua50::lua_State* L, int size);  // 0x1407b8bc0
void lua_concat(lua50::lua_State* L, int n);  // 0x1407b8c40
int dump_top_function(lua50::lua_State* L, lua50::lua_Chunkwriter writer, void* data);  // 0x1407b8cd0
void lua_getfenv(lua50::lua_State* L, int idx);  // 0x1407b8d90
int lua_getgccount(lua50::lua_State* L);  // 0x1407b8df0
int lua_getgcthreshold(lua50::lua_State* L);  // 0x1407b8e00
int lua_getmetatable(lua50::lua_State* L, int idx);  // 0x1407b8e10
void lua_gettable(lua50::lua_State* L, int idx);  // 0x1407b8e90
}  // namespace leaf
