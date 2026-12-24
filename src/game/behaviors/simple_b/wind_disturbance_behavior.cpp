#include "game/behaviors/simple_b/wind_disturbance_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"

WindDisturbanceBehaviorClass::WindDisturbanceBehaviorClass() = default;

WindDisturbanceBehaviorClass::~WindDisturbanceBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140624710, WindDisturbanceBehaviorClass);

void* WindDisturbanceBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1406247d0, WindDisturbanceBehaviorClass, Get_Behavior_Interface);

std::uint32_t WindDisturbanceBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: runs the original body (not registered).
    return static_cast<std::uint32_t>(leaf::Update_Attachment_Draw_TN(this, object, frame));
}

const char* WindDisturbanceBehaviorClass::Get_Name() {
    return "WindDisturbanceBehaviorClass";
}
REIMPL_METHOD(0x1406247c0, WindDisturbanceBehaviorClass, Get_Name);

void WindDisturbanceBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Wind_Disturbance_Behavior() {
    return new WindDisturbanceBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140624770, behaviors::Create_Wind_Disturbance_Behavior);
