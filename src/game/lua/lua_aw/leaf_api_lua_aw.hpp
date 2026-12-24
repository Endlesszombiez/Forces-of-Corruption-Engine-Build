#pragma once

#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaCreateThread_Is_Thread_Active(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140255c90
luascript::LuaTable* GameObjectWrapper_Get_Game_Scoring_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057d0c0
luascript::LuaTable* LuaCreateGenericObjectClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a1d20
luascript::LuaTable* LuaGameMessageClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a33e0
luascript::LuaTable* LuaFOWRevealCommandClass_Reveal(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a5700
luascript::LuaTable* BudgetWrapper_Wait_For_Spendable_Resources(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406bd910
} // namespace leaf
