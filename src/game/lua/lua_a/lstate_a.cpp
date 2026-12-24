// Lua 5.0.2 lstate.c (with the Petroglyph changes in lua50.hpp): the state and
// thread constructors and destructors, lua_open / lua_close, and the thread
// registry G->threads, plus two small Petroglyph helpers that read it.
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_lua_a.hpp"
#include "game/lua/registry_storage.hpp"
#include "lua_a_common.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"

#include "game/lua/lua_api.hpp"

using namespace lua_a;

namespace { int Default_Panic(lua50::lua_State*) { return 0; } }

namespace leaf {

// lstate.c stack_init (0x1407b8a20): the value stack (45 slots: BASIC_STACK_SIZE
// plus EXTRA_STACK) and the CallInfo array (8 entries), then the base function
// slot and the first CallInfo.
void stack_init(lua_State* L1, lua_State* L) {
    L1->stack = static_cast<TObject*>(luaM_realloc(L, nullptr, 0, 0x2d0));
    L1->top = L1->stack;
    L1->stacksize = BASIC_STACK_SIZE_PLUS_EXTRA;
    L1->stack_last = L1->stack + 39;  // (stacksize - EXTRA_STACK) - 1 slots from the stack
    L1->base_ci = static_cast<CallInfo*>(luaM_realloc(L, nullptr, 0, static_cast<std::uint32_t>(BASIC_CI_SIZE * 0x30)));
    L1->ci = L1->base_ci;
    L1->base_ci->state = lua50::CI_C;
    setnilvalue(L1->top++);  // the function slot of the base CallInfo
    L1->ci->base = L1->top;
    L1->base = L1->ci->base;
    L1->ci->top = L1->top + MINSTACK;
    L1->size_ci = BASIC_CI_SIZE;
    L1->end_ci = L1->base_ci + BASIC_CI_SIZE;
}

// lstate.c lua_newthread-like constructor (0x1407b8730), called luaE_newthread by
// lapi_b.cpp. Allocates the lua_State, links it, zeroes the fields, runs
// stack_init, copies the globals table of L, and records the thread in G->threads.
lua_State* luaE_newthread(lua_State* L) {
    lua_State* L1 = static_cast<lua_State*>(luaM_realloc(L, nullptr, 0, kSizeofLuaState));
    luaC_link(L, reinterpret_cast<GCObject*>(L1), kThreadTag);
    L1->allowhook = 1;
    L1->hookinit = 0;
    L1->stack = nullptr;
    L1->stacksize = 0;
    L1->errorJmp = nullptr;
    L1->hook = nullptr;
    L1->hookmask = 0;
    L1->basehookcount = 0;
    L1->hookcount = 0;
    L1->openupval = nullptr;
    L1->size_ci = 0;
    L1->nCcalls = 0;
    L1->ci = nullptr;
    L1->base_ci = nullptr;
    L1->errfunc = 0;
    L1->save_metatables = {};
    L1->save_tables = {};
    L1->save_userdata = {};
    L1->_gt.tt = 0;
    L1->l_G = L->l_G;
    struct Request { lua_State* Thread; } request{L1};
    const int status = leaf::luaD_rawrunprotected(L, +[](lua_State* state, void* ud) {
        auto* thread = static_cast<Request*>(ud)->Thread;
        stack_init(thread, state);
        thread->_gt = state->_gt;
        auto* global = state->l_G;
        lua50::detail::Reserve_Registry(state, global->threads, global->sizethreads,
                                       global->nthreads + 1, "Thread table size overflow");
    }, &request);
    lua50::global_State* g = L->l_G;
    if (status != 0) {
        auto** link = &g->rootgc;
        while (*link != reinterpret_cast<GCObject*>(L1)) link = &(*link)->gch.next;
        *link = L1->next;
        luaE_freethread(L, L1);
        leaf::luaD_throw(L, status);
    }
    g->nthreads++;
    g->threads[g->nthreads - 1] = L1;
    return L1;
}

// lstate.c luaE_freethread (0x1407b8620): takes L1 out of G->threads (keeping the
// order), closes its upvalues, frees its CallInfo array and stack, then the
// lua_State itself.
void luaE_freethread(lua_State* L, lua_State* L1) {
    lua50::global_State* g = L->l_G;
    const int nthreads = g->nthreads;
    for (int i = 0; i < nthreads; ++i) {
        if (g->threads[i] == L1) {
            foundation::Move_Bytes( &g->threads[i], &g->threads[i + 1],
                                static_cast<std::size_t>(nthreads - i - 1) * 8u);  // memmove
            g->nthreads--;
            g->threads[g->nthreads] = nullptr;
            break;
        }
    }
    luaF_close(L1, L1->stack);
    leaf::free_save_registries(L1);  // original, name not verified
    luaM_realloc(L, L1->base_ci, Block_Bytes_Of_CallInfo(L1), 0);
    luaM_realloc(L, L1->stack, Block_Bytes_Of_Stack(L1), 0);
    luaM_realloc(L, L1, kSizeofLuaState, 0);
}

// lstate.c close_state (0x1407b8350): frees everything a state owns. The global
// state parts run only while L->l_G is set; the state itself is freed last.
void close_state(lua_State* L) {
    luaF_close(L, L->stack);
    if (L->l_G != nullptr) {
        leaf::sweep_root_lists(L, 1);  // lgc.c luaC_separateudata(L, 1)
        leaf::luaS_freeall(L);
        lua50::global_State* g = L->l_G;
        g->buff.buffer = static_cast<char*>(luaM_realloc(L, g->buff.buffer, static_cast<std::uint32_t>(g->buff.size), 0));
        g->buff.size = 0;
        leaf::Lua_Free_Registries(L);
    }
    leaf::free_save_registries(L);         // original, name not verified
    luaM_realloc(L, L->base_ci, Block_Bytes_Of_CallInfo(L), 0);
    luaM_realloc(L, L->stack, Block_Bytes_Of_Stack(L), 0);
    if (L->l_G != nullptr) luaM_realloc(nullptr, L->l_G, kSizeofGlobalState, 0);
    luaM_realloc(nullptr, L, kSizeofLuaState, 0);
}

// lstate.c f_luaopen (0x1407b8430): the protected part of lua_open. Allocates the
// global state, sets the registry, the globals table, the default metatable and the
// fixed "not enough memory" string.
void f_luaopen(lua_State* L, void* ud) {
    (void)ud;
    lua50::global_State* g = static_cast<lua50::global_State*>(luaM_realloc(nullptr, nullptr, 0, kSizeofGlobalState));
    if (g == nullptr) luaD_throw(L, LUA_ERRMEM);
    L->l_G = g;
    g->GCthreshold = 0;
    g->mainthread = L;
    leaf::Lua_Install_File_Hooks(L, nullptr);  // default file hooks

    g->strt.nuse = 0;
    g->strt.size = 0;
    g->strt.hash = nullptr;
    g->buff.size = 0;
    g->buff.buffer = nullptr;
    g->rootgc = nullptr;
    g->rootudata = nullptr;
    g->tmudata = nullptr;
    g->nprotos = 0;
    g->sizeprotos = 0;
    g->protos = nullptr;
    g->ncclosures = 0;
    g->sizecclosures = 0;
    g->cclosures = nullptr;
    g->nthreads = 0;
    g->sizethreads = 0;
    g->threads = nullptr;
    g->petroglyph_68 = 0;
    g->_defaultmeta.tt = 0;
    g->_registry.tt = 0;
    // Recovered default panic returns zero; luaD_throw owns process termination.
    g->panic = Default_Panic;
    g->dummynode[0].i_key.tt = 0;
    g->dummynode[0].i_val.tt = 0;
    g->dummynode[0].next = nullptr;
    g->nblocks = 0x258;
    stack_init(L, L);

    g->_defaultmeta.tt = LUA_TTABLE;
    g->_defaultmeta.value.gc = reinterpret_cast<GCObject*>(luaH_new(L, 0, 0));
    // The default metatable is its own metatable (as the binary stores it).
    Table* dm = reinterpret_cast<Table*>(g->_defaultmeta.value.gc);
    dm->metatable = dm;
    L->_gt.tt = LUA_TTABLE;
    L->_gt.value.gc = reinterpret_cast<GCObject*>(luaH_new(L, 0, 4));
    g->_registry.tt = LUA_TTABLE;
    g->_registry.value.gc = reinterpret_cast<GCObject*>(luaH_new(L, 4, 4));

    leaf::luaS_resize(L, 0x20);  // MINSTRTABSIZE
    leaf::luaT_init(L);        // original, luaT_init
    leaf::luaX_init(L);
    TString* memerr = luaS_newlstr(L, "not enough memory", 17);  // "not enough memory"
    memerr->marked |= 0x10;                    // luaS_fix
    g->GCthreshold = g->nblocks * 4u;
}

// lstate.c lua_open (0x1407b8930): allocates a state, runs f_luaopen under the
// recovery point and closes the state again if that fails.
lua_State* lua_open() {
    lua_State* L = static_cast<lua_State*>(luaM_realloc(nullptr, nullptr, 0, kSizeofLuaState));
    if (L == nullptr) return nullptr;
    L->tt = kThreadTag;
    L->marked = 0;
    L->next = nullptr;
    L->gclist = nullptr;
    L->allowhook = 1;
    L->hookinit = 0;
    L->stack = nullptr;
    L->stacksize = 0;
    L->errorJmp = nullptr;
    L->hook = nullptr;
    L->hookmask = 0;
    L->basehookcount = 0;
    L->hookcount = 0;
    L->openupval = nullptr;
    L->size_ci = 0;
    L->nCcalls = 0;
    L->ci = nullptr;
    L->base_ci = nullptr;
    L->errfunc = 0;
    L->save_metatables = {};
    L->save_tables = {};
    L->save_userdata = {};
    L->_gt.tt = 0;
    L->l_G = nullptr;
    if (luaD_rawrunprotected(L, &f_luaopen, nullptr) == 0) return L;
    close_state(L);
    return nullptr;
}

// lstate.c lua_close (0x1407b8890): closes the main thread: upvalues, pending
// finalizers, then close_state.
void lua_close(lua_State* L) {
    L = L->l_G->mainthread;
    luaF_close(L, L->stack);
    static_cast<std::int64_t>(leaf::separate_gc_udata(L));  // original, name not verified
    L->errfunc = 0;
    do {
        L->ci = L->base_ci;
        L->base = L->top = L->ci->base;
        L->nCcalls = 0;
    } while (luaD_rawrunprotected(L, +[](lua_State* state, void*) { leaf::callallgcTM(state); },
                                  nullptr) != 0);
    close_state(L);
}

// Petroglyph helper, original name unknown: 1-based index of L1 in G->threads
// (0 when it is not registered).
int find_thread_index(lua_State* L, lua_State* L1) {
    lua50::global_State* g = L->l_G;
    for (int i = 0; i < g->nthreads; ++i) {
        if (g->threads[i] == L1) return i + 1;
    }
    return 0;
}

// Petroglyph helper, original name unknown: G->threads[idx - 1].
lua_State* thread_at_index(lua_State* L, int idx) { return L->l_G->threads[idx - 1]; }

// Petroglyph helper, original name unknown: the main thread of L's global state.
lua_State* get_main_thread(lua_State* L) { return L->l_G->mainthread; }

// Petroglyph helper, original name unknown: 1 when both states share a global state.
int same_global_state(lua_State* L, lua_State* L1) { return L->l_G == L1->l_G ? 1 : 0; }

// lapi.c f_call (0x1407b8ae0): the body that lua_pcall runs under the recovery point.
void f_call(lua_State* L, void* ud) {
    CallS* c = static_cast<CallS*>(ud);
    luaD_call(L, c->func, c->nresults);
}

REIMPL_REPLACE(0x1407b8350, close_state);
REIMPL_REPLACE(0x1407b8430, f_luaopen);
REIMPL_REPLACE(0x1407b8930, lua_open);
REIMPL_REPLACE(0x1407b8890, lua_close);
REIMPL_REPLACE(0x1407b8620, luaE_freethread);
REIMPL_REPLACE(0x1407b8730, luaE_newthread);
REIMPL_REPLACE(0x1407b8a20, stack_init);
REIMPL_REPLACE(0x1407b85e0, find_thread_index);
REIMPL_REPLACE(0x1407b8710, thread_at_index);
REIMPL_REPLACE(0x1407b8910, get_main_thread);
REIMPL_REPLACE(0x1407b8920, same_global_state);
REIMPL_REPLACE(0x1407b8ae0, f_call);

}  // namespace leaf
