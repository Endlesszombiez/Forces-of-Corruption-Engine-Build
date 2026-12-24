#pragma once
#include "game/lua/script/lua_script.hpp"
namespace leaf {
luascript::LuaTable* AIFreeStoreClass_Get_Object_Count(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1404d4690
luascript::LuaTable* LuaRotateCameraTo_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140543790
luascript::LuaTable* GameObjectWrapper_Cancel_Event_Object_In_Range(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140574a30
luascript::LuaTable* GameObjectWrapper_Get_Attack_Target(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140577ae0
luascript::LuaTable* GameObjectWrapper_Hyperspace_Away(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057a9d0
luascript::LuaTable* GameObjectWrapper_Invade(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057ada0
luascript::LuaTable* GameObjectWrapper_Service_Wrapper(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x14057f7e0
luascript::LuaTable* PlayerWrapper_Enable_Advisor_Hints(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140601e80
luascript::LuaTable* LuaFOWRevealCommandClass_Reveal_All(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406a5b00
luascript::LuaTable* BudgetWrapper_Flush_All_Resources(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406bcdf0
} // namespace leaf
