#pragma once
#include "game/lua/lua50.hpp"

namespace leaf {
void patchlistaux(lua50::FuncState* fs, int list, int vtarget, int reg, int dtarget, int reg2, int dtarget2);  // 0x1407ccef0
void luaK_exp2val(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc870
void luaK_infix(lua50::FuncState* fs, int op, lua50::expdesc* v);  // 0x1407ccad0
void luaK_prefix(lua50::FuncState* fs, int op, lua50::expdesc* e);  // 0x1407cd420
void luaK_posfix(lua50::FuncState* fs, int op, lua50::expdesc* e1, lua50::expdesc* e2);  // 0x1407cd100
}  // namespace leaf
