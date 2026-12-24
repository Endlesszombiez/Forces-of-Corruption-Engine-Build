#pragma once
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
int foreachi(lua50::lua_State* L);  // 0x1407d0730
int foreach(lua50::lua_State* L);  // 0x1407d0810
int getn(lua50::lua_State* L);  // 0x1407d08d0
int setn(lua50::lua_State* L);  // 0x1407d0910
int tinsert(lua50::lua_State* L);  // 0x1407d0950
int tremove(lua50::lua_State* L);  // 0x1407d0a30
int tconcat(lua50::lua_State* L);  // 0x1407d0b20
int sort(lua50::lua_State* L);  // 0x1407d0c50
void auxsort(lua50::lua_State* L, int l, int u);  // 0x1407d0ce0
int sort_comp(lua50::lua_State* L, int a, int b);  // 0x1407d1140
std::uint32_t Petroglyph_Crc32_Update(const std::uint8_t* data, std::uint32_t len, std::uint32_t crc);  // 0x1407d1450
int security_state_checksum(lua50::lua_State* L);  // 0x1407d11e0
int security_value_checksum(lua50::lua_State* L);  // 0x1407d1220
int security_md5(lua50::lua_State* L);  // 0x1407d1360
void md5_hex(const void* data, std::uint32_t len, char* out);  // 0x1407d1520
void* md5_update(void* ctx, const void* input, std::uint32_t input_len);  // 0x1407d2040
std::uint32_t security_hash_proto(lua50::lua_State* L, lua50::Proto* f, std::uint32_t crc, int* depth);  // 0x1407d2210
std::uint32_t security_hash_value(lua50::lua_State* L, const lua50::TObject* o, std::uint32_t crc, int* depth);  // 0x1407d2140
}  // namespace leaf
