#pragma once
// ParticleBehaviorClass (RTTI name): behavior type id 0x0c. Size 0x48: one
// byte field at +0x40, zeroed by the factory after the base constructor.
// Allocated by its factory (0x140635c30).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ParticleBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b10b8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b1190;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b11b8;
    static constexpr std::int32_t kBehaviorType = 0x0c;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    ParticleBehaviorClass();
    ~ParticleBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9

    // +0x40. Nonzero turns off the update and attach work below.
    std::uint8_t Skip_Updates;
};

static_assert(sizeof(ParticleBehaviorClass) == 0x48);
static_assert(offsetof(ParticleBehaviorClass, Skip_Updates) == 0x40);

namespace behaviors {
// 0x140635c30: the factory registered for this behavior type.
BehaviorClass* Create_Particle_Behavior();
}  // namespace behaviors
