#pragma once
// QuitGameEventClass (RTTI name): event type 15, a player leaving the game.
// No fields beyond ScheduledEventClass (0x48 bytes).
#include <cstdint>

#include "game/events/event.hpp"

class QuitGameEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140875aa0;
    static constexpr std::int32_t kEventType = 15;

    // Inlined into the factory in the original.
    QuitGameEventClass();

    void Execute() override;                         // slot 4
    // Slots 5/6: 0x140437f90 / 0x140437f80, a null check before the
    // ScheduledEventClass version, shared by five events (events/shared_slots.cpp).
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;
};

namespace events {
// EventFactoryClass<QuitGameEventClass, 15>: slot 0 (0x1404993a0) creates
// the event, slot 1 (0x1404993e0) returns the type.
EventClass* Create_Quit_Game_Event();
std::int32_t Quit_Game_Event_Type();
}  // namespace events
