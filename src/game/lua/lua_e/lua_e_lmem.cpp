#include "leaf_api_lua_e.hpp"
#include "lua_e_common.hpp"
#include "game/lua/lua_api.hpp"

using namespace lua50;

namespace leaf {

// luaM_realloc (lmem.c): frees (nsize == 0) or reallocates through the game's CRT and
// keeps G->nblocks in step. A failed allocation with a state throws LUA_ERRMEM.
// Petroglyph: the nblocks update is the original's own; with L == NULL nothing is counted.
void* luaM_realloc(lua_State* L, void* block, lu_mem osize, lu_mem nsize) {
    void* newblock = nullptr;
    if (nsize == 0) {
        if (block == nullptr) return nullptr;
        lua_e_detail::crt_free(block);
    } else {
        newblock = lua_e_detail::crt_realloc(block, nsize);
        if (newblock == nullptr) {
            if (L == nullptr) return nullptr;
            lua_e_detail::luaD_throw(L, LUA_ERRMEM);
        }
    }
    if (L == nullptr) return newblock;
    global_State* g = G(L);
    g->nblocks = (g->nblocks - osize) + nsize;
    return newblock;
}

// luaM_growaux_ (lmem.c): doubles a vector of *size elements (minimum 4). Petroglyph
// limit: once the size reaches limit/2 it grows straight to limit, and it is an error
// ("errormsg") when the size is within 4 of limit.
void* luaM_growaux_(lua_State* L, void* block, int* size, int size_elem, int limit, const char* errormsg) {
    const int oldsize = *size;
    int newsize = oldsize * 2;
    if (newsize < 4) {
        newsize = 4;
    } else if (limit / 2 <= oldsize) {
        newsize = limit;
        if (limit - 4 <= oldsize) {
            lua_e_detail::luaG_runerror(L, errormsg);
            newsize = oldsize * 2;  // not reached: luaG_runerror longjmps
        }
    }
    const int bytes = newsize * size_elem;
    void* result = nullptr;
    bool update = false;
    if (bytes == 0) {
        if (block != nullptr) {
            lua_e_detail::crt_free(block);
            update = (L != nullptr);
        }
    } else {
        result = lua_e_detail::crt_realloc(block, static_cast<std::size_t>(bytes));
        if (result == nullptr) {
            if (L != nullptr) {
                lua_e_detail::luaD_throw(L, LUA_ERRMEM);
                update = true;  // not reached
            }
        } else {
            update = (L != nullptr);
        }
    }
    if (update) {
        global_State* g = G(L);
        g->nblocks = (g->nblocks - static_cast<lu_mem>(oldsize * size_elem)) + static_cast<lu_mem>(bytes);
    }
    *size = newsize;
    return result;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407bf6f0, leaf::luaM_growaux_);
REIMPL_REPLACE(0x1407bf7e0, leaf::luaM_realloc);
