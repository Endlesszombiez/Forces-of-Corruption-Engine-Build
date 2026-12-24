#include "game/behaviors/indigenous_registry.hpp"
#include "game/behaviors/simple_c/indigenous_unit_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_abo/leaf_api_abo.hpp"

IndigenousUnitBehaviorClass::IndigenousUnitBehaviorClass() = default;

IndigenousUnitBehaviorClass::~IndigenousUnitBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140621780, IndigenousUnitBehaviorClass);

void* IndigenousUnitBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    // Folded with another class at 0x140621860; not registered.
    return id == kBehaviorType ? this : nullptr;
}

std::int32_t IndigenousUnitBehaviorClass::Get_Update_Period() {
    // Folded with two other behaviors at 0x140621840: 1 when the owner exists and
    // bit 2 of the byte at +0x3a1 is set, else 30. Not registered.
    auto* owner = reinterpret_cast<const std::uint8_t*>(Owner);
    if (owner != nullptr && (owner[0x3a1] & 2) != 0) return 1;
    return 30;
}

std::uint32_t IndigenousUnitBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::IndigenousUnitBehaviorClass_Update_ABO(this, object, frame));
}

const char* IndigenousUnitBehaviorClass::Get_Name() {
    return "IndigenousUnitBehaviorClass";
}
REIMPL_METHOD(0x140621830, IndigenousUnitBehaviorClass, Get_Name);

// 0x140621870. Base attach, then the object is appended to a global pool at
// 0x140a442b0 (count at 0x140a442b8, capacity wanted at 0x140a442bc). When the
// count reaches the wanted size the pool object at 0x140a442a8 grows first, by
// max(wanted / 10, 10) + wanted, the same rule as the registry vectors.
void IndigenousUnitBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    behaviors::Indigenous_Units().Append(object);
}
REIMPL_METHOD(0x140621870, IndigenousUnitBehaviorClass, Attach_To_Object);

void IndigenousUnitBehaviorClass::Unknown_Slot_15() {
    auto key=reinterpret_cast<std::uint64_t>(Owner);
    leaf::Remove_First_Vector_Pointer_BV(&behaviors::Indigenous_Units().Objects,&key);
}

namespace behaviors {
BehaviorClass* Create_IndigenousUnit_Behavior() {
    return new IndigenousUnitBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406217e0, behaviors::Create_IndigenousUnit_Behavior);
