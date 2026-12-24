#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
// Lua binding group lua_ai. See REPORT.txt for the intentionally unregistered methods.
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"

namespace leaf {
namespace {
using namespace luascript;

struct EnemySightedOwner {
    std::uint8_t Unknown00[0x278];
    bool Suppress_Enemy_Sighted_VO;
};
static_assert(offsetof(EnemySightedOwner, Suppress_Enemy_Sighted_VO) == 0x278);

struct GalacticModeFields {
    std::uint8_t Unknown00[0x18];
    void* Object_Manager;
};
static_assert(offsetof(GalacticModeFields, Object_Manager) == 0x18);

struct Vector3 {
    float X, Y, Z;
};
static_assert(sizeof(Vector3) == 0xc);

// The nullable SmartPtr push used by Get_XYZ and Get_All_Planets. The common
// luascript::Push helper intentionally requires a non-null variable.
void Push_Nullable(LuaTable* table, LuaVar* var) {
    LuaVar* temporary = var;
    if (temporary != nullptr) Add_Ref(temporary);
    if (table->Value.Last != table->Value.End) {
        *table->Value.Last = temporary;
        if (temporary != nullptr) Add_Ref(temporary);
        ++table->Value.Last;
    } else {
        Emplace_Reallocate(&table->Value, table->Value.Last, &temporary);
    }
    if (temporary != nullptr) Release(temporary);
}

LuaTable* Single_Result(LuaVar* var) {
    if (var == nullptr) return nullptr;
    return Return_Variable(nullptr,var);
}

// Allocation precedes the coordinate read, including on the failure paths.
LuaNumber* New_Coordinate(const float* coordinate) {
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    number->Value = static_cast<double>(*coordinate);
    return number;
}

// Missing/wrong-typed arguments deliberately reach the original null
// dereference. A valid argument is retained, read, then released.
bool Optional_Allow(LuaTable* params) {
    if (Param_Count(params) == 0) return true;
    LuaVar* var = Param(params, 0);
    if (var != nullptr && Is_Kind_Of(var, luascript::type_info::kLuaBool)) {
        Add_Ref(var);
    } else {
        var = nullptr;
    }
    const bool allow = static_cast<LuaBool*>(var)->Value;
    Release(var);
    return allow;
}

template <std::uintptr_t Query>
LuaTable* Free_Store_Query(LuaUserVar* self, LuaScriptClass* script, LuaTable* params,
                          std::uintptr_t count_message, std::uintptr_t type_message) {
    const std::uint64_t count = Param_Count(params);
    if (count < 1) {
        Script_Error(script, reimpl::at<const char>(count_message), count);
    } else {
        LuaVar* var = Param(params, 0);
        if (var != nullptr && Is_Kind_Of(var, luascript::type_info::kGameObjectWrapper)) {
            if (tiny::Get_Qword_Field<0x60>(var) != 0 &&
                Find_Object_Keyed_Node_Flag_JM(self,
                    reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(var)), std::uint64_t{0}, std::uint8_t{1})) {
                // The query only runs after allocating the result succeeds.
                auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
                if (result != nullptr) {
                    result->Value = reimpl::call<bool>(Query, self,
                        reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(var)));
                    engine::lua::Initialize_Bool_Header(result);
                    result->RefCount = 0;
                }
                return Return_Variable(self, result);
            }
        }
        Script_Error(script, reimpl::at<const char>(type_message));
    }
    return Single_Result(New_Bool(false));
}
}  // namespace

luascript::LuaTable* LuaUserVar_Is_Pool_Safe(luascript::LuaUserVar*, LuaScriptClass*, LuaTable*) {
    return Single_Result(New_Bool(true));
}

luascript::LuaTable* WeightedTypeListClass_Create(luascript::LuaUserVar*, LuaScriptClass*, LuaTable*) {
    return Single_Result(static_cast<LuaVar*>(leaf::Create_Weighted_Type_List_WW(0x813u)));
}

luascript::LuaTable* LuaDiscreteDistributionClass_Create(luascript::LuaUserVar*, LuaScriptClass*, LuaTable*) {
    return Single_Result(static_cast<LuaVar*>(leaf::Allocate_Distribution_WO(0x823u)));
}

luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Ambient_VO(luascript::LuaUserVar*, LuaScriptClass*, LuaTable* params) {
    *audio::Primary_Sound_Manager_Field<bool,0x83>() = Optional_Allow(params);
    *audio::Primary_Sound_Manager_Field<std::int32_t,0x90>() = 4;
    return nullptr;
}

luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Enemy_Sighted_VO(luascript::LuaUserVar*, LuaScriptClass*, LuaTable* params) {
    const bool allow = Optional_Allow(params);
    auto* owner = *engine::modes::Manager_Field<EnemySightedOwner*,0x38>();
    if (owner != nullptr) owner->Suppress_Enemy_Sighted_VO = !allow;
    return nullptr;
}

luascript::LuaTable* LuaSFXCommandsClassClass_Allow_HUD_VO(luascript::LuaUserVar*, LuaScriptClass*, LuaTable* params) {
    *audio::Primary_Sound_Manager_Field<bool,0x82>() = Optional_Allow(params);
    *audio::Primary_Sound_Manager_Field<std::int32_t,0x8c>() = 4;
    return nullptr;
}

luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Localized_SFXEvents(luascript::LuaUserVar*, LuaScriptClass*, LuaTable* params) {
    *audio::Primary_Sound_Manager_Field<bool,0x80>() = Optional_Allow(params);
    *audio::Primary_Sound_Manager_Field<std::int32_t,0x84>() = 4;
    return nullptr;
}

luascript::LuaTable* LuaSFXCommandsClassClass_Allow_Unit_Reponse_VO(luascript::LuaUserVar*, LuaScriptClass*, LuaTable* params) {
    *audio::Primary_Sound_Manager_Field<bool,0x81>() = Optional_Allow(params);
    *audio::Primary_Sound_Manager_Field<std::int32_t,0x88>() = 4;
    return nullptr;
}

luascript::LuaTable* LuaDiscreteDistributionClass_Insert(lua_ai::LuaDiscreteDistributionClass* self, LuaScriptClass* script, LuaTable* params) {
    const std::uint64_t count = Param_Count(params);
    if (count != 2) {
        Script_Error_VR(script, "DiscreteDistribution::Insert -- invalid number of parameters.  Expected 2, got %d.", count);
        return nullptr;
    }
    LuaVar* weight = Param(params, 1);
    if (weight == nullptr || !Is_Kind_Of(weight, luascript::type_info::kLuaNumber)) {
        Script_Error_VR(script, "DiscreteDistribution::Insert -- invalid type for parameter 2.  Expected number.");
        return nullptr;
    }
    Add_Ref(weight);
    return engine::lua::With_Reference(weight,[&]() -> LuaTable* {
    LuaVar* value = Param(params, 0);
    if (value != nullptr) Add_Ref(value);
    // The callee consumes the retained value, including its rejection path.
    static_cast<bool>(leaf::Append_Weighted_Reference_SY(&self->Entries, reinterpret_cast<void**>(&value),
                      static_cast<float>(static_cast<LuaNumber*>(weight)->Value)));
    return nullptr;
    });
}

luascript::LuaTable* PositionWrapper_Get_XYZ(lua_ag::PositionWrapper* self, LuaScriptClass*, LuaTable*) {
    LuaTable* result = Single_Result(New_Coordinate(&self->X));
    // Even when X allocation failed, the original continues and dereferences
    // the null result table here. Y/Z allocation failures push null entries.
    if(result) result->AddRef();
    return engine::lua::With_Reference(result,[&]{
        for(const float* coordinate : {&self->Y,&self->Z}) {
            auto* number=New_Coordinate(coordinate);
            if(number) Push(result,number);else Push_Nullable(result,nullptr);
        }
        auto* returned=result;--returned->RefCount;result=nullptr;return returned;
    });
}

luascript::LuaTable* GalacticFreeStoreClass_Is_Unit_In_Transit(luascript::LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    return Free_Store_Query<0x14068efb0>(self, script, params, 0x1408b65f0, 0x1408b6650);
}

luascript::LuaTable* GalacticFreeStoreClass_Is_Unit_Safe(luascript::LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    return Free_Store_Query<0x1406902b0>(self, script, params, 0x1408b6970, 0x1408b69d0);
}

luascript::LuaTable* LuaDiscreteDistributionClass_Sample(lua_ai::LuaDiscreteDistributionClass* self, LuaScriptClass*, LuaTable*) {
    const std::int64_t count = self->Entries.Last - self->Entries.First;
    const auto count32 = static_cast<std::int32_t>(count);
    if (count32 == 0) return nullptr;
    const float total = self->Entries.First[(static_cast<std::uint32_t>(count32) - 1)].Cumulative_Weight;
    // COMISS 0,total followed by JAE rejects ordered nonpositive totals;
    // unordered totals continue into the random call.
    if (total <= 0.0f || count == 0) return nullptr;
    const double sample = static_cast<double>(leaf_h::Random_Float_Between(0.0f, total));
    lua_ai::DistributionEntry* entries = self->Entries.First;
    std::uint32_t last = static_cast<std::uint32_t>(self->Entries.Last - entries) - 1;
    std::uint32_t high = last;
    std::uint32_t low = 0;
    for (;;) {
        const std::uint32_t middle = (high + low) >> 1;
        const double previous = middle == 0 ? 0.0 : static_cast<double>(entries[middle - 1].Cumulative_Weight);
        // JB takes unordered as well as less-than, hence this ordered test.
        if (previous >= sample) {
            if (middle == 0) { last = 0; break; }
            high = middle - 1;
        } else {
            const double current = static_cast<double>(entries[middle].Cumulative_Weight);
            // JBE also accepts unordered.
            if (!(sample > current)) { last = middle; break; }
            if (middle >= last) break;
            low = middle + 1;
        }
    }
    LuaVar* value = entries[last].Value;
    if (value == nullptr) return nullptr;
    Add_Ref(value);
    return engine::lua::With_Reference(value,[&]{return Return_Variable(nullptr,value);});
}

luascript::LuaTable* FindPlanetClass_Get_All_Planets(luascript::LuaUserVar*, LuaScriptClass* script, LuaTable*) {
    Vector3 origin{0.0f, 0.0f, 0.0f};
    auto* mode = static_cast<GalacticModeFields*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    auto* objects = static_cast<DynamicVectorClass<void*>*>(leaf::Filter_Objects_KX(mode->Object_Manager, std::int32_t{3}, std::int32_t{-1}, std::int32_t{-1},
        reinterpret_cast<const float*>(&origin), 0.0f, std::int32_t{0x7fffffff}, std::int32_t{-1}));
    LuaTable* planets = Alloc_Lua_Table();
    if (planets != nullptr) Add_Ref(planets);
    return engine::lua::With_Reference(planets,[&]{
        for (std::int32_t i = 0; i < objects->ActiveCount; ++i) {
            LuaVar* wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(objects->Vector[i], script, true));
            if(wrapper)Push(planets,wrapper);else Push_Nullable(planets,nullptr);
        }
        return Return_Variable(nullptr,planets);
    });
}

}  // namespace leaf

REIMPL_REPLACE(0x140245ca0, leaf::LuaUserVar_Is_Pool_Safe);
REIMPL_REPLACE(0x14060ed40, leaf::PositionWrapper_Get_XYZ);
REIMPL_REPLACE(0x14068dee0, leaf::WeightedTypeListClass_Create);
REIMPL_REPLACE(0x14068f270, leaf::GalacticFreeStoreClass_Is_Unit_In_Transit);
REIMPL_REPLACE(0x14068f410, leaf::GalacticFreeStoreClass_Is_Unit_Safe);
REIMPL_REPLACE(0x140697190, leaf::FindPlanetClass_Get_All_Planets);
REIMPL_REPLACE(0x1406a39c0, leaf::LuaDiscreteDistributionClass_Create);
REIMPL_REPLACE(0x1406a3be0, leaf::LuaDiscreteDistributionClass_Insert);
REIMPL_REPLACE(0x1406a3f80, leaf::LuaDiscreteDistributionClass_Sample);
REIMPL_REPLACE(0x1406a9f00, leaf::LuaSFXCommandsClassClass_Allow_Ambient_VO);
REIMPL_REPLACE(0x1406a9f90, leaf::LuaSFXCommandsClassClass_Allow_Enemy_Sighted_VO);
REIMPL_REPLACE(0x1406aa020, leaf::LuaSFXCommandsClassClass_Allow_HUD_VO);
REIMPL_REPLACE(0x1406aa0b0, leaf::LuaSFXCommandsClassClass_Allow_Localized_SFXEvents);
REIMPL_REPLACE(0x1406aa140, leaf::LuaSFXCommandsClassClass_Allow_Unit_Reponse_VO);
