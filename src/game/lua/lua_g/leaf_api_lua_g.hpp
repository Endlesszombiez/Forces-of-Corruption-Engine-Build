#pragma once

// ltm.c and ldo.c (Lua 5.0.2, Petroglyph layouts from lua50.hpp) recovered from
// 0x1407bb680-0x1407bc850. Declarations for the recovered functions.

#include "game/lua/lua50.hpp"

#include <cstddef>

namespace leaf {
const lua50::TObject* luaT_gettm(lua50::Table* events, int event, lua50::TString* ename);  // 0x1407bb680
const lua50::TObject* luaT_gettmbyobj(lua50::lua_State* L, const lua50::TObject* o, int event);  // 0x1407bb6c0
void luaT_init(lua50::lua_State* L);  // 0x1407bb700
void adjust_varargs(lua50::lua_State* L, int nfixargs, lua50::StkId base);  // 0x1407bb790
void f_parser(lua50::lua_State* L, void* ud);  // 0x1407bb940
void luaD_call(lua50::lua_State* L, lua50::StkId func, int nresults);  // 0x1407bb9e0
void luaD_callhook(lua50::lua_State* L, int event, int line);  // 0x1407bbaa0
void luaD_growstack(lua50::lua_State* L, int n);  // 0x1407bbbc0
int luaD_pcall(lua50::lua_State* L, void (*f)(lua50::lua_State*, void*), void* u, std::ptrdiff_t old_top, std::ptrdiff_t ef);  // 0x1407bbbe0
void luaD_poscall(lua50::lua_State* L, int wanted, lua50::StkId firstResult);  // 0x1407bbcb0
lua50::StkId luaD_precall(lua50::lua_State* L, lua50::StkId func);  // 0x1407bbda0
int luaD_protectedparser(lua50::lua_State* L, lua50::ZIO* z, int bin);  // 0x1407bc040
void luaD_reallocCI(lua50::lua_State* L, int newsize);  // 0x1407bc180
void luaD_reallocstack(lua50::lua_State* L, int newsize);  // 0x1407bc220
void restore_stack_limit(lua50::lua_State* L);  // 0x1407bc580
void seterrorobj(lua50::lua_State* L, int errorcode, lua50::StkId oldtop);  // 0x1407bc690
void luaC_callGCTM(lua50::lua_State* L);  // 0x1407bc750
}  // namespace leaf
