// Lua 5.0.2 lparser.c, second part, recovered from 0x1407c9cc0-0x1407cbd50 (lua_p):
// localstat, field, yindex, luaY_parser, new_localvar, parlist, suffixedexp, recfield,
// singlevaraux, str_checkname, subexpr, test_then_block, whilestat.
// statement (0x1407cac20, 536 instructions) is not recovered here.
//
// Token numbers are the ones llex_h.cpp uses: reserved words 257..277, TK_NAME 0x116,
// TK_CONCAT 0x117, TK_DOTS 0x118, TK_EQ 0x119, TK_GE 0x11a, TK_LE 0x11b, TK_NE 0x11c,
// TK_NUMBER 0x11d, TK_STRING 0x11e, TK_EOS 0x11f. The original compares "..." with
// 0x118 in parlist and the binary operators with the codes listed in getbinopr.
//
// Routines of the first part (lua_o) and the statement group are called through their
// leaf:: entry points or, when not recovered, by address: llex 0x1407be0c0, statement
// 0x1407cac20, luaK_exp2val 0x1407cc870, luaK_prefix 0x1407cd420, luaK_infix 0x1407ccad0,
// luaK_posfix 0x1407cd100.
#include "leaf_api_lua_p.hpp"

#include "game/lua/lua_api.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_o/leaf_api_lua_o.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_x/leaf_api_lua_x.hpp"
#include "game/lua/lua_k/leaf_api_lua_k.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"
#include "game/lua/lua_h/leaf_api_lua_h.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_bl/leaf_api_lua_bl.hpp"

namespace leaf {
namespace {

using lua50::expdesc;
using lua50::FuncState;
using lua50::Instruction;
using lua50::LexState;
using lua50::Mbuffer;
using lua50::Proto;
using lua50::TString;
using lua50::ZIO;
using lua50::lua_State;

constexpr int TK_AND = 0x101;
constexpr int TK_ELSE = 0x104;
constexpr int TK_ELSEIF = 0x105;
constexpr int TK_END = 0x106;
constexpr int TK_FALSE = 0x107;
constexpr int TK_FUNCTION = 0x109;
constexpr int TK_NIL = 0x10d;
constexpr int TK_NOT = 0x10e;
constexpr int TK_OR = 0x10f;
constexpr int TK_TRUE = 0x113;
constexpr int TK_THEN = 0x112;
constexpr int TK_DO = 0x103;
constexpr int TK_UNTIL = 0x114;
constexpr int TK_WHILE = 0x115;
constexpr int TK_NAME = 0x116;
constexpr int TK_CONCAT = 0x117;
constexpr int TK_DOTS = 0x118;
constexpr int TK_EQ = 0x119;
constexpr int TK_GE = 0x11a;
constexpr int TK_LE = 0x11b;
constexpr int TK_NE = 0x11c;
constexpr int TK_NUMBER = 0x11d;
constexpr int TK_STRING = 0x11e;
constexpr int TK_EOS = 0x11f;

constexpr int NO_JUMP = -1;
constexpr int NO_REG = 0xff;
constexpr int MAX_INT = 0x7ffffffd;  // llimits.h: INT_MAX - 2, the limit used for checklimit and growaux
constexpr int UNARY_PRIORITY = 8;
constexpr int NOBINOPR = 14;
constexpr int OP_SETTABLE = 9;
constexpr int MAXSTATEMENTDEPTH = 200;  // enterlevel: "too many syntax levels" above this

// Strings in the image's .rdata (and the luaM_growaux errormsg slot at 0x1407ff8a8).
constexpr const char* kNameExpected = "<name> expected";      // "<name> expected"
constexpr const char* kExpectedFmt = "`%s' expected";       // "`%s' expected"
constexpr const char* kLocalVariables = "local variables";    // "local variables"
constexpr const char* kParameters = "parameters";        // "parameters"
constexpr const char* kArg = "arg";               // "arg"
constexpr const char* kNameOrDots = "<name> or `...' expected";        // "<name> or `...' expected"
constexpr const char* kUnexpectedSymbol = "unexpected symbol";  // "unexpected symbol"
constexpr const char* kItemsInConstructor = "items in a constructor";  // "items in a constructor"
constexpr const char* kUpvalues = "upvalues";          // "upvalues"
constexpr const char* kTooManySyntaxLevels = "too many syntax levels";  // "too many syntax levels"
constexpr const char* kWhileTooComplex = "`while' condition too complex";   // "`while' condition too complex"
constexpr const char* kEofExpected = "<eof> expected";       // "<eof> expected"
// luaM_growaux errormsg as the original passes it: the address itself (no string
// is read; the image has zero bytes there, and the overflow path never runs).
constexpr const char* kGrowErrMsg = "";


// expdesc kinds (lparser.h): VK 4, VLOCAL 5, VUPVAL 6, VGLOBAL 7, VCALL 12.

// Priorities of the binary operators (the table at 0x1408fdb40): left, right.
struct Priority {
    int left;
    int right;
};
constexpr Priority kPriority[15] = {{6, 6}, {6, 6}, {7, 7}, {7, 7}, {10, 9}, {5, 4}, {3, 3}, {3, 3},
                                    {3, 3}, {3, 3}, {3, 3}, {3, 3}, {2, 2}, {1, 1}, {0, 0}};

// lparser.c BlockCnt. lua50.hpp only forward-declares it, so the layout lives here.
struct BlockCntLayout {
    BlockCntLayout* previous;
    int breaklist;
    int nactvar;
    int upval;
    int isloop;
};
static_assert(offsetof(BlockCntLayout, nactvar) == 0xc && offsetof(BlockCntLayout, upval) == 0x10 &&
              offsetof(BlockCntLayout, isloop) == 0x14);

inline lua50::BlockCnt* as_bl(BlockCntLayout* b) { return reinterpret_cast<lua50::BlockCnt*>(b); }
inline BlockCntLayout* as_layout(lua50::BlockCnt* b) { return reinterpret_cast<BlockCntLayout*>(b); }

// llex.c's luaX_next (inlined in every parser function of the original): read the
// next token, or use the lookahead token when there is one.
void luaX_next(LexState* ls) {
    ls->lastline = ls->linenumber;
    if (ls->lookahead.token != TK_EOS) {
        ls->t = ls->lookahead;
        ls->lookahead.token = TK_EOS;
    } else {
        ls->t.token = static_cast<int>(leaf::llex(ls, &ls->t.seminfo));  // llex
    }
}

// error_expected: "`%s' expected" with the token's text.
void error_expected(LexState* ls, int token) {
    const char* text = leaf::luaX_token2str(ls, token);
    leaf::luaX_syntaxerror(ls, leaf::luaO_pushfstring(ls->L, kExpectedFmt, text));
}

// check + luaX_next (checknext).
void checknext(LexState* ls, int c) {
    if (ls->t.token != c) error_expected(ls, c);
    luaX_next(ls);
}

void enterlevel(LexState* ls) {
    ls->nestlevel++;
    if (ls->nestlevel > MAXSTATEMENTDEPTH) leaf::luaX_syntaxerror(ls, kTooManySyntaxLevels);
}

void leavelevel(LexState* ls) { ls->nestlevel--; }

bool block_follow(int tok) {
    return tok == TK_ELSE || tok == TK_ELSEIF || tok == TK_END || tok == TK_UNTIL || tok == TK_EOS;
}

// adjustlocalvars: the last nvars declared locals become active; their startpc is the
// current pc.
void adjustlocalvars(FuncState* fs, int nvars) {
    fs->nactvar += nvars;
    for (; nvars != 0; nvars--) {
        fs->f->locvars[fs->actvar[fs->nactvar - nvars]].startpc = fs->pc;
    }
}

void enterblock(FuncState* fs, BlockCntLayout* bl, int isloop) {
    bl->previous = as_layout(fs->bl);
    bl->breaklist = NO_JUMP;
    bl->nactvar = fs->nactvar;
    bl->upval = 0;
    bl->isloop = isloop;
    fs->bl = as_bl(bl);
}

// markupval: the innermost block that starts at or before `level` captures an upvalue.
void markupval(FuncState* fs, int level) {
    BlockCntLayout* bl = as_layout(fs->bl);
    while (bl != nullptr) {
        if (bl->nactvar <= level) {
            bl->upval = 1;
            return;
        }
        bl = bl->previous;
    }
}

// adjust_assign (lparser.c, inlined into localstat in the original).
void assign_adjust(FuncState* fs, int nvars, int nexps, expdesc* e) {
    int extra = nvars - nexps;
    if (e->k == lua50::VCALL) {
        if (extra + 1 < 1) {
            leaf::luaK_setcallreturns(fs, e, 0);
        } else {
            leaf::luaK_reserveregs(fs, extra);
            leaf::luaK_setcallreturns(fs, e, extra + 1);
        }
    } else {
        if (e->k != lua50::VVOID) leaf::luaK_exp2nextreg(fs, e);
        if (extra > 0) {
            int reg = fs->freereg;
            leaf::luaK_reserveregs(fs, extra);
            leaf::luaK_nil(fs, reg, extra);
        }
    }
}

int getbinopr(int tok) {
    switch (tok) {
        case '+': return 0;
        case '-': return 1;
        case '*': return 2;
        case '/': return 3;
        case '^': return 4;
        case TK_CONCAT: return 5;
        case TK_NE: return 6;
        case TK_EQ: return 7;
        case '<': return 8;
        case TK_LE: return 9;
        case '>': return 10;
        case TK_GE: return 11;
        case TK_AND: return 12;
        case TK_OR: return 13;
        default: return NOBINOPR;
    }
}

// simpleexp (inlined into subexpr in the original).
void simpleexp(LexState* ls, expdesc* v) {
    FuncState* fs = ls->fs;
    switch (ls->t.token) {
        case '{':
            leaf::constructor(ls, v);
            return;
        case TK_FUNCTION:
            luaX_next(ls);
            leaf::body(ls, v, 0, ls->linenumber);
            return;
        case TK_FALSE:
            v->k = lua50::VFALSE;
            break;
        case TK_NIL:
            v->k = lua50::VNIL;
            break;
        case TK_TRUE:
            v->k = lua50::VTRUE;
            break;
        case TK_NUMBER:
            v->k = lua50::VK;
            v->info = leaf::luaK_numberK(fs, ls->t.seminfo.r);
            break;
        case TK_STRING:
            v->k = lua50::VK;
            v->info = leaf::luaK_stringK(fs, ls->t.seminfo.ts);
            break;
        default:
            suffixedexp(ls, v);
            return;
    }
    v->t = NO_JUMP;
    v->f = NO_JUMP;
    luaX_next(ls);
}

}  // namespace

// localstat -> LOCAL NAME {',' NAME} ['=' explist1]
void localstat(LexState* ls) {
    FuncState* fs = ls->fs;
    int nvars = 0;
    for (;;) {
        TString* name = str_checkname(ls);
        new_localvar(ls, name, nvars);
        nvars++;
        if (ls->t.token != ',') break;
        luaX_next(ls);
    }
    expdesc e;
    int nexps;
    if (ls->t.token == '=') {
        luaX_next(ls);
        nexps = 1;  // explist1
        subexpr(ls, &e, -1);
        while (ls->t.token == ',') {
            luaX_next(ls);
            leaf::luaK_exp2nextreg(fs, &e);
            subexpr(ls, &e, -1);
            nexps++;
        }
    } else {
        e.k = lua50::VVOID;
        nexps = 0;
    }
    assign_adjust(fs, nvars, nexps, &e);
    adjustlocalvars(fs, nvars);
}

// field -> ('.' | ':') NAME, for a '.' selector.
void field(LexState* ls, expdesc* v) {
    FuncState* fs = ls->fs;
    leaf::luaK_exp2anyreg(fs, v);
    luaX_next(ls);  // skip the dot
    TString* name = str_checkname(ls);
    expdesc key;
    key.k = lua50::VK;
    key.info = leaf::luaK_stringK(fs, name);
    key.t = NO_JUMP;
    key.f = NO_JUMP;
    leaf::luaK_indexed(fs, v, &key);
}

// yindex -> '[' expr ']'
void yindex(LexState* ls, expdesc* v) {
    luaX_next(ls);  // skip '['
    subexpr(ls, v, -1);
    leaf::luaK_exp2val(ls->fs, v);  // luaK_exp2val
    checknext(ls, ']');
}

// luaY_parser: parse one chunk (source name z->name) and return its Proto.
lua50::Proto* luaY_parser(lua_State* L, ZIO* z, Mbuffer* buff) {
    LexState lex;
    FuncState fs;
    lex.nestlevel = 0;
    lex.buff = buff;
    TString* source = leaf::luaS_newlstr(L, z->name, std::strlen(z->name));
    leaf::luaX_setinput(L, &lex, z, source);

    Proto* f = leaf::luaF_newproto(lex.L, -1);
    // open_func
    fs.f = f;
    fs.prev = lex.fs;
    fs.ls = &lex;
    fs.L = lex.L;
    fs.pc = 0;
    fs.lasttarget = 0;
    fs.jpc = NO_JUMP;
    fs.freereg = 0;
    fs.nk = 0;
    fs.np = 0;
    fs.nlocvars = 0;
    fs.nactvar = 0;
    fs.bl = nullptr;
    lex.fs = &fs;
    fs.h = leaf::luaH_new(lex.L, 0, 0);
    f->source = lex.source;
    f->maxstacksize = 2;  // registers 0 and 1 are always valid

    luaX_next(&lex);
    // chunk
    int islast = 0;
    enterlevel(&lex);
    while (!islast && !block_follow(lex.t.token)) {
        islast = static_cast<int>(leaf::statement(&lex));  // statement
        if (lex.t.token == ';') luaX_next(&lex);
        fs.freereg = fs.nactvar;
    }
    leavelevel(&lex);
    if (lex.t.token != TK_EOS) leaf::luaX_syntaxerror(&lex, kEofExpected);
    leaf::close_func(&lex);
    return f;
}

// new_localvar: declare local `name` as the (nactvar + n)'th active variable slot.
void new_localvar(LexState* ls, TString* name, int n) {
    FuncState* fs = ls->fs;
    leaf::luaX_checklimit(ls, fs->nactvar + n + 1, lua50::MAXVARS, kLocalVariables);
    Proto* f = fs->f;
    if (fs->nlocvars + 1 > f->sizelocvars) {
        f->locvars = static_cast<lua50::LocVar*>(leaf::luaM_growaux_(
            ls->L, f->locvars, &f->sizelocvars, static_cast<int>(sizeof(lua50::LocVar)), MAX_INT,
            kGrowErrMsg));
    }
    f->locvars[fs->nlocvars].varname = name;
    fs->actvar[fs->nactvar + n] = fs->nlocvars;
    fs->nlocvars++;
}

// parlist -> [ param { ',' param } ]; param -> NAME | '...'
void parlist(LexState* ls) {
    FuncState* fs = ls->fs;
    Proto* f = fs->f;
    int nparams = 0;
    bool is_vararg = false;
    if (ls->t.token != ')') {
        for (;;) {
            if (ls->t.token == TK_NAME) {
                TString* name = ls->t.seminfo.ts;
                luaX_next(ls);
                new_localvar(ls, name, nparams);
                nparams++;
            } else {
                if (ls->t.token == TK_DOTS) {
                    is_vararg = true;
                    luaX_next(ls);
                    break;
                }
                leaf::luaX_syntaxerror(ls, kNameOrDots);
            }
            if (ls->t.token != ',') break;
            luaX_next(ls);
        }
    }
    adjustlocalvars(fs, nparams);
    leaf::luaX_checklimit(ls, fs->nactvar, 100, kParameters);
    f->numparams = static_cast<lua50::lu_byte>(fs->nactvar);
    f->is_vararg = static_cast<lua50::lu_byte>(is_vararg ? 1 : 0);
    if (is_vararg) {
        TString* arg = leaf::luaS_newlstr(ls->L, kArg, 3);
        new_localvar(ls, arg, 0);
        adjustlocalvars(fs, 1);
    }
    leaf::luaK_reserveregs(fs, fs->nactvar);
}

// suffixedexp -> primaryexp { '.' NAME | '[' exp ']' | ':' NAME funcargs | funcargs }
void suffixedexp(LexState* ls, expdesc* v) {
    FuncState* fs = ls->fs;
    if (ls->t.token == '(') {
        int line = ls->linenumber;
        luaX_next(ls);
        subexpr(ls, v, -1);
        leaf::check_match(ls, 0x29, 0x28, line);  // ')' closes the '(' opened at line
        leaf::luaK_dischargevars(fs, v);
    } else if (ls->t.token == TK_NAME) {
        TString* name = str_checkname(ls);
        singlevaraux(fs, name, v, 1);
    } else {
        leaf::luaX_syntaxerror(ls, kUnexpectedSymbol);
    }
    for (;;) {
        switch (ls->t.token) {
            case '.':
                field(ls, v);
                break;
            case '[': {
                expdesc key;
                leaf::luaK_exp2anyreg(fs, v);
                yindex(ls, &key);
                leaf::luaK_indexed(fs, v, &key);
                break;
            }
            case ':': {
                expdesc key;
                luaX_next(ls);
                TString* name = str_checkname(ls);
                key.k = lua50::VK;
                key.info = leaf::luaK_stringK(fs, name);
                key.t = NO_JUMP;
                key.f = NO_JUMP;
                leaf::luaK_self(fs, v, &key);
                leaf::funcargs(ls, v);
                break;
            }
            case '(':
            case TK_STRING:
            case '{':
                leaf::luaK_exp2nextreg(fs, v);
                leaf::funcargs(ls, v);
                break;
            default:
                return;
        }
    }
}

// recfield -> (NAME | '[' exp1 ']') = exp1
void recfield(LexState* ls, ConsControl* cc) {
    FuncState* fs = ls->fs;
    int reg = fs->freereg;
    expdesc key;
    expdesc val;
    if (ls->t.token == TK_NAME) {
        leaf::luaX_checklimit(ls, cc->nh, MAX_INT, kItemsInConstructor);
        cc->nh++;
        TString* name = str_checkname(ls);
        key.k = lua50::VK;
        key.info = leaf::luaK_stringK(fs, name);
        key.t = NO_JUMP;
        key.f = NO_JUMP;
    } else {
        yindex(ls, &key);
    }
    checknext(ls, '=');
    leaf::luaK_exp2RK(fs, &key);  // result not used by the original
    subexpr(ls, &val, -1);
    int rkval = leaf::luaK_exp2RK(fs, &val);
    int rkkey = leaf::luaK_exp2RK(fs, &key);
    leaf::luaK_codeABC(fs, OP_SETTABLE, cc->t->info, rkkey, rkval);
    fs->freereg = reg;
}

// singlevaraux: resolve n as a local, an upvalue (creating it in each enclosing
// function as needed) or a global, leaving the result in var. base is 1 for the
// outermost call.
void singlevaraux(FuncState* fs, TString* n, expdesc* var, int base) {
    if (fs == nullptr) {
        var->t = NO_JUMP;
        var->f = NO_JUMP;
        var->k = lua50::VGLOBAL;
        var->info = NO_REG;
        return;
    }
    for (int level = fs->nactvar - 1; level >= 0; level--) {
        if (n == fs->f->locvars[fs->actvar[level]].varname) {
            var->t = NO_JUMP;
            var->f = NO_JUMP;
            var->k = lua50::VLOCAL;
            var->info = level;
            if (base != 0) return;
            markupval(fs, level);
            return;
        }
    }
    singlevaraux(fs->prev, n, var, 0);
    if (var->k == lua50::VGLOBAL) {
        if (base != 0) var->info = leaf::luaK_stringK(fs, n);
        return;
    }
    // Upvalue: reuse an existing one with the same kind and index, otherwise add one.
    Proto* f = fs->f;
    int nups = f->nups;
    int idx = 0;
    while (idx < nups && !(fs->upvalues[idx].k == var->k && fs->upvalues[idx].info == var->info)) idx++;
    if (idx == nups) {
        leaf::luaX_checklimit(fs->ls, nups + 1, lua50::MAXUPVALUES, kUpvalues);
        if (f->sizeupvalues < nups + 1) {
            f->upvalues = static_cast<TString**>(leaf::luaM_growaux_(
                fs->L, f->upvalues, &f->sizeupvalues, static_cast<int>(sizeof(TString*)), MAX_INT,
                kGrowErrMsg));
        }
        f->upvalues[nups] = n;
        fs->upvalues[nups] = *var;
        f->nups = static_cast<lua50::lu_byte>(nups + 1);
    }
    var->info = idx;
    var->k = lua50::VUPVAL;
}

// str_checkname: the current token must be a name; returns its text and skips it.
TString* str_checkname(LexState* ls) {
    if (ls->t.token != TK_NAME) leaf::luaX_syntaxerror(ls, kNameExpected);
    TString* ts = ls->t.seminfo.ts;
    luaX_next(ls);
    return ts;
}

// subexpr -> (simpleexp | unop subexpr) { binop subexpr }; returns the first
// operator it did not consume (NOBINOPR when none).
int subexpr(LexState* ls, expdesc* v, int limit) {
    enterlevel(ls);
    FuncState* fs = ls->fs;
    int uop = -1;
    if (ls->t.token == '-') {
        uop = 0;
    } else if (ls->t.token == TK_NOT) {
        uop = 1;
    }
    if (uop >= 0) {
        luaX_next(ls);
        subexpr(ls, v, UNARY_PRIORITY);
        leaf::luaK_prefix(fs, uop, v);  // luaK_prefix
    } else {
        simpleexp(ls, v);
    }
    int op = getbinopr(ls->t.token);
    while (op != NOBINOPR && kPriority[op].left > limit) {
        expdesc v2;
        luaX_next(ls);
        leaf::luaK_infix(fs, op, v);  // luaK_infix
        int nextop = subexpr(ls, &v2, kPriority[op].right);
        leaf::luaK_posfix(fs, op, v, &v2);  // luaK_posfix
        op = nextop;
    }
    leavelevel(ls);
    return op;
}

// The IF/ELSEIF test: cond THEN block. v receives the condition; its false-exit list
// stays in v->f for the caller. The original's name is not known.
void test_then_block(LexState* ls, expdesc* v) {
    FuncState* fs = ls->fs;
    luaX_next(ls);  // skip IF or ELSEIF
    subexpr(ls, v, -1);
    if (v->k == lua50::VNIL) v->k = lua50::VFALSE;
    leaf::luaK_goiftrue(fs, v);
    leaf::luaK_patchtohere(fs, v->t);
    checknext(ls, TK_THEN);
    BlockCntLayout bl;
    enterblock(fs, &bl, 0);
    leaf::statlist(ls);
    leaf::leaveblock(fs);
}

// whilestat -> WHILE cond DO block END. The condition is emitted once, moved after
// the body and re-emitted there (its code is saved, the pc is rewound, and the
// jump at the top lands on the copy).
void whilestat(LexState* ls, int line) {
    FuncState* fs = ls->fs;
    luaX_next(ls);  // skip WHILE
    int jump_to_cond = leaf::luaK_jump(fs);
    int while_init = leaf::luaK_getlabel(fs);
    expdesc v;
    subexpr(ls, &v, -1);
    int exprline = ls->linenumber;
    if (v.k == lua50::VK) v.k = lua50::VTRUE;
    leaf::luaK_goiffalse(fs, &v);
    leaf::luaK_concat(fs, &v.f, fs->jpc);
    fs->jpc = NO_JUMP;
    int ncode = fs->pc - while_init;
    if (ncode > 100) leaf::luaX_syntaxerror(ls, kWhileTooComplex);
    Instruction saved[100];
    if (ncode > 0) std::memcpy(saved, fs->f->code + while_init, static_cast<std::size_t>(ncode) * sizeof(Instruction));
    fs->pc = while_init;
    BlockCntLayout loop_bl;
    enterblock(fs, &loop_bl, 1);
    checknext(ls, TK_DO);
    int body_label = leaf::luaK_getlabel(fs);
    BlockCntLayout body_bl;
    enterblock(fs, &body_bl, 0);
    leaf::statlist(ls);
    leaf::leaveblock(fs);  // body block
    leaf::luaK_patchtohere(fs, jump_to_cond);
    if (v.t != NO_JUMP) v.t += fs->pc - while_init;
    if (v.f != NO_JUMP) v.f += fs->pc - while_init;
    for (int i = 0; i < ncode; i++) leaf::luaK_code(fs, saved[i], exprline);
    leaf::check_match(ls, TK_END, TK_WHILE, line);
    leaf::leaveblock(fs);  // loop block
    leaf::luaK_patchlist(fs, v.t, body_label);
    leaf::luaK_patchtohere(fs, v.f);
}

}  // namespace leaf

REIMPL_REPLACE(0x1407c9cc0, leaf::localstat);
REIMPL_REPLACE(0x1407c9f00, leaf::field);
REIMPL_REPLACE(0x1407c9ff0, leaf::yindex);
REIMPL_REPLACE(0x1407ca0e0, leaf::luaY_parser);
REIMPL_REPLACE(0x1407ca2e0, leaf::new_localvar);
REIMPL_REPLACE(0x1407ca3b0, leaf::parlist);
REIMPL_REPLACE(0x1407ca5a0, leaf::suffixedexp);
REIMPL_REPLACE(0x1407ca8f0, leaf::recfield);
REIMPL_REPLACE(0x1407caa40, leaf::singlevaraux);
REIMPL_REPLACE(0x1407cb420, leaf::str_checkname);
REIMPL_REPLACE(0x1407cb490, leaf::subexpr);
REIMPL_REPLACE(0x1407cb980, leaf::test_then_block);
REIMPL_REPLACE(0x1407cbab0, leaf::whilestat);
