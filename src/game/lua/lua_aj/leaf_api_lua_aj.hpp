#pragma once

#include "game/lua/script/lua_script.hpp"

namespace leaf {
namespace lua_aj {
struct LuaScriptWrapper : luascript::LuaUserVar {
    std::uint8_t Unknown28[0x10];
    luascript::LuaScriptClass* Script; // +0x38
};
static_assert(offsetof(LuaScriptWrapper, Script) == 0x38);
} // namespace lua_aj

luascript::LuaTable* LuaCreateThread_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140255080
luascript::LuaTable* LuaCreateThread_Get_Name(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140255aa0
luascript::LuaTable* LuaScriptWrapper_Get_Variable(lua_aj::LuaScriptWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140258450
luascript::LuaTable* LuaScriptWrapper_Set_Variable(lua_aj::LuaScriptWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140258bd0
luascript::LuaTable* LuaCameraToFollow_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140541170
luascript::LuaTable* LuaCreatePosition_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140541c00
luascript::LuaTable* LuaHideObject_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140542970
luascript::LuaTable* LuaHideSubObject_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140542b20
luascript::LuaTable* LuaPlayBinkMovie_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140543170
luascript::LuaTable* LuaRotateCameraBy_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405435a0
luascript::LuaTable* LuaScrollCameraTo_Function_Call(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140543a60
luascript::LuaTable* GameObjectWrapper_Can_Land_On_Planet(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x1405742b0
luascript::LuaTable* GameObjectWrapper_Get_Bone_Position(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140577c10
luascript::LuaTable* GameObjectWrapper_Get_Rate_Of_Damage_Taken(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140579820
luascript::LuaTable* GameObjectWrapper_Get_Time_Till_Dead(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140579bf0
luascript::LuaTable* GameObjectWrapper_Set_Targeting_Stickiness_Time_Threshold(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140580ac0
luascript::LuaTable* GameObjectWrapper_Stop_SFX_Event(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params); // 0x140581430

} // namespace leaf
