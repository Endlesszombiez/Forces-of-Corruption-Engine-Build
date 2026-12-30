#include "game/simulation/random_state.hpp"
#include "game/application/development_session.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/lua/lua_bf/leaf_api_lua_bf.hpp"

#include <cstring>
#include "game/gameobject/game_object.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_acw/leaf_api_acw.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"

namespace leaf {
namespace {
using namespace luascript;

// TaskForceClass fields read by these ten bindings (0x1406e54d0..0x1406e8360).
struct ForceFields {
    std::uint8_t Padding00[0x78];
    game_stl::Vector<GameObjectWrapper*> Units;
    std::uint8_t Padding90[0x58];
    void* Definition;
    void* Plan;
};
static_assert(offsetof(ForceFields, Units) == 0x78);
static_assert(offsetof(ForceFields, Definition) == 0xe8);
static_assert(offsetof(ForceFields, Plan) == 0xf0);
// Task-force definition: the error messages read its name at +0x28.
struct ForceDefinition { std::uint8_t Padding00[0x28]; game_stl::String Name; };
static_assert(offsetof(ForceDefinition, Name) == 0x28);
// Plan and its owner, followed by Build/Get_Reserved_Build_Pads.
struct PlanFields {
    std::uint8_t Padding00[0x48];
    LuaScriptClass* Script;
    std::uint8_t Padding50[8];
    void* PlayerHolder;
    std::uint8_t Padding60[0x28];
    void* Owner;
};
static_assert(offsetof(PlanFields, Script) == 0x48);
static_assert(offsetof(PlanFields, PlayerHolder) == 0x58);
static_assert(offsetof(PlanFields, Owner) == 0x88);
struct PlayerHolderFields { std::uint8_t Padding00[0x28]; void* Player; };
static_assert(offsetof(PlayerHolderFields, Player) == 0x28);
struct PlanOwnerFields { std::uint8_t Padding00[0x68]; void* BuildManager; };
static_assert(offsetof(PlanOwnerFields, BuildManager) == 0x68);
struct PlayerFields { std::uint8_t Padding00[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerFields, Id) == 0x4c);
struct ModeFields { std::uint8_t Padding00[0x18]; void* ObjectManager; };
static_assert(offsetof(ModeFields, ObjectManager) == 0x18);
// Build pad reservations are pairs of an object and the requested type.
struct BuildPad { GameObjectClass* Object; void* Type; };
static_assert(offsetof(BuildPad, Object) == 0);
static_assert(offsetof(BuildPad, Type) == 8);
static_assert(sizeof(BuildPad) == 0x10);
// GameObjectTypeClass fields used by Build and Fire_Special_Weapon.
struct TypeFields {
    std::uint8_t Padding00[0x1e];
    bool SpaceSpecialWeapon;
    std::uint8_t Padding1F[0xd9];
    game_stl::String Name;
    std::uint8_t Padding118[0x1530];
    std::uint64_t Categories;
    std::uint8_t Padding1650[0x7a0];
    std::uint64_t WeaponTargetCategories;
};
static_assert(offsetof(TypeFields, SpaceSpecialWeapon) == 0x1e);
static_assert(offsetof(TypeFields, Name) == 0xf8);
static_assert(offsetof(TypeFields, Categories) == 0x1648);
static_assert(offsetof(TypeFields, WeaponTargetCategories) == 0x1df0);
// The one byte not separately named by game_object.hpp: Build tests +0x35b.
struct BuildObjectFields { std::uint8_t Padding00[0x35b]; std::uint8_t BuildPadIndex; };
static_assert(offsetof(BuildObjectFields, BuildPadIndex) == 0x35b);
// DynamicVectorClass-like query result from 0x1402a9ff0.
struct ObjectQueryFields {
    std::uint8_t Padding00[8];
    GameObjectClass** Objects;
    std::int32_t Count;
};
static_assert(offsetof(ObjectQueryFields, Objects) == 8);
static_assert(offsetof(ObjectQueryFields, Count) == 0x10);

const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
ForceFields* Force(LuaUserVar* self) { return reinterpret_cast<ForceFields*>(self); }
PlanFields* Plan(LuaUserVar* self) { return static_cast<PlanFields*>(Force(self)->Plan); }
const char* Force_Name(LuaUserVar* self) { return static_cast<ForceDefinition*>(Force(self)->Definition)->Name.c_str(); }
void* Player(LuaUserVar* self) {
    return static_cast<PlayerHolderFields*>(Plan(self)->PlayerHolder)->Player;
}
std::int32_t Player_Id(void* player) { return static_cast<PlayerFields*>(player)->Id; }
void* Build_Manager(LuaUserVar* self) { return static_cast<PlanOwnerFields*>(Plan(self)->Owner)->BuildManager; }
void* Object_Manager() { return reinterpret_cast<ModeFields*>(game::Active_Game_Mode())->ObjectManager; }
bool Kind(LuaVar* var, std::uintptr_t type) { return var != nullptr && Is_Kind_Of(var, type); }
template<class T> T* Argument(LuaTable* params, std::uint64_t i, std::uintptr_t type) {
    auto* var = Param(params, i);
    return Kind(var, type) ? static_cast<T*>(var) : nullptr;
}
void Release_If(LuaVar* var) { if (var != nullptr) Release(var); }
template<class T> game::EnumConversionClass<T>* Enum_Table(std::uintptr_t va) {
    if(va==0x140b310e8)return reinterpret_cast<game::EnumConversionClass<T>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Collision));
    return *reimpl::at<game::EnumConversionClass<T>*>(va);
}
game_stl::Vector<BuildPad>* Reserved_Pads(LuaUserVar* self, void* manager) {
    return static_cast<game_stl::Vector<BuildPad>*>(leaf::Collect_Matching_Pairs_TY(manager, Force(self)->Definition));
}
// Push permits null SmartPtrs here, unlike luascript::Push's non-null contract.
void Push_Nullable(LuaTable* table, LuaVar* var) {
    if (var != nullptr) { Push(table, var); return; }
    LuaVar* temporary = nullptr;
    if (table->Value.Last == table->Value.End) {
        Emplace_Reallocate(&table->Value, table->Value.Last, &temporary);
    } else {
        *table->Value.Last++ = nullptr;
    }
}
LuaVar* Movement_Status(LuaVar* raw) {
    LuaVar* result = nullptr;
    if (raw != nullptr) {
        Add_Ref(raw);
        if (Is_Kind_Of(raw, 0x140a44ad8)) { result = raw; Add_Ref(result); }
        Release(raw);
    }
    return result;
}
LuaTable* Movement_Result(LuaUserVar* self, LuaVar* status) {
    LuaTable* result = nullptr;
    if ((Flag_Check_Child_Record_Entry(status) & 0xff) == 0) result = Return_Variable(self, status);
    Release_If(status);
    return result;
}
TypeFields* Find_Type(LuaString* name) {
    return static_cast<TypeFields*>(Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(&name->Value)));
}
const char* Object_Type_Name(GameObjectClass* object) { return static_cast<TypeFields*>(object->Type)->Name.c_str(); }
}

LuaTable* SpaceTaskForceClass_Explore_Area(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 1) {
        Script_Error(script, Text(0x1408c35a0), Param_Count(params));
        return nullptr;
    }
    auto* target = Argument<AITargetLocationWrapper>(params, 0, luascript::type_info::kAITargetLocationWrapper);
    if (target == nullptr) {
        Script_Error(script, Text(0x1408c3600));
        return nullptr;
    }
    Add_Ref(target);
    LuaTable* result = nullptr;
    if (target->Target == nullptr) {
        Script_Error(script, Text(0x1408c3668));
    } else {
        void* memory = game_stl::Game_New(0x58);
        auto* status = memory != nullptr ? static_cast<LuaUserVar*>(Construct_ExploreAreaBlockStatus_Entry(memory)) : nullptr;
        status->Pool_Index = 0x82b;
        leaf::Initialize_Explore_Status_ACY(status, self, target->Target);
        result = Return_Variable(self, status);
    }
    Release(target);
    return result;
}
REIMPL_REPLACE(0x1406e66a0, leaf::SpaceTaskForceClass_Explore_Area);

LuaTable* SpaceTaskForceClass_Find_Closest_Enemy(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) > 1) {
        Script_Error(script, Text(0x1408c24b0), Param_Count(params));
        return nullptr;
    }
    *reimpl::at<std::uint64_t>(0x140a44a50) = ~std::uint64_t{0};
    if (Param_Count(params) == 1) {
        auto* category = Argument<LuaString>(params, 0, luascript::type_info::kLuaString);
        if (category == nullptr) { Script_Error(script, Text(0x1408c2500)); return nullptr; }
        Add_Ref(category);
        if (!game::Game_Object_Category_Types()->String_To_Enum(&category->Value, reimpl::at<std::uint64_t>(0x140a44a50))) {
            Script_Error(script, Text(0x1408c2548), category->Value.c_str());
            Release(category);
            return nullptr;
        }
        Release(category);
    }
    *reimpl::at<std::int32_t>(0x140a44a58) = Player_Id(Player(self));
    void* player = Player(self);
    float storage[3];
    const float* position = reinterpret_cast<game::TaskForceClass*>(self)->Get_Position(storage);
    using Filter = bool (*)(GameObjectClass*);
    auto* object = static_cast<GameObjectClass*>(leaf::Find_Closest_Filtered_Object_NT(Object_Manager(), position, static_cast<void*>(nullptr), std::int32_t{0x12}, std::int32_t{-1}, std::int32_t{-1}, Player_Id(player), reinterpret_cast<void*>(reimpl::original<Filter>(0x1406e65e0)), static_cast<GameObjectClass*>(nullptr)));
    if (object == nullptr) return nullptr;
    auto* wrapper = static_cast<GameObjectWrapper*>(leaf::Wrap_Game_Object_RP(object, script, true));
    if (wrapper == nullptr) return nullptr;
    auto* result = Alloc_Lua_Table();
    Push(result, wrapper);
    return result;
}
REIMPL_REPLACE(0x1406e68a0, leaf::SpaceTaskForceClass_Find_Closest_Enemy);

LuaTable* SpaceTaskForceClass_Get_Distance(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 1) { Script_Error(script, Text(0x1408c27c0), Param_Count(params)); return nullptr; }
    float target[3];
    if ((static_cast<std::uint32_t>(leaf::Resolve_Wrapper_Position_PU(Param(params, 0), target, static_cast<float*>(nullptr))) & 0xff) == 0) {
        Script_Error(script, Text(0x1408c2810));
        return nullptr;
    }
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    float storage[3];
    const float* position = reinterpret_cast<game::TaskForceClass*>(self)->Get_Position(storage);
    const float x = position[0] - target[0], y = position[1] - target[1], z = position[2] - target[2];
    const float distance = foundation::Square_Root((x * x + y * y) + z * z);
    engine::lua::Initialize_Number_Header(number);
    number->RefCount = 0;
    number->Value = static_cast<double>(distance);
    auto* result = Alloc_Lua_Table();
    Push(result, number);
    return result;
}
REIMPL_REPLACE(0x1406e6f80, leaf::SpaceTaskForceClass_Get_Distance);

LuaTable* SpaceTaskForceClass_Get_Reserved_Build_Pads(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    void* manager = Build_Manager(self);
    if (manager == nullptr) return nullptr;
    auto* pads = Reserved_Pads(self, manager);
    auto* table = Alloc_Lua_Table();
    if (table != nullptr) Add_Ref(table);
    for (std::uint32_t i = 0; i < pads->size(); ++i) {
        auto* object = pads->First[i].Object;
        auto* script = Plan(self)->Script;
        auto* wrapper = static_cast<GameObjectWrapper*>(leaf::Wrap_Game_Object_RP(object, script, true));
        Push_Nullable(table, wrapper);
    }
    LuaTable* result = nullptr;
    if (table != nullptr) {
        result = Alloc_Lua_Table();
        Push(result, table);
        Release(table);
    }
    return result;
}
REIMPL_REPLACE(0x1406e7120, leaf::SpaceTaskForceClass_Get_Reserved_Build_Pads);

LuaTable* SpaceTaskForceClass_Prepare_Ambush(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 4) { Script_Error(script, "Prepare_Ambush -- Invalid number of parameters.  Expected 4, got %d.", Param_Count(params)); return nullptr; }
    auto* target = Argument<AITargetLocationWrapper>(params, 0, luascript::type_info::kAITargetLocationWrapper);
    if (target != nullptr) Add_Ref(target);
    auto* wrapper = Argument<GameObjectWrapper>(params, 0, luascript::type_info::kGameObjectWrapper);
    if (wrapper != nullptr) Add_Ref(wrapper);
    LuaTable* result = nullptr;
    // Explicit cleanup mirrors the SmartPtr destruction order: object, then AI target.
    auto finish = [&]() { Release_If(wrapper); Release_If(target); return result; };
    if (target == nullptr && wrapper == nullptr) {
        Script_Error(script, "Prepare_Ambush -- Invalid type for parameter 1.  Expected game object (or AI target representing one."); return finish();
    }
    if ((target != nullptr && target->Target == nullptr) || (wrapper != nullptr && wrapper->Object == nullptr)) {
        Script_Error(script, "Prepare_Ambush -- Target object is already dead."); return finish();
    }
    GameObjectClass* object = nullptr;
    if (target != nullptr) {
        if (target->Target->Get_Target_Object() == nullptr) {
            game_stl::String name;
            const auto* text = target->Target->Get_Name(&name);
            Script_Error(script, "Prepare_Ambush -- Target %s is invalid: AI targets must represent game objects", text->c_str());
            game_stl::Tidy(&name);
            return finish();
        }
        object = target->Target->Get_Target_Object();
    } else if (wrapper != nullptr) object = wrapper->Object;
    auto* direction = Argument<LuaString>(params, 1, luascript::type_info::kLuaString);
    if (direction == nullptr) { Script_Error(script, "Prepare_Ambush -- Parameter 2 is not a valid string"); return finish(); }
    Add_Ref(direction);
    std::int32_t side;
    if (foundation::Compare_Case_Insensitive(direction->Value.c_str(), "left") == 0) side = 1;
    else if (foundation::Compare_Case_Insensitive(direction->Value.c_str(), "right") == 0) side = 2;
    else if (foundation::Compare_Case_Insensitive(direction->Value.c_str(), "front") == 0) side = 0;
    else if (foundation::Compare_Case_Insensitive(direction->Value.c_str(), "back") == 0) side = 3;
    else {
        Script_Error(script, "Prepare_Ambush -- Unrecognized direction %s.", direction->Value.c_str());
        Release(direction); return finish();
    }
    auto* distance = Argument<LuaNumber>(params, 2, luascript::type_info::kLuaNumber);
    if (distance != nullptr) Add_Ref(distance);
    // comisd 0, value; jae rejects zero/negative but allows unordered (NaN).
    if (distance == nullptr || distance->Value <= 0.0) {
        Script_Error(script, "Prepare_Ambush -- Parameter 3 is not a positive number.");
        Release_If(distance); Release(direction); return finish();
    }
    const float distance_value = static_cast<float>(distance->Value);
    auto* angle = Argument<LuaNumber>(params, 3, luascript::type_info::kLuaNumber);
    if (angle == nullptr) {
        Script_Error(script, "Prepare_Ambush -- Parameter 4 is not a valid number.");
        Release(distance); Release(direction); return finish();
    }
    Add_Ref(angle);
    const float angle_value = static_cast<float>(angle->Value);
    void* memory = game_stl::Game_New(0x70);
    auto* raw = memory != nullptr ? static_cast<LuaUserVar*>(Construct_Space_Ambush_Status_CY(memory)) : nullptr;
    raw->Pool_Index = 0x81d;
    Add_Ref(raw);
    LuaVar* status = nullptr;
    if (Is_Kind_Of(raw, 0x140a44ae8)) { status = raw; Add_Ref(status); }
    Release(raw);
    leaf::Initialize_Space_Ambush_ACY(status, self, object, side, distance_value, angle_value);
    result = Return_Variable(self, status);
    Release_If(status);
    Release(angle); Release(distance); Release(direction);
    return finish();
}
REIMPL_REPLACE(0x1406e7e00, leaf::SpaceTaskForceClass_Prepare_Ambush);

LuaTable* SpaceTaskForceClass_Attack_Target(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count == 0 || count > 5) { Script_Error(script, Text(0x1408c1f60), Force_Name(self)); return nullptr; }
    auto* target = Argument<AITargetLocationWrapper>(params, 0, luascript::type_info::kAITargetLocationWrapper);
    auto* object = Argument<GameObjectWrapper>(params, 0, luascript::type_info::kGameObjectWrapper);
    if (target == nullptr && object == nullptr) { Script_Error(script, Text(0x1408c1fb0), Force_Name(self)); return nullptr; }
    if ((target != nullptr && target->Target == nullptr) || (object != nullptr && object->Object == nullptr)) return nullptr;
    std::uint32_t index = 1;
    std::int32_t hardpoint = -1;
    std::uint32_t avoidance = 0x3f;
    bool repeat = false;
    float distance = 1.0e18f; // .rdata 0x140800804
    if (Param_Count(params) > 1) {
        auto* text = Argument<LuaString>(params, 1, luascript::type_info::kLuaString);
        if (text != nullptr) {
            if (!reinterpret_cast<game::EnumConversionClass<std::int32_t>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Hardpoint))->String_To_Enum(&text->Value, &hardpoint)) {
                if (text->Value.Size == 6 && std::memcmp(text->Value.c_str(), "Random", 6) == 0) {
                    hardpoint = foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, 13);
                    if (hardpoint == 13) hardpoint = -1;
                } else if (Param_Count(params) == 2) {
                    if (!Enum_Table<std::uint32_t>(0x140b310e8)->String_To_Enum(&text->Value, &avoidance)) {
                        Script_Error(script, Text(0x1408c20b0), text->Value.c_str()); return nullptr;
                    }
                    avoidance = ~avoidance;
                } else { Script_Error(script, Text(0x1408c2110), text->Value.c_str()); return nullptr; }
            }
            index = 2;
        } else if (Param_Count(params) != 2 && Param_Count(params) != 3) {
            Script_Error(script, Text(0x1408c2010), Param_Count(params)); return nullptr;
        }
    }
    if (index < Param_Count(params)) {
        auto* value = Argument<LuaBool>(params, index, luascript::type_info::kLuaBool);
        if (value != nullptr) {
            Add_Ref(value); repeat = value->Value; ++index;
            if (hardpoint == -1) Script_Message(script, "SpaceTaskForceClass::Attack_Target -- repeat parameter is specified but the taskforce is not attacking a hard point.  That's kind of pointless.");
            Release(value);
        }
    }
    if (index < Param_Count(params)) {
        auto* value = Argument<LuaNumber>(params, index, luascript::type_info::kLuaNumber);
        if (value != nullptr) { Add_Ref(value); distance = static_cast<float>(value->Value); ++index; Release(value); }
    }
    if (index < Param_Count(params)) {
        auto* value = Argument<LuaString>(params, index, luascript::type_info::kLuaString);
        if (value == nullptr) { Script_Error(script, Text(0x1408c21f0), index + 1); return nullptr; }
        Add_Ref(value);
        if (!Enum_Table<std::uint32_t>(0x140b310e8)->String_To_Enum(&value->Value, &avoidance)) {
            Script_Error(script, Text(0x1408c2240), value->Value.c_str()); Release(value); return nullptr;
        }
        avoidance = ~avoidance; Release(value);
    }
    auto* raw = static_cast<LuaVar*>(statics::Allocate_Construct_With_Field<0x80, 0x140738870, 0x20>(0x817));
    auto* status = Movement_Status(raw);
    if (target != nullptr) {
        leaf::Initialize_Target_Movement_ACW(status, self, target, true, repeat, hardpoint, distance, std::int32_t{0}, avoidance);
    } else {
        leaf::Initialize_Space_Target_ACY(status, self, object->Object, true, repeat, hardpoint, distance, std::int32_t{0}, avoidance);
    }
    return Movement_Result(self, status);
}
REIMPL_REPLACE(0x1406e54d0, leaf::SpaceTaskForceClass_Attack_Target);

LuaTable* SpaceTaskForceClass_Guard_Target(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) == 0) { Script_Error(script, "SpaceTaskForceClass::Guard_Target -- No destination set for TaskForce %s", Force_Name(self)); return nullptr; }
    auto* target = Argument<AITargetLocationWrapper>(params, 0, luascript::type_info::kAITargetLocationWrapper);
    auto* object = Argument<GameObjectWrapper>(params, 0, luascript::type_info::kGameObjectWrapper);
    auto* position = Argument<PositionWrapper>(params, 0, luascript::type_info::kPositionWrapper);
    if (position != nullptr) Add_Ref(position);
    LuaTable* result = nullptr;
    auto finish = [&]() { Release_If(position); return result; };
    auto* other = Argument<LuaUserVar>(params, 0, luascript::type_info::kTaskForceClass);
    if (other != nullptr) {
        const auto count = static_cast<std::int32_t>(Force(other)->Units.size());
        if (count == 0) { Script_Message(script, "SpaceaskForceClass::Guard_Target -- target taskforce is empty.  Cannot guard."); return finish(); }
        const auto index = foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, count - 1);
        LuaVar* temporary;
        auto** found = static_cast<GameObjectWrapper**>(Get_Entry_To_Out_Then_Slot0_Entry(other, &temporary, index));
        object = *found;
        Release_If(temporary);
    }
    if (!target && !object && engine::development::Background() &&
        engine::development::Environment("EAW_FORK_SCOUT_ROUNDTRIP")=="1") {
        auto* arg = Param(params, 0);
        auto* pointer = Argument<LuaPointer>(params, 0, luascript::type_info::kLuaPointer);
        std::fprintf(stderr, "Fork guard destination: force=%.96s missing=%u null_pointer=%u task=%u position=%u\n",
                     Force_Name(self), unsigned(!arg), unsigned(pointer && !pointer->Value),
                     unsigned(other != nullptr), unsigned(position != nullptr));
    }
    // A PositionWrapper alone still fails this check in the original.
    if (target == nullptr && object == nullptr) { Script_Error(script, "SpaceTaskForceClass::Guard_Target -- Parameter 1 is not a valid destination for TaskForce %s", Force_Name(self)); return finish(); }
    if ((target != nullptr && target->Target == nullptr) || (object != nullptr && object->Object == nullptr)) return finish();
    float distance = 1.0e18f; // .rdata 0x140800804
    if (Param_Count(params) > 1) {
        auto* number = Argument<LuaNumber>(params, 1, luascript::type_info::kLuaNumber);
        if (number == nullptr) { Script_Error(script, "SpaceTaskForceClass::Guard_Target -- parameter 2 is not a valid number."); return finish(); }
        Add_Ref(number); distance = static_cast<float>(number->Value); Release(number);
    }
    std::uint32_t avoidance = 0x3f;
    if (Param_Count(params) == 3) {
        auto* value = Argument<LuaString>(params, 2, luascript::type_info::kLuaString);
        if (value == nullptr) { Script_Error(script, "SpaceTaskForceClass::Guard_Target -- invalid type for parameter 3.  Expected string."); return finish(); }
        Add_Ref(value);
        if (!Enum_Table<std::uint32_t>(0x140b310e8)->String_To_Enum(&value->Value, &avoidance)) {
            Script_Error(script, "SpaceTaskForceClass::Guard_Target -- unknown space collision type %s for avoidance parameter.", value->Value.c_str()); Release(value); return finish();
        }
        avoidance = ~avoidance; Release(value);
    }
    void* memory = game_stl::Game_New(0x80);
    auto* raw = memory != nullptr ? static_cast<LuaUserVar*>(Construct_SpaceMovementBlockStatus_Entry(memory)) : nullptr;
    raw->Pool_Index = 0x817;
    auto* status = Movement_Status(raw);
    if (target != nullptr) leaf::Initialize_Target_Movement_ACW(status, self, target, false, false, 0xffffffffu, distance, std::int32_t{2}, avoidance);
    else if (position != nullptr) leaf::Initialize_Space_Position_ACY(status, self, &position->X, distance, std::int32_t{2}, avoidance);
    // The object path ignores the parsed avoidance mask.
    else leaf::Initialize_Space_Target_ACY(status, self, object->Object, false, false, 0xffffffffu, distance, std::int32_t{2}, std::uint32_t{0x3f});
    result = Movement_Result(self, status);
    return finish();
}
REIMPL_REPLACE(0x1406e72c0, leaf::SpaceTaskForceClass_Guard_Target);

LuaTable* SpaceTaskForceClass_Fire_Special_Weapon(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 2) { Script_Error(script, Text(0x1408c28d0), Param_Count(params)); return nullptr; }
    auto* name = Argument<LuaString>(params, 0, luascript::type_info::kLuaString);
    if (name == nullptr) { Script_Error(script, Text(0x1408c2930)); return nullptr; }
    Add_Ref(name);
    LuaTable* result = nullptr;
    auto finish = [&]() { Release(name); return result; };
    auto* type = Find_Type(name);
    if (type == nullptr || !type->SpaceSpecialWeapon) {
        Script_Error(script, Text(0x1408c2990), name->Value.c_str()); return finish();
    }
    auto* target = Argument<AITargetLocationWrapper>(params, 1, luascript::type_info::kAITargetLocationWrapper);
    auto* wrapper = Argument<GameObjectWrapper>(params, 1, luascript::type_info::kGameObjectWrapper);
    if (!(target != nullptr && target->Target != nullptr && target->Target->Get_Target_Object() != nullptr) &&
        !(wrapper != nullptr && wrapper->Object != nullptr)) {
        Script_Error(script, Text(0x1408c29e0)); return finish();
    }
    auto* mode = static_cast<game::GameModeClass*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 2));
    if (mode != nullptr) {
        void* record = mode->Get_Player_Record(Player_Id(Player(self)));
        if (record != nullptr && !Singleton_Gate_Check_Entry(record)) {
            Script_Message(script, "Fire_Special_Weapon -- special weapons not available.  Purchase a special weapon upgrade to enable.");
            result = Return_Variable(self, New_Bool(false)); return finish();
        }
    }
    auto* target_object = target != nullptr ? target->Target->Get_Target_Object() : wrapper->Object;
    auto* target_type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(target_object));
    if ((type->WeaponTargetCategories & target_type->Categories) != 0) {
        for (std::uint32_t i = 0; i < Force(self)->Units.size(); ++i) {
            auto* unit = Force(self)->Units.First[i]->Object;
            if (static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(unit)) != type) continue;
            unit = Force(self)->Units.First[i]->Object;
            void* weapon = unit->Get_Interface(0x2f);
            if (weapon == nullptr) continue;
            // comiss; jae accepts ordered >= 1 only (NaN takes the next unit).
            if (!(Ratio_Of_Object_Target_158_Entry(weapon, unit) >= 1.0f)) continue;
            if (!static_cast<bool>(leaf::Toggle_Weapon_Activation_YA(weapon, unit))) {
                Script_Error(script, Text(0x1408c2a30), type->Name.c_str()); return finish();
            }
            if (!static_cast<bool>(leaf::Fire_Weapon_At_Object_AAD(weapon, unit, target_object))) {
                Script_Error(script, Text(0x1408c2aa0), type->Name.c_str()); return finish();
            }
            float origin[3] = {};
            auto* objects = static_cast<ObjectQueryFields*>(leaf::Filter_Objects_KX(Object_Manager(), std::int32_t{0x67}, unit->OwnerIndex, std::int32_t{-1}, origin, 0.0f, std::int32_t{0x7fffffff}, std::int32_t{-1}));
            if (objects != nullptr) {
                for (std::int32_t j = 0; j < objects->Count; ++j) {
                    auto* object = objects->Objects[j];
                    if (object != nullptr) leaf::Destroy_Object_ZI(object, true);
                }
            }
            auto* script_for_wrapper = Plan(self)->Script;
            auto* result_wrapper = static_cast<GameObjectWrapper*>(leaf::Wrap_Game_Object_RP(unit, script_for_wrapper, true));
            result = Return_Variable(self, result_wrapper); return finish();
        }
    }
    result = Return_Variable(self, New_Bool(false));
    return finish();
}
REIMPL_REPLACE(0x1406e6ad0, leaf::SpaceTaskForceClass_Fire_Special_Weapon);

LuaTable* SpaceTaskForceClass_Build(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) - 1 > 1) { Script_Error(script, Text(0x1408c3280), Param_Count(params)); return nullptr; }
    auto* name = Argument<LuaString>(params, 0, luascript::type_info::kLuaString);
    if (name == nullptr) { Script_Error(script, Text(0x1408c32e0)); return nullptr; }
    Add_Ref(name);
    LuaTable* result = nullptr;
    auto finish = [&]() { Release(name); return result; };
    auto* type = Find_Type(name);
    if (type == nullptr) { Script_Error(script, Text(0x1408c3330), name->Value.c_str()); return finish(); }
    void* manager = Build_Manager(self);
    if (manager == nullptr) return finish();
    if (Reserved_Pads(self, manager)->size() == 0) {
        Script_Error(script, Text(0x1408c3370), Force_Name(self)); return finish();
    }
    GameObjectClass* pad;
    if (Param_Count(params) == 2) {
        auto* wrapper = Argument<GameObjectWrapper>(params, 1, luascript::type_info::kGameObjectWrapper);
        if (wrapper != nullptr) Add_Ref(wrapper);
        auto* target = Argument<AITargetLocationWrapper>(params, 1, luascript::type_info::kAITargetLocationWrapper);
        if (target != nullptr) Add_Ref(target);
        auto release_location = [&]() { Release_If(target); Release_If(wrapper); };
        if (wrapper == nullptr && target == nullptr) {
            Script_Error(script, Text(0x1408c33d0)); release_location(); return finish();
        }
        if ((wrapper != nullptr && wrapper->Object == nullptr) || (target != nullptr && target->Target == nullptr)) {
            Script_Error(script, Text(0x1408c3430)); release_location(); return finish();
        }
        pad = wrapper != nullptr ? wrapper->Object : target->Target->Get_Target_Object();
        if (pad == nullptr) {
            game_stl::String name_of_target;
            const auto* text = target->Target->Get_Name(&name_of_target);
            Script_Error(script, Text(0x1408c3470), text->c_str());
            game_stl::Tidy(&name_of_target);
            release_location(); return finish();
        }
        if (reinterpret_cast<BuildObjectFields*>(pad)->BuildPadIndex == 0xff) {
            Script_Error(script, Text(0x1408c34d0), Object_Type_Name(pad));
            release_location(); return finish();
        }
        release_location();
    } else {
        pad = Reserved_Pads(self, manager)->First[0].Object;
    }
    void* builder = pad->Get_Interface(0x29);
    if (builder == nullptr) return finish();
    if (!Child_Id_Lookup_Then_Flag_Clear(pad, Player(self), 0)) {
        Script_Message(script, "SpaceTaskForceClass::Build -- unable to build %s at %s: location is no longer friendly.", type->Name.c_str(), Object_Type_Name(pad)); return finish();
    }
    if (!static_cast<bool>(leaf::Can_Issue_Build_Request_WC(builder, pad))) {
        Script_Message(script, "SpaceTaskForceClass::Build -- unable to build %s at %s: game rules prevent building.  Pad may be occupied or enemies may be too close.", type->Name.c_str(), Object_Type_Name(pad)); return finish();
    }
    if (!Record150_Level_Le_Global_Level_Entry(builder, pad)) {
        Script_Message(script, "SpaceTaskForceClass::Build -- unable to build %s at %s: cooldown active because previous building was destroyed too recently.", type->Name.c_str(), Object_Type_Name(pad)); return finish();
    }
    if (!static_cast<bool>(leaf::Remove_Task_And_Charge_Budget_RN(manager, type, pad))) {
        Script_Error(script, Text(0x1408c3530), type->Name.c_str(), Object_Type_Name(pad)); return finish();
    }
    auto* status = static_cast<LuaVar*>(Factory_TacticalBuildBlockStatus_Entry(0x81e));
    Attach_New_GameObject_List_Entry(status, self);
    Connect_Item_To_Holder_40_Entry(status, pad);
    void* player = Player(self);
    leaf::Issue_Tactical_Build_AAA(builder, pad, type, Player_Id(player));
    if (statics::Field_Of_Field_Or_Null<0x150, 8>(builder, reinterpret_cast<const std::uint8_t*>(pad)) == nullptr) {
        void* generator = statics::Signal_Generator();
        leaf::Dispatch_Optional_Signal_UB(generator, static_cast<SignalGeneratorClass*>(pad), std::int32_t{0x22}, std::uintptr_t{0});
        const float cost = static_cast<float>(Int32_9F8_Or_9FC_Entry(type));
        void* refund_player = Player(self);
        leaf::Player_Add_Credits_NF(refund_player, cost, false);
        Script_Error(script, Text(0x1408c31e0), type->Name.c_str(), Object_Type_Name(pad));
    }
    result = Return_Variable(self, status);
    return finish();
}
REIMPL_REPLACE(0x1406e5c50, leaf::SpaceTaskForceClass_Build);

LuaTable* SpaceTaskForceClass_Build_All(LuaUserVar* self, LuaScriptClass* script, LuaTable*) {
    void* manager = Build_Manager(self);
    if (manager == nullptr) return nullptr;
    auto* pads = Reserved_Pads(self, manager);
    if (pads->size() == 0) { Script_Message(script, "Build_All -- nothing to build!"); return nullptr; }
    auto* status = static_cast<LuaVar*>(Factory_TacticalBuildBlockStatus_Entry(0x81e));
    Attach_New_GameObject_List_Entry(status, self);
    for (std::uint32_t i = 0; i < pads->size(); ++i) {
        auto* pad = pads->First[i].Object;
        void* builder = pad->Get_Interface(0x29);
        if (builder == nullptr) continue;
        void* player = Player(self);
        pad = pads->First[i].Object;
        const bool friendly = Child_Id_Lookup_Then_Flag_Clear(pad, player, 0);
        pad = pads->First[i].Object;
        if (!friendly) {
            Script_Message(script, "SpaceTaskForceClass::Build -- unable to build %s at %s: location is no longer friendly.", static_cast<TypeFields*>(pads->First[i].Type)->Name.c_str(), Object_Type_Name(pad)); continue;
        }
        const bool allowed = static_cast<bool>(leaf::Can_Issue_Build_Request_WC(builder, pad));
        pad = pads->First[i].Object;
        if (!allowed) {
            Script_Message(script, "SpaceTaskForceClass::Build -- unable to build %s at %s: game rules prevent building.  Pad may be occupied or enemies may be too close.", static_cast<TypeFields*>(pads->First[i].Type)->Name.c_str(), Object_Type_Name(pad)); continue;
        }
        const bool cooled_down = Record150_Level_Le_Global_Level_Entry(builder, pad);
        pad = pads->First[i].Object;
        if (!cooled_down) {
            Script_Message(script, "SpaceTaskForceClass::Build -- unable to build %s at %s: cooldown active because previous building was destroyed too recently.", static_cast<TypeFields*>(pads->First[i].Type)->Name.c_str(), Object_Type_Name(pad)); continue;
        }
        // Build_All ignores this call's boolean result, unlike Build.
        static_cast<bool>(leaf::Remove_Task_And_Charge_Budget_RN(manager, pads->First[i].Type, pad));
        Connect_Item_To_Holder_40_Entry(status, pads->First[i].Object);
        player = Player(self);
        leaf::Issue_Tactical_Build_AAA(builder, pads->First[i].Object, pads->First[i].Type, Player_Id(player));
        pad = pads->First[i].Object;
        if (statics::Field_Of_Field_Or_Null<0x150, 8>(builder, reinterpret_cast<const std::uint8_t*>(pad)) == nullptr) {
            pad = pads->First[i].Object;
            auto* signal = pad != nullptr ? static_cast<SignalGeneratorClass*>(pad) : nullptr;
            void* generator = statics::Signal_Generator();
            leaf::Dispatch_Optional_Signal_UB(generator, signal, std::int32_t{0x22}, std::uintptr_t{0});
            const float cost = static_cast<float>(Int32_9F8_Or_9FC_Entry(pads->First[i].Type));
            player = Player(self);
            leaf::Player_Add_Credits_NF(player, cost, false);
            pad = pads->First[i].Object;
            Script_Error(script, Text(0x1408c31e0), static_cast<TypeFields*>(pads->First[i].Type)->Name.c_str(), Object_Type_Name(pad));
        }
    }
    if (status == nullptr) return nullptr;
    auto* result = Alloc_Lua_Table();
    Push(result, status);
    return result;
}
REIMPL_REPLACE(0x1406e6240, leaf::SpaceTaskForceClass_Build_All);

} // namespace leaf
