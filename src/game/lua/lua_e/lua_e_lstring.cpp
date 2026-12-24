#include "leaf_api_lua_e.hpp"
#include "lua_e_common.hpp"

#include <cstring>
#include "game/lua/lua_api.hpp"

using namespace lua50;

namespace leaf {

// luaS_freeall: frees the string hash table (the strings themselves are freed by the GC).
void luaS_freeall(lua_State* L) {
    global_State* g = G(L);
    luaM_realloc(L, g->strt.hash, static_cast<lu_mem>(g->strt.size) * 8, 0);
}

// luaS_newlstr (lstring.c): returns the interned string for str[0..l).
// The hash is Lua's sampled hash (seed = l, every step-th byte when l is long).
TString* luaS_newlstr(lua_State* L, const char* str, std::size_t l) {
    global_State* g = G(L);
    lu_hash h = static_cast<lu_hash>(l);  // seed
    const std::size_t step = (l >> 5) + 1;
    for (std::size_t l1 = l; l1 >= step; l1 -= step) {
        h = h ^ (static_cast<lu_hash>(static_cast<unsigned char>(str[l1 - 1])) + (h << 5) + (h >> 2));
    }
    const int bucket = static_cast<int>(h & static_cast<lu_hash>(g->strt.size - 1));
    for (TString* ts = reinterpret_cast<TString*>(g->strt.hash[bucket]); ts != nullptr;
         ts = reinterpret_cast<TString*>(ts->next)) {
        if (ts->len == l && std::memcmp(str, getstr(ts), l) == 0) return ts;
    }
    // not interned yet: create it (header, then the characters and a terminating zero)
    TString* ts = reinterpret_cast<TString*>(luaM_realloc(L, nullptr, 0, static_cast<lu_mem>(l) + 0x19));
    ts->len = l;
    ts->hash = h;
    ts->tt = static_cast<lu_byte>(LUA_TSTRING);
    ts->marked = 0;
    ts->reserved = 0;
    std::memcpy(getstr(ts), str, l);
    getstr(ts)[l] = '\0';
    // link it at the head of its bucket, then grow the table when it is over-full
    const int slot = static_cast<int>(h & static_cast<lu_hash>(g->strt.size - 1));
    ts->next = g->strt.hash[slot];
    g->strt.hash[slot] = reinterpret_cast<GCObject*>(ts);
    g->strt.nuse += 1;
    if (g->strt.size < g->strt.nuse && g->strt.size < 0x3fffffff) {
        luaS_resize(L, g->strt.size * 2);
    }
    return ts;
}

// luaS_newudata (lstring.c): allocates a userdata of s bytes with the default
// metatable, links it into G->rootudata and returns it (rax; lua_newuserdata uses it).
Udata* luaS_newudata(lua_State* L, std::size_t s) {
    global_State* g = G(L);
    Udata* u = reinterpret_cast<Udata*>(luaM_realloc(L, nullptr, 0, static_cast<lu_mem>(s) + 0x20));
    u->len = s;
    u->tt = static_cast<lu_byte>(LUA_TUSERDATA);
    u->marked = 2;
    u->metatable = reinterpret_cast<Table*>(defaultmeta(L)->value.gc);
    u->next = g->rootudata;
    g->rootudata = reinterpret_cast<GCObject*>(u);
    return u;
}

// luaS_resize (lstring.c): rehashes every string into a table of newsize buckets.
void luaS_resize(lua_State* L, int newsize) {
    global_State* g = G(L);
    GCObject** newhash = reinterpret_cast<GCObject**>(luaM_realloc(L, nullptr, 0, static_cast<lu_mem>(newsize * 8)));
    if (0 < newsize) std::memset(newhash, 0, static_cast<std::size_t>(newsize) << 3);
    const int oldsize = g->strt.size;
    for (int i = 0; i < oldsize; ++i) {
        GCObject* p = g->strt.hash[i];
        if (p == nullptr) continue;
        do {
            GCObject* next = p->gch.next;
            TString* ts = reinterpret_cast<TString*>(p);
            const int slot = static_cast<int>(ts->hash & static_cast<lu_hash>(newsize - 1));
            p->gch.next = newhash[slot];
            newhash[slot] = p;
            p = next;
        } while (p != nullptr);
    }
    luaM_realloc(L, g->strt.hash, static_cast<lu_mem>(oldsize) * 8, 0);
    g->strt.size = newsize;
    g->strt.hash = newhash;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407bf8b0, leaf::luaS_freeall);
REIMPL_REPLACE(0x1407bf8f0, leaf::luaS_newlstr);
REIMPL_REPLACE(0x1407bfad0, leaf::luaS_newudata);
REIMPL_REPLACE(0x1407bfb30, leaf::luaS_resize);
