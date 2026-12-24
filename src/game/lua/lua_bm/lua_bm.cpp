#include "leaf_api_lua_bm.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

const char* strchr_game(const char* text, int character) {
    return std::strchr(text, character);
}

// The two globals-table number cases inline the bytewise reflected CRC update.
std::uint32_t hash_number(const lua50::Value& value, std::uint32_t crc) {
    return leaf::Petroglyph_Crc32_Update(
        reinterpret_cast<const std::uint8_t*>(&value), 8, crc);
}

// This is the dispatch inlined twice into the globals walk. The stack walk
// instead calls security_hash_proto and the block CRC helper directly.
std::uint32_t hash_global_object(lua50::lua_State* L, const lua50::TObject* object,
                                 std::uint32_t crc, int* depth) {
    const int level = *depth;
    *depth = level + 1;
    if (level >= 4) return crc;  // The original leaves the increment in place.

    switch (object->tt) {
        case lua50::LUA_TNUMBER:
            crc = hash_number(object->value, crc);
            break;
        case lua50::LUA_TSTRING: {
            auto* string = reinterpret_cast<lua50::TString*>(object->value.gc);
            crc = leaf::Petroglyph_Crc32_Update(
                reinterpret_cast<const std::uint8_t*>(lua50::getstr(string)),
                static_cast<std::uint32_t>(string->len), crc);
            break;
        }
        case lua50::LUA_TFUNCTION: {
            auto* closure = reinterpret_cast<lua50::Closure*>(object->value.gc);
            if (closure->l.isC != 0) {
                crc += 5u + static_cast<std::uint32_t>(object->tt);
                break;
            }
            lua50::Proto* prototype = closure->l.p;
            crc = leaf::Petroglyph_Crc32_Update(
                reinterpret_cast<const std::uint8_t*>(prototype->code),
                static_cast<std::uint32_t>(prototype->sizecode) << 2, crc);
            for (int i = 0; i < prototype->sizek; ++i) {
                crc = leaf::security_hash_value(L, &prototype->k[i], crc, depth);
            }
            if (prototype->p != nullptr) {
                for (int i = 0; i < prototype->sizep; ++i) {
                    if (prototype->p[i] != nullptr) {
                        crc = leaf::security_hash_proto(L, prototype->p[i], crc, depth);
                    }
                }
            }
            break;
        }
        case lua50::LUA_TTABLE:
            if (lua50::gt(L)->value.gc != object->value.gc) {
                crc = leaf::security_hash_table(
                    L, reinterpret_cast<lua50::Table*>(object->value.gc), crc, depth);
            } else {
                crc += 5u + static_cast<std::uint32_t>(object->tt);
            }
            break;
        case lua50::LUA_TBOOLEAN:
            crc += 2u - static_cast<std::uint32_t>(object->value.b != 0);
            break;
        default:
            crc += 5u + static_cast<std::uint32_t>(object->tt);
            break;
    }
    --*depth;
    return crc;
}

inline void md5_FF(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d,
                   std::uint32_t word, int shift, std::uint32_t constant) {
    a = b + std::rotl(a + ((b & c) | (~b & d)) + word + constant, shift);
}

inline void md5_GG(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d,
                   std::uint32_t word, int shift, std::uint32_t constant) {
    a = b + std::rotl(a + ((b & d) | (c & ~d)) + word + constant, shift);
}

inline void md5_HH(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d,
                   std::uint32_t word, int shift, std::uint32_t constant) {
    a = b + std::rotl(a + (b ^ c ^ d) + word + constant, shift);
}

inline void md5_II(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d,
                   std::uint32_t word, int shift, std::uint32_t constant) {
    a = b + std::rotl(a + (c ^ (b | ~d)) + word + constant, shift);
}

}  // namespace

namespace leaf {

int luaB_require(lua50::lua_State* L) {
    luaL_checklstring(L, 1, nullptr);
    lua_settop(L, 1);
    lua_pushstring(L, "_LOADED");  // _LOADED
    lua_gettable(L, lua50::LUA_GLOBALSINDEX);
    if (lua_type(L, 2) != lua50::LUA_TTABLE) {
        return luaL_error(L, "`_LOADED' is not a table");
    }
    const char* path = getLuaPathSetting(L);
    lua_pushvalue(L, 1);
    lua_rawget(L, 2);
    if (lua_toboolean(L, -1) != 0) return 1;

    int status;
    for (;;) {
        lua_settop(L, 3);
        if (*path == '\0') {
            const char* full_path = getLuaPathSetting(L);
            const char* name = lua_tostring(L, 1);
            return luaL_error(L, "could not load package `%s' from path `%s'", name, full_path);
        }
        const char* component = *path == ';' ? path + 1 : path;
        path = strchr_game(component, ';');
        if (path == nullptr) {
            path = component;
            while (*path != '\0') ++path;
        }
        lua_pushlstring(L, component, static_cast<std::size_t>(path - component));
        // Kept from 0x1407cfd7d, even though the terminator scan supplies path.
        if (path == nullptr) {
            const char* full_path = getLuaPathSetting(L);
            const char* name = lua_tostring(L, 1);
            return luaL_error(L, "could not load package `%s' from path `%s'", name, full_path);
        }
        const char* remainder = lua_tostring(L, -1);
        const char* mark = strchr_game(remainder, '?');
        int pieces = 1;
        while (mark != nullptr) {
            luaL_checkstack(L, 3, "too many marks in a path component");
            lua_pushlstring(L, remainder, static_cast<std::size_t>(mark - remainder));
            lua_pushvalue(L, 1);
            remainder = mark + 1;
            pieces += 2;
            mark = strchr_game(remainder, '?');
        }
        lua_pushstring(L, remainder);
        lua_concat(L, pieces);
        const char* filename = lua_tostring(L, -1);
        status = luaL_loadfile(L, filename);
        if (status != lua50::LUA_ERRFILE) break;
    }
    if (status != 0) {
        const char* error = lua_tostring(L, -1);
        const char* name = lua_tostring(L, 1);
        return luaL_error(L, "error loading package `%s' (%s)", name, error);
    }

    lua_pushstring(L, "_REQUIREDNAME");  // _REQUIREDNAME
    lua_gettable(L, lua50::LUA_GLOBALSINDEX);
    lua_insert(L, -2);
    lua_pushvalue(L, 1);
    lua_pushstring(L, "_REQUIREDNAME");
    lua_insert(L, -2);
    lua_settable(L, lua50::LUA_GLOBALSINDEX);
    lua_call(L, 0, 1);
    lua_insert(L, -2);
    lua_pushstring(L, "_REQUIREDNAME");
    lua_insert(L, -2);
    lua_settable(L, lua50::LUA_GLOBALSINDEX);
    if (lua_type(L, -1) == lua50::LUA_TNIL) {
        lua_pushboolean(L, 1);
        lua_replace(L, -2);
    }
    lua_pushvalue(L, 1);
    lua_pushvalue(L, -2);
    lua_rawset(L, 2);
    return 1;
}
REIMPL_REPLACE(0x1407cfc60, leaf::luaB_require);

// Petroglyph addition, original name unknown. Stack Lua closures contribute
// eleven without descending; other values share the depth counter with the
// recovered recursive table/prototype walkers.
std::uint32_t security_hash_state(lua50::lua_State* L, std::uint32_t crc) {
    int depth = 0;
    for (lua50::TObject* object = L->stack; object <= L->top; ++object) {
        if (object->tt == lua50::LUA_TFUNCTION &&
            reinterpret_cast<lua50::Closure*>(object->value.gc)->l.isC == 0) {
            crc += 11;
            continue;
        }
        const int level = depth++;
        if (level >= 4) continue;
        switch (object->tt) {
            case lua50::LUA_TNUMBER:
                crc = Petroglyph_Crc32_Update(
                    reinterpret_cast<const std::uint8_t*>(&object->value), 8, crc);
                break;
            case lua50::LUA_TSTRING: {
                auto* string = reinterpret_cast<lua50::TString*>(object->value.gc);
                crc = Petroglyph_Crc32_Update(
                    reinterpret_cast<const std::uint8_t*>(lua50::getstr(string)),
                    static_cast<std::uint32_t>(string->len), crc);
                break;
            }
            case lua50::LUA_TFUNCTION: {
                auto* closure = reinterpret_cast<lua50::Closure*>(object->value.gc);
                if (closure->l.isC == 0) {
                    crc = security_hash_proto(L, closure->l.p, crc, &depth);
                } else {
                    crc += 5u + static_cast<std::uint32_t>(object->tt);
                }
                break;
            }
            case lua50::LUA_TTABLE:
                if (lua50::gt(L)->value.gc != object->value.gc) {
                    crc = security_hash_table(
                        L, reinterpret_cast<lua50::Table*>(object->value.gc), crc, &depth);
                } else {
                    crc += 5u + static_cast<std::uint32_t>(object->tt);
                }
                break;
            case lua50::LUA_TBOOLEAN:
                crc += 2u - static_cast<std::uint32_t>(object->value.b != 0);
                break;
            default:
                crc += 5u + static_cast<std::uint32_t>(object->tt);
                break;
        }
        --depth;
    }

    const std::uint32_t stack_crc = crc;
    auto* globals = reinterpret_cast<lua50::Table*>(lua50::gt(L)->value.gc);
    lua50::TObject pair[2];
    pair[0].tt = lua50::LUA_TNIL;
    while (luaH_next(L, globals, pair) != 0) {
        const int type = pair[0].tt;
        if (((static_cast<std::uint32_t>(type) - 1u) & 0xfffffffcu) != 0 ||
            type == lua50::LUA_TLIGHTUSERDATA) {
            return stack_crc;  // Discard all globals hashed so far.
        }
        crc = hash_global_object(L, &pair[0], crc, &depth);
        crc = hash_global_object(L, &pair[1], crc, &depth);
    }
    return crc;
}
REIMPL_REPLACE(0x1407d22d0, leaf::security_hash_state);

// MD5's Decode + four rounds. All constants below are immediates in the
// original, not addresses or values loaded from an image table.
void md5_transform(std::uint32_t* state, const std::uint8_t* block) {
    std::uint32_t a = state[0];
    std::uint32_t b = state[1];
    std::uint32_t c = state[2];
    std::uint32_t d = state[3];
    std::uint32_t words[16];
    for (int i = 0; i < 16; ++i) {
        const std::uint8_t* p = block + i * 4;
        words[i] = static_cast<std::uint32_t>(p[0]) |
                   (static_cast<std::uint32_t>(p[1]) << 8) |
                   (static_cast<std::uint32_t>(p[2]) << 16) |
                   (static_cast<std::uint32_t>(p[3]) << 24);
    }

    md5_FF(a, b, c, d, words[ 0],  7, 0xd76aa478u);
    md5_FF(d, a, b, c, words[ 1], 12, 0xe8c7b756u);
    md5_FF(c, d, a, b, words[ 2], 17, 0x242070dbu);
    md5_FF(b, c, d, a, words[ 3], 22, 0xc1bdceeeu);
    md5_FF(a, b, c, d, words[ 4],  7, 0xf57c0fafu);
    md5_FF(d, a, b, c, words[ 5], 12, 0x4787c62au);
    md5_FF(c, d, a, b, words[ 6], 17, 0xa8304613u);
    md5_FF(b, c, d, a, words[ 7], 22, 0xfd469501u);
    md5_FF(a, b, c, d, words[ 8],  7, 0x698098d8u);
    md5_FF(d, a, b, c, words[ 9], 12, 0x8b44f7afu);
    md5_FF(c, d, a, b, words[10], 17, 0xffff5bb1u);
    md5_FF(b, c, d, a, words[11], 22, 0x895cd7beu);
    md5_FF(a, b, c, d, words[12],  7, 0x6b901122u);
    md5_FF(d, a, b, c, words[13], 12, 0xfd987193u);
    md5_FF(c, d, a, b, words[14], 17, 0xa679438eu);
    md5_FF(b, c, d, a, words[15], 22, 0x49b40821u);

    md5_GG(a, b, c, d, words[ 1],  5, 0xf61e2562u);
    md5_GG(d, a, b, c, words[ 6],  9, 0xc040b340u);
    md5_GG(c, d, a, b, words[11], 14, 0x265e5a51u);
    md5_GG(b, c, d, a, words[ 0], 20, 0xe9b6c7aau);
    md5_GG(a, b, c, d, words[ 5],  5, 0xd62f105du);
    md5_GG(d, a, b, c, words[10],  9, 0x02441453u);
    md5_GG(c, d, a, b, words[15], 14, 0xd8a1e681u);
    md5_GG(b, c, d, a, words[ 4], 20, 0xe7d3fbc8u);
    md5_GG(a, b, c, d, words[ 9],  5, 0x21e1cde6u);
    md5_GG(d, a, b, c, words[14],  9, 0xc33707d6u);
    md5_GG(c, d, a, b, words[ 3], 14, 0xf4d50d87u);
    md5_GG(b, c, d, a, words[ 8], 20, 0x455a14edu);
    md5_GG(a, b, c, d, words[13],  5, 0xa9e3e905u);
    md5_GG(d, a, b, c, words[ 2],  9, 0xfcefa3f8u);
    md5_GG(c, d, a, b, words[ 7], 14, 0x676f02d9u);
    md5_GG(b, c, d, a, words[12], 20, 0x8d2a4c8au);

    md5_HH(a, b, c, d, words[ 5],  4, 0xfffa3942u);
    md5_HH(d, a, b, c, words[ 8], 11, 0x8771f681u);
    md5_HH(c, d, a, b, words[11], 16, 0x6d9d6122u);
    md5_HH(b, c, d, a, words[14], 23, 0xfde5380cu);
    md5_HH(a, b, c, d, words[ 1],  4, 0xa4beea44u);
    md5_HH(d, a, b, c, words[ 4], 11, 0x4bdecfa9u);
    md5_HH(c, d, a, b, words[ 7], 16, 0xf6bb4b60u);
    md5_HH(b, c, d, a, words[10], 23, 0xbebfbc70u);
    md5_HH(a, b, c, d, words[13],  4, 0x289b7ec6u);
    md5_HH(d, a, b, c, words[ 0], 11, 0xeaa127fau);
    md5_HH(c, d, a, b, words[ 3], 16, 0xd4ef3085u);
    md5_HH(b, c, d, a, words[ 6], 23, 0x04881d05u);
    md5_HH(a, b, c, d, words[ 9],  4, 0xd9d4d039u);
    md5_HH(d, a, b, c, words[12], 11, 0xe6db99e5u);
    md5_HH(c, d, a, b, words[15], 16, 0x1fa27cf8u);
    md5_HH(b, c, d, a, words[ 2], 23, 0xc4ac5665u);

    md5_II(a, b, c, d, words[ 0],  6, 0xf4292244u);
    md5_II(d, a, b, c, words[ 7], 10, 0x432aff97u);
    md5_II(c, d, a, b, words[14], 15, 0xab9423a7u);
    md5_II(b, c, d, a, words[ 5], 21, 0xfc93a039u);
    md5_II(a, b, c, d, words[12],  6, 0x655b59c3u);
    md5_II(d, a, b, c, words[ 3], 10, 0x8f0ccc92u);
    md5_II(c, d, a, b, words[10], 15, 0xffeff47du);
    md5_II(b, c, d, a, words[ 1], 21, 0x85845dd1u);
    md5_II(a, b, c, d, words[ 8],  6, 0x6fa87e4fu);
    md5_II(d, a, b, c, words[15], 10, 0xfe2ce6e0u);
    md5_II(c, d, a, b, words[ 6], 15, 0xa3014314u);
    md5_II(b, c, d, a, words[13], 21, 0x4e0811a1u);
    md5_II(a, b, c, d, words[ 4],  6, 0xf7537e82u);
    md5_II(d, a, b, c, words[11], 10, 0xbd3af235u);
    md5_II(c, d, a, b, words[ 2], 15, 0x2ad7d2bbu);

    state[0] += a;
    state[2] += c;
    md5_II(b, c, d, a, words[ 9], 21, 0xeb86d391u);
    state[3] += d;
    state[1] += b;
    // Rule 15: eax is the state word just stored, not a separate return value.
}
REIMPL_REPLACE(0x1407d1790, leaf::md5_transform);

}  // namespace leaf
