#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/behaviors/indigenous_registry.hpp"
#include "game/behaviors/simple_h/spawn_indigenous_units_behavior.hpp"

#include <cstdint>

#include <windows.h>

#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

namespace {
// The owner's frame counter: owner->+0x2b8 -> +0x20 -> int at +0x10
// (as behavior_base.cpp's owner_frame).
std::int32_t owner_frame(GameObjectClass* owner) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    return *reinterpret_cast<std::int32_t*>(level2 + 0x10);
}
}  // namespace

SpawnIndigenousUnitsBehaviorClass::SpawnIndigenousUnitsBehaviorClass() = default;

SpawnIndigenousUnitsBehaviorClass::~SpawnIndigenousUnitsBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140530fa0, SpawnIndigenousUnitsBehaviorClass);

void* SpawnIndigenousUnitsBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1405315d0, SpawnIndigenousUnitsBehaviorClass, Get_Behavior_Interface);

std::uint32_t SpawnIndigenousUnitsBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::SquadronSpawner_Update_AAU(this, object, frame));
}

// 0x1405313d0. Creates the data, then appends the object to the global pool
// at 0x140a43688 (a DynamicVectorClass layout: data at +0x08, count at +0x10,
// capacity word at +0x14). The pool grows first when its count reaches the
// capacity, by max(capacity / 10, 10) + capacity, the same rule as the other
// registry vectors (see indigenous_unit_behavior.cpp).
void SpawnIndigenousUnitsBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Spawn_Indigenous_Units_Data(object);
    behaviors::Indigenous_Spawners().Append(object);
}
REIMPL_METHOD(0x1405313d0, SpawnIndigenousUnitsBehaviorClass, Initialize_Object);

const char* SpawnIndigenousUnitsBehaviorClass::Get_Name() {
    return "SpawnIndigenousUnitsBehaviorClass";
}
REIMPL_METHOD(0x1405315c0, SpawnIndigenousUnitsBehaviorClass, Get_Name);

// 0x1405316e0. Base attach, then the object's data record at +0x120 (the
// data block from Create_Spawn_Indigenous_Units_Data) has its buffer at +0x10
// released (HeapFree when the flags word at +0x1c has bit 31 set, else
// operator delete), the buffer and count reset, the flags word keeping only
// bit 31, and the frame counter stored at +0x20.
void SpawnIndigenousUnitsBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x120);
    void* buffer = *reinterpret_cast<void**>(record + 0x10);
    if (buffer != nullptr) {
        auto* flags = reinterpret_cast<std::uint32_t*>(record + 0x1c);
        if ((*flags & 0x80000000u) == 0) {
            reimpl::call<void>(0x140769c94, buffer);  // operator delete
        } else {
            HeapFree(GetProcessHeap(), 0, buffer);
        }
        *flags &= 0x80000000u;
        *reinterpret_cast<void**>(record + 0x10) = nullptr;
        *reinterpret_cast<std::int32_t*>(record + 0x18) = 0;
    }
    *reinterpret_cast<std::int32_t*>(record + 0x20) = owner_frame(object);
}
REIMPL_METHOD(0x1405316e0, SpawnIndigenousUnitsBehaviorClass, Attach_To_Object);

void SpawnIndigenousUnitsBehaviorClass::Unknown_Slot_11(GameObjectClass* object) {
    leaf::Spawn_Indigenous_Owner_ZU(this,object);
}
void SpawnIndigenousUnitsBehaviorClass::Unknown_Slot_15() {
    // Slot 15 runs before the behavior loses its owner, including when
    // a tactical load discards the temporary map objects.
    leaf::Remove_Global_Pointer_QX(this,Owner);
}
void SpawnIndigenousUnitsBehaviorClass::On_Signal_40(GameObjectClass* owner,void* sender) {
    leaf::Remove_Owner_List_Object_RC(this,owner,sender);
}

namespace behaviors {
BehaviorClass* Create_SpawnIndigenousUnits_Behavior() {
    return new SpawnIndigenousUnitsBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140531450, behaviors::Create_SpawnIndigenousUnits_Behavior);
