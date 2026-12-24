// Lua binding group lua_ap. See REPORT.txt for blocked assignments.
#include "game/lua/lua_ap/leaf_api_lua_ap.hpp"

#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"

namespace leaf {
namespace {

// Original type field name unknown: the category mask used by the two
// matchup loops in Get_AI_Power_Vs_Unit.
struct PowerTypeFields {
    std::uint8_t Unknown00[0x1648];
    std::uint64_t Categories;
};
static_assert(offsetof(PowerTypeFields, Categories) == 0x1648);

void* Power_Type(GameObjectClass* object) {
    // +0x337 is the upper byte of the fourth int16 slot in Unknown330.
    if ((static_cast<std::uint16_t>(object->Unknown330[3]) >> 8) != 0xff) return object->Type;
    return Query_Slot2_Then_Forward(object);
}

} // namespace

luascript::LuaTable* GameObjectWrapper_Get_AI_Power_Vs_Unit(
    luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    using namespace luascript;
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, "Get_AI_Power_Vs_Unit -- invalid number of parameters.  Expected 1, got %d.", count);
        return nullptr;
    }

    GameObjectWrapper* object_wrapper = nullptr;
    LuaVar* argument = Param(params, 0);
    if (argument != nullptr && Is_Kind_Of(argument, luascript::type_info::kGameObjectWrapper)) {
        Add_Ref(argument);
        object_wrapper = static_cast<GameObjectWrapper*>(argument);
    }
    AITargetLocationWrapper* target_wrapper = nullptr;
    argument = Param(params, 0);
    if (argument != nullptr && Is_Kind_Of(argument, luascript::type_info::kAITargetLocationWrapper)) {
        Add_Ref(argument);
        target_wrapper = static_cast<AITargetLocationWrapper*>(argument);
    }

    LuaTable* result = nullptr;
    GameObjectClass* target = nullptr;
    if (object_wrapper == nullptr && target_wrapper == nullptr) {
        Script_Error(script, "Get_AI_Power_Vs_Unit -- invalid type for parameter 1.  Expected object or ai target.");
    } else if ((object_wrapper != nullptr && object_wrapper->Object == nullptr) ||
               (target_wrapper != nullptr && target_wrapper->Target == nullptr)) {
        Script_Error(script, "Get_AI_Power_Vs_Unit -- target is already dead.");
    } else {
        if (object_wrapper != nullptr) {
            target = object_wrapper->Object;
        } else {
            target = target_wrapper->Target->Get_Target_Object();
            if (target == nullptr) {
                game_stl::String name;
                const auto* returned_name = target_wrapper->Target->Get_Name(&name);
                Script_Error(script, "Get_AI_Power_Vs_Unit -- ai target %s does not represent a game object (requried for this function).", returned_name->c_str());
                if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
            }
        }
        if (target != nullptr) {
            void* target_type = Power_Type(target);
            void* source_type = Power_Type(self->Object);
            const float source_fraction = static_cast<float>(leaf::Get_Speed_Fraction_RN(self->Object));
            float source_power = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(source_type));
            source_power *= source_fraction;
            float target_power = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(target_type));
            const float target_fraction = static_cast<float>(leaf::Get_Speed_Fraction_RN(target));
            const std::uint64_t target_categories = static_cast<PowerTypeFields*>(target_type)->Categories;
            target_power *= target_fraction;
            float source_multiplier = 0.0f;
            float target_multiplier = 0.0f;
            for (unsigned i = 0; i < 64; ++i) {
                const std::uint64_t category = std::uint64_t{1} << i;
                if ((target_categories & category) != 0) {
                    const float value = static_cast<float>(static_cast<double>(leaf::Average_Effect_Values_LA(source_type, static_cast<void*>(nullptr), category)));
                    // COMISS / JA skips only ordered greater: unordered assigns.
                    if (!(source_multiplier > value)) source_multiplier = value;
                }
            }
            const std::uint64_t source_categories = static_cast<PowerTypeFields*>(source_type)->Categories;
            source_power *= source_multiplier;
            for (unsigned i = 0; i < 64; ++i) {
                const std::uint64_t category = std::uint64_t{1} << i;
                if ((source_categories & category) != 0) {
                    const float value = static_cast<float>(static_cast<double>(leaf::Average_Effect_Values_LA(target_type, static_cast<void*>(nullptr), category)));
                    if (!(target_multiplier > value)) target_multiplier = value;
                }
            }
            target_power *= target_multiplier;
            LuaNumber* number = New_Number(0.0);
            if (number != nullptr) {
                number->Value = static_cast<double>(source_power - target_power);
                result = Alloc_Lua_Table();
                Push(result, number);
            }
        }
    }
    if (target_wrapper != nullptr) Release(target_wrapper);
    if (object_wrapper != nullptr) Release(object_wrapper);
    return result;
}
REIMPL_REPLACE(0x140577230, leaf::GameObjectWrapper_Get_AI_Power_Vs_Unit);

} // namespace leaf
