#pragma once

// Shared helpers for the lua_g recovery files (ltm.c and ldo.c of Lua 5.0.2,
// with the Petroglyph layouts from lua50.hpp). The Lua macros of lobject.h,
// lstate.h, ldo.h and lgc.h are written out here as small inline helpers.
// Original code that this group calls and that is not recovered here is
// reached through reimpl::call with the address the disassembly shows.

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

namespace lua_g {

using lua50::Closure;
using lua50::CallInfo;
using lua50::GCObject;
using lua50::global_State;
using lua50::lu_byte;
using lua50::lu_mem;
using lua50::lua_Number;
using lua50::lua_State;
using lua50::LUA_TFUNCTION;
using lua50::LUA_TNIL;
using lua50::LUA_TNUMBER;
using lua50::LUA_TSTRING;
using lua50::LUA_TTABLE;
using lua50::LUA_TUSERDATA;
using lua50::Proto;
using lua50::StkId;
using lua50::Table;
using lua50::TObject;
using lua50::TString;
using lua50::Udata;
using lua50::UpVal;

// ltm.h: tag method indices (order of TMS in ltm.h; the names table is at 0x1408fd1f0).
inline constexpr int TM_GC = 2;
inline constexpr int TM_CALL = 14;
inline constexpr int TM_N = 15;

// lua.h hook events and masks.
inline constexpr int LUA_HOOKTAILRET = 4;
inline constexpr int LUA_HOOKRET = 1;
inline constexpr int LUA_MASKCALL = 1 << 0;
inline constexpr int LUA_MASKRET = 1 << 1;

// lstate.h / ldo.c limits as the binary uses them.
inline constexpr int LUA_MINSTACK = 20;        // 0x140 bytes of stack slack in the hook and C paths
inline constexpr int LUAI_MAXCALLS = 0x1000;   // CallInfo array limit checked by growCI / restore_stack_limit
inline constexpr int LUAI_MAXCCALLS = 200;     // C call depth limit (luaD_call)
inline constexpr int EXTRA_STACK = 6;          // stack_last = stack + newsize - EXTRA_STACK (binary value)
inline constexpr int CI_C = 1;                 // CallInfo::state bits
inline constexpr int CI_SAVEDPC = 8;
inline constexpr int LUA_ERRRUN = 1;
inline constexpr int LUA_ERRSYNTAX = 3;
inline constexpr int LUA_ERRMEM = 4;
inline constexpr int LUA_ERRERR = 5;

// Addresses of original (unrecovered or other-group) code used by this group.
inline constexpr std::uintptr_t kLuaSNewLStr = 0x1407bf8f0;    // luaS_newlstr(L, str, len)
inline constexpr std::uintptr_t kLuaHNew = 0x1407c0090;        // luaH_new(L, narray, nhash)
inline constexpr std::uintptr_t kLuaHSetNum = 0x1407c0360;     // luaH_setnum(L, t, key)
inline constexpr std::uintptr_t kLuaHSet = 0x1407c02e0;        // luaH_set(L, t, key)
inline constexpr std::uintptr_t kLuaFNewLClosure = 0x1407ba3c0;  // luaF_newLclosure(L, nelems, e)
inline constexpr std::uintptr_t kLuaYParser = 0x1407ca0e0;     // luaY_parser(L, z, buff)
inline constexpr std::uintptr_t kLuaUUndump = 0x1407c4fb0;     // luaU_undump(L, z, buff)
inline constexpr std::uintptr_t kLuaCStep = 0x1407bc850;       // luaC_step(L)
inline constexpr std::uintptr_t kLuaVExecute = 0x1407c6720;    // luaV_execute(L), returns the StkId of the results
inline constexpr std::uintptr_t kLuaGRunError = 0x1407bad30;   // luaG_runerror(L, fmt, ...)
inline constexpr std::uintptr_t kLuaGTypeError = 0x1407bb2e0;  // luaG_typeerror(L, o, op)

// lobject.h: the byte offset of a stack slot from the stack base.
inline std::ptrdiff_t savestack(const lua_State* L, const void* p) {
    return static_cast<const char*>(p) - reinterpret_cast<const char*>(L->stack);
}
inline StkId restorestack(const lua_State* L, std::ptrdiff_t n) {
    return reinterpret_cast<StkId>(reinterpret_cast<char*>(L->stack) + n);
}

inline GCObject* obj2gco(const void* p) { return reinterpret_cast<GCObject*>(const_cast<void*>(p)); }

// lobject.h setobj: copies the tag and the value.
inline void setobj(TObject* dst, const TObject* src) { *dst = *src; }

// lobject.h setnilvalue / setnvalue / setsvalue / sethvalue / setclvalue / setuvalue.
inline void setnilvalue(TObject* o) { o->tt = LUA_TNIL; }
inline void setnvalue(TObject* o, lua_Number n) {
    o->tt = LUA_TNUMBER;
    o->value.n = n;
}
inline void setsvalue(TObject* o, TString* s) {
    o->tt = LUA_TSTRING;
    o->value.gc = obj2gco(s);
}
inline void sethvalue(TObject* o, Table* t) {
    o->tt = LUA_TTABLE;
    o->value.gc = obj2gco(t);
}
inline void setclvalue(TObject* o, Closure* c) {
    o->tt = LUA_TFUNCTION;
    o->value.gc = obj2gco(c);
}
inline void setuvalue(TObject* o, Udata* u) {
    o->tt = LUA_TUSERDATA;
    o->value.gc = obj2gco(u);
}

// lgc.h luaC_checkGC: runs a collector step once the allocation count passes the threshold.
inline void luaC_checkGC(lua_State* L) {
    if (lua50::G(L)->nblocks >= lua50::G(L)->GCthreshold) leaf::luaC_step(L);
}

}  // namespace lua_g
