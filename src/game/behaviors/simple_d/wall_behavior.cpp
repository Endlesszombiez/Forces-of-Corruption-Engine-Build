#include "game/behaviors/simple_d/wall_behavior.hpp"

#include <cstdint>

WallBehaviorClass::WallBehaviorClass() = default;

WallBehaviorClass::~WallBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140628d60, WallBehaviorClass);

void* WallBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140628e50, WallBehaviorClass, Get_Behavior_Interface);

std::uint32_t WallBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Same body as the folded "return 0" at 0x14017d070 (Return_Zero in
    // folded_stubs.cpp). Not registered here.
    (void)object;
    (void)frame;
    return 0;
}

const char* WallBehaviorClass::Get_Name() {
    return "WallBehaviorClass";
}
REIMPL_METHOD(0x140628e40, WallBehaviorClass, Get_Name);

void WallBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0); registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Wall_Behavior() {
    return new WallBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140628dc0, behaviors::Create_Wall_Behavior);
