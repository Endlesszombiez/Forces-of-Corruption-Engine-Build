#include "leaf_api_lua_v.hpp"
#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <cstring>
#include <cstdarg>
#include <cstddef>
#include <cstdint>

namespace {

// Image strings of lobject.c's luaO_chunkid (PRE, RETS, POS and the strcspn set).
const char* chunk_pre() { return "[string \""; }     // "[string \"" (9 chars)
const char* chunk_rets() { return "..."; }    // "..."
const char* chunk_pos() { return "\"]"; }     // "\"]"
const char* chunk_newline() { return "\012"; }  // "\n" (the only stop set)

// strcpy and strcat as the original inlines them: copy including the NUL.
void lv_str_copy(char* dst, const char* src) {
    while ((*dst++ = *src++) != '\0') {
    }
}

void lv_str_cat(char* dst, const char* src) {
    while (*dst != '\0') ++dst;
    lv_str_copy(dst, src);
}

std::size_t lv_str_len(const char* s) {
    std::size_t n = 0;
    while (s[n] != '\0') ++n;
    return n;
}

}  // namespace

namespace leaf {

// lobject.c: luaO_chunkid (5.0.2). Builds the printable name of a chunk for error
// messages: "=name" is the name itself, "@file" is the file name (its tail when too
// long, after "..."), and anything else is [string "first line..."]. The reserved
// space is bufflen (an int in the original); the constants 8 and 17 are the sizes
// the binary subtracts for the "..." and for " [string \"...\"] " respectively.
void luaO_chunkid(char* out, const char* source, int bufflen) {
    if (*source == '=') {
        std::strncpy( out, source + 1, static_cast<std::size_t>(static_cast<std::int64_t>(bufflen)));
        out[bufflen - 1] = '\0';
        return;
    }
    if (*source == '@') {
        source++;  // skip the '@'
        bufflen -= 8;
        std::int32_t l = static_cast<std::int32_t>(lv_str_len(source));
        out[0] = '\0';
        if (l > bufflen) {
            source += l - bufflen;  // keep the tail of the file name
            lv_str_cat(out, chunk_rets());
        }
        lv_str_cat(out, source);
        return;
    }
    // [string "first line..."]: stop at the first newline (strcspn with "\n").
    std::size_t len = std::strcspn( source, chunk_newline());
    std::int32_t room = bufflen - 17;
    std::int32_t n = static_cast<std::int32_t>(len);
    if (n > room) n = room;  // cmovle: the smaller of len and room
    lv_str_copy(out, chunk_pre());
    if (source[n] != '\0') {
        std::strncat( out, source, static_cast<std::size_t>(static_cast<std::int64_t>(n)));  // strncat
        lv_str_cat(out, chunk_rets());
    } else {
        lv_str_cat(out, source);
    }
    lv_str_cat(out, chunk_pos());
}
REIMPL_REPLACE(0x1407c3190, leaf::luaO_chunkid);


// lobject.c: pushlstr as the format parser uses it (stored at L->top, one stack slot
// checked with luaD_checkstack, then L->top moved up by one slot). The slot is
// written before the string is made, as the original does.
void push_lstring(lua50::lua_State* L, const char* str, std::size_t len) {
    L->top->tt = lua50::LUA_TSTRING;
    L->top->value.gc = reinterpret_cast<lua50::GCObject*>(luaS_newlstr(L, str, len));
    if (L->stack_last - L->top <= 1) luaD_growstack(L, 1);
    L->top = L->top + 1;
}

// lobject.c: luaO_pushvfstring (5.0.2 format parser). Pushes the literal text up to
// each '%' as a string, then the conversion: %s (a C string, through pushstr), %c (one
// char, the string is as long as strlen says), %d (an int as a number), %f (a double
// as a number), %% (a percent sign). Any other conversion pushes nothing. The pieces
// are concatenated and the result's characters are returned.
const char* luaO_pushvfstring(lua50::lua_State* L, const char* fmt, va_list argp) {
    int n = 1;
    push_lstring(L, "", 0);  // "" (empty string as the first piece)
    const char* e = std::strchr( fmt, 0x25);  // strchr(fmt, '%')
    while (e != nullptr) {
        push_lstring(L, fmt, static_cast<std::size_t>(e - fmt));
        switch (static_cast<signed char>(e[1])) {
        case '%':
            push_lstring(L, "%", 1);  // "%"
            break;
        case 'c': {
            char buff[2];
            buff[0] = static_cast<char>(va_arg(argp, int));
            buff[1] = '\0';
            std::size_t len = 0;
            while (buff[len] != '\0') ++len;  // the original takes strlen of the one-char buffer
            push_lstring(L, buff, len);
            break;
        }
        case 'd': {
            L->top->tt = lua50::LUA_TNUMBER;
            L->top->value.n = static_cast<lua50::lua_Number>(va_arg(argp, int));
            if (L->stack_last - L->top <= 1) luaD_growstack(L, 1);
            L->top = L->top + 1;
            break;
        }
        case 'f': {
            L->top->tt = lua50::LUA_TNUMBER;
            L->top->value.n = va_arg(argp, double);
            if (L->stack_last - L->top <= 1) luaD_growstack(L, 1);
            L->top = L->top + 1;
            break;
        }
        case 's':
            pushstr(L, va_arg(argp, const char*));  // lua_i: stores, checks the stack and moves top itself
            break;
        default:
            break;  // unknown conversion: nothing pushed (the original has no error here)
        }
        n += 2;
        fmt = e + 2;
        e = std::strchr( fmt, 0x25);
    }
    std::size_t tail = 0;
    while (fmt[tail] != '\0') ++tail;
    push_lstring(L, fmt, tail);
    luaV_concat(L, n + 1, static_cast<int>(L->top - L->base) - 1);
    L->top -= n;
    return getstr(reinterpret_cast<lua50::TString*>(L->top[-1].value.gc));
}
REIMPL_REPLACE(0x1407c33d0, leaf::luaO_pushvfstring);

}  // namespace leaf
