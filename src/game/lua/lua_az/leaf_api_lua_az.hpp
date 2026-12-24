#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GetEvent_Params(luascript::LuaUserVar* self, void* context); // 0x14025a870
luascript::LuaTable* LuaSetCinematicCameraKey_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140543be0
luascript::LuaTable* PlayerWrapper_Disable_Orbital_Bombardment(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140601be0
luascript::LuaTable* PlayerWrapper_Give_Random_Sliceable_Tech(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406031f0
luascript::LuaTable* PlayerWrapper_Unlock_Tech(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140604540
luascript::LuaTable* LuaFindPathClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14069da70
luascript::LuaTable* LuaReinforceCommandClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a0400
}
