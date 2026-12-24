#pragma once
#include "game/lua/script/lua_script.hpp"
namespace leaf {
luascript::LuaTable* FindTargetClass_Function_Call(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*); // native fork target selection, 0x140697a20
luascript::LuaTable* LuaTransitionCinematicTargetKey_Function_Call(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140545630
luascript::LuaTable* GameObjectWrapper_Guard_Target(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*, std::uint32_t); // 0x14057da90
luascript::LuaTable* GameObjectWrapper_Turn_To_Face(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140581cd0
luascript::LuaTable* PlayerWrapper_Lock_Tech(luascript::PlayerWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140603b20
luascript::LuaTable* PlayerWrapper_Select_Object(luascript::PlayerWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140603f60
luascript::LuaTable* FindTargetClass_Best_Of(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140697450
}
