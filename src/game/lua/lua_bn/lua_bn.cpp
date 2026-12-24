#include "leaf_api_lua_bn.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

using namespace lua50;

// Six-bit opcode extraction can index every byte, including opcodes 35..63.
constexpr std::uint8_t kOpcodeModes[64] = {
    0x24, 0x61, 0x20, 0x24, 0x20, 0x61, 0x34, 0x41, 0x00, 0x18, 0x20, 0x34, 0x38, 0x38, 0x38, 0x38,
    0x38, 0x24, 0x24, 0x34, 0x02, 0x98, 0x98, 0x98, 0xa4, 0x00, 0x00, 0x00, 0x02, 0x80, 0x02, 0x01,
    0x01, 0x00, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07,
    0x0a, 0x09, 0x05, 0x04, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
};

// Every write in 0x1407c27e0 defines rcx=L, rdx=buffer, r8=byte count,
// r9=user data. Signature from call site, e.g. 0x1407c2a37 and
// 0x1407c2e08; the writer result is ignored (lua_Chunkwriter's int).
template <class T>
void dump_scalar(lua_q::DumpState* D, T value) {
    D->writer(D->L, &value, sizeof(value), D->data);
}

template <class T>
void free_registry_storage(lua_State* L, const ObjectRegistry<T>& registry) {
    if (registry.capacity != 0) {
        luaM_realloc(L, registry.array, static_cast<lu_mem>(registry.capacity) * 8u, 0);
    }
}

}  // namespace

// Petroglyph addition, original name unknown: Lua 5.0.2 lua_resume with
// a stack-relative error-handler offset as its third argument.
int lua_resume_with_error_handler(lua50::lua_State* L, int nargs, std::ptrdiff_t errfunc) {
    using namespace lua50;
    CallInfo* ci = L->ci;
    const char* message = nullptr;
    std::size_t length = 0;
    if (ci == L->base_ci) {
        if (static_cast<std::ptrdiff_t>(nargs) >= L->top - L->base) {
            // RIP: 0x1407bc357 + 0x141001 = 0x1408fd358.
            message = "cannot resume dead coroutine";
            length = 28;
        }
    } else if ((ci->state & CI_YIELD) == 0) {
        // RIP: 0x1407bc3d2 + 0x140fa6 = 0x1408fd378.
        message = "cannot resume non-suspended coroutine";
        length = 37;
    }
    if (message != nullptr) {
        StkId error = ci->base;
        L->top = error;
        error->tt = LUA_TSTRING;
        error->value.gc = reinterpret_cast<GCObject*>(luaS_newlstr(L, message, length));
        if (L->stack_last - L->top <= 1) {
            const int size = L->stacksize;
            luaD_reallocstack(L, size > 0 ? size * 2 : size + 6);
        }
        ++L->top;
        return LUA_ERRRUN;
    }

    const lu_byte oldallowhook = L->allowhook;
    const std::ptrdiff_t olderrfunc = L->errfunc;
    L->errfunc = errfunc;
    int status;
    try {status=luaD_rawrunprotected(L,&resume,&nargs);}
    catch(...){
        L->ci=L->base_ci;L->base=L->base_ci->base;L->nCcalls=0;
        luaF_close(L,L->base);L->top=L->base;L->allowhook=oldallowhook;L->errfunc=olderrfunc;
        L->stack_last=L->stack+(L->stacksize-1);
        throw;
    }
    if (status != 0) {
        L->ci = L->base_ci;
        L->base = L->base_ci->base;
        L->nCcalls = 0;
        luaF_close(L, L->base);
        seterrorobj(L, status, L->base);
        L->allowhook = oldallowhook;
        restore_stack_limit(L);
    }
    L->errfunc = olderrfunc;
    return status;
}
REIMPL_REPLACE(0x1407bc310, leaf::lua_resume_with_error_handler);

// Both assigned thunks have int3 padding after their complete instructions.
int lua_resume_with_error_handler_api(lua50::lua_State* L, int nargs, std::ptrdiff_t errfunc) {
    return lua_resume_with_error_handler(L, nargs, errfunc);
}
REIMPL_REPLACE(0x1407b9310, leaf::lua_resume_with_error_handler_api);

int lua_resume(lua50::lua_State* L, int nargs) {
    return lua_resume_with_error_handler(L, nargs, 0);
}
REIMPL_REPLACE(0x1407b9920, leaf::lua_resume);

// ldebug.c symbexec: validates the bytecode while locating the last setter.
// Petroglyph's instruction fields are opcode:6, C:9, B:9, A:8 (low to high).
// Mode table: 0x1407baf11 - 0x7baf11 + 0x8fdb18 = 0x1408fdb18.
// Decoded switch: byte map 0x1407bb2b0, RVA table 0x1407bb278.
lua50::Instruction symbexec(lua50::Proto* p, int lastpc, std::uint32_t reg) {
    const int sizecode = p->sizecode;
    int last = sizecode - 1;
    if (p->maxstacksize > 250 || (p->sizelineinfo != sizecode && p->sizelineinfo != 0) ||
        (p->code[sizecode - 1] & 0x3fu) != 27u) {
        return 0;
    }
    const std::uint32_t maxstack = p->maxstacksize;
    const auto* modes = kOpcodeModes;
    for (int pc = 0; pc < lastpc; ++pc) {
        const lua50::Instruction instruction = p->code[pc];
        const std::uint32_t op = instruction & 0x3fu;
        const std::uint32_t a = instruction >> 24;
        std::uint32_t b = 0;
        std::uint32_t c = 0;
        if (a >= maxstack) return 0;
        const std::uint8_t mode = modes[op];
        switch (mode & 3u) {
        case 0:
            b = (instruction >> 15) & 0x1ffu;
            c = (instruction >> 6) & 0x1ffu;
            if ((mode & 4u) != 0) {
                if (b >= maxstack) return 0;
            } else if ((mode & 8u) != 0 && b >= maxstack) {
                if (b < 250 || static_cast<int>(b - 250) >= p->sizek) return 0;
            }
            if ((mode & 16u) != 0 && c >= maxstack) {
                if (c < 250 || static_cast<int>(c - 250) >= p->sizek) return 0;
            }
            break;
        case 1:
            b = (instruction >> 6) & 0x3ffffu;
            if ((mode & 64u) != 0 && static_cast<int>(b) >= p->sizek) return 0;
            break;
        case 2:
            b = ((instruction >> 6) & 0x3ffffu) - 0x1ffffu;
            break;
        default:
            break;
        }
        if ((mode & 32u) != 0 && a == reg) last = pc;
        if ((mode & 128u) != 0 &&
            (pc + 2 >= sizecode || (p->code[pc + 1] & 0x3fu) != 20u)) return 0;

        switch (op) {
        case 2:  // LOADBOOL
            if (c != 0 && pc + 2 >= sizecode) return 0;
            break;
        case 3:  // LOADNIL
            if (static_cast<int>(a) <= static_cast<int>(reg) &&
                static_cast<int>(reg) <= static_cast<int>(b)) last = pc;
            break;
        case 4:  // GETUPVAL
        case 8:  // SETUPVAL
            if (static_cast<int>(b) >= p->nups) return 0;
            break;
        case 5:  // GETGLOBAL
        case 7:  // SETGLOBAL
            if (p->k[static_cast<int>(b)].tt != lua50::LUA_TSTRING) return 0;
            break;
        case 11:  // SELF also writes A+1
            if (a + 1 >= maxstack) return 0;
            if (reg == a + 1) last = pc;
            break;
        case 19:  // CONCAT
            if (c >= 250 || static_cast<int>(b) >= static_cast<int>(c)) return 0;
            break;
        case 29:  // TFORLOOP
            if (a + 5 + c >= maxstack) return 0;
            if (static_cast<int>(reg) >= static_cast<int>(a)) last = pc;
            [[fallthrough]];
        case 28:  // FORLOOP
            if (a + 2 >= maxstack) return 0;
            [[fallthrough]];
        case 20: {  // JMP
            const int dest = static_cast<int>(b + static_cast<std::uint32_t>(pc) + 1u);
            if (dest < 0 || dest >= sizecode) return 0;
            if (reg != 255 && pc < dest && dest <= lastpc) pc = dest - 1;
            break;
        }
        case 25:  // CALL
        case 26: {  // TAILCALL
            if (b != 0 && static_cast<int>(a - 1u + b) >= static_cast<int>(maxstack)) return 0;
            const int results = static_cast<int>(c - 1u);
            if (results == -1) {
                const lua50::Instruction next = p->code[pc + 1];
                const std::uint32_t nextop = next & 0x3fu;
                if (nextop == 25 || nextop == 26 || nextop == 27) {
                    if ((next & 0xff8000u) != 0) return 0;
                } else if (nextop != 32) {
                    return 0;
                }
            } else if (results != 0 &&
                       static_cast<int>(a - 1u + static_cast<std::uint32_t>(results)) >= p->maxstacksize) {
                return 0;
            }
            if (static_cast<int>(reg) >= static_cast<int>(a)) last = pc;
            break;
        }
        case 27: {  // RETURN
            const int results = static_cast<int>(b - 1u);
            if (results > 0 && static_cast<int>(a - 1u + static_cast<std::uint32_t>(results)) >=
                                   static_cast<int>(maxstack)) return 0;
            break;
        }
        case 31:  // SETLIST
            if (a + 1 + (b & 31u) >= maxstack) return 0;
            break;
        case 34: {  // CLOSURE
            if (static_cast<int>(b) >= p->sizep) return 0;
            const int nup = p->p[static_cast<int>(b)]->nups;
            if (pc + nup >= sizecode) return 0;
            for (int i = nup; i > 0; --i) {
                if ((p->code[pc + i] & 0x3bu) != 0) return 0;
            }
            break;
        }
        default:
            break;
        }
    }
    return p->code[last];
}
REIMPL_REPLACE(0x1407baea0, leaf::symbexec);

// Petroglyph addition, original name unknown: save all reachable Lua objects,
// then the value stack and CallInfo array. Rule 15: the final rax is residual;
// no path deliberately returns a value.
void Petroglyph_Dump_State(lua50::lua_State* L, lua50::lua_Chunkwriter writer, void* data,
                           lua_q::UserdataHook userdata_hook, int clear_save_flag) {
    using namespace lua50;
    lua_q::DumpState D{L, writer, data, userdata_hook};
    free_registry_storage(L, L->save_metatables);
    free_registry_storage(L, L->save_tables);
    free_registry_storage(L, L->save_userdata);
    L->save_metatables = {};
    L->save_tables = {};
    L->save_userdata = {};

    DumpTable(reinterpret_cast<Table*>(L->_gt.value.gc), &D, true);
    for (StkId o = L->stack; o < L->top; ++o) {
        switch (o->tt) {
        case LUA_TTABLE:
            DumpTable(reinterpret_cast<Table*>(o->value.gc), &D, true);
            break;
        case LUA_TFUNCTION: {
            auto* closure = reinterpret_cast<Closure*>(o->value.gc);
            if (closure->c.isC != 0) {
                for (int i = 0; i < closure->c.nupvalues; ++i) {
                    DumpValue(&closure->c.upvalue[i], &D, true);
                }
            }
            break;
        }
        case LUA_TUSERDATA: {
            auto* userdata = reinterpret_cast<Udata*>(o->value.gc);
            if (save_userdata_index(D.L, userdata) != 0) break;
            // Signature from call site 0x1407c2970: rcx=L, edx=1,
            // r8d=next index, r9=payload, stack qwords=len and user data.
            if (D.userdata_hook != nullptr &&
                D.userdata_hook(D.L, 1, D.L->save_userdata.count + 1,
                                userdata + 1, userdata->len, D.data) == 0) break;
            save_userdata_add(D.L, userdata);
            Table* metatable = userdata->metatable;
            if (metatable != nullptr && save_metatable_index(D.L, metatable) == 0) {
                save_metatable_add(D.L, metatable);
                TObject kv[2];
                kv[0].tt = LUA_TNIL;
                while (luaH_next(D.L, metatable, kv) != 0) {
                    DumpValue(&kv[0], &D, true);
                    DumpValue(&kv[1], &D, true);
                }
            }
            break;
        }
        default:
            break;
        }
    }

    DumpHeader(&D);
    dump_scalar(&D, G(D.L)->ncclosures);
    DumpRootProtos(&D);
    dump_scalar(&D, L->save_metatables.count);
    dump_scalar(&D, L->save_tables.count);
    dump_scalar(&D, D.L->save_userdata.count);
    for (int i = 0; i < D.L->save_userdata.count; ++i) {
        void* userdata = D.L->save_userdata.array[i];
        dump_scalar(&D, userdata);  // original 64-bit object address
        // Metadata deliberately writes only the low 32 bits of size_t.
        dump_scalar(&D, static_cast<std::uint32_t>(static_cast<Udata*>(D.L->save_userdata.array[i])->len));
    }
    DumpMetaTables(&D);
    DumpTables(&D);
    for (int i = 0; i < D.L->save_userdata.count; ++i) {
        auto* userdata = static_cast<Udata*>(D.L->save_userdata.array[i]);
        dump_scalar(&D, static_cast<lu_byte>(userdata->metatable != nullptr));
        userdata = static_cast<Udata*>(D.L->save_userdata.array[i]);
        if (userdata->metatable != nullptr) {
            dump_scalar(&D, save_metatable_index(D.L, userdata->metatable));
        }
        if (D.userdata_hook != nullptr) {
            userdata = static_cast<Udata*>(D.L->save_userdata.array[i]);
            // Signature from call site 0x1407c2bc2: rcx=L, edx=2,
            // r8d=ZERO-BASED index, r9=payload, stack qwords=len and data.
            // Unlike mode 1, this hook's result is ignored.
            D.userdata_hook(D.L, 2, i, userdata + 1, userdata->len, D.data);
        }
    }

    dump_scalar(&D, L->stacksize);
    dump_scalar(&D, static_cast<int>(L->top - L->stack));
    dump_scalar(&D, static_cast<int>(L->base - L->stack));
    for (StkId o = L->stack; o < L->top; ++o) {
        dump_scalar(&D, static_cast<lu_byte>(o->tt));
        switch (o->tt) {
        case LUA_TBOOLEAN:
            dump_scalar(&D, static_cast<lu_byte>(o->value.b));
            break;
        case LUA_TLIGHTUSERDATA:
            dump_scalar(&D, o->value.p);
            break;
        case LUA_TNUMBER:
            dump_scalar(&D, o->value.n);
            break;
        case LUA_TSTRING: {
            auto* string = reinterpret_cast<TString*>(o->value.gc);
            const char* bytes = string != nullptr ? getstr(string) : nullptr;
            if (bytes == nullptr) {
                dump_scalar(&D, std::size_t{0});
            } else {
                const std::size_t length = string->len + 1;
                dump_scalar(&D, length);
                D.writer(D.L, bytes, length, D.data);
            }
            break;
        }
        case LUA_TTABLE:
            dump_scalar(&D, save_table_index(D.L, o->value.gc));
            break;
        case LUA_TFUNCTION: {
            auto* closure = reinterpret_cast<Closure*>(o->value.gc);
            dump_scalar(&D, closure->c.isC);
            if (closure->c.isC == 0) {
                dump_scalar(&D, closure->l.p->index);
                dump_scalar(&D, static_cast<int>(closure->l.nupvalues));
            } else {
                dump_scalar(&D, closure->c.index);
                dump_scalar(&D, static_cast<int>(closure->c.nupvalues));
                for (int i = 0; i < closure->c.nupvalues; ++i) {
                    DumpValue(&closure->c.upvalue[i], &D, false);
                }
            }
            break;
        }
        case LUA_TUSERDATA:
            dump_scalar(&D, save_userdata_index(D.L, o->value.gc));
            break;
        case LUA_TTHREAD:
            dump_scalar(&D, find_thread_index(D.L, reinterpret_cast<lua_State*>(o->value.gc)));
            break;
        default:
            break;
        }
    }
    dump_scalar(&D, save_table_index(D.L, L->_gt.value.gc));
    dump_scalar(&D, static_cast<int>(L->size_ci));
    dump_scalar(&D, static_cast<int>(L->end_ci - L->base_ci));
    dump_scalar(&D, static_cast<int>(L->ci - L->base_ci));
    for (CallInfo* ci = L->base_ci; ci <= L->ci; ++ci) {
        dump_scalar(&D, static_cast<int>(ci->base - D.L->stack));
        dump_scalar(&D, static_cast<int>(ci->top - D.L->stack));
        dump_scalar(&D, ci->state);
        if ((ci->state & CI_C) == 0) {
            Proto* proto = Petroglyph_Find_Proto_By_Pc(D.L, reinterpret_cast<std::uintptr_t>(ci->savedpc));
            dump_scalar(&D, proto->index);
            dump_scalar(&D, static_cast<int>(ci->savedpc - proto->code));
            dump_scalar(&D, ci->tailcalls);
        }
    }
    // Existing header field +0x68 is cleared only on request; its original
    // name and wider role remain unknown, so retain the shared field name.
    if (clear_save_flag != 0) G(L)->petroglyph_68 = 0;
}
REIMPL_REPLACE(0x1407c27e0, leaf::Petroglyph_Dump_State);

}  // namespace leaf
