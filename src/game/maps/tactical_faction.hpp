#pragma once
#include "game/foundation/string_case.hpp"

namespace engine::maps {
// Tactical map selectors use fixed IDs independent of faction database order.
inline int Tactical_Faction(const char* name, int fallback) {
    constexpr struct { const char* Name; int Id; } entries[] = {
        {"Rebel", 0}, {"Empire", 1}, {"Pirates", 2}, {"Underworld", 4}, {"Hutts", 5}
    };
    for (const auto& entry : entries)
        if (foundation::Compare_Case_Insensitive(name, entry.Name) == 0) return entry.Id;
    return fallback;
}
}
