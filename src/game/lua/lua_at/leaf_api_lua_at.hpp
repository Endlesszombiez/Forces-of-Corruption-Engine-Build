#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* AIFreeStoreClass_Is_Object_On_Free_Store(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1404d48c0
luascript::LuaTable* GameObjectWrapper_Cinematic_Hyperspace_In(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140574e50
luascript::LuaTable* GameObjectWrapper_Force_Test_Space_Conflict(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140576db0
luascript::LuaTable* PlayerWrapper_Get_Difficulty(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140602060
luascript::LuaTable* GameObjectTypeWrapper_Get_Tactical_Build_Cost(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406059a0
luascript::LuaTable* GameObjectTypeWrapper_Is_Hero(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140606520
}
