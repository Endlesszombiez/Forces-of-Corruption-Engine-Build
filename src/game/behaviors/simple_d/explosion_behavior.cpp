#include "game/behaviors/simple_d/explosion_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"

ExplosionBehaviorClass::ExplosionBehaviorClass() = default;

ExplosionBehaviorClass::~ExplosionBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140622380, ExplosionBehaviorClass);

void* ExplosionBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}

std::uint32_t ExplosionBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Same body as the shared copy at 0x140622470 (Shared_Idle_Update in
    // shared_slots.cpp). Nothing else happens, not even the base scheduling.
    (void)object;
    (void)frame;
    return kUpdateResult;
}

const char* ExplosionBehaviorClass::Get_Name() {
    return "ExplosionBehaviorClass";
}
REIMPL_METHOD(0x140622430, ExplosionBehaviorClass, Get_Name);

void ExplosionBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Attach, then the original's two helpers on the object. The last one is
    // a tail jump, so its result is this slot's result (void).
    BehaviorClass::Attach_To_Object(object);
    leaf::Move_Nearby_Squads_Outward_AAK(object);
    leaf::Apply_Nearby_Reaction_Animations_YL(object);
}
REIMPL_METHOD(0x140622440, ExplosionBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_Explosion_Behavior() {
    return new ExplosionBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406223e0, behaviors::Create_Explosion_Behavior);
