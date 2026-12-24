#include "game/modes/manager.hpp"
#include "game/events/ev_a/select_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"

SelectEventClass::SelectEventClass() {
    Field_244 = 0;
    Type = kEventType;
}

void SelectEventClass::Execute() {
    // Original 0x1403acbf0: not recovered; forwarded to the original.
    leaf::Update_Player_Objects_WV(this);
}

// The count is written even when the base write failed; nothing else is
// written after a failed step, and the entry loop stops at the first failure.
bool SelectEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_244), 7);
    if (!ok) return false;
    for (std::int32_t i = 0; i < Field_244; ++i) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Entries_48[i]), 32);
        if (!ok) break;
    }
    return ok;
}
REIMPL_METHOD(0x1403acb30, SelectEventClass, Pack);

// A zero count ends the read with success (no entries and no more reads).
bool SelectEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(7)) return false;
    Field_244 = static_cast<std::int32_t>(stream->Read_Bits(7));
    if (Field_244 == 0) return true;
    if (!stream->Can_Read_Bits(Field_244 * 32)) return false;
    for (std::int32_t i = 0; i < Field_244; ++i) {
        Entries_48[i] = static_cast<std::int32_t>(stream->Read_Bits(32));
    }
    return true;
}
REIMPL_METHOD(0x1403aca60, SelectEventClass, Unpack);

namespace events {

EventClass* Create_Select_Event() {
    EventClass* event = new SelectEventClass();
    // The original factory also calls 0x14028d930 on the global object at 0x140b153e0
    // with 0, which stores 0 at that object's +0xb4 if it differs. Not recovered.
    leaf::Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), 0);
    return event;
}
REIMPL_REPLACE(0x1403ac940, Create_Select_Event);

std::int32_t Select_Event_Type() {
    return SelectEventClass::kEventType;
}
// Type getter 0x1401d6280 is a folded shared constant stub: not registered.

}  // namespace events
