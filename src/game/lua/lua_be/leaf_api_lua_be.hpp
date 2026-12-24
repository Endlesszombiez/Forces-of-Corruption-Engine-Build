#pragma once

#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* LandTaskForceClass_Build_All(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406ea620
luascript::LuaTable* LandTaskForceClass_Enable_Attack_Positioning(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406eaa80
luascript::LuaTable* LandTaskForceClass_Explore_Area(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406eaba0
luascript::LuaTable* LandTaskForceClass_Find_Closest_Enemy(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406ead30
luascript::LuaTable* LandTaskForceClass_Fire_Orbital_Bombardment(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406eb730
luascript::LuaTable* LandTaskForceClass_Fire_Special_Weapon(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406eb7f0
luascript::LuaTable* LandTaskForceClass_Guard_Target(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406ebdc0
luascript::LuaTable* LandTaskForceClass_Reinforce(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406ed5f0
luascript::LuaTable* SpaceTaskForceClass_Attack_Move(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1406e4fc0
} // namespace leaf
