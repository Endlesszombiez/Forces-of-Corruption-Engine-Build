#pragma once

#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaGetGameMode_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542770
luascript::LuaTable* GameObjectWrapper_Can_Garrison(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140573e80
luascript::LuaTable* GameObjectWrapper_Event_Object_In_Range(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140575c50
luascript::LuaTable* GameObjectWrapper_Force_Ability_Recharge(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140576b70
luascript::LuaTable* GameObjectWrapper_Get_Build_Pad_Contents(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140577e20
luascript::LuaTable* GameObjectWrapper_Get_Contained_Heroes(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140577fd0
luascript::LuaTable* GameObjectWrapper_Get_Energy(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140578660
luascript::LuaTable* GameObjectWrapper_Get_Garrisoned_Units(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405788c0
luascript::LuaTable* GameObjectWrapper_Get_Shield(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140579980
luascript::LuaTable* GameObjectWrapper_Has_Ability(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140579db0
luascript::LuaTable* GameObjectWrapper_Has_Property(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057a430
}  // namespace leaf
