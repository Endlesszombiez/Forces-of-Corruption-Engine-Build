#include "game/behaviors/simple_a/confuse_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"

namespace {

// Byte view of a game object; GameObjectClass is not declared yet.
std::uint8_t* bytes_of(const void* object) {
    return static_cast<std::uint8_t*>(const_cast<void*>(object));
}

}  // namespace

ConfuseBehaviorClass::ConfuseBehaviorClass() = default;

ConfuseBehaviorClass::~ConfuseBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140636480, ConfuseBehaviorClass);

void* ConfuseBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140636950, ConfuseBehaviorClass, Get_Behavior_Interface);

std::uint32_t ConfuseBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // Bit 7 of the owner's byte at +0x3a2 marks a pending confusion. The
    // original clears it, calls 0x1403a8e50 on the owner with 0, then looks
    // at the owner's linked object at +0x2b0 (valid when its byte at +0x348
    // is not 0xff) and does the same if that object's bit 7 is set. Then
    // Count_Up (virtual slot 24).
    if ((bytes_of(Owner)[0x3a2] & 0x80) != 0) {
        bytes_of(Owner)[0x3a2] &= 0x7f;
        leaf::Lock_Current_Orders_ZH(Owner, 0);
        // The original reads the owner again here.
        std::uint8_t* linked = *reinterpret_cast<std::uint8_t**>(bytes_of(Owner) + 0x2b0);
        if (linked != nullptr && linked[0x348] != 0xff && (linked[0x3a2] & 0x80) != 0) {
            leaf::Lock_Current_Orders_ZH(static_cast<void*>(linked), 0);
            linked[0x3a2] &= 0x7f;
        }
        Count_Up();
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140636960, ConfuseBehaviorClass, Update);

const char* ConfuseBehaviorClass::Get_Name() {
    return "ConfuseBehaviorClass";
}
REIMPL_METHOD(0x140636940, ConfuseBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Confuse_Behavior() {
    return new ConfuseBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406368f0, behaviors::Create_Confuse_Behavior);
