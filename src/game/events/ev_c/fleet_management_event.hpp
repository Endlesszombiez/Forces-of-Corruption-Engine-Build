#pragma once
// FleetManagementEventClass (RTTI name): event type 8, parent ScheduledEventClass.
// Several fields hold 0x3fffff, the "no object" id, set by the factory.
#include <cstddef>
#include <cstdint>
#include "game/foundation/memory.hpp"

#include "game/events/event.hpp"

class FleetManagementEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a3ab8;
    static constexpr std::int32_t kEventType = 8;

    // Inlined into the factory in the original.
    FleetManagementEventClass();
    static void* operator new(std::size_t bytes) { return foundation::Allocate(bytes); }
    static void operator delete(void* p) noexcept { foundation::Deallocate(p); }

    // Slot 4 (0x1405af260): not recovered, forwards to the original.
    void Execute() override;
    // Slots 5/6 (0x1405af190 / 0x1405af070): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;
    // Slot 9 (0x14013b7d0): folded "return false".
    bool Unknown_Slot_9() override { return false; }

    std::int32_t Unknown_0x48;  // object id, 0x3fffff = none (packed, 32 bits)
    std::int32_t Unknown_0x4c;  // packed, 32 bits
    std::int32_t Unknown_0x50;  // packed, 32 bits
    std::int32_t Unknown_0x54;  // packed, 32 bits
    std::int32_t Unknown_0x58;  // packed, 32 bits; not initialized by the factory
    std::int32_t Unknown_0x5c;  // packed, 6 bits; factory sets -2
    std::int32_t Operation;     // +0x60, packed, 4 bits; the switch in Execute
    // Local dispatch only. The original pair is still packed and recorded.
    std::int32_t LandingFleet = 0x3fffff;

    // A panel drop schedules a removal immediately followed by a landing.
    // Delay removal until the planet accepts the matching second order.
    static bool Defer_Landing(EventClass* current, EventClass* next, std::int32_t original_frame) {
        if (!next || current->Type != kEventType || next->Type != kEventType ||
            next->PlayerID != current->PlayerID) return false;
        auto* first = static_cast<FleetManagementEventClass*>(current);
        auto* second = static_cast<FleetManagementEventClass*>(next);
        if (first->Operation != 2 || second->Operation != 5 || second->ExecuteFrame != original_frame ||
            first->Unknown_0x48 == 0x3fffff || second->Unknown_0x48 != 0x3fffff ||
            first->Unknown_0x4c != second->Unknown_0x4c || first->Unknown_0x50 != second->Unknown_0x50)
            return false;
        second->LandingFleet = first->Unknown_0x48;
        return true;
    }
};

static_assert(offsetof(FleetManagementEventClass, LandingFleet) == 0x64);
static_assert(sizeof(FleetManagementEventClass) == 0x68);
static_assert(offsetof(FleetManagementEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(FleetManagementEventClass, Unknown_0x5c) == 0x5c);
static_assert(offsetof(FleetManagementEventClass, Operation) == 0x60);

namespace events {
// EventFactoryClass<FleetManagementEventClass, 8>: slot 0 (0x1405aefb0)
// creates the event; slot 1 (0x14006c530, folded) returns the type.
EventClass* Create_Fleet_Management_Event();
std::int32_t Fleet_Management_Event_Type();
}  // namespace events
