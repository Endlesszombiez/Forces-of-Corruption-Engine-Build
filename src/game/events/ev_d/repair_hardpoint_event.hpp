#pragma once
// RepairHardpointEventClass (RTTI name): event type 45, repairing a hardpoint
// of an object.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class RepairHardpointEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086a8f8;
    static constexpr std::int32_t kEventType = 45;

    // Inlined into the factory in the original.
    RepairHardpointEventClass();
    // Slot 2: folded deleting destructor (0x140403ae0, shared), declared with
    // no body; the members are plain data.
    ~RepairHardpointEventClass() override = default;

    void Execute() override;                       // slot 4 (0x1404308b0)
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x140430830)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x140430790)

    std::int32_t Object_ID;      // +0x48 the object, 0x3fffff when none (32 bits)
    std::int32_t Hardpoint;      // +0x4c index into the object's hardpoint list, -1 by default (6 bits)
    std::int32_t Repair_Value;   // +0x50 passed to the repair call, -1 by default (DAT_140a16fb4 bits)
};

static_assert(sizeof(RepairHardpointEventClass) == 0x58);
static_assert(offsetof(RepairHardpointEventClass, Object_ID) == 0x48);
static_assert(offsetof(RepairHardpointEventClass, Hardpoint) == 0x4c);
static_assert(offsetof(RepairHardpointEventClass, Repair_Value) == 0x50);

namespace events {
EventClass* Create_Repair_Hardpoint_Event();
std::int32_t Repair_Hardpoint_Event_Type();
}  // namespace events
