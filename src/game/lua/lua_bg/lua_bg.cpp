#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
// TaskForce script bindings recovered from the assigned x64 bodies.
#include "game/players/registry_access.hpp"
#include "game/lua/lua_bg/leaf_api_lua_bg.hpp"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"

namespace leaf {
namespace {
using namespace luascript;

// TaskForceClass: the vectors and plan pointers read by these bindings.
struct TaskForceFields : LuaUserVar {
    void* Signal_Listener_VTable;
    std::uint8_t Padding30[0x30];
    game_stl::Vector<LuaVar*> Unit_Types;
    game_stl::Vector<GameObjectWrapper*> Forces;
    std::uint8_t Padding90[0x58];
    void* Definition;
    void* Plan;
    std::uint8_t PaddingF8[8];
    game::AITargetLocationClass* Stage;
    game_stl::Vector<std::int32_t> Opportunity_Types;
};
static_assert(offsetof(TaskForceFields, Signal_Listener_VTable) == 0x28);
static_assert(offsetof(TaskForceFields, Unit_Types) == 0x60);
static_assert(offsetof(TaskForceFields, Forces) == 0x78);
static_assert(offsetof(TaskForceFields, Definition) == 0xe8);
static_assert(offsetof(TaskForceFields, Plan) == 0xf0);
static_assert(offsetof(TaskForceFields, Stage) == 0x100);
static_assert(offsetof(TaskForceFields, Opportunity_Types) == 0x108);

// AI plan and goal: the pointer chain in Reinforce, Are_All_Units_On_Free_Store,
// Get_Goal_Type_Name and Get_AI_Power_Vs_Unit.
struct PlanFields {
    std::uint8_t Padding00[0x58];
    PlayerWrapper* Player;
    void* Perception;
    std::uint8_t Padding68[0x20];
    void* Goal;
};
static_assert(offsetof(PlanFields, Player) == 0x58);
static_assert(offsetof(PlanFields, Perception) == 0x60);
static_assert(offsetof(PlanFields, Goal) == 0x88);
struct GoalFields {
    std::uint8_t Padding00[0x48];
    game_stl::String** Type_Name;
    std::uint8_t Padding50[0x18];
    void* Free_Store;
};
static_assert(offsetof(GoalFields, Type_Name) == 0x48);
static_assert(offsetof(GoalFields, Free_Store) == 0x68);
struct DefinitionFields {
    std::uint8_t Padding00[0x28];
    game_stl::String Name;
};
static_assert(offsetof(DefinitionFields, Name) == 0x28);

// PlayerClass and faction fields needed by garrison/reinforcement checks.
struct PlayerFields {
    std::uint8_t Padding00[0x4c];
    std::int32_t Id;
    std::uint8_t Padding50[0x18];
    void* Faction;
    std::uint8_t Padding70[0x258];
    void** Reinforcements;
};
static_assert(offsetof(PlayerFields, Id) == 0x4c);
static_assert(offsetof(PlayerFields, Faction) == 0x68);
static_assert(offsetof(PlayerFields, Reinforcements) == 0x2c8);
struct FactionFields {
    std::uint8_t Padding00[0x108];
    bool Allows_Garrison;
};
static_assert(offsetof(FactionFields, Allows_Garrison) == 0x108);
struct ReinforcementFields {
    std::uint8_t Padding00[0x11c];
    std::int32_t Object_Id;
};
static_assert(offsetof(ReinforcementFields, Object_Id) == 0x11c);

// Byte behavior indices overlaid on GameObjectClass::Unknown330.
struct BehaviorIndices {
    std::uint8_t Padding00[0x337];
    std::uint8_t Type_Index;
    std::uint8_t Padding338[0x49];
    std::uint8_t Garrison_Index_381;
    std::uint8_t Garrison_Index_382;
    std::uint8_t Garrison_Index_383;
    std::uint8_t Padding384[4];
    std::uint8_t Garrison_Index_388;
};
static_assert(offsetof(BehaviorIndices, Type_Index) == 0x337);
static_assert(offsetof(BehaviorIndices, Garrison_Index_381) == 0x381);
static_assert(offsetof(BehaviorIndices, Garrison_Index_382) == 0x382);
static_assert(offsetof(BehaviorIndices, Garrison_Index_383) == 0x383);
static_assert(offsetof(BehaviorIndices, Garrison_Index_388) == 0x388);
struct TypeFields {
    std::uint8_t Padding00[0x1648];
    std::uint64_t Categories;
    std::uint8_t Padding1650[0xd5c];
    std::int32_t Garrison_Cost;
};
static_assert(offsetof(TypeFields, Categories) == 0x1648);
static_assert(offsetof(TypeFields, Garrison_Cost) == 0x23ac);
struct GarrisonFields {
    std::uint8_t Padding00[0x34];
    std::int32_t Used;
};
static_assert(offsetof(GarrisonFields, Used) == 0x34);

// AbilityBlockStatus constructor stores after the BlockingStatus base constructor.
struct AbilityStatusFields : LuaUserVar {
    LuaVar* Owner;
    void* Signal_Listener_VTable;
    void* Signals;
    std::int32_t Signal_Count;
};
static_assert(offsetof(AbilityStatusFields, Owner) == 0x28);
static_assert(offsetof(AbilityStatusFields, Signal_Listener_VTable) == 0x30);
static_assert(offsetof(AbilityStatusFields, Signals) == 0x38);
static_assert(offsetof(AbilityStatusFields, Signal_Count) == 0x40);

struct ModeFields {
    std::uint8_t Padding00[0x18];
    void* Object_Manager;
};
static_assert(offsetof(ModeFields, Object_Manager) == 0x18);
struct ObjectListFields {
    void* VTable;
    GameObjectClass** Items;
    std::int32_t Count;
};
static_assert(offsetof(ObjectListFields, Items) == 8);
static_assert(offsetof(ObjectListFields, Count) == 0x10);
TaskForceFields* Fields(LuaUserVar* self) { return static_cast<TaskForceFields*>(self); }
PlanFields* Plan(TaskForceFields* self) { return static_cast<PlanFields*>(self->Plan); }
PlayerClass* Player(TaskForceFields* self) { return Plan(self)->Player->Player; }
GoalFields* Goal(TaskForceFields* self) { return static_cast<GoalFields*>(Plan(self)->Goal); }
bool Is(LuaVar* var, std::uintptr_t type) { return var && Is_Kind_Of(var, type); }
LuaTable* Result(LuaVar* var) {
    if (!var) return nullptr;
    LuaTable* table = Alloc_Lua_Table();
    Push(table, var);
    return table;
}
void Append_Int(game_stl::Vector<std::int32_t>* values, std::int32_t value) {
    if (values->Last == values->End) leaf::Insert_Dword_Reallocate_TA(values, values->Last, reinterpret_cast<const std::uint32_t *>(&value));
    else { *values->Last = value; ++values->Last; }
}
float Threat(void* type) { return static_cast<float>(leaf::Get_Type_Scaled_Value_MC(type)); }
}

LuaTable* TaskForceClass_Activate_Ability(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* status = static_cast<AbilityStatusFields*>(engine::lua::New_Ability_Status());
    leaf::Set_Reference_Field_RZ(status, self);
    auto* force = Fields(self);
    for (std::uint32_t i = 0; i < force->Forces.size(); ++i) {
        bool activated = static_cast<bool>(leaf::Activate_Ability_ZZ(force->Forces.First[i], script, params));
        GameObjectWrapper* wrapper = force->Forces.First[i];
        if (activated) Register_Object_Triple_Signals_CP(status, wrapper->Object);
        else {
            LuaTable* table = Result(wrapper);
            if (table) Add_Ref(table);
            leaf::Invoke_GUI_Command_YV(self, std::int32_t{0x13}, table, true);
            if (table) Release(table);
        }
    }
    return Result(status);
}
REIMPL_REPLACE(0x1405f9890, leaf::TaskForceClass_Activate_Ability);

LuaTable* TaskForceClass_Add_Force(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    LuaVar* arg = Param(params, 0);
    if (arg) Add_Ref(arg);
    GameObjectWrapper* wrapper = nullptr;
    if (Is(arg, luascript::type_info::kGameObjectWrapper)) {
        wrapper = static_cast<GameObjectWrapper*>(arg);
        Add_Ref(wrapper);
    }
    if (arg) Release(arg);
    if (!wrapper) {
        Script_Error(script, "TaskForceClass::Add_Force -- Invalid Parameter 1, expected a GameObjectClass");
        return nullptr;
    }
    auto* force = Fields(self);
    void* listener = self ? &force->Signal_Listener_VTable : nullptr;
    constexpr std::int32_t signals[] = {0x1a, 0x10, 0x1e, 0x1f, 0x20, 0x21, 0x2b, 0x2c, 0x29, 0x2d};
    for (std::int32_t signal : signals) {
        GameObjectClass* object = wrapper->Object;
        auto* generator = object ? static_cast<SignalGeneratorClass*>(object) : nullptr;
        void* manager = statics::Signal_Generator();
        leaf::Attach_Signal_If_Present_QP(manager, generator, listener, signal);
    }
    if (force->Forces.Last == force->Forces.End) {
        leaf::Insert_Reference_SV(&force->Forces, force->Forces.Last, &wrapper);
    } else {
        *force->Forces.Last = wrapper;
        Add_Ref(wrapper);
        ++force->Forces.Last;
    }
    Release(wrapper);
    return nullptr;
}
REIMPL_REPLACE(0x1405f9a90, leaf::TaskForceClass_Add_Force);

LuaTable* TaskForceClass_Add_Opportunity_Fire_Event_Subscription(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "Add_Opportunity_Fire_Event_Subscription -- invalid number of paramters. Expected 1, got %d.", count); return nullptr; }
    LuaVar* arg = Param(params, 0);
    if (!Is(arg, luascript::type_info::kLuaString)) { Script_Error(script, "Add_Opportunity_Fire_Event_Subscription -- invalid type for parameter 1.  Expected string"); return nullptr; }
    Add_Ref(arg);
    auto* name = static_cast<LuaString*>(arg);
    auto* conversion = reinterpret_cast<game::EnumConversionClass<std::int32_t>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Hardpoint));
    std::int32_t type = -1;
    if (!conversion->String_To_Enum(&name->Value, &type)) {
        Script_Error(script, "Add_Opportunity_Fire_Event_Subscription -- unrecognized hard point type %s.", name->Value.c_str());
    } else if (static_cast<std::uint32_t>(type) - 5u > 5u) {
        Script_Error(script, "Add_Opportunity_Fire_Event_Subscription -- hard point type %s is not a weapon hard point type.", name->Value.c_str());
    } else {
        auto& types = Fields(self)->Opportunity_Types;
        bool duplicate = false;
        for (std::uint32_t i = 0; i < types.size(); ++i) {
            if (types.First[i] == type) { duplicate = true; break; }
        }
        if (duplicate) Script_Message(script, "Add_Opportunity_Fire_Event_Subscription -- events are already being received for opportunity targets acquired by hard points of type %s.", name->Value.c_str());
        else Append_Int(&types, type);
    }
    Release(arg);
    return nullptr;
}
REIMPL_REPLACE(0x1405f9dc0, leaf::TaskForceClass_Add_Opportunity_Fire_Event_Subscription);

LuaTable* TaskForceClass_Are_All_Units_On_Free_Store(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
    if (!result) return nullptr;
    const bool value = !Has_Unfilled_AI_Plan_Slot_CW(Goal(Fields(self))->Free_Store);
    result->RefCount = 0;
    engine::lua::Initialize_Bool_Header(result);
    result->Value = value;
    return Result(result);
}
REIMPL_REPLACE(0x1405fa090, leaf::TaskForceClass_Are_All_Units_On_Free_Store);

LuaTable* TaskForceClass_Form_Units(LuaUserVar*, LuaScriptClass*, LuaTable*) {
    auto* status = static_cast<LuaUserVar*>(game_stl::Game_New(0x30));
    if (status) status = static_cast<LuaUserVar*>(Construct_Blocking_Status(status));
    status->Pool_Index = 0x40;
    return Result(status);
}
REIMPL_REPLACE(0x1405fc3b0, leaf::TaskForceClass_Form_Units);

LuaTable* TaskForceClass_Get_Goal_Type_Name(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* force = Fields(self);
    const bool has_goal = force->Plan && Plan(force)->Goal;
    auto* result = static_cast<LuaString*>(game_stl::Game_New(sizeof(LuaString)));
    if (!result) return nullptr;
    result->RefCount = 0;
    engine::lua::Initialize_String_Header(result);
    game_stl::String empty{};
    empty.Capacity = 15;
    const game_stl::String* source = has_goal ? *Goal(force)->Type_Name : &empty;
    Copy_String_Construct(&result->Value, source);
    LuaTable* table = Result(result);
    if (!has_goal) game_stl::Tidy(&empty);
    return table;
}
REIMPL_REPLACE(0x1405fca20, leaf::TaskForceClass_Get_Goal_Type_Name);

LuaTable* TaskForceClass_Get_Self_Threat_Max(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* force = Fields(self);
    float maximum = 0.0f;
    for (std::uint32_t i = 0; i < force->Forces.size(); ++i) {
        GameObjectClass* object = force->Forces.First[i]->Object;
        if (object && object->Type) {
            const float value = Threat(object->Type);
            maximum = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(maximum)));
        }
    }
    return Result(New_Number(static_cast<double>(maximum)));
}
REIMPL_REPLACE(0x1405fcda0, leaf::TaskForceClass_Get_Self_Threat_Max);

LuaTable* TaskForceClass_Get_Self_Threat_Sum(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* force = Fields(self);
    float sum = 0.0f;
    for (std::uint32_t i = 0; i < force->Forces.size(); ++i) {
        GameObjectClass* object = force->Forces.First[i]->Object;
        if (object && object->Type) sum += Threat(object->Type);
    }
    return Result(New_Number(static_cast<double>(sum)));
}
REIMPL_REPLACE(0x1405fcec0, leaf::TaskForceClass_Get_Self_Threat_Sum);

LuaTable* TaskForceClass_Get_Type_Of_Unit(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    LuaVar* arg = Param(params, 0);
    if (!Is(arg, luascript::type_info::kLuaNumber)) {
        Script_Error(script, "TaskForceClass::Get_Type_Of_Unit -- Invalid Parameter 1, expected an integer index");
        return nullptr;
    }
    auto& types = Fields(self)->Unit_Types;
    const std::int32_t index = _mm_cvttsd_si32(_mm_set_sd(static_cast<LuaNumber*>(arg)->Value));
    // Negative indices are not rejected in the original.
    if (index >= static_cast<std::int32_t>(types.size())) return nullptr;
    return Result(types.First[index]);
}
REIMPL_REPLACE(0x1405fcfe0, leaf::TaskForceClass_Get_Type_Of_Unit);

LuaTable* TaskForceClass_Get_Unit_Table(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    LuaTable* units = Alloc_Lua_Table();
    if (units) Add_Ref(units);
    auto* force = Fields(self);
    for (std::uint32_t i = 0; i < force->Forces.size(); ++i) {
        GameObjectWrapper* wrapper = force->Forces.First[i];
        if (wrapper && wrapper->Object) Push(units, wrapper);
    }
    if (!units) return nullptr;
    LuaTable* result = Result(units);
    Release(units);
    return result;
}
REIMPL_REPLACE(0x1405fd100, leaf::TaskForceClass_Get_Unit_Table);

LuaTable* TaskForceClass_Is_Valid(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
    if (!result) return nullptr;
    result->RefCount = 0;
    engine::lua::Initialize_Bool_Header(result);
    result->Value = Fields(self)->Forces.size() != 0;
    return Result(result);
}
REIMPL_REPLACE(0x1405fd320, leaf::TaskForceClass_Is_Valid);

LuaTable* TaskForceClass_Get_Force_Count(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* result = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (!result) return nullptr;
    const std::uint64_t count = Fields(self)->Forces.size();
    result->RefCount = 0;
    engine::lua::Initialize_Number_Header(result);
    result->Value = static_cast<double>(static_cast<float>(count));
    return Result(result);
}
REIMPL_REPLACE(0x1405fd970, leaf::TaskForceClass_Get_Force_Count);

LuaTable* TaskForceClass_Get_Stage(LuaUserVar* self, LuaScriptClass* script, LuaTable*) {
    auto* stage = Fields(self)->Stage;
    if (!stage) return nullptr;
    auto* wrapper = static_cast<LuaVar*>(leaf::Get_Target_Location_Wrapper_XU(stage, script, true));
    return Result(wrapper);
}
REIMPL_REPLACE(0x1405fda50, leaf::TaskForceClass_Get_Stage);

LuaTable* TaskForceClass_Can_Garrison(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "TaskForce::Can_Garrison -- invalid number of parameters.  Expected 1, got %d.", count); return nullptr; }
    LuaVar* arg = Param(params, 0);
    auto* wrapper = Is(arg, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(arg) : nullptr;
    if (wrapper) Add_Ref(wrapper);
    arg = Param(params, 0);
    auto* target = Is(arg, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(arg) : nullptr;
    if (target) Add_Ref(target);
    LuaTable* result = nullptr;
    GameObjectClass* object = nullptr;
    if (wrapper) object = wrapper->Object;
    else if (target && target->Target) object = target->Target->Get_Target_Object();
    else Script_Error(script, "TaskForce::Can_Garrison -- invalid type for parameter 1.  Expected game object or AI target.");
    if (!object) Script_Error(script, "TaskForce;:Can_Garrison - target is already dead.");
    else {
        const auto* indices = reinterpret_cast<const BehaviorIndices*>(object);
        bool impossible = indices->Garrison_Index_382 == 0xff &&
                          indices->Garrison_Index_381 == 0xff &&
                          indices->Garrison_Index_388 == 0xff;
        if (!impossible) {
            void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerIndex);
            if (owner) {
                PlayerClass* player = Player(Fields(self));
                if (!Flag_Table_Is_Clear_For_Entry(owner, player)) {
                    auto* faction = static_cast<FactionFields*>(static_cast<PlayerFields*>(owner)->Faction);
                    if (!faction->Allows_Garrison) impossible = true;
                }
            }
        }
        if (impossible) result = Return_Variable(self, New_Bool(false));
        else {
            const auto capacity = Remaining_Capacity_BW(object);
            const auto used = reinterpret_cast<GarrisonFields*>(object->GarrisonData)->Used;
            const std::uint32_t available = capacity - static_cast<std::uint32_t>(used);
            bool found = false;
            auto* force = Fields(self);
            for (std::uint32_t i = 0; i < force->Forces.size(); ++i) {
                auto* unit_wrapper = force->Forces.First[i];
                if (!unit_wrapper) continue;
                auto* unit = unit_wrapper->Object;
                if (!unit || unit->Unknown3A7 != 0) continue;
                if (reinterpret_cast<const BehaviorIndices*>(unit)->Garrison_Index_383 == 0xff) continue;
                if (!Masks_Overlap_Or_Unset_Entry(object, unit)) continue;
                auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(unit));
                const auto remaining = available - static_cast<std::uint32_t>(type->Garrison_Cost);
                if (static_cast<std::int32_t>(remaining) > 0) { found = true; break; }
            }
            if (found) result = Return_Variable(self, New_Bool(true));
            else result = Result(New_Bool(false));
        }
    }
    if (target) Release(target);
    if (wrapper) Release(wrapper);
    return result;
}
REIMPL_REPLACE(0x1405fbcb0, leaf::TaskForceClass_Can_Garrison);

LuaTable* TaskForceClass_Get_AI_Power_Vs_Unit(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error(script, "Get_AI_Power_Vs_Unit -- this script function only works in tactical modes.");
        return nullptr;
    }
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "Get_AI_Power_Vs_Unit -- invalid number of parameters.  Expected 1, got %d.", count); return nullptr; }
    LuaVar* arg = Param(params, 0);
    auto* wrapper = Is(arg, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(arg) : nullptr;
    if (wrapper) Add_Ref(wrapper);
    arg = Param(params, 0);
    auto* target = Is(arg, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(arg) : nullptr;
    if (target) Add_Ref(target);
    LuaTable* result = nullptr;
    GameObjectClass* object = nullptr;
    bool valid = true;
    if (!wrapper && !target) {
        Script_Error(script, "Get_AI_Power_Vs_Unit -- invalid type for parameter 1.  Expected object or ai target.");
        valid = false;
    } else if ((wrapper && !wrapper->Object) || (target && !target->Target)) {
        Script_Error(script, "Get_AI_Power_Vs_Unit -- target is already dead.");
        valid = false;
    }
    if (valid) {
        if (wrapper) object = wrapper->Object;
        else {
            object = target->Target->Get_Target_Object();
            if (!object) {
                game_stl::String name;
                game_stl::String* text = target->Target->Get_Name(&name);
                Script_Error(script, "Get_AI_Power_Vs_Unit -- ai target %s does not represent a game object (requried for this function).", text->c_str());
                game_stl::Tidy(&name);
                valid = false;
            }
        }
    }
    if (valid) {
        auto* enemy_type = reinterpret_cast<const BehaviorIndices*>(object)->Type_Index == 0xff
            ? static_cast<TypeFields*>(Query_Slot2_Then_Forward(object))
            : static_cast<TypeFields*>(object->Type);
        auto* force = Fields(self);
        float sum = 0.0f;
        for (std::uint32_t i = 0; i < force->Forces.size(); ++i) {
            GameObjectClass* unit = force->Forces.First[i]->Object;
            void* own_type = reinterpret_cast<const BehaviorIndices*>(unit)->Type_Index == 0xff
                ? static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(unit)) : unit->Type;
            const float power = Threat(own_type);
            const std::uint64_t categories = enemy_type->Categories;
            float multiplier = 0.0f;
            for (std::uint32_t category = 0; category < 64; ++category) {
                const std::uint64_t mask = std::uint64_t{1} << category;
                if (categories & mask) {
                    const float value = static_cast<float>(static_cast<double>(leaf::Average_Effect_Values_LA(own_type, Plan(force)->Perception, mask)));
                    // COMISS/JA retains the old value only when it is strictly greater.
                    if (!(multiplier > value)) multiplier = value;
                }
            }
            sum += power * multiplier;
        }
        const float enemy_power = Threat(enemy_type);
        auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
        if (number) {
            number->RefCount = 0;
            engine::lua::Initialize_Number_Header(number);
            number->Value = static_cast<double>(sum - enemy_power);
            result = Result(number);
        }
    }
    if (target) Release(target);
    if (wrapper) Release(wrapper);
    return result;
}
REIMPL_REPLACE(0x1405fc4d0, leaf::TaskForceClass_Get_AI_Power_Vs_Unit);

LuaTable* SpaceTaskForceClass_Reinforce(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count - 1 > 1) { Script_Error(script, "SpaceTaskForceClass::Reinforce -- invalid number of parameters.  Expected 1 or 2, got %d.", count); return nullptr; }
    float position[3];
    if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 0), position, static_cast<float*>(nullptr)))) {
        Script_Error(script, "SpaceTaskForceClass::Reinforce -- invalid type for parameter 1 - cannot convert to position.");
        return nullptr;
    }
    float wait = 1.0e18f; // .rdata 0x140800804
    if (Param_Count(params) > 1) {
        LuaVar* arg = Param(params, 1);
        if (!Is(arg, luascript::type_info::kLuaNumber)) { Script_Error(script, "SpaceTaskForceClass::Reinforce -- invalid type for parameter 2.  Expected number (maximum wait time)"); return nullptr; }
        Add_Ref(arg);
        wait = static_cast<float>(static_cast<LuaNumber*>(arg)->Value);
        Release(arg);
    }
    auto* force = Fields(self);
    void* free_store = Goal(force)->Free_Store;
    if (!free_store) return nullptr;
    auto* reinforcements = static_cast<game_stl::Vector<std::int32_t>*>(leaf::Collect_Owner_Unit_Ids_UB(free_store, force->Definition));
    if (reinforcements->size() == 0) {
        Script_Message(script, "SpaceTaskForceClass::Reinforce -- taskforce %s has no reinforcements.", static_cast<DefinitionFields*>(force->Definition)->Name.c_str());
        return nullptr;
    }
    // Initialize_Move_Order_UB copies the IDs before returning.
    struct LocalIds {
        game_stl::Vector<std::int32_t> values{};
        ~LocalIds() { if (values.First) game_stl::Free_Storage(&values); }
    } converted;
    game_stl::Vector<std::int32_t>* ids = reinforcements;
    if (static_cast<bool>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))) {
        if (*engine::modes::Manager_Field<std::uint8_t,0x1e4>() == 0) {
            PlayerClass* player = Player(force);
            if (!player) return nullptr;
            float origin[3]{};
            auto* mode = reinterpret_cast<ModeFields*>(game::Active_Game_Mode());
            auto* objects = static_cast<ObjectListFields*>(leaf::Filter_Objects_KX(mode->Object_Manager, std::int32_t{0x5c},
                std::int32_t{-1}, std::int32_t{-1}, origin, 0.0f, std::int32_t{0x7fffffff}, std::int32_t{-1}));
            if (!objects) return nullptr;
            bool starbase = false;
            for (std::int32_t i = 0; i < objects->Count; ++i) {
                auto* object = objects->Items[i];
                if (object && Child_Id_Lookup_Then_Flag_Clear(object, player, 0)) { starbase = true; break; }
            }
            if (!starbase) {
                Script_Message(script, "SpaceTaskForceClass::Reinforce -- Rule Change: AI players cannot reinforce after their starbase has been destroyed.");
                return nullptr;
            }
        }
        ids = &converted.values;
        auto* player = reinterpret_cast<PlayerFields*>(Player(force));
        for (std::uint32_t i = 0; i < reinforcements->size(); ++i) {
            auto* record = static_cast<ReinforcementFields*>(player->Reinforcements[reinforcements->First[i]]);
            if (record) Append_Int(ids, record->Object_Id);
        }
    }
    auto* player = reinterpret_cast<PlayerFields*>(Player(force));
    auto* status = static_cast<LuaUserVar*>(game_stl::Game_New(0x88));
    if (status) status = static_cast<LuaUserVar*>(Construct_SpaceReinforceBlockStatus(status, 0));
    if (!status) return nullptr;
    status->Pool_Index = 0x81f;
    leaf::Initialize_Move_Order_UB(status, self, ids, reinterpret_cast<const std::uint32_t *>(position), wait, script, player->Id);
    return Return_Variable(self, status);
}
REIMPL_REPLACE(0x1406e8620, leaf::SpaceTaskForceClass_Reinforce);

} // namespace leaf

