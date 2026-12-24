#include "game/modes/manager.hpp"
// GameObjectWrapper script methods (group lua_z). Each one reads the wrapped
// object at self->Object; a null object returns no result (and most of them
// report a script error first). Results are built the way the originals do:
// the Lua value is allocated before the object is queried, then the result
// table is taken from the pool and the value is pushed.
#include <cstddef>
#include <cstdint>

#include "game/lua/script/lua_script.hpp"

#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/lua/lua_z/leaf_api_lua_z.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"

namespace leaf {
namespace {

// GameObjectTypeClass is only forward declared here. The object's type record
// holds an int32 at +0x2398 that Can_Garrison_Fire tests; this view names just
// that field.
struct GameObjectTypeView {
    std::uint8_t Pad_00[0x2398];
    std::int32_t Unknown2398;       // +0x2398 compared with 0 by Can_Garrison_Fire
};
static_assert(offsetof(GameObjectTypeView, Unknown2398) == 0x2398);

// The global object at 0x140b15418 (the object manager; its class is not
// declared yet). Its virtual slot 0xf0 takes no argument and returns a bool.
bool Manager_Slot_F0_Test() {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    void** vtable = *reinterpret_cast<void***>(manager);
    auto slot = reinterpret_cast<bool (*)(void*)>(vtable[0xf0 / sizeof(void*)]);
    return slot(manager);
}

}  // namespace

// GameObjectWrapper::Are_Engines_Online (0x140572d90): a bool, true when the
// object has no locomotor data or its locomotor byte at +0xd0 is set.
luascript::LuaTable* GameObjectWrapper_Are_Engines_Online(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    if (self->Object == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089c8b0));
        return nullptr;
    }
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    const LocomotorDataPackClass* locomotor = self->Object->LocomotorData;
    // The original stores the raw byte; any nonzero value is a true flag.
    result->Value = locomotor == nullptr ? true : locomotor->Bytes_d0.First != 0;
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Can_Garrison_Fire (0x1405741c0): true when the object's
// type record has a positive int32 at +0x2398.
luascript::LuaTable* GameObjectWrapper_Can_Garrison_Fire(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    const auto* type = static_cast<const GameObjectTypeView*>(self->Object->Type);
    result->Value = type->Unknown2398 > 0;
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Contains_Hero (0x140574fb0): a bool from 0x14038fa20(object, 0).
luascript::LuaTable* GameObjectWrapper_Contains_Hero(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    if (self->Object == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089c810));
        return nullptr;
    }
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = static_cast<bool>(leaf::Find_Selectable_In_Hierarchy_VM(self->Object, nullptr));
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Get_Health (0x140578c30; the Lua name is not in the
// binding table, so Get_Health is used): the object's clamped progress as a
// number. Fails with a script error when the object manager reports false,
// before the object itself is checked.
luascript::LuaTable* GameObjectWrapper_Get_Health(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    if (!Manager_Slot_F0_Test()) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089b2f0));
        return nullptr;
    }
    if (self->Object == nullptr) return nullptr;
    luascript::LuaNumber* result = luascript::New_Number(0.0);
    if (result == nullptr) return nullptr;
    result->Value = Get_Clamped_Progress_BW(self->Object);
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Get_Parent_Mode_Object_ID (0x140579480): the object's
// int32 at +0x54 as a number; no result when it is 0x3fffff ("none").
luascript::LuaTable* GameObjectWrapper_Get_Parent_Mode_Object_ID(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    const std::int32_t id = self->Object->Unknown54;
    if (id == 0x3fffff) return nullptr;
    luascript::LuaNumber* result = luascript::New_Number(0.0);
    if (result == nullptr) return nullptr;
    result->Value = static_cast<double>(id);
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Has_Attack_Target (0x14057a170): true when 0x140397a40
// (Find_Attached_Target_BQ, second argument null) finds a target.
luascript::LuaTable* GameObjectWrapper_Has_Attack_Target(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = Find_Attached_Target_BQ(self->Object, nullptr) != nullptr;
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Is_Corrupted (0x14057b950): 0x1403a0910 on the object.
luascript::LuaTable* GameObjectWrapper_Is_Corrupted(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = Target_Field_2f4_Not_Minus_One(self->Object);
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Is_In_Asteroid_Field (0x14057be30): 0x14039a620 on the object.
luascript::LuaTable* GameObjectWrapper_Is_In_Asteroid_Field(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = static_cast<bool>(leaf::Has_Overlapping_Mask_Object_WT(self->Object));
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Is_In_Ion_Storm (0x14057c030): 0x14039a840 on the object.
luascript::LuaTable* GameObjectWrapper_Is_In_Ion_Storm(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = static_cast<bool>(leaf::Object_Or_Children_In_Region_VN(self->Object));
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Is_In_Nebula (0x14057c110): 0x14039aa60 on the object.
luascript::LuaTable* GameObjectWrapper_Is_In_Nebula(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = static_cast<bool>(leaf::Is_Recently_Moving_Hierarchy_VM(self->Object));
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Is_Selectable (0x14057c3e0): true when the object has
// selection data (+0xb0) whose Flag38 is set.
luascript::LuaTable* GameObjectWrapper_Is_Selectable(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    const SelectionDataPackClass* selection = self->Object->SelectionData;
    result->Value = selection != nullptr && selection->Flag38;
    return luascript::Return_Variable(self, result);
}

// GameObjectWrapper::Set_All_Abilities_Autofire (0x14057ff10): one LuaBool
// parameter. For each of the 77 ability slots (0..0x4c) whose 0x1403986b0
// test accepts the slot, 0x1403a78b0 is applied with the flag and the script.
// The object is re-read from the wrapper on every iteration, as the original does.
luascript::LuaTable* GameObjectWrapper_Set_All_Abilities_Autofire(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t parameter_count = luascript::Param_Count(params);
    if (parameter_count != 1) {
        luascript::Script_Error(script, "GameObjectWrapper::Set_All_Abilities_Autofire -- invalid number of parameters.  Expected 1, got %d.", parameter_count);
        return nullptr;
    }
    luascript::LuaVar* element = luascript::Param(params, 0);
    if (element == nullptr || !luascript::Is_Kind_Of(element, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089dfa0));
        return nullptr;
    }
    auto* flag_value = static_cast<luascript::LuaBool*>(element);
    luascript::Add_Ref(element);
    for (std::int32_t index = 0; index < 0x4d; ++index) {
        if (static_cast<bool>(leaf::Has_Unit_Ability_VO(self->Object, index))) {
            const std::uint64_t flag = static_cast<std::uint8_t>(flag_value->Value);
            leaf::Set_Ability_State_WC(self->Object, index, static_cast<std::uint8_t>(flag), reinterpret_cast<std::uint64_t>(script));
        }
    }
    luascript::Release(element);
    return nullptr;
}

}  // namespace leaf

REIMPL_REPLACE(0x140572d90, leaf::GameObjectWrapper_Are_Engines_Online);
REIMPL_REPLACE(0x1405741c0, leaf::GameObjectWrapper_Can_Garrison_Fire);
REIMPL_REPLACE(0x140574fb0, leaf::GameObjectWrapper_Contains_Hero);
REIMPL_REPLACE(0x140578c30, leaf::GameObjectWrapper_Get_Health);
REIMPL_REPLACE(0x140579480, leaf::GameObjectWrapper_Get_Parent_Mode_Object_ID);
REIMPL_REPLACE(0x14057a170, leaf::GameObjectWrapper_Has_Attack_Target);
REIMPL_REPLACE(0x14057b950, leaf::GameObjectWrapper_Is_Corrupted);
REIMPL_REPLACE(0x14057be30, leaf::GameObjectWrapper_Is_In_Asteroid_Field);
REIMPL_REPLACE(0x14057c030, leaf::GameObjectWrapper_Is_In_Ion_Storm);
REIMPL_REPLACE(0x14057c110, leaf::GameObjectWrapper_Is_In_Nebula);
REIMPL_REPLACE(0x14057c3e0, leaf::GameObjectWrapper_Is_Selectable);
REIMPL_REPLACE(0x14057ff10, leaf::GameObjectWrapper_Set_All_Abilities_Autofire);
