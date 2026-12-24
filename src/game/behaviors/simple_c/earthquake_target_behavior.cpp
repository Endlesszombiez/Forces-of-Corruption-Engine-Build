#include "game/behaviors/simple_c/earthquake_target_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

EarthquakeTargetBehaviorClass::EarthquakeTargetBehaviorClass() = default;

EarthquakeTargetBehaviorClass::~EarthquakeTargetBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140632e50, EarthquakeTargetBehaviorClass);

void* EarthquakeTargetBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1406331a0, EarthquakeTargetBehaviorClass, Get_Behavior_Interface);

std::uint32_t EarthquakeTargetBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Fade_Behavior_AAE(this, object, frame));
}

void EarthquakeTargetBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Earthquake_Target_Data(object);
}
REIMPL_METHOD(0x140633090, EarthquakeTargetBehaviorClass, Initialize_Object);

const char* EarthquakeTargetBehaviorClass::Get_Name() {
    return "EarthquakeTargetBehaviorClass";
}
REIMPL_METHOD(0x140633190, EarthquakeTargetBehaviorClass, Get_Name);

void EarthquakeTargetBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_EarthquakeTarget_Behavior() {
    return new EarthquakeTargetBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406330a0, behaviors::Create_EarthquakeTarget_Behavior);
