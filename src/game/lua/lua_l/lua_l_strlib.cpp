// lstrlib.c part of the Lua 5.0.2 build in StarWarsG.exe (Petroglyph build,
// lua_Number = double). Recovered: the string library entry points that need
// no pattern matcher state beyond the capture helpers, plus classEnd,
// push_captures, push_onecapture, start_capture and the lua_dump writer.
// Calls into original code go through reimpl::call; error text is owned here
// and the iterator callback uses its recovered implementation.

#include "leaf_api_lua_l.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_f/leaf_api_lua_f.hpp"
#include "game/lua/lua_w/leaf_api_lua_w.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cctype>
#include <cstddef>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

namespace {

using lua50::lua_CFunction;
using lua50::lua_Chunkwriter;
using lua50::lua_State;

// lauxlib.h: luaL_Buffer { char* p; int lvl; lua_State* L; char buffer[LUAL_BUFFERSIZE]; }
constexpr std::size_t LUAL_BUFFERSIZE = 0x200;
struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[LUAL_BUFFERSIZE];
};
static_assert(offsetof(luaL_Buffer, lvl) == 0x8 && offsetof(luaL_Buffer, L) == 0x10 &&
              offsetof(luaL_Buffer, buffer) == 0x18 && sizeof(luaL_Buffer) == 0x218);

// lstrlib.c MatchState. In this build the capture length is a 32-bit int
// stored in the low half of a 16-byte entry (the original writes 4 bytes).
constexpr int LUA_MAXCAPTURES = 32;
constexpr int CAP_UNFINISHED = -1;
constexpr int CAP_POSITION = -2;
struct MatchState {
    const char* src_init;
    const char* src_end;
    lua_State* L;
    int level;
    struct {
        const char* init;
        int len;
    } capture[LUA_MAXCAPTURES];
};
static_assert(offsetof(MatchState, src_end) == 0x8 && offsetof(MatchState, L) == 0x10 &&
              offsetof(MatchState, level) == 0x18 && offsetof(MatchState, capture) == 0x20 &&
              sizeof(MatchState) == 0x220);

// Source-owned error text is formatted or copied into Lua strings by content.

// (int) and (uint) of a double compile to cvttsd2si with a 32-bit destination.
std::int32_t Truncate_To_Int32(double d) { return static_cast<std::int32_t>(d); }

// Shared body of str_lower and str_upper: byte-wise C-library case mapping
// through a luaL_Buffer. The buffer is checked before each byte is stored.
template <int (*CaseFn)(int)>
int Change_Case(lua_State* L) {
    std::size_t len = 0;
    const char* s = leaf::luaL_checklstring(L, 1, &len);
    luaL_Buffer b;
    leaf::luaL_buffinit(L, &b);
    for (std::size_t i = 0; i < len; ++i) {
        if (b.p >= b.buffer + LUAL_BUFFERSIZE) leaf::luaL_prepbuffer(&b);
        *b.p++ = static_cast<char>(CaseFn(static_cast<int>(static_cast<unsigned char>(s[i]))));
    }
    leaf::luaL_pushresult(&b);
    return 1;
}

// lstrlib.c classEnd: the end of the single-character class starting at p.
const char* Class_End(MatchState* ms, const char* p) {
    switch (*p++) {
        case '%':
            if (*p == '\0') leaf::luaL_error(ms->L, "malformed pattern (ends with `%')");  // malformed pattern (ends with `%')
            return p + 1;
        case '[':
            if (*p == '^') p++;
            do {
                if (*p == '\0') leaf::luaL_error(ms->L, "malformed pattern (missing `]')");  // malformed pattern (missing `]')
                if (*(p++) == '%' && *p != '\0') p++;
            } while (*p != ']');
            return p + 1;
        default:
            return p;
    }
}

}  // namespace

namespace leaf {

// lstrlib.c str_len: string length as a number (the length is unsigned).
int str_len(lua_State* L) {
    std::size_t len = 0;
    luaL_checklstring(L, 1, &len);
    lua_pushnumber(L, static_cast<lua50::lua_Number>(len));
    return 1;
}
REIMPL_REPLACE(0x1407d28e0, str_len);

// lstrlib.c str_sub. start and end are 32-bit, as in the original; negative
// positions count from the end, start is clamped to 1 and end to the length.
int str_sub(lua_State* L) {
    std::size_t lsz = 0;
    const char* s = luaL_checklstring(L, 1, &lsz);
    const std::int32_t l = static_cast<std::int32_t>(lsz);
    std::uint32_t start = static_cast<std::uint32_t>(Truncate_To_Int32(luaL_checknumber(L, 2)));
    if (static_cast<std::int32_t>(start) < 0) start = start + 1u + static_cast<std::uint32_t>(l);
    std::int32_t end = Truncate_To_Int32(luaL_optnumber(L, 3, -1.0));
    if (end < 0) end = static_cast<std::int32_t>(static_cast<std::uint32_t>(end) + 1u + static_cast<std::uint32_t>(l));
    if (static_cast<std::int32_t>(start) < 1) start = 1;
    if (l < end) end = l;
    if (end < static_cast<std::int32_t>(start)) {
        lua_pushlstring(L, "", 0);  // the empty string
    } else {
        const auto n = static_cast<std::int32_t>(static_cast<std::uint32_t>(end) - start + 1u);
        lua_pushlstring(L, s + (start - 1u), static_cast<std::size_t>(n));
    }
    return 1;
}
REIMPL_REPLACE(0x1407d2950, str_sub);

int str_lower(lua_State* L) { return Change_Case<&std::tolower>(L); }  // tolower
REIMPL_REPLACE(0x1407d2a10, str_lower);

int str_upper(lua_State* L) { return Change_Case<&std::toupper>(L); }  // toupper
REIMPL_REPLACE(0x1407d2ac0, str_upper);

// lstrlib.c str_rep: n copies of s (the count is taken as int).
int str_rep(lua_State* L) {
    std::size_t l = 0;
    const char* s = luaL_checklstring(L, 1, &l);
    std::int32_t n = Truncate_To_Int32(luaL_checknumber(L, 2));
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    for (; 0 < n; --n) luaL_addlstring(&b, s, l);
    luaL_pushresult(&b);
    return 1;
}
REIMPL_REPLACE(0x1407d2b70, str_rep);

// lstrlib.c str_byte: the byte at a (possibly negative) position as a number,
// or nothing when the position is out of range.
int str_byte(lua_State* L) {
    std::size_t l = 0;
    const char* s = luaL_checklstring(L, 1, &l);
    std::int32_t posi = Truncate_To_Int32(luaL_optnumber(L, 2, 1.0));
    bool wrapped = false;
    if (posi < 0) {
        posi = static_cast<std::int32_t>(static_cast<std::uint32_t>(posi) + 1u + static_cast<std::uint32_t>(static_cast<std::int32_t>(l)));
        wrapped = posi < 0;
    }
    if (posi != 0 && !wrapped && static_cast<std::uint64_t>(static_cast<std::int64_t>(posi)) <= l) {
        lua_pushnumber(L, static_cast<double>(static_cast<unsigned char>(s[posi - 1])));
        return 1;
    }
    return 0;
}
REIMPL_REPLACE(0x1407d2c00, str_byte);

// lstrlib.c str_char: the arguments as bytes; a value above 255 is an error.
int str_char(lua_State* L) {
    const int n = lua_gettop(L);
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    for (int i = 1; i <= n; ++i) {
        const auto c = static_cast<std::uint32_t>(Truncate_To_Int32(luaL_checknumber(L, i)));
        if ((c & 0xff) != c) luaL_argerror(L, i, "invalid value");  // "invalid value"
        if (b.p >= b.buffer + LUAL_BUFFERSIZE) luaL_prepbuffer(&b);
        *b.p++ = static_cast<char>(c);
    }
    luaL_pushresult(&b);
    return 1;
}
REIMPL_REPLACE(0x1407d2ca0, str_char);

// lstrlib.c str_dump: lua_dump into a buffer. The status test is the
// original's: an error is raised when lua_dump returns 0.
int str_dump(lua_State* L) {
    luaL_checktype(L, 1, lua50::LUA_TFUNCTION);
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    if (dump_top_function(L, &str_dump_writer, &b) == 0) luaL_error(L, "unable to dump given function");  // unable to dump
    luaL_pushresult(&b);
    return 1;
}
REIMPL_REPLACE(0x1407d2d70, str_dump);

// The lua_Chunkwriter given to lua_dump: appends the block to the buffer.
// It returns 1 (the original does not return 0 here).
int str_dump_writer(lua_State*, const void* b, std::size_t size, void* B) {
    luaL_addlstring(static_cast<luaL_Buffer*>(B), static_cast<const char*>(b), size);
    return 1;
}
REIMPL_REPLACE(0x1407d4690, str_dump_writer);

// lstrlib.c str_gmatch: the iterator closure takes the subject, pattern and a
// position counter as upvalues. The iterator is the recovered gmatch_aux.
int str_gmatch(lua_State* L) {
    luaL_checklstring(L, 1, nullptr);
    luaL_checklstring(L, 2, nullptr);
    lua_settop(L, 2);
    lua_pushnumber(L, 0.0);
    lua_pushcclosure(L, &leaf::gmatch_aux, 3);
    return 1;
}
REIMPL_REPLACE(0x1407d3100, str_gmatch);

// lstrlib.c classEnd on a MatchState.
const char* classEnd(void* ms, const char* p) { return Class_End(static_cast<MatchState*>(ms), p); }
REIMPL_REPLACE(0x1407d3b90, classEnd);

// lstrlib.c push_onecapture (the variant that takes only the capture index).
void push_onecapture(void* msp, int i) {
    auto* ms = static_cast<MatchState*>(msp);
    const auto& cap = ms->capture[i];
    if (cap.len == CAP_UNFINISHED) luaL_error(ms->L, "unfinished capture");  // unfinished capture
    if (cap.len == CAP_POSITION) {
        lua_pushnumber(ms->L, static_cast<double>(cap.init - ms->src_init + 1));
        return;
    }
    lua_pushlstring(ms->L, cap.init, static_cast<std::size_t>(static_cast<std::int64_t>(cap.len)));
}
REIMPL_REPLACE(0x1407d4570, push_onecapture);

// lstrlib.c start_capture: opens capture level `what` and matches the rest of
// the pattern. The match result is returned as the callee leaves it in rax.
const char* start_capture(void* msp, const char* s, const char* p, int what) {
    auto* ms = static_cast<MatchState*>(msp);
    const int level = ms->level;
    if (level > LUA_MAXCAPTURES - 1) luaL_error(ms->L, "too many captures");  // too many captures
    ms->capture[level].init = s;
    ms->capture[level].len = what;
    ms->level = level + 1;
    const char* res = static_cast<const char*>(leaf::match(ms, s, p));  // match
    if (res == nullptr) ms->level = ms->level - 1;
    return res;
}
REIMPL_REPLACE(0x1407d4600, start_capture);

// lstrlib.c push_captures: pushes every capture of the match (or the whole
// match s..e when the pattern has no captures) and returns the count.
int push_captures(void* msp, const char* s, const char* e) {
    auto* ms = static_cast<MatchState*>(msp);
    luaL_checkstack(ms->L, ms->level, "too many captures");  // too many captures
    if (ms->level == 0 && s != nullptr) {
        lua_pushlstring(ms->L, s, static_cast<std::size_t>(e - s));
        return 1;
    }
    for (int i = 0; i < ms->level; ++i) push_onecapture(ms, i);
    return ms->level;
}
REIMPL_REPLACE(0x1407d4490, push_captures);

}  // namespace leaf
