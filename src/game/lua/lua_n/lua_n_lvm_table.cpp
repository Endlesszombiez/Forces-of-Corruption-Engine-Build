// lvm.c of Lua 5.0.2: indexing and assignment with metamethods (luaV_gettable
// and its helpers, luaV_settable).

#include "leaf_api_lua_n.hpp"
#include "lua_n_common.hpp"

#include <cstdint>
#include "game/lua/lua_api.hpp"

using namespace lua_n;

namespace leaf {

// lvm.c luaV_gettable (Lua 5.0.2, loop counted): t[key]. A table yields the
// stored value, or the __index path when that value is nil. A non-table goes
// through gettable_nontable. Returns a pointer to the value (possibly a result
// slot at L->top, or the nil object).
const TObject* luaV_gettable(lua_State* L, const TObject* t, const TObject* key, int loop) {
    if (loop > MAXTAGLOOP) luaG_runerror(L, "loop in gettable");  // "loop in gettable"
    if (t->tt == LUA_TTABLE) {
        const TObject* v = luaH_get(hvalue(t), key);
        if (v->tt == LUA_TNIL) return gettable_tablemiss(L, t, key, loop + 1);
        return v;
    }
    return gettable_nontable(L, t, key, loop + 1);
}
REIMPL_REPLACE(0x1407c7f80, luaV_gettable);

// Lua 5.0.2 lvm.c, the part of luaV_gettable for a value that is not a table
// (no name of its own in the binary). Its __index is a function (called with
// t and key; the result is left at L->top) or another object (indexed again).
const TObject* gettable_nontable(lua_State* L, const TObject* t, const TObject* key, int loop) {
    const TObject* tm = luaT_gettmbyobj(L, t, TM_INDEX);
    if (tm->tt == LUA_TNIL) luaG_typeerror(L, t, "index");  // "index"
    if (tm->tt == LUA_TFUNCTION) {
        callTM(L, tm, t, key);
        return L->top;
    }
    return luaV_gettable(L, tm, key, loop);
}
REIMPL_REPLACE(0x1407c7ef0, gettable_nontable);

// Lua 5.0.2 lvm.c, the table case of luaV_gettable after a nil raw value: the
// __index of the table's metatable (the metatable is never NULL here, see
// fasttm). A missing __index gives the nil object; a function is called with
// (t, key) and the result is left at L->top; otherwise it is indexed again.
// The metatable test reads the flags directly, as the original does.
const TObject* gettable_tablemiss(lua_State* L, const TObject* t, const TObject* key, int loop) {
    Table* mt = hvalue(t)->metatable;
    if ((mt->flags & 1) == 0) {  // TM_INDEX not known to be absent
        const TObject* tm = luaT_gettm(mt, TM_INDEX, G(L)->tmname[TM_INDEX]);
        if (tm != nullptr) {
            if (tm->tt == LUA_TFUNCTION) {
                callTM(L, tm, t, key);
                return L->top;
            }
            return luaV_gettable(L, tm, key, loop);
        }
    }
    return lua50::nilobject();
}
REIMPL_REPLACE(0x1407c8010, gettable_tablemiss);

// lvm.c luaV_settable (Lua 5.0.2): t[key] = val, honouring __newindex. A table
// slot that is set, a table whose metatable has no __newindex, or a table without
// that tag method stores directly. Otherwise __newindex is a function (called
// with (t, key, val) and no results) or another object (assigned in turn).
void luaV_settable(lua_State* L, const TObject* t, const TObject* key, const TObject* val) {
    for (int count = 0; count < MAXTAGLOOP + 1; ++count) {
        const TObject* tm;
        if (t->tt == LUA_TTABLE) {
            Table* h = hvalue(t);
            TObject* slot = luaH_set(L, h, key);
            if (slot->tt != LUA_TNIL) {
                setobj(slot, val);
                return;
            }
            Table* mt = h->metatable;
            if ((mt->flags & 2) != 0) {  // TM_NEWINDEX known to be absent
                setobj(slot, val);
                return;
            }
            tm = luaT_gettm(mt, TM_NEWINDEX, G(L)->tmname[TM_NEWINDEX]);
            if (tm == nullptr) {
                setobj(slot, val);
                return;
            }
        } else {
            tm = luaT_gettmbyobj(L, t, TM_NEWINDEX);
            if (tm->tt == LUA_TNIL) luaG_typeerror(L, t, "index");  // "index"
        }
        if (tm->tt == LUA_TFUNCTION) {
            // Push the function, t, key and val, and call it with no results.
            setobj(L->top, tm);
            setobj(L->top + 1, t);
            setobj(L->top + 2, key);
            setobj(L->top + 3, val);
            check_stack(L, 4);
            StkId func = L->top;  // reloaded after a stack growth
            L->top = func + 4;
            luaD_call(L, func, 0);
            return;
        }
        t = tm;  // assign into the __newindex object
    }
    luaG_runerror(L, "loop in settable");  // "loop in settable"
}
REIMPL_REPLACE(0x1407c8140, luaV_settable);

}  // namespace leaf
