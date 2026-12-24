#include "game/behaviors/simple_c/cash_point_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"

CashPointBehaviorClass::CashPointBehaviorClass() = default;

CashPointBehaviorClass::~CashPointBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140621280, CashPointBehaviorClass);

void* CashPointBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140621360, CashPointBehaviorClass, Get_Behavior_Interface);

std::uint32_t CashPointBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: forwards to the original 0x140621370. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Cash_Point_ZX(this, object, frame));
}

void CashPointBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-calls 0x140390470 only for an object whose field at +0x198 is null.
    if (object != nullptr &&
        *reinterpret_cast<std::uintptr_t*>(reinterpret_cast<std::uint8_t*>(object) + 0x198) == 0) {
        gameobject::Create_Cash_Point_Data(object);
    }
}
REIMPL_METHOD(0x1406212e0, CashPointBehaviorClass, Initialize_Object);

const char* CashPointBehaviorClass::Get_Name() {
    return "CashPointBehaviorClass";
}
REIMPL_METHOD(0x140621350, CashPointBehaviorClass, Get_Name);

void CashPointBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_CashPoint_Behavior() {
    return new CashPointBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140621300, behaviors::Create_CashPoint_Behavior);
