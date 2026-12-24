#include "game/lua/script/hint_objects.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include <memory>
#include <string>
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/players/registry_access.hpp"
#include "game/lua/lua_av/leaf_api_lua_av.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"

namespace {
using namespace luascript;
// Partial layouts: offsets read by the eight original bindings below.
struct TypeFields {
    std::uint8_t Pad00[0xf8];
    game_stl::String Name;
    std::uint8_t Pad118[0x1648 - 0x118];
    std::uint64_t Categories;
};
static_assert(offsetof(TypeFields, Name) == 0xf8);
static_assert(offsetof(TypeFields, Categories) == 0x1648);
struct ObjectMarkers {
    std::uint8_t Pad00[0x333];
    std::uint8_t Locomotor_Index;
    std::uint8_t Pad334[0x348 - 0x334];
    std::uint8_t Team_Index;
    std::uint8_t Pad349[0x36f - 0x349];
    std::uint8_t Excluded_Station_Index;
    std::uint8_t Pad370[0x38e - 0x370];
    std::uint8_t Station_Index;
};
static_assert(offsetof(ObjectMarkers, Locomotor_Index) == 0x333);
static_assert(offsetof(ObjectMarkers, Team_Index) == 0x348);
static_assert(offsetof(ObjectMarkers, Excluded_Station_Index) == 0x36f);
static_assert(offsetof(ObjectMarkers, Station_Index) == 0x38e);
struct PlayerFields {
    std::uint8_t Pad00[0x28];
    game_stl::WString Name;
    std::uint8_t Pad48[4];
    std::int32_t Id;
    std::uint8_t Pad50[0x360 - 0x50];
    void* AI;
};
static_assert(offsetof(PlayerFields, Name) == 0x28);
static_assert(offsetof(PlayerFields, Id) == 0x4c);
static_assert(offsetof(PlayerFields, AI) == 0x360);
struct ModeFields {
    std::uint8_t Pad00[0x18];
    void* Object_Manager;
    std::uint8_t Pad20[0x20];
    void* Bombardment_Manager;
};
static_assert(offsetof(ModeFields, Object_Manager) == 0x18);
static_assert(offsetof(ModeFields, Bombardment_Manager) == 0x40);
// Intrusive ring: the stored member points to GameObjectClass's +0x18 base.
struct ObjectNode {
    ObjectNode* Previous;
    ObjectNode* Next;
    void* Chain;
    MultiLinkedListMember* Member;
};
static_assert(offsetof(ObjectNode, Next) == 8);
static_assert(offsetof(ObjectNode, Member) == 0x18);
struct ObjectRing {
    std::uint8_t Pad00[8];
    ObjectNode Sentinel;
};
static_assert(offsetof(ObjectRing, Sentinel) == 8);
struct AIContext {
    std::uint8_t Pad00[0x28];
    std::uint8_t Signal_Listener;
};
static_assert(offsetof(AIContext, Signal_Listener) == 0x28);
struct AIExecutionFields {
    std::uint8_t Pad00[0x38];
    AIContext* Context;
};
static_assert(offsetof(AIExecutionFields, Context) == 0x38);
struct AIModeFields {
    std::uint8_t Pad00[0x50];
    AIExecutionFields* Execution;
};
static_assert(offsetof(AIModeFields, Execution) == 0x50);
struct BudgetFields {
    std::uint8_t Pad00[0x28];
    void* Owner;
};
static_assert(offsetof(BudgetFields, Owner) == 0x28);
struct BudgetBlockFields {
    std::uint8_t Pad00[0x30];
    bool Spendable;
    std::uint8_t Pad31[7];
    void* Owner;
    float Amount;
};
static_assert(offsetof(BudgetBlockFields, Spendable) == 0x30);
static_assert(offsetof(BudgetBlockFields, Owner) == 0x38);
static_assert(offsetof(BudgetBlockFields, Amount) == 0x40);
bool Is(LuaVar* v, std::uintptr_t type) { return v != nullptr && Is_Kind_Of(v, type); }
std::int32_t Mode() {
    auto* mode = game::Active_Game_Mode();
    return mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
}
ObjectMarkers* Markers(GameObjectClass* object) { return reinterpret_cast<ObjectMarkers*>(object); }
TypeFields* Object_Type(GameObjectClass* object) { return static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(object)); }
void* Signal(AIContext* context) { return context ? &context->Signal_Listener : nullptr; }
void Connect(GameObjectClass* object, AIContext* context, std::int32_t kind) {
    auto* signal = object ? static_cast<SignalGeneratorClass*>(object) : nullptr;
    void* listener = Signal(context);
    void* generator = statics::Signal_Generator();
    leaf::Attach_Signal_If_Present_QP(generator, signal, listener, kind);
}
// Push also accepts null in Find_All_Objects_With_Hint's original SmartPtr path.
void Push_Nullable(LuaTable* table, LuaVar* var) {
    if (var) { Push(table, var); return; }
    LuaVar* temporary = nullptr;
    if (table->Value.Last == table->Value.End) {
        Emplace_Reallocate(&table->Value, table->Value.Last, &temporary);
    } else {
        *table->Value.Last++ = nullptr;
    }
}
} // namespace

namespace leaf {
using namespace luascript;
LuaTable* GameObjectWrapper_Cancel_Hyperspace(GameObjectWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Object && Mode() == 2 && Markers(self->Object)->Locomotor_Index != 0xff) {
        auto* locomotor = static_cast<game::LocomotorInterface*>(self->Object->Get_Interface(1));
        locomotor->VTable->Cancel_Hyperspace(locomotor);
    }
    return nullptr;
}
REIMPL_REPLACE(0x140574b90, leaf::GameObjectWrapper_Cancel_Hyperspace);

LuaTable* GameObjectWrapper_Is_Category(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "GameObjectWrapper::Is_Category -- invalid number of parameters. Expected 1, got %d.", count); return nullptr; }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaString)) { Script_Error(script, "GameObjectWrapper::Is_Category -- parameter 1 is not a valid string."); return nullptr; }
    Add_Ref(var);
    auto* text = static_cast<LuaString*>(var);
    std::uint64_t mask;
    LuaTable* result = nullptr;
    if (game::Game_Object_Category_Types()->String_To_Enum(&text->Value, &mask)) {
        // Allocate before querying the type, including the original allocation-failure path.
        auto* value = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
        if (value) {
            auto* type = Object_Type(self->Object);
            value->RefCount = 0;
            engine::lua::Initialize_Bool_Header(value);
            value->Value = (mask & type->Categories) != 0;
        }
        result = Return_Variable(self, value);
    } else {
        Script_Error(script, "GameObjectWrapper::Is_Category -- unrecognized category %s.", text->Value.c_str());
    }
    Release(var);
    return result;
}
REIMPL_REPLACE(0x14057b7e0, leaf::GameObjectWrapper_Is_Category);

LuaTable* GameObjectWrapper_Lock_Current_Orders(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (!self->Object) return nullptr;
    auto* player = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), self->Object->OwnerIndex));
    if (!player) return nullptr;
    if (!tiny::Qword_Field_Nonzero<0x360>(player)) {
        Script_Error(script, "GameObjectWrapper::Lock_Current_Orders - object %s does not belong to an AI player; cannot lock.", Object_Type(self->Object)->Name.c_str());
        return nullptr;
    }
    const auto mode_type = Mode();
    auto* ai_mode = static_cast<AIModeFields*>(leaf::Find_Current_Global_Child_ST(player->AI, mode_type));
    AIContext* context = ai_mode->Execution->Context;
    auto* locomotor = static_cast<game::LocomotorInterface*>(self->Object->Get_Interface(1));
    if (!locomotor) {
        Script_Error(script, "GameObjectWrapper::Lock_Current_Orders - %s is immobile; locking not supported.", static_cast<TypeFields*>(self->Object->Type)->Name.c_str());
        return nullptr;
    }
    if (Markers(self->Object)->Team_Index != 0xff && Mode() != 2 && !locomotor->VTable->Unknown_Slot_70(locomotor)) {
        void* team = self->Object->Get_Interface(0x16);
        if (!team) return nullptr;
        for (std::int32_t index = 0; index < collision::Interface_Member_Count(team); ++index) {
            auto* object = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, index));
            if (!object) continue;
            if (static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(object))) {
                Script_Message(script, "GameObjectWrapper::Lock_Current_Orders - %s is already locked.  Script cannot stack locks.", static_cast<TypeFields*>(object->Type)->Name.c_str());
            } else {
                leaf::Lock_Current_Orders_ZH(object, true);
                Connect(object, context, 10);
                Connect(object, context, 11);
            }
        }
        return nullptr;
    }
    if (locomotor->VTable->Unknown_Slot_69(locomotor)) {
        auto* object = self->Object->Unknown2B0;
        if (!object) return nullptr;
        if (static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(object))) {
            Script_Message(script, "GameObjectWrapper::Lock_Current_Orders - %s is already locked.  Script cannot stack locks.", Object_Type(object)->Name.c_str());
        } else {
            leaf::Lock_Current_Orders_ZH(object, true);
            Connect(object, context, 10);
            Connect(object, context, 11);
        }
    } else {
        if (static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(self->Object))) {
            Script_Message(script, "GameObjectWrapper::Lock_Current_Orders - %s is already locked.  Script cannot stack locks.", Object_Type(self->Object)->Name.c_str());
        } else {
            leaf::Lock_Current_Orders_ZH(self->Object, true);
            Connect(self->Object, context, 10);
            Connect(self->Object, context, 11);
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14057cd40, leaf::GameObjectWrapper_Lock_Current_Orders);

LuaTable* PlayerWrapper_Get_Space_Station(PlayerWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (!self->Player) return nullptr;
    if (Mode() != 2) { Script_Error(script, "PlayerWrapper::Get_Space_Station -- this command may only be used in space mode."); return nullptr; }
    auto* owners = ::players::Primary_Field<game_stl::Vector<void*>>();
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(owners->size()); ++index) {
        auto* player = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(owners, index));
        if (!player || !Flag_Table_Is_Clear_For_Entry(player, self->Player)) continue;
        auto* mode = reinterpret_cast<ModeFields*>(game::Active_Game_Mode());
        auto* ring = static_cast<ObjectRing*>(Record72_At_Index_Entry(mode->Object_Manager, player->Id));
        for (ObjectNode* node = ring->Sentinel.Next; node != &ring->Sentinel; node = node->Next) {
            auto* object = static_cast<GameObjectClass*>(node->Member);
            if (!object || Markers(object)->Station_Index == 0xff || Markers(object)->Excluded_Station_Index != 0xff) continue;
            auto* wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(object, script, true));
            if (!wrapper) return nullptr;
            LuaTable* result = Alloc_Lua_Table();
            Push(result, wrapper);
            return result;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1406021c0, leaf::PlayerWrapper_Get_Space_Station);

LuaTable* PlayerWrapper_Get_Name(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
 if(!self->Player)return nullptr;
 // The existing converter placement-constructs a standard-library string.
 alignas(std::string) unsigned char storage[sizeof(std::string)];
 auto* temporary=static_cast<std::string*>(Construct_Utf8_From_Wide_BV(storage,reinterpret_cast<PlayerFields*>(self->Player)->Name.c_str()));
 auto destroy=[](std::string* value){value->~basic_string();};
 std::unique_ptr<std::string,decltype(destroy)> owner(temporary,destroy);
 return Return_Variable(self,static_cast<LuaString*>(engine::lua::New_String_Copy(temporary)));
}
REIMPL_REPLACE(0x140602da0, leaf::PlayerWrapper_Get_Name);

LuaTable* PlayerWrapper_Remove_Orbital_Bombardment(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Player) return nullptr;
    if (Mode() != 1) { Script_Error(script, "PlayerWrapper::Remove_Orbital_Bombardment -- orbital bombardment is only relevant to land mode (which this mode isn't)!"); return nullptr; }
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "PlayerWrapper::Remove_Orbital_Bombardment -- invalid number of parameters.  Expected 1, got %d.", count); return nullptr; }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaBool)) { Script_Error(script, "PlayerWrapper::Remove_Orbital_Bombardment -- invalid type for parameter 1.  Expected boolean."); return nullptr; }
    Add_Ref(var);
    void* manager = reinterpret_cast<ModeFields*>(game::Active_Game_Mode())->Bombardment_Manager;
    if (manager) Set_Record72_Byte00_If_In_Range_Entry(manager, reinterpret_cast<PlayerFields*>(self->Player)->Id,
        static_cast<std::uint8_t>(!static_cast<LuaBool*>(var)->Value));
    Release(var);
    return nullptr;
}
REIMPL_REPLACE(0x140604860, leaf::PlayerWrapper_Remove_Orbital_Bombardment);

LuaTable* LuaFindAllHintsCommandClass_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    const auto count = params ? Param_Count(params) : 0;
    if (count != 1) {
        Script_Error_VR(script, "Find_All_Objects_With_Hint -- invalid number of parameters.  Expected 1, got %d.",
                        static_cast<int>(count));
        return nullptr;
    }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaString)) { Script_Error_VR(script, "Find_All_Objects_With_Hint -- invalid type for parameter 1.  Expected string."); return nullptr; }
    Add_Ref(var);
    return engine::lua::With_Reference(var,[&]()->LuaTable* {
        LuaTable* found = Alloc_Lua_Table();
        if (found) Add_Ref(found);
        return engine::lua::With_Reference(found,[&]()->LuaTable* {
            auto* mode = reinterpret_cast<ModeFields*>(game::Active_Game_Mode());
            const auto* name = static_cast<LuaString*>(var)->Value.c_str();
            engine::lua::Visit_Hints(mode ? mode->Object_Manager : nullptr, name, [&](GameObjectClass* object) {
                auto* wrapper = static_cast<LuaVar*>(Wrap_Game_Object_RP(object, script, true));
                if (wrapper) Add_Ref(wrapper);
                engine::lua::With_Reference(wrapper, [&]{ Push_Nullable(found, wrapper); });
                return true;
            });
            return Return_Variable(nullptr,found);
        });
    });
}
REIMPL_REPLACE(0x1406a2860, leaf::LuaFindAllHintsCommandClass_Function_Call);

LuaTable* BudgetWrapper_Wait_For_Unallocated_Resources(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, "BudgetWrapper::Wait_For_Unallocated_Resources -- Invalid number of parameters: %d should be 1.\n", count); return nullptr; }
    LuaVar* var = Param(params, 0);
    if (!Is(var, luascript::type_info::kLuaNumber)) { Script_Error(script, "BudgetWrapper::Wait_For_Uncallocated_Resources -- Invalid parameter type for parameter 1.  Should be number.\n"); return nullptr; }
    auto* block = static_cast<LuaVar*>(Factory_BudgetBlockStatus(0x80f));
    const float amount = static_cast<float>(static_cast<LuaNumber*>(var)->Value);
    void* owner = reinterpret_cast<BudgetFields*>(self)->Owner;
    Set_Ref_Field_28(block, self);
    auto* fields = reinterpret_cast<BudgetBlockFields*>(block);
    fields->Owner = owner;
    fields->Spendable = false;
    fields->Amount = amount;
    LuaTable* result = Alloc_Lua_Table();
    Push(result, block);
    return result;
}
REIMPL_REPLACE(0x1406bda60, leaf::BudgetWrapper_Wait_For_Unallocated_Resources);
} // namespace leaf
