#pragma once
#include "game/application/development_session.hpp"
#include "game/simulation/random_state.hpp"

namespace engine::ai {
// Private regression probes only. Never call an evaluator or advance an RNG
// for diagnostics. Addresses are intentionally absent from the trace.
inline bool Trace_Decisions() {
    static const bool enabled = development::Background() &&
        development::Environment("EAW_FORK_AI_TRACE") == "1";
    return enabled;
}
}
