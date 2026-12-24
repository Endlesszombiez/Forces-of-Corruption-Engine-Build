#pragma once

#include "game/lua/lua50.hpp"

#include <cstdint>

namespace leaf {
int save_userdata_index(lua50::lua_State* L, void* obj);  // 0x1407bf870
int save_metatable_index(lua50::lua_State* L, void* obj);  // 0x1407bfca0
int save_table_index(lua50::lua_State* L, void* obj);  // 0x1407bfce0
int save_userdata_add(lua50::lua_State* L, void* obj);  // 0x1407bfc10
int save_metatable_add(lua50::lua_State* L, void* obj);  // 0x1407c03d0
int save_table_add(lua50::lua_State* L, void* obj);  // 0x1407c0460
void free_save_registries(lua50::lua_State* L);  // 0x1407c3030
int lua_error(lua50::lua_State* L);  // 0x1407b8d80
int Petroglyph_Save_Game_Call(lua50::lua_State* L, void* a2, void* a3, void* a4, std::int32_t a5);  // 0x1407b8d20
int Petroglyph_Load_Game_Call(lua50::lua_State* L, void* a2, void* a3, void* a4, std::uintptr_t a5, std::int32_t a6);  // 0x1407b9e60
std::uint32_t security_hash_table(lua50::lua_State* L, lua50::Table* t, std::uint32_t crc, int* depth);  // 0x1407d2820
}  // namespace leaf
