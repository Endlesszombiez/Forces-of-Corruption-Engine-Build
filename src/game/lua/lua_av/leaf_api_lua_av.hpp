#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Cancel_Hyperspace(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140574b90
luascript::LuaTable* GameObjectWrapper_Is_Category(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x14057b7e0
luascript::LuaTable* GameObjectWrapper_Lock_Current_Orders(luascript::GameObjectWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x14057cd40
luascript::LuaTable* PlayerWrapper_Get_Space_Station(luascript::PlayerWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x1406021c0
luascript::LuaTable* PlayerWrapper_Get_Name(luascript::PlayerWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140602da0
luascript::LuaTable* PlayerWrapper_Remove_Orbital_Bombardment(luascript::PlayerWrapper*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x140604860
luascript::LuaTable* LuaFindAllHintsCommandClass_Function_Call(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x1406a2860
luascript::LuaTable* BudgetWrapper_Wait_For_Unallocated_Resources(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*); // 0x1406bda60
} // namespace leaf
