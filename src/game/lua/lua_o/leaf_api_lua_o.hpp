#pragma once

// lparser.c (Lua 5.0.2), first part: functions 0x1407c8440-0x1407c9c20.
#include "game/lua/lua50.hpp"

namespace leaf {
void adjust_assign(lua50::LexState* ls, int nvars, int nexps, lua50::expdesc* e);  // 0x1407c8440
void restassign(lua50::LexState* ls, void* lh, int nvars);  // 0x1407c84f0
void block(lua50::LexState* ls);  // 0x1407c8760
void body(lua50::LexState* ls, lua50::expdesc* e, int needself, int line);  // 0x1407c87b0
void check_match(lua50::LexState* ls, int what, int who, int where);  // 0x1407c8a80
void statlist(lua50::LexState* ls);  // 0x1407c8b70
void close_func(lua50::LexState* ls);  // 0x1407c8c20
void constructor(lua50::LexState* ls, lua50::expdesc* t);  // 0x1407c8da0
void forbody(lua50::LexState* ls, int base, int line, int nvars, int isnum);  // 0x1407c90d0
void forlist(lua50::LexState* ls, lua50::TString* indexname);  // 0x1407c92c0
void fornum(lua50::LexState* ls, lua50::TString* varname, int line);  // 0x1407c95a0
void funcargs(lua50::LexState* ls, lua50::expdesc* f);  // 0x1407c9800
void funcstat(lua50::LexState* ls, int line);  // 0x1407c9a20
void leaveblock(lua50::FuncState* fs);  // 0x1407c9c20
}  // namespace leaf
