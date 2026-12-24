#include "game/events/ev_d/distribute_money_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"

DistributeMoneyEventClass::DistributeMoneyEventClass() {
    Type = kEventType;
}
REIMPL_CONSTRUCTOR(0x140498ca0, DistributeMoneyEventClass);

// The simulation determines eligible recipients and their shares.
void DistributeMoneyEventClass::Execute() {
    leaf::Siphon_Credits_YB(this);
}

bool DistributeMoneyEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}

bool DistributeMoneyEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}

namespace events {

EventClass* Create_Distribute_Money_Event() {
    return new DistributeMoneyEventClass();
}
REIMPL_REPLACE(0x140498c50, Create_Distribute_Money_Event);

std::int32_t Distribute_Money_Event_Type() {
    return DistributeMoneyEventClass::kEventType;
}
REIMPL_REPLACE(0x140498c90, Distribute_Money_Event_Type);

}  // namespace events
