#pragma once

#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"

namespace leaf {
namespace lua_ai {

struct DistributionEntry {
    luascript::LuaVar* Value;
    float Cumulative_Weight;
    std::uint32_t Padding0c;
};
static_assert(sizeof(DistributionEntry) == 0x10);
static_assert(offsetof(DistributionEntry, Cumulative_Weight) == 8);

// LuaDiscreteDistributionClass owns its cumulative-weight vector at +0x28.
struct LuaDiscreteDistributionClass : luascript::LuaUserVar {
    game_stl::Vector<DistributionEntry> Entries;
};
static_assert(offsetof(LuaDiscreteDistributionClass, Entries) == 0x28);
static_assert(sizeof(LuaDiscreteDistributionClass) == 0x40);

}  // namespace lua_ai

luascript::LuaTable* LuaUserVar_Is_Pool_Safe(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140245ca0
luascript::LuaTable* PositionWrapper_Get_XYZ(lua_ag::PositionWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14060ed40
luascript::LuaTable* WeightedTypeListClass_Create(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14068dee0
luascript::LuaTable* GalacticFreeStoreClass_Is_Unit_In_Transit(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14068f270
luascript::LuaTable* GalacticFreeStoreClass_Is_Unit_Safe(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x14068f410
luascript::LuaTable* FindPlanetClass_Get_All_Planets(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x140697190
luascript::LuaTable* LuaDiscreteDistributionClass_Create(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406a39c0
luascript::LuaTable* LuaDiscreteDistributionClass_Insert(lua_ai::LuaDiscreteDistributionClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406a3be0
luascript::LuaTable* LuaDiscreteDistributionClass_Sample(lua_ai::LuaDiscreteDistributionClass* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406a3f80
luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Ambient_VO(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406a9f00
luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Enemy_Sighted_VO(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406a9f90
luascript::LuaTable* LuaSFXCommandsClassClass_Allow_HUD_VO(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406aa020
luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Localized_SFXEvents(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406aa0b0
luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Unit_Reponse_VO(luascript::LuaUserVar* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);  // 0x1406aa140

}  // namespace leaf
