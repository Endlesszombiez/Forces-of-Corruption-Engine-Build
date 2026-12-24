// Leaf group gg: entry points that other groups call through reimpl::call.
#pragma once

namespace leaf {

// 0x1405b05a0: constructs a SetMarkerIDEventClass in place (ScheduledEventClass base).
void* Construct_SetMarkerID_Event(void* self);

}  // namespace leaf

class GameObjectClass;
namespace leaf_gg {
// 0x140632610: owner-side obstacle mask refresh without base attachment.
void Attach_To_Object_Without_Base_Attach(void* self, GameObjectClass* object);
}

namespace leaf_gg {
void Tidy_Vector30_At_18_Then_Pair16_At_0(void*);
void Tidy_Vector8_At_20_Then_Vector18_At_0(void*);
}
