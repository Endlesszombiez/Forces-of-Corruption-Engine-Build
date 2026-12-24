#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/ui/modal_state.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/lua/lua_az/leaf_api_lua_az.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/lua/fleet_event.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

namespace leaf {
namespace {
using namespace luascript;

// GetEvent::Params indexes a vector of list headers by context +0x60.
// Each list header stores a sentinel, followed by its element count.
struct EventNode { EventNode* Next; EventNode* Prev; LuaVar* Value; };
static_assert(offsetof(EventNode, Next) == 0);
static_assert(offsetof(EventNode, Prev) == 8);
static_assert(offsetof(EventNode, Value) == 0x10);
static_assert(sizeof(EventNode) == 0x18);
struct EventQueue { EventNode* First; std::uint64_t Count; };
static_assert(offsetof(EventQueue, First) == 0);
static_assert(offsetof(EventQueue, Count) == 8);
static_assert(sizeof(EventQueue) == 0x10);
struct EventFields { std::uint8_t Unknown00[0x40]; EventQueue* First; EventQueue* Last; };
static_assert(offsetof(EventFields, First) == 0x40);
static_assert(offsetof(EventFields, Last) == 0x48);
struct EventContext { std::uint8_t Unknown00[0x60]; std::int32_t Index; };
static_assert(offsetof(EventContext, Index) == 0x60);

// Player fields read by the three player bindings (0x140601cda,
// 0x1406032a1, 0x140603388, 0x14069dd1e).
struct PlayerFields {
    std::uint8_t Unknown00[0x4c]; std::int32_t ID;
    std::uint8_t Unknown50[0x18]; void* Faction;
    std::uint8_t Unknown70[0x14]; std::int32_t Tech_Level;
    std::uint8_t Unknown88[0x2d8]; void* AI;
};
static_assert(offsetof(PlayerFields, ID) == 0x4c);
static_assert(offsetof(PlayerFields, Faction) == 0x68);
static_assert(offsetof(PlayerFields, Tech_Level) == 0x84);
static_assert(offsetof(PlayerFields, AI) == 0x360);

// GameObjectTypeClass fields used by the sliceable-tech filter and message.
struct TechFields {
    std::uint8_t Unknown00[0xc1]; bool Sliceable; bool Random_Sliceable;
    std::uint8_t UnknownC3[0x35]; game_stl::String Name;
    std::uint8_t Unknown118[0x750]; float Slice_Cost;
    std::uint8_t Unknown86C[0x30]; std::int32_t Tech_Level;
};
static_assert(offsetof(TechFields, Sliceable) == 0xc1);
static_assert(offsetof(TechFields, Random_Sliceable) == 0xc2);
static_assert(offsetof(TechFields, Name) == 0xf8);
static_assert(offsetof(TechFields, Slice_Cost) == 0x868);
static_assert(offsetof(TechFields, Tech_Level) == 0x89c);
struct WeightedTech { void* Type; float Cumulative_Weight; std::uint32_t Padding; };
static_assert(offsetof(WeightedTech, Type) == 0);
static_assert(offsetof(WeightedTech, Cumulative_Weight) == 8);
static_assert(sizeof(WeightedTech) == 0x10);

// Land player record's list +0x250: each node has a bool, expiration,
// hash and 0x20-byte object key (0x140601df1..0x140601e21).
struct BombardmentNode {
    BombardmentNode* Next; BombardmentNode* Prev;
    bool Enabled; std::uint8_t Padding11[3]; std::int32_t Expiration;
    std::uint32_t Hash; std::uint32_t Padding1C; leaf_h::RecordKey Key;
};
static_assert(offsetof(BombardmentNode, Next) == 0);
static_assert(offsetof(BombardmentNode, Prev) == 8);
static_assert(offsetof(BombardmentNode, Enabled) == 0x10);
static_assert(offsetof(BombardmentNode, Expiration) == 0x14);
static_assert(offsetof(BombardmentNode, Hash) == 0x18);
static_assert(offsetof(BombardmentNode, Key) == 0x20);
static_assert(sizeof(BombardmentNode) == 0x40);
struct LandPlayerFields { std::uint8_t Unknown00[0x250]; BombardmentNode* Head; std::uint64_t Count; };
static_assert(offsetof(LandPlayerFields, Head) == 0x250);
static_assert(offsetof(LandPlayerFields, Count) == 0x258);

// AIPlayer -> tactical/galactic manager -> pathfinder, from Find_Path.
struct AIFields { std::uint8_t Unknown00[0x50]; void* Manager; };
static_assert(offsetof(AIFields, Manager) == 0x50);
struct AIManagerFields { std::uint8_t Unknown00[0x38]; void* Reinforcements; std::uint8_t Unknown40[8]; void* Pathfinder; };
static_assert(offsetof(AIManagerFields, Reinforcements) == 0x38);
static_assert(offsetof(AIManagerFields, Pathfinder) == 0x48);

const char* Text(std::uintptr_t va) {
    switch(va) {
    case 0x1408b9a60:return "LuaReinforceCommandClass::Reinforce -- Command only valid in a tactical game.";
    case 0x1408b9ab0:return "LuaReinforceCommandClass::Reinforce -- Invalid number of parameters.";
    case 0x1408b9b00:return "LuaReinforceCommandClass::Reinforce -- Invalid parameter for player.";
    case 0x1408b9b50:return "LuaReinforceCommandClass::Reinforce -- Invalid parameter for type.";
    case 0x1408b9ba0:return "LuaReinforceCommandClass::Reinforce -- Invalid position parameter.";
    default:return reimpl::at<const char>(va);
    }
}
bool Is_Argument(LuaVar* var, std::uintptr_t type) { return var != nullptr && Is_Kind_Of(var, type); }
LuaVar* Retain_Argument(LuaVar* var, std::uintptr_t type) {
    if (!Is_Argument(var, type)) return nullptr;
    Add_Ref(var); return var;
}
void Release_If_Set(LuaVar* var) { if (var != nullptr) Release(var); }
PlayerFields* Player_Fields(PlayerWrapper* self) { return reinterpret_cast<PlayerFields*>(self->Player); }
game::SubGameModeType Current_Mode_Type() {
    auto* mode = game::Active_Game_Mode();
    return mode != nullptr ? mode->Get_Sub_Mode_Type() : *engine::modes::Manager_Field<game::SubGameModeType,0x1c>();
}
bool Unset(const float* p) { return p[0] == 1.0e18f && p[1] == 1.0e18f && p[2] == 1.0e18f; }
// Assignment between SmartPtrs preserves the original pointer-equality test.
void Replace_Number(LuaVar*& held, LuaVar* argument) {
    if (argument != nullptr) Add_Ref(argument);
    LuaVar* value = Is_Argument(argument, luascript::type_info::kLuaNumber) ? argument : nullptr;
    if (held != value) {
        Release_If_Set(held); held = value;
        if (value != nullptr) Add_Ref(value);
    }
    Release_If_Set(argument);
}
void Push_Nullable(LuaTable* table, LuaVar* value) {
    if (value != nullptr) Add_Ref(value);
    if (table->Value.Last == table->Value.End) {
        Emplace_Reallocate(&table->Value, table->Value.Last, &value);
    } else {
        *table->Value.Last = value;
        if (value != nullptr) Add_Ref(value);
        ++table->Value.Last;
    }
    Release_If_Set(value);
}
}

LuaTable* GetEvent_Params(LuaUserVar* self, void* context) {
    const auto index = static_cast<EventContext*>(context)->Index;
    if (index < 0) return nullptr;
    auto* event = reinterpret_cast<EventFields*>(self);
    if (event->First == event->Last || index >= event->Last - event->First) return nullptr;
    auto& queue = event->First[index];
    if (queue.Count == 0) return nullptr;
    LuaTable* result = Return_Variable(self, queue.First->Next->Value);
    EventNode* node = queue.First->Next;
    EventNode* next = node->Next;
    --queue.Count;
    node->Prev->Next = next;
    next->Prev = node->Prev;
    Release_If_Set(node->Value);
    game_stl::Game_Delete(node, 0x18);
    return result;
}
REIMPL_REPLACE(0x14025a870, leaf::GetEvent_Params);

LuaTable* LuaSetCinematicCameraKey_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) < 8) {
        leaf::Script_Error_VR(script, "LuaSetCinematicCameraKey -- Expected 8 parameters");
        return nullptr;
    }
    float position[3] = {1e18f, 1e18f, 1e18f};
    leaf::Resolve_Wrapper_Position_PU(Param(params, 0), position, nullptr);
    if (position[0] == 1e18f && position[1] == 1e18f && position[2] == 1e18f) {
        leaf::Lua_Warning_WA(script, "LuaSetCinematicCameraKey -- Invalid parameter 1, expected a position.");
        return nullptr;
    }
    LuaNumber* number=nullptr;
    LuaVar* object=nullptr;
    return engine::lua::With_Reference(number,[&]()->LuaTable* {
    return engine::lua::With_Reference(object,[&]()->LuaTable* {
        // Retain the query temporary separately from the reusable numeric owner.
        // Cleanup covers both C++ exceptions and the VM's nonlocal error exit.
        auto replace=[&](std::uint64_t index) {
            LuaVar* value=Param(params,index);if(value)Add_Ref(value);
            engine::lua::With_Reference(value,[&] {
                auto* next=Is_Argument(value,luascript::type_info::kLuaNumber)?static_cast<LuaNumber*>(value):nullptr;
                if(number!=next){if(number)Release(number);number=next;if(number)Add_Ref(number);}
            });
        };
        auto readFloat=[&](std::uint64_t index,const char* diagnostic,float& output) {
            replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=static_cast<float>(number->Value);
        };
        auto readFlag=[&](std::uint64_t index,const char* diagnostic,bool& output) {
            replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=number->Value>0.0;
        };
        float a=0,b=0,c=0;bool polar=false,flag=false,attached=false;
        readFloat(1,"LuaSetCinematicCameraKey -- Invalid parameter 2, expected a float",a);
        readFloat(2,"LuaSetCinematicCameraKey -- Invalid parameter 3, expected a float",b);
        readFloat(3,"LuaSetCinematicCameraKey -- Invalid parameter 4, expected a float",c);
        readFlag(4,"LuaSetCinematicCameraKey -- Invalid parameter 5, expected a float",polar);
        GameObjectClass* target=nullptr;LuaVar* value=Param(params,5);
        if(Is_Argument(value,luascript::type_info::kGameObjectWrapper)){object=value;Add_Ref(object);target=reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(object));}
        readFlag(6,"LuaSetCinematicCameraKey -- Invalid parameter 7, expected a float",flag);
        readFlag(7,"LuaSetCinematicCameraKey -- Invalid parameter 8, expected a float",attached);
        leaf::Forward_Global_Position_Key_QP(engine::ui::Modal_State(),position,a,b,c,polar,target,flag,attached);
        return nullptr;
    });
    });
}
REIMPL_REPLACE(0x140543be0, leaf::LuaSetCinematicCameraKey_Function_Call);

LuaTable* PlayerWrapper_Disable_Orbital_Bombardment(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    if (Current_Mode_Type() != game::SubGameModeType::Land) {
        Script_Error(script, Text(0x1408ab3e0)); return nullptr;
    }
    const auto count = Param_Count(params);
    if (count != 1) { Script_Error(script, Text(0x1408ab460), count); return nullptr; }
    LuaVar* var = Retain_Argument(Param(params, 0), luascript::type_info::kLuaBool);
    if (var == nullptr) { Script_Error(script, Text(0x1408ab4d0)); return nullptr; }
    auto* record = static_cast<LandPlayerFields*>(game::Active_Game_Mode()->Get_Player_Record(Player_Fields(self)->ID));
    if (record != nullptr) {
        const bool enabled = !static_cast<LuaBool*>(var)->Value;
        leaf_h::RecordKey key;
        const auto* search = static_cast<leaf_h::RecordKey*>(Init_Key_Record_Mask_3fffff_Entry(&key));
        const float duration = -1.0f;
        std::int32_t expiration = 0;
        if (duration > 0.0f) {
            const auto now = Get_Registry_Value10();
            const float scale = leaf::Get_Global_Count_As_Float_RV();
            expiration = now + static_cast<std::int32_t>(static_cast<std::int64_t>(scale * duration + 0.5f));
        } else if (duration == -1.0f) {
            expiration = -1;
        }
        BombardmentNode* found = record->Head->Next;
        while (found != record->Head && leaf_h::Record_Key_Not_Equal(&found->Key, search)) found = found->Next;
        if (found != record->Head) {
            found->Enabled = enabled; found->Expiration = expiration;
            found->Hash = crc32_bytes_Entry(reimpl::at<void>(0x1407ff8a8), 0, 0);
        } else {
            leaf_h::RecordKey copy;
            Copy_Object_Key_Record_Entry(&copy, search);
            const auto hash = crc32_bytes_Entry(reimpl::at<void>(0x1407ff8a8), 0, 0);
            if (record->Count == 0x3ffffffffffffffULL) reimpl::call<void>(0x1407408dc, Text(0x1408182b0));
            auto* node = static_cast<BombardmentNode*>(game_stl::Game_New(0x40));
            node->Enabled = enabled; node->Expiration = expiration; node->Hash = hash;
            Copy_Object_Key_Record_Entry(&node->Key, &copy);
            ++record->Count;
            node->Prev = record->Head->Prev; node->Next = record->Head;
            record->Head->Prev = node; node->Prev->Next = node;
            Clear_Object_Key_Record(&copy);
        }
        Clear_Object_Key_Record(&key);
    }
    Release(var); return nullptr;
}
REIMPL_REPLACE(0x140601be0, leaf::PlayerWrapper_Disable_Orbital_Bombardment);

LuaTable* PlayerWrapper_Give_Random_Sliceable_Tech(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    game_stl::Vector<WeightedTech> choices{};
    const auto count = tiny::Get_Dword_Field<0x38>(foundation::Type_Directory_Field<void,0x0>());
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(count); ++i) {
        auto* type = reinterpret_cast<TechFields*>(statics::Pointer_Element_Or_Null<0x30>(foundation::Type_Directory_Field<std::uint8_t,0x0>(), i));
        if (type == nullptr || !List_Contains_Pointer(type, Player_Fields(self)->Faction) ||
            type->Tech_Level > Player_Fields(self)->Tech_Level || !type->Sliceable ||
            statics::Contains_Pointer<0x1b0, 0x1b8>(self->Player, type) == 1 || !type->Random_Sliceable) continue;
        const float weight = 1.0f / type->Slice_Cost;
        // comiss zero,weight; jae rejects <= 0 but accepts unordered.
        if (weight <= 0.0f) continue;
        const auto size = static_cast<std::int32_t>(choices.size());
        WeightedTech choice{type, (size == 0 ? 0.0f : choices.First[size - 1].Cumulative_Weight) + weight, 0};
        if (choices.Last == choices.End) leaf::Insert_Words16_SW(&choices, choices.Last, &choice);
        else *choices.Last++ = choice;
    }
    LuaTable* result = nullptr;
    const auto size = static_cast<std::int32_t>(choices.size());
    if (size == 0) {
        if (Player_Fields(self)->Tech_Level == 0) {
            Advance_84_If_Below_88_Entry(self->Player);
            result = PlayerWrapper_Give_Random_Sliceable_Tech(self, script, params);
        }
    } else {
        void* selected = nullptr;
        const float total = choices.First[size - 1].Cumulative_Weight;
        if (!(total <= 0.0f)) {
            const double draw = static_cast<double>(leaf_h::Random_Float_Between(0.0f, total));
            std::uint32_t lo = 0, last = static_cast<std::uint32_t>(size - 1), hi = last;
            for (;;) {
                const auto mid = (hi + lo) >> 1;
                const double previous = mid == 0 ? 0.0 : static_cast<double>(choices.First[mid - 1].Cumulative_Weight);
                if (previous >= draw) {
                    if (mid == 0) { selected = choices.First[0].Type; break; }
                    hi = mid - 1;
                } else {
                    const double current = choices.First[mid].Cumulative_Weight;
                    if (!(draw > current)) { selected = choices.First[mid].Type; break; }
                    if (mid >= last) { selected = choices.First[last].Type; break; }
                    lo = mid + 1;
                }
            }
        }
        if (size == 1) Advance_84_If_Below_88_Entry(self->Player);
        else Add_Unique_Owner_Entry_BZ(self->Player, selected);
        LuaVar* wrapper = static_cast<LuaVar*>(leaf::Create_Type_Wrapper_YD(selected, script));
        if (wrapper != nullptr) { result = Alloc_Lua_Table(); Push(result, wrapper); }
    }
    if (choices.First != nullptr) game_stl::Deallocate_Bytes(choices.First, choices.capacity() * sizeof(WeightedTech));
    return result;
}
REIMPL_REPLACE(0x1406031f0, leaf::PlayerWrapper_Give_Random_Sliceable_Tech);

LuaTable* PlayerWrapper_Unlock_Tech(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Player) return nullptr;
    const auto count = params ? Param_Count(params) : 0;
    if (count != 1) {
        Script_Error_VR(script, "PlayerWrapper::Lua_Unlock_Tech -- invalid number of parameters.  Expected 1, got %d.", static_cast<int>(count));
        return nullptr;
    }
    LuaVar* wrapper = Retain_Argument(Param(params, 0), luascript::type_info::kGameObjectTypeWrapper);
    if (!wrapper) {
        Script_Error_VR(script, "PlayerWrapper::Lua_Unlock_Tech -- invalid type for parameter 1.  Expected game object type.");
        return nullptr;
    }
    engine::lua::With_Reference(wrapper, [&] {
        auto* type = static_cast<GameObjectTypeWrapper*>(wrapper)->Type;
        if (!type) return;
        if (!statics::Contains_Pointer<0x1c8, 0x1d0>(self->Player, type) &&
            statics::Contains_Pointer<0x1b0, 0x1b8>(self->Player, type)) {
            Lua_Warning_WA(script, "PlayerWrapper::Lua_Unlock_Tech -- type %s is already unlocked.", reinterpret_cast<TechFields*>(type)->Name.c_str());
        } else {
            // Grow the destination before removing the old entry in case allocation fails.
            Add_Unique_Owner_Entry_BZ(self->Player, type);
            statics::Remove_From_Vector<0x1c0>(reinterpret_cast<std::uint8_t*>(self->Player), type);
        }
    });
    return nullptr;
}
REIMPL_REPLACE(0x140604540, leaf::PlayerWrapper_Unlock_Tech);

LuaTable* LuaFindPathClass_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 3) { Script_Error(script, Text(0x1408b8c70), count); return nullptr; }
    if (Current_Mode_Type() != game::SubGameModeType::Galactic) {
        Script_Error(script, Text(0x1408b8cb0)); return nullptr;
    }
    auto* player = static_cast<PlayerWrapper*>(Retain_Argument(Param(params, 0), luascript::type_info::kPlayerWrapper));
    if (player == nullptr || tiny::Get_Qword_Field<0x28>(player) == 0) {
        Script_Error(script, Text(0x1408b8d00)); Release_If_Set(player); return nullptr;
    }
    auto* source_target = static_cast<AITargetLocationWrapper*>(Retain_Argument(Param(params, 1), luascript::type_info::kAITargetLocationWrapper));
    auto* source_object = static_cast<GameObjectWrapper*>(Retain_Argument(Param(params, 1), luascript::type_info::kGameObjectWrapper));
    GameObjectClass* source = nullptr;
    if (source_target != nullptr && source_target->Target != nullptr) source = source_target->Target->Get_Target_Object();
    else if (source_object != nullptr) source = reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(source_object));
    LuaTable* result = nullptr;
    if (source == nullptr) {
        Script_Error(script, Text(0x1408b8d50));
    } else {
        auto* destination_target = static_cast<AITargetLocationWrapper*>(Retain_Argument(Param(params, 2), luascript::type_info::kAITargetLocationWrapper));
        auto* destination_object = static_cast<GameObjectWrapper*>(Retain_Argument(Param(params, 2), luascript::type_info::kGameObjectWrapper));
        GameObjectClass* destination = nullptr;
        if (destination_target != nullptr && destination_target->Target != nullptr) destination = destination_target->Target->Get_Target_Object();
        else if (destination_object != nullptr) destination = reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(destination_object));
        if (destination == nullptr) {
            Script_Error(script, Text(0x1408b8dc0));
        } else {
            auto* fields = reinterpret_cast<PlayerFields*>(tiny::Get_Qword_Field<0x28>(player));
            if (fields->AI == nullptr) {
                Script_Error(script, Text(0x1408b8e30));
            } else {
                auto* ai = static_cast<AIFields*>(leaf::Find_Current_Global_Child_ST(fields->AI, std::int32_t{0}));
                auto* manager = ai != nullptr ? static_cast<AIManagerFields*>(ai->Manager) : nullptr;
                if (manager != nullptr && manager->Pathfinder != nullptr) {
                    void* path = static_cast<void*>(leaf::Reconstruct_Path_TX(manager->Pathfinder, reinterpret_cast<std::uint64_t>(source), reinterpret_cast<std::uint64_t>(destination)));
                    LuaTable* nodes = Alloc_Lua_Table();
                    for (std::int32_t i = 0; i < static_cast<std::int32_t>(static_cast<std::int64_t>(leaf::Pointer_Range_Count_RX(path))); ++i) {
                        auto* object = static_cast<GameObjectClass*>(leaf::Get_Vtable_Entry_SB(path, i));
                        auto* wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(object, script, true));
                        Push_Nullable(nodes, wrapper);
                    }
                    if (nodes != nullptr) { result = Alloc_Lua_Table(); Push(result, nodes); }
                }
            }
        }
        Release_If_Set(destination_object); Release_If_Set(destination_target);
    }
    Release_If_Set(source_object); Release_If_Set(source_target); Release(player);
    return result;
}
REIMPL_REPLACE(0x14069da70, leaf::LuaFindPathClass_Function_Call);

namespace {
// The Reinforce command reads the mode's registry at +0x18, and the
// registry's active object count at +0x68 (0x1406a0aa4..0x1406a0b26).
struct ReinforceMode { std::uint8_t Unknown00[0x18]; void* Registry; };
static_assert(offsetof(ReinforceMode, Registry) == 0x18);
struct RegistryFields { std::uint8_t Unknown00[0x68]; std::int32_t Count; };
static_assert(offsetof(RegistryFields, Count) == 0x68);

// GameObjectTypeClass's integer type identifier (0x1406a0f76).
struct ReinforceType { std::uint8_t Unknown00[0x11c]; std::int32_t ID; };
static_assert(offsetof(ReinforceType, ID) == 0x11c);
// GameObjectClass +0x335 is the byte tested at 0x1406a0adf.
struct ParentMarkerFields { std::uint8_t Unknown00[0x335]; std::uint8_t Parent_Marker; };
static_assert(offsetof(ParentMarkerFields, Parent_Marker) == 0x335);
// FleetDataPackClass: +0x10 points to the first contained object pointer.
struct FleetFields { std::uint8_t Unknown00[0x10]; GameObjectClass** First; };
static_assert(offsetof(FleetFields, First) == 0x10);

// Intrusive per-player object list, Record72_At_Index +8 is the sentinel;
// its next link is +8, and nodes carry a MultiLinkedListMember at +0x18.
struct PlayerObjectNode {
    std::uint64_t Unknown00; PlayerObjectNode* Next;
    std::uint64_t Unknown10; MultiLinkedListMember* Member;
};
static_assert(offsetof(PlayerObjectNode, Next) == 8);
static_assert(offsetof(PlayerObjectNode, Member) == 0x18);
struct PlayerObjectRecord { std::uint64_t Unknown00; PlayerObjectNode Head; };
static_assert(offsetof(PlayerObjectRecord, Head) == 8);

// ReinforceBlockStatus: stores the script, destination, and two flags.
// Its SignalListener subobject is at +0x30; 0x1406a0855..0x1406a089a.
struct LandReinforceStatus : LuaUserVar {
    LuaVar* Source; std::uint8_t Listener[0x10];
    std::int32_t State; std::uint8_t Waiting; bool Active;
    std::uint8_t Unknown46[0xa]; LuaScriptClass* Script; float Position[3];
};
static_assert(offsetof(LandReinforceStatus, Source) == 0x28);
static_assert(offsetof(LandReinforceStatus, Listener) == 0x30);
static_assert(offsetof(LandReinforceStatus, State) == 0x40);
static_assert(offsetof(LandReinforceStatus, Waiting) == 0x44);
static_assert(offsetof(LandReinforceStatus, Active) == 0x45);
static_assert(offsetof(LandReinforceStatus, Script) == 0x50);
static_assert(offsetof(LandReinforceStatus, Position) == 0x58);
struct SpaceReinforceStatus : LuaUserVar {
    std::uint8_t Unknown28[0x5c]; bool Flag;
};
static_assert(offsetof(SpaceReinforceStatus, Flag) == 0x84);

// The player-id map at Find_Successor_Field_498(mode)+0x40 returns a node
// whose +0x18 is the vector of incoming reinforcement ids.
struct IncomingMapFields { std::uint8_t Unknown00[0x40]; std::uint8_t Map[0x10]; };
static_assert(offsetof(IncomingMapFields, Map) == 0x40);
struct IncomingNode { std::uint8_t Unknown00[0x18]; DynamicVectorClass<std::int32_t> IDs; };
static_assert(offsetof(IncomingNode, IDs) == 0x18);
// 0x140045d98..0x140045dc5 writes a node pointer and insertion bool.
struct IncomingResult { IncomingNode* Node; bool Inserted; };
static_assert(offsetof(IncomingResult, Node) == 0);
static_assert(offsetof(IncomingResult, Inserted) == 8);

void* Mode_Registry(void* mode) { return static_cast<ReinforceMode*>(mode)->Registry; }
void* Wrapper_Object(LuaVar* var) { return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(var)); }
void Send_Fleet_Events(GameObjectClass* fleet, GameObjectClass* object, PlayerWrapper* player) {
    const auto planet_id = static_cast<std::uint32_t>(fleet->Unknown50);
    const auto unit_id = static_cast<std::uint32_t>(object->Unknown50);
    const auto owner_id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
    engine::lua::Execute_Fleet_Event(planet_id, 0x3fffff, unit_id, 4, owner_id);
    engine::lua::Execute_Fleet_Event(planet_id, 0x3fffff, unit_id, 0, owner_id);
}

void Start_Space_Reinforcement(SpaceReinforceStatus* status, std::int32_t id, float* position,
    LuaScriptClass* script, PlayerWrapper* player) {
    game_stl::Vector<std::int32_t> ids{};
    engine::lua::With_Cleanup(&ids,+[](void* raw) noexcept {
        auto* v=static_cast<game_stl::Vector<std::int32_t>*>(raw);if(v->First)game_stl::Free_Storage(v);
    },[&] {
        leaf::Insert_Dword_Reallocate_TA(&ids, ids.Last, reinterpret_cast<const std::uint32_t *>(&id));
        const auto player_id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
        leaf::Initialize_Move_Order_UB(status, nullptr, &ids, reinterpret_cast<const std::uint32_t *>(position), 1.0e18f, script, player_id);
    });
}

LuaTable* Reinforce(LuaUserVar* self, LuaScriptClass* script, LuaTable* params,
    GameObjectTypeWrapper* type, PlayerWrapper* player, LuaBool* flag, LuaBool* check) {
    float position[3] = {1.0e18f, 1.0e18f, 1.0e18f};
    LuaVar* position_arg = Param(params, 1);
    const bool at_planet = Is_Argument(position_arg, luascript::type_info::kLuaBool);
    game::GameModeClass* mode;
    void* parent;
    SpaceReinforceStatus* space = nullptr;
    LandReinforceStatus* land = nullptr;
    LandReinforceStatus* listener = nullptr;
    if (at_planet) {
        mode = game::Active_Game_Mode();
        parent = leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode);
        if (parent == nullptr) return nullptr;
    } else {
        static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 1), position, static_cast<float*>(nullptr)));
        if (Unset(position)) { Script_Error_VR(script, Text(0x1408b9ba0)); return nullptr; }
        mode = game::Active_Game_Mode();
        parent = leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode);
        if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space) {
            if(!parent) {
                auto* owned=static_cast<LuaVar*>(engine::lua::New_Space_Reinforcement_Status(0x81f));owned->AddRef();
                return engine::lua::With_Reference(owned,[&] {
                    auto* status=reinterpret_cast<engine::lua::Space_Reinforcement_Status*>(owned);
                    if(check)status->Find_Position=check->Value;
                    // Inventory is committed before initialization, as in the original.
                    leaf::Append_Player_Value_TZ(Wrapper_Object(player),reinterpret_cast<std::uint64_t>(Wrapper_Object(type)));
                    if(mode->Get_Sub_Mode_Type()==game::SubGameModeType::Space) {
                        Start_Space_Reinforcement(reinterpret_cast<SpaceReinforceStatus*>(status),static_cast<ReinforceType*>(Wrapper_Object(type))->ID,position,script,player);
                    } else {
                        auto* object=static_cast<GameObjectClass*>(leaf::Place_Transport_Reinforcement_AAI(Mode_Registry(game::Active_Game_Mode()),static_cast<ReinforceType*>(Wrapper_Object(type))->ID,position,static_cast<PlayerFields*>(Wrapper_Object(player))->ID,true));
                        leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?static_cast<SignalGeneratorClass*>(object):nullptr,nullptr,0x19);
                    }
                    return Return_Variable(self,owned);
                });
            }
            void* allocation = game_stl::Game_New(0x88);
            if (allocation != nullptr) space = static_cast<SpaceReinforceStatus*>(Construct_SpaceReinforceBlockStatus(allocation, 0));
            space->Pool_Index = 0x81f;
            if (check != nullptr) space->Flag = check->Value;
        } else {
            if (check != nullptr && check->Value) {
                void* object_type = Wrapper_Object(type);
                const auto id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
                if (!static_cast<bool>(leaf::Has_Population_Headroom_PE(Mode_Registry(game::Active_Game_Mode()), id, object_type))) return nullptr;
            }
            void* object_type = Wrapper_Object(type);
            void* owner = Wrapper_Object(player);
            float destination[3];
            // The original deliberately dereferences check on this path,
            // even when the optional argument failed its type check.
            const float* found = static_cast<const float*>(leaf::Find_Valid_Placement_SN(self, destination,
                owner, position, 1000.0f, object_type, check->Value));
            position[0] = found[0]; position[1] = found[1]; position[2] = found[2];
            if (Unset(position)) return nullptr;
            land = static_cast<LandReinforceStatus*>(Factory_ReinforceBlockStatus_Entry(0x81a));
            listener = land;
            if (land == nullptr) return nullptr;
            land->Active = true;
            Set_Ref_Field_28(land, nullptr);
            land->Waiting = true; land->Script = script; land->State = 1;
            land->Position[0] = position[0]; land->Position[1] = position[1]; land->Position[2] = position[2];
            auto* source = static_cast<LuaVar*>(Wrapper_Object(land));
            if (source != nullptr && Is_Kind_Of(source, luascript::type_info::kTaskForceClass)) {
                auto* force = reinterpret_cast<game::TaskForceClass*>(source);
                land->Waiting = static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x98>(force->UnknownF0));
                tiny::Set_Byte_Field<0x98>(force->UnknownF0, 0);
            }
        }
    }

    if (parent == nullptr) {
        void* object_type = Wrapper_Object(type);
        void* owner = Wrapper_Object(player);
        leaf::Append_Player_Value_TZ(owner, reinterpret_cast<std::uint64_t>(object_type));
        if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space) {
            const auto id = static_cast<ReinforceType*>(Wrapper_Object(type))->ID;
            Start_Space_Reinforcement(space, id, position, script, player);
        } else {
            const auto owner_id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
            const auto type_id = static_cast<ReinforceType*>(Wrapper_Object(type))->ID;
            auto* object = static_cast<GameObjectClass*>(leaf::Place_Transport_Reinforcement_AAI(Mode_Registry(game::Active_Game_Mode()), type_id, position, owner_id, true));
            auto* signal = object != nullptr ? static_cast<SignalGeneratorClass*>(object) : nullptr;
            void* manager = statics::Signal_Generator();
            leaf::Attach_Signal_If_Present_QP(manager, signal, land != nullptr ? land->Listener : nullptr, std::int32_t{0x19});
        }
    } else {
        void* head;
        if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space) head = Get_Item_470_If_Count_Positive_Entry(Mode_Registry(parent));
        else if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Land) head = Get_Head_If_Count_Entry(Mode_Registry(parent));
        else return nullptr;
        auto* fleet = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Mode_Registry(parent), *static_cast<std::uint32_t*>(head)));
        if (fleet == nullptr) return nullptr;
        const auto player_id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
        void* galactic = Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0);
        auto* record = static_cast<PlayerObjectRecord*>(Record72_At_Index_Entry(Mode_Registry(galactic), player_id));
        for (PlayerObjectNode* node = record->Head.Next; node != &record->Head; node = node->Next) {
            auto* object = node->Member != nullptr ? static_cast<GameObjectClass*>(node->Member) : nullptr;
            if (object == nullptr) continue;
            void* object_type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object));
            if (object_type != Wrapper_Object(type)) continue;
            GameObjectClass* container = object->Unknown2B0;
            bool remove = container == nullptr;
            if (!remove) {
                if (container->Get_Interface(4) != nullptr) container = container->Unknown2B0;
                remove = container == nullptr || container->Get_Interface(3) == nullptr || container != fleet;
            }
            if (remove) { leaf::Destroy_Object_ZI(object, true); break; }
        }
        galactic = Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0);
        for (std::int32_t i = 0; i < static_cast<RegistryFields*>(Mode_Registry(galactic))->Count; ++i) {
            galactic = Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0);
            auto* object = static_cast<GameObjectClass*>(Cached_List_Element_At_Entry(Mode_Registry(galactic), i));
            if (object != nullptr && reinterpret_cast<ParentMarkerFields*>(object)->Parent_Marker != 0xff) {
                void* behavior = object->Get_Interface(3);
                void* object_type = Wrapper_Object(type);
                Erase_Node_By_Key_Entry(behavior, reinterpret_cast<std::uint64_t>(object_type));
            }
            galactic = Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0);
        }
        void* behavior = fleet->Get_Interface(6);
        const auto owner_id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
        void* object_type = Wrapper_Object(type);
        auto* object = static_cast<GameObjectClass*>(leaf::Create_Constructed_Object_AAC(behavior, object_type, fleet, owner_id));
        if (object == nullptr) return nullptr;
        void* fleet_type = Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), foundation::Galactic_Fleet_Type_Name);
        const bool is_fleet = object->Type == fleet_type;
        if (!is_fleet && object->Unknown2B0 != nullptr && object->Unknown2B0->Get_Interface(3) != nullptr) Send_Fleet_Events(fleet, object, player);
        if (is_fleet) object = *reinterpret_cast<FleetFields*>(object->FleetData)->First;
        const bool enable = flag == nullptr ? true : flag->Value;
        object->Flags3A1 = static_cast<std::uint8_t>((object->Flags3A1 & 0xdf) | ((enable & 1) << 5));
        const auto object_id = object->Unknown50;
        auto* incoming = static_cast<IncomingMapFields*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(), mode));
        const auto id = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
        IncomingResult map_result;
        auto* entry = static_cast<IncomingResult*>(leaf::Insert_Persistent_Units_QP(incoming->Map, &map_result, &id));
        auto& ids = entry->Node->IDs;
        const auto index = ids.ActiveCount;
        const auto capacity = static_cast<std::int32_t>(ids.VectorMax);
        if (index >= capacity) {
            const auto grow = capacity / 10 < 10 ? 10 : capacity / 10;
            foundation::set_dword_vector_capacity(&ids, static_cast<std::uint32_t>(capacity + grow), 0, 1);
        }
        ids.Vector[ids.ActiveCount++] = object_id;
        void* ai = static_cast<PlayerFields*>(Wrapper_Object(player))->AI;
        if (ai != nullptr) {
            const auto submode = mode->Get_Sub_Mode_Type();
            auto* fields = static_cast<AIFields*>(leaf::Find_Current_Global_Child_ST(ai, static_cast<std::int32_t>(submode)));
            auto* manager = fields != nullptr ? static_cast<AIManagerFields*>(fields->Manager) : nullptr;
            if (manager != nullptr && manager->Reinforcements != nullptr) Push_Value_Vector_88_AF(manager->Reinforcements, static_cast<std::uint32_t>(index), ~std::uintptr_t{0});
        }
        if (at_planet) return nullptr;
        if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space) {
            Start_Space_Reinforcement(space, index, position, script, player);
        } else {
            const auto owner_id2 = static_cast<PlayerFields*>(Wrapper_Object(player))->ID;
            static_cast<GameObjectClass*>(leaf::Place_Transport_Reinforcement_AAI(Mode_Registry(game::Active_Game_Mode()),
                object->Unknown50, position, owner_id2, true));
            void* manager = statics::Signal_Generator();
            leaf::Attach_Signal_If_Present_QP(manager, static_cast<SignalGeneratorClass*>(object),
                land != nullptr ? listener->Listener : nullptr, std::int32_t{0x19});
        }
    }
    return Return_Variable(self, space != nullptr ? static_cast<LuaVar*>(space) : static_cast<LuaVar*>(land));
}
}

LuaTable* LuaReinforceCommandClass_Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error_VR(script, Text(0x1408b9a60)); return nullptr;
    }
    if (Param_Count(params) < 3) { Script_Error_VR(script, Text(0x1408b9ab0)); return nullptr; }
    LuaVar* type_var = Param(params, 0);
    auto* type = Is_Argument(type_var, luascript::type_info::kGameObjectTypeWrapper) ? static_cast<GameObjectTypeWrapper*>(type_var) : nullptr;
    LuaVar* player_var = Param(params, 2);
    if (!Is_Argument(player_var, luascript::type_info::kPlayerWrapper)) { Script_Error_VR(script, Text(0x1408b9b00)); return nullptr; }
    if (type == nullptr) { Script_Error_VR(script, Text(0x1408b9b50)); return nullptr; }
    LuaBool* flag = nullptr; LuaBool* check = nullptr;
    if (Param_Count(params) > 3) flag = static_cast<LuaBool*>(Retain_Argument(Param(params, 3), luascript::type_info::kLuaBool));
    return engine::lua::With_Reference(flag,[&] {
        if (Param_Count(params) > 4) check = static_cast<LuaBool*>(Retain_Argument(Param(params, 4), luascript::type_info::kLuaBool));
        return engine::lua::With_Reference(check,[&] {return Reinforce(self, script, params, type, static_cast<PlayerWrapper*>(player_var), flag, check);});
    });
}
REIMPL_REPLACE(0x1406a0400, leaf::LuaReinforceCommandClass_Function_Call);
} // namespace leaf
