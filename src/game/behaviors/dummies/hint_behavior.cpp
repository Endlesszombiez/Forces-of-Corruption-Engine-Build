#include "game/behaviors/dummies/hint_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/foundation/memory.hpp"
#include <new>

HintBehaviorClass::HintBehaviorClass() {
    // Compiler-owned primary, reference and listener tables.
}

void* HintBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2be0, HintBehaviorClass, Get_Behavior_Interface);

void HintBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: a null object is ignored, otherwise the
    // unrecovered helper 0x1403908e0 runs on it.
    if (object != nullptr) gameobject::Create_Hint_Data(object);
}
REIMPL_METHOD(0x140630cd0, HintBehaviorClass, Initialize_Object);

const char* HintBehaviorClass::Get_Name() {
    return "HintBehaviorClass";
}
REIMPL_METHOD(0x1404c2c60, HintBehaviorClass, Get_Name);

void HintBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_Hint_Behavior() {
    void* memory=foundation::Allocate(sizeof(HintBehaviorClass));
    try{return ::new(memory)HintBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2c00, behaviors::Create_Hint_Behavior);
