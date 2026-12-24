// Lua 5.0.2 lparser.c, recovered from 0x1407c8440-0x1407c9c20 (lua_o): assignments,
// blocks, statement lists, matching tokens and function closing.
#include "leaf_api_lua_o.hpp"

#include "game/lua/lua_api.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_p/leaf_api_lua_p.hpp"
#include "lparser_o_common.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_bl/leaf_api_lua_bl.hpp"

namespace leaf {
namespace {

using namespace lparser_o;

// check_conflict (lparser.c): an assignment target that reads a local which an
// earlier target uses as its table or index is moved to a fresh register first.
void check_conflict(LexState* ls, LHS_assign* lh, expdesc* v) {
    FuncState* fs = ls->fs;
    const int extra = fs->freereg;  // eventual position to save the local
    bool conflict = false;
    for (; lh; lh = lh->prev) {
        if (lh->v.k == lua50::VINDEXED) {
            if (lh->v.info == v->info) {  // conflict in table?
                conflict = true;
                lh->v.info = extra;
            }
            if (lh->v.aux == v->info) {  // conflict in index?
                conflict = true;
                lh->v.aux = extra;
            }
        }
    }
    if (conflict) {
        luaK_codeABC(fs, OP_MOVE, fs->freereg, v->info, 0);  // make copy
        luaK_reserveregs(fs, 1);
    }
}

}  // namespace

// adjust_assign (lparser.c, 0x1407c8440): the values of an explist for nvars
// targets. A call supplies its own results (extra - 1 more registers are
// reserved first); other expressions are closed and missing values are nil.
void adjust_assign(LexState* ls, int nvars, int nexps, expdesc* e) {
    FuncState* fs = ls->fs;
    int extra = nvars - nexps;
    if (e->k == lua50::VCALL) {
        extra++;  // includes call itself
        if (extra > 0) {
            // The binary reserves extra-1 registers before it sets the call results.
            luaK_reserveregs(fs, extra - 1);
            luaK_setcallreturns(fs, e, extra);
        } else {
            luaK_setcallreturns(fs, e, 0);
        }
        return;
    }
    if (e->k != lua50::VVOID) luaK_exp2nextreg(fs, e);  // close last expression
    if (extra > 0) {
        const int reg = fs->freereg;
        luaK_reserveregs(fs, extra);
        luaK_nil(fs, reg, extra);
    }
}

// restassign (lparser.c, 0x1407c84f0): the rest of an assignment after the first
// target: `, suffixedexp restassign' or `= explist1'. lh is a LHS_assign chain
// (untyped here: the lua_p statement code declares it the same way).
void restassign(LexState* ls, void* lhp, int nvars) {
    LHS_assign* lh = static_cast<LHS_assign*>(lhp);
    // check_condition (vkisvar): VLOCAL..VINDEXED only.
    if (static_cast<unsigned>(lh->v.k) - 5u > 3u) luaX_syntaxerror(ls, kMsgSyntaxError);

    expdesc e;
    if (ls->t.token == ',') {  // restassign -> `,' suffixedexp restassign
        luaX_next(ls);
        LHS_assign nv;
        nv.prev = lh;
        suffixedexp(ls, &nv.v);
        if (nv.v.k == lua50::VLOCAL) check_conflict(ls, lh, &nv.v);
        restassign(ls, &nv, nvars + 1);
    } else {  // restassign -> `=' explist1
        if (ls->t.token == '=') {
            luaX_next(ls);
        } else {
            error_expected(ls, '=');
        }
        int nexps = 1;
        subexpr(ls, &e, -1);
        while (ls->t.token == ',') {
            luaX_next(ls);
            luaK_exp2nextreg(ls->fs, &e);
            subexpr(ls, &e, -1);
            nexps++;
        }
        if (nexps == nvars) {
            luaK_setcallreturns(ls->fs, &e, 1);  // close last expression
            luaK_storevar(ls->fs, &lh->v, &e);
            return;  // avoid default
        }
        adjust_assign(ls, nvars, nexps, &e);
        if (nexps > nvars) ls->fs->freereg -= nexps - nvars;  // remove extra values
    }
    FuncState* fs = ls->fs;
    init_exp(&e, lua50::VNONRELOC, fs->freereg - 1);  // default assignment
    luaK_storevar(fs, &lh->v, &e);
}

// block (lparser.c, 0x1407c8760): a block of statements in a new scope. The
// enterblock/leaveblock pair is inline in the original.
void block(LexState* ls) {
    FuncState* fs = ls->fs;
    BlockCnt bl;
    bl.previous = blockof(fs);
    bl.breaklist = NO_JUMP;
    bl.nactvar = fs->nactvar;
    bl.upval = 0;
    bl.isbreakable = 0;
    set_blockof(fs, &bl);
    statlist(ls);
    leaveblock(fs);
}

// statlist (lparser.c, 0x1407c8b70): statements until a block-follow token.
// The original counts syntax levels (limit 200) and clears freereg after each
// statement, and stops after the statement that reports itself as the last one.
void statlist(LexState* ls) {
    ls->nestlevel++;
    if (ls->nestlevel > 200) luaX_syntaxerror(ls, kMsgTooManyLevels);
    for (;;) {
        const int t = ls->t.token;
        if (t == TK_ELSE || t == TK_ELSEIF || t == TK_END || t == TK_UNTIL || t == TK_EOS) break;  // block_follow
        const int islast = statement(ls);
        if (ls->t.token == ';') luaX_next(ls);
        ls->fs->freereg = ls->fs->nactvar;
        if (islast != 0) break;
    }
    ls->nestlevel--;
}

// check_match (lparser.c, 0x1407c8a80): the token `what' must come next, else
// report it, naming the opening token `who' and its line when that line differs.
void check_match(LexState* ls, int what, int who, int where) {
    if (ls->t.token != what) {
        if (where == ls->linenumber) {
            error_expected(ls, what);
        } else {
            const char* who_s = luaX_token2str(ls, who);
            const char* what_s = luaX_token2str(ls, what);
            const char* msg =
                luaO_pushfstring(ls->L, kMsgExpectedClose, what_s, who_s, where);
            luaX_syntaxerror(ls, msg);
        }
        return;
    }
    luaX_next(ls);
}

// leaveblock (lparser.c, 0x1407c9c20): close the innermost block: remove its
// locals (end pc), emit OP_CLOSE when an upvalue was captured, and patch the
// breaks to the current pc.
void leaveblock(FuncState* fs) {
    BlockCnt* bl = blockof(fs);
    set_blockof(fs, bl->previous);
    // removevars(fs->ls, bl->nactvar), inline in the original.
    while (fs->nactvar > bl->nactvar) {
        const int old = fs->nactvar;
        fs->nactvar = old - 1;
        fs->f->locvars[fs->actvar[old - 1]].endpc = fs->pc;
    }
    if (bl->upval != 0) luaK_codeABC(fs, OP_CLOSE, bl->nactvar, 0, 0);
    fs->freereg = fs->nactvar;
    luaK_patchtohere(fs, bl->breaklist);
}

// close_func (lparser.c, 0x1407c8c20): finish the function being parsed: remove
// its locals, emit the final return, shrink every Proto vector to its used size
// (luaM_realloc to the exact count), and pop back to the enclosing function.
void close_func(LexState* ls) {
    FuncState* fs = ls->fs;
    Proto* f = fs->f;
    lua_State* L = ls->L;
    // removevars(ls, 0), inline in the original.
    while (fs->nactvar > 0) {
        const int old = fs->nactvar;
        fs->nactvar = old - 1;
        f->locvars[fs->actvar[old - 1]].endpc = fs->pc;
    }
    luaK_codeABC(fs, OP_RETURN, 0, 1, 0);
    f->code = static_cast<Instruction*>(
        luaM_realloc(L, f->code, static_cast<lua50::lu_mem>(f->sizecode) << 2, static_cast<lua50::lu_mem>(fs->pc) << 2));
    f->sizecode = fs->pc;
    f->lineinfo = static_cast<int*>(luaM_realloc(L, f->lineinfo, static_cast<lua50::lu_mem>(f->sizelineinfo) << 2,
                                                 static_cast<lua50::lu_mem>(fs->pc) << 2));
    f->sizelineinfo = fs->pc;
    f->k = static_cast<TObject*>(
        luaM_realloc(L, f->k, static_cast<lua50::lu_mem>(f->sizek) << 4, static_cast<lua50::lu_mem>(fs->nk) << 4));
    f->sizek = fs->nk;
    f->p = static_cast<Proto**>(
        luaM_realloc(L, f->p, static_cast<lua50::lu_mem>(f->sizep) << 3, static_cast<lua50::lu_mem>(fs->np) << 3));
    f->sizep = fs->np;
    f->locvars = static_cast<lua50::LocVar*>(luaM_realloc(L, f->locvars, static_cast<lua50::lu_mem>(f->sizelocvars) << 4,
                                                          static_cast<lua50::lu_mem>(fs->nlocvars) << 4));
    f->sizelocvars = fs->nlocvars;
    f->upvalues = static_cast<TString**>(luaM_realloc(L, f->upvalues, static_cast<lua50::lu_mem>(f->sizeupvalues) << 3,
                                                      static_cast<lua50::lu_mem>(f->nups) << 3));
    f->sizeupvalues = f->nups;
    ls->fs = fs->prev;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407c8440, leaf::adjust_assign);
REIMPL_REPLACE(0x1407c84f0, leaf::restassign);
REIMPL_REPLACE(0x1407c8760, leaf::block);
REIMPL_REPLACE(0x1407c8a80, leaf::check_match);
REIMPL_REPLACE(0x1407c8b70, leaf::statlist);
REIMPL_REPLACE(0x1407c8c20, leaf::close_func);
REIMPL_REPLACE(0x1407c9c20, leaf::leaveblock);
