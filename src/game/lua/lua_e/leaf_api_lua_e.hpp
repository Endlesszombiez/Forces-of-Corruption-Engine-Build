#pragma once

#include "game/lua/lua50.hpp"

#include <cstddef>

namespace leaf {
void* luaM_growaux_(lua50::lua_State* L, void* block, int* size, int size_elem, int limit, const char* errormsg);  // 0x1407bf6f0
void* luaM_realloc(lua50::lua_State* L, void* block, lua50::lu_mem osize, lua50::lu_mem nsize);  // 0x1407bf7e0
void luaS_freeall(lua50::lua_State* L);  // 0x1407bf8b0
lua50::TString* luaS_newlstr(lua50::lua_State* L, const char* str, std::size_t l);  // 0x1407bf8f0
lua50::Udata* luaS_newudata(lua50::lua_State* L, std::size_t s);  // 0x1407bfad0
void luaS_resize(lua50::lua_State* L, int newsize);  // 0x1407bfb30
void luaH_free(lua50::lua_State* L, lua50::Table* t);  // 0x1407bfd20
const lua50::TObject* luaH_get(lua50::Table* t, const lua50::TObject* key);  // 0x1407bfd90
const lua50::TObject* luaH_getnum(lua50::Table* t, int key);  // 0x1407bfed0
const lua50::TObject* luaH_getstr(lua50::Table* t, lua50::TString* key);  // 0x1407bff60
lua50::Node* mainposition(lua50::Table* t, const lua50::TObject* key);  // 0x1407bffb0
lua50::Table* luaH_new(lua50::lua_State* L, int narray, int lsize);  // 0x1407c0090
int luaH_next(lua50::lua_State* L, lua50::Table* t, lua50::TObject* kv);  // 0x1407c0130
lua50::TObject* luaH_set(lua50::lua_State* L, lua50::Table* t, const lua50::TObject* key);  // 0x1407c02e0
lua50::TObject* luaH_setnum(lua50::lua_State* L, lua50::Table* t, int key);  // 0x1407c0360
void luaH_resizearray(lua50::lua_State* L, lua50::Table* t, int nasize);  // 0x1407c0aa0
void setnodevector(lua50::lua_State* L, lua50::Table* t, int lsize);  // 0x1407c0b20
void luaH_resize(lua50::lua_State* L, lua50::Table* t, int nasize, int lsize);  // 0x1407c0810
lua50::TObject* newkey(lua50::lua_State* L, lua50::Table* t, const lua50::TObject* key);  // 0x1407c04f0
}  // namespace leaf
