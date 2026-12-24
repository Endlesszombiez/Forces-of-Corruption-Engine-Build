#pragma once
// Script methods of GameObjectWrapper implemented in lua_aa.cpp (namespace leaf).
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Contains_Object_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405750a0
luascript::LuaTable* GameObjectWrapper_Despawn(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405752a0
luascript::LuaTable* GameObjectWrapper_Enable_Behavior(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140575a20
luascript::LuaTable* GameObjectWrapper_Get_Distance(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405784f0
luascript::LuaTable* GameObjectWrapper_Highlight(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057a6f0
luascript::LuaTable* GameObjectWrapper_Highlight_Small(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057a860
luascript::LuaTable* GameObjectWrapper_Play_SFX_Event(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057eab0
luascript::LuaTable* GameObjectWrapper_Prevent_Opportunity_Fire(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057f050
luascript::LuaTable* GameObjectWrapper_Set_Cannot_Be_Killed(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140580010
}  // namespace leaf
