#pragma once

#include "game/lua/lua50.hpp"

#include <cstdint>

namespace leaf {
int luaB_require(lua50::lua_State* L);  // 0x1407cfc60
std::uint32_t security_hash_state(lua50::lua_State* L, std::uint32_t crc);  // 0x1407d22d0
void md5_transform(std::uint32_t* state, const std::uint8_t* block);  // 0x1407d1790
}  // namespace leaf
