#pragma once
#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Attach_Particle_Effect(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140572e90
luascript::LuaTable* GameObjectWrapper_Get_Affiliated_Indigenous_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140577600
luascript::LuaTable* GameObjectWrapper_Get_All_Projectile_Types(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140577890
luascript::LuaTable* GameObjectWrapper_Take_Damage(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140581710
luascript::LuaTable* GameObjectWrapper_Divert(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140575710
}
