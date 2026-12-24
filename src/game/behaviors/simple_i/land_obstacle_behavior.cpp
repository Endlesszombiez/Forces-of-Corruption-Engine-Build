#include "game/behaviors/simple_i/land_obstacle_behavior.hpp"

#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"

LandObstacleBehaviorClass::LandObstacleBehaviorClass() = default;

LandObstacleBehaviorClass::~LandObstacleBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1404f8740, LandObstacleBehaviorClass);

void* LandObstacleBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404f8870, LandObstacleBehaviorClass, Get_Behavior_Interface);

std::int32_t LandObstacleBehaviorClass::Get_Update_Period() {
    // The owner's +0x208 record; a nonzero byte at its +8 gives period 0.
    if (Owner != nullptr) {
        auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
        auto* record = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x208);
        if (record != nullptr && *(record + 8) != 0) return 0;
    }
    return 1;
}
REIMPL_METHOD(0x1404f8840, LandObstacleBehaviorClass, Get_Update_Period);

std::uint32_t LandObstacleBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // The original takes no arguments and reads the owner itself, so the
    // placeholder's object and frame are ignored. It does not call the base
    // Update, so it neither schedules the next update nor returns kUpdateResult.
    (void)object;
    (void)frame;
    if (Owner != nullptr) {
        auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
        auto* record = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x208);
        if (record != nullptr && *(record + 8) == 0) {
            leaf::Mark_Object_Terrain_ZQ(this, Owner);
        }
    }
    return 0;
}
REIMPL_METHOD(0x1404f90c0, LandObstacleBehaviorClass, Update);

void LandObstacleBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Land_Obstacle_Data(object);
}
REIMPL_METHOD(0x1404f87a0, LandObstacleBehaviorClass, Initialize_Object);

const char* LandObstacleBehaviorClass::Get_Name() {
    return "LandObstacleBehaviorClass";
}
REIMPL_METHOD(0x1404f8830, LandObstacleBehaviorClass, Get_Name);

void LandObstacleBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // A null object does nothing; otherwise the original tail-jumps to the
    // base Attach_To_Object (0x1404c2f90).
    if (object != nullptr) BehaviorClass::Attach_To_Object(object);
}
REIMPL_METHOD(0x1404f8880, LandObstacleBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_LandObstacle_Behavior() {
    return new LandObstacleBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404f87b0, behaviors::Create_LandObstacle_Behavior);
