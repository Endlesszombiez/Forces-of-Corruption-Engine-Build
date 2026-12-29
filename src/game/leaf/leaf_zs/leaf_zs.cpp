#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/ability/planet_notice.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/modes/mode_vectors.hpp"
#include <windows.h>
#include "game/foundation/movement_order_fallback.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/players/control_source_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_fa/leaf_api_fa.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_xa/empty_routine.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ability/callbacks.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include <algorithm>
#include <vector>
#include "game/foundation/type_value_vectors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/type_value_copy.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "leaf_api_zs.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <new>

namespace {
// Original name unknown: event index at +0x24, used to select a registry entry.
struct Entry_Event_ZS { std::uint8_t Pad[0x24]; std::int32_t Index; };
static_assert(offsetof(Entry_Event_ZS, Index) == 0x24);
struct Game_ZS { void** Vtable; std::uint8_t Pad[8]; std::uint32_t Frame; std::uint8_t Gap[4]; void* Registry; };
static_assert(offsetof(Game_ZS, Registry) == 0x18);
// ReferenceListClass node: previous/next links and embedded reference pointer.
struct Reference_Node_ZS { Reference_Node_ZS* Prev; Reference_Node_ZS* Next; void* Owner; void* Reference; };
static_assert(offsetof(Reference_Node_ZS, Next) == 8);
static_assert(offsetof(Reference_Node_ZS, Reference) == 0x18);
struct Reference_Entry_ZS { void* Vtable; Reference_Node_ZS Sentinel; };
static_assert(offsetof(Reference_Entry_ZS, Sentinel) == 8);
// Player values serialized as micro chunks 0x64+i and 0x84+i.
struct Player_Save_ZS { std::uint8_t Pad[0x70]; std::uint32_t Credits; std::uint8_t Pad74[0x10]; std::uint32_t Value84; };
static_assert(offsetof(Player_Save_ZS, Credits) == 0x70);
static_assert(offsetof(Player_Save_ZS, Value84) == 0x84);
}

namespace leaf {
bool Advance_Weather_Forward_ZS(void* self) { return Advance_Weather_ZQ(self); }
REIMPL_REPLACE(0x140468500, leaf::Advance_Weather_Forward_ZS);
// Display-mode entry moved to render/display_mode_legacy.cpp.


void Cancel_Entry_Movement_ZS(void* self) {
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    auto* entry = reinterpret_cast<Reference_Entry_ZS*>(leaf_c::Entry72_At(
        static_cast<leaf_c::Entry72Owner*>(game->Registry), static_cast<Entry_Event_ZS*>(self)->Index));
    if (!entry) return;
    game_stl::Vector<std::uint64_t> objects{};
    for (auto* node = entry->Sentinel.Next; node != &entry->Sentinel; node = node->Next) {
        const auto object = node->Reference ? reinterpret_cast<std::uintptr_t>(node->Reference) - 0x18 : 0;
        if (objects.Last == objects.End) Insert_Qword_Vector_TB(&objects, objects.Last, &object);
        else *objects.Last++ = object;
    }
    game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    // Signature from call site 0x14042724a: RCX is game; RDX/R8 hold the
    // vector last/end pointers defined by the collection loop.
    using Get_System = void* (*)(void*, void*, void*);
    void* system = reinterpret_cast<Get_System>(game->Vtable[0x228 / 8])(game, objects.Last, objects.End);
    if (system) Cancel_Movement_For_Objects_ZL(system, &objects);
    if (objects.First) game_stl::Deallocate_Bytes(objects.First,
        (reinterpret_cast<std::uintptr_t>(objects.End) - reinterpret_cast<std::uintptr_t>(objects.First)) & ~std::uint64_t{7});
}
REIMPL_REPLACE(0x140427190, leaf::Cancel_Entry_Movement_ZS);

std::uintptr_t Save_Player_State_ZS(void* self, void* file) {
    {
    ChunkWriterClass owned_writer(static_cast<FileClass*>(file));
    auto* writer=&owned_writer;
    writer->Begin_Chunk(0);
    std::uint32_t random_state = *engine::simulation::Random_State_Field<std::uint32_t>();
    writer->Begin_Micro_Chunk(0);
    writer->Write(&random_state, 4, nullptr);
    writer->End_Micro_Chunk();
    for (std::int32_t i = 0; i < *::players::Primary_Field<std::int32_t, 0x28>(); ++i) {
        auto* player = (*::players::Primary_Field<Player_Save_ZS**, 0x20>())[i];
        std::uint32_t credits = player->Credits;
        std::uint32_t value = player->Value84;
        writer->Begin_Micro_Chunk(static_cast<std::uint8_t>(0x64 + i));
        writer->Write(&credits, 4, nullptr);
        writer->End_Micro_Chunk();
        writer->Begin_Micro_Chunk(static_cast<std::uint8_t>(0x84 + i));
        writer->Write(&value, 4, nullptr);
        writer->End_Micro_Chunk();
    }
    writer->End_Chunk();
    writer->Begin_Chunk(1);
    Save_Manager_Objects_ZR(self, writer, 0, 1);
    writer->End_Chunk();
    // Signature from call site 0x1402ac2b2: rcx=file; return ignored.
    using File_Action = void (*)(void*);
    auto** table = *static_cast<void***>(file);
    reinterpret_cast<File_Action>(table[4])(file);
    } // Release writer storage before clearing identity linkage.
    leaf::Clear_Identity_Map_Global_Pair_IX();
    // Signature from call site 0x1402ac2dc, tail result forwarded per rule 5.
    using Tail_Action = std::uintptr_t (*)(void*);
    return reinterpret_cast<Tail_Action>((*static_cast<void***>(file))[9])(file);
}
REIMPL_REPLACE(0x1402ac160, leaf::Save_Player_State_ZS);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include <cstring>

namespace {
// Locomotor state reached through GameObjectClass +0xa8. Stores are evidenced
// by 0x1405cb060..0x1405cb171 and the matching SimpleSpace implementation.
struct Locomotor_State_ZS {
    std::uint8_t Pad00[0x14]; float Displacement[3];
    std::uint8_t Pad20[0xc]; float Previous_Position[3];
    std::uint8_t Pad38[0x14]; std::uint32_t Pending;
    std::uint8_t Pad50[0xc]; std::uint32_t Timer;
    std::uint8_t Pad60[0x190]; void* Queue;
    std::uint8_t Pad1f8[0xba]; std::uint8_t Invulnerable;
};
static_assert(offsetof(Locomotor_State_ZS, Displacement) == 0x14);
static_assert(offsetof(Locomotor_State_ZS, Previous_Position) == 0x2c);
static_assert(offsetof(Locomotor_State_ZS, Pending) == 0x4c);
static_assert(offsetof(Locomotor_State_ZS, Timer) == 0x5c);
static_assert(offsetof(Locomotor_State_ZS, Queue) == 0x1f0);
static_assert(offsetof(Locomotor_State_ZS, Invulnerable) == 0x2b2);
struct Locomotor_Object_ZS {
    std::uint8_t Pad00[0x78]; float Position[3]; float Rotation[3];
    std::uint8_t Pad90[0x18]; Locomotor_State_ZS* State;
    std::uint8_t Padb0[0x1f0]; void* Model;
    std::uint8_t Pad2a8[0xfa]; std::uint8_t Flags;
};
static_assert(offsetof(Locomotor_Object_ZS, Position) == 0x78);
static_assert(offsetof(Locomotor_Object_ZS, Rotation) == 0x84);
static_assert(offsetof(Locomotor_Object_ZS, State) == 0xa8);
static_assert(offsetof(Locomotor_Object_ZS, Model) == 0x2a0);
static_assert(offsetof(Locomotor_Object_ZS, Flags) == 0x3a2);
struct Locomotor_ZS { void** Vtable; std::uint8_t Pad08[0x20]; Locomotor_Object_ZS* Object; };
static_assert(offsetof(Locomotor_ZS, Object) == 0x28);

void Stop_Locomotor_ZS(void* self, std::uint8_t stopped, bool space) {
    auto* locomotor = static_cast<Locomotor_ZS*>(self);
    if (!locomotor->Object) return;
    // FighterLocomotorBehaviorClass/SimpleSpaceLocomotorBehaviorClass slot 64.
    // Signature from call sites 0x1405cb046 / 0x1406251f6: rcx, untouched dl.
    using Stop = void (*)(void*, std::uint8_t);
    reinterpret_cast<Stop>(locomotor->Vtable[64])(self, stopped);
    using Get_System = void* (*)(void*);
    if (space) {
        auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
        // Signature from call sites 0x14062520b / 0x140625220: rcx only.
        if (game && reinterpret_cast<Get_System>(game->Vtable[69])(game)) {
            game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
            void* system = reinterpret_cast<Get_System>(game->Vtable[69])(game);
            leaf::Remove_Object_From_Coordinators_NM(system, locomotor->Object);
        }
    }
    auto* state = locomotor->Object->State;
    if (!state) return;
    state->Pending = 0;
    if (!stopped) {
        tiny::Set_Dword_Field<0x48>(state, 5);
        return;
    }
    state->Invulnerable = 1;
    game_stl::String name;
    std::memcpy(name.Buffer, "INVULNERABLE", 12);
    name.Buffer[12] = 0;
    name.Size = 12;
    name.Capacity = 15;
    void* behavior = leaf::Create_Named_Behavior_NL(&name);
    leaf::Attach_Behavior_PU(locomotor->Object, behavior, 0);
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    auto* object = locomotor->Object;
    state->Previous_Position[0] = object->Position[0];
    state->Previous_Position[1] = object->Position[1];
    state->Previous_Position[2] = object->Position[2];
    // Each output has 16 bytes in the original frame: rsp+0x30 and rsp+0x40.
    float displacement[4];
    float position[4];
    // Locomotor slot 84; signature from 0x1405cb139 / 0x14062531f:
    // rcx=self, rdx=position member, r8=rotation member, r9=position output,
    // stack argument 5=displacement output.
    using Transform = void (*)(void*, const float*, const float*, float*, float*);
    reinterpret_cast<Transform>(locomotor->Vtable[84])(self, object->Position, object->Rotation, position, displacement);
    leaf::Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(locomotor->Object), position, 0);
    state->Displacement[0] = displacement[0];
    state->Displacement[2] = displacement[2];
    state->Displacement[1] = displacement[1];
    state->Timer = 0;
    if (locomotor->Object->Model && *events::Scheduled_Field<std::uint8_t,0xbe>() == 0) {
        leaf::Set_Flag_Pair(locomotor->Object->Model, 1);
        locomotor->Object->Flags |= 1;
    }
    tiny::Set_Dword_Field<0x48>(state, 4);
    if (space) {
        auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
        // Signature from call sites 0x1406253a5 / 0x1406253ba: rcx only.
        if (game && reinterpret_cast<Get_System>(game->Vtable[71])(game)) {
            game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
            void* system = reinterpret_cast<Get_System>(game->Vtable[71])(game);
            leaf::Collect_Movement_Trace_TJ(system, locomotor->Object);
        }
    }
    leaf::Lock_Current_Orders_ZH(locomotor->Object, 1);
}
}
namespace leaf {
void Stop_Fighter_Locomotor_ZS(void* self, std::uint8_t stopped) { Stop_Locomotor_ZS(self, stopped, false); }
REIMPL_REPLACE(0x1405cb020, leaf::Stop_Fighter_Locomotor_ZS);
void Stop_Space_Locomotor_ZS(void* self, std::uint8_t stopped) { Stop_Locomotor_ZS(self, stopped, true); }
REIMPL_REPLACE(0x1406251d0, leaf::Stop_Space_Locomotor_ZS);
}

#include "game/gameobject/game_object.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"

namespace {
struct Ability_Name_ZS { void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name; };
static_assert(offsetof(Ability_Name_ZS, Name) == 0x18);
struct Ability_State_ZS { std::uint8_t Pad[0x19c]; std::uint32_t State; std::uint32_t Counter; };
static_assert(offsetof(Ability_State_ZS, State) == 0x19c);
static_assert(offsetof(Ability_State_ZS, Counter) == 0x1a0);
struct Named_Reference_ZS { std::uint8_t Pad[0x10]; std::uint32_t Id; };
static_assert(offsetof(Named_Reference_ZS, Id) == 0x10);
struct Reference_Span_ZS { Named_Reference_ZS** First; std::uint64_t Size; };
static_assert(offsetof(Reference_Span_ZS, Size) == 8);
struct Black_Market_Action_ZS { void* Reward; float Price; };
static_assert(offsetof(Black_Market_Action_ZS, Reward) == 0);
static_assert(offsetof(Black_Market_Action_ZS, Price) == 8);
struct Player_Sounds_ZS { std::uint8_t Pad[0x610]; void* Market; std::uint8_t Pad618[0x58]; void* Reward; };
static_assert(offsetof(Player_Sounds_ZS, Market) == 0x610);
static_assert(offsetof(Player_Sounds_ZS, Reward) == 0x670);
struct Market_Player_ZS { std::uint8_t Pad[0x68]; Player_Sounds_ZS* Sounds; float Credits; };
static_assert(offsetof(Market_Player_ZS, Sounds) == 0x68);
static_assert(offsetof(Market_Player_ZS, Credits) == 0x70);
}
namespace leaf {
std::uintptr_t Update_Ability_Target_ZS(void* self, void* object, void* target) {
    auto* source = static_cast<GameObjectClass*>(object);
    auto* ability = static_cast<Ability_Name_ZS*>(self);
    if (!source->SpecialAbilityData) return 0;
    auto* references = static_cast<Reference_Span_ZS*>(Find_Crc_Keyed_Entry(
        source->SpecialAbilityData, *reinterpret_cast<const std::string*>(&ability->Name)));
    if (!references->Size) return 0;
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    auto* matched = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(game->Registry, (*references->First)->Id));
    if (!matched) return 0;
    if (matched != target) {
        if (matched->Unknown2B0 == target) return 0;
        // Signature from call site 0x14070709b: rcx=self, rdx=object, r8=match.
        // r9 addresses the slot, and is forwarded as that scratch value (rule 9).
        using Forward = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t);
        return reinterpret_cast<Forward>(ability->Vtable[31])(self, object, matched,
            reinterpret_cast<std::uintptr_t>(ability->Vtable));
    }
    auto* state = reinterpret_cast<Ability_State_ZS*>(source->SpecialAbilityData);
    if (!state || state->State == 4 || Is_Unit_Ability_Enabled_VU(source, 0x2d, 1)) return 0;
    state->State = 4;
    state->Counter = 0;
    struct Position { std::uint64_t XY; std::uint32_t Z; } position{0, 0};
    Perform_Ability_ZH(source, 0x2d, 1, &position, -1, 0x3fffff);
    Refresh_Object_Ability_WI(source, 0x2d, 1);
    return 0; // Last callee is void; no meaningful return on these paths.
}
REIMPL_REPLACE(0x140707010, leaf::Update_Ability_Target_ZS);

bool Complete_Black_Market_Action_ZS(void* self, std::uint32_t buyer_id, float delay, void* respawn) {
    auto* action = static_cast<Black_Market_Action_ZS*>(self);
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    auto* buyer = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(game->Registry, buyer_id));
    if (!buyer) {
        Log_Warn_Message_Popup("Error - Cannot complete black market action because the buyer no longer exists!", 0, 0);
        return false;
    }
    auto* manager = ::players::Primary_Field<leaf_c::PointerList>();
    auto* player = static_cast<Market_Player_ZS*>(collision::Find_Owner_By_Index(manager, buyer->OwnerIndex));
    if (action->Price > player->Credits) return false; // Unordered comparison proceeds.
    player = static_cast<Market_Player_ZS*>(collision::Find_Owner_By_Index(manager, buyer->OwnerIndex));
    std::uint32_t price_bits;
    std::memcpy(&price_bits, &action->Price, 4);
    price_bits ^= 0x80000000u;
    float negative_price;
    std::memcpy(&negative_price, &price_bits, 4);
    Player_Add_Credits_NF(player, negative_price, 0);
    void* reward = action->Reward;
    const auto owner = buyer->OwnerIndex;
    if (reward) {
        auto* recipient = static_cast<Market_Player_ZS*>(collision::Find_Owner_By_Index(manager, owner));
        if (recipient) {
            Add_Unique_Registry_Object_CO(recipient, reward);
            if (owner == leaf_c::Current_Pointer_Field_4C(manager) && recipient->Sounds && recipient->Sounds->Reward)
                Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), recipient->Sounds->Reward, 0.0f, 0, 0);
        }
    }
    if (owner == leaf_c::Current_Pointer_Field_4C(manager)) {
        auto* recipient = static_cast<Market_Player_ZS*>(collision::Find_Owner_By_Index(manager, buyer->OwnerIndex));
        auto* sounds = recipient ? recipient->Sounds : nullptr;
        // Original dereferences the null sounds pointer on the missing-player path.
        if (sounds->Market) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sounds->Market, 0.0f, 0, 0);
    }
    void* recipient = collision::Find_Owner_By_Index(manager, buyer->OwnerIndex);
    void* current = leaf_c::Current_Pointer(manager);
    if (recipient == current) *engine::ui::Command_Bar_At<std::uint8_t,0x140b29088>() = 0;
    Schedule_Hero_Respawn_ZI(buyer, respawn, delay, 1);
    leaf_h::Release_Self_And_Child(reinterpret_cast<leaf_h::ReleasableObject*>(buyer));
    return true;
}
REIMPL_REPLACE(0x14061ab60, leaf::Complete_Black_Market_Action_ZS);
}

#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
struct Owner_Type_Flags_ZS { std::uint8_t Pad[0x90]; std::uint8_t To_First; std::uint8_t To_Next; };
static_assert(offsetof(Owner_Type_Flags_ZS, To_First) == 0x90);
static_assert(offsetof(Owner_Type_Flags_ZS, To_Next) == 0x91);
struct Ability_Empty_Base_ZS { void* Vtable; std::uint8_t Empty_Base; };
static_assert(offsetof(Ability_Empty_Base_ZS, Empty_Base) == 8);
struct Object_Mode_ZS { std::uint8_t Pad[0x20]; void* Game; };
static_assert(offsetof(Object_Mode_ZS, Game) == 0x20);
}
namespace leaf {
void Refresh_Object_Attachments_ZS(void* self) {
    auto* object = static_cast<GameObjectClass*>(self);
    if (static_cast<Owner_Type_Flags_ZS*>(object->Type)->To_First) {
        auto id = Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());
        if (id != -1 && id != object->OwnerIndex) Change_Object_Owner_ZH(object, id, nullptr);
    }
    if (static_cast<Owner_Type_Flags_ZS*>(object->Type)->To_Next) {
        auto id = Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>());
        if (id != -1 && id != object->OwnerIndex) Change_Object_Owner_ZH(object, id, nullptr);
    }
    if (object->Unknown2E8) {
        Remove_Attached_Model_PT(object);
        object->Unknown2E0 = object->Unknown2E8;
        Attach_Object_Render_Model_UQ(object);
        object->Unknown2E8 = 0;
    }
    for (std::int32_t i = 0; i < static_cast<std::int8_t>(object->Unknown288 & 0xff); ++i) {
        void* behavior = static_cast<void**>(object->Unknown278)[static_cast<std::int8_t>(i)];
        // Signature from call site 0x1403953b5: rcx=behavior, rdx=object.
        using Notify = void (*)(void*, void*);
        reinterpret_cast<Notify>((*static_cast<void***>(behavior))[11])(behavior, object);
    }
    auto* hardpoints = static_cast<DynamicVectorClass<void*>*>(object->HardPoints);
    if (hardpoints) {
        for (std::int32_t i = 0; i < hardpoints->ActiveCount; ++i) {
            if (hardpoints->Vector[i]) {
                leaf_fa::Scale_Fraction_And_Reset_Target_Entry(hardpoints->Vector[i]);
                hardpoints = static_cast<DynamicVectorClass<void*>*>(object->HardPoints);
            }
        }
    }
    // 0x14001fa90 is the folded empty callback; preserve the call.
    if (object->SpecialAbilityData) Empty_Routine_With_Context_XA(
        &reinterpret_cast<Ability_Empty_Base_ZS*>(object->SpecialAbilityData)->Empty_Base);
    Ensure_Movement_Coordinator_UQ(object);
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    // Signature from call site 0x140395433: rcx=game, only al is read.
    using Is_Mode = std::uint8_t (*)(void*);
    if (game && reinterpret_cast<Is_Mode>(game->Vtable[30])(game) == 1 && object->Mode) {
        void* owning_game = static_cast<Object_Mode_ZS*>(object->Mode)->Game;
        if (owning_game && owning_game == game) {
            Set_Engine_Idle_Audio_XJ(object, 1);
            Set_Engine_Moving_Audio_BU(object, 0);
        }
    }
    if (collision::Type_Behavior_Index(object->Type, 0) == 0x40) {
        void* player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerIndex);
        if (player) Adjust_Owner_Death_Counter_ZI(player, 1);
    }
}
REIMPL_REPLACE(0x1403952e0, leaf::Refresh_Object_Attachments_ZS);
}

#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
namespace {
// Formation's hashed per-object planar center and object pointer vector.
struct Formation_Node_ZS { Formation_Node_ZS* Next; Formation_Node_ZS* Prev; std::int32_t Id; float X; float Y; };
static_assert(offsetof(Formation_Node_ZS, Prev) == 8);
static_assert(offsetof(Formation_Node_ZS, Id) == 0x10);
static_assert(offsetof(Formation_Node_ZS, X) == 0x14);
static_assert(offsetof(Formation_Node_ZS, Y) == 0x18);
struct Formation_Bucket_ZS { Formation_Node_ZS* First; Formation_Node_ZS* Last; };
static_assert(sizeof(Formation_Bucket_ZS) == 0x10);
struct Formation_ZS {
    GameObjectClass** First; GameObjectClass** Last;
    std::uint8_t Pad10[0xf8]; Formation_Node_ZS* Sentinel;
    std::uint8_t Pad110[8]; Formation_Bucket_ZS* Buckets;
    std::uint8_t Pad120[0x10]; std::uint64_t Mask;
    std::uint8_t Pad138[0x118]; float Half_Width; float Half_Height;
};
static_assert(offsetof(Formation_ZS, First) == 0);
static_assert(offsetof(Formation_ZS, Last) == 8);
static_assert(offsetof(Formation_ZS, Sentinel) == 0x108);
static_assert(offsetof(Formation_ZS, Buckets) == 0x118);
static_assert(offsetof(Formation_ZS, Mask) == 0x130);
static_assert(offsetof(Formation_ZS, Half_Width) == 0x250);
static_assert(offsetof(Formation_ZS, Half_Height) == 0x254);
}
namespace leaf {
float* Calculate_Formation_Extents_ZS(void* self) {
    auto* formation = static_cast<Formation_ZS*>(self);
    float half_width;
    float half_height;
    if (!Prepare_Formation_Path_ZJ(self, 0)) {
        const float footprint = Sum_Object_Footprints_PA(self);
        float scale = foundation::Square_Root(footprint);
        scale = scale * 20.0f; // 0x1408007e8
        scale = scale * 0.5f; // 0x1408007c0
        scale = scale * 1.100000023841858f; // 0x140819b38
        half_width = scale;
        half_height = scale;
    } else {
        float min_x = 0.0f, max_x = 0.0f, min_y = 0.0f, max_y = 0.0f;
        for (std::uint32_t i = 0; i < static_cast<std::uint32_t>(
                 (reinterpret_cast<std::uintptr_t>(formation->Last) - reinterpret_cast<std::uintptr_t>(formation->First)) >> 3); ++i) {
            const auto count = (reinterpret_cast<std::uintptr_t>(formation->Last) - reinterpret_cast<std::uintptr_t>(formation->First)) >> 3;
            if (static_cast<std::uint64_t>(i) >= count) continue;
            auto* object = formation->First[i];
            if (!object) continue;
            const auto id = object->Unknown50;
            const std::uint32_t seed = (static_cast<std::uint32_t>(id) ^ 0xdeadbeefu) & 0x7fffffffu;
            const std::uint32_t quotient = seed / 127773u;
            const std::uint32_t remainder = seed - quotient * 127773u;
            const auto mixed = static_cast<std::int32_t>(remainder * 16807u - quotient * 2836u);
            const auto hash = mixed < 0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(mixed) + 0x7fffffffu) : mixed;
            const auto bucket = formation->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)) & formation->Mask];
            auto* node = bucket.Last;
            if (node == formation->Sentinel) continue;
            if (node->Id > id) {
                while (node->Id > id) {
                    if (node == bucket.First) { node = formation->Sentinel; break; }
                    node = node->Prev;
                }
            }
            if (node == formation->Sentinel || node->Id < id) continue;
            if (!node) node = formation->Sentinel;
            if (node == formation->Sentinel) continue;
            const float x = node->X;
            const float y = node->Y;
            float height, width;
            collision::Collision_Object_Dimensions(object, &height, &width);
            if (i == 0 || min_x > x - width) min_x = x - width;
            if (i == 0 || x + width > max_x) max_x = x + width;
            if (i == 0 || min_y > y - height) min_y = y - height;
            if (i == 0 || y + height > max_y) max_y = y + height;
        }
        half_width = (max_x - min_x) * 0.5f;
        half_height = (max_y - min_y) * 0.5f;
    }
    formation->Half_Width = half_width;
    formation->Half_Height = half_height;
    return &formation->Half_Width;
}
REIMPL_REPLACE(0x140411640, leaf::Calculate_Formation_Extents_ZS);
}

#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
// Formation command layout from 0x140646a33..0x140646a73 and 0x140646c38.
#pragma pack(push, 4)
struct Formation_Command_ZS {
    float Position[3]; std::uint32_t Reserved0c;
    std::uint32_t Zero10[2]; std::uint32_t Sentinel18[3];
    std::uint32_t Mode; std::uint64_t Object; std::uint64_t Zero30;
    std::uint64_t Zero38;
    union { std::uint64_t Zero40; struct { std::uint32_t Lower; float Duration; } Timing; };
    std::uint32_t Kind;
    std::uint64_t Mask; std::uint64_t Sentinel54;
    std::uint32_t Zero5c; std::uint32_t Flags; std::uint8_t Padding64[4];
};
#pragma pack(pop)
static_assert(offsetof(Formation_Command_ZS, Position) == 0);
static_assert(offsetof(Formation_Command_ZS, Reserved0c) == 0xc);
static_assert(offsetof(Formation_Command_ZS, Zero10) == 0x10);
static_assert(offsetof(Formation_Command_ZS, Sentinel18) == 0x18);
static_assert(offsetof(Formation_Command_ZS, Mode) == 0x24);
static_assert(offsetof(Formation_Command_ZS, Object) == 0x28);
static_assert(offsetof(Formation_Command_ZS, Zero30) == 0x30);
static_assert(offsetof(Formation_Command_ZS, Zero38) == 0x38);
static_assert(offsetof(Formation_Command_ZS, Zero40) == 0x40);
static_assert(offsetof(Formation_Command_ZS, Kind) == 0x48);
static_assert(offsetof(Formation_Command_ZS, Mask) == 0x4c);
static_assert(offsetof(Formation_Command_ZS, Sentinel54) == 0x54);
static_assert(offsetof(Formation_Command_ZS, Zero5c) == 0x5c);
static_assert(offsetof(Formation_Command_ZS, Flags) == 0x60);
static_assert(sizeof(Formation_Command_ZS) == 0x68);
struct Locomotor_Type_ZS { std::uint8_t Pad[0x1e24]; float Elevation; };
static_assert(offsetof(Locomotor_Type_ZS, Elevation) == 0x1e24);
}
namespace leaf {
bool Advance_Locomotor_Position_ZS(void* self) {
    auto* locomotor = static_cast<Locomotor_ZS*>(self);
    auto* object = reinterpret_cast<GameObjectClass*>(locomotor->Object);
    auto* state = locomotor->Object->State;
    if (!state) return true;
    Set_Object_Position_Pair(object, reinterpret_cast<const float*>(&object->Unknown90));
    object = reinterpret_cast<GameObjectClass*>(locomotor->Object);
    float position[4];
    position[0] = object->PositionX + state->Displacement[0];
    position[2] = state->Displacement[2] + object->PositionZ;
    position[1] = state->Displacement[1] + object->PositionY;
    void* queue = state->Queue;
    if (queue) {
        Formation_Command_ZS command;
        command.Reserved0c = 0;
        command.Zero10[0] = 0; command.Zero10[1] = 0;
        command.Sentinel18[0] = command.Sentinel18[1] = command.Sentinel18[2] = 0x5d5e0b6b;
        command.Object = 0; command.Zero30 = 0; command.Zero38 = 0; command.Zero40 = 0;
        command.Mask = 0x3f; command.Sentinel54 = 0x5d5e0b6b;
        command.Zero5c = 0; command.Flags = 0x1000001; command.Mode = 1;
        auto* target = static_cast<GameObjectClass*>(Find_Queued_Target_CF(queue, nullptr, -1));
        if (target) {
            const float* goal = static_cast<const float*>(foundation::Last_Movement_Command(queue));
            if (goal[0] == target->PositionX && goal[1] == target->PositionY && goal[2] == target->PositionZ) {
                float direction[4];
                direction[0] = state->Displacement[0]; direction[1] = state->Displacement[1]; direction[2] = 0;
                normalize_constraint_vector(direction);
                void* type = GameObject_Get_Effective_Type_OV(locomotor->Object);
                const float scale = Get_Object_Scale_WI(type, locomotor->Object);
                command.Position[1] = direction[1] * scale + target->PositionY;
                command.Position[0] = direction[0] * scale + target->PositionX;
                type = GameObject_Get_Effective_Type_OV(locomotor->Object);
                command.Position[2] = static_cast<Locomotor_Type_ZS*>(type)->Elevation + target->PositionZ;
            } else {
                command.Position[0] = target->PositionX;
                command.Position[1] = target->PositionY;
                command.Position[2] = target->PositionZ;
            }
        } else {
            void* first = foundation::First_Movement_Order(queue);
            float first_buffer[4];
            const float* point = Clamp_Position_To_Mode_PT(first, first_buffer, locomotor->Object);
            command.Position[0] = point[0]; command.Position[1] = point[1]; command.Position[2] = point[2];
            first = foundation::First_Movement_Order(queue);
            point = Clamp_Position_To_Mode_PT(first, first_buffer, locomotor->Object);
            void* last = static_cast<void*>(foundation::Last_Movement_Command(queue));
            float last_buffer[8];
            const float* endpoint = Clamp_Position_To_Mode_PT(last, last_buffer, locomotor->Object);
            if (endpoint[0] == point[0] && endpoint[1] == point[1] && endpoint[2] == point[2]) {
                command.Position[0] = command.Position[0] + *engine::config::Game_Constants_Field<float,0x147c>() * 2.0f; // 0x1408007d4
                command.Position[1] = command.Position[1] + 0.0f;
                command.Position[2] = command.Position[2] + 0.0f;
            }
        }
        command.Kind = 4;
        Queue_Formation_Command_ZJ(queue, &command);
        object = reinterpret_cast<GameObjectClass*>(locomotor->Object);
    }
    Set_Position_Refresh(object, position, 0);
    return true;
}
REIMPL_REPLACE(0x140646990, leaf::Advance_Locomotor_Position_ZS);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
struct Launch_Policy_ZS { std::uint8_t Pad[0x10]; std::uint8_t Enabled; };
static_assert(offsetof(Launch_Policy_ZS, Enabled) == 0x10);
struct Launch_Type_ZS { std::uint8_t Pad[0x1fe8]; std::int32_t Kind; };
static_assert(offsetof(Launch_Type_ZS, Kind) == 0x1fe8);
struct Launch_Ability_ZS {
    void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name;
    std::uint8_t Pad38[0x138]; Launch_Policy_ZS* Policy;
    std::uint8_t Pad178[0x30]; std::uint8_t Require_Player;
    std::uint8_t Pad1a9[0xf]; Launch_Type_ZS* Type;
};
static_assert(offsetof(Launch_Ability_ZS, Name) == 0x18);
static_assert(offsetof(Launch_Ability_ZS, Policy) == 0x170);
static_assert(offsetof(Launch_Ability_ZS, Require_Player) == 0x1a8);
static_assert(offsetof(Launch_Ability_ZS, Type) == 0x1b8);
struct Launch_Player_ZS { std::uint8_t Pad[0x62]; std::uint8_t Disabled; };
static_assert(offsetof(Launch_Player_ZS, Disabled) == 0x62);
struct Launch_State_ZS { std::uint8_t Pad[0x158]; game_stl::String Name; std::int32_t Target_Id; std::uint8_t Active; };
static_assert(offsetof(Launch_State_ZS, Name) == 0x158);
static_assert(offsetof(Launch_State_ZS, Target_Id) == 0x178);
static_assert(offsetof(Launch_State_ZS, Active) == 0x17c);
struct Interface_Flags_ZS { std::uint8_t Pad[0x378]; std::int8_t Status; };
static_assert(offsetof(Interface_Flags_ZS, Status) == 0x378);
}
namespace leaf {
bool Begin_Projectile_Launch_ZS(void* self, void* source, void* destination) {
    auto* ability = static_cast<Launch_Ability_ZS*>(self);
    auto* object = static_cast<GameObjectClass*>(source);
    auto* target = static_cast<GameObjectClass*>(destination);
    // Signature from 0x140700881: rcx=self, rdx=source and r8=destination
    // remain untouched entry parameters. Only al is consumed.
    using Enabled = bool (*)(void*, void*, void*);
    if (!reinterpret_cast<Enabled>(ability->Vtable[5])(self, source, destination)) return false;
    auto* state = reinterpret_cast<Launch_State_ZS*>(object->SpecialAbilityData);
    if (!state) return false;
    if (ability->Require_Player == 1 && ability->Policy->Enabled == 0) {
        void* player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerIndex);
        if (! ::players::Control_Source_Present<bool, void*>(player)) return false;
        player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerIndex);
        if (static_cast<Launch_Player_ZS*>(player)->Disabled) return false;
    }
    if (!Check_Target_With_Script_Override(self, object, target, nullptr) ||
        Check_Target_Exclusion_With_Script_Override(self, object, target, nullptr) ||
        !ability->Type || ability->Type->Kind != 3) return false;
    float angle = 0, speed = 0;
    if (!Solve_Projectile_Launch_CG(ability->Type, &object->PositionX, &target->PositionX, &angle, &speed)) return false;
    bool launch = true;
    if (reinterpret_cast<Interface_Flags_ZS*>(object)->Status != -1) {
        void* interface_object = object->Get_Interface(0x46);
        if (interface_object) {
            const float cooldown = reimpl::original<float (*)(void*, std::int32_t)>(0x14042f710)(interface_object, 0x16);
            if (cooldown > 0.0f) launch = false; // Unordered follows the launch path.
        }
    }
    if (launch) {
        float rotation[4];
        Direction_To_Euler_BV(rotation, &object->PositionX, &target->PositionX);
        std::uint64_t zero = 0;
        std::memcpy(rotation, &zero, 8);
        Set_Object_Position_Pair(object, rotation);
        Refresh_Object_Then_Forward(object);
        Lock_Current_Orders_ZH(object, 1);
        state->Active = 1;
        if (&state->Name != &ability->Name) Assign_String_TA(&state->Name, ability->Name.c_str(), ability->Name.Size);
        state->Target_Id = target->Unknown50;
        void* interface_object = object->Get_Interface(9);
        if (interface_object) {
            // Signature from 0x140700a37: rcx=interface; rdx is the vtable scratch.
            using Reset = void (*)(void*);
            reinterpret_cast<Reset>((*static_cast<void***>(interface_object))[24])(interface_object);
        }
        Apply_Effect_To_Two_Objects_CG(self, object, target);
    }
    return true;
}
REIMPL_REPLACE(0x140700860, leaf::Begin_Projectile_Launch_ZS);
}

#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
namespace {
struct Effect_Links_ZS { void* Root; void* Receiver; void* Effect; std::uint64_t Unused; };
static_assert(offsetof(Effect_Links_ZS, Root) == 0);
static_assert(offsetof(Effect_Links_ZS, Receiver) == 8);
static_assert(offsetof(Effect_Links_ZS, Effect) == 0x10);
static_assert(sizeof(Effect_Links_ZS) == 0x20);
struct Special_Effects_ZS {
    std::uint8_t Pad[0x248]; Effect_Links_ZS* Links; void* Render_Effect; std::uint32_t Active;
};
static_assert(offsetof(Special_Effects_ZS, Links) == 0x248);
static_assert(offsetof(Special_Effects_ZS, Render_Effect) == 0x250);
static_assert(offsetof(Special_Effects_ZS, Active) == 0x258);
void* Signal_Dispatcher_ZS() {
    void* singleton=engine::signals::Get_Dispatcher();
    return singleton;
}
// Same release sequence in 0x1406fa191..0x1406fa20f and 0x140710ae4..b62.
void Release_Effect_Links_ZS(Effect_Links_ZS* links) {
    if (links->Root) reimpl::original<void (*)(void*)>(0x14037f9d0)(links->Root);
    if (links->Effect && links->Receiver) {
        // Signature from 0x1406fa1b3: rcx=receiver, rdx=effect; return ignored.
        using Detach = void (*)(void*, void*);
        reinterpret_cast<Detach>((*static_cast<void***>(links->Receiver))[6])(links->Receiver, links->Effect);
    }
    auto release = [](void* object, void* rdx) {
        // Signature from 0x1406fa1c5/1de/1f6/204, slot 1: rcx is object;
        // rdx is effect when freshly loaded, otherwise zero/don't-care.
        using Release = void (*)(void*, void*);
        reinterpret_cast<Release>((*static_cast<void***>(object))[1])(object, rdx);
    };
    if (links->Effect) { release(links->Effect, links->Effect); links->Effect = nullptr; }
    links->Receiver = nullptr;
    void* effect = nullptr;
    void* root = links->Root;
    if (root) {
        release(root, nullptr);
        links->Root = nullptr;
        root = nullptr;
        effect = links->Effect;
    }
    if (effect) { release(effect, effect); root = links->Root; }
    if (root) release(root, nullptr);
    reimpl::call<void>(0x140769c94, links, std::uint64_t{0x20});
}
}
namespace leaf {
void Remove_Named_Ability_Effect_ZS(void* self, void* source, void* target) {
    Remove_Named_Object_Effect(self, source, target, 0);
    auto* object = static_cast<GameObjectClass*>(source);
    if (target) {
        auto* state = reinterpret_cast<Special_Effects_ZS*>(object->SpecialAbilityData);
        auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
        // Signature from 0x1406fa170: rcx=game, rax is tested.
        using Get_Renderer = void* (*)(void*);
        if (state && game && reinterpret_cast<Get_Renderer>(game->Vtable[32])(game)) {
            bool changed = false;
            if (state->Links) { Release_Effect_Links_ZS(state->Links); state->Links = nullptr; changed = true; }
            if (state->Render_Effect) {
                reimpl::original<void (*)(void*)>(0x1407dcd00)(state->Render_Effect);
                state->Render_Effect = nullptr;
                changed = true;
            }
            if (changed && reinterpret_cast<Interface_Flags_ZS*>(object)->Status != -1) {
                void* interface_object = object->Get_Interface(0x46);
                if (interface_object) Arm_Modified_Recharge_VV(interface_object, 0x1f);
            }
        }
    }
    auto* state = reinterpret_cast<Special_Effects_ZS*>(object->SpecialAbilityData);
    if (state) {
        state->Active = 0;
        struct Position { std::uint64_t XY; std::uint32_t Z; } position{0, 0};
        Perform_Ability_ZH(object, 0x1f, 0, &position, -1, 0x3fffff);
        void* dispatcher = Signal_Dispatcher_ZS();
        Dispatch_Optional_Signal_UB(dispatcher, static_cast<SignalGeneratorClass*>(object), 0x29, 0);
    }
}
REIMPL_REPLACE(0x1406fa120, leaf::Remove_Named_Ability_Effect_ZS);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
namespace {
// ReferenceListClass<GameObjectClass>, vtable verified by RTTI 0x14085b948.
struct Object_Reference_List_ZS {
    void* Vtable; Reference_Node_ZS Sentinel; std::uint64_t Zero28;
    std::int32_t Count; std::uint32_t Step; std::int32_t Tag;
    std::uint8_t Pad3c[4]; std::uint64_t Zero40;
};
static_assert(offsetof(Object_Reference_List_ZS, Sentinel) == 8);
static_assert(offsetof(Object_Reference_List_ZS, Zero28) == 0x28);
static_assert(offsetof(Object_Reference_List_ZS, Count) == 0x30);
static_assert(offsetof(Object_Reference_List_ZS, Step) == 0x34);
static_assert(offsetof(Object_Reference_List_ZS, Tag) == 0x38);
static_assert(offsetof(Object_Reference_List_ZS, Zero40) == 0x40);
static_assert(sizeof(Object_Reference_List_ZS) == 0x48);
void Construct_Object_List_ZS(Object_Reference_List_ZS& list) {
    gameobject::Construct_Registry_Reference_List(&list);
}
void Destroy_Object_List_ZS(Object_Reference_List_ZS& list) {
    gameobject::Install_Registry_Reference_List_Table(&list);
    while (list.Sentinel.Next != &list.Sentinel) {
        void* reference = list.Sentinel.Next->Reference;
        if (!reference || reinterpret_cast<std::uintptr_t>(reference) == 0x18) break;
        void* out;
        reference = leaf::Take_First_Membership(&list, &out);
        if (reference && reinterpret_cast<std::uintptr_t>(reference) != 0x18) {
            auto* object = reinterpret_cast<GameObjectClass*>(reinterpret_cast<std::uintptr_t>(reference) - 0x18);
            // GameObjectClass / IRootClass slot 1, rcx only; 0x140632a1a / 0x140632ac2.
            object->Release();
        }
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(&list);
}
void Add_Referenced_Object_ZS(Object_Reference_List_ZS& list, GameObjectClass* object) {
    void* member = object ? static_cast<MultiLinkedListMember*>(object) : nullptr;
    if (leaf::Attach_Intrusive_Membership_BP(&list, member, 1) == true) object->AddRef();
}
struct Team_Span_ZS { std::uint8_t Pad[0x10]; GameObjectClass** Items; std::int32_t Count; };
static_assert(offsetof(Team_Span_ZS, Items) == 0x10);
static_assert(offsetof(Team_Span_ZS, Count) == 0x18);
struct Team_Status_ZS { std::uint8_t Pad[0x348]; std::int8_t Status; };
static_assert(offsetof(Team_Status_ZS, Status) == 0x348);
void Initialize_Command_ZS(Formation_Command_ZS& command, const float* position, std::uint32_t mode, std::uint32_t kind) {
    command.Position[0] = position[0]; command.Position[2] = position[2]; command.Position[1] = position[1];
    command.Reserved0c = 0; command.Zero10[0] = 0; command.Zero10[1] = 0;
    command.Sentinel18[0] = command.Sentinel18[1] = command.Sentinel18[2] = 0x5d5e0b6b;
    command.Object = 0; command.Zero30 = 0; command.Zero38 = 0; command.Zero40 = 0;
    command.Mask = 0x3f; command.Sentinel54 = 0x5d5e0b6b; command.Zero5c = 0;
    command.Flags = 0x1000001; command.Mode = mode; command.Kind = kind;
}
}
namespace leaf {
bool Move_Linked_Team_ZS(void* self, const float* point) {
    auto* object = static_cast<GameObjectClass*>(self);
    auto* team = object->Unknown2B0;
    const bool grouped = team && reinterpret_cast<Team_Status_ZS*>(team)->Status != -1;
    if (grouped && Get_First_Node_Link(team->TeamData) != object) return false;
    Object_Reference_List_ZS list;
    Construct_Object_List_ZS(list);
    Formation_Command_ZS command;
    Initialize_Command_ZS(command, point, 1, 5);
    if (grouped) {
        auto* members = reinterpret_cast<Team_Span_ZS*>(team->TeamData);
        const std::int64_t count = members->Count;
        for (std::int64_t i = 0; i < count; ++i) {
            GameObjectClass* member = static_cast<std::int32_t>(i) < members->Count ? members->Items[i] : nullptr;
            Add_Referenced_Object_ZS(list, member);
        }
        Add_Referenced_Object_ZS(list, team);
    } else Add_Referenced_Object_ZS(list, object);
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    Move_Object_List_ZL(game->Registry, &list, point, &command, 0, 0);
    Destroy_Object_List_ZS(list);
    return true;
}
REIMPL_REPLACE(0x1406327d0, leaf::Move_Linked_Team_ZS);
}

#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/lua/script/game_interfaces.hpp"
namespace {
struct Attack_Group_Event_ZS {
    std::uint8_t Pad[0x48]; std::uint32_t Target; std::int32_t Count;
    std::uint32_t Objects[127]; std::int32_t Mode; std::int32_t Ability; std::int32_t Attack;
};
static_assert(offsetof(Attack_Group_Event_ZS, Target) == 0x48);
static_assert(offsetof(Attack_Group_Event_ZS, Count) == 0x4c);
static_assert(offsetof(Attack_Group_Event_ZS, Objects) == 0x50);
static_assert(offsetof(Attack_Group_Event_ZS, Mode) == 0x24c);
static_assert(offsetof(Attack_Group_Event_ZS, Ability) == 0x250);
static_assert(offsetof(Attack_Group_Event_ZS, Attack) == 0x254);
struct Object_Movement_Flags_ZS { std::uint8_t Pad[0x3a0]; std::uint8_t Flags; };
static_assert(offsetof(Object_Movement_Flags_ZS, Flags) == 0x3a0);
struct Coordinator_Members_ZS { std::uint8_t Pad[0x28]; void** First; void** Last; };
static_assert(offsetof(Coordinator_Members_ZS, First) == 0x28);
static_assert(offsetof(Coordinator_Members_ZS, Last) == 0x30);
void* Movement_System_ZS() {
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    // Signature from 0x1404299ce / 0x140409e6f: rcx=game;
    // rdx in the first call is only the vtable scratch.
    using Get = void* (*)(void*);
    return reinterpret_cast<Get>(game->Vtable[69])(game);
}
std::int32_t Coordinator_Count_ZS(void* self) {
    auto* group = static_cast<Coordinator_Members_ZS*>(self);
    return static_cast<std::int32_t>((reinterpret_cast<std::uintptr_t>(group->Last) - reinterpret_cast<std::uintptr_t>(group->First)) >> 3);
}
void Add_Movement_Object_ZS(void* system, game::MovementCoordinatorClass* coordinator, GameObjectClass* object) {
    if (leaf::Can_Move_Object_PU(system, object)) {
        leaf::Remove_Object_From_Coordinators_NM(system, object);
        coordinator->Add_Object(object, false); // MovementCoordinatorClass slot 3.
    }
}
struct Move_Group_Event_ZS {
    std::uint8_t Pad[0x24]; std::int32_t Entry;
    std::uint8_t Pad28[0x20]; float Duration; std::uint32_t Objects[127]; std::int32_t Count;
};
static_assert(offsetof(Move_Group_Event_ZS, Entry) == 0x24);
static_assert(offsetof(Move_Group_Event_ZS, Duration) == 0x48);
static_assert(offsetof(Move_Group_Event_ZS, Objects) == 0x4c);
static_assert(offsetof(Move_Group_Event_ZS, Count) == 0x248);
}
namespace leaf {
void Execute_Group_Attack_ZS(void* self) {
    auto* event = static_cast<Attack_Group_Event_ZS*>(self);
    if (static_cast<std::uint32_t>(event->Ability) - 1u >= 0x4c) return;
    auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
    static const bool suite=engine::development::Background()&&
        engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1";
    const auto trace=[&](const char* step,unsigned id){
        if(suite&&event->Ability==41){
            std::fprintf(stderr,"Fork ion execute: frame=%u step=%s actor=%u target=%u mode=%d count=%d\n",
                         game->Frame,step,id,event->Target,event->Mode,event->Count);
            std::fflush(stderr);
        }
    };
    trace("begin",0);
    auto* target = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(game->Registry, event->Target));
    if (!target || (reinterpret_cast<Object_Movement_Flags_ZS*>(target)->Flags & 2)) return;
    void* system = Movement_System_ZS();
    if (!system) return;
    auto* coordinator = static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system));
    if (!coordinator) return;
    for (std::int32_t i = 0; i < event->Count; ++i) {
        game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
        auto* object = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(game->Registry, event->Objects[i]));
        if (!object || !object->SpecialAbilityData || !Can_Perform_Object_Action_VN(object, event->Ability, 1, 1)) {trace("eligibility",event->Objects[i]);continue;}
        auto* ability = reinterpret_cast<Ability_Empty_Base_ZS*>(object->SpecialAbilityData);
        if (static_cast<std::uint8_t>(Invoke_Ability_UU(&ability->Empty_Base, event->Mode, target)) == 0) {trace("target",event->Objects[i]);continue;}
        if (object->Unknown2B0 && reinterpret_cast<Team_Status_ZS*>(object->Unknown2B0)->Status != -1) {trace("parent",event->Objects[i]);continue;}
        const auto bypass = Relate_Flag_Owner_Pair_Entry(object, static_cast<std::uint32_t>(target->OwnerIndex), 0);
        if (Dispatch_Attack_WB(object, target, event->Attack, 1, event->Mode, static_cast<std::uint32_t>(event->Ability), bypass) != true) {trace("attack",event->Objects[i]);continue;}
        if(suite&&event->Ability==41){
            std::fprintf(stderr,"Fork ion dispatch: frame=%u ability=41 actor=%u owner=%d count=%d target=%u\n",
                         game->Frame,event->Objects[i],object->OwnerIndex,event->Count,event->Target);
            std::fflush(stderr);
        }
        if(suite&&(event->Ability==59||event->Ability==73)){
            std::fprintf(stderr,"Fork suite land dispatch: ability=%d actor=%u owner=%d count=%d target=%u\n",
                         event->Ability,event->Objects[i],object->OwnerIndex,event->Count,event->Target);
            std::fprintf(stderr,"Fork suite dispatch tick: ability=%d actor=%u frame=%u\n",
                         event->Ability,event->Objects[i],game->Frame);
            std::fflush(stderr);
        }
        Add_Movement_Object_ZS(system, coordinator, object);
        if (reinterpret_cast<Team_Status_ZS*>(object)->Status != -1) {
            void* members = object->Get_Interface(0x16);
            const auto count = collision::Interface_Member_Count(members);
            for (std::int32_t j = 0; j < count; ++j) {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(members, j));
                if (member) Add_Movement_Object_ZS(system, coordinator, member);
            }
        }
    }
    if (Coordinator_Count_ZS(coordinator) == 0) Remove_Pointer_And_Delete_Entry(system, coordinator);
    else {
        Formation_Command_ZS command;
        const float zero[3] = {0, 0, 0};
        Initialize_Command_ZS(command, zero, 3, 0);
        command.Object = reinterpret_cast<std::uintptr_t>(gameobject::Has_Link_Object_With_Byte_348(target) ? target->Unknown2B0 : target);
        Set_Movement_Destination_ZL(coordinator, &command);
    }
}
REIMPL_REPLACE(0x140429960, leaf::Execute_Group_Attack_ZS);

void Execute_Group_Move_Order_ZS(void* self) {
    auto* event = static_cast<Move_Group_Event_ZS*>(self);
    event->Duration = net::Quantize_Range(net::Event_Quantizers().data(), event->Duration, 6);
    Object_Reference_List_ZS selected;
    Construct_Object_List_ZS(selected);
    Object_Reference_List_ZS* objects = nullptr;
    if (event->Count == 0) {
        auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
        objects = reinterpret_cast<Object_Reference_List_ZS*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(game->Registry), event->Entry));
    } else if (event->Count > 0) {
        for (std::int32_t i = 0; i < event->Count; ++i) {
            auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
            auto* object = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(game->Registry, event->Objects[i]));
            if (object) Add_Referenced_Object_ZS(selected, object);
        }
        if (selected.Count) objects = &selected;
    }
    if (objects) {
        void* system = Movement_System_ZS();
        auto* coordinator = system ? static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system)) : nullptr;
        if (coordinator) {
            Object_Reference_List_ZS unused;
            Construct_Object_List_ZS(unused);
            for (auto* node = objects->Sentinel.Next; node != &objects->Sentinel; node = node->Next) {
                auto* object = node->Reference ? reinterpret_cast<GameObjectClass*>(reinterpret_cast<std::uintptr_t>(node->Reference) - 0x18) : nullptr;
                if (Can_Move_Object_PU(system, object) &&
                    static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>( 0)))) {
                    Remove_Object_From_Coordinators_NM(system, object);
                    coordinator->Add_Object(object, false);
                }
            }
            if (Coordinator_Count_ZS(coordinator) != 0) {
                Formation_Command_ZS command;
                const float zero[3] = {0, 0, 0};
                Initialize_Command_ZS(command, zero, 4, 0);
                command.Timing.Duration = event->Duration;
                command.Zero5c = 1;
                Set_Movement_Destination_ZL(coordinator, &command);
            }
            Destroy_Object_List_ZS(unused);
        }
    }
    Destroy_Object_List_ZS(selected);
}
REIMPL_REPLACE(0x140409d30, leaf::Execute_Group_Move_Order_ZS);
}

#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include <intrin.h>
namespace {
// Eleven modifier trees constructed by 0x140535cb0; reduction uses tree six.
struct Modifier_Tree_ZS { void* Head; std::uint64_t Count; float Value, Extra; std::uint8_t Flags[2], Padding[6]; };
struct Modifier_Settings_ZS { Modifier_Tree_ZS Trees[11]; };
static_assert(sizeof(Modifier_Tree_ZS) == 0x20);
static_assert(sizeof(Modifier_Settings_ZS) == 0x160);
struct Ability_Combat_ZS { std::uint8_t Pad[0x24]; std::uint32_t Reset, Amount; };
static_assert(offsetof(Ability_Combat_ZS, Reset) == 0x24);
static_assert(offsetof(Ability_Combat_ZS, Amount) == 0x28);
struct Ability_Type_ZS { std::uint8_t Pad[0x4f0]; std::uint32_t Amount; };
static_assert(offsetof(Ability_Type_ZS, Amount) == 0x4f0);
struct Ability_Source_State_ZS { std::uint8_t Pad[0x280]; void* Target; std::int32_t Id; std::uint8_t Active; };
static_assert(offsetof(Ability_Source_State_ZS, Target) == 0x280);
static_assert(offsetof(Ability_Source_State_ZS, Id) == 0x288);
static_assert(offsetof(Ability_Source_State_ZS, Active) == 0x28c);
struct Ability_Reference_ZS { std::uint8_t Pad[0x18]; std::int32_t Id; };
static_assert(offsetof(Ability_Reference_ZS, Id) == 0x18);
void Update_Combat_Modifier_ZS(GameObjectClass* object, GameObjectClass* source, Modifier_Settings_ZS& settings) {
    auto* combat = reinterpret_cast<Ability_Combat_ZS*>(object->TacticalCombatantData);
    if (combat) combat->Reset = 0;
    float factor = collision::Object_Behavior_Factor(object, 9);
    leaf::Construct_Eleven_Tree_Settings_LA(&settings);
    leaf::Merge_Object_Parameters_MC(object, &settings);
    // RTTI: Plus and GreaterThan functors, respectively.
    void* plus = engine::modifiers::Float_Plus_Table();
    void* greater = engine::modifiers::Float_Greater_Table();
    factor *= leaf::Reduce_Float_Modifiers_OV(&settings.Trees[6], &plus, &greater) + 1.0f; // 0x1407ffaf8
    const float value = static_cast<float>(reinterpret_cast<Ability_Type_ZS*>(source->Type)->Amount) * factor;
    combat->Amount = static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(value)));
}
}
namespace leaf {
void Apply_Combat_Modifier_ZS(void* self, void* source_arg, void* target, void* reference) {
    auto* source = static_cast<GameObjectClass*>(source_arg);
    Apply_Named_Object_Effect(self, source, target, 0, 0);
    if (reinterpret_cast<Team_Status_ZS*>(source)->Status != -1) {
        // Signature from call site 0x140706562: RCX object, EDX interface 0x16.
        using Query = void* (*)(void*, std::uint32_t);
        void* team = reinterpret_cast<Query>((*reinterpret_cast<void***>(source))[2])(source, 0x16);
        const std::int32_t count = collision::Interface_Member_Count(team);
        for (std::int32_t i = 0; i < count; ++i) {
            auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
            Modifier_Settings_ZS settings;
            Update_Combat_Modifier_ZS(member, source, settings);
            Destroy_Eleven_Trees_QQ(&settings);
        }
    }
    Modifier_Settings_ZS settings;
    Update_Combat_Modifier_ZS(source, source, settings);
    const float zero[3] = {0, 0, 0};
    Perform_Ability_ZH(source, 0x22, 1, zero, -1, 0x3fffff);
    auto* state = reinterpret_cast<Ability_Source_State_ZS*>(source->SpecialAbilityData);
    if (state) {
        state->Target = target;
        state->Active = 0;
        state->Id = reference ? static_cast<Ability_Reference_ZS*>(reference)->Id : -1;
    }
    Destroy_Eleven_Trees_QQ(&settings);
}
REIMPL_REPLACE(0x1407064e0, leaf::Apply_Combat_Modifier_ZS);
}

#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
namespace {
struct Modifier_Context_ZS { std::uint8_t Bytes[0x20]; };
struct Planet_Modifier_ZS { std::uint8_t Values[0x10]; Modifier_Context_ZS Context; };
static_assert(offsetof(Planet_Modifier_ZS, Context) == 0x10);
static_assert(sizeof(Planet_Modifier_ZS) == 0x30);
struct Modifier_Node_ZS { Modifier_Node_ZS *Left, *Parent, *Right; std::uint8_t Color, Nil; std::uint8_t Pad[6]; std::int32_t Key; };
static_assert(offsetof(Modifier_Node_ZS, Nil) == 0x19);
static_assert(offsetof(Modifier_Node_ZS, Key) == 0x20);
struct Modifier_Map_ZS { Modifier_Node_ZS* Head; std::uint64_t Count; };
struct Planet_Modifiers_ZS { std::uint8_t Pad[0xa0]; Modifier_Map_ZS Modifiers; };
static_assert(offsetof(Planet_Modifiers_ZS, Modifiers) == 0xa0);
struct Target_Combat_ZS { std::uint8_t Pad[0x132]; std::uint8_t Active; std::uint8_t Pad133[5]; Planet_Modifiers_ZS* Planet; };
static_assert(offsetof(Target_Combat_ZS, Active) == 0x132);
static_assert(offsetof(Target_Combat_ZS, Planet) == 0x138);
struct Siphon_Effects_ZS { std::uint8_t Pad[0x238]; Effect_Links_ZS* Links; void* Render_Effect; };
static_assert(offsetof(Siphon_Effects_ZS, Links) == 0x238);
static_assert(offsetof(Siphon_Effects_ZS, Render_Effect) == 0x240);
Modifier_Node_ZS* Next_Modifier_Node_ZS(Modifier_Node_ZS* node) {
    if (node->Right->Nil) {
        auto* parent = node->Parent;
        while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
        return parent;
    }
    node = node->Right;
    while (!node->Left->Nil) node = node->Left;
    return node;
}
}
namespace leaf {
void Remove_Planetary_Modifier_ZS(void* self, void* source_arg, void* target_arg) {
    auto* source = static_cast<GameObjectClass*>(source_arg);
    auto* target = static_cast<GameObjectClass*>(target_arg);
    Remove_Named_Object_Effect(self, source, target, 0);
    const float zero[3] = {0, 0, 0};
    Perform_Ability_ZH(source, 0x1e, 0, zero, -1, 0x3fffff);
    if (target) {
        auto* combat = reinterpret_cast<Target_Combat_ZS*>(target->TacticalCombatantData);
        if (combat->Planet) {
            Modifier_Context_ZS context;
            void* key_context = Init_Object_Key_From_Name(self, &context, source, 0);
            auto* map = &combat->Planet->Modifiers;
            for (auto* node = map->Head->Left; node != map->Head; node = Next_Modifier_Node_ZS(node)) {
                const auto key = node->Key;
                auto* values = static_cast<game_stl::Vector<Planet_Modifier_ZS>*>(Tree_Vector_Value_TA(map, &key));
                auto* item = values->First;
                while (item != values->Last) {
                    if (leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(&item->Context), reinterpret_cast<const leaf_h::RecordKey*>(key_context))) {
                        for (auto* next = item + 1; next != values->Last; ++next) std::memcpy(next - 1, next, sizeof(*next));
                        Clear_Object_Key_Record(&(values->Last - 1)->Context);
                        --values->Last;
                    } else ++item;
                }
            }
            Clear_Object_Key_Record(&context);
            auto* locomotor = reinterpret_cast<Locomotor_State_ZS*>(target->LocomotorData);
            if (locomotor && locomotor->Queue) Reset_State_If_Last_Item_Unready(locomotor->Queue);
            combat->Active = 0;
        }
        auto* state = reinterpret_cast<Siphon_Effects_ZS*>(source->SpecialAbilityData);
        auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
        // Signature from call site 0x140710ac3: RCX game, pointer result tested.
        using Renderer = void* (*)(void*);
        if (state && game && reinterpret_cast<Renderer>(game->Vtable[32])(game)) {
            bool changed = false;
            if (state->Links) { Release_Effect_Links_ZS(state->Links); state->Links = nullptr; changed = true; }
            if (state->Render_Effect) {
                reimpl::original<void (*)(void*)>(0x1407dcd00)(state->Render_Effect);
                state->Render_Effect = nullptr;
                changed = true;
            }
            if (changed && reinterpret_cast<Interface_Flags_ZS*>(source)->Status != -1) {
                void* ability = source->Get_Interface(0x46);
                if (ability) Refresh_Recharge_Preserving_Fraction_VX(ability, 0x1e);
            }
        }
    }
    Dispatch_Optional_Signal_UB(Signal_Dispatcher_ZS(), source ? static_cast<SignalGeneratorClass*>(source) : nullptr, 0x29, 0);
}
REIMPL_REPLACE(0x140710880, leaf::Remove_Planetary_Modifier_ZS);
}

#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Transport_Ability_ZS {
    void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name;
    std::uint8_t Pad38[0xf0]; void* Spawn_Type;
    std::uint8_t Pad130[0x60]; float Delay, Duration; game_stl::String Bone;
};
static_assert(offsetof(Transport_Ability_ZS, Name) == 0x18);
static_assert(offsetof(Transport_Ability_ZS, Spawn_Type) == 0x128);
static_assert(offsetof(Transport_Ability_ZS, Delay) == 0x190);
static_assert(offsetof(Transport_Ability_ZS, Duration) == 0x194);
static_assert(offsetof(Transport_Ability_ZS, Bone) == 0x198);
struct Transport_State_ZS {
    std::uint8_t Pad[0x39c]; std::int32_t Id, Delay;
    std::uint8_t Pad3a4[0xc]; std::int32_t Duration, Last_Frame;
};
static_assert(offsetof(Transport_State_ZS, Id) == 0x39c);
static_assert(offsetof(Transport_State_ZS, Delay) == 0x3a0);
static_assert(offsetof(Transport_State_ZS, Duration) == 0x3b0);
static_assert(offsetof(Transport_State_ZS, Last_Frame) == 0x3b4);
struct Game_Frame_ZS { std::uint8_t Pad[0x10]; std::int32_t Frame; };
static_assert(offsetof(Game_Frame_ZS, Frame) == 0x10);
struct Effect_List_Node_ZS { Effect_List_Node_ZS* Next; void* Prev; std::int32_t Id; };
static_assert(offsetof(Effect_List_Node_ZS, Id) == 0x10);
struct Effect_List_ZS { Effect_List_Node_ZS* Head; std::uint64_t Count; };
struct Bone_Matrix_ZS { float Values[12]; };
}
namespace leaf {
bool Begin_Transport_Ability_ZS(void* self, void* source_arg, void* target_arg) {
    auto* ability = static_cast<Transport_Ability_ZS*>(self);
    auto* source = static_cast<GameObjectClass*>(source_arg);
    auto* target = static_cast<GameObjectClass*>(target_arg);
    if (!source || !target) return false;
    // Signature from call site 0x14071db85: RCX self, untouched RDX/R8 source/target.
    using Enabled = bool (*)(void*, void*, void*);
    if (!reinterpret_cast<Enabled>(ability->Vtable[5])(self, source, target) ||
        !Check_Target_With_Script_Override(self, source, target, nullptr) ||
        Check_Target_Exclusion_With_Script_Override(self, source, target, nullptr)) return false;
    auto* state = reinterpret_cast<Transport_State_ZS*>(source->SpecialAbilityData);
    if (!state || state->Duration > 0 || state->Id != 0x3fffff) return false;
    auto* game = *engine::modes::Manager_Field<Game_Frame_ZS*,0x38>();
    const std::int32_t frame = game ? game->Frame : 0;
    if (static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Last_Frame) + *engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()) > frame) return false;
    Count_Selected_Behaviors_PU(source, 1, 1);
    Change_Object_Animation_YF(source, 5, 0xffff, 0, 0.1f, 1.0f, 0, 0, 0, 0); // 0x1408007b4, 0x1407ffaf8
    float orientation[4];
    Direction_To_Euler_BV(orientation, &source->PositionX, &target->PositionX);
    orientation[0] = orientation[1] = 0;
    Set_Object_Position_Pair(source, orientation);
    state->Delay = _mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * ability->Delay));
    if (state->Delay <= 0) state->Delay = 1;
    state->Duration = _mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * ability->Duration));
    if (ability->Spawn_Type) {
        const auto* name = ability->Bone.c_str();
        void* model = game::Get_Hierarchy_Model(source->Unknown2A0);
        const auto index = Find_Owner_String_Index_RW(model, name);
        float position[4];
         ::gameobject::Position_With_Type_Offset<void*, void*>(source, position);
        model = game::Get_Hierarchy_Model(source->Unknown2A0);
        Bone_Matrix_ZS matrix;
        alHModel_Copy_Matrix_NF(model, index, &matrix);
        position[0] = matrix.Values[3]; position[1] = matrix.Values[7]; position[2] = matrix.Values[11];
        const float zero[3] = {0, 0, 0};
        Create_Object_ZI((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, ability->Spawn_Type, source->OwnerIndex, position, zero, 1, 0);
    }
    if (source->SpecialAbilityData) {
        auto* effects = static_cast<Effect_List_ZS*>(Find_Crc_Keyed_Entry(source->SpecialAbilityData, *reinterpret_cast<const std::string*>(&ability->Name)));
        if (effects->Count) {
            void* current = collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, effects->Head->Next->Id);
            if (current == target) return true;
            if (current) Remove_Named_Object_Effect(self, source, current, 0);
        }
    }
    if (!Named_List_Contains_Object_UB(self, source, target)) Apply_Named_Object_Effect(self, source, target, 1, 1);
    return true;
}
REIMPL_REPLACE(0x14071db50, leaf::Begin_Transport_Ability_ZS);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
namespace {
struct Spawn_Ability_ZS { std::uint8_t Pad[0x1a8]; game_stl::String Type_Name; void* Sound; };
static_assert(offsetof(Spawn_Ability_ZS, Type_Name) == 0x1a8);
static_assert(offsetof(Spawn_Ability_ZS, Sound) == 0x1c8);
struct Spawn_State_ZS { std::uint8_t Pad[0x2c0]; std::int32_t Phase, Target_Id, Countdown; };
static_assert(offsetof(Spawn_State_ZS, Phase) == 0x2c0);
static_assert(offsetof(Spawn_State_ZS, Target_Id) == 0x2c4);
static_assert(offsetof(Spawn_State_ZS, Countdown) == 0x2c8);
struct Spawn_Record_ZS { std::uint8_t Pad[0x1a0]; void* Loop_Sound; };
static_assert(offsetof(Spawn_Record_ZS, Loop_Sound) == 0x1a0);
struct Spawn_Flags_ZS { std::uint8_t Pad[0x375]; std::int8_t Interface43; };
static_assert(offsetof(Spawn_Flags_ZS, Interface43) == 0x375);
}
namespace leaf {
void Update_Spawn_Ability_ZS(void* self, void* source_arg) {
    auto* source = static_cast<GameObjectClass*>(source_arg);
    if (!source) return;
    auto* state = reinterpret_cast<Spawn_State_ZS*>(source->SpecialAbilityData);
    if (!state || !state->Phase) return;
    auto* record = static_cast<Spawn_Record_ZS*>(Scan_Records_From_Index_Entry(source, 0x32));
    if (!record) return;
    const auto animation = ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(source);
    const bool finished =  ::gameobject::Object_Animation_State(source) == 2;
    const bool playing =  ::gameobject::Object_Animation_State(source) == 1;
    if (animation == 0x70 && finished) {
        Change_Object_Animation_YF(source, 0x71, 0xffff, 1, 0.1f, 1.0f, 0, 0, 0, 0);
        state->Phase = 2;
        auto* target = static_cast<GameObjectClass*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, state->Target_Id));
        auto* ability = static_cast<Spawn_Ability_ZS*>(self);
        void* type = Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), ability->Type_Name.c_str());
        const float zero[3] = {0, 0, 0};
        auto* created = static_cast<GameObjectClass*>(Create_Object_ZI((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, type, source->OwnerIndex, &target->PositionX, zero, 1, 0));
        Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), ability->Sound, created, 0.0f, 0);
        if (reinterpret_cast<Spawn_Flags_ZS*>(created)->Interface43 != -1) {
            void* interface_object = created->Get_Interface(0x43);
            // Signature from 0x140712a3a: RCX interface; R8 only vtable scratch.
            using Start = void (*)(void*);
            reinterpret_cast<Start>((*static_cast<void***>(interface_object))[23])(interface_object);
        }
        if (reinterpret_cast<Interface_Flags_ZS*>(created)->Status != -1) {
            void* interface_object = created->Get_Interface(0x43);
            reimpl::original<void (*)(void*, std::int32_t)>(0x14042fde0)(interface_object, 0x27);
        }
    } else if (state->Phase == 2) {
        if (state->Countdown > 0) --state->Countdown;
        if (state->Countdown <= 0 && playing) {
            state = reinterpret_cast<Spawn_State_ZS*>(source->SpecialAbilityData);
            if (!state) return;
            Change_Object_Animation_YF(source, 0x72, 0xffff, 0, 0.1f, 1.0f, 0, 0, 0, 0);
            state->Phase = 3;
            auto* current = static_cast<Spawn_Record_ZS*>(Scan_Records_From_Index_Entry(source, 0x32));
            if (current && current->Loop_Sound) Set_Object_Loop_Audio_BU(source, 0, current->Loop_Sound);
            return;
        }
    } else {
        if (animation != 0x72 || !finished) return;
        state->Phase = 0;
        state = reinterpret_cast<Spawn_State_ZS*>(source->SpecialAbilityData);
        if (state && state->Target_Id != 0x3fffff) {
            auto* target = collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, state->Target_Id);
            if (target) Queue_Object_Removal_ZJ((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, target);
            state->Target_Id = 0x3fffff;
        }
        Count_Selected_Behaviors_PU(source, 0, 1);
        Dispatch_Optional_Signal_UB(Signal_Dispatcher_ZS(), static_cast<SignalGeneratorClass*>(source), 0x29, 0);
        return;
    }
    if (record->Loop_Sound) Set_Object_Loop_Audio_BU(source, 1, record->Loop_Sound);
}
REIMPL_REPLACE(0x1407128a0, leaf::Update_Spawn_Ability_ZS);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
namespace {
struct Political_Ability_ZS { void** Vtable; std::uint8_t Pad08[0x34]; std::int32_t Kind; std::uint8_t Pad40[0x138]; std::uint32_t Amount, Rate; float Duration; };
static_assert(offsetof(Political_Ability_ZS, Kind) == 0x3c);
static_assert(offsetof(Political_Ability_ZS, Amount) == 0x178);
static_assert(offsetof(Political_Ability_ZS, Rate) == 0x17c);
static_assert(offsetof(Political_Ability_ZS, Duration) == 0x180);
struct Political_Type_ZS { std::uint8_t Pad[0x14]; std::uint8_t Hero; std::uint8_t Pad15[0xab]; std::uint8_t Vigilance; std::uint8_t Padc1[0x7f]; game_stl::WString Name; };
static_assert(offsetof(Political_Type_ZS, Hero) == 0x14);
static_assert(offsetof(Political_Type_ZS, Vigilance) == 0xc0);
static_assert(offsetof(Political_Type_ZS, Name) == 0x140);
struct Political_Object_ZS { std::uint8_t Pad[0xb8]; Planet_Modifiers_ZS* Planet; };
static_assert(offsetof(Political_Object_ZS, Planet) == 0xb8);
struct Player_Name_ZS { std::uint8_t Pad[0x68]; void* Name; };
static_assert(offsetof(Player_Name_ZS, Name) == 0x68);
struct Cached_Owner_ZS { std::uint8_t Pad[0xc]; std::int32_t Owner; };
static_assert(offsetof(Cached_Owner_ZS, Owner) == 0xc);
struct Story_Game_ZS { std::uint8_t Pad[0xa0]; std::uint8_t Story; };
static_assert(offsetof(Story_Game_ZS, Story) == 0xa0);
void* Political_Player_ZS(std::int32_t owner) {
    return collision::Find_Owner_By_Index(::players::Primary_Field<void>(), owner);
}
// Signature from call sites 0x14070de3a/0x14070deaa and 0x14070e5ce/0x14070e63e:
// RCX text, RDX name, R8 icon, R9 click callback, fifth qword target.
using Political_Notification_ZS = void (*)(void*, void*, const char*, void*, void*);
void Notify_Vigilance_ZS(GameObjectClass* source, GameObjectClass* target, const char* failure, const char* prevented) {
    if (!engine::abilities::Callbacks().Notification) return;
    void* player = Political_Player_ZS(source->OwnerIndex);
    if (player == leaf::Current_Pointer(::players::Primary_Field<void>())) {
        player = Political_Player_ZS(source->OwnerIndex);
        void* name = leaf::Select_Field_By_Current(player ? static_cast<Player_Name_ZS*>(player)->Name : nullptr, 0);
        void* text = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), failure);
        (engine::abilities::Callbacks().Notification)(text, name, "i_button_temporary.tga", reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA), target);
    }
    auto* owner = static_cast<Cached_Owner_ZS*>(leaf::Get_Cached_Owner_Value_KR(target));
    player = Political_Player_ZS(owner->Owner);
    if (player && player == leaf::Current_Pointer(::players::Primary_Field<void>())) {
        void* name = leaf::Select_Field_By_Current(static_cast<Player_Name_ZS*>(player)->Name, 0);
        void* text = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), prevented);
        (engine::abilities::Callbacks().Notification)(text, name, "i_button_temporary.tga", reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA), target);
    }
}
void Reject_Political_Ability_ZS(GameObjectClass* source) {
    if (source->OwnerIndex == leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()))
        leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), *audio::Audio_Constants_Field<void*,0x68>(), 0.0f, 0, 0);
}
struct Political_Modifier_ZS { std::uint32_t Amount, Expires, Tooltip, Padding; Modifier_Context_ZS Context; };
static_assert(offsetof(Political_Modifier_ZS, Context) == 0x10);
static_assert(sizeof(Political_Modifier_ZS) == 0x30);
struct Political_Node_ZS { Modifier_Node_ZS Node; game_stl::Vector<Political_Modifier_ZS> Values; };
static_assert(offsetof(Political_Node_ZS, Values) == 0x28);
}
namespace leaf {
bool Apply_Political_Control_ZS(void* self, void* source_arg, void* target_arg) {
    auto* ability = static_cast<Political_Ability_ZS*>(self);
    auto* source = static_cast<GameObjectClass*>(source_arg);
    auto* target = static_cast<GameObjectClass*>(target_arg);
    // Signature from call site 0x14070dc9b: RCX self and untouched RDX/R8.
    using Enabled = bool (*)(void*, void*, void*);
    if (!reinterpret_cast<Enabled>(ability->Vtable[5])(self, source, target)) return false;
    if (!Different_Main_Faction_PV(self, source, target)) { Reject_Political_Ability_ZS(source); return false; }
    auto* planet = reinterpret_cast<Political_Object_ZS*>(target)->Planet;
    if (!planet) return false;
    auto* source_type = static_cast<Political_Type_ZS*>(source->Type);
    if (source_type->Hero && reimpl::original<bool (*)(void*)>(0x1404b8490)(planet)) { Reject_Political_Ability_ZS(source); return false; }
    auto* head = planet->Modifiers.Head;
    auto* found = head;
    for (auto* node = head->Parent; !node->Nil;) {
        if (node->Key < 14) node = node->Right;
        else { found = node; node = node->Left; }
    }
    if (!found->Nil && found->Key <= 14 && found != head) {
        auto& values = reinterpret_cast<Political_Node_ZS*>(found)->Values;
        if (static_cast<std::int32_t>(values.Last - values.First) > 0) { Reject_Political_Ability_ZS(source); return false; }
    }
    if (ability->Kind == 6) {
        if (static_cast<Political_Type_ZS*>(target->Type)->Vigilance && source_type->Hero) {
            Notify_Vigilance_ZS(source, target, "TEXT_POLITICAL_CONTROL_FAILURE_VIGILANCE", "TEXT_POLITICAL_CONTROL_PREVENTED_VIGILANCE");
            Schedule_Hero_Respawn_ZI(source, target, 0.0f, 0);
            Destroy_Object_ZI(source, 1);
            return false;
        }
        Story_Hero_Landed_BT(&(*engine::modes::Manager_Field<Story_Game_ZS*,0x38>())->Story, target, source);
    }
    const auto amount = std::uint32_t{0} - ability->Amount;
    const float duration = ability->Duration;
    Modifier_Context_ZS context;
    const std::int32_t key = 14;
    void* copied = Init_Object_Key_From_Name(self, &context, source, 0);
    auto* values = static_cast<game_stl::Vector<Political_Modifier_ZS>*>(Tree_Vector_Value_TA(&planet->Modifiers, &key));
    if (static_cast<std::uint64_t>(values->End - values->First) < 16) Rebuild_Key_Vector_KQ(values, 16);
    std::uint32_t expires = 0;
    if (duration > 0) {
        const auto base = Get_Registry_Value10();
        const float elapsed = Get_Global_Count_As_Float_RV() * duration + 0.5f; // 0x1408007c0
        expires = static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(elapsed))) + static_cast<std::uint32_t>(base);
    } else if (duration == -1.0f) expires = 0xffffffff; // 0x140891814
    Political_Modifier_ZS entry;
    entry.Amount = amount; entry.Expires = expires;
    Copy_Object_Key_Record_Entry(&entry.Context, copied);
    entry.Tooltip = crc32_bytes_Entry("TEXT_TOOLTIP_ENEMY_BOUNTY_HUNTER", 0x20, 0);
    if (values->Last == values->End) Insert_Key_Triple_TE(values, values->Last, &entry);
    else {
        auto* out = values->Last;
        out->Amount = entry.Amount; out->Expires = entry.Expires; out->Tooltip = entry.Tooltip;
        Copy_Object_Key_Record_Entry(&out->Context, &entry.Context);
        ++values->Last;
    }
    Clear_Object_Key_Record(&entry.Context);
    Clear_Object_Key_Record(&context);
    Apply_Named_Object_Effect(self, source, target, 0, 1);
    Apply_Effect_To_Two_Objects_CG(self, source, target);
    return true;
}
REIMPL_REPLACE(0x14070dc80, leaf::Apply_Political_Control_ZS);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace leaf {
std::uint32_t Begin_Credit_Siphon_ZS(void* self, void* source_arg, void* target_arg) {
    auto* ability = static_cast<Political_Ability_ZS*>(self);
    auto* source = static_cast<GameObjectClass*>(source_arg);
    auto* target = static_cast<GameObjectClass*>(target_arg);
    // Signature from call site 0x14070e46d: RCX self and untouched RDX/R8.
    using Enabled = bool (*)(void*, void*, void*);
    if (!reinterpret_cast<Enabled>(ability->Vtable[5])(self, source, target)) return 0;
    if (!Different_Main_Faction_PV(self, source, target)) { Reject_Political_Ability_ZS(source); return 0; }
    auto* planet = reinterpret_cast<Political_Object_ZS*>(target)->Planet;
    if (!planet) return 0;
    auto* source_type = static_cast<Political_Type_ZS*>(source->Type);
    if (source_type->Hero && reimpl::original<bool (*)(void*)>(0x1404b8410)(planet)) { Reject_Political_Ability_ZS(source); return 0; }
    void* interface_object = target->Get_Interface(3);
    if (!interface_object) return 0;
    if (reimpl::original<bool (*)(void*)>(0x1403fa0d0)(interface_object)) { Reject_Political_Ability_ZS(source); return 0; }
    if (ability->Kind == 6) {
        if (static_cast<Political_Type_ZS*>(target->Type)->Vigilance && source_type->Hero) {
            Notify_Vigilance_ZS(source, target, "TEXT_SIPHON_FAILURE_VIGILANCE", "TEXT_SIPHON_PREVENTED_VIGILANCE");
            Schedule_Hero_Respawn_ZI(source, target, 0.0f, 0);
            Destroy_Object_ZI(source, 1);
            return 0;
        }
        Story_Hero_Landed_BT(&(*engine::modes::Manager_Field<Story_Game_ZS*,0x38>())->Story, target, source);
    }
    float minimum, maximum;
    std::memcpy(&minimum, &ability->Amount, sizeof(minimum));
    std::memcpy(&maximum, &ability->Rate, sizeof(maximum));
    const float amount = leaf_h::Random_Float_Between(minimum, maximum);
    std::int32_t delay;
    std::memcpy(&delay, &ability->Duration, sizeof(delay));
    const bool result = Set_Pending_Object_ST(interface_object, source, amount, delay);
    Apply_Named_Object_Effect(self, source, target, 0, 1);
    if (result) {
        Apply_Effect_To_Two_Objects_CG(self, source, target);
        engine::abilities::Notify_Planet_Order(engine::abilities::Planet_Notice::Credit_Siphon,
                                               source->OwnerIndex, target);
    }
    return result ? 1u : 0u;
}
REIMPL_REPLACE(0x14070e440, leaf::Begin_Credit_Siphon_ZS);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/core/debug.hpp"
#include <cmath>
namespace {
struct Destruction_Type_ZS { std::uint8_t Pad[0x13]; std::uint8_t Single; std::uint8_t Pad14[0xd0]; std::uint8_t Enabled; std::uint8_t Pade5[0x13]; game_stl::String Name; };
static_assert(offsetof(Destruction_Type_ZS, Single) == 0x13);
static_assert(offsetof(Destruction_Type_ZS, Enabled) == 0xe4);
static_assert(offsetof(Destruction_Type_ZS, Name) == 0xf8);
struct Destruction_Flags_ZS { std::uint8_t Pad[0x337]; std::int8_t Team; };
static_assert(offsetof(Destruction_Flags_ZS, Team) == 0x337);
struct Weighted_Object_ZS { float Weight; std::uint32_t Padding; GameObjectClass* Object; };
static_assert(offsetof(Weighted_Object_ZS, Object) == 8);
static_assert(sizeof(Weighted_Object_ZS) == 0x10);
void Move_Weighted_Object_ZS(Weighted_Object_ZS& dest, const Weighted_Object_ZS& source) { dest.Weight = source.Weight; dest.Object = source.Object; }
template<class T> void Free_Dynamic_Storage_ZS(DynamicVectorClass<T>& vector) {
    if (!vector.Vector) return;
    if (vector.IsAllocated) {
        HeapFree(GetProcessHeap(), 0, vector.Vector);
    } else reimpl::call<void>(0x140769c94, vector.Vector, std::uint64_t{0});
}
}
namespace leaf {
void Destroy_Weighted_Objects_ZS(std::int32_t count, void* type_arg, std::int32_t owner, void* respawn) {
    auto* type = static_cast<Destruction_Type_ZS*>(type_arg);
    if (count <= 0 || !type || owner == -1 || !respawn || !type->Enabled) return;
    auto* objects = static_cast<DynamicVectorClass<GameObjectClass*>*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Game_ZS*,0x38>())->Registry, type, nullptr));
    if (!objects) return;
    if (type->Single) {
        auto* object = objects->Vector[0];
        if (object) {
            Schedule_Hero_Respawn_ZI(object, respawn, 0.0f, 1);
            leaf_h::Release_Self_And_Child(reinterpret_cast<leaf_h::ReleasableObject*>(object));
        }
        return;
    }
    std::vector<std::uint32_t> seen;
    game_stl::Vector<Weighted_Object_ZS> heap{nullptr, nullptr, nullptr};
    std::uint8_t unused = 0;
    (void)unused;
    for (std::int32_t i = 0; i < objects->ActiveCount; ++i) {
        auto* object = objects->Vector[i];
        if (!object || object->OwnerIndex != owner) continue;
        auto* parent = static_cast<GameObjectClass*>(object->Unknown2B0);
        if (parent && reinterpret_cast<Destruction_Flags_ZS*>(parent)->Team != -1) {
            const auto parent_id = static_cast<std::uint32_t>(parent->Unknown50);
            if (std::find(seen.begin(), seen.end(), parent_id) != seen.end()) continue;
            object = parent;
        }
        if (!gameobject::Find_Chain_Object_With_Marker(object)) continue;
        Weighted_Object_ZS entry;
        entry.Weight = object ? foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), 0.0f, 4.0f) : 0.0f; // 0x1408007e0
        entry.Object = object;
        if (heap.Last == heap.End) Insert_Words16_SW(&heap, heap.Last, &entry);
        else { std::memcpy(heap.Last, &entry, sizeof(entry)); ++heap.Last; }
        auto hole = heap.Last - heap.First - 1;
        if (hole > 0) {
            const auto saved = heap.First[hole];
            do {
                const auto parent_index = (hole - 1) / 2;
                if (!(saved.Weight > heap.First[parent_index].Weight)) break;
                Move_Weighted_Object_ZS(heap.First[hole], heap.First[parent_index]);
                hole = parent_index;
            } while (hole > 0);
            Move_Weighted_Object_ZS(heap.First[hole], saved);
        }
        seen.push_back(static_cast<std::uint32_t>(object->Unknown50));
    }
    do {
        if (heap.First == heap.Last) break;
        auto* object = heap.First->Object;
        Debug_Printf("Destroying %s with weight %g.\012", static_cast<Destruction_Type_ZS*>(object->Type)->Name.c_str(), static_cast<double>(heap.First->Weight));
        if (reinterpret_cast<Destruction_Flags_ZS*>(object)->Team != -1) {
            auto* members = static_cast<DynamicVectorClass<GameObjectClass*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
            if (members) for (std::int32_t i = 0; i < members->ActiveCount; ++i) Destroy_Object_ZI(members->Vector[i], 1);
        }
        DynamicVectorClass<GameObjectClass*> contained;
        engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers); contained.Vector = nullptr; contained.ActiveCount = 0; contained.VectorMax = 0; contained.IsAllocated = 0;
        Append_Contained_Objects_CF(object, &contained, 1);
        for (std::int32_t i = 0; i < contained.ActiveCount; ++i) Destroy_Object_ZI(contained.Vector[i], 1);
        Destroy_Object_ZI(object, 1);
        const auto size = heap.Last - heap.First;
        if (size >= 2) {
            const auto saved = heap.Last[-1];
            Move_Weighted_Object_ZS(heap.Last[-1], heap.First[0]);
            const auto length = size - 1;
            const auto last_parent = (length - 1) / 2;
            std::ptrdiff_t hole = 0;
            while (hole < last_parent) {
                const auto left = hole * 2 + 1;
                const auto right = left + 1;
                // COMISS SETBE chooses right also when either weight is NaN.
                const auto child = !(heap.First[left].Weight > heap.First[right].Weight) ? right : left;
                Move_Weighted_Object_ZS(heap.First[hole], heap.First[child]);
                hole = child;
            }
            if (hole == last_parent && (length & 1) == 0) {
                Move_Weighted_Object_ZS(heap.First[hole], heap.First[length - 1]);
                hole = length - 1;
            }
            while (hole > 0) {
                const auto parent_index = (hole - 1) / 2;
                if (!(saved.Weight > heap.First[parent_index].Weight)) break;
                Move_Weighted_Object_ZS(heap.First[hole], heap.First[parent_index]);
                hole = parent_index;
            }
            Move_Weighted_Object_ZS(heap.First[hole], saved);
        }
        --heap.Last;
        --count;
        engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
        Free_Dynamic_Storage_ZS(contained);
    } while (count > 0);
    if (heap.First) game_stl::Deallocate_Bytes(heap.First, static_cast<std::uint64_t>(heap.End - heap.First) * sizeof(Weighted_Object_ZS));
}
REIMPL_REPLACE(0x14052b870, leaf::Destroy_Weighted_Objects_ZS);
}

#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
namespace {
struct Family_Node_ZS {
    Family_Node_ZS *Left, *Parent, *Right; std::uint8_t Color, Nil; std::uint8_t Pad[6];
    void* Type; GameObjectClass* Object; std::int32_t Quantity; std::uint32_t Padding;
};
static_assert(offsetof(Family_Node_ZS, Nil) == 0x19);
static_assert(offsetof(Family_Node_ZS, Type) == 0x20);
static_assert(offsetof(Family_Node_ZS, Object) == 0x28);
static_assert(offsetof(Family_Node_ZS, Quantity) == 0x30);
static_assert(sizeof(Family_Node_ZS) == 0x38);
struct Family_Map_ZS { Family_Node_ZS* Head; std::uint64_t Count; };
struct Fleet_UI_ZS { std::uint8_t Pad[0x560]; DynamicVectorClass<void*> Buttons; };
static_assert(offsetof(Fleet_UI_ZS, Buttons) == 0x560);
struct Fleet_Button_ZS { void** Vtable; std::uint8_t Pad08[0xb4]; std::int32_t Count; };
static_assert(offsetof(Fleet_Button_ZS, Count) == 0xbc);
struct Selection_Owner_ZS { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(Selection_Owner_ZS, Object) == 0x28);
Family_Node_ZS* Next_Family_ZS(Family_Node_ZS* node) {
    return reinterpret_cast<Family_Node_ZS*>(Next_Modifier_Node_ZS(reinterpret_cast<Modifier_Node_ZS*>(node)));
}
}
namespace leaf {
std::uint32_t Create_Fleet_Detail_ZS(void* self, void* source_arg) {
    auto* source = static_cast<GameObjectClass*>(source_arg);
    Family_Map_ZS map;
    map.Count = 0;
    map.Head = reimpl::call<Family_Node_ZS*>(0x140769c58, std::uint64_t{0x38});
    map.Head->Left = map.Head->Parent = map.Head->Right = map.Head;
    map.Head->Color = map.Head->Nil = 1;
    void* player = Political_Player_ZS(source->OwnerIndex);
    const bool selected = player == Current_Pointer(::players::Primary_Field<void>());
    if (selected) {
        DynamicVectorClass<GameObjectClass*> contained;
        engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers); contained.Vector = nullptr; contained.ActiveCount = 0; contained.VectorMax = 0; contained.IsAllocated = 0;
        Append_Contained_Objects_CF(source, &contained, 0);
        Collect_GUI_Families_VV(self, source, &contained, 0, 0x80, &map, 0x3c6, nullptr);
        if (map.Count) {
            void* template_object = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1ea));
            std::uint32_t total = 0;
            for (auto* node = map.Head->Left; node != map.Head; node = Next_Family_ZS(node)) {
                auto* game = *engine::modes::Manager_Field<Game_ZS*,0x38>();
                std::int32_t index;
                if (game) {
                    // Signature from 0x1402f125e: RCX game; EAX index consumed.
                    using GetIndex = std::int32_t (*)(void*);
                    index = reinterpret_cast<GetIndex>(game->Vtable[28])(game);
                } else index = *engine::modes::Manager_Field<std::int32_t,0x1c>();
                total += static_cast<std::uint32_t>(Field_Pair_By_Index(node->Type, index)) * static_cast<std::uint32_t>(node->Quantity);
            }
            auto* parent = static_cast<GameObjectClass*>(map.Head->Left->Object->Unknown2B0);
            const bool first = Get_Object_Gate(parent) != 0;
            void* selection = parent->Get_Interface(4);
            bool second = false;
            if (selection) second = Selection_Matches_Masks_OW(selection, static_cast<Selection_Owner_ZS*>(selection)->Object) != 0;
            Populate_Fleet_Detail_ZR(self, parent, 1, static_cast<std::int32_t>(total), nullptr, second ? 1 : 0, first ? 1 : 0);
            std::int32_t offset = 0, row = 0;
            auto* ui = static_cast<Fleet_UI_ZS*>(self);
            for (auto* node = map.Head->Left; node != map.Head; node = Next_Family_ZS(node)) {
                auto* button = static_cast<Fleet_Button_ZS*>(Clone_Component_YP(template_object, 0, nullptr, reinterpret_cast<void*>(static_cast<std::intptr_t>(offset))));
                const auto capacity = ui->Buttons.VectorMax;
                if (ui->Buttons.ActiveCount >= capacity) {
                    auto increment = capacity / 10;
                    if (increment < 10) increment = 10;
                    Resize_Pointer_Vector_BV(&ui->Buttons, static_cast<std::uint32_t>(capacity + increment), 0, 1);
                }
                ui->Buttons.Vector[ui->Buttons.ActiveCount++] = button;
                Configure_Object_Icon_TS(reinterpret_cast<std::uintptr_t>(self), button, node->Object, node->Type, node->Quantity, 1, 0, 0);
                // Signatures from call sites 0x1402f1408 (RCX button, EDX count),
                // 0x1402f141f (RCX button, EDX zero), 0x1402f1437 (XMM1 scale),
                // and 0x1402f1444 (RDX output; pointer result dereferenced).
                using SetCount = void (*)(void*, std::int32_t);
                reinterpret_cast<SetCount>(button->Vtable[44])(button, static_cast<std::int32_t>(static_cast<std::uint32_t>(button->Count) + 1));
                if (reinterpret_cast<Destruction_Flags_ZS*>(node->Object)->Team == -1) reinterpret_cast<SetCount>(button->Vtable[22])(button, 0);
                auto* vtable = button->Vtable;
                const float* scale = static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(button));
                using SetScale = void (*)(void*, float);
                reinterpret_cast<SetScale>(vtable[8])(button, *scale);
                float dimensions[4];
                using GetSize = float* (*)(void*, void*);
                float* size = reinterpret_cast<GetSize>(button->Vtable[85])(button, dimensions);
                const auto width = _mm_cvttss_si32(_mm_set_ss(std::ceil(*size)));
                offset = static_cast<std::int32_t>(static_cast<std::uint32_t>(offset) + static_cast<std::uint32_t>(width));
                if (row == 0) {
                    const auto half = width / 2;
                    Set_Pointer_Slot_RX(button, reinterpret_cast<void*>(static_cast<std::intptr_t>(half)), 1);
                    offset = static_cast<std::int32_t>(static_cast<std::uint32_t>(offset) + static_cast<std::uint32_t>(half));
                    ++row;
                } else if (++row >= 6) {
                    Set_Pointer_Slot_RX(button, reinterpret_cast<void*>(std::uintptr_t{1}), 0);
                    row = offset = 0;
                }
            }
        }
        engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
        Free_Dynamic_Storage_ZS(contained);
    }
    const auto tooltip_families=map.Count;
    auto* node = map.Head->Parent;
    while (!node->Nil) {
        reimpl::original<void (*)(void*, void*, void*)>(0x14010cb00)(&map, &map, node->Right);
        auto* left = node->Left;
        reimpl::call<void>(0x140769c94, node, std::uint64_t{0x38});
        node = left;
    }
    reimpl::call<void>(0x140769c94, map.Head, std::uint64_t{0x38});
    if(engine::development::Background()&&engine::development::Environment("EAW_FORK_CONFLICT_EXPLORE")=="1"){
        std::fprintf(stderr,"Fork fleet detail completed: selected=%u families=%llu owner=%d\n",unsigned(selected),static_cast<unsigned long long>(tooltip_families),source->OwnerIndex);std::fflush(stderr);
    }
    return selected ? 1u : 0u;
}
REIMPL_REPLACE(0x1402f1130, leaf::Create_Fleet_Detail_ZS);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct Type_Key_Text_ZS { std::uint32_t Key, Padding; game_stl::String Text; };
static_assert(offsetof(Type_Key_Text_ZS, Text) == 8);
static_assert(sizeof(Type_Key_Text_ZS) == 0x28);
struct Type_Text_Pair_ZS { game_stl::String First, Second; std::uint64_t Value, Extra; };
static_assert(offsetof(Type_Text_Pair_ZS, Second) == 0x20);
static_assert(offsetof(Type_Text_Pair_ZS, Value) == 0x40);
static_assert(offsetof(Type_Text_Pair_ZS, Extra) == 0x48);
static_assert(sizeof(Type_Text_Pair_ZS) == 0x50);
struct Type_Named_ZS { game_stl::String Text; std::uint64_t Value; };
static_assert(sizeof(Type_Named_ZS) == 0x28);
struct Type_Opaque16_ZS { std::uint64_t Values[2]; };
struct Type_Opaque32_ZS { std::uint64_t Values[4]; };
struct Type_Opaque64_ZS { std::uint64_t Values[8]; };
struct Type_Point_ZS { std::uint32_t X, Y, Z; };
static_assert(sizeof(Type_Point_ZS) == 12);
struct Type_List_Node_ZS { Type_List_Node_ZS *Next, *Prev; std::uint64_t Value; std::uint32_t Index, Padding; };
static_assert(offsetof(Type_List_Node_ZS, Value) == 0x10);
static_assert(offsetof(Type_List_Node_ZS, Index) == 0x18);
static_assert(sizeof(Type_List_Node_ZS) == 0x20);
struct Type_List_ZS { Type_List_Node_ZS* Head; std::uint64_t Count; };
void Assign_Type_Reference_ZS(void*& dest, void* const& source) {
    if (dest == source) return;
    // Signature from 0x14036c40f and its six siblings: RCX released object;
    // RDX retains that same object. Slot zero retains the replacement.
    using Ref = void (*)(void*, void*);
    if (dest) reinterpret_cast<Ref>((*static_cast<void***>(dest))[1])(dest, dest);
    dest = source;
    if (dest) {
        // Signature from call site 0x14036c428: RCX is the replacement;
        // RDX is zero when no release ran, otherwise volatile (rule 6).
        using Retain = void (*)(void*, void*);
        reinterpret_cast<Retain>((*static_cast<void***>(dest))[0])(dest, nullptr);
    }
}
void Assign_Type_List_ZS(Type_List_ZS& dest, const Type_List_ZS& source) {
    if (&dest == &source) return;
    auto* out = dest.Head->Next;
    auto* in = source.Head->Next;
    while (out != dest.Head) {
        if (in == source.Head) {
            out->Prev->Next = dest.Head; dest.Head->Prev = out->Prev;
            std::uint64_t removed = 0;
            do {
                auto* next = out->Next;
                game_stl::Game_Delete(out,0x20);
                ++removed; out = next;
            } while (out != dest.Head);
            dest.Count -= removed;
            return;
        }
        out->Value = in->Value; out->Index = in->Index;
        out = out->Next; in = in->Next;
    }
    struct Pending {
        Type_List_Node_ZS* First=nullptr;Type_List_Node_ZS* Last=nullptr;std::uint64_t Count=0;
        ~Pending(){while(First){auto* next=First->Next;game_stl::Game_Delete(First,0x20);First=next;}}
    } staged;
    while (in != source.Head) {
        auto* node = static_cast<Type_List_Node_ZS*>(game_stl::Game_New(0x20));
        node->Value = in->Value; node->Index = in->Index; node->Padding = in->Padding;
        node->Next=nullptr;node->Prev=staged.Last;if(staged.Last)staged.Last->Next=node;else staged.First=node;
        staged.Last=node;++staged.Count;in=in->Next;
    }
    if(staged.Count){auto* head=dest.Head;staged.First->Prev=head->Prev;head->Prev->Next=staged.First;staged.Last->Next=head;head->Prev=staged.Last;dest.Count+=staged.Count;staged.First=nullptr;}
}
void Assign_Type_Key_Text_ZS(game_stl::Vector<Type_Key_Text_ZS>& dest,const game_stl::Vector<Type_Key_Text_ZS>& source) {
    if(&dest==&source)return;
    const auto count=source.First?source.size():0;
    auto existing=dest.First?dest.size():0;
    if(existing<count){
        if(!dest.First||dest.capacity()<count){leaf::Reset_Keyed_Text_Capacity_SQ(&dest,count);existing=0;}
        if(existing)leaf::Copy_Id_Name_Range_TX(source.First,source.First+existing,dest.First);
        for(auto i=existing;i<count;++i){
            game_stl::String pending;game_stl::Construct_Empty(&pending);
            struct Cleanup{game_stl::String& Value;~Cleanup(){game_stl::Tidy(&Value);}} cleanup{pending};
            leaf::Assign_String_TA(&pending,source.First[i].Text.c_str(),source.First[i].Text.Size);
            dest.Last->Key=source.First[i].Key;dest.Last->Text=pending;game_stl::Construct_Empty(&pending);++dest.Last;
        }
    }else{
        if(count)leaf::Copy_Id_Name_Range_TX(source.First,source.Last,dest.First);
        auto* end=count?dest.First+count:dest.First;
        if(existing>count)leaf::Destroy_Keyed_Text_Range_LT(end,dest.Last);dest.Last=end;
    }
}
void Assign_Type_Text_Pairs_ZS(game_stl::Vector<Type_Text_Pair_ZS>& dest,const game_stl::Vector<Type_Text_Pair_ZS>& source) {
    if(&dest==&source)return;
    const auto count=source.First?source.size():0;
    auto existing=dest.First?dest.size():0;
    if(existing<count){
        if(!dest.First||dest.capacity()<count){leaf::Reset_Records80_Storage_SJ(&dest,count);existing=0;}
        if(existing)leaf::Copy_String_Pair_Records_ZN(source.First,source.First+existing,dest.First);
        for(auto i=existing;i<count;++i){
            Type_Text_Pair_ZS pending;game_stl::Construct_Empty(&pending.First);game_stl::Construct_Empty(&pending.Second);
            struct Cleanup{Type_Text_Pair_ZS& Value;~Cleanup(){game_stl::Tidy(&Value.Second);game_stl::Tidy(&Value.First);}} cleanup{pending};
            leaf::Assign_String_TA(&pending.First,source.First[i].First.c_str(),source.First[i].First.Size);
            leaf::Assign_String_TA(&pending.Second,source.First[i].Second.c_str(),source.First[i].Second.Size);
            pending.Value=source.First[i].Value;pending.Extra=source.First[i].Extra;*dest.Last=pending;
            game_stl::Construct_Empty(&pending.First);game_stl::Construct_Empty(&pending.Second);++dest.Last;
        }
    }else{
        if(count)leaf::Copy_String_Pair_Records_ZN(source.First,source.Last,dest.First);
        auto* end=count?dest.First+count:dest.First;
        if(existing>count)statics::Destroy_Range_Two_Strings<0x20,0,0x50>(reinterpret_cast<std::uint8_t*>(end),reinterpret_cast<std::uint8_t*>(dest.Last));dest.Last=end;
    }
}
struct Secondary_Reference_ZS {std::uint64_t Value;void** Vtable;};
static_assert(offsetof(Secondary_Reference_ZS,Vtable)==8);
void Assign_Type_Secondary_ZS(game_stl::Vector<void*>& dest,const game_stl::Vector<void*>& source) {
    if(&dest==&source)return;
    const auto count=source.First?source.size():0;
    auto existing=dest.First?dest.size():0;
    if(existing<count&&(!dest.First||dest.capacity()<count)){leaf::Reset_Reference_Vector_Capacity_SN(&dest,count);existing=0;}
    const auto common=(std::min)(existing,count);
    for(std::size_t i=0;i<common;++i){
        auto& slot=dest.First[i];if(slot==source.First[i])continue;
        // Preserve native release-before-retain order and re-read after release.
        // A failed retain leaves a null slot, never an unretained publication.
        if(slot)gameobject::Release_Type_Secondary_Range(&slot,&slot+1);
        auto* value=source.First[i];
        if(value){auto* object=static_cast<Secondary_Reference_ZS*>(value);reinterpret_cast<void(*)(void*)>(object->Vtable[0])(&object->Vtable);}
        slot=value;
    }
    for(auto i=existing;i<count;++i){
        auto* value=source.First[i];
        if(value){auto* object=static_cast<Secondary_Reference_ZS*>(value);reinterpret_cast<void(*)(void*)>(object->Vtable[0])(&object->Vtable);}
        *dest.Last=value;++dest.Last;
    }
    if(existing>count){auto* end=count?dest.First+count:dest.First;gameobject::Release_Type_Secondary_Range(end,dest.Last);dest.Last=end;}
}
void Assign_Type_Points_ZS(DynamicVectorClass<Type_Point_ZS>& dest, const DynamicVectorClass<Type_Point_ZS>& source) {
    if (&dest == &source) return;
    // Native assignment releases old storage before copying the source policy.
    // Publish capacity/count only after allocation; failure leaves a valid empty owner.
    foundation::free_dynamic_vector_storage(&dest);
    dest.Vector = nullptr; dest.VectorMax = 0; dest.ActiveCount = 0;
    dest.IsAllocated = source.IsAllocated;
    if (source.VectorMax) {
        leaf::Resize_Vector3_Vector_CE(&dest,source.VectorMax,false,false);
        for (std::int32_t i=0;i<source.ActiveCount;++i) dest.Vector[i]=source.Vector[i];
        dest.ActiveCount=source.ActiveCount;
    }
}
}

namespace {
// GameObjectTypeClass assignment, 0x14036c000. Unknown scalar names are retained
// as Value fields; owned containers follow their constructors and copy callees.
#pragma pack(push, 1)
struct Object_Type_Assignment_ZS {
    std::uint8_t Padding_0[0x8];
    std::uint32_t Value_8;
    std::uint8_t Padding_c[0x4];
    std::uint64_t Value_10;
    std::uint64_t Value_18;
    std::uint64_t Value_20;
    std::uint64_t Value_28;
    std::uint64_t Value_30;
    std::uint64_t Value_38;
    std::uint64_t Value_40;
    std::uint64_t Value_48;
    std::uint64_t Value_50;
    std::uint64_t Value_58;
    std::uint64_t Value_60;
    std::uint64_t Value_68;
    std::uint64_t Value_70;
    std::uint64_t Value_78;
    std::uint64_t Value_80;
    std::uint64_t Value_88;
    std::uint64_t Value_90;
    std::uint64_t Value_98;
    std::uint64_t Value_a0;
    std::uint64_t Value_a8;
    std::uint64_t Value_b0;
    std::uint64_t Value_b8;
    std::uint32_t Value_c0;
    std::uint32_t Value_c4;
    std::uint32_t Value_c8;
    std::uint32_t Value_cc;
    std::uint32_t Value_d0;
    std::uint32_t Value_d4;
    std::uint32_t Value_d8;
    std::uint32_t Value_dc;
    std::uint64_t Value_e0;
    std::uint16_t Value_e8;
    std::uint8_t Padding_ea[0x2];
    std::uint32_t Value_ec;
    std::uint32_t Value_f0;
    std::uint8_t Padding_f4[0x4];
    game_stl::String Text_f8;
    std::uint32_t Value_118;
    std::uint32_t Value_11c;
    game_stl::String Text_120;
    game_stl::WString Wide_Text_140;
    game_stl::String Text_160;
    game_stl::String Text_180;
    game_stl::String Text_1a0;
    game_stl::String Text_1c0;
    game_stl::String Text_1e0;
    game_stl::String Text_200;
    game_stl::Vector<Type_Key_Text_ZS> Keyed_Text_220;
    std::uint32_t Value_238;
    std::uint32_t Value_23c;
    std::uint32_t Value_240;
    std::uint8_t Padding_244[0x4];
    game_stl::String Text_248;
    game_stl::String Text_268;
    void* Retained_Object_288;
    void* Retained_Object_290;
    void* Retained_Object_298;
    void* Retained_Object_2a0;
    void* Retained_Object_2a8;
    void* Retained_Object_2b0;
    void* Retained_Object_2b8;
    DynamicVectorClass<void*> Dynamic_References_2c0;
    game_stl::Vector<void*> Records_2d8;
    std::uint32_t Value_2f0;
    std::uint32_t Value_2f4;
    std::uint32_t Value_2f8;
    std::uint32_t Value_2fc;
    std::uint32_t Value_300;
    std::uint32_t Value_304;
    std::uint32_t Value_308;
    std::uint32_t Value_30c;
    std::uint32_t Value_310;
    std::uint32_t Value_314;
    std::uint32_t Value_318;
    std::uint32_t Value_31c;
    game_stl::String Text_320;
    std::uint32_t Value_340;
    std::uint8_t Padding_344[0x4];
    game_stl::String Text_348;
    std::uint32_t Value_368;
    std::uint32_t Value_36c;
    std::uint32_t Value_370;
    std::uint32_t Value_374;
    std::uint32_t Value_378;
    std::uint32_t Value_37c;
    std::uint32_t Value_380;
    std::uint32_t Value_384;
    std::uint32_t Value_388;
    std::uint32_t Value_38c;
    std::uint32_t Value_390;
    std::uint32_t Value_394;
    std::uint32_t Value_398;
    std::uint32_t Value_39c;
    std::uint32_t Value_3a0;
    std::uint32_t Value_3a4;
    std::uint32_t Value_3a8;
    std::uint32_t Value_3ac;
    std::uint32_t Value_3b0;
    std::uint32_t Value_3b4;
    std::uint32_t Value_3b8;
    std::uint32_t Value_3bc;
    std::uint32_t Value_3c0;
    std::uint32_t Value_3c4;
    std::uint32_t Value_3c8;
    std::uint32_t Value_3cc;
    std::uint32_t Value_3d0;
    std::uint8_t Value_3d4;
    std::uint8_t Padding_3d5[0x3];
    game_stl::String Text_3d8;
    game_stl::String Text_3f8;
    game_stl::String Text_418;
    std::uint32_t Value_438;
    std::uint32_t Value_43c;
    std::uint32_t Value_440;
    std::uint32_t Value_444;
    std::uint32_t Value_448;
    std::uint32_t Value_44c;
    std::uint32_t Value_450;
    std::uint32_t Value_454;
    std::uint32_t Value_458;
    std::uint32_t Value_45c;
    std::uint32_t Value_460;
    std::uint32_t Value_464;
    std::uint32_t Value_468;
    std::uint32_t Value_46c;
    std::uint32_t Value_470;
    std::uint32_t Value_474;
    std::uint32_t Value_478;
    std::uint32_t Value_47c;
    std::uint32_t Value_480;
    std::uint32_t Value_484;
    std::uint32_t Value_488;
    std::uint8_t Padding_48c[0x4];
    game_stl::String Text_490;
    std::uint64_t Value_4b0;
    std::uint32_t Value_4b8;
    std::uint32_t Value_4bc;
    std::uint32_t Value_4c0;
    std::uint32_t Value_4c4;
    std::uint32_t Value_4c8;
    std::uint32_t Value_4cc;
    std::uint32_t Value_4d0;
    std::uint32_t Value_4d4;
    std::uint32_t Value_4d8;
    std::uint32_t Value_4dc;
    std::uint32_t Value_4e0;
    std::uint32_t Value_4e4;
    std::uint32_t Value_4e8;
    std::uint32_t Value_4ec;
    std::uint32_t Value_4f0;
    std::uint32_t Value_4f4;
    std::uint32_t Value_4f8;
    std::uint32_t Value_4fc;
    std::uint32_t Value_500;
    std::uint32_t Value_504;
    Type_List_ZS Values_508;
    std::uint64_t Value_518;
    std::uint64_t Value_520;
    std::uint32_t Value_528;
    std::uint32_t Value_52c;
    std::uint32_t Value_530;
    std::uint32_t Value_534;
    std::uint32_t Value_538;
    std::uint32_t Value_53c;
    game_stl::String Text_540;
    game_stl::String Text_560;
    game_stl::String Text_580;
    std::uint32_t Value_5a0;
    std::uint32_t Value_5a4;
    std::uint32_t Value_5a8;
    std::uint32_t Value_5ac;
    std::uint32_t Value_5b0;
    std::uint32_t Value_5b4;
    std::uint32_t Value_5b8;
    std::uint32_t Value_5bc;
    std::uint32_t Value_5c0;
    std::uint32_t Value_5c4;
    std::uint32_t Value_5c8;
    std::uint32_t Value_5cc;
    std::uint32_t Value_5d0;
    std::uint32_t Value_5d4;
    std::uint32_t Value_5d8;
    std::uint32_t Value_5dc;
    std::uint32_t Value_5e0;
    std::uint32_t Value_5e4;
    std::uint32_t Value_5e8;
    std::uint8_t Padding_5ec[0x4];
    game_stl::String Text_5f0;
    game_stl::String Text_610;
    game_stl::Vector<void*> Records_630;
    std::uint32_t Value_648;
    std::uint32_t Value_64c;
    std::uint32_t Value_650;
    std::uint32_t Value_654;
    std::uint32_t Value_658;
    std::uint32_t Value_65c;
    std::uint32_t Value_660;
    std::uint32_t Value_664;
    std::uint32_t Value_668;
    std::uint8_t Padding_66c[0x4];
    game_stl::String Text_670;
    game_stl::String Text_690;
    game_stl::String Text_6b0;
    DynamicVectorClass<game_stl::String> Strings_6d0;
    DynamicVectorClass<game_stl::String> Strings_6e8;
    DynamicVectorClass<game_stl::String> Strings_700;
    DynamicVectorClass<game_stl::String> Strings_718;
    DynamicVectorClass<game_stl::String> Strings_730;
    AnimationBits Bits_748;
    AnimationBits Bits_758;
    AnimationBits Bits_768;
    AnimationBits Bits_778;
    AnimationBits Bits_788;
    std::uint32_t Value_798;
    std::uint32_t Value_79c;
    game_stl::String Text_7a0;
    std::uint64_t Value_7c0;
    std::uint32_t Value_7c8;
    std::uint32_t Value_7cc;
    std::uint32_t Value_7d0;
    std::uint32_t Value_7d4;
    std::uint32_t Value_7d8;
    std::uint8_t Padding_7dc[0x4];
    Type_Opaque32_ZS Registered_Value_7e0;
    std::uint32_t Value_800;
    std::uint32_t Value_804;
    std::uint64_t Value_808;
    Type_Opaque32_ZS Registered_Value_810;
    game_stl::Vector<Type_Key_Text_ZS> Named_Integers_830;
    game_stl::String Text_848;
    std::uint32_t Value_868;
    std::uint32_t Value_86c;
    std::uint32_t Value_870;
    std::uint32_t Value_874;
    std::uint32_t Value_878;
    std::uint32_t Value_87c;
    std::uint32_t Value_880;
    std::uint32_t Value_884;
    std::uint32_t Value_888;
    std::uint32_t Value_88c;
    std::uint32_t Value_890;
    std::uint32_t Value_894;
    std::uint32_t Value_898;
    std::uint32_t Value_89c;
    std::uint32_t Value_8a0;
    std::uint8_t Padding_8a4[0x4];
    Type_Opaque16_ZS Registered_Text_8a8;
    Type_Opaque16_ZS Registered_Text_8b8;
    Type_Opaque16_ZS Registered_Text_8c8;
    game_stl::String Text_8d8;
    game_stl::WString Wide_Text_8f8;
    std::uint32_t Value_918;
    std::uint32_t Value_91c;
    std::uint32_t Value_920;
    std::uint32_t Value_924;
    std::uint32_t Value_928;
    std::uint32_t Value_92c;
    Type_Opaque32_ZS Registered_Value_930;
    Type_Opaque32_ZS Registered_Value_950;
    Type_Opaque32_ZS Registered_Value_970;
    std::uint32_t Value_990;
    std::uint8_t Padding_994[0x4];
    DynamicVectorClass<Type_Point_ZS> Points_998;
    std::uint32_t Value_9b0;
    std::uint8_t Padding_9b4[0x4];
    game_stl::Vector<void*> Records_9b8;
    game_stl::Vector<void*> Records_9d0;
    Type_Opaque16_ZS Registered_Text_9e8;
    std::uint32_t Value_9f8;
    std::uint32_t Value_9fc;
    std::uint32_t Value_a00;
    std::uint32_t Value_a04;
    std::uint32_t Value_a08;
    std::uint32_t Value_a0c;
    Type_Opaque32_ZS Registered_Value_a10;
    std::uint32_t Value_a30;
    std::uint8_t Padding_a34[0x4];
    game_stl::String Text_a38;
    Type_Opaque16_ZS Registered_Text_a58;
    Type_Opaque16_ZS Registered_Text_a68;
    Type_Opaque32_ZS Registered_Value_a78;
    std::uint32_t Value_a98;
    std::uint8_t Padding_a9c[0x4];
    game_stl::Vector<void*> Records_aa0;
    DynamicVectorClass<void*> Pointers_ab8;
    game_stl::Vector<void*> Registered_Records_ad0;
    game_stl::Vector<void*> Registered_Records_ae8;
    game_stl::Vector<void*> Registered_Records_b00;
    game_stl::Vector<void*> Registered_Records_b18;
    game_stl::Vector<void*> Registered_Records_b30;
    game_stl::Vector<void*> Registered_Records_b48;
    game_stl::Vector<void*> Registered_Records_b60;
    game_stl::Vector<void*> Registered_Records_b78;
    game_stl::Vector<void*> Registered_Records_b90;
    game_stl::Vector<void*> Registered_Records_ba8;
    game_stl::Vector<void*> Registered_Records_bc0;
    game_stl::Vector<void*> Registered_Records_bd8;
    std::uint32_t Value_bf0;
    std::uint8_t Padding_bf4[0x4];
    Type_Opaque32_ZS Registered_Value_bf8;
    std::uint32_t Value_c18;
    std::uint32_t Value_c1c;
    std::uint32_t Value_c20;
    std::uint8_t Padding_c24[0x4];
    Type_Opaque16_ZS Registered_Text_c28;
    Type_Opaque32_ZS Registered_Value_c38;
    game_stl::String Text_c58;
    Type_Opaque32_ZS Registered_Value_c78;
    Type_Opaque32_ZS Registered_Value_c98;
    Type_Opaque32_ZS Registered_Value_cb8;
    Type_Opaque32_ZS Registered_Value_cd8;
    Type_Opaque32_ZS Registered_Value_cf8;
    Type_Opaque32_ZS Registered_Value_d18;
    Type_Opaque32_ZS Registered_Value_d38;
    Type_Opaque64_ZS Name_Hash_List_d58;
    std::uint32_t Value_d98;
    std::uint32_t Value_d9c;
    Type_Opaque16_ZS Registered_Text_da0;
    Type_Opaque16_ZS Registered_Text_db0;
    std::uint32_t Value_dc0;
    std::uint32_t Value_dc4;
    std::uint32_t Value_dc8;
    std::uint32_t Value_dcc;
    std::uint32_t Value_dd0;
    std::uint32_t Value_dd4;
    std::uint32_t Value_dd8;
    std::uint32_t Value_ddc;
    std::uint32_t Value_de0;
    std::uint32_t Value_de4;
    std::uint32_t Value_de8;
    std::uint32_t Value_dec;
    std::uint32_t Value_df0;
    std::uint32_t Value_df4;
    std::uint32_t Value_df8;
    std::uint32_t Value_dfc;
    game_stl::Vector<void*> Records_e00;
    DynamicVectorClass<game_stl::String> Strings_e18;
    DynamicVectorClass<void*> Dynamic_Values_e30;
    DynamicVectorClass<game_stl::String> Strings_e48;
    DynamicVectorClass<std::uint32_t> Integers_e60;
    DynamicVectorClass<game_stl::String> Strings_e78;
    DynamicVectorClass<std::uint32_t> Dynamic_Values_e90;
    DynamicVectorClass<void*> Pointers_ea8;
    DynamicVectorClass<std::uint32_t> Integers_ec0;
    game_stl::Vector<void*> Records_ed8;
    game_stl::Vector<std::uint64_t> Numbers_ef0;
    std::uint32_t Value_f08;
    std::uint32_t Value_f0c;
    std::uint32_t Value_f10;
    std::uint8_t Padding_f14[0x4];
    Type_Opaque32_ZS Registered_Value_f18;
    game_stl::Vector<std::uint32_t> Numbers_f38;
    Type_Opaque32_ZS Registered_Value_f50;
    Type_Opaque32_ZS Registered_Value_f70;
    Type_Opaque16_ZS Reference_f90;
    Type_Opaque16_ZS Reference_fa0;
    Type_Opaque16_ZS Reference_fb0;
    Type_Opaque16_ZS Reference_fc0;
    Type_Opaque16_ZS Reference_fd0;
    Type_Opaque16_ZS Reference_fe0;
    Type_Opaque16_ZS Reference_ff0;
    Type_Opaque16_ZS Reference_1000;
    Type_Opaque16_ZS Reference_1010;
    Type_Opaque16_ZS Reference_1020;
    Type_Opaque16_ZS Reference_1030;
    Type_Opaque16_ZS Reference_1040;
    Type_Opaque16_ZS Reference_1050;
    Type_Opaque16_ZS Reference_1060;
    Type_Opaque16_ZS Reference_1070;
    Type_Opaque16_ZS Entries_1080;
    Type_Opaque16_ZS Entries_1090;
    Type_Opaque16_ZS Entries_10a0;
    Type_Opaque16_ZS Entries_10b0;
    Type_Opaque16_ZS Entries_10c0;
    Type_Opaque16_ZS Entries_10d0;
    Type_Opaque16_ZS Entries_10e0;
    Type_Opaque16_ZS Entries_10f0;
    Type_Opaque16_ZS Entries_1100;
    Type_Opaque16_ZS Entries_1110;
    Type_Opaque16_ZS Entries_1120;
    Type_Opaque16_ZS Entries_1130;
    Type_Opaque16_ZS Entries_1140;
    Type_Opaque16_ZS Entries_1150;
    Type_Opaque16_ZS Entries_1160;
    Type_Opaque16_ZS Entries_1170;
    Type_Opaque16_ZS Entries_1180;
    Type_Opaque16_ZS Entries_1190;
    Type_Opaque16_ZS Entries_11a0;
    Type_Opaque16_ZS Entries_11b0;
    Type_Opaque16_ZS Entries_11c0;
    Type_Opaque16_ZS Entries_11d0;
    Type_Opaque16_ZS Entries_11e0;
    Type_Opaque16_ZS Entries_11f0;
    Type_Opaque16_ZS Entries_1200;
    Type_Opaque16_ZS Entries_1210;
    Type_Opaque16_ZS Reference_1220;
    Type_Opaque16_ZS Reference_1230;
    Type_Opaque16_ZS Reference_1240;
    Type_Opaque16_ZS Reference_1250;
    Type_Opaque16_ZS Reference_1260;
    Type_Opaque16_ZS Reference_1270;
    Type_Opaque16_ZS Reference_1280;
    Type_Opaque16_ZS Reference_1290;
    Type_Opaque16_ZS Reference_12a0;
    Type_Opaque16_ZS Reference_12b0;
    Type_Opaque16_ZS Reference_12c0;
    Type_Opaque16_ZS Reference_12d0;
    Type_Opaque16_ZS Reference_12e0;
    Type_Opaque16_ZS Reference_12f0;
    Type_Opaque16_ZS Reference_1300;
    Type_Opaque16_ZS Reference_1310;
    Type_Opaque16_ZS Reference_1320;
    Type_Opaque16_ZS Reference_1330;
    Type_Opaque16_ZS Reference_1340;
    Type_Opaque16_ZS Reference_1350;
    Type_Opaque16_ZS Reference_1360;
    Type_Opaque16_ZS Reference_1370;
    Type_Opaque16_ZS Reference_1380;
    Type_Opaque16_ZS Reference_1390;
    Type_Opaque16_ZS Reference_13a0;
    Type_Opaque16_ZS Reference_13b0;
    Type_Opaque16_ZS Reference_13c0;
    Type_Opaque16_ZS Reference_13d0;
    Type_Opaque16_ZS Reference_13e0;
    Type_Opaque16_ZS Reference_13f0;
    Type_Opaque16_ZS Reference_1400;
    Type_Opaque16_ZS Reference_1410;
    Type_Opaque16_ZS Reference_1420;
    Type_Opaque16_ZS Reference_1430;
    Type_Opaque16_ZS Reference_1440;
    Type_Opaque16_ZS Reference_1450;
    Type_Opaque16_ZS Reference_1460;
    Type_Opaque16_ZS Reference_1470;
    Type_Opaque16_ZS Reference_1480;
    Type_Opaque16_ZS Reference_1490;
    Type_Opaque16_ZS Reference_14a0;
    Type_Opaque16_ZS Reference_14b0;
    Type_Opaque16_ZS Reference_14c0;
    Type_Opaque16_ZS Reference_14d0;
    Type_Opaque16_ZS Reference_14e0;
    Type_Opaque16_ZS Reference_14f0;
    Type_Opaque16_ZS Reference_1500;
    Type_Opaque16_ZS Reference_1510;
    Type_Opaque16_ZS Reference_1520;
    std::uint32_t Value_1530;
    std::uint32_t Value_1534;
    game_stl::Vector<Type_Text_Pair_ZS> Text_Pairs_1538;
    Type_Named_ZS Named_Value_1550;
    Type_Named_ZS Named_Value_1578;
    Type_Named_ZS Named_Value_15a0;
    game_stl::String Text_15c8;
    Type_Named_ZS Named_Value_15e8;
    game_stl::Vector<void*> Records_1610;
    std::uint32_t Value_1628;
    std::uint32_t Value_162c;
    std::uint32_t Value_1630;
    std::uint32_t Value_1634;
    std::uint32_t Value_1638;
    std::uint32_t Value_163c;
    std::uint32_t Value_1640;
    std::uint8_t Padding_1644[0x4];
    std::uint64_t Value_1648;
    std::uint64_t Value_1650;
    std::uint64_t Value_1658;
    std::uint32_t Value_1660;
    std::uint32_t Value_1664;
    std::uint32_t Value_1668;
    std::uint32_t Value_166c;
    std::uint32_t Value_1670;
    std::uint32_t Value_1674;
    std::uint32_t Value_1678;
    std::uint32_t Value_167c;
    std::uint32_t Value_1680;
    std::uint32_t Value_1684;
    std::uint32_t Value_1688;
    std::uint32_t Value_168c;
    std::uint32_t Value_1690;
    std::uint32_t Value_1694;
    std::uint32_t Value_1698;
    std::uint32_t Value_169c;
    std::uint32_t Value_16a0;
    std::uint32_t Value_16a4;
    std::uint32_t Value_16a8;
    std::uint32_t Value_16ac;
    std::uint32_t Value_16b0;
    std::uint32_t Value_16b4;
    std::uint32_t Value_16b8;
    std::uint32_t Value_16bc;
    std::uint32_t Value_16c0;
    std::uint32_t Value_16c4;
    std::uint32_t Value_16c8;
    std::uint32_t Value_16cc;
    std::uint32_t Value_16d0;
    std::uint32_t Value_16d4;
    std::uint32_t Value_16d8;
    std::uint32_t Value_16dc;
    std::uint32_t Value_16e0;
    std::uint32_t Value_16e4;
    std::uint32_t Value_16e8;
    std::uint32_t Value_16ec;
    std::uint32_t Value_16f0;
    std::uint8_t Padding_16f4[0x4];
    game_stl::String Text_16f8;
    std::uint32_t Value_1718;
    std::uint32_t Value_171c;
    std::uint32_t Value_1720;
    std::uint32_t Value_1724;
    game_stl::String Text_1728;
    std::uint32_t Value_1748;
    std::uint32_t Value_174c;
    std::uint32_t Value_1750;
    std::uint32_t Value_1754;
    game_stl::String Text_1758;
    game_stl::String Text_1778;
    game_stl::String Text_1798;
    std::uint32_t Value_17b8;
    std::uint32_t Value_17bc;
    std::uint32_t Value_17c0;
    std::uint32_t Value_17c4;
    std::uint32_t Value_17c8;
    std::uint32_t Value_17cc;
    game_stl::String Text_17d0;
    game_stl::String Text_17f0;
    std::uint32_t Value_1810;
    std::uint32_t Value_1814;
    std::uint32_t Value_1818;
    std::uint8_t Padding_181c[0x4];
    game_stl::String Text_1820;
    game_stl::String Text_1840;
    game_stl::String Text_1860;
    DynamicVectorClass<game_stl::String> Strings_1880;
    DynamicVectorClass<game_stl::String> Strings_1898;
    game_stl::String Text_18b0;
    game_stl::String Text_18d0;
    game_stl::String Text_18f0;
    game_stl::String Text_1910;
    std::uint32_t Value_1930;
    std::uint8_t Padding_1934[0x4];
    DynamicVectorClass<game_stl::String> Strings_1938;
    DynamicVectorClass<game_stl::String> Strings_1950;
    game_stl::String Text_1968;
    std::uint32_t Value_1988;
    std::uint8_t Padding_198c[0x4];
    game_stl::String Text_1990;
    game_stl::String Text_19b0;
    DynamicVectorClass<game_stl::String> Strings_19d0;
    DynamicVectorClass<game_stl::String> Strings_19e8;
    std::uint32_t Value_1a00;
    std::uint8_t Padding_1a04[0x4];
    DynamicVectorClass<std::uint32_t> Integers_1a08;
    std::uint32_t Value_1a20;
    std::uint32_t Value_1a24;
    Type_Opaque16_ZS Registered_Text_1a28;
    Type_Opaque16_ZS Registered_Text_1a38;
    Type_Opaque16_ZS Registered_Text_1a48;
    Type_Opaque16_ZS Registered_Text_1a58;
    Type_Opaque16_ZS Registered_Text_1a68;
    Type_Opaque16_ZS Registered_Text_1a78;
    std::uint32_t Value_1a88;
    std::uint32_t Value_1a8c;
    std::uint32_t Value_1a90;
    std::uint8_t Padding_1a94[0x4];
    game_stl::Vector<void*> Secondary_References_1a98;
    game_stl::Vector<void*> Secondary_References_1ab0;
    Type_Opaque16_ZS Registered_Text_1ac8;
    game_stl::String Text_1ad8;
    void* Lua_Reference_1af8;
    std::uint32_t Value_1b00;
    std::uint32_t Value_1b04;
    std::uint32_t Value_1b08;
    std::uint32_t Value_1b0c;
    std::uint32_t Value_1b10;
    std::uint32_t Value_1b14;
    game_stl::String Text_1b18;
    std::uint32_t Value_1b38;
    std::uint32_t Value_1b3c;
    std::uint32_t Value_1b40;
    std::uint8_t Padding_1b44[0x4];
    Type_Opaque16_ZS Registered_Text_1b48;
    Type_Opaque16_ZS Registered_Text_1b58;
    std::uint32_t Value_1b68;
    std::uint32_t Value_1b6c;
    std::uint8_t Value_1b70;
    std::uint8_t Padding_1b71[0x3];
    std::uint32_t Value_1b74;
    std::uint32_t Value_1b78;
    std::uint32_t Value_1b7c;
    std::uint32_t Value_1b80;
    std::uint32_t Value_1b84;
    std::uint32_t Value_1b88;
    std::uint32_t Value_1b8c;
    std::uint32_t Value_1b90;
    std::uint32_t Value_1b94;
    Type_Opaque16_ZS Registered_Text_1b98;
    game_stl::String Text_1ba8;
    game_stl::String Text_1bc8;
    game_stl::String Text_1be8;
    game_stl::String Text_1c08;
    game_stl::String Text_1c28;
    game_stl::String Text_1c48;
    game_stl::String Text_1c68;
    DynamicVectorClass<void*> Object_Pointers_1c88;
    DynamicVectorClass<void*> Entries_1ca0;
    DynamicVectorClass<void*> Entries_1cb8;
    DynamicVectorClass<void*> Entries_1cd0;
    DynamicVectorClass<void*> Entries_1ce8;
    DynamicVectorClass<void*> Entries_1d00;
    DynamicVectorClass<void*> Entries_1d18;
    game_stl::Vector<void*> Records_1d30;
    std::uint32_t Value_1d48;
    std::uint32_t Value_1d4c;
    std::uint32_t Value_1d50;
    std::uint32_t Value_1d54;
    std::uint32_t Value_1d58;
    std::uint32_t Value_1d5c;
    std::uint32_t Value_1d60;
    std::uint32_t Value_1d64;
    std::uint32_t Value_1d68;
    std::uint32_t Value_1d6c;
    std::uint32_t Value_1d70;
    std::uint32_t Value_1d74;
    game_stl::String Text_1d78;
    game_stl::String Text_1d98;
    std::uint32_t Value_1db8;
    std::uint8_t Padding_1dbc[0x4];
    game_stl::String Text_1dc0;
    std::uint32_t Value_1de0;
    std::uint32_t Value_1de4;
    std::uint32_t Value_1de8;
    std::uint8_t Padding_1dec[0x4];
    std::uint64_t Value_1df0;
    std::uint32_t Value_1df8;
    std::uint32_t Value_1dfc;
    game_stl::String Text_1e00;
    std::uint32_t Value_1e20;
    std::uint32_t Value_1e24;
    Type_Opaque16_ZS Registered_Text_1e28;
    std::uint32_t Value_1e38;
    std::uint32_t Value_1e3c;
    std::uint32_t Value_1e40;
    std::uint32_t Value_1e44;
    std::uint32_t Value_1e48;
    std::uint8_t Padding_1e4c[0x4];
    Type_Opaque16_ZS Registered_Text_1e50;
    Type_Opaque16_ZS Registered_Text_1e60;
    Type_Opaque16_ZS Registered_Text_1e70;
    std::uint32_t Value_1e80;
    std::uint32_t Value_1e84;
    std::uint32_t Value_1e88;
    std::uint32_t Value_1e8c;
    std::uint32_t Value_1e90;
    std::uint8_t Padding_1e94[0x4];
    Type_Opaque16_ZS Registered_Text_1e98;
    std::uint64_t Value_1ea8;
    Type_Opaque32_ZS Registered_Value_1eb0;
    std::uint32_t Value_1ed0;
    std::uint8_t Padding_1ed4[0x4];
    Type_Opaque16_ZS Registered_Text_1ed8;
    std::uint64_t Value_1ee8;
    std::uint32_t Value_1ef0;
    std::uint32_t Value_1ef4;
    Type_Opaque16_ZS Registered_Text_1ef8;
    std::uint64_t Value_1f08;
    std::uint32_t Value_1f10;
    std::uint8_t Padding_1f14[0x4];
    Type_Opaque16_ZS Registered_Text_1f18;
    std::uint64_t Value_1f28;
    std::uint32_t Value_1f30;
    std::uint32_t Value_1f34;
    std::uint32_t Value_1f38;
    std::uint8_t Padding_1f3c[0x4];
    Type_Opaque16_ZS Registered_Text_1f40;
    std::uint64_t Value_1f50;
    std::uint32_t Value_1f58;
    std::uint32_t Value_1f5c;
    std::uint32_t Value_1f60;
    std::uint32_t Value_1f64;
    Type_Opaque16_ZS Registered_Text_1f68;
    std::uint64_t Value_1f78;
    Type_Opaque16_ZS Registered_Text_1f80;
    std::uint32_t Value_1f90;
    std::uint32_t Value_1f94;
    std::uint32_t Value_1f98;
    std::uint32_t Value_1f9c;
    Type_Opaque16_ZS Registered_Text_1fa0;
    std::uint32_t Value_1fb0;
    std::uint32_t Value_1fb4;
    std::uint32_t Value_1fb8;
    std::uint32_t Value_1fbc;
    std::uint32_t Value_1fc0;
    std::uint32_t Value_1fc4;
    game_stl::String Text_1fc8;
    std::uint32_t Value_1fe8;
    std::uint32_t Value_1fec;
    std::uint32_t Value_1ff0;
    std::uint32_t Value_1ff4;
    std::uint32_t Value_1ff8;
    std::uint8_t Padding_1ffc[0x4];
    Type_Opaque16_ZS Registered_Text_2000;
    Type_Opaque16_ZS Registered_Text_2010;
    Type_Opaque32_ZS Registered_Value_2020;
    std::uint32_t Value_2040;
    std::uint32_t Value_2044;
    std::uint32_t Value_2048;
    std::uint32_t Value_204c;
    std::uint32_t Value_2050;
    std::uint8_t Padding_2054[0x4];
    game_stl::String Text_2058;
    game_stl::String Text_2078;
    game_stl::Vector<Type_Key_Text_ZS> Named_Integers_2098;
    game_stl::Vector<void*> Records_20b0;
    game_stl::Vector<void*> Records_20c8;
    std::uint32_t Value_20e0;
    std::uint32_t Value_20e4;
    std::uint32_t Value_20e8;
    std::uint32_t Value_20ec;
    std::uint32_t Value_20f0;
    std::uint32_t Value_20f4;
    Type_Opaque32_ZS Registered_Value_20f8;
    std::uint32_t Value_2118;
    std::uint32_t Value_211c;
    std::uint32_t Value_2120;
    std::uint32_t Value_2124;
    std::uint32_t Value_2128;
    std::uint32_t Value_212c;
    std::uint32_t Value_2130;
    std::uint32_t Value_2134;
    std::uint32_t Value_2138;
    std::uint32_t Value_213c;
    std::uint32_t Value_2140;
    std::uint32_t Value_2144;
    std::uint32_t Value_2148;
    std::uint32_t Value_214c;
    Type_Opaque16_ZS Reference_2150;
    Type_Opaque16_ZS Reference_2160;
    Type_Opaque16_ZS Reference_2170;
    Type_Named_ZS Named_Value_2180;
    std::uint32_t Value_21a8;
    std::uint32_t Value_21ac;
    std::uint32_t Value_21b0;
    std::uint8_t Padding_21b4[0x4];
    game_stl::Vector<void*> Records_21b8;
    std::uint32_t Value_21d0;
    std::uint32_t Value_21d4;
    std::uint32_t Value_21d8;
    std::uint32_t Value_21dc;
    std::uint32_t Value_21e0;
    std::uint32_t Value_21e4;
    std::uint32_t Value_21e8;
    std::uint32_t Value_21ec;
    std::uint32_t Value_21f0;
    std::uint32_t Value_21f4;
    Type_Opaque16_ZS Registered_Text_21f8;
    std::uint32_t Value_2208;
    std::uint32_t Value_220c;
    Type_Opaque32_ZS Registered_Value_2210;
    game_stl::String Text_2230;
    game_stl::String Text_2250;
    game_stl::String Text_2270;
    std::uint32_t Value_2290;
    std::uint32_t Value_2294;
    game_stl::String Text_2298;
    std::uint32_t Value_22b8;
    std::uint32_t Value_22bc;
    std::uint32_t Value_22c0;
    std::uint32_t Value_22c4;
    std::uint32_t Value_22c8;
    std::uint32_t Value_22cc;
    std::uint32_t Value_22d0;
    std::uint32_t Value_22d4;
    Type_Opaque16_ZS Registered_Text_22d8;
    Type_Opaque16_ZS Registered_Text_22e8;
    Type_Opaque16_ZS Registered_Text_22f8;
    game_stl::String Text_2308;
    Type_Opaque16_ZS Reference_2328;
    Type_Opaque16_ZS Reference_2338;
    std::uint32_t Value_2348;
    std::uint32_t Value_234c;
    std::uint32_t Value_2350;
    std::uint32_t Value_2354;
    std::uint32_t Value_2358;
    std::uint32_t Value_235c;
    std::uint32_t Value_2360;
    std::uint32_t Value_2364;
    std::uint32_t Value_2368;
    std::uint32_t Value_236c;
    DynamicVectorClass<game_stl::String> Strings_2370;
    DynamicVectorClass<std::uint32_t> Integers_2388;
    std::uint64_t Value_23a0;
    std::uint32_t Value_23a8;
    std::uint32_t Value_23ac;
    std::uint32_t Value_23b0;
    std::uint32_t Value_23b4;
    std::uint32_t Value_23b8;
    std::uint32_t Value_23bc;
    game_stl::String Text_23c0;
    std::uint32_t Value_23e0;
    std::uint32_t Value_23e4;
    std::uint32_t Value_23e8;
    std::uint32_t Value_23ec;
    std::uint32_t Value_23f0;
    std::uint32_t Value_23f4;
    std::uint32_t Value_23f8;
    std::uint32_t Value_23fc;
    std::uint32_t Value_2400;
    std::uint32_t Value_2404;
    std::uint32_t Value_2408;
    std::uint32_t Value_240c;
    std::uint32_t Value_2410;
    std::uint32_t Value_2414;
    std::uint32_t Value_2418;
    std::uint32_t Value_241c;
    std::uint32_t Value_2420;
    std::uint32_t Value_2424;
    std::uint32_t Value_2428;
    std::uint32_t Value_242c;
    std::uint32_t Value_2430;
    std::uint32_t Value_2434;
    std::uint32_t Value_2438;
    std::uint8_t Padding_243c[0x4];
    Type_Opaque16_ZS Registered_Text_2440;
    std::uint64_t Value_2450;
    std::uint32_t Value_2458;
    std::uint32_t Value_245c;
    std::uint32_t Value_2460;
    std::uint32_t Value_2464;
    std::uint32_t Value_2468;
    std::uint8_t Padding_246c[0x4];
    Type_Opaque32_ZS Registered_Value_2470;
    std::uint32_t Value_2490;
    std::uint32_t Value_2494;
    std::uint32_t Value_2498;
    std::uint8_t Padding_249c[0x4];
    Type_Opaque32_ZS Registered_Value_24a0;
    game_stl::String Text_24c0;
    game_stl::String Text_24e0;
    std::uint32_t Value_2500;
    std::uint8_t Padding_2504[0x4];
    Type_Named_ZS Named_Value_2508;
    game_stl::String Text_2530;
    Type_Named_ZS Named_Value_2550;
    game_stl::String Text_2578;
    game_stl::String Text_2598;
    Type_Named_ZS Named_Value_25b8;
    std::uint32_t Value_25e0;
    std::uint8_t Padding_25e4[0x4];
    Type_Opaque16_ZS Registered_Text_25e8;
    Type_Opaque16_ZS Registered_Text_25f8;
    std::uint32_t Value_2608;
    std::uint32_t Value_260c;
    Type_Opaque32_ZS Registered_Value_2610;
    std::uint32_t Value_2630;
    std::uint32_t Value_2634;
    std::uint32_t Value_2638;
    std::uint8_t Padding_263c[0x4];
    Type_Opaque32_ZS Registered_Value_2640;
    game_stl::String Text_2660;
    game_stl::String Text_2680;
    std::uint32_t Value_26a0;
    std::uint8_t Padding_26a4[0x4];
    Type_Named_ZS Named_Value_26a8;
    game_stl::String Text_26d0;
    Type_Named_ZS Named_Value_26f0;
    game_stl::String Text_2718;
    game_stl::String Text_2738;
    Type_Named_ZS Named_Value_2758;
    std::uint32_t Value_2780;
    std::uint8_t Padding_2784[0x4];
    Type_Opaque16_ZS Registered_Text_2788;
    Type_Opaque16_ZS Registered_Text_2798;
    std::uint32_t Value_27a8;
    std::uint32_t Value_27ac;
    Type_Opaque32_ZS Registered_Value_27b0;
    std::uint32_t Value_27d0;
    std::uint32_t Value_27d4;
    std::uint32_t Value_27d8;
    std::uint8_t Padding_27dc[0x4];
    Type_Opaque32_ZS Registered_Value_27e0;
    game_stl::String Text_2800;
    game_stl::String Text_2820;
    std::uint32_t Value_2840;
    std::uint8_t Padding_2844[0x4];
    Type_Named_ZS Named_Value_2848;
    game_stl::String Text_2870;
    Type_Named_ZS Named_Value_2890;
    game_stl::String Text_28b8;
    game_stl::String Text_28d8;
    Type_Named_ZS Named_Value_28f8;
    std::uint32_t Value_2920;
    std::uint8_t Padding_2924[0x4];
    Type_Opaque16_ZS Registered_Text_2928;
    Type_Opaque16_ZS Registered_Text_2938;
    std::uint32_t Value_2948;
};
#pragma pack(pop)
static_assert(offsetof(Object_Type_Assignment_ZS, Value_8) == 0x8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_10) == 0x10);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_18) == 0x18);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20) == 0x20);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_28) == 0x28);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_30) == 0x30);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_38) == 0x38);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_40) == 0x40);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_48) == 0x48);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_50) == 0x50);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_58) == 0x58);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_60) == 0x60);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_68) == 0x68);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_70) == 0x70);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_78) == 0x78);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_80) == 0x80);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_88) == 0x88);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_90) == 0x90);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_98) == 0x98);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a0) == 0xa0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a8) == 0xa8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_b0) == 0xb0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_b8) == 0xb8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_c0) == 0xc0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_c4) == 0xc4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_c8) == 0xc8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_cc) == 0xcc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_d0) == 0xd0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_d4) == 0xd4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_d8) == 0xd8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dc) == 0xdc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_e0) == 0xe0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_e8) == 0xe8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_ec) == 0xec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_f0) == 0xf0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_f8) == 0xf8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_118) == 0x118);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_11c) == 0x11c);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_120) == 0x120);
static_assert(offsetof(Object_Type_Assignment_ZS, Wide_Text_140) == 0x140);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_160) == 0x160);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_180) == 0x180);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1a0) == 0x1a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1c0) == 0x1c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1e0) == 0x1e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_200) == 0x200);
static_assert(offsetof(Object_Type_Assignment_ZS, Keyed_Text_220) == 0x220);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_238) == 0x238);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23c) == 0x23c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_240) == 0x240);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_248) == 0x248);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_268) == 0x268);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_288) == 0x288);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_290) == 0x290);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_298) == 0x298);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_2a0) == 0x2a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_2a8) == 0x2a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_2b0) == 0x2b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Retained_Object_2b8) == 0x2b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Dynamic_References_2c0) == 0x2c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_2d8) == 0x2d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2f0) == 0x2f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2f4) == 0x2f4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2f8) == 0x2f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2fc) == 0x2fc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_300) == 0x300);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_304) == 0x304);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_308) == 0x308);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_30c) == 0x30c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_310) == 0x310);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_314) == 0x314);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_318) == 0x318);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_31c) == 0x31c);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_320) == 0x320);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_340) == 0x340);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_348) == 0x348);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_368) == 0x368);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_36c) == 0x36c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_370) == 0x370);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_374) == 0x374);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_378) == 0x378);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_37c) == 0x37c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_380) == 0x380);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_384) == 0x384);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_388) == 0x388);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_38c) == 0x38c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_390) == 0x390);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_394) == 0x394);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_398) == 0x398);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_39c) == 0x39c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3a0) == 0x3a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3a4) == 0x3a4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3a8) == 0x3a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3ac) == 0x3ac);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3b0) == 0x3b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3b4) == 0x3b4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3b8) == 0x3b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3bc) == 0x3bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3c0) == 0x3c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3c4) == 0x3c4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3c8) == 0x3c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3cc) == 0x3cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3d0) == 0x3d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_3d4) == 0x3d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_3d8) == 0x3d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_3f8) == 0x3f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_418) == 0x418);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_438) == 0x438);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_43c) == 0x43c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_440) == 0x440);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_444) == 0x444);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_448) == 0x448);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_44c) == 0x44c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_450) == 0x450);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_454) == 0x454);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_458) == 0x458);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_45c) == 0x45c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_460) == 0x460);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_464) == 0x464);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_468) == 0x468);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_46c) == 0x46c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_470) == 0x470);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_474) == 0x474);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_478) == 0x478);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_47c) == 0x47c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_480) == 0x480);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_484) == 0x484);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_488) == 0x488);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_490) == 0x490);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4b0) == 0x4b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4b8) == 0x4b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4bc) == 0x4bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4c0) == 0x4c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4c4) == 0x4c4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4c8) == 0x4c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4cc) == 0x4cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4d0) == 0x4d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4d4) == 0x4d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4d8) == 0x4d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4dc) == 0x4dc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4e0) == 0x4e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4e4) == 0x4e4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4e8) == 0x4e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4ec) == 0x4ec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4f0) == 0x4f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4f4) == 0x4f4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4f8) == 0x4f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_4fc) == 0x4fc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_500) == 0x500);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_504) == 0x504);
static_assert(offsetof(Object_Type_Assignment_ZS, Values_508) == 0x508);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_518) == 0x518);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_520) == 0x520);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_528) == 0x528);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_52c) == 0x52c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_530) == 0x530);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_534) == 0x534);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_538) == 0x538);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_53c) == 0x53c);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_540) == 0x540);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_560) == 0x560);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_580) == 0x580);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5a0) == 0x5a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5a4) == 0x5a4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5a8) == 0x5a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5ac) == 0x5ac);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5b0) == 0x5b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5b4) == 0x5b4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5b8) == 0x5b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5bc) == 0x5bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5c0) == 0x5c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5c4) == 0x5c4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5c8) == 0x5c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5cc) == 0x5cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5d0) == 0x5d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5d4) == 0x5d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5d8) == 0x5d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5dc) == 0x5dc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5e0) == 0x5e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5e4) == 0x5e4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_5e8) == 0x5e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_5f0) == 0x5f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_610) == 0x610);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_630) == 0x630);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_648) == 0x648);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_64c) == 0x64c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_650) == 0x650);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_654) == 0x654);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_658) == 0x658);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_65c) == 0x65c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_660) == 0x660);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_664) == 0x664);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_668) == 0x668);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_670) == 0x670);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_690) == 0x690);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_6b0) == 0x6b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_6d0) == 0x6d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_6e8) == 0x6e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_700) == 0x700);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_718) == 0x718);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_730) == 0x730);
static_assert(offsetof(Object_Type_Assignment_ZS, Bits_748) == 0x748);
static_assert(offsetof(Object_Type_Assignment_ZS, Bits_758) == 0x758);
static_assert(offsetof(Object_Type_Assignment_ZS, Bits_768) == 0x768);
static_assert(offsetof(Object_Type_Assignment_ZS, Bits_778) == 0x778);
static_assert(offsetof(Object_Type_Assignment_ZS, Bits_788) == 0x788);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_798) == 0x798);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_79c) == 0x79c);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_7a0) == 0x7a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_7c0) == 0x7c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_7c8) == 0x7c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_7cc) == 0x7cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_7d0) == 0x7d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_7d4) == 0x7d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_7d8) == 0x7d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_7e0) == 0x7e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_800) == 0x800);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_804) == 0x804);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_808) == 0x808);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_810) == 0x810);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Integers_830) == 0x830);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_848) == 0x848);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_868) == 0x868);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_86c) == 0x86c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_870) == 0x870);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_874) == 0x874);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_878) == 0x878);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_87c) == 0x87c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_880) == 0x880);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_884) == 0x884);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_888) == 0x888);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_88c) == 0x88c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_890) == 0x890);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_894) == 0x894);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_898) == 0x898);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_89c) == 0x89c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_8a0) == 0x8a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_8a8) == 0x8a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_8b8) == 0x8b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_8c8) == 0x8c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_8d8) == 0x8d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Wide_Text_8f8) == 0x8f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_918) == 0x918);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_91c) == 0x91c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_920) == 0x920);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_924) == 0x924);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_928) == 0x928);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_92c) == 0x92c);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_930) == 0x930);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_950) == 0x950);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_970) == 0x970);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_990) == 0x990);
static_assert(offsetof(Object_Type_Assignment_ZS, Points_998) == 0x998);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_9b0) == 0x9b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_9b8) == 0x9b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_9d0) == 0x9d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_9e8) == 0x9e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_9f8) == 0x9f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_9fc) == 0x9fc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a00) == 0xa00);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a04) == 0xa04);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a08) == 0xa08);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a0c) == 0xa0c);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_a10) == 0xa10);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a30) == 0xa30);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_a38) == 0xa38);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_a58) == 0xa58);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_a68) == 0xa68);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_a78) == 0xa78);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_a98) == 0xa98);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_aa0) == 0xaa0);
static_assert(offsetof(Object_Type_Assignment_ZS, Pointers_ab8) == 0xab8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_ad0) == 0xad0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_ae8) == 0xae8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b00) == 0xb00);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b18) == 0xb18);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b30) == 0xb30);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b48) == 0xb48);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b60) == 0xb60);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b78) == 0xb78);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_b90) == 0xb90);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_ba8) == 0xba8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_bc0) == 0xbc0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Records_bd8) == 0xbd8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_bf0) == 0xbf0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_bf8) == 0xbf8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_c18) == 0xc18);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_c1c) == 0xc1c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_c20) == 0xc20);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_c28) == 0xc28);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_c38) == 0xc38);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_c58) == 0xc58);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_c78) == 0xc78);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_c98) == 0xc98);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_cb8) == 0xcb8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_cd8) == 0xcd8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_cf8) == 0xcf8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_d18) == 0xd18);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_d38) == 0xd38);
static_assert(offsetof(Object_Type_Assignment_ZS, Name_Hash_List_d58) == 0xd58);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_d98) == 0xd98);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_d9c) == 0xd9c);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_da0) == 0xda0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_db0) == 0xdb0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dc0) == 0xdc0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dc4) == 0xdc4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dc8) == 0xdc8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dcc) == 0xdcc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dd0) == 0xdd0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dd4) == 0xdd4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dd8) == 0xdd8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_ddc) == 0xddc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_de0) == 0xde0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_de4) == 0xde4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_de8) == 0xde8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dec) == 0xdec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_df0) == 0xdf0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_df4) == 0xdf4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_df8) == 0xdf8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_dfc) == 0xdfc);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_e00) == 0xe00);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_e18) == 0xe18);
static_assert(offsetof(Object_Type_Assignment_ZS, Dynamic_Values_e30) == 0xe30);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_e48) == 0xe48);
static_assert(offsetof(Object_Type_Assignment_ZS, Integers_e60) == 0xe60);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_e78) == 0xe78);
static_assert(offsetof(Object_Type_Assignment_ZS, Dynamic_Values_e90) == 0xe90);
static_assert(offsetof(Object_Type_Assignment_ZS, Pointers_ea8) == 0xea8);
static_assert(offsetof(Object_Type_Assignment_ZS, Integers_ec0) == 0xec0);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_ed8) == 0xed8);
static_assert(offsetof(Object_Type_Assignment_ZS, Numbers_ef0) == 0xef0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_f08) == 0xf08);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_f0c) == 0xf0c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_f10) == 0xf10);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_f18) == 0xf18);
static_assert(offsetof(Object_Type_Assignment_ZS, Numbers_f38) == 0xf38);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_f50) == 0xf50);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_f70) == 0xf70);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_f90) == 0xf90);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_fa0) == 0xfa0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_fb0) == 0xfb0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_fc0) == 0xfc0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_fd0) == 0xfd0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_fe0) == 0xfe0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_ff0) == 0xff0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1000) == 0x1000);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1010) == 0x1010);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1020) == 0x1020);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1030) == 0x1030);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1040) == 0x1040);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1050) == 0x1050);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1060) == 0x1060);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1070) == 0x1070);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1080) == 0x1080);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1090) == 0x1090);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_10a0) == 0x10a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_10b0) == 0x10b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_10c0) == 0x10c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_10d0) == 0x10d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_10e0) == 0x10e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_10f0) == 0x10f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1100) == 0x1100);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1110) == 0x1110);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1120) == 0x1120);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1130) == 0x1130);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1140) == 0x1140);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1150) == 0x1150);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1160) == 0x1160);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1170) == 0x1170);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1180) == 0x1180);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1190) == 0x1190);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_11a0) == 0x11a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_11b0) == 0x11b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_11c0) == 0x11c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_11d0) == 0x11d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_11e0) == 0x11e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_11f0) == 0x11f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1200) == 0x1200);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1210) == 0x1210);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1220) == 0x1220);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1230) == 0x1230);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1240) == 0x1240);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1250) == 0x1250);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1260) == 0x1260);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1270) == 0x1270);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1280) == 0x1280);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1290) == 0x1290);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_12a0) == 0x12a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_12b0) == 0x12b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_12c0) == 0x12c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_12d0) == 0x12d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_12e0) == 0x12e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_12f0) == 0x12f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1300) == 0x1300);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1310) == 0x1310);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1320) == 0x1320);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1330) == 0x1330);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1340) == 0x1340);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1350) == 0x1350);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1360) == 0x1360);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1370) == 0x1370);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1380) == 0x1380);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1390) == 0x1390);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_13a0) == 0x13a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_13b0) == 0x13b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_13c0) == 0x13c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_13d0) == 0x13d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_13e0) == 0x13e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_13f0) == 0x13f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1400) == 0x1400);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1410) == 0x1410);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1420) == 0x1420);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1430) == 0x1430);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1440) == 0x1440);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1450) == 0x1450);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1460) == 0x1460);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1470) == 0x1470);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1480) == 0x1480);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1490) == 0x1490);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_14a0) == 0x14a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_14b0) == 0x14b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_14c0) == 0x14c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_14d0) == 0x14d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_14e0) == 0x14e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_14f0) == 0x14f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1500) == 0x1500);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1510) == 0x1510);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_1520) == 0x1520);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1530) == 0x1530);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1534) == 0x1534);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_Pairs_1538) == 0x1538);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_1550) == 0x1550);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_1578) == 0x1578);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_15a0) == 0x15a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_15c8) == 0x15c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_15e8) == 0x15e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_1610) == 0x1610);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1628) == 0x1628);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_162c) == 0x162c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1630) == 0x1630);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1634) == 0x1634);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1638) == 0x1638);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_163c) == 0x163c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1640) == 0x1640);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1648) == 0x1648);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1650) == 0x1650);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1658) == 0x1658);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1660) == 0x1660);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1664) == 0x1664);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1668) == 0x1668);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_166c) == 0x166c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1670) == 0x1670);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1674) == 0x1674);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1678) == 0x1678);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_167c) == 0x167c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1680) == 0x1680);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1684) == 0x1684);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1688) == 0x1688);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_168c) == 0x168c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1690) == 0x1690);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1694) == 0x1694);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1698) == 0x1698);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_169c) == 0x169c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16a0) == 0x16a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16a4) == 0x16a4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16a8) == 0x16a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16ac) == 0x16ac);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16b0) == 0x16b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16b4) == 0x16b4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16b8) == 0x16b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16bc) == 0x16bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16c0) == 0x16c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16c4) == 0x16c4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16c8) == 0x16c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16cc) == 0x16cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16d0) == 0x16d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16d4) == 0x16d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16d8) == 0x16d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16dc) == 0x16dc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16e0) == 0x16e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16e4) == 0x16e4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16e8) == 0x16e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16ec) == 0x16ec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_16f0) == 0x16f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_16f8) == 0x16f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1718) == 0x1718);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_171c) == 0x171c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1720) == 0x1720);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1724) == 0x1724);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1728) == 0x1728);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1748) == 0x1748);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_174c) == 0x174c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1750) == 0x1750);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1754) == 0x1754);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1758) == 0x1758);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1778) == 0x1778);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1798) == 0x1798);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_17b8) == 0x17b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_17bc) == 0x17bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_17c0) == 0x17c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_17c4) == 0x17c4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_17c8) == 0x17c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_17cc) == 0x17cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_17d0) == 0x17d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_17f0) == 0x17f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1810) == 0x1810);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1814) == 0x1814);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1818) == 0x1818);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1820) == 0x1820);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1840) == 0x1840);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1860) == 0x1860);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_1880) == 0x1880);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_1898) == 0x1898);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_18b0) == 0x18b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_18d0) == 0x18d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_18f0) == 0x18f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1910) == 0x1910);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1930) == 0x1930);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_1938) == 0x1938);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_1950) == 0x1950);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1968) == 0x1968);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1988) == 0x1988);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1990) == 0x1990);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_19b0) == 0x19b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_19d0) == 0x19d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_19e8) == 0x19e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1a00) == 0x1a00);
static_assert(offsetof(Object_Type_Assignment_ZS, Integers_1a08) == 0x1a08);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1a20) == 0x1a20);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1a24) == 0x1a24);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1a28) == 0x1a28);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1a38) == 0x1a38);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1a48) == 0x1a48);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1a58) == 0x1a58);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1a68) == 0x1a68);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1a78) == 0x1a78);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1a88) == 0x1a88);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1a8c) == 0x1a8c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1a90) == 0x1a90);
static_assert(offsetof(Object_Type_Assignment_ZS, Secondary_References_1a98) == 0x1a98);
static_assert(offsetof(Object_Type_Assignment_ZS, Secondary_References_1ab0) == 0x1ab0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1ac8) == 0x1ac8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1ad8) == 0x1ad8);
static_assert(offsetof(Object_Type_Assignment_ZS, Lua_Reference_1af8) == 0x1af8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b00) == 0x1b00);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b04) == 0x1b04);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b08) == 0x1b08);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b0c) == 0x1b0c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b10) == 0x1b10);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b14) == 0x1b14);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1b18) == 0x1b18);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b38) == 0x1b38);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b3c) == 0x1b3c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b40) == 0x1b40);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1b48) == 0x1b48);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1b58) == 0x1b58);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b68) == 0x1b68);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b6c) == 0x1b6c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b70) == 0x1b70);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b74) == 0x1b74);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b78) == 0x1b78);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b7c) == 0x1b7c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b80) == 0x1b80);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b84) == 0x1b84);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b88) == 0x1b88);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b8c) == 0x1b8c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b90) == 0x1b90);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1b94) == 0x1b94);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1b98) == 0x1b98);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1ba8) == 0x1ba8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1bc8) == 0x1bc8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1be8) == 0x1be8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1c08) == 0x1c08);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1c28) == 0x1c28);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1c48) == 0x1c48);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1c68) == 0x1c68);
static_assert(offsetof(Object_Type_Assignment_ZS, Object_Pointers_1c88) == 0x1c88);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1ca0) == 0x1ca0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1cb8) == 0x1cb8);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1cd0) == 0x1cd0);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1ce8) == 0x1ce8);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1d00) == 0x1d00);
static_assert(offsetof(Object_Type_Assignment_ZS, Entries_1d18) == 0x1d18);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_1d30) == 0x1d30);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d48) == 0x1d48);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d4c) == 0x1d4c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d50) == 0x1d50);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d54) == 0x1d54);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d58) == 0x1d58);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d5c) == 0x1d5c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d60) == 0x1d60);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d64) == 0x1d64);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d68) == 0x1d68);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d6c) == 0x1d6c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d70) == 0x1d70);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1d74) == 0x1d74);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1d78) == 0x1d78);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1d98) == 0x1d98);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1db8) == 0x1db8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1dc0) == 0x1dc0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1de0) == 0x1de0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1de4) == 0x1de4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1de8) == 0x1de8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1df0) == 0x1df0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1df8) == 0x1df8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1dfc) == 0x1dfc);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1e00) == 0x1e00);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e20) == 0x1e20);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e24) == 0x1e24);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1e28) == 0x1e28);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e38) == 0x1e38);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e3c) == 0x1e3c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e40) == 0x1e40);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e44) == 0x1e44);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e48) == 0x1e48);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1e50) == 0x1e50);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1e60) == 0x1e60);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1e70) == 0x1e70);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e80) == 0x1e80);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e84) == 0x1e84);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e88) == 0x1e88);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e8c) == 0x1e8c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1e90) == 0x1e90);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1e98) == 0x1e98);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ea8) == 0x1ea8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_1eb0) == 0x1eb0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ed0) == 0x1ed0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1ed8) == 0x1ed8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ee8) == 0x1ee8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ef0) == 0x1ef0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ef4) == 0x1ef4);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1ef8) == 0x1ef8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f08) == 0x1f08);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f10) == 0x1f10);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1f18) == 0x1f18);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f28) == 0x1f28);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f30) == 0x1f30);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f34) == 0x1f34);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f38) == 0x1f38);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1f40) == 0x1f40);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f50) == 0x1f50);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f58) == 0x1f58);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f5c) == 0x1f5c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f60) == 0x1f60);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f64) == 0x1f64);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1f68) == 0x1f68);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f78) == 0x1f78);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1f80) == 0x1f80);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f90) == 0x1f90);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f94) == 0x1f94);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f98) == 0x1f98);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1f9c) == 0x1f9c);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_1fa0) == 0x1fa0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fb0) == 0x1fb0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fb4) == 0x1fb4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fb8) == 0x1fb8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fbc) == 0x1fbc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fc0) == 0x1fc0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fc4) == 0x1fc4);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_1fc8) == 0x1fc8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fe8) == 0x1fe8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1fec) == 0x1fec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ff0) == 0x1ff0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ff4) == 0x1ff4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_1ff8) == 0x1ff8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2000) == 0x2000);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2010) == 0x2010);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_2020) == 0x2020);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2040) == 0x2040);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2044) == 0x2044);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2048) == 0x2048);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_204c) == 0x204c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2050) == 0x2050);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2058) == 0x2058);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2078) == 0x2078);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Integers_2098) == 0x2098);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_20b0) == 0x20b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_20c8) == 0x20c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20e0) == 0x20e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20e4) == 0x20e4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20e8) == 0x20e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20ec) == 0x20ec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20f0) == 0x20f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_20f4) == 0x20f4);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_20f8) == 0x20f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2118) == 0x2118);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_211c) == 0x211c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2120) == 0x2120);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2124) == 0x2124);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2128) == 0x2128);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_212c) == 0x212c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2130) == 0x2130);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2134) == 0x2134);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2138) == 0x2138);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_213c) == 0x213c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2140) == 0x2140);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2144) == 0x2144);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2148) == 0x2148);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_214c) == 0x214c);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_2150) == 0x2150);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_2160) == 0x2160);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_2170) == 0x2170);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_2180) == 0x2180);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21a8) == 0x21a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21ac) == 0x21ac);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21b0) == 0x21b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Records_21b8) == 0x21b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21d0) == 0x21d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21d4) == 0x21d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21d8) == 0x21d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21dc) == 0x21dc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21e0) == 0x21e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21e4) == 0x21e4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21e8) == 0x21e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21ec) == 0x21ec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21f0) == 0x21f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_21f4) == 0x21f4);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_21f8) == 0x21f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2208) == 0x2208);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_220c) == 0x220c);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_2210) == 0x2210);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2230) == 0x2230);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2250) == 0x2250);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2270) == 0x2270);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2290) == 0x2290);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2294) == 0x2294);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2298) == 0x2298);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22b8) == 0x22b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22bc) == 0x22bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22c0) == 0x22c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22c4) == 0x22c4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22c8) == 0x22c8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22cc) == 0x22cc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22d0) == 0x22d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_22d4) == 0x22d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_22d8) == 0x22d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_22e8) == 0x22e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_22f8) == 0x22f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2308) == 0x2308);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_2328) == 0x2328);
static_assert(offsetof(Object_Type_Assignment_ZS, Reference_2338) == 0x2338);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2348) == 0x2348);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_234c) == 0x234c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2350) == 0x2350);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2354) == 0x2354);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2358) == 0x2358);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_235c) == 0x235c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2360) == 0x2360);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2364) == 0x2364);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2368) == 0x2368);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_236c) == 0x236c);
static_assert(offsetof(Object_Type_Assignment_ZS, Strings_2370) == 0x2370);
static_assert(offsetof(Object_Type_Assignment_ZS, Integers_2388) == 0x2388);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23a0) == 0x23a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23a8) == 0x23a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23ac) == 0x23ac);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23b0) == 0x23b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23b4) == 0x23b4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23b8) == 0x23b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23bc) == 0x23bc);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_23c0) == 0x23c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23e0) == 0x23e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23e4) == 0x23e4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23e8) == 0x23e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23ec) == 0x23ec);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23f0) == 0x23f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23f4) == 0x23f4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23f8) == 0x23f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_23fc) == 0x23fc);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2400) == 0x2400);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2404) == 0x2404);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2408) == 0x2408);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_240c) == 0x240c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2410) == 0x2410);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2414) == 0x2414);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2418) == 0x2418);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_241c) == 0x241c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2420) == 0x2420);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2424) == 0x2424);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2428) == 0x2428);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_242c) == 0x242c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2430) == 0x2430);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2434) == 0x2434);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2438) == 0x2438);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2440) == 0x2440);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2450) == 0x2450);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2458) == 0x2458);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_245c) == 0x245c);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2460) == 0x2460);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2464) == 0x2464);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2468) == 0x2468);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_2470) == 0x2470);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2490) == 0x2490);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2494) == 0x2494);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2498) == 0x2498);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_24a0) == 0x24a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_24c0) == 0x24c0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_24e0) == 0x24e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2500) == 0x2500);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_2508) == 0x2508);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2530) == 0x2530);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_2550) == 0x2550);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2578) == 0x2578);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2598) == 0x2598);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_25b8) == 0x25b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_25e0) == 0x25e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_25e8) == 0x25e8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_25f8) == 0x25f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2608) == 0x2608);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_260c) == 0x260c);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_2610) == 0x2610);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2630) == 0x2630);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2634) == 0x2634);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2638) == 0x2638);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_2640) == 0x2640);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2660) == 0x2660);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2680) == 0x2680);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_26a0) == 0x26a0);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_26a8) == 0x26a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_26d0) == 0x26d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_26f0) == 0x26f0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2718) == 0x2718);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2738) == 0x2738);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_2758) == 0x2758);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2780) == 0x2780);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2788) == 0x2788);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2798) == 0x2798);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_27a8) == 0x27a8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_27ac) == 0x27ac);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_27b0) == 0x27b0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_27d0) == 0x27d0);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_27d4) == 0x27d4);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_27d8) == 0x27d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Value_27e0) == 0x27e0);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2800) == 0x2800);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2820) == 0x2820);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2840) == 0x2840);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_2848) == 0x2848);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_2870) == 0x2870);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_2890) == 0x2890);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_28b8) == 0x28b8);
static_assert(offsetof(Object_Type_Assignment_ZS, Text_28d8) == 0x28d8);
static_assert(offsetof(Object_Type_Assignment_ZS, Named_Value_28f8) == 0x28f8);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2920) == 0x2920);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2928) == 0x2928);
static_assert(offsetof(Object_Type_Assignment_ZS, Registered_Text_2938) == 0x2938);
static_assert(offsetof(Object_Type_Assignment_ZS, Value_2948) == 0x2948);
}
namespace leaf {
void* Assign_Object_Type_ZS(void* self, const void* other) {
    auto* dest = static_cast<Object_Type_Assignment_ZS*>(self);
    auto* source = static_cast<Object_Type_Assignment_ZS*>(const_cast<void*>(other));
    std::uint64_t uVar12;
    std::uint32_t uVar4, uVar5, uVar6;
    dest->Value_8 = source->Value_8;
    uVar12 = source->Value_18;
    dest->Value_10 = source->Value_10;
    dest->Value_18 = uVar12;
    uVar12 = source->Value_28;
    dest->Value_20 = source->Value_20;
    dest->Value_28 = uVar12;
    uVar12 = source->Value_38;
    dest->Value_30 = source->Value_30;
    dest->Value_38 = uVar12;
    uVar12 = source->Value_48;
    dest->Value_40 = source->Value_40;
    dest->Value_48 = uVar12;
    uVar12 = source->Value_58;
    dest->Value_50 = source->Value_50;
    dest->Value_58 = uVar12;
    uVar12 = source->Value_68;
    dest->Value_60 = source->Value_60;
    dest->Value_68 = uVar12;
    uVar12 = source->Value_78;
    dest->Value_70 = source->Value_70;
    dest->Value_78 = uVar12;
    uVar12 = source->Value_88;
    dest->Value_80 = source->Value_80;
    dest->Value_88 = uVar12;
    uVar12 = source->Value_98;
    dest->Value_90 = source->Value_90;
    dest->Value_98 = uVar12;
    uVar12 = source->Value_a8;
    dest->Value_a0 = source->Value_a0;
    dest->Value_a8 = uVar12;
    uVar12 = source->Value_b8;
    dest->Value_b0 = source->Value_b0;
    dest->Value_b8 = uVar12;
    uVar4 = source->Value_c4;
    uVar5 = source->Value_c8;
    uVar6 = source->Value_cc;
    dest->Value_c0 = source->Value_c0;
    dest->Value_c4 = uVar4;
    dest->Value_c8 = uVar5;
    dest->Value_cc = uVar6;
    uVar4 = source->Value_d4;
    uVar5 = source->Value_d8;
    uVar6 = source->Value_dc;
    dest->Value_d0 = source->Value_d0;
    dest->Value_d4 = uVar4;
    dest->Value_d8 = uVar5;
    dest->Value_dc = uVar6;
    dest->Value_e0 = source->Value_e0;
    dest->Value_e8 = source->Value_e8;
    dest->Value_ec = source->Value_ec;
    dest->Value_f0 = source->Value_f0;
    if (dest != source) Assign_String_TA(&dest->Text_f8, source->Text_f8.c_str(), source->Text_f8.Size);
    dest->Value_118 = source->Value_118;
    dest->Value_11c = source->Value_11c;
    if (dest != source) Assign_String_TA(&dest->Text_120, source->Text_120.c_str(), source->Text_120.Size);
    if (dest != source) Assign_Wide_Text_TC(&dest->Wide_Text_140, source->Wide_Text_140.c_str(), source->Wide_Text_140.Size);
    if (dest != source) Assign_String_TA(&dest->Text_160, source->Text_160.c_str(), source->Text_160.Size);
    if (dest != source) Assign_String_TA(&dest->Text_180, source->Text_180.c_str(), source->Text_180.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1a0, source->Text_1a0.c_str(), source->Text_1a0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1c0, source->Text_1c0.c_str(), source->Text_1c0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1e0, source->Text_1e0.c_str(), source->Text_1e0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_200, source->Text_200.c_str(), source->Text_200.Size);
    Assign_Type_Key_Text_ZS(dest->Keyed_Text_220, source->Keyed_Text_220);
    dest->Value_238 = source->Value_238;
    dest->Value_23c = source->Value_23c;
    dest->Value_240 = source->Value_240;
    if (dest != source) Assign_String_TA(&dest->Text_248, source->Text_248.c_str(), source->Text_248.Size);
    if (dest != source) Assign_String_TA(&dest->Text_268, source->Text_268.c_str(), source->Text_268.Size);
    Assign_Type_Reference_ZS(dest->Retained_Object_288, source->Retained_Object_288);
    Assign_Type_Reference_ZS(dest->Retained_Object_290, source->Retained_Object_290);
    Assign_Type_Reference_ZS(dest->Retained_Object_298, source->Retained_Object_298);
    Assign_Type_Reference_ZS(dest->Retained_Object_2a0, source->Retained_Object_2a0);
    Assign_Type_Reference_ZS(dest->Retained_Object_2a8, source->Retained_Object_2a8);
    Assign_Type_Reference_ZS(dest->Retained_Object_2b0, source->Retained_Object_2b0);
    Assign_Type_Reference_ZS(dest->Retained_Object_2b8, source->Retained_Object_2b8);
    if (dest != source) {
        Tidy_Texture_References_OU(&dest->Dynamic_References_2c0);
        dest->Dynamic_References_2c0.VectorMax = source->Dynamic_References_2c0.VectorMax;
        dest->Dynamic_References_2c0.IsAllocated = source->Dynamic_References_2c0.IsAllocated;
        const auto capacity = dest->Dynamic_References_2c0.VectorMax;
        if (capacity) {
            Resize_Texture_References_PO(&dest->Dynamic_References_2c0, capacity, 0, 1);
            for (std::int32_t j = 0; j < source->Dynamic_References_2c0.ActiveCount; ++j) {
                Assign_Type_Reference_ZS(dest->Dynamic_References_2c0.Vector[j], source->Dynamic_References_2c0.Vector[j]);
                }
            dest->Dynamic_References_2c0.ActiveCount = source->Dynamic_References_2c0.ActiveCount;
        }
    }
    if (dest != source) Assign_Words24_Vector_SP(&dest->Records_2d8, source->Records_2d8.First, source->Records_2d8.Last);
    uVar4 = source->Value_2f4;
    uVar5 = source->Value_2f8;
    uVar6 = source->Value_2fc;
    dest->Value_2f0 = source->Value_2f0;
    dest->Value_2f4 = uVar4;
    dest->Value_2f8 = uVar5;
    dest->Value_2fc = uVar6;
    dest->Value_300 = source->Value_300;
    dest->Value_304 = source->Value_304;
    dest->Value_308 = source->Value_308;
    dest->Value_30c = source->Value_30c;
    dest->Value_310 = source->Value_310;
    dest->Value_314 = source->Value_314;
    dest->Value_318 = source->Value_318;
    dest->Value_31c = source->Value_31c;
    if (dest != source) Assign_String_TA(&dest->Text_320, source->Text_320.c_str(), source->Text_320.Size);
    dest->Value_340 = source->Value_340;
    if (dest != source) Assign_String_TA(&dest->Text_348, source->Text_348.c_str(), source->Text_348.Size);
    dest->Value_368 = source->Value_368;
    dest->Value_36c = source->Value_36c;
    dest->Value_370 = source->Value_370;
    dest->Value_374 = source->Value_374;
    dest->Value_378 = source->Value_378;
    dest->Value_37c = source->Value_37c;
    dest->Value_380 = source->Value_380;
    dest->Value_384 = source->Value_384;
    dest->Value_388 = source->Value_388;
    dest->Value_38c = source->Value_38c;
    dest->Value_390 = source->Value_390;
    dest->Value_394 = source->Value_394;
    dest->Value_398 = source->Value_398;
    dest->Value_39c = source->Value_39c;
    dest->Value_3a0 = source->Value_3a0;
    dest->Value_3a4 = source->Value_3a4;
    dest->Value_3a8 = source->Value_3a8;
    dest->Value_3ac = source->Value_3ac;
    dest->Value_3b0 = source->Value_3b0;
    dest->Value_3b4 = source->Value_3b4;
    dest->Value_3b8 = source->Value_3b8;
    dest->Value_3bc = source->Value_3bc;
    dest->Value_3c0 = source->Value_3c0;
    dest->Value_3c4 = source->Value_3c4;
    dest->Value_3c8 = source->Value_3c8;
    dest->Value_3cc = source->Value_3cc;
    dest->Value_3d0 = source->Value_3d0;
    dest->Value_3d4 = source->Value_3d4;
    if (dest != source) Assign_String_TA(&dest->Text_3d8, source->Text_3d8.c_str(), source->Text_3d8.Size);
    if (dest != source) Assign_String_TA(&dest->Text_3f8, source->Text_3f8.c_str(), source->Text_3f8.Size);
    if (dest != source) Assign_String_TA(&dest->Text_418, source->Text_418.c_str(), source->Text_418.Size);
    dest->Value_438 = source->Value_438;
    dest->Value_43c = source->Value_43c;
    dest->Value_440 = source->Value_440;
    dest->Value_444 = source->Value_444;
    dest->Value_448 = source->Value_448;
    dest->Value_44c = source->Value_44c;
    dest->Value_450 = source->Value_450;
    uVar4 = source->Value_458;
    uVar5 = source->Value_45c;
    uVar6 = source->Value_460;
    dest->Value_454 = source->Value_454;
    dest->Value_458 = uVar4;
    dest->Value_45c = uVar5;
    dest->Value_460 = uVar6;
    dest->Value_464 = source->Value_464;
    dest->Value_468 = source->Value_468;
    dest->Value_46c = source->Value_46c;
    dest->Value_470 = source->Value_470;
    dest->Value_474 = source->Value_474;
    dest->Value_478 = source->Value_478;
    dest->Value_47c = source->Value_47c;
    dest->Value_480 = source->Value_480;
    dest->Value_484 = source->Value_484;
    dest->Value_488 = source->Value_488;
    if (dest != source) Assign_String_TA(&dest->Text_490, source->Text_490.c_str(), source->Text_490.Size);
    dest->Value_4b0 = source->Value_4b0;
    dest->Value_4b8 = source->Value_4b8;
    dest->Value_4bc = source->Value_4bc;
    dest->Value_4c0 = source->Value_4c0;
    dest->Value_4c4 = source->Value_4c4;
    dest->Value_4c8 = source->Value_4c8;
    dest->Value_4cc = source->Value_4cc;
    dest->Value_4d0 = source->Value_4d0;
    dest->Value_4d4 = source->Value_4d4;
    dest->Value_4d8 = source->Value_4d8;
    dest->Value_4dc = source->Value_4dc;
    dest->Value_4e0 = source->Value_4e0;
    dest->Value_4e4 = source->Value_4e4;
    dest->Value_4e8 = source->Value_4e8;
    dest->Value_4ec = source->Value_4ec;
    dest->Value_4f0 = source->Value_4f0;
    dest->Value_4f4 = source->Value_4f4;
    dest->Value_4f8 = source->Value_4f8;
    dest->Value_4fc = source->Value_4fc;
    dest->Value_500 = source->Value_500;
    dest->Value_504 = source->Value_504;
    Assign_Type_List_ZS(dest->Values_508, source->Values_508);
    dest->Value_518 = source->Value_518;
    dest->Value_520 = source->Value_520;
    dest->Value_528 = source->Value_528;
    dest->Value_52c = source->Value_52c;
    dest->Value_530 = source->Value_530;
    dest->Value_534 = source->Value_534;
    dest->Value_538 = source->Value_538;
    dest->Value_53c = source->Value_53c;
    if (dest != source) Assign_String_TA(&dest->Text_540, source->Text_540.c_str(), source->Text_540.Size);
    if (dest != source) Assign_String_TA(&dest->Text_560, source->Text_560.c_str(), source->Text_560.Size);
    if (dest != source) Assign_String_TA(&dest->Text_580, source->Text_580.c_str(), source->Text_580.Size);
    dest->Value_5a0 = source->Value_5a0;
    dest->Value_5a4 = source->Value_5a4;
    dest->Value_5a8 = source->Value_5a8;
    dest->Value_5ac = source->Value_5ac;
    dest->Value_5b0 = source->Value_5b0;
    dest->Value_5b4 = source->Value_5b4;
    dest->Value_5b8 = source->Value_5b8;
    dest->Value_5bc = source->Value_5bc;
    dest->Value_5c0 = source->Value_5c0;
    dest->Value_5c4 = source->Value_5c4;
    dest->Value_5c8 = source->Value_5c8;
    dest->Value_5cc = source->Value_5cc;
    dest->Value_5d0 = source->Value_5d0;
    dest->Value_5d4 = source->Value_5d4;
    dest->Value_5d8 = source->Value_5d8;
    dest->Value_5dc = source->Value_5dc;
    dest->Value_5e0 = source->Value_5e0;
    dest->Value_5e4 = source->Value_5e4;
    dest->Value_5e8 = source->Value_5e8;
    if (dest != source) Assign_String_TA(&dest->Text_5f0, source->Text_5f0.c_str(), source->Text_5f0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_610, source->Text_610.c_str(), source->Text_610.Size);
    if (dest != source) Assign_String_Range_TZ(&dest->Records_630, source->Records_630.First, source->Records_630.Last);
    dest->Value_648 = source->Value_648;
    dest->Value_64c = source->Value_64c;
    dest->Value_650 = source->Value_650;
    dest->Value_654 = source->Value_654;
    dest->Value_658 = source->Value_658;
    dest->Value_65c = source->Value_65c;
    dest->Value_660 = source->Value_660;
    dest->Value_664 = source->Value_664;
    dest->Value_668 = source->Value_668;
    if (dest != source) Assign_String_TA(&dest->Text_670, source->Text_670.c_str(), source->Text_670.Size);
    if (dest != source) Assign_String_TA(&dest->Text_690, source->Text_690.c_str(), source->Text_690.Size);
    if (dest != source) Assign_String_TA(&dest->Text_6b0, source->Text_6b0.c_str(), source->Text_6b0.Size);
    Assign_Dynamic_Strings_UC(&dest->Strings_6d0, &source->Strings_6d0);
    Assign_Dynamic_Strings_UC(&dest->Strings_6e8, &source->Strings_6e8);
    Assign_Dynamic_Strings_UC(&dest->Strings_700, &source->Strings_700);
    Assign_Dynamic_Strings_UC(&dest->Strings_718, &source->Strings_718);
    Assign_Dynamic_Strings_UC(&dest->Strings_730, &source->Strings_730);
    assign_animation_bits(&dest->Bits_748, &source->Bits_748);
    assign_animation_bits(&dest->Bits_758, &source->Bits_758);
    assign_animation_bits(&dest->Bits_768, &source->Bits_768);
    assign_animation_bits(&dest->Bits_778, &source->Bits_778);
    assign_animation_bits(&dest->Bits_788, &source->Bits_788);
    dest->Value_798 = source->Value_798;
    dest->Value_79c = source->Value_79c;
    if (dest != source) Assign_String_TA(&dest->Text_7a0, source->Text_7a0.c_str(), source->Text_7a0.Size);
    dest->Value_7c0 = source->Value_7c0;
    dest->Value_7c8 = source->Value_7c8;
    dest->Value_7cc = source->Value_7cc;
    dest->Value_7d0 = source->Value_7d0;
    dest->Value_7d4 = source->Value_7d4;
    dest->Value_7d8 = source->Value_7d8;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_7e0, &source->Registered_Value_7e0);
    dest->Value_800 = source->Value_800;
    dest->Value_804 = source->Value_804;
    dest->Value_808 = source->Value_808;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_810, &source->Registered_Value_810);
    Assign_Named_Int_Vector_SR(&dest->Named_Integers_830, &source->Named_Integers_830);
    if (dest != source) Assign_String_TA(&dest->Text_848, source->Text_848.c_str(), source->Text_848.Size);
    dest->Value_868 = source->Value_868;
    dest->Value_86c = source->Value_86c;
    dest->Value_870 = source->Value_870;
    dest->Value_874 = source->Value_874;
    dest->Value_878 = source->Value_878;
    dest->Value_87c = source->Value_87c;
    dest->Value_880 = source->Value_880;
    dest->Value_884 = source->Value_884;
    dest->Value_888 = source->Value_888;
    dest->Value_88c = source->Value_88c;
    dest->Value_890 = source->Value_890;
    dest->Value_894 = source->Value_894;
    dest->Value_898 = source->Value_898;
    dest->Value_89c = source->Value_89c;
    dest->Value_8a0 = source->Value_8a0;
    Assign_Registered_Text_KL(&dest->Registered_Text_8a8, &source->Registered_Text_8a8);
    Assign_Registered_Text_KL(&dest->Registered_Text_8b8, &source->Registered_Text_8b8);
    Assign_Registered_Text_KL(&dest->Registered_Text_8c8, &source->Registered_Text_8c8);
    if (dest != source) Assign_String_TA(&dest->Text_8d8, source->Text_8d8.c_str(), source->Text_8d8.Size);
    if (dest != source) Assign_Wide_Text_TC(&dest->Wide_Text_8f8, source->Wide_Text_8f8.c_str(), source->Wide_Text_8f8.Size);
    uVar4 = source->Value_91c;
    uVar5 = source->Value_920;
    uVar6 = source->Value_924;
    dest->Value_918 = source->Value_918;
    dest->Value_91c = uVar4;
    dest->Value_920 = uVar5;
    dest->Value_924 = uVar6;
    dest->Value_928 = source->Value_928;
    dest->Value_92c = source->Value_92c;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_930, &source->Registered_Value_930);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_950, &source->Registered_Value_950);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_970, &source->Registered_Value_970);
    dest->Value_990 = source->Value_990;
    Assign_Type_Points_ZS(dest->Points_998, source->Points_998);
    dest->Value_9b0 = source->Value_9b0;
    if (dest != source) Assign_Owned_Records_TL(&dest->Records_9b8, source->Records_9b8.First, source->Records_9b8.Last);
    if (dest != source) Assign_Owned_Records_TL(&dest->Records_9d0, source->Records_9d0.First, source->Records_9d0.Last);
    Assign_Registered_Text_KL(&dest->Registered_Text_9e8, &source->Registered_Text_9e8);
    dest->Value_9f8 = source->Value_9f8;
    dest->Value_9fc = source->Value_9fc;
    dest->Value_a00 = source->Value_a00;
    dest->Value_a04 = source->Value_a04;
    dest->Value_a08 = source->Value_a08;
    dest->Value_a0c = source->Value_a0c;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_a10, &source->Registered_Value_a10);
    dest->Value_a30 = source->Value_a30;
    if (dest != source) Assign_String_TA(&dest->Text_a38, source->Text_a38.c_str(), source->Text_a38.Size);
    Assign_Registered_Text_KL(&dest->Registered_Text_a58, &source->Registered_Text_a58);
    Assign_Registered_Text_KL(&dest->Registered_Text_a68, &source->Registered_Text_a68);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_a78, &source->Registered_Value_a78);
    dest->Value_a98 = source->Value_a98;
    if (dest != source) Assign_String_Range_TZ(&dest->Records_aa0, source->Records_aa0.First, source->Records_aa0.Last);
    Assign_Dword_Vector_FX(&dest->Pointers_ab8, &source->Pointers_ab8);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_ad0, source->Registered_Records_ad0.First, source->Registered_Records_ad0.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_ae8, source->Registered_Records_ae8.First, source->Registered_Records_ae8.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b00, source->Registered_Records_b00.First, source->Registered_Records_b00.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b18, source->Registered_Records_b18.First, source->Registered_Records_b18.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b30, source->Registered_Records_b30.First, source->Registered_Records_b30.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b48, source->Registered_Records_b48.First, source->Registered_Records_b48.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b60, source->Registered_Records_b60.First, source->Registered_Records_b60.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b78, source->Registered_Records_b78.First, source->Registered_Records_b78.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_b90, source->Registered_Records_b90.First, source->Registered_Records_b90.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_ba8, source->Registered_Records_ba8.First, source->Registered_Records_ba8.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_bc0, source->Registered_Records_bc0.First, source->Registered_Records_bc0.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Registered_Records_bd8, source->Registered_Records_bd8.First, source->Registered_Records_bd8.Last);
    dest->Value_bf0 = source->Value_bf0;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_bf8, &source->Registered_Value_bf8);
    dest->Value_c18 = source->Value_c18;
    dest->Value_c1c = source->Value_c1c;
    dest->Value_c20 = source->Value_c20;
    Assign_Registered_Text_KL(&dest->Registered_Text_c28, &source->Registered_Text_c28);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_c38, &source->Registered_Value_c38);
    if (dest != source) Assign_String_TA(&dest->Text_c58, source->Text_c58.c_str(), source->Text_c58.Size);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_c78, &source->Registered_Value_c78);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_c98, &source->Registered_Value_c98);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_cb8, &source->Registered_Value_cb8);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_cd8, &source->Registered_Value_cd8);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_cf8, &source->Registered_Value_cf8);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_d18, &source->Registered_Value_d18);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_d38, &source->Registered_Value_d38);
    Assign_NameRef_Hash_List_LS(&dest->Name_Hash_List_d58, &source->Name_Hash_List_d58);
    dest->Value_d98 = source->Value_d98;
    dest->Value_d9c = source->Value_d9c;
    Assign_Registered_Text_KL(&dest->Registered_Text_da0, &source->Registered_Text_da0);
    Assign_Registered_Text_KL(&dest->Registered_Text_db0, &source->Registered_Text_db0);
    dest->Value_dc0 = source->Value_dc0;
    dest->Value_dc4 = source->Value_dc4;
    dest->Value_dc8 = source->Value_dc8;
    dest->Value_dcc = source->Value_dcc;
    dest->Value_dd0 = source->Value_dd0;
    dest->Value_dd4 = source->Value_dd4;
    dest->Value_dd8 = source->Value_dd8;
    dest->Value_ddc = source->Value_ddc;
    dest->Value_de0 = source->Value_de0;
    dest->Value_de4 = source->Value_de4;
    dest->Value_de8 = source->Value_de8;
    dest->Value_dec = source->Value_dec;
    dest->Value_df0 = source->Value_df0;
    dest->Value_df4 = source->Value_df4;
    dest->Value_df8 = source->Value_df8;
    dest->Value_dfc = source->Value_dfc;
    if (dest != source) Assign_String_Range_TZ(&dest->Records_e00, source->Records_e00.First, source->Records_e00.Last);
    Assign_Dynamic_Strings_UC(&dest->Strings_e18, &source->Strings_e18);
    if (dest != source) {
        foundation::free_dynamic_vector_storage(&dest->Dynamic_Values_e30);
        dest->Dynamic_Values_e30.VectorMax = source->Dynamic_Values_e30.VectorMax;
        dest->Dynamic_Values_e30.IsAllocated = source->Dynamic_Values_e30.IsAllocated;
        const auto capacity = dest->Dynamic_Values_e30.VectorMax;
        if (capacity) {
            Resize_Pointer_Vector_BV(&dest->Dynamic_Values_e30, capacity, 0, 1);
            for (std::int32_t j = 0; j < source->Dynamic_Values_e30.ActiveCount; ++j) {
                dest->Dynamic_Values_e30.Vector[j] = source->Dynamic_Values_e30.Vector[j];
                }
            dest->Dynamic_Values_e30.ActiveCount = source->Dynamic_Values_e30.ActiveCount;
        }
    }
    Assign_Dynamic_Strings_UC(&dest->Strings_e48, &source->Strings_e48);
    Assign_Dword_Vector_BT(&dest->Integers_e60, &source->Integers_e60);
    Assign_Dynamic_Strings_UC(&dest->Strings_e78, &source->Strings_e78);
    if (dest != source) {
        foundation::free_dynamic_vector_storage(&dest->Dynamic_Values_e90);
        dest->Dynamic_Values_e90.VectorMax = source->Dynamic_Values_e90.VectorMax;
        dest->Dynamic_Values_e90.IsAllocated = source->Dynamic_Values_e90.IsAllocated;
        const auto capacity = dest->Dynamic_Values_e90.VectorMax;
        if (capacity) {
            foundation::set_dword_vector_capacity(&dest->Dynamic_Values_e90, capacity, 0, 1);
            for (std::int32_t j = 0; j < source->Dynamic_Values_e90.ActiveCount; ++j) {
                dest->Dynamic_Values_e90.Vector[j] = source->Dynamic_Values_e90.Vector[j];
                }
            dest->Dynamic_Values_e90.ActiveCount = source->Dynamic_Values_e90.ActiveCount;
        }
    }
    Assign_Dword_Vector_FX(&dest->Pointers_ea8, &source->Pointers_ea8);
    Assign_Dword_Vector_BT(&dest->Integers_ec0, &source->Integers_ec0);
    if (dest != source) Assign_String_Range_TZ(&dest->Records_ed8, source->Records_ed8.First, source->Records_ed8.Last);
    if (dest != source) {
        const auto count = static_cast<std::uint64_t>(source->Numbers_ef0.Last - source->Numbers_ef0.First);
        if (static_cast<std::uint64_t>(dest->Numbers_ef0.End - dest->Numbers_ef0.First) < count) Reset_Qword_Capacity_SW(&dest->Numbers_ef0, count);
        std::memmove(dest->Numbers_ef0.First, source->Numbers_ef0.First, count * sizeof(std::uint64_t));
        dest->Numbers_ef0.Last = dest->Numbers_ef0.First + count;
    }
    dest->Value_f08 = source->Value_f08;
    dest->Value_f0c = source->Value_f0c;
    dest->Value_f10 = source->Value_f10;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_f18, &source->Registered_Value_f18);
    if (dest != source) {
        const auto count = static_cast<std::uint64_t>(source->Numbers_f38.Last - source->Numbers_f38.First);
        if (static_cast<std::uint64_t>(dest->Numbers_f38.End - dest->Numbers_f38.First) < count) Discard_And_Grow_Dwords_ST(&dest->Numbers_f38, count);
        std::memmove(dest->Numbers_f38.First, source->Numbers_f38.First, count * sizeof(std::uint32_t));
        dest->Numbers_f38.Last = dest->Numbers_f38.First + count;
    }
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_f50, &source->Registered_Value_f50);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_f70, &source->Registered_Value_f70);
    audio::Assign_SFX_Reference(&dest->Reference_f90, &source->Reference_f90);
    audio::Assign_SFX_Reference(&dest->Reference_fa0, &source->Reference_fa0);
    audio::Assign_SFX_Reference(&dest->Reference_fb0, &source->Reference_fb0);
    audio::Assign_SFX_Reference(&dest->Reference_fc0, &source->Reference_fc0);
    audio::Assign_SFX_Reference(&dest->Reference_fd0, &source->Reference_fd0);
    audio::Assign_SFX_Reference(&dest->Reference_fe0, &source->Reference_fe0);
    audio::Assign_SFX_Reference(&dest->Reference_ff0, &source->Reference_ff0);
    audio::Assign_SFX_Reference(&dest->Reference_1000, &source->Reference_1000);
    audio::Assign_SFX_Reference(&dest->Reference_1010, &source->Reference_1010);
    audio::Assign_SFX_Reference(&dest->Reference_1020, &source->Reference_1020);
    audio::Assign_SFX_Reference(&dest->Reference_1030, &source->Reference_1030);
    audio::Assign_SFX_Reference(&dest->Reference_1040, &source->Reference_1040);
    audio::Assign_SFX_Reference(&dest->Reference_1050, &source->Reference_1050);
    audio::Assign_SFX_Reference(&dest->Reference_1060, &source->Reference_1060);
    audio::Assign_SFX_Reference(&dest->Reference_1070, &source->Reference_1070);
    audio::Assign_SFX_Reference(&dest->Entries_1080, &source->Entries_1080);
    audio::Assign_SFX_Reference(&dest->Entries_1090, &source->Entries_1090);
    audio::Assign_SFX_Reference(&dest->Entries_10a0, &source->Entries_10a0);
    audio::Assign_SFX_Reference(&dest->Entries_10b0, &source->Entries_10b0);
    audio::Assign_SFX_Reference(&dest->Entries_10c0, &source->Entries_10c0);
    audio::Assign_SFX_Reference(&dest->Entries_10d0, &source->Entries_10d0);
    audio::Assign_SFX_Reference(&dest->Entries_10e0, &source->Entries_10e0);
    audio::Assign_SFX_Reference(&dest->Entries_10f0, &source->Entries_10f0);
    audio::Assign_SFX_Reference(&dest->Entries_1100, &source->Entries_1100);
    audio::Assign_SFX_Reference(&dest->Entries_1110, &source->Entries_1110);
    audio::Assign_SFX_Reference(&dest->Entries_1120, &source->Entries_1120);
    audio::Assign_SFX_Reference(&dest->Entries_1130, &source->Entries_1130);
    audio::Assign_SFX_Reference(&dest->Entries_1140, &source->Entries_1140);
    audio::Assign_SFX_Reference(&dest->Entries_1150, &source->Entries_1150);
    audio::Assign_SFX_Reference(&dest->Entries_1160, &source->Entries_1160);
    audio::Assign_SFX_Reference(&dest->Entries_1170, &source->Entries_1170);
    audio::Assign_SFX_Reference(&dest->Entries_1180, &source->Entries_1180);
    audio::Assign_SFX_Reference(&dest->Entries_1190, &source->Entries_1190);
    audio::Assign_SFX_Reference(&dest->Entries_11a0, &source->Entries_11a0);
    audio::Assign_SFX_Reference(&dest->Entries_11b0, &source->Entries_11b0);
    audio::Assign_SFX_Reference(&dest->Entries_11c0, &source->Entries_11c0);
    audio::Assign_SFX_Reference(&dest->Entries_11d0, &source->Entries_11d0);
    audio::Assign_SFX_Reference(&dest->Entries_11e0, &source->Entries_11e0);
    audio::Assign_SFX_Reference(&dest->Entries_11f0, &source->Entries_11f0);
    audio::Assign_SFX_Reference(&dest->Entries_1200, &source->Entries_1200);
    audio::Assign_SFX_Reference(&dest->Entries_1210, &source->Entries_1210);
    audio::Assign_SFX_Reference(&dest->Reference_1220, &source->Reference_1220);
    audio::Assign_SFX_Reference(&dest->Reference_1230, &source->Reference_1230);
    audio::Assign_SFX_Reference(&dest->Reference_1240, &source->Reference_1240);
    audio::Assign_SFX_Reference(&dest->Reference_1250, &source->Reference_1250);
    audio::Assign_SFX_Reference(&dest->Reference_1260, &source->Reference_1260);
    audio::Assign_SFX_Reference(&dest->Reference_1270, &source->Reference_1270);
    audio::Assign_SFX_Reference(&dest->Reference_1280, &source->Reference_1280);
    audio::Assign_SFX_Reference(&dest->Reference_1290, &source->Reference_1290);
    audio::Assign_SFX_Reference(&dest->Reference_12a0, &source->Reference_12a0);
    audio::Assign_SFX_Reference(&dest->Reference_12b0, &source->Reference_12b0);
    audio::Assign_SFX_Reference(&dest->Reference_12c0, &source->Reference_12c0);
    audio::Assign_SFX_Reference(&dest->Reference_12d0, &source->Reference_12d0);
    audio::Assign_SFX_Reference(&dest->Reference_12e0, &source->Reference_12e0);
    audio::Assign_SFX_Reference(&dest->Reference_12f0, &source->Reference_12f0);
    audio::Assign_SFX_Reference(&dest->Reference_1300, &source->Reference_1300);
    audio::Assign_SFX_Reference(&dest->Reference_1310, &source->Reference_1310);
    audio::Assign_SFX_Reference(&dest->Reference_1320, &source->Reference_1320);
    audio::Assign_SFX_Reference(&dest->Reference_1330, &source->Reference_1330);
    audio::Assign_SFX_Reference(&dest->Reference_1340, &source->Reference_1340);
    audio::Assign_SFX_Reference(&dest->Reference_1350, &source->Reference_1350);
    audio::Assign_SFX_Reference(&dest->Reference_1360, &source->Reference_1360);
    audio::Assign_SFX_Reference(&dest->Reference_1370, &source->Reference_1370);
    audio::Assign_SFX_Reference(&dest->Reference_1380, &source->Reference_1380);
    audio::Assign_SFX_Reference(&dest->Reference_1390, &source->Reference_1390);
    audio::Assign_SFX_Reference(&dest->Reference_13a0, &source->Reference_13a0);
    audio::Assign_SFX_Reference(&dest->Reference_13b0, &source->Reference_13b0);
    audio::Assign_SFX_Reference(&dest->Reference_13c0, &source->Reference_13c0);
    audio::Assign_SFX_Reference(&dest->Reference_13d0, &source->Reference_13d0);
    audio::Assign_SFX_Reference(&dest->Reference_13e0, &source->Reference_13e0);
    audio::Assign_SFX_Reference(&dest->Reference_13f0, &source->Reference_13f0);
    audio::Assign_SFX_Reference(&dest->Reference_1400, &source->Reference_1400);
    audio::Assign_SFX_Reference(&dest->Reference_1410, &source->Reference_1410);
    audio::Assign_SFX_Reference(&dest->Reference_1420, &source->Reference_1420);
    audio::Assign_SFX_Reference(&dest->Reference_1430, &source->Reference_1430);
    audio::Assign_SFX_Reference(&dest->Reference_1440, &source->Reference_1440);
    audio::Assign_SFX_Reference(&dest->Reference_1450, &source->Reference_1450);
    audio::Assign_SFX_Reference(&dest->Reference_1460, &source->Reference_1460);
    audio::Assign_SFX_Reference(&dest->Reference_1470, &source->Reference_1470);
    audio::Assign_SFX_Reference(&dest->Reference_1480, &source->Reference_1480);
    audio::Assign_SFX_Reference(&dest->Reference_1490, &source->Reference_1490);
    audio::Assign_SFX_Reference(&dest->Reference_14a0, &source->Reference_14a0);
    audio::Assign_SFX_Reference(&dest->Reference_14b0, &source->Reference_14b0);
    audio::Assign_SFX_Reference(&dest->Reference_14c0, &source->Reference_14c0);
    audio::Assign_SFX_Reference(&dest->Reference_14d0, &source->Reference_14d0);
    audio::Assign_SFX_Reference(&dest->Reference_14e0, &source->Reference_14e0);
    audio::Assign_SFX_Reference(&dest->Reference_14f0, &source->Reference_14f0);
    audio::Assign_SFX_Reference(&dest->Reference_1500, &source->Reference_1500);
    audio::Assign_SFX_Reference(&dest->Reference_1510, &source->Reference_1510);
    audio::Assign_SFX_Reference(&dest->Reference_1520, &source->Reference_1520);
    dest->Value_1530 = source->Value_1530;
    dest->Value_1534 = source->Value_1534;
    Assign_Type_Text_Pairs_ZS(dest->Text_Pairs_1538, source->Text_Pairs_1538);
    Assign_Named_Entry_EY(&dest->Named_Value_1550, &source->Named_Value_1550);
    Assign_Named_Entry_EY(&dest->Named_Value_1578, &source->Named_Value_1578);
    Assign_Named_Entry_EY(&dest->Named_Value_15a0, &source->Named_Value_15a0);
    if (dest != source) Assign_String_TA(&dest->Text_15c8, source->Text_15c8.c_str(), source->Text_15c8.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_15e8, &source->Named_Value_15e8);
    if (dest != source) Assign_Owned40_Range_TG(&dest->Records_1610, source->Records_1610.First, source->Records_1610.Last);
    dest->Value_1628 = source->Value_1628;
    dest->Value_162c = source->Value_162c;
    dest->Value_1630 = source->Value_1630;
    dest->Value_1634 = source->Value_1634;
    dest->Value_1638 = source->Value_1638;
    dest->Value_163c = source->Value_163c;
    dest->Value_1640 = source->Value_1640;
    dest->Value_1648 = source->Value_1648;
    dest->Value_1650 = source->Value_1650;
    dest->Value_1658 = source->Value_1658;
    dest->Value_1660 = source->Value_1660;
    dest->Value_1664 = source->Value_1664;
    dest->Value_1668 = source->Value_1668;
    dest->Value_166c = source->Value_166c;
    dest->Value_1670 = source->Value_1670;
    dest->Value_1674 = source->Value_1674;
    dest->Value_1678 = source->Value_1678;
    dest->Value_167c = source->Value_167c;
    dest->Value_1680 = source->Value_1680;
    dest->Value_1684 = source->Value_1684;
    dest->Value_1688 = source->Value_1688;
    dest->Value_168c = source->Value_168c;
    dest->Value_1690 = source->Value_1690;
    dest->Value_1694 = source->Value_1694;
    dest->Value_1698 = source->Value_1698;
    dest->Value_169c = source->Value_169c;
    dest->Value_16a0 = source->Value_16a0;
    dest->Value_16a4 = source->Value_16a4;
    dest->Value_16a8 = source->Value_16a8;
    dest->Value_16ac = source->Value_16ac;
    dest->Value_16b0 = source->Value_16b0;
    dest->Value_16b4 = source->Value_16b4;
    dest->Value_16b8 = source->Value_16b8;
    dest->Value_16bc = source->Value_16bc;
    dest->Value_16c0 = source->Value_16c0;
    dest->Value_16c4 = source->Value_16c4;
    dest->Value_16c8 = source->Value_16c8;
    dest->Value_16cc = source->Value_16cc;
    dest->Value_16d0 = source->Value_16d0;
    dest->Value_16d4 = source->Value_16d4;
    dest->Value_16d8 = source->Value_16d8;
    dest->Value_16dc = source->Value_16dc;
    dest->Value_16e0 = source->Value_16e0;
    dest->Value_16e4 = source->Value_16e4;
    dest->Value_16e8 = source->Value_16e8;
    dest->Value_16ec = source->Value_16ec;
    dest->Value_16f0 = source->Value_16f0;
    if (dest != source) Assign_String_TA(&dest->Text_16f8, source->Text_16f8.c_str(), source->Text_16f8.Size);
    dest->Value_1718 = source->Value_1718;
    dest->Value_171c = source->Value_171c;
    dest->Value_1720 = source->Value_1720;
    dest->Value_1724 = source->Value_1724;
    if (dest != source) Assign_String_TA(&dest->Text_1728, source->Text_1728.c_str(), source->Text_1728.Size);
    dest->Value_1748 = source->Value_1748;
    dest->Value_174c = source->Value_174c;
    dest->Value_1750 = source->Value_1750;
    dest->Value_1754 = source->Value_1754;
    if (dest != source) Assign_String_TA(&dest->Text_1758, source->Text_1758.c_str(), source->Text_1758.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1778, source->Text_1778.c_str(), source->Text_1778.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1798, source->Text_1798.c_str(), source->Text_1798.Size);
    dest->Value_17b8 = source->Value_17b8;
    dest->Value_17bc = source->Value_17bc;
    dest->Value_17c0 = source->Value_17c0;
    dest->Value_17c4 = source->Value_17c4;
    dest->Value_17c8 = source->Value_17c8;
    dest->Value_17cc = source->Value_17cc;
    if (dest != source) Assign_String_TA(&dest->Text_17d0, source->Text_17d0.c_str(), source->Text_17d0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_17f0, source->Text_17f0.c_str(), source->Text_17f0.Size);
    dest->Value_1810 = source->Value_1810;
    dest->Value_1814 = source->Value_1814;
    dest->Value_1818 = source->Value_1818;
    if (dest != source) Assign_String_TA(&dest->Text_1820, source->Text_1820.c_str(), source->Text_1820.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1840, source->Text_1840.c_str(), source->Text_1840.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1860, source->Text_1860.c_str(), source->Text_1860.Size);
    Assign_Dynamic_Strings_UC(&dest->Strings_1880, &source->Strings_1880);
    Assign_Dynamic_Strings_UC(&dest->Strings_1898, &source->Strings_1898);
    if (dest != source) Assign_String_TA(&dest->Text_18b0, source->Text_18b0.c_str(), source->Text_18b0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_18d0, source->Text_18d0.c_str(), source->Text_18d0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_18f0, source->Text_18f0.c_str(), source->Text_18f0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1910, source->Text_1910.c_str(), source->Text_1910.Size);
    dest->Value_1930 = source->Value_1930;
    Assign_Dynamic_Strings_UC(&dest->Strings_1938, &source->Strings_1938);
    Assign_Dynamic_Strings_UC(&dest->Strings_1950, &source->Strings_1950);
    if (dest != source) Assign_String_TA(&dest->Text_1968, source->Text_1968.c_str(), source->Text_1968.Size);
    dest->Value_1988 = source->Value_1988;
    if (dest != source) Assign_String_TA(&dest->Text_1990, source->Text_1990.c_str(), source->Text_1990.Size);
    if (dest != source) Assign_String_TA(&dest->Text_19b0, source->Text_19b0.c_str(), source->Text_19b0.Size);
    Assign_Dynamic_Strings_UC(&dest->Strings_19d0, &source->Strings_19d0);
    Assign_Dynamic_Strings_UC(&dest->Strings_19e8, &source->Strings_19e8);
    dest->Value_1a00 = source->Value_1a00;
    Assign_Dword_Vector_BT(&dest->Integers_1a08, &source->Integers_1a08);
    dest->Value_1a20 = source->Value_1a20;
    dest->Value_1a24 = source->Value_1a24;
    Assign_Registered_Text_KL(&dest->Registered_Text_1a28, &source->Registered_Text_1a28);
    Assign_Registered_Text_KL(&dest->Registered_Text_1a38, &source->Registered_Text_1a38);
    Assign_Registered_Text_KL(&dest->Registered_Text_1a48, &source->Registered_Text_1a48);
    Assign_Registered_Text_KL(&dest->Registered_Text_1a58, &source->Registered_Text_1a58);
    Assign_Registered_Text_KL(&dest->Registered_Text_1a68, &source->Registered_Text_1a68);
    Assign_Registered_Text_KL(&dest->Registered_Text_1a78, &source->Registered_Text_1a78);
    dest->Value_1a88 = source->Value_1a88;
    dest->Value_1a8c = source->Value_1a8c;
    dest->Value_1a90 = source->Value_1a90;
    Assign_Type_Secondary_ZS(dest->Secondary_References_1a98, source->Secondary_References_1a98);
    Assign_Type_Secondary_ZS(dest->Secondary_References_1ab0, source->Secondary_References_1ab0);
    Assign_Registered_Text_KL(&dest->Registered_Text_1ac8, &source->Registered_Text_1ac8);
    if (dest != source) Assign_String_TA(&dest->Text_1ad8, source->Text_1ad8.c_str(), source->Text_1ad8.Size);
    Assign_Lua_Reference_OP(&dest->Lua_Reference_1af8, &source->Lua_Reference_1af8);
    dest->Value_1b00 = source->Value_1b00;
    dest->Value_1b04 = source->Value_1b04;
    dest->Value_1b08 = source->Value_1b08;
    dest->Value_1b0c = source->Value_1b0c;
    dest->Value_1b10 = source->Value_1b10;
    dest->Value_1b14 = source->Value_1b14;
    if (dest != source) Assign_String_TA(&dest->Text_1b18, source->Text_1b18.c_str(), source->Text_1b18.Size);
    dest->Value_1b38 = source->Value_1b38;
    dest->Value_1b3c = source->Value_1b3c;
    dest->Value_1b40 = source->Value_1b40;
    Assign_Registered_Text_KL(&dest->Registered_Text_1b48, &source->Registered_Text_1b48);
    Assign_Registered_Text_KL(&dest->Registered_Text_1b58, &source->Registered_Text_1b58);
    dest->Value_1b68 = source->Value_1b68;
    dest->Value_1b6c = source->Value_1b6c;
    dest->Value_1b70 = source->Value_1b70;
    dest->Value_1b74 = source->Value_1b74;
    dest->Value_1b78 = source->Value_1b78;
    dest->Value_1b7c = source->Value_1b7c;
    dest->Value_1b80 = source->Value_1b80;
    dest->Value_1b84 = source->Value_1b84;
    dest->Value_1b88 = source->Value_1b88;
    dest->Value_1b8c = source->Value_1b8c;
    dest->Value_1b90 = source->Value_1b90;
    dest->Value_1b94 = source->Value_1b94;
    Assign_Registered_Text_KL(&dest->Registered_Text_1b98, &source->Registered_Text_1b98);
    if (dest != source) Assign_String_TA(&dest->Text_1ba8, source->Text_1ba8.c_str(), source->Text_1ba8.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1bc8, source->Text_1bc8.c_str(), source->Text_1bc8.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1be8, source->Text_1be8.c_str(), source->Text_1be8.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1c08, source->Text_1c08.c_str(), source->Text_1c08.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1c28, source->Text_1c28.c_str(), source->Text_1c28.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1c48, source->Text_1c48.c_str(), source->Text_1c48.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1c68, source->Text_1c68.c_str(), source->Text_1c68.Size);
    Assign_Pointer_Vector_BP(&dest->Object_Pointers_1c88, &source->Object_Pointers_1c88);
    Assign_Pointer_Vector_BP(&dest->Entries_1ca0, &source->Entries_1ca0);
    Assign_Pointer_Vector_BP(&dest->Entries_1cb8, &source->Entries_1cb8);
    Assign_Pointer_Vector_BP(&dest->Entries_1cd0, &source->Entries_1cd0);
    Assign_Pointer_Vector_BP(&dest->Entries_1ce8, &source->Entries_1ce8);
    Assign_Pointer_Vector_BP(&dest->Entries_1d00, &source->Entries_1d00);
    Assign_Pointer_Vector_BP(&dest->Entries_1d18, &source->Entries_1d18);
    if (dest != source) Assign_Owned24_Range_TI(&dest->Records_1d30, source->Records_1d30.First, source->Records_1d30.Last);
    dest->Value_1d48 = source->Value_1d48;
    dest->Value_1d4c = source->Value_1d4c;
    dest->Value_1d50 = source->Value_1d50;
    dest->Value_1d54 = source->Value_1d54;
    dest->Value_1d58 = source->Value_1d58;
    dest->Value_1d5c = source->Value_1d5c;
    dest->Value_1d60 = source->Value_1d60;
    dest->Value_1d64 = source->Value_1d64;
    dest->Value_1d68 = source->Value_1d68;
    dest->Value_1d6c = source->Value_1d6c;
    dest->Value_1d70 = source->Value_1d70;
    dest->Value_1d74 = source->Value_1d74;
    if (dest != source) Assign_String_TA(&dest->Text_1d78, source->Text_1d78.c_str(), source->Text_1d78.Size);
    if (dest != source) Assign_String_TA(&dest->Text_1d98, source->Text_1d98.c_str(), source->Text_1d98.Size);
    dest->Value_1db8 = source->Value_1db8;
    if (dest != source) Assign_String_TA(&dest->Text_1dc0, source->Text_1dc0.c_str(), source->Text_1dc0.Size);
    dest->Value_1de0 = source->Value_1de0;
    dest->Value_1de4 = source->Value_1de4;
    dest->Value_1de8 = source->Value_1de8;
    dest->Value_1df0 = source->Value_1df0;
    dest->Value_1df8 = source->Value_1df8;
    dest->Value_1dfc = source->Value_1dfc;
    if (dest != source) Assign_String_TA(&dest->Text_1e00, source->Text_1e00.c_str(), source->Text_1e00.Size);
    dest->Value_1e20 = source->Value_1e20;
    dest->Value_1e24 = source->Value_1e24;
    Assign_Registered_Text_KL(&dest->Registered_Text_1e28, &source->Registered_Text_1e28);
    dest->Value_1e38 = source->Value_1e38;
    dest->Value_1e3c = source->Value_1e3c;
    dest->Value_1e40 = source->Value_1e40;
    dest->Value_1e44 = source->Value_1e44;
    dest->Value_1e48 = source->Value_1e48;
    Assign_Registered_Text_KL(&dest->Registered_Text_1e50, &source->Registered_Text_1e50);
    Assign_Registered_Text_KL(&dest->Registered_Text_1e60, &source->Registered_Text_1e60);
    Assign_Registered_Text_KL(&dest->Registered_Text_1e70, &source->Registered_Text_1e70);
    dest->Value_1e80 = source->Value_1e80;
    dest->Value_1e84 = source->Value_1e84;
    dest->Value_1e88 = source->Value_1e88;
    dest->Value_1e8c = source->Value_1e8c;
    dest->Value_1e90 = source->Value_1e90;
    Assign_Registered_Text_KL(&dest->Registered_Text_1e98, &source->Registered_Text_1e98);
    dest->Value_1ea8 = source->Value_1ea8;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_1eb0, &source->Registered_Value_1eb0);
    dest->Value_1ed0 = source->Value_1ed0;
    Assign_Registered_Text_KL(&dest->Registered_Text_1ed8, &source->Registered_Text_1ed8);
    dest->Value_1ee8 = source->Value_1ee8;
    dest->Value_1ef0 = source->Value_1ef0;
    dest->Value_1ef4 = source->Value_1ef4;
    Assign_Registered_Text_KL(&dest->Registered_Text_1ef8, &source->Registered_Text_1ef8);
    dest->Value_1f08 = source->Value_1f08;
    dest->Value_1f10 = source->Value_1f10;
    Assign_Registered_Text_KL(&dest->Registered_Text_1f18, &source->Registered_Text_1f18);
    dest->Value_1f28 = source->Value_1f28;
    dest->Value_1f30 = source->Value_1f30;
    dest->Value_1f34 = source->Value_1f34;
    dest->Value_1f38 = source->Value_1f38;
    Assign_Registered_Text_KL(&dest->Registered_Text_1f40, &source->Registered_Text_1f40);
    dest->Value_1f50 = source->Value_1f50;
    dest->Value_1f58 = source->Value_1f58;
    dest->Value_1f5c = source->Value_1f5c;
    dest->Value_1f60 = source->Value_1f60;
    dest->Value_1f64 = source->Value_1f64;
    Assign_Registered_Text_KL(&dest->Registered_Text_1f68, &source->Registered_Text_1f68);
    dest->Value_1f78 = source->Value_1f78;
    Assign_Registered_Text_KL(&dest->Registered_Text_1f80, &source->Registered_Text_1f80);
    dest->Value_1f90 = source->Value_1f90;
    dest->Value_1f94 = source->Value_1f94;
    dest->Value_1f98 = source->Value_1f98;
    dest->Value_1f9c = source->Value_1f9c;
    Assign_Registered_Text_KL(&dest->Registered_Text_1fa0, &source->Registered_Text_1fa0);
    dest->Value_1fb0 = source->Value_1fb0;
    dest->Value_1fb4 = source->Value_1fb4;
    dest->Value_1fb8 = source->Value_1fb8;
    dest->Value_1fbc = source->Value_1fbc;
    dest->Value_1fc0 = source->Value_1fc0;
    dest->Value_1fc4 = source->Value_1fc4;
    if (dest != source) Assign_String_TA(&dest->Text_1fc8, source->Text_1fc8.c_str(), source->Text_1fc8.Size);
    dest->Value_1fe8 = source->Value_1fe8;
    dest->Value_1fec = source->Value_1fec;
    dest->Value_1ff0 = source->Value_1ff0;
    dest->Value_1ff4 = source->Value_1ff4;
    dest->Value_1ff8 = source->Value_1ff8;
    Assign_Registered_Text_KL(&dest->Registered_Text_2000, &source->Registered_Text_2000);
    Assign_Registered_Text_KL(&dest->Registered_Text_2010, &source->Registered_Text_2010);
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_2020, &source->Registered_Value_2020);
    dest->Value_2040 = source->Value_2040;
    dest->Value_2044 = source->Value_2044;
    dest->Value_2048 = source->Value_2048;
    dest->Value_204c = source->Value_204c;
    dest->Value_2050 = source->Value_2050;
    if (dest != source) Assign_String_TA(&dest->Text_2058, source->Text_2058.c_str(), source->Text_2058.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2078, source->Text_2078.c_str(), source->Text_2078.Size);
    Assign_Named_Int_Vector_SR(&dest->Named_Integers_2098, &source->Named_Integers_2098);
    if (dest != source) Assign_Owned24_Range_TI(&dest->Records_20b0, source->Records_20b0.First, source->Records_20b0.Last);
    if (dest != source) Assign_Registered_Records_TN(&dest->Records_20c8, source->Records_20c8.First, source->Records_20c8.Last);
    dest->Value_20e0 = source->Value_20e0;
    dest->Value_20e4 = source->Value_20e4;
    dest->Value_20e8 = source->Value_20e8;
    dest->Value_20ec = source->Value_20ec;
    dest->Value_20f0 = source->Value_20f0;
    dest->Value_20f4 = source->Value_20f4;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_20f8, &source->Registered_Value_20f8);
    dest->Value_2118 = source->Value_2118;
    dest->Value_211c = source->Value_211c;
    dest->Value_2120 = source->Value_2120;
    dest->Value_2124 = source->Value_2124;
    dest->Value_2128 = source->Value_2128;
    dest->Value_212c = source->Value_212c;
    dest->Value_2130 = source->Value_2130;
    dest->Value_2134 = source->Value_2134;
    dest->Value_2138 = source->Value_2138;
    dest->Value_213c = source->Value_213c;
    dest->Value_2140 = source->Value_2140;
    dest->Value_2144 = source->Value_2144;
    dest->Value_2148 = source->Value_2148;
    dest->Value_214c = source->Value_214c;
    audio::Assign_SFX_Reference(&dest->Reference_2150, &source->Reference_2150);
    audio::Assign_SFX_Reference(&dest->Reference_2160, &source->Reference_2160);
    audio::Assign_SFX_Reference(&dest->Reference_2170, &source->Reference_2170);
    Assign_Named_Entry_EY(&dest->Named_Value_2180, &source->Named_Value_2180);
    dest->Value_21a8 = source->Value_21a8;
    dest->Value_21ac = source->Value_21ac;
    dest->Value_21b0 = source->Value_21b0;
    if (dest != source) Assign_String_Range_TZ(&dest->Records_21b8, source->Records_21b8.First, source->Records_21b8.Last);
    dest->Value_21d0 = source->Value_21d0;
    dest->Value_21d4 = source->Value_21d4;
    dest->Value_21d8 = source->Value_21d8;
    dest->Value_21dc = source->Value_21dc;
    dest->Value_21e0 = source->Value_21e0;
    dest->Value_21e4 = source->Value_21e4;
    dest->Value_21e8 = source->Value_21e8;
    dest->Value_21ec = source->Value_21ec;
    dest->Value_21f0 = source->Value_21f0;
    dest->Value_21f4 = source->Value_21f4;
    Assign_Registered_Text_KL(&dest->Registered_Text_21f8, &source->Registered_Text_21f8);
    dest->Value_2208 = source->Value_2208;
    dest->Value_220c = source->Value_220c;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_2210, &source->Registered_Value_2210);
    if (dest != source) Assign_String_TA(&dest->Text_2230, source->Text_2230.c_str(), source->Text_2230.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2250, source->Text_2250.c_str(), source->Text_2250.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2270, source->Text_2270.c_str(), source->Text_2270.Size);
    dest->Value_2290 = source->Value_2290;
    dest->Value_2294 = source->Value_2294;
    if (dest != source) Assign_String_TA(&dest->Text_2298, source->Text_2298.c_str(), source->Text_2298.Size);
    dest->Value_22b8 = source->Value_22b8;
    dest->Value_22bc = source->Value_22bc;
    dest->Value_22c0 = source->Value_22c0;
    dest->Value_22c4 = source->Value_22c4;
    dest->Value_22c8 = source->Value_22c8;
    dest->Value_22cc = source->Value_22cc;
    dest->Value_22d0 = source->Value_22d0;
    dest->Value_22d4 = source->Value_22d4;
    Assign_Registered_Text_KL(&dest->Registered_Text_22d8, &source->Registered_Text_22d8);
    Assign_Registered_Text_KL(&dest->Registered_Text_22e8, &source->Registered_Text_22e8);
    Assign_Registered_Text_KL(&dest->Registered_Text_22f8, &source->Registered_Text_22f8);
    if (dest != source) Assign_String_TA(&dest->Text_2308, source->Text_2308.c_str(), source->Text_2308.Size);
    audio::Assign_SFX_Reference(&dest->Reference_2328, &source->Reference_2328);
    audio::Assign_SFX_Reference(&dest->Reference_2338, &source->Reference_2338);
    dest->Value_2348 = source->Value_2348;
    dest->Value_234c = source->Value_234c;
    dest->Value_2350 = source->Value_2350;
    dest->Value_2354 = source->Value_2354;
    dest->Value_2358 = source->Value_2358;
    dest->Value_235c = source->Value_235c;
    dest->Value_2360 = source->Value_2360;
    dest->Value_2364 = source->Value_2364;
    dest->Value_2368 = source->Value_2368;
    dest->Value_236c = source->Value_236c;
    Assign_Dynamic_Strings_UC(&dest->Strings_2370, &source->Strings_2370);
    Assign_Dword_Vector_BT(&dest->Integers_2388, &source->Integers_2388);
    dest->Value_23a0 = source->Value_23a0;
    dest->Value_23a8 = source->Value_23a8;
    dest->Value_23ac = source->Value_23ac;
    dest->Value_23b0 = source->Value_23b0;
    dest->Value_23b4 = source->Value_23b4;
    dest->Value_23b8 = source->Value_23b8;
    dest->Value_23bc = source->Value_23bc;
    if (dest != source) Assign_String_TA(&dest->Text_23c0, source->Text_23c0.c_str(), source->Text_23c0.Size);
    dest->Value_23e0 = source->Value_23e0;
    dest->Value_23e4 = source->Value_23e4;
    dest->Value_23e8 = source->Value_23e8;
    dest->Value_23ec = source->Value_23ec;
    dest->Value_23f0 = source->Value_23f0;
    dest->Value_23f4 = source->Value_23f4;
    dest->Value_23f8 = source->Value_23f8;
    dest->Value_23fc = source->Value_23fc;
    dest->Value_2400 = source->Value_2400;
    dest->Value_2404 = source->Value_2404;
    dest->Value_2408 = source->Value_2408;
    dest->Value_240c = source->Value_240c;
    dest->Value_2410 = source->Value_2410;
    dest->Value_2414 = source->Value_2414;
    dest->Value_2418 = source->Value_2418;
    dest->Value_241c = source->Value_241c;
    dest->Value_2420 = source->Value_2420;
    dest->Value_2424 = source->Value_2424;
    dest->Value_2428 = source->Value_2428;
    dest->Value_242c = source->Value_242c;
    dest->Value_2430 = source->Value_2430;
    dest->Value_2434 = source->Value_2434;
    dest->Value_2438 = source->Value_2438;
    Assign_Registered_Text_KL(&dest->Registered_Text_2440, &source->Registered_Text_2440);
    dest->Value_2450 = source->Value_2450;
    dest->Value_2458 = source->Value_2458;
    dest->Value_245c = source->Value_245c;
    dest->Value_2460 = source->Value_2460;
    dest->Value_2464 = source->Value_2464;
    dest->Value_2468 = source->Value_2468;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_2470, &source->Registered_Value_2470);
    dest->Value_2490 = source->Value_2490;
    dest->Value_2494 = source->Value_2494;
    dest->Value_2498 = source->Value_2498;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_24a0, &source->Registered_Value_24a0);
    if (dest != source) Assign_String_TA(&dest->Text_24c0, source->Text_24c0.c_str(), source->Text_24c0.Size);
    if (dest != source) Assign_String_TA(&dest->Text_24e0, source->Text_24e0.c_str(), source->Text_24e0.Size);
    dest->Value_2500 = source->Value_2500;
    Assign_Named_Entry_EY(&dest->Named_Value_2508, &source->Named_Value_2508);
    if (dest != source) Assign_String_TA(&dest->Text_2530, source->Text_2530.c_str(), source->Text_2530.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_2550, &source->Named_Value_2550);
    if (dest != source) Assign_String_TA(&dest->Text_2578, source->Text_2578.c_str(), source->Text_2578.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2598, source->Text_2598.c_str(), source->Text_2598.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_25b8, &source->Named_Value_25b8);
    dest->Value_25e0 = source->Value_25e0;
    Assign_Registered_Text_KL(&dest->Registered_Text_25e8, &source->Registered_Text_25e8);
    Assign_Registered_Text_KL(&dest->Registered_Text_25f8, &source->Registered_Text_25f8);
    dest->Value_2608 = source->Value_2608;
    dest->Value_260c = source->Value_260c;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_2610, &source->Registered_Value_2610);
    dest->Value_2630 = source->Value_2630;
    dest->Value_2634 = source->Value_2634;
    dest->Value_2638 = source->Value_2638;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_2640, &source->Registered_Value_2640);
    if (dest != source) Assign_String_TA(&dest->Text_2660, source->Text_2660.c_str(), source->Text_2660.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2680, source->Text_2680.c_str(), source->Text_2680.Size);
    dest->Value_26a0 = source->Value_26a0;
    Assign_Named_Entry_EY(&dest->Named_Value_26a8, &source->Named_Value_26a8);
    if (dest != source) Assign_String_TA(&dest->Text_26d0, source->Text_26d0.c_str(), source->Text_26d0.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_26f0, &source->Named_Value_26f0);
    if (dest != source) Assign_String_TA(&dest->Text_2718, source->Text_2718.c_str(), source->Text_2718.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2738, source->Text_2738.c_str(), source->Text_2738.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_2758, &source->Named_Value_2758);
    dest->Value_2780 = source->Value_2780;
    Assign_Registered_Text_KL(&dest->Registered_Text_2788, &source->Registered_Text_2788);
    Assign_Registered_Text_KL(&dest->Registered_Text_2798, &source->Registered_Text_2798);
    dest->Value_27a8 = source->Value_27a8;
    dest->Value_27ac = source->Value_27ac;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_27b0, &source->Registered_Value_27b0);
    dest->Value_27d0 = source->Value_27d0;
    dest->Value_27d4 = source->Value_27d4;
    dest->Value_27d8 = source->Value_27d8;
    Assign_And_Set_Flag_LS_Entry(&dest->Registered_Value_27e0, &source->Registered_Value_27e0);
    if (dest != source) Assign_String_TA(&dest->Text_2800, source->Text_2800.c_str(), source->Text_2800.Size);
    if (dest != source) Assign_String_TA(&dest->Text_2820, source->Text_2820.c_str(), source->Text_2820.Size);
    dest->Value_2840 = source->Value_2840;
    Assign_Named_Entry_EY(&dest->Named_Value_2848, &source->Named_Value_2848);
    if (dest != source) Assign_String_TA(&dest->Text_2870, source->Text_2870.c_str(), source->Text_2870.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_2890, &source->Named_Value_2890);
    if (dest != source) Assign_String_TA(&dest->Text_28b8, source->Text_28b8.c_str(), source->Text_28b8.Size);
    if (dest != source) Assign_String_TA(&dest->Text_28d8, source->Text_28d8.c_str(), source->Text_28d8.Size);
    Assign_Named_Entry_EY(&dest->Named_Value_28f8, &source->Named_Value_28f8);
    dest->Value_2920 = source->Value_2920;
    Assign_Registered_Text_KL(&dest->Registered_Text_2928, &source->Registered_Text_2928);
    Assign_Registered_Text_KL(&dest->Registered_Text_2938, &source->Registered_Text_2938);
    dest->Value_2948 = source->Value_2948;
    return self;
}
REIMPL_REPLACE(0x14036c000, leaf::Assign_Object_Type_ZS);
}

namespace gameobject {
void Assign_Type_Key_Text(void* destination,const void* source){::Assign_Type_Key_Text_ZS(*static_cast<game_stl::Vector<Type_Key_Text_ZS>*>(destination),*static_cast<const game_stl::Vector<Type_Key_Text_ZS>*>(source));}
void Assign_Type_Text_Pairs(void* destination,const void* source){::Assign_Type_Text_Pairs_ZS(*static_cast<game_stl::Vector<Type_Text_Pair_ZS>*>(destination),*static_cast<const game_stl::Vector<Type_Text_Pair_ZS>*>(source));}
void Assign_Type_Points(void* destination,const void* source){::Assign_Type_Points_ZS(*static_cast<DynamicVectorClass<Type_Point_ZS>*>(destination),*static_cast<const DynamicVectorClass<Type_Point_ZS>*>(source));}
void Assign_Type_Secondary(void* destination,const void* source){::Assign_Type_Secondary_ZS(*static_cast<game_stl::Vector<void*>*>(destination),*static_cast<const game_stl::Vector<void*>*>(source));}
}

namespace gameobject {void Assign_Type_List(void* destination,const void* source){::Assign_Type_List_ZS(*static_cast<Type_List_ZS*>(destination),*static_cast<const Type_List_ZS*>(source));}}
