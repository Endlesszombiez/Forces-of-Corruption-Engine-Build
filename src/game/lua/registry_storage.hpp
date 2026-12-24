#pragma once
#include "game/lua/lua50.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include <cstring>

namespace lua50::detail {
// Publish capacity only after storage exists. Growth preserves the original
// geometric sizes; sparse saved prototype IDs may require several growths.
template<class T>
void Reserve_Registry(lua_State* L, T**& entries, int& capacity, int needed,
                      const char* overflow, bool clear_initial = false) {
    if (capacity == 0) {
        auto** storage = static_cast<T**>(leaf::luaM_realloc(L, nullptr, 0, 16 * 8));
        if (clear_initial) std::memset(storage, 0, 16 * 8);
        entries = storage;
        capacity = 16;
    }
    while (needed > capacity) {
        int next = capacity;
        auto** storage = static_cast<T**>(leaf::luaM_growaux_(L, entries, &next, 8, 0x7ffffffd, overflow));
        entries = storage;
        capacity = next;
    }
}
}
