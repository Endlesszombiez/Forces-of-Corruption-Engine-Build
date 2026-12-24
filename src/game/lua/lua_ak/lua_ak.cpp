#include "game/foundation/hardpoint_database.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/players/registry_access.hpp"
#include "game/lua/lua_ak/leaf_api_lua_ak.hpp"

#include <cstddef>
#include <cstdint>
#include "game/collision/collision_common.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

namespace leaf {
namespace {
using namespace luascript;

// Partial layouts used by these bindings; original field names are unknown.
struct IndigenousEntry {
    std::uint64_t Unknown00;
    void* Type;
    std::int32_t Weight;
    std::uint32_t Unknown14;
};
static_assert(sizeof(IndigenousEntry) == 0x18);
static_assert(offsetof(IndigenousEntry, Type) == 8);
static_assert(offsetof(IndigenousEntry, Weight) == 0x10);
struct TypeFields {
    std::uint8_t Unknown00[0xf8];
    game_stl::String Name;
    std::uint8_t Unknown118[0xc48 - 0x118];
    std::int32_t Projectile_Count;
    std::uint8_t UnknownC4C[0x20c8 - 0xc4c];
    IndigenousEntry* Indigenous_First;
    IndigenousEntry* Indigenous_Last;
};
static_assert(offsetof(TypeFields, Name) == 0xf8);
static_assert(offsetof(TypeFields, Projectile_Count) == 0xc48);
static_assert(offsetof(TypeFields, Indigenous_First) == 0x20c8);
static_assert(offsetof(TypeFields, Indigenous_Last) == 0x20d0);
struct PlayerFields {
    std::uint8_t Unknown00[0x68];
    void* Affiliation;
};
static_assert(offsetof(PlayerFields, Affiliation) == 0x68);
struct HardPointTypeFields {
    std::uint8_t Unknown00[0x4d];
    std::uint8_t Destructible;
    std::uint8_t Unknown4E[0xa0 - 0x4e];
    game_stl::String Name;
    std::uint8_t UnknownC0[0x210 - 0xc0];
    void* Projectile_Type;
};
static_assert(offsetof(HardPointTypeFields, Destructible) == 0x4d);
static_assert(offsetof(HardPointTypeFields, Name) == 0xa0);
static_assert(offsetof(HardPointTypeFields, Projectile_Type) == 0x210);
struct HardPointFields {
    std::uint8_t Unknown00[0x20];
    HardPointTypeFields* Type;
    float Health;
};
static_assert(offsetof(HardPointFields, Type) == 0x20);
static_assert(offsetof(HardPointFields, Health) == 0x28);

bool Is_Argument(LuaVar* var, std::uintptr_t type) {
    return var != nullptr && Is_Kind_Of(var, type);
}

// Unlike Push, this inlined SmartPtr sequence accepts a null wrapper.
void Push_Nullable(LuaTable* table, LuaVar* value) {
    LuaVar* temporary = value;
    if (temporary != nullptr) Add_Ref(temporary);
    if (table->Value.Last != table->Value.End) {
        *table->Value.Last = temporary;
        if (temporary != nullptr) Add_Ref(temporary);
        ++table->Value.Last;
    } else {
        Emplace_Reallocate(&table->Value, table->Value.Last, &temporary);
    }
    if (temporary != nullptr) Release(temporary);
}

void Apply_Script_Damage(GameObjectClass* object, LuaNumber* amount, const char* hard_point) {
    leaf::Take_Damage_ZT(object, std::uint32_t{0}, static_cast<float>(amount->Value),
        nullptr, hard_point, nullptr, nullptr,
        std::uint8_t{0}, std::uint8_t{0}, std::uint32_t{0xffffffff}, std::int32_t{0},
        nullptr, std::uint8_t{0}, nullptr);
}
} // namespace

LuaTable* GameObjectWrapper_Attach_Particle_Effect(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const auto count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, "GameObjectWrapper::Attach_Particle_Effect -- Invalid number of parameters.  Expected 1 or 2, got %d.", count);
        return nullptr;
    }
    LuaVar* type_var = Param(params, 0);
    if (Is_Argument(type_var, luascript::type_info::kGameObjectTypeWrapper)) Add_Ref(type_var);
    else type_var = nullptr;
    LuaVar* name_var = Param(params, 0);
    if (Is_Argument(name_var, luascript::type_info::kLuaString)) Add_Ref(name_var);
    else name_var = nullptr;
    LuaTable* result = nullptr;
    TypeFields* type = nullptr;
    if (type_var != nullptr) {
        type = reinterpret_cast<TypeFields*>(tiny::Get_Qword_Field<0x28>(type_var));
    } else if (name_var != nullptr) {
        type = static_cast<TypeFields*>(Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),
            reinterpret_cast<const std::string*>(&static_cast<LuaString*>(name_var)->Value)));
    } else {
        Script_Error(script, "GameObjectWrapper::Attach_Particle_Effect -- Invalid type for parameter 1.  Expected type or type name.");
        goto cleanup;
    }
    if (type == nullptr) {
        Script_Error(script, "GameObjectWrapper::Attach_Particle_Effect -- Unknown game object type supplied.");
    } else {
        GameObjectClass* effect = nullptr;
        if (Param_Count(params) == 2) {
            LuaVar* bone_var = Param(params, 1);
            if (!Is_Argument(bone_var, luascript::type_info::kLuaString)) {
                Script_Error(script, "GameObjectWrapper::Attach_Particle_Effect -- Invalid type for parameter 2. Expected string.");
                goto cleanup;
            }
            Add_Ref(bone_var);
            effect = static_cast<GameObjectClass*>(leaf::Create_Attached_Effect_AAA(self->Object, type,
                static_cast<LuaString*>(bone_var)->Value.c_str()));
            Release(bone_var);
        } else {
            effect = static_cast<GameObjectClass*>(leaf::Create_Attached_Effect_AAA(self->Object, type, static_cast<const char*>(nullptr)));
        }
        if (effect == nullptr) {
            Script_Error(script, "GameObjectWrapper::Attach_Particle_Effect -- Failed to create %s.  Some kind of internal game logic error.  Maybe check the logfile?", type->Name.c_str());
        } else {
            auto* wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(effect, script, true));
            result = Return_Variable(self, wrapper);
        }
    }
cleanup:
    if (name_var != nullptr) Release(name_var);
    if (type_var != nullptr) Release(type_var);
    return result;
}
REIMPL_REPLACE(0x140572e90, leaf::GameObjectWrapper_Attach_Particle_Effect);

LuaTable* GameObjectWrapper_Get_Affiliated_Indigenous_Type(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    if ((static_cast<std::uint16_t>(self->Object->Unknown330[2]) >> 8) == 0xff) {
        Script_Error(script, "GameObjectWrapper::Get_Affiliated_Indigenous_Type -- this function only applies to planets.");
        return nullptr;
    }
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, "GameObjectWrapper::Get_Affiliated_Indigenous_Type -- invalid number of parameters.  Expected 1, got %d.", count);
        return nullptr;
    }
    LuaVar* player_var = Param(params, 0);
    if (!Is_Argument(player_var, luascript::type_info::kPlayerWrapper)) {
        Script_Error(script, "GameObjectWrapper::Get_Affiliated_Indigenous_Type -- invalid type for parameter 1.  Expected player.");
        return nullptr;
    }
    Add_Ref(player_var);
    void* player = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(player_var));
    LuaTable* result = nullptr;
    if (player != nullptr) {
        auto* type = static_cast<TypeFields*>(self->Object->Type);
        const auto count_types = static_cast<std::int32_t>(type->Indigenous_Last - type->Indigenous_First);
        void* best_type = nullptr;
        float best_weight = 0.0f;
        auto* players = ::players::Primary_Field<game_stl::Vector<void*>>();
        for (std::int32_t i = 0; i < count_types; ++i) {
            const auto& entry = static_cast<TypeFields*>(self->Object->Type)->Indigenous_First[i];
            void* candidate = entry.Type;
            if (candidate == nullptr) continue;
            const float weight = static_cast<float>(entry.Weight);
            if (best_weight >= weight) continue;
            for (std::int32_t j = 0; j < static_cast<std::int32_t>(players->size()); ++j) {
                auto* other = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(players, j));
                if (other != nullptr && Flag_Table_Is_Clear_For_Entry(other, player) && List_Contains_Pointer(candidate, other->Affiliation)) {
                    best_type = candidate;
                    best_weight = weight;
                    break;
                }
            }
        }
        if (best_type != nullptr) {
            auto* wrapper = static_cast<LuaVar*>(leaf::Create_Type_Wrapper_YD(best_type, script));
            result = Return_Variable(self, wrapper);
        }
    }
    Release(player_var);
    return result;
}
REIMPL_REPLACE(0x140577600, leaf::GameObjectWrapper_Get_Affiliated_Indigenous_Type);

LuaTable* GameObjectWrapper_Get_All_Projectile_Types(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (static_cast<std::uint8_t>(object->Unknown330[12]) != 0xff) {
        object = static_cast<GameObjectClass*>(Get_First_Node_Link(object->TeamData));
        if (object == nullptr) return nullptr;
    }
    LuaTable* types = Alloc_Lua_Table();
    auto* hard_points = static_cast<DynamicVectorClass<void*>*>(self->Object->HardPoints);
    if (hard_points != nullptr) {
        const std::int32_t count = hard_points->Count();
        for (std::int32_t i = 0; i < count; ++i) {
            auto* hard_point = static_cast<HardPointFields*>(Vector_Element_Or_Null(self->Object, i));
            if (hard_point == nullptr) continue;
            auto* type = hard_point->Type;
            // A null hard-point type still reaches the following dereference in the original.
            if (type != nullptr && type->Destructible == 1 && 0.0f >= hard_point->Health) continue;
            if (type->Projectile_Type != nullptr) {
                Push_Nullable(types, static_cast<LuaVar*>(leaf::Create_Type_Wrapper_YD(type->Projectile_Type, script)));
            }
        }
    }
    const auto count = static_cast<TypeFields*>(object->Type)->Projectile_Count;
    for (std::int32_t i = 0; i < count; ++i) {
        void* type = Entry_Value_At_Or_Null(object->Type, i);
        if (type != nullptr) Push_Nullable(types, static_cast<LuaVar*>(leaf::Create_Type_Wrapper_YD(type, script)));
    }
    if (types == nullptr) return nullptr;
    LuaTable* result = Alloc_Lua_Table();
    Push(result, types);
    return result;
}
REIMPL_REPLACE(0x140577890, leaf::GameObjectWrapper_Get_All_Projectile_Types);

LuaTable* GameObjectWrapper_Take_Damage(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, "GameObjectWrapper::Take_Damage -- invalid number of parameters.  Expected 1 or 2, got %d.", count);
        return nullptr;
    }
    if (self->Object == nullptr) {
        Script_Message(script, "GameObjectWrapper::Take_Damage -- this object is dead!");
        return nullptr;
    }
    LuaVar* amount_var = Param(params, 0);
    if (!Is_Argument(amount_var, luascript::type_info::kLuaNumber)) {
        Script_Error(script, "GameObjectWrapper::Take_Damage -- invalid type for parameter 1.  Expected number.");
        return nullptr;
    }
    Add_Ref(amount_var);
    const char* hard_point = nullptr;
    if (Param_Count(params) == 2) {
        LuaVar* name_var = Param(params, 1);
        if (!Is_Argument(name_var, luascript::type_info::kLuaString)) {
            Script_Error(script, "GameObjectWrapper::Take_Damage -- invalid type for parameter 2.  Expected string.");
            Release(amount_var);
            return nullptr;
        }
        Add_Ref(name_var);
        auto* name = static_cast<LuaString*>(name_var);
        auto* type = static_cast<HardPointTypeFields*>(leaf::Lookup_Type_Name_KL(engine::resources::Hardpoints(), &name->Value));
        if (type == nullptr) {
            Script_Error(script, "GameObjectWrapper::Take_Damage -- unknown hard point %s.", name->Value.c_str());
            Release(name_var);
            Release(amount_var);
            return nullptr;
        }
        hard_point = type->Name.c_str();
        Release(name_var);
    }
    if (static_cast<std::uint8_t>(self->Object->Unknown330[12]) == 0xff) {
        Apply_Script_Damage(self->Object, static_cast<LuaNumber*>(amount_var), hard_point);
    } else {
        void* team = self->Object->Get_Interface(0x16);
        if (team != nullptr) {
            for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                if (member != nullptr) Apply_Script_Damage(member, static_cast<LuaNumber*>(amount_var), hard_point);
            }
        }
    }
    Release(amount_var);
    return nullptr;
}
REIMPL_REPLACE(0x140581710, leaf::GameObjectWrapper_Take_Damage);

// Movement request passed to 0x14041fd30; original type/field names unknown.
#pragma pack(push, 4)
struct DivertRequest {
    float Position[4];
    std::uint64_t Reserved10;
    float Unset18[3];
    std::int32_t Kind;
    std::uint64_t Reserved28[4];
    std::uint32_t Flags;
    std::uint64_t Mask;
    float Radius;
    std::uint32_t Reserved58;
    std::uint32_t Reserved5C;
    std::uint32_t Options;
};
#pragma pack(pop)
static_assert(sizeof(DivertRequest) == 0x64);
static_assert(offsetof(DivertRequest, Unset18) == 0x18);
static_assert(offsetof(DivertRequest, Kind) == 0x24);
static_assert(offsetof(DivertRequest, Flags) == 0x48);
static_assert(offsetof(DivertRequest, Mask) == 0x4c);
static_assert(offsetof(DivertRequest, Radius) == 0x54);
static_assert(offsetof(DivertRequest, Options) == 0x60);
struct DivertLocomotorFields {
    std::uint8_t Unknown00[0x1f0];
    void* Coordinator;
};
static_assert(offsetof(DivertLocomotorFields, Coordinator) == 0x1f0);

LuaTable* GameObjectWrapper_Divert(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if ((static_cast<std::uint16_t>(object->Unknown330[1]) >> 8) == 0xff) {
        Script_Error(script, "GameObjectWrapper::Divert -- this object cannot move");
        return nullptr;
    }
    void* coordinator = reinterpret_cast<DivertLocomotorFields*>(object->LocomotorData)->Coordinator;
    const char* warning = nullptr;
    if (coordinator == nullptr) {
        warning = "GameObjectWrapper::Divert -- unable to divert - object %s is between moves.";
    } else {
        const auto count = Param_Count(params);
        if (count - 1 > 1) {
            Script_Error(script, "GameObjectWrapper::Divert -- invalid number of parameters.  Expected 1 or 2, got %d.", static_cast<int>(count));
            return nullptr;
        }
        if (static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(object))) warning = "GameObjectWrapper::Divert -- unable to divert - object %s has had its movement locked.";
    }
    if (warning) {
        auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Message(script, warning, type->Name.c_str());
        return Return_Variable(self, New_Bool(false));
    }
    DivertRequest request{};
    request.Unset18[0] = request.Unset18[1] = request.Unset18[2] = 1e18f; // 0x5d5e0b6b
    request.Kind = 1;
    request.Flags = 0x40;
    request.Mask = 0x3f;
    request.Radius = 1e18f;
    request.Options = 0x1000001;
    if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 0), &request, nullptr))) {
        Script_Error(script, "GameObjectWrapper::Divert -- invalid type for parameter 1; expected something which defines a position");
        return nullptr;
    }
    if (Param_Count(params) == 2) {
        LuaVar* radius = Param(params, 1);
        if (!Is_Argument(radius, luascript::type_info::kLuaNumber)) {
            Script_Error(script, "GameObjectWrapper::Divert -- invalid type for parameter 2; expected number.");
            return nullptr;
        }
        Add_Ref(radius);
        request.Radius = static_cast<float>(static_cast<LuaNumber*>(radius)->Value);
        Release(radius);
    }
    leaf::Remove_Object_From_Formation_ZH(coordinator, self->Object);
    coordinator = reinterpret_cast<DivertLocomotorFields*>(self->Object->LocomotorData)->Coordinator;
    leaf::Queue_Formation_Command_ZJ(coordinator, &request);
    return Return_Variable(self, New_Bool(true));
}
REIMPL_REPLACE(0x140575710, leaf::GameObjectWrapper_Divert);
} // namespace leaf
