#pragma once
// TransportLandingBehaviorClass (RTTI name): behavior type id 0x36. No fields
// beyond BehaviorClass (0x40 bytes). Allocated by its factory (0x1406436e0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TransportLandingBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b31f8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b32d0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b32f8;
    static constexpr std::int32_t kBehaviorType = 0x36;

    // Inlined into the factory in the original.
    TransportLandingBehaviorClass();
    ~TransportLandingBehaviorClass() override;

    static void operator delete(void*) noexcept;
    void Unknown_Slot_11(GameObjectClass*) override;
    void Unknown_Slot_15() override;
    void On_Signal_40(GameObjectClass*,void*) override;

    // Complete native behavior dispatch.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: linker-folded "return 1" (0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: existing recovered deployment update.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    void Attach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(TransportLandingBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406436e0: the factory registered for this behavior type.
BehaviorClass* Create_TransportLanding_Behavior();
}  // namespace behaviors
