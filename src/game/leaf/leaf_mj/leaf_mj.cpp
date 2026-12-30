#include "game/modes/planet_connections.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_renderer_updates.hpp"
// Recovery group mj. Local layouts follow the listed original instructions.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/datapack/dp_e/transport_data_pack.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// alEmitter (constructor 14013b820 writes vtable 140819248).
struct Emitter {
    void* VTable;
    std::uint8_t Unknown08[0x2d4];
    std::int32_t Id;
};
static_assert(offsetof(Emitter, Id) == 0x2dc);
struct Emitter_Owner {
    std::uint8_t Unknown00[0x40];
    Emitter** Items;
    std::int32_t Count;
    std::uint32_t CapacityFlags;
};
static_assert(offsetof(Emitter_Owner, Items) == 0x40);
static_assert(offsetof(Emitter_Owner, Count) == 0x48);
static_assert(offsetof(Emitter_Owner, CapacityFlags) == 0x4c);
// alD3dTerrainRender, vtable 14081b610, width/height read at 18f99e/18fa06.
struct Terrain_Render {
    void* VTable;
    std::uint8_t Unknown08[8];
    std::int32_t Width, Height;
};
static_assert(offsetof(Terrain_Render, Width) == 0x10);
static_assert(offsetof(Terrain_Render, Height) == 0x14);
// Original record name unknown: chunk 02441001, micro IDs 1..14.
struct Emitter_Record {
    std::uint8_t Unknown00[0x10];
    float Origin[3];
    std::uint32_t Value1c, Value20, Value24;
    float Triples[9][3];
    std::uint8_t Payload94[0x6c];
};
static_assert(offsetof(Emitter_Record, Origin) == 0x10);
static_assert(offsetof(Emitter_Record, Value1c) == 0x1c);
static_assert(offsetof(Emitter_Record, Value20) == 0x20);
static_assert(offsetof(Emitter_Record, Value24) == 0x24);
static_assert(offsetof(Emitter_Record, Triples) == 0x28);
static_assert(offsetof(Emitter_Record, Payload94) == 0x94);
// GameObjectTypeClass fields used by the selection predicate.
struct Selection_Type {
    std::uint8_t Unknown00[0x2d];
    std::uint8_t Special;
    std::uint8_t Unknown2e[0x161a];
    std::uint64_t Categories;
};
static_assert(offsetof(Selection_Type, Special) == 0x2d);
static_assert(offsetof(Selection_Type, Categories) == 0x1648);
struct Selection_Owner {
    std::uint8_t Unknown00[0x68];
    void* Faction;
};
static_assert(offsetof(Selection_Owner, Faction) == 0x68);
struct Pointer_List {
    void* VTable;
    GameObjectClass** Items;
    std::int32_t Count;
    std::uint32_t CapacityFlags;
};
static_assert(offsetof(Pointer_List, Items) == 8);
static_assert(offsetof(Pointer_List, Count) == 0x10);
static_assert(offsetof(Pointer_List, CapacityFlags) == 0x14);
struct Interface_Owner {
    std::uint8_t Unknown00[0x28];
    GameObjectClass* Object;
};
static_assert(offsetof(Interface_Owner, Object) == 0x28);
struct Speed_Profile {
    std::uint8_t Unknown00[0x194];
    float Speed;
    std::uint8_t Unknown198[0x44];
    float Multiplier;
    std::uint8_t Unknown1e0[0xc];
    float Acceleration, Deceleration;
};
static_assert(offsetof(Speed_Profile, Speed) == 0x194);
static_assert(offsetof(Speed_Profile, Multiplier) == 0x1dc);
static_assert(offsetof(Speed_Profile, Acceleration) == 0x1ec);
static_assert(offsetof(Speed_Profile, Deceleration) == 0x1f0);
// CollisionClass: vector at +40; frame timestamps and cached crowd cost.
struct Collision_State {
    std::uint8_t Unknown00[0x40];
    game_stl::Vector<GameObjectClass*> Objects;
    std::uint8_t Unknown58[0xc];
    std::uint32_t StartFrame;
    float Cost;
    std::uint32_t NextUpdate;
};
static_assert(offsetof(Collision_State, Objects) == 0x40);
static_assert(offsetof(Collision_State, StartFrame) == 0x64);
static_assert(offsetof(Collision_State, Cost) == 0x68);
static_assert(offsetof(Collision_State, NextUpdate) == 0x6c);
struct Mode_Manager_Result {
    std::uint8_t Unknown00[0x18];
    void* ObjectManager;
};
static_assert(offsetof(Mode_Manager_Result, ObjectManager) == 0x18);
struct Planet_Evaluator {
    std::uint8_t Unknown00[0x98];
    GameObjectClass* Object;
    std::uint8_t Unknowna0[0x20];
    Pointer_List Candidates;
};
static_assert(offsetof(Planet_Evaluator, Object) == 0x98);
static_assert(offsetof(Planet_Evaluator, Candidates) == 0xc0);
struct Planet_Force_Evaluator {
    std::uint8_t Unknown00[0x98];
    GameObjectClass* Object;
    std::uint8_t Unknowna0[8];
    Pointer_List Candidates;
};
static_assert(offsetof(Planet_Force_Evaluator, Object) == 0x98);
static_assert(offsetof(Planet_Force_Evaluator, Candidates) == 0xa8);
struct Tactical_Target {
    std::uint8_t Identity[0x18];
    std::uint8_t SecondaryIdentity[0x10];
    GameObjectClass* Object;
    std::uint32_t Value;
};
static_assert(offsetof(Tactical_Target, SecondaryIdentity) == 0x18);
static_assert(offsetof(Tactical_Target, Object) == 0x28);
static_assert(offsetof(Tactical_Target, Value) == 0x30);


// HeroClashTypeClass, allocated by 1404814d0 (0x130 bytes).
// XML table 140a32f50: Clash_Actions is IXMLLoadableClass* vector at +118.
struct Owned_Reference {
    void* Pointer;
    std::uint64_t Unknown08;
};
static_assert(sizeof(Owned_Reference) == 0x10);
struct Hero_Clash_Type {
    game_stl::String Name;
    std::uint8_t Unknown20[8];
    std::uint32_t State;
    std::uint8_t Unknown2c[4];
    game_stl::Vector<void*> Entries;
    std::uint8_t TrackedReference[0x20];
    std::uint8_t Enabled;
    std::uint8_t Unknown69[3];
    std::uint32_t Coefficients[5];
    std::uint8_t Unknown80[8];
    Owned_Reference FirstReference;
    std::uint64_t FirstIds[2];
    Owned_Reference SecondReference;
    std::uint64_t SecondIds[2];
    std::uint8_t FirstRegistry[0x28];
    std::uint8_t SecondRegistry[0x28];
    game_stl::Vector<void*> Actions;
};
static_assert(sizeof(Hero_Clash_Type) == 0x130);
static_assert(offsetof(Hero_Clash_Type, Name) == 0);
static_assert(offsetof(Hero_Clash_Type, State) == 0x28);
static_assert(offsetof(Hero_Clash_Type, Entries) == 0x30);
static_assert(offsetof(Hero_Clash_Type, TrackedReference) == 0x48);
static_assert(offsetof(Hero_Clash_Type, Enabled) == 0x68);
static_assert(offsetof(Hero_Clash_Type, Coefficients) == 0x6c);
static_assert(offsetof(Hero_Clash_Type, FirstReference) == 0x88);
static_assert(offsetof(Hero_Clash_Type, FirstIds) == 0x98);
static_assert(offsetof(Hero_Clash_Type, SecondReference) == 0xa8);
static_assert(offsetof(Hero_Clash_Type, SecondIds) == 0xb8);
static_assert(offsetof(Hero_Clash_Type, FirstRegistry) == 0xc8);
static_assert(offsetof(Hero_Clash_Type, SecondRegistry) == 0xf0);
static_assert(offsetof(Hero_Clash_Type, Actions) == 0x118);

// GameObjectClass primary slot 2 (140395ac0): void*(this, int32 interface id).
void* Query(GameObjectClass* object, std::int32_t id) {
    return object->Get_Interface(id);
}
float Sqrt_Game(float value) { return foundation::Square_Root(value); }

void Gather_Planets(GameObjectClass*& object, Pointer_List& candidates) {
    candidates.Count = 0;
    float origin[3] = {0.0f, 0.0f, 0.0f};
    auto* mode = static_cast<Mode_Manager_Result*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    auto* planets = static_cast<Pointer_List*>(leaf::Filter_Objects_KX(mode->ObjectManager, 3, -1, -1, origin, 0.0f, 0x7fffffff, -1));
    void* interface = Query(object, 3);
    for (std::int32_t i = 0; i < planets->Count; ++i) {
        GameObjectClass* planet = planets->Items[i];
        GameObjectClass* source = object;
        if (planet == source) continue;
        float dx = planet->PositionX - source->PositionX;
        float dy = planet->PositionY - source->PositionY;
        float dz = planet->PositionZ - source->PositionZ;
        float distance = Sqrt_Game((dx * dx + dy * dy) + dz * dz);
        // COMISS radius,distance: unordered follows the containment check.
        if (!(*engine::config::Game_Constants_Field<float,0x108>() >= distance) &&
            !engine::modes::Planet_Connection_Contains(interface, object, planet)) continue;
        const auto capacity = static_cast<std::int32_t>(candidates.CapacityFlags << 1) >> 1;
        if (candidates.Count >= capacity) {
            const std::int32_t extra = capacity / 10 < 10 ? 10 : capacity / 10;
            leaf::Resize_Pointer_Vector_BV(&candidates, static_cast<std::uint32_t>(capacity + extra), 0, 1);
        }
        candidates.Items[candidates.Count] = planet;
        ++candidates.Count;
    }
}
} // namespace

namespace leaf {
bool Remove_Emitter_By_Id_MJ(void* self, std::int32_t id) {
    auto* owner = static_cast<Emitter_Owner*>(self);
    const auto count = owner->Count;
    for (std::int32_t i = 0; i < count; ++i) {
        if (owner->Items[i]->Id != id) continue;
        Emitter* emitter = owner->Items[i];
        if (emitter) {
            // alEmitter slot 1, 1401f92c0: uint32 Release(this), no extra args.
            using Release = std::uint32_t (*)(Emitter*);
            (*reinterpret_cast<Release**>(emitter))[1](emitter);
            owner->Items[i] = nullptr;
        }
        if (i >= 0 && i < owner->Count) {
            const std::int32_t remaining = owner->Count - i - 1;
            if (remaining) {
                if (owner->CapacityFlags & 0x80000000u) {
                    std::memmove(owner->Items + i, owner->Items + i + 1, static_cast<std::size_t>(remaining) * 8);
                } else if (remaining > 0) {
                    for (std::int32_t j = 0; j < remaining; ++j) owner->Items[i+j] = owner->Items[i+j+1];
                }
            }
            --owner->Count;
        }
        return true;
    }
    return false;
}
REIMPL_REPLACE(0x140143370, leaf::Remove_Emitter_By_Id_MJ);

std::uintptr_t alD3dTerrainRender_Update_Region_MJ(void* self, std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::uint8_t a, std::uint8_t b, std::uint8_t c) {
    engine::graphics::Update_Terrain_Renderer_Region(self,x0,y0,x1,y1,a,b,c);
    // Legacy signature exposed an incidental RAX from a void tail target.
    // Preserve source compatibility; no engine result is represented here.
    return 0;
}
REIMPL_REPLACE(0x14018f960, leaf::alD3dTerrainRender_Update_Region_MJ);

bool Load_Emitter_Record_MJ(void* self, void* input) {
    auto* record = static_cast<Emitter_Record*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0x2441001 && reader->Open_Micro_Chunk()) {
            do {
                void* destination = nullptr;
                std::int32_t bytes = 0;
                const auto id = reader->Cur_Micro_Chunk_Id();
                switch (id) {
                case 1: destination = record->Origin; bytes = 12; break;
                case 2: destination = &record->Value1c; bytes = 4; break;
                case 3: destination = &record->Value20; bytes = 4; break;
                case 4: destination = &record->Value24; bytes = 4; break;
                case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
                    destination = record->Triples[id-5]; bytes = 12; break;
                case 14: destination = record->Payload94; bytes = 0x6c; break;
                default: break;
                }
                // Jump table 1401bafe8 maps IDs 1..14 to the sequential fields above.
                if (destination) reader->Read(destination, bytes, nullptr);
                reader->Close_Micro_Chunk();
            } while (reader->Open_Micro_Chunk());
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x1401bae70, leaf::Load_Emitter_Record_MJ);


bool Selection_Matches_Category_Limits_MJ(void*, void* input) {
    auto* list = static_cast<Pointer_List*>(input);
    if (!list || list->Count <= 0 || !list->Items || !list->Items[0]) return false;
    const auto allowed = *engine::config::Game_Constants_Field<std::uint64_t,0x11738>();
    const auto counted = *engine::config::Game_Constants_Field<std::uint64_t,0x11740>();
    const auto countLimit = *engine::config::Game_Constants_Field<std::int32_t,0x11748>();
    const auto specialLimit = *engine::config::Game_Constants_Field<std::int32_t,0x1174c>();
    void* faction = *engine::config::Game_Constants_Field<void*,0x11770>();
    if (faction) {
        auto* owner = static_cast<Selection_Owner*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), list->Items[0]->OwnerIndex));
        if (!owner || owner->Faction != faction) return false;
    }
    std::int32_t matches = 0, special = 0;
    for (std::int32_t i = 0; i < list->Count; ++i) {
        auto* object = list->Items[i];
        if (!object || !object->Type) return false;
        // A transport counts as one company, classified by its first passenger.
        if (reinterpret_cast<const std::uint8_t*>(object)[0x337] != 0xff) {
            auto* behavior = static_cast<Interface_Owner*>(Query(object, 5));
            if (!behavior || behavior->Object != object || !object->TransportData) return false;
            const auto& cargo = object->TransportData->Objects;
            if (cargo.Count() <= 0 || !cargo.Vector) return false;
            object = static_cast<GameObjectClass*>(cargo[0]);
            if (!object || !object->Type || static_cast<Selection_Type*>(object->Type)->Special == 1) return false;
        }
        const auto categories = static_cast<Selection_Type*>(object->Type)->Categories;
        if (gameobject::Has_Type_Flags_13_14(object)) ++special;
        if (special > specialLimit) return false;
        if ((allowed & categories) == 0) {
            if ((counted & categories) == 0) return false;
            if (++matches > countLimit) return false;
        }
    }
    return matches != 0;
}
REIMPL_REPLACE(0x140432c90, leaf::Selection_Matches_Category_Limits_MJ);


void Destroy_Hero_Clash_Type_MJ(void* self) {
engine::modes::Destroy_Hero_Clash_Type(*static_cast<engine::modes::Hero_Clash_Type*>(self));
}
REIMPL_REPLACE(0x140480a70, leaf::Destroy_Hero_Clash_Type_MJ);

void Integrate_Speed_Profile_MJ(void* self, float time, float speed, float distance, std::uint32_t mode, float* outTime, float* outSpeed) {
    auto* profile = static_cast<Speed_Profile*>(self);
    float desired = profile->Speed;
    // Byte table 140599364, indexed by mode-6: zero selects 1405991bc.
    switch (mode) {
    case 6: case 7: case 15: case 16: case 17: case 18: case 20: case 21: case 22:
        desired = desired * profile->Multiplier; break;
    default: break;
    }
    if (speed == desired) {
        *outTime = distance / speed + time;
        *outSpeed = speed;
        return;
    }
    const float acceleration = desired >= speed ? profile->Acceleration : profile->Deceleration;
    if (acceleration == 0.0f) {
        *outTime = distance / desired + time;
        *outSpeed = desired;
        return;
    }
    const float twice = 2.0f; // 1408007d4
    const float transition = std::fabs(speed * speed - desired * desired) / (acceleration * twice);
    if (distance > transition) {
        distance = distance - transition;
        const float delta = desired - speed;
        *outSpeed = desired;
        const float maximum = desired > speed ? desired : speed; // MAXSS second operand on NaN.
        *outTime = (std::fabs(delta) / acceleration + time) + distance / maximum;
    } else {
        const float root = Sqrt_Game((acceleration * twice) * distance);
        const float next = desired > speed ? root + speed : speed - root;
        *outSpeed = next;
        *outTime = std::fabs(next - speed) / acceleration + time;
    }
}
REIMPL_REPLACE(0x140599170, leaf::Integrate_Speed_Profile_MJ);

float Team_Rear_Member_Speed_MJ(void* self) {
    auto* owner = static_cast<Interface_Owner*>(self);
    auto* object = owner->Object;
    const float speed = collision::Collision_Type_Speed(object->Type, object);
    void* team = Query(owner->Object, 0x16);
    if (!team) return speed;
    const auto count = static_cast<std::uint32_t>(collision::Interface_Member_Count(team));
    if (!count) return speed;
    float facing[2];
    Degrees_To_Cos_Sin_LB_Entry(&owner->Object->Unknown84, facing);
    float bounds[8];
    collision::Initialize_Collision_Bounds(bounds);
    if (!collision::Team_Member_Bounds(team, bounds)) return speed;
    const float rear = -bounds[6] - 2.0f; // sign XOR, then SUBSS 1408007d4
    float result = speed;
    for (std::uint32_t i = 0; i < count; ++i) {
        auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, static_cast<std::int32_t>(i)));
        if (!member) continue;
        const float dx = member->PositionX - owner->Object->PositionX;
        const float dy = member->PositionY - owner->Object->PositionY;
        const float projection = facing[0] * dx + facing[1] * dy;
        if (rear > projection) {
            float amount = (rear - projection) / 10.0f; // 140805898
            const float clamped = 0.0f > amount ? 0.0f : (1.0f < amount ? 1.0f : amount);
            const float reduced = (1.0f - clamped) * speed;
            result = reduced < result ? reduced : result; // MINSS reduced,result
        }
    }
    return result;
}
REIMPL_REPLACE(0x1405ab640, leaf::Team_Rear_Member_Speed_MJ);

float CollisionClass_Crowd_Cost_MJ(void* self) {
    auto* collision = static_cast<Collision_State*>(self);
    const auto frame = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    if (frame >= collision->NextUpdate) {
        collision->NextUpdate = frame + 30;
        if (collision->Objects.size() < 2) collision->Cost = 0.0f;
        else {
            auto* first = collision->Objects.First[0];
            auto* second = collision->Objects.First[1];
            float rectangle[4] = {(first->PositionX + second->PositionX) * 0.5f - 80.0f,
                                  (second->PositionY + first->PositionY) * 0.5f - 80.0f, 160.0f, 160.0f};
            game_stl::Vector<void*> output{nullptr, nullptr, nullptr};
            void* mode = game::Active_Game_Mode();
            // GameModeClass slot 71: land 1403b8080 / space 1403b8070
            // return a pointer; galactic/base 14017d070 returns null; no args.
            using Get = void* (*)(void*);
            void* system = (*static_cast<Get**>(mode))[71](mode);
            if (system) {
                using Find = void* (*)(void*, std::int32_t);
                void* index = ::leaf::Find_Element_By_Key_Int_20_Entry(system, 0x10);
                if (index) {
                    using Collect = std::uint64_t (*)(void*, std::uintptr_t, void*);
                    reimpl::original<Collect>(0x1405d7a00)(index, reinterpret_cast<std::uintptr_t>(rectangle), &output);
                    collision->Cost = static_cast<float>(output.size()) * 5.0f;
                }
            }
            if (output.First) game_stl::Deallocate_Bytes(output.First, output.capacity() * 8);
        }
    }
    return collision->Cost - static_cast<float>(static_cast<std::uint32_t>(frame - collision->StartFrame));
}
REIMPL_REPLACE(0x1405c7700, leaf::CollisionClass_Crowd_Cost_MJ);

void PlanetPerceptualEvaluatorClass_Gather_Nearby_MJ(void* self) {
    auto* evaluator = static_cast<Planet_Evaluator*>(self);
    Gather_Planets(evaluator->Object, evaluator->Candidates);
}
REIMPL_REPLACE(0x140661890, leaf::PlanetPerceptualEvaluatorClass_Gather_Nearby_MJ);
void PlanetForcePerceptualEvaluatorClass_Gather_Nearby_MJ(void* self) {
    auto* evaluator = static_cast<Planet_Force_Evaluator*>(self);
    Gather_Planets(evaluator->Object, evaluator->Candidates);
}
REIMPL_REPLACE(0x1406ddca0, leaf::PlanetForcePerceptualEvaluatorClass_Gather_Nearby_MJ);

std::uint32_t TacticalUnitAITargetLocationClass_Load_MJ(void* self, void* input) {
    auto* target = static_cast<Tactical_Target*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0 && reader->Open_Micro_Chunk()) {
            do {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 1: {
                    std::uint64_t saved = 0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(target));
                    break;
                }
                case 2: {
                    if (target->Object) {
                        // GameObjectClass / RootClass slot 1: uint32 Release(this).
                        target->Object->Release();
                        target->Object = nullptr;
                    }
                    // The notification acquires the live reference after resolution.
                    std::uint64_t saved=0;
                    const auto read = static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr)) & 1;
                    if (read && saved) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(&target->Object), 0x18, saved, 0, 0);
                    success &= read;
                    break;
                }
                case 3: {
                    std::uint64_t saved = 0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, target ? reinterpret_cast<std::uint64_t>(target->SecondaryIdentity) : 0);
                    break;
                }
                case 4: reader->Read(&target->Value, 4, nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            } while (reader->Open_Micro_Chunk());
        }
        reader->Close_Chunk();
    }
    using Pair = void (*)(void*, void*);
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x140724b10)), target);
    return success;
}
REIMPL_REPLACE(0x140724d60, leaf::TacticalUnitAITargetLocationClass_Load_MJ);
} // namespace leaf
