#pragma once
#include "game/lua/script/lua_script.hpp"
namespace leaf {
luascript::LuaTable* TaskForceClass_Set_As_Goal_System_Removable(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405fdbd0
luascript::LuaTable* TaskForceClass_Set_Plan_Result(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405fdc80
luascript::LuaTable* TaskForceClass_Produce_Force(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405fe240
luascript::LuaTable* TaskForceClass_Remove_Opportunity_Fire_Event_Subscription(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405ff430
luascript::LuaTable* TaskForceClass_Set_Targeting_Priorities(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140600060
luascript::LuaTable* TaskForceClass_Set_Targeting_Stickiness_Time_Threshold(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406003a0
luascript::LuaTable* TaskForceClass_Test_Target_Contrast(game::TaskForceClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406008f0
} // namespace leaf
