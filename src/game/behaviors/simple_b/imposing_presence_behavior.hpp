#pragma once
// ImposingPresenceBehaviorClass (RTTI name): behavior type id 0x40. No fields beyond BehaviorClass (0x40 bytes).
// Allocated by its factory (0x140624a40); deleting destructor 0x1406249e0.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ImposingPresenceBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ae9b8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408aea90;
    static constexpr std::uintptr_t kListenerVTable = 0x1408aeab8;
    static constexpr std::int32_t kBehaviorType = 0x40;

    // Inlined into the factory in the original.
    ImposingPresenceBehaviorClass();
    ~ImposingPresenceBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x140436050 "return 30", linker-folded with 10 other behaviors; not registered.
    std::int32_t Get_Update_Period() override { return 30; }
    // Slot 6 (0x140624ab0): recovered in imposing_presence_behavior.cpp.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
};

static_assert(sizeof(ImposingPresenceBehaviorClass) == 0x40);

namespace behaviors {
// 0x140624a40: the factory registered for this behavior type.
BehaviorClass* Create_Imposing_Presence_Behavior();
}  // namespace behaviors
