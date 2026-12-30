#include "game/ai/plan_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/commands.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group abo. Original names are unknown; layouts and call signatures are
// recovered from the assigned functions' x64 instructions.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_abo/leaf_api_abo.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Script loader records: 0x18-byte single reference and 0x28-byte reference
// with a vector. Evidence: 140588e8b..140589110 and the per-record load cases.
struct Reference24_ABO {
    std::uint64_t Key;
    void* Reference;
    std::uint64_t Value;
};
static_assert(sizeof(Reference24_ABO) == 0x18);
static_assert(offsetof(Reference24_ABO, Key) == 0);
static_assert(offsetof(Reference24_ABO, Reference) == 8);
static_assert(offsetof(Reference24_ABO, Value) == 0x10);
struct Reference40_ABO {
    std::uint64_t Key;
    void* Reference;
    game_stl::Vector<std::uint64_t> Values;
};
static_assert(sizeof(Reference40_ABO) == 0x28);
static_assert(offsetof(Reference40_ABO, Key) == 0);
static_assert(offsetof(Reference40_ABO, Reference) == 8);
static_assert(offsetof(Reference40_ABO, Values) == 0x10);
struct Script_Tables_ABO {
    std::uint8_t Pad00[0x38];
    std::uint8_t Saved_Subobject[0x50];
    foundation::IdentityMap Object_Values;
    std::uint8_t PadC8[0x40];
    foundation::IdentityMap Type_Values;
    std::uint8_t Pad148[0xc0];
    foundation::IdentityMap Packed_Values;
    game_stl::Vector<Reference24_ABO> Object_References;
    game_stl::Vector<Reference24_ABO> Type_References;
    game_stl::Vector<Reference40_ABO> Object_Scripts;
    game_stl::Vector<Reference40_ABO> Type_Scripts;
    game_stl::Vector<Reference40_ABO> Extra_Type_Scripts;
};
static_assert(offsetof(Script_Tables_ABO, Saved_Subobject) == 0x38);
static_assert(offsetof(Script_Tables_ABO, Object_Values) == 0x88);
static_assert(offsetof(Script_Tables_ABO, Type_Values) == 0x108);
static_assert(offsetof(Script_Tables_ABO, Packed_Values) == 0x208);
static_assert(offsetof(Script_Tables_ABO, Object_References) == 0x248);
static_assert(offsetof(Script_Tables_ABO, Type_References) == 0x260);
static_assert(offsetof(Script_Tables_ABO, Object_Scripts) == 0x278);
static_assert(offsetof(Script_Tables_ABO, Type_Scripts) == 0x290);
static_assert(offsetof(Script_Tables_ABO, Extra_Type_Scripts) == 0x2a8);
struct Packed_Node_ABO {
    std::uint8_t Pad00[0x14];
    std::uint32_t Value[2];
};
static_assert(offsetof(Packed_Node_ABO, Value) == 0x14);
struct Packed_Record_ABO {
    std::int32_t Key;
    std::uint32_t Value[2];
    std::uint32_t Padding;
};
static_assert(sizeof(Packed_Record_ABO) == 0x10);
static_assert(offsetof(Packed_Record_ABO, Key) == 0);
static_assert(offsetof(Packed_Record_ABO, Value) == 4);
struct Packed_Result_ABO { Packed_Node_ABO* Node; std::uint8_t Inserted; };
static_assert(sizeof(Packed_Result_ABO) == 0x10);
static_assert(offsetof(Packed_Result_ABO, Node) == 0);

// Release-style slot 1. Signature from call sites 140588eec, 140588fbc,
// 140589170/1d0/2d0/330/419/541/841/8a1: RCX is the reference;
// RDX/R8/R9 are scratch/volatile, and the result is ignored. ASSIGNMENT's
// RULING at 140589170 explicitly excludes the image-base RDX and zero XMM1.
void Release_ABO(void* reference) {
    using Fn = void (*)(void*);
    (*reinterpret_cast<Fn**>(reference))[1](reference);
}
void Resize_References_ABO(game_stl::Vector<Reference24_ABO>* vector, std::uint64_t count) {
    auto* last = vector->Last;
    const auto size = static_cast<std::uint64_t>(last - vector->First);
    if (count < size) {
        auto* newLast = vector->First + count;
        for (auto* record = newLast; record != last; ++record) {
            if (record->Reference) Release_ABO(record->Reference);
        }
        vector->Last = newLast;
    } else if (size < count) {
        if (static_cast<std::uint64_t>(vector->End - vector->First) < count) {
            leaf::Reallocate_Ref_Records24_SM(vector, count);
        } else {
            for (auto remaining = count - size; remaining != 0; --remaining) *last++ = {};
            vector->Last = last;
        }
    }
}
void Resize_Scripts_ABO(game_stl::Vector<Reference40_ABO>* vector, std::uint64_t count) {
    auto* last = vector->Last;
    const auto size = static_cast<std::uint64_t>(last - vector->First);
    if (count < size) {
        auto* newLast = vector->First + count;
        for (auto* record = newLast; record != last; ++record) leaf::Destroy_Reference_Record_RB(record);
        vector->Last = newLast;
    } else if (size < count) {
        if (static_cast<std::uint64_t>(vector->End - vector->First) < count) {
            leaf::Grow_Reference_Records_SJ(vector, count);
        } else {
            for (auto remaining = count - size; remaining != 0; --remaining) *last++ = {};
            vector->Last = last;
        }
    }
}
void Reset_Script_ABO(Reference40_ABO* record) {
    Reference40_ABO empty{};
    record->Key = 0;
    if (record->Reference) {
        Release_ABO(record->Reference);
        record->Reference = nullptr;
    }
    // 140586410 has no public header; exact move-assignment ABI.
    reimpl::original<void* (*)(void*, void*)>(0x140586410)(&record->Values, &empty.Values);
    if (empty.Values.First) game_stl::Free_Storage(&empty.Values);
    if (empty.Reference) Release_ABO(empty.Reference);
}

// IndigenousUnitBehaviorClass (RTTI 1408adc60): owner +28, next update +34.
// GameObject fields read by 140621d80 and 14043b470.
struct Roam_Type_ABO {
    std::uint8_t Pad00[0x84];
    std::uint8_t Limit_Random_Updates;
    std::uint8_t Pad85[0x1fbf];
    float Damage_Per_Second;
};
static_assert(offsetof(Roam_Type_ABO, Limit_Random_Updates) == 0x84);
static_assert(offsetof(Roam_Type_ABO, Damage_Per_Second) == 0x2044);
struct Roam_Area_ABO {
    std::uint8_t Pad00[0x28];
    float Center[3];
    float Radius;
};
static_assert(offsetof(Roam_Area_ABO, Center) == 0x28);
static_assert(offsetof(Roam_Area_ABO, Radius) == 0x34);
struct Roam_Object_ABO {
    std::uint8_t Pad00[0x78];
    float Position[3];
    std::uint8_t Pad84[0x9c];
    Roam_Area_ABO* Area;
    std::uint8_t Pad128[0x170];
    Roam_Type_ABO* Type;
    std::uint8_t Pad2A0[0xa8];
    std::uint8_t Team_Index;
    std::uint8_t Pad349[0x58];
    std::uint8_t Flags;
};
static_assert(offsetof(Roam_Object_ABO, Position) == 0x78);
static_assert(offsetof(Roam_Object_ABO, Area) == 0x120);
static_assert(offsetof(Roam_Object_ABO, Type) == 0x298);
static_assert(offsetof(Roam_Object_ABO, Team_Index) == 0x348);
static_assert(offsetof(Roam_Object_ABO, Flags) == 0x3a1);
struct Bounds_ABO { float Center[3]; float Extent[3]; };
static_assert(sizeof(Bounds_ABO) == 0x18);
static_assert(offsetof(Bounds_ABO, Center) == 0);
static_assert(offsetof(Bounds_ABO, Extent) == 0xc);
struct Console_Command_ABO { std::uint64_t Unknown00; game_stl::String Name; };
static_assert(offsetof(Console_Command_ABO, Name) == 8);
struct Console_ABO {
    std::uint8_t Pad00[0x30];
    Console_Command_ABO** First;
    Console_Command_ABO** Last;
    std::uint8_t Pad40[0x54];
    std::int32_t Line_Width;
};
static_assert(offsetof(Console_ABO, First) == 0x30);
static_assert(offsetof(Console_ABO, Last) == 0x38);
static_assert(offsetof(Console_ABO, Line_Width) == 0x94);
struct Selected_Planet_ABO { std::uint8_t Pad00[0x58]; std::int32_t Owner_Id; };
static_assert(offsetof(Selected_Planet_ABO, Owner_Id) == 0x58);
struct Planet_UI_ABO { std::uint8_t Pad00[0x2150]; Selected_Planet_ABO* Selected; };
static_assert(offsetof(Planet_UI_ABO, Selected) == 0x2150);
struct Player_ABO { std::uint8_t Pad00[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_ABO, Id) == 0x4c);
} // namespace

namespace leaf {
std::uint32_t Load_Script_Tables_ABO(void* self, void* input) {
    auto* tables = static_cast<Script_Tables_ABO*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::int32_t objectCount = 0, typeCount = 0, objectScriptCount = 0, typeScriptCount = 0, extraCount = 0;
    std::int32_t objectIndex = 0, typeIndex = 0, objectScriptIndex = 0, typeScriptIndex = 0, extraIndex = 0;
    std::uint8_t success = 1;
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x140584860)), self);
    if (!reader->Open_Chunk()) return success;
    std::uint64_t objectSlot = 0, typeSlot = 0, objectScriptSlot = 0, typeScriptSlot = 0, extraSlot = 0;
    do {
        const auto chunk = reader->Cur_Chunk_Id();
        switch (chunk) {
        case 0x5000a:
            // Tables 140589a64/140589a90 decoded as eleven/seven image-relative dwords.
            while (reader->Open_Micro_Chunk()) {
                const auto micro = reader->Cur_Micro_Chunk_Id();
                switch (micro) {
                case 3: reader->Read(&objectCount, 4, nullptr); break;
                case 4: reader->Read(&typeCount, 4, nullptr); break;
                case 5: reader->Read(&objectScriptCount, 4, nullptr); break;
                case 6: reader->Read(&typeScriptCount, 4, nullptr); break;
                case 9: reader->Read(&extraCount, 4, nullptr); break;
                case 7: case 8: {
                    const bool secondary = micro == 8;
                    std::uint64_t saved = 0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(
                        secondary && self ? static_cast<void*>(tables->Saved_Subobject) : self));
                    break;
                }
                default: success = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
            if (objectCount<0 || typeCount<0 || objectScriptCount<0 || typeScriptCount<0 || extraCount<0 ||
                objectSlot || typeSlot || objectScriptSlot || typeScriptSlot || extraSlot) {
                success=0;
                break;
            }
            Resize_References_ABO(&tables->Object_References, static_cast<std::uint64_t>(static_cast<std::int64_t>(objectCount)));
            Resize_References_ABO(&tables->Type_References, static_cast<std::uint64_t>(static_cast<std::int64_t>(typeCount)));
            Resize_Scripts_ABO(&tables->Object_Scripts, static_cast<std::uint64_t>(static_cast<std::int64_t>(objectScriptCount)));
            reimpl::original<void (*)(void*, std::uint64_t)>(0x14058b730)(&tables->Type_Scripts, static_cast<std::uint64_t>(static_cast<std::int64_t>(typeScriptCount)));
            reimpl::original<void (*)(void*, std::uint64_t)>(0x14058b730)(&tables->Extra_Type_Scripts, static_cast<std::uint64_t>(static_cast<std::int64_t>(extraCount)));
            break;
        case 0x50001: case 0x50002: case 0x5000b: {
            const auto id = chunk;
            auto* vector = id == 0x50001 ? &tables->Object_Scripts : id == 0x50002 ? &tables->Type_Scripts : &tables->Extra_Type_Scripts;
            auto& index = id == 0x50001 ? objectScriptIndex : id == 0x50002 ? typeScriptIndex : extraIndex;
            auto& slot = id == 0x50001 ? objectScriptSlot : id == 0x50002 ? typeScriptSlot : extraSlot;
            if (slot>=vector->size()) { success=0; break; }
            game_stl::String name;
            name.Pointer = nullptr;
            game_stl::Construct_Empty(&name);
            Reset_Script_ABO(vector->First + slot);
            auto* record = vector->First + static_cast<std::int64_t>(index);
            success &= static_cast<std::uint8_t>(Load_Script_Reference_TI(self, input, &name, &record->Reference, &record->Values));
            auto* output = vector->First;
            const auto key = id == 0x50001 ? Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()), &name)
                : reinterpret_cast<std::uint64_t>(Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()), &name));
            ++index;
            output[slot].Key = key;
            ++slot;
            game_stl::Tidy(&name);
            break;
        }
        case 0x50005: case 0x50006: {
            const bool type = chunk == 0x50006;
            auto* vector = type ? &tables->Type_References : &tables->Object_References;
            auto& index = type ? typeIndex : objectIndex;
            auto& slot = type ? typeSlot : objectSlot;
            if (slot>=vector->size()) { success=0; break; }
            game_stl::String name;
            name.Pointer = nullptr;
            game_stl::Construct_Empty(&name);
            auto* old = vector->First + slot;
            old->Key = 0;
            if (old->Reference) { Release_ABO(old->Reference); old->Reference = nullptr; }
            old->Value = 0;
            auto* record = vector->First + static_cast<std::int64_t>(index);
            success &= static_cast<std::uint8_t>(Read_Named_Reference_NL(self, input, &name, &record->Reference, &record->Value));
            auto* output = vector->First;
            const auto key = type ? reinterpret_cast<std::uint64_t>(Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()), &name))
                : Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()), &name);
            ++index;
            ++slot;
            output[slot - 1].Key = key;
            game_stl::Tidy(&name);
            break;
        }
        case 0x50003: case 0x50004: {
            const bool type = chunk == 0x50004;
            game_stl::String name;
            name.Pointer = nullptr;
            game_stl::Construct_Empty(&name);
            std::uint64_t value = 0;
            std::uint8_t loaded = 1;
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr); break;
                case 2: reader->Read(&value, 8, nullptr); break;
                default: loaded = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
            success &= loaded;
            const auto key = type ? reinterpret_cast<std::uint64_t>(Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()), &name))
                : Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()), &name);
            if (key) {
                const std::uint64_t pair[2] = {key, value};
                foundation::IdentityInsertResult result;
                reimpl::original<foundation::IdentityInsertResult* (*)(foundation::IdentityMap*, foundation::IdentityInsertResult*, const std::uint64_t*)>(0x140585970)(
                    type ? &tables->Type_Values : &tables->Object_Values, &result, pair);
            }
            game_stl::Tidy(&name);
            break;
        }
        case 0x50009: {
            auto* map = &tables->Packed_Values;
            std::uint8_t loaded = 0;
            if (map && reader) {
                foundation::clear_identity_map(map);
                loaded = 1;
                if (reader->Open_Chunk()) {
                    do {
                        Packed_Record_ABO record;
                        record.Key = 0;
                        record.Value[0] = 0;
                        record.Value[1] = 0;
                        while (reader->Open_Micro_Chunk()) {
                            const auto id = reader->Cur_Micro_Chunk_Id();
                            if (id == 1) reader->Read(&record.Key, 4, nullptr);
                            else if (id == 2) reader->Read(record.Value, 8, nullptr);
                            reader->Close_Micro_Chunk();
                        }
                        if (loaded) {
                            Packed_Result_ABO result;
                            auto* inserted = static_cast<Packed_Result_ABO*>(Insert_Signed_Packed_QM(map, &result, &record));
                            inserted->Node->Value[0] = record.Value[0];
                            inserted->Node->Value[1] = record.Value[1];
                        }
                        loaded &= static_cast<std::uint8_t>(reader->Close_Chunk());
                    } while (reader->Open_Chunk());
                }
            }
            success &= loaded;
            break;
        }
        default: success = 0; break;
        }
        reader->Close_Chunk();
    } while (reader->Open_Chunk());
    return success;
}
REIMPL_REPLACE(0x140588c80, leaf::Load_Script_Tables_ABO);

// IndigenousUnitBehaviorClass slot 6 (1408adc60): periodic random roaming.
std::uint32_t IndigenousUnitBehaviorClass_Update_ABO(void* self, void* object, std::uint32_t frame) {
    auto* behavior = static_cast<BehaviorClass*>(self);
    auto* unit = static_cast<Roam_Object_ABO*>(object);
    behavior->BehaviorClass::Update(static_cast<GameObjectClass*>(object), static_cast<std::int32_t>(frame));
    Refresh_Int34_From_Slot5(self);
    if (reimpl::original<bool (*)(void*)>(0x14039b000)(behavior->Owner)) return 0x650000;
    if (unit->Flags & 2) {
        const float damage = unit->Type->Damage_Per_Second / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        Take_Damage_ZT(object, 7, damage, nullptr, nullptr, nullptr, nullptr, 0, 0, 0xffffffff, 0, nullptr, 0, nullptr);
    }
    if (!(unit->Flags & 2)) {
        if (GameObjectClass_Has_Active_Orders_OI(object)) return 0x650000;
        if (Find_Attached_Target_BQ(object, nullptr)) return 0x650000;
        const auto kind = gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));
        if (!reimpl::original<bool (*)(std::int32_t)>(0x14027b5e0)(kind)) return 0x650000;
    }
    if ((unit->Flags & 2) && GameObjectClass_Has_Active_Orders_OI(object)) return 0x650000;
    auto* random = engine::simulation::Random_State_Field<std::uint32_t>();
    if (unit->Type->Limit_Random_Updates) {
        const float roll = foundation::random_range(random, 0.0f, 1.0f); // 1407ffaf8 = 1
        // COMISS/SETAE at 140621ecb: unordered is false, so NaN also exits.
        if (frame > static_cast<std::uint32_t>(behavior->NextUpdateFrame) && !(0.1f >= roll)) return 0x650000;
    }
    Bounds_ABO bounds;
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    // Mode slot 63, implementations 1403b8020 (LandModeClass) and 1404d7780
    // (SpaceModeClass) return the 24-byte output pointer. Signature from call
    // site 140621f1b: RCX mode, RDX &bounds, no other defined arguments.
    using Get_Bounds = Bounds_ABO* (*)(void*, Bounds_ABO*);
    (*reinterpret_cast<Get_Bounds**>(mode))[63](mode, &bounds);
    if (bounds.Center[0] == 0.0f && bounds.Center[1] == 0.0f && bounds.Center[2] == 0.0f &&
        bounds.Extent[0] == 0.0f && bounds.Extent[1] == 0.0f && bounds.Extent[2] == 0.0f) return 0x650000;
    float target[3];
    const float minX = bounds.Center[0] - bounds.Extent[0];
    const float minY = bounds.Center[1] - bounds.Extent[1];
    const float maxX = bounds.Extent[0] + bounds.Center[0];
    const float maxY = bounds.Extent[1] + bounds.Center[1];
    auto* area = unit->Area;
    if (area && !(0.0f >= area->Radius) &&
        !(area->Center[0] == -1.0f && area->Center[1] == -1.0f && area->Center[2] == -1.0f)) { // 14080080c = -1
        const float radius = area->Radius;
        target[0] = area->Center[0];
        target[1] = area->Center[1];
        target[2] = area->Center[2];
        const float dx = foundation::random_range(random, -radius, radius);
        const float height = foundation::Square_Root((radius * radius) - (dx * dx));
        const float dy = foundation::random_range(random, -height, height);
        target[1] = target[1] + dy;
        target[0] = target[0] + dx;
        target[2] = target[2] + 0.0f;
    } else {
        target[0] = foundation::random_range(random, minX, maxX);
        target[1] = foundation::random_range(random, minY, maxY);
        target[2] = 0.0f;
    }
    const float position[3] = {unit->Position[0], unit->Position[1], unit->Position[2]};
    float dx = target[0] - position[0];
    float dy = target[1] - position[1];
    float dz = target[2] - position[2];
    const float distance = foundation::Square_Root(((dy * dy) + (dx * dx)) + (dz * dz));
    const bool special = (unit->Flags & 2) != 0;
    // Roaming ranges at 0x140a442c8..0x140a442d4, selected by unit flag 2.
    const float minimum = special ? 60.0f : 50.0f;
    const float maximum = special ? 150.0f : 400.0f;
    if (distance > maximum || minimum > distance) {
        const float inverse = 1.0f / distance;
        dx = dx * inverse;
        dy = inverse * dy;
        dz = inverse * dz;
        // ASSIGNMENT RULING: XMM1/XMM2 at 140622220 are these freshly
        // loaded min/max values (1406221d5..1406221ef), not sqrt leftovers.
        const float length = foundation::random_range(random, minimum, maximum);
        target[2] = (length * dz) + position[2];
        target[1] = (length * dy) + position[1];
        target[0] = position[0] + (length * dx);
    }
    Move_Squad_To_Point_AAC(object, target);
    return 0x650000;
}
REIMPL_REPLACE(0x140621d80, leaf::IndigenousUnitBehaviorClass_Update_ABO);

void List_Console_Commands_ABO(void* self) {
 engine::console::List_Commands(self);
}
REIMPL_REPLACE(0x14007ef10, leaf::List_Console_Commands_ABO);

// LandMovementCoordinatorClass slot 8 (14086b080). Rule 15 and ASSIGNMENT:
// all returns are residual; Issue_Degenerate_Move_ZT is void.
void LandMovementCoordinatorClass_Add_Object_ABO(void* self, void* object) {
    auto* unit = static_cast<Roam_Object_ABO*>(object);
    using Add_Object = void (*)(void*, void*, std::uint32_t);
    if (unit->Team_Index == 0xff) {
        // signature from call site 14043b4f4: RCX self, RDX entry object,
        // R8D zero. LandMovementCoordinatorClass slot 3 (140438b40).
        (*reinterpret_cast<Add_Object**>(self))[3](self, object, 0);
    } else {
        // GameObjectClass slot 2 (Get_Interface, 140395ac0).
        // Signature from call site 14043b49f: RCX object, EDX 0x16.
        using Query = void* (*)(void*, std::uint32_t);
        void* group = (*reinterpret_cast<Query**>(object))[2](object, 0x16);
        if (!group) return;
        for (std::int32_t i = 0; i < collision::Interface_Member_Count(group); ++i) {
            // Vtable is read before Interface_Member_At, as at 14043b4c0.
            auto add = (*reinterpret_cast<Add_Object**>(self))[3];
            void* member = collision::Interface_Member_At(group, i);
            // signature from call site 14043b4d6: RCX self, RDX member,
            // R8D zero; same LandMovementCoordinatorClass slot 3.
            add(self, member, 0);
        }
    }
    Issue_Degenerate_Move_ZT(self);
}
REIMPL_REPLACE(0x14043b470, leaf::LandMovementCoordinatorClass_Add_Object_ABO);

bool Select_Next_Planet_By_Owner_ABO(void* self) {
    auto* ui = static_cast<Planet_UI_ABO*>(self);
    if (ui->Selected) {
        void* current = Current_Pointer(::players::Primary_Field<void>());
        auto* player = static_cast<Player_ABO*>(First_Player_With_Flag_OS(current));
        if (ui->Selected->Owner_Id == player->Id) return Select_Next_Planet_ABM(self);
    }
    // ASSIGNMENT RULING: both tail callees return bool.
    return Select_Next_Owned_Planet_CQ(self);
}
REIMPL_REPLACE(0x1403cd3c0, leaf::Select_Next_Planet_By_Owner_ABO);

void Issue_Global_Mouse_Movement_ABO(const float* point, std::uint8_t queued, std::uint8_t playSound) {
    const float copy[2] = {point[0], point[1]};
    // ASSIGNMENT RULING: void, global receiver and two-byte arguments.
    Issue_Mouse_Movement_AAE(engine::ui::HUD_Field<void,0x0>(), copy, queued, playSound);
}
REIMPL_REPLACE(0x1400373d0, leaf::Issue_Global_Mouse_Movement_ABO);
} // namespace leaf
