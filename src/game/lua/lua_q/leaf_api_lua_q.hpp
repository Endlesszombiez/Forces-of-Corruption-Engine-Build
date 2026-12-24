#pragma once

#include "game/lua/lua50.hpp"
#include "game/lua/lua_q/lua_q_common.hpp"

namespace leaf {
void DumpHeader(lua_q::DumpState* D);  // 0x1407c1380
void DumpString(lua50::TString* ts, lua_q::DumpState* D);  // 0x1407c1bc0
void DumpValue(const lua50::TObject* o, lua_q::DumpState* D, bool skip);  // 0x1407c1c50
void DumpTable(lua50::Table* t, lua_q::DumpState* D, bool skip);  // 0x1407c1f40
void DumpMetaTable(lua50::Table* t, lua_q::DumpState* D, bool flag);  // 0x1407c14e0
void DumpMetaTables(lua_q::DumpState* D);  // 0x1407c15c0
void DumpTables(lua_q::DumpState* D);  // 0x1407c20a0
void DumpFunction(const lua50::Proto* f, const lua50::TString* parent, lua_q::DumpState* D);  // 0x1407c0f70
void MarkChildProtos(lua50::Proto* f, lua_q::DumpState* D);  // 0x1407c26f0
void DumpRootProtos(lua_q::DumpState* D);  // 0x1407c0c10
void luaU_dump(lua50::lua_State* L, const lua50::Proto* f, lua50::lua_Chunkwriter writer, void* data);  // 0x1407c27a0
}  // namespace leaf
