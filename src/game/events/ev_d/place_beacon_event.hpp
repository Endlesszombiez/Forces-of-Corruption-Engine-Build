#pragma once
// PlaceBeaconEventClass (RTTI name): event type 48, placing a beacon.
// Six float fields go through the table-driven quantizer (table entries 1,
// 2, 3, 9, 10, 11); Field_64 is packed with the width of the global 0x140a16fb4.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class PlaceBeaconEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086ad00;
    static constexpr std::int32_t kEventType = 48;

    // Inlined into the factory in the original.
    PlaceBeaconEventClass();
    // Slot 2: folded deleting destructor (0x1403ad3f0, shared), declared with
    // no body; the members are plain data.
    ~PlaceBeaconEventClass() override = default;

    void Execute() override;                       // slot 4 (0x140436540), not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x140436450)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x140436310)

    std::int32_t Object_ID;   // +0x48 16 bits in the stream, -1 when none
    float Field_4C;    // +0x4c quantized, table entry 1
    float Field_50;    // +0x50 quantized, table entry 2
    float Field_54;    // +0x54 quantized, table entry 3
    float Field_58;    // +0x58 quantized, table entry 9
    float Field_5C;    // +0x5c quantized, table entry 10
    float Field_60;    // +0x60 quantized, table entry 11
    std::int32_t Field_64;    // +0x64 -1 by default
};

static_assert(sizeof(PlaceBeaconEventClass) == 0x68);
static_assert(offsetof(PlaceBeaconEventClass, Object_ID) == 0x48);
static_assert(offsetof(PlaceBeaconEventClass, Field_60) == 0x60);
static_assert(offsetof(PlaceBeaconEventClass, Field_64) == 0x64);

namespace events {
EventClass* Create_Place_Beacon_Event();
std::int32_t Place_Beacon_Event_Type();
}  // namespace events
