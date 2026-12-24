#include "game/console/debug_callback.hpp"
#include "game/events/ev_c/debug_event.hpp"

#include "game/net/bit_stream.hpp"

DebugEventClass::DebugEventClass() {
    // The factory zeroes the string's first byte, size 0 and sets capacity 15,
    // which is what the default std::string constructor produces.
    Type = kEventType;
}
REIMPL_CONSTRUCTOR(0x1404ad0f0, DebugEventClass);

// The original destroys the string, then the base (its Targets vector).
DebugEventClass::~DebugEventClass() = default;
REIMPL_DELETING_DESTRUCTOR(0x1404ad130, DebugEventClass);

void DebugEventClass::Execute() {
 engine::console::Dispatch_Debug_Text(Text.c_str());
}
REIMPL_METHOD(0x1404ad280, DebugEventClass, Execute);

// The message is written after the base; the write runs even if the base failed.
bool DebugEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_String(Text);
    return ok;
}
REIMPL_METHOD(0x1404ad230, DebugEventClass, Pack);

// The message is read only when the base succeeded.
bool DebugEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    return stream->Read_String(Text);
}
REIMPL_METHOD(0x1404ad1d0, DebugEventClass, Unpack);

namespace events {

EventClass* Create_Debug_Event() {
    return new DebugEventClass();
}
REIMPL_REPLACE(0x1404ad090, Create_Debug_Event);

// Type getter 0x1401eaa70 is folded (shared by three events): not registered.
std::int32_t Debug_Event_Type() {
    return DebugEventClass::kEventType;
}

}  // namespace events
