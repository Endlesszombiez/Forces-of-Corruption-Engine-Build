// Lua 5.0.2 ldebug.c (error helpers, variable names, lua_getinfo and
// lua_getlocal) as linked into StarWarsG.exe. findsetreg (0x1407baea0) is not
// recovered here and is called as original code.

#include "leaf_api_lua_d.hpp"
#include "lua_d_internal.hpp"

#include <cstdarg>
#include <cstdint>
#include "game/lua/lua_api.hpp"

namespace {

// Pushes *v on the stack (setobj2s + incr_top with the stack-growth check).
inline void push_obj(lua50::lua_State* L, const lua_d::TObject* v) {
    lua_d::setobj(L->top, v);
    if (lua_d::stack_nearly_full(L)) leaf::luaD_growstack(L, 1);
    L->top = L->top + 1;
}

}  // namespace

namespace leaf {
using namespace lua_d;

// 0x1407ba6b0 auxgetinfo: fills the lua_Debug fields named by the option
// letters in `what`. f is the function object (its value is the closure); ci is
// the frame, or null for a function not on the stack.
std::int32_t auxgetinfo(lua50::lua_State* L, const char* what, void* arv, const TObject* f, CallInfo* ci) {
    auto* ar = static_cast<LuaDebug*>(arv);
    std::int32_t status = 1;
    for (; *what != '\0'; ++what) {
        switch (*what) {
        case 'S': {  // source, what, line and short_src
            Closure* cl = reinterpret_cast<Closure*>(f->value.gc);
            const char* source;
            const char* what_name;
            std::int32_t line;
            if (cl->c.isC == 0) {
                Proto* p = cl->l.p;
                source = getstr(p->source);
                line = p->lineDefined;
                what_name = (line == 0) ? "main" : "Lua";  // "main" : "Lua"
            } else {
                source = "=[C]";  // "=[C]"
                what_name = "C";  // "C"
                line = -1;
            }
            ar->Source = source;
            ar->DefinedLine = line;
            ar->What = what_name;
            copy_short_src(ar->ShortSource, source, 60);
            break;
        }
        case 'f':  // the function itself, written at L->top (lua_getinfo pushes it)
            setobj(L->top, f);
            break;
        case 'l':  // current line
            if (ci != nullptr && (ci->state & lua50::CI_C) == 0) {
                const Instruction* savedpc = saved_pc(ci);
                Proto* p = closure_of(ci)->l.p;
                const std::int32_t pc = static_cast<std::int32_t>(savedpc - p->code);
                if (pc - 1 >= 0) {
                    ar->CurrentLine = p->lineinfo == nullptr ? 0 : p->lineinfo[pc - 1];
                    break;
                }
            }
            ar->CurrentLine = -1;
            break;
        case 'n': {  // name and namewhat
            const char* kind = nullptr;
            if (ci != nullptr) {
                CallInfo* prev = ci - 1;
                if ((((ci->state & lua50::CI_C) == 0) && ci->tailcalls > 0) || ((prev->state & lua50::CI_C) != 0)) {
                    kind = nullptr;
                } else {
                    // The caller's frame: the instruction before its saved pc is the call.
                    const Instruction* savedpc = saved_pc(prev);
                    Proto* p = closure_of(prev)->l.p;
                    const std::int32_t pc = static_cast<std::int32_t>(savedpc - p->code) - 1;
                    const std::uint32_t ins = p->code[pc];
                    // Opcodes 0x19 and 0x1a of this build (the call and tail-call pair).
                    if ((ins & 0x3fU) - 0x19U < 2U) kind = getobjname(prev, ins >> 24, &ar->Name);
                }
            }
            ar->NameWhat = kind;
            if (kind != nullptr) break;
            // Not a call site: a global whose value is f (scan the globals table).
            Table* t = reinterpret_cast<Table*>(L->_gt.value.gc);
            const std::int32_t size = 1 << (t->lsizenode & 0x1f);
            bool global = false;
            for (std::int32_t i = size - 1; i >= 0; --i) {
                lua50::Node* node = &t->node[i];
                if (luaO_rawequalObj(f, &node->i_val) != 0 && node->i_key.tt == lua50::LUA_TSTRING) {
                    ar->Name = getstr(reinterpret_cast<TString*>(node->i_key.value.gc));
                    ar->NameWhat = "global";  // "global"
                    global = true;
                    break;
                }
            }
            if (!global) {
                ar->Name = nullptr;
                ar->NameWhat = "";  // ""
            }
            break;
        }
        case 'u':  // number of upvalues
            ar->Upvalues = static_cast<std::uint32_t>(reinterpret_cast<Closure*>(f->value.gc)->c.nupvalues);
            break;
        default:
            status = 0;
            break;
        }
    }
    return status;
}

// 0x1407ba9a0 getobjname: the kind ("local", "global", "field" or "method") and
// the name of the value in register reg of frame ci, following MOVEs back to
// the instruction that loaded the register. Returns null when unknown.
const char* getobjname(CallInfo* ci, std::uint32_t reg, const char** name) {
    if ((ci->state & lua50::CI_C) != 0) return nullptr;
    Proto* p = closure_of(ci)->l.p;
    const std::int32_t pc = static_cast<std::int32_t>(saved_pc(ci) - p->code) - 1;
    std::uint32_t ins = 0;
    for (;;) {
        const char* local = luaF_getlocalname(p, static_cast<std::int32_t>(reg) + 1, pc);
        *name = local;
        if (local != nullptr) return "local";  // "local"
        ins = findsetreg(p, pc, reg);
        if ((ins & 0x3fU) != 0) break;  // not OP_MOVE: classify below
        // OP_MOVE: the value is the register B copied from, if B is below A.
        reg = (ins >> 15) & 0x1ffU;
        if ((ins >> 24) <= reg) return nullptr;
        if ((ci->state & lua50::CI_C) != 0) return nullptr;
    }
    const std::uint32_t op = ins & 0x3fU;
    if (op == 5) {  // global load: the name is constant Bx
        const std::uint32_t bx = (ins >> 6) & 0x3ffffU;
        *name = getstr(reinterpret_cast<TString*>(p->k[bx].value.gc));
        return "global";  // "global"
    }
    if (op == 6 || op == 0xbU) {  // field (GETTABLE) or method (SELF): key is constant RC
        const std::uint32_t c = (ins >> 6) & 0x1ffU;
        if (c > 0xf9U) {
            const TObject* key = &p->k[c - 0xfa];
            if (key->tt == lua50::LUA_TSTRING) {
                *name = getstr(reinterpret_cast<TString*>(key->value.gc));
                return op == 6 ? "field" : "method";  // "field" : "method"
            }
        }
        *name = "?";  // "?"
        return op == 6 ? "field" : "method";
    }
    return nullptr;
}

// 0x1407bab60 luaG_aritherror: an arithmetic error names p1 if it is not a
// number, else p2.
void luaG_aritherror(lua50::lua_State* L, const TObject* p1, const TObject* p2) {
    lua_Number tmp[2] = {0.0, 0.0};
    if (lua_d::luaV_tonumber(p1, tmp) == nullptr) p2 = p1;
    luaG_typeerror(L, p2, "perform arithmetic on");
}

// 0x1407babb0: a tail jump to findsetreg with lastpc = p->sizecode and reg = 0xff.
// Original name unknown.
std::uint32_t Findsetreg_At_Proto_End(lua50::Proto* p) { return findsetreg(p, p->sizecode, 0xff); }

// 0x1407babc0 luaG_concaterror: names p1 unless it is a string.
void luaG_concaterror(lua50::lua_State* L, const TObject* p1, const TObject* p2) {
    if (p1->tt != lua50::LUA_TSTRING) p2 = p1;
    luaG_typeerror(L, p2, "concatenate");
}

// 0x1407babe0 luaG_errormsg: calls the error handler (if one is set) on the
// message at the top of the stack, then throws LUA_ERRRUN. Does not return.
void luaG_errormsg(lua50::lua_State* L) {
    if (L->errfunc != 0) {
        StkId errfunc = restorestack(L, L->errfunc);
        if (errfunc->tt != lua50::LUA_TFUNCTION) luaD_throw(L, lua50::LUA_ERRERR);
        setobj(L->top, L->top - 1);  // the message is copied up one slot ...
        setobj(L->top - 1, errfunc);  // ... and the handler takes its place
        if (stack_nearly_full(L)) luaD_growstack(L, 1);
        StkId func = L->top - 1;
        L->top = L->top + 1;
        luaD_call(L, func, 1);
    }
    luaD_throw(L, lua50::LUA_ERRRUN);
}

// Petroglyph addition, original name unknown: marks the frames' saved pcs (for
// the save-game code) and sets L->hookinit.
void Petroglyph_Save_Frame_Pcs(lua50::lua_State* L) {
    for (CallInfo* ci = L->ci; ci != L->base_ci; ci = ci - 1) {
        if ((ci->state & lua50::CI_C) == 0 && (ci->state & lua50::CI_HASFRAME) != 0) ci->savedpc = *ci->pc;
    }
    L->hookinit = 1;
}

// 0x1407bace0 luaG_ordererror: "attempt to compare ..." with the two type names.
// The binary returns 0 after the error call.
std::int32_t luaG_ordererror(lua50::lua_State* L, const TObject* p1, const TObject* p2) {
    const char* t1 = type_name(p1->tt);
    const char* t2 = type_name(p2->tt);
    if (t1[2] == t2[2]) {
        luaG_runerror(L, "attempt to compare two %s values", t1);  // "attempt to compare two %s values"
    } else {
        luaG_runerror(L, "attempt to compare %s with %s", t1, t2);  // "attempt to compare %s with %s"
    }
    return 0;
}

// 0x1407bad30 luaG_runerror: formats the message, prefixes it with the current
// line when the running frame is Lua ("%s:%d: %s"), then errormsg.
void luaG_runerror(lua50::lua_State* L, const char* fmt, ...) {
    std::va_list args;
    va_start(args, fmt);
    const char* msg = luaO_pushvfstring(L, fmt, args);
    va_end(args);
    CallInfo* ci = L->ci;
    if ((ci->state & lua50::CI_C) == 0) {
        Proto* p = closure_of(ci)->l.p;
        const std::int32_t pc = static_cast<std::int32_t>(saved_pc(ci) - p->code);
        std::int32_t line;
        if (pc - 1 < 0) {
            line = -1;
        } else if (p->lineinfo == nullptr) {
            line = 0;
        } else {
            line = p->lineinfo[pc - 1];
        }
        char buff[64];
        copy_short_src(buff, getstr(p->source), 60);
        luaO_pushfstring(L, "%s:%d: %s", buff, line, msg);  // "%s:%d: %s"
    }
    luaG_errormsg(L);
}

// 0x1407bb2e0 luaG_typeerror: "attempt to <op> a <type> value", with the
// variable's kind and name when o is a stack slot of the running frame.
void luaG_typeerror(lua50::lua_State* L, const TObject* o, const char* op) {
    CallInfo* ci = L->ci;
    const char* t = type_name(o->tt);
    for (TObject* slot = ci->base; slot < ci->top; slot += 1) {
        if (o == slot) {
            const char* name = nullptr;
            const char* kind = getobjname(ci, static_cast<std::uint32_t>(o - L->base), &name);
            if (kind != nullptr) {
                luaG_runerror(L, "attempt to %s %s `%s' (a %s value)", op, kind, name, t);  // "attempt to %s %s `%s' (a %s value)"
                return;
            }
            break;
        }
    }
    luaG_runerror(L, "attempt to %s a %s value", op, t);  // "attempt to %s a %s value"
}

// 0x1407bb3a0 lua_getinfo: `what` selects the fields; '>' takes the function from
// the top of the stack; 'f' pushes the function.
std::int32_t lua_getinfo(lua50::lua_State* L, const char* what, void* arv) {
    auto* ar = static_cast<LuaDebug*>(arv);
    std::int32_t status = 1;
    if (*what == '>') {
        TObject* func = L->top - 1;
        if (func->tt != lua50::LUA_TFUNCTION) {
            luaG_runerror(L, "value for `lua_getinfo' is not a function");  // "value for `lua_getinfo' is not a function"
        }
        status = auxgetinfo(L, what + 1, ar, func, nullptr);
        L->top = L->top - 1;
    } else if (ar->CallIndex == 0) {  // a tail call: no frame to inspect
        ar->CurrentLine = -1;
        ar->NameWhat = "";  // ""
        ar->Name = "";  // ""
        ar->DefinedLine = -1;
        ar->What = "tail";  // "tail"
        ar->Source = "=(tail call)";  // "=(tail call)"
        copy_short_src(ar->ShortSource, "=(tail call)", 60);
        ar->Upvalues = 0;
        L->top->tt = 0;
    } else {
        CallInfo* ci = L->base_ci + ar->CallIndex;
        status = auxgetinfo(L, what, ar, ci->base - 1, ci);
    }
    if (strchr_game(what, 0x66) != nullptr) {  // 'f' in what: push the function
        if (stack_nearly_full(L)) luaD_growstack(L, 1);
        L->top = L->top + 1;
    }
    return status;
}

// 0x1407bb4e0 lua_getlocal: name of local n of the frame described by ar, active
// at its current pc; pushes the local's value when there is one.
const char* lua_getlocal(lua50::lua_State* L, const void* arv, std::int32_t n) {
    const auto* ar = static_cast<const LuaDebug*>(arv);
    CallInfo* ci = L->base_ci + ar->CallIndex;
    if ((ci->state & lua50::CI_C) != 0) return nullptr;
    Proto* p = closure_of(ci)->l.p;
    if (p == nullptr) return nullptr;
    const std::int32_t pc = static_cast<std::int32_t>(saved_pc(ci) - p->code) - 1;
    const char* name = luaF_getlocalname(p, n, pc);
    if (name != nullptr) push_obj(L, ci->base + (n - 1));
    return name;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407ba6b0, leaf::auxgetinfo);
REIMPL_REPLACE(0x1407ba9a0, leaf::getobjname);
REIMPL_REPLACE(0x1407bab60, leaf::luaG_aritherror);
REIMPL_REPLACE(0x1407babb0, leaf::Findsetreg_At_Proto_End);
REIMPL_REPLACE(0x1407babc0, leaf::luaG_concaterror);
REIMPL_REPLACE(0x1407babe0, leaf::luaG_errormsg);
REIMPL_REPLACE(0x1407bac90, leaf::Petroglyph_Save_Frame_Pcs);
REIMPL_REPLACE(0x1407bace0, leaf::luaG_ordererror);
REIMPL_REPLACE(0x1407bad30, leaf::luaG_runerror);
REIMPL_REPLACE(0x1407bb2e0, leaf::luaG_typeerror);
REIMPL_REPLACE(0x1407bb3a0, leaf::lua_getinfo);
REIMPL_REPLACE(0x1407bb4e0, leaf::lua_getlocal);
