#pragma once
#include "game/lua/script/lua_script.hpp"
namespace leaf {
luascript::LuaTable* GameObjectWrapper_Attack_Target(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405730f0
luascript::LuaTable* GameObjectWrapper_Cancel_Ability(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405745c0
luascript::LuaTable* GameObjectWrapper_Get_Contained_Object_Count(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140578300
luascript::LuaTable* GameObjectWrapper_Get_Parent_Object(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140579570
luascript::LuaTable* GameObjectWrapper_Has_Active_Orders(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140579f10
luascript::LuaTable* GameObjectWrapper_In_End_Cinematic(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057ab30
luascript::LuaTable* LuaStoryEventClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14069e040
luascript::LuaTable* LuaFindMarkerCommandClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a2ab0
luascript::LuaTable* BudgetWrapper_Flush_Category(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406bce70
} // namespace leaf
