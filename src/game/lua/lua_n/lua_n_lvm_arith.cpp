// lvm.c of Lua 5.0.2: arithmetic, tag-method calls and comparisons (Arith,
// callTM, call_binTM, call_orderTM, get_compTM, luaV_lessthan, l_strcmp).

#include "leaf_api_lua_n.hpp"
#include "lua_n_common.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/lua/lua_api.hpp"

using namespace lua_n;

namespace leaf {

// lvm.c callTM: pushes f, p1 and p2 at L->top and calls f with one result. The
// result is left at L->top (the caller copies it from there); this variant has
// no result argument. Original name not confirmed.
void callTM(lua_State* L, const TObject* f, const TObject* p1, const TObject* p2) {
    setobj(L->top, f);
    setobj(L->top + 1, p1);
    setobj(L->top + 2, p2);
    check_stack(L, 3);
    StkId func = L->top;  // reloaded after a stack growth
    L->top = func + 3;
    luaD_call(L, func, 1);
    L->top = L->top - 1;  // the result is at L->top
}
REIMPL_REPLACE(0x1407c6120, callTM);

// lvm.c call_binTM: the tag method `event` of the first operand, or of the second
// one when the first has none. A function is called with (p1, p2) and its result
// stored in res; returns 0 when there is no function.
int call_binTM(lua_State* L, const TObject* p1, const TObject* p2, StkId res, int event) {
    const TObject* tm = luaT_gettmbyobj(L, p1, event);
    if (tm->tt == LUA_TNIL) tm = luaT_gettmbyobj(L, p2, event);
    if (tm->tt != LUA_TFUNCTION) return 0;
    // res is kept as an offset from the stack: the call may reallocate it.
    const std::ptrdiff_t res_offset = reinterpret_cast<char*>(res) - reinterpret_cast<char*>(L->stack);
    callTM(L, tm, p1, p2);
    StkId dst = reinterpret_cast<StkId>(reinterpret_cast<char*>(L->stack) + res_offset);
    setobj(dst, L->top);
    return 1;
}
REIMPL_REPLACE(0x1407c61b0, call_binTM);

// lvm.c call_orderTM: the order tag method `event` (TM_LT or TM_LE) when both
// operands have the same one. Returns -1 when there is no such pair, else the
// truth value of the result (0 or 1). A nil or false result gives 0.
int call_orderTM(lua_State* L, const TObject* p1, const TObject* p2, int event) {
    const TObject* tm1 = luaT_gettmbyobj(L, p1, event);
    if (tm1->tt == LUA_TNIL) return -1;  // no metamethod
    const TObject* tm2 = luaT_gettmbyobj(L, p2, event);
    if (luaO_rawequalObj(tm1, tm2) == 0) return -1;  // different metamethods
    callTM(L, tm1, p1, p2);
    const TObject* res = L->top;
    if (res->tt == LUA_TNIL) return 0;
    if (res->tt == LUA_TBOOLEAN && res->value.b == 0) return 0;  // l_isfalse
    return 1;
}
REIMPL_REPLACE(0x1407c6250, call_orderTM);

// lvm.c get_compTM: the comparison tag method `event` shared by two metatables.
// The original does not test mt1 for NULL before the lookup (see fasttm).
const TObject* get_compTM(lua_State* L, Table* mt1, Table* mt2, int event) {
    const TObject* tm1 = fasttm(L, mt1, event);
    if (tm1 == nullptr) return nullptr;  // no metamethod
    if (mt1 == mt2) return tm1;          // same metatables, same metamethods
    const TObject* tm2 = fasttm(L, mt2, event);
    if (tm2 == nullptr) return nullptr;
    if (luaO_rawequalObj(tm1, tm2) != 0) return tm1;  // same metamethods?
    return nullptr;
}
REIMPL_REPLACE(0x1407c6300, get_compTM);

// lvm.c Arith (Lua 5.0.2): ra = rb op rc for the five arithmetic events. If both
// operands are numbers (or strings that convert to numbers) the result is
// computed here, and the operation order is that of the original. Otherwise the
// tag method is tried (call_binTM), and then luaG_aritherror is raised. The
// "^" operator (TM_POW) is not computed: it calls the global function `__pow'
// (found in the globals table) with the two operands.
void Arith(lua_State* L, StkId ra, const TObject* rb, const TObject* rc, int op) {
    TObject tempb, tempc;
    const TObject* b = luaV_tonumber(rb, &tempb);
    const TObject* c = nullptr;
    if (b != nullptr) c = luaV_tonumber(rc, &tempc);
    if (c != nullptr) {
        switch (op) {
        case TM_ADD:
            setnvalue(ra, nvalue(c) + nvalue(b));
            break;
        case TM_SUB:
            setnvalue(ra, nvalue(b) - nvalue(c));
            break;
        case TM_MUL:
            setnvalue(ra, nvalue(c) * nvalue(b));
            break;
        case TM_DIV:
            setnvalue(ra, nvalue(b) / nvalue(c));
            break;
        case TM_POW: {
            const TObject* f = luaH_getstr(hvalue(gt(L)), G(L)->tmname[TM_POW]);
            StkId stack_before = L->stack;
            if (f->tt != LUA_TFUNCTION) luaG_runerror(L, "`__pow' (`^' operator) is not a function");  // "`__pow' (`^' operator) is not a function"
            callTM(L, f, b, c);
            // ra may have moved with the stack: the result goes to the same slot.
            char* moved = reinterpret_cast<char*>(ra) + (reinterpret_cast<char*>(L->stack) - reinterpret_cast<char*>(stack_before));
            setobj(reinterpret_cast<TObject*>(moved), L->top);
            break;
        }
        default:
            break;  // other events do nothing here
        }
        return;
    }
    if (call_binTM(L, rb, rc, ra, op) == 0) luaG_aritherror(L, rb, rc);
}
REIMPL_REPLACE(0x1407c5f30, Arith);

// lvm.c luaV_lessthan (Lua 5.0.2): l < r. Numbers and strings compare directly;
// other values use call_orderTM (TM_LT); with no result the error is raised.
int luaV_lessthan(lua_State* L, const TObject* l, const TObject* r) {
    if (l->tt == r->tt) {
        if (l->tt == LUA_TNUMBER) {
            // Written as the original does: l <= r and r != l (false for NaN).
            return (nvalue(l) <= nvalue(r) && nvalue(r) != nvalue(l)) ? 1 : 0;
        }
        if (l->tt == LUA_TSTRING) return l_strcmp(tsvalue(l), tsvalue(r)) < 0 ? 1 : 0;
        const int res = call_orderTM(L, l, r, TM_LT);
        if (res != -1) return res;
    }
    return luaG_ordererror(L, l, r);
}
REIMPL_REPLACE(0x1407c80a0, luaV_lessthan);

// lvm.c l_strcmp (Lua 5.0.2): compares two strings with strcoll, and after an
// embedded '\0' continues with the text behind it (so strings with zeros
// compare as sequences of C strings).
int l_strcmp(const TString* ls, const TString* rs) {
    const char* l = reinterpret_cast<const char*>(ls + 1);  // getstr
    std::size_t ll = ls->len;
    const char* r = reinterpret_cast<const char*>(rs + 1);
    std::size_t lr = rs->len;
    for (;;) {
        const int temp = reimpl::call<int>(kCStrcoll, l, r);
        if (temp != 0) return temp;
        // Strings are equal up to a '\0': the index of the first '\0' in both.
        std::size_t len = std::strlen(l);
        if (len == lr) return (len == ll) ? 0 : 1;  // r is finished
        if (len == ll) return -1;                   // l is finished, r is not
        // Both strings go on after the '\0'.
        ++len;
        l += len;
        ll -= len;
        r += len;
        lr -= len;
    }
}
REIMPL_REPLACE(0x1407c82c0, l_strcmp);

}  // namespace leaf
