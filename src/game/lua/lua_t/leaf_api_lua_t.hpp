#pragma once
#include "game/lua/lua50.hpp"

#include <cstddef>

namespace leaf {
int dochunk(lua50::lua_State* L, int status);  // 0x1407cdb10
int Lua_File_Close(lua50::LuaFileHooks* hooks, void* ud);  // 0x1407cdbe0
int errfile(lua50::lua_State* L, int fnameindex, void* ud);  // 0x1407cdc50
const char* Lua_File_Message(lua50::LuaFileHooks* hooks, void* ud);  // 0x1407cdcd0
const char* Lua_File_Reader_Dispatch(lua50::lua_State* L, void* data, std::size_t* size);  // 0x1407cdd20
void Lua_Push_Weak_Registry_Table(lua50::lua_State* L);  // 0x1407cdd60
lua50::LuaFileHooks* Lua_Get_File_Hooks(lua50::lua_State* L);  // 0x1407ce3b0
int luaL_getn(lua50::lua_State* L, int t);  // 0x1407ce440
int luaL_loadbuffer(lua50::lua_State* L, const char* buff, std::size_t size, const char* name);  // 0x1407ce5b0
int luaL_loadfile(lua50::lua_State* L, const char* filename);  // 0x1407ce5e0
int Lua_Install_File_Hooks(lua50::lua_State* L, const lua50::LuaFileHooks* hooks);  // 0x1407cead0
void luaL_setn(lua50::lua_State* L, int t, int n);  // 0x1407ceb90
int dostring(lua50::lua_State* L, const char* s);  // 0x1407ced80
void* Lua_File_Open(lua50::LuaFileHooks* hooks, const char* filename, const char* mode);  // 0x1407cedd0
}  // namespace leaf
