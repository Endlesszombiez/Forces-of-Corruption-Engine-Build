#pragma once

// Helpers shared by the lparser.c functions of group lua_o (first part of
// lparser.c, 0x1407c8440-0x1407c9cc0). Lua 5.0.2 macros and small static
// helpers written out as inline functions; nothing here is registered.

#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"

namespace leaf {
namespace lparser_o {

using lua50::expdesc;
using lua50::FuncState;
using lua50::Instruction;
using lua50::LexState;
using lua50::lua_State;
using lua50::Proto;
using lua50::TObject;
using lua50::TString;

// Token numbers of llex.h (5.0.2): single characters are their ASCII codes,
// reserved words start at 257 in the order of the 5.0.2 table.
constexpr int TK_DO = 0x103;
constexpr int TK_ELSE = 0x104;
constexpr int TK_ELSEIF = 0x105;
constexpr int TK_END = 0x106;
constexpr int TK_FUNCTION = 0x109;
constexpr int TK_IN = 0x10b;
constexpr int TK_UNTIL = 0x114;
constexpr int TK_NAME = 0x116;    // lexer group (llex_h.cpp): TK_NAME is 0x116 in this build
constexpr int TK_STRING = 0x11e;
constexpr int TK_EOS = 0x11f;

constexpr int NO_JUMP = -1;
constexpr int NO_JUMP_BX = 0x1fffe;  // NO_JUMP as the Bx operand of codeABx / codeAsBx

// lopcodes.h opcodes used here (this build's numbering, as in lcode_k).
constexpr int OP_MOVE = 0;
constexpr int OP_LOADK = 1;
constexpr int OP_GETUPVAL = 4;
constexpr int OP_NEWTABLE = 10;
constexpr int OP_SUB = 13;
constexpr int OP_RETURN = 0x1b;
constexpr int OP_CALL = 0x19;
constexpr int OP_FORLOOP = 0x1c;
constexpr int OP_TFORLOOP = 0x1d;
constexpr int OP_TFORPREP = 0x1e;
constexpr int OP_SETLIST = 0x1f;
constexpr int OP_SETLISTO = 0x20;
constexpr int OP_CLOSE = 0x21;
constexpr int OP_CLOSURE = 0x22;

// Literals of the image (checked against the instructions that load them).
static constexpr char kMsgSyntaxError[] = "syntax error";    // "syntax error"
static constexpr char kMsgExpected[] = "`%s' expected";       // "`%s' expected"
static constexpr char kMsgExpectedClose[] = "`%s' expected (to close `%s' at line %d)";  // "`%s' expected (to close `%s' at line %d)"
static constexpr char kMsgTooManyLevels[] = "too many syntax levels";  // "too many syntax levels"
static constexpr char kMsgNameExpected[] = "<name> expected";   // "<name> expected"
static constexpr char kMsgItemsInConstructor[] = "items in a constructor";  // "items in a constructor"
static constexpr char kMsgConstantOverflow[] = "constant table overflow";    // "constant table overflow"
static constexpr char kMsgSelf[] = "self";           // "self" (4 bytes, no terminator used)
static constexpr char kMsgFuncArgs[] = "function arguments expected";       // "function arguments expected"
static constexpr char kMsgAmbiguous[] = "ambiguous syntax (function call x new statement)";      // "ambiguous syntax (function call x new statement)"
static constexpr char kMsgForGenerator[] = "(for generator)";   // "(for generator)" (15 bytes)
static constexpr char kMsgForState[] = "(for state)";       // "(for state)" (11 bytes)
static constexpr char kMsgForLimit[] = "(for limit)";       // "(for limit)" (11 bytes)
static constexpr char kMsgForStep[] = "(for step)";        // "(for step)" (10 bytes)

// BlockCnt (lparser.c): one block of the function being parsed; FuncState::bl
// points at the innermost one. Stock layout (the struct is private to lparser.c).
struct BlockCnt {
    BlockCnt* previous;
    int breaklist;
    int nactvar;
    int upval;
    int isbreakable;
};
static_assert(sizeof(BlockCnt) == 0x18 && offsetof(BlockCnt, nactvar) == 0xc && offsetof(BlockCnt, upval) == 0x10);

// struct LHS_assign (lparser.c): the assignment targets, a chain through prev.
struct LHS_assign {
    LHS_assign* prev;
    expdesc v;
};
static_assert(offsetof(LHS_assign, v) == 8);

inline BlockCnt* blockof(FuncState* fs) { return reinterpret_cast<BlockCnt*>(fs->bl); }
inline void set_blockof(FuncState* fs, BlockCnt* bl) { fs->bl = reinterpret_cast<lua50::BlockCnt*>(bl); }

// luaX_next (llex.c). llex (0x1407be0c0) is not recovered yet (lua_h skipped it).
inline void luaX_next(LexState* ls) {
    ls->lastline = ls->linenumber;
    if (ls->lookahead.token != TK_EOS) {
        ls->t = ls->lookahead;
        ls->lookahead.token = TK_EOS;
    } else {
        ls->t.token = static_cast<int>(leaf::llex(ls, &ls->t.seminfo));
    }
}

// init_exp (lparser.c): aux is not written.
inline void init_exp(expdesc* e, int k, int i) {
    e->f = e->t = NO_JUMP;
    e->k = static_cast<lua50::expkind>(k);
    e->info = i;
}

// error_expected (lparser.c): "`%s' expected" for a token.
inline void error_expected(LexState* ls, int token) {
    const char* msg = leaf::luaO_pushfstring(ls->L, kMsgExpected, leaf::luaX_token2str(ls, token));
    leaf::luaX_syntaxerror(ls, msg);
}

}  // namespace lparser_o
}  // namespace leaf
