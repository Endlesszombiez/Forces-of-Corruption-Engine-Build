#include "game/behaviors/simple/harass_behavior.hpp"

HarassBehaviorClass::HarassBehaviorClass() = default;

HarassBehaviorClass::~HarassBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14058d860, HarassBehaviorClass);

void* HarassBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14058d920, HarassBehaviorClass, Get_Behavior_Interface);

const char* HarassBehaviorClass::Get_Name() {
    return "HarassBehaviorClass";
}
REIMPL_METHOD(0x14058d910, HarassBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Harass_Behavior() {
    return new HarassBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14058d8c0, behaviors::Create_Harass_Behavior);
