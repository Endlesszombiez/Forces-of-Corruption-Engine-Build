#include "game/behaviors/simple_c/buzz_droids_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"

BuzzDroidsBehaviorClass::BuzzDroidsBehaviorClass() = default;

BuzzDroidsBehaviorClass::~BuzzDroidsBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140637470, BuzzDroidsBehaviorClass);

void* BuzzDroidsBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140637990, BuzzDroidsBehaviorClass, Get_Behavior_Interface);

std::uint32_t BuzzDroidsBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Movement_Damage_AAI(this, object, frame));
}

void BuzzDroidsBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Buzz_Droids_Data(object);
}
REIMPL_METHOD(0x1406374d0, BuzzDroidsBehaviorClass, Initialize_Object);

const char* BuzzDroidsBehaviorClass::Get_Name() {
    return "BuzzDroidsBehaviorClass";
}
REIMPL_METHOD(0x140637530, BuzzDroidsBehaviorClass, Get_Name);

void BuzzDroidsBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_BuzzDroids_Behavior() {
    return new BuzzDroidsBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406374e0, behaviors::Create_BuzzDroids_Behavior);
