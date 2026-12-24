#pragma once
// SpaceObstacleBehaviorClass (RTTI name): behavior type id 0x4c. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1406325c0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SpaceObstacleBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b0988;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b0a60;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b0a88;
    static constexpr std::int32_t kBehaviorType = 0x4c;

    // Inlined into the factory in the original.
    SpaceObstacleBehaviorClass();
    ~SpaceObstacleBehaviorClass() override;

    // Overridden slots, in vtable order. Slots 13 and 15 (0x140632610 and
    // 0x1406326b0) take an object argument, which the base placeholders do not
    // have. The constructor installs their existing native typed callbacks.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 6: 0x14017d070 "return 0", folded with other behaviors; not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        (void)object;
        (void)frame;
        return 0;
    }  // slot 6
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140632670, recovered (see the .cpp).
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(SpaceObstacleBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406325c0: the factory registered for this behavior type.
BehaviorClass* Create_SpaceObstacle_Behavior();
}  // namespace behaviors
