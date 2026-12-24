#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaConsolePrint_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140254d80
luascript::LuaTable* LuaCustomScriptMessage_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140255320
luascript::LuaTable* LuaCreateCinematicTransport_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405414b0
luascript::LuaTable* GameObjectWrapper_Fire_Special_Weapon(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140576220
luascript::LuaTable* PlayerWrapper_Disable_Bombing_Run(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140601aa0
luascript::LuaTable* LuaSpawnUnitCommandClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a1f90
}
