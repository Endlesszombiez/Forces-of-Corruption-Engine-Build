#pragma once
// SurfaceFXBehaviorClass (RTTI name): behavior type id 0x0d. 0x60 bytes:
// BehaviorClass plus a container-like triple at +0x40 and a flag at +0x58.
// Allocated by its factory (0x140644f40). The original deleting destructor
// (0x140644e90) frees the storage at +0x40 (vector-like, element type not
// known) and is not recovered: no destructor is declared here.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"

class SurfaceFXBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b3428;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b3500;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b3528;
    static constexpr std::int32_t kBehaviorType = 0x0d;

    // Inlined into the factory in the original.
    SurfaceFXBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x1406450b0, not recovered yet; forwards to the original.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        return static_cast<std::uint32_t>(leaf::Surface_Progress_Update_ABB(this, object, frame));
    }
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a jmp to BehaviorClass::Attach_To_Object; folded.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
    void Unknown_Slot_15() override;  // slot 15
    // Slots 16 (0x140644fa0) and 18 (0x140645020) take arguments in the
    // original, not the placeholder's signatures; not declared.

    // Fields. The factory zeroes the triple at +0x40 and the flag at +0x58.
    void* Unknown40;  // +0x40 (begin of storage, freed by the deleting dtor)
    void* Unknown48;  // +0x48
    void* Unknown50;  // +0x50
    bool Unknown58;   // +0x58
};

static_assert(sizeof(SurfaceFXBehaviorClass) == 0x60);
static_assert(offsetof(SurfaceFXBehaviorClass, Unknown40) == 0x40);
static_assert(offsetof(SurfaceFXBehaviorClass, Unknown48) == 0x48);
static_assert(offsetof(SurfaceFXBehaviorClass, Unknown50) == 0x50);
static_assert(offsetof(SurfaceFXBehaviorClass, Unknown58) == 0x58);

namespace behaviors {
// 0x140644f40: the factory registered for this behavior type.
BehaviorClass* Create_SurfaceFX_Behavior();
}  // namespace behaviors
