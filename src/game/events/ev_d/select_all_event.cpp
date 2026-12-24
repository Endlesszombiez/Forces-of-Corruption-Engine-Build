#include "game/modes/manager.hpp"
#include "game/events/ev_d/select_all_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"

SelectAllEventClass::SelectAllEventClass() {
    Type = kEventType;
    leaf::Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), 0);
}

void SelectAllEventClass::Execute() {
    leaf::SelectAllEvent_Execute_ABN(this);
}

bool SelectAllEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}

bool SelectAllEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}

namespace events {

// The factory also sets the value at +0xb4 of the object at 0x140b153e0 to 0
// (0x14028d930), after construction.
EventClass* Create_Select_All_Event() {
    return new SelectAllEventClass();
}
REIMPL_REPLACE(0x140437ee0, Create_Select_All_Event);

std::int32_t Select_All_Event_Type() {
    return SelectAllEventClass::kEventType;
}
REIMPL_REPLACE(0x140437f30, Select_All_Event_Type);

}  // namespace events
