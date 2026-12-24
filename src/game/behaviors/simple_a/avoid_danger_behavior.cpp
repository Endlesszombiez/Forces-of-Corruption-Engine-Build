#include "game/behaviors/simple_a/avoid_danger_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"

AvoidDangerBehaviorClass::AvoidDangerBehaviorClass() = default;

AvoidDangerBehaviorClass::~AvoidDangerBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14058e2a0, AvoidDangerBehaviorClass);

void* AvoidDangerBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14058e360, AvoidDangerBehaviorClass, Get_Behavior_Interface);

// Not recovered (0x14058e8e0 calls many unrecovered helpers). Forwards to the
// original and is deliberately not registered.
std::uint32_t AvoidDangerBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Avoid_Danger_ABR(this, object, frame));
}

const char* AvoidDangerBehaviorClass::Get_Name() {
    return "AvoidDangerBehaviorClass";
}
REIMPL_METHOD(0x14058e350, AvoidDangerBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Avoid_Danger_Behavior() {
    return new AvoidDangerBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14058e300, behaviors::Create_Avoid_Danger_Behavior);
