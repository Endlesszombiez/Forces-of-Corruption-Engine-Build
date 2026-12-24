// lgc.c of Lua 5.0.2: the collector step, the sweep of the object lists and
// the bookkeeping of new objects and of userdata with __gc.

#include "leaf_api_lua_m.hpp"
#include "lua_m_common.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_g/leaf_api_lua_g.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_bk/leaf_api_lua_bk.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"

using namespace lua_m;

namespace leaf {

// lgc.c luaC_link: puts a new collectable object on the root list with tag tt.
void luaC_link(lua50::lua_State* L, lua50::GCObject* o, lua50::lu_byte tt) {
    lua50::global_State* g = lua50::G(L);
    o->gch.next = g->rootgc;
    g->rootgc = o;
    o->gch.marked = 0;
    o->gch.tt = tt;
}
REIMPL_REPLACE(0x1407bca30, luaC_link);

// Userdata with a __gc metamethod that are no longer reachable (separated,
// bit 0x02, and white) move from the root udata list to tmudata; the others
// lose the separated bit. The return value is the size of the moved userdata
// (len + 0x20 each). Original name unknown.
std::size_t separate_gc_udata(lua50::lua_State* L) {
    lua50::global_State* g = lua50::G(L);
    std::size_t moved_size = 0;
    GCObject* moved_head = nullptr;
    GCObject** moved_tail = &moved_head;  // link that receives the next moved object
    GCObject** prev = &g->rootudata;      // link that points at curr
    GCObject* curr = g->rootudata;
    while (curr != nullptr) {
        bool moved = false;
        if ((curr->gch.marked & kMarkedOrFixed) == 0 && (curr->gch.marked & kSeparatedBit) != 0) {
            lua50::Table* mt = reinterpret_cast<lua50::Udata*>(curr)->metatable;
            if ((mt->flags & kNoGcFlag) == 0 &&
                leaf::luaT_gettm(mt, TM_GC, g->tmname[TM_GC]) != nullptr) {
                moved_size += reinterpret_cast<lua50::Udata*>(curr)->len + 0x20;
                *prev = curr->gch.next;  // unlink from rootudata
                curr->gch.next = nullptr;
                *moved_tail = curr;  // and append to the moved list
                moved_tail = &curr->gch.next;
                moved = true;
            } else {
                curr->gch.marked = static_cast<lu_byte>(curr->gch.marked & ~kSeparatedBit);
            }
        }
        if (moved) {
            curr = *prev;  // prev still points at the next object
        } else {
            prev = &curr->gch.next;
            curr = curr->gch.next;
        }
    }
    *moved_tail = g->tmudata;  // tmudata = moved list + old tmudata
    g->tmudata = moved_head;
    return moved_size;
}
REIMPL_REPLACE(0x1407bca50, separate_gc_udata);

// lgc.c sweep of the whole heap: with all != 0 every object is freed (the
// deadmask 0x100 is above any marked byte); otherwise unmarked objects are
// freed and marked ones keep their list position with the white bit cleared.
// The root udata list, every string hash chain and the root gc list are swept.
// The original name is not in the binary (lua_a calls it as separateudata(L,1),
// but the code frees objects and does not move userdata).
void sweep_root_lists(lua50::lua_State* L, int all) {
    const int deadmask = all != 0 ? 0x100 : 0;
    lua50::global_State* g = lua50::G(L);
    sweeplist(L, &g->rootudata, deadmask);
    for (int i = 0; i < g->strt.size; ++i) {
        g->strt.nuse -= sweeplist(L, &g->strt.hash[i], deadmask);
    }
    sweeplist(L, &g->rootgc, deadmask);
}
REIMPL_REPLACE(0x1407bcb20, sweep_root_lists);

// lgc.c sweeplist: walks one object list. An object whose marked byte is above
// deadmask survives (its white bit is cleared); the others are unlinked and
// freed by their type. Returns the number of unlinked objects.
int sweeplist(lua50::lua_State* L, GCObject** p, int deadmask) {
    int freed = 0;
    GCObject* curr = *p;
    while (curr != nullptr) {
        if (deadmask < static_cast<int>(curr->gch.marked)) {
            curr->gch.marked = static_cast<lu_byte>(curr->gch.marked & ~1);
            p = &curr->gch.next;
            curr = *p;
            continue;
        }
        ++freed;
        *p = curr->gch.next;  // unlink
        switch (curr->gch.tt) {
            case lua50::LUA_TSTRING: {
                lu_mem size = static_cast<lu_mem>(reinterpret_cast<lua50::TString*>(curr)->len) + 0x19;
                leaf::luaM_realloc(L, curr, size, 0);
                break;
            }
            case lua50::LUA_TTABLE:
                leaf::luaH_free(L, reinterpret_cast<Table*>(curr));
                break;
            case lua50::LUA_TFUNCTION:
                leaf::luaF_freeclosure(L, reinterpret_cast<lua50::Closure*>(curr));
                break;
            case lua50::LUA_TUSERDATA: {
                lu_mem size = static_cast<lu_mem>(reinterpret_cast<lua50::Udata*>(curr)->len) + 0x20;
                leaf::luaM_realloc(L, curr, size, 0);
                break;
            }
            case lua50::LUA_TTHREAD:
                leaf::luaE_freethread(L, reinterpret_cast<lua50::lua_State*>(curr));
                break;
            case lua50::LUA_TPROTO:
                leaf::luaF_freeproto(L, reinterpret_cast<lua50::Proto*>(curr));
                break;
            case lua50::LUA_TUPVAL:
                leaf::luaM_realloc(L, curr, 0x28, 0);
                break;
            default:
                break;  // not a collectable type: only unlinked
        }
        curr = *p;
    }
    return freed;
}
REIMPL_REPLACE(0x1407bd730, sweeplist);

// lgc.c luaC_step: one collection cycle. Marks (through the unrecovered
// 0x1407bcbb0, which returns the number of bytes still in use), sweeps the
// lists, shrinks the string hash and the buffer when they are mostly empty,
// sets the next threshold and runs the pending __gc metamethods.
void luaC_step(lua50::lua_State* L) {
    lua50::global_State* g = lua50::G(L);
    const int total = static_cast<int>(leaf::mark(L));
    sweeplist(L, &g->rootudata, 0);
    for (int i = 0; i < g->strt.size; ++i) {
        g->strt.nuse -= sweeplist(L, &g->strt.hash[i], 0);
    }
    sweeplist(L, &g->rootgc, 0);

    if (g->strt.nuse < g->strt.size / 4 && g->strt.size > 0x40) {
        leaf::luaS_resize(L, g->strt.size / 2);
    }
    if (g->buff.size > 0x40) {
        const lu_mem size = static_cast<lu_mem>(g->buff.size);
        g->buff.buffer = static_cast<char*>(leaf::luaM_realloc(L, g->buff.buffer, size, size >> 1));
        g->buff.size = size >> 1;
    }
    g->GCthreshold = static_cast<lu_mem>(static_cast<int>(g->nblocks) * 2 - total);
    leaf::luaC_callGCTM(L);
}
REIMPL_REPLACE(0x1407bc850, luaC_step);

}  // namespace leaf
