#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaScriptWrapper_Call_Function(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140258040
luascript::LuaTable* LuaGameRandom_Free_Random(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140540770
luascript::LuaTable* GameObjectWrapper_Garrison(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140576f80
luascript::LuaTable* GameObjectWrapper_Get_Planet_Location(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x1405796a0
luascript::LuaTable* GameObjectWrapper_Lock_Build_Pad_Contents(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x14057cbe0
luascript::LuaTable* GameObjectWrapper_Set_Prefer_Ground_Over_Space(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x14057d460
luascript::LuaTable* WeightedTypeListClass_Parse(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x14068df70
luascript::LuaTable* LuaAddObjectiveClass_Function_Call(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x14069df00
}
