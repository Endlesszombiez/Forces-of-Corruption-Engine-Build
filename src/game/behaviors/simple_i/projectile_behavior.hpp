#pragma once
// ProjectileBehaviorClass (RTTI name): behavior type id 0x08. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404ca8b0), which
// calls the base constructor inline. Deleting destructor 0x1404c68f0 (secondary
// thunk 0x1404c68d0).
//
// The overrides below work on the owner's record at owner+0xe8 (the projectile
// data), accessed through byte offsets because its type is not recovered.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ProjectileBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878d58;
    static constexpr std::uintptr_t kRefCountVTable = 0x140878e30;
    static constexpr std::uintptr_t kListenerVTable = 0x140878e58;
    static constexpr std::int32_t kBehaviorType = 0x08;

    // Inlined into the factory in the original.
    ProjectileBehaviorClass();
    ~ProjectileBehaviorClass() override;

    // Complete native primary, reference and listener dispatch. Slot 15 uses
    // a native primary-table adapter to preserve its explicit object argument.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6 (0x1404ce6a0): delegates to the existing native ACO update.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9 (0x1404cb6b0): base attach, then the owner record's float at +0x90
    // is set from 0x140370f00.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    void Unknown_Slot_11(GameObjectClass* object) override;  // slot 11, saved links
    // Slot 15: explicit-object native render cleanup adapter; base placeholder
    // has no recovered argument and must not be called for this behavior.
    // Slot 16 (0x1404ca900): clears the owner record's generator links that
    // equal `sender`.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(ProjectileBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404ca8b0: the factory registered for this behavior type.
BehaviorClass* Create_Projectile_Behavior();
}  // namespace behaviors

namespace projectiles {
// One shared writable byte, originally b318f0 in zero-filled writable .data.
// Optional spline rendering is independent of trajectory simulation.
std::uint8_t& Spline_Rendering_Enabled_Flag() noexcept;
}
