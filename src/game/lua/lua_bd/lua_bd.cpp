#include "game/lua/script/invasion_status.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/signals/runtime.hpp"
// Task force script commands; layouts are taken from the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/lua/lua_bd/leaf_api_lua_bd.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/modes/mode_vectors.hpp"
#include <vector>
#include "game/lua/fleet_event.hpp"
#include <intrin.h>
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"

namespace leaf {
namespace {
using namespace luascript;

// TaskForceClass / GalacticTaskForceClass: member/type lists and definition,
// execution context and fleet wrapper, used by 0x1406ce600..0x1406d029d.
struct TaskForceFields {
    std::uint8_t Padding00[0x60];
    game_stl::Vector<LuaVar*> Types;
    game_stl::Vector<GameObjectWrapper*> Units;
    game_stl::Vector<std::int32_t> Definition_Indices;
    std::uint8_t PaddingA8[0xe8 - 0xa8];
    void* Definition;
    void* Context;
    std::uint8_t PaddingF8[0x120 - 0xf8];
    GameObjectWrapper* Fleet;
};
static_assert(offsetof(TaskForceFields, Types) == 0x60);
static_assert(offsetof(TaskForceFields, Units) == 0x78);
static_assert(offsetof(TaskForceFields, Definition_Indices) == 0x90);
static_assert(offsetof(TaskForceFields, Definition) == 0xe8);
static_assert(offsetof(TaskForceFields, Context) == 0xf0);
static_assert(offsetof(TaskForceFields, Fleet) == 0x120);

// TaskForceDefinitionClass name at +0x28 (all diagnostics in this group).
struct DefinitionFields {
    std::uint8_t Padding00[0x28];
    game_stl::String Name;
};
static_assert(offsetof(DefinitionFields, Name) == 0x28);
// GameObjectTypeClass name used by Invade, Launch_Units and Build.
struct TypeNameFields {
    std::uint8_t Padding00[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(TypeNameFields, Name) == 0xf8);
// Behavior interfaces returned by GameObjectClass::Get_Interface have their
// owning game object at +0x28, as read immediately after Get_Interface(4).
struct InterfaceFields {
    std::uint8_t Padding00[0x28];
    GameObjectClass* Object;
};
static_assert(offsetof(InterfaceFields, Object) == 0x28);
// PlayerClass ID, as read after 0x1405f7020 / Find_Owner_By_Index.
struct PlayerFields {
    std::uint8_t Padding00[0x4c];
    std::int32_t ID;
};
static_assert(offsetof(PlayerFields, ID) == 0x4c);
// GameObjectClass's byte interface indices not named individually in its header.
struct ObjectIndexFields {
    std::uint8_t Padding00[0x335];
    std::uint8_t Planet_Index;
    std::uint8_t Fleet_Index;
    std::uint8_t Transport_Index;
    std::uint8_t Padding338[0x35b - 0x338];
    std::uint8_t Build_Pad_Index;
};
static_assert(offsetof(ObjectIndexFields, Planet_Index) == 0x335);
static_assert(offsetof(ObjectIndexFields, Fleet_Index) == 0x336);
static_assert(offsetof(ObjectIndexFields, Transport_Index) == 0x337);
static_assert(offsetof(ObjectIndexFields, Build_Pad_Index) == 0x35b);
// Inlined SpaceConflictBlockStatus / BombingBlockStatus construction.
struct BlockFields : LuaUserVar {
    void* Reference;
    void* Listener;
    std::uint64_t Target;
    std::uint64_t State;
    std::uint32_t Player_ID;
};
static_assert(offsetof(BlockFields, Reference) == 0x28);
static_assert(offsetof(BlockFields, Listener) == 0x30);
static_assert(offsetof(BlockFields, Target) == 0x38);
static_assert(offsetof(BlockFields, State) == 0x40);
static_assert(offsetof(BlockFields, Player_ID) == 0x48);

TaskForceFields* Fields(LuaUserVar* self) { return reinterpret_cast<TaskForceFields*>(self); }
const char* Force_Name(TaskForceFields* self) { return static_cast<DefinitionFields*>(self->Definition)->Name.c_str(); }
const char* Type_Name(void* type) { return static_cast<TypeNameFields*>(type)->Name.c_str(); }
GameObjectClass* Object(GameObjectWrapper* wrapper) {
    return reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(wrapper));
}
GameObjectClass* Interface_Object(void* interface_ptr) { return static_cast<InterfaceFields*>(interface_ptr)->Object; }
void* Player(TaskForceFields* force) {
    // The tiny forwarder calls the recovered +0x28 getter with the +0x58 wrapper.
    struct ContextPlayerFields { std::uint8_t Padding00[0x58]; void* Wrapper; };
    static_assert(offsetof(ContextPlayerFields, Wrapper) == 0x58);
    return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(static_cast<ContextPlayerFields*>(force->Context)->Wrapper));
}
std::int32_t Player_ID(TaskForceFields* force) { return static_cast<PlayerFields*>(Player(force))->ID; }
bool Is(LuaVar* var, std::uintptr_t type) { return var && Is_Kind_Of(var, type); }
template<class T> T* As(LuaVar* var, std::uintptr_t type) { return Is(var, type) ? static_cast<T*>(var) : nullptr; }
bool Missing_Fleet(TaskForceFields* force) {
    return !force->Fleet || !Object(force->Fleet) || (Object(force->Fleet)->Flags3A0 & 2) || force->Units.size() == 0;
}
GameObjectClass* Orbit(void* fleet_interface) {
    return reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Through_Second<0xc0, 0x40>(fleet_interface, Interface_Object(fleet_interface)));
}
std::uint32_t Fleet_Count(void* fleet_interface, GameObjectClass* fleet) {
    return tiny::Get_Dword_Through_Second<0xc0, 0x18>(fleet_interface, fleet);
}
GameObjectClass* Fleet_Unit(void* fleet_interface, GameObjectClass* fleet, std::uint32_t index) {
    return static_cast<GameObjectClass*>(leaf_h::Holder_Pointer_At_Or_Null(fleet_interface, reinterpret_cast<leaf_h::PointerHolderOwner*>(fleet), index));
}
void Copy_Position(float* out, const float* in) { out[0] = in[0]; out[1] = in[1]; out[2] = in[2]; }
void Object_Position(float* out, GameObjectClass* object) {
    out[0] = object->PositionX; out[1] = object->PositionY; out[2] = object->PositionZ;
}
LuaUserVar* New_Land_Status() {
    void* memory = game_stl::Game_New(0x90);
    auto* result = memory ? static_cast<LuaUserVar*>(Construct_LandMovementBlockStatus_Entry(memory)) : nullptr;
    return result;
}
// The factory at 0x1406eacb0 is registered as this shared template. Using
// the exported constructor also avoids forwarding to a registered address.
LuaUserVar* Land_Status_Factory() {
    auto* result = New_Land_Status();
    if (result) result->Pool_Index = 0x819;
    return result;
}
}

LuaTable* GalacticTaskForceClass_Force_Test_Space_Conflict(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* force = Fields(self);
    if (!force->Fleet || !Object(force->Fleet)) return nullptr;
    auto* fleet = Object(force->Fleet);
    auto* planet = fleet->Unknown2B0;
    if (!planet || reinterpret_cast<ObjectIndexFields*>(planet)->Planet_Index == 0xff) return nullptr;
    void* fleet_interface = fleet->Get_Interface(4);
    if (!fleet_interface) return nullptr;
    leaf::Detach_Fleet_At_Planet_ZE(fleet_interface, Interface_Object(fleet_interface), planet);
    if (!static_cast<bool>(leaf::Attach_Fleet_To_Planet_XL(fleet_interface, Interface_Object(fleet_interface), planet, std::int32_t{-2}, false))) return nullptr;
    void* locomotor = fleet->Get_Interface(1);
    if (!locomotor) return nullptr;
    leaf::Prepare_Nearby_Fleet_Conflict_YY(locomotor, fleet, planet);
    leaf::Initiate_Space_Conflict_YE(fleet->Mode, planet, fleet->OwnerIndex, std::int32_t{-1}, static_cast<const char*>(nullptr), false);
    auto* status = static_cast<BlockFields*>(game_stl::Game_New(0x48));
    if (status) {
        Construct_Blocking_Status(status);
        status->Target = 0;
        reimpl::use_original_vtable(status, 0x14089a6d8);
        status->Listener = reimpl::at<void>(0x14089a788);
        *reinterpret_cast<std::uint8_t*>(&status->State) = 0;
    }
    // As in the original, allocation failure still reaches this store.
    status->Pool_Index = 0x827;
    Change_Target_And_Register_Signal_CP(status, self, static_cast<SignalGeneratorClass*>(planet), 0x12);
    return Return_Variable(self, status);
}
REIMPL_REPLACE(0x1406cd440, leaf::GalacticTaskForceClass_Force_Test_Space_Conflict);

LuaTable* GalacticTaskForceClass_Is_Raid_Capable(LuaUserVar* self, LuaScriptClass*, LuaTable*) {
    auto* force = Fields(self);
    if (force->Fleet && Object(force->Fleet)) {
        void* fleet_interface = Object(force->Fleet)->Get_Interface(4);
        if (fleet_interface) {
            auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
            if (result) {
                const auto value = static_cast<std::uint8_t>(leaf::Selection_Matches_Masks_OW(fleet_interface, Interface_Object(fleet_interface)));
                *reinterpret_cast<std::uint8_t*>(&result->Value) = value;
                engine::lua::Initialize_Bool_Header(result);
                result->RefCount = 0;
            }
            return Return_Variable(self, result);
        }
    }
    auto* result = New_Bool(false);
    if (!result) return nullptr;
    auto* table = Alloc_Lua_Table();
    Push(table, result);
    return table;
}
REIMPL_REPLACE(0x1406ceaa0, leaf::GalacticTaskForceClass_Is_Raid_Capable);

LuaTable* GalacticTaskForceClass_Invade(LuaUserVar* self, LuaScriptClass* script, LuaTable*) {
    auto* force = Fields(self);
    if (Missing_Fleet(force)) {
        Script_Message(script, "GalacticTaskForceClass::Invade -- No units in TaskForce %s, or no FleetObject", Force_Name(force));
        return nullptr;
    }
    void* fleet_interface = Object(force->Fleet)->Get_Interface(4);
    auto* planet = Orbit(fleet_interface);
    if (!planet) {
        Script_Error(script, "GalacticTaskForceClass::Invade -- taskforce is not in orbit at a planet");
        return nullptr;
    }
    if (!(Flag_B9_Or_Linked_2C8_Entry(planet->Type, planet) & 0xff)) {
        Script_Message(script, "GalacticTaskForceClass::Invade -- surface of %s is not accessible", Type_Name(planet->Type));
        return nullptr;
    }
    // The invasion queue copies the IDs synchronously. Own the temporary
    // storage here and expose only its live elements to the mode.
    std::vector<std::int32_t> ids;
    auto* fleet = Object(force->Fleet);
    const auto count = Fleet_Count(fleet_interface, fleet);
    for (std::uint32_t index = 0; index < count; ++index) {
        auto* unit = Fleet_Unit(fleet_interface, fleet, index);
        if (reinterpret_cast<ObjectIndexFields*>(unit)->Transport_Index != 0xff)
            ids.push_back(unit->Unknown50);
    }
    if (ids.empty()) {
        Script_Message(script, "GalacticTaskForceClass::Invade -- No transports in Taskforce %s.", Force_Name(force));
        return nullptr;
    }
    DynamicVectorClass<std::int32_t> transports{};
    engine::modes::Install_Vector_Table(&transports, engine::modes::Vector_Kind::Indices);
    transports.Vector = ids.data();
    transports.ActiveCount = transports.VectorMax = static_cast<int>(ids.size());
    auto* player = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), fleet->OwnerIndex));
    leaf::Initiate_Land_Invasion_ZO(planet->Mode, planet->Unknown50, &transports, player->ID, -1, nullptr, false);
    auto* status = static_cast<LuaUserVar*>(engine::lua::New_Invasion_Status(0x80a));
    leaf::Attach_Three_Signals_RJ(status, self, planet);
    if (engine::development::Background() && engine::development::Environment("EAW_FORK_REPLACE_WING") == "1") {
        std::fprintf(stderr, "Fork AI invasion: player=%d planet=%u transports=%zu status=%u\n",
                     player->ID, unsigned(planet->Unknown50), ids.size(), unsigned(status->Pool_Index));
        std::fflush(stderr);
    }
    return Return_Variable(self, status);
}
REIMPL_REPLACE(0x1406ce600, leaf::GalacticTaskForceClass_Invade);

namespace {
LuaUserVar* New_Land_Units_Status() {
    void* memory = game_stl::Game_New(0x60);
    auto* status = memory ? static_cast<LuaUserVar*>(Construct_LandUnitsBlockStatus(memory, 0)) : nullptr;
    if (status) status->Pool_Index = 0x80c;
    return status;
}
}

LuaTable* GalacticTaskForceClass_Land_Units(LuaUserVar* self, LuaScriptClass* script, LuaTable*) {
    auto* force = Fields(self);
    if (Missing_Fleet(force)) {
        Script_Message(script, "Land_Units cannot land task force %s without a live fleet and units.", Force_Name(force));
        if (engine::development::Background() && engine::development::Environment("EAW_FORK_HAVEN") == "outpost") {
            std::fprintf(stderr, "Fork AI landing rejected: missing fleet or units force=%s\n", Force_Name(force));
            std::fflush(stderr);
        }
        return nullptr;
    }
    auto* fleet = Object(force->Fleet);
    void* fleet_interface = fleet->Get_Interface(4);
    auto* planet = fleet_interface && fleet->FleetData ? Orbit(fleet_interface) : nullptr;
    auto* status = New_Land_Units_Status();
    if (!status) return nullptr;
    Change_Completion_Reference_CP(status, self, force->Fleet);
    if (!planet || !(Flag_B9_Or_Linked_2C8_Entry(planet->Type, planet) & 0xff)) return Return_Variable(self, status);
    void* planet_interface = planet->Get_Interface(3);
    if (!planet_interface) return Return_Variable(self, status);
    std::int32_t index = static_cast<std::int32_t>(Fleet_Count(fleet_interface, fleet));
    while (--index >= 0) {
        // Removing the last company can retire the fleet during dispatch.
        if (Missing_Fleet(force) || Object(force->Fleet) != fleet || !fleet->FleetData) break;
        if (Count_Entries_Without_Flag2_Entry(planet_interface, planet) >= *engine::config::Game_Constants_Field<std::int32_t,0x10c8>()) break;
        auto* unit = Fleet_Unit(fleet_interface, fleet, static_cast<std::uint32_t>(index));
        if (!unit) continue;
        if (!Sub_Query_Greater_Than_Zero_Entry(unit, reinterpret_cast<std::uintptr_t>(planet)) && reinterpret_cast<ObjectIndexFields*>(unit)->Transport_Index == 0xff) continue;
        if (unit->Unknown2B0 == planet) continue;
        if (reinterpret_cast<ObjectIndexFields*>(unit)->Transport_Index == 0xff) {
            Check_Target_100_Key_Entry(unit, reinterpret_cast<std::uint64_t>(planet));
            continue;
        }
        if (!Child_Id_Lookup_Then_Flag_Clear(planet, Player(force), 1)) {
            auto* objects = gameobject::Get_Transport_Objects(unit);
            for (std::int32_t n = 0; n < objects->ActiveCount; ++n) {
                if (Sub_Query_Greater_Than_Zero_Entry(objects->Vector[n], reinterpret_cast<std::uintptr_t>(planet))) {
                    Check_Target_100_Key_Entry(objects->Vector[n], reinterpret_cast<std::uint64_t>(planet));
                    break;
                }
            }
            if (!force->Fleet) break;
            continue;
        }
        // Signal 8 is synchronous and only removes the ID from this status.
        // Neither success nor rejection leaves a future completion to await.
        events::Try_Land_From_Fleet(planet->Unknown50, fleet->Unknown50, unit->Unknown50, Player_ID(force));
    }
    return Return_Variable(self, status);
}
REIMPL_REPLACE(0x1406cec80, leaf::GalacticTaskForceClass_Land_Units);

LuaTable* GalacticTaskForceClass_Launch_Units(LuaUserVar* self, LuaScriptClass* script, LuaTable*) {
    auto* force = Fields(self);
    auto* status = New_Land_Units_Status();
    // Launch inlines the factory and always stores the pool index, even on OOM.
    status->Pool_Index = 0x80c;
    Add_Ref(status);
    Change_Completion_Reference_CP(status, self, nullptr);
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(force->Units.size()); ++index) {
        auto* wrapper = force->Units.First[index];
        if (!Object(wrapper)->Get_Interface(5)) continue;
        auto* planet = Object(wrapper)->Unknown2B0;
        if (!planet || !planet->Get_Interface(3)) continue;
        void* planet_interface = planet->Get_Interface(3);
        if (First_Eligible_Team_Object_Is_Hostile_CC(planet_interface, planet)) {
            const char* force_name = Force_Name(force);
            const char* planet_name = Type_Name(planet->Type);
            Script_Message(script, "Launch_Units found hostile units on %s while launching task force %s.", planet_name, force_name);
            Release(status);
            return nullptr;
        }
        Register_Object_Completion_CP(status, Object(wrapper), 0);
        const auto planet_id = planet->Unknown50;
        const auto unit_id = Object(wrapper)->Unknown50;
        const auto player = Player_ID(force);
        engine::lua::Execute_Fleet_Event(planet_id, planet_id, unit_id, 4, player);
        engine::lua::Execute_Fleet_Event(planet_id, 0x3fffff, unit_id, 0, player);
    }
    auto* table = Alloc_Lua_Table();
    Push(table, status);
    Release(status);
    return table;
}
REIMPL_REPLACE(0x1406cf070, leaf::GalacticTaskForceClass_Launch_Units);

namespace {
// AI execution context (+0xf0) -> plan definition (+0x60) and budget (+0x88).
struct ContextFields {
    std::uint8_t Padding00[0x60];
    void* Plan;
    std::uint8_t Padding68[0x20];
    void* Budget;
};
static_assert(offsetof(ContextFields, Plan) == 0x60);
static_assert(offsetof(ContextFields, Budget) == 0x88);
struct PlanFields {
    std::uint8_t Padding00[0xb4];
    bool Percentage_Units;
};
static_assert(offsetof(PlanFields, Percentage_Units) == 0xb4);
// Type eligibility checks made while totaling the taskforce definition.
struct RefitTypeFields {
    std::uint8_t Padding00[0x13];
    bool Flag13;
    bool Flag14;
    std::uint8_t Padding15[0x960 - 0x15];
    std::int32_t Value960;
};
static_assert(offsetof(RefitTypeFields, Flag13) == 0x13);
static_assert(offsetof(RefitTypeFields, Flag14) == 0x14);
static_assert(offsetof(RefitTypeFields, Value960) == 0x960);
// MSVC TLS epoch read by this function's two original local-static guards.
struct ThreadEpochFields {
    std::uint8_t Padding00[0xd4];
    std::int32_t Epoch;
};
static_assert(offsetof(ThreadEpochFields, Epoch) == 0xd4);
void Init_Refit_Vector(ThreadEpochFields* tls, std::uintptr_t guard_va, std::uintptr_t destructor_va) {
    auto* guard = reimpl::at<std::int32_t>(guard_va);
    if (*guard > tls->Epoch) {
        reimpl::call<void>(0x14076a054, guard);
        if (*guard == -1) {
            reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor_va));
            reimpl::call<void>(0x140769ff4, guard);
        }
    }
}
void Reset_Refit_Vector(game_stl::Vector<std::int32_t>* vector, TaskForceFields* force) {
    const std::int32_t zero = 0;
    if (vector->size() != 0) vector->Last = vector->First;
    const auto count = statics::Vector_Size<0x10, 3>(static_cast<const std::uint8_t*>(force->Definition));
    const auto desired = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count)));
    const auto current = vector->size();
    if (desired < current) vector->Last = vector->First + desired;
    else if (current < desired) {
        if (static_cast<std::uint64_t>(vector->End - vector->First) < desired) {
            leaf::Grow_Dword_Vector_TB(vector, desired, &zero);
        } else {
            foundation::Fill_Bytes( vector->Last, 0, (desired - current) * 4);
            vector->Last += desired - current;
        }
    }
}
}

LuaTable* GalacticTaskForceClass_Refit_To_Definition(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Fields(self);
    auto* context = static_cast<ContextFields*>(force->Context);
    if (!static_cast<PlanFields*>(context->Plan)->Percentage_Units) {
        Script_Error(script, "Refit_To_Definition requires a percentage-based plan.");
        return nullptr;
    }
    const auto count = Param_Count(params);
    if (count != 2) {
        Script_Error(script, "Refit_To_Definition expects two arguments, received %llu.", count);
        return nullptr;
    }
    LuaVar* first = Param(params, 0);
    GameObjectWrapper* planet = nullptr;
    if (first) {
        Add_Ref(first);
        if (Is_Kind_Of(first, luascript::type_info::kGameObjectWrapper)) {
            Add_Ref(first);
            planet = static_cast<GameObjectWrapper*>(first);
        }
        Release(first);
    }
    if (!planet) {
        Script_Error(script, "Refit_To_Definition requires a planet as its first argument.");
        return nullptr;
    }
    auto* amount = As<LuaNumber>(Param(params, 1), luascript::type_info::kLuaNumber);
    if (!amount) {
        Script_Error(script, "Refit_To_Definition requires a numeric second argument.");
        Release(planet);
        return nullptr;
    }
    void* memory = game_stl::Game_New(0x58);
    auto* status = memory ? static_cast<LuaUserVar*>(Construct_ProduceForceBlockStatus(memory, 0)) : nullptr;
    status->Pool_Index = 0x80b;
    leaf::Set_Reference_Field_RZ(status, self);
    LuaTable* result = nullptr;
    if (amount->Value == 0.0) {
        result = Return_Variable(self, status);
    } else {
        auto** slots = reinterpret_cast<ThreadEpochFields**>(__readgsqword(0x58));
        auto* tls = slots[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
        Init_Refit_Vector(tls, 0x140b3a828, 0x1407f9990);
        auto* unit_counts = reimpl::at<game_stl::Vector<std::int32_t>>(0x140b3a810);
        Reset_Refit_Vector(unit_counts, force);
        Init_Refit_Vector(tls, 0x140b3a848, 0x1407f9a00);
        auto* costs = reimpl::at<game_stl::Vector<std::int32_t>>(0x140b3a830);
        Reset_Refit_Vector(costs, force);
        std::int32_t total_cost = 0;
        for (std::uint32_t index = 0; index < force->Types.size(); ++index) {
            ++unit_counts->First[force->Definition_Indices.First[index]];
            const auto definition_index = force->Definition_Indices.First[index];
            void* type = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(force->Types.First[index]));
            costs->First[definition_index] += static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(type, static_cast<void*>(nullptr)));
            type = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(force->Types.First[index]));
            total_cost += static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(type, static_cast<void*>(nullptr)));
        }
        float eligible_weight = 0.0f;
        float total_weight = 0.0f;
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(statics::Vector_Size<0x10, 3>(static_cast<const std::uint8_t*>(force->Definition))); ++index) {
            total_weight += static_cast<float>(Pointer_Table_Item_Field_18_Entry(force->Definition, index));
            auto* types = static_cast<game_stl::Vector<RefitTypeFields*>*>(Item_Body_At_Index_Entry(force->Definition, index));
            for (std::uint32_t n = 0; n < types->size(); ++n) {
                auto* type = types->First[n];
                if (type->Value960 > 0 && !type->Flag14 && !type->Flag13) {
                    eligible_weight += static_cast<float>(Pointer_Table_Item_Field_18_Entry(force->Definition, index));
                    break;
                }
            }
        }
        if (total_weight == 0.0f) {
            Script_Error(script, "Refit_To_Definition found zero production weight for %s.", Force_Name(force));
        } else {
            std::int32_t limit = -1;
            if (eligible_weight > 0.0f) limit = _mm_cvttss_si32(_mm_set_ss((total_weight / eligible_weight) * static_cast<float>(*engine::config::Game_Constants_Field<std::int32_t,0x10c8>())));
            const float value = static_cast<float>(amount->Value);
            if (value > 0.0f) {
                auto* target = Object(planet);
                if (limit > 0) leaf::Refit_Production_Categories_YY(self, value, target, unit_counts, total_weight, limit, status);
                else leaf::Refit_Weighted_Categories_YV(self, value, target, costs, total_weight, total_cost, status);
            } else if (force->Types.size() != 0) {
                auto* target = Object(planet);
                if (limit > 0) leaf::Select_Fleets_For_Budget_AAZ(self, value, target, unit_counts, total_weight, limit);
                else leaf::Refit_Task_Units_ABA(self, value, target, reinterpret_cast<std::int32_t**>(costs), total_weight, total_cost);
            } else {
                statics::Forward_Float_To_Record<0x1406110b0>(static_cast<std::uint8_t*>(context->Budget), -value);
            }
            result = Alloc_Lua_Table();
            Push(result, status);
        }
    }
    Release(planet);
    return result;
}
REIMPL_REPLACE(0x1406cfbe0, leaf::GalacticTaskForceClass_Refit_To_Definition);

namespace {
// LandMovementBlockStatus's type record is not named in lua_script.hpp.
constexpr std::uintptr_t kLandMovementBlockStatusType = 0x140a44b08;
LuaUserVar* Cast_Land_Status(LuaUserVar* status) {
    LuaUserVar* result = nullptr;
    if (status) {
        Add_Ref(status);
        if (Is_Kind_Of(status, kLandMovementBlockStatusType)) {
            Add_Ref(status);
            result = status;
        }
        Release(status);
    }
    return result;
}
bool Attack_Options(LuaScriptClass* script, LuaTable* params, const char* command, float& distance, std::uint8_t& flag) {
    std::uint32_t index = 1;
    distance = 1e18f;
    flag = 0;
    if (static_cast<std::int32_t>(Param_Count(params)) > 1) {
        auto* number = As<LuaNumber>(Param(params, 1), luascript::type_info::kLuaNumber);
        if (number) {
            Add_Ref(number);
            distance = static_cast<float>(number->Value);
            index = 2;
            Release(number);
        }
    }
    if (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(Param_Count(params))) {
        auto* boolean = As<LuaBool>(Param(params, index), luascript::type_info::kLuaBool);
        if (!boolean) {
            Script_Error(script, "%s expects a boolean flag at index %u.", command, index);
            return false;
        }
        Add_Ref(boolean);
        flag = *reinterpret_cast<std::uint8_t*>(&boolean->Value);
        Release(boolean);
    }
    return true;
}
}

LuaTable* LandTaskForceClass_Attack_Move(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Fields(self);
    if (Param_Count(params) == 0) {
        Script_Error(script, "Attack_Move requires a destination for task force %s.", Force_Name(force));
        return nullptr;
    }
    auto* ai_target = As<AITargetLocationWrapper>(Param(params, 0), luascript::type_info::kAITargetLocationWrapper);
    auto* object_target = As<GameObjectWrapper>(Param(params, 0), luascript::type_info::kGameObjectWrapper);
    auto* force_target = Is(Param(params, 0), luascript::type_info::kTaskForceClass) ? reinterpret_cast<game::TaskForceClass*>(Param(params, 0)) : nullptr;
    auto* position = As<PositionWrapper>(Param(params, 0), luascript::type_info::kPositionWrapper);
    if (position) Add_Ref(position);
    float destination[3];
    GameObjectClass* target = nullptr;
    if (ai_target && ai_target->Target) {
        target = ai_target->Target->Get_Target_Object();
        if (!target || !Child_Id_Lookup_Then_Check(target, Player(force), 0)) {
            Copy_Position(destination, ai_target->Target->Get_Position());
            target = nullptr;
        }
    } else if (object_target && Object(object_target)) {
        void* player = Player(force);
        if (Child_Id_Lookup_Then_Check(Object(object_target), player, 0)) target = Object(object_target);
        else Object_Position(destination, Object(object_target));
    } else if (force_target) {
        float scratch[8];
        Copy_Position(destination, force_target->Get_Position(scratch));
    } else if (position) {
        destination[0] = position->X;
        destination[1] = position->Y;
        destination[2] = position->Z;
    } else {
        if (!ai_target && !object_target) Script_Error(script, "Attack_Move received an invalid destination for task force %s.", Force_Name(force));
        return nullptr;
    }
    float distance;
    std::uint8_t flag;
    LuaTable* result = nullptr;
    if (Attack_Options(script, params, "Attack_Move", distance, flag)) {
        auto* allocated = New_Land_Status();
        allocated->Pool_Index = 0x819;
        // Attack_Move inlines the first AddRef unconditionally.
        Add_Ref(allocated);
        LuaUserVar* status = nullptr;
        if (Is_Kind_Of(allocated, kLandMovementBlockStatusType)) {
            status = allocated;
            Add_Ref(status);
        }
        Release(allocated);
        if (target) leaf::Initialize_Land_Target_ACY(status, self, target, distance, flag, true, std::int32_t{1});
        else leaf::Initialize_Land_Position_ACY(status, self, destination, distance, flag, std::int32_t{1});
        if (!(Get_Byte_40_After_Optional_Refresh_Entry(status) & 0xff) && status) {
            result = Alloc_Lua_Table();
            Push(result, status);
        }
        if (status) Release(status);
    }
    if (position) Release(position);
    return result;
}
REIMPL_REPLACE(0x1406e9440, leaf::LandTaskForceClass_Attack_Move);

LuaTable* LandTaskForceClass_Attack_Target(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Fields(self);
    const auto count = Param_Count(params);
    if (count == 0 || count > 2) {
        Script_Error(script, "Attack_Target expects one or two arguments for task force %s.", Force_Name(force));
        return nullptr;
    }
    auto* ai_target = As<AITargetLocationWrapper>(Param(params, 0), luascript::type_info::kAITargetLocationWrapper);
    auto* object_target = As<GameObjectWrapper>(Param(params, 0), luascript::type_info::kGameObjectWrapper);
    if (!ai_target && !object_target) {
        Script_Error(script, "Attack_Target requires an object or AI target for task force %s.", Force_Name(force));
        return nullptr;
    }
    if (ai_target && !ai_target->Target) return nullptr;
    if (object_target && !Object(object_target)) return nullptr;
    if (ai_target && !ai_target->Target->Get_Target_Object()) {
        game_stl::String name;
        auto* returned = ai_target->Target->Get_Name(&name);
        Script_Error(script, "Attack_Target could not resolve AI target %s to an object.", returned->c_str());
        game_stl::Tidy(&name);
        return nullptr;
    }
    float distance;
    std::uint8_t flag;
    if (!Attack_Options(script, params, "Attack_Target", distance, flag)) return nullptr;
    auto* status = Cast_Land_Status(Land_Status_Factory());
    auto* target = ai_target ? ai_target->Target->Get_Target_Object() : Object(object_target);
    leaf::Initialize_Land_Target_ACY(status, self, target, distance, flag, true, std::int32_t{0});
    LuaTable* result = nullptr;
    if (!(Get_Byte_40_After_Optional_Refresh_Entry(status) & 0xff)) result = Return_Variable(self, status);
    if (status) Release(status);
    return result;
}
REIMPL_REPLACE(0x1406e99c0, leaf::LandTaskForceClass_Attack_Target);

namespace {
// 0x1405f6fb0 returns the object whose +0x28 is passed to 0x1405f55e0.
struct ExecutionFields { std::uint8_t Padding00[0x28]; void* Owner; };
static_assert(offsetof(ExecutionFields, Owner) == 0x28);
struct ExecutionSystemsFields { std::uint8_t Padding00[0x38]; void* Bombing; };
static_assert(offsetof(ExecutionSystemsFields, Bombing) == 0x38);
// BombingRunManager contains 0x78-byte player records; each has its bomber
// DynamicVectorClass at +0x30, addressed by 0x1406e9fc2.
struct BombingPlayerRecord {
    std::uint8_t Padding00[0x30];
    GameObjectVectorClass Bombers;
    std::uint8_t Padding48[0x30];
};
static_assert(offsetof(BombingPlayerRecord, Bombers) == 0x30);
static_assert(sizeof(BombingPlayerRecord) == 0x78);
struct BombingManagerFields {
    std::uint8_t Padding00[0x20];
    BombingPlayerRecord* Players;
};
static_assert(offsetof(BombingManagerFields, Players) == 0x20);
}

LuaTable* LandTaskForceClass_Bombing_Run(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Fields(self);
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, "Bombing_Run expects one target, received %llu arguments.", count);
        return nullptr;
    }
    auto* object_target = As<GameObjectWrapper>(Param(params, 0), luascript::type_info::kGameObjectWrapper);
    if (object_target) Add_Ref(object_target);
    auto* ai_target = As<AITargetLocationWrapper>(Param(params, 0), luascript::type_info::kAITargetLocationWrapper);
    if (ai_target) Add_Ref(ai_target);
    LuaTable* result = nullptr;
    if (!object_target && !ai_target) {
        Script_Error(script, "Bombing_Run requires an object or AI target.");
    } else if ((object_target && !Object(object_target)) || (ai_target && !ai_target->Target)) {
        Script_Message(script, "Bombing_Run lost its target.");
    } else {
        auto* execution = static_cast<ExecutionFields*>(leaf::Get_Target_Child_Value_UB(force->Context));
        auto* systems = static_cast<ExecutionSystemsFields*>(leaf::Find_Global_Child_SF(execution->Owner));
        auto* manager = static_cast<BombingManagerFields*>(systems->Bombing);
        float position[3];
        if (object_target) Object_Position(position, Object(object_target));
        else Copy_Position(position, ai_target->Target->Get_Position());
        const auto player_id = Player_ID(force);
        if (!static_cast<bool>(leaf::Position_Is_Outside_Protection_OR(manager, player_id, position))) {
            Script_Message(script, "Bombing_Run cannot strike a protected position.");
        } else if (!Entry_Slot_Active_Entry(manager, player_id)) {
            Script_Message(script, "Bombing_Run is unavailable for this player.");
        } else {
            leaf::Request_Bombing_Run_ZZ(manager, player_id, position);
            auto* status = static_cast<BlockFields*>(game_stl::Game_New(0x50));
            if (status) {
                Construct_Blocking_Status(status);
                status->Target = 0;
                reimpl::use_original_vtable(status, 0x1408c3878);
                status->Listener = reimpl::at<void>(0x1408c3928);
                status->State = 0;
                status->Player_ID = 0;
            }
            status->Pool_Index = 0x81c;
            leaf::Attach_Matching_Object_Signals_RO(status, self, player_id, &manager->Players[player_id].Bombers);
            result = Return_Variable(self, status);
        }
    }
    if (ai_target) Release(ai_target);
    if (object_target) Release(object_target);
    return result;
}
REIMPL_REPLACE(0x1406e9d90, leaf::LandTaskForceClass_Bombing_Run);

namespace {
// Budget manager +0x68: tactical build reservations (0x1406ea164).
struct BudgetFields { std::uint8_t Padding00[0x68]; void* Build_Manager; };
static_assert(offsetof(BudgetFields, Build_Manager) == 0x68);
// 0x1406c0a00 returns a vector of 16-byte reservations, first qword = pad.
struct BuildReservation { GameObjectClass* Pad; std::uint64_t Other; };
static_assert(offsetof(BuildReservation, Pad) == 0);
static_assert(sizeof(BuildReservation) == 0x10);

LuaTable* Build_At_Pad(LuaUserVar* self, LuaScriptClass* script, void* manager, void* type, GameObjectClass* pad) {
    void* build_interface = pad->Get_Interface(0x29);
    if (!build_interface) return nullptr;
    auto* force = Fields(self);
    if (!Child_Id_Lookup_Then_Flag_Clear(pad, Player(force), 0)) {
        Script_Message(script, "Build cannot place %s on pad %s for this player.", Type_Name(type), Type_Name(pad->Type));
        return nullptr;
    }
    if (!static_cast<bool>(leaf::Can_Issue_Build_Request_WC(build_interface, pad))) {
        Script_Message(script, "Build request for %s on pad %s is unavailable.", Type_Name(type), Type_Name(pad->Type));
        return nullptr;
    }
    if (!Record150_Level_Le_Global_Level_Entry(build_interface, pad)) {
        Script_Message(script, "Build requires a higher level for %s on pad %s.", Type_Name(type), Type_Name(pad->Type));
        return nullptr;
    }
    if (!static_cast<bool>(leaf::Remove_Task_And_Charge_Budget_RN(manager, type, pad))) {
        Script_Error(script, "Build could not charge the budget for %s on pad %s.", Type_Name(type), Type_Name(pad->Type));
        return nullptr;
    }
    auto* status = static_cast<LuaVar*>(Factory_TacticalBuildBlockStatus_Entry(0x81e));
    Attach_New_GameObject_List_Entry(status, self);
    Connect_Item_To_Holder_40_Entry(status, pad);
    leaf::Issue_Tactical_Build_AAA(build_interface, pad, type, Player_ID(force));
    if (!statics::Field_Of_Field_Or_Null<0x150, 8>(build_interface, reinterpret_cast<const std::uint8_t*>(pad))) {
        void* signals = engine::signals::Get_Dispatcher();
        leaf::Dispatch_Optional_Signal_UB(signals, static_cast<SignalGeneratorClass*>(pad), std::int32_t{0x22}, std::uintptr_t{0});
        const float refund = static_cast<float>(Int32_9F8_Or_9FC_Entry(type));
        leaf::Player_Add_Credits_NF(Player(force), refund, std::int32_t{0});
        Script_Error(script, "Build could not start %s on pad %s.", Type_Name(type), Type_Name(pad->Type));
    }
    return Return_Variable(self, status);
}
}

LuaTable* LandTaskForceClass_Build(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* force = Fields(self);
    const auto count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, "Build expects one or two arguments, received %llu.", count);
        return nullptr;
    }
    auto* name = As<LuaString>(Param(params, 0), luascript::type_info::kLuaString);
    if (!name) {
        Script_Error(script, "Build expects a type name as its first argument.");
        return nullptr;
    }
    Add_Ref(name);
    LuaTable* result = nullptr;
    void* type = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(&name->Value));
    if (!type) {
        Script_Error(script, "Build cannot find object type %s.", name->Value.c_str());
    } else {
        auto* context = static_cast<ContextFields*>(force->Context);
        void* manager = static_cast<BudgetFields*>(context->Budget)->Build_Manager;
        if (manager) {
            auto* reservations = static_cast<game_stl::Vector<BuildReservation>*>(leaf::Collect_Matching_Pairs_TY(manager, force->Definition));
            if (reservations->size() == 0) {
                Script_Error(script, "Build has no reserved pads for task force %s.", Force_Name(force));
            } else if (Param_Count(params) != 2) {
                reservations = static_cast<game_stl::Vector<BuildReservation>*>(leaf::Collect_Matching_Pairs_TY(manager, force->Definition));
                result = Build_At_Pad(self, script, manager, type, reservations->First->Pad);
            } else {
                auto* object_target = As<GameObjectWrapper>(Param(params, 1), luascript::type_info::kGameObjectWrapper);
                if (object_target) Add_Ref(object_target);
                auto* ai_target = As<AITargetLocationWrapper>(Param(params, 1), luascript::type_info::kAITargetLocationWrapper);
                if (ai_target) Add_Ref(ai_target);
                GameObjectClass* pad = nullptr;
                bool valid = false;
                if (!object_target && !ai_target) {
                    Script_Error(script, "Build expects an object or AI target for the pad.");
                } else if ((object_target && !Object(object_target)) || (ai_target && !ai_target->Target)) {
                    Script_Error(script, "Build lost its target pad.");
                } else {
                    pad = object_target ? Object(object_target) : ai_target->Target->Get_Target_Object();
                    if (!pad) {
                        game_stl::String target_name;
                        auto* returned = ai_target->Target->Get_Name(&target_name);
                        Script_Error(script, "Build could not resolve AI target %s to a pad.", returned->c_str());
                        game_stl::Tidy(&target_name);
                    } else if (reinterpret_cast<ObjectIndexFields*>(pad)->Build_Pad_Index == 0xff) {
                        Script_Error(script, "Build target %s lacks a build pad.", Type_Name(pad->Type));
                    } else valid = true;
                }
                if (ai_target) Release(ai_target);
                if (object_target) Release(object_target);
                if (valid) result = Build_At_Pad(self, script, manager, type, pad);
            }
        }
    }
    Release(name);
    return result;
}
REIMPL_REPLACE(0x1406ea030, leaf::LandTaskForceClass_Build);

} // namespace leaf
