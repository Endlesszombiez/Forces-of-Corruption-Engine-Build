#pragma once
// CinematicAnimationEventClass (RTTI name): event type 26, 0x48 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class CinematicAnimationEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b5760;
    static constexpr std::int32_t kEventType = 26;

    // Inlined into the factory in the original.
    CinematicAnimationEventClass();

    void Execute() override;                       // slot 4, original 0x1406899f0, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x140437f90
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x140437f80

};

static_assert(sizeof(CinematicAnimationEventClass) == 0x48);

namespace events {
// EventFactoryClass<CinematicAnimationEventClass, 26>: slot 0 (0x140689970) creates the event.
EventClass* Create_Cinematic_Animation_Event();
// Slot 1 (0x1406899b0) returns the type.
std::int32_t Cinematic_Animation_Event_Type();
}  // namespace events
