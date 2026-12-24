// Lua 5.0.2 lcode.c, the large functions of the lua_x group: luaK_exp2val,
// patchlistaux, luaK_infix, luaK_prefix and luaK_posfix. Instruction layout and
// opcode numbers follow lua_k/lcode_k.cpp (op bits 0-5, C 6-14, B 15-23, A 24-31;
// Bx 6-23; NO_JUMP = sBx -1; OP_NOT 18, OP_UNM 17, OP_CONCAT 19, OP_JMP 20, OP_TEST 24).
// Operator codes are the lparser.c BinOpr/UnOpr numbers: ADD..POW 0-4, CONCAT 5,
// NE 6, EQ 7, LT 8, LE 9, GT 10, GE 11, AND 12, OR 13; unary MINUS 0, NOT 1.
#include "leaf_api_lua_x.hpp"

#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstdint>

namespace leaf {
namespace {

using lua50::expdesc;
using lua50::FuncState;
using lua50::Instruction;
using lua50::Proto;

enum : int {
    OPR_CONCAT = 5,
    OPR_AND = 12,
    OPR_OR = 13,
    OPR_NE = 6,
    OPR_GT = 10,
    OPR_GE = 11,
    OPR_MINUS = 0,
    OP_UNM = 17,
    OP_NOT = 18,
    OP_CONCAT = 19,
    OP_TEST = 24,
};

constexpr int NO_JUMP = -1;
constexpr int NO_REG = 0xff;
constexpr int MAXSTACK = 250;

// Exact read-only words used by luaK_posfix (original entry op is at
// 0x1408fddb0 + 4*op; the first bytes of that table are the tail of the string
// "function or expression too complex", which the compiler merged with it).
constexpr std::uint32_t kCompareOpcodes[12] = {
    0x69737365u, 0x74206e6fu, 0x63206f6fu, 0x6c706d6fu, 0x00007865u, 0x00000000u,
    0x00000015u, 0x00000015u, 0x00000016u, 0x00000017u, 0x00000016u, 0x00000017u
};

// GET_OPCODE masks to six bits; preserve all 64 possible byte lookups.
constexpr std::uint8_t kOpcodeModes[64] = {
    0x24, 0x61, 0x20, 0x24, 0x20, 0x61, 0x34, 0x41, 0x00, 0x18, 0x20, 0x34, 0x38, 0x38, 0x38, 0x38,
    0x38, 0x24, 0x24, 0x34, 0x02, 0x98, 0x98, 0x98, 0xa4, 0x00, 0x00, 0x00, 0x02, 0x80, 0x02, 0x01,
    0x01, 0x00, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07,
    0x0a, 0x09, 0x05, 0x04, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
};

inline int GET_OPCODE(Instruction i) { return static_cast<int>(i & 0x3f); }
inline int GETARG_B(Instruction i) { return static_cast<int>((i >> 15) & 0x1ff); }
inline int GETARG_C(Instruction i) { return static_cast<int>((i >> 6) & 0x1ff); }
inline Instruction CREATE_ABC(int o, int a, int b, int c) {
    return static_cast<Instruction>(o) | (static_cast<Instruction>(a) << 24) | (static_cast<Instruction>(b) << 15) |
           (static_cast<Instruction>(c) << 6);
}

// getjump: the next jump of a list, or NO_JUMP at the end.
int getjump(FuncState* fs, int pc) {
    const int offset = static_cast<int>((fs->f->code[pc] >> 6) & 0x3ffff) - 0x1ffff;
    if (offset == NO_JUMP) return NO_JUMP;
    return pc + 1 + offset;
}

// getjumpcontrol: the test instruction in front of a conditional jump, or the jump itself.
Instruction* getjumpcontrol(FuncState* fs, int pc) {
    if (pc >= 1) {
        const Instruction prev = fs->f->code[pc - 1];
        // luaP_opmodes bit 7 = test mode (the same table lcode_k reads)
        if ((kOpcodeModes[GET_OPCODE(prev)] & 0x80) != 0) return &fs->f->code[pc - 1];
    }
    return &fs->f->code[pc];
}

// freeexp / freereg (lcode.c macros): release a register that holds a temporary.
void freereg_if_temp(FuncState* fs, int reg) {
    if (fs->nactvar <= reg && reg < MAXSTACK) fs->freereg--;
}

void freeexp(FuncState* fs, expdesc* e) {
    if (e->k == lua50::VNONRELOC) freereg_if_temp(fs, e->info);
}

// Copy the k, info, aux fields of e2 into e1 (the stock `*e1 = *e2` without the
// jump lists, which the caller handles).
void copy_value(expdesc* e1, const expdesc* e2) {
    e1->k = e2->k;
    e1->info = e2->info;
    e1->aux = e2->aux;
}

}  // namespace

// luaK_exp2val: make e a value; a pending jump list needs a register.
// Void in the source. The binary tail-jumps to luaK_exp2anyreg or luaK_dischargevars,
// so its rax is a leftover on the second path; no caller reads it.
void luaK_exp2val(FuncState* fs, expdesc* e) {
    if (e->t != e->f) {
        luaK_exp2anyreg(fs, e);
    } else {
        luaK_dischargevars(fs, e);
    }
}
REIMPL_REPLACE(0x1407cc870, luaK_exp2val);

// patchlistaux (Petroglyph's 7-argument form of lcode.c's patchlistaux): walk the
// jump list. A TEST control (C != 0 selects vtarget/reg, C == 0 selects dtarget/reg2)
// gets its A set to the register (0xff: keep the TEST's own B) and the jump goes to
// that target; any other jump goes to dtarget2. The control is written before the jump
// is fixed, and a too-far target raises "control structure too long".
void patchlistaux(FuncState* fs, int list, int vtarget, int reg, int dtarget, int reg2, int dtarget2) {
    while (list != NO_JUMP) {
        const int next = getjump(fs, list);
        Instruction* control = getjumpcontrol(fs, list);
        if (GET_OPCODE(*control) == OP_TEST) {
            int target;
            int r;
            if (GETARG_C(*control) == 0) {
                target = dtarget;
                r = reg2;
            } else {
                target = vtarget;
                r = reg;
            }
            if (r == NO_REG) r = GETARG_B(*control);
            *control = (*control & 0xffffff) | (static_cast<Instruction>(r) << 24);
            fixjump(fs, list, target);
        } else {
            fixjump(fs, list, dtarget2);
        }
        list = next;
    }
}
REIMPL_REPLACE(0x1407ccef0, patchlistaux);

// luaK_infix: called before the right operand of a binary operator is parsed.
void luaK_infix(FuncState* fs, int op, expdesc* v) {
    switch (op) {
        case OPR_CONCAT:
            luaK_exp2nextreg(fs, v);
            break;
        case OPR_AND:
            // goiftrue, then the true list ends here (it is patched to the next pc).
            luaK_goiftrue(fs, v);
            luaK_patchtohere(fs, v->t);
            v->t = NO_JUMP;
            break;
        case OPR_OR:
            // goiffalse, then the false list ends here.
            luaK_goiffalse(fs, v);
            luaK_patchtohere(fs, v->f);
            v->f = NO_JUMP;
            break;
        default:
            luaK_exp2RK(fs, v);
            break;
    }
}
REIMPL_REPLACE(0x1407ccad0, luaK_infix);

// luaK_prefix: unary MINUS (op 0) folds numeric constants; any other op is NOT.
void luaK_prefix(FuncState* fs, int op, expdesc* e) {
    if (op == OPR_MINUS) {
        luaK_exp2val(fs, e);
        if (e->k == lua50::VK) {
            Proto* f = fs->f;
            if (f->k[e->info].tt == lua50::LUA_TNUMBER) {
                // Negated constant: the table entry is found or appended by luaK_numberK.
                // No true/false swap on this path.
                e->info = luaK_numberK(fs, -f->k[e->info].value.n);
                return;
            }
        }
        luaK_exp2anyreg(fs, e);
        if (e->k == lua50::VNONRELOC && fs->nactvar <= e->info && e->info < MAXSTACK) fs->freereg--;
        e->info = luaK_code(fs, CREATE_ABC(OP_UNM, 0, e->info, 0), fs->ls->lastline);
        e->k = lua50::VRELOCABLE;
        return;
    }

    // NOT (codenot): constants and jumps are inverted in place; anything else is
    // emitted as OP_NOT on a register.
    luaK_dischargevars(fs, e);
    switch (e->k) {
        case lua50::VNIL:
        case lua50::VFALSE:
            e->k = lua50::VTRUE;
            break;
        case lua50::VTRUE:
        case lua50::VK:
            e->k = lua50::VFALSE;
            break;
        case lua50::VJMP:
            negatecondition(fs, e);
            break;
        case lua50::VRELOCABLE:
        case lua50::VNONRELOC:
            discharge2anyreg(fs, e);
            freeexp(fs, e);
            e->info = luaK_code(fs, CREATE_ABC(OP_NOT, 0, e->info, 0), fs->ls->lastline);
            e->k = lua50::VRELOCABLE;
            break;
        default:
            break;
    }
    // The true and false lists are interchanged.
    const int t = e->t;
    e->t = e->f;
    e->f = t;
}
REIMPL_REPLACE(0x1407cd420, luaK_prefix);

// luaK_posfix: combine the two operands of a binary operator into e1.
void luaK_posfix(FuncState* fs, int op, expdesc* e1, expdesc* e2) {
    if (op == OPR_CONCAT) {
        luaK_exp2val(fs, e2);
        if (e2->k == lua50::VRELOCABLE) {
            Proto* f = fs->f;
            if (GET_OPCODE(f->code[e2->info]) == OP_CONCAT) {
                // Merge into the CONCAT of e2 (a..b..c): its B becomes e1's register.
                if (e1->k == lua50::VNONRELOC && fs->nactvar <= e1->info && e1->info < MAXSTACK) fs->freereg--;
                Instruction* ip = &f->code[e2->info];
                *ip ^= ((static_cast<Instruction>(e1->info) << 15) ^ *ip) & 0xff8000;
                e1->k = e2->k;
                e1->info = e2->info;
                return;
            }
        }
        luaK_exp2nextreg(fs, e2);
        freeexp(fs, e2);
        freeexp(fs, e1);
        e1->info = luaK_code(fs, CREATE_ABC(OP_CONCAT, 0, e1->info, e2->info), fs->ls->lastline);
        e1->k = lua50::VRELOCABLE;
        return;
    }

    if (op == OPR_AND) {
        luaK_dischargevars(fs, e2);
        luaK_concat(fs, &e1->f, e2->f);  // the false list of e2 joins e1's
        copy_value(e1, e2);
        e1->t = e2->t;
        return;
    }

    if (op == OPR_OR) {
        luaK_dischargevars(fs, e2);
        luaK_concat(fs, &e1->t, e2->t);  // the true list of e2 joins e1's
        copy_value(e1, e2);
        e1->f = e2->f;
        return;
    }

    const int rk1 = luaK_exp2RK(fs, e1);
    const int rk2 = luaK_exp2RK(fs, e2);
    freeexp(fs, e2);
    freeexp(fs, e1);
    if (op < 5) {
        // ADD..POW: opcode = op + 12 (OP_ADD 12 .. OP_POW 16), B and C are the RK operands.
        e1->info = luaK_code(fs, CREATE_ABC(op + 12, 0, rk1, rk2), fs->ls->lastline);
        e1->k = lua50::VRELOCABLE;
        return;
    }

    // Comparisons: EQ/LT/LE family, emitted with A = 1 (NE uses A = 0) and followed by
    // a jump that is patched later. GT and GE swap their operands.
    // The table gives the opcode per operator (NE, EQ -> OP_EQ 21; LT, GT -> OP_LT 22;
    // LE, GE -> OP_LE 23).
    const int opcode = static_cast<int>(kCompareOpcodes[op]);
    const int a = (op == OPR_NE) ? 0 : 1;
    int b = rk1;
    int c = rk2;
    if (op == OPR_GT || op == OPR_GE) {
        b = rk2;
        c = rk1;
    }
    luaK_code(fs, CREATE_ABC(opcode, a, b, c), fs->ls->lastline);
    e1->info = luaK_jump(fs);
    e1->k = lua50::VJMP;
}
REIMPL_REPLACE(0x1407cd100, luaK_posfix);

}  // namespace leaf
