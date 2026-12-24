// Lua 5.0.2 lvm.c: the interpreter, including the Petroglyph frame-PC hooks.
#include "leaf_api_lua_bi.hpp"
#include "game/lua/lua_api.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
using namespace lua50;

enum OpCode : unsigned {
    OP_MOVE, OP_LOADK, OP_LOADBOOL, OP_LOADNIL, OP_GETUPVAL, OP_GETGLOBAL,
    OP_GETTABLE, OP_SETGLOBAL, OP_SETUPVAL, OP_SETTABLE, OP_NEWTABLE, OP_SELF,
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_POW, OP_UNM, OP_NOT, OP_CONCAT, OP_JMP,
    OP_EQ, OP_LT, OP_LE, OP_TEST, OP_CALL, OP_TAILCALL, OP_RETURN, OP_FORLOOP,
    OP_TFORLOOP, OP_TFORPREP, OP_SETLIST, OP_SETLISTO, OP_CLOSE, OP_CLOSURE
};

inline unsigned getarg_b(Instruction i) { return (i >> 15) & 0x1ff; }
inline unsigned getarg_c(Instruction i) { return (i >> 6) & 0x1ff; }
inline unsigned getarg_bx(Instruction i) { return (i >> 6) & 0x3ffff; }
inline int getarg_sbx(Instruction i) { return static_cast<int>(getarg_bx(i)) - 0x1ffff; }
inline TObject* rk(StkId base, TObject* k, unsigned index) {
    return index < 250 ? base + index : k + (index - 250);
}
inline void setobj(TObject* dst, const TObject* src) { *dst = *src; }
inline void setnvalue(TObject* dst, double n) { dst->tt = LUA_TNUMBER; dst->value.n = n; }
inline bool l_isfalse(const TObject* o) {
    return o->tt == LUA_TNIL || (o->tt == LUA_TBOOLEAN && o->value.b == 0);
}
inline Table* hvalue(const TObject* o) { return reinterpret_cast<Table*>(o->value.gc); }
inline TString* tsvalue(const TObject* o) { return reinterpret_cast<TString*>(o->value.gc); }
inline LClosure* clvalue(const TObject* o) { return reinterpret_cast<LClosure*>(o->value.gc); }
inline void luaC_checkGC(lua_State* L) {
    if (G(L)->nblocks >= G(L)->GCthreshold) leaf::luaC_step(L);
}
inline const TObject* fasttm_index(lua_State* L, Table* mt) {
    return (mt->flags & 1) != 0 ? nullptr : leaf::luaT_gettm(mt, 0, G(L)->tmname[0]);
}
inline int getline(Proto* p, const Instruction* pc) {
    const int index = static_cast<int>(pc - p->code);
    return p->lineinfo == nullptr ? 0 : p->lineinfo[static_cast<std::ptrdiff_t>(index) - 1];
}

// The inlined callTM sequences at 0x1407c6bbc and 0x1407c70fa. Keep their
// luaD_growstack/luaD_call calls, rather than adding a call to original callTM.
inline void callTM_inlined(lua_State* L, const TObject* f, const TObject* p1, const TObject* p2) {
    L->top->tt = LUA_TFUNCTION;
    L->top->value = f->value;
    setobj(L->top + 1, p1);
    setobj(L->top + 2, p2);
    if (L->stack_last - L->top <= 3) leaf::luaD_growstack(L, 3);
    StkId func = L->top;
    L->top = func + 3;
    leaf::luaD_call(L, func, 1);
    --L->top;
}

// The shared __index continuation at 0x1407c6a77 (loop count is already 1).
inline const TObject* index_metamethod(lua_State* L, const TObject* tm, const TObject* key) {
    if (tm->tt == LUA_TTABLE) {
        const TObject* v = leaf::luaH_get(hvalue(tm), key);
        if (v->tt != LUA_TNIL) return v;
        return leaf::gettable_tablemiss(L, tm, key, 1);
    }
    return leaf::gettable_nontable(L, tm, key, 1);
}

inline const TObject* tonumber(const TObject* o, TObject* temporary) {
    if (o->tt == LUA_TNUMBER) return o;
    double n;
    if (o->tt != LUA_TSTRING || leaf::luaO_str2d(getstr(tsvalue(o)), &n) == 0) return nullptr;
    setnvalue(temporary, n);
    return temporary;
}

// The MUL/DIV/UNM inline fallback saves the destination before stack growth.
inline void arith_metamethod(lua_State* L, StkId ra, const TObject* rb, const TObject* rc, int event) {
    const std::ptrdiff_t destination = ra - L->stack;
    const TObject* tm = leaf::luaT_gettmbyobj(L, rb, event);
    if (tm->tt == LUA_TNIL) tm = leaf::luaT_gettmbyobj(L, rc, event);
    if (tm->tt == LUA_TFUNCTION) {
        callTM_inlined(L, tm, rb, rc);
        setobj(L->stack + destination, L->top);
    } else {
        leaf::luaG_aritherror(L, rb, rc);
    }
}
}  // namespace

namespace leaf {
using namespace lua50;

StkId luaV_execute(lua_State* L) {
    // movsd at 0x1407c6741: next RIP 0x1407c6749 + 0xa50f7.
    const std::uint64_t signmask = std::uint64_t{0x8000000000000000ULL};
    const Instruction* pc;
    LClosure* cl;
    TObject* k;
    // This stack object is shared by the UNM conversion and its nil operand.
    // The nil path writes only tt; its payload remains unspecified, as originally.
    TObject unary;

newframe:
    if ((L->hookmask & 1) != 0) {
        L->ci->pc = &pc;
        luaD_callhook(L, 0, -1);
    }
reentry:
    L->ci->pc = &pc;
    L->ci->state = CI_HASFRAME;
    pc = L->ci->savedpc;
    cl = clvalue(L->base - 1);
    k = cl->p->k;

    for (;;) {
        const Instruction i = *pc++;
        const lu_byte mask = L->hookmask;
        if ((mask & 0xc) != 0) {
            L->hookcount = static_cast<int>(static_cast<std::uint32_t>(L->hookcount) - 1);
            if (L->hookcount == 0 || (mask & 4) != 0) {
                if ((mask & 8) != 0 && L->hookcount == 0) {
                    L->hookcount = L->basehookcount;
                    luaD_callhook(L, 3, -1);
                } else if ((mask & 4) != 0) {
                    CallInfo* ci = L->ci;
                    Proto* p = clvalue(ci->base - 1)->p;
                    const int newline = getline(p, *ci->pc);
                    if (L->hookinit == 0) {
                        Petroglyph_Save_Frame_Pcs(L);
                    } else {
                        const Instruction* current = *ci->pc;
                        if (static_cast<int>(current - p->code) == 1) ci->savedpc = current;
                        if (ci->savedpc >= *ci->pc || newline != getline(p, ci->savedpc)) {
                            luaD_callhook(L, 2, newline);
                            ci = L->ci;
                        }
                        ci->savedpc = *ci->pc;
                    }
                }
                if ((L->ci->state & CI_YIELD) != 0) {
                    L->ci->savedpc = pc - 1;
                    L->ci->state = CI_YIELD | CI_SAVEDPC;
                    return nullptr;
                }
            }
        }

        StkId base = L->base;
        const unsigned a = i >> 24;
        const unsigned b = getarg_b(i);
        const unsigned c = getarg_c(i);
        const unsigned op = i & 0x3f;
        StkId ra = base + a;
        // 0x1407c6921 dispatch: 35 image-relative dwords at 0x1407c7e3c.
        // Values above OP_CLOSURE simply fetch the next instruction.
        switch (op) {
        case OP_MOVE:
            setobj(ra, base + b);
            break;
        case OP_LOADK:
            setobj(ra, k + getarg_bx(i));
            break;
        case OP_LOADBOOL:
            ra->tt = LUA_TBOOLEAN;
            ra->value.b = static_cast<int>(b);
            if (c != 0) ++pc;
            break;
        case OP_LOADNIL: {
            StkId rb = base + b;
            do { rb->tt = LUA_TNIL; --rb; } while (rb >= ra);
            break;
        }
        case OP_GETUPVAL:
            setobj(ra, cl->upvals[b]->v);
            break;
        case OP_GETGLOBAL: {
            const TObject* key = k + getarg_bx(i);
            const TObject* value = luaH_getstr(hvalue(&cl->g), tsvalue(key));
            if (value->tt != LUA_TNIL) {
                setobj(ra, value);
                break;
            }
            const TObject* tm = fasttm_index(L, hvalue(&cl->g)->metatable);
            if (tm == nullptr) value = nilobject();
            else if (tm->tt == LUA_TFUNCTION) {
                callTM(L, tm, &cl->g, key);
                value = L->top;
            } else value = index_metamethod(L, tm, key);
            setobj(L->base + a, value);
            break;
        }
        case OP_GETTABLE: {
            const TObject* rb = base + b;
            const TObject* key = rk(base, k, c);
            const TObject* value;
            if (rb->tt == LUA_TTABLE) {
                value = luaH_get(hvalue(rb), key);
                if (value->tt != LUA_TNIL) {
                    setobj(ra, value);
                    break;
                }
                const TObject* tm = fasttm_index(L, hvalue(rb)->metatable);
                if (tm == nullptr) value = nilobject();
                else if (tm->tt == LUA_TFUNCTION) {
                    callTM(L, tm, rb, key);
                    value = L->top;
                } else value = index_metamethod(L, tm, key);
            } else {
                const TObject* tm = luaT_gettmbyobj(L, rb, 0);
                if (tm->tt == LUA_TNIL) luaG_typeerror(L, rb, "index");
                if (tm->tt == LUA_TFUNCTION) {
                    callTM_inlined(L, tm, rb, key);
                    value = L->top;
                } else value = index_metamethod(L, tm, key);
            }
            setobj(L->base + a, value);
            break;
        }
        case OP_SETGLOBAL:
            luaV_settable(L, &cl->g, k + getarg_bx(i), ra);
            break;
        case OP_SETUPVAL:
            setobj(cl->upvals[b]->v, ra);
            break;
        case OP_SETTABLE:
            luaV_settable(L, ra, rk(base, k, b), rk(base, k, c));
            break;
        case OP_NEWTABLE:
            ra->tt = LUA_TTABLE;
            ra->value.gc = reinterpret_cast<GCObject*>(luaH_new(L, static_cast<int>((b & 7) << ((b >> 3) & 31)), static_cast<int>(c)));
            luaC_checkGC(L);
            break;
        case OP_SELF: {
            const TObject* rb = base + b;
            const TObject* key = rk(base, k, c);
            if (key->tt != LUA_TSTRING) return nullptr;
            setobj(ra + 1, rb);
            const TObject* value;
            if (rb->tt == LUA_TTABLE) {
                value = luaH_getstr(hvalue(rb), tsvalue(key));
                if (value->tt != LUA_TNIL) {
                    setobj(ra, value);
                    break;
                }
                value = gettable_tablemiss(L, rb, key, 0);
            } else {
                const TObject* tm = luaT_gettmbyobj(L, rb, 0);
                if (tm->tt == LUA_TNIL) luaG_typeerror(L, rb, "index");
                if (tm->tt == LUA_TFUNCTION) {
                    callTM(L, tm, rb, key);
                    value = L->top;
                } else value = index_metamethod(L, tm, key);
            }
            setobj(L->base + a, value);
            break;
        }
        case OP_ADD:
        case OP_SUB: {
            const TObject* rb = rk(base, k, b);
            const TObject* rc = rk(base, k, c);
            if (rb->tt == LUA_TNUMBER && rc->tt == LUA_TNUMBER) {
                ra->tt = LUA_TNUMBER;
                ra->value.n = op == OP_ADD ? rc->value.n + rb->value.n : rb->value.n - rc->value.n;
            } else Arith(L, ra, rb, rc, op == OP_ADD ? 5 : 6);
            break;
        }
        case OP_MUL:
        case OP_DIV: {
            const TObject* rb = rk(base, k, b);
            const TObject* rc = rk(base, k, c);
            TObject nb, nc;
            const TObject* nrb = tonumber(rb, &nb);
            const TObject* nrc = nrb == nullptr ? nullptr : tonumber(rc, &nc);
            if (nrc != nullptr) {
                ra->tt = LUA_TNUMBER;
                ra->value.n = op == OP_MUL ? nrc->value.n * nrb->value.n : nrb->value.n / nrc->value.n;
            } else arith_metamethod(L, ra, rb, rc, op == OP_MUL ? 7 : 8);
            break;
        }
        case OP_POW:
            Arith(L, ra, rk(base, k, b), rk(base, k, c), 9);
            break;
        case OP_UNM: {
            const TObject* rb = base + b;
            const TObject* number = tonumber(rb, &unary);
            if (number != nullptr) {
                ra->tt = LUA_TNUMBER;
                ra->value.n = std::bit_cast<double>(std::bit_cast<std::uint64_t>(number->value.n) ^ signmask);
            } else {
                unary.tt = LUA_TNIL;
                arith_metamethod(L, ra, rb, &unary, 10);
            }
            break;
        }
        case OP_NOT: {
            const int result = l_isfalse(base + b) ? 1 : 0;
            ra->tt = LUA_TBOOLEAN;
            ra->value.b = result;
            break;
        }
        case OP_CONCAT:
            luaV_concat(L, static_cast<int>(c - b + 1), static_cast<int>(c));
            setobj(L->base + a, L->base + b);
            luaC_checkGC(L);
            break;
        case OP_JMP:
            pc += getarg_sbx(i);
            break;
        case OP_EQ: {
            const TObject* rb = rk(base, k, b);
            const TObject* rc = rk(base, k, c);
            int equal = 0;
            if (rb->tt == rc->tt) {
                // 0x1407c7599: type dispatch at 0x1407c7ec8, tags 0..7.
                switch (rb->tt) {
                case LUA_TNIL: equal = 1; break;
                case LUA_TBOOLEAN: equal = rb->value.b == rc->value.b ? 1 : 0; break;
                case LUA_TNUMBER: equal = rb->value.n == rc->value.n ? 1 : 0; break;
                case LUA_TTABLE:
                case LUA_TUSERDATA:
                    if (rb->value.gc == rc->value.gc) equal = 1;
                    else {
                        Table* mt1 = rb->tt == LUA_TTABLE ? hvalue(rb)->metatable : reinterpret_cast<Udata*>(rb->value.gc)->metatable;
                        Table* mt2 = rc->tt == LUA_TTABLE ? hvalue(rc)->metatable : reinterpret_cast<Udata*>(rc->value.gc)->metatable;
                        const TObject* tm = get_compTM(L, mt1, mt2, 4);
                        if (tm != nullptr) {
                            callTM(L, tm, rb, rc);
                            equal = l_isfalse(L->top) ? 0 : 1;
                        }
                    }
                    break;
                default: equal = rb->value.p == rc->value.p ? 1 : 0; break;
                }
            }
            if (static_cast<unsigned>(equal) == a) pc += getarg_sbx(*pc) + 1;
            else ++pc;
            break;
        }
        case OP_LT:
        case OP_LE: {
            const TObject* rb = rk(base, k, b);
            const TObject* rc = rk(base, k, c);
            int result;
            if (rb->tt != rc->tt) result = luaG_ordererror(L, rb, rc);
            else if (rb->tt == LUA_TNUMBER) {
                result = (op == OP_LT ? rc->value.n > rb->value.n : rc->value.n >= rb->value.n) ? 1 : 0;
            } else if (rb->tt == LUA_TSTRING) {
                const int order = l_strcmp(tsvalue(rb), tsvalue(rc));
                result = (op == OP_LT ? order < 0 : order <= 0) ? 1 : 0;
            } else {
                result = call_orderTM(L, rb, rc, op == OP_LT ? 11 : 12);
                if (result == -1 && op == OP_LE) {
                    result = call_orderTM(L, rc, rb, 11);
                    if (result != -1) result = result == 0 ? 1 : 0;
                }
                if (result == -1) result = luaG_ordererror(L, rb, rc);
            }
            if (static_cast<unsigned>(result) == a) pc += getarg_sbx(*pc) + 1;
            else ++pc;
            break;
        }
        case OP_TEST:
            if (static_cast<unsigned>(l_isfalse(base + b)) == c) ++pc;
            else {
                setobj(ra, base + b);
                pc += getarg_sbx(*pc) + 1;
            }
            break;
        case OP_CALL:
        case OP_TAILCALL: {
            if (b != 0) L->top = ra + b;
            const int nresults = static_cast<int>(c) - 1;
            StkId first = luaD_precall(L, ra);
            if (first == nullptr) {
                if (op == OP_CALL) {
                    (L->ci - 1)->savedpc = pc;
                    (L->ci - 1)->state = CI_CALLING | CI_SAVEDPC;
                } else {
                    StkId oldbase = (L->ci - 1)->base;
                    StkId function = oldbase + a;
                    if (L->openupval != nullptr) luaF_close(L, oldbase);
                    int count = 0;
                    if (function < L->top) {
                        do {
                            setobj(oldbase - 1 + count, function + count);
                            ++count;
                        } while (function + count < L->top);
                    }
                    L->top = oldbase + count;
                    (L->ci - 1)->top = L->top;
                    (L->ci - 1)->savedpc = L->ci->savedpc;
                    ++(L->ci - 1)->tailcalls;
                    (L->ci - 1)->state = CI_SAVEDPC;
                    --L->ci;
                    L->base = L->ci->base;
                }
                goto newframe;
            }
            if (first > L->top) {
                (L->ci - 1)->savedpc = pc;
                (L->ci - 1)->state = CI_SAVEDPC;
                return nullptr;
            }
            luaD_poscall(L, nresults, first);
            if (nresults >= 0) L->top = L->ci->top;
            break;
        }
        case OP_RETURN: {
            CallInfo* ci = L->ci;
            if (b != 0) L->top = ra + b - 1;
            if (L->openupval != nullptr) luaF_close(L, base);
            L->ci->state = CI_SAVEDPC;
            L->ci->savedpc = pc;
            if (((ci - 1)->state & CI_CALLING) == 0) return ra;
            const int nresults = static_cast<int>(getarg_c((ci - 1)->savedpc[-1])) - 1;
            luaD_poscall(L, nresults, ra);
            if (nresults >= 0) L->top = L->ci->top;
            goto reentry;
        }
        case OP_FORLOOP: {
            TObject* limit = ra + 1;
            TObject* step = ra + 2;
            if (ra->tt != LUA_TNUMBER) luaG_runerror(L, "`for' initial value must be a number");
            if (limit->tt != LUA_TNUMBER) {
                double n;
                if (limit->tt == LUA_TSTRING && luaO_str2d(getstr(tsvalue(limit)), &n) != 0) {
                    limit->value.n = n;
                    limit->tt = LUA_TNUMBER;
                } else {
                    limit = nullptr;
                    luaG_runerror(L, "`for' limit must be a number");
                }
            }
            if (step->tt != LUA_TNUMBER) {
                double n;
                if (step->tt == LUA_TSTRING && luaO_str2d(getstr(tsvalue(step)), &n) != 0) {
                    step->value.n = n;
                    step->tt = LUA_TNUMBER;
                } else {
                    step = nullptr;
                    luaG_runerror(L, "`for' step must be a number");
                }
            }
            const double stepvalue = step->value.n;
            const double index = stepvalue + ra->value.n;
            // COMISD/JBE chooses the second comparison for zero, negative or
            // unordered step. SETAE rejects unordered index/limit on both paths.
            if (stepvalue > 0.0 ? limit->value.n >= index : index >= limit->value.n) {
                pc += getarg_sbx(i);
                ra->value.n = index;
            }
            break;
        }
        case OP_TFORLOOP: {
            const unsigned nresults = c + 1;
            StkId cb = ra + nresults + 2;
            setobj(cb, ra);
            setobj(cb + 1, ra + 1);
            setobj(cb + 2, ra + 2);
            L->top = cb + 3;
            luaD_call(L, cb, static_cast<int>(nresults));
            StkId result = L->base + a + 2;
            L->top = L->ci->top;
            for (unsigned n = nresults; n != 0; --n) setobj(result + n - 1, result + nresults + n - 1);
            if (result->tt != LUA_TNIL) pc += getarg_sbx(*pc) + 1;
            else ++pc;
            break;
        }
        case OP_TFORPREP:
            if (ra->tt == LUA_TTABLE) {
                ra[1].tt = LUA_TTABLE;
                ra[1].value = ra->value;
                TString* next = luaS_newlstr(L, "next", std::size_t{4});
                const TObject* value = luaH_getstr(hvalue(gt(L)), next);
                setobj(ra, value);
            }
            pc += getarg_sbx(i);
            break;
        case OP_SETLIST:
        case OP_SETLISTO: {
            if (ra->tt != LUA_TTABLE) return nullptr;
            Table* table = hvalue(ra);
            int count;
            if (op == OP_SETLIST) count = static_cast<int>(getarg_bx(i) & 31) + 1;
            else {
                count = static_cast<int>(L->top - ra) - 1;
                L->top = L->ci->top;
            }
            if (count > 0) {
                unsigned index = (getarg_bx(i) & ~31U) + static_cast<unsigned>(count);
                StkId value = ra + count;
                do {
                    TObject* slot = luaH_setnum(L, table, static_cast<int>(index));
                    --index;
                    --count;
                    setobj(slot, value);
                    --value;
                } while (count > 0);
            }
            break;
        }
        case OP_CLOSE:
            luaF_close(L, ra);
            break;
        case OP_CLOSURE: {
            Proto* p = cl->p->p[getarg_bx(i)];
            const unsigned nup = p->nups;
            LClosure* newcl = luaF_newLclosure(L, static_cast<int>(nup), &cl->g);
            newcl->p = p;
            for (unsigned n = 0; n < nup; ++n) {
                const unsigned up = getarg_b(*pc);
                newcl->upvals[n] = (*pc & 0x3f) == OP_GETUPVAL ? cl->upvals[up] : luaF_findupval(L, base + up);
                ++pc;
            }
            ra->tt = LUA_TFUNCTION;
            ra->value.gc = reinterpret_cast<GCObject*>(newcl);
            luaC_checkGC(L);
            break;
        }
        default:
            break;
        }
    }
}
REIMPL_REPLACE(0x1407c6720, leaf::luaV_execute);
}  // namespace leaf
