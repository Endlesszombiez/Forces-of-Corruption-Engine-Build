#include "leaf_api_lua_u.hpp"
#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstdint>
#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_g/leaf_api_lua_g.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_bi/leaf_api_lua_bi.hpp"

// ldo.c (Lua 5.0.2) coroutine helpers: lua_yield and the static resume(L, ud)
// that luaD_rawrunprotected runs. The CallInfo of the caller is ci[-1]
// (CallInfo is 0x30 bytes; state at +0x10, savedpc at +0x18). Petroglyph left
// the layouts of lua50.hpp unchanged here.

namespace {

using lua50::CallInfo;
using lua50::Instruction;
using lua50::lua_State;
using lua50::StkId;

// Flags of CallInfo::state (lua50.hpp).
constexpr int kCI_C = lua50::CI_C;
constexpr int kCI_YIELD = lua50::CI_YIELD;

// Error formats are source-owned bytes consumed by luaG_runerror.

}  // namespace

namespace leaf {

// lua_yield(L, nresults): from a Lua function the yield returns -1 with the
// last nresults values moved down to the base of the stack. Yielding across
// a C call or a metamethod (nCcalls != 0) and yielding from a C function whose
// caller is also a C function are errors.
int lua_yield(lua50::lua_State* L, int nresults) {
    if (L->nCcalls != 0) leaf::luaG_runerror(L, "attempt to yield across metamethod/C-call boundary");  // "attempt to yield across metamethod/C-call boundary"
    CallInfo* ci = L->ci;
    if ((ci->state & kCI_C) != 0) {
        if (((ci - 1)->state & kCI_C) != 0) leaf::luaG_runerror(L, "cannot yield a C function");  // "cannot yield a C function"
        const StkId first = L->top - nresults;
        if (L->base < first) {
            for (int i = 0; i < nresults; i++) L->base[i] = first[i];
            L->top = L->base + nresults;
        }
    }
    ci->state |= kCI_YIELD;
    return -1;
}
REIMPL_REPLACE(0x1407bc4b0, lua_yield);

// resume(L, ud): ud points to the number of arguments of the resume. A coroutine
// that has not started (the base CallInfo) is called with luaD_precall; a
// suspended Lua function clears CI_YIELD; a suspended C function is finished
// with luaD_poscall, the number of wanted results being taken from the
// caller's call instruction. Then the interpreter runs until it returns.
void resume(lua50::lua_State* L, void* ud) {
    const int* nargs = static_cast<const int*>(ud);
    CallInfo* ci = L->ci;
    if (ci == L->base_ci) {
        leaf::luaD_precall(L, L->top - (*nargs + 1));
    } else if ((ci->state & kCI_C) == 0) {
        ci->state &= ~kCI_YIELD;
    } else {
        // The caller's savedpc points past its OP_CALL; the word before it is
        // read here with the field extraction of the binary: (i >> 6) & 0x1ff,
        // less one, is the number of results the caller asked for.
        const Instruction i = *((ci - 1)->savedpc - 1);
        const int wanted = static_cast<int>((i >> 6) & 0x1ff) - 1;
        leaf::luaD_poscall(L, wanted, L->top - *nargs);
        if (wanted >= 0) L->top = L->ci->top;
    }
    const StkId result = static_cast<StkId>(leaf::luaV_execute(L));  // luaV_execute(L)
    if (result != nullptr) leaf::luaD_poscall(L, -1, result);
}
REIMPL_REPLACE(0x1407bc5e0, resume);

}  // namespace leaf
