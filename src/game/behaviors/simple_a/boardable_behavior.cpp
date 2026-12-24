#include "game/behaviors/simple_a/boardable_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

BoardableBehaviorClass::BoardableBehaviorClass() = default;

void* BoardableBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140637f40, BoardableBehaviorClass, Get_Behavior_Interface);

void BoardableBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // The original is a tail jump to 0x140390320 with the object as its only
    // argument; there is no null check here.
    gameobject::Create_Boardable_Data(object);
}
REIMPL_METHOD(0x140637ed0, BoardableBehaviorClass, Initialize_Object);

const char* BoardableBehaviorClass::Get_Name() {
    return "BoardableBehaviorClass";
}
REIMPL_METHOD(0x140637f30, BoardableBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Boardable_Behavior() {
    return new BoardableBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140637ee0, behaviors::Create_Boardable_Behavior);
