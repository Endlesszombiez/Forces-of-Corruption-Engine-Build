#include "game/behaviors/dummies/marker_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/foundation/memory.hpp"
#include <new>

MarkerBehaviorClass::MarkerBehaviorClass() {
    // Compiler-owned primary, reference and listener tables.
}

void* MarkerBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2260, MarkerBehaviorClass, Get_Behavior_Interface);

void MarkerBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: a null object is ignored, otherwise the
    // unrecovered helper 0x140390b70 runs on it.
    if (object != nullptr) gameobject::Create_Marker_Data(object);
}
REIMPL_METHOD(0x140628d30, MarkerBehaviorClass, Initialize_Object);

const char* MarkerBehaviorClass::Get_Name() {
    return "MarkerBehaviorClass";
}
REIMPL_METHOD(0x1404c22e0, MarkerBehaviorClass, Get_Name);

void MarkerBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_Marker_Behavior() {
    void* memory=foundation::Allocate(sizeof(MarkerBehaviorClass));
    try{return ::new(memory)MarkerBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2280, behaviors::Create_Marker_Behavior);
