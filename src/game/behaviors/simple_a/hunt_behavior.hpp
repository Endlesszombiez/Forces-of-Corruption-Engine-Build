#pragma once
// HuntBehaviorClass (RTTI name): behavior type id 0x21. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140627ce0), which
// also counts the new behavior up once; deleting destructor 0x140627c80.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class HuntBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408aef40;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408af018;
    static constexpr std::uintptr_t kListenerVTable = 0x1408af040;
    static constexpr std::int32_t kBehaviorType = 0x21;

    static void operator delete(void* p) noexcept;
    HuntBehaviorClass();
    ~HuntBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x140621840, folded (shared with GuardSpawnHouseBehaviorClass).
    std::int32_t Get_Update_Period() override {
        const auto* owner = static_cast<const std::uint8_t*>(static_cast<const void*>(Owner));
        if (owner != nullptr && (owner[0x3a1] & 0x2) != 0) return 1;
        return 30;
    }
    // Slot 6: existing native hunt/movement implementation, 0x140628b40.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140628800, folded: the base Attach_To_Object, then the
    // virtual Count_Up (slot 24).
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
        Count_Up();
    }
};

static_assert(sizeof(HuntBehaviorClass) == 0x40);

namespace behaviors {
// 0x140627ce0: the factory registered for this behavior type.
BehaviorClass* Create_Hunt_Behavior();
}  // namespace behaviors
