#pragma once

// Shared helpers for the lua_n recovery files (lvm.c of Lua 5.0.2, with the
// Petroglyph layouts from lua50.hpp). The Lua macros of lobject.h, lstate.h,
// lvm.c and ltm.h are written out here as small inline helpers. Code of other
// groups is called by its leaf:: name when it is recovered and declared in
// lua_api.hpp.

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

namespace lua_n {

using lua50::CallInfo;
using lua50::GCObject;
using lua50::global_State;
using lua50::lu_byte;
using lua50::lu_mem;
using lua50::lua_Number;
using lua50::lua_State;
using lua50::LUA_TBOOLEAN;
using lua50::LUA_TFUNCTION;
using lua50::LUA_TNIL;
using lua50::LUA_TNUMBER;
using lua50::LUA_TSTRING;
using lua50::LUA_TTABLE;
using lua50::Mbuffer;
using lua50::StkId;
using lua50::G;
using lua50::gt;
using lua50::Table;
using lua50::TObject;
using lua50::TString;

// ltm.h: the TMS events this file uses (order of TMS in ltm.h).
inline constexpr int TM_INDEX = 0;
inline constexpr int TM_NEWINDEX = 1;
inline constexpr int TM_ADD = 5;
inline constexpr int TM_SUB = 6;
inline constexpr int TM_MUL = 7;
inline constexpr int TM_DIV = 8;
inline constexpr int TM_POW = 9;
inline constexpr int TM_LT = 11;
inline constexpr int TM_CONCAT = 13;

// lvm.c MAXTAGLOOP: the limit of chained __index / __newindex lookups.
inline constexpr int MAXTAGLOOP = 100;

// Addresses of original code used through reimpl::call / reimpl::original.
inline constexpr std::uintptr_t kCStrcoll = 0x1407dd988;     // C runtime strcoll(const char*, const char*)

// Lua macros of lobject.h / lstate.h.
inline void setobj(TObject* dst, const TObject* src) { *dst = *src; }
inline void setnvalue(TObject* o, lua_Number n) {
    o->tt = LUA_TNUMBER;
    o->value.n = n;
}
inline void setsvalue(TObject* o, TString* s) {
    o->tt = LUA_TSTRING;
    o->value.gc = reinterpret_cast<GCObject*>(s);
}
inline lua_Number nvalue(const TObject* o) { return o->value.n; }
inline TString* tsvalue(const TObject* o) { return reinterpret_cast<TString*>(o->value.gc); }
inline Table* hvalue(const TObject* o) { return reinterpret_cast<Table*>(o->value.gc); }
inline const char* svalue(const TObject* o) { return lua50::getstr(tsvalue(o)); }

// ldo.h luaD_checkstack. The original compares the byte difference
// stack_last - top with 16 * n (a TObject is 16 bytes), which is the same as
// the TObject difference <= n.
inline void check_stack(lua_State* L, int n) {
    if (L->stack_last - L->top <= n) leaf::luaD_growstack(L, n);
}

// ltm.h fasttm: the cached "no such tag method" bit of a metatable is tested
// without a NULL check of `et` (the metatable is never NULL here; tables take
// the default metatable). `1 << (e & 31)` is truncated to a byte by the test,
// as the original's `test byte ptr [..], sil` does; flags is an lu_byte, so
// bits 8 and up never match.
inline const TObject* fasttm(lua_State* L, Table* et, int e) {
    if ((et->flags & (1 << (e & 31))) != 0) return nullptr;
    return leaf::luaT_gettm(et, e, G(L)->tmname[e]);
}

}  // namespace lua_n
