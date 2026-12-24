#pragma once

// lgc.c of Lua 5.0.2 (Petroglyph layouts from lua50.hpp) recovered from
// 0x1407bc850-0x1407bdb50. Declarations for the recovered functions.
// The mark-and-propagate step 0x1407bcbb0 (823 instructions) is not recovered;
// luaC_step calls it through reimpl::call.

#include "game/lua/lua50.hpp"
#include "game/lua/lua_m/lua_m_common.hpp"

#include <cstddef>

namespace leaf {
void luaC_step(lua50::lua_State* L);  // 0x1407bc850
void luaC_link(lua50::lua_State* L, lua50::GCObject* o, lua50::lu_byte tt);  // 0x1407bca30
std::size_t separate_gc_udata(lua50::lua_State* L);  // 0x1407bca50
void sweep_root_lists(lua50::lua_State* L, int all);  // 0x1407bcb20
void reallymarkobject(lua_m::GCMarkState* gray, lua50::GCObject* o);  // 0x1407bd6d0
int sweeplist(lua50::lua_State* L, lua50::GCObject** p, int deadmask);  // 0x1407bd730
void traverseclosure(lua_m::GCMarkState* gray, lua50::Closure* cl);  // 0x1407bd850
void traversestack(lua_m::GCMarkState* gray, lua50::lua_State* L);  // 0x1407bd9d0
void traversetable(lua_m::GCMarkState* gray, lua50::Table* h);  // 0x1407bdb50
}  // namespace leaf
