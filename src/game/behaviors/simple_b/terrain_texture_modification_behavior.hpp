#pragma once
// TerrainTextureModificationBehaviorClass (RTTI name): behavior type id 0x3f. No fields beyond BehaviorClass (0x40 bytes).
// Allocated by its factory (0x1406242a0); deleting destructor 0x140624240.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TerrainTextureModificationBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ae728;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408ae800;
    static constexpr std::uintptr_t kListenerVTable = 0x1408ae828;
    static constexpr std::int32_t kBehaviorType = 0x3f;

    // Inlined into the factory in the original.
    TerrainTextureModificationBehaviorClass();
    ~TerrainTextureModificationBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 6: 0x14017d070 "return 0", linker-folded; not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        (void)object;
        (void)frame;
        return 0;
    }
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0 jumps to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;
    // Slot 10 (0x140624310): not recovered yet; forwards to the original, not registered.
    void Reattach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(TerrainTextureModificationBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406242a0: the factory registered for this behavior type.
BehaviorClass* Create_Terrain_Texture_Modification_Behavior();
}  // namespace behaviors
