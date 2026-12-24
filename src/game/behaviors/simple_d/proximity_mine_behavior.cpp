#include "game/audio/sfx_manager.hpp"
#include "game/behaviors/simple_d/proximity_mine_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"

ProximityMineBehaviorClass::ProximityMineBehaviorClass() = default;

ProximityMineBehaviorClass::~ProximityMineBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406370b0, ProximityMineBehaviorClass);

void* ProximityMineBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140637180, ProximityMineBehaviorClass, Get_Behavior_Interface);

std::uint32_t ProximityMineBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Unlike most behaviors this does not call the base update: it returns
    // 0x80650002 when the owner or its record at +0x220 is missing.
    if (object == nullptr) return 0x80650002;
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* timer = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x220);
    if (timer == nullptr) return 0x80650002;
    // Flags byte at +0x3a0: any of bit 6, bit 7 or bit 1 set skips the work.
    const std::uint8_t flags = object_bytes[0x3a0];
    if ((flags & 0x40) != 0 || static_cast<std::int8_t>(flags) < 0 || (flags & 0x02) != 0) {
        return kUpdateResult;
    }
    // The counter at timer+8 is compared as a signed value. Equal means the
    // trigger frame: the original calls 0x1402d5320 with the global at
    // 0x140b27e60, the record's pointer at +0x10, the object, 0.0 and false.
    auto* counter = reinterpret_cast<std::int32_t*>(timer + 0x8);
    if (*counter > frame) return kUpdateResult;
    if (*counter == frame) {
        leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<std::uint8_t,0x0>(),
                           *reinterpret_cast<void**>(timer + 0x10), object, 0.0f, false);
    }
    // Every fifth frame (unsigned remainder) the mine's check runs (not recovered).
    if (static_cast<std::uint32_t>(frame) % 5u == 0) {
        leaf::Check_Proximity_Death_ZZ(this, object, frame);
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x1406373b0, ProximityMineBehaviorClass, Update);

void ProximityMineBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: forwards a non-null object to 0x140390d40.
    if (object != nullptr) gameobject::Create_Proximity_Mine_Data(object);
}
REIMPL_METHOD(0x140637110, ProximityMineBehaviorClass, Initialize_Object);

const char* ProximityMineBehaviorClass::Get_Name() {
    return "ProximityMineBehaviorClass";
}
REIMPL_METHOD(0x140637170, ProximityMineBehaviorClass, Get_Name);

void ProximityMineBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0); registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Proximity_Mine_Behavior() {
    return new ProximityMineBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140637120, behaviors::Create_Proximity_Mine_Behavior);
