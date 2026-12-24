#pragma once
#include "game/lua/lua50.hpp"
#include <cstdint>

namespace leaf {
lua50::Proto* Petroglyph_Find_Proto_By_Pc(lua50::lua_State* L, std::uintptr_t pc);  // 0x1407ba000
lua50::UpVal* luaF_findupval(lua50::lua_State* L, lua50::TObject* level);  // 0x1407ba050
void luaF_freeclosure(lua50::lua_State* L, lua50::Closure* c);  // 0x1407ba0c0
void luaF_freeproto(lua50::lua_State* L, lua50::Proto* f);  // 0x1407ba110
lua50::CClosure* Petroglyph_CClosure_By_Index(lua50::lua_State* L, std::int32_t index);  // 0x1407ba1e0
lua50::Proto* Petroglyph_Proto_By_Index(lua50::lua_State* L, std::int32_t index);  // 0x1407ba200
const char* luaF_getlocalname(const lua50::Proto* f, std::int32_t local_number, std::int32_t pc);  // 0x1407ba220
lua50::CClosure* luaF_newCclosure(lua50::lua_State* L, std::uint32_t nelems, lua50::lua_CFunction f);  // 0x1407ba280
lua50::LClosure* luaF_newLclosure(lua50::lua_State* L, std::int32_t nelems, const lua50::TObject* e);  // 0x1407ba3c0
lua50::Proto* luaF_newproto(lua50::lua_State* L, std::int32_t index);  // 0x1407ba430
int Petroglyph_Same_Closure_Key(lua50::lua_State* L, const lua50::Closure* a, const lua50::Closure* b);  // 0x1407ba5b0
lua50::Closure* Petroglyph_Closure_From_Proto_Index(lua50::lua_State* L, std::uint32_t key);  // 0x1407ba5d0
std::int32_t Petroglyph_Closure_Registry_Key(lua50::lua_State* L, const lua50::Closure* cl);  // 0x1407ba690
std::int32_t auxgetinfo(lua50::lua_State* L, const char* what, void* ar, const lua50::TObject* f, lua50::CallInfo* ci);  // 0x1407ba6b0
const char* getobjname(lua50::CallInfo* ci, std::uint32_t reg, const char** name);  // 0x1407ba9a0
void luaG_aritherror(lua50::lua_State* L, const lua50::TObject* p1, const lua50::TObject* p2);  // 0x1407bab60
std::uint32_t Findsetreg_At_Proto_End(lua50::Proto* p);  // 0x1407babb0
void luaG_concaterror(lua50::lua_State* L, const lua50::TObject* p1, const lua50::TObject* p2);  // 0x1407babc0
void luaG_errormsg(lua50::lua_State* L);  // 0x1407babe0
void Petroglyph_Save_Frame_Pcs(lua50::lua_State* L);  // 0x1407bac90
std::int32_t luaG_ordererror(lua50::lua_State* L, const lua50::TObject* p1, const lua50::TObject* p2);  // 0x1407bace0
void luaG_runerror(lua50::lua_State* L, const char* fmt, ...);  // 0x1407bad30
void luaG_typeerror(lua50::lua_State* L, const lua50::TObject* o, const char* op);  // 0x1407bb2e0
std::int32_t lua_getinfo(lua50::lua_State* L, const char* what, void* ar);  // 0x1407bb3a0
const char* lua_getlocal(lua50::lua_State* L, const void* ar, std::int32_t n);  // 0x1407bb4e0
}  // namespace leaf
