#pragma once
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Build(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405739c0
luascript::LuaTable* StoryEventWrapper_Add_Dialog_Text(lua_ag::StoryEventWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14073df60
}
