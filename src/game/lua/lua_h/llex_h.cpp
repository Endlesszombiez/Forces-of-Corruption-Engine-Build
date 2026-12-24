#include <cctype>
#include <cstdlib>
#include "leaf_api_lua_h.hpp"
#include "core/hook.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"

#include <cstddef>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

// llex.c of Lua 5.0.2 as linked into StarWarsG.exe. The token numbers are the
// ones the original code compares against: FIRST_RESERVED is 257, the reserved
// words are 257..277, TK_NAME 0x116 (its text is seminfo.ts), 0x11d and 0x11e
// (their text is the scanner buffer) and TK_EOS 0x11f ("<eof>").
// Not recovered: llex (0x1407be0c0), read_string (0x1407bf0b0).

namespace {

using lua50::LexState;
using lua50::lua_State;
using lua50::Mbuffer;
using lua50::SemInfo;
using lua50::TString;
using lua50::ZIO;

constexpr int FIRST_RESERVED = 0x101;
constexpr int NUM_RESERVED = 21;
constexpr int TK_NAME = 0x116;
constexpr int TK_NUMBER = 0x11d;
constexpr int TK_STRING = 0x11e;
constexpr int TK_EOS = 0x11f;
constexpr int EOZ = -1;
constexpr int MAX_INT = 0x7ffffffd;  // llimits.h: INT_MAX - 2 (the check is "> MAX_INT")
constexpr int LUA_ERRSYNTAX = 3;
constexpr std::size_t LUA_MINBUFFER = 0x20;
constexpr std::size_t LUA_IDSIZE = 0x50;
constexpr int FIXEDMARK = 0x10;

// Original routines this file calls (not recovered by this group):
// luaD_throw 0x1407bc470, luaO_chunkid 0x1407c3190, and the CRT ctype test
// isdigit 0x140780dc0. luaZ_fill, luaZ_openspace, luaO_pushfstring, luaO_str2d
// and luaS_newlstr are recovered elsewhere and called directly.

// All 31 token spellings recovered from the matching FoC image.
const char* const* luaX_tokens() {
    static constexpr const char* tokens[] = {
        "and", "break", "do", "else", "elseif", "end", "false", "for", "function", "if", "in", "local", "nil", "not", "or", "repeat", "return", "then", "true", "until", "while", "*name", "..", "...", "==", ">=", "<=", "~=", "*number", "*string", "<eof>"
    };
    return tokens;
}

// zgetc (lzio.h): n-- > 0 ? *p++ : luaZ_fill(z). The count is stored decremented
// before the test, as the original does.
int zgetc(ZIO* z) {
    if (z->n-- != 0) return static_cast<unsigned char>(*z->p++);
    return leaf::luaZ_fill(z);
}

// next(ls): ls->current = zgetc(ls->z).
int nextc(LexState* ls) {
    ls->current = zgetc(ls->z);
    return ls->current;
}

int is_digit(int c) { return std::isdigit(c); }

// luaZ_openspace: grows the scanner buffer to at least n bytes (32 minimum).
void open_space(lua_State* L, Mbuffer* buff, std::size_t n) { leaf::luaZ_openspace(L, buff, n); }

// Scanner store at buffer[n]: the buffer is grown to n+0x20 first when it has
// fewer than n+5 bytes. The caller advances n.
void save_at(LexState* ls, std::size_t n, int c) {
    Mbuffer* buff = ls->buff;
    if (buff->size < n + 5) open_space(ls->L, buff, n + 0x20);
    buff->buffer[n] = static_cast<char>(c);
}

// txtToken: the text lexerror quotes for a token. Names and numbers/strings
// use their stored text; everything else is luaX_token2str.
const char* txt_token(LexState* ls, int token) {
    switch (token) {
    case TK_NAME:
        return lua50::getstr(ls->t.seminfo.ts);
    case TK_NUMBER:
    case TK_STRING:
        return ls->buff->buffer;
    default:
        return leaf::luaX_token2str(ls, token);
    }
}

const char* pushfstring_fmt_percent_c() { return "%c"; }

}  // namespace

namespace leaf {

// inclinenumber: skip one newline character, count the line, and give up
// ("too many lines in a chunk") past MAX_INT. The message is built with
// luaO_pushfstring before the token text is taken, as in the original.
void inclinenumber(LexState* ls) {
    nextc(ls);
    ls->linenumber = static_cast<int>(static_cast<std::uint32_t>(ls->linenumber) + 1u);
    if (ls->linenumber > MAX_INT) {
        const char* msg = leaf::luaO_pushfstring(ls->L, "too many %s (limit=%d)",
                                                    "lines in a chunk", MAX_INT);
        lexerror(ls, msg, txt_token(ls, ls->t.token));
    }
}
REIMPL_REPLACE(0x1407bde30, leaf::inclinenumber);

// luaX_checklimit (name not confirmed; original name unknown): reports
// "too many <what> (limit=<limit>)" when val exceeds limit.
void luaX_checklimit(LexState* ls, int val, int limit, const char* what) {
    if (val > limit) {
        const char* msg = leaf::luaO_pushfstring(ls->L, "too many %s (limit=%d)", what, limit);
        lexerror(ls, msg, txt_token(ls, ls->t.token));
    }
}
REIMPL_REPLACE(0x1407bdf10, leaf::luaX_checklimit);

// lexerror: "<chunk>:<line>: <msg> near `<token>'" on the Lua stack, then a
// syntax error throw. The chunk id is at most LUA_IDSIZE bytes.
void lexerror(LexState* ls, const char* msg, const char* token) {
    char buff[LUA_IDSIZE];
    leaf::luaO_chunkid(buff, lua50::getstr(ls->source), LUA_IDSIZE);
    leaf::luaO_pushfstring(ls->L, "%s:%d: %s near `%s'", buff, ls->linenumber, msg,
                              token);
    leaf::luaD_throw(ls->L, LUA_ERRSYNTAX);
}
REIMPL_REPLACE(0x1407bdfc0, leaf::lexerror);

// luaX_init: interns each reserved word, fixes it (FIXEDMARK in marked) and
// stores its 1-based index in reserved.
void luaX_init(lua_State* L) {
    for (int i = 0; i < NUM_RESERVED; ++i) {
        const char* s = luaX_tokens()[i];
        std::size_t len = 0;
        while (s[len] != '\0') ++len;
        TString* ts = leaf::luaS_newlstr(L, s, len);
        ts->marked = static_cast<lua50::lu_byte>(ts->marked | FIXEDMARK);
        ts->reserved = static_cast<lua50::lu_byte>(i + 1);
    }
}
REIMPL_REPLACE(0x1407be050, leaf::luaX_init);

// luaX_setinput: attaches the input stream and reads the first character,
// skipping a first line that starts with '#' (Unix executable comment).
void luaX_setinput(lua_State* L, LexState* ls, ZIO* z, TString* source) {
    ls->L = L;
    ls->z = z;
    ls->fs = nullptr;
    ls->lookahead.token = TK_EOS;
    ls->linenumber = 1;
    ls->lastline = 1;
    ls->source = source;
    nextc(ls);
    if (ls->current == '#') {
        do {
            nextc(ls);
        } while (ls->current != '\n' && ls->current != EOZ);
    }
}
REIMPL_REPLACE(0x1407be920, leaf::luaX_setinput);

// luaX_syntaxerror: lexerror with the text of the current token.
void luaX_syntaxerror(LexState* ls, const char* msg) { lexerror(ls, msg, txt_token(ls, ls->t.token)); }
REIMPL_REPLACE(0x1407be9e0, leaf::luaX_syntaxerror);

// luaX_token2str: single characters are formatted with "%c", reserved words
// and the other tokens come from luaX_tokens.
const char* luaX_token2str(LexState* ls, int token) {
    if (token < FIRST_RESERVED) return leaf::luaO_pushfstring(ls->L, pushfstring_fmt_percent_c(), token);
    return luaX_tokens()[token - FIRST_RESERVED];
}
REIMPL_REPLACE(0x1407bea70, leaf::luaX_token2str);

// read_long_string: "[[ ... ]]" (and the comment form, seminfo == nullptr).
// A "[[" inside the string increments cont and each "]]" closes one level, so
// only the outermost "]]" ends it. The buffer keeps "[[" at index 0..1 and the
// closing brackets; the string itself is buffer[2 .. close-1].
void read_long_string(LexState* ls, SemInfo* seminfo) {
    int cont = 0;
    Mbuffer* buff = ls->buff;
    if (buff->size < 5) open_space(ls->L, buff, LUA_MINBUFFER);
    buff->buffer[0] = '[';
    buff->buffer[1] = static_cast<char>(ls->current);  // the second '['
    nextc(ls);
    std::size_t n = 2;
    if (ls->current == '\n') inclinenumber(ls);  // a newline right after the opener is not kept
    for (;;) {
        if (ls->buff->size < n + 5) open_space(ls->L, ls->buff, n + 0x20);
        const int c = ls->current;
        if (c == EOZ) {
            ls->buff->buffer[n] = '\0';
            const char* msg = seminfo ? "unfinished long string" : "unfinished long comment";
            lexerror(ls, msg, luaX_tokens()[TK_EOS - FIRST_RESERVED]);
        }
        if (c == '\n') {
            // A newline is stored as '\n'; comments reset the buffer instead of keeping it.
            ls->buff->buffer[n] = '\n';
            inclinenumber(ls);
            n = seminfo ? n + 1 : 0;
            continue;
        }
        ls->buff->buffer[n] = static_cast<char>(c);
        if (c == '[') {
            nextc(ls);
            if (ls->current == '[') {
                ++cont;
                ls->buff->buffer[n + 1] = '[';
                nextc(ls);
                n += 2;
            } else {
                n += 1;
            }
            continue;
        }
        if (c == ']') {
            const std::size_t close = n;  // index of this ']'
            nextc(ls);
            if (ls->current != ']') {
                n = close + 1;
                continue;
            }
            ls->buff->buffer[close + 1] = ']';
            nextc(ls);  // the character after "]]"
            if (cont == 0) {
                ls->buff->buffer[close + 2] = '\0';
                if (seminfo) seminfo->ts = leaf::luaS_newlstr(ls->L, ls->buff->buffer + 2, close - 2);
                return;
            }
            --cont;
            n = close + 2;
            continue;
        }
        nextc(ls);
        n += 1;
    }
}
REIMPL_REPLACE(0x1407beaa0, leaf::read_long_string);

// read_numeral: scans a number (decimal point, exponent) into the buffer and
// converts it with luaO_str2d. dot is set when the caller already consumed a
// leading '.', which then becomes buffer[0]. Two dots in a row are reported as
// an ambiguous concatenation.
void read_numeral(LexState* ls, int dot, SemInfo* seminfo) {
    Mbuffer* buff = ls->buff;
    if (buff->size < 5) open_space(ls->L, buff, LUA_MINBUFFER);
    if (dot != 0) ls->buff->buffer[0] = '.';
    std::size_t n = dot != 0 ? 1 : 0;
    while (is_digit(ls->current)) {
        save_at(ls, n, ls->current);
        ++n;
        nextc(ls);
    }
    std::size_t m = n;
    if (ls->current == '.') {
        ls->buff->buffer[n] = '.';  // room is guaranteed by the saves above
        m = n + 1;
        nextc(ls);
        if (ls->current == '.') {
            ls->buff->buffer[m] = '.';
            nextc(ls);
            ls->buff->buffer[n + 2] = '\0';
            m = n + 3;
            lexerror(ls, "ambiguous syntax (decimal point x string concatenation)", ls->buff->buffer);
        }
    }
    while (is_digit(ls->current)) {
        save_at(ls, m, ls->current);
        ++m;
        nextc(ls);
    }
    if (ls->current == 'E' || ls->current == 'e') {
        ls->buff->buffer[m] = static_cast<char>(ls->current);  // written without a room check, as the original
        std::size_t k = m + 1;
        nextc(ls);
        if (ls->current == '+' || ls->current == '-') {
            ls->buff->buffer[k] = static_cast<char>(ls->current);
            k = m + 2;
            nextc(ls);
        }
        m = k;
        while (is_digit(ls->current)) {
            save_at(ls, m, ls->current);
            ++m;
            nextc(ls);
        }
    }
    ls->buff->buffer[m] = '\0';
    if (leaf::luaO_str2d(ls->buff->buffer, &seminfo->r) == 0)
        lexerror(ls, "malformed number", ls->buff->buffer);
}
REIMPL_REPLACE(0x1407bed50, leaf::read_numeral);

}  // namespace leaf
