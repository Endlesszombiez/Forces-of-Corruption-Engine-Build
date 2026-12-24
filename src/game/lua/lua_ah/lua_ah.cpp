#include "game/ai/targeting_priority_manager.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/lua/lua_ah/leaf_api_lua_ah.hpp"

#include <cstddef>
#include <cstdint>
#include <emmintrin.h>

#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_b/flagship_data_pack.hpp"
#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"

namespace leaf {
namespace {
using namespace luascript;

const char* Text(std::uintptr_t address) { return reimpl::at<const char>(address); }
bool Is_Argument(LuaVar* value, std::uintptr_t type) {
    return value != nullptr && Is_Kind_Of(value, type);
}
bool Wrong_Count(LuaScriptClass* script, LuaTable* params, std::uintptr_t message) {
    const auto count = Param_Count(params);
    if (count == 1) return false;
    Script_Error(script, Text(message), count);
    return true;
}

// Unknown330 is the object's byte-indexed behavior table, stored as int16s
// in the shared declaration. Each test below uses the original byte width.
std::uint8_t Behavior_Byte(const GameObjectClass* object, std::size_t byte_index) {
    const auto word = static_cast<std::uint16_t>(object->Unknown330[byte_index / 2]);
    return static_cast<std::uint8_t>(word >> ((byte_index % 2) * 8));
}

struct PlayerFields {
    std::uint8_t Padding00[0x4c];
    std::int32_t Index;
    std::uint8_t Padding50[0x18];
    const std::string* Name;
};
static_assert(offsetof(PlayerFields, Index) == 0x4c);
static_assert(offsetof(PlayerFields, Name) == 0x68);

struct Color3 { float R, G, B; };
struct Color4 { float R, G, B, A; };
static_assert(sizeof(Color3) == 12);
static_assert(sizeof(Color4) == 16);

struct FleetInterfaceFields {
    std::uint8_t Padding00[0x28];
    void* Owner;
};
static_assert(offsetof(FleetInterfaceFields, Owner) == 0x28);

// Only the nonvirtual object-manager link is needed from the active mode.
struct ModeFields {
    std::uint8_t Padding00[0x18];
    void* Object_Manager;
};
static_assert(offsetof(ModeFields, Object_Manager) == 0x18);

void Remove_From_Selection(GameObjectClass* object) {
    auto* mode = *engine::modes::Manager_Field<ModeFields*,0x38>();
    leaf::Detach_Player_Membership_RH(mode->Object_Manager, object, object->OwnerIndex, true);
}
} // namespace

luascript::LuaTable* GameObjectWrapper_Has_Garrison(GameObjectWrapper* self, LuaScriptClass*, LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    if (Behavior_Byte(object, 0x51) == 0xff && Behavior_Byte(object, 0x52) == 0xff &&
        Behavior_Byte(object, 0x58) == 0xff) {
        return Return_Variable(self, New_Bool(false));
    }
    // The data pointer is tested before allocation, then reloaded afterwards.
    const bool has_data = object->FlagshipData != nullptr;
    LuaBool* result = New_Bool(false);
    if (result == nullptr) return nullptr;
    if (has_data) result->Value = self->Object->FlagshipData->Objects.ActiveCount > 0;
    LuaTable* table = Alloc_Lua_Table();
    Push(table, result);
    return table;
}
REIMPL_REPLACE(0x14057a260, leaf::GameObjectWrapper_Has_Garrison);

luascript::LuaTable* GameObjectWrapper_Destroy_Contained_Objects(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    if (Wrong_Count(script, params, 0x14089da40)) return nullptr;
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(0x14089dab0));
        return nullptr;
    }
    Add_Ref(value);
    if (Behavior_Byte(self->Object, 6) == 0xff) {
        Script_Error(script, Text(0x14089db10));
    } else {
        void* fleet = self->Object->Get_Interface(4);
        if (fleet != nullptr) {
            std::int32_t count = static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0, 0x18>(fleet, self->Object));
            // cvttsd2si produces INT_MIN for NaN and out-of-range input.
            // Constants in .rdata: 0x140854f30 = 1.0, 0x140854fb0 = 0.5.
            const double wanted = (1.0 - static_cast<LuaNumber*>(value)->Value) * static_cast<double>(count) + 0.5;
            const std::int32_t converted = _mm_cvttsd_si32(_mm_set_sd(wanted));
            if (converted < 0 || converted <= count) {
                const std::int32_t retained = converted < 0 ? 0 : converted;
                while (count > retained) {
                    --count;
                    const auto index = foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, count);
                    void* object = leaf_h::Holder_Pointer_At_Or_Null(fleet,
                        reinterpret_cast<leaf_h::PointerHolderOwner*>(self->Object), static_cast<std::uint32_t>(index));
                    if (object == nullptr) break;
                    auto* fields = static_cast<FleetInterfaceFields*>(fleet);
                    leaf::Remove_Fleet_Contained_Object_AAF(fleet, fields->Owner, object);
                    leaf::Destroy_Object_ZI(object, true);
                }
            }
        }
    }
    Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x140575410, leaf::GameObjectWrapper_Destroy_Contained_Objects);

luascript::LuaTable* GameObjectWrapper_Set_Selectable(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (Wrong_Count(script, params, 0x14089d380)) return nullptr;
    if (self->Object == nullptr) {
        Script_Message(script, "GameObjectWrapper::Set_Selectable -- this object is dead!");
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x14089d420));
        return nullptr;
    }
    Add_Ref(value);
    if (self->Object->Get_Interface(2) == nullptr) {
        Script_Message(script, "GameObjectWrapper::Set_Selectable -- this object is is not selectable!");
        Release(value);
        return nullptr;
    }
    Remove_From_Selection(self->Object);
    if (Behavior_Byte(self->Object, 0x18) != 0xff) {
        void* team = self->Object->Get_Interface(0x16);
        if (team == nullptr) {
            Release(value);
            return nullptr;
        }
        for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
            auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
            if (member != nullptr && member->SelectionData != nullptr) {
                Remove_From_Selection(member);
                member->SelectionData->Flag38 = static_cast<LuaBool*>(value)->Value;
            }
        }
    }
    self->Object->SelectionData->Flag38 = static_cast<LuaBool*>(value)->Value;
    Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x140580530, leaf::GameObjectWrapper_Set_Selectable);

luascript::LuaTable* GameObjectWrapper_Set_Targeting_Priorities(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) {
        Script_Message(script, "GameObjectWrapper::Set_Targeting_Priorities - object is already dead.");
        return nullptr;
    }
    if (Wrong_Count(script, params, 0x14089bb60)) return nullptr;
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(0x14089bbd0));
        return nullptr;
    }
    Add_Ref(value);
    auto* name = static_cast<LuaString*>(value);
    void* priorities = static_cast<void*>(leaf::Find_Uppercase_Name_UU(*&engine::ai::Targeting_Priority_Registry_Slot(), &name->Value));
    if (priorities == nullptr) {
        Script_Error(script, Text(0x14089bc30), name->Value.c_str());
    } else {
        void* targeting = self->Object->Get_Interface(9);
        if (targeting != nullptr) statics::Set_Nested_Pointer<0xf0, 0x160>(static_cast<std::uint8_t*>(targeting), priorities);
        if (Behavior_Byte(self->Object, 0x18) != 0xff) {
            void* team = self->Object->Get_Interface(0x16);
            // There is deliberately no null check on the team interface.
            for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                if (member != nullptr) {
                    targeting = member->Get_Interface(9);
                    if (targeting != nullptr) statics::Set_Nested_Pointer<0xf0, 0x160>(static_cast<std::uint8_t*>(targeting), priorities);
                }
            }
        }
    }
    Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x1405808f0, leaf::GameObjectWrapper_Set_Targeting_Priorities);

luascript::LuaTable* GameObjectWrapper_Change_Owner(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (Wrong_Count(script, params, 0x14089d520)) return nullptr;
    if (self->Object == nullptr) {
        Script_Message(script, "GameObjectWrapper::Change_Owner -- this object is dead!");
        return nullptr;
    }
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kPlayerWrapper)) {
        Script_Error(script, Text(0x14089d5b0));
        return nullptr;
    }
    Add_Ref(value);
    if (Behavior_Byte(self->Object, 5) != 0xff) {
        void* planet = self->Object->Get_Interface(3);
        if (planet != nullptr) {
            auto* player = reinterpret_cast<PlayerFields*>(static_cast<PlayerWrapper*>(value)->Player);
            leaf::Change_Planet_Faction_AAV(planet, self->Object, const_cast<void*>(static_cast<const void*>(player->Name)));
        }
    } else {
        auto* player = reinterpret_cast<PlayerFields*>(static_cast<PlayerWrapper*>(value)->Player);
        leaf::Change_Object_Owner_ZH(self->Object, player->Index, static_cast<void*>(nullptr));
        if (Behavior_Byte(self->Object, 0x3f) != 0xff) {
            auto* owner = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(
                ::players::Primary_Field<void>(), self->Object->OwnerIndex));
            const std::string* name = owner != nullptr ? owner->Name : nullptr;
            const std::uint32_t animation = Find_Named_Id_Case_Insensitive_BZ(self->Object->Type, name);
            // Preserve the original -1 comparison, even though the recovered
            // name lookup's missing-value result is 0xffff.
            if (animation != 0xffffffffu) {
                leaf::Change_Object_Animation_YF(self->Object, std::int32_t{0}, animation, true,
                    0.0f, 1.0f, std::int32_t{0}, std::int32_t{0}, false, false);
            }
            void* coloring = self->Object->Get_Interface(0x3d);
            if (coloring != nullptr) {
                Color3 original;
                leaf::Compute_Owner_Color_UA(coloring, reinterpret_cast<float *>(&original));
                Color3 color = original;
                if (self->Object->Unknown2A0 != nullptr) {
                    leaf::Set_Model_Color_WL(self->Object->Unknown2A0, reinterpret_cast<const float*>(&color), std::uint8_t{0});
                }
                Color4 opaque{color.R, color.G, color.B, 1.0f};
                leaf::Set_Mesh_Additive_PH(coloring, &opaque);
                leaf::Set_Additive_UV_Offset_NV(coloring, 1.0f);
                tiny::Do_Nothing(); // 0x1401f9440: the original Color3 destructor.
            }
        }
    }
    Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x140574bf0, leaf::GameObjectWrapper_Change_Owner);
} // namespace leaf
