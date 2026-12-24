// ltm.c of Lua 5.0.2: tag method lookup and the tag method names.

#include "leaf_api_lua_g.hpp"
#include "lua_g_common.hpp"

#include "core/hook.hpp"

#include <cstring>
#include "game/lua/lua_api.hpp"

using namespace lua_g;

namespace leaf {

// ltm.c luaT_gettm: looks the event name up in an events table. A missing tag
// method sets the bit for `event` in the table's flags, so later lookups in
// the same table skip the search (the bit is `1 << (event & 31)`, as bts does).
const TObject* luaT_gettm(Table* events, int event, TString* ename) {
    const TObject* tm = leaf::luaH_getstr(events, ename);
    if (tm->tt == LUA_TNIL) {
        events->flags = static_cast<lu_byte>(events->flags | (1U << (event & 31)));  // cache this fact
        return nullptr;
    }
    return tm;
}
REIMPL_REPLACE(0x1407bb680, luaT_gettm);

// ltm.c luaT_gettmbyobj: the metatable of a table or userdata (both keep it at
// offset 0x10) is searched for the tag method name of `event`. Other types have
// no metatable here and return the nil object. The original does not test the
// metatable for NULL before the lookup; this reproduces that.
const TObject* luaT_gettmbyobj(lua_State* L, const TObject* o, int event) {
    Table* mt;
    if (o->tt == LUA_TTABLE) {
        mt = reinterpret_cast<Table*>(o->value.gc)->metatable;
    } else if (o->tt == LUA_TUSERDATA) {
        mt = reinterpret_cast<Udata*>(o->value.gc)->metatable;
    } else {
        return lua50::nilobject();
    }
    return leaf::luaH_getstr(mt, lua50::G(L)->tmname[event]);
}
REIMPL_REPLACE(0x1407bb6c0, luaT_gettmbyobj);

// ltm.c luaT_init: interns the 15 tag method names ("__index" ... "__call",
// matching the original table at 0x1408fd1f0) and fixes them so they are never
// collected (luaC_fix sets FIXEDMASK, bit 4 of the marked byte).
void luaT_init(lua_State* L) {
    static constexpr const char* names[TM_N] = {
        "__index", "__newindex", "__gc", "__mode", "__eq",
        "__add", "__sub", "__mul", "__div", "__pow",
        "__unm", "__lt", "__le", "__concat", "__call"
    };
    for (int i = 0; i < TM_N; ++i) {
        const std::size_t len = std::strlen(names[i]);
        TString* ts = leaf::luaS_newlstr(L, names[i], len);
        lua50::G(L)->tmname[i] = ts;
        ts->marked = static_cast<lu_byte>(ts->marked | 0x10);  // luaC_fix
    }
}
REIMPL_REPLACE(0x1407bb700, luaT_init);

}  // namespace leaf
