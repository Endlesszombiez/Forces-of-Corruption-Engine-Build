#pragma once
// MoveThroughObjectsEventClass (RTTI name): event type 10, a fleet moving
// through a list of objects. Pack writes the list as an 8-bit count followed
// by 32-bit ids.
#include <cstddef>
#include <cstdint>
#include <vector>

#include "game/events/event.hpp"

class MoveThroughObjectsEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408678f8;
    static constexpr std::int32_t kEventType = 10;

    // Inlined into the factory in the original.
    MoveThroughObjectsEventClass();
    // Slot 2: scalar deleting destructor (0x1403c4200), own.
    ~MoveThroughObjectsEventClass() override;

    void Execute() override;                       // slot 4 (0x1403c4460), Send_Player_Fleets_ABA
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1403c4390)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x1403c42a0)
    // Slot 8 is folded "return false" (inherited).

    std::vector<std::int32_t> Object_IDs;   // +0x48 .. +0x60 (begin, end, capacity)
    std::int32_t Field_60;                  // +0x60 raid destination, 0x3fffff when none (32 bits)
};

static_assert(sizeof(MoveThroughObjectsEventClass) == 0x68);
static_assert(offsetof(MoveThroughObjectsEventClass, Object_IDs) == 0x48);
static_assert(offsetof(MoveThroughObjectsEventClass, Field_60) == 0x60);

namespace events {
EventClass* Create_Move_Through_Objects_Event();
// Get_type 0x1401e8510 is a folded constant stub shared by several events.
inline std::int32_t Move_Through_Objects_Event_Type() { return MoveThroughObjectsEventClass::kEventType; }
}  // namespace events
