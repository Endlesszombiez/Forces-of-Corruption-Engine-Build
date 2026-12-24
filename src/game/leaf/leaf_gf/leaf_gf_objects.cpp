// Leaf group gf: constructor of the escort event. The original (0x1403b0010)
// runs the scheduled-event base constructor, sets event type 21 at +0x20, the
// vtable, and zeroes the dword pair at +0x48 and +0x4c, then returns self. That
// is exactly EscortEventClass::EscortEventClass, which is defined in
// events/ev_a/escort_event.cpp; this wrapper only exposes it at the original
// address with the same return value (self).

#include "core/hook.hpp"
#include "game/events/ev_a/escort_event.hpp"
#include "leaf_api_gf.hpp"

#include <new>

namespace leaf {

void* Construct_Escort_Event(void* self) {
    new (self) EscortEventClass();
    return self;
}

}  // namespace leaf

REIMPL_REPLACE(0x1403b0010, leaf::Construct_Escort_Event);
