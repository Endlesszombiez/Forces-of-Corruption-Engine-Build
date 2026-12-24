#include "game/behaviors/simple_f/production_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"

ProductionBehaviorClass::ProductionBehaviorClass() {
    // Native primary, reference and listener tables.
}

ProductionBehaviorClass::~ProductionBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1403fff10, ProductionBehaviorClass);

void* ProductionBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140401c50, ProductionBehaviorClass, Get_Behavior_Interface);

std::uint32_t ProductionBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: forwards to the original 0x140402840. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Production_Queues_AAK(this, object, frame));
}

void ProductionBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // The original tail-jumps to 0x140390ca0 when the object is not null.
    if (object == nullptr) return;
    gameobject::Create_Production_Data(object);
}
REIMPL_METHOD(0x140400f20, ProductionBehaviorClass, Initialize_Object);

const char* ProductionBehaviorClass::Get_Name() {
    return "ProductionBehaviorClass";
}
REIMPL_METHOD(0x140401950, ProductionBehaviorClass, Get_Name);

void ProductionBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded jmp to BehaviorClass::Attach_To_Object (0x1404c2f90); not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Production_Behavior() {
    return new ProductionBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140401610, behaviors::Create_Production_Behavior);
