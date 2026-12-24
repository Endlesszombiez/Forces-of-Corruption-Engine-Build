#pragma once

#include "game/application/development_session.hpp"
#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include <cstdint>
#include <cstdio>

namespace engine::lua {
// Each synchronous operation owns its targets until dispatch returns. Lua
// may issue another operation immediately, even during campaign teardown.
inline void Execute_Fleet_Event(std::uint32_t planet, std::uint32_t group, std::uint32_t unit,
                            std::int32_t operation, std::uint32_t player) {
    {
        FleetManagementEventClass event;
        leaf::Set_Object_Reference_Ids(&event, planet, group, unit, operation, 0, 0x3fffff, 0x3fffff);
        event.PlayerID = player;
        event.Execute();
    }
    if (engine::development::Background()) {
        std::fprintf(stderr, "Fork Lua fleet event complete: operation=%d player=%u planet=%u group=%u unit=%u\n",
                     operation, player, planet, group, unit);
        std::fflush(stderr);
    }
}
}  // namespace engine::lua
