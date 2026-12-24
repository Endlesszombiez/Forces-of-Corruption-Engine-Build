#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Has_Garrison(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057a260
luascript::LuaTable* GameObjectWrapper_Destroy_Contained_Objects(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140575410
luascript::LuaTable* GameObjectWrapper_Set_Selectable(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140580530
luascript::LuaTable* GameObjectWrapper_Set_Targeting_Priorities(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405808f0
luascript::LuaTable* GameObjectWrapper_Change_Owner(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140574bf0
} // namespace leaf
