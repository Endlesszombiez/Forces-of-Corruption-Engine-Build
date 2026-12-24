#pragma once

#include "game/lua/lua50.hpp"

namespace leaf {
int match_class(int c, int cl);  // 0x1407d4090
int matchbracketclass(int c, const char* p, const char* ec);  // 0x1407d41e0
const char* max_expand(void* ms, const char* s, const char* p, const char* ep);  // 0x1407d43c0
const char* match(void* ms, const char* s, const char* p);  // 0x1407d3c60
void add_value(void* ms, void* b, const char* s, const char* e);  // 0x1407d3820
int str_gsub(lua50::lua_State* L);  // 0x1407d3160
int str_find(lua50::lua_State* L);  // 0x1407d2de0 (str_find_aux with find = 1)
int gmatch_aux(lua50::lua_State* L);  // 0x1407d39b0
int str_format(lua50::lua_State* L);  // 0x1407d3370
}  // namespace leaf
