#pragma once

#include "game/lua/lua50.hpp"

namespace leaf {
void callallgcTM(lua50::lua_State* L);  // 0x1407b8340
int Dump_String_Table(lua50::lua_State* L);  // 0x1407d13e0
std::size_t mark(lua50::lua_State* L);  // 0x1407bcbb0
}  // namespace leaf
