#pragma once

// Entry points of the Lua binding group lua_ab (PlayerWrapper script methods, see
// lua_ab.cpp and REPORT.txt). Each one is the script method of the given name; the
// address of the original routine is in the comment.

#include "game/lua/script/lua_script.hpp"

namespace leaf {

// 0x140602690: PlayerWrapper:Get_Clan_ID; -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Clan_ID(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406027f0: PlayerWrapper:Get_Credits; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Credits(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140602ae0: PlayerWrapper:Get_GameSpy_Stats_Player_ID; -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_GameSpy_Stats_Player_ID(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140602a00: PlayerWrapper:Get_Faction_Name; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Faction_Name(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140602c40: PlayerWrapper:Get_ID; -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_ID(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140602ee0: PlayerWrapper:Get_Team; -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Team(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603040: PlayerWrapper:Get_Tech_Level; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Tech_Level(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603960: PlayerWrapper:Is_Human; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Is_Human(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603a40: PlayerWrapper:Is_Neutral; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Is_Neutral(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603130: PlayerWrapper:Give_Money(amount).
luascript::LuaTable* PlayerWrapper_Give_Money(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603c70: PlayerWrapper:Release_Credits_For_Tactical([amount]).
luascript::LuaTable* PlayerWrapper_Release_Credits_For_Tactical(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140604480: PlayerWrapper:Set_Tech_Level(level).
luascript::LuaTable* PlayerWrapper_Set_Tech_Level(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140604300: PlayerWrapper:Set_Black_Market_Tutorial(flag).
luascript::LuaTable* PlayerWrapper_Set_Black_Market_Tutorial(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406043c0: PlayerWrapper:Set_Sabotage_Tutorial(flag).
luascript::LuaTable* PlayerWrapper_Set_Sabotage_Tutorial(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406046a0: PlayerWrapper:Make_Ally(player).
luascript::LuaTable* PlayerWrapper_Make_Ally(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140604780: PlayerWrapper:Make_Enemy(player).
luascript::LuaTable* PlayerWrapper_Make_Enemy(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603de0: PlayerWrapper:Retreat().
luascript::LuaTable* PlayerWrapper_Retreat(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603560: PlayerWrapper:Is_Ally(player).
luascript::LuaTable* PlayerWrapper_Is_Ally(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140603760: PlayerWrapper:Is_Enemy(player).
luascript::LuaTable* PlayerWrapper_Is_Enemy(luascript::PlayerWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

}  // namespace leaf
