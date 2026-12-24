#include <cctype>
#include <cstring>
// lstrlib.c gsub helpers and str_gsub. add_value (0x1407d3820) is the stock
// add_value(ms, b, s, e) with the replacement-string loop (stock add_s) inlined;
// this build has no table case and does not test the result with lua_toboolean.

#include "leaf_api_lua_w.hpp"
#include "lua_w_match.hpp"

#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>

namespace {

using lua_w::CAP_UNFINISHED;
using lua_w::Image_String;
using lua_w::LuaLBuffer;
using lua_w::MatchState;

// luaL_addchar: the buffer is flushed (luaL_prepbuffer) when it is full, and
// the store reloads b->p because prepbuffer changes it.
void Add_Char(LuaLBuffer* b, char c) {
    if (b->p >= b->buffer + 0x200) leaf::luaL_prepbuffer(b);
    *b->p++ = c;
}

}  // namespace

namespace leaf {

// add_value: appends the replacement for the match s..e to b. A string or number
// replacement is expanded with %0-%9 captures and %% (the stock add_s loop); a
// '%' followed by a non-digit adds the character after it. Any other replacement
// is called with the captures and its string result is appended; a non-string
// result is popped.
void add_value(void* msp, void* bp, const char* s, const char* e) {
    auto* ms = static_cast<MatchState*>(msp);
    auto* b = static_cast<LuaLBuffer*>(bp);
    lua50::lua_State* L = ms->L;
    if (lua_isstring(L, 3) == 0) {
        lua_pushvalue(L, 3);
        const int n = push_captures(ms, s, e);
        lua_call(L, n, 1);
        if (lua_isstring(L, -1) != 0) {
            luaL_addvalue(b);
        } else {
            lua_settop(L, -2);
        }
        return;
    }
    const char* news = lua_tostring(L, 3);
    const std::size_t len = lua_strlen(L, 3);
    for (std::size_t i = 0; i < len; ++i) {
        const unsigned char c = static_cast<unsigned char>(news[i]);
        if (c != '%') {
            Add_Char(b, static_cast<char>(c));
            continue;
        }
        ++i;  // the character after '%'
        const unsigned char next = static_cast<unsigned char>(news[i]);
        if (std::isdigit(static_cast<int>(next)) == 0) {  // isdigit
            Add_Char(b, static_cast<char>(next));  // '%%' gives '%'; other characters are kept
        } else {
            const int k = static_cast<int>(static_cast<signed char>(news[i])) - '1';
            if (k < 0 || k >= ms->level || ms->capture[k].len == CAP_UNFINISHED) {
                luaL_error(L, "invalid capture index");  // invalid capture index
            }
            push_onecapture(ms, k);
            luaL_addvalue(b);
        }
    }
}
REIMPL_REPLACE(0x1407d3820, add_value);

// lstrlib.c str_gsub: str_gsub(s, pattern, repl [, max_n]). Returns the new string
// and the number of substitutions. A leading '^' anchors the pattern.
int str_gsub(lua50::lua_State* L) {
    std::size_t srcl = 0;
    const char* src = luaL_checklstring(L, 1, &srcl);
    const char* p = luaL_checklstring(L, 2, nullptr);
    const int max_s = static_cast<int>(luaL_optnumber(L, 4, static_cast<double>(srcl + 1)));
    const unsigned char first = static_cast<unsigned char>(*p);
    if (first == '^') ++p;
    const bool anchor = first == '^';
    int n = 0;
    if (lua_gettop(L) < 3 || (lua_isstring(L, 3) == 0 && lua_type(L, 3) != 6)) {  // LUA_TFUNCTION
        luaL_argerror(L, 3, "string or function expected");  // string or function expected
    }
    LuaLBuffer b;
    luaL_buffinit(L, &b);
    MatchState ms;
    ms.src_init = src;
    ms.src_end = src + srcl;
    ms.L = L;
    while (n < max_s) {
        ms.level = 0;
        const char* e = match(&ms, src, p);
        if (e != nullptr) {
            ++n;
            add_value(&ms, &b, src, e);
        }
        if (e != nullptr && e > src) {
            src = e;
        } else if (src < ms.src_end) {
            Add_Char(&b, *src++);
        } else {
            break;
        }
        if (anchor) break;
    }
    luaL_addlstring(&b, src, static_cast<std::size_t>(ms.src_end - src));
    luaL_pushresult(&b);
    lua_pushnumber(L, static_cast<double>(n));
    return 2;
}
REIMPL_REPLACE(0x1407d3160, str_gsub);

}  // namespace leaf
