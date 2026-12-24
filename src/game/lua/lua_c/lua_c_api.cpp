// Lua 5.0.2 lapi.c (end of file) and the luaA_/luaF_ helpers next to it, as
// linked into StarWarsG.exe. Layouts come from game/lua/lua50.hpp.
#include "leaf_api_lua_c.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

using namespace lua50;

namespace {

// Lua macros from lobject.h / lstate.h / lapi.h, written as helpers.
inline void setobj(TObject* dst, const TObject* src) { *dst = *src; }
inline bool ttisnil(const TObject* o) { return o->tt == LUA_TNIL; }
inline Table* hvalue(const TObject* o) { return reinterpret_cast<Table*>(o->value.gc); }
inline TString* tsvalue(const TObject* o) { return reinterpret_cast<TString*>(o->value.gc); }
inline Udata* uvalue(const TObject* o) { return reinterpret_cast<Udata*>(o->value.gc); }
inline Closure* clvalue(const TObject* o) { return reinterpret_cast<Closure*>(o->value.gc); }
inline lua_State* thvalue(const TObject* o) { return reinterpret_cast<lua_State*>(o->value.gc); }

// luaC_checkGC: the collector step (0x1407bc850, one argument; the stock
// luaC_collect name is not confirmed for this Petroglyph build) runs once the
// allocated block count reaches the threshold.
inline void luaC_checkGC(lua_State* L) {
    if (G(L)->nblocks >= G(L)->GCthreshold) leaf::luaC_step(L);
}

// api_check-free stack lookup as the callers inline it: a positive index is a
// slot above base without a top check; anything else goes through index2adr.
TObject* stack_slot(lua_State* L, int idx) {
    return idx > 0 ? L->base + (idx - 1) : leaf::index2adr(L, idx);
}

// Positive indices at or past top have no value (NULL), as in index2adr for
// idx > 0 in the original.
TObject* value_slot(lua_State* L, int idx) {
    if (idx > 0) {
        TObject* o = L->base + (idx - 1);
        return o < L->top ? o : nullptr;
    }
    return leaf::index2adr(L, idx);
}

}  // namespace

namespace leaf {

// Stock 5.0.2 static index2adr. Pseudo-indices: above LUA_REGISTRYINDEX is a
// slot relative to top (0 included), GLOBALS is L->_gt, REGISTRY is the
// registry in global_State; below that, upvalue (GLOBALSINDEX - idx) of the
// closure in the function slot base[-1]. An upvalue index past nupvalues gives
// NULL (the original has no check here).
TObject* index2adr(lua_State* L, int idx) {
    if (idx > LUA_REGISTRYINDEX) return L->top + idx;
    if (idx == LUA_GLOBALSINDEX) return gt(L);
    if (idx == LUA_REGISTRYINDEX) return registry(L);
    Closure* cl = clvalue(L->base - 1);
    int n = LUA_GLOBALSINDEX - idx;
    if (n <= cl->c.nupvalues) return &cl->c.upvalue[n - 1];
    return nullptr;
}

void lua_pushvalue(lua_State* L, int idx) {
    setobj(L->top, stack_slot(L, idx));
    L->top++;
}

// lua_pushvfstring: collector check, then luaO_pushvfstring (tail call).
const char* lua_pushvfstring(lua_State* L, const char* fmt, void* argp) {
    luaC_checkGC(L);
    return static_cast<const char*>(leaf::luaO_pushvfstring(L, fmt, static_cast<va_list>(argp)));
}

int lua_rawequal(lua_State* L, int index1, int index2) {
    TObject* o1 = value_slot(L, index1);
    TObject* o2 = value_slot(L, index2);
    if (o1 != nullptr && o2 != nullptr) return leaf::luaO_rawequalObj(o1, o2);
    return 0;
}

// t[top-1] = t[top-1][...]: the key on top is replaced by its value (raw get).
void lua_rawget(lua_State* L, int idx) {
    Table* t = hvalue(stack_slot(L, idx));
    TObject* key = L->top - 1;
    const TObject* res = leaf::luaH_get(t, key);
    setobj(key, res);
}

// Pushes t[n] (raw, unsigned n).
void lua_rawgeti(lua_State* L, int idx, int n) {
    Table* t = hvalue(stack_slot(L, idx));
    const TObject* res = leaf::luaH_getnum(t, n);
    setobj(L->top, res);
    L->top++;
}

// Raw set: t[top-2] = top[-1]; pops both.
void lua_rawset(lua_State* L, int idx) {
    Table* t = hvalue(stack_slot(L, idx));
    TObject* top = L->top;
    TObject* res = leaf::luaH_set(L, t, top - 2);
    setobj(res, top - 1);
    L->top -= 2;
}

// Raw set with integer key: t[n] = top[-1]; pops the value.
void lua_rawseti(lua_State* L, int idx, int n) {
    Table* t = hvalue(stack_slot(L, idx));
    TObject* top = L->top;
    TObject* res = leaf::luaH_setnum(L, t, n);
    setobj(res, top - 1);
    L->top -= 1;
}

// Removes the element at idx, shifting the slots above it down by one.
void lua_remove(lua_State* L, int idx) {
    TObject* p = stack_slot(L, idx);
    while (++p < L->top) setobj(p - 1, p);
    L->top -= 1;
}

// Replaces the value at idx with top[-1] and pops it.
void lua_replace(lua_State* L, int idx) {
    TObject* top = L->top;
    setobj(stack_slot(L, idx), top - 1);
    L->top -= 1;
}

// Sets the environment (globals table) of a non-C function. The value is popped
// whether or not it was stored; returns 1 on success.
int lua_setfenv(lua_State* L, int idx) {
    TObject* o = stack_slot(L, idx);
    L->top -= 1;
    TObject* newtop = L->top;
    if (o->tt == LUA_TFUNCTION && clvalue(o)->c.isC == 0) {
        setobj(&clvalue(o)->l.g, newtop);
        return 1;
    }
    return 0;
}

// Petroglyph: a limit below 0x400000 is scaled by 1024; anything larger
// disables the collector (threshold -1). Collects if the threshold is already
// reached.
void lua_setgcthreshold(lua_State* L, std::uint32_t limit) {
    G(L)->GCthreshold = limit < 0x400000u ? limit << 10 : 0xffffffffu;
    if (G(L)->nblocks >= G(L)->GCthreshold) leaf::luaC_step(L);
}

// Sets the metatable of the value at objindex from top[-1] (a nil metatable
// means the global default metatable, Petroglyph). Only tables and userdata
// take it; other types pop the value and return 0.
int lua_setmetatable(lua_State* L, int objindex) {
    TObject* obj = stack_slot(L, objindex);
    TObject* mt = L->top - 1;
    if (ttisnil(mt)) mt = defaultmeta(L);
    Table* metatable = reinterpret_cast<Table*>(mt->value.gc);
    if (obj->tt == LUA_TTABLE) {
        hvalue(obj)->metatable = metatable;
    } else if (obj->tt == LUA_TUSERDATA) {
        uvalue(obj)->metatable = metatable;
    } else {
        L->top -= 1;
        return 0;
    }
    L->top -= 1;
    return 1;
}

// t[top-2] = top[-1] through luaV_settable (metamethods honoured); pops both.
void lua_settable(lua_State* L, int idx) {
    TObject* t = stack_slot(L, idx);
    TObject* top = L->top;
    leaf::luaV_settable(L, t, top - 2, top - 1);
    L->top -= 2;
}

// Sets the stack size: a non-negative idx fills with nil up to base + idx; a
// negative one pops -idx-1 values.
void lua_settop(lua_State* L, int idx) {
    if (idx >= 0) {
        TObject* newtop = L->base + idx;
        while (L->top < newtop) {
            L->top->tt = LUA_TNIL;
            L->top++;
        }
        L->top = newtop;
    } else {
        L->top += idx + 1;
    }
}

// String length; converts a number in place (luaV_tostring) first.
std::size_t lua_strlen(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr) return 0;
    if (o->tt != LUA_TSTRING) {
        if (static_cast<int>(leaf::luaV_tostring(L, o)) == 0) return 0;
    }
    return tsvalue(o)->len;
}

// Truth value: false for missing, nil and false.
int lua_toboolean(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr || o->tt == LUA_TNIL) return 0;
    if (o->tt == LUA_TBOOLEAN && o->value.b == 0) return 0;
    return 1;
}

// Number value; a convertible value goes through luaV_tonumber, otherwise 0.
lua_Number lua_tonumber(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr) return 0.0;
    if (o->tt == LUA_TNUMBER) return o->value.n;
    TObject n;
    const TObject* r = static_cast<const TObject*>(leaf::luaV_tonumber(o, &n));
    if (r == nullptr) return 0.0;
    return r->value.n;
}

// lua_topointer: table/function/thread/light userdata give the object pointer,
// full userdata the address of its data block (after the Udata header).
const void* lua_topointer(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr) return nullptr;
    switch (o->tt) {
        case LUA_TLIGHTUSERDATA:
        case LUA_TTABLE:
        case LUA_TFUNCTION:
        case LUA_TTHREAD:
            return o->value.p;
        case LUA_TUSERDATA:
            return reinterpret_cast<char*>(uvalue(o)) + sizeof(Udata);
        default:
            return nullptr;
    }
}

// String value (no length output), converting a number in place. The collector
// check runs after a conversion, not for a value that is already a string.
const char* lua_tostring(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr) return nullptr;
    if (o->tt == LUA_TSTRING) return getstr(tsvalue(o));
    const char* result = nullptr;
    if (static_cast<int>(leaf::luaV_tostring(L, o)) != 0) result = getstr(tsvalue(o));
    luaC_checkGC(L);
    return result;
}

lua_State* lua_tothread(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o != nullptr && o->tt == LUA_TTHREAD) return thvalue(o);
    return nullptr;
}

// Light userdata pointer, or the data block of a full userdata.
void* lua_touserdata(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr) return nullptr;
    if (o->tt == LUA_TLIGHTUSERDATA) return o->value.p;
    if (o->tt == LUA_TUSERDATA) return reinterpret_cast<char*>(uvalue(o)) + sizeof(Udata);
    return nullptr;
}

// Type tag, or LUA_TNONE (-1) for a slot without a value.
int lua_type(lua_State* L, int idx) {
    TObject* o = value_slot(L, idx);
    if (o == nullptr) return LUA_TNONE;
    return o->tt;
}

// Name of a type tag; "no value" for LUA_TNONE. The table is luaT_typenames.
const char* lua_typename(lua_State* L, int t) {
    (void)L;
    return lua50::type_name(t);
}

// Moves the top n values of from onto to. from's top is read again for each
// value, as the original does (matters when from == to).
void lua_xmove(lua_State* from, lua_State* to, int n) {
    from->top -= n;
    for (int k = 0; k < n; ++k) {
        setobj(to->top, from->top + k);
        to->top++;
    }
}

// Closes the open upvalues at or above level: each takes a copy of its stack
// value, and is linked back to the collector (luaC_link, original 0x1407bca30).
void luaF_close(lua_State* L, StkId level) {
    while (L->openupval != nullptr) {
        UpVal* uv = reinterpret_cast<UpVal*>(L->openupval);
        if (!(level <= uv->v)) break;
        setobj(&uv->value, uv->v);
        uv->v = &uv->value;
        L->openupval = uv->next;
        leaf::luaC_link(L, reinterpret_cast<GCObject*>(uv), static_cast<lu_byte>(LUA_TUPVAL));
    }
}

}  // namespace leaf

REIMPL_REPLACE(0x1407b9600, leaf::lua_pushvalue);
REIMPL_REPLACE(0x1407b9640, leaf::lua_pushvfstring);
REIMPL_REPLACE(0x1407b9690, leaf::lua_rawequal);
REIMPL_REPLACE(0x1407b9720, leaf::lua_rawget);
REIMPL_REPLACE(0x1407b9770, leaf::lua_rawgeti);
REIMPL_REPLACE(0x1407b97c0, leaf::lua_rawset);
REIMPL_REPLACE(0x1407b9820, leaf::lua_rawseti);
REIMPL_REPLACE(0x1407b9880, leaf::lua_remove);
REIMPL_REPLACE(0x1407b98e0, leaf::lua_replace);
REIMPL_REPLACE(0x1407b9930, leaf::lua_setfenv);
REIMPL_REPLACE(0x1407b9990, leaf::lua_setgcthreshold);
REIMPL_REPLACE(0x1407b99d0, leaf::lua_setmetatable);
REIMPL_REPLACE(0x1407b9a60, leaf::lua_settable);
REIMPL_REPLACE(0x1407b9ab0, leaf::lua_settop);
REIMPL_REPLACE(0x1407b9b10, leaf::lua_strlen);
REIMPL_REPLACE(0x1407b9b70, leaf::lua_toboolean);
REIMPL_REPLACE(0x1407b9bc0, leaf::lua_tonumber);
REIMPL_REPLACE(0x1407b9c20, leaf::lua_topointer);
REIMPL_REPLACE(0x1407b9cc0, leaf::lua_tostring);
REIMPL_REPLACE(0x1407b9d60, leaf::lua_tothread);
REIMPL_REPLACE(0x1407b9da0, leaf::lua_touserdata);
REIMPL_REPLACE(0x1407b9e00, leaf::lua_type);
REIMPL_REPLACE(0x1407b9e40, leaf::lua_typename);
REIMPL_REPLACE(0x1407b9ed0, leaf::lua_xmove);
REIMPL_REPLACE(0x1407b9f20, leaf::index2adr);
REIMPL_REPLACE(0x1407b9f90, leaf::luaF_close);
