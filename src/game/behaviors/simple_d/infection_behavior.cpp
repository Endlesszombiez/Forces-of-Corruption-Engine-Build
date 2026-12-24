#include "game/behaviors/simple_d/infection_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

InfectionBehaviorClass::InfectionBehaviorClass() = default;

InfectionBehaviorClass::~InfectionBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140636a00, InfectionBehaviorClass);

void* InfectionBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140636ad0, InfectionBehaviorClass, Get_Behavior_Interface);

std::uint32_t InfectionBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: forwards to the original 0x140636e80. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Infection_AAU(this, object, frame));
}

void InfectionBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: forwards a non-null object to 0x140390980.
    if (object != nullptr) gameobject::Create_Infection_Data(object);
}
REIMPL_METHOD(0x140636a60, InfectionBehaviorClass, Initialize_Object);

const char* InfectionBehaviorClass::Get_Name() {
    return "InfectionBehaviorClass";
}
REIMPL_METHOD(0x140636ac0, InfectionBehaviorClass, Get_Name);

void InfectionBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Infection_Behavior() {
    return new InfectionBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140636a70, behaviors::Create_Infection_Behavior);
