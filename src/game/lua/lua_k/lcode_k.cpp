// Lua 5.0.2 lcode.c (code generator), recovered from the lua_k range.
// Instruction layout of this build (checked against the discharge and
// luaK_code code): op = bits 0-5, C = bits 6-14, B = bits 15-23, A = bits
// 24-31; Bx = bits 6-23 (the same bits as B and C together). sBx = Bx - MAXARG_sBx.
// Opcode numbers follow the 5.0.2 lopcodes.h order (OP_JMP 20, OP_TEST 24, OP_SELF 11).
#include "leaf_api_lua_k.hpp"

#include "game/lua/lua50.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_h/leaf_api_lua_h.hpp"

#include <cstddef>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

namespace leaf {
namespace {

using lua50::expdesc;
using lua50::FuncState;
using lua50::Instruction;
using lua50::Proto;
using lua50::TObject;

enum : int {
    OP_MOVE = 0,
    OP_LOADK = 1,
    OP_LOADBOOL = 2,
    OP_LOADNIL = 3,
    OP_GETUPVAL = 4,
    OP_GETGLOBAL = 5,
    OP_GETTABLE = 6,
    OP_SETGLOBAL = 7,
    OP_SETUPVAL = 8,
    OP_SETTABLE = 9,
    OP_SELF = 11,
    OP_NOT = 18,
    OP_JMP = 20,
    OP_TEST = 24,
};

constexpr int NO_JUMP = -1;
constexpr int NO_REG = 0xff;
constexpr int MAXSTACK = 250;
constexpr int MAXARG_sBx = 0x1ffff;
constexpr int MAXARG_Bx = 0x3ffff;

// Owned error strings and exact 64-byte opcode lookup span from the original image.
constexpr char kMsgTooComplex[] = "function or expression too complex";   // "function or expression too complex"
constexpr char kMsgCodeOverflow[] = "code size overflow";  // "code size overflow"
constexpr char kMsgConstOverflow[] = "constant table overflow";  // "constant table overflow"
constexpr char kMsgControlLong[] = "control structure too long";   // "control structure too long"
// Six-bit opcode extraction can index every byte, including opcodes 35..63.
constexpr std::uint8_t kOpcodeModes[64] = {
    0x24, 0x61, 0x20, 0x24, 0x20, 0x61, 0x34, 0x41, 0x00, 0x18, 0x20, 0x34, 0x38, 0x38, 0x38, 0x38,
    0x38, 0x24, 0x24, 0x34, 0x02, 0x98, 0x98, 0x98, 0xa4, 0x00, 0x00, 0x00, 0x02, 0x80, 0x02, 0x01,
    0x01, 0x00, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07,
    0x0a, 0x09, 0x05, 0x04, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
};

inline int GET_OPCODE(Instruction i) { return static_cast<int>(i & 0x3f); }
inline int GETARG_A(Instruction i) { return static_cast<int>(i >> 24); }
inline int GETARG_B(Instruction i) { return static_cast<int>((i >> 15) & 0x1ff); }
inline int GETARG_C(Instruction i) { return static_cast<int>((i >> 6) & 0x1ff); }
inline Instruction SETARG_A(Instruction i, int a) {
    return (i & 0xffffff) | (static_cast<Instruction>(a) << 24);
}
inline Instruction CREATE_ABC(int o, int a, int b, int c) {
    return static_cast<Instruction>(o) | (static_cast<Instruction>(a) << 24) | (static_cast<Instruction>(b) << 15) |
           (static_cast<Instruction>(c) << 6);
}
inline Instruction CREATE_ABx(int o, int a, int bx) {
    return static_cast<Instruction>(o) | (static_cast<Instruction>(a) << 24) | (static_cast<Instruction>(bx) << 6);
}
inline bool testTMode(int op) { return (kOpcodeModes[op] & 0x80) != 0; }

// luaX_syntaxerror(ls, msg) and luaM_growaux_ / luaH_get / luaH_set: recovered in
// the sibling lua_h and lua_e groups (declared read-only in their headers).
void syntaxerror(FuncState* fs, const char* msg) { luaX_syntaxerror(fs->ls, msg); }

void* growvector(FuncState* fs, void* block, int* size, int size_elem, int limit, const char* msg) {
    return luaM_growaux_(fs->L, block, size, size_elem, limit, msg);
}

// getjump: the next jump of a list, or NO_JUMP at the end.
int getjump(FuncState* fs, int pc) {
    const int offset = static_cast<int>((fs->f->code[pc] >> 6) & 0x3ffff) - MAXARG_sBx;
    if (offset == NO_JUMP) return NO_JUMP;
    return pc + 1 + offset;
}

// getjumpcontrol: the test instruction in front of a conditional jump, or the jump itself.
Instruction* getjumpcontrol(FuncState* fs, int pc) {
    if (pc >= 1 && testTMode(GET_OPCODE(fs->f->code[pc - 1]))) return &fs->f->code[pc - 1];
    return &fs->f->code[pc];
}

// Set the offset of the jump at pc so that it lands on dest.
void fixjump_impl(FuncState* fs, int pc, int dest) {
    const int offset = dest - (pc + 1);
    if (offset > MAXARG_sBx || offset < -MAXARG_sBx) syntaxerror(fs, kMsgControlLong);
    Instruction* jmp = &fs->f->code[pc];
    *jmp = (*jmp & 0xff00003f) | ((static_cast<Instruction>(offset + MAXARG_sBx) << 6) & 0xffffc0);
}

// Free a register (the original freereg macro in lcode.c).
void freereg(FuncState* fs, int reg) {
    if (reg >= fs->nactvar && reg < MAXSTACK) fs->freereg--;
}

// freeexp
void freeexp(FuncState* fs, expdesc* e) {
    if (e->k == lua50::VNONRELOC) freereg(fs, e->info);
}

// need_value: a jump list still needs a value register unless every jump is a
// TEST whose C matches the list (1 for the true list, 0 for the false list).
bool need_value(FuncState* fs, int list, int wantC) {
    for (; list != NO_JUMP; list = getjump(fs, list)) {
        const Instruction ctl = *getjumpcontrol(fs, list);
        if (GET_OPCODE(ctl) != OP_TEST || GETARG_C(ctl) != wantC) return true;
    }
    return false;
}

// addk: index of key in fs->f->k; a new constant is appended and recorded in fs->h.
int addk(FuncState* fs, const TObject* key, const TObject* v) {
    const TObject* idx = luaH_get(fs->h, key);
    if (idx->tt == lua50::LUA_TNUMBER) return static_cast<int>(idx->value.n);
    const int nk = fs->nk;
    Proto* f = fs->f;
    if (f->sizek < nk + 1) {
        f->k = static_cast<TObject*>(growvector(fs, f->k, &f->sizek, sizeof(TObject), MAXARG_Bx, kMsgConstOverflow));
    }
    f->k[nk] = *v;
    TObject* slot = luaH_set(fs->L, fs->h, key);
    slot->tt = lua50::LUA_TNUMBER;
    slot->value.n = static_cast<lua50::lua_Number>(nk);
    fs->nk = nk + 1;
    return nk;
}

// Conditional jump: test instruction followed by its jump.
int condjump(FuncState* fs, int op, int a, int b, int c) {
    luaK_codeABC(fs, op, a, b, c);
    return luaK_jump(fs);
}

}  // namespace

// discharge2anyreg: reserve a register for a non-register expression and discharge into it.
void discharge2anyreg(FuncState* fs, expdesc* e) {
    if (e->k != lua50::VNONRELOC) {
        luaK_reserveregs(fs, 1);
        discharge2reg(fs, e, fs->freereg - 1);
    }
}
REIMPL_REPLACE(0x1407cbd50, discharge2anyreg);

// discharge2reg: put the value of e into register reg.
void discharge2reg(FuncState* fs, expdesc* e, int reg) {
    luaK_dischargevars(fs, e);
    switch (e->k) {
        case lua50::VNIL:
            luaK_nil(fs, reg, 1);
            break;
        case lua50::VFALSE:
        case lua50::VTRUE:
            luaK_codeABC(fs, OP_LOADBOOL, reg, e->k == lua50::VTRUE ? 1 : 0, 0);
            break;
        case lua50::VK:
            luaK_codeABx(fs, OP_LOADK, reg, e->info);
            break;
        case lua50::VRELOCABLE: {
            Instruction* ip = &fs->f->code[e->info];
            *ip = SETARG_A(*ip, reg);
            break;
        }
        case lua50::VNONRELOC:
            if (reg != e->info) luaK_codeABC(fs, OP_MOVE, reg, e->info, 0);
            break;
        default:
            return;  // VVOID, VJMP and VCALL have nothing to discharge
    }
    e->info = reg;
    e->k = lua50::VNONRELOC;
}
REIMPL_REPLACE(0x1407cbdc0, discharge2reg);

// negatecondition: invert the condition of the jump e refers to.
void negatecondition(FuncState* fs, expdesc* e) {
    Instruction* ip = getjumpcontrol(fs, e->info);
    *ip = SETARG_A(*ip, GETARG_A(*ip) == 0 ? 1 : 0);
}
REIMPL_REPLACE(0x1407cbf30, negatecondition);

// jumponcond: emit a TEST and a jump that is taken when e has value cond.
int jumponcond(FuncState* fs, expdesc* e, int cond) {
    if (e->k == lua50::VRELOCABLE) {
        const Instruction ie = fs->f->code[e->info];
        if (GET_OPCODE(ie) == OP_NOT) {
            fs->pc--;  // remove the OP_NOT and test its operand with the opposite sense
            return condjump(fs, OP_TEST, NO_REG, GETARG_B(ie), cond ? 0 : 1);
        }
    }
    discharge2anyreg(fs, e);
    freeexp(fs, e);
    return condjump(fs, OP_TEST, NO_REG, e->info, cond);
}
REIMPL_REPLACE(0x1407cbf80, jumponcond);

// luaK_checkstack: make room for n more registers.
void luaK_checkstack(FuncState* fs, int n) {
    const int newstack = fs->freereg + n;
    Proto* f = fs->f;
    if (static_cast<int>(f->maxstacksize) < newstack) {
        if (newstack >= MAXSTACK) syntaxerror(fs, kMsgTooComplex);
        f->maxstacksize = static_cast<std::uint8_t>(newstack);
    }
}
REIMPL_REPLACE(0x1407cc030, luaK_checkstack);

// luaK_code: append an instruction (after resolving the pending jump list); returns its pc.
int luaK_code(FuncState* fs, Instruction i, int line) {
    Proto* f = fs->f;
    const int pc = fs->pc;
    leaf::patchlistaux(fs, fs->jpc, pc, NO_REG, pc, NO_REG, pc);  // dischargejpc
    fs->jpc = NO_JUMP;
    if (f->sizecode < pc + 1) {
        f->code = static_cast<Instruction*>(growvector(fs, f->code, &f->sizecode, 4, 0x7ffffffd, kMsgCodeOverflow));
    }
    f->code[pc] = i;
    if (f->sizelineinfo < pc + 1) {
        f->lineinfo = static_cast<int*>(growvector(fs, f->lineinfo, &f->sizelineinfo, 4, 0x7ffffffd, kMsgCodeOverflow));
    }
    f->lineinfo[pc] = line;
    fs->pc = pc + 1;
    return pc;
}
REIMPL_REPLACE(0x1407cc080, luaK_code);

int luaK_codeABC(FuncState* fs, int op, int a, int b, int c) {
    return luaK_code(fs, CREATE_ABC(op, a, b, c), fs->ls->lastline);
}
REIMPL_REPLACE(0x1407cc180, luaK_codeABC);

int luaK_codeABx(FuncState* fs, int op, int a, int bx) {
    return luaK_code(fs, CREATE_ABx(op, a, bx), fs->ls->lastline);
}
REIMPL_REPLACE(0x1407cc1b0, luaK_codeABx);

// luaK_concat: append jump list l2 to the list at *l1.
void luaK_concat(FuncState* fs, int* l1, int l2) {
    if (l2 == NO_JUMP) return;
    if (*l1 == NO_JUMP) {
        *l1 = l2;
        return;
    }
    int list = *l1;
    for (;;) {
        const int next = getjump(fs, list);
        if (next == NO_JUMP) break;
        list = next;
    }
    fixjump_impl(fs, list, l2);
}
REIMPL_REPLACE(0x1407cc1d0, luaK_concat);

// luaK_dischargevars: turn variables and indexed expressions into values.
void luaK_dischargevars(FuncState* fs, expdesc* e) {
    switch (e->k) {
        case lua50::VLOCAL:
            e->k = lua50::VNONRELOC;
            break;
        case lua50::VUPVAL:
            e->info = luaK_code(fs, CREATE_ABC(OP_GETUPVAL, 0, e->info, 0), fs->ls->lastline);
            e->k = lua50::VRELOCABLE;
            break;
        case lua50::VGLOBAL:
            e->info = luaK_code(fs, CREATE_ABx(OP_GETGLOBAL, 0, e->info), fs->ls->lastline);
            e->k = lua50::VRELOCABLE;
            break;
        case lua50::VINDEXED:
            freereg(fs, e->aux);
            freereg(fs, e->info);
            e->info = luaK_code(fs, CREATE_ABC(OP_GETTABLE, 0, e->info, e->aux), fs->ls->lastline);
            e->k = lua50::VRELOCABLE;
            break;
        case lua50::VCALL:
            // 1407cc25d: luaK_setcallreturns(fs, e, 1) inlined (C = 2, info = A).
            luaK_setcallreturns(fs, e, 1);
            break;
        default:
            break;
    }
}
REIMPL_REPLACE(0x1407cc220, luaK_dischargevars);

// luaK_exp2RK: value of e as an RK operand (register, or 250 + constant index).
int luaK_exp2RK(FuncState* fs, expdesc* e) {
    if (e->t == e->f) {
        luaK_dischargevars(fs, e);
    } else {
        luaK_exp2anyreg(fs, e);
    }
    if (e->k == lua50::VNIL) {
        if (fs->nk + 0xfa < 0x200) {
            // nil cannot be a table key: the table itself stands for nil (5.0.2 nilK).
            TObject key;
            key.tt = lua50::LUA_TTABLE;
            key.value.p = fs->h;
            TObject nil;
            nil.tt = lua50::LUA_TNIL;
            nil.value.p = nullptr;
            const int idx = addk(fs, &key, &nil);
            e->info = idx;
            e->k = lua50::VK;
            return idx + 0xfa;
        }
    } else if (e->k == lua50::VK && e->info + 0xfa < 0x200) {
        return e->info + 0xfa;
    }
    luaK_dischargevars(fs, e);
    if (e->k == lua50::VNONRELOC) {
        const int reg = e->info;
        if (e->t == e->f) return reg;
        if (fs->nactvar <= reg) {
            exp2reg(fs, e, reg);
            return e->info;
        }
    }
    luaK_dischargevars(fs, e);
    if (e->k == lua50::VNONRELOC && fs->nactvar <= e->info && e->info < MAXSTACK) fs->freereg--;
    luaK_reserveregs(fs, 1);
    const int reg = fs->freereg - 1;
    exp2reg(fs, e, reg);
    return e->info;
}
REIMPL_REPLACE(0x1407cc320, luaK_exp2RK);

// luaK_exp2anyreg: put e in some register and return it.
int luaK_exp2anyreg(FuncState* fs, expdesc* e) {
    luaK_dischargevars(fs, e);
    if (e->k == lua50::VNONRELOC) {
        const int reg = e->info;
        if (e->t == e->f) return reg;
        if (fs->nactvar <= reg) {
            exp2reg(fs, e, reg);
            return e->info;
        }
    }
    luaK_exp2nextreg(fs, e);
    return e->info;
}
REIMPL_REPLACE(0x1407cc520, luaK_exp2anyreg);

// luaK_exp2nextreg: put e in a fresh register at the top of the stack.
void luaK_exp2nextreg(FuncState* fs, expdesc* e) {
    luaK_dischargevars(fs, e);
    freeexp(fs, e);
    luaK_reserveregs(fs, 1);
    exp2reg(fs, e, fs->freereg - 1);
}
REIMPL_REPLACE(0x1407cc590, luaK_exp2nextreg);

// exp2reg: put e in register reg, resolving its jump lists.
void exp2reg(FuncState* fs, expdesc* e, int reg) {
    discharge2reg(fs, e, reg);
    if (e->k == lua50::VJMP) luaK_concat(fs, &e->t, e->info);
    if (e->t != e->f) {
        int p_f = NO_JUMP;
        int p_t = NO_JUMP;
        int final_pc;
        if (need_value(fs, e->t, 1) || need_value(fs, e->f, 0)) {
            const int fj = (e->k != lua50::VJMP) ? luaK_jump(fs) : NO_JUMP;
            fs->lasttarget = fs->pc;
            p_f = luaK_codeABC(fs, OP_LOADBOOL, reg, 0, 1);  // LFALSESKIP
            fs->lasttarget = fs->pc;
            p_t = luaK_codeABC(fs, OP_LOADBOOL, reg, 1, 0);  // LOADTRUE
            luaK_patchtohere(fs, fj);
        }
        final_pc = luaK_getlabel(fs);
        leaf::patchlistaux(fs, e->f, p_f, NO_REG, final_pc, reg, p_f);
        leaf::patchlistaux(fs, e->t, final_pc, reg, p_t, NO_REG, p_t);
    }
    e->f = NO_JUMP;
    e->t = NO_JUMP;
    e->info = reg;
    e->k = lua50::VNONRELOC;
}
REIMPL_REPLACE(0x1407cc620, exp2reg);

// luaK_fixjump (fixjump in lcode.c).
void fixjump(FuncState* fs, int pc, int dest) { fixjump_impl(fs, pc, dest); }
REIMPL_REPLACE(0x1407cc890, fixjump);

// luaK_fixline: the line of the last instruction.
void luaK_fixline(FuncState* fs, int line) { fs->f->lineinfo[fs->pc - 1] = line; }
REIMPL_REPLACE(0x1407cc8f0, luaK_fixline);

// luaK_getlabel: mark the current pc as a jump target and return it.
int luaK_getlabel(FuncState* fs) {
    fs->lasttarget = fs->pc;
    return fs->pc;
}
REIMPL_REPLACE(0x1407cc910, luaK_getlabel);

// luaK_goiffalse: jump to t when e is true, fall through when it is false.
void luaK_goiffalse(FuncState* fs, expdesc* e) {
    luaK_dischargevars(fs, e);
    if (e->k == lua50::VNIL) return;
    int pc;
    if (e->k == lua50::VTRUE) {
        pc = luaK_jump(fs);
    } else if (e->k == lua50::VFALSE) {
        return;
    } else if (e->k == lua50::VJMP) {
        pc = e->info;
    } else {
        pc = jumponcond(fs, e, 1);
    }
    if (pc != NO_JUMP) luaK_concat(fs, &e->t, pc);
}
REIMPL_REPLACE(0x1407cc920, luaK_goiffalse);

// luaK_goiftrue: jump to f when e is false, fall through when it is true.
void luaK_goiftrue(FuncState* fs, expdesc* e) {
    luaK_dischargevars(fs, e);
    if (e->k == lua50::VTRUE) return;
    int pc;
    if (e->k == lua50::VFALSE) {
        pc = luaK_jump(fs);
    } else if (e->k == lua50::VK) {
        return;
    } else {
        if (e->k == lua50::VJMP) {
            negatecondition(fs, e);
            pc = e->info;
        } else {
            pc = jumponcond(fs, e, 0);
        }
    }
    if (pc != NO_JUMP) luaK_concat(fs, &e->f, pc);
}
REIMPL_REPLACE(0x1407cc9e0, luaK_goiftrue);

// luaK_indexed: t[k] as an indexed expression.
void luaK_indexed(FuncState* fs, expdesc* t, expdesc* k) {
    t->aux = luaK_exp2RK(fs, k);
    t->k = lua50::VINDEXED;
}
REIMPL_REPLACE(0x1407ccab0, luaK_indexed);

// luaK_jump: emit a jump to be patched later, absorbing the pending jump list.
int luaK_jump(FuncState* fs) {
    const int jpc = fs->jpc;
    fs->jpc = NO_JUMP;
    int j = luaK_code(fs, CREATE_ABx(OP_JMP, 0, 0x1fffe), fs->ls->lastline);  // NO_JUMP offset
    luaK_concat(fs, &j, jpc);
    return j;
}
REIMPL_REPLACE(0x1407ccc90, luaK_jump);

// luaK_nil: LOADNIL for registers from..from+n-1, merged with a previous LOADNIL when possible.
void luaK_nil(FuncState* fs, int from, int n) {
    const int l = from + n - 1;
    if (fs->lasttarget < fs->pc) {
        Instruction* prev = &fs->f->code[fs->pc - 1];
        if (GET_OPCODE(*prev) == OP_LOADNIL) {
            const int pfrom = GETARG_A(*prev);
            const int pto = GETARG_B(*prev);
            if (pfrom <= from && from <= pto + 1) {
                if (pto < l) {
                    *prev = (*prev & ~0xff8000u) | (static_cast<Instruction>(l) << 15);
                }
                return;
            }
        }
    }
    luaK_codeABC(fs, OP_LOADNIL, from, l, 0);
}
REIMPL_REPLACE(0x1407ccd40, luaK_nil);

// luaK_numberK: constant index of a number.
int luaK_numberK(FuncState* fs, lua50::lua_Number r) {
    TObject key;
    key.tt = lua50::LUA_TNUMBER;
    key.value.n = r;
    return addk(fs, &key, &key);
}
REIMPL_REPLACE(0x1407ccde0, luaK_numberK);

// luaK_patchlist: patch the jumps in list to target.
void luaK_patchlist(FuncState* fs, int list, int target) {
    if (target == fs->pc) {
        luaK_patchtohere(fs, list);
    } else {
        leaf::patchlistaux(fs, list, target, NO_REG, target, NO_REG, target);
    }
}
REIMPL_REPLACE(0x1407cceb0, luaK_patchlist);

// luaK_patchtohere: patch the jumps in list to the current pc.
void luaK_patchtohere(FuncState* fs, int list) {
    fs->lasttarget = fs->pc;
    luaK_concat(fs, &fs->jpc, list);
}
REIMPL_REPLACE(0x1407cd0a0, luaK_patchtohere);

// luaK_reserveregs: reserve n registers.
void luaK_reserveregs(FuncState* fs, int n) {
    luaK_checkstack(fs, n);
    fs->freereg += n;
}
REIMPL_REPLACE(0x1407cd6e0, luaK_reserveregs);

// luaK_self: method lookup e:key.
void luaK_self(FuncState* fs, expdesc* e, expdesc* key) {
    luaK_exp2anyreg(fs, e);
    freeexp(fs, e);
    const int func = fs->freereg;
    luaK_reserveregs(fs, 2);
    const int rk = luaK_exp2RK(fs, key);
    luaK_codeABC(fs, OP_SELF, func, e->info, rk);
    freeexp(fs, key);
    e->info = func;
    e->k = lua50::VNONRELOC;
}
REIMPL_REPLACE(0x1407cd740, luaK_self);

// luaK_setcallreturns: set the number of results of a call expression.
void luaK_setcallreturns(FuncState* fs, expdesc* e, int nresults) {
    if (e->k == lua50::VCALL) {
        Instruction* ip = &fs->f->code[e->info];
        *ip ^= ((static_cast<Instruction>(nresults + 1) << 6) ^ *ip) & 0x7fc0;
        if (nresults == 1) {
            e->k = lua50::VNONRELOC;
            e->info = GETARG_A(*ip);
        }
    }
}
REIMPL_REPLACE(0x1407cd850, luaK_setcallreturns);

// luaK_storevar: store the value of ex into the variable var.
void luaK_storevar(FuncState* fs, expdesc* var, expdesc* ex) {
    switch (var->k) {
        case lua50::VLOCAL:
            freeexp(fs, ex);
            exp2reg(fs, ex, var->info);
            return;
        case lua50::VUPVAL: {
            const int e = luaK_exp2anyreg(fs, ex);
            luaK_codeABC(fs, OP_SETUPVAL, e, var->info, 0);
            break;
        }
        case lua50::VGLOBAL: {
            const int e = luaK_exp2anyreg(fs, ex);
            luaK_codeABx(fs, OP_SETGLOBAL, e, var->info);
            break;
        }
        case lua50::VINDEXED: {
            const int e = luaK_exp2RK(fs, ex);
            luaK_codeABC(fs, OP_SETTABLE, var->info, var->aux, e);
            break;
        }
        default:
            break;
    }
    freeexp(fs, ex);
}
REIMPL_REPLACE(0x1407cd8a0, luaK_storevar);

// luaK_stringK: constant index of a string.
int luaK_stringK(FuncState* fs, lua50::TString* s) {
    TObject key;
    key.tt = lua50::LUA_TSTRING;
    key.value.gc = reinterpret_cast<lua50::GCObject*>(s);
    return addk(fs, &key, &key);
}
REIMPL_REPLACE(0x1407cd9a0, luaK_stringK);

}  // namespace leaf
