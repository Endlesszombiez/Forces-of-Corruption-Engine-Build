#include "game/behaviors/simple_c/bomb_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

BombBehaviorClass::BombBehaviorClass() = default;

BombBehaviorClass::~BombBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14058efd0, BombBehaviorClass);

void* BombBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14058f200, BombBehaviorClass, Get_Behavior_Interface);

std::uint32_t BombBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Death_Behavior_AAE(this, object, frame));
}

void BombBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Bomb_Data(object);
}
REIMPL_METHOD(0x14058f190, BombBehaviorClass, Initialize_Object);

const char* BombBehaviorClass::Get_Name() {
    return "BombBehaviorClass";
}
REIMPL_METHOD(0x14058f1f0, BombBehaviorClass, Get_Name);

void BombBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Bomb_Behavior() {
    return new BombBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14058f1a0, behaviors::Create_Bomb_Behavior);
