#pragma once
#include "game/application/development_session.hpp"
#include "game/statics/msvc_stl.hpp"

// Observe the existing event, Lua lookup and dialog paths without making
// additional scoring calls or requesting table entries from the script.
namespace engine::development {
inline bool Trace_Battle_Scoring() {
    if (!Background()) return false;
    static const bool enabled = Environment("EAW_FORK_LAND_RESUPPLY") == "1" ||
                                Environment("EAW_FORK_LAND_RETREAT_AFTER_LOSS") == "1" ||
                                Environment("EAW_FORK_KUAT_COMBINED") == "1";
    return enabled;
}
inline void Trace_Company_Refill(const void* unit, int members, int maximum, float threshold, bool refill) {
    if (!Trace_Battle_Scoring()) return;
    std::uint32_t id;
    std::memcpy(&id, static_cast<const char*>(unit)+0x50, sizeof(id));
    std::fprintf(stderr,"Fork company refill: id=%u members=%d maximum=%d threshold=%.9g refill=%d\n",
                 id, members, maximum, double(threshold), int(refill));
}
inline const char* Scoring_Type_Name(const void* type) {
    if (!type) return "<null>";
    return reinterpret_cast<const game_stl::String*>(static_cast<const char*>(type)+0xf8)->c_str();
}
}
