// Event slot bodies shared by several event classes (identical code folded
// into one copy). Each class declares its own override; the shared copy is
// replaced once here.
#include "game/events/event.hpp"

namespace events {

// Pack/Unpack of five ScheduledEventClass events without fields of their own
// (QuitGame among them): a null stream check, then the base version.
bool Shared_Scheduled_Pack(ScheduledEventClass* self, BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return self->ScheduledEventClass::Pack(stream);
}
REIMPL_REPLACE(0x140437f90, Shared_Scheduled_Pack);

bool Shared_Scheduled_Unpack(ScheduledEventClass* self, BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return self->ScheduledEventClass::Unpack(stream);
}
REIMPL_REPLACE(0x140437f80, Shared_Scheduled_Unpack);

}  // namespace events
