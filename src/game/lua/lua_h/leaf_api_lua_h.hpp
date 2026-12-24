#pragma once

// llex.c (Lua 5.0.2) lexer helpers and the lexer's error reporting, recovered
// from 0x1407bde30-0x1407beaa0 and 0x1407bed50 (llex_h.cpp).

#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
void inclinenumber(lua50::LexState* ls);  // 0x1407bde30
void luaX_checklimit(lua50::LexState* ls, int val, int limit, const char* what);  // 0x1407bdf10
void lexerror(lua50::LexState* ls, const char* msg, const char* token);  // 0x1407bdfc0
void luaX_init(lua50::lua_State* L);  // 0x1407be050
void luaX_setinput(lua50::lua_State* L, lua50::LexState* ls, lua50::ZIO* z, lua50::TString* source);  // 0x1407be920
void luaX_syntaxerror(lua50::LexState* ls, const char* msg);  // 0x1407be9e0
const char* luaX_token2str(lua50::LexState* ls, int token);  // 0x1407bea70
void read_long_string(lua50::LexState* ls, lua50::SemInfo* seminfo);  // 0x1407beaa0
void read_numeral(lua50::LexState* ls, int dot, lua50::SemInfo* seminfo);  // 0x1407bed50
}  // namespace leaf
