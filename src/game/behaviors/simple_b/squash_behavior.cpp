#include "game/behaviors/simple_b/squash_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"

SquashBehaviorClass::SquashBehaviorClass() = default;

SquashBehaviorClass::~SquashBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140629ed0, SquashBehaviorClass);

void* SquashBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140629f90, SquashBehaviorClass, Get_Behavior_Interface);

std::uint32_t SquashBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: runs the original body (not registered).
    return static_cast<std::uint32_t>(leaf::Update_Crush_Collisions_AAD(this, object, frame));
}

const char* SquashBehaviorClass::Get_Name() {
    return "SquashBehaviorClass";
}
REIMPL_METHOD(0x140629f80, SquashBehaviorClass, Get_Name);

void SquashBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Squash_Behavior() {
    return new SquashBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140629f30, behaviors::Create_Squash_Behavior);
