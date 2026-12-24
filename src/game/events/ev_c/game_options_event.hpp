#pragma once
// GameOptionsEventClass (RTTI name): event type 39, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class GameOptionsEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086bb88;
    static constexpr std::int32_t kEventType = 39;

    // Inlined into the factory in the original.
    GameOptionsEventClass();

    // Slot 4 applies the tactical and strategic speed pair.
    void Execute() override;
    // Slots 5/6 (0x14044d600 / 0x14044d560): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // packed, 32 bits; the factory zeroes it
    std::int32_t Unknown_0x4c;  // packed, 32 bits; the factory zeroes it
};

static_assert(sizeof(GameOptionsEventClass) == 0x50);
static_assert(offsetof(GameOptionsEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(GameOptionsEventClass, Unknown_0x4c) == 0x4c);

namespace events {
// EventFactoryClass<GameOptionsEventClass, 39>: slot 0 (0x14044d4d0) creates
// the event; slot 1 (0x14044d520) returns the type.
EventClass* Create_Game_Options_Event();
std::int32_t Game_Options_Event_Type();
}  // namespace events
