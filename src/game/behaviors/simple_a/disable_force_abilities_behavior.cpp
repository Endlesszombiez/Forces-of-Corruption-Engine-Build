#include "game/behaviors/simple_a/disable_force_abilities_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"

DisableForceAbilitiesBehaviorClass::DisableForceAbilitiesBehaviorClass() = default;

DisableForceAbilitiesBehaviorClass::~DisableForceAbilitiesBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140636190, DisableForceAbilitiesBehaviorClass);

void* DisableForceAbilitiesBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140636250, DisableForceAbilitiesBehaviorClass, Get_Behavior_Interface);

// Not recovered (0x140636260 uses a spatial query and a per-owner loop with
// unrecovered helpers). Forwards to the original; not registered.
std::uint32_t DisableForceAbilitiesBehaviorClass::Update(GameObjectClass* object,
                                                         std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Refresh_Nearby_Abilities_VW(this, object, frame));
}

const char* DisableForceAbilitiesBehaviorClass::Get_Name() {
    return "DisableForceAbilitiesBehaviorClass";
}
REIMPL_METHOD(0x140636240, DisableForceAbilitiesBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Disable_Force_Abilities_Behavior() {
    return new DisableForceAbilitiesBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406361f0, behaviors::Create_Disable_Force_Abilities_Behavior);
