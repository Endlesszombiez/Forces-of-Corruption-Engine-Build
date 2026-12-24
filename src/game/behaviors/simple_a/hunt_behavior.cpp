#include "game/foundation/memory.hpp"
#include <new>
#include "game/behaviors/simple_a/hunt_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"

HuntBehaviorClass::HuntBehaviorClass() {
    // Keep compiler-owned primary/reference/listener tables.
}

HuntBehaviorClass::~HuntBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140627c80, HuntBehaviorClass);

void* HuntBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1406287f0, HuntBehaviorClass, Get_Behavior_Interface);

// Preserve the existing native hunt update, including its counter gate.
std::uint32_t HuntBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Move_Away_From_Enemy_ZZ(this, object, frame));
}

const char* HuntBehaviorClass::Get_Name() {
    return "HuntBehaviorClass";
}
REIMPL_METHOD(0x1406287e0, HuntBehaviorClass, Get_Name);

void HuntBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_Hunt_Behavior() {
    void* memory=foundation::Allocate(sizeof(HuntBehaviorClass));
    HuntBehaviorClass* behavior;
    try{behavior=::new(memory)HuntBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
    // The factory counts the new behavior up once (BehaviorClass::Count_Up,
    // 0x1404c30b0, called directly rather than through the vtable).
    behavior->BehaviorClass::Count_Up();
    return behavior;
}
}  // namespace behaviors
REIMPL_REPLACE(0x140627ce0, behaviors::Create_Hunt_Behavior);
