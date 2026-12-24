#pragma once
// MoveToRayEventClass (RTTI name): event type 14, 0x68 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class MoveToRayEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866ab0;
    static constexpr std::int32_t kEventType = 14;

    // Inlined into the factory in the original.
    MoveToRayEventClass();

    void Execute() override;                       // slot 4, original 0x1403ae6c0
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1403ae5f0
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1403ae4e0

    float Float_48;                          // +0x48, quantized float (1 bit)
    float Float_4C;                          // +0x4c, quantized float (2 bits)
    float Float_50;                          // +0x50, quantized float (3 bits)
    float Float_54;                          // +0x54, quantized float (1 bit)
    float Float_58;                          // +0x58, quantized float (2 bits)
    float Float_5C;                          // +0x5c, quantized float (3 bits)
    std::int32_t Field_60;                   // +0x60, 8 bits; meaning unknown
    std::uint8_t Unset_64[4];                // +0x64, not written by the factory
};

static_assert(sizeof(MoveToRayEventClass) == 0x68);
static_assert(offsetof(MoveToRayEventClass, Float_48) == 0x48);
static_assert(offsetof(MoveToRayEventClass, Float_5C) == 0x5c);
static_assert(offsetof(MoveToRayEventClass, Field_60) == 0x60);

namespace events {
// EventFactoryClass<MoveToRayEventClass, 14>: slot 0 (0x1403ae440) creates the event.
EventClass* Create_Move_To_Ray_Event();
// Slot 1 (0x1401e03e0) returns the type.
std::int32_t Move_To_Ray_Event_Type();
}  // namespace events
