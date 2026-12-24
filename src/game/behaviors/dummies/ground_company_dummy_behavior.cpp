#include "game/behaviors/dummies/ground_company_dummy_behavior.hpp"

GroundCompanyDummyBehaviorClass::GroundCompanyDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* GroundCompanyDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2760, GroundCompanyDummyBehaviorClass, Get_Behavior_Interface);

const char* GroundCompanyDummyBehaviorClass::Get_Name() {
    return "GroundCompanyDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c27e0, GroundCompanyDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Ground_Company_Dummy_Behavior() {
    return new GroundCompanyDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2780, behaviors::Create_Ground_Company_Dummy_Behavior);
