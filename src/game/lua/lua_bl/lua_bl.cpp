#include <cctype>
#include <cstdlib>
#include "leaf_api_lua_bl.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>

namespace {

using lua50::expdesc;
using lua50::FuncState;
using lua50::LexState;
using lua50::SemInfo;

constexpr int EOZ = -1;
constexpr int TK_BREAK = 0x102;
constexpr int TK_DO = 0x103;
constexpr int TK_ELSE = 0x104;
constexpr int TK_ELSEIF = 0x105;
constexpr int TK_END = 0x106;
constexpr int TK_FOR = 0x108;
constexpr int TK_FUNCTION = 0x109;
constexpr int TK_IF = 0x10a;
constexpr int TK_IN = 0x10b;
constexpr int TK_LOCAL = 0x10c;
constexpr int TK_REPEAT = 0x110;
constexpr int TK_RETURN = 0x111;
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

// zgetc decrements even an empty stream before luaZ_fill is called.
int nextc(LexState* ls) {
    lua50::ZIO* z = ls->z;
    if (z->n-- != 0)
        ls->current = static_cast<unsigned char>(*z->p++);
    else
        ls->current = leaf::luaZ_fill(z);
    return ls->current;
}

int is_digit(int c) { return std::isdigit(c); }
int is_alpha(int c) { return std::isalpha(c); }
int is_alnum(int c) { return std::isalnum(c); }
int is_control(int c) { return std::iscntrl(c); }
int is_space(int c) { return std::isspace(c); }

void ensure_room(LexState* ls, std::size_t n) {
    if (ls->buff->size < n + 5)
        leaf::luaZ_openspace(ls->L, ls->buff, n + 0x20);
}

void next_token(LexState* ls) {
    ls->lastline = ls->linenumber;
    if (ls->lookahead.token == TK_EOS) {
        ls->t.token = leaf::llex(ls, &ls->t.seminfo);
    } else {
        ls->t = ls->lookahead;
        ls->lookahead.token = TK_EOS;
    }
}

// Private lparser.c stack records: the same layouts used by the block and
// assignment helpers, including fields those helpers read or write.
struct BlockCnt {
    BlockCnt* previous;
    int breaklist;
    int nactvar;
    int upval;
    int isbreakable;
};
static_assert(sizeof(BlockCnt) == 0x18);
static_assert(offsetof(BlockCnt, previous) == 0);
static_assert(offsetof(BlockCnt, breaklist) == 8);
static_assert(offsetof(BlockCnt, nactvar) == 0xc);
static_assert(offsetof(BlockCnt, upval) == 0x10);
static_assert(offsetof(BlockCnt, isbreakable) == 0x14);

struct LHS_assign {
    LHS_assign* prev;
    expdesc v;
};
static_assert(sizeof(LHS_assign) == 0x20 && offsetof(LHS_assign, v) == 8);
static_assert(offsetof(FuncState, actvar) == 0x2d0);

void enterblock(FuncState* fs, BlockCnt* bl, int isbreakable) {
    bl->breaklist = -1;
    bl->isbreakable = isbreakable;
    bl->nactvar = fs->nactvar;
    bl->upval = 0;
    bl->previous = reinterpret_cast<BlockCnt*>(fs->bl);
    fs->bl = reinterpret_cast<lua50::BlockCnt*>(bl);
}

bool block_follow(int token) {
    return token == TK_ELSE || token == TK_ELSEIF || token == TK_END ||
           token == TK_UNTIL || token == TK_EOS;
}

}  // namespace

namespace leaf {

// llex.c read_string. The indirect jump at 0x1407bf243 is the escape
// switch (byte map 0x1407bf670, RVA table 0x1407bf648), decoded from the image.
// Rule 15: the final rax is only the interned string stored into seminfo.
void read_string(LexState* ls, int delimiter, SemInfo* seminfo) {
    std::size_t n = 0;
    ensure_room(ls, n);
    ls->buff->buffer[n++] = static_cast<char>(ls->current);
    nextc(ls);
    while (ls->current != delimiter) {
        ensure_room(ls, n);
        if (ls->current == EOZ || ls->current == '\n') {
            const bool eof = ls->current == EOZ;
            ls->buff->buffer[n] = '\0';
            const char* token = eof ? "<eof>" : ls->buff->buffer;
            char source[0x50];
            const int line = ls->linenumber;
            lua50::lua_State* L = ls->L;
            leaf::luaO_chunkid(source, lua50::getstr(ls->source), 0x50);
            leaf::luaO_pushfstring(L, "%s:%d: %s near `%s'", source, line,
                                  "unfinished string", token);
            leaf::luaD_throw(L, lua50::LUA_ERRSYNTAX);
            __assume(0);  // luaD_throw is noreturn.
        }
        if (ls->current != '\\') {
            ls->buff->buffer[n++] = static_cast<char>(ls->current);
            nextc(ls);
            continue;
        }
        nextc(ls);
        int escaped;
        switch (ls->current) {
        case 'a': escaped = '\a'; break;
        case 'b': escaped = '\b'; break;
        case 'f': escaped = '\f'; break;
        case 'n': escaped = '\n'; break;
        case 'r': escaped = '\r'; break;
        case 't': escaped = '\t'; break;
        case 'v': escaped = '\v'; break;
        case '\n':
            ls->buff->buffer[n++] = '\n';
            leaf::inclinenumber(ls);
            continue;
        case EOZ:
            // The next iteration diagnoses the EOF, without consuming it.
            continue;
        default:
            if (!is_digit(ls->current)) {
                ls->buff->buffer[n++] = static_cast<char>(ls->current);
                nextc(ls);
                continue;
            }
            escaped = 0;
            int digits = 0;
            do {
                escaped = escaped * 10 + ls->current - '0';
                nextc(ls);
                ++digits;
            } while (digits < 3 && is_digit(ls->current));
            if (escaped > 255) {
                ls->buff->buffer[n++] = '\0';
                leaf::lexerror(ls, "escape sequence too large", ls->buff->buffer);
            }
            ls->buff->buffer[n++] = static_cast<char>(escaped);
            continue;
        }
        ls->buff->buffer[n++] = static_cast<char>(escaped);
        nextc(ls);
    }
    // The preceding five-byte room check also covers the delimiter and NUL.
    ls->buff->buffer[n] = static_cast<char>(ls->current);
    nextc(ls);
    ls->buff->buffer[n + 1] = '\0';
    seminfo->ts = leaf::luaS_newlstr(ls->L, ls->buff->buffer + 1, n - 1);
}
REIMPL_REPLACE(0x1407bf0b0, leaf::read_string);

// llex.c llex. The switch at 0x1407be102 uses byte map 0x1407be8a0
// and RVA table 0x1407be874. All unlisted bytes take the ctype path.
int llex(LexState* ls, SemInfo* seminfo) {
    for (;;) {
        switch (ls->current) {
        case '\n':
            leaf::inclinenumber(ls);
            continue;
        case '-':
            nextc(ls);
            if (ls->current != '-') return '-';
            nextc(ls);
            if (ls->current == '[') {
                nextc(ls);
                if (ls->current == '[') {
                    leaf::read_long_string(ls, nullptr);
                    continue;
                }
            }
            while (ls->current != '\n' && ls->current != EOZ) nextc(ls);
            continue;
        case '[':
            nextc(ls);
            if (ls->current != '[') return '[';
            leaf::read_long_string(ls, seminfo);
            return TK_STRING;
        case '=':
            nextc(ls);
            if (ls->current != '=') return '=';
            nextc(ls);
            return TK_EQ;
        case '<':
            nextc(ls);
            if (ls->current != '=') return '<';
            nextc(ls);
            return TK_LE;
        case '>':
            nextc(ls);
            if (ls->current != '=') return '>';
            nextc(ls);
            return TK_GE;
        case '~':
            nextc(ls);
            if (ls->current != '=') return '~';
            nextc(ls);
            return TK_NE;
        case '\'':
        case '"':
            leaf::read_string(ls, ls->current, seminfo);
            return TK_STRING;
        case '.':
            nextc(ls);
            if (ls->current == '.') {
                nextc(ls);
                if (ls->current != '.') return TK_CONCAT;
                nextc(ls);
                return TK_DOTS;
            }
            if (!is_digit(ls->current)) return '.';
            leaf::read_numeral(ls, 1, seminfo);
            return TK_NUMBER;
        case EOZ:
            return TK_EOS;
        default:
            if (is_space(ls->current)) {
                nextc(ls);
                continue;
            }
            if (is_digit(ls->current)) {
                leaf::read_numeral(ls, 0, seminfo);
                return TK_NUMBER;
            }
            if (is_alpha(ls->current) || ls->current == '_') {
                std::size_t n = 0;
                ensure_room(ls, n);
                do {
                    ensure_room(ls, n);
                    ls->buff->buffer[n++] = static_cast<char>(ls->current);
                    nextc(ls);
                } while (is_alnum(ls->current) || ls->current == '_');
                ls->buff->buffer[n] = '\0';
                lua50::TString* ts = leaf::luaS_newlstr(ls->L, ls->buff->buffer, n);
                if (ts->reserved != 0) return ts->reserved + 0x100;
                seminfo->ts = ts;
                return TK_NAME;
            }
            const int c = ls->current;
            if (is_control(c)) {
                const char* token = leaf::luaO_pushfstring(ls->L, "char(%d)", c);
                leaf::lexerror(ls, "invalid control char", token);
            }
            nextc(ls);
            return c;
        }
    }
}
REIMPL_REPLACE(0x1407be0c0, leaf::llex);

// lparser.c statement. The dispatch at 0x1407cac61 uses the twenty RVA
// entries at 0x1407cb3cc; every other token is an expression statement.
int statement(LexState* ls) {
    const int line = ls->linenumber;
    switch (ls->t.token) {
    case TK_IF: {
        FuncState* fs = ls->fs;
        int escapelist = -1;
        expdesc v;
        leaf::test_then_block(ls, &v);
        while (ls->t.token == TK_ELSEIF) {
            const int jump = leaf::luaK_jump(fs);
            leaf::luaK_concat(fs, &escapelist, jump);
            leaf::luaK_patchtohere(fs, v.f);
            leaf::test_then_block(ls, &v);
        }
        if (ls->t.token == TK_ELSE) {
            const int jump = leaf::luaK_jump(fs);
            leaf::luaK_concat(fs, &escapelist, jump);
            leaf::luaK_patchtohere(fs, v.f);
            next_token(ls);
            FuncState* elsefs = ls->fs;
            BlockCnt bl;
            enterblock(elsefs, &bl, 0);
            leaf::statlist(ls);
            leaf::leaveblock(elsefs);
        } else {
            leaf::luaK_concat(fs, &escapelist, v.f);
        }
        leaf::luaK_patchtohere(fs, escapelist);
        leaf::check_match(ls, TK_END, TK_IF, line);
        break;
    }
    case TK_WHILE:
        leaf::whilestat(ls, line);
        break;
    case TK_DO:
        next_token(ls);
        leaf::block(ls);
        leaf::check_match(ls, TK_END, TK_DO, line);
        break;
    case TK_FOR: {
        FuncState* fs = ls->fs;
        BlockCnt bl;
        enterblock(fs, &bl, 0);
        next_token(ls);
        if (ls->t.token != TK_NAME)
            leaf::luaX_syntaxerror(ls, "<name> expected");
        lua50::TString* name = ls->t.seminfo.ts;
        next_token(ls);
        switch (ls->t.token) {
        case ',':
        case TK_IN:
            leaf::forlist(ls, name);
            break;
        case '=':
            leaf::fornum(ls, name, line);
            break;
        default:
            leaf::luaX_syntaxerror(ls, "`=' or `in' expected");
            break;
        }
        leaf::check_match(ls, TK_END, TK_FOR, line);
        leaf::leaveblock(fs);
        break;
    }
    case TK_REPEAT: {
        FuncState* fs = ls->fs;
        const int repeat_init = leaf::luaK_getlabel(fs);
        BlockCnt loop;
        enterblock(fs, &loop, 1);
        next_token(ls);
        FuncState* bodyfs = ls->fs;
        BlockCnt scope;
        enterblock(bodyfs, &scope, 0);
        leaf::statlist(ls);
        leaf::leaveblock(bodyfs);
        leaf::check_match(ls, TK_UNTIL, TK_REPEAT, line);
        expdesc v;
        leaf::subexpr(ls, &v, -1);
        if (v.k == lua50::VNIL) v.k = lua50::VFALSE;
        leaf::luaK_goiftrue(ls->fs, &v);
        leaf::luaK_patchtohere(ls->fs, v.t);
        leaf::luaK_patchlist(fs, v.f, repeat_init);
        leaf::leaveblock(fs);
        break;
    }
    case TK_FUNCTION:
        leaf::funcstat(ls, line);
        break;
    case TK_LOCAL:
        next_token(ls);
        if (ls->t.token == TK_FUNCTION) {
            next_token(ls);
            FuncState* fs = ls->fs;
            if (ls->t.token != TK_NAME)
                leaf::luaX_syntaxerror(ls, "<name> expected");
            lua50::TString* name = ls->t.seminfo.ts;
            next_token(ls);
            leaf::new_localvar(ls, name, 0);
            expdesc var;
            var.k = lua50::VLOCAL;
            var.info = fs->freereg;
            var.t = var.f = -1;
            leaf::luaK_reserveregs(fs, 1);
            FuncState* localfs = ls->fs;
            const int active = localfs->nactvar++;
            localfs->f->locvars[localfs->actvar[active]].startpc = localfs->pc;
            expdesc b;
            leaf::body(ls, &b, 0, ls->linenumber);
            leaf::luaK_storevar(fs, &var, &b);
            fs->f->locvars[fs->actvar[fs->nactvar - 1]].startpc = fs->pc;
        } else {
            leaf::localstat(ls);
        }
        break;
    case TK_RETURN: {
        FuncState* fs = ls->fs;
        next_token(ls);
        int first;
        int nret;
        if (block_follow(ls->t.token) || ls->t.token == ';') {
            first = 0;
            nret = 0;
        } else {
            expdesc v;
            nret = 1;
            leaf::subexpr(ls, &v, -1);
            while (ls->t.token == ',') {
                next_token(ls);
                leaf::luaK_exp2nextreg(ls->fs, &v);
                leaf::subexpr(ls, &v, -1);
                ++nret;
            }
            if (v.k == lua50::VCALL) {
                leaf::luaK_setcallreturns(fs, &v, -1);
                if (nret == 1) {
                    // Preserve the original opcode mask, including bits it keeps.
                    lua50::Instruction& instruction = fs->f->code[v.info];
                    instruction = (instruction & 0xffffffdau) | 0x1au;
                }
                first = fs->nactvar;
                nret = -1;
            } else if (nret == 1) {
                first = leaf::luaK_exp2anyreg(fs, &v);
            } else {
                leaf::luaK_exp2nextreg(fs, &v);
                first = fs->nactvar;
            }
        }
        leaf::luaK_codeABC(fs, 0x1b, first, nret + 1, 0);
        return 1;
    }
    case TK_BREAK: {
        FuncState* fs = ls->fs;
        auto* bl = reinterpret_cast<BlockCnt*>(fs->bl);
        int upval = 0;
        next_token(ls);
        while (bl != nullptr && bl->isbreakable == 0) {
            upval |= bl->upval;
            bl = bl->previous;
        }
        if (bl == nullptr)
            leaf::luaX_syntaxerror(ls, "no loop to break");
        if (upval != 0) leaf::luaK_codeABC(fs, 0x21, bl->nactvar, 0, 0);
        const int jump = leaf::luaK_jump(fs);
        // 0x1407cb358 passes &bl->breaklist (+8), not the block itself.
        leaf::luaK_concat(fs, &bl->breaklist, jump);
        return 1;
    }
    default: {
        FuncState* fs = ls->fs;
        LHS_assign v;
        leaf::suffixedexp(ls, &v.v);
        if (v.v.k == lua50::VCALL) {
            leaf::luaK_setcallreturns(fs, &v.v, 0);
        } else {
            v.prev = nullptr;
            leaf::restassign(ls, &v, 1);
        }
        break;
    }
    }
    return 0;
}
REIMPL_REPLACE(0x1407cac20, leaf::statement);

}  // namespace leaf
