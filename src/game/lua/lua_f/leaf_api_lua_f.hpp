#pragma once
#include "game/lua/lua50.hpp"

#include <cstddef>

namespace leaf {
void adjuststack(void* B);  // 0x1407cda70
const char* getS(lua50::lua_State* L, void* ud, std::size_t* size);  // 0x1407cdd40
void luaL_addlstring(void* B, const char* s, std::size_t l);  // 0x1407cde20
void luaL_addvalue(void* B);  // 0x1407cdec0
int luaL_argerror(lua50::lua_State* L, int narg, const char* extramsg);  // 0x1407cdf80
void luaL_buffinit(lua50::lua_State* L, void* B);  // 0x1407ce050
int luaL_callmeta(lua50::lua_State* L, int obj, const char* event);  // 0x1407ce070
void luaL_checkany(lua50::lua_State* L, int narg);  // 0x1407ce130
const char* luaL_checklstring(lua50::lua_State* L, int narg, std::size_t* len);  // 0x1407ce170
double luaL_checknumber(lua50::lua_State* L, int narg);  // 0x1407ce220
void luaL_checkstack(lua50::lua_State* L, int space, const char* msg);  // 0x1407ce280
void luaL_checktype(lua50::lua_State* L, int narg, int t);  // 0x1407ce2c0
int luaL_error(lua50::lua_State* L, const char* fmt, ...);  // 0x1407ce300
int luaL_getmetafield(lua50::lua_State* L, int obj, const char* event);  // 0x1407ce3c0
void luaL_openlib(lua50::lua_State* L, const char* libname, const void* reg, int nup);  // 0x1407ce7a0
const char* luaL_optlstring(lua50::lua_State* L, int narg, const char* def, std::size_t* len);  // 0x1407ce8c0
double luaL_optnumber(lua50::lua_State* L, int narg, double def);  // 0x1407ce9b0
char* luaL_prepbuffer(void* B);  // 0x1407cea20
void luaL_pushresult(void* B);  // 0x1407cea70
int luaL_typerror(lua50::lua_State* L, int narg, const char* tname);  // 0x1407cecb0
void luaL_where(lua50::lua_State* L, int level);  // 0x1407ced10
int tag_error(lua50::lua_State* L, int narg, int tag);  // 0x1407ceec0
int Lua_File_Peek_Char(lua50::lua_State* L, void* ud);  // 0x1407cee30
const char* getF(lua50::lua_State* L, void* ud, std::size_t* size);  // 0x1407cee50
}  // namespace leaf
