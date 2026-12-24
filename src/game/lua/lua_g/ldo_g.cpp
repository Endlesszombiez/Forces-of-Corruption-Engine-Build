// ldo.c of Lua 5.0.2 (with the Petroglyph changes in lua50.hpp): the stack and
// CallInfo growth, the call protocol (precall, poscall, call), hooks, the
// protected parser and the error object.

#include "leaf_api_lua_g.hpp"
#include "lua_g_common.hpp"

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

using namespace lua_g;

namespace {

// lparser.h / lundump: the state passed to f_parser. `bin` selects the binary
// chunk reader (luaU_undump) over the source parser (luaY_parser).
struct SParser {
    lua50::ZIO* z;
    lua50::Mbuffer buff;
    int bin;
};
static_assert(offsetof(SParser, buff) == 8 && offsetof(SParser, bin) == 0x18 && sizeof(SParser) == 0x20);

// lua.h lua_Debug as the hook receives it (5.0.2 layout, LUA_IDSIZE 60).
struct LuaDebug {
    std::int32_t event;        // 0
    std::uint32_t reserved;    // 4
    const char* name;          // 8
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    std::int32_t currentline;  // 0x28
    std::int32_t nups;         // 0x2c
    std::int32_t linedefined;  // 0x30
    char short_src[60];        // 0x34
    std::int32_t i_ci;         // 0x70
};
static_assert(offsetof(LuaDebug, currentline) == 0x28 && offsetof(LuaDebug, i_ci) == 0x70 && sizeof(LuaDebug) == 0x78);

using HookFn = void (*)(lua_State*, LuaDebug*);

// Stack growth used by the "one slot left" checks of ldo.c: doubles a stack
// that has at least one slot, otherwise adds 6 (the binary's values).
int next_stack_size_for_one_slot(const lua_State* L) { return L->stacksize >= 1 ? 2 * L->stacksize : L->stacksize + 6; }

}  // namespace

namespace leaf {

// ldo.c adjust_varargs (static in the original; no name in the binary). Used
// for a vararg function called with `actual` arguments at `base`. Missing
// fixed parameters are filled with nil. The extra arguments are moved into a
// new table (array part 1..n and field "n") that replaces them on the stack
// top: the compatibility `arg` table. The fixed parameters stay where they are.
void adjust_varargs(lua_State* L, int nfixargs, StkId base) {
    int actual = static_cast<int>(L->top - base);
    if (actual < nfixargs) {
        const int nmissing = nfixargs - actual;
        if (L->stack_last - L->top <= nmissing) {
            const int newsize = (nmissing > L->stacksize) ? L->stacksize + 5 + nmissing : 2 * L->stacksize;
            luaD_reallocstack(L, newsize);
        }
        for (int i = 0; i < nmissing; ++i) {
            setnilvalue(L->top);
            ++L->top;
        }
        actual = nfixargs;
    }
    const int nextra = actual - nfixargs;
    Table* htab = luaH_new(L, nextra, 1);
    for (int i = 1; i <= nextra; ++i) {
        TObject* slot = luaH_setnum(L, htab, i);
        setobj(slot, L->top - nextra + (i - 1));
    }
    TObject key;
    key.tt = LUA_TSTRING;
    key.value.gc = obj2gco(luaS_newlstr(L, "n", std::size_t{1}));  // "n"
    TObject* nslot = luaH_set(L, htab, &key);
    setnvalue(nslot, static_cast<lua_Number>(nextra));
    L->top -= nextra;
    sethvalue(L->top, htab);
    if (L->stack_last - L->top <= 1) luaD_reallocstack(L, next_stack_size_for_one_slot(L));
    ++L->top;
}
REIMPL_REPLACE(0x1407bb790, adjust_varargs);

// ldo.c f_parser: the protected body of luaD_protectedparser. Runs a collector
// step if due, parses (or undumps) the chunk and pushes a new Lua closure for
// it on the stack top.
void f_parser(lua_State* L, void* ud) {
    auto* p = static_cast<SParser*>(ud);
    luaC_checkGC(L);
    Proto* tf = (p->bin == 0) ? luaY_parser(L, p->z, &p->buff)
                              : luaU_undump(L, p->z, &p->buff);
    auto* cl = luaF_newLclosure(L, 0, lua50::gt(L));
    cl->p = tf;
    setclvalue(L->top, reinterpret_cast<Closure*>(cl));
    if (L->stack_last - L->top <= 1) luaD_reallocstack(L, next_stack_size_for_one_slot(L));
    ++L->top;
}
REIMPL_REPLACE(0x1407bb940, f_parser);

// ldo.c luaD_call: calls the function at `func` with `nResults` results (-1
// for all). The C call depth is counted (200 is the limit, 224 aborts with
// LUA_ERRERR). A Lua function is run by luaV_execute when precall did not run
// a C function. Then the results are moved and the collector may step.
void luaD_call(lua_State* L, StkId func, int nResults) {
    const unsigned short depth = static_cast<unsigned short>(L->nCcalls + 1);
    L->nCcalls = depth;
    if (depth > LUAI_MAXCCALLS - 1) {
        if (depth == LUAI_MAXCCALLS) {
            luaG_runerror(L, "C stack overflow");  // "C stack overflow"
        } else if (depth > 0xe0) {
            leaf::luaD_throw(L, LUA_ERRERR);
            return;
        }
    }
    StkId firstResult = luaD_precall(L, func);
    if (firstResult == nullptr) firstResult = luaV_execute(L);
    luaD_poscall(L, nResults, firstResult);
    L->nCcalls = static_cast<unsigned short>(L->nCcalls - 1);
    luaC_checkGC(L);
}
REIMPL_REPLACE(0x1407bb9e0, luaD_call);

// ldo.c luaD_callhook: runs the hook for `event` with a lua_Debug record that
// holds the event, the current line and the CallInfo index (0 for a tail
// return). The hook runs with hooks disabled and with LUA_MINSTACK free slots
// above the top. The CallInfo top and the stack top are restored afterwards.
void luaD_callhook(lua_State* L, int event, int line) {
    HookFn hook = reinterpret_cast<HookFn>(L->hook);
    if (hook == nullptr || L->allowhook == 0) return;
    const std::ptrdiff_t top = savestack(L, L->top);
    const std::ptrdiff_t ci_top = savestack(L, L->ci->top);
    LuaDebug ar;
    ar.event = event;
    ar.currentline = line;
    ar.i_ci = (event == LUA_HOOKTAILRET) ? 0 : static_cast<std::int32_t>(L->ci - L->base_ci);
    if (L->stack_last - L->top <= LUA_MINSTACK) {
        luaD_reallocstack(L, L->stacksize < LUA_MINSTACK ? L->stacksize + 25 : 2 * L->stacksize);
    }
    L->ci->top = L->top + LUA_MINSTACK;
    L->allowhook = 0;  // cannot call hooks inside a hook
    hook(L, &ar);
    L->allowhook = 1;
    L->ci->top = restorestack(L, ci_top);
    L->top = restorestack(L, top);
}
REIMPL_REPLACE(0x1407bbaa0, luaD_callhook);

// ldo.c luaD_growstack: makes room for `n` more slots. A request that fits in
// the current size doubles the stack. Otherwise the stack grows to the request
// plus the current size plus 5 slots of slack.
void luaD_growstack(lua_State* L, int n) {
    if (n <= L->stacksize) {
        luaD_reallocstack(L, 2 * L->stacksize);
    } else {
        luaD_reallocstack(L, n + 5 + L->stacksize);
    }
}
REIMPL_REPLACE(0x1407bbbc0, luaD_growstack);

// ldo.c luaD_pcall: runs f(L, u) under an error recovery point (the nested
// luaD_rawrunprotected). `ef` is the error function for the call. On error the
// upvalues are closed, the error object is left at old_top, and the CallInfo,
// the C nesting count, the hook permission and the stack limit are restored.
int luaD_pcall(lua_State* L, void (*f)(lua_State*, void*), void* u, std::ptrdiff_t old_top, std::ptrdiff_t ef) {
    const std::ptrdiff_t old_ci = reinterpret_cast<char*>(L->ci) - reinterpret_cast<char*>(L->base_ci);
    const unsigned short old_nCcalls = L->nCcalls;
    const lu_byte old_allowhook = L->allowhook;
    const std::ptrdiff_t old_errfunc = L->errfunc;
    L->errfunc = ef;
    int status;
    try {status=leaf::luaD_rawrunprotected(L,f,u);}
    catch(...){
        StkId oldtop=restorestack(L,old_top);leaf::luaF_close(L,oldtop);
        L->top=oldtop;L->nCcalls=old_nCcalls;
        L->ci=reinterpret_cast<CallInfo*>(reinterpret_cast<char*>(L->base_ci)+old_ci);
        L->base=L->ci->base;L->allowhook=old_allowhook;L->errfunc=old_errfunc;
        // Restoring a C++ failure must not allocate while another exception is active.
        L->stack_last=L->stack+(L->stacksize-1);
        throw;
    }
    if (status != 0) {  // an error occurred
        StkId oldtop = restorestack(L, old_top);
        leaf::luaF_close(L, oldtop);  // close eventual pending closures
        seterrorobj(L, status, oldtop);
        L->nCcalls = old_nCcalls;
        L->ci = reinterpret_cast<CallInfo*>(reinterpret_cast<char*>(L->base_ci) + old_ci);
        L->base = L->ci->base;
        L->allowhook = old_allowhook;
        restore_stack_limit(L);
    }
    L->errfunc = old_errfunc;
    return status;
}
REIMPL_REPLACE(0x1407bbbe0, luaD_pcall);

// ldo.c luaD_poscall: finishes a call. Runs the return hook (and the tail
// return hooks of a Lua function), pops the CallInfo and moves `wanted`
// results (all of them for -1) from firstResult to the function's slot, filling
// with nil when there are too few. Sets the top after the results.
void luaD_poscall(lua_State* L, int wanted, StkId firstResult) {
    if ((L->hookmask & LUA_MASKRET) != 0) {
        const std::ptrdiff_t savedRes = savestack(L, firstResult);
        luaD_callhook(L, LUA_HOOKRET, -1);
        if ((L->ci->state & CI_C) == 0) {  // Lua function?
            while (L->ci->tailcalls != 0) {  // if tail call, call its hook
                --L->ci->tailcalls;
                luaD_callhook(L, LUA_HOOKTAILRET, -1);
            }
            --L->ci->tailcalls;  // the binary decrements once more after the loop
        }
        firstResult = restorestack(L, savedRes);
    }
    --L->ci;
    StkId resBase = L->base - 1;  // the function slot of the finished call
    L->base = L->ci->base;
    StkId dst = resBase;
    StkId d = resBase;
    if (wanted != 0) {
        do {
            dst = d;
            if (L->top <= firstResult) break;
            dst = d + 1;
            setobj(d, firstResult);
            --wanted;
            d = dst;
            ++firstResult;
        } while (wanted != 0);
        for (; wanted > 0; --wanted) {
            setnilvalue(dst);
            ++dst;
        }
    }
    L->top = dst;
}
REIMPL_REPLACE(0x1407bbcb0, luaD_poscall);

// ldo.c luaD_precall: prepares a call of the value at `func`. A value that is
// not a function is replaced by its __call metamethod (inserted below the
// arguments). A Lua function gets a new CallInfo, its frame is padded with nil
// and NULL is returned so the caller runs it. A C function runs at once and
// returns the first of its results.
StkId luaD_precall(lua_State* L, StkId func) {
    const std::ptrdiff_t funcr = savestack(L, func);
    if (func->tt != LUA_TFUNCTION) {  // tryfuncTM
        const TObject* tm = luaT_gettmbyobj(L, func, TM_CALL);
        if (tm->tt != LUA_TFUNCTION) luaG_typeerror(L, func, "call");  // "call"
        for (StkId p = L->top; p > func; --p) setobj(p, p - 1);
        if (L->stack_last - L->top <= 1) luaD_reallocstack(L, next_stack_size_for_one_slot(L));
        ++L->top;
        func = restorestack(L, funcr);
        setobj(func, tm);
    }
    if (L->ci + 1 == L->end_ci) {  // growCI
        if (L->size_ci > LUAI_MAXCALLS) {
            leaf::luaD_throw(L, LUA_ERRERR);
            return nullptr;
        }
        luaD_reallocCI(L, 2 * L->size_ci);
        if (L->size_ci > LUAI_MAXCALLS) luaG_runerror(L, "stack overflow");  // "stack overflow"
    }
    Closure* cl = reinterpret_cast<Closure*>(func->value.gc);
    if (cl->c.isC == 0) {  // Lua function
        Proto* p = cl->l.p;
        if (p->is_vararg != 0) adjust_varargs(L, p->numparams, restorestack(L, funcr) + 1);
        const int maxstack = p->maxstacksize;
        if (L->stack_last - L->top <= maxstack) {
            luaD_reallocstack(L, (maxstack > L->stacksize) ? maxstack + L->stacksize + 5 : 2 * L->stacksize);
        }
        CallInfo* ci = L->ci + 1;
        L->ci = ci;
        ci->base = restorestack(L, funcr) + 1;
        L->base = ci->base;
        ci->top = ci->base + maxstack;
        ci->savedpc = p->code;
        ci->tailcalls = 0;
        ci->state = CI_SAVEDPC;
        while (L->top < ci->top) {  // nil-fill the frame
            setnilvalue(L->top);
            ++L->top;
        }
        L->top = ci->top;
        return nullptr;
    }
    // C function: a CallInfo with LUA_MINSTACK free slots above the top.
    if (L->stack_last - L->top <= LUA_MINSTACK) {
        luaD_reallocstack(L, L->stacksize < LUA_MINSTACK ? L->stacksize + 25 : 2 * L->stacksize);
    }
    CallInfo* ci = L->ci + 1;
    L->ci = ci;
    ci->base = restorestack(L, funcr) + 1;
    ci->top = L->top + LUA_MINSTACK;
    L->base = ci->base;
    ci->state = CI_C;
    if ((L->hookmask & LUA_MASKCALL) != 0) luaD_callhook(L, 0, -1);
    Closure* cfn = reinterpret_cast<Closure*>(L->base[-1].value.gc);
    const int n = cfn->c.f(L);
    return L->top - n;
}
REIMPL_REPLACE(0x1407bbda0, luaD_precall);

// ldo.c luaD_protectedparser: parses a chunk (binary when `bin` is non-zero)
// under the error recovery point. The parser buffer is freed afterwards. On
// error the error object is placed at the old stack top.
int luaD_protectedparser(lua_State* L, lua50::ZIO* z, int bin) {
    SParser p;
    p.z = z;
    p.buff.buffer = nullptr;
    p.buff.size = 0;
    p.bin = bin;
    const std::ptrdiff_t old_top = savestack(L, L->top);
    int status;
    try {status=leaf::luaD_rawrunprotected(L,&f_parser,&p);}
    catch(...){
        leaf::luaM_realloc(L,p.buff.buffer,static_cast<lu_mem>(p.buff.size),lu_mem{0});
        L->top=restorestack(L,old_top);throw;
    }
    p.buff.buffer = static_cast<char*>(leaf::luaM_realloc(L, p.buff.buffer, static_cast<lu_mem>(p.buff.size), lu_mem{0}));
    p.buff.size = 0;
    if (status != 0) seterrorobj(L, status, restorestack(L, old_top));
    return status;
}
REIMPL_REPLACE(0x1407bc040, luaD_protectedparser);

// ldo.c luaD_reallocCI: resizes the CallInfo array to `newsize` entries and
// rebases the current CallInfo and the end pointer.
void luaD_reallocCI(lua_State* L, int newsize) {
    CallInfo* oldbase = L->base_ci;
    CallInfo* nb = static_cast<CallInfo*>(leaf::luaM_realloc(L, oldbase, static_cast<lu_mem>(L->size_ci * 48), static_cast<lu_mem>(newsize * 48)));
    L->base_ci = nb;
    L->size_ci = static_cast<unsigned short>(newsize);
    L->ci = nb + (L->ci - oldbase);
    L->end_ci = nb + static_cast<unsigned short>(newsize);
}
REIMPL_REPLACE(0x1407bc180, luaD_reallocCI);

// ldo.c luaD_reallocstack: resizes the value stack to `newsize` slots and
// rebases the top, the open upvalues, the base and top of every CallInfo to the
// new block (offsets rounded down to a slot, as the binary does). The stack
// limit is newsize - EXTRA_STACK slots.
void luaD_reallocstack(lua_State* L, int newsize) {
    StkId oldstack = L->stack;
    StkId news = static_cast<StkId>(leaf::luaM_realloc(L, oldstack, static_cast<lu_mem>(L->stacksize * 16), static_cast<lu_mem>(newsize * 16)));
    L->stack = news;
    L->stacksize = newsize;
    L->stack_last = news + (newsize - EXTRA_STACK);
    auto rebase = [&](const TObject* p) -> TObject* {
        const std::ptrdiff_t off = reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(oldstack);
        return reinterpret_cast<TObject*>(reinterpret_cast<char*>(news) + (off & ~static_cast<std::ptrdiff_t>(15)));
    };
    L->top = rebase(L->top);
    for (UpVal* up = reinterpret_cast<UpVal*>(L->openupval); up != nullptr; up = reinterpret_cast<UpVal*>(up->next)) {
        up->v = rebase(up->v);
    }
    for (CallInfo* ci = L->base_ci; ci <= L->ci; ++ci) {
        ci->top = rebase(ci->top);
        ci->base = rebase(ci->base);
    }
    L->base = L->ci->base;
}
REIMPL_REPLACE(0x1407bc220, luaD_reallocstack);

// ldo.c restore_stack_limit: after an overflow the stack_last pointer is set
// to the last slot of the stack again, and the CallInfo array is shrunk back
// to LUAI_MAXCALLS when the call depth allows.
void restore_stack_limit(lua_State* L) {
    L->stack_last = L->stack + (L->stacksize - 1);
    if (L->size_ci > LUAI_MAXCALLS) {
        const int inuse = static_cast<int>(L->ci - L->base_ci);
        if (inuse + 1 < LUAI_MAXCALLS) luaD_reallocCI(L, LUAI_MAXCALLS);
    }
}
REIMPL_REPLACE(0x1407bc580, restore_stack_limit);

// ldo.c seterrorobj: leaves the error object at `oldtop` and the top right
// above it. Run and syntax errors keep the message on the stack top; memory
// and error-in-error-handling errors use fixed strings; other codes just move
// the top.
void seterrorobj(lua_State* L, int errorcode, StkId oldtop) {
    switch (errorcode) {
        case LUA_ERRRUN:
        case LUA_ERRSYNTAX:
            setobj(oldtop, L->top - 1);
            break;
        case LUA_ERRMEM:
            setsvalue(oldtop, luaS_newlstr(L, "not enough memory", std::size_t{17}));  // "not enough memory"
            break;
        case LUA_ERRERR:
            setsvalue(oldtop, luaS_newlstr(L, "error in error handling", std::size_t{23}));  // "error in error handling"
            break;
        default:
            break;
    }
    L->top = oldtop + 1;
}
REIMPL_REPLACE(0x1407bc690, seterrorobj);

}  // namespace leaf
