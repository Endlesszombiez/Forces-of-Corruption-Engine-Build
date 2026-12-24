#pragma once

// lvm.c of Lua 5.0.2 (Petroglyph layouts from lua50.hpp) recovered from
// 0x1407c5f30-0x1407c8440. luaV_execute (0x1407c6720) is not recovered.

#include "game/lua/lua50.hpp"

namespace leaf {
void Arith(lua50::lua_State* L, lua50::StkId ra, const lua50::TObject* rb, const lua50::TObject* rc, int op);  // 0x1407c5f30
void callTM(lua50::lua_State* L, const lua50::TObject* f, const lua50::TObject* p1, const lua50::TObject* p2);  // 0x1407c6120
int call_binTM(lua50::lua_State* L, const lua50::TObject* p1, const lua50::TObject* p2, lua50::StkId res, int event);  // 0x1407c61b0
int call_orderTM(lua50::lua_State* L, const lua50::TObject* p1, const lua50::TObject* p2, int event);  // 0x1407c6250
const lua50::TObject* get_compTM(lua50::lua_State* L, lua50::Table* mt1, lua50::Table* mt2, int event);  // 0x1407c6300
void luaV_concat(lua50::lua_State* L, int total, int last);  // 0x1407c63c0
const lua50::TObject* gettable_nontable(lua50::lua_State* L, const lua50::TObject* t, const lua50::TObject* key, int loop);  // 0x1407c7ef0
const lua50::TObject* luaV_gettable(lua50::lua_State* L, const lua50::TObject* t, const lua50::TObject* key, int loop);  // 0x1407c7f80
const lua50::TObject* gettable_tablemiss(lua50::lua_State* L, const lua50::TObject* t, const lua50::TObject* key, int loop);  // 0x1407c8010
int luaV_lessthan(lua50::lua_State* L, const lua50::TObject* l, const lua50::TObject* r);  // 0x1407c80a0
void luaV_settable(lua50::lua_State* L, const lua50::TObject* t, const lua50::TObject* key, const lua50::TObject* val);  // 0x1407c8140
int l_strcmp(const lua50::TString* ls, const lua50::TString* rs);  // 0x1407c82c0
const lua50::TObject* luaV_tonumber(const lua50::TObject* obj, lua50::TObject* n);  // 0x1407c8360
int luaV_tostring(lua50::lua_State* L, lua50::StkId obj);  // 0x1407c83c0
}  // namespace leaf
