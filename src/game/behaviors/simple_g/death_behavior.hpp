#pragma once
// DeathBehaviorClass (RTTI name): behavior type id 0x44. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x14058c750).
#include <cstdint>

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"

class DeathBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a2868;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a2940;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a2968;
    static constexpr std::int32_t kBehaviorType = 0x44;

    // Inlined into the factory in the original.
    DeathBehaviorClass();
    ~DeathBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: existing native 0x14058d430 death-motion update.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        return static_cast<std::uint32_t>(leaf::Update_Death_Motion_AAD(this, object, frame));
    }
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    // Slot 9: existing native 0x14058cdb0 death-effect attachment.
    void Attach_To_Object(GameObjectClass* object) override {
        leaf::Attach_Death_Effect_AAA(this, object);
    }
    void Unknown_Slot_15() override;  // slot 15
};

static_assert(sizeof(DeathBehaviorClass) == 0x40);

namespace behaviors {
// 0x14058c750: the factory registered for this behavior type.
BehaviorClass* Create_Death_Behavior();
}  // namespace behaviors
