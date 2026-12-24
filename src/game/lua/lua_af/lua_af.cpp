#include "game/lua/script/blocking_status.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/modes/manager.hpp"
// GameObjectWrapper script methods, group lua_af (see ASSIGNMENT.txt; the
// addresses that are not here are listed with their reasons in REPORT.txt).
#include "game/lua/lua_af/leaf_api_lua_af.hpp"

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"

namespace leaf {
namespace {

// The global at 0x140b15418 is the space/tactical manager (its class is not
// named yet). Its virtual slot 0xe0 returns the mode int; without a manager the
// int at 0x140b153fc is the mode.
std::int32_t Manager_Mode() {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    if (manager == nullptr) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* const* vtable = *reinterpret_cast<void* const* const*>(manager);
    auto slot = reinterpret_cast<std::int32_t (*)(void*)>(vtable[0xe0 / sizeof(void*)]);
    return slot(manager);
}

// Manager virtual slot 0xf0 (a bool), as in lua_z.
bool Manager_Slot_F0_Test() {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    void* const* vtable = *reinterpret_cast<void* const* const*>(manager);
    auto slot = reinterpret_cast<bool (*)(void*)>(vtable[0xf0 / sizeof(void*)]);
    return slot(manager);
}

// Virtual slot 0x228 of the space manager: returns the state object that
// Can_Move passes to 0x140425e30.
void* Space_Slot_228(void* space) {
    void* const* vtable = *reinterpret_cast<void* const* const*>(space);
    auto slot = reinterpret_cast<void* (*)(void*)>(vtable[0x228 / sizeof(void*)]);
    return slot(space);
}

// Virtual slot 2 of GameObjectClass (vtable 0x1408661b8), called with edx = kind
// as the originals do (the class behind the result is not identified yet).
void* Call_Object_Slot2(GameObjectClass* object, std::int32_t kind) {
    void* const* vtable = *reinterpret_cast<void* const* const*>(object);
    auto slot = reinterpret_cast<void* (*)(GameObjectClass*, std::int32_t)>(vtable[2]);
    return slot(object, kind);
}

// Byte view of GameObjectClass::Unknown330, the int16 table covering 0x330-0x39b.
// The originals compare single bytes of it with 0xff; `offset` is the byte offset.
std::uint8_t Unknown330_Byte(const GameObjectClass* object, std::size_t offset) {
    return reinterpret_cast<const std::uint8_t*>(object->Unknown330)[offset - 0x330];
}

// Fields of GameObjectClass that game_object.hpp keeps inside larger members.
struct GameObjectWordsView {
    std::uint8_t Pad_000[0x320];
    float Importance_320;           // +0x320 (low dword of Unknown320)
    std::int32_t Unknown324;        // +0x324 (high dword of Unknown320)
    std::uint8_t Pad_328[0x3cb - 0x328];
    std::uint8_t Unknown3CB;        // +0x3cb (byte 3 of Unknown3C8)
};
static_assert(offsetof(GameObjectWordsView, Importance_320) == 0x320);
static_assert(offsetof(GameObjectWordsView, Unknown324) == 0x324);
static_assert(offsetof(GameObjectWordsView, Unknown3CB) == 0x3cb);

// GameObjectTypeClass is only forward declared here. The type record holds the
// name string (printed by the error messages) at +0xf8 and an int32 at +0xc48.
struct GameObjectTypeView {
    std::uint8_t Pad_00[0xf8];
    game_stl::String Name_F8;       // +0xf8
    std::uint8_t Pad_118[0xc48 - 0x118];
    std::int32_t Unknown_C48;       // +0xc48 (count checked by Get_Current_Projectile_Type)
};
static_assert(offsetof(GameObjectTypeView, Name_F8) == 0xf8);
static_assert(offsetof(GameObjectTypeView, Unknown_C48) == 0xc48);

// The name the error messages print: the object type's string at +0xf8.
const char* Type_Name_C_Str(const GameObjectClass* object) {
    return static_cast<const GameObjectTypeView*>(object->Type)->Name_F8.c_str();
}

// PlanetaryDataPackClass: the byte at +0x2c8 (not named yet).
struct PlanetaryDataView {
    std::uint8_t Pad_00[0x2c8];
    std::uint8_t Unknown2C8;
};
static_assert(offsetof(PlanetaryDataView, Unknown2C8) == 0x2c8);

// GarrisonDataPackClass: the int32 at +0x8 compared with 7 by Is_In_Garrison.
struct GarrisonDataView {
    std::uint8_t Pad_00[0x8];
    std::int32_t Unknown08;
};
static_assert(offsetof(GarrisonDataView, Unknown08) == 0x8);

// The record at +0x48 of the element that Last_Element_Or_Default returns
// (Is_On_Diversion reads bit 6 of this int32).
struct FlagRecordView {
    std::uint8_t Pad_00[0x48];
    std::int32_t Flags_48;
};
static_assert(offsetof(FlagRecordView, Flags_48) == 0x48);

// The 0x58-byte ExploreAreaBlockStatus built by 0x1406afec0: +0x20 holds the
// state id 0x82b that Explore_Area stores.
struct ExploreAreaObject {
    std::uint8_t Pad_00[0x20];
    std::int32_t Unknown20;
    std::uint8_t Pad_24[0x58 - 0x24];
};
static_assert(sizeof(ExploreAreaObject) == 0x58);
static_assert(offsetof(ExploreAreaObject, Unknown20) == 0x20);

// The 0x48-byte block status built by Activate_Ability (vtables 0x14089a558 at
// +0 and 0x14089a608 at +0x30; state id 0x825 at +0x20).
struct AbilityBlockStatusObject {
    void* Vtable_00;
    std::uint8_t Pad_08[0x20 - 0x08];
    std::int32_t Unknown20;
    std::uint8_t Pad_24[0x30 - 0x24];
    void* Vtable_30;
    std::uint64_t Unknown38;
    std::int32_t Unknown40;
};
static_assert(sizeof(AbilityBlockStatusObject) == 0x48);
static_assert(offsetof(AbilityBlockStatusObject, Unknown20) == 0x20);
static_assert(offsetof(AbilityBlockStatusObject, Vtable_30) == 0x30);
static_assert(offsetof(AbilityBlockStatusObject, Unknown38) == 0x38);
static_assert(offsetof(AbilityBlockStatusObject, Unknown40) == 0x40);

// AITargetLocationWrapper: the qword at +0x38 is the target the explore is sent to.
struct AITargetLocationWrapper : luascript::LuaUserVar {
    std::uint8_t Pad_28[0x38 - 0x28];
    void* Unknown38;                // +0x38
};
static_assert(offsetof(AITargetLocationWrapper, Unknown38) == 0x38);

}  // namespace

// 0x140570580 GameObjectWrapper::Activate_Ability(): in the space mode the
// ability is checked by 0x140570a50; then a block status is built, its
// signals are registered and it is returned. Mode zero delegates to 0x140570670.
luascript::LuaTable* GameObjectWrapper_Activate_Ability(luascript::GameObjectWrapper* self,
                                                        luascript::LuaScriptClass* script,
                                                        luascript::LuaTable* params) {
    if (Manager_Mode() == 0) {
        return reinterpret_cast<luascript::LuaTable*>(leaf::Activate_Galactic_Ability_WV(self, script, params));
    }
    if (!static_cast<bool>(leaf::Activate_Ability_ZZ(self, script, params))) return nullptr;
    // A failed allocation makes the original write to address 0x20 (not reproduced).
    void* raw = engine::lua::New_Ability_Status();
    leaf::Set_Ref_Field_28(raw, self);
    leaf::Register_Object_Triple_Signals_CP(raw, self->Object);
    return luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(raw));
}

// 0x1405744a0 GameObjectWrapper::Can_Move(): a bool. With a nonzero mode the
// space manager's state (slot 0x228) must allow the object (0x140425e30) and
// 0x14039ad40 must be false; otherwise the link object at +0x2b0 must exist and
// neither byte +0x335 nor +0x336 may be 0xff.
luascript::LuaTable* GameObjectWrapper_Can_Move(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*,
                                                luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    bool movable = false;
    if (Manager_Mode() != 0) {
        void* state = Space_Slot_228(*engine::modes::Manager_Field<void*,0x38>());
        if (state != nullptr && static_cast<bool>(leaf::Can_Move_Object_PU(state, static_cast<void*>(object)))) {
            movable = !static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(static_cast<void*>(object)));
        }
    } else if (Unknown330_Byte(object, 0x336) != 0xff) {
        GameObjectClass* link = object->Unknown2B0;
        movable = link != nullptr && Unknown330_Byte(link, 0x335) != 0xff;
    }
    return luascript::Return_Variable(self, luascript::New_Bool(movable));
}

// 0x140575b80 GameObjectWrapper::Enable_Dynamic_LOD(bool): passes the flag to
// the object's Unknown2A0 when that is set (0x140264690).
luascript::LuaTable* GameObjectWrapper_Enable_Dynamic_LOD(luascript::GameObjectWrapper* self,
                                                          luascript::LuaScriptClass* script,
                                                          luascript::LuaTable* params) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a2060));
        return nullptr;
    }
    luascript::LuaVar* flag = luascript::Param(params, 0);
    if (flag == nullptr || !luascript::Is_Kind_Of(flag, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a20b0));
        return nullptr;
    }
    luascript::Add_Ref(flag);
    const bool value = static_cast<luascript::LuaBool*>(flag)->Value;
    if (object->Unknown2A0 != nullptr) {
        Set_Flag_198_If_Listed_Entry(object->Unknown2A0, static_cast<std::uint8_t>(value));
    }
    luascript::Release(flag);
    return nullptr;
}

// 0x140576000 GameObjectWrapper::Explore_Area(target): sends the object to an
// AITargetLocationWrapper with a nonzero target at +0x38. This one does not
// test the object itself.
luascript::LuaTable* GameObjectWrapper_Explore_Area(luascript::GameObjectWrapper* self,
                                                    luascript::LuaScriptClass* script,
                                                    luascript::LuaTable* params) {
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, "GameObjectWrapper::Explore_Area -- invalid number of parameters.  Expected 1, got %d.", count);
        return nullptr;
    }
    luascript::LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kAITargetLocationWrapper)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a0840));
        return nullptr;
    }
    luascript::Add_Ref(var);
    auto* target = static_cast<AITargetLocationWrapper*>(var);
    if (target->Unknown38 == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a08a0));
        luascript::Release(var);
        return nullptr;
    }
    void* raw = game_stl::Game_New(sizeof(ExploreAreaObject));
    void* built = raw != nullptr ? leaf::Construct_ExploreAreaBlockStatus_Entry(raw) : nullptr;
    // A failed allocation makes the original write to address 0x20 (not reproduced).
    if (built == nullptr) {
        luascript::Release(var);
        return nullptr;
    }
    static_cast<ExploreAreaObject*>(built)->Unknown20 = 0x82b;
    leaf::Initialize_Explore_Status_ACY(built, static_cast<void*>(self), target->Unknown38);
    luascript::LuaTable* table = luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(built));
    luascript::Release(var);
    return table;
}

// 0x140576a40 GameObjectWrapper::Fire_Tactical_Superweapon(): a bool from the
// object's slot-2 result (kind 0x2c) through 0x14042a200.
luascript::LuaTable* GameObjectWrapper_Fire_Tactical_Superweapon(luascript::GameObjectWrapper* self,
                                                                 luascript::LuaScriptClass* script,
                                                                 luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Unknown330_Byte(object, 0x35e) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089fe00), Type_Name_C_Str(object));
        return nullptr;
    }
    void* target = Call_Object_Slot2(object, 0x2c);
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = static_cast<bool>(leaf::Begin_Superweapon_Cooldown_YK(target));
    return luascript::Return_Variable(self, result);
}

// 0x140578470 GameObjectWrapper::Get_Current_Projectile_Type(): the projectile
// type entry at the index +0x324 of the object (or of its team link when byte
// +0x348 is not 0xff), returned through 0x1406051b0.
luascript::LuaTable* GameObjectWrapper_Get_Current_Projectile_Type(luascript::GameObjectWrapper* self,
                                                                   luascript::LuaScriptClass* script,
                                                                   luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    GameObjectClass* found = object;
    if (Unknown330_Byte(object, 0x348) != 0xff) {
        found = static_cast<GameObjectClass*>(leaf::Get_First_Node_Link(static_cast<void*>(object->TeamData)));
        if (found == nullptr) return nullptr;
    }
    const std::int32_t index = reinterpret_cast<const GameObjectWordsView*>(found)->Unknown324;
    if (index < 0) return nullptr;
    auto* type = static_cast<GameObjectTypeView*>(found->Type);
    if (index >= type->Unknown_C48) return nullptr;
    void* projectile = leaf::Entry_Value_At_Or_Null(static_cast<void*>(type), index);
    void* value = static_cast<void*>(leaf::Create_Type_Wrapper_YD(projectile, script));
    return luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(value));
}

// 0x140578d40 GameObjectWrapper::Get_Is_Planet_AI_Usable(): a bool from the
// object's slot-3 result and 0x1403fa420.
luascript::LuaTable* GameObjectWrapper_Get_Is_Planet_AI_Usable(luascript::GameObjectWrapper* self,
                                                               luascript::LuaScriptClass* script,
                                                               luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Unknown330_Byte(object, 0x335) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1230), Type_Name_C_Str(object));
        return nullptr;
    }
    void* planet = Call_Object_Slot2(object, 3);
    if (planet == nullptr) return nullptr;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(planet), object) != 0;
    return luascript::Return_Variable(self, result);
}

// 0x14057bf10 GameObjectWrapper::Is_In_Garrison(): true when the garrison data
// (+0x210) of the object, or of its link object (+0x2b0) when 0x14039b1a0 says
// so, has the int32 at +8 equal to 7.
luascript::LuaTable* GameObjectWrapper_Is_In_Garrison(luascript::GameObjectWrapper* self,
                                                      luascript::LuaScriptClass*, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const bool linked = gameobject::Has_Link_Object_With_Byte_348(object);
    GameObjectClass* source = linked ? object->Unknown2B0 : object;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    const auto* garrison = static_cast<const GarrisonDataView*>(static_cast<const void*>(source->GarrisonData));
    result->Value = garrison != nullptr && garrison->Unknown08 == 7;
    return luascript::Return_Variable(self, result);
}

// 0x14057c1f0 GameObjectWrapper::Is_On_Diversion(): a bool. The object's
// locomotor qword at +0x1f0 (when set) points at a list; bit 6 of the int32 at
// +0x48 of its last element is the answer (0x14041af10).
luascript::LuaTable* GameObjectWrapper_Is_On_Diversion(luascript::GameObjectWrapper* self,
                                                       luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Unknown330_Byte(object, 0x333) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089e828));
        return nullptr;
    }
    // The original reads the locomotor data without a null test.
    const std::uint64_t list = object->LocomotorData->Value_1f0;
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    if (list != 0) {
        auto* element = static_cast<const FlagRecordView*>(foundation::Last_Movement_Command(
            reinterpret_cast<std::uint8_t*>(list)));
        result->Value = ((static_cast<std::uint32_t>(element->Flags_48) >> 6) & 1u) != 0;
    }
    return luascript::Return_Variable(self, result);
}

// 0x14057c2e0 GameObjectWrapper::Is_Planet_Destroyed(): a bool from the byte at
// +0x2c8 of the planetary data (+0xb8).
luascript::LuaTable* GameObjectWrapper_Is_Planet_Destroyed(luascript::GameObjectWrapper* self,
                                                           luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Unknown330_Byte(object, 0x335) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089e9b0));
        return nullptr;
    }
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    // The original reads the planetary data without a null test.
    result->Value = static_cast<const PlanetaryDataView*>(static_cast<const void*>(object->PlanetaryData))
                        ->Unknown2C8 != 0;
    return luascript::Return_Variable(self, result);
}

// 0x14057c4d0 GameObjectWrapper::Is_Tactical_Superweapon_Ready(): a bool from the
// object's slot-2 result (kind 0x2c) through 0x14042a6b0.
luascript::LuaTable* GameObjectWrapper_Is_Tactical_Superweapon_Ready(luascript::GameObjectWrapper* self,
                                                                     luascript::LuaScriptClass* script,
                                                                     luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Unknown330_Byte(object, 0x35e) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089fe00), Type_Name_C_Str(object));
        return nullptr;
    }
    void* target = Call_Object_Slot2(object, 0x2c);
    luascript::LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    result->Value = Is_Inner_Value_Four_Entry(target);
    return luascript::Return_Variable(self, result);
}

// 0x14057e520 GameObjectWrapper::Move_To(): dispatches on the manager mode
// (mode zero to 0x14057d8c0, otherwise to 0x14057da90 with a zero fourth argument).
luascript::LuaTable* GameObjectWrapper_Move_To(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script,
                                               luascript::LuaTable* params) {
    if (Manager_Mode() == 0) {
        return static_cast<luascript::LuaTable*>(leaf::Move_Galactic_Wrapper_AAG(self, script, params));
    }
    return leaf::GameObjectWrapper_Guard_Target(self, script, params, 0);
}

// 0x140580250 GameObjectWrapper::Set_Garrison_Spawn(bool): stores the flag at
// +0x3cb unless byte +0x34c of the object is 0xff (then a script error).
luascript::LuaTable* GameObjectWrapper_Set_Garrison_Spawn(luascript::GameObjectWrapper* self,
                                                          luascript::LuaScriptClass* script,
                                                          luascript::LuaTable* params) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089fe60));
        return nullptr;
    }
    luascript::LuaVar* flag = luascript::Param(params, 0);
    if (flag == nullptr || !luascript::Is_Kind_Of(flag, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089fec0));
        return nullptr;
    }
    luascript::Add_Ref(flag);
    if (Unknown330_Byte(object, 0x34c) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089ff20), Type_Name_C_Str(object));
        luascript::Release(flag);
        return nullptr;
    }
    reinterpret_cast<GameObjectWordsView*>(object)->Unknown3CB =
        static_cast<std::uint8_t>(static_cast<luascript::LuaBool*>(flag)->Value);
    luascript::Release(flag);
    return nullptr;
}

// 0x140580360 GameObjectWrapper::Set_Importance(number): stores the number as a
// float at +0x320 of the object.
luascript::LuaTable* GameObjectWrapper_Set_Importance(luascript::GameObjectWrapper* self,
                                                      luascript::LuaScriptClass* script,
                                                      luascript::LuaTable* params) {
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, "GameObjectWrapper::Set_Importance -- invalid number of parameters.  Expected 1, got %d.", count);
        return nullptr;
    }
    GameObjectClass* object = self->Object;
    if (object == nullptr) {
        luascript::Script_Message(script, "GameObjectWrapper::Set_Importance -- this object is dead!");
        return nullptr;
    }
    luascript::LuaVar* number = luascript::Param(params, 0);
    if (number == nullptr || !luascript::Is_Kind_Of(number, luascript::type_info::kLuaNumber)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089d100));
        return nullptr;
    }
    luascript::Add_Ref(number);
    reinterpret_cast<GameObjectWordsView*>(object)->Importance_320 =
        static_cast<float>(static_cast<luascript::LuaNumber*>(number)->Value);
    luascript::Release(number);
    return nullptr;
}

// 0x1405819e0 GameObjectWrapper::Teleport(position): only in the mode where
// manager slot 0xf0 is true; reads the position argument and moves the object
// (0x1403a56b0 then 0x1403abb80).
luascript::LuaTable* GameObjectWrapper_Teleport(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script,
                                                luascript::LuaTable* params) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (!Manager_Slot_F0_Test()) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089f270));
        return nullptr;
    }
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, "GameObjectWrapper::Teleport -- invalid number of parameters.  Expected 1, got %d.", count);
        return nullptr;
    }
    float position[3] = {0.0f, 0.0f, 0.0f};
    if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(luascript::Param(params, 0), position, nullptr))) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089f330));
        return nullptr;
    }
    leaf::Forward_Object_Tail(object);
    leaf::Move_Object_And_Children_XN(object, position);
    return nullptr;
}

}  // namespace leaf

REIMPL_REPLACE(0x140570580, leaf::GameObjectWrapper_Activate_Ability);
REIMPL_REPLACE(0x1405744a0, leaf::GameObjectWrapper_Can_Move);
REIMPL_REPLACE(0x140575b80, leaf::GameObjectWrapper_Enable_Dynamic_LOD);
REIMPL_REPLACE(0x140576000, leaf::GameObjectWrapper_Explore_Area);
REIMPL_REPLACE(0x140576a40, leaf::GameObjectWrapper_Fire_Tactical_Superweapon);
REIMPL_REPLACE(0x140578470, leaf::GameObjectWrapper_Get_Current_Projectile_Type);
REIMPL_REPLACE(0x140578d40, leaf::GameObjectWrapper_Get_Is_Planet_AI_Usable);
REIMPL_REPLACE(0x14057bf10, leaf::GameObjectWrapper_Is_In_Garrison);
REIMPL_REPLACE(0x14057c1f0, leaf::GameObjectWrapper_Is_On_Diversion);
REIMPL_REPLACE(0x14057c2e0, leaf::GameObjectWrapper_Is_Planet_Destroyed);
REIMPL_REPLACE(0x14057c4d0, leaf::GameObjectWrapper_Is_Tactical_Superweapon_Ready);
REIMPL_REPLACE(0x14057e520, leaf::GameObjectWrapper_Move_To);
REIMPL_REPLACE(0x140580250, leaf::GameObjectWrapper_Set_Garrison_Spawn);
REIMPL_REPLACE(0x140580360, leaf::GameObjectWrapper_Set_Importance);
REIMPL_REPLACE(0x1405819e0, leaf::GameObjectWrapper_Teleport);
