#include "game/behaviors/dummies/destroy_after_bombing_run_dummy_behavior.hpp"

DestroyAfterBombingRunDummyBehaviorClass::DestroyAfterBombingRunDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* DestroyAfterBombingRunDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2880, DestroyAfterBombingRunDummyBehaviorClass, Get_Behavior_Interface);

const char* DestroyAfterBombingRunDummyBehaviorClass::Get_Name() {
    return "DestroyAfterBombingRunDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2900, DestroyAfterBombingRunDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Destroy_After_Bombing_Run_Dummy_Behavior() {
    return new DestroyAfterBombingRunDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c28a0, behaviors::Create_Destroy_After_Bombing_Run_Dummy_Behavior);
