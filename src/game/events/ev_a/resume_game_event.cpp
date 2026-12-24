#include "game/events/ev_a/resume_game_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"

ResumeGameEventClass::ResumeGameEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void ResumeGameEventClass::Execute() {
    // 0x1404ae0d0 (round 129) forwards rdx/r8/r9 unread by this slot's
    // callers; this C++ entry passes zero.
    leaf::Resume_And_Take_Pause_Request_ABE(this, 0, 0, 0);
}

bool ResumeGameEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_48), 1);
    return ok;
}
REIMPL_METHOD(0x1404ae070, ResumeGameEventClass, Pack);

// The one-bit check does not depend on the base result: the flag is read
// whenever a bit is available, and the base result is returned.
bool ResumeGameEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (stream->Can_Read_Bits(1)) {
        Flag_48 = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    }
    return ok;
}
REIMPL_METHOD(0x1404ae000, ResumeGameEventClass, Unpack);

namespace events {

EventClass* Create_Resume_Game_Event() {
    EventClass* event = new ResumeGameEventClass();
    return event;
}
REIMPL_REPLACE(0x1404adf80, Create_Resume_Game_Event);

std::int32_t Resume_Game_Event_Type() {
    return ResumeGameEventClass::kEventType;
}
REIMPL_REPLACE(0x1404adfc0, Resume_Game_Event_Type);

}  // namespace events
