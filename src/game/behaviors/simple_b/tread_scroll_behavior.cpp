#include "game/behaviors/simple_b/tread_scroll_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"

TreadScrollBehaviorClass::TreadScrollBehaviorClass() {
    Unknown40 = 0;
    Unknown48 = 0;
    Unknown50 = -1;
    Unknown58 = 0;
    Unknown60 = 0;
    Unknown68 = 10.0f;
    Unknown6C = -1;
    Unknown70 = -1;
}

TreadScrollBehaviorClass::~TreadScrollBehaviorClass() {
    // Empty in the original; the deleting form frees 0x78 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140629660, TreadScrollBehaviorClass);

void* TreadScrollBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140629750, TreadScrollBehaviorClass, Get_Behavior_Interface);

std::uint32_t TreadScrollBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: runs the original body (not registered).
    return static_cast<std::uint32_t>(leaf::TreadScrollBehaviorClass_Update_PX(this, object, frame));
}

const char* TreadScrollBehaviorClass::Get_Name() {
    return "TreadScrollBehaviorClass";
}
REIMPL_METHOD(0x140629740, TreadScrollBehaviorClass, Get_Name);

void TreadScrollBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

void TreadScrollBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Tread_Scroll_Behavior() {
    return new TreadScrollBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406296c0, behaviors::Create_Tread_Scroll_Behavior);
