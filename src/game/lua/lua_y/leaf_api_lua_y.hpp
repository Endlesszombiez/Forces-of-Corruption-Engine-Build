#pragma once

// GameObjectWrapper script methods recovered in lua_y.cpp (see BINDING_ROUND.txt).
// Each takes the wrapper, the calling script and the parameter table; the
// result table or nullptr is returned exactly as the original does.

#include <cstdint>

#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Eject_Garrison(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405759b0
luascript::LuaTable* GameObjectWrapper_Get_Final_Blow_Player(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405787f0
luascript::LuaTable* GameObjectWrapper_Get_Hint(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140578b60
luascript::LuaTable* GameObjectWrapper_Get_Next_Starbase_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140579160
luascript::LuaTable* GameObjectWrapper_Get_Parent_Mode_Object(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405793f0
luascript::LuaTable* GameObjectWrapper_Get_Starbase_Level(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140579b10
luascript::LuaTable* GameObjectWrapper_Is_Valid(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057c7d0
// Also the For_Each callback of statics::For_Each_Element_0x78<0x14057c880> (0x1405fd3e0):
// it is called with three register arguments and returns 0 in every path.
std::uint64_t GameObjectWrapper_Leave_Garrison(void* self, void* script, void* params);  // 0x14057c880
luascript::LuaTable* GameObjectWrapper_Get_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057d2f0
luascript::LuaTable* GameObjectWrapper_Is_Transport(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057d3a0
luascript::LuaTable* GameObjectWrapper_Release(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057f2a0
luascript::LuaTable* GameObjectWrapper_Reset_Ability_Counter(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057f430
luascript::LuaTable* GameObjectWrapper_Set_Check_Contested_Space(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140580180
luascript::LuaTable* GameObjectWrapper_Set_In_Limbo(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140580460
}  // namespace leaf
