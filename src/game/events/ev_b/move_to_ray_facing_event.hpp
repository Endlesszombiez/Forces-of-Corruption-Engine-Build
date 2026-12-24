#pragma once
// MoveToRayFacingEventClass (RTTI name): event type 19. Seven floats at
// +0x48..+0x60 (each packed as a quantized value; widths 1, 2, 3, 1, 2, 3 and 6
// bits) and a 32-bit field at +0x64 (8 bits), size 0x68, all zeroed by the
// factory. The original names are not known.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class MoveToRayFacingEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866b28;
    static constexpr std::int32_t kEventType = 19;

    // Inlined into the factory in the original.
    MoveToRayFacingEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403ad3f0: no own dtor.
    // Slots 4/5/6 (0x1403aebb0, 0x1403aeac0, 0x1403ae990): forwarded.
    void Execute() override;
    // Pack: quantized floats at +0x48..+0x60 (widths 1/2/3/1/2/3/6 bits), then
    // 8 bits of +0x64.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    float Field_0x48;          // 1 bit packed (quantized)
    float Field_0x4c;          // 2 bits packed (quantized)
    float Field_0x50;          // 3 bits packed (quantized)
    float Field_0x54;          // 1 bit packed (quantized)
    float Field_0x58;          // 2 bits packed (quantized)
    float Field_0x5c;          // 3 bits packed (quantized)
    float Field_0x60;          // 6 bits packed (quantized)
    std::int32_t Field_0x64;   // 8 bits packed
};

static_assert(sizeof(MoveToRayFacingEventClass) == 0x68);
static_assert(offsetof(MoveToRayFacingEventClass, Field_0x48) == 0x48);
static_assert(offsetof(MoveToRayFacingEventClass, Field_0x60) == 0x60);
static_assert(offsetof(MoveToRayFacingEventClass, Field_0x64) == 0x64);

namespace events {
// Factory 0x1403ae8e0; type getter 0x1403ae940 (own, registered in the .cpp).
EventClass* Create_Move_To_Ray_Facing_Event();
std::int32_t Move_To_Ray_Facing_Event_Type();
}  // namespace events
