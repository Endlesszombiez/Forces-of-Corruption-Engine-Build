#pragma once
#include "game/lua/lua50.hpp"

#include <cstddef>

// lparser.c (Lua 5.0.2), second part: recovered from 0x1407c9cc0-0x1407cbd50
// (statement at 0x1407cac20 is not recovered by this group).
namespace leaf {

// Table-constructor state (lparser.c struct ConsControl). Offsets as the
// stock layout: v at 0, t at 0x18, nh at 0x20, na at 0x24, tostore at 0x28.
struct ConsControl {
    lua50::expdesc v;
    lua50::expdesc* t;
    int nh;
    int na;
    int tostore;
};
static_assert(offsetof(ConsControl, t) == 0x18 && offsetof(ConsControl, nh) == 0x20 &&
              offsetof(ConsControl, na) == 0x24 && offsetof(ConsControl, tostore) == 0x28);

void localstat(lua50::LexState* ls);  // 0x1407c9cc0
void field(lua50::LexState* ls, lua50::expdesc* v);  // 0x1407c9f00
void yindex(lua50::LexState* ls, lua50::expdesc* v);  // 0x1407c9ff0
lua50::Proto* luaY_parser(lua50::lua_State* L, lua50::ZIO* z, lua50::Mbuffer* buff);  // 0x1407ca0e0
void new_localvar(lua50::LexState* ls, lua50::TString* name, int n);  // 0x1407ca2e0
void parlist(lua50::LexState* ls);  // 0x1407ca3b0
void suffixedexp(lua50::LexState* ls, lua50::expdesc* v);  // 0x1407ca5a0
void recfield(lua50::LexState* ls, ConsControl* cc);  // 0x1407ca8f0
void singlevaraux(lua50::FuncState* fs, lua50::TString* n, lua50::expdesc* var, int base);  // 0x1407caa40
lua50::TString* str_checkname(lua50::LexState* ls);  // 0x1407cb420
int subexpr(lua50::LexState* ls, lua50::expdesc* v, int limit);  // 0x1407cb490
void test_then_block(lua50::LexState* ls, lua50::expdesc* v);  // 0x1407cb980
void whilestat(lua50::LexState* ls, int line);  // 0x1407cbab0

}  // namespace leaf
