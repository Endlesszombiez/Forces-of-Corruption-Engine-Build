#include "game/ai/targeting_priority_manager.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "leaf_api_lua_bh.hpp"
#include <cstring>
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"

namespace leaf {
namespace {
using namespace luascript;

// TaskForceClass and its plan/goal chain: field evidence is the assigned
// bindings (Produce_Force, Set_Plan_Result and Test_Target_Contrast).
struct PotentialPlanFields {
    std::uint8_t Padding00[0x4d];
    bool Test_Target_Contrast;
};
static_assert(offsetof(PotentialPlanFields, Test_Target_Contrast) == 0x4d);
struct GoalFields {
    std::uint8_t Padding00[0x68];
    PotentialPlanFields* Potential_Plan;
};
static_assert(offsetof(GoalFields, Potential_Plan) == 0x68);
struct PlanFields {
    std::uint8_t Padding00[0x88];
    GoalFields* Goal;
    std::uint8_t Padding90[0x18];
    bool Result;
};
static_assert(offsetof(PlanFields, Goal) == 0x88);
static_assert(offsetof(PlanFields, Result) == 0xa8);
struct TaskForceFields {
    std::uint8_t Padding00[0x60];
    game_stl::Vector<void*> Requested_Types;
    game_stl::Vector<GameObjectWrapper*> Units;
    std::int32_t* Requested_Counts;
    std::uint8_t Padding98[0x58];
    PlanFields* Plan;
    std::uint8_t PaddingF8[0x10];
    game_stl::Vector<std::int32_t> Opportunity_Fire_Types;
};
static_assert(offsetof(TaskForceFields, Requested_Types) == 0x60);
static_assert(offsetof(TaskForceFields, Units) == 0x78);
static_assert(offsetof(TaskForceFields, Requested_Counts) == 0x90);
static_assert(offsetof(TaskForceFields, Plan) == 0xf0);
static_assert(offsetof(TaskForceFields, Opportunity_Fire_Types) == 0x108);
TaskForceFields* Fields(game::TaskForceClass* self) { return reinterpret_cast<TaskForceFields*>(self); }

// Producer reached through 0x1405f6fb0's result +0x28 (Produce_Force).
struct ProducerFields {
    std::uint8_t Padding00[0x34];
    std::int32_t Sub_Mode;
    std::uint8_t Padding38[0x18];
    void* Production_System;
};
static_assert(offsetof(ProducerFields, Sub_Mode) == 0x34);
static_assert(offsetof(ProducerFields, Production_System) == 0x50);
struct ProducerOwnerFields {
    std::uint8_t Padding00[0x28];
    ProducerFields* Producer;
};
static_assert(offsetof(ProducerOwnerFields, Producer) == 0x28);

// GameObjectClass's packed behavior indices at +0x330. These bindings test
// the individual bytes +0x337, +0x344 and +0x348 against 0xff.
struct BehaviorIndices {
    std::uint8_t Padding00[7];
    std::uint8_t Has_Direct_Type;
    std::uint8_t Padding08[0xc];
    std::uint8_t Has_Targeting;
    std::uint8_t Padding15[3];
    std::uint8_t Has_Team;
};
static_assert(offsetof(BehaviorIndices, Has_Direct_Type) == 7);
static_assert(offsetof(BehaviorIndices, Has_Targeting) == 0x14);
static_assert(offsetof(BehaviorIndices, Has_Team) == 0x18);
const BehaviorIndices& Indices(GameObjectClass* object) {
    return *reinterpret_cast<const BehaviorIndices*>(object->Unknown330);
}

// GameObjectTypeClass: targeting bindings choose the first secondary type
// in each list (the element pointer is the second qword of the record).
struct TypeFields;
struct TypeLink {
    std::uint64_t Unknown00;
    TypeFields* Type;
};
static_assert(offsetof(TypeLink, Type) == 8);
static_assert(sizeof(TypeLink) == 0x10);
struct TypeFields {
    std::uint8_t Padding00[0x958];
    TypeLink* Base_Types;
    std::int32_t Base_Type_Count;
    std::uint8_t Padding964[0x14];
    TypeLink* Variant_Types;
    std::int32_t Variant_Type_Count;
    std::uint8_t Padding984[0xcc4];
    std::uint64_t Categories;
};
static_assert(offsetof(TypeFields, Base_Types) == 0x958);
static_assert(offsetof(TypeFields, Base_Type_Count) == 0x960);
static_assert(offsetof(TypeFields, Variant_Types) == 0x978);
static_assert(offsetof(TypeFields, Variant_Type_Count) == 0x980);
static_assert(offsetof(TypeFields, Categories) == 0x1648);

const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is_Argument(LuaVar* value, std::uintptr_t type) {
    return value != nullptr && Is_Kind_Of(value, type);
}

// The original first takes a temporary reference, then a retained cast
// reference, then releases the temporary (including a failed cast).
LuaVar* Retained_Cast(LuaVar* value, std::uintptr_t type) {
    if (value == nullptr) return nullptr;
    Add_Ref(value);
    LuaVar* result = nullptr;
    if (Is_Kind_Of(value, type)) {
        Add_Ref(value);
        result = value;
    }
    Release(value);
    return result;
}

bool Target_Filter(LuaScriptClass* script, LuaTable* params, std::uint64_t& categories,
                   TypeFields*& type, std::uintptr_t invalid, std::uintptr_t unknown) {
    categories = ~std::uint64_t{0};
    type = nullptr;
    if (Param_Count(params) != 2) return true;
    LuaVar* argument = Param(params, 1);
    if (!Is_Argument(argument, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(invalid));
        return false;
    }
    Add_Ref(argument);
    auto* name = static_cast<LuaString*>(argument);
    bool valid = true;
    if (!game::Game_Object_Category_Types()->String_To_Enum(&name->Value, &categories)) {
        type = static_cast<TypeFields*>(Find_Name_Record_String_BX(
            foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(&name->Value)));
        if (type == nullptr) {
            Script_Error(script, Text(unknown), name->Value.c_str());
            valid = false;
        }
    }
    Release(argument);
    return valid;
}

template<class Apply>
void Apply_Targeting(TaskForceFields* self, std::uint64_t categories, TypeFields* filter, Apply apply) {
    if (self->Units.size() == 0) return;
    std::uint32_t index = 0;
    do {
        // Recovered 0x1405791e0 (the wrapper's object getter).
        auto* object = reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(self->Units.First[index]));
        if (object != nullptr && Indices(object).Has_Targeting != 0xff) {
            auto* type = Indices(object).Has_Direct_Type != 0xff
                ? static_cast<TypeFields*>(object->Type)
                : static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(object));
            if (type->Variant_Type_Count > 0) type = type->Variant_Types->Type;
            if (type->Base_Type_Count > 0) type = type->Base_Types->Type;
            if ((categories & type->Categories) != 0 && (filter == nullptr || type == filter)) {
                void* targeting = object->Get_Interface(9);
                if (targeting != nullptr) apply(targeting);
                if (Indices(object).Has_Team != 0xff) {
                    void* team = object->Get_Interface(0x16);
                    std::int32_t member_index = 0;
                    if (collision::Interface_Member_Count(team) > 0) {
                        do {
                            auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, member_index));
                            if (member != nullptr) {
                                void* member_targeting = member->Get_Interface(9);
                                if (member_targeting != nullptr) apply(member_targeting);
                            }
                            ++member_index;
                        } while (member_index < collision::Interface_Member_Count(team));
                    }
                }
            }
        }
        ++index;
    } while (index < self->Units.size());
}
} // namespace

luascript::LuaTable* TaskForceClass_Set_As_Goal_System_Removable(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) == 0) {
        Script_Error(script, Text(0x1408a93d8));
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x1408a9420));
        return nullptr;
    }
    // Recovered plan setter 0x1405f8360. Extra parameters are accepted.
    tiny::Set_Byte_Field<0x98>(Fields(self)->Plan, static_cast<LuaBool*>(value)->Value);
    return nullptr;
}

luascript::LuaTable* TaskForceClass_Set_Plan_Result(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408a97e0), count);
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x1408a9830));
        return nullptr;
    }
    Add_Ref(value);
    Fields(self)->Plan->Result = static_cast<LuaBool*>(value)->Value;
    Release(value);
    return nullptr;
}

luascript::LuaTable* TaskForceClass_Produce_Force(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Fields(self);
    LuaVar* target_wrapper = nullptr;
    GameObjectClass* planet = nullptr;
    bool flag = false;
    if (Param_Count(params) != 0) {
        target_wrapper = Retained_Cast(Param(params, 0), luascript::type_info::kAITargetLocationWrapper);
        LuaVar* object_wrapper = Retained_Cast(Param(params, 0), luascript::type_info::kGameObjectWrapper);
        if (object_wrapper != nullptr) {
            planet = reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(object_wrapper));
        } else if (target_wrapper != nullptr) {
            planet = static_cast<AITargetLocationWrapper*>(target_wrapper)->Target->Get_Target_Object();
        }
        if (planet == nullptr || planet->Get_Interface(3) == nullptr) {
            Script_Error(script, Text(0x1408a9530));
            if (object_wrapper != nullptr) Release(object_wrapper);
            if (target_wrapper != nullptr) Release(target_wrapper);
            return nullptr;
        }
        if (object_wrapper != nullptr) Release(object_wrapper);
    }
    if (Param_Count(params) > 1) {
        LuaVar* value = Param(params, 1);
        if (!Is_Argument(value, luascript::type_info::kLuaBool)) {
            Script_Error(script, Text(0x1408a9580));
            if (target_wrapper != nullptr) Release(target_wrapper);
            return nullptr;
        }
        Add_Ref(value);
        flag = static_cast<LuaBool*>(value)->Value;
        Release(value);
    }
    void* allocation = game_stl::Game_New(0x58);
    // The base constructor overwrites edx before reading it; its legacy
    // base_arg declaration does not denote a consumed argument here.
    auto* status = allocation != nullptr
        ? static_cast<LuaUserVar*>(Construct_ProduceForceBlockStatus(allocation, 0)) : nullptr;
    status->Pool_Index = 0x80b; // Original dereferences null on allocation failure.
    leaf::Set_Reference_Field_RZ(status, self);
    auto* owner = static_cast<ProducerOwnerFields*>(leaf::Get_Target_Child_Value_UB(force->Plan));
    void* production_system = owner->Producer->Production_System;
    if (planet == nullptr) {
        owner = static_cast<ProducerOwnerFields*>(leaf::Get_Target_Child_Value_UB(force->Plan));
        if (owner->Producer->Sub_Mode == 0) force->Plan->Goal->Potential_Plan->Test_Target_Contrast = false;
    }
    std::int32_t index = 0;
    if (static_cast<std::int32_t>(force->Requested_Types.size()) > 0) {
        do {
            std::int32_t* counts = force->Requested_Counts;
            auto* type = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(force->Requested_Types.First[index]));
            void* request = static_cast<void*>(leaf::Create_Build_Task_PN(production_system, type, planet, self, counts[index], flag));
            leaf::Append_Referenced_Object_UA(status, request);
            ++index;
        } while (index < static_cast<std::int32_t>(force->Requested_Types.size()));
    }
    LuaTable* result = Alloc_Lua_Table();
    Push(result, status);
    if (target_wrapper != nullptr) Release(target_wrapper);
    return result;
}

luascript::LuaTable* TaskForceClass_Remove_Opportunity_Fire_Event_Subscription(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408a9ec0), count);
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(0x1408a9f20));
        return nullptr;
    }
    Add_Ref(value);
    auto* name = static_cast<LuaString*>(value);
    std::int32_t type = -1;
    auto* converter = reinterpret_cast<game::EnumConversionClass<std::int32_t>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Hardpoint));
    if (!converter->String_To_Enum(&name->Value, &type)) {
        Script_Error(script, Text(0x1408a9f80), name->Value.c_str());
    } else if (static_cast<std::uint32_t>(type) - 5 > 5) {
        Script_Error(script, Text(0x1408a9fd0), name->Value.c_str());
    } else {
        auto& types = Fields(self)->Opportunity_Fire_Types;
        const auto size = types.size();
        for (std::uint32_t index = 0; index < size; ++index) {
            if (types.First[index] == type) {
                auto* destination = types.First + index;
                std::memmove(destination, destination + 1, static_cast<std::size_t>(types.Last - (destination + 1)) * sizeof(std::int32_t));
                --types.Last;
                Release(value);
                return nullptr;
            }
        }
        // The original warning says Add rather than Remove.
        Script_Message(script, "Add_Opportunity_Fire_Event_Subscription -- events are not being received for opportunity targets acquired by hard points of type %s.", name->Value.c_str());
    }
    Release(value);
    return nullptr;
}

luascript::LuaTable* TaskForceClass_Set_Targeting_Priorities(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, Text(0x1408a99a0), count);
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(0x1408a9a00));
        return nullptr;
    }
    Add_Ref(value);
    auto* name = static_cast<LuaString*>(value);
    void* priority = static_cast<void*>(leaf::Find_Uppercase_Name_UU(*&engine::ai::Targeting_Priority_Registry_Slot(), &name->Value));
    if (priority == nullptr) {
        Script_Error(script, Text(0x1408a9a50), name->Value.c_str());
    } else {
        std::uint64_t categories;
        TypeFields* type;
        if (Target_Filter(script, params, categories, type, 0x1408a9a90, 0x1408a9ae0)) {
            Apply_Targeting(Fields(self), categories, type, [priority](void* targeting) {
                statics::Set_Nested_Pointer<0xf0, 0x160>(static_cast<std::uint8_t*>(targeting), priority);
            });
        }
    }
    Release(value);
    return nullptr;
}

luascript::LuaTable* TaskForceClass_Set_Targeting_Stickiness_Time_Threshold(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, Text(0x1408a9b30), count);
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaNumber)) {
        // Original diagnostic says string although the type check is numeric.
        Script_Error(script, Text(0x1408a9ba0));
        return nullptr;
    }
    Add_Ref(value);
    std::uint64_t categories;
    TypeFields* type;
    if (Target_Filter(script, params, categories, type, 0x1408a9c00, 0x1408a9c60)) {
        Apply_Targeting(Fields(self), categories, type, [value](void* targeting) {
            Set_Float_158_Of_Sub_Entry(targeting, static_cast<float>(static_cast<LuaNumber*>(value)->Value));
        });
    }
    Release(value);
    return nullptr;
}

luascript::LuaTable* TaskForceClass_Test_Target_Contrast(game::TaskForceClass* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408a9880), count);
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x1408a98d0));
        return nullptr;
    }
    Add_Ref(value);
    PlanFields* plan = Fields(self)->Plan;
    if (plan == nullptr) Script_Message(script, "Test_Target_Contrast -- No Plan exists!");
    else if (plan->Goal == nullptr) Script_Message(script, "Test_Target_Contrast -- No Goal exists!");
    else if (plan->Goal->Potential_Plan == nullptr) Script_Message(script, "Test_Target_Contrast -- No Potential Plan exists!");
    else plan->Goal->Potential_Plan->Test_Target_Contrast = static_cast<LuaBool*>(value)->Value;
    Release(value);
    return nullptr;
}
} // namespace leaf

REIMPL_REPLACE(0x1405fdbd0, leaf::TaskForceClass_Set_As_Goal_System_Removable);
REIMPL_REPLACE(0x1405fdc80, leaf::TaskForceClass_Set_Plan_Result);
REIMPL_REPLACE(0x1405fe240, leaf::TaskForceClass_Produce_Force);
REIMPL_REPLACE(0x1405ff430, leaf::TaskForceClass_Remove_Opportunity_Fire_Event_Subscription);
REIMPL_REPLACE(0x140600060, leaf::TaskForceClass_Set_Targeting_Priorities);
REIMPL_REPLACE(0x1406003a0, leaf::TaskForceClass_Set_Targeting_Stickiness_Time_Threshold);
REIMPL_REPLACE(0x1406008f0, leaf::TaskForceClass_Test_Target_Contrast);
