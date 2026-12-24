#include "game/behaviors/simple_b/stunnable_behavior.hpp"

StunnableBehaviorClass::StunnableBehaviorClass() = default;

StunnableBehaviorClass::~StunnableBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406470a0, StunnableBehaviorClass);

void* StunnableBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140647160, StunnableBehaviorClass, Get_Behavior_Interface);

namespace {
// Four int32 interface ids at 0x1408b38f0 (1, 9, 0xb, 0x35), read from the
// owner in order. The original reads them from its data section each time.
constexpr std::uintptr_t kStunIdTable = 0x1408b38f0;
constexpr std::uintptr_t kStunIdTableEnd = 0x1408b3900;
// Owner flags byte; bit 0x10 requests the countdown and is cleared when used.
constexpr std::size_t kOwnerFlagsOffset = 0x3a0;
constexpr std::uint8_t kStunRequestFlag = 0x10;
}  // namespace

std::uint32_t StunnableBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
    const std::uint8_t flags = owner_bytes[kOwnerFlagsOffset];
    if ((flags & kStunRequestFlag) != 0) {
        owner_bytes[kOwnerFlagsOffset] = flags & 0xef;
        for (std::uintptr_t va = kStunIdTable; va < kStunIdTableEnd; va += 4) {
            // Owner->Get_Interface(id) is IRootClass slot 2; then slot 23 of
            // the returned object (Count_Down in BehaviorClass). The returned
            // class is not recovered, so slot 23 is called by index.
            void* found = reinterpret_cast<IRootClass*>(Owner)->Get_Interface(
                reimpl::at<std::int32_t>(va)[0]);
            if (found != nullptr) {
                auto* vtable = *reinterpret_cast<void* const* const*>(found);
                reinterpret_cast<void (*)(void*)>(vtable[23])(found);
            }
        }
        // Slot 24 on this object: Count_Up.
        Count_Up();
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140647200, StunnableBehaviorClass, Update);

const char* StunnableBehaviorClass::Get_Name() {
    return "StunnableBehaviorClass";
}
REIMPL_METHOD(0x140647150, StunnableBehaviorClass, Get_Name);

void StunnableBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Stunnable_Behavior() {
    return new StunnableBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140647100, behaviors::Create_Stunnable_Behavior);
