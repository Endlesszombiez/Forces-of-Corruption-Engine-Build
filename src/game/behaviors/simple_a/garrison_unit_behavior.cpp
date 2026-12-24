#include "game/behaviors/simple_a/garrison_unit_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"

GarrisonUnitBehaviorClass::GarrisonUnitBehaviorClass() : Unknown40(nullptr), Unknown48(nullptr) {
}

GarrisonUnitBehaviorClass::~GarrisonUnitBehaviorClass() {
    // Empty in the original: the two pointer fields are not released here.
    // The deleting form frees 0x50 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140443270, GarrisonUnitBehaviorClass);

void* GarrisonUnitBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140443a80, GarrisonUnitBehaviorClass, Get_Behavior_Interface);

// Not recovered (0x140443ff0 calls many unrecovered helpers). Forwards to the
// original; not registered.
std::uint32_t GarrisonUnitBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Garrison_State_ZW(this, object, frame));
}

const char* GarrisonUnitBehaviorClass::Get_Name() {
    return "GarrisonUnitBehaviorClass";
}
REIMPL_METHOD(0x140443a70, GarrisonUnitBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Garrison_Unit_Behavior() {
    return new GarrisonUnitBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404436a0, behaviors::Create_Garrison_Unit_Behavior);
