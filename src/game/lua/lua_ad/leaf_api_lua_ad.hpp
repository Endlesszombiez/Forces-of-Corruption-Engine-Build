#pragma once

// Script methods of GameObjectTypeWrapper (group lua_ad). The original address of
// each routine is in the comment; lua_ad.cpp registers them with REIMPL_REPLACE.

#include "game/lua/script/lua_script.hpp"

namespace leaf {

luascript::LuaTable* GameObjectTypeWrapper_Get_Base_Level(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605320
luascript::LuaTable* GameObjectTypeWrapper_Get_Build_Cost(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406055d0
luascript::LuaTable* GameObjectTypeWrapper_Get_Combat_Rating(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605690
luascript::LuaTable* GameObjectTypeWrapper_Get_Max_Range(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605750
luascript::LuaTable* GameObjectTypeWrapper_Get_Min_Range(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605810
luascript::LuaTable* GameObjectTypeWrapper_Get_Score_Cost_Credits(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406058e0
luascript::LuaTable* GameObjectTypeWrapper_Get_Tech_Level(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605a60
luascript::LuaTable* GameObjectTypeWrapper_Is_Affected_By_Laser_Defense(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605bc0
luascript::LuaTable* GameObjectTypeWrapper_Is_Affected_By_Missile_Shield(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605c90
luascript::LuaTable* GameObjectTypeWrapper_Is_Affiliated_With(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605d50
luascript::LuaTable* GameObjectTypeWrapper_Is_Build_Locked(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140605ef0
luascript::LuaTable* GameObjectTypeWrapper_Is_Obsolete(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140606130
luascript::LuaTable* GameObjectTypeWrapper_Get_Name(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406063c0

}  // namespace leaf
