#pragma once
// FrameSyncEventClass (RTTI name): event type 17, 0x50 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class FrameSyncEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876b90;
    static constexpr std::int32_t kEventType = 17;

    // Inlined into the factory in the original.
    FrameSyncEventClass();

    void Execute() override;                       // slot 4, original 0x1404c1e50, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1404c1de0
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1404c1d60

    std::int8_t Sync_Field_48;               // +0x48, signed byte, not written by the factory
    std::int8_t Sync_Field_49;               // +0x49, signed byte, not written by the factory
    std::uint8_t Unset_4A[6];                // +0x4a, not written by the factory
};

static_assert(sizeof(FrameSyncEventClass) == 0x50);
static_assert(offsetof(FrameSyncEventClass, Sync_Field_48) == 0x48);
static_assert(offsetof(FrameSyncEventClass, Sync_Field_49) == 0x49);

namespace events {
// EventFactoryClass<FrameSyncEventClass, 17>: slot 0 (0x1404c1ce0) creates the event.
EventClass* Create_Frame_Sync_Event();
// Slot 1 (0x1404c1d20) returns the type.
std::int32_t Frame_Sync_Event_Type();
}  // namespace events
