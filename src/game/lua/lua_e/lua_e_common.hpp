#pragma once

// Helpers shared by the lua_e files (lmem, lstring, ltable). Calls into Lua code
// that is not recovered yet go through reimpl::call; the error strings are
// read from .rdata with reimpl::at.

#include "core/hook.hpp"
#include "game/foundation/memory.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_api.hpp"

namespace lua_e_detail {

// Owned CRT allocation shared with the engine and its allocation-failure gate.
inline void* crt_realloc(void* block, std::size_t size) {
    return foundation::Try_Reallocate(block, size);
}

inline void crt_free(void* block) {
    foundation::Deallocate(block);
}

// luaD_throw: longjmps to the recovery point; callers do not expect a return.
inline void luaD_throw(lua50::lua_State* L, int errcode) {
    leaf::luaD_throw(L, errcode);
}

// luaG_runerror (variadic; called here with the format string only).
inline void luaG_runerror(lua50::lua_State* L, const char* msg) {
    leaf::luaG_runerror(L, msg);
}

// luaC_link (0x1407bca30): puts a new collectable object on the GC list.
inline void luaC_link(lua50::lua_State* L, lua50::GCObject* o, int tt) {
    leaf::luaC_link(L, o, static_cast<lua50::lu_byte>(tt));
}

// luaO_ceillog2 (0x1407c3330) and luaO_rawequalObj (0x1407c3650) are recovered in lua_i.
inline int luaO_ceillog2(std::uint32_t x) {
    return leaf::luaO_ceillog2(x);
}

inline int luaO_rawequalObj(const lua50::TObject* t1, const lua50::TObject* t2) {
    return leaf::luaO_rawequalObj(t1, t2);
}

// Petroglyph counting pass used by newkey before a table is resized (0x1407c0620,
// leaf_api_lua_bj: it fills *nasize with the new array size and *nhsize with the number
// of keys that go to the hash part). Its return value is not used.
inline int rehash_counts(lua50::Table* t, int* nasize, int* nhsize) {
    leaf::luaH_rehash_sizes(t, nasize, nhsize);
    return 0;
}

// Error and status strings of the image (xref: table overflow, table index is nil/NaN,
// invalid key for `next').
inline const char* lua_message(std::uintptr_t va) {
    return reimpl::at<const char>(va);
}

}  // namespace lua_e_detail
