#pragma once
// PlanetaryBombardEventClass (RTTI name): event type 54, 0x58 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class PlanetaryBombardEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408906f8;
    static constexpr std::int32_t kEventType = 54;

    // Inlined into the factory in the original.
    PlanetaryBombardEventClass();

    void Execute() override;                       // slot 4, original 0x14052aff0, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x140524650
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x140524590

    float Float_48;                          // +0x48, quantized float (1 bit)
    float Float_4C;                          // +0x4c, quantized float (2 bits)
    float Float_50;                          // +0x50, quantized float (3 bits)
    std::uint8_t Unset_54[4];                // +0x54, not written by the factory
};

static_assert(sizeof(PlanetaryBombardEventClass) == 0x58);
static_assert(offsetof(PlanetaryBombardEventClass, Float_48) == 0x48);
static_assert(offsetof(PlanetaryBombardEventClass, Float_50) == 0x50);

namespace events {
// EventFactoryClass<PlanetaryBombardEventClass, 54>: slot 0 (0x14052af70) creates the event.
EventClass* Create_Planetary_Bombard_Event();
// Slot 1 (0x14052afb0) returns the type.
std::int32_t Planetary_Bombard_Event_Type();
}  // namespace events
