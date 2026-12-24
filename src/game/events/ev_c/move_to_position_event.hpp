#pragma once
// MoveToPositionEventClass (RTTI name): event type 1, parent ScheduledEventClass.
// The position is three floats at +0x48, +0x4c and +0x50.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class MoveToPositionEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866948;
    static constexpr std::int32_t kEventType = 1;

    // Inlined into the factory in the original.
    MoveToPositionEventClass();

    // Slot 4 (0x1403ad100): dispatches the selected units through the movement system.
    void Execute() override;
    // Slots 5/6 (0x1403ad050 / 0x1403acf70): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    float PosX;                  // +0x48, packed as a float with tag 1
    float PosY;                  // +0x4c, tag 2
    float PosZ;                  // +0x50, tag 3
    std::int32_t Unknown_0x54;   // packed, 8 bits; factory zeroes it
    std::uint8_t Unknown_0x58;   // packed, 1 bit; factory zeroes it
};

static_assert(sizeof(MoveToPositionEventClass) == 0x60);
static_assert(offsetof(MoveToPositionEventClass, PosX) == 0x48);
static_assert(offsetof(MoveToPositionEventClass, PosZ) == 0x50);
static_assert(offsetof(MoveToPositionEventClass, Unknown_0x54) == 0x54);
static_assert(offsetof(MoveToPositionEventClass, Unknown_0x58) == 0x58);

namespace events {
// EventFactoryClass<MoveToPositionEventClass, 1>: slot 0 (0x1403ace90)
// creates the event; slot 1 (0x14018ceb0, folded) returns the type.
EventClass* Create_Move_To_Position_Event();
std::int32_t Move_To_Position_Event_Type();
}  // namespace events
