// Lua 5.0.2 lfunc.c (closures, upvalues, prototypes) as linked into
// StarWarsG.exe, with the Petroglyph registries (protos / cclosures arrays in
// global_State, the closure key helpers) that the save-game code uses.

#include "leaf_api_lua_d.hpp"
#include "lua_d_internal.hpp"

#include "game/lua/registry_storage.hpp"
#include <bit>
#include <cstdint>
#include "game/lua/lua_api.hpp"

namespace leaf {
using namespace lua_d;

// Petroglyph addition, original name unknown: the Proto whose code array
// contains pc, found by a linear scan of global_State::protos.
lua50::Proto* Petroglyph_Find_Proto_By_Pc(lua50::lua_State* L, std::uintptr_t pc) {
    lua50::global_State* g = G(L);
    for (std::int32_t i = 0; i < g->nprotos; ++i) {
        lua50::Proto* p = g->protos[i];
        if (p == nullptr) continue;
        const auto base = reinterpret_cast<std::uintptr_t>(p->code);
        const auto end = base + static_cast<std::uintptr_t>(static_cast<std::int64_t>(p->sizecode) * 4);
        if (base <= pc && pc < end) return g->protos[i];
    }
    return nullptr;
}

// luaF_findupval: finds the open upvalue for stack slot `level`, or creates it
// and links it into L->openupval (kept sorted by level, highest first). Returns
// the upvalue (rax holds the found or the new one on both exits).
lua50::UpVal* luaF_findupval(lua50::lua_State* L, lua50::TObject* level) {
    lua50::GCObject** prev = &L->openupval;
    lua50::UpVal* uv = reinterpret_cast<lua50::UpVal*>(*prev);
    while (uv != nullptr && reinterpret_cast<std::uintptr_t>(level) <= reinterpret_cast<std::uintptr_t>(uv->v)) {
        if (uv->v == level) return uv;
        prev = &uv->next;
        uv = reinterpret_cast<lua50::UpVal*>(uv->next);
    }
    auto* p = static_cast<lua50::UpVal*>(luaM_realloc(L, nullptr, 0, 0x28));
    p->tt = static_cast<std::uint8_t>(lua50::LUA_TUPVAL);  // the binary writes tt and marked (0x0a, 0x01) as one halfword
    p->marked = 1;
    p->v = level;
    p->next = *prev;
    *prev = reinterpret_cast<lua50::GCObject*>(p);
    return p;
}

// luaF_freeclosure. A C closure also clears its slot in the cclosures registry.
void luaF_freeclosure(lua50::lua_State* L, lua50::Closure* c) {
    const std::uint32_t nupvalues = c->c.nupvalues;
    if (c->c.isC != 0) {
        lua50::global_State* g = G(L);
        g->cclosures[c->c.index - 1] = nullptr;
        luaM_realloc(L, c, nupvalues * 0x10 + 0x28, 0);
        return;
    }
    luaM_realloc(L, c, nupvalues * 8 + 0x30, 0);
}

// luaF_freeproto: clears the protos registry slot, then frees every array.
void luaF_freeproto(lua50::lua_State* L, lua50::Proto* f) {
    lua50::global_State* g = G(L);
    g->protos[f->index - 1] = nullptr;
    luaM_realloc(L, f->code, static_cast<std::uint32_t>(f->sizecode) << 2, 0);
    luaM_realloc(L, f->p, static_cast<std::uint32_t>(f->sizep) << 3, 0);
    luaM_realloc(L, f->k, static_cast<std::uint32_t>(f->sizek) << 4, 0);
    luaM_realloc(L, f->lineinfo, static_cast<std::uint32_t>(f->sizelineinfo) << 2, 0);
    luaM_realloc(L, f->locvars, static_cast<std::uint32_t>(f->sizelocvars) << 4, 0);
    luaM_realloc(L, f->upvalues, static_cast<std::uint32_t>(f->sizeupvalues) << 3, 0);
    luaM_realloc(L, f, 0x78, 0);
}

// Petroglyph addition, original name unknown: cclosures[index - 1].
lua50::CClosure* Petroglyph_CClosure_By_Index(lua50::lua_State* L, std::int32_t index) {
    return G(L)->cclosures[index - 1];
}

// Petroglyph addition, original name unknown: protos[index - 1] when index is
// a registered 1-based slot, else null.
lua50::Proto* Petroglyph_Proto_By_Index(lua50::lua_State* L, std::int32_t index) {
    lua50::global_State* g = G(L);
    if (index != 0 && index <= g->nprotos) return g->protos[index - 1];
    return nullptr;
}

// luaF_getlocalname: the name of local number local_number active at pc.
const char* luaF_getlocalname(const lua50::Proto* f, std::int32_t local_number, std::int32_t pc) {
    for (std::int32_t i = 0; i < f->sizelocvars; ++i) {
        const lua50::LocVar& var = f->locvars[i];
        if (pc < var.startpc) return nullptr;
        if (pc < var.endpc) {
            if (--local_number == 0) return getstr(var.varname);
        }
    }
    return nullptr;
}

// luaF_newCclosure. Closures are shared: an existing C closure with the same
// f and nupvalues is returned first (Petroglyph change, see lua50.hpp).
lua50::CClosure* luaF_newCclosure(lua50::lua_State* L, std::uint32_t nelems, lua50::lua_CFunction f) {
    lua50::global_State* g = G(L);
    for (std::int32_t i = 0; i < g->ncclosures; ++i) {
        lua50::CClosure* c = g->cclosures[i];
        if (c != nullptr && c->f == f && static_cast<std::uint32_t>(c->nupvalues) == nelems) return c;
    }
    auto* cl = static_cast<lua50::CClosure*>(luaM_realloc(L, nullptr, 0, nelems * 0x10 + 0x28));
    // Keep the unfinished object outside the GC lists until registry storage
    // exists. The nested frame reclaims it if Lua allocation longjmps.
    struct Request { lua50::global_State* G; } request{g};
    const int status = leaf::luaD_rawrunprotected(L, +[](lua50::lua_State* state, void* ud) {
        auto* global = static_cast<Request*>(ud)->G;
        lua50::detail::Reserve_Registry(state, global->cclosures, global->sizecclosures,
                                       global->ncclosures + 1, "Closure size overflow");
    }, &request);
    if (status != 0) {
        luaM_realloc(L, cl, nelems * 0x10 + 0x28, 0);
        leaf::luaD_throw(L, status);
    }
    lua_d::luaC_link(L, cl, lua50::LUA_TFUNCTION);
    cl->isC = 1;
    cl->f = f;
    g->ncclosures += 1;
    g->cclosures[g->ncclosures - 1] = cl;
    cl->index = g->ncclosures;
    cl->nupvalues = static_cast<std::uint8_t>(nelems);
    return cl;
}

// luaF_newLclosure: a Lua closure whose global table is a copy of *e.
lua50::LClosure* luaF_newLclosure(lua50::lua_State* L, std::int32_t nelems, const lua50::TObject* e) {
    auto* cl = static_cast<lua50::Closure*>(
        luaM_realloc(L, nullptr, 0, static_cast<std::uint32_t>(nelems) * 8 + 0x30));
    lua_d::luaC_link(L, cl, lua50::LUA_TFUNCTION);
    cl->l.isC = 0;
    cl->l.nupvalues = static_cast<std::uint8_t>(nelems);
    cl->l.g = *e;
    return &cl->l;
}

// luaF_newproto. index <= 0 (the -1 / 0 cases) selects the first free protos
// slot; the proto is then registered at that 1-based slot.
lua50::Proto* luaF_newproto(lua50::lua_State* L, std::int32_t index) {
    auto* f = static_cast<lua50::Proto*>(luaM_realloc(L, nullptr, 0, 0x78));
    lua50::global_State* g = G(L);
    if (static_cast<std::uint32_t>(index) + 1U < 2U) {
        std::int32_t i = 0;
        while (i < g->nprotos && g->protos[i] != nullptr) ++i;
        index = i + 1;
    }
    struct Request { lua50::global_State* G; int Index; } request{g, index};
    const int status = leaf::luaD_rawrunprotected(L, +[](lua50::lua_State* state, void* ud) {
        auto* r = static_cast<Request*>(ud);
        lua50::detail::Reserve_Registry(state, r->G->protos, r->G->sizeprotos,
                                       r->Index, "Proto size overflow", true);
    }, &request);
    if (status != 0) {
        luaM_realloc(L, f, 0x78, 0);
        leaf::luaD_throw(L, status);
    }
    if (g->nprotos < index) {
        memset_game(g->protos + g->nprotos, 0, static_cast<std::size_t>(index - g->nprotos) << 3);
        g->nprotos = index;
    }
    g->protos[index - 1] = f;
    f->index = index;
    lua_d::luaC_link(L, f, lua50::LUA_TPROTO);
    f->k = nullptr;
    f->code = nullptr;
    f->p = nullptr;
    f->lineinfo = nullptr;
    f->locvars = nullptr;
    f->upvalues = nullptr;
    f->source = nullptr;
    f->sizeupvalues = 0;
    f->sizek = 0;
    f->sizecode = 0;
    f->sizelineinfo = 0;
    f->sizep = 0;
    f->sizelocvars = 0;
    f->lineDefined = 0;
    f->nups = 0;
    f->numparams = 0;
    f->is_vararg = 0;
    f->maxstacksize = 0;
    return f;
}

// Petroglyph addition, original name unknown: whether two closures have the
// same registry key (same C/Lua kind and the same f or Proto, the word at +0x18).
int Petroglyph_Same_Closure_Key(lua50::lua_State* /*L*/, const lua50::Closure* a, const lua50::Closure* b) {
    if (a->c.isC != b->c.isC) return 0;  // full eax 0/1 (xor eax; sete al)
    return reinterpret_cast<std::uintptr_t>(a->c.f) == reinterpret_cast<std::uintptr_t>(b->c.f) ? 1 : 0;
}

// Petroglyph addition, original name unknown: a Lua closure for the proto at
// protos[key - 1] (the closure is created with an empty upvalue list and the
// current globals); a negative key selects cclosures[(key & 0x7fffffff) - 1].
lua50::Closure* Petroglyph_Closure_From_Proto_Index(lua50::lua_State* L, std::uint32_t key) {
    lua50::global_State* g = G(L);
    const std::uint32_t index = key & 0x7fffffffU;
    if (static_cast<std::int32_t>(key) < 0) return reinterpret_cast<lua50::Closure*>(g->cclosures[index - 1]);
    if (index != 0 && static_cast<std::int32_t>(index) <= g->nprotos) {
        lua50::Proto* proto = g->protos[index - 1];
        if (proto == nullptr) return nullptr;
        auto* cl = static_cast<lua50::Closure*>(luaM_realloc(L, nullptr, 0, 0x30));
        lua_d::luaC_link(L, cl, lua50::LUA_TFUNCTION);
        cl->l.isC = 0;
        cl->l.p = proto;
        cl->l.g = L->_gt;
        cl->l.nupvalues = 0;
        cl->l.marked = 0x10;
        return cl;
    }
    return nullptr;
}

// Petroglyph addition, original name unknown: the registry key of a closure.
// A C closure gives its cclosures index with the sign bit set; a Lua closure
// gives the index of its Proto.
std::int32_t Petroglyph_Closure_Registry_Key(lua50::lua_State* /*L*/, const lua50::Closure* cl) {
    if (cl->c.isC != 0) {
        return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(cl->c.index) + 0x80000000U);
    }
    return cl->l.p->index;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407ba000, leaf::Petroglyph_Find_Proto_By_Pc);
REIMPL_REPLACE(0x1407ba050, leaf::luaF_findupval);
REIMPL_REPLACE(0x1407ba0c0, leaf::luaF_freeclosure);
REIMPL_REPLACE(0x1407ba110, leaf::luaF_freeproto);
REIMPL_REPLACE(0x1407ba1e0, leaf::Petroglyph_CClosure_By_Index);
REIMPL_REPLACE(0x1407ba200, leaf::Petroglyph_Proto_By_Index);
REIMPL_REPLACE(0x1407ba220, leaf::luaF_getlocalname);
REIMPL_REPLACE(0x1407ba280, leaf::luaF_newCclosure);
REIMPL_REPLACE(0x1407ba3c0, leaf::luaF_newLclosure);
REIMPL_REPLACE(0x1407ba430, leaf::luaF_newproto);
REIMPL_REPLACE(0x1407ba5b0, leaf::Petroglyph_Same_Closure_Key);
REIMPL_REPLACE(0x1407ba5d0, leaf::Petroglyph_Closure_From_Proto_Index);
REIMPL_REPLACE(0x1407ba690, leaf::Petroglyph_Closure_Registry_Key);
