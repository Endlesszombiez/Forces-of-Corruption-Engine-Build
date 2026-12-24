#pragma once
// MoveToPositionFacingEventClass (RTTI name): event type 47, a move order
// with a position and facing for a list of objects. Large (0x260 bytes): the
// object list is a fixed array of 127 ids. Field names are not known yet.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class MoveToPositionFacingEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866a38;
    static constexpr std::int32_t kEventType = 47;

    // Inlined into the factory in the original.
    MoveToPositionFacingEventClass();
    // Slot 2: scalar deleting destructor (0x1403addd0), own. The members are
    // plain data, so the destructor body is only the base's.
    ~MoveToPositionFacingEventClass() override;

    void Execute() override;                       // slot 4 (0x1403ae090), not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1403adf70), not recovered
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x1403ade20), not recovered

    std::int32_t Field_48;           // +0x48 (20 bits per unpack, id-mapped)
    std::int32_t Field_4C;           // +0x4c
    std::int32_t Field_50;           // +0x50
    std::int32_t Field_54;           // +0x54
    std::uint32_t Field_58;          // +0x58 8 bits in the stream
    std::int32_t Object_IDs[127];    // +0x5c, the list of object ids
    std::int32_t Object_Count;       // +0x258 count of Object_IDs in use
    std::int32_t Unknown_25C;        // +0x25c, not read or written by the events code
};

static_assert(sizeof(MoveToPositionFacingEventClass) == 0x260);
static_assert(offsetof(MoveToPositionFacingEventClass, Field_48) == 0x48);
static_assert(offsetof(MoveToPositionFacingEventClass, Field_58) == 0x58);
static_assert(offsetof(MoveToPositionFacingEventClass, Object_IDs) == 0x5c);
static_assert(offsetof(MoveToPositionFacingEventClass, Object_Count) == 0x258);

namespace events {
EventClass* Create_Move_To_Position_Facing_Event();
std::int32_t Move_To_Position_Facing_Event_Type();
}  // namespace events
