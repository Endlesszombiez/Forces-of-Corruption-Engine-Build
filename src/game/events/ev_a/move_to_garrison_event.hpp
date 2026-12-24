#pragma once
// MoveToGarrisonEventClass (RTTI name): event type 55, 0x68 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class MoveToGarrisonEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408669c0;
    static constexpr std::int32_t kEventType = 55;

    // Inlined into the factory in the original.
    MoveToGarrisonEventClass();

    void Execute() override;                       // slot 4, original 0x1403ad620, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1403ad550
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1403ad440

    float Float_48;                          // +0x48, quantized float (1 bit)
    float Float_4C;                          // +0x4c, quantized float (2 bits)
    float Float_50;                          // +0x50, quantized float (3 bits)
    std::int32_t Field_54;                   // +0x54, zeroed by the factory; 8 bits
    std::int32_t Mask_58;                    // +0x58, bit mask (meaning unknown); 32 bits
    std::int32_t Field_5C;                   // +0x5c, 32 bits; meaning unknown
    std::int32_t Field_60;                   // +0x60, 32 bits; meaning unknown
    std::uint8_t Unset_64[4];                // +0x64, not written by the factory
};

static_assert(sizeof(MoveToGarrisonEventClass) == 0x68);
static_assert(offsetof(MoveToGarrisonEventClass, Float_48) == 0x48);
static_assert(offsetof(MoveToGarrisonEventClass, Field_54) == 0x54);
static_assert(offsetof(MoveToGarrisonEventClass, Mask_58) == 0x58);
static_assert(offsetof(MoveToGarrisonEventClass, Field_60) == 0x60);

namespace events {
// EventFactoryClass<MoveToGarrisonEventClass, 55>: slot 0 (0x1403ad350) creates the event.
EventClass* Create_Move_To_Garrison_Event();
// Slot 1 (0x1403ad3a0) returns the type.
std::int32_t Move_To_Garrison_Event_Type();
}  // namespace events
