#include "game/config/game_constants.hpp"
// Lua binding group lua_as. See REPORT.txt for the assigned routines whose
// shared wrapper fields or recovered entry points are not yet declared.
#include "game/lua/lua_as/leaf_api_lua_as.hpp"

#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"

namespace leaf {
namespace {

using luascript::AITargetLocationWrapper;
using luascript::GameObjectWrapper;
using luascript::LuaScriptClass;
using luascript::LuaTable;
using luascript::LuaVar;

struct WeaponTypeFields {
    std::uint8_t Unknown00[0x45];
    std::uint8_t Targets_Shields;                 // +0x45
    std::uint8_t Unknown46;
    std::uint8_t Targets_Hull;                    // +0x47
    std::uint8_t Unknown48[0x440 - 0x48];
    std::int32_t Damage_Type;                    // +0x440
    std::uint8_t Unknown444[0x474 - 0x444];
    float Damage;                               // +0x474
    std::uint8_t Unknown478[4];
    float Alternate_Damage;                     // +0x47c
};
static_assert(offsetof(WeaponTypeFields, Targets_Shields) == 0x45);
static_assert(offsetof(WeaponTypeFields, Targets_Hull) == 0x47);
static_assert(offsetof(WeaponTypeFields, Damage_Type) == 0x440);
static_assert(offsetof(WeaponTypeFields, Damage) == 0x474);
static_assert(offsetof(WeaponTypeFields, Alternate_Damage) == 0x47c);

struct ObjectTypeFields {
    std::uint8_t Unknown00[0x438];
    std::int32_t Hull_Armor_Type;                 // +0x438
    std::int32_t Shield_Armor_Type;               // +0x43c
    std::uint8_t Unknown440[0xc48 - 0x440];
    std::int32_t Weapon_Count;                   // +0xc48
};
static_assert(offsetof(ObjectTypeFields, Hull_Armor_Type) == 0x438);
static_assert(offsetof(ObjectTypeFields, Shield_Armor_Type) == 0x43c);
static_assert(offsetof(ObjectTypeFields, Weapon_Count) == 0xc48);

ObjectTypeFields* Object_Type(GameObjectClass* object) {
    return static_cast<ObjectTypeFields*>(object->Type);
}

bool Is_Team(GameObjectClass* object) {
    return static_cast<std::uint8_t>(object->Unknown330[12]) != 0xff;
}

// The selected weapon index occupies the high dword of the declared +0x320
// field. Keep the original wrapper's selection when its team is resolved.
std::int32_t Selected_Weapon(GameObjectClass* object) {
    return static_cast<std::int32_t>(object->Unknown320 >> 32);
}

LuaTable* Bool_Result(GameObjectWrapper* self, bool value) {
    return luascript::Return_Variable(self, luascript::New_Bool(value));
}

}  // namespace

// 0x140580c50. Parameter validation follows the early source-weapon checks.
LuaTable* GameObjectWrapper_Should_Switch_Weapons(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    GameObjectClass* source = self->Object;
    if (source == nullptr) return nullptr;
    if (Is_Team(source)) {
        source = static_cast<GameObjectClass*>(Get_First_Node_Link(source->TeamData));
        if (source == nullptr) return Bool_Result(self, false);
    }
    if (Object_Type(source)->Weapon_Count < 2) {
        auto* value = luascript::New_Bool(false);
        if (value == nullptr) return nullptr;
        LuaTable* table = luascript::Alloc_Lua_Table();
        luascript::Push(table, value);
        return table;
    }
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1b60), count);
        return nullptr;
    }

    GameObjectWrapper* object = nullptr;
    LuaVar* argument = luascript::Param(params, 0);
    if (argument != nullptr && luascript::Is_Kind_Of(argument, luascript::type_info::kGameObjectWrapper)) {
        luascript::Add_Ref(argument);
        object = static_cast<GameObjectWrapper*>(argument);
    }
    AITargetLocationWrapper* ai_target = nullptr;
    argument = luascript::Param(params, 0);
    if (argument != nullptr && luascript::Is_Kind_Of(argument, luascript::type_info::kAITargetLocationWrapper)) {
        luascript::Add_Ref(argument);
        ai_target = static_cast<AITargetLocationWrapper*>(argument);
    }
    auto finish = [object, ai_target](LuaTable* result) {
        if (ai_target != nullptr) luascript::Release(ai_target);
        if (object != nullptr) luascript::Release(object);
        return result;
    };
    if (object == nullptr && ai_target == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1bc0));
        return finish(nullptr);
    }
    if ((object != nullptr && object->Object == nullptr) ||
        (ai_target != nullptr && ai_target->Target == nullptr)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1c30));
        return finish(nullptr);
    }

    GameObjectClass* target;
    if (object != nullptr) {
        target = object->Object;
    } else {
        target = ai_target->Target->Get_Target_Object();
        if (target == nullptr) {
            game_stl::String name;
            game_stl::String* returned_name = ai_target->Target->Get_Name(&name);
            luascript::Script_Error(script, reimpl::at<const char>(0x1408a1c80), returned_name->c_str());
            game_stl::Tidy(&name);
            return finish(nullptr);
        }
    }
    if (Is_Team(target)) {
        target = static_cast<GameObjectClass*>(Get_First_Node_Link(target->TeamData));
        if (target == nullptr) return finish(Bool_Result(self, false));
    }

    const float shield_ratio = Clamped_Ratio_Of_Child_Value_Entry(target);
    const bool shields = shield_ratio > 0.0f; // Unordered follows the hull branch.
    const std::int32_t armor = shields ? Object_Type(target)->Shield_Armor_Type : Object_Type(target)->Hull_Armor_Type;
    auto* current = static_cast<WeaponTypeFields*>(Entry_Value_At_Or_Null(source->Type, Selected_Weapon(self->Object)));
    if (current == nullptr) return finish(nullptr);
    float current_damage = current->Damage;
    current_damage *= Find_Type_Pair_Multiplier_CV(engine::config::Game_Constants_Field<void,0x0>(), current->Damage_Type, armor);
    if ((shields ? current->Targets_Shields : current->Targets_Hull) == 0) current_damage = 0.0f;

    for (std::int32_t index = 0; index < Object_Type(source)->Weapon_Count; ++index) {
        if (Selected_Weapon(source) == index) continue;
        auto* candidate = static_cast<WeaponTypeFields*>(Entry_Value_At_Or_Null(source->Type, index));
        if (candidate == nullptr || (shields ? candidate->Targets_Shields : candidate->Targets_Hull) == 0) continue;
        float damage = candidate->Damage;
        // comiss / ja keeps Damage only on ordered greater-than. In particular,
        // NaN selects Alternate_Damage, matching the original branch direction.
        if (!(damage > candidate->Alternate_Damage)) damage = candidate->Alternate_Damage;
        damage *= Find_Type_Pair_Multiplier_CV(engine::config::Game_Constants_Field<void,0x0>(), candidate->Damage_Type, armor);
        if (damage > current_damage) return finish(Bool_Result(self, true));
    }
    return finish(Bool_Result(self, false));
}

}  // namespace leaf

REIMPL_REPLACE(0x140580c50, leaf::GameObjectWrapper_Should_Switch_Weapons);
