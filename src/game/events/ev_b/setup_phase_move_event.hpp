#pragma once
// SetupPhaseMoveEventClass (RTTI name): event type 31 (size 0x60). Target_ID
// starts at -1 and nothing is packed while it is -1. Packed: 32 bits at +0x48,
// then floats at +0x4c, +0x50, +0x54 and +0x58 quantized to 1, 2, 3 and 6 bits.
// The original names are not known.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class SetupPhaseMoveEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a39d0;
    static constexpr std::int32_t kEventType = 31;

    // Inlined into the factory in the original.
    SetupPhaseMoveEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403acf20: no own dtor.
    // Slots 4/5/6 (0x1405aec70, 0x1405aebb0, 0x1405aeac0): forwarded.
    void Execute() override;
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Target_ID;    // +0x48 (32 bits packed, -1 means none)
    float Field_0x4c;          // quantized, 1 bit packed
    float Field_0x50;          // quantized, 2 bits packed
    float Field_0x54;          // quantized, 3 bits packed
    float Field_0x58;          // quantized, 6 bits packed
};

static_assert(sizeof(SetupPhaseMoveEventClass) == 0x60);
static_assert(offsetof(SetupPhaseMoveEventClass, Target_ID) == 0x48);
static_assert(offsetof(SetupPhaseMoveEventClass, Field_0x58) == 0x58);

namespace events {
// Factory 0x1405aea30; type getter 0x1405aea80 (own, registered in the .cpp).
EventClass* Create_Setup_Phase_Move_Event();
std::int32_t Setup_Phase_Move_Event_Type();
}  // namespace events
