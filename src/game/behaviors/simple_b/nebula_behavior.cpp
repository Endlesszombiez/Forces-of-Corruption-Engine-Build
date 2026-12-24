#include "game/behaviors/simple_b/nebula_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"

NebulaBehaviorClass::NebulaBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

NebulaBehaviorClass::~NebulaBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140437640, NebulaBehaviorClass);

void* NebulaBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140437990, NebulaBehaviorClass, Get_Behavior_Interface);

std::uint32_t NebulaBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Reuse the native ZB implementation; its remaining dependencies are guarded.
    return static_cast<std::uint32_t>(leaf::Update_Nebula_Behavior_ZB(this, object, frame));
}

const char* NebulaBehaviorClass::Get_Name() {
    return "NebulaBehaviorClass";
}
REIMPL_METHOD(0x140437980, NebulaBehaviorClass, Get_Name);

void NebulaBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Nebula_Behavior() {
    return new NebulaBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404376a0, behaviors::Create_Nebula_Behavior);
