#include "game/events/ev_a/cinematic_animation_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"

CinematicAnimationEventClass::CinematicAnimationEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void CinematicAnimationEventClass::Execute() {
    // Original 0x1406899f0: not recovered; forwarded to the original.
    leaf::Apply_Cinematic_Animation_ABP(this);
}

// Slots 5/6 are the shared bodies 0x140437f90 / 0x140437f80, registered once in
// events/shared_slots.cpp: a null stream check, then the ScheduledEventClass version.
bool CinematicAnimationEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}

bool CinematicAnimationEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}

namespace events {

EventClass* Create_Cinematic_Animation_Event() {
    EventClass* event = new CinematicAnimationEventClass();
    return event;
}
REIMPL_REPLACE(0x140689970, Create_Cinematic_Animation_Event);

std::int32_t Cinematic_Animation_Event_Type() {
    return CinematicAnimationEventClass::kEventType;
}
REIMPL_REPLACE(0x1406899b0, Cinematic_Animation_Event_Type);

}  // namespace events
