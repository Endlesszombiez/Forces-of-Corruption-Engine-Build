#pragma once

#include "game/lua/lua50.hpp"

namespace leaf {

using LuaSaveUserdataReader = void (*)(lua50::lua_State*, std::uint32_t, std::uint32_t, void*, std::size_t, void*);

void luaH_rehash_sizes(lua50::Table* t, int* array_size, int* hash_used);  // 0x1407c0620
void Petroglyph_Load_Game(lua50::lua_State* L, lua50::lua_Chunkreader reader, void* data, const char* name, LuaSaveUserdataReader userdata_reader, int clear_userdata_cache);  // 0x1407c5020

}  // namespace leaf
