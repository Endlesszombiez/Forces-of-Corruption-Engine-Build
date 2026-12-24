// Lua 5.0.2 lparser.c, recovered from 0x1407c8da0-0x1407c9a20 (lua_o): table
// constructors, function bodies, call arguments, numeric and generic for loops,
// and function statements. Expression parsing and the other lua_p functions
// (subexpr, parlist, field, recfield, new_localvar, singlevaraux, suffixedexp)
// are called through their leaf entry points in leaf_api_lua_p.hpp.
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

// checknext (lparser.c): the token must be c; it is skipped.
void checknext(LexState* ls, int c) {
    if (ls->t.token == c) {
        luaX_next(ls);
    } else {
        error_expected(ls, c);
    }
}

// enterblock (lparser.c): push a block with no pending breaks.
void enterblock(FuncState* fs, BlockCnt* bl, int isbreakable) {
    bl->breaklist = NO_JUMP;
    bl->isbreakable = isbreakable;
    bl->nactvar = fs->nactvar;
    bl->upval = 0;
    bl->previous = blockof(fs);
    set_blockof(fs, bl);
}

}  // namespace

// constructor (lparser.c, 0x1407c8da0): `{' fields `}', the table is built by
// OP_NEWTABLE and filled by OP_SETLIST batches of LFIELDS_PER_FLUSH (32 here).
void constructor(LexState* ls, expdesc* t) {
    FuncState* fs = ls->fs;
    const int line = ls->linenumber;
    const int pc = luaK_codeABC(fs, OP_NEWTABLE, 0, 0, 0);
    ConsControl cc{};
    cc.t = t;
    init_exp(t, lua50::VRELOCABLE, pc);
    cc.v.k = lua50::VVOID;  // no item yet
    cc.v.info = 0;
    cc.v.t = NO_JUMP;
    cc.v.f = NO_JUMP;
    cc.nh = 0;
    cc.na = 0;
    cc.tostore = 0;
    luaK_exp2nextreg(fs, t);  // fix it at stack top (for gc)
    checknext(ls, '{');
    for (;;) {
        if (ls->t.token == ';') luaX_next(ls);  // a leftover separator is skipped
        if (ls->t.token == '}') break;
        // closelistfield, inline in the original: close the pending list item.
        if (cc.v.k != lua50::VVOID) {
            luaK_exp2nextreg(fs, &cc.v);
            cc.v.k = lua50::VVOID;
            if (cc.tostore == 0x20) {  // flush a full batch
                luaK_codeABx(fs, OP_SETLIST, t->info, cc.na - 1);
                cc.tostore = 0;
                fs->freereg = t->info + 1;
            }
        }
        // field, inline: `[' or `NAME =' is a record field, anything else a list item.
        bool record = ls->t.token == '[';
        if (!record && ls->t.token == TK_NAME) {
            // luaX_lookahead: the token after the name decides.
            const int la = static_cast<int>(leaf::llex(ls, &ls->lookahead.seminfo));
            ls->lookahead.token = la;
            record = la == '=';
        }
        if (record) {
            recfield(ls, &cc);
        } else {  // listfield
            subexpr(ls, &cc.v, -1);
            luaX_checklimit(ls, cc.na, 0x3ffff, kMsgItemsInConstructor);
            cc.na++;
            cc.tostore++;
        }
        if (ls->t.token == ',') {
            luaX_next(ls);
        } else {
            if (ls->t.token != ';') break;
            luaX_next(ls);
        }
    }
    check_match(ls, '}', '{', line);
    if (cc.tostore != 0) {
        int op = OP_SETLIST;
        if (cc.v.k == lua50::VCALL) {  // the last item is a call: all its results
            luaK_setcallreturns(fs, &cc.v, -1);
            op = OP_SETLISTO;
        } else if (cc.v.k != lua50::VVOID) {
            luaK_exp2nextreg(fs, &cc.v);
        }
        luaK_codeABx(fs, op, t->info, cc.na - 1);
        fs->freereg = t->info + 1;
    }
    // The size hints of the OP_NEWTABLE instruction: B = encoded array size,
    // C = ceil(log2(record count)) + 1. Both fields are written in place.
    Instruction* code = fs->f->code;
    code[pc] = (code[pc] & 0xff007fffu) |
               ((static_cast<Instruction>(Lua_Encode_Size_Byte(static_cast<std::uint32_t>(cc.na))) & 0x1ffu) << 15);
    code[pc] = (code[pc] & 0xffff803fu) |
               ((static_cast<Instruction>(luaO_ceillog2(static_cast<std::uint32_t>(cc.nh)) + 1) & 0x1ffu) << 6);
}

// body (lparser.c, 0x1407c87b0): parameters, chunk and END of a function; leaves
// the new function as a closure constant of the enclosing one in e.
void body(LexState* ls, expdesc* e, int needself, int line) {
    lua_State* L = ls->L;
    // open_func, inline in the original.
    FuncState new_fs{};
    Proto* f = luaF_newproto(L, -1);  // Petroglyph: index -1 (not registered)
    new_fs.f = f;
    new_fs.prev = ls->fs;
    new_fs.ls = ls;
    new_fs.L = L;
    ls->fs = &new_fs;
    new_fs.pc = 0;
    new_fs.lasttarget = 0;
    new_fs.jpc = NO_JUMP;
    new_fs.freereg = 0;
    new_fs.nk = 0;
    new_fs.np = 0;
    new_fs.nlocvars = 0;
    new_fs.nactvar = 0;
    new_fs.bl = nullptr;
    f->source = ls->source;
    f->maxstacksize = 2;  // registers 0 and 1 are always valid
    new_fs.h = luaH_new(L, 0, 0);
    f->lineDefined = line;

    checknext(ls, '(');
    if (needself) {
        TString* name = luaS_newlstr(L, kMsgSelf, 4);
        new_localvar(ls, name, 0);
        // adjustlocalvars(ls, 1), inline.
        const int idx = new_fs.nactvar;
        new_fs.nactvar = idx + 1;
        f->locvars[new_fs.actvar[idx]].startpc = new_fs.pc;
    }
    parlist(ls);
    checknext(ls, ')');
    statlist(ls);  // chunk
    check_match(ls, TK_END, TK_FUNCTION, line);
    close_func(ls);

    // codeclosure, inline in the original: the function is a constant of the
    // enclosing one and is created by OP_CLOSURE; its upvalues are then loaded.
    FuncState* parent = ls->fs;
    Proto* pf = parent->f;
    const int np = parent->np;
    if (pf->sizep < np + 1) {
        pf->p = static_cast<Proto**>(
            luaM_growaux_(L, pf->p, &pf->sizep, 8, 0x3ffff, kMsgConstantOverflow));
    }
    pf->p[np] = f;
    parent->np = np + 1;
    const int pc = luaK_codeABx(parent, OP_CLOSURE, 0, np);
    init_exp(e, lua50::VRELOCABLE, pc);
    for (int i = 0; i < f->nups; i++) {
        const expdesc* up = &new_fs.upvalues[i];
        luaK_codeABC(parent, up->k == lua50::VLOCAL ? OP_MOVE : OP_GETUPVAL, 0, up->info, 0);
    }
}

// forbody (lparser.c, 0x1407c90d0): the DO block of a for loop. The caller emitted
// the loop prologue (FORPREP as SUB and a jump, or TFORPREP), which is patched
// to the body start; the loop instruction jumps back to the body.
void forbody(LexState* ls, int base, int line, int nvars, int isnum) {
    FuncState* fs = ls->fs;
    fs->nactvar += nvars;  // adjustlocalvars(ls, nvars)
    for (int i = nvars; i != 0; i--) {
        fs->f->locvars[fs->actvar[fs->nactvar - i]].startpc = fs->pc;
    }
    checknext(ls, TK_DO);
    BlockCnt loopbl;
    enterblock(fs, &loopbl, 1);  // loop block: breaks are allowed
    const int label = luaK_getlabel(fs);
    BlockCnt scopebl;
    enterblock(fs, &scopebl, 0);  // scope for the declared variables
    statlist(ls);
    leaveblock(fs);
    luaK_patchtohere(fs, label - 1);  // the prologue jump before the body
    int endfor;
    if (isnum == 0) {
        luaK_codeABC(fs, OP_TFORLOOP, base, 0, nvars - 3);
        luaK_fixline(fs, line);
        endfor = luaK_jump(fs);
    } else {
        endfor = luaK_codeABx(fs, OP_FORLOOP, base, NO_JUMP_BX);
        luaK_fixline(fs, line);
    }
    luaK_patchlist(fs, endfor, label);
    leaveblock(fs);
}

// forlist (lparser.c, 0x1407c92c0): `for' NAME {`,' NAME} in explist1 forbody.
// The generator and state are two hidden locals ahead of the declared names.
void forlist(LexState* ls, TString* indexname) {
    FuncState* fs = ls->fs;
    lua_State* L = ls->L;
    const int base = fs->freereg;
    new_localvar(ls, luaS_newlstr(L, kMsgForGenerator, 15), 0);
    new_localvar(ls, luaS_newlstr(L, kMsgForState, 11), 1);
    new_localvar(ls, indexname, 2);
    int nvars = 3;
    while (ls->t.token == ',') {
        luaX_next(ls);
        if (ls->t.token != TK_NAME) luaX_syntaxerror(ls, kMsgNameExpected);
        TString* name = ls->t.seminfo.ts;
        luaX_next(ls);
        new_localvar(ls, name, nvars);
        nvars++;
    }
    checknext(ls, TK_IN);
    const int line = ls->linenumber;
    expdesc e;
    int nexps = 1;
    subexpr(ls, &e, -1);
    while (ls->t.token == ',') {
        luaX_next(ls);
        luaK_exp2nextreg(fs, &e);
        subexpr(ls, &e, -1);
        nexps++;
    }
    adjust_assign(ls, nvars, nexps, &e);
    luaK_checkstack(fs, 3);  // extra space to call generator
    luaK_codeABx(fs, OP_TFORPREP, base, NO_JUMP_BX);
    forbody(ls, base, line, nvars, 0);
}

// fornum (lparser.c, 0x1407c95a0): `for' NAME `=' exp1 `,' exp1 [`,' exp1] forbody.
// The loop variables are the name, the limit and the step; a missing step is the
// constant 1.0.
void fornum(LexState* ls, TString* varname, int line) {
    FuncState* fs = ls->fs;
    lua_State* L = ls->L;
    const int base = fs->freereg;
    new_localvar(ls, varname, 0);
    new_localvar(ls, luaS_newlstr(L, kMsgForLimit, 11), 1);
    new_localvar(ls, luaS_newlstr(L, kMsgForStep, 10), 2);
    checknext(ls, '=');
    expdesc e;
    subexpr(ls, &e, -1);  // initial value
    luaK_exp2nextreg(fs, &e);
    checknext(ls, ',');
    subexpr(ls, &e, -1);  // limit
    luaK_exp2nextreg(fs, &e);
    if (ls->t.token == ',') {
        luaX_next(ls);
        subexpr(ls, &e, -1);  // optional step
        luaK_exp2nextreg(fs, &e);
    } else {  // default step = 1
        const int k = luaK_numberK(fs, 1.0);
        luaK_codeABx(fs, OP_LOADK, fs->freereg, k);
        luaK_reserveregs(fs, 1);
    }
    // FORPREP is emitted as SUB (initial value minus step) and a jump to the test.
    const int b = fs->freereg - 3;
    luaK_codeABC(fs, OP_SUB, b, b, fs->freereg - 1);
    luaK_jump(fs);
    forbody(ls, base, line, 3, 1);
}

// funcargs (lparser.c, 0x1407c9800): the arguments of a call, `(...)', a table
// constructor or a string literal; f is turned into the call expression.
void funcargs(LexState* ls, expdesc* f) {
    FuncState* fs = ls->fs;
    expdesc args;
    const int line = ls->linenumber;
    switch (ls->t.token) {
        case '(': {  // funcargs -> `(' [ explist1 ] `)'
            if (line != ls->lastline) luaX_syntaxerror(ls, kMsgAmbiguous);
            luaX_next(ls);
            if (ls->t.token == ')') {  // argument list is empty
                args.k = lua50::VVOID;
            } else {
                subexpr(ls, &args, -1);
                while (ls->t.token == ',') {
                    luaX_next(ls);
                    luaK_exp2nextreg(fs, &args);
                    subexpr(ls, &args, -1);
                }
                luaK_setcallreturns(fs, &args, -1);  // luaK_setmultret
            }
            check_match(ls, ')', '(', line);
            break;
        }
        case '{':  // funcargs -> constructor
            constructor(ls, &args);
            break;
        case TK_STRING: {  // funcargs -> STRING
            const int info = luaK_stringK(fs, ls->t.seminfo.ts);
            init_exp(&args, lua50::VK, info);
            luaX_next(ls);  // must use `seminfo' before `next'
            break;
        }
        default:
            luaX_syntaxerror(ls, kMsgFuncArgs);
            return;
    }
    const int base = f->info;  // base register for the call
    // B of OP_CALL is nparams + 1, or 0 when the last argument is a call (open call).
    int b = 0;
    if (args.k != lua50::VCALL) {
        if (args.k != lua50::VVOID) luaK_exp2nextreg(fs, &args);  // close last argument
        b = fs->freereg - base;
    }
    init_exp(f, lua50::VCALL, luaK_codeABC(fs, OP_CALL, base, b, 2));
    luaK_fixline(fs, line);
    fs->freereg = base + 1;  // call removes the function and arguments and leaves one result
}

// funcstat (lparser.c, 0x1407c9a20): `function' funcname body, with the name
// resolved as a variable followed by `.' fields and an optional `:' field.
void funcstat(LexState* ls, int line) {
    expdesc v;
    expdesc b;
    luaX_next(ls);  // skip FUNCTION
    if (ls->t.token != TK_NAME) luaX_syntaxerror(ls, kMsgNameExpected);
    TString* name = ls->t.seminfo.ts;
    luaX_next(ls);
    singlevaraux(ls->fs, name, &v, 1);
    while (ls->t.token == '.') {
        luaK_exp2anyreg(ls->fs, &v);
        luaX_next(ls);
        if (ls->t.token != TK_NAME) luaX_syntaxerror(ls, kMsgNameExpected);
        TString* key = ls->t.seminfo.ts;
        luaX_next(ls);
        expdesc k;
        init_exp(&k, lua50::VK, luaK_stringK(ls->fs, key));
        luaK_indexed(ls->fs, &v, &k);
    }
    const bool needself = ls->t.token == ':';
    if (needself) field(ls, &v);
    body(ls, &b, needself, line);
    luaK_storevar(ls->fs, &v, &b);
    luaK_fixline(ls->fs, line);  // definition "happens" in the first line
}

}  // namespace leaf

REIMPL_REPLACE(0x1407c8da0, leaf::constructor);
REIMPL_REPLACE(0x1407c87b0, leaf::body);
REIMPL_REPLACE(0x1407c90d0, leaf::forbody);
REIMPL_REPLACE(0x1407c92c0, leaf::forlist);
REIMPL_REPLACE(0x1407c95a0, leaf::fornum);
REIMPL_REPLACE(0x1407c9800, leaf::funcargs);
REIMPL_REPLACE(0x1407c9a20, leaf::funcstat);
