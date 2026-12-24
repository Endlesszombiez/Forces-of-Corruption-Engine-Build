#include "game/application/tactical_controls.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/ui/modal_state.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/modes/manager.hpp"
// Lua retry group lua_ax. Layouts below are limited to fields read by these bindings.
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <algorithm>
#include <limits>
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

namespace leaf {
namespace {
using namespace luascript;
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is(LuaVar* v, std::uintptr_t type) { return v != nullptr && Is_Kind_Of(v, type); }

// GameObjectClass behavior indices, from Get_Object_Count, Hyperspace_Away and Invade.
struct ObjectBehaviorFields {
    std::uint8_t Padding00[0x333];
    std::uint8_t Space_Locomotor_Index;
    std::uint8_t Padding334;
    std::uint8_t Planet_Index;
    std::uint8_t Fleet_Index;
    std::uint8_t Transport_Index;
};
static_assert(offsetof(ObjectBehaviorFields, Space_Locomotor_Index) == 0x333);
static_assert(offsetof(ObjectBehaviorFields, Planet_Index) == 0x335);
static_assert(offsetof(ObjectBehaviorFields, Fleet_Index) == 0x336);
static_assert(offsetof(ObjectBehaviorFields, Transport_Index) == 0x337);
ObjectBehaviorFields* Indices(GameObjectClass* object) { return reinterpret_cast<ObjectBehaviorFields*>(object); }
// GameObjectTypeClass: service ignores the byte at +0x3b; errors print +0xf8.
struct ObjectTypeFields {
    std::uint8_t Padding00[0x3b];
    std::uint8_t Ignore_Range_Events;
    std::uint8_t Padding3C[0xf8 - 0x3c];
    game_stl::String Name;
};
static_assert(offsetof(ObjectTypeFields, Ignore_Range_Events) == 0x3b);
static_assert(offsetof(ObjectTypeFields, Name) == 0xf8);
// PlayerClass: identifiers, name and per-subgame advisor flags from the bindings.
struct PlayerFields {
    std::uint8_t Padding00[0x4c];
    std::int32_t ID;
    std::uint8_t Padding50[0x18];
    game_stl::String* Name;
    std::uint8_t Padding70[0x3f8 - 0x70];
    std::uint8_t Advisor_Hints[3]; // Galactic, Land, Space; original has no index guard.
};
static_assert(offsetof(PlayerFields, ID) == 0x4c);
static_assert(offsetof(PlayerFields, Name) == 0x68);
static_assert(offsetof(PlayerFields, Advisor_Hints) == 0x3f8);
// AIFreeStoreClass +0x40 points to a std::list-like store (sentinel +8, count +0x10).
struct StoreNode { StoreNode* Next; StoreNode* Previous; GameObjectClass* Object; };
static_assert(offsetof(StoreNode, Next) == 0);
static_assert(offsetof(StoreNode, Object) == 0x10);
struct Store { std::uint64_t Padding00; StoreNode* Head; std::uint64_t Count; };
static_assert(offsetof(Store, Head) == 8);
static_assert(offsetof(Store, Count) == 0x10);
struct FreeStoreFields { std::uint8_t Padding00[0x40]; Store* Objects; };
static_assert(offsetof(FreeStoreFields, Objects) == 0x40);
// Wrapper-cache node value, as in the inlined factory at Get_Attack_Target.
struct CacheNode { std::uint8_t Padding00[0x20]; GameObjectWrapper* Wrapper; };
static_assert(offsetof(CacheNode, Wrapper) == 0x20);
GameObjectWrapper* Wrap(GameObjectClass* object, LuaScriptClass* script) {
    return static_cast<GameObjectWrapper*>(engine::lua::Wrap_Game_Object(object,script,1));
}
// BudgetWrapper +0x28 -> owner +0x88 -> budget manager.
struct BudgetFields { std::uint8_t Padding00[0x28]; void* Owner; };
struct BudgetOwner { std::uint8_t Padding00[0x88]; std::uint8_t* Manager; };
static_assert(offsetof(BudgetFields, Owner) == 0x28);
static_assert(offsetof(BudgetOwner, Manager) == 0x88);
std::uint8_t* Budget(LuaUserVar* self) {
    return static_cast<BudgetOwner*>(reinterpret_cast<BudgetFields*>(self)->Owner)->Manager;
}
}

LuaTable* AIFreeStoreClass_Get_Object_Count(LuaUserVar* self, LuaScriptClass*, LuaTable* params) {
    LuaVar* filter = Param_Count(params) != 0 ? Param(params, 0) : nullptr;
    auto* fields = reinterpret_cast<FreeStoreFields*>(self);
    if (!Is(filter, luascript::type_info::kLuaBool)) {
        auto* number = New_Number(0.0);
        if (number == nullptr) return nullptr;
        const std::uint64_t count = fields->Objects->Count;
        // MSVC's unsigned-qword to float sequence preserves rounding above 2^63.
        const float value = (count >> 63) == 0 ? static_cast<float>(static_cast<std::int64_t>(count))
            : static_cast<float>(static_cast<std::int64_t>((count >> 1) | (count & 1))) * 2.0f;
        number->Value = static_cast<double>(value);
        LuaTable* result = Alloc_Lua_Table();
        Push(result, number);
        return result;
    }
    Add_Ref(filter);
    std::uint32_t transports = 0, other = 0;
    StoreNode* head = fields->Objects->Head;
    for (StoreNode* node = head->Next; node != head; node = node->Next) {
        if (Indices(node->Object)->Transport_Index == 0xff) ++other;
        else ++transports;
    }
    const bool use_other = static_cast<LuaBool*>(filter)->Value;
    auto* number = New_Number(0.0);
    LuaTable* result = nullptr;
    if (number != nullptr) {
        const auto count = static_cast<std::int32_t>(use_other ? other : transports);
        number->Value = static_cast<double>(static_cast<float>(count));
        result = Alloc_Lua_Table();
        Push(result, number);
    }
    Release(filter);
    return result;
}
REIMPL_REPLACE(0x1404d4690, leaf::AIFreeStoreClass_Get_Object_Count);

LuaTable* LuaRotateCameraTo_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        leaf::Script_Error_VR(script,"LuaRotateCameraTo -- Command only valid in a tactical game."); return nullptr;
    }
    if (Param_Count(params)<2) {
        leaf::Script_Error_VR(script,"LuaRotateCameraTo -- Expected float parameter 1, float parameter 2"); return nullptr;
    }
    LuaVar* held=nullptr;
    return engine::lua::With_Reference(held,[&]()->LuaTable* {
        // Retain each candidate before its descriptor callback; the holder may
        // transfer to it or preserve an existing aliased reference.
        auto assign_number=[&](LuaVar* argument) {
            if (argument) Add_Ref(argument);
            engine::lua::With_Reference(argument,[&] {
                auto* next=Is(argument,luascript::type_info::kLuaNumber)?argument:nullptr;
                if (held!=next) {
                    if (held) Release(held);
                    held=next;
                    if (held) Add_Ref(held);
                }
            });
        };
        float angle=0.0f,duration=0.0f;
        assign_number(Param(params,0));
        if (held) angle=static_cast<float>(static_cast<LuaNumber*>(held)->Value);
        else leaf::Script_Error_VR(script,"LuaRotateCameraTo -- Invalid parameter 1, expected a float");
        assign_number(Param(params,1));
        if (held) duration=static_cast<float>(static_cast<LuaNumber*>(held)->Value);
        else leaf::Script_Error_VR(script,"LuaRotateCameraTo -- Invalid parameter 2, expected a float");
        bool flag=true;
        if (Param_Count(params)>2) {
            assign_number(Param(params,2));
            if (held) flag=static_cast<LuaNumber*>(held)->Value>0.0;
            else leaf::Script_Error_VR(script,"LuaRotateCameraTo -- Invalid parameter 3, expected a float");
        }
        leaf::Rotate_Camera_To_NF(engine::ui::Modal_State(),angle,duration,flag);
        return nullptr;
    });
}
REIMPL_REPLACE(0x140543790, leaf::LuaRotateCameraTo_Function_Call);

LuaTable* GameObjectWrapper_Cancel_Event_Object_In_Range(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    if (Param_Count(params) < 1) {
        Script_Error(script, Text(0x14089ccd0));
        return nullptr;
    }
    LuaVar* callback = Param(params, 0);
    if (!Is(callback, luascript::type_info::kLuaFunctionVoid)) {
        Script_Error(script, Text(0x14089cd20));
        return nullptr;
    }
    Add_Ref(callback);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->Range_Events.size()); ++i) {
        if (Compare_Paired_Values_Entry(script, self->Range_Events.First[i].Callback, callback)) {
            RangeEventRecord* result;
            static_cast<RangeEventRecord**>(leaf::Erase_Range_Event_OH(&self->Range_Events, reinterpret_cast<void**>(&result), self->Range_Events.First + i));
            --i;
            self->Has_Range_Events = true;
        }
    }
    Release(callback);
    return nullptr;
}
REIMPL_REPLACE(0x140574a30, leaf::GameObjectWrapper_Cancel_Event_Object_In_Range);

LuaTable* GameObjectWrapper_Get_Attack_Target(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    auto* target = static_cast<GameObjectClass*>(Find_Attached_Target_BQ(self->Object, nullptr));
    if (target == nullptr) return nullptr;
    GameObjectWrapper* wrapper = Wrap(target, script);
    LuaTable* result = Alloc_Lua_Table();
    Push(result, wrapper);
    return result;
}
REIMPL_REPLACE(0x140577ae0, leaf::GameObjectWrapper_Get_Attack_Target);

LuaTable* GameObjectWrapper_Hyperspace_Away(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    auto* mode = game::Active_Game_Mode();
    const auto submode = mode != nullptr ? mode->Get_Sub_Mode_Type() : *engine::modes::Manager_Field<game::SubGameModeType,0x1c>();
    if (submode != game::SubGameModeType::Space) {
        Script_Error(script, Text(0x14089f560));
        return nullptr;
    }
    const auto count = Param_Count(params);
    if (count > 1) {
        Script_Error(script, Text(0x14089f5c0), count);
        return nullptr;
    }
    bool flag = true;
    if (count != 0) {
        LuaVar* argument = Param(params, 0);
        auto* boolean = Is(argument, luascript::type_info::kLuaBool) ? static_cast<LuaBool*>(argument) : nullptr;
        if (boolean != nullptr) Add_Ref(boolean);
        // Original deliberately has no invalid-type error/null guard here.
        flag = boolean->Value;
        Release(boolean);
    }
    if (Indices(self->Object)->Space_Locomotor_Index == 0xff) {
        Script_Error(script, Text(0x14089f620), static_cast<ObjectTypeFields*>(self->Object->Type)->Name.c_str());
        return nullptr;
    }
    auto* locomotor = static_cast<game::LocomotorInterface*>(self->Object->Get_Interface(1));
    locomotor->VTable->Hyperspace_Away(locomotor, flag, 0);
    return nullptr;
}
REIMPL_REPLACE(0x14057a9d0, leaf::GameObjectWrapper_Hyperspace_Away);

LuaTable* PlayerWrapper_Enable_Advisor_Hints(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    const auto count = Param_Count(params);
    if (count != 2) {
        Script_Error(script, Text(0x1408aaee0), count);
        return nullptr;
    }
    LuaVar* argument = Param(params, 0);
    if (!Is(argument, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(0x1408aaf40));
        return nullptr;
    }
    Add_Ref(argument);
    auto* name = static_cast<LuaString*>(argument);
    game::SubGameModeType mode = static_cast<game::SubGameModeType>(-1);
    if (!game::Sub_Game_Mode_Types()->String_To_Enum(&name->Value, &mode)) {
        Script_Error(script, Text(0x1408aaf98), name->Value.c_str());
        Release(argument);
        return nullptr;
    }
    LuaVar* enabled = Param(params, 1);
    if (!Is(enabled, luascript::type_info::kLuaBool)) Script_Error(script, Text(0x1408aafe0));
    else {
        Add_Ref(enabled);
        reinterpret_cast<PlayerFields*>(self->Player)->Advisor_Hints[static_cast<std::int32_t>(mode)] = static_cast<LuaBool*>(enabled)->Value;
        Release(enabled);
    }
    Release(argument);
    return nullptr;
}
REIMPL_REPLACE(0x140601e80, leaf::PlayerWrapper_Enable_Advisor_Hints);

LuaTable* LuaFOWRevealCommandClass_Reveal_All(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error_VR(script, "LuaFOWRevealCommandClass -- Command only valid in a tactical game.");
        return nullptr;
    }
    if (Param_Count(params) < 1) {
        Script_Error_VR(script, "LuaFOWRevealCommandClass -- Requires at least 1 parameters: (player).");
        return nullptr;
    }
    LuaVar* argument = Param(params, 0);
    if (!Is(argument, luascript::type_info::kPlayerWrapper)) {
        Script_Error_VR(script, "LuaFOWRevealCommandClass -- Expected player object as first parameter.");
        return nullptr;
    }
    Add_Ref(argument);
    return engine::lua::With_Reference(argument,[&]() -> LuaTable* {
    auto* player = reinterpret_cast<PlayerFields*>(tiny::Get_Qword_Field<0x28>(argument));
    auto* mode = game::Active_Game_Mode();
    const auto id = player->ID;
    engine::application::Observe_Scout_Reveal(mode, id, script, "lua_before");
    Notify_Item_If_Ready_Entry(mode, id);
    engine::application::Observe_Scout_Reveal(mode, id, script, "lua_after");
    return nullptr;
    });
}
REIMPL_REPLACE(0x1406a5b00, leaf::LuaFOWRevealCommandClass_Reveal_All);

LuaTable* BudgetWrapper_Flush_All_Resources(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 0) {
        Script_Error(script, Text(0x1408bea20), count);
        return nullptr;
    }
    const float amount = static_cast<float>(leaf::Get_Mode_Gated_Float_MS(Budget(self)));
    statics::Forward_Float_To_Record<0x140614840>(Budget(self), amount);
    Forward_Target_80_To_0x140612d60(Budget(self));
    return nullptr;
}
REIMPL_REPLACE(0x1406bcdf0, leaf::BudgetWrapper_Flush_All_Resources);

namespace {
// InvadeEventClass: the embedded DynamicVectorClass<int> is destroyed at +0x30.
struct InvadeEventFields {
    void* VTable;
    std::uint8_t Padding08[0x28];
    DynamicVectorClass<void*> Values;
    std::uint8_t Padding48[0x250 - 0x48];
};
static_assert(offsetof(InvadeEventFields, VTable) == 0);
static_assert(offsetof(InvadeEventFields, Values) == 0x30);
static_assert(sizeof(InvadeEventFields) == 0x250);
using ObjectVector = DynamicVectorClass<void*>;
void Initialize_Object_Vector(ObjectVector& vector) {
    reimpl::use_original_vtable(&vector, 0x140800488);
    vector.Vector = nullptr;
    vector.ActiveCount = 0;
    vector.VectorMax = 0;
    vector.IsAllocated = 0;
}
// The selected-land-units vector starts with IsAllocated clear and no callee sees
// it before this loop; its growth therefore always takes the game-new[] branch.
void Append_Land_Unit(ObjectVector& vector, GameObjectClass* object) {
    if (vector.ActiveCount >= vector.VectorMax) {
        const std::int32_t old_capacity = vector.VectorMax;
        const std::int32_t growth = std::max(old_capacity / 10, 10);
        const auto capacity = static_cast<std::int32_t>(static_cast<std::uint32_t>(old_capacity) + static_cast<std::uint32_t>(growth));
        if (capacity == 0) {
            if (vector.Vector != nullptr) {
                reimpl::call<void>(0x140769c94, vector.Vector);
                vector.Vector = nullptr;
                vector.VectorMax = 0;
                vector.ActiveCount = 0;
            }
        } else {
            const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
            const auto bytes = count > std::numeric_limits<std::uint64_t>::max() / 8 ? std::numeric_limits<std::uint64_t>::max() : count * 8;
            auto** memory = reimpl::call<void**>(0x140769c9c, bytes);
            if (vector.Vector == nullptr) vector.ActiveCount = 0;
            else {
                for (std::int32_t i = 0; i < std::min(old_capacity, capacity); ++i) memory[i] = vector.Vector[i];
                reimpl::call<void>(0x140769c94, vector.Vector);
                vector.ActiveCount = std::min(vector.ActiveCount, capacity);
            }
            vector.Vector = memory;
            vector.VectorMax = capacity;
        }
    }
    vector.Vector[vector.ActiveCount++] = object;
}
// Stack object-vector cleanup: these Win32 paths are through the game's IAT.
void Destroy_Object_Vector(ObjectVector& vector, bool clear_fields) {
    reimpl::use_original_vtable(&vector, 0x140800488);
    if (vector.Vector == nullptr) return;
    if (vector.IsAllocated != 0) {
        using GetHeap = void* (*)();
        using FreeHeap = int (*)(void*, std::uint32_t, void*);
        void* heap = (*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, vector.Vector);
    } else reimpl::call<void>(0x140769c94, vector.Vector);
    if (clear_fields) {
        vector.Vector = nullptr;
        vector.ActiveCount = 0;
        vector.VectorMax = 0;
    }
}
}

LuaTable* GameObjectWrapper_Invade(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    GameObjectClass* planet = self->Object;
    if (planet == nullptr) return nullptr;
    const auto count = Param_Count(params);
    if (count != 0) {
        Script_Error(script, Text(0x1408a1e90), count);
        return nullptr;
    }
    if (Indices(planet)->Fleet_Index == 0xff) {
        Script_Error(script, Text(0x1408a1ee0));
        return nullptr;
    }
    while (Indices(planet)->Planet_Index == 0xff) {
        planet = static_cast<GameObjectClass*>(planet->Unknown2B0);
        if (planet == nullptr) {
            Script_Message(script, Text(0x1408a1f30));
            return nullptr;
        }
    }
    void* planet_owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), planet->OwnerIndex);
    void* fleet_owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), self->Object->OwnerIndex);
    if (planet_owner == nullptr || fleet_owner == nullptr || !collision::Owners_Related(planet_owner, fleet_owner)) {
        // The original's diagnostic dereferences both owners even on a null lookup.
        const char* planet_owner_name = static_cast<PlayerFields*>(planet_owner)->Name->c_str();
        const char* planet_name = static_cast<ObjectTypeFields*>(planet->Type)->Name.c_str();
        const char* fleet_owner_name = static_cast<PlayerFields*>(fleet_owner)->Name->c_str();
        Script_Message(script, Text(0x1408a1f90), fleet_owner_name, planet_name, planet_owner_name);
        return nullptr;
    }
    ObjectVector land, contents;
    Initialize_Object_Vector(land);
    Initialize_Object_Vector(contents);
    Append_Contained_Objects_CF(self->Object, &contents, 0);
    for (std::int32_t i = 0; i < contents.ActiveCount; ++i) {
        auto* object = static_cast<GameObjectClass*>(contents.Vector[i]);
        if (object != nullptr && Indices(object)->Transport_Index != 0xff) Append_Land_Unit(land, object);
    }
    if (land.ActiveCount == 0) Script_Message(script, Text(0x1408a2000));
    else {
        InvadeEventFields event;
        static_cast<InvadeEventFields*>(leaf::Construct_Invade_Event_QQ(&event));
        Copy_Values_Into_Table_Record_Entry(&event, &land, planet, -1, 1);
        leaf::Execute_Invasion_Event_AAE(&event);
        foundation::Dynamic_Vector_Destructor<0x1407ff900, foundation::kTrivialElements>(&event.Values);
        reimpl::use_original_vtable(&event, 0x1407ff8b8);
    }
    Destroy_Object_Vector(contents, true);
    Destroy_Object_Vector(land, false);
    return nullptr;
}
REIMPL_REPLACE(0x14057ada0, leaf::GameObjectWrapper_Invade);

namespace {
// Spatial query list: object is the CullObjectClass subobject at object +0x28.
struct QueryNode {
    std::uint64_t Padding00;
    CullObjectClass* Object;
    std::uint64_t Padding10;
    QueryNode* Next;
};
static_assert(offsetof(QueryNode, Object) == 8);
static_assert(offsetof(QueryNode, Next) == 0x18);
struct SpatialQueryFields { std::uint64_t Padding00; QueryNode* Results; };
static_assert(offsetof(SpatialQueryFields, Results) == 8);
struct RangeBounds { float X, Y, Z, ExtentX, ExtentY, ExtentZ; };
static_assert(offsetof(RangeBounds, X) == 0);
static_assert(offsetof(RangeBounds, Y) == 4);
static_assert(offsetof(RangeBounds, Z) == 8);
static_assert(offsetof(RangeBounds, ExtentX) == 0xc);
static_assert(offsetof(RangeBounds, ExtentY) == 0x10);
static_assert(offsetof(RangeBounds, ExtentZ) == 0x14);
static_assert(sizeof(RangeBounds) == 0x18);
// FlagshipDataPackClass +0x20 array, +0x28 active count (service's reverse loop).
struct FlagshipFields {
    std::uint8_t Padding00[0x20];
    GameObjectClass** Objects;
    std::int32_t Count;
};
static_assert(offsetof(FlagshipFields, Objects) == 0x20);
static_assert(offsetof(FlagshipFields, Count) == 0x28);
std::int32_t Event_Count(GameObjectWrapper* self) { return static_cast<std::int32_t>(self->Range_Events.size()); }
bool Same_Event(GameObjectWrapper* self, std::int32_t index, LuaVar* callback) {
    return index < Event_Count(self) && self->Range_Events.First[index].Callback == callback;
}
bool Matches_Type(GameObjectWrapper* self, std::int32_t index, GameObjectClass* object) {
    LuaVar* filter = self->Range_Events.First[index].Type_Filter;
    if (filter == nullptr) return true;
    const auto type = tiny::Get_Qword_Field<0x28>(filter); // 0x1406021a0, shared wrapper getter
    return object->Type == reinterpret_cast<void*>(type);
}
void Invoke_Range_Callback(GameObjectWrapper* self, LuaScriptClass* script, LuaVar* callback,
                           GameObjectClass* object, LuaTable*& arguments) {
    if (arguments == nullptr) {
        LuaTable* fresh = Alloc_Lua_Table();
        if (arguments != fresh) {
            if (arguments != nullptr) Release(arguments);
            arguments = fresh;
            if (arguments != nullptr) Add_Ref(arguments);
        }
    }
    leaf::Resize_Reference_Vector_TX(&arguments->Value, std::uint64_t{0}, 0, 0);
    Push(arguments, self);
    GameObjectWrapper* wrapper = Wrap(object, script);
    Push(arguments, wrapper);
    LuaVar* result;
    leaf::Invoke_Script_Callback_YQ(script, reinterpret_cast<void**>(&result), callback, arguments, false);
    if (result != nullptr) Release(result);
}
}

LuaTable* GameObjectWrapper_Service_Wrapper(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    LuaTable* arguments = nullptr;
    RangeBounds bounds{self->Object->PositionX, self->Object->PositionY, self->Object->PositionZ, 0, 0, 0};
    for (std::int32_t index = 0; index < Event_Count(self); ++index) {
        if (self->Object == nullptr) break;
        if (self->Range_Events.First[index].State) continue;
        auto* query = reinterpret_cast<SpatialQueryFields*>(tiny::Get_Qword_Field<0xd8>(self->Object->Mode)); // 0x1402ab640
        const float radius = static_cast<float>(static_cast<LuaNumber*>(self->Range_Events.First[index].Radius)->Value);
        bounds.ExtentX = radius;
        bounds.ExtentY = radius;
        bounds.ExtentZ = radius;
        leaf::Query_Spatial_Bounds_VW(query, &bounds);
        self->Has_Range_Events = false;
        for (QueryNode* node = query->Results; node != nullptr; node = node->Next) {
            GameObjectClass* object = node->Object != nullptr ? static_cast<GameObjectClass*>(node->Object) : nullptr;
            if ((object->Flags3A0 & 2) != 0 || static_cast<ObjectTypeFields*>(object->Type)->Ignore_Range_Events != 0) continue;
            if (object->Get_Interface(8) != nullptr) continue;
            if (object->Get_Interface(12) != nullptr) continue;
            if (object == self->Object) continue;
            LuaVar* player_filter = self->Range_Events.First[index].Player_Filter;
            if (player_filter != nullptr) {
                void* owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), object->OwnerIndex);
                void* player = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(player_filter));
                if (!Flag_Table_Is_Clear_For_Entry(owner, player)) continue;
            }
            auto* flagship = reinterpret_cast<FlagshipFields*>(object->FlagshipData);
            LuaVar* callback = self->Range_Events.First[index].Callback;
            if (flagship != nullptr) {
                for (std::int64_t child_index = static_cast<std::int32_t>(static_cast<std::uint32_t>(flagship->Count) - 1); child_index >= 0; --child_index) {
                    GameObjectClass* child = flagship->Objects[child_index];
                    if (child == nullptr || !Matches_Type(self, index, child)) continue;
                    Invoke_Range_Callback(self, script, callback, child, arguments);
                    if (self->Object == nullptr) break;
                    if (!Same_Event(self, index, callback)) break;
                }
            }
            if (self->Object == nullptr || !Same_Event(self, index, callback)) break;
            if (Matches_Type(self, index, object)) {
                Invoke_Range_Callback(self, script, callback, object, arguments);
                if (self->Object == nullptr || !Same_Event(self, index, callback)) break;
            }
        }
        if (!self->Has_Range_Events) self->Range_Events.First[index].State = true;
        else index = -1; // additions/erasures restart the scan; already serviced records are skipped.
    }
    for (std::int32_t index = 0; index < Event_Count(self); ++index) self->Range_Events.First[index].State = false;
    leaf::Queue_Sole_Reference_UQ(&arguments, 0, 0, 0);
    if (arguments != nullptr) Release(arguments);
    return nullptr;
}
REIMPL_REPLACE(0x14057f7e0, leaf::GameObjectWrapper_Service_Wrapper);

} // namespace leaf
