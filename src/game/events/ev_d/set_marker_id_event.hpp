#pragma once
// SetMarkerIDEventClass (RTTI name): event type 53, sets the marker id of an
// object.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class SetMarkerIDEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a3ba8;
    static constexpr std::int32_t kEventType = 53;

    // Inlined into the factory in the original.
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    SetMarkerIDEventClass();
    // Slot 2: folded deleting destructor (0x1403af2c0, shared), declared with
    // no body; the members are plain data.
    ~SetMarkerIDEventClass() override = default;

    void Execute() override;                       // slot 4 (0x1405b0660)
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1403af3a0) (same code as EscortEventClass::Pack)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x1405b05d0)

    std::int32_t Object_ID;   // +0x48 the object whose marker is set, -1 by default
    std::int32_t Marker_ID;   // +0x4c the marker id, -1 by default
};

static_assert(sizeof(SetMarkerIDEventClass) == 0x50);
static_assert(offsetof(SetMarkerIDEventClass, Object_ID) == 0x48);
static_assert(offsetof(SetMarkerIDEventClass, Marker_ID) == 0x4c);

namespace events {
EventClass* Create_Set_Marker_ID_Event();
std::int32_t Set_Marker_ID_Event_Type();
}  // namespace events
