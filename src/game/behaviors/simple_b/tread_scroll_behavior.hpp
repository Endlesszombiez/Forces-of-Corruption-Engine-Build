#pragma once
// TreadScrollBehaviorClass (RTTI name): behavior type id 0x25. Fields: 0x40/0x48/0x58/0x60 qwords (0), 0x50 int32 (-1), 0x68 float (10.0), 0x6c and 0x70 int32 (-1, one qword store in the original). Size 0x78.
// Allocated by its factory (0x1406296c0); deleting destructor 0x140629660.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TreadScrollBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408af1c0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408af298;
    static constexpr std::uintptr_t kListenerVTable = 0x1408af2c0;
    static constexpr std::int32_t kBehaviorType = 0x25;

    // Inlined into the factory in the original.
    TreadScrollBehaviorClass();
    ~TreadScrollBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6 (0x140629760): not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0 jumps to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;
    // Slot 10: 0x1403fb000 jumps to BehaviorClass::Reattach_To_Object; not registered.
    void Reattach_To_Object(GameObjectClass* object) override;

    // Fields, in offset order.
    std::uint64_t Unknown40;  // +0x40
    std::uint64_t Unknown48;  // +0x48
    std::int32_t Unknown50;  // +0x50
    std::uint64_t Unknown58;  // +0x58
    std::uint64_t Unknown60;  // +0x60
    float Unknown68;  // +0x68
    std::int32_t Unknown6C;  // +0x6c
    std::int32_t Unknown70;  // +0x70
};

static_assert(sizeof(TreadScrollBehaviorClass) == 0x78);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown40) == 0x40);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown48) == 0x48);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown50) == 0x50);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown58) == 0x58);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown60) == 0x60);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown68) == 0x68);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown6C) == 0x6c);
static_assert(offsetof(TreadScrollBehaviorClass, Unknown70) == 0x70);

namespace behaviors {
// 0x1406296c0: the factory registered for this behavior type.
BehaviorClass* Create_Tread_Scroll_Behavior();
}  // namespace behaviors
