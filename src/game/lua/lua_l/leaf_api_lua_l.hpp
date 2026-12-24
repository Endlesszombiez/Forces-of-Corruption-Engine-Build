#pragma once

#include "game/lua/lua50.hpp"

#include <cstddef>

namespace leaf {
int str_len(lua50::lua_State* L);  // 0x1407d28e0
int str_sub(lua50::lua_State* L);  // 0x1407d2950
int str_lower(lua50::lua_State* L);  // 0x1407d2a10
int str_upper(lua50::lua_State* L);  // 0x1407d2ac0
int str_rep(lua50::lua_State* L);  // 0x1407d2b70
int str_byte(lua50::lua_State* L);  // 0x1407d2c00
int str_char(lua50::lua_State* L);  // 0x1407d2ca0
int str_dump(lua50::lua_State* L);  // 0x1407d2d70
int str_gmatch(lua50::lua_State* L);  // 0x1407d3100
const char* classEnd(void* ms, const char* p);  // 0x1407d3b90
void push_onecapture(void* ms, int i);  // 0x1407d4570
const char* start_capture(void* ms, const char* s, const char* p, int what);  // 0x1407d4600
int push_captures(void* ms, const char* s, const char* e);  // 0x1407d4490
int str_dump_writer(lua50::lua_State* L, const void* b, std::size_t size, void* B);  // 0x1407d4690
}  // namespace leaf
