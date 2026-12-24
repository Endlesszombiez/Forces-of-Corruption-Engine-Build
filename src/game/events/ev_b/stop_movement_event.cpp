#include "game/events/ev_b/stop_movement_event.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"

StopMovementEventClass::StopMovementEventClass() {
    Type = kEventType;
}
REIMPL_CONSTRUCTOR(0x140427110, StopMovementEventClass);

void StopMovementEventClass::Execute() {
    leaf::Cancel_Entry_Movement_ZS(this);
    if (engine::development::Background() &&
        (engine::development::Environment("EAW_FORK_STOP_TEST") == "1" ||
         engine::development::Environment("EAW_FORK_ARENA_IDLE") == "1")) {
        std::fprintf(stderr, "Fork stop executed: player=%d frame=%d\n", PlayerID, ExecuteFrame);
        std::fflush(stderr);
    }
}

namespace events {

EventClass* Create_Stop_Movement_Event() {
    return new StopMovementEventClass();
}
REIMPL_REPLACE(0x1404270c0, Create_Stop_Movement_Event);

std::int32_t Stop_Movement_Event_Type() {
    return StopMovementEventClass::kEventType;
}
REIMPL_REPLACE(0x140427100, Stop_Movement_Event_Type);

}  // namespace events
