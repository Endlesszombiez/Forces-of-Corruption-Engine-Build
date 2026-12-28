#pragma once
// TacticalBuildEventClass (RTTI name): event type 33, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class TacticalBuildEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a67b8;
    static constexpr std::int32_t kEventType = 33;

    // Inlined into the factory in the original.
    TacticalBuildEventClass();
    static void* operator new(std::size_t bytes);
    static void operator delete(void* object) noexcept;

    // Slot 4 (0x1405d78a0) starts construction through the scheduled event.
    void Execute() override;
    // Slots 5/6 (0x1405d7820 / 0x1405d7780): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // packed, 32 bits; factory sets 0x3fffff
    std::int32_t Unknown_0x4c;  // packed, 16 bits; factory sets -1
    std::int32_t Unknown_0x50;  // packed with the width in the global at 0x140a16fb4; factory sets -1
    std::int32_t Unknown_0x54;  // never initialized by the factory
};

static_assert(sizeof(TacticalBuildEventClass) == 0x58);
static_assert(offsetof(TacticalBuildEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(TacticalBuildEventClass, Unknown_0x54) == 0x54);

namespace events {
// EventFactoryClass<TacticalBuildEventClass, 33>: slot 0 (0x1405d76e0)
// creates the event; slot 1 (0x1405d7730) returns the type.
EventClass* Create_Tactical_Build_Event();
std::int32_t Tactical_Build_Event_Type();
}  // namespace events
