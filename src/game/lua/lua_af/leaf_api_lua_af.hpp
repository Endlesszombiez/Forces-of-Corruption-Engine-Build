#pragma once
// Script methods of GameObjectWrapper implemented in lua_af.cpp (namespace leaf),
// and the entry points of recovered helpers that live in other files'
// anonymous namespaces (appended at the end of those files, see REPORT.txt).
#include <cstdint>

#include "game/lua/script/lua_script.hpp"

namespace leaf {
luascript::LuaTable* GameObjectWrapper_Activate_Ability(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140570580
luascript::LuaTable* GameObjectWrapper_Can_Move(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405744a0
luascript::LuaTable* GameObjectWrapper_Enable_Dynamic_LOD(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140575b80
luascript::LuaTable* GameObjectWrapper_Explore_Area(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140576000
luascript::LuaTable* GameObjectWrapper_Fire_Tactical_Superweapon(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140576a40
luascript::LuaTable* GameObjectWrapper_Get_Current_Projectile_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140578470
luascript::LuaTable* GameObjectWrapper_Get_Is_Planet_AI_Usable(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140578d40
luascript::LuaTable* GameObjectWrapper_Is_In_Garrison(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057bf10
luascript::LuaTable* GameObjectWrapper_Is_On_Diversion(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057c1f0
luascript::LuaTable* GameObjectWrapper_Is_Planet_Destroyed(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057c2e0
luascript::LuaTable* GameObjectWrapper_Is_Tactical_Superweapon_Ready(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057c4d0
luascript::LuaTable* GameObjectWrapper_Move_To(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14057e520
luascript::LuaTable* GameObjectWrapper_Set_Garrison_Spawn(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140580250
luascript::LuaTable* GameObjectWrapper_Set_Importance(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140580360
luascript::LuaTable* GameObjectWrapper_Teleport(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1405819e0

// Entry points of helpers recovered in anonymous namespaces (see REPORT.txt).
void* Construct_ExploreAreaBlockStatus_Entry(void* self);  // 0x1406afec0 (leaf_aj.cpp)
std::uint8_t Global_Kind_Or_Owner_Flag_Entry(std::uintptr_t ignored, void* object);  // 0x1403fa420 (leaf_jc.cpp)
bool Is_Inner_Value_Four_Entry(void* self);  // 0x14042a6b0 (leaf_al.cpp)
void Set_Flag_198_If_Listed_Entry(void* self_void, std::uint8_t value);  // 0x140264690 (leaf_fb_objects.cpp)
}  // namespace leaf
