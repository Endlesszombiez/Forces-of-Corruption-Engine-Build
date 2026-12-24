#pragma once
// Function_Call (virtual slot 10) of the Lua script command classes in group
// lua_ac. Each is a LuaUserVar subclass for one script-global function; the
// signature is that of a script method: rcx = self (the command object),
// rdx = the running script, r8 = the parameter table. Results are a table or
// nullptr in rax.
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaDebugPrint_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140255500
luascript::LuaTable* LuaGetThreadID_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140255560
luascript::LuaTable* LuaScriptExit_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140255610
luascript::LuaTable* LuaScriptMessage_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140255620
luascript::LuaTable* LuaExternalFunction_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1402593c0
luascript::LuaTable* LuaAllowLocalizedSFX_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140541080
luascript::LuaTable* LuaEnableFog_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140541f10
luascript::LuaTable* LuaFadeScreenIn_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542080
luascript::LuaTable* LuaFadeScreenOut_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542180
luascript::LuaTable* LuaFindObjectType_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542280
luascript::LuaTable* LuaForceWeather_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542370
luascript::LuaTable* LuaGetTime_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405428b0
luascript::LuaTable* LuaIsMultiplayerMode_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542d60
luascript::LuaTable* LuaLetterBoxIn_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542e20
luascript::LuaTable* LuaLetterBoxOut_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140542f60
luascript::LuaTable* LuaLockControls_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140543060
luascript::LuaTable* LuaPointCamera_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405432d0
luascript::LuaTable* LuaResumeHyperspaceIn_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140543570
luascript::LuaTable* LuaStartCinematicCamera_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140544a10
luascript::LuaTable* LuaSuspendAI_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140544ec0
luascript::LuaTable* LuaTransitionToTacticalCamera_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140545ca0
luascript::LuaTable* LuaWeatherAudioPause_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140545da0
luascript::LuaTable* LuaFOWRevealCommandClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140698f80
luascript::LuaTable* LuaPlayMusicClass_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406a6830
}  // namespace leaf
