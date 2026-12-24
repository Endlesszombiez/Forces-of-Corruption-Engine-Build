#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
// GameObjectWrapper script methods (group lua_y). In the original each one is
// a member of the wrapper: rcx = self, rdx = script, r8 = params. Layouts come
// from game/lua/script/lua_script.hpp and game/gameobject/game_object.hpp.
// Callees that are not recovered go through reimpl::call with the registers the
// original leaves set; recovered callees are called directly.
#include "game/players/registry_access.hpp"
#include "leaf_api_lua_y.hpp"

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/root_class.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"

namespace leaf_gg {
// 0x14057f310 (leaf_gg_tables.cpp, not in a header): removes the wrapper's token from the table.
void Remove_Token_At_60_Table_39380(void* self);
}  // namespace leaf_gg

namespace collision {
// 0x1402aca60 (object_lookup.cpp, not in a header): object registry lookup by id.
void* Find_Object_By_Id(void* registry, std::uint32_t id);
}  // namespace collision

namespace leaf {
namespace {

// Byte view of GameObjectClass::Unknown330, the int16 table covering 0x330-0x39b.
// The original compares single bytes of it with 0xff; `offset` is the byte offset
// inside the object (0x330 <= offset < 0x39c).
std::uint8_t Unknown330_Byte(const GameObjectClass* object, std::size_t offset) {
    return reinterpret_cast<const std::uint8_t*>(object->Unknown330)[offset - 0x330];
}

// The original's vcall slot 2 on the object: IRootClass::Get_Interface(id).
void* Interface_Of(GameObjectClass* object, std::int32_t id) {
    return static_cast<IRootClass*>(object)->Get_Interface(id);
}

// GameObjectClass::HintData (HintDataPackClass): the hint text is a game string at +0x08.
struct HintDataView {
    std::uint64_t Unknown00;
    game_stl::String Text;
};
static_assert(offsetof(HintDataView, Text) == 0x08);

// GameObjectClass::PlanetaryData (PlanetaryDataPackClass): the starbase level is the int at +0x148.
struct PlanetaryStarbaseView {
    std::uint8_t Unknown000[0x148];
    std::int32_t Starbase_Level;
};
static_assert(offsetof(PlanetaryStarbaseView, Starbase_Level) == 0x148);

// The pointer leaf_c::Item_After_Match returns: the registry is the qword at +0x18.
struct MatchedItemView {
    std::uint8_t Unknown00[0x18];
    void* Registry;
};
static_assert(offsetof(MatchedItemView, Registry) == 0x18);

// Sentinel stored in GameObjectClass::PlanetaryData meaning "no planetary data".
constexpr std::uintptr_t kNoPlanetaryData = static_cast<std::uintptr_t>(static_cast<std::intptr_t>(-0x138));

}  // namespace

// GameObjectWrapper::Eject_Garrison (0x1405759b0). The garrison interface id is
// chosen from three Unknown330 bytes; 0x140444ab0 gets the interface, the object
// and r8 = 0.
luascript::LuaTable* GameObjectWrapper_Eject_Garrison(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    std::int32_t id;
    if (Unknown330_Byte(object, 0x381) != 0xff) {
        id = 0x4f;
    } else if (Unknown330_Byte(object, 0x382) != 0xff) {
        id = 0x50;
    } else if (Unknown330_Byte(object, 0x388) == 0xff) {
        return nullptr;
    } else {
        id = 0x56;
    }
    void* garrison = Interface_Of(object, id);
    if (garrison != nullptr) {
        leaf::Eject_Garrison_Members_AAB(garrison, object, std::uintptr_t{0});
    }
    return nullptr;
}

// GameObjectWrapper::Get_Final_Blow_Player (0x1405787f0). The owner comes from
// the flagged owner when Unknown330[0] is -1, else from the owner index in that
// byte; 0x1406019f0 turns it into the player result.
luascript::LuaTable* GameObjectWrapper_Get_Final_Blow_Player(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    void* manager = ::players::Primary_Field<void>();
    void* owner;
    if (Unknown330_Byte(object, 0x330) == 0xff) {
        owner = collision::Find_Flagged_Owner(manager);
    } else {
        const auto index = static_cast<std::int32_t>(static_cast<std::int8_t>(Unknown330_Byte(object, 0x330)));
        owner = collision::Find_Owner_By_Index(manager, index);
    }
    if (owner == nullptr) return nullptr;
    void* player = static_cast<void*>(leaf::Get_Player_Result_QQ(owner, script));
    if (player == nullptr) return nullptr;
    return luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(player));
}

// GameObjectWrapper::Get_Hint (0x140578b60): a new string holding the hint text
// of the object's hint data; no result without hint data.
luascript::LuaTable* GameObjectWrapper_Get_Hint(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr || object->HintData == nullptr) return nullptr;
    auto* text = static_cast<luascript::LuaString*>(game_stl::Game_New(sizeof(luascript::LuaString)));
    if (text == nullptr) return nullptr;
    text->RefCount = 0;
    engine::lua::Initialize_String_Header(text);
    leaf::Copy_String_Construct(&text->Value, &reinterpret_cast<HintDataView*>(object->HintData)->Text);
    return luascript::Return_Variable(self, text);
}

// GameObjectWrapper::Get_Next_Starbase_Type (0x140579160). Only valid on planets
// (Unknown330[2] byte not -1); 0x1403f8fd0 maps the planet interface to a
// result that 0x1406051b0 turns into the type.
luascript::LuaTable* GameObjectWrapper_Get_Next_Starbase_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Unknown330_Byte(object, 0x335) == 0xff) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089d4d0));
        return nullptr;
    }
    // The original does not test the interface before passing it on.
    void* interface_part = Interface_Of(object, 3);
    void* planet = static_cast<void*>(leaf::Next_Starbase_Type_NE(interface_part, object));
    if (planet == nullptr) return nullptr;
    void* type = static_cast<void*>(leaf::Create_Type_Wrapper_YD(planet, script));
    return luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(type));
}

// GameObjectWrapper::Get_Parent_Mode_Object (0x1405793f0): the object with the
// object's id (+0x54) in the registry found through the item list at
// 0x140b153e0 for the manager at 0x140b15418.
luascript::LuaTable* GameObjectWrapper_Get_Parent_Mode_Object(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const std::int32_t id = object->Unknown54;
    if (id == 0x3fffff) return nullptr;
    void* item = leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), *engine::modes::Manager_Field<void*,0x38>());
    if (item == nullptr) return nullptr;
    void* found = collision::Find_Object_By_Id(reinterpret_cast<MatchedItemView*>(item)->Registry, static_cast<std::uint32_t>(id));
    if (found == nullptr) return nullptr;
    // r8b = 1 in the original (the flag is passed as a bool).
    void* result = static_cast<void*>(leaf::Wrap_Game_Object_RP(found, script, true));
    return luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(result));
}

// GameObjectWrapper::Get_Starbase_Level (0x140579b10): the level as a number.
// The planetary data sentinel -0x138 gives no result.
luascript::LuaTable* GameObjectWrapper_Get_Starbase_Level(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089c900));
        return nullptr;
    }
    void* interface_part = Interface_Of(object, 3);
    if (interface_part == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089c950));
        return nullptr;
    }
    void* planetary = object->PlanetaryData;
    if (planetary == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089c950));
        return nullptr;
    }
    if (reinterpret_cast<std::uintptr_t>(planetary) == kNoPlanetaryData) return nullptr;
    const auto* view = static_cast<const PlanetaryStarbaseView*>(planetary);
    // int -> float -> double, as cvtdq2ps / cvtps2pd do in the original.
    const double level = static_cast<double>(static_cast<float>(view->Starbase_Level));
    return luascript::Return_Variable(self, luascript::New_Number(level));
}

// GameObjectWrapper::Is_Valid (0x14057c7d0): true when the wrapper holds an object.
luascript::LuaTable* GameObjectWrapper_Is_Valid(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    return luascript::Return_Variable(self, luascript::New_Bool(self->Object != nullptr));
}

// GameObjectWrapper::Leave_Garrison (0x14057c880): a For_Each callback (see
// statics::For_Each_Element_0x78 at 0x1405fd3e0). The original passes the entry
// rdx and r8 to nothing it reads; both are clobbered by the Get_Interface call
// that comes first, so the two callees receive only the interface.
std::uint64_t GameObjectWrapper_Leave_Garrison(void* self_void, void*, void*) {
    auto* self = static_cast<luascript::GameObjectWrapper*>(self_void);
    GameObjectClass* object = self->Object;
    if (object == nullptr) return 0;
    void* garrison = Interface_Of(object, 0x51);
    if (garrison != nullptr) {
        if (static_cast<std::uint8_t>(leaf::Begin_Linked_Garrison_Action_NM(garrison)) == 0) {
            leaf::Disconnect_Garrison_Target_PB(garrison);
        }
    }
    return 0;
}

// GameObjectWrapper::Get_Type (0x14057d2f0): the object's type through 0x1403973b0
// (given the object and the script) and 0x1406051b0.
luascript::LuaTable* GameObjectWrapper_Get_Type(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    void* record = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object));
    void* type = static_cast<void*>(leaf::Create_Type_Wrapper_YD(record, script));
    if (type == nullptr) return nullptr;
    return luascript::Return_Variable(self, static_cast<luascript::LuaVar*>(type));
}

// GameObjectWrapper::Is_Transport (0x14057d3a0): true when the Unknown330[3]
// byte is not -1.
luascript::LuaTable* GameObjectWrapper_Is_Transport(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    const bool transport = object != nullptr && Unknown330_Byte(object, 0x337) != 0xff;
    return luascript::Return_Variable(self, luascript::New_Bool(transport));
}

// GameObjectWrapper::Release (0x14057f2a0): unregisters the object from the
// signal generator, removes the wrapper's token, then releases the object and
// clears the pointer.
luascript::LuaTable* GameObjectWrapper_Release(luascript::GameObjectWrapper* self, luascript::LuaScriptClass*, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object != nullptr) {
        void* generator = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ(generator, reinterpret_cast<std::uint8_t*>(object) + GameObjectClass::kSignalGeneratorOffset, &self->Secondary_VTable, 0x10);
    }
    leaf_gg::Remove_Token_At_60_Table_39380(self);
    if (self->Object != nullptr) {
        static_cast<IRootClass*>(self->Object)->Release();
        self->Object = nullptr;
    }
    return nullptr;
}

// GameObjectWrapper::Reset_Ability_Counter (0x14057f430): every ability slot
// 1..76 whose Slot_Value_Nonpositive is false gets its recharge countdown reset to 1.
luascript::LuaTable* GameObjectWrapper_Reset_Ability_Counter(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr || Unknown330_Byte(object, 0x378) == 0xff) return nullptr;
    void* countdown = Interface_Of(object, 0x46);
    if (countdown == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a0470));
        return nullptr;
    }
    for (std::int32_t ability = 1; ability < 0x4d; ++ability) {
        if (!leaf::Slot_Value_Nonpositive(countdown, ability)) {
            leaf::Set_Ability_Recharge_Countdown_Frames(countdown, ability, 1);
        }
    }
    return nullptr;
}

// GameObjectWrapper::Set_Check_Contested_Space (0x140580180): sets bit 0x40 of
// the flags byte at +0x3a2 from the boolean argument. The count error message
// has a %d that the original never fills (it passes no argument).
luascript::LuaTable* GameObjectWrapper_Set_Check_Contested_Space(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    if (luascript::Param_Count(params) != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a15d0));
        return nullptr;
    }
    luascript::LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1640));
        return nullptr;
    }
    luascript::Add_Ref(var);
    const auto bit_source = static_cast<std::uint8_t>(static_cast<luascript::LuaBool*>(var)->Value);
    std::uint8_t& flags = self->Object->Flags3A2;
    flags = static_cast<std::uint8_t>(flags ^ ((static_cast<std::uint8_t>(bit_source << 6) ^ flags) & 0x40));
    luascript::Release(var);
    return nullptr;
}

// GameObjectWrapper::Set_In_Limbo (0x140580460): stores the boolean argument in
// the byte at +0x3a7.
luascript::LuaTable* GameObjectWrapper_Set_In_Limbo(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t parameter_count = luascript::Param_Count(params);
    if (parameter_count != 1) {
        luascript::Script_Error(script, "GameObjectWrapper::Set_In_Limbo -- invalid number of parameters.  Expected 1, got %d.", parameter_count);
        return nullptr;
    }
    luascript::LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1e30));
        return nullptr;
    }
    luascript::Add_Ref(var);
    self->Object->Unknown3A7 = static_cast<std::uint8_t>(static_cast<luascript::LuaBool*>(var)->Value);
    luascript::Release(var);
    return nullptr;
}

}  // namespace leaf

REIMPL_REPLACE(0x1405759b0, leaf::GameObjectWrapper_Eject_Garrison);
REIMPL_REPLACE(0x1405787f0, leaf::GameObjectWrapper_Get_Final_Blow_Player);
REIMPL_REPLACE(0x140578b60, leaf::GameObjectWrapper_Get_Hint);
REIMPL_REPLACE(0x140579160, leaf::GameObjectWrapper_Get_Next_Starbase_Type);
REIMPL_REPLACE(0x1405793f0, leaf::GameObjectWrapper_Get_Parent_Mode_Object);
REIMPL_REPLACE(0x140579b10, leaf::GameObjectWrapper_Get_Starbase_Level);
REIMPL_REPLACE(0x14057c7d0, leaf::GameObjectWrapper_Is_Valid);
REIMPL_REPLACE(0x14057c880, leaf::GameObjectWrapper_Leave_Garrison);
REIMPL_REPLACE(0x14057d2f0, leaf::GameObjectWrapper_Get_Type);
REIMPL_REPLACE(0x14057d3a0, leaf::GameObjectWrapper_Is_Transport);
REIMPL_REPLACE(0x14057f2a0, leaf::GameObjectWrapper_Release);
REIMPL_REPLACE(0x14057f430, leaf::GameObjectWrapper_Reset_Ability_Counter);
REIMPL_REPLACE(0x140580180, leaf::GameObjectWrapper_Set_Check_Contested_Space);
REIMPL_REPLACE(0x140580460, leaf::GameObjectWrapper_Set_In_Limbo);
