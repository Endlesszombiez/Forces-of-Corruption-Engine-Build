#pragma once
// BombingRunEventClass (RTTI name): event type 28, parent ScheduledEventClass.
// Fields 0x48-0x57 are not initialized by the factory (the Execute function
// writes them first).
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class BombingRunEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140890268;
    static constexpr std::int32_t kEventType = 28;

    // Inlined into the factory in the original.
    BombingRunEventClass();

    // Slot 4 (0x1405246d0): not recovered, forwards to the original.
    void Execute() override;
    // Slots 5/6 (0x140524650 / 0x140524590): body in the .cpp, registered by the ev_a class at the same address.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    float Unknown_0x48;      // +0x48 read with the 0x14023bc10 helper (float-like)
    float Unknown_0x4c;      // +0x4c same helper, second value
    float Unknown_0x50;      // +0x50 same helper, third value; near zero is cleared
    std::int32_t Unknown_0x54;  // +0x54 never initialized, meaning unknown
};

static_assert(sizeof(BombingRunEventClass) == 0x58);
static_assert(offsetof(BombingRunEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(BombingRunEventClass, Unknown_0x54) == 0x54);

namespace events {
// EventFactoryClass<BombingRunEventClass, 28>: slot 0 (0x140524510) creates
// the event, slot 1 (0x140524550) returns the type.
EventClass* Create_Bombing_Run_Event();
std::int32_t Bombing_Run_Event_Type();
}  // namespace events
