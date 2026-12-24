#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
// Lua binding retry group lua_an. See REPORT.txt for unrecovered entry points.
#include "game/lua/lua_an/leaf_api_lua_an.hpp"

#include "game/collision/collision_common.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"

namespace leaf {
namespace {
using namespace luascript;

const char* Text(std::uintptr_t address) { return reimpl::at<const char>(address); }
bool Is_Argument(LuaVar* var, std::uintptr_t type) {
    return var != nullptr && Is_Kind_Of(var, type);
}
LuaVar* Retain_Argument(LuaTable* params, std::uint64_t index, std::uintptr_t type) {
    LuaVar* var = Param(params, index);
    if (!Is_Argument(var, type)) return nullptr;
    Add_Ref(var);
    return var;
}
void Assign_Reference(LuaVar*& destination, LuaVar* value) {
    if (destination == value) return;
    if (destination != nullptr) Release(destination);
    destination = value;
    if (value != nullptr) Add_Ref(value);
}

// The original reads individual bytes of the header's packed int16 table.
// Byte indices 3/7/72/81/82/83/88 correspond to object +333/337/378/381/382/383/388.
std::uint8_t Behavior_Byte(const GameObjectClass* object, std::size_t index) {
    const auto pair = static_cast<std::uint16_t>(object->Unknown330[index / 2]);
    return static_cast<std::uint8_t>(pair >> ((index % 2) * 8));
}

struct ObjectTypeFields {
    std::uint8_t Unknown00[0x13];
    bool Is_Hero;
    std::uint8_t Unknown14[0xf8 - 0x14];
    game_stl::String Name;
    std::uint8_t Unknown118[0x1650 - 0x118];
    std::uint64_t Properties;
    std::uint8_t Unknown1658[0x23ac - 0x1658];
    std::int32_t Garrison_Size;
};
static_assert(offsetof(ObjectTypeFields, Is_Hero) == 0x13);
static_assert(offsetof(ObjectTypeFields, Name) == 0xf8);
static_assert(offsetof(ObjectTypeFields, Properties) == 0x1650);
static_assert(offsetof(ObjectTypeFields, Garrison_Size) == 0x23ac);
struct FactionFields {
    std::uint8_t Unknown00[0x108];
    bool Allows_Garrison;
};
static_assert(offsetof(FactionFields, Allows_Garrison) == 0x108);
struct PlayerFields {
    std::uint8_t Unknown00[0x68];
    FactionFields* Faction;
};
static_assert(offsetof(PlayerFields, Faction) == 0x68);
struct GarrisonFields {
    std::uint8_t Unknown00[0x34];
    std::int32_t Occupied_Slots;
};
static_assert(offsetof(GarrisonFields, Occupied_Slots) == 0x34);
struct ContainedObjectFields {
    std::uint8_t Unknown00[0x20];
    GameObjectClass** Objects;
    std::int32_t Count;
};
static_assert(offsetof(ContainedObjectFields, Objects) == 0x20);
static_assert(offsetof(ContainedObjectFields, Count) == 0x28);

// Local map of RangeEventRecord, as requested by lua_script.hpp: radius,
// callback, optional type/player filters and an untouched byte at +20.
struct RangeEventFields {
    LuaVar* Radius;
    LuaVar* Callback;
    LuaVar* Type_Filter;
    LuaVar* Player_Filter;
    std::uint8_t State;
    std::uint8_t Padding21[7];
};
static_assert(sizeof(RangeEventFields) == sizeof(RangeEventRecord));
static_assert(offsetof(RangeEventFields, Callback) == 8);
static_assert(offsetof(RangeEventFields, Type_Filter) == 0x10);
static_assert(offsetof(RangeEventFields, Player_Filter) == 0x18);
static_assert(offsetof(RangeEventFields, State) == 0x20);
RangeEventFields& Last_Range_Event(GameObjectWrapper* self) {
    return *static_cast<RangeEventFields*>(static_cast<void*>(self->Range_Events.Last - 1));
}

struct WrapperCacheNode {
    std::uint8_t Unknown00[0x20];
    GameObjectWrapper* Wrapper;
};
static_assert(offsetof(WrapperCacheNode, Wrapper) == 0x20);

// The callers inline the factory rather than call 0x1405751d0.
GameObjectWrapper* Cached_Wrapper(GameObjectClass* object, LuaScriptClass* script) {
    return static_cast<GameObjectWrapper*>(engine::lua::Wrap_Game_Object(object,script,1));
}

LuaTable* Bool_Result(LuaUserVar* self, bool value) {
    return Return_Variable(self, New_Bool(value));
}

template <class Getter>
LuaTable* Tactical_Ratio(GameObjectWrapper* self, LuaScriptClass* script, std::uintptr_t error, Getter getter) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error(script, Text(error));
        return nullptr;
    }
    const bool dead = self->Object == nullptr;
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    // Getter runs only after allocation succeeds, before initializing the LuaVar.
    const double value = dead ? 0.0 : static_cast<double>(getter(self->Object));
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    number->Value = value;
    LuaTable* result = Alloc_Lua_Table();
    Push(result, number);
    return result;
}
}  // namespace

luascript::LuaTable* LuaGetGameMode_Function_Call(luascript::LuaUserVar*, luascript::LuaScriptClass*, luascript::LuaTable*) {
    auto* text = static_cast<LuaString*>(game_stl::Game_New(sizeof(LuaString)));
    if (text == nullptr) return nullptr;
    game::GameModeClass* mode = game::Active_Game_Mode();
    const auto kind = mode == nullptr ? *engine::modes::Manager_Field<game::SubGameModeType,0x1c>() : mode->Get_Sub_Mode_Type();
    game_stl::String temporary;
    game_stl::String* name = game::Sub_Game_Mode_Types()->Enum_To_String(&temporary, kind);
    text->RefCount = 0;
    engine::lua::Initialize_String_Header(text);
    Copy_String_Construct(&text->Value, name);
    LuaTable* result = Alloc_Lua_Table();
    Push(result, text);
    game_stl::Tidy(&temporary);
    return result;
}
REIMPL_REPLACE(0x140542770, leaf::LuaGetGameMode_Function_Call);

luascript::LuaTable* GameObjectWrapper_Can_Garrison(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    if (Behavior_Byte(self->Object, 83) == 0xff) return Bool_Result(self, false);
    if (self->Object->Unknown3A7 != 0) return Bool_Result(self, false);
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408a1970), count);
        return nullptr;
    }
    LuaVar* object_var = Retain_Argument(params, 0, luascript::type_info::kGameObjectWrapper);
    LuaVar* target_var = Retain_Argument(params, 0, luascript::type_info::kAITargetLocationWrapper);
    LuaTable* result = nullptr;
    GameObjectClass* target = nullptr;
    if (object_var != nullptr) {
        target = static_cast<GameObjectWrapper*>(object_var)->Object;
    } else if (target_var != nullptr && static_cast<AITargetLocationWrapper*>(target_var)->Target != nullptr) {
        target = static_cast<AITargetLocationWrapper*>(target_var)->Target->Get_Target_Object();
    } else {
        Script_Error(script, Text(0x1408a19d0));
    }
    if (target == nullptr) {
        Script_Error(script, Text(0x1408a1a38));
    } else {
        bool allowed = false;
        if (Behavior_Byte(target, 82) != 0xff || Behavior_Byte(target, 81) != 0xff || Behavior_Byte(target, 88) != 0xff) {
            auto* player = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), target->OwnerIndex));
            if (!(player != nullptr && !Flag_Table_Is_Clear(player, self->Object->OwnerIndex) && !player->Faction->Allows_Garrison)) {
                if (Masks_Overlap_Or_Unset_Entry(target, self->Object)) {
                    auto* type = static_cast<ObjectTypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
                    const std::uint32_t capacity = Remaining_Capacity_BW(target);
                    auto* garrison = reinterpret_cast<GarrisonFields*>(target->GarrisonData);
                    const auto remaining = capacity - static_cast<std::uint32_t>(garrison->Occupied_Slots) - static_cast<std::uint32_t>(type->Garrison_Size);
                    allowed = static_cast<std::int32_t>(remaining) > 0;
                }
            }
        }
        result = Bool_Result(self, allowed);
    }
    if (target_var != nullptr) Release(target_var);
    if (object_var != nullptr) Release(object_var);
    return result;
}
REIMPL_REPLACE(0x140573e80, leaf::GameObjectWrapper_Can_Garrison);

luascript::LuaTable* GameObjectWrapper_Event_Object_In_Range(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    if (Param_Count(params) < 2) {
        Script_Error(script, Text(0x14089cd80));
        return nullptr;
    }
    LuaVar* callback = Retain_Argument(params, 0, luascript::type_info::kLuaFunctionVoid);
    LuaVar* radius = Retain_Argument(params, 1, luascript::type_info::kLuaNumber);
    LuaTable* result = nullptr;
    if (callback == nullptr) {
        Script_Error(script, Text(0x14089cd20));
    } else if (radius == nullptr) {
        Script_Error(script, Text(0x14089cdd0));
    } else {
        self->Has_Range_Events = true;
        leaf::Resize_Lua_Tuples_TA(&self->Range_Events, self->Range_Events.size() + 1);
        Assign_Reference(Last_Range_Event(self).Radius, radius);
        Assign_Reference(Last_Range_Event(self).Callback, callback);
        LuaVar* type = nullptr;
        LuaVar* player = nullptr;
        if (static_cast<std::int32_t>(Param_Count(params)) > 2) {
            type = Retain_Argument(params, 2, luascript::type_info::kGameObjectTypeWrapper);
            player = Retain_Argument(params, 2, luascript::type_info::kPlayerWrapper);
            if (static_cast<std::int32_t>(Param_Count(params)) > 3) {
                if (type == nullptr) type = Retain_Argument(params, 3, luascript::type_info::kGameObjectTypeWrapper);
                if (player == nullptr) player = Retain_Argument(params, 3, luascript::type_info::kPlayerWrapper);
            }
        }
        Assign_Reference(Last_Range_Event(self).Type_Filter, type);
        Assign_Reference(Last_Range_Event(self).Player_Filter, player);
        result = Bool_Result(self, true);
        if (player != nullptr) Release(player);
        if (type != nullptr) Release(type);
    }
    if (radius != nullptr) Release(radius);
    if (callback != nullptr) Release(callback);
    return result;
}
REIMPL_REPLACE(0x140575c50, leaf::GameObjectWrapper_Event_Object_In_Range);

luascript::LuaTable* GameObjectWrapper_Force_Ability_Recharge(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const auto count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, Text(0x1408a2110), count);
        return nullptr;
    }
    if (Behavior_Byte(self->Object, 72) == 0xff) {
        auto* type = reinterpret_cast<ObjectTypeFields*>(self->Object->Type);
        Script_Error(script, Text(0x1408a2180), type->Name.c_str());
        return nullptr;
    }
    void* timer = self->Object->Get_Interface(0x46);
    if (timer == nullptr) return nullptr;
    LuaVar* argument = Retain_Argument(params, 0, luascript::type_info::kLuaString);
    if (argument == nullptr) {
        Script_Error(script, Text(0x1408a21f0));
        return nullptr;
    }
    auto* name = static_cast<LuaString*>(argument);
    std::int32_t ability = 0;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, Text(0x1408a2250), name->Value.c_str());
        Release(argument);
        return nullptr;
    }
    leaf::Arm_Modified_Recharge_VV(timer, ability);
    if (Param_Count(params) == 2) {
        LuaVar* value = Retain_Argument(params, 1, luascript::type_info::kLuaNumber);
        if (value == nullptr) {
            Script_Error(script, Text(0x1408a22a0));
        } else {
            const double seconds = static_cast<LuaNumber*>(value)->Value;
            // COMISD 0, seconds; JBE accepts unordered (NaN) as well as >=0.
            if (seconds < 0.0) Script_Error(script, Text(0x1408a2300));
            else Set_Ability_Recharge_Countdown(timer, ability, static_cast<float>(seconds));
            Release(value);
        }
    }
    Release(argument);
    return nullptr;
}
REIMPL_REPLACE(0x140576b70, leaf::GameObjectWrapper_Force_Ability_Recharge);

luascript::LuaTable* GameObjectWrapper_Get_Build_Pad_Contents(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    if (self->Object == nullptr) {
        Script_Error(script, Text(0x14089c9a0));
        return nullptr;
    }
    void* pad = self->Object->Get_Interface(0x29);
    if (pad == nullptr) {
        auto* type = reinterpret_cast<ObjectTypeFields*>(self->Object->Type);
        Script_Message(script, Text(0x14089c9f0), type->Name.c_str());
        return nullptr;
    }
    // Both registered getters read their second argument, not their nominal this.
    auto* object = static_cast<GameObjectClass*>(statics::Field_Of_Field_Or_Null<0x150, 0x10>(pad, reinterpret_cast<const std::uint8_t*>(self->Object)));
    if (object == nullptr) {
        object = static_cast<GameObjectClass*>(statics::Field_Of_Field_Or_Null<0x150, 8>(pad, reinterpret_cast<const std::uint8_t*>(self->Object)));
        if (object == nullptr) return nullptr;
    }
    auto* wrapper = Cached_Wrapper(object, script);
    LuaTable* result = Alloc_Lua_Table();
    Push(result, wrapper);
    return result;
}
REIMPL_REPLACE(0x140577e20, leaf::GameObjectWrapper_Get_Build_Pad_Contents);

luascript::LuaTable* GameObjectWrapper_Get_Contained_Heroes(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    if (self->Object == nullptr) {
        Script_Error(script, Text(0x14089c860));
        return nullptr;
    }
    LuaTable* heroes = Alloc_Lua_Table();
    auto* contained = reinterpret_cast<ContainedObjectFields*>(self->Object->FlagshipData);
    if (contained != nullptr && contained->Count > 0) {
        for (std::int32_t i = 0; i < contained->Count; ++i) {
            GameObjectClass* object = contained->Objects[i];
            if (reinterpret_cast<ObjectTypeFields*>(object->Type)->Is_Hero) Push(heroes, Cached_Wrapper(object, script));
        }
    }
    if (Behavior_Byte(self->Object, 7) != 0xff) {
        auto* transport = gameobject::Get_Transport_Objects(self->Object);
        // This path returns null even though the inner table may already have entries.
        if (transport == nullptr) return nullptr;
        for (std::int32_t i = 0; i < transport->ActiveCount; ++i) {
            auto* object = static_cast<GameObjectClass*>(transport->Vector[i]);
            if (reinterpret_cast<ObjectTypeFields*>(object->Type)->Is_Hero) Push(heroes, Cached_Wrapper(object, script));
        }
    }
    if (heroes == nullptr) return nullptr;
    LuaTable* result = Alloc_Lua_Table();
    Push(result, heroes);
    return result;
}
REIMPL_REPLACE(0x140577fd0, leaf::GameObjectWrapper_Get_Contained_Heroes);

luascript::LuaTable* GameObjectWrapper_Get_Energy(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    return Tactical_Ratio(self, script, 0x14089b480, [](GameObjectClass* object) { return Clamped_Ratio_Of_Ref298_Entry(object); });
}
REIMPL_REPLACE(0x140578660, leaf::GameObjectWrapper_Get_Energy);

luascript::LuaTable* GameObjectWrapper_Get_Garrisoned_Units(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    LuaTable* units = Alloc_Lua_Table();
    if (Behavior_Byte(self->Object, 81) == 0xff && Behavior_Byte(self->Object, 82) == 0xff && Behavior_Byte(self->Object, 88) == 0xff) {
        return Return_Variable(self, units);
    }
    auto* contained = reinterpret_cast<ContainedObjectFields*>(self->Object->FlagshipData);
    if (contained != nullptr) {
        for (std::int32_t i = 0; i < contained->Count; ++i) {
            GameObjectClass* object = contained->Objects[i];
            if (object != nullptr && Behavior_Byte(object, 83) != 0xff) Push(units, Cached_Wrapper(object, script));
        }
    }
    if (units == nullptr) return nullptr;
    LuaTable* result = Alloc_Lua_Table();
    Push(result, units);
    return result;
}
REIMPL_REPLACE(0x1405788c0, leaf::GameObjectWrapper_Get_Garrisoned_Units);

luascript::LuaTable* GameObjectWrapper_Get_Shield(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    return Tactical_Ratio(self, script, 0x14089b420, [](GameObjectClass* object) { return Clamped_Ratio_Of_Child_Value_Entry(object); });
}
REIMPL_REPLACE(0x140579980, leaf::GameObjectWrapper_Get_Shield);

luascript::LuaTable* GameObjectWrapper_Has_Ability(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x14089dcc0), count);
        return nullptr;
    }
    if (self->Object == nullptr) return nullptr;
    LuaVar* argument = Retain_Argument(params, 0, luascript::type_info::kLuaString);
    if (argument == nullptr) {
        Script_Error(script, Text(0x14089dd20));
        return nullptr;
    }
    auto* name = static_cast<LuaString*>(argument);
    std::int32_t ability = 0;
    LuaTable* result = nullptr;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, Text(0x14089dd70), name->Value.c_str());
    } else {
        auto* boolean = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
        if (boolean != nullptr) {
            const std::uint8_t value = static_cast<std::uint8_t>(leaf::Has_Unit_Ability_VO(self->Object, ability));
            boolean->RefCount = 0;
            engine::lua::Initialize_Bool_Header(boolean);
            *reinterpret_cast<std::uint8_t*>(&boolean->Value) = value;
        }
        result = Return_Variable(self, boolean);
    }
    Release(argument);
    return result;
}
REIMPL_REPLACE(0x140579db0, leaf::GameObjectWrapper_Has_Ability);

luascript::LuaTable* GameObjectWrapper_Has_Property(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x14089e440), count);
        return nullptr;
    }
    LuaVar* argument = Retain_Argument(params, 0, luascript::type_info::kLuaString);
    if (argument == nullptr) {
        Script_Error(script, Text(0x14089e4a0));
        return nullptr;
    }
    auto* name = static_cast<LuaString*>(argument);
    std::uint64_t properties = 0;
    LuaTable* result = nullptr;
    if (!game::Game_Object_Property_Types()->String_To_Enum(&name->Value, &properties)) {
        Script_Error(script, Text(0x14089e500), name->Value.c_str());
    } else {
        auto* boolean = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
        if (boolean != nullptr) {
            auto* type = static_cast<ObjectTypeFields*>(Query_Slot2_Then_Forward(self->Object));
            boolean->RefCount = 0;
            engine::lua::Initialize_Bool_Header(boolean);
            boolean->Value = (properties & type->Properties) != 0;
        }
        result = Return_Variable(self, boolean);
    }
    Release(argument);
    return result;
}
REIMPL_REPLACE(0x14057a430, leaf::GameObjectWrapper_Has_Property);

}  // namespace leaf
