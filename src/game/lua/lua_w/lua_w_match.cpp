#include <cctype>
#include <cstring>
// lstrlib.c pattern matcher, part 1: match_class, matchbracketclass, max_expand
// (the original's address 0x1407d43c0 holds max_expand with singlematch inlined
// into its loop) and match. Byte classification uses the native CRT.

#include "game/foundation/byte_compare.hpp"
#include "leaf_api_lua_w.hpp"
#include "lua_w_match.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>

namespace {

using lua_w::CAP_POSITION;
using lua_w::CAP_UNFINISHED;
using lua_w::Image_String;
using lua_w::Is_Null;
using lua_w::MatchState;

// singlematch (inlined by the compiler into max_expand in the original): does
// the single-character class at p match the subject character at s? ep is the
// end of the class. The original tests the bytes unsigned.
bool Single_Match(const char* s, const char* p, const char* ep) {
    const unsigned char pc = static_cast<unsigned char>(*p);
    const int c = static_cast<unsigned char>(*s);
    if (pc == '%') return leaf::match_class(c, static_cast<int>(p[1])) != 0;
    if (pc == '.') return true;
    if (pc == '[') return leaf::matchbracketclass(c, p, ep - 1) != 0;
    return pc == c;
}

}  // namespace

namespace leaf {

// lstrlib.c match_class: the class letter cl ('a', 'd', ...) selects the C
// library ctype function; an upper-case letter negates the result. The ctype
// results are returned as they are (not normalised to 0/1), as the original does.
int match_class(int c, int cl) {
    int res;
    switch (std::tolower(cl)) {  // tolower
        case 'a': res = std::isalpha(c); break;  // isalpha
        case 'c': res = std::iscntrl(c); break;  // iscntrl
        case 'd': res = std::isdigit(c); break;  // isdigit
        case 'l': res = std::islower(c); break;  // islower
        case 'p': res = std::ispunct(c); break;  // ispunct
        case 's': res = std::isspace(c); break;  // isspace
        case 'u': res = std::isupper(c); break;  // isupper
        case 'w': res = std::isalnum(c); break;  // isalnum
        case 'x': res = std::isxdigit(c); break;  // isxdigit
        case 'z': res = (c == 0) ? 1 : 0; break;  // deprecated: \0 class
        default: return cl == c;
    }
    if (std::islower(cl) != 0) return res;  // islower(cl)
    return res == 0 ? 1 : 0;
}
REIMPL_REPLACE(0x1407d4090, match_class);

// lstrlib.c matchbracketclass: [set] with ranges (a-z) and %classes; ec points
// at the closing ']'. Returns sig (1 normally, 0 after '^') when c is in the set,
// and !sig otherwise.
int matchbracketclass(int c, const char* p, const char* ec) {
    const bool negate = p[1] == '^';
    const int sig = negate ? 0 : 1;
    if (negate) ++p;
    for (++p; p < ec; ++p) {
        const unsigned char pc = static_cast<unsigned char>(*p);
        if (pc == '%') {
            ++p;
            if (match_class(c, static_cast<int>(*p)) != 0) return sig;
        } else if (p[1] == '-' && p + 2 < ec) {
            p += 2;
            if (static_cast<int>(pc) <= c && c <= static_cast<int>(static_cast<unsigned char>(*p))) return sig;
        } else if (static_cast<int>(pc) == c) {
            return sig;
        }
    }
    return negate ? 1 : 0;  // !sig
}
REIMPL_REPLACE(0x1407d41e0, matchbracketclass);

// lstrlib.c max_expand: greedy repetition of the single-character class at p,
// then the rest of the pattern (from ep + 1) with the longest count that matches.
const char* max_expand(void* msp, const char* s, const char* p, const char* ep) {
    auto* ms = static_cast<MatchState*>(msp);
    int i = 0;
    while (s + i < ms->src_end && Single_Match(s + i, p, ep)) ++i;
    if (i < 0) return nullptr;
    do {
        const char* res = match(ms, s + i, ep + 1);
        if (res != nullptr) return res;
        --i;
    } while (i >= 0);
    return nullptr;
}
REIMPL_REPLACE(0x1407d43c0, max_expand);

// lstrlib.c match. The original's `goto init` tail calls are the loop below; the
// min_expand loop (the '-' suffix) is inline in the original too.
const char* match(void* msp, const char* s, const char* p) {
    auto* ms = static_cast<MatchState*>(msp);
    for (;;) {
        const char pc = *p;
        if (pc == '\0') return s;  // end of pattern
        if (pc == '$' && p[1] == '\0') {  // anchor at the end of the subject
            return s == ms->src_end ? s : nullptr;
        }
        if (pc == '(') {  // start capture
            if (p[1] != ')') return start_capture(ms, s, p + 1, CAP_UNFINISHED);
            return start_capture(ms, s, p + 2, CAP_POSITION);
        }
        if (pc == ')') {  // end capture: close the innermost open capture
            int level = ms->level - 1;
            if (level < 0) luaL_error(ms->L, "invalid pattern capture");  // invalid pattern capture
            while (ms->capture[level].len != CAP_UNFINISHED) {
                if (--level < 0) luaL_error(ms->L, "invalid pattern capture");  // invalid pattern capture
            }
            ms->capture[level].len = static_cast<int>(s - ms->capture[level].init);
            const char* res = match(ms, s, p + 1);
            if (res == nullptr) {
                ms->capture[level].len = CAP_UNFINISHED;
                return nullptr;
            }
            return res;
        }
        if (pc == '%') {
            const unsigned char c1 = static_cast<unsigned char>(p[1]);
            if (c1 == 'b') {  // balanced pair %bxy
                if (p[2] == '\0' || p[3] == '\0') luaL_error(ms->L, "unbalanced pattern");  // unbalanced pattern
                const unsigned char open = static_cast<unsigned char>(p[2]);
                const unsigned char close = static_cast<unsigned char>(p[3]);
                if (static_cast<unsigned char>(*s) != open) return nullptr;
                ++s;
                int cont = 1;
                if (s >= ms->src_end) return nullptr;
                do {
                    const unsigned char ch = static_cast<unsigned char>(*s);
                    if (ch == close) {
                        if (--cont == 0) {
                            ++s;
                            if (Is_Null(s)) return nullptr;
                            p += 4;
                            goto next_pattern;
                        }
                    } else if (ch == open) {
                        ++cont;
                    }
                    ++s;
                } while (s < ms->src_end);
                return nullptr;
            }
            if (c1 == 'f') {  // frontier %f[set]
                p += 2;
                if (*p != '[') luaL_error(ms->L, "missing `[' after `%%f' in pattern");  // missing [ after %f
                const char* ep = classEnd(ms, p);
                const unsigned char previous = (s == ms->src_init) ? 0 : static_cast<unsigned char>(s[-1]);
                if (matchbracketclass(previous, p, ep - 1) != 0) return nullptr;
                if (matchbracketclass(static_cast<unsigned char>(*s), p, ep - 1) == 0) return nullptr;
                p = ep;
                continue;
            }
            if (std::isdigit(static_cast<int>(c1)) != 0) {  // isdigit: %0-%9 back reference
                const int k = static_cast<int>(p[1]) - '1';
                if (k < 0 || k >= ms->level || ms->capture[k].len == CAP_UNFINISHED) {
                    luaL_error(ms->L, "invalid capture index");  // invalid capture index
                }
                const std::size_t len = static_cast<std::size_t>(static_cast<std::int64_t>(ms->capture[k].len));
                if (static_cast<std::size_t>(ms->src_end - s) < len) return nullptr;
                if (foundation::Compare_Byte_Spans( ms->capture[k].init, s, len) != 0) return nullptr;  // memcmp
                s += len;
                if (Is_Null(s)) return nullptr;
                p += 2;
                continue;
            }
            // other %x: falls through to the default single-character case
        }
        {  // default: a single-character class with an optional suffix
            const char* ep = classEnd(ms, p);
            bool matched = false;
            if (s < ms->src_end) {
                const unsigned char pcu = static_cast<unsigned char>(*p);
                const int sc = static_cast<unsigned char>(*s);
                if (pcu == '%') {
                    matched = match_class(sc, static_cast<int>(p[1])) != 0;
                } else if (pcu != '.') {
                    if (pcu == '[') {
                        matched = matchbracketclass(sc, p, ep - 1) != 0;
                    } else {
                        matched = pcu == sc;
                    }
                } else {
                    matched = true;
                }
            }
            switch (*ep) {
                case '*':
                    return max_expand(ms, s, p, ep);
                case '+':
                    if (!matched) return nullptr;
                    return max_expand(ms, s + 1, p, ep);
                case '-': {  // min_expand
                    const char* res = match(ms, s, ep + 1);
                    if (res != nullptr) return res;
                    for (;;) {
                        if (s >= ms->src_end) return nullptr;
                        const unsigned char pcu = static_cast<unsigned char>(*p);
                        const int sc = static_cast<unsigned char>(*s);
                        if (pcu == '%') {
                            if (match_class(sc, static_cast<int>(p[1])) == 0) return nullptr;
                        } else if (pcu != '.') {
                            int ok = pcu == '[' ? matchbracketclass(sc, p, ep - 1) : static_cast<int>(pcu == sc);
                            if (ok == 0) return nullptr;
                        }
                        ++s;
                        res = match(ms, s, ep + 1);
                        if (res != nullptr) return res;
                    }
                }
                case '?': {
                    if (matched) {
                        const char* res = match(ms, s + 1, ep + 1);
                        if (res != nullptr) return res;
                    }
                    p = ep + 1;
                    continue;
                }
                default:
                    if (!matched) return nullptr;
                    ++s;
                    p = ep;
                    continue;
            }
        }
    next_pattern:;
    }
}
REIMPL_REPLACE(0x1407d3c60, match);

}  // namespace leaf
