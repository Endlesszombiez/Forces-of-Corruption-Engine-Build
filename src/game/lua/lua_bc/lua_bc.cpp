#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include <emmintrin.h>
#include "game/ui/modal_state.hpp"
#include "game/lua/cleanup.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/modes/manager.hpp"
#include "game/lua/lua_bc/leaf_api_lua_bc.hpp"

#include <cstring>
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"

namespace {
using namespace luascript;
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Kind(LuaVar* var, std::uintptr_t type) { return var != nullptr && Is_Kind_Of(var, type); }

// SmartPtr dynamic cast: the console and cinematic command first retain
// their source temporary, then retain the successful cast, then drop source.
LuaVar* Retained_Cast(LuaVar* var, std::uintptr_t type) {
    if (var == nullptr) return nullptr;
    Add_Ref(var);
    LuaVar* result = Is_Kind_Of(var, type) ? var : nullptr;
    if (result != nullptr) Add_Ref(result);
    Release(var);
    return result;
}
void Assign_Number(LuaVar*& retained, LuaVar* source) {
    if (source != nullptr) Add_Ref(source);
    LuaVar* cast = Kind(source, luascript::type_info::kLuaNumber) ? source : nullptr;
    if (retained != cast) {
        if (retained != nullptr) Release(retained);
        retained = cast;
        if (retained != nullptr) Add_Ref(retained);
    }
    if (source != nullptr) Release(source);
}

// PlayerClass id (0x140601b80), and the land player record's override map.
struct PlayerFields { std::uint8_t Padding[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerFields, Id) == 0x4c);
struct BooleanOverrideMap { void* Head; std::uint64_t Size; };
struct LandPlayerRecord { std::uint8_t Padding[0x1c8]; BooleanOverrideMap Bombing_Disabled; };
static_assert(offsetof(LandPlayerRecord, Bombing_Disabled) == 0x1c8);
struct ObjectKeyRecord { alignas(8) std::uint8_t Storage[0x20]; };
static_assert(sizeof(ObjectKeyRecord) == 0x20);
int Player_Id(void* player) { return static_cast<PlayerFields*>(player)->Id; }
game::SubGameModeType Current_Mode() {
    auto* mode = game::Active_Game_Mode();
    return mode ? mode->Get_Sub_Mode_Type() : *engine::modes::Manager_Field<game::SubGameModeType,0x1c>();
}
// GameObjectTypeClass name and the station-interface byte, as read by
// Fire_Special_Weapon (0x1405762d9 and each diagnostic's +0xf8 string).
struct ObjectTypeFields { std::uint8_t Padding[0xf8]; game_stl::String Name; };
static_assert(offsetof(ObjectTypeFields, Name) == 0xf8);
struct StationObjectFields { std::uint8_t Padding[0x38e]; std::int8_t Station_Interface; };
static_assert(offsetof(StationObjectFields, Station_Interface) == 0x38e);
// GameModeClass's object manager (0x14057694b / 0x1406a23bf).
struct ModeFields { std::uint8_t Padding[0x18]; void* Object_Manager; };
static_assert(offsetof(ModeFields, Object_Manager) == 0x18);
const char* Type_Name(void* type) { return static_cast<ObjectTypeFields*>(type)->Name.c_str(); }
const char* Object_Name(GameObjectClass* object) {
    return Type_Name(static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object)));
}
void* Object_Manager() { return reinterpret_cast<ModeFields*>(game::Active_Game_Mode())->Object_Manager; }
// 0x1406021a0 is the shared, already recovered wrapper +0x28 getter.
void* Wrapped_Value(LuaVar* wrapper) { return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(wrapper)); }
void* Process_Heap() {
    using Fn = void* (*)();
    return (*reimpl::at<Fn>(reimpl::Import::KERNEL32_GetProcessHeap))();
}
void* Heap_Allocate(std::uint64_t bytes) {
    using Fn = void* (*)(void*, std::uint32_t, std::uint64_t);
    return (*reimpl::at<Fn>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap(), 0, bytes);
}
void Heap_Free(void* buffer) {
    using Fn = int (*)(void*, std::uint32_t, void*);
    (*reimpl::at<Fn>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap(), 0, buffer);
}
}

namespace leaf {
using namespace luascript;

LuaTable* LuaConsolePrint_Function_Call(LuaUserVar*, LuaScriptClass*, LuaTable* params) {
    char buffer[256];
    buffer[0] = 0;
    LuaVar* number = Retained_Cast(Param(params, 0), luascript::type_info::kLuaNumber);
    if (number != nullptr) {
        Format_Narrow_Unbounded_Flagged_IY(buffer, Text(0x140857278), static_cast<LuaNumber*>(number)->Value);
    } else {
        LuaVar* value = Retained_Cast(Param(params, 0), luascript::type_info::kLuaString);
        if (value != nullptr) {
            Format_Narrow_Unbounded_Flagged_IY(buffer, Text(0x140857298), static_cast<LuaString*>(value)->Value.c_str());
            Release(value);
        } else {
            value = Retained_Cast(Param(params, 0), luascript::type_info::kLuaTable);
            if (value != nullptr) {
                Format_Narrow_Unbounded_Flagged_IY(buffer, Text(0x1408572b8), Param_Count(static_cast<LuaTable*>(value)));
                Release(value);
            } else {
                value = Retained_Cast(Param(params, 0), luascript::type_info::kLuaBool);
                if (value != nullptr) {
                    Format_Narrow_Unbounded_Flagged_IY(buffer, Text(0x1408572d8), Text(static_cast<LuaBool*>(value)->Value ? 0x1408043c0 : 0x1408043c8));
                    Release(value);
                } else {
                    Format_Narrow_Unbounded_Flagged_IY(buffer, Text(0x1408572f0));
                }
            }
        }
    }
    game_stl::String message;
    game_stl::Construct_Empty(&message);
    leaf::Assign_String_TA(&message, buffer, static_cast<std::uint64_t>(std::strlen(buffer)));
    leaf::Send_Debugger_Output_TA(&message, std::int32_t{1});
    game_stl::Tidy(&message);
    if (number != nullptr) Release(number);
    return nullptr;
}
REIMPL_REPLACE(0x140254d80, LuaConsolePrint_Function_Call);

LuaTable* LuaCustomScriptMessage_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 2) {
        Script_Error(script, "LuaCustomScriptMessage -- Expected 2 parameters, got %d", Param_Count(params));
        return nullptr;
    }
    LuaVar* first = Param(params, 0);
    auto* name = Kind(first, luascript::type_info::kLuaString) ? static_cast<LuaString*>(first) : nullptr;
    LuaVar* second = Param(params, 1);
    auto* message = Kind(second, luascript::type_info::kLuaString) ? static_cast<LuaString*>(second) : nullptr;
    if (name == nullptr || message == nullptr) {
        Script_Error(script, "LuaCustomScriptMessage -- expected two string parameters.");
        return nullptr;
    }
    // The fork routes diagnostics through its script callback. Never use a
    // script-supplied channel as a filesystem path or its text as a format.
    leaf::Log_Lua_Message_UP(script, "%s", message->Value.c_str());
    return nullptr;
}
REIMPL_REPLACE(0x140255320, LuaCustomScriptMessage_Function_Call);

LuaTable* LuaCreateCinematicTransport_Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Command only valid in a tactical game.");
        return nullptr;
    }
    if (game::Active_Game_Mode()->Get_Sub_Mode_Type() != game::SubGameModeType::Land) {
        leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Command only valid in a land tactical game.");
        return nullptr;
    }
    if (Param_Count(params) < 8) {
        leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Expected 8 parameters");
        return nullptr;
    }
    LuaVar* name = Param(params, 0);
    if (!Kind(name, luascript::type_info::kLuaString)) {
        leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- invalid type for parameter 1.  Expected string.");
        return nullptr;
    }
    struct Held {LuaVar* Name;LuaVar* Number;LuaVar* Extra;} held{name,nullptr,nullptr};
    Add_Ref(name);
    return engine::lua::With_Cleanup(&held,+[](void* p) noexcept {auto& h=*static_cast<Held*>(p);if(h.Extra)Release(h.Extra);if(h.Number)Release(h.Number);Release(h.Name);},[&]()->LuaTable* {
    auto& number=held.Number;
    auto assign=[&](LuaVar* source){
        if(source)Add_Ref(source);
        engine::lua::With_Reference(source,[&]{
            LuaVar* cast=Kind(source,luascript::type_info::kLuaNumber)?source:nullptr;
            if(number!=cast){if(number)Release(number);number=cast;if(number)Add_Ref(number);}
        });
    };
    assign(Param(params,1));
    int player_id = 0;
    if (number != nullptr) player_id = _mm_cvttsd_si32(_mm_set_sd(static_cast<LuaNumber*>(number)->Value));
    else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Invalid parameter 2, expected a float value for player_id");
    float position[3] = {1.0e18f, 1.0e18f, 1.0e18f};
    static_cast<std::uint32_t>(leaf::Resolve_Wrapper_Position_PU(Param(params, 2), position, static_cast<float*>(nullptr)));
    LuaTable* result = nullptr;
    if (position[0] == 1.0e18f && position[1] == 1.0e18f && position[2] == 1.0e18f) {
        leaf::Lua_Warning_WA(script, "LuaCreateCinematicTransport -- Invalid parameter 3, expected a position value.");
    } else {
        float angle = 0.0f, anim_delta = 0.0f, idle_time = 2.0f;
        int landing_mode = 1;
        bool persist = false;
        assign(Param(params, 3));
        if (number) angle = static_cast<float>(static_cast<LuaNumber*>(number)->Value);
        else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Invalid parameter 4, expected a float value for z_angle");
        assign(Param(params, 4));
        if (number) landing_mode = _mm_cvttsd_si32(_mm_set_sd(static_cast<LuaNumber*>(number)->Value));
        else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Invalid parameter 5, expected a float value for transport landing mode");
        assign(Param(params, 5));
        if (number) anim_delta = static_cast<float>(static_cast<LuaNumber*>(number)->Value);
        else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Invalid parameter 6, expected a float value for anim delta");
        assign(Param(params, 6));
        if (number) idle_time = static_cast<float>(static_cast<LuaNumber*>(number)->Value);
        else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Invalid parameter 7, expected a float value for idle time");
        assign(Param(params, 7));
        if (number) persist = static_cast<LuaNumber*>(number)->Value > 0.0;
        else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- Invalid parameter 8, expected a float value for transport persisting");
        auto& extra=held.Extra;
        if (Param_Count(params) > 8) {
            LuaVar* var = Param(params, 8);
            if (Kind(var, luascript::type_info::kLuaString)) { extra = var; Add_Ref(extra); }
            else leaf::Script_Error_VR(script, "LuaCreateCinematicTransport -- invalid type for parameter 9.  Expected string.");
        }
        float copied_position[3] = {position[0], position[1], position[2]};
        auto* object = static_cast<GameObjectClass*>(leaf::Spawn_Named_Landing_Transport_AAK(engine::ui::Modal_State(),
            static_cast<LuaString*>(name)->Value.c_str(), player_id, copied_position,
            angle, landing_mode, anim_delta, idle_time, persist,
            extra ? static_cast<LuaString*>(extra)->Value.c_str() : nullptr));
        if (object != nullptr) {
            auto* wrapper = static_cast<GameObjectWrapper*>(leaf::Wrap_Game_Object_RP(object, script, true));
            result = Return_Variable(self, wrapper);
        }
    }
    return result;
    });
}
REIMPL_REPLACE(0x1405414b0, LuaCreateCinematicTransport_Function_Call);

LuaTable* PlayerWrapper_Disable_Bombing_Run(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    if (Current_Mode() != game::SubGameModeType::Land) {
        Script_Error(script, Text(0x1408aadb0));
        return nullptr;
    }
    if (Param_Count(params) != 1) {
        Script_Error(script, Text(0x1408aae20), Param_Count(params));
        return nullptr;
    }
    LuaVar* var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x1408aae80));
        return nullptr;
    }
    Add_Ref(var);
    auto* record = static_cast<LandPlayerRecord*>(game::Active_Game_Mode()->Get_Player_Record(Player_Id(self->Player)));
    if (record != nullptr) {
        ObjectKeyRecord key;
        void* initialized = Init_Key_Record_Mask_3fffff_Entry(&key);
        leaf::Insert_Or_Update_Key_KR(&record->Bombing_Disabled, reinterpret_cast<const std::uint8_t*>(&static_cast<LuaBool*>(var)->Value),
            initialized, reimpl::at<const char>(0x1407ff8a8), -1.0f);
        Clear_Object_Key_Record(&key);
    }
    Release(var);
    return nullptr;
}
REIMPL_REPLACE(0x140601aa0, PlayerWrapper_Disable_Bombing_Run);

LuaTable* GameObjectWrapper_Fire_Special_Weapon(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 2) {
        Script_Error(script, "Special ability expects two arguments. Received %u.", static_cast<unsigned>(Param_Count(params)));
        return nullptr;
    }
    if (self->Object == nullptr) {
        Script_Error(script, "The acting object is gone.");
        return nullptr;
    }
    void* weapon = self->Object->Get_Interface(0x2f);
    void* position_weapon = self->Object->Get_Interface(0x37);
    if (weapon == nullptr && position_weapon == nullptr &&
        reinterpret_cast<StationObjectFields*>(self->Object)->Station_Interface == -1) {
        Script_Error(script, "%s has no special action.", Object_Name(self->Object));
        return nullptr;
    }
    LuaVar* first = Param(params, 0);
    auto* target = Kind(first, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(first) : nullptr;
    if (target) Add_Ref(target);
    first = Param(params, 0);
    auto* object_target = Kind(first, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(first) : nullptr;
    if (object_target) Add_Ref(object_target);
    LuaTable* result = nullptr;
    // All exits after the cast release the object wrapper before the AI target.
    auto finish = [&]() -> LuaTable* {
        if (object_target) Release(object_target);
        if (target) Release(target);
        return result;
    };
    if (target == nullptr && object_target == nullptr) {
        Script_Error(script, "Invalid target for %s.", Object_Name(self->Object));
        return finish();
    }
    if ((target && target->Target == nullptr) || (object_target && object_target->Object == nullptr)) {
        Script_Error(script, "The target for %s is gone.", Object_Name(self->Object));
        return finish();
    }
    LuaVar* player_var = Param(params, 1);
    if (!Kind(player_var, luascript::type_info::kPlayerWrapper)) {
        Script_Error(script, "Expected a player as the second argument.");
        return finish();
    }
    Add_Ref(player_var);
    auto finish_player = [&]() -> LuaTable* { Release(player_var); return finish(); };
    if (Wrapped_Value(player_var) == nullptr) {
        Script_Error(script, "Expected a player as the second argument.");
        return finish_player();
    }
    auto ready_error = [&]() { Script_Message(script, "%s is still on cooldown.", Object_Name(self->Object)); };
    auto upgrades_available = [&]() -> bool {
        auto* mode = static_cast<game::GameModeClass*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 2));
        if (mode != nullptr) {
            void* record = mode->Get_Player_Record(Player_Id(Wrapped_Value(player_var)));
            if (record != nullptr && !Singleton_Gate_Check_Entry(record)) {
                Script_Message(script, "The required special ability upgrade is unavailable.");
                return false;
            }
        }
        return true;
    };
    auto target_object = [&]() -> GameObjectClass* {
        return target ? target->Target->Get_Target_Object() : object_target->Object;
    };
    if (reinterpret_cast<StationObjectFields*>(self->Object)->Station_Interface != -1) {
        void* hard_point = gameobject::Find_First_Hard_Point_Flag_50(self->Object);
        if (hard_point == nullptr) {
            Script_Message(script, "Station %s lacks a special action.", Type_Name(self->Object->Type));
            return finish_player();
        }
        if (Fraction_Of_Counter(hard_point) < 1.0f) {
            ready_error();
            return finish_player();
        }
        if (!upgrades_available()) return finish_player();
        GameObjectClass* victim = target_object();
        if (!static_cast<bool>(leaf::Attachment_Covers_Object_US(hard_point, victim))) {
            const char* victim_name = Type_Name(victim->Type);
            Script_Message(script, "%s cannot act on %s.", Object_Name(self->Object), victim_name);
            return finish_player();
        }
        int id = Player_Id(Wrapped_Value(player_var));
        leaf::Attach_Target_In_Range_UO(hard_point, victim, id);
    } else if (weapon != nullptr) {
        if (target && target->Target->Get_Target_Object() == nullptr) {
            const char* weapon_name = Object_Name(self->Object);
            game_stl::String target_name;
            game_stl::String* name = target->Target->Get_Name(&target_name);
            Script_Error(script, "Target %s is invalid for %s. Expected an object.", name->c_str(), weapon_name);
            game_stl::Tidy(&target_name);
            return finish_player();
        }
        if (Ratio_Of_Object_Target_158_Entry(weapon, self->Object) < 1.0f) {
            ready_error();
            return finish_player();
        }
        // RDX still holds the firing object after the readiness check.
        if (!static_cast<bool>(leaf::Toggle_Weapon_Activation_YA(weapon, self->Object))) {
            Script_Error(script, "Target selection failed for %s.", Object_Name(self->Object));
            return finish_player();
        }
        if (!upgrades_available()) return finish_player();
        GameObjectClass* victim = target_object();
        if (!static_cast<bool>(leaf::Fire_Weapon_At_Object_AAD(weapon, self->Object, victim))) {
            Script_Error(script, "Special action failed for %s.", Object_Name(self->Object));
            return finish_player();
        }
    } else {
        auto* data = self->Object->SpecialWeaponData;
        if (data == nullptr) {
            Script_Error(script, "Missing ability data for %s.", Object_Name(self->Object));
            return finish_player();
        }
        if (Range_Fraction_Of_Global_Clamped(data) < 1.0f) {
            ready_error();
            return finish_player();
        }
        const float* position = target ? target->Target->Get_Position() : &object_target->Object->PositionX;
        float copied_position[3] = {position[0], position[1], position[2]};
        leaf::Set_Pending_Position_VY(position_weapon, reinterpret_cast<const std::uint32_t*>(copied_position));
    }
    float position[3] = {};
    const int id = Player_Id(Wrapped_Value(player_var));
    auto* objects = static_cast<DynamicVectorClass<GameObjectClass*>*>(leaf::Filter_Objects_KX(Object_Manager(), std::int32_t{0x67}, id, std::int32_t{-1}, position,
        0.0f, std::int32_t{0x7fffffff}, std::int32_t{-1}));
    if (objects != nullptr) {
        for (int i = 0; i < objects->ActiveCount; ++i) {
            GameObjectClass* object = objects->Vector[i];
            if (object != nullptr) leaf::Destroy_Object_ZI(object, true);
        }
    }
    result = Return_Variable(self, self);
    return finish_player();
}
REIMPL_REPLACE(0x140576220, GameObjectWrapper_Fire_Special_Weapon);

LuaTable* LuaSpawnUnitCommandClass_Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical())
        return static_cast<LuaTable*>(leaf::Spawn_Galactic_Unit_AAG(self, script, params));
    if (Param_Count(params) < 3) {
        Script_Error_VR(script, "LuaSpawnUnitCommandClass -- Invalid number of parameters.");
        return nullptr;
    }
    LuaVar* type_var = Param(params, 0);
    auto* type = Kind(type_var, luascript::type_info::kGameObjectTypeWrapper) ? static_cast<GameObjectTypeWrapper*>(type_var) : nullptr;
    LuaVar* player = Param(params, 2);
    if (!Kind(player, luascript::type_info::kPlayerWrapper)) {
        Script_Error_VR(script, "LuaSpawnUnitCommandClass -- Invalid parameter for player.");
        return nullptr;
    }
    if (type == nullptr) {
        Script_Error_VR(script, "LuaSpawnUnitCommandClass -- Invalid parameter for type.");
        return nullptr;
    }
    float position[3] = {1.0e18f, 1.0e18f, 1.0e18f};
    static_cast<std::uint32_t>(leaf::Resolve_Wrapper_Position_PU(Param(params, 1), position, static_cast<float*>(nullptr)));
    if (position[0] == 1.0e18f && position[1] == 1.0e18f && position[2] == 1.0e18f) {
        Script_Error_VR(script, "LuaSpawnUnitCommandClass -- Invalid position parameter.");
        return nullptr;
    }
    DynamicVectorClass<GameObjectClass*> spawned;
    engine::modes::Install_Vector_Table(&spawned,engine::modes::Vector_Kind::Object_Pointers);
    spawned.Vector = nullptr;
    spawned.ActiveCount = 0;
    spawned.VectorMax = 0;
    spawned.IsAllocated = -1;
    return engine::lua::With_Cleanup(&spawned,+[](void* raw) noexcept{foundation::free_dynamic_vector_storage(raw);},[&]()->LuaTable* {
    float origin[3] = {};
    float rotation[4];
    Direction_To_Euler_BV(rotation, position, origin);
    bool single = false;
    if (Current_Mode() == game::SubGameModeType::Space) {
        single = leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(Wrapped_Value(type)), 0x5d, -1);
    }
    if (single) {
        void* owner = Wrapped_Value(player);
        void* object_type = Wrapped_Value(type);
        auto* object = static_cast<GameObjectClass*>(leaf::Create_Composite_Object_AAE(Object_Manager(), object_type, Player_Id(owner), position, rotation));
        if (object != nullptr) {
            // This branch has not exposed spawned to any callee: its initial
            // zero capacity grows by ten using its process-heap allocation flag.
            Resize_Pointer_Vector_BV(&spawned,10,0,1);
            spawned.Vector[spawned.ActiveCount++] = object;
        }
    } else {
        void* owner = Wrapped_Value(player);
        void* object_type = Wrapped_Value(type);
        leaf::Create_Type_Members_ZI(Object_Manager(), object_type, position, rotation,
            Player_Id(owner), nullptr, &spawned, true, false, false);
    }
    LuaTable* inner=Alloc_Lua_Table();inner->AddRef();
    return engine::lua::With_Reference(inner,[&]()->LuaTable* {
        for(int i=0;i<spawned.ActiveCount;++i){
            LuaVar* wrapper=static_cast<GameObjectWrapper*>(leaf::Wrap_Game_Object_RP(spawned.Vector[i],script,true));
            if(wrapper)wrapper->AddRef();
            engine::lua::With_Reference(wrapper,[&] {
                // The recovered result sequence allows a null wrapper.
                if(inner->Value.Last!=inner->Value.End){*inner->Value.Last++=wrapper;if(wrapper)wrapper->AddRef();}
                else Emplace_Reallocate(&inner->Value,inner->Value.Last,&wrapper);
            });
        }
        return Return_Variable(self,inner);
    });
    });
}
REIMPL_REPLACE(0x1406a1f90, LuaSpawnUnitCommandClass_Function_Call);

} // namespace leaf
