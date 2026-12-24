#pragma once

// lstrlib.c pattern matcher state shared by the lua_w files. The layout is the
// one lua_l_strlib.cpp uses: the capture length is a 32-bit int (the original
// stores 4 bytes), and the MatchState fields sit at the offsets the original
// reads them from.

#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

namespace lua_w {

constexpr int LUA_MAXCAPTURES = 32;
constexpr int CAP_UNFINISHED = -1;
constexpr int CAP_POSITION = -2;

struct MatchCapture {
    const char* init;
    int len;  // 32-bit in this build (stock 5.0.2 uses ptrdiff_t)
};
static_assert(sizeof(MatchCapture) == 0x10 && offsetof(MatchCapture, len) == 0x8);

struct MatchState {
    const char* src_init;
    const char* src_end;
    lua50::lua_State* L;
    int level;
    MatchCapture capture[LUA_MAXCAPTURES];
};
static_assert(offsetof(MatchState, src_init) == 0x0 && offsetof(MatchState, src_end) == 0x8 &&
              offsetof(MatchState, L) == 0x10 && offsetof(MatchState, level) == 0x18 &&
              offsetof(MatchState, capture) == 0x20 && sizeof(MatchState) == 0x220);

// lauxlib.h luaL_Buffer { char* p; int lvl; lua_State* L; char buffer[LUAL_BUFFERSIZE]; }
// with LUAL_BUFFERSIZE 0x200 in this build.
struct LuaLBuffer {
    char* p;
    int lvl;
    lua50::lua_State* L;
    char buffer[0x200];
};
static_assert(offsetof(LuaLBuffer, lvl) == 0x8 && offsetof(LuaLBuffer, L) == 0x10 &&
              offsetof(LuaLBuffer, buffer) == 0x18 && sizeof(LuaLBuffer) == 0x218);

// Image string constant (the original's luaL_error / luaL_argerror text).
inline const char* Image_String(std::uintptr_t va) { return reimpl::at<const char>(va); }

// A pointer produced by pointer arithmetic that the original tests against NULL.
inline bool Is_Null(const void* p) { return reinterpret_cast<std::uintptr_t>(p) == 0; }

}  // namespace lua_w
