#pragma once
// ReinforceEventClass (RTTI name): event type 12, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class ReinforceEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140869428;
    static constexpr std::int32_t kEventType = 12;

    // Inlined into the factory in the original.
    ReinforceEventClass();

    // Slot 4 (0x140403cb0): dispatch through the native reinforcement handler.
    void Execute() override;
    // Slots 5/6 (0x140403c10 / 0x140403b30): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // object id, packed as 32 bits; 0x3fffff = none
    float Unknown_0x4c;         // packed as a float with tag 1
    float Unknown_0x50;         // packed as a float with tag 2
    float Unknown_0x54;         // packed as a float with tag 3
};

static_assert(sizeof(ReinforceEventClass) == 0x58);
static_assert(offsetof(ReinforceEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(ReinforceEventClass, Unknown_0x54) == 0x54);

namespace events {
// EventFactoryClass<ReinforceEventClass, 12>: slot 0 (0x140403a60) creates
// the event; slot 1 (0x1401f44b0, folded) returns the type.
EventClass* Create_Reinforce_Event();
std::int32_t Reinforce_Event_Type();
}  // namespace events
