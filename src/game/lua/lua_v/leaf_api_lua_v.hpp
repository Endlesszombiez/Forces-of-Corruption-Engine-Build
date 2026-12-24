#pragma once

#include "game/lua/lua50.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>

namespace leaf {

void luaO_chunkid(char* out, const char* source, int bufflen);  // 0x1407c3190
const char* luaO_pushvfstring(lua50::lua_State* L, const char* fmt, va_list argp);  // 0x1407c33d0
void LoadHeader(LoadState* S);  // 0x1407c3f30
void LoadObject(lua50::TObject* out, LoadState* S);  // 0x1407c4520
void LoadTables(LoadState* S);  // 0x1407c4c90
void LoadLocVars(LoadState* S, lua50::Proto* f);  // 0x1407c4260
void LoadConstants(LoadState* S, lua50::Proto* f);  // 0x1407c3a50
lua50::Proto* LoadFunction(LoadState* S, lua50::TString* p);  // 0x1407c3cb0
void LoadSaveRegistries(LoadState* S);  // 0x1407c4820
lua50::Proto* luaU_undump(lua50::lua_State* L, lua50::ZIO* Z, lua50::Mbuffer* buff);  // 0x1407c4fb0

}  // namespace leaf
