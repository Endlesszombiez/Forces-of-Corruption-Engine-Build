#pragma once

// Petroglyph's save-game writer for Lua state (a ldump.c variant that writes the
// tables, metatables, userdata and protos reachable from a lua_State). Shared by
// the lua_q files. The writer is the lua_Chunkwriter stored in the DumpState and is
// called directly as writer(L, data, size, ud); the result is never checked.
//
// The three object registries of a lua_State live in the petroglyph_28 gap of
// lua50.hpp (see lua_e REPORT finding 1): {array, count, capacity} records at
// +0x28 (metatables), +0x38 (tables) and +0x48 (userdata). They are named here
// through a local view of lua_State; the search and add helpers at 0x1407bfca0,
// 0x1407bfce0, 0x1407bf870, 0x1407c03d0, 0x1407c0460 and 0x1407bfc10 are called
// through reimpl::call exactly as the original does.

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_s/leaf_api_lua_s.hpp"

#include <cstddef>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

namespace lua_q {

// Userdata hook of the full save (DumpState+0x18). Called as
// hook(L, 1, index, data, len, ud); a zero result leaves the userdata unregistered.
// luaU_dump's own state has no hook (see leaf::luaU_dump).
using UserdataHook = int (*)(lua50::lua_State* L, int mode, int index, const void* data, std::size_t len, void* ud);

// The writer state: L at 0, the chunk writer at 8, its user data at 0x10.
struct DumpState {
    lua50::lua_State* L;
    lua50::lua_Chunkwriter writer;
    void* data;
    UserdataHook userdata_hook;
};
static_assert(offsetof(DumpState, writer) == 0x8 && offsetof(DumpState, data) == 0x10 &&
              offsetof(DumpState, userdata_hook) == 0x18 && sizeof(DumpState) == 0x20);

// One write (DumpBlock): the writer is called with the state's L and user data.
inline void DumpBlock(DumpState* D, const void* p, std::size_t n) {
    D->writer(D->L, p, n, D->data);
}

// A single byte written as its own writer call.
inline void DumpByte(DumpState* D, lua50::lu_byte b) {
    DumpBlock(D, &b, 1);
}

// Registry record of a lua_State (petroglyph_28 gap): array of object pointers, count, capacity.
template <class T>
struct ObjectRegistry {
    T** array;
    int count;
    int capacity;
};
static_assert(sizeof(ObjectRegistry<void>) == 0x10 && offsetof(ObjectRegistry<void>, count) == 0x8 &&
              offsetof(ObjectRegistry<void>, capacity) == 0xc);

// lua50::lua_State with its gap named. Only the three registries are new here; the
// remaining fields match lua50::lua_State at the same offsets.
struct SaveStateView {
    lua50::GCObject* next;  // 0x00
    lua50::lu_byte tt;  // 0x08
    lua50::lu_byte marked;  // 0x09
    lua50::StkId top;  // 0x10
    lua50::StkId base;  // 0x18
    lua50::global_State* l_G;  // 0x20
    ObjectRegistry<lua50::Table> metatables;  // 0x28: Petroglyph, objects written as metatables
    ObjectRegistry<lua50::Table> tables;  // 0x38: Petroglyph, tables
    ObjectRegistry<void> userdata;  // 0x48: Petroglyph, userdata
};
static_assert(offsetof(SaveStateView, l_G) == 0x20 && offsetof(SaveStateView, metatables) == 0x28 &&
              offsetof(SaveStateView, tables) == 0x38 && offsetof(SaveStateView, userdata) == 0x48 &&
              sizeof(SaveStateView) == 0x58);

inline SaveStateView* View(lua50::lua_State* L) {
    return reinterpret_cast<SaveStateView*>(L);
}

// Registry helpers (lua_e REPORT finding 1). Index 0 means not registered.
inline int metatable_index(lua50::lua_State* L, const void* obj) {
    return static_cast<int>(leaf::save_metatable_index(L, const_cast<void*>(obj)));
}
inline void metatable_add(lua50::lua_State* L, const void* obj) {
    leaf::save_metatable_add(L, const_cast<void*>(obj));
}
inline int table_index(lua50::lua_State* L, const void* obj) {
    return static_cast<int>(leaf::save_table_index(L, const_cast<void*>(obj)));
}
inline void table_add(lua50::lua_State* L, const void* obj) {
    leaf::save_table_add(L, const_cast<void*>(obj));
}
inline int userdata_index(lua50::lua_State* L, const void* obj) {
    return static_cast<int>(leaf::save_userdata_index(L, const_cast<void*>(obj)));
}
inline void userdata_add(lua50::lua_State* L, const void* obj) {
    leaf::save_userdata_add(L, const_cast<void*>(obj));
}

}  // namespace lua_q
