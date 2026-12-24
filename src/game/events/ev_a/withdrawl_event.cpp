#include "game/events/ev_a/withdrawl_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"

WithdrawlEventClass::WithdrawlEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void WithdrawlEventClass::Execute() {
    // Original 0x1404adf40: not recovered; forwarded to the original.
    leaf::WithdrawlEventClass_Execute_MF(this);
}

// The event has no fields of its own: Pack and Unpack are the base's.
bool WithdrawlEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}
REIMPL_METHOD(0x1404adf20, WithdrawlEventClass, Pack);

bool WithdrawlEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}
REIMPL_METHOD(0x1404adf00, WithdrawlEventClass, Unpack);

namespace events {

EventClass* Create_Withdrawl_Event() {
    EventClass* event = new WithdrawlEventClass();
    return event;
}
REIMPL_REPLACE(0x1404ade80, Create_Withdrawl_Event);

std::int32_t Withdrawl_Event_Type() {
    return WithdrawlEventClass::kEventType;
}
REIMPL_REPLACE(0x1404adec0, Withdrawl_Event_Type);

}  // namespace events
