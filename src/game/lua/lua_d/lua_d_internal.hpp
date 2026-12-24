#pragma once

// Helpers shared by the lua_d recoveries (lfunc.c and ldebug.c of Lua 5.0.2).
// Lua's macros (setobj, incr_top, restorestack, G, getstr ...) are written out
// here as small inline helpers; layouts come from lua50.hpp. Calls into
// original code that is not recovered yet go through reimpl::call, with the
// address named at each call site.

#include "game/foundation/byte_compare.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"  // luaM_realloc, luaM_growaux_ (recovered by lua_e)
#include "game/lua/lua_g/leaf_api_lua_g.hpp"  // luaD_call, luaD_growstack (recovered by lua_g)
#include "game/lua/lua_i/leaf_api_lua_i.hpp"  // luaO_rawequalObj, luaO_pushfstring (recovered by lua_i)

#include <cstddef>
#include <cstdarg>
#include <cstdint>

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_api.hpp"

namespace lua_d {

using lua50::CallInfo;
using lua50::Closure;
using lua50::GCObject;
using lua50::Instruction;
using lua50::lua_Number;
using lua50::lua_State;
using lua50::Proto;
using lua50::StkId;
using lua50::Table;
using lua50::TObject;
using lua50::TString;
using lua50::G;
using lua50::getstr;

// lua_Debug as lua.h declares it for 5.0.2 (same layout as leaf_cu's copy).
struct LuaDebug {
    std::int32_t Event;
    std::uint32_t Padding;
    const char* Name;
    const char* NameWhat;
    const char* What;
    const char* Source;
    std::int32_t CurrentLine;
    std::uint32_t Upvalues;
    std::int32_t DefinedLine;
    char ShortSource[60];
    std::int32_t CallIndex;  // i_ci: index of the CallInfo in base_ci (0 = tail call)
};
static_assert(offsetof(LuaDebug, Name) == 0x8 && offsetof(LuaDebug, NameWhat) == 0x10 &&
              offsetof(LuaDebug, What) == 0x18 && offsetof(LuaDebug, Source) == 0x20 &&
              offsetof(LuaDebug, CurrentLine) == 0x28 && offsetof(LuaDebug, Upvalues) == 0x2c &&
              offsetof(LuaDebug, DefinedLine) == 0x30 && offsetof(LuaDebug, ShortSource) == 0x34 &&
              offsetof(LuaDebug, CallIndex) == 0x70 && sizeof(LuaDebug) == 0x78);

// Lua macros.
inline void setobj(TObject* dst, const TObject* src) { *dst = *src; }
inline StkId restorestack(lua_State* L, std::ptrdiff_t n) {
    return reinterpret_cast<StkId>(reinterpret_cast<char*>(L->stack) + n);
}
// stack_last - top < 0x11 (bytes): luaD_growstack is needed before one more slot.
inline bool stack_nearly_full(lua_State* L) {
    return reinterpret_cast<char*>(L->stack_last) - reinterpret_cast<char*>(L->top) < 0x11;
}
// The closure of a frame: the function object sits just below ci->base.
inline Closure* closure_of(const CallInfo* ci) {
    return reinterpret_cast<Closure*>((ci->base - 1)->value.gc);
}
// The pc of a frame as ldebug.c reads it: bit 2 of state (CI_HASFRAME in
// lua50.hpp) means the pc lives behind ci->pc; the original then stores the
// dereferenced value back into savedpc.
inline const Instruction* saved_pc(CallInfo* ci) {
    if ((ci->state & lua50::CI_HASFRAME) != 0) ci->savedpc = *ci->pc;
    return ci->savedpc;
}
// luaT_typenames[tt] (a table of const char* in the image).
inline const char* type_name(int tt) { return lua50::type_name(tt); }
inline const char* image_string(std::uintptr_t va) { return reimpl::at<const char>(va); }

// Original routines this group calls (not recovered here).
// luaM_realloc, luaD_call and luaD_growstack are the leaf:: functions of the
// groups that recovered them; they are called unqualified inside namespace leaf.
inline void* luaM_growaux(lua_State* L, void* block, int* size, int size_elem, int limit, const char* errormsg) {
    return leaf::luaM_growaux_(L, block, size, size_elem, limit, errormsg);
}
inline void luaC_link(lua_State* L, void* o, int tt) {
    leaf::luaC_link(L, reinterpret_cast<lua50::GCObject*>(o), static_cast<std::uint8_t>(tt));
}
inline void luaD_throw(lua_State* L, int errcode) { leaf::luaD_throw(L, errcode); }
inline const void* luaV_tonumber(const TObject* obj, lua_Number* num) {
    return static_cast<const void*>(leaf::luaV_tonumber(obj, reinterpret_cast<lua50::TObject*>(num)));
}
inline const char* luaO_pushvfstring(lua_State* L, const char* fmt, std::va_list args) {
    return static_cast<const char*>(leaf::luaO_pushvfstring(L, fmt, args));
}
// luaO_chunkid: the printable chunk name of src in dst (LUA_IDSIZE bytes).
inline void copy_short_src(char* dst, const char* src, std::size_t n) { leaf::luaO_chunkid(dst, src, static_cast<int>(n)); }
inline void* memset_game(void* dst, std::int32_t value, std::size_t n) {
    return foundation::Fill_Bytes( dst, value, n);
}
inline const char* strchr_game(const char* s, std::int32_t c) { return foundation::Find_Character( s, c); }
// findsetreg of ldebug.c: the instruction that last set `reg` before lastpc (0 if none).
inline std::uint32_t findsetreg(Proto* p, int lastpc, std::uint32_t reg) {
    return static_cast<std::uint32_t>(leaf::symbexec(p, lastpc, reg));
}

}  // namespace lua_d
