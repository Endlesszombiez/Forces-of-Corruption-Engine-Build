#pragma once
// Function_Call (virtual slot 10) of the Lua script command classes in group
// lua_ae. Each is a LuaUserVar subclass for one script-global function; the
// signature is that of a script method: rcx = self (the command object),
// rdx = the running script, r8 = the parameter table. Results are a table or
// nullptr in rax.
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LuaStringCompare_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140255690
luascript::LuaTable* LuaCinematicZoom_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405412e0
luascript::LuaTable* LuaZoomCamera_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140545eb0
luascript::LuaTable* LuaSetCinematicEnvironment_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405441a0
luascript::LuaTable* LuaSetNewEnvironment_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405448a0
luascript::LuaTable* LuaPromoteToSpaceCinematicLayer_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405433f0
}  // namespace leaf
