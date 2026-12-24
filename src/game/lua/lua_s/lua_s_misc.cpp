// Small Lua 5.0.2 routines and Petroglyph glue recovered from the lua_s
// assignment: lua_error (lapi.c), the two save-game entry wrappers and the table
// walker of the security checksum.

#include "leaf_api_lua_s.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_bn/leaf_api_lua_bn.hpp"
#include "game/lua/lua_bj/leaf_api_lua_bj.hpp"

namespace leaf {

// lapi.c lua_error (0x1407b8d80): raises the error on the top value. The original
// is luaG_errormsg followed by `return 0`.
int lua_error(lua50::lua_State* L) {
    luaG_errormsg(L);
    return 0;
}
REIMPL_REPLACE(0x1407b8d80, lua_error);

// Petroglyph addition, original name unknown (0x1407b8d20): a lua_CFunction-style
// wrapper. It runs one collector step (luaC_step, 0x1407bc850, which only reads L),
// then calls the save-game writer 0x1407c27e0 with the remaining arguments
// unchanged and returns 1. The parameter types of the pass-through arguments are
// not known from this routine; they are passed on as they arrive.
int Petroglyph_Save_Game_Call(lua50::lua_State* L, void* a2, void* a3, void* a4, std::int32_t a5) {
    luaC_step(L);
    leaf::Petroglyph_Dump_State(L, reinterpret_cast<lua50::lua_Chunkwriter>(a2), a3,
        reinterpret_cast<int (*)(lua50::lua_State*, int, int, const void*, std::size_t, void*)>(a4), a5);
    return 1;
}
REIMPL_REPLACE(0x1407b8d20, Petroglyph_Save_Game_Call);

// Petroglyph addition, original name unknown (0x1407b9e60): the same shape as
// Petroglyph_Save_Game_Call with six arguments (the last two on the stack) and the
// loader 0x1407c5020 (its error text is the undump "unexpected end of file").
int Petroglyph_Load_Game_Call(lua50::lua_State* L, void* a2, void* a3, void* a4, std::uintptr_t a5, std::int32_t a6) {
    luaC_step(L);
    leaf::Petroglyph_Load_Game(L, reinterpret_cast<lua50::lua_Chunkreader>(a2), a3,
        static_cast<const char*>(a4), reinterpret_cast<leaf::LuaSaveUserdataReader>(a5), a6);
    return 1;
}
REIMPL_REPLACE(0x1407b9e60, Petroglyph_Load_Game_Call);

// Petroglyph addition, original name unknown (0x1407d2820): checksum walker over a
// table. luaH_next visits (key, value) pairs in order; each key and value is hashed
// with security_hash_value (0x1407d2140). The walk stops early, and then returns
// the entry checksum, when a key is not a boolean, number or string (lightuserdata
// is excluded as well). Otherwise the running checksum is returned when the table
// is exhausted.
std::uint32_t security_hash_table(lua50::lua_State* L, lua50::Table* t, std::uint32_t crc, int* depth) {
    const std::uint32_t entry_crc = crc;
    lua50::TObject kv[2] = {};  // kv[0] is the key (nil to start), kv[1] receives its value
    kv[0].tt = lua50::LUA_TNIL;
    if (luaH_next(L, t, kv) == 0) return crc;
    for (;;) {
        const int tt = kv[0].tt;
        // (tt - 1) & ~3 == 0 selects tt in 1..4; lightuserdata (2) is refused.
        if (((static_cast<std::uint32_t>(tt) - 1u) & 0xfffffffcu) != 0 || tt == lua50::LUA_TLIGHTUSERDATA) {
            return entry_crc;
        }
        crc = security_hash_value(L, &kv[0], crc, depth);
        crc = security_hash_value(L, &kv[1], crc, depth);
        if (luaH_next(L, t, kv) == 0) return crc;
    }
}
REIMPL_REPLACE(0x1407d2820, security_hash_table);

}  // namespace leaf
