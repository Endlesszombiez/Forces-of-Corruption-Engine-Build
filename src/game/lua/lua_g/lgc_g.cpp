// lgc.c of Lua 5.0.2: running the __gc metamethods of finalized userdata.

#include "leaf_api_lua_g.hpp"
#include "lua_g_common.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

using namespace lua_g;

namespace leaf {

// lgc.c luaC_callGCTM: calls the __gc metamethod of each userdata on the
// tmudata list. Every userdata first moves to the root udata list and keeps a
// reference on the stack (one slot below the top while its metamethod runs).
// The metamethod is looked up only when the metatable does not cache the
// absence of __gc (bit 2 of its flags). Hooks are off while this runs.
void luaC_callGCTM(lua_State* L) {
    L->top++;  // keep a slot for the userdata being finalized
    const lu_byte oldallowhook = L->allowhook;
    L->allowhook = 0;
    global_State* g = lua50::G(L);
    while (g->tmudata != nullptr) {
        Udata* ud = reinterpret_cast<Udata*>(g->tmudata);
        g->tmudata = ud->next;  // remove from tmudata
        ud->next = g->rootudata;  // and put on the root udata list
        g->rootudata = obj2gco(ud);
        setuvalue(L->top - 1, ud);
        ud->marked = static_cast<lu_byte>(ud->marked & 0xfc);  // clear the separated and finalized bits
        Table* mt = ud->metatable;
        if ((mt->flags & (1 << 2)) == 0) {  // no cached absence of __gc
            const TObject* tm = luaT_gettm(mt, TM_GC, g->tmname[TM_GC]);
            if (tm != nullptr) {
                TObject* func = L->top;
                setobj(func, tm);
                setuvalue(func + 1, ud);
                L->top = func + 2;
                luaD_call(L, func, 0);
            }
        }
    }
    L->allowhook = oldallowhook;
    L->top--;
}
REIMPL_REPLACE(0x1407bc750, luaC_callGCTM);

}  // namespace leaf
