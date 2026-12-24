// Lua 5.0.2 lapi.c, first part (lua_atpanic .. lua_gettable as laid out in the
// binary, 0x1407b8ae0-0x1407b8ef0), with the Petroglyph changes in lua50.hpp.
#include "leaf_api_lua_a.hpp"
#include "lua_a_common.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

using namespace lua_a;

namespace leaf {

// lapi.c luaA_pushobject (0x1407b8af0): copies o to the top, growing the stack
// first if it is full (incr_top: luaD_checkstack(L, 1), then top++).
void luaA_pushobject(lua_State* L, const TObject* o) {
    setobj(L->top, o);
    if (L->stack_last - L->top <= 1) luaD_growstack(L, 1);
    L->top++;
}

// lapi.c: a stack index as a byte offset from L->stack (savestack of
// index2adr). Positive indices are slots from base; 0 gives 0. Used by
// lua_pcall for its error function. The name is not in the binary.
std::ptrdiff_t savestack_index(lua_State* L, int idx) {
    if (idx == 0) return 0;
    TObject* p = idx > 0 ? L->base + (idx - 1) : index2adr(L, idx);
    return reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(L->stack);
}

// lapi.c lua_atpanic (0x1407b8b90): sets the panic function and returns the old one.
lua_CFunction lua_atpanic(lua_State* L, lua_CFunction panicf) {
    lua_CFunction old = L->l_G->panic;
    L->l_G->panic = panicf;
    return old;
}

// lapi.c lua_call (0x1407b8ba0): calls the function below nargs arguments.
void lua_call(lua_State* L, int nargs, int nresults) {
    luaD_call(L, L->top - (nargs + 1), nresults);
}

// lapi.c lua_checkstack (0x1407b8bc0): makes room for size more slots, refusing
// past LUAI_MAXCSTACK slots in use, and raises the CallInfo top to cover them.
int lua_checkstack(lua_State* L, int size) {
    if (static_cast<std::ptrdiff_t>(L->top - L->base) + size > LUAI_MAXCSTACK) return 0;
    if (L->stack_last - L->top <= size) luaD_growstack(L, size);
    if (L->ci->top < L->top + size) L->ci->top = L->top + size;
    return 1;
}

// lapi.c lua_concat (0x1407b8c40): concatenates n values on the top of the stack
// (n == 0 pushes the empty string). Runs a GC step first when due.
void lua_concat(lua_State* L, int n) {
    luaC_checkGC(L);
    if (n >= 2) {
        luaV_concat(L, n, static_cast<int>(L->top - L->base) - 1);
        L->top -= n - 1;
    } else if (n == 0) {
        TObject* top = L->top;
        top->tt = lua50::LUA_TSTRING;
        top->value.gc = reinterpret_cast<GCObject*>(luaS_newlstr(L, nullptr, 0));
        L->top++;
    }
}

// Petroglyph addition, original name unknown (0x1407b8cd0). If the top value is
// a Lua function with no upvalues, dumps its Proto with luaU_dump (0x1407c27a0)
// and returns 1; otherwise returns 0. The dump's own status is not used.
int dump_top_function(lua_State* L, lua_Chunkwriter writer, void* data) {
    const TObject* o = L->top - 1;
    if (o->tt != LUA_TFUNCTION) return 0;
    Closure* cl = reinterpret_cast<Closure*>(o->value.gc);
    if (cl->c.isC != 0 || cl->c.nupvalues != 0) return 0;
    leaf::luaU_dump(L, static_cast<const Proto*>(cl->l.p), writer, data);
    return 1;
}

// lapi.c lua_getfenv (0x1407b8d90): pushes the environment of the value at idx:
// the closure's table for a Lua function, else the globals table.
void lua_getfenv(lua_State* L, int idx) {
    TObject* o = idx > 0 ? L->base + (idx - 1) : index2adr(L, idx);
    const TObject* e = &L->_gt;
    if (o->tt == LUA_TFUNCTION && reinterpret_cast<Closure*>(o->value.gc)->c.isC == 0) {
        e = &reinterpret_cast<Closure*>(o->value.gc)->l.g;
    }
    setobj(L->top, e);
    L->top++;  // incr_top without a stack check, as the binary does
}

// lapi.c lua_getgccount (0x1407b8df0): allocated blocks in KB (nblocks >> 10).
int lua_getgccount(lua_State* L) {
    return static_cast<int>(L->l_G->nblocks >> 10);
}

// lapi.c lua_getgcthreshold (0x1407b8e00): the collector threshold in KB.
int lua_getgcthreshold(lua_State* L) {
    return static_cast<int>(L->l_G->GCthreshold >> 10);
}

// lapi.c lua_getmetatable (0x1407b8e10): pushes the metatable of a table or
// userdata and returns 1; returns 0 when there is none, or when it is the
// default metatable of the global state (Petroglyph check).
int lua_getmetatable(lua_State* L, int idx) {
    TObject* o;
    if (idx > 0) {
        o = L->base + (idx - 1);
        if (o >= L->top) return 0;
    } else {
        o = index2adr(L, idx);
    }
    if (o == nullptr) return 0;
    if (o->tt != LUA_TTABLE && o->tt != LUA_TUSERDATA) return 0;
    Table* mt = o->tt == LUA_TTABLE ? reinterpret_cast<Table*>(o->value.gc)->metatable
                                    : reinterpret_cast<Udata*>(o->value.gc)->metatable;
    if (mt == nullptr) return 0;
    if (reinterpret_cast<GCObject*>(mt) == L->l_G->_defaultmeta.value.gc) return 0;
    L->top->tt = LUA_TTABLE;
    L->top->value.gc = reinterpret_cast<GCObject*>(mt);
    L->top++;
    return 1;
}

// lapi.c lua_gettable (0x1407b8e90): replaces the key on the top with t[key].
void lua_gettable(lua_State* L, int idx) {
    TObject* t = idx > 0 ? L->base + (idx - 1) : index2adr(L, idx);
    const TObject* res = luaV_gettable(L, t, L->top - 1, 0);
    setobj(L->top - 1, res);
}

REIMPL_REPLACE(0x1407b8af0, luaA_pushobject);
REIMPL_REPLACE(0x1407b8b50, savestack_index);
REIMPL_REPLACE(0x1407b8b90, lua_atpanic);
REIMPL_REPLACE(0x1407b8ba0, lua_call);
REIMPL_REPLACE(0x1407b8bc0, lua_checkstack);
REIMPL_REPLACE(0x1407b8c40, lua_concat);
REIMPL_REPLACE(0x1407b8cd0, dump_top_function);
REIMPL_REPLACE(0x1407b8d90, lua_getfenv);
REIMPL_REPLACE(0x1407b8df0, lua_getgccount);
REIMPL_REPLACE(0x1407b8e00, lua_getgcthreshold);
REIMPL_REPLACE(0x1407b8e10, lua_getmetatable);
REIMPL_REPLACE(0x1407b8e90, lua_gettable);

}  // namespace leaf
