// Lua 5.0.2 lapi.c, middle section (lua_gettop .. lua_pushstring), as linked
// into StarWarsG.exe with the Petroglyph changes in lua50.hpp.
#include "leaf_api_lua_b.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"

#include "game/lua/lua_api.hpp"

namespace {

using lua50::Closure;
using lua50::G;
using lua50::GCObject;
using lua50::lua_CFunction;
using lua50::lua_Chunkreader;
using lua50::lua_Number;
using lua50::lua_State;
using lua50::LUA_TBOOLEAN;
using lua50::LUA_TFUNCTION;
using lua50::LUA_TNIL;
using lua50::LUA_TNUMBER;
using lua50::LUA_TSTRING;
using lua50::LUA_TTABLE;
using lua50::LUA_TTHREAD;
using lua50::LUA_TUSERDATA;
using lua50::Table;
using lua50::TObject;
using lua50::TString;
using lua50::Udata;
using lua50::ZIO;

// lobject.h setobj: copies the tag and the value.
void setobj(TObject* dst, const TObject* src) { *dst = *src; }

// lgc.h luaC_checkGC: collect once nblocks reaches the threshold. The collector
// (luaC_step, 0x1407bc850) is original code.
void luaC_checkGC(lua_State* L) {
    if (G(L)->nblocks >= G(L)->GCthreshold) leaf::luaC_step(L);
}

// lapi.c index2adr for a positive index does no validity check (lua_insert,
// lua_next, lua_pcall's errfunc). Non-positive indices go to the original
// index2adr (0x1407b9f20): stack top + idx, or the pseudo-indices.
TObject* Index_Unchecked(lua_State* L, int idx) {
    if (idx > 0) return L->base + (idx - 1);
    return static_cast<TObject*>(leaf::index2adr(L, idx));
}

// The query form used by lua_lessthan and the lua_is* tests: a positive index at
// or above the top gives null (no value there).
TObject* Index_Or_Null(lua_State* L, int idx) {
    if (idx > 0) {
        TObject* o = L->base + (idx - 1);
        return o >= L->top ? nullptr : o;
    }
    return static_cast<TObject*>(leaf::index2adr(L, idx));
}

// lstate.h / lapi.c savestack: byte offset of a stack slot from the stack base.
std::ptrdiff_t savestack(lua_State* L, const TObject* p) {
    return reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(L->stack);
}

// lapi.c struct CallS, used by lua_pcall with f_call (0x1407b8ae0).
struct CallS {
    TObject* func;
    int nresults;
};
static_assert(sizeof(CallS) == 0x10);

}  // namespace

namespace leaf {

// 0x1407b8ef0: lua_gettop, (L->top - L->base) in slots; the 64-bit difference is
// truncated to int as the stock "cast_int" does.
int lua_gettop(lua_State* L) { return static_cast<int>(L->top - L->base); }
REIMPL_REPLACE(0x1407b8ef0, lua_gettop);

// 0x1407b8f00: lua_insert. Moves the top slot to idx, shifting the slots in
// between up by one. The loop copies from the top down to p, then the copy
// of the old top-1 (now in the slot above the old top) is written to p.
void lua_insert(lua_State* L, int idx) {
    TObject* p = Index_Unchecked(L, idx);
    for (TObject* q = L->top; q > p; --q) setobj(q, q - 1);
    setobj(p, L->top);
}
REIMPL_REPLACE(0x1407b8f00, lua_insert);

// 0x1407b8f60: lua_iscfunction. A function whose closure has isC set (byte 10
// of both closure kinds).
int lua_iscfunction(lua_State* L, int idx) {
    const TObject* o = Index_Or_Null(L, idx);
    if (o == nullptr || o->tt != LUA_TFUNCTION) return 0;
    return reinterpret_cast<Closure*>(o->value.gc)->c.isC != 0 ? 1 : 0;
}
REIMPL_REPLACE(0x1407b8f60, lua_iscfunction);

// 0x1407b8fb0: lua_isnumber. Numbers are numbers; strings count when
// luaV_tonumber (0x1407c8360) converts them. Returns its object pointer or null.
int lua_isnumber(lua_State* L, int idx) {
    const TObject* o = Index_Or_Null(L, idx);
    if (o == nullptr) return 0;
    if (o->tt == LUA_TNUMBER) return 1;
    TObject buffer;
    return static_cast<const TObject*>(leaf::luaV_tonumber(o, &buffer)) != nullptr ? 1 : 0;
}
REIMPL_REPLACE(0x1407b8fb0, lua_isnumber);

// 0x1407b9010: lua_isstring. Tags 3 (number) and 4 (string).
int lua_isstring(lua_State* L, int idx) {
    const TObject* o = Index_Or_Null(L, idx);
    if (o == nullptr) return 0;
    return (o->tt == LUA_TNUMBER || o->tt == LUA_TSTRING) ? 1 : 0;
}
REIMPL_REPLACE(0x1407b9010, lua_isstring);

// 0x1407b9060: lua_lessthan. Both indices are resolved (index1 first) before the
// comparison; a missing value makes the result 0.
int lua_lessthan(lua_State* L, int index1, int index2) {
    const TObject* o1 = Index_Or_Null(L, index1);
    const TObject* o2 = Index_Or_Null(L, index2);
    if (o1 == nullptr || o2 == nullptr) return 0;
    return static_cast<int>(leaf::luaV_lessthan(L, o1, o2));  // luaV_lessthan
}
REIMPL_REPLACE(0x1407b9060, lua_lessthan);

// 0x1407b90f0: lua_load. A null chunk name becomes "?"; the first byte of the
// stream selects binary chunks (the ESC of LUA_SIGNATURE, 0x1b).
int lua_load(lua_State* L, lua_Chunkreader reader, void* data, const char* chunkname) {
    ZIO z;
    if (chunkname == nullptr) chunkname = "?";  // "?"
    leaf::luaZ_init(&z, reader, data, chunkname);  // luaZ_init
    const int c = static_cast<int>(leaf::luaZ_lookahead(&z));  // luaZ_lookahead
    return static_cast<int>(leaf::luaD_protectedparser(L, &z, c == 0x1b ? 1 : 0));  // luaD_protectedparser
}
REIMPL_REPLACE(0x1407b90f0, lua_load);

// 0x1407b9140: lua_newtable.
void lua_newtable(lua_State* L) {
    luaC_checkGC(L);
    TObject* top = L->top;
    top->tt = LUA_TTABLE;
    top->value.gc = reinterpret_cast<GCObject*>(static_cast<Table*>(leaf::luaH_new(L, 0, 0)));  // luaH_new
    ++L->top;
}
REIMPL_REPLACE(0x1407b9140, lua_newtable);

// 0x1407b9190: lua_newthread. luaE_newthread (0x1407b8730) returns the new
// lua_State, which is pushed as a thread value and returned.
lua_State* lua_newthread(lua_State* L) {
    luaC_checkGC(L);
    lua_State* L1 = static_cast<lua_State*>(leaf::luaE_newthread(L));
    TObject* top = L->top;
    top->tt = LUA_TTHREAD;
    top->value.gc = reinterpret_cast<GCObject*>(L1);
    ++L->top;
    return L1;
}
REIMPL_REPLACE(0x1407b9190, lua_newthread);

// 0x1407b91d0: lua_newuserdata. Returns the block just past the Udata header.
void* lua_newuserdata(lua_State* L, std::size_t size) {
    luaC_checkGC(L);
    Udata* u = static_cast<Udata*>(leaf::luaS_newudata(L, size));  // luaS_newudata
    TObject* top = L->top;
    top->value.gc = reinterpret_cast<GCObject*>(u);
    top->tt = LUA_TUSERDATA;
    ++L->top;
    return reinterpret_cast<char*>(u) + sizeof(Udata);
}
REIMPL_REPLACE(0x1407b91d0, lua_newuserdata);

// 0x1407b9220: lua_next. The key is the top slot; a found pair pushes the key
// and value (top +1), otherwise the key is popped (top -1). Returns luaH_next's
// result.
int lua_next(lua_State* L, int idx) {
    TObject* t = Index_Unchecked(L, idx);
    const int more = static_cast<int>(leaf::luaH_next(L, reinterpret_cast<Table*>(t->value.gc), L->top - 1));  // luaH_next
    L->top += more != 0 ? 1 : -1;
    return more;
}
REIMPL_REPLACE(0x1407b9220, lua_next);

// 0x1407b9280: lua_pcall. The error function (if any) is stored as a byte
// offset from the stack base, and the function call frame is passed to luaD_pcall
// with f_call (0x1407b8ae0) as the protected body.
int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc) {
    std::ptrdiff_t ef = 0;
    if (errfunc != 0) ef = savestack(L, Index_Unchecked(L, errfunc));
    CallS c;
    c.func = L->top - (nargs + 1);
    c.nresults = nresults;
    const std::ptrdiff_t old_top = savestack(L, c.func);
    auto f_call = &leaf::f_call;
    return static_cast<int>(leaf::luaD_pcall(L, f_call, static_cast<void*>(&c), old_top, ef));  // luaD_pcall
}
REIMPL_REPLACE(0x1407b9280, lua_pcall);

// 0x1407b9320: lua_pushboolean.
void lua_pushboolean(lua_State* L, int b) {
    TObject* top = L->top;
    top->value.b = b != 0 ? 1 : 0;
    top->tt = LUA_TBOOLEAN;
    ++L->top;
}
REIMPL_REPLACE(0x1407b9320, lua_pushboolean);

// 0x1407b9340: lua_pushcclosure. The n upvalues are the top n slots; the new
// closure replaces them. Closure creation (luaF_newCclosure, 0x1407ba280) takes
// the function pointer.
void lua_pushcclosure(lua_State* L, lua_CFunction fn, int n) {
    luaC_checkGC(L);
    Closure* cl = reinterpret_cast<Closure*>(leaf::luaF_newCclosure(L, n, fn));
    L->top -= n;
    for (int i = n; i-- > 0;) setobj(cl->c.upvalue + i, L->top + i);
    TObject* top = L->top;
    top->tt = LUA_TFUNCTION;
    top->value.gc = reinterpret_cast<GCObject*>(cl);
    ++L->top;
}
REIMPL_REPLACE(0x1407b9340, lua_pushcclosure);

// 0x1407b93f0: lua_pushfstring. The variadic arguments go to luaO_pushvfstring
// (0x1407c33d0), which returns the formatted string.
const char* lua_pushfstring(lua_State* L, const char* fmt, ...) {
    luaC_checkGC(L);
    va_list argp;
    va_start(argp, fmt);
    const char* result = static_cast<const char*>(leaf::luaO_pushvfstring(L, fmt, argp));
    va_end(argp);
    return result;
}
REIMPL_REPLACE(0x1407b93f0, lua_pushfstring);

// 0x1407b9440: Petroglyph addition, original name unknown. Pushes a full
// userdata given the address of its data block (the Udata header is 0x20 bytes
// before it). The inverse of lua_newuserdata's result.
void petroglyph_push_userdata_data(lua_State* L, void* data) {
    TObject* top = L->top;
    top->value.gc = reinterpret_cast<GCObject*>(static_cast<char*>(data) - sizeof(Udata));
    top->tt = LUA_TUSERDATA;
    ++L->top;
}
REIMPL_REPLACE(0x1407b9440, petroglyph_push_userdata_data);

// 0x1407b94a0: lua_pushlstring. The string object comes from luaS_newlstr
// (0x1407bf8f0).
void lua_pushlstring(lua_State* L, const char* s, std::size_t len) {
    luaC_checkGC(L);
    TObject* top = L->top;
    top->tt = LUA_TSTRING;
    top->value.gc = reinterpret_cast<GCObject*>(static_cast<TString*>(leaf::luaS_newlstr(L, s, len)));
    ++L->top;
}
REIMPL_REPLACE(0x1407b94a0, lua_pushlstring);

// 0x1407b9510: lua_pushnil. Only the tag is written; the value is left alone.
void lua_pushnil(lua_State* L) {
    L->top->tt = LUA_TNIL;
    ++L->top;
}
REIMPL_REPLACE(0x1407b9510, lua_pushnil);

// 0x1407b9520: lua_pushnumber. The double arrives in xmm1.
void lua_pushnumber(lua_State* L, lua_Number n) {
    TObject* top = L->top;
    top->value.n = n;
    top->tt = lua50::LUA_TNUMBER;
    ++L->top;
}
REIMPL_REPLACE(0x1407b9520, lua_pushnumber);

// 0x1407b9540: lua_pushstring. A null string pushes nil (and does not collect);
// otherwise it is lua_pushlstring with strlen(s).
void lua_pushstring(lua_State* L, const char* s) {
    if (s == nullptr) {
        L->top->tt = LUA_TNIL;
        ++L->top;
        return;
    }
    lua_pushlstring(L, s, std::strlen(s));
}
REIMPL_REPLACE(0x1407b9540, lua_pushstring);

}  // namespace leaf
