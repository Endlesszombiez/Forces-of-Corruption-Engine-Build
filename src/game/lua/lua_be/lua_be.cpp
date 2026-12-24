#include "game/application/tactical_controls.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/lua/lua_be/leaf_api_lua_be.hpp"

#include "game/foundation/random_hash.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_acw/leaf_api_acw.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"

namespace leaf {
namespace {
using namespace luascript;

// TaskForceClass: disassembly of these bindings reads the member wrappers at
// +0x78, the definition at +0xe8 and the owning plan at +0xf0.
struct ForceDefinition {
    std::uint8_t Padding00[0x28];
    game_stl::String Name;
};
static_assert(offsetof(ForceDefinition, Name) == 0x28);
struct PlanServices {
    std::uint8_t Padding00[0x68];
    void* Free_Store;
};
static_assert(offsetof(PlanServices, Free_Store) == 0x68);
struct ForcePlan {
    std::uint8_t Padding00[0x48];
    LuaScriptClass* Script;
    std::uint8_t Padding50[8];
    PlayerWrapper* Player_View;
    std::uint8_t Padding60[0x28];
    PlanServices* Services;
};
static_assert(offsetof(ForcePlan, Script) == 0x48);
static_assert(offsetof(ForcePlan, Player_View) == 0x58);
static_assert(offsetof(ForcePlan, Services) == 0x88);
struct ForceFields : LuaUserVar {
    std::uint8_t Padding28[0x50];
    game_stl::Vector<GameObjectWrapper*> Units;
    std::uint8_t Padding90[0x58];
    ForceDefinition* Definition;
    ForcePlan* Plan;
};
static_assert(offsetof(ForceFields, Units) == 0x78);
static_assert(offsetof(ForceFields, Definition) == 0xe8);
static_assert(offsetof(ForceFields, Plan) == 0xf0);

// PlayerClass id, read after 0x1405f7020 in Build_All/Find_Closest_Enemy/etc.
struct PlayerFields {
    std::uint8_t Padding00[0x4c];
    std::int32_t Id;
};
static_assert(offsetof(PlayerFields, Id) == 0x4c);
// GameObjectTypeClass name used by Build_All diagnostics.
struct TypeFields {
    std::uint8_t Padding00[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(TypeFields, Name) == 0xf8);
// Active mode's object manager (+0x18), used by the spatial query routines.
struct ModeFields {
    std::uint8_t Padding00[0x18];
    void* Objects;
};
static_assert(offsetof(ModeFields, Objects) == 0x18);
// The two intermediate objects in Fire_Orbital_Bombardment.
struct AIManagerFields {
    std::uint8_t Padding00[0x28];
    void* Mode_Context;
};
static_assert(offsetof(AIManagerFields, Mode_Context) == 0x28);
struct ModeContextFields {
    std::uint8_t Padding00[0x40];
    void* Bombardment;
};
static_assert(offsetof(ModeContextFields, Bombardment) == 0x40);
// Build_All's free-store build requests: each record is two pointers.
struct BuildRequest {
    GameObjectClass* Location;
    void* Type;
};
static_assert(offsetof(BuildRequest, Location) == 0);
static_assert(offsetof(BuildRequest, Type) == 8);
static_assert(sizeof(BuildRequest) == 0x10);

bool Is(LuaVar* var, std::uintptr_t type) { return var != nullptr && Is_Kind_Of(var, type); }
ForceFields* Force(LuaUserVar* self) { return static_cast<ForceFields*>(self); }
PlayerFields* Player(ForcePlan* plan) {
    // Recovered 0x1405f7020 -> 0x1406021a0, the shared +0x28 getter.
    return reinterpret_cast<PlayerFields*>(tiny::Get_Qword_Field<0x28>(plan->Player_View));
}
void* Objects() { return reinterpret_cast<ModeFields*>(game::Active_Game_Mode())->Objects; }
const char* Type_Name(void* type) { return static_cast<TypeFields*>(type)->Name.c_str(); }
LuaTable* Result(LuaVar* var) {
    if (var == nullptr) return nullptr;
    LuaTable* table = Alloc_Lua_Table();
    Push(table, var);
    return table;
}
LuaUserVar* Movement_Status(bool land) {
    void* storage = game_stl::Game_New(land ? 0x90 : 0x80);
    LuaUserVar* status = nullptr;
    if (storage != nullptr) status = static_cast<LuaUserVar*>(land ? Construct_LandMovementBlockStatus_Entry(storage) : Construct_SpaceMovementBlockStatus_Entry(storage));
    // The original writes through null on allocation failure.
    status->Pool_Index = land ? 0x819 : 0x817;
    Add_Ref(status);
    LuaUserVar* typed = nullptr;
    if (Is_Kind_Of(status, land ? 0x140a44b08 : 0x140a44ad8)) {
        typed = status;
        if (status != nullptr) Add_Ref(status);
    }
    Release(status);
    return typed;
}
void Copy_Position(float* out, const float* position) {
    out[0] = position[0]; out[1] = position[1]; out[2] = position[2];
}
void Copy_Position(float* out, GameObjectClass* object) {
    out[0] = object->PositionX; out[1] = object->PositionY; out[2] = object->PositionZ;
}
} // namespace

LuaTable* LandTaskForceClass_Build_All(LuaUserVar* self, LuaScriptClass* script, LuaTable*) {
    ForceFields* force = Force(self);
    void* store = force->Plan->Services->Free_Store;
    if (store == nullptr) return nullptr;
    auto* requests = static_cast<game_stl::Vector<BuildRequest>*>(leaf::Collect_Matching_Pairs_TY(store, force->Definition));
    if (requests->size() == 0) {
        Script_Message(script, "Build_All -- nothing to build!");
        return nullptr;
    }
    auto* status = static_cast<LuaVar*>(Factory_TacticalBuildBlockStatus_Entry(0x81e));
    Attach_New_GameObject_List_Entry(status, self);
    for (std::uint32_t i = 0; i < requests->size(); ++i) {
        void* behavior = requests->First[i].Location->Get_Interface(0x29);
        if (behavior == nullptr) continue;
        const auto* first = requests->First;
        auto* player = Player(force->Plan);
        if (!Child_Id_Lookup_Then_Flag_Clear(first[i].Location, player, 0)) {
            first = requests->First;
            Script_Message(script, "LandTaskForceClass::Build -- unable to build %s at %s: location is no longer friendly.", Type_Name(first[i].Type), Type_Name(first[i].Location->Type));
            continue;
        }
        if (!static_cast<bool>(leaf::Can_Issue_Build_Request_WC(behavior, requests->First[i].Location))) {
            first = requests->First;
            Script_Message(script, "LandTaskForceClass::Build -- unable to build %s at %s: game rules prevent building.  Pad may be occupied or enemies may be too close.", Type_Name(first[i].Type), Type_Name(first[i].Location->Type));
            continue;
        }
        if (!Record150_Level_Le_Global_Level_Entry(behavior, requests->First[i].Location)) {
            first = requests->First;
            Script_Message(script, "LandTaskForceClass::Build -- unable to build %s at %s: cooldown active because previous building was destroyed too recently.", Type_Name(first[i].Type), Type_Name(first[i].Location->Type));
            continue;
        }
        // r8 still holds the pad object loaded before the cooldown test.
        leaf::Remove_Task_And_Charge_Budget_RN(store, requests->First[i].Type, requests->First[i].Location);
        Connect_Item_To_Holder_40_Entry(status, requests->First[i].Location);
        first = requests->First;
        player = Player(force->Plan);
        leaf::Issue_Tactical_Build_AAA(behavior, first[i].Location, first[i].Type, player->Id);
        if (statics::Field_Of_Field_Or_Null<0x150, 8>(behavior, reinterpret_cast<const std::uint8_t*>(requests->First[i].Location)) != nullptr) continue;
        GameObjectClass* location = requests->First[i].Location;
        SignalGeneratorClass* signal = location == nullptr ? nullptr : static_cast<SignalGeneratorClass*>(location);
        leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(), signal, std::int32_t{0x22}, std::uintptr_t{0});
        const float cost = static_cast<float>(Int32_9F8_Or_9FC_Entry(requests->First[i].Type));
        player = Player(force->Plan);
        leaf::Player_Add_Credits_NF(player, cost, std::uint32_t{0});
        first = requests->First;
        Script_Error(script, "LandTaskForceClass::Build -- unable to build %s at %s: build request somehow failed (why?!?).  At least this error case should no longer hang the script!", Type_Name(first[i].Type), Type_Name(first[i].Location->Type));
    }
    return Result(status);
}
REIMPL_REPLACE(0x1406ea620, leaf::LandTaskForceClass_Build_All);

LuaTable* LandTaskForceClass_Enable_Attack_Positioning(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "Enable_Attack_Positioning - Invalid number of parameters.  Expected 1, got %d", count); return nullptr; }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaBool)) { Script_Error(script, "Enable_Attack_Positioning - Invalid type for parameter 1.  Expected boolean."); return nullptr; }
    Add_Ref(var);
    auto* force = Force(self);
    for (std::uint32_t i = 0; i < force->Units.size(); ++i) {
        auto* object = force->Units.First[i]->Object;
        void* behavior = object->Get_Interface(0x12);
        if (behavior != nullptr) statics::Set_Nested_Byte<0x108, 0x38>(static_cast<std::uint8_t*>(behavior), static_cast<LuaBool*>(var)->Value);
    }
    Release(var);
    return nullptr;
}
REIMPL_REPLACE(0x1406eaa80, leaf::LandTaskForceClass_Enable_Attack_Positioning);

LuaTable* LandTaskForceClass_Explore_Area(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "LandTaskForceClass::Explore_Area -- invalid number of parameters.  Expected 1, got %d.", count); return nullptr; }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kAITargetLocationWrapper)) { Script_Error(script, "LandTaskForceClass::Explore_Area -- invalid type for parameter 1.  Expected ai target location."); return nullptr; }
    Add_Ref(var);
    auto* target = static_cast<AITargetLocationWrapper*>(var);
    LuaTable* result = nullptr;
    if (target->Target == nullptr) {
        Script_Error(script, "LandTaskForceClass::Explore_Area -- target is dead.");
    } else {
        void* storage = game_stl::Game_New(0x58);
        LuaUserVar* status = nullptr;
        if (storage != nullptr) status = static_cast<LuaUserVar*>(Construct_ExploreAreaBlockStatus_Entry(storage));
        status->Pool_Index = 0x82b;
        leaf::Initialize_Explore_Status_ACY(status, self, target->Target);
        result = Return_Variable(self, status);
    }
    Release(var);
    return result;
}
REIMPL_REPLACE(0x1406eaba0, leaf::LandTaskForceClass_Explore_Area);

LuaTable* LandTaskForceClass_Find_Closest_Enemy(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count > 1) { Script_Error(script, "Find_Closest_Enemy - Invalid number of parameters - expected 1 or 2, got %d.", count); return nullptr; }
    *reimpl::at<std::uint64_t>(0x140a44a70) = ~std::uint64_t{0};
    if (Param_Count(params) == 1) {
        LuaVar* var = Param(params, 0);
        if (!Is(var, luascript::type_info::kLuaString)) { Script_Error(script, "Find_Closest_Enemy - Invalid type for parameter 1.  Expected string."); return nullptr; }
        Add_Ref(var);
        auto* text = static_cast<LuaString*>(var);
        const bool found = game::Game_Object_Category_Types()->String_To_Enum(&text->Value, reimpl::at<std::uint64_t>(0x140a44a70));
        if (!found) Script_Error(script, "Find_Closest_Enemy - Unknown game object category %s.", text->Value.c_str());
        Release(var);
        if (!found) return nullptr;
    }
    auto* force = Force(self);
    *reimpl::at<std::int32_t>(0x140a44a78) = Player(force->Plan)->Id;
    auto* player = Player(force->Plan);
    float storage[3];
    const float* position = reinterpret_cast<game::TaskForceClass*>(self)->Get_Position(storage);
    GameObjectClass* object = static_cast<GameObjectClass*>(leaf::Find_Closest_Filtered_Object_NT(Objects(), position, static_cast<GameObjectClass*>(nullptr), std::int32_t{2}, std::int32_t{-1}, std::int32_t{-1}, player->Id, reimpl::at<void>(0x1406ea9c0), nullptr));
    if (object == nullptr) return nullptr;
    auto* wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(object, force->Plan->Script, true));
    return Result(wrapper);
}
REIMPL_REPLACE(0x1406ead30, leaf::LandTaskForceClass_Find_Closest_Enemy);

LuaTable* LandTaskForceClass_Fire_Orbital_Bombardment(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "LandTaskForceClass::Fire_Orbital_Bombardment -- invalid number of parameters.  Expected 1, got %d.", count); return nullptr; }
    float position[3];
    if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 0), position, static_cast<float*>(nullptr)))) {
        Script_Error(script, "LandTaskForceClass::Fire_Orbital_Bombardment -- could not extract a position from parameter 1."); return nullptr;
    }
    auto* manager = static_cast<AIManagerFields*>(leaf::Get_Target_Child_Value_UB(Force(self)->Plan));
    auto* context = static_cast<ModeContextFields*>(leaf::Find_Global_Child_SF(manager->Mode_Context));
    void* bombardment = context->Bombardment;
    if (bombardment != nullptr) leaf::Begin_Planetary_Bombardment_YC(bombardment, Player(Force(self)->Plan)->Id, position);
    return nullptr;
}
REIMPL_REPLACE(0x1406eb730, leaf::LandTaskForceClass_Fire_Orbital_Bombardment);

LuaTable* LandTaskForceClass_Fire_Special_Weapon(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 2) { Script_Error(script, "LandTaskForceClass::Fire_Special_Weapon -- invalid number of parameters: expected 2 got %d.", count); return nullptr; }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaString)) { Script_Error(script, "LandTaskForceClass::Fire_Special_Weapon -- invalid type for parameter 1.  Expected string"); return nullptr; }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    void* type = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(&name->Value));
    LuaTable* result = nullptr;
    if (type == nullptr || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type), 0x37, 1)) {
        Script_Error(script, "LandTaskForceClass::Fire_Special_Weapon -- %s is not a land special weapon!", name->Value.c_str());
        Release(var); return nullptr;
    }
    LuaVar* argument = Param(params, 1);
    auto* target = Is(argument, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(argument) : nullptr;
    argument = Param(params, 1);
    auto* wrapper = Is(argument, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(argument) : nullptr;
    if (target == nullptr && wrapper == nullptr) {
        Script_Error(script, "LandTaskForceClass -- Invalid type for parameter 1.  Expected game object or target location"); Release(var); return nullptr;
    }
    if ((target != nullptr && target->Target == nullptr) || (wrapper != nullptr && wrapper->Object == nullptr)) {
        Script_Message(script, "LandTaskForceClass -- target is already dead.  Aborting."); Release(var); return nullptr;
    }
    float position[3];
    if (target != nullptr) Copy_Position(position, target->Target->Get_Position());
    else Copy_Position(position, wrapper->Object);
    auto* force = Force(self);
    for (std::uint32_t i = 0; i < force->Units.size(); ++i) {
        auto* object = force->Units.First[i]->Object;
        if (static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object)) != type) continue;
        object = force->Units.First[i]->Object;
        void* behavior = object->Get_Interface(0x37);
        if (behavior == nullptr || !(Range_Fraction_Of_Global_Clamped(object->SpecialWeaponData) >= 1.0f)) continue;
        leaf::Set_Pending_Position_VY(behavior, reinterpret_cast<const std::uint32_t*>(position));
        float zero[3] = {};
        auto* objects = static_cast<DynamicVectorClass<GameObjectClass*>*>(leaf::Filter_Objects_KX(Objects(), std::int32_t{0x67}, object->OwnerIndex, std::int32_t{-1}, zero, 0.0f, std::int32_t{0x7fffffff}, std::int32_t{-1}));
        if (objects != nullptr) {
            for (std::int32_t j = 0; j < objects->ActiveCount; ++j) {
                if (objects->Vector[j] != nullptr) leaf::Destroy_Object_ZI(objects->Vector[j], true);
            }
        }
        result = Result(static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(object, force->Plan->Script, true)));
        Release(var); return result;
    }
    result = Return_Variable(self, New_Bool(false));
    Release(var);
    return result;
}
REIMPL_REPLACE(0x1406eb7f0, leaf::LandTaskForceClass_Fire_Special_Weapon);

LuaTable* LandTaskForceClass_Guard_Target(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Force(self);
    if (Param_Count(params) == 0) {
        Script_Error(script, "LandTaskForceClass::Guard_Target -- No destination set for TaskForce %s", force->Definition->Name.c_str()); return nullptr;
    }
    LuaVar* argument = Param(params, 0);
    auto* target = Is(argument, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(argument) : nullptr;
    argument = Param(params, 0);
    auto* wrapper = Is(argument, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(argument) : nullptr;
    argument = Param(params, 0);
    auto* position = Is(argument, luascript::type_info::kPositionWrapper) ? static_cast<PositionWrapper*>(argument) : nullptr;
    if (position != nullptr) Add_Ref(position);
    LuaTable* result = nullptr;
    float destination[3] = {1e18f, 1e18f, 1e18f};
    float distance = 1e18f;
    argument = Param(params, 0);
    if (Is(argument, luascript::type_info::kTaskForceClass)) {
        auto* other = Force(static_cast<LuaUserVar*>(argument));
        const std::int32_t size = static_cast<std::int32_t>(other->Units.size());
        if (size == 0) {
            Script_Message(script, "LandTaskForceClass::Guard_Target -- target taskforce is empty.  Cannot guard.");
            if (position != nullptr) Release(position);
            return nullptr;
        }
        const auto index = foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, size - 1);
        LuaVar* held = nullptr;
        void* out = Get_Entry_To_Out_Then_Slot0_Entry(other, &held, static_cast<std::uint32_t>(index));
        wrapper = static_cast<GameObjectWrapper*>(*static_cast<LuaVar**>(out));
        if (held != nullptr) Release(held);
    }
    GameObjectClass* object = nullptr;
    if (target == nullptr && wrapper == nullptr) {
        if (position == nullptr) {
            Script_Error(script, "LandTaskForceClass::Guard_Target -- Parameter 1 is not a valid destination for TaskForce %s", force->Definition->Name.c_str());
            return nullptr;
        }
        destination[0] = position->X; destination[1] = position->Y; destination[2] = position->Z;
    } else if (target != nullptr && target->Target == nullptr) {
        if (position != nullptr) Release(position);
        return nullptr;
    } else if (wrapper != nullptr) {
        if (wrapper->Object == nullptr) {
            if (position != nullptr) Release(position);
            return nullptr;
        }
        object = wrapper->Object;
    } else if (target->Target->Get_Target_Object() != nullptr) {
        object = target->Target->Get_Target_Object();
    } else {
        Copy_Position(destination, target->Target->Get_Position());
    }
    std::uint32_t next = 1;
    bool flag = false;
    if (static_cast<std::int32_t>(Param_Count(params)) > 1) {
        LuaVar* value = Param(params, 1);
        if (Is(value, luascript::type_info::kLuaNumber)) {
            Add_Ref(value);
            next = 2;
            distance = static_cast<float>(static_cast<LuaNumber*>(value)->Value);
            Release(value);
        }
    }
    if (static_cast<std::int32_t>(next) < static_cast<std::int32_t>(Param_Count(params))) {
        LuaVar* value = Param(params, next);
        if (!Is(value, luascript::type_info::kLuaBool)) {
            Script_Error(script, "LandTaskForceClass::Move_To -- Unexpected type for parameter %d.", next);
            if (position != nullptr) Release(position);
            return nullptr;
        }
        Add_Ref(value);
        flag = static_cast<LuaBool*>(value)->Value;
        Release(value);
    }
    LuaUserVar* status = Movement_Status(true);
    if (object == nullptr) leaf::Initialize_Land_Position_ACY(status, self, destination, distance, flag, std::int32_t{2});
    else leaf::Initialize_Land_Target_ACY(status, self, object, distance, flag, false, std::int32_t{2});
    if (static_cast<std::uint8_t>(Get_Byte_40_After_Optional_Refresh_Entry(status)) == 0) result = Return_Variable(self, status);
    if (status != nullptr) Release(status);
    if (position != nullptr) Release(position);
    return result;
}
REIMPL_REPLACE(0x1406ebdc0, leaf::LandTaskForceClass_Guard_Target);

LuaTable* LandTaskForceClass_Reinforce(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Force(self);
    void* store = force->Plan->Services->Free_Store;
    if (store == nullptr) return nullptr;
    auto* reinforcements = static_cast<game_stl::Vector<std::int32_t>*>(leaf::Collect_Owner_Unit_Ids_UB(store, force->Definition));
    if (reinforcements->size() == 0) {
        Script_Message(script, "LandTaskForceClass::Reinforce -- taskforce has no reinforcements."); return nullptr;
    }
    if (!static_cast<bool>(leaf::Has_Population_Headroom_PE(Objects(), Player(force->Plan)->Id, nullptr))) {
        auto* status = static_cast<LuaVar*>(Factory_ReinforceBlockStatus_Entry(0x81a));
        if (status == nullptr) return nullptr;
        float unset[3] = {1e18f, 1e18f, 1e18f};
        leaf::Set_Plan_Host_MP(status, self, std::int32_t{0}, false, script, reinterpret_cast<const std::uint32_t*>(unset));
        return Return_Variable(self, status);
    }
    const auto count = Param_Count(params);
    if (count - 1 > 1) { Script_Error(script, "LandTaskForceClass::Reinforce -- invalid number of parameters.  Expected 1 or 2, got %d.", count); return nullptr; }
    LuaVar* argument = Param(params, 0);
    auto* wrapper = Is(argument, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(argument) : nullptr;
    if (wrapper != nullptr) Add_Ref(wrapper);
    argument = Param(params, 0);
    auto* target = Is(argument, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(argument) : nullptr;
    if (target != nullptr) Add_Ref(target);
    argument = Param(params, 0);
    auto* other = Is(argument, luascript::type_info::kTaskForceClass) ? static_cast<LuaUserVar*>(argument) : nullptr;
    if (other != nullptr) Add_Ref(other);
    LuaTable* result = nullptr;
    const auto finish = [&]() {
        if (other != nullptr) Release(other);
        if (target != nullptr) Release(target);
        if (wrapper != nullptr) Release(wrapper);
        return result;
    };
    if ((wrapper != nullptr && wrapper->Object == nullptr) || (target != nullptr && target->Target == nullptr)) {
        Script_Error(script, "LandTaskForceClass::Reinforce -- object defining reinforcement location is already dead"); return finish();
    }
    float destination[3];
    float temporary[3];
    if (wrapper != nullptr) Copy_Position(destination, wrapper->Object);
    else if (target != nullptr) Copy_Position(destination, target->Target->Get_Position());
    else if (other != nullptr) Copy_Position(destination, reinterpret_cast<game::TaskForceClass*>(other)->Get_Position(temporary));
    else { Script_Error(script, "LandTaskForceClass::Reinforce -- invalid reinforcement target"); return finish(); }
    float distance = 1e18f;
    if (Param_Count(params) == 2) {
        LuaVar* value = Param(params, 1);
        if (Is(value, luascript::type_info::kLuaNumber)) {
            Add_Ref(value);
            distance = static_cast<float>(static_cast<LuaNumber*>(value)->Value);
            Release(value);
        } else {
            value = Param(params, 1);
            if (!Is(value, luascript::type_info::kLuaPointer)) {
                Script_Error(script, "LandTaskForceClass::Reinforce -- invalid type for parameter 2.  Expected number."); return finish();
            }
        }
    }
    const bool parent_mode = leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), game::Active_Game_Mode()) != nullptr;
    if (parent_mode) result = static_cast<LuaTable*>(leaf::Place_Taskforce_Reinforcements_AAT(self, script, destination, distance));
    else result = static_cast<LuaTable*>(leaf::Place_Task_Reinforcements_AAU(self, reinterpret_cast<std::uintptr_t>(script), destination, distance));
    return finish();
}
REIMPL_REPLACE(0x1406ed5f0, leaf::LandTaskForceClass_Reinforce);

LuaTable* SpaceTaskForceClass_Attack_Move(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Force(self);
    if (Param_Count(params) == 0) {
        Script_Error(script, "SpaceTaskForceClass::Attack_Move -- No destination set for TaskForce %s", force->Definition->Name.c_str()); return nullptr;
    }
    LuaVar* argument = Param(params, 0);
    auto* target = Is(argument, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(argument) : nullptr;
    argument = Param(params, 0);
    auto* wrapper = Is(argument, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(argument) : nullptr;
    argument = Param(params, 0);
    auto* position = Is(argument, luascript::type_info::kPositionWrapper) ? static_cast<PositionWrapper*>(argument) : nullptr;
    if (position != nullptr) Add_Ref(position);
    argument = Param(params, 0);
    auto* other = Is(argument, luascript::type_info::kTaskForceClass) ? static_cast<LuaUserVar*>(argument) : nullptr;
    float destination[3];
    float temporary[3] = {};
    Copy_Position(destination, other == nullptr ? temporary : reinterpret_cast<game::TaskForceClass*>(other)->Get_Position(temporary));
    LuaTable* result = nullptr;
    const auto finish = [&]() { if (position != nullptr) Release(position); return result; };
    if (target == nullptr && wrapper == nullptr && other == nullptr && position == nullptr) {
        Script_Error(script, "SpaceTaskForceClass::Attack_Move -- Parameter 1 is not a valid destination for TaskForce %s", force->Definition->Name.c_str()); return finish();
    }
    if ((target != nullptr && target->Target == nullptr) || (wrapper != nullptr && wrapper->Object == nullptr)) return finish();
    float distance = 1e18f;
    if (Param_Count(params) > 1) {
        LuaVar* value = Param(params, 1);
        if (!Is(value, luascript::type_info::kLuaNumber)) { Script_Error(script, "SpaceTaskForceClass::Attack_Move -- parameter 2 is not a valid number."); return finish(); }
        Add_Ref(value);
        distance = static_cast<float>(static_cast<LuaNumber*>(value)->Value);
        Release(value);
    }
    std::uint32_t avoidance = 0x3f;
    if (Param_Count(params) == 3) {
        LuaVar* value = Param(params, 2);
        if (!Is(value, luascript::type_info::kLuaString)) { Script_Error(script, "SpaceTaskForceClass::Attack_Move -- invalid type for parameter 3.  Expected string."); return finish(); }
        Add_Ref(value);
        auto* name = static_cast<LuaString*>(value);
        auto* conversions = reinterpret_cast<game::EnumConversionClass<std::uint32_t>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Collision));
        const bool found = conversions->String_To_Enum(&name->Value, &avoidance);
        if (!found) Script_Error(script, "SpaceTaskForceClass::Attack_Move -- unknown space collision type %s for avoidance parameter.", name->Value.c_str());
        else avoidance = ~avoidance;
        Release(value);
        if (!found) return finish();
    }
    LuaUserVar* status = Movement_Status(false);
    engine::application::Observe_Space_Plan(script, self, target ? "attack_location" : wrapper ? "attack_object" : "attack_position",
        wrapper ? wrapper->Object : nullptr, target || wrapper ? nullptr : position ? &position->X : destination);
    if (target != nullptr) leaf::Initialize_Target_Movement_ACW(status, self, target, true, true, 0xffffffffu, distance, std::int32_t{1}, avoidance);
    else if (wrapper != nullptr) leaf::Initialize_Space_Target_ACY(status, self, wrapper->Object, true, true, 0xffffffffu, distance, std::int32_t{1}, avoidance);
    else leaf::Initialize_Space_Position_ACY(status, self, position == nullptr ? destination : &position->X, distance, std::int32_t{1}, avoidance);
    if (static_cast<std::uint8_t>(Flag_Check_Child_Record_Entry(status)) == 0) result = Return_Variable(self, status);
    if (status != nullptr) Release(status);
    return finish();
}
REIMPL_REPLACE(0x1406e4fc0, leaf::SpaceTaskForceClass_Attack_Move);

} // namespace leaf
