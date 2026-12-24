#pragma once
// PerformanceMetricsEventClass (RTTI name): event type 18, parent EventClass
// (not ScheduledEventClass). Its fields are not initialized by the factory.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class PerformanceMetricsEventClass : public EventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876c00;
    static constexpr std::int32_t kEventType = 18;

    // Inlined into the factory in the original.
    PerformanceMetricsEventClass();

    // Slot 4 (0x1404c2010): calls the global hook at 0x140b318d8 with this.
    void Execute() override;
    // Slots 5/6 (0x1404c1fa0 / 0x1404c1f10): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x28;  // packed, 12 bits
    std::int32_t Unknown_0x2c;  // packed, 7 bits
};

static_assert(sizeof(PerformanceMetricsEventClass) == 0x30);
static_assert(offsetof(PerformanceMetricsEventClass, Unknown_0x28) == 0x28);
static_assert(offsetof(PerformanceMetricsEventClass, Unknown_0x2c) == 0x2c);

namespace events {
// EventFactoryClass<PerformanceMetricsEventClass, 18>: slot 0 (0x1404c1e70)
// creates the event; slot 1 (0x14017d080, folded) returns the type.
EventClass* Create_Performance_Metrics_Event();
std::int32_t Performance_Metrics_Event_Type();
}  // namespace events
