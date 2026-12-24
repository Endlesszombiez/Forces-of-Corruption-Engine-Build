// Petroglyph save-game registries of a lua_State (lua50.hpp: save_metatables at
// +0x28, save_tables at +0x38, save_userdata at +0x48). Each one is an
// {array, count, capacity} record. Indices are 1-based; 0 means "not registered".
// The three search routines and the three add routines are the same code over
// three records (only the record, and the overflow message of the add, differ).

#include "leaf_api_lua_s.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <cstdint>

namespace leaf {
namespace {

using lua50::ObjectRegistry;

// Linear search of a registry: the 1-based index of obj, or 0.
template <class T>
int registry_index(const ObjectRegistry<T>& r, void* obj) {
    for (int i = 0; i < r.count; ++i) {
        if (static_cast<void*>(r.array[i]) == obj) return i + 1;
    }
    return 0;
}

// Appends obj to a registry and returns the new count (the 1-based index of obj).
// A registry that has never been allocated gets 16 slots (0x80 bytes); a full one
// grows through luaM_growaux_ with element size 8 and the limit 0x7ffffffd. The
// message is the overflow text of that routine.
template <class T>
int registry_add(lua50::lua_State* L, ObjectRegistry<T>& r, void* obj, const char* overflow_message) {
    if (r.capacity == 0) {
        r.capacity = 0x10;
        r.array = static_cast<T**>(luaM_realloc(L, nullptr, 0, 0x80));
    } else if (r.count + 1 > r.capacity) {
        r.array = static_cast<T**>(luaM_growaux_(L, r.array, &r.capacity, 8, 0x7ffffffd, overflow_message));
    }
    const int slot = r.count;
    r.count = slot + 1;
    r.array[slot] = static_cast<T*>(obj);
    return r.count;
}

// Frees one registry array (only when it was allocated) with its capacity * 8 bytes.
template <class T>
void registry_free_array(lua50::lua_State* L, const ObjectRegistry<T>& r) {
    if (r.capacity != 0) {
        luaM_realloc(L, r.array, static_cast<std::uint32_t>(r.capacity) * 8u, 0);
    }
}

}  // namespace

// 0x1407bf870. Petroglyph addition, original name unknown: search of save_userdata.
int save_userdata_index(lua50::lua_State* L, void* obj) {
    return registry_index(L->save_userdata, obj);
}
REIMPL_REPLACE(0x1407bf870, save_userdata_index);

// 0x1407bfca0. Petroglyph addition, original name unknown: search of save_metatables.
int save_metatable_index(lua50::lua_State* L, void* obj) {
    return registry_index(L->save_metatables, obj);
}
REIMPL_REPLACE(0x1407bfca0, save_metatable_index);

// 0x1407bfce0. Petroglyph addition, original name unknown: search of save_tables.
int save_table_index(lua50::lua_State* L, void* obj) {
    return registry_index(L->save_tables, obj);
}
REIMPL_REPLACE(0x1407bfce0, save_table_index);

// 0x1407bfc10. Petroglyph addition, original name unknown: append to save_userdata
// ("Udata size overflow").
int save_userdata_add(lua50::lua_State* L, void* obj) {
    return registry_add(L, L->save_userdata, obj, "Udata size overflow");
}
REIMPL_REPLACE(0x1407bfc10, save_userdata_add);

// 0x1407c03d0. Petroglyph addition, original name unknown: append to save_metatables
// ("Table size overflow").
int save_metatable_add(lua50::lua_State* L, void* obj) {
    return registry_add(L, L->save_metatables, obj, "Table size overflow");
}
REIMPL_REPLACE(0x1407c03d0, save_metatable_add);

// 0x1407c0460. Petroglyph addition, original name unknown: append to save_tables
// ("Table size overflow", the same message as save_metatable_add in the image).
int save_table_add(lua50::lua_State* L, void* obj) {
    return registry_add(L, L->save_tables, obj, "Table size overflow");
}
REIMPL_REPLACE(0x1407c0460, save_table_add);

// 0x1407c3030. Petroglyph addition, original name unknown: frees the arrays of the
// three save-game registries of a lua_State and clears the records. Called by
// luaE_freethread and close_state (lstate.c).
void free_save_registries(lua50::lua_State* L) {
    registry_free_array(L, L->save_metatables);
    registry_free_array(L, L->save_tables);
    registry_free_array(L, L->save_userdata);
    L->save_metatables = {};
    L->save_tables = {};
    L->save_userdata = {};
}
REIMPL_REPLACE(0x1407c3030, free_save_registries);

}  // namespace leaf
