#pragma once

#include "game/lua/lua_api.hpp"

namespace leaf {
int lua_resume_with_error_handler(lua50::lua_State* L, int nargs, std::ptrdiff_t errfunc);  // 0x1407bc310
int lua_resume_with_error_handler_api(lua50::lua_State* L, int nargs, std::ptrdiff_t errfunc);  // 0x1407b9310
int lua_resume(lua50::lua_State* L, int nargs);  // 0x1407b9920
lua50::Instruction symbexec(lua50::Proto* p, int lastpc, std::uint32_t reg);  // 0x1407baea0
void Petroglyph_Dump_State(lua50::lua_State* L, lua50::lua_Chunkwriter writer, void* data, int (*userdata_hook)(lua50::lua_State*, int, int, const void*, std::size_t, void*), int clear_save_flag);  // 0x1407c27e0
}  // namespace leaf
