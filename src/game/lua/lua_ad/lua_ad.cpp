#include "game/lua/script/string_value.hpp"
// Script methods of GameObjectTypeWrapper (lua_ad group). The wrapper's
// self->Type (+0x28) is the GameObjectTypeClass; the fields read here are
// given by a local record below (only the offsets these routines touch).
#include "leaf_api_lua_ad.hpp"

#include "core/hook.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"

namespace leaf {
namespace {

// GameObjectTypeClass: only the fields used by the routines in this file.
struct GameObjectTypeRecord {
    std::uint8_t Pad0[0xc1];
    std::uint8_t Build_Lock_Flag_c1;    // +0xc1 nonzero enables Is_Build_Locked (original name unknown)
    std::uint8_t Pad_c2[0xf8 - 0xc2];
    game_stl::String Name;              // +0xf8 the type's name, copied by Get_Name
    std::uint8_t Pad118[0x500 - 0x118];
    float Max_Range;                    // +0x500
    float Min_Range;                    // +0x504
    std::uint8_t Pad508[0x878 - 0x508];
    std::int32_t Score_Cost_Credits;    // +0x878 (cvtdq2ps: signed)
    std::uint8_t Pad87c[0x89c - 0x87c];
    std::uint32_t Tech_Level;           // +0x89c (zero-extended, converted as 64-bit)
    std::uint32_t Base_Level;           // +0x8a0 (zero-extended, converted as 64-bit)
    std::uint8_t Pad8a4[0x1fe8 - 0x8a4];
    std::uint32_t Defense_Class;        // +0x1fe8 (unsigned; laser and missile shield tests, original name unknown)
};
static_assert(offsetof(GameObjectTypeRecord, Build_Lock_Flag_c1) == 0xc1);
static_assert(offsetof(GameObjectTypeRecord, Name) == 0xf8);
static_assert(offsetof(GameObjectTypeRecord, Max_Range) == 0x500);
static_assert(offsetof(GameObjectTypeRecord, Min_Range) == 0x504);
static_assert(offsetof(GameObjectTypeRecord, Score_Cost_Credits) == 0x878);
static_assert(offsetof(GameObjectTypeRecord, Tech_Level) == 0x89c);
static_assert(offsetof(GameObjectTypeRecord, Base_Level) == 0x8a0);
static_assert(offsetof(GameObjectTypeRecord, Defense_Class) == 0x1fe8);

// PlayerClass: only the key that Is_Affiliated_With compares with the type's list.
struct PlayerRecord {
    std::uint8_t Pad0[0x68];
    std::uint64_t Affiliation_Key;      // +0x68 (passed to the type's affiliation list, original name unknown)
};
static_assert(offsetof(PlayerRecord, Affiliation_Key) == 0x68);

GameObjectTypeRecord* Type_Of(luascript::GameObjectTypeWrapper* self) {
    return static_cast<GameObjectTypeRecord*>(static_cast<void*>(self->Type));
}

// cvtsi2ss with a 64-bit source on a zero-extended dword: unsigned 32-bit value.
double Uint32_As_Double(std::uint32_t value) {
    return static_cast<double>(static_cast<float>(static_cast<std::int64_t>(value)));
}

// cvtdq2ps on a signed dword, then cvtps2pd.
double Int32_As_Double(std::int32_t value) {
    return static_cast<double>(static_cast<float>(value));
}

}  // namespace

// 0x140605320: the type's base level as a number (zero-extended, converted through float).
luascript::LuaTable* GameObjectTypeWrapper_Get_Base_Level(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self, luascript::New_Number(Uint32_As_Double(Type_Of(self)->Base_Level)));
}

// 0x1406055d0: the build cost from the helper at 0x1403711c0 (called with a null second argument).
luascript::LuaTable* GameObjectTypeWrapper_Get_Build_Cost(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    GameObjectTypeRecord* type = Type_Of(self);
    const std::int32_t cost = static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(static_cast<void*>(type), nullptr));
    return luascript::Return_Variable(self, luascript::New_Number(Int32_As_Double(cost)));
}

// 0x140605690: the combat rating from 0x140370e60 (float).
luascript::LuaTable* GameObjectTypeWrapper_Get_Combat_Rating(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    const float rating = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(static_cast<void*>(Type_Of(self))));
    return luascript::Return_Variable(self, luascript::New_Number(static_cast<double>(rating)));
}

// 0x140605750: Max_Range (float field at +0x500).
luascript::LuaTable* GameObjectTypeWrapper_Get_Max_Range(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self, luascript::New_Number(static_cast<double>(Type_Of(self)->Max_Range)));
}

// 0x140605810: Min_Range (float field at +0x504).
luascript::LuaTable* GameObjectTypeWrapper_Get_Min_Range(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self, luascript::New_Number(static_cast<double>(Type_Of(self)->Min_Range)));
}

// 0x1406058e0: the score cost in credits (signed dword at +0x878).
luascript::LuaTable* GameObjectTypeWrapper_Get_Score_Cost_Credits(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self, luascript::New_Number(Int32_As_Double(Type_Of(self)->Score_Cost_Credits)));
}

// 0x140605a60: the tech level (zero-extended dword at +0x89c, converted through float).
luascript::LuaTable* GameObjectTypeWrapper_Get_Tech_Level(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self, luascript::New_Number(Uint32_As_Double(Type_Of(self)->Tech_Level)));
}

// 0x140605bc0: true when the defense class is 1, 4 or 6 (bit mask 0x52 over an index <= 6).
luascript::LuaTable* GameObjectTypeWrapper_Is_Affected_By_Laser_Defense(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    const std::uint32_t defense_class = Type_Of(self)->Defense_Class;
    const bool affected = defense_class <= 6 && ((std::uint32_t{0x52} >> defense_class) & 1u) != 0;
    return luascript::Return_Variable(self, luascript::New_Bool(affected));
}

// 0x140605c90: true when the defense class is 4 or 6 ((class - 4) & ~2 == 0).
luascript::LuaTable* GameObjectTypeWrapper_Is_Affected_By_Missile_Shield(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    const std::uint32_t shifted = Type_Of(self)->Defense_Class - 4u;
    const bool affected = (shifted & 0xfffffffdu) == 0;
    return luascript::Return_Variable(self, luascript::New_Bool(affected));
}

// 0x140605d50: one PlayerWrapper parameter; true when the player's affiliation key
// is in the type's affiliation list (0x1403751a0 = leaf::List_Contains_Pointer).
luascript::LuaTable* GameObjectTypeWrapper_Is_Affiliated_With(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    const std::uint64_t parameter_count = luascript::Param_Count(params);
    if (parameter_count != 1) {
        luascript::Script_Error(script, "GameObjectTypeWrapper::Is_Affiliated_With -- invalid number of parameters.  Expected 1, got %d.", parameter_count);
        return nullptr;
    }
    luascript::LuaVar* param = luascript::Param(params, 0);
    if (param == nullptr || !luascript::Is_Kind_Of(param, luascript::type_info::kPlayerWrapper)) {
        luascript::Script_Error(script, "GameObjectTypeWrapper::Is_Affiliated_With -- invalid type for parameter 1.  Expected player");
        return nullptr;
    }
    luascript::Add_Ref(param);
    auto* wrapper = static_cast<luascript::PlayerWrapper*>(param);
    auto* player = static_cast<PlayerRecord*>(static_cast<void*>(wrapper->Player));
    GameObjectTypeRecord* type = Type_Of(self);
    const bool affiliated = leaf::List_Contains_Pointer(static_cast<void*>(type),
                                                        reinterpret_cast<void*>(static_cast<std::uintptr_t>(player->Affiliation_Key)));
    luascript::LuaBool* result = luascript::New_Bool(affiliated);
    if (result == nullptr) {
        luascript::Release(param);
        return nullptr;
    }
    luascript::LuaTable* table = luascript::Return_Variable(self, result);
    luascript::Release(param);
    return table;
}

// 0x140605ef0: one PlayerWrapper parameter; true when the type's build-lock flag (+0xc1)
// is set and the player's list (0x140282580 = statics::Contains_Pointer<0x1b0, 0x1b8>)
// does not contain the type.
luascript::LuaTable* GameObjectTypeWrapper_Is_Build_Locked(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    const std::uint64_t parameter_count = luascript::Param_Count(params);
    if (parameter_count != 1) {
        luascript::Script_Error(script, "GameObjectTypeWrapper::Is_Build_Locked -- invalid number of parameters.  Expected 1, got %d.", parameter_count);
        return nullptr;
    }
    luascript::LuaVar* param = luascript::Param(params, 0);
    if (param == nullptr || !luascript::Is_Kind_Of(param, luascript::type_info::kPlayerWrapper)) {
        luascript::Script_Error(script, "GameObjectTypeWrapper::Is_Build_Locked -- invalid type for parameter 1.  Expected player");
        return nullptr;
    }
    luascript::Add_Ref(param);
    GameObjectTypeRecord* type = Type_Of(self);
    const bool locked_flag = type->Build_Lock_Flag_c1 != 0;
    auto* wrapper = static_cast<luascript::PlayerWrapper*>(param);
    const bool in_list = statics::Contains_Pointer<0x1b0, 0x1b8>(static_cast<const void*>(wrapper->Player),
                                                                 static_cast<const void*>(type));
    const bool locked = locked_flag && !in_list;
    luascript::LuaBool* result = luascript::New_Bool(locked);
    if (result == nullptr) {
        luascript::Release(param);
        return nullptr;
    }
    luascript::LuaTable* table = luascript::Return_Variable(self, result);
    luascript::Release(param);
    return table;
}

// 0x140606130: one PlayerWrapper parameter; true when the type is in the player's
// second list (0x140282550 = statics::Contains_Pointer<0x1c8, 0x1d0>).
luascript::LuaTable* GameObjectTypeWrapper_Is_Obsolete(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    const std::uint64_t parameter_count = luascript::Param_Count(params);
    if (parameter_count != 1) {
        luascript::Script_Error(script, "GameObjectTypeWrapper::Is_Obsolete -- invalid number of parameters.  Expected 1, got %d.", parameter_count);
        return nullptr;
    }
    luascript::LuaVar* param = luascript::Param(params, 0);
    if (param == nullptr || !luascript::Is_Kind_Of(param, luascript::type_info::kPlayerWrapper)) {
        luascript::Script_Error(script, "GameObjectTypeWrapper::Is_Obsolete -- invalid type for parameter 1.  Expected player");
        return nullptr;
    }
    luascript::Add_Ref(param);
    auto* wrapper = static_cast<luascript::PlayerWrapper*>(param);
    GameObjectTypeRecord* type = Type_Of(self);
    const bool obsolete = statics::Contains_Pointer<0x1c8, 0x1d0>(static_cast<const void*>(wrapper->Player),
                                                                  static_cast<const void*>(type));
    luascript::LuaBool* result = luascript::New_Bool(obsolete);
    if (result == nullptr) {
        luascript::Release(param);
        return nullptr;
    }
    luascript::LuaTable* table = luascript::Return_Variable(self, result);
    luascript::Release(param);
    return table;
}

// 0x1406063c0: the type's name as a new LuaString. The string is copied with the game's
// copy constructor (0x14001e680 = leaf::Copy_String_Construct), the same copy the original inlines.
luascript::LuaTable* GameObjectTypeWrapper_Get_Name(luascript::GameObjectTypeWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self,static_cast<luascript::LuaVar*>(engine::lua::New_String_Copy(&Type_Of(self)->Name)));
}

}  // namespace leaf

REIMPL_REPLACE(0x140605320, leaf::GameObjectTypeWrapper_Get_Base_Level);
REIMPL_REPLACE(0x1406055d0, leaf::GameObjectTypeWrapper_Get_Build_Cost);
REIMPL_REPLACE(0x140605690, leaf::GameObjectTypeWrapper_Get_Combat_Rating);
REIMPL_REPLACE(0x140605750, leaf::GameObjectTypeWrapper_Get_Max_Range);
REIMPL_REPLACE(0x140605810, leaf::GameObjectTypeWrapper_Get_Min_Range);
REIMPL_REPLACE(0x1406058e0, leaf::GameObjectTypeWrapper_Get_Score_Cost_Credits);
REIMPL_REPLACE(0x140605a60, leaf::GameObjectTypeWrapper_Get_Tech_Level);
REIMPL_REPLACE(0x140605bc0, leaf::GameObjectTypeWrapper_Is_Affected_By_Laser_Defense);
REIMPL_REPLACE(0x140605c90, leaf::GameObjectTypeWrapper_Is_Affected_By_Missile_Shield);
REIMPL_REPLACE(0x140605d50, leaf::GameObjectTypeWrapper_Is_Affiliated_With);
REIMPL_REPLACE(0x140605ef0, leaf::GameObjectTypeWrapper_Is_Build_Locked);
REIMPL_REPLACE(0x140606130, leaf::GameObjectTypeWrapper_Is_Obsolete);
REIMPL_REPLACE(0x1406063c0, leaf::GameObjectTypeWrapper_Get_Name);
