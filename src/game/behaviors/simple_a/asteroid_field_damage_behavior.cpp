#include "game/behaviors/simple_a/asteroid_field_damage_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"

AsteroidFieldDamageBehaviorClass::AsteroidFieldDamageBehaviorClass() : Scan_Query(nullptr) {
    // Retain compiler-owned primary/refcount/listener tables.
}

AsteroidFieldDamageBehaviorClass::~AsteroidFieldDamageBehaviorClass() {
    // Empty in the original; the deleting form frees 0x48 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1404368c0, AsteroidFieldDamageBehaviorClass);

void* AsteroidFieldDamageBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140437140, AsteroidFieldDamageBehaviorClass, Get_Behavior_Interface);

// Existing native 0x140437310 implementation; active scanning still has
// guarded dependencies. Its owner retains the sole registration.
std::uint32_t AsteroidFieldDamageBehaviorClass::Update(GameObjectClass* object,
                                                       std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Asteroid_Field_Damage_AAK(this, object, frame));
}

const char* AsteroidFieldDamageBehaviorClass::Get_Name() {
    return "AsteroidFieldDamageBehaviorClass";
}
REIMPL_METHOD(0x140437130, AsteroidFieldDamageBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_AsteroidFieldDamage_Behavior() {
    return new AsteroidFieldDamageBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404370d0, behaviors::Create_AsteroidFieldDamage_Behavior);
