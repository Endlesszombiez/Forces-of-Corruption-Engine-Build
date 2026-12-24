#include <cctype>
#include <cstdlib>
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_lua_i.hpp"
#include "core/hook.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"

#include "game/lua/lua_api.hpp"

namespace {

// Lua 5.0.2 lzio.c / lobject.c helpers and the Petroglyph registry reset.
// Constants: the log table at 0x1408fd760 (indexed by value - 1).
const std::uint8_t* log_table() {
    static constexpr std::uint8_t values[256] = {
        0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
        5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6,
        6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
        6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0,
    };
    return values;
}

}  // namespace

namespace leaf {

// lzio.c: luaZ_fill. Reads the next block through the reader with a NULL lua_State.
// EOZ is -1 and is returned without touching the stream when the reader fails
// or returns an empty block.
int luaZ_fill(lua50::ZIO* z) {
    std::size_t size = 0;
    const char* buff = z->reader(nullptr, z->data, &size);
    if (buff == nullptr || size == 0) return -1;
    z->n = size - 1;
    z->p = buff + 1;
    return static_cast<unsigned char>(*buff);
}
REIMPL_REPLACE(0x1407c37d0, leaf::luaZ_fill);

// lzio.c: luaZ_init. Stores the reader, its data and the source name; no buffer yet.
void luaZ_init(lua50::ZIO* z, lua50::lua_Chunkreader reader, void* data, const char* name) {
    z->n = 0;
    z->p = nullptr;
    z->reader = reader;
    z->data = data;
    z->name = name;
}
REIMPL_REPLACE(0x1407c3820, leaf::luaZ_init);

// lzio.c: luaZ_lookahead. Like luaZ_fill but keeps the block unread (no size-1, no advance).
int luaZ_lookahead(lua50::ZIO* z) {
    if (z->n == 0) {
        std::size_t size = 0;
        const char* buff = z->reader(nullptr, z->data, &size);
        if (buff == nullptr || size == 0) return -1;
        z->n = size;
        z->p = buff;
    }
    return static_cast<unsigned char>(*z->p);
}
REIMPL_REPLACE(0x1407c3840, leaf::luaZ_lookahead);

// lzio.c: luaZ_openspace. Grows the buffer to at least n bytes (minimum 32) and
// returns the buffer. The old size is passed to luaM_realloc as the low 32 bits.
char* luaZ_openspace(lua50::lua_State* L, lua50::Mbuffer* buff, std::size_t n) {
    if (n > buff->size) {
        std::size_t newsize = n >= 0x20 ? n : 0x20;
        buff->buffer = static_cast<char*>(luaM_realloc(L, static_cast<void*>(buff->buffer),
                                                             static_cast<lua50::lu_mem>(buff->size),
                                                             static_cast<lua50::lu_mem>(newsize)));
        buff->size = newsize;
    }
    return buff->buffer;
}
REIMPL_REPLACE(0x1407c3890, leaf::luaZ_openspace);

// lzio.c: luaZ_read. Copies n bytes from the stream; returns the number of bytes
// that could not be read (0 on success).
std::size_t luaZ_read(lua50::ZIO* z, void* b, std::size_t n) {
    while (n) {
        if (z->n == 0) {
            std::size_t size = 0;
            const char* buff = z->reader(nullptr, z->data, &size);
            if (buff == nullptr || size == 0) return n;
            z->n = size;
            z->p = buff;
        }
        std::size_t m = n > z->n ? z->n : n;
        foundation::Move_Bytes( b, static_cast<const void*>(z->p), m);
        z->n -= m;
        z->p += m;
        b = static_cast<char*>(b) + m;
        n -= m;
    }
    return 0;
}
REIMPL_REPLACE(0x1407c38e0, leaf::luaZ_read);

// lobject.c: luaO_rawequalObj. Same type and equal payload; numbers compare as
// doubles (NaN is never equal), booleans by their int, everything else by pointer.
int luaO_rawequalObj(const lua50::TObject* t1, const lua50::TObject* t2) {
    if (t1->tt != t2->tt) return 0;
    switch (t1->tt) {
        case lua50::LUA_TNIL:
            return 1;
        case lua50::LUA_TNUMBER:
            return t1->value.n == t2->value.n ? 1 : 0;
        case lua50::LUA_TBOOLEAN:
            return t1->value.b == t2->value.b ? 1 : 0;
        default:  // lightuserdata and GC objects
            return t1->value.p == t2->value.p ? 1 : 0;
    }
}
REIMPL_REPLACE(0x1407c3650, leaf::luaO_rawequalObj);

// lobject.c: luaO_str2d. The result is stored only when the whole string converts
// (leading and trailing blanks allowed); a failed conversion leaves *result alone.
int luaO_str2d(const char* s, lua50::lua_Number* result) {
    char* endptr = nullptr;
    lua50::lua_Number value = std::strtod(s, &endptr);
    if (endptr == s) return 0;
    while (std::isspace(static_cast<int>(static_cast<unsigned char>(*endptr))) != 0) endptr++;
    if (*endptr != '\0') return 0;
    *result = value;
    return 1;
}
REIMPL_REPLACE(0x1407c36c0, leaf::luaO_str2d);

// lobject.c: luaO_pushfstring. Variadic wrapper; the formatting is luaO_pushvfstring
// (0x1407c33d0, not recovered), which receives the va_list.
const char* luaO_pushfstring(lua50::lua_State* L, const char* fmt, ...) {
    va_list argp;
    va_start(argp, fmt);
    const char* result = static_cast<const char*>(leaf::luaO_pushvfstring(L, fmt, argp));
    va_end(argp);
    return result;
}
REIMPL_REPLACE(0x1407c33a0, leaf::luaO_pushfstring);

// Floor of log2 through a 256-entry table indexed by value - 1; a 32-bit input
// is reduced by byte shifts (+8, +16, +24). Returns -1 for 0. Shape matches Lua's
// recovered luaO_ceillog2 name; the original name is not in the image.
int luaO_ceillog2(std::uint32_t x) {
    if (x >= 0x10000) {
        if (x >= 0x1000000) return log_table()[(x >> 24) - 1] + 0x18;
        return log_table()[(x >> 16) - 1] + 0x10;
    }
    if (x >= 0x100) return log_table()[(x >> 8) - 1] + 8;
    if (x == 0) return -1;
    return log_table()[x - 1];
}
REIMPL_REPLACE(0x1407c3330, leaf::luaO_ceillog2);

// Byte encoder used for sizes: while x >= 8, x = (x + 1) / 2 and the exponent grows;
// the result is exponent * 8 | x. Original name unknown.
int Lua_Encode_Size_Byte(std::uint32_t x) {
    std::uint32_t e = 0;
    while (x >= 8) {
        x = (x + 1) >> 1;
        e++;
    }
    return static_cast<int>((e * 8) | x);
}
REIMPL_REPLACE(0x1407c3300, leaf::Lua_Encode_Size_Byte);

// lobject.c: pushstr (static helper of luaO_pushvfstring). Pushes a new string
// value built from a C string; the stack is grown by one slot if needed.
void pushstr(lua50::lua_State* L, const char* str) {
    lua50::TObject* top = L->top;
    top->tt = lua50::LUA_TSTRING;
    std::size_t len = 0;
    while (str[len] != '\0') len++;
    lua50::TString* ts = luaS_newlstr(L, str, len);
    top->value.gc = reinterpret_cast<lua50::GCObject*>(ts);
    // luaD_checkstack(L, 1): the stack bytes left are compared with one TObject (0x10).
    if (static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(L->stack_last)) -
            static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(L->top)) <=
        0x10) {
        leaf::luaD_growstack(L, 1);
    }
    L->top = L->top + 1;
}
REIMPL_REPLACE(0x1407c3750, leaf::pushstr);

// Petroglyph addition, original name unknown: resets the global_State registries
// of protos, C closures and threads (see lua50.hpp) after freeing their arrays.
// Each array is freed only when its capacity is nonzero.
void Lua_Free_Registries(lua50::lua_State* L) {
    lua50::global_State* g = L->l_G;
    if (g->sizeprotos != 0) {
        luaM_realloc(L, static_cast<void*>(g->protos),
                            static_cast<lua50::lu_mem>(g->sizeprotos * 8), static_cast<lua50::lu_mem>(0));
    }
    if (g->sizecclosures != 0) {
        luaM_realloc(L, static_cast<void*>(g->cclosures),
                            static_cast<lua50::lu_mem>(g->sizecclosures * 8), static_cast<lua50::lu_mem>(0));
    }
    if (g->sizethreads != 0) {
        luaM_realloc(L, static_cast<void*>(g->threads),
                            static_cast<lua50::lu_mem>(g->sizethreads * 8), static_cast<lua50::lu_mem>(0));
    }
    g->nprotos = 0;
    g->protos = nullptr;
    g->sizeprotos = 0;
    g->ncclosures = 0;
    g->cclosures = nullptr;
    g->sizecclosures = 0;
    g->nthreads = 0;
    g->threads = nullptr;
    g->sizethreads = 0;
    g->petroglyph_68 = 0;
}
REIMPL_REPLACE(0x1407c30c0, leaf::Lua_Free_Registries);

}  // namespace leaf
