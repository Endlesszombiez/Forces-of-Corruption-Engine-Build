#pragma once

#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {

// lundump.c loader state as the Petroglyph reader lays it out. Only L, Z, b,
// swap and name are read by the functions below; offset 0x18 is not used here.
struct LoadState {
    lua50::lua_State* L;
    lua50::ZIO* Z;
    lua50::Mbuffer* b;
    std::uint8_t petroglyph_18[8];
    std::int32_t swap;  // nonzero: block reads are byte-reversed (foreign endianness)
    const char* name;
};
static_assert(offsetof(LoadState, b) == 0x10 && offsetof(LoadState, swap) == 0x20 && offsetof(LoadState, name) == 0x28);

int luaZ_fill(lua50::ZIO* z);  // 0x1407c37d0
void luaZ_init(lua50::ZIO* z, lua50::lua_Chunkreader reader, void* data, const char* name);  // 0x1407c3820
int luaZ_lookahead(lua50::ZIO* z);  // 0x1407c3840
char* luaZ_openspace(lua50::lua_State* L, lua50::Mbuffer* buff, std::size_t n);  // 0x1407c3890
std::size_t luaZ_read(lua50::ZIO* z, void* b, std::size_t n);  // 0x1407c38e0
int luaO_rawequalObj(const lua50::TObject* t1, const lua50::TObject* t2);  // 0x1407c3650
int luaO_str2d(const char* s, lua50::lua_Number* result);  // 0x1407c36c0
const char* luaO_pushfstring(lua50::lua_State* L, const char* fmt, ...);  // 0x1407c33a0
int luaO_ceillog2(std::uint32_t x);  // 0x1407c3330
int Lua_Encode_Size_Byte(std::uint32_t x);  // 0x1407c3300
void pushstr(lua50::lua_State* L, const char* str);  // 0x1407c3750
void Lua_Free_Registries(lua50::lua_State* L);  // 0x1407c30c0
void LoadBlock(LoadState* S, void* b, std::int32_t size);  // 0x1407c3980
int LoadChar(LoadState* S);  // 0x1407c4f50
std::int32_t LoadInt(LoadState* S);  // 0x1407c4220
lua50::TString* LoadString(LoadState* S);  // 0x1407c4490
void LoadVector(LoadState* S, void* b, std::int32_t n, std::size_t size);  // 0x1407c4e40

}  // namespace leaf
