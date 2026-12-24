#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Is_Ability_Active(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057b2a0
luascript::LuaTable* GameObjectWrapper_Is_Ability_Autofire(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057b410
luascript::LuaTable* GameObjectWrapper_Is_Ability_Ready(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057b580
luascript::LuaTable* GameObjectWrapper_Is_Good_Against(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057bb60
luascript::LuaTable* GameObjectWrapper_Is_Under_Effects_Of_Ability(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057c600
luascript::LuaTable* GameObjectWrapper_Get_Position(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057d220
luascript::LuaTable* GameObjectWrapper_Make_Invulnerable(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057d550
luascript::LuaTable* GameObjectWrapper_Play_Animation(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057e6c0
luascript::LuaTable* GameObjectWrapper_Set_Single_Ability_Autofire(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140580750
luascript::LuaTable* GameObjectWrapper_Show_Emitter(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140581120
luascript::LuaTable* GameObjectWrapper_Teleport_And_Face(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140581ac0
luascript::LuaTable* GameObjectWrapper_Unlock_Current_Orders(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140581fd0
luascript::LuaTable* LuaFOWRevealCommandClass_Disable_Rendering(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a53b0
luascript::LuaTable* LuaFOWRevealCommandClass_Temporary_Reveal(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a5cf0
} // namespace leaf
