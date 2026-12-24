#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
// Retry bindings: layouts below name fields read by the assigned disassembly.
#include "game/lua/lua_at/leaf_api_lua_at.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include <immintrin.h>
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"

namespace leaf {
namespace {
using namespace luascript;
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is_Argument(LuaVar* value, std::uintptr_t type) {
    return value != nullptr && Is_Kind_Of(value, type);
}

// AIFreeStoreClass +0x40 points to an object-id hash set (0x1404d49c0).
// Each bucket holds the inclusive first/last nodes of a descending id range.
struct FreeStoreNode {
    FreeStoreNode* Next;
    FreeStoreNode* Previous;
    GameObjectClass* Object;
};
static_assert(offsetof(FreeStoreNode, Next) == 0);
static_assert(offsetof(FreeStoreNode, Previous) == 8);
static_assert(offsetof(FreeStoreNode, Object) == 0x10);
struct FreeStoreBucket { FreeStoreNode* First; FreeStoreNode* Last; };
static_assert(offsetof(FreeStoreBucket, First) == 0);
static_assert(offsetof(FreeStoreBucket, Last) == 8);
static_assert(sizeof(FreeStoreBucket) == 0x10);
struct FreeStoreSet {
    std::uint8_t Unknown00[8];
    FreeStoreNode* Sentinel;
    std::uint8_t Unknown10[8];
    FreeStoreBucket* Buckets;
    std::uint8_t Unknown20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(FreeStoreSet, Sentinel) == 8);
static_assert(offsetof(FreeStoreSet, Buckets) == 0x18);
static_assert(offsetof(FreeStoreSet, Mask) == 0x30);
struct FreeStoreFields {
    std::uint8_t Unknown00[0x40];
    FreeStoreSet* Objects;
};
static_assert(offsetof(FreeStoreFields, Objects) == 0x40);

// GameObjectTypeClass fields read by hyperspace and diagnostic paths.
struct ObjectTypeFields {
    std::uint8_t Unknown00[0x24];
    bool Hyperspace_Enabled;
    std::uint8_t Unknown25[0xf8 - 0x25];
    game_stl::String Name;
};
static_assert(offsetof(ObjectTypeFields, Hyperspace_Enabled) == 0x24);
static_assert(offsetof(ObjectTypeFields, Name) == 0xf8);
// Byte interface-presence indices occupy the shared Unknown330 array.
// These local fields name the exact bytes tested at 0x140574f2d/0x140576dd9.
struct ObjectInterfaceFields {
    std::uint8_t Unknown00[0x333];
    std::uint8_t Locomotor_Index;
    std::uint8_t Unknown334;
    std::uint8_t Planet_Index;
    std::uint8_t Fleet_Index;
};
static_assert(offsetof(ObjectInterfaceFields, Locomotor_Index) == 0x333);
static_assert(offsetof(ObjectInterfaceFields, Planet_Index) == 0x335);
static_assert(offsetof(ObjectInterfaceFields, Fleet_Index) == 0x336);
// PlanetaryDataPackClass fleet array and count (0x140576e04..0x140576e1a).
struct PlanetFields {
    std::uint8_t Unknown00[0xc8];
    GameObjectClass** Fleets;
    std::int32_t Fleet_Count;
};
static_assert(offsetof(PlanetFields, Fleets) == 0xc8);
static_assert(offsetof(PlanetFields, Fleet_Count) == 0xd0);
// Fleet behavior's owner, supplied to both conflict helpers.
struct FleetBehaviorFields {
    std::uint8_t Unknown00[0x28];
    void* Owner;
};
static_assert(offsetof(FleetBehaviorFields, Owner) == 0x28);
// GenericSignalBlockStatus constructed inline at 0x140576ee9.
struct GenericSignalStatusFields {
    void* VTable;
    std::uint8_t Unknown08[0x18];
    std::int32_t Pool_Index;
    std::uint8_t Unknown24[0xc];
    void* Listener_VTable;
    void* Target;
    bool Signalled;
};
static_assert(offsetof(GenericSignalStatusFields, VTable) == 0);
static_assert(offsetof(GenericSignalStatusFields, Pool_Index) == 0x20);
static_assert(offsetof(GenericSignalStatusFields, Listener_VTable) == 0x30);
static_assert(offsetof(GenericSignalStatusFields, Target) == 0x38);
static_assert(offsetof(GenericSignalStatusFields, Signalled) == 0x40);
static_assert(sizeof(GenericSignalStatusFields) == 0x48);
// PlayerClass +0x360 optional difficulty record; fallback enum value is 1.
struct DifficultyFields {
    std::uint8_t Unknown00[0x58];
    std::int32_t Level;
};
static_assert(offsetof(DifficultyFields, Level) == 0x58);
struct PlayerFields {
    std::uint8_t Unknown00[0x360];
    DifficultyFields* Difficulty;
};
static_assert(offsetof(PlayerFields, Difficulty) == 0x360);
// Resolved hero record (0x14060653d / 0x140606543).
struct HeroFields {
    std::uint8_t Unknown00[0x13];
    std::uint8_t Named_Hero;
    std::uint8_t Unknown14[0xa];
    std::uint8_t Hero;
};
static_assert(offsetof(HeroFields, Named_Hero) == 0x13);
static_assert(offsetof(HeroFields, Hero) == 0x1e);
}

LuaTable* AIFreeStoreClass_Is_Object_On_Free_Store(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    GameObjectWrapper* object = nullptr;
    if (count < 1) {
        Script_Error(script, Text(0x1408791a0), count);
    } else {
        LuaVar* value = Param(params, 0);
        if (Is_Argument(value, luascript::type_info::kGameObjectWrapper)) {
            object = static_cast<GameObjectWrapper*>(value);
            if (object->Object == nullptr) object = nullptr;
        }
        if (object == nullptr) Script_Error(script, Text(0x140879200));
    }
    if (object == nullptr) return Return_Variable(self, New_Bool(false));
    // Allocation precedes the second object read and the set lookup.
    auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
    if (result == nullptr) return Return_Variable(self, nullptr);
    const auto id = object->Object->Unknown50;
    auto* set = reinterpret_cast<FreeStoreFields*>(self)->Objects;
    const auto index = (static_cast<std::uint64_t>(static_cast<std::int64_t>(id)) ^ 0xdeadbeefULL) & set->Mask;
    const auto& bucket = set->Buckets[index];
    auto* node = bucket.Last;
    if (node != set->Sentinel) {
        while (id < node->Object->Unknown50) {
            if (node == bucket.First) { node = set->Sentinel; break; }
            node = node->Previous;
        }
        if (node != set->Sentinel && node->Object->Unknown50 < id) node = set->Sentinel;
    }
    engine::lua::Initialize_Bool_Header(result);
    result->RefCount = 0;
    result->Value = node != set->Sentinel;
    return Return_Variable(self, result);
}
REIMPL_REPLACE(0x1404d48c0, leaf::AIFreeStoreClass_Is_Object_On_Free_Store);

LuaTable* GameObjectWrapper_Cinematic_Hyperspace_In(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    auto* mode = game::Active_Game_Mode();
    const auto mode_type = mode ? mode->Get_Sub_Mode_Type() : *engine::modes::Manager_Field<game::SubGameModeType,0x1c>();
    if (mode_type != game::SubGameModeType::Space) {
        Script_Error(script, Text(0x14089f680));
        return nullptr;
    }
    if (Param_Count(params) < 1) {
        Script_Error(script, Text(0x14089f6e0));
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(0x14089f760));
        return nullptr;
    }
    Add_Ref(value);
    // cvttsd2si is 64-bit, followed by truncation to the low 32 bits.
    const auto rounded = _mm_cvttsd_si64(_mm_set_sd(static_cast<LuaNumber*>(value)->Value + 0.5));
    auto* object = self->Object;
    auto* type = static_cast<ObjectTypeFields*>(object->Type);
    if (reinterpret_cast<ObjectInterfaceFields*>(object)->Locomotor_Index == 0xff) {
        Script_Error(script, Text(0x14089f7c0), type->Name.c_str());
        Release(value);
        return nullptr;
    }
    if (type->Hyperspace_Enabled) {
        auto* locomotor = static_cast<game::LocomotorInterface*>(object->Get_Interface(1));
        if (locomotor->VTable->Can_Hyperspace(locomotor)) {
            locomotor->VTable->Hyperspace_In(locomotor, static_cast<std::int32_t>(rounded));
        }
    }
    Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x140574e50, leaf::GameObjectWrapper_Cinematic_Hyperspace_In);

LuaTable* GameObjectWrapper_Force_Test_Space_Conflict(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    auto* planet = self->Object;
    if (planet == nullptr) return nullptr;
    GameObjectClass* fleet = nullptr;
    if (reinterpret_cast<ObjectInterfaceFields*>(planet)->Fleet_Index != 0xff) {
        fleet = planet;
        planet = planet->Unknown2B0;
        if (planet == nullptr) return nullptr;
    } else {
        if (reinterpret_cast<ObjectInterfaceFields*>(planet)->Planet_Index == 0xff) {
            Script_Error(script, Text(0x1408a0280), static_cast<ObjectTypeFields*>(planet->Type)->Name.c_str());
            return nullptr;
        }
        auto* data = reinterpret_cast<PlanetFields*>(planet->PlanetaryData);
        if (data->Fleet_Count > 0) fleet = data->Fleets[0];
    }
    if (reinterpret_cast<ObjectInterfaceFields*>(planet)->Planet_Index == 0xff || fleet == nullptr ||
        reinterpret_cast<ObjectInterfaceFields*>(fleet)->Fleet_Index == 0xff) return nullptr;
    auto* behavior = static_cast<FleetBehaviorFields*>(fleet->Get_Interface(4));
    if (behavior == nullptr) return nullptr;
    leaf::Detach_Fleet_At_Planet_ZE(behavior, behavior->Owner, planet);
    if (!static_cast<bool>(leaf::Attach_Fleet_To_Planet_XL(behavior, behavior->Owner, planet, std::int32_t{-2}, false))) return nullptr;
    void* locomotor = fleet->Get_Interface(1);
    if (locomotor == nullptr) return nullptr;
    leaf::Prepare_Nearby_Fleet_Conflict_YY(locomotor, fleet, planet);
    leaf::Initiate_Space_Conflict_YE(fleet->Mode, planet, fleet->OwnerIndex, std::int32_t{-1}, nullptr, false);
    auto* status = static_cast<GenericSignalStatusFields*>(game_stl::Game_New(sizeof(GenericSignalStatusFields)));
    if (status != nullptr) {
        Construct_Blocking_Status(status);
        reimpl::use_original_vtable(status, 0x14089a6d8);
        status->Target = nullptr;
        status->Listener_VTable = reimpl::at<void>(0x14089a788);
        status->Signalled = false;
    }
    // The original dereferences status even when allocation failed.
    status->Pool_Index = 0x827;
    Change_Target_And_Register_Signal_CP(status, self, static_cast<SignalGeneratorClass*>(planet), 0x12);
    return Return_Variable(self, reinterpret_cast<LuaVar*>(status));
}
REIMPL_REPLACE(0x140576db0, leaf::GameObjectWrapper_Force_Test_Space_Conflict);

LuaTable* PlayerWrapper_Get_Difficulty(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    auto* difficulty = reinterpret_cast<PlayerFields*>(self->Player)->Difficulty;
    const std::int32_t level = difficulty ? difficulty->Level : 1;
    auto* value = static_cast<LuaString*>(game_stl::Game_New(sizeof(LuaString)));
    if (value == nullptr) return nullptr;
    game_stl::String temporary;
    auto* name = game::Difficulty_Level_Types()->Enum_To_String(&temporary, level);
    value->RefCount = 0;
    engine::lua::Initialize_String_Header(value);
    Copy_String_Construct(&value->Value, name);
    auto* result = Alloc_Lua_Table();
    Push(result, value);
    game_stl::Tidy(&temporary);
    return result;
}
REIMPL_REPLACE(0x140602060, leaf::PlayerWrapper_Get_Difficulty);

LuaTable* GameObjectTypeWrapper_Get_Tactical_Build_Cost(GameObjectTypeWrapper* self, LuaScriptClass*, LuaTable*) {
    auto* value = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (value == nullptr) return nullptr;
    const auto cost = Int32_9F8_Or_9FC_Entry(self->Type);
    value->RefCount = 0;
    engine::lua::Initialize_Number_Header(value);
    value->Value = static_cast<double>(static_cast<float>(cost));
    return Return_Variable(self,value);
}
REIMPL_REPLACE(0x1406059a0, leaf::GameObjectTypeWrapper_Get_Tactical_Build_Cost);

LuaTable* GameObjectTypeWrapper_Is_Hero(GameObjectTypeWrapper* self, LuaScriptClass*, LuaTable*) {
    auto* hero = static_cast<HeroFields*>(Resolve_Target_Or_Self_Entry(self->Type));
    const bool is_hero = hero != nullptr && (hero->Named_Hero != 0 || hero->Hero != 0);
    auto* value = New_Bool(is_hero);
    if (value == nullptr) return nullptr;
    return Return_Variable(self,value);
}
REIMPL_REPLACE(0x140606520, leaf::GameObjectTypeWrapper_Is_Hero);
} // namespace leaf
