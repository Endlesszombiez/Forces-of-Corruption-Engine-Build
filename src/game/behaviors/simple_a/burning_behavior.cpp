#include "game/behaviors/simple_a/burning_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"

BurningBehaviorClass::BurningBehaviorClass() = default;

BurningBehaviorClass::~BurningBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406240e0, BurningBehaviorClass);

void* BurningBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1406241a0, BurningBehaviorClass, Get_Behavior_Interface);

std::uint32_t BurningBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    if (object != nullptr) {
        // The owner's +0x298 record holds a float at +0x2044 that is passed
        // as the third argument (in xmm2, so it is a float, not an int).
        auto* bytes = static_cast<std::uint8_t*>(static_cast<void*>(object));
        auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
        const float value = *reinterpret_cast<float*>(record + 0x2044);
        // Ten stack arguments follow the four register arguments. The
        // signature of 0x1403a9e30 is not recovered; these are the values the
        // original stores in its argument area (0xffffffff is the tenth).
        // Argument widths follow the original's stores: qword slots get
        // 64-bit zeros, byte slots bool false.
        leaf::Take_Damage_ZT(object, std::uint32_t{7}, value, nullptr, nullptr, nullptr,
                           nullptr, false, false, std::uint32_t{0xffffffff}, std::int32_t{0}, nullptr, false, nullptr);
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x1406241b0, BurningBehaviorClass, Update);

const char* BurningBehaviorClass::Get_Name() {
    return "BurningBehaviorClass";
}
REIMPL_METHOD(0x140624190, BurningBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Burning_Behavior() {
    return new BurningBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140624140, behaviors::Create_Burning_Behavior);
