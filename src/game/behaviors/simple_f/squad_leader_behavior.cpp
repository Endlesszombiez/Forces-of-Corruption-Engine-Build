#include "game/behaviors/squad_leader_runtime.hpp"
#include "game/behaviors/simple_f/squad_leader_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/datapack/dp_c/squad_leader_data_pack.hpp"

SquadLeaderBehaviorClass::SquadLeaderBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

SquadLeaderBehaviorClass::~SquadLeaderBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1405c3be0, SquadLeaderBehaviorClass);

std::uint32_t SquadLeaderBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    // The record at object->+0xe0 is a 0x18-byte-entry table: +0x10 base, +0x20
    // next index, +0x24 a "wrapped" flag.
    auto* record = *reinterpret_cast<std::uint8_t**>(object_bytes + 0xe0);
    BehaviorClass::Update(object, frame);
    // object->+0x2b8 -> +0x20 is an interface whose vtable slot 28 returns a state;
    // only state 2 writes an entry.
    auto* level1 = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    void** vtable = *reinterpret_cast<void***>(level2);
    auto state_of = reinterpret_cast<std::int32_t (*)(void*)>(vtable[28]);
    if (state_of(level2) == 2) {
        auto* table = *reinterpret_cast<std::uint8_t**>(record + 0x10);
        auto* entry_index = reinterpret_cast<std::int32_t*>(record + 0x20);
        auto* entry = table + static_cast<std::int64_t>(*entry_index) * 0x18;
        if (entry != nullptr) {
            // Six dwords copied from the owning object (this->Owner) at +0x78..+0x8c.
            auto* source = reinterpret_cast<std::uint8_t*>(Owner);
            auto* words = reinterpret_cast<std::int32_t*>(entry);
            words[0] = *reinterpret_cast<std::int32_t*>(source + 0x78);
            words[1] = *reinterpret_cast<std::int32_t*>(source + 0x7c);
            words[2] = *reinterpret_cast<std::int32_t*>(source + 0x80);
            words[3] = *reinterpret_cast<std::int32_t*>(source + 0x84);
            words[4] = *reinterpret_cast<std::int32_t*>(source + 0x88);
            words[5] = *reinterpret_cast<std::int32_t*>(source + 0x8c);
            *entry_index += 1;
            if (*entry_index >= behaviors::Squad_Leader_Trail_Size()) {
                *entry_index = 0;
                *(record + 0x24) = 1;
            }
        }
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x1405c41d0, SquadLeaderBehaviorClass, Update);

void SquadLeaderBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // The original tail-jumps to 0x140390f20 when the object is not null.
    if (object == nullptr) return;
    gameobject::Create_Squad_Leader_Data(object);
}
REIMPL_METHOD(0x1405c3ca0, SquadLeaderBehaviorClass, Initialize_Object);

void* SquadLeaderBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1405c4170, SquadLeaderBehaviorClass, Get_Behavior_Interface);

const char* SquadLeaderBehaviorClass::Get_Name() {
    return "SquadLeaderBehaviorClass";
}
REIMPL_METHOD(0x1405c3d00, SquadLeaderBehaviorClass, Get_Name);

void SquadLeaderBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    auto* record = object->SquadLeaderData;
    if (record == nullptr) return;
    record->Value20 = 0;
    Resize_Squad_Leader_Trail(&record->Trail, static_cast<std::uint32_t>(behaviors::Squad_Leader_Trail_Size()), 1, 1);
    record->Flag24 = false;
}
REIMPL_METHOD(0x1405c4180, SquadLeaderBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_SquadLeader_Behavior() {
    return new SquadLeaderBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1405c3cb0, behaviors::Create_SquadLeader_Behavior);
