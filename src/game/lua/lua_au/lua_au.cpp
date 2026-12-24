#include "game/lua/script/hint_objects.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/string_case.hpp"
// Retry group lua_au: script commands recovered against the original x64 instructions.
#include "game/lua/lua_au/leaf_api_lua_au.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/modes/mode_vectors.hpp"
#include <algorithm>
#include <vector>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"

// These recovered definitions have external linkage but no shared header declaration.
namespace leaf {
void* Construct_Unit_Movement_Block_Status(void* self); // leaf_au, 0x1406ad850
void Clear_Record_44_By_Key(void* self, std::uint32_t key); // leaf_gc, 0x140612cb0
}
namespace leaf_f {
void Log_Masked_Formatted(std::uint32_t mask, const char* format, ...); // 0x14027d370
}

namespace leaf {
namespace {
using namespace luascript;
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is(LuaVar* var, std::uintptr_t type) { return var && Is_Kind_Of(var, type); }

// GameObjectClass byte-sized interface indices, read by the assigned commands.
struct ObjectInterfaceFields {
    std::uint8_t Padding000[0x333];
    std::uint8_t Locomotor_Index;
    std::uint8_t Padding334[2];
    std::uint8_t Fleet_Index;
    std::uint8_t Transport_Index;
    std::uint8_t Padding338[0x10];
    std::uint8_t Team_Index;
};
static_assert(offsetof(ObjectInterfaceFields, Locomotor_Index) == 0x333);
static_assert(offsetof(ObjectInterfaceFields, Fleet_Index) == 0x336);
static_assert(offsetof(ObjectInterfaceFields, Transport_Index) == 0x337);
static_assert(offsetof(ObjectInterfaceFields, Team_Index) == 0x348);
const ObjectInterfaceFields* Interfaces(const GameObjectClass* object) {
    return reinterpret_cast<const ObjectInterfaceFields*>(object);
}
// FlagshipDataPackClass: contained-object count loaded at 0x14057832a.
struct FlagshipFields { std::uint8_t Padding00[0x28]; std::int32_t Contained_Count; };
static_assert(offsetof(FlagshipFields, Contained_Count) == 0x28);
// Type name used in Attack_Target/Cancel_Ability diagnostics.
struct ObjectTypeFields { std::uint8_t Padding00[0xf8]; game_stl::String Name; };
static_assert(offsetof(ObjectTypeFields, Name) == 0xf8);
const char* Type_Name(void* type) { return static_cast<ObjectTypeFields*>(type)->Name.c_str(); }
// GameObjectClass: byte store at 0x14057ab9f, within Unknown3C8.
struct CinematicFields { std::uint8_t Padding000[0x3c9]; std::uint8_t In_End_Cinematic; };
static_assert(offsetof(CinematicFields, In_End_Cinematic) == 0x3c9);
// Movement group and last order: Has_Active_Orders reads +0x240 and +0x48.
struct MovementGroupFields { std::uint8_t Padding000[0x240]; bool Has_Orders; };
static_assert(offsetof(MovementGroupFields, Has_Orders) == 0x240);
struct OrderFields { std::uint8_t Padding00[0x48]; std::uint32_t Flags; };
static_assert(offsetof(OrderFields, Flags) == 0x48);
// Wrapper-cache map node: 0x1405795f9 / 0x140579608.
struct WrapperNode { std::uint8_t Padding00[0x20]; GameObjectWrapper* Wrapper; };
static_assert(offsetof(WrapperNode, Wrapper) == 0x20);
// Mode object: manager at +0x18, story-event dispatcher embedded at +0xa0.
struct ModeFields {
    std::uint8_t Padding00[0x18];
    void* Object_Manager;
    std::uint8_t Padding20[0x80];
    std::uint8_t Story_Dispatcher[1];
};
static_assert(offsetof(ModeFields, Object_Manager) == 0x18);
static_assert(offsetof(ModeFields, Story_Dispatcher) == 0xa0);
// BudgetWrapper -> owner (+0x28) -> budget (+0x88) -> records (+0x90).
struct BudgetRecordsFields { std::uint8_t Padding000[0x190]; std::uint8_t Categories[1]; };
static_assert(offsetof(BudgetRecordsFields, Categories) == 0x190);
struct BudgetFields { std::uint8_t Padding00[0x90]; BudgetRecordsFields* Records; };
static_assert(offsetof(BudgetFields, Records) == 0x90);
struct BudgetOwnerFields { std::uint8_t Padding00[0x88]; BudgetFields* Budget; };
static_assert(offsetof(BudgetOwnerFields, Budget) == 0x88);
struct BudgetWrapperFields { std::uint8_t Padding00[0x28]; BudgetOwnerFields* Owner; };
static_assert(offsetof(BudgetWrapperFields, Owner) == 0x28);
LuaTable* Single_Result(LuaVar* var) {
    LuaTable* result = Alloc_Lua_Table();
    Push(result, var);
    return result;
}
} // namespace

LuaTable* GameObjectWrapper_Get_Contained_Object_Count(GameObjectWrapper* self, LuaScriptClass*, LuaTable*) {
    auto* object = self->Object;
    if (!object) return nullptr;
    float count = 0.0f;
    if (object->FlagshipData) {
        count = static_cast<float>(reinterpret_cast<FlagshipFields*>(object->FlagshipData)->Contained_Count);
    } else if (Interfaces(object)->Transport_Index != 0xff) {
        void* behavior = object->Get_Interface(5);
        if (!behavior) return nullptr;
        count = static_cast<float>(tiny::Get_Dword_Through_Second<0xc8, 0x18>(behavior, self->Object));
    } else if (Interfaces(object)->Fleet_Index != 0xff) {
        void* behavior = object->Get_Interface(4);
        if (!behavior) return nullptr;
        count = static_cast<float>(tiny::Get_Dword_Through_Second<0xc0, 0x18>(behavior, self->Object));
    } else if (Interfaces(object)->Team_Index != 0xff) {
        void* behavior = object->Get_Interface(0x16);
        if (!behavior) return nullptr;
        count = static_cast<float>(collision::Interface_Member_Count(behavior));
    }
    LuaNumber* number = New_Number(static_cast<double>(count));
    return number ? Single_Result(number) : nullptr;
}

LuaTable* GameObjectWrapper_Get_Parent_Object(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (!self->Object || !self->Object->Unknown2B0) return nullptr;
    GameObjectClass* parent = self->Object->Unknown2B0;
    auto* wrapper=static_cast<GameObjectWrapper*>(engine::lua::Wrap_Game_Object(parent,script,1));
    return Single_Result(wrapper);
}

LuaTable* GameObjectWrapper_Has_Active_Orders(GameObjectWrapper* self, LuaScriptClass*, LuaTable*) {
    if (!self->Object) return nullptr;
    if (Find_Attached_Target_BQ(self->Object, nullptr)) {
        auto* value = New_Bool(true);
        return value ? Single_Result(value) : nullptr;
    }
    if (Interfaces(self->Object)->Locomotor_Index == 0xff) return Return_Variable(self, New_Bool(false));
    auto* locomotor = static_cast<game::LocomotorInterface*>(self->Object->Get_Interface(1));
    if (!locomotor) return nullptr;
    void* system = game::Active_Game_Mode()->Get_Movement_Coordinator_System();
    if (!system) return nullptr;
    void* group = statics::Field_Of_Field_Or_Null<0xa8, 0x1f0>(system, reinterpret_cast<const std::uint8_t*>(self->Object));
    if (!group || !static_cast<MovementGroupFields*>(group)->Has_Orders) return Return_Variable(self, New_Bool(true));
    auto* order = static_cast<OrderFields*>(foundation::Last_Movement_Command(static_cast<std::uint8_t*>(group)));
    if (order->Flags & 0x10) return Return_Variable(self, New_Bool(false));
    // Allocation precedes both locomotor calls; failure must bypass them.
    auto* value = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
    if (value) {
        value->Value = !locomotor->VTable->Unknown_Slot_42(locomotor) || locomotor->VTable->Unknown_Slot_56(locomotor, 0);
        value->RefCount = 0;
        engine::lua::Initialize_Bool_Header(value);
    }
    return Return_Variable(self, value);
}

LuaTable* GameObjectWrapper_In_End_Cinematic(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!params || Param_Count(params) == 0) {
        Script_Error(script, Text(0x1408a0f90));
        return nullptr;
    }
    auto* var = Param(params, 0);
    auto* value = Is(var, luascript::type_info::kLuaBool) ? static_cast<LuaBool*>(var) : nullptr;
    if (value) Add_Ref(value);
    if (self->Object) {
        // Preserve the original null+0x10 read when the parameter is not a bool.
        const auto raw = reinterpret_cast<const volatile LuaBool*>(value);
        reinterpret_cast<CinematicFields*>(self->Object)->In_End_Cinematic = *reinterpret_cast<const volatile std::uint8_t*>(&raw->Value);
    } else Script_Error(script, Text(0x1408a0fe8));
    if (value) Release(value);
    return nullptr;
}

LuaTable* LuaStoryEventClass_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count == 0 || count > 2) {
        Script_Error(script, Text(0x1408b8e80), count);
        return nullptr;
    }
    auto* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(0x1408b8ec8));
        return nullptr;
    }
    Add_Ref(var);
    GameObjectClass* object = nullptr;
    bool post = true;
    if (Param_Count(params) == 2) {
        auto* argument = Param(params, 1);
        if (!Is(argument, luascript::type_info::kGameObjectWrapper)) {
            Script_Error(script, Text(0x1408b8f10));
            post = false;
        } else {
            Add_Ref(argument);
            object = static_cast<GameObjectWrapper*>(argument)->Object;
            Release(argument);
        }
    }
    if (post) {
        auto* mode = reinterpret_cast<ModeFields*>(game::Active_Game_Mode());
        leaf::Dispatch_Or_Queue_Story_Event_TY(mode->Story_Dispatcher, std::int32_t{0x23}, reinterpret_cast<void *>(std::uint32_t{0}), &static_cast<LuaString*>(var)->Value, object);
    }
    Release(var);
    return nullptr;
}

LuaTable* LuaFindMarkerCommandClass_Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* mode = game::Active_Game_Mode();
    if (!mode || !mode->Is_Tactical()) {
        Script_Error_VR(script, "LuaFindMarkerCommandClass -- Command only valid in a tactical game.");
        return nullptr;
    }
    if (!params || Param_Count(params) == 0) {
        Script_Error_VR(script, "LuaFindMarkerCommandClass -- Invalid number of parameters.");
        return nullptr;
    }
    auto* var = Param(params, 0);
    auto* type = Is(var, luascript::type_info::kGameObjectTypeWrapper) ? static_cast<GameObjectTypeWrapper*>(var) : nullptr;
    if (type) Add_Ref(type);
    return engine::lua::With_Reference(type,[&]()->LuaTable* {
    var = Param(params, 0);
    auto* name = Is(var, luascript::type_info::kLuaString) ? static_cast<LuaString*>(var) : nullptr;
    if (name) Add_Ref(name);
    return engine::lua::With_Reference(name,[&]()->LuaTable* {
    LuaTable* result = nullptr;
    if (!type && !name) Script_Error_VR(script, "LuaFindMarkerCommandClass -- Expected type or name for parameter 1");
    else {
        void* resolved = type ? type->Type : nullptr;
        if (name) resolved = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(&name->Value));
        if (!resolved) Script_Error_VR(script, "LuaFindMarkerCommandClass -- Unable to resolve type name");
        else {
            LuaString* filter = nullptr;
            if (Param_Count(params) > 1) {
                var = Param(params, 1);
                if (Is(var, luascript::type_info::kLuaString)) {
                    filter = static_cast<LuaString*>(var);
                    Add_Ref(filter);
                }
            }
            return engine::lua::With_Reference(filter,[&]()->LuaTable* {
                if (game::Active_Game_Mode() != mode) return nullptr;
                auto* manager = reinterpret_cast<ModeFields*>(mode)->Object_Manager;
                const char* text = filter && filter->Value.Size ? filter->Value.c_str() : nullptr;
                engine::lua::Visit_Hints(manager, text, [&](GameObjectClass* object) {
                    if (GameObject_Get_Effective_Type_OV(object) != resolved) return true;
                    auto* wrapper = static_cast<LuaVar*>(Wrap_Game_Object_RP(object, script, true));
                    if (wrapper) Add_Ref(wrapper);
                    result = engine::lua::With_Reference(wrapper, [&]{ return Return_Variable(self, wrapper); });
                    return false;
                });
                return result;
            });
        }
    }
    return result;
    });
    });
}

LuaTable* BudgetWrapper_Flush_Category(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408bf020), count);
        return nullptr;
    }
    auto* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(0x1408bf080));
        return nullptr;
    }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    std::int32_t category;
    if (!game::AI_Goal_Category_Types()->String_To_Enum(&name->Value, &category)) {
        Script_Error(script, Text(0x1408bf0d0), name->Value.c_str());
    } else {
        auto* wrapper = reinterpret_cast<BudgetWrapperFields*>(self);
        Clear_Record_44_By_Key(wrapper->Owner->Budget->Records->Categories, static_cast<std::uint32_t>(category));
    }
    Release(var);
    return nullptr;
}

namespace {
// SetUnitAbilityModeEventClass: base at +0, embedded DynamicVector<int> at +0x30;
// 0x140574942 constructs it, 0x1405749a2 destroys that member.
struct AbilityEvent {
    void* VTable;
    std::uint8_t Padding08[0x28];
    foundation::AnyDynamicVector Objects;
    std::uint8_t Remaining[0x270 - 0x30 - sizeof(foundation::AnyDynamicVector)];
};
static_assert(offsetof(AbilityEvent, VTable) == 0);
static_assert(offsetof(AbilityEvent, Objects) == 0x30);
static_assert(sizeof(AbilityEvent) == 0x270);
// MovementCoordinator destination descriptor assembled at 0x14057387d..8df.
struct AttackDestination {
    std::uint64_t Zero00;
    std::uint64_t Zero08;
    std::uint64_t Zero10;
    float X, Y, Z;
    std::int32_t Kind;
    GameObjectClass* Target;
    std::uint64_t Zero30, Zero38, Zero40;
    std::uint32_t Zero48, Flags4C, Zero50;
    float Unset54;
    std::uint32_t Zero58, Zero5C, Flags60;
};
static_assert(offsetof(AttackDestination, Zero00) == 0);
static_assert(offsetof(AttackDestination, Zero08) == 8);
static_assert(offsetof(AttackDestination, Zero10) == 0x10);
static_assert(offsetof(AttackDestination, X) == 0x18);
static_assert(offsetof(AttackDestination, Y) == 0x1c);
static_assert(offsetof(AttackDestination, Z) == 0x20);
static_assert(offsetof(AttackDestination, Kind) == 0x24);
static_assert(offsetof(AttackDestination, Target) == 0x28);
static_assert(offsetof(AttackDestination, Zero30) == 0x30);
static_assert(offsetof(AttackDestination, Zero38) == 0x38);
static_assert(offsetof(AttackDestination, Zero40) == 0x40);
static_assert(offsetof(AttackDestination, Zero48) == 0x48);
static_assert(offsetof(AttackDestination, Flags4C) == 0x4c);
static_assert(offsetof(AttackDestination, Zero50) == 0x50);
static_assert(offsetof(AttackDestination, Unset54) == 0x54);
static_assert(offsetof(AttackDestination, Zero58) == 0x58);
static_assert(offsetof(AttackDestination, Zero5C) == 0x5c);
static_assert(offsetof(AttackDestination, Flags60) == 0x60);
static_assert(sizeof(AttackDestination) == 0x68);
void Signal_Attack(GameObjectClass* object) {
    void* manager = statics::Signal_Generator();
    leaf::Dispatch_Optional_Signal_UB(manager, static_cast<SignalGeneratorClass*>(object), std::int32_t{0xb}, std::uint32_t{0});
}
} // namespace

LuaTable* GameObjectWrapper_Cancel_Ability(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    const auto count = Param_Count(params);
    if (count != 1) {
        // The original diagnostic says two even though the test requires one.
        Script_Error(script, "Cancel_Ability expected one argument, received %d", count);
        return nullptr;
    }
    auto* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaString)) {
        Script_Error(script, "Cancel_Ability requires a string");
        return nullptr;
    }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    std::int32_t ability = 0;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, "Cancel_Ability received unknown ability %s", name->Value.c_str());
    } else if (!static_cast<bool>(leaf::Has_Unit_Ability_VO(self->Object, ability))) {
        Script_Message(script, "Cancel_Ability could not find %s ability %s", Type_Name(self->Object->Type), name->Value.c_str());
    } else {
        GameObjectClass* object = self->Object;
        DynamicVectorClass<GameObjectClass*> one{};
        engine::modes::Install_Vector_Table(&one,engine::modes::Vector_Kind::Object_Pointers);
        one.Vector = &object;
        one.ActiveCount = one.VectorMax = 1;
        AbilityEvent event;
        Construct_SetUnitAbilityModeEvent_Entry(&event, 0);
        const float position[3] = {0.0f, 0.0f, 0.0f};
        Initialize_Object_Command_BU(&event, &one, static_cast<std::uint32_t>(ability),
                                     static_cast<std::uint32_t>(self->Object->OwnerIndex), position, 1, 0x3fffff);
        leaf::Dispatch_Unit_Ability_Event_ZM(&event);
        engine::modes::Destroy_Indices(&event.Objects);
    }
    Release(var);
    return nullptr;
}

LuaTable* GameObjectWrapper_Attack_Target(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error(script, "Attack_Target requires a tactical game");
        return nullptr;
    }
    auto count = Param_Count(params);
    if (count == 0) {
        Script_Error(script, "Attack_Target needs a destination, received %d arguments", count);
        return nullptr;
    }
    if (!self->Object) return nullptr;
    if (static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(self->Object))) {
        void* type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Message(script, "Attack_Target cannot interrupt orders for %s", Type_Name(type));
        return nullptr;
    }
    auto* var = Param(params, 0);
    auto* units = Is(var, luascript::type_info::kLuaTable) ? static_cast<LuaTable*>(var) : nullptr;
    if (units) Add_Ref(units);
    // Every exit after acquiring units releases it, including the team-interface failure.
    auto finish = [&units](LuaTable* result) {
        if (units) Release(units);
        return result;
    };
    const std::uint32_t destination_index = units ? 1u : 0u;
    count = Param_Count(params);
    if (static_cast<std::int32_t>(count) <= static_cast<std::int32_t>(destination_index)) {
        Script_Error(script, "Attack_Target needs %d arguments, received %d", destination_index + 1, count);
        return finish(nullptr);
    }
    var = Param(params, destination_index);
    auto* target_location = Is(var, luascript::type_info::kAITargetLocationWrapper) ? static_cast<AITargetLocationWrapper*>(var) : nullptr;
    var = Param(params, destination_index);
    auto* target_wrapper = Is(var, luascript::type_info::kGameObjectWrapper) ? static_cast<GameObjectWrapper*>(var) : nullptr;
    if (!target_location && !target_wrapper) {
        void* type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Error(script, "Attack_Target received an invalid destination for %s", Type_Name(type));
        return finish(nullptr);
    }
    if ((target_location && !target_location->Target) || (target_wrapper && !target_wrapper->Object)) {
        Script_Error(script, "Attack_Target destination no longer exists");
        return finish(nullptr);
    }
    if (!units) {
        units = Alloc_Lua_Table();
        if (units) Add_Ref(units);
        Push(units, self);
    }
    GameObjectClass* target = target_location ? target_location->Target->Get_Target_Object() : target_wrapper->Object;
    if (!target) {
        Script_Error(script, "Attack_Target requires a target object");
        return finish(nullptr);
    }
    void* system = game::Active_Game_Mode()->Get_Movement_Coordinator_System();
    if (!system) {
        Script_Error(script, "Attack_Target cannot find the movement system");
        return finish(nullptr);
    }
    auto* coordinator = static_cast<game::MovementCoordinatorClass*>(leaf::Create_Movement_Coordinator_UA(system));
    if (!coordinator) {
        Script_Error(script, "Attack_Target could not allocate a movement coordinator");
        return finish(nullptr);
    }
    // The units table retains the wrappers for this call. Nested script calls
    // need their own sorted sequence while commands are being dispatched.
    std::vector<GameObjectWrapper*> sorted;
    sorted.reserve(Param_Count(units));
    for (std::uint32_t i = 0; i < Param_Count(units); ++i) {
        var = Param(units, i);
        if (!Is(var, luascript::type_info::kGameObjectWrapper)) {
            Script_Message(script, "Attack_Target ignored invalid unit at index %d", i);
            continue;
        }
        Add_Ref(var);
        auto* wrapper = static_cast<GameObjectWrapper*>(var);
        if (wrapper->Object) {
            sorted.push_back(wrapper);
            leaf_f::Log_Masked_Formatted(8, "Attack_Target added object %d", wrapper->Object->Unknown50);
        }
        Release(var);
    }
    std::stable_sort(sorted.begin(), sorted.end(), [](const auto* left, const auto* right) {
        return left->Object->Unknown50 < right->Object->Unknown50;
    });
    LuaTable* accepted = Alloc_Lua_Table();
    for (auto* wrapper : sorted) {
        if (!wrapper || !wrapper->Object) continue;
        GameObjectClass* object = wrapper->Object;
        leaf::Prepare_Movement_ZL(object);
        const auto can_attack = static_cast<std::uint8_t>(leaf::Dispatch_Attack_WB(object, target, std::uint32_t{0},
                                                        true, std::uint32_t{0}, std::uint32_t{0xffffffffu}, false));
        if (can_attack != 1) {
            Script_Message(script, "Attack_Target could not order %s to attack %s", Type_Name(object->Type), Type_Name(target->Type));
            continue;
        }
        if (static_cast<bool>(leaf::Can_Move_Object_PU(system, object))) {
            leaf::Remove_Object_From_Coordinators_NM(system, object);
            Signal_Attack(object);
            coordinator->Add_Object(object, false);
            Push(accepted, wrapper);
        } else if (Interfaces(object)->Team_Index != 0xff) {
            void* team = object->Get_Interface(0x16);
            if (!team) return finish(nullptr);
            Signal_Attack(object);
            Push(accepted, wrapper);
            for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                if (member) {
                    leaf::Remove_Object_From_Coordinators_NM(system, member);
                    Signal_Attack(member);
                    coordinator->Add_Object(member, false);
                }
            }
        } else {
            Script_Message(script, "Attack_Target could not move %s", Type_Name(object->Type));
        }
    }
    auto* status = static_cast<LuaUserVar*>(game_stl::Game_New(0x60));
    if (status) status = static_cast<LuaUserVar*>(Construct_Unit_Movement_Block_Status(status));
    // The original writes this field even on allocation failure.
    status->Pool_Index = 0x824;
    leaf::Subscribe_Force_Objects_QT(status, self, accepted, target);
    AttackDestination destination{};
    destination.X = destination.Y = destination.Z = 1e18f; // .rdata bits 0x5d5e0b6b
    destination.Kind = 3;
    destination.Target = target;
    destination.Flags4C = 0x3f;
    destination.Unset54 = 1e18f;
    destination.Flags60 = 0x1000001;
    leaf::Set_Movement_Destination_ZL(coordinator, &destination);
    LuaTable* result = Single_Result(status);
    return finish(result);
}

} // namespace leaf

REIMPL_REPLACE(0x1405730f0, leaf::GameObjectWrapper_Attack_Target);
REIMPL_REPLACE(0x1405745c0, leaf::GameObjectWrapper_Cancel_Ability);
REIMPL_REPLACE(0x140578300, leaf::GameObjectWrapper_Get_Contained_Object_Count);
REIMPL_REPLACE(0x140579570, leaf::GameObjectWrapper_Get_Parent_Object);
REIMPL_REPLACE(0x140579f10, leaf::GameObjectWrapper_Has_Active_Orders);
REIMPL_REPLACE(0x14057ab30, leaf::GameObjectWrapper_In_End_Cinematic);
REIMPL_REPLACE(0x14069e040, leaf::LuaStoryEventClass_Function_Call);
REIMPL_REPLACE(0x1406a2ab0, leaf::LuaFindMarkerCommandClass_Function_Call);
REIMPL_REPLACE(0x1406bce70, leaf::BudgetWrapper_Flush_Category);
