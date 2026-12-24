#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaGameRandom_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405423a0
luascript::LuaTable* LuaSetCinematicTargetKey_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405442e0
luascript::LuaTable* LuaTransitionCinematicCameraKey_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140544fc0
luascript::LuaTable* PlayerWrapper_Get_Enemy(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406028d0
luascript::LuaTable* GameObjectTypeWrapper_Get_Bribe_Cost(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406053e0
luascript::LuaTable* GalacticFreeStoreClass_Move_Object(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14068f5b0
}
