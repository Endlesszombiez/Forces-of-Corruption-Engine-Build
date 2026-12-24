#pragma once

// Shared helpers for the lua_a recovery files (lstate.c and the first part of
// lapi.c, Lua 5.0.2 with the Petroglyph changes in lua50.hpp). The Lua macros
// of lobject.h / lstate.h / ldo.h / lgc.h are written out here as small inline
// helpers. Original code that this group calls is reached through
// reimpl::call; the addresses are the ones the disassembly shows.

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
// Recovered original functions of the sibling groups, called directly (not forwarded).
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_h/leaf_api_lua_h.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"

#include "game/lua/lua_api.hpp"

namespace lua_a {

using lua50::CClosure;
using lua50::CallInfo;
using lua50::Closure;
using lua50::GCObject;
using lua50::global_State;
using lua50::lua_CFunction;
using lua50::lua_Chunkwriter;
using lua50::lua_State;
using lua50::LUA_TFUNCTION;
using lua50::LUA_TNIL;
using lua50::LUA_TSTRING;
using lua50::LUA_TTABLE;
using lua50::LUA_TUSERDATA;
using lua50::Proto;
using lua50::Table;
using lua50::TObject;
using lua50::TString;
using lua50::Udata;

// Size of the CallInfo array of a new thread and of its value stack (ldo.c).
inline constexpr int BASIC_CI_SIZE = 8;
inline constexpr int BASIC_STACK_SIZE_PLUS_EXTRA = 0x2d;  // 2*MINSTACK + EXTRA_STACK
inline constexpr int MINSTACK = 20;
inline constexpr int LUAI_MAXCSTACK = 0x800;
inline constexpr int LUA_ERRMEM = 4;
inline constexpr std::uint8_t kThreadTag = 8;  // LUA_TTHREAD
inline constexpr std::uint32_t kSizeofLuaState = 0xd0;     // sizeof(lua_State)
inline constexpr std::uint32_t kSizeofGlobalState = 0x188;  // sizeof(global_State)
static_assert(sizeof(lua50::lua_State) == kSizeofLuaState);
static_assert(sizeof(lua50::global_State) == kSizeofGlobalState);

// lapi.c struct CallS (the userdata that lua_pcall hands to f_call).
struct CallS {
    TObject* func;
    int nresults;
};
static_assert(sizeof(CallS) == 0x10);

// lobject.h setobj: copies the tag and the value.
inline void setobj(TObject* dst, const TObject* src) { *dst = *src; }

// lobject.h setnilvalue.
inline void setnilvalue(TObject* o) { o->tt = LUA_TNIL; }

// lmem.c luaM_realloc (0x1407bf7e0), called as (L, block, oldsize, size).
// Freeing is luaM_realloc(L, block, oldsize, 0); the game's CRT does the work.
inline void* luaM_realloc(lua_State* L, void* block, std::uint32_t oldsize, std::uint32_t size) {
    return leaf::luaM_realloc(L, block, oldsize, size);
}

// lmem.c luaM_growaux_ (0x1407bf6f0): grows the array at *size and returns it.
inline void* luaM_growaux_(lua_State* L, void* block, int* size, int size_elem, int limit, const char* errormsg) {
    return leaf::luaM_growaux_(L, block, size, size_elem, limit, errormsg);
}

// ldo.c luaD_growstack (0x1407bbbc0) and luaD_call (0x1407bb9e0).
inline void luaD_growstack(lua_State* L, int n) { leaf::luaD_growstack(L, n); }
inline void luaD_call(lua_State* L, TObject* func, int nresults) { leaf::luaD_call(L, func, nresults); }

// ldo.c luaD_rawrunprotected (0x1407bc0d0): runs f under the error recovery point.
inline int luaD_rawrunprotected(lua_State* L, void (*f)(lua_State*, void*), void* ud) {
    return leaf::luaD_rawrunprotected(L, f, ud);
}

// ldo.c luaD_throw (0x1407bc470): longjmps to the recovery point; never returns.
inline void luaD_throw(lua_State* L, int errcode) { leaf::luaD_throw(L, errcode); }

// ldo.c luaF_close (0x1407b9f90): closes the upvalues at or above level.
inline void luaF_close(lua_State* L, TObject* level) { leaf::luaF_close(L, level); }

// lgc.c luaC_link (0x1407bca30): puts a new object on the root list with tag tt.
inline void luaC_link(lua_State* L, GCObject* o, std::uint8_t tt) { leaf::luaC_link(L, o, tt); }

// lgc.h luaC_checkGC: collect once nblocks reaches the threshold. The
// collector step (0x1407bc850) is original code.
inline void luaC_checkGC(lua_State* L) {
    if (L->l_G->nblocks >= L->l_G->GCthreshold) leaf::luaC_step(L);
}

// lapi.c index2adr for non-positive indices and pseudo-indices (0x1407b9f20).
inline TObject* index2adr(lua_State* L, int idx) { return leaf::index2adr(L, idx); }

// lvm.c luaV_concat (0x1407c63c0) and luaV_gettable (0x1407c7f80, loop counter).
inline void luaV_concat(lua_State* L, int total, int last) { leaf::luaV_concat(L, total, last); }
inline const TObject* luaV_gettable(lua_State* L, const TObject* t, TObject* key, int loop) {
    return static_cast<const TObject*>(leaf::luaV_gettable(L, t, key, loop));
}

// lstring.c luaS_newlstr (0x1407bf8f0).
inline TString* luaS_newlstr(lua_State* L, const char* str, std::size_t len) {
    return leaf::luaS_newlstr(L, str, len);
}

// ltable.c luaH_new (0x1407c0090).
inline Table* luaH_new(lua_State* L, int narray, int nhash) { return leaf::luaH_new(L, narray, nhash); }

// lu_mem and the stack index helpers of lapi.c, as lua_b uses them.
inline std::uint32_t Block_Bytes_Of_CallInfo(const lua_State* L) {
    return static_cast<std::uint32_t>(L->size_ci) * 48u;  // sizeof(CallInfo) * size_ci
}
inline std::uint32_t Block_Bytes_Of_Stack(const lua_State* L) {
    return static_cast<std::uint32_t>(L->stacksize) * 16u;  // sizeof(TObject) * stacksize
}

}  // namespace lua_a
