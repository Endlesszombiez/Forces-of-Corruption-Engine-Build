#pragma once
// SkyDomeBehaviorClass (RTTI name): behavior type id 0x3b. Fields: 0x40 qword (0), 0x48 qword (0), 0x50 int32 (-1). Size 0x58.
// Allocated by its factory (0x14061c960); deleting destructor 0x14061c900.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SkyDomeBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ad660;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408ad738;
    static constexpr std::uintptr_t kListenerVTable = 0x1408ad760;
    static constexpr std::int32_t kBehaviorType = 0x3b;

    // Inlined into the factory in the original.
    SkyDomeBehaviorClass();
    ~SkyDomeBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6 (0x14061c9f0): recovered in sky_dome_behavior.cpp.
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
};

static_assert(sizeof(SkyDomeBehaviorClass) == 0x58);
static_assert(offsetof(SkyDomeBehaviorClass, Unknown40) == 0x40);
static_assert(offsetof(SkyDomeBehaviorClass, Unknown48) == 0x48);
static_assert(offsetof(SkyDomeBehaviorClass, Unknown50) == 0x50);

namespace behaviors {
// Borrowed live bone-name pointer; writable as in original 0x140a442a0.
const char*& Sky_Dome_Bone_Name();

// 0x14061c960: the factory registered for this behavior type.
BehaviorClass* Create_Sky_Dome_Behavior();
}  // namespace behaviors
