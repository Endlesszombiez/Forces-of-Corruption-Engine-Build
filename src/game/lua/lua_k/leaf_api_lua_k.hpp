#pragma once
#include "game/lua/lua50.hpp"

namespace leaf {
void discharge2anyreg(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cbd50
void discharge2reg(lua50::FuncState* fs, lua50::expdesc* e, int reg);  // 0x1407cbdc0
void negatecondition(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cbf30
int jumponcond(lua50::FuncState* fs, lua50::expdesc* e, int cond);  // 0x1407cbf80
void luaK_checkstack(lua50::FuncState* fs, int n);  // 0x1407cc030
int luaK_code(lua50::FuncState* fs, lua50::Instruction i, int line);  // 0x1407cc080
int luaK_codeABC(lua50::FuncState* fs, int op, int a, int b, int c);  // 0x1407cc180
int luaK_codeABx(lua50::FuncState* fs, int op, int a, int bx);  // 0x1407cc1b0
void luaK_concat(lua50::FuncState* fs, int* l1, int l2);  // 0x1407cc1d0
void luaK_dischargevars(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc220
int luaK_exp2RK(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc320
int luaK_exp2anyreg(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc520
void luaK_exp2nextreg(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc590
void exp2reg(lua50::FuncState* fs, lua50::expdesc* e, int reg);  // 0x1407cc620
void fixjump(lua50::FuncState* fs, int pc, int dest);  // 0x1407cc890
void luaK_fixline(lua50::FuncState* fs, int line);  // 0x1407cc8f0
int luaK_getlabel(lua50::FuncState* fs);  // 0x1407cc910
void luaK_goiffalse(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc920
void luaK_goiftrue(lua50::FuncState* fs, lua50::expdesc* e);  // 0x1407cc9e0
void luaK_indexed(lua50::FuncState* fs, lua50::expdesc* t, lua50::expdesc* k);  // 0x1407ccab0
int luaK_jump(lua50::FuncState* fs);  // 0x1407ccc90
void luaK_nil(lua50::FuncState* fs, int from, int n);  // 0x1407ccd40
int luaK_numberK(lua50::FuncState* fs, lua50::lua_Number r);  // 0x1407ccde0
void luaK_patchlist(lua50::FuncState* fs, int list, int target);  // 0x1407cceb0
void luaK_patchtohere(lua50::FuncState* fs, int list);  // 0x1407cd0a0
void luaK_reserveregs(lua50::FuncState* fs, int n);  // 0x1407cd6e0
void luaK_self(lua50::FuncState* fs, lua50::expdesc* e, lua50::expdesc* key);  // 0x1407cd740
void luaK_setcallreturns(lua50::FuncState* fs, lua50::expdesc* e, int nresults);  // 0x1407cd850
void luaK_storevar(lua50::FuncState* fs, lua50::expdesc* var, lua50::expdesc* ex);  // 0x1407cd8a0
int luaK_stringK(lua50::FuncState* fs, lua50::TString* s);  // 0x1407cd9a0
}  // namespace leaf
