#include "game/behaviors/simple_a/guard_spawn_house_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"

GuardSpawnHouseBehaviorClass::GuardSpawnHouseBehaviorClass() = default;

GuardSpawnHouseBehaviorClass::~GuardSpawnHouseBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140632700, GuardSpawnHouseBehaviorClass);

void* GuardSpawnHouseBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1406327c0, GuardSpawnHouseBehaviorClass, Get_Behavior_Interface);

// Not recovered (0x140632af0 uses unrecovered spatial queries and checks).
// Forwards to the original; not registered.
std::uint32_t GuardSpawnHouseBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Return_To_Destination_AAB(this, object, frame));
}

const char* GuardSpawnHouseBehaviorClass::Get_Name() {
    return "GuardSpawnHouseBehaviorClass";
}
REIMPL_METHOD(0x1406327b0, GuardSpawnHouseBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Guard_Spawn_House_Behavior() {
    return new GuardSpawnHouseBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140632760, behaviors::Create_Guard_Spawn_House_Behavior);
