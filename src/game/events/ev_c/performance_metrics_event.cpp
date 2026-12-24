#include "game/simulation/frame_synchronizer.hpp"
#include "game/events/ev_c/performance_metrics_event.hpp"

#include "game/net/bit_stream.hpp"

PerformanceMetricsEventClass::PerformanceMetricsEventClass() {
    Type = kEventType;
}

REIMPL_CONSTRUCTOR(0x1404c1eb0, PerformanceMetricsEventClass);
REIMPL_DELETING_DESTRUCTOR(0x1404c1ee0, PerformanceMetricsEventClass);

// A tail jump through the hook pointer at 0x140b318d8: a null hook does nothing,
// otherwise the hook receives the event itself.
void PerformanceMetricsEventClass::Execute() {
 engine::simulation::Dispatch_Performance_Metrics(this);
}
REIMPL_METHOD(0x1404c2010, PerformanceMetricsEventClass, Execute);

// The base is EventClass (type and sender), not ScheduledEventClass.
bool PerformanceMetricsEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x28), 12);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x2c), 7);
    return ok;
}
REIMPL_METHOD(0x1404c1fa0, PerformanceMetricsEventClass, Pack);

bool PerformanceMetricsEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !EventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x13)) return false;
    Unknown_0x28 = static_cast<std::int32_t>(stream->Read_Bits(12));
    Unknown_0x2c = static_cast<std::int32_t>(stream->Read_Bits(7));
    return true;
}
REIMPL_METHOD(0x1404c1f10, PerformanceMetricsEventClass, Unpack);

namespace events {

EventClass* Create_Performance_Metrics_Event() {
    return new PerformanceMetricsEventClass();
}
REIMPL_REPLACE(0x1404c1e70, Create_Performance_Metrics_Event);

// Type getter 0x14017d080 is folded (shared by two events): not registered.
std::int32_t Performance_Metrics_Event_Type() {
    return PerformanceMetricsEventClass::kEventType;
}

}  // namespace events
