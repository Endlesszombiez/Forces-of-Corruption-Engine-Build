#include "leaf_api_lua_r.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_s/leaf_api_lua_s.hpp"
#include "game/lua/lua_f/leaf_api_lua_f.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_bm/leaf_api_lua_bm.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"

// Petroglyph's "security" library (luaopen_security registers these). It has a
// CRC-32 over byte blocks, an MD5 digest (RFC 1321 layout), and Lua functions
// that hash a value, a function prototype or the state. The names of the
// Petroglyph routines are not known; names below describe what they do.

namespace leaf {

namespace security_detail {

constexpr auto crc_table = [] {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t i = 0; i < 256; ++i) {
        auto value = i;
        for (int bit = 0; bit < 8; ++bit)
            value = (value >> 1) ^ ((value & 1) ? 0xedb88320u : 0u);
        table[i] = value;
    }
    return table;
}();
constexpr std::uint8_t md5_padding[64] = {0x80};

// MD5_CTX of the security library: state at +0, bit count at +0x10 (low word
// first), 64-byte block buffer at +0x18.
struct Md5Context {
    std::uint32_t state[4];
    std::uint32_t count[2];
    std::uint8_t buffer[64];
};
static_assert(offsetof(Md5Context, count) == 0x10 && offsetof(Md5Context, buffer) == 0x18 && sizeof(Md5Context) == 0x58);

// Native MD5 block transform.
inline void md5_transform(std::uint32_t* state, const std::uint8_t* block) {
    leaf::md5_transform(state, block);
}

// Stores v as four little-endian bytes at out (the binary's byte-wise Encode).
inline void encode_le32(std::uint8_t* out, std::uint32_t v) {
    out[0] = static_cast<std::uint8_t>(v);
    out[1] = static_cast<std::uint8_t>(v >> 8);
    out[2] = static_cast<std::uint8_t>(v >> 16);
    out[3] = static_cast<std::uint8_t>(v >> 24);
}

inline std::uint32_t load_le32(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) | (static_cast<std::uint32_t>(p[3]) << 24);
}

}  // namespace security_detail

using security_detail::Md5Context;

// Petroglyph CRC-32 update (0x1407d1450): reflected CRC-32 table at 0x140a458e0,
// the input is read four bytes at a time, then the tail one byte at a time.
// crc is the running value before the update (the binary inverts it).
std::uint32_t Petroglyph_Crc32_Update(const std::uint8_t* data, std::uint32_t len, std::uint32_t crc) {
    const std::uint32_t* table = security_detail::crc_table.data();
    crc = ~crc;
    // (len + (sign ? 3 : 0)) >> 2 as the binary computes the word count
    const std::int32_t slen = static_cast<std::int32_t>(len);
    const std::int32_t words = static_cast<std::int32_t>(len + ((slen >> 31) & 3u)) >> 2;
    const std::uint8_t* p = data;
    for (std::int32_t n = 0; n < words; ++n, p += 4) {
        const std::uint32_t w = security_detail::load_le32(p);
        std::uint32_t t = (crc >> 8) ^ table[(w ^ crc) & 0xff];
        t = (t >> 8) ^ table[((w >> 8) ^ t) & 0xff];
        t = (t >> 8) ^ table[((w >> 16) ^ t) & 0xff];
        crc = (t >> 8) ^ table[((w >> 24) ^ t) & 0xff];
    }
    for (std::uint32_t n = len & 3u; n != 0; --n, ++p) {
        crc = (crc >> 8) ^ table[(*p ^ crc) & 0xff];
    }
    return ~crc;
}
REIMPL_REPLACE(0x1407d1450, Petroglyph_Crc32_Update);

// MD5 update (0x1407d2040). The binary returns the memcpy destination it
// tail-jumps to; the caller ignores it.
void* md5_update(void* ctx_bytes, const void* input_bytes, std::uint32_t input_len) {
    auto* ctx = static_cast<Md5Context*>(ctx_bytes);
    const auto* input = static_cast<const std::uint8_t*>(input_bytes);
    const std::uint32_t index = (ctx->count[0] >> 3) & 0x3f;
    const std::uint32_t bits = input_len * 8;
    ctx->count[0] += bits;
    std::uint32_t carry = 0;
    if (ctx->count[0] < bits) carry = 1;
    ctx->count[1] = ctx->count[1] + carry + (input_len >> 29);

    const std::uint32_t part_len = 64 - index;
    std::uint32_t i = 0;
    std::uint32_t buffer_offset = index;
    if (input_len >= part_len) {
        std::memcpy(ctx->buffer + index, input, part_len);
        security_detail::md5_transform(ctx->state, ctx->buffer);
        for (i = part_len; i + 63 < input_len; i += 64) {
            security_detail::md5_transform(ctx->state, input + i);
        }
        buffer_offset = 0;
    }
    return std::memcpy(ctx->buffer + buffer_offset, input + i, input_len - i);
}
REIMPL_REPLACE(0x1407d2040, md5_update);

// MD5 digest of data as 32 lowercase hex digits (0x1407d1520, no terminator is
// written past out[31] by the binary's loop; each "%02x" call adds one).
void md5_hex(const void* data, std::uint32_t len, char* out) {
    Md5Context ctx{};
    ctx.state[0] = 0x67452301;
    ctx.state[1] = 0xefcdab89;
    ctx.state[2] = 0x98badcfe;
    ctx.state[3] = 0x10325476;
    ctx.count[0] = 0;
    ctx.count[1] = 0;
    md5_update(&ctx, data, len);

    // bits: the message length in bits, before the padding.
    std::uint8_t bits[8];
    security_detail::encode_le32(bits, ctx.count[0]);
    security_detail::encode_le32(bits + 4, ctx.count[1]);

    // Pad to 56 bytes mod 64 with PADDING (0x80 then zeros).
    const std::uint32_t index = (ctx.count[0] >> 3) & 0x3f;
    const std::uint32_t pad_len = index < 56 ? 56 - index : 120 - index;
    md5_update(&ctx, security_detail::md5_padding, pad_len);
    md5_update(&ctx, bits, 8);

    std::uint8_t digest[16];
    for (int i = 0; i < 4; ++i) security_detail::encode_le32(digest + 4 * i, ctx.state[i]);
    for (int i = 0; i < 16; ++i) {
        leaf::Format_Narrow_Unbounded_Flagged_IY(out + 2 * i, "%02x",  // "%02x"
                                                 static_cast<int>(digest[i]));
    }
}
REIMPL_REPLACE(0x1407d1520, md5_hex);

// Hash of one prototype (0x1407d2210): the code, then the constants, then the
// nested prototypes. The depth counter is shared with security_hash_value.
std::uint32_t security_hash_proto(lua50::lua_State* L, lua50::Proto* f, std::uint32_t crc, int* depth) {
    crc = Petroglyph_Crc32_Update(reinterpret_cast<const std::uint8_t*>(f->code),
                                  static_cast<std::uint32_t>(f->sizecode << 2), crc);
    for (int i = 0; i < f->sizek; ++i) {
        crc = security_hash_value(L, &f->k[i], crc, depth);
    }
    if (f->p != nullptr) {
        for (int i = 0; i < f->sizep; ++i) {
            if (f->p[i] != nullptr) crc = security_hash_proto(L, f->p[i], crc, depth);
        }
    }
    return crc;
}
REIMPL_REPLACE(0x1407d2210, security_hash_proto);

// Hash of one value (0x1407d2140). Values nested more than three levels deep
// contribute nothing and retain their depth increment. Other paths decrement
// the current counter, preserving increments from descendants. Tables other than the running globals table go through 0x1407d2820.
std::uint32_t security_hash_value(lua50::lua_State* L, const lua50::TObject* o, std::uint32_t crc, int* depth) {
    const int level = *depth;
    *depth = level + 1;
    if (level >= 4) return crc;

    // Default: the type tag plus 5 (also used for closures from C, nil, and the globals table).
    std::uint32_t result = crc + 5 + static_cast<std::uint32_t>(o->tt);
    switch (o->tt) {
        case lua50::LUA_TBOOLEAN:
            result = crc + static_cast<std::uint32_t>(2 - (o->value.b != 0 ? 1 : 0));
            break;
        case lua50::LUA_TNUMBER:
            result = Petroglyph_Crc32_Update(reinterpret_cast<const std::uint8_t*>(&o->value), 8, crc);
            break;
        case lua50::LUA_TSTRING: {
            auto* ts = reinterpret_cast<lua50::TString*>(o->value.gc);
            result = Petroglyph_Crc32_Update(reinterpret_cast<const std::uint8_t*>(lua50::getstr(ts)),
                                             static_cast<std::uint32_t>(ts->len), crc);
            break;
        }
        case lua50::LUA_TTABLE: {
            auto* t = reinterpret_cast<lua50::Table*>(o->value.gc);
            if (lua50::gt(L)->value.gc != o->value.gc) {
                result = static_cast<std::uint32_t>(leaf::security_hash_table(L, t, crc, depth));
            }
            break;
        }
        case lua50::LUA_TFUNCTION: {
            auto* cl = reinterpret_cast<lua50::Closure*>(o->value.gc);
            if (cl->l.isC == 0) {
                result = security_hash_proto(L, cl->l.p, crc, depth);
            }
            break;
        }
        default:
            break;
    }
    --*depth;
    return result;
}
REIMPL_REPLACE(0x1407d2140, security_hash_value);

// Lua function (0x1407d1220): security.crc(v [, crc]) as "%8.8X".
int security_value_checksum(lua50::lua_State* L) {
    std::uint32_t crc = 0;
    if (leaf::lua_gettop(L) > 1) {
        // (double -> 64-bit integer -> low 32 bits, as the binary converts it)
        crc = static_cast<std::uint32_t>(static_cast<std::int64_t>(leaf::lua_tonumber(L, 2)));
    }
    leaf::luaL_checkany(L, 1);
    int depth = 0;
    crc = security_hash_value(L, L->base, crc, &depth);
    char text[16];
    leaf::Format_Narrow_Unbounded_Flagged_IY(text, "%8.8X", crc);  // "%8.8X"
    leaf::lua_pushstring(L, text);
    return 1;
}
REIMPL_REPLACE(0x1407d1220, security_value_checksum);

// Lua function security.crcstate: native state checksum as "%8.8X".
int security_state_checksum(lua50::lua_State* L) {
    const std::uint32_t crc = static_cast<std::uint32_t>(leaf::security_hash_state(L, 0));
    char text[16];
    leaf::Format_Narrow_Unbounded_Flagged_IY(text, "%8.8X", crc);  // "%8.8X"
    leaf::lua_pushstring(L, text);
    return 1;
}
REIMPL_REPLACE(0x1407d11e0, security_state_checksum);

// Lua function (0x1407d1360): security.md5(s) as 32 hex digits.
int security_md5(lua50::lua_State* L) {
    const char* s = leaf::lua_tostring(L, 1);
    if (s == nullptr) {
        leaf::luaL_typerror(L, 1, leaf::lua_typename(L, 4));  // LUA_TSTRING
    }
    const std::size_t len = leaf::lua_strlen(L, 1);
    char hex[48];
    md5_hex(s, static_cast<std::uint32_t>(len), hex);
    leaf::lua_pushlstring(L, hex, 0x20);
    return 1;
}
REIMPL_REPLACE(0x1407d1360, security_md5);

}  // namespace leaf
