#include "leaf_api_lua_i.hpp"
#include "core/hook.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_api.hpp"

namespace {

// Source-owned lundump.c error formats consumed by luaG_runerror.
const char* eof_message() { return "unexpected end of file in %s"; }      // "unexpected end of file in %s"
const char* bad_integer_message() { return "bad integer in %s"; }  // "bad integer in %s"

// luaG_runerror(L, fmt, name): the loader's error exit (does not return normally).
void load_error(leaf::LoadState* S, const char* fmt) {
    leaf::luaG_runerror(S->L, fmt, S->name);
}

}  // namespace

namespace leaf {

// lundump.c: LoadBlock. Reads size bytes into b. With the swap flag set, the bytes
// arrive reversed and are stored from the last byte backwards.
void LoadBlock(LoadState* S, void* b, std::int32_t size) {
    if (S->swap == 0) {
        std::size_t n = static_cast<std::size_t>(static_cast<std::int64_t>(size));
        // The original tests only the low 32 bits of the unread count.
        if (static_cast<std::uint32_t>(luaZ_read(S->Z, b, n)) != 0) load_error(S, eof_message());
        return;
    }
    char* p = static_cast<char*>(b) + static_cast<std::int64_t>(size) - 1;
    for (std::int32_t i = size; i != 0; --i) {
        *p-- = static_cast<char>(LoadChar(S));
    }
}
REIMPL_REPLACE(0x1407c3980, leaf::LoadBlock);

// lundump.c: LoadChar. Next byte of the stream (luaZ_char); -1 is end of file.
int LoadChar(LoadState* S) {
    lua50::ZIO* z = S->Z;
    std::size_t n = z->n;
    z->n = n - 1;
    int c;
    if (n != 0) {
        c = static_cast<unsigned char>(*z->p);
        z->p++;
    } else {
        c = luaZ_fill(z);
    }
    if (c == -1) load_error(S, eof_message());
    return c;
}
REIMPL_REPLACE(0x1407c4f50, leaf::LoadChar);

// lundump.c: LoadInt. A 4-byte integer; negative values are rejected.
std::int32_t LoadInt(LoadState* S) {
    std::int32_t x = 0;
    LoadBlock(S, &x, 4);
    if (x < 0) load_error(S, bad_integer_message());
    return x;
}
REIMPL_REPLACE(0x1407c4220, leaf::LoadInt);

// lundump.c: LoadString. An 8-byte length (0 means no string), then the characters
// through the loader's buffer; the terminating NUL is not part of the string.
// The length is passed to luaZ_read as a 32-bit int, as in the original.
lua50::TString* LoadString(LoadState* S) {
    std::uint64_t size = 0;
    LoadBlock(S, &size, 8);
    if (size == 0) return nullptr;
    char* buff = luaZ_openspace(S->L, S->b, static_cast<std::size_t>(size));
    std::size_t n = static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(size)));
    if (static_cast<std::uint32_t>(luaZ_read(S->Z, buff, n)) != 0) load_error(S, eof_message());
    return luaS_newlstr(S->L, buff, static_cast<std::size_t>(size - 1));
}
REIMPL_REPLACE(0x1407c4490, leaf::LoadString);

// lundump.c: LoadVector. n items of size bytes each. Without swap this is one block
// read of n*size (32-bit product); with swap each item is read reversed.
void LoadVector(LoadState* S, void* b, std::int32_t n, std::size_t size) {
    if (S->swap == 0) {
        std::int32_t total = static_cast<std::int32_t>(static_cast<std::uint32_t>(n) * static_cast<std::uint32_t>(size));
        LoadBlock(S, b, total);
        return;
    }
    char* p = static_cast<char*>(b);
    for (std::int32_t i = n; i != 0; --i) {
        p += size;
        char* end = p - 1;
        for (std::int32_t j = static_cast<std::int32_t>(size); j != 0; --j) {
            *end-- = static_cast<char>(LoadChar(S));
        }
    }
}
REIMPL_REPLACE(0x1407c4e40, leaf::LoadVector);

}  // namespace leaf
