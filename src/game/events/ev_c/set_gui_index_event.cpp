#include "game/events/ev_c/set_gui_index_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"

SetGUIIndexEventClass::SetGUIIndexEventClass() {
    Type = kEventType;
    // The factory stores a 64-bit -1 over both fields.
    Unknown_0x48 = -1;
    Unknown_0x4c = -1;
}

void SetGUIIndexEventClass::Execute() {
    leaf::SetGUIIndexEventClass_Execute_ME(this);
}

// Both writes run after the base; the results are combined.
bool SetGUIIndexEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x4c), 12);
    return ok;
}
REIMPL_METHOD(0x1405b1230, SetGUIIndexEventClass, Pack);

// 44 bits are checked up front; nothing is read when the base or the check fails.
bool SetGUIIndexEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x2c)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x4c = static_cast<std::int32_t>(stream->Read_Bits(12));
    return true;
}
REIMPL_METHOD(0x1405b11a0, SetGUIIndexEventClass, Unpack);

namespace events {

EventClass* Create_Set_GUI_Index_Event() {
    return new SetGUIIndexEventClass();
}
REIMPL_REPLACE(0x1405b1120, Create_Set_GUI_Index_Event);

// Type getter 0x14017d2b0 is folded (shared by three events): not registered.
std::int32_t Set_GUI_Index_Event_Type() {
    return SetGUIIndexEventClass::kEventType;
}

}  // namespace events
