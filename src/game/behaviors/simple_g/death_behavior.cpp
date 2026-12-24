#include "game/behaviors/simple_g/death_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"

DeathBehaviorClass::DeathBehaviorClass() {
    // Keep the compiler-owned primary, reference-count and listener tables.
}

DeathBehaviorClass::~DeathBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14058c6e0, DeathBehaviorClass);

void* DeathBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14058cda0, DeathBehaviorClass, Get_Behavior_Interface);

void DeathBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-calls 0x140390560 only for a non-null object.
    if (object != nullptr) {
        gameobject::Create_Death_Data(object);
    }
}
REIMPL_METHOD(0x14058c740, DeathBehaviorClass, Initialize_Object);

const char* DeathBehaviorClass::Get_Name() {
    return "DeathBehaviorClass";
}
REIMPL_METHOD(0x14058cd70, DeathBehaviorClass, Get_Name);

void DeathBehaviorClass::Unknown_Slot_15() {
    // Existing native 0x14058cf90 path receives the owner and mode 2.
    leaf::Spawn_Object_Transition_Effects_ZY(this, Owner, std::int32_t{2});
}
REIMPL_METHOD(0x14058d830, DeathBehaviorClass, Unknown_Slot_15);

namespace behaviors {
BehaviorClass* Create_Death_Behavior() {
    return new DeathBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14058c750, behaviors::Create_Death_Behavior);
