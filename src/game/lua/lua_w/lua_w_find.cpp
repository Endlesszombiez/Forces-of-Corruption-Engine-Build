#include <cctype>
#include <cstring>
// lstrlib.c string.find (str_find_aux with find = 1, inlined in the original at
// 0x1407d2de0) and the gmatch iterator gmatch_aux (0x1407d39b0).

#include "game/foundation/byte_compare.hpp"
#include "leaf_api_lua_w.hpp"
#include "lua_w_match.hpp"

#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>

namespace {

using lua_w::CAP_UNFINISHED;
using lua_w::Image_String;
using lua_w::MatchState;

// lua_upvalueindex(i) in lapi.h / lauxlib.h: LUA_GLOBALSINDEX - i.
constexpr int Upvalue_Index(int i) { return lua50::LUA_GLOBALSINDEX - i; }

}  // namespace

namespace leaf {

// lstrlib.c str_find_aux(L, 1): string.find(s, pattern [, init [, plain]]).
// A pattern with no special characters, or plain = true, is searched with the
// memchr/memcmp loop of lmemfind. Otherwise the pattern matcher runs at each
// start position (only the first one when the pattern is anchored with '^').
int str_find(lua50::lua_State* L) {
    std::size_t l1 = 0;
    const char* s = luaL_checklstring(L, 1, &l1);
    std::size_t l2 = 0;
    const char* p = luaL_checklstring(L, 2, &l2);
    // posrelat: negative init counts from the end; then init becomes 0-based and
    // is clamped to [0, l1]. The position is 32-bit as in the original.
    int init = static_cast<int>(luaL_optnumber(L, 3, 1.0));
    if (init < 0) init = init + 1 + static_cast<int>(l1);
    init = init - 1;
    int start = 0;
    if (init >= 0) {
        start = init;
        if (l1 < static_cast<std::size_t>(static_cast<std::int64_t>(init))) start = static_cast<int>(l1);
    }
    if (lua_toboolean(L, 4) == 0 &&
        std::strpbrk(p, "^$*+?.([%-") != nullptr) {  // strpbrk "^$*+?.([%-"
        // Pattern search.
        const char first = *p;
        if (first == '^') ++p;
        MatchState ms;
        ms.src_init = s;
        ms.src_end = s + l1;
        ms.L = L;
        const char* src = s + start;
        do {
            ms.level = 0;
            const char* e = match(&ms, src, p);
            if (e != nullptr) {
                lua_pushnumber(L, static_cast<double>(static_cast<std::int64_t>(src - s) + 1));
                lua_pushnumber(L, static_cast<double>(static_cast<std::int64_t>(e - s)));
                luaL_checkstack(L, ms.level, "too many captures");  // too many captures
                if (ms.level < 1) return 2;
                for (int i = 0; i < ms.level; ++i) push_onecapture(&ms, i);
                return ms.level + 2;
            }
        } while (src < ms.src_end && (++src, first != '^'));
        lua_pushnil(L);
        return 1;
    }
    // Plain search (lmemfind). The pattern position is the byte offset into s.
    const std::size_t remaining = l1 - static_cast<std::size_t>(static_cast<std::int64_t>(start));
    const char* found = s + start;
    if (l2 == 0) {
        if (found == nullptr) {
            lua_pushnil(L);
            return 1;
        }
    } else if (l2 <= remaining) {
        const std::size_t size = l2 - 1;
        std::size_t rem = remaining - size;
        bool hit = false;
        if (rem != 0) {
            const char firstChar = *p;
            const char* cur = found;
            do {
                const char* at = static_cast<const char*>(std::memchr(cur, static_cast<int>(firstChar), rem));
                if (at == nullptr) break;
                const char* buf1 = at + 1;
                if (foundation::Compare_Byte_Spans( buf1, p + 1, size) == 0) {
                    found = at;
                    hit = true;
                    break;
                }
                rem = static_cast<std::size_t>(cur + rem - buf1);
                cur = buf1;
            } while (rem != 0);
        } else {
            hit = false;
        }
        if (!hit) {
            lua_pushnil(L);
            return 1;
        }
    } else {
        lua_pushnil(L);
        return 1;
    }
    // found: start = found - s + 1, end = found - s + l2 (as in the original, the
    // end is pushed as a signed or, if negative, unsigned value).
    lua_pushnumber(L, static_cast<double>(static_cast<std::int64_t>(found - s) + 1));
    const std::uint64_t endv = static_cast<std::uint64_t>(found - s) + static_cast<std::uint64_t>(l2);
    if (static_cast<std::int64_t>(endv) >= 0) {
        lua_pushnumber(L, static_cast<double>(static_cast<std::int64_t>(endv)));
    } else {
        lua_pushnumber(L, static_cast<double>(endv));
    }
    return 2;
}
REIMPL_REPLACE(0x1407d2de0, str_find);

// lstrlib.c gmatch_aux: the iterator for string.gmatch. Its upvalues are the
// subject, the pattern and the position where the next match starts.
int gmatch_aux(lua50::lua_State* L) {
    const char* s = lua_tostring(L, Upvalue_Index(1));
    const std::size_t ls = lua_strlen(L, Upvalue_Index(1));
    const char* p = lua_tostring(L, Upvalue_Index(2));
    MatchState ms;
    ms.L = L;
    ms.src_init = s;
    ms.src_end = s + ls;
    const std::size_t offset = static_cast<std::size_t>(lua_tonumber(L, Upvalue_Index(3)));
    for (const char* src = s + offset; src <= ms.src_end; ++src) {
        ms.level = 0;
        const char* e = match(&ms, src, p);
        if (e != nullptr) {
            int newstart = static_cast<int>(e - s);
            if (e == src) ++newstart;  // empty match: go at least one position
            lua_pushnumber(L, static_cast<double>(newstart));
            lua_replace(L, Upvalue_Index(3));
            return push_captures(&ms, src, e);
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1407d39b0, gmatch_aux);

}  // namespace leaf
