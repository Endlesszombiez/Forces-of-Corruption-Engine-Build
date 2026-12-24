#pragma once
#include "game/lua/lua50.hpp"
namespace engine::lua {
// The script owns its 64-byte reader buffer at +0xe1. Installed hooks share
// it across reads, matching the LuaScriptClass layout and library ABI.
void Install_Script_File_Hooks(lua50::lua_State* state, void* script);
}
