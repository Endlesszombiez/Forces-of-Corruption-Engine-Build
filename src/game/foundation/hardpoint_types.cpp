#include "game/foundation/hardpoint_types.hpp"
#include "game/foundation/string_case.hpp"
namespace foundation {
std::int32_t Find_Hardpoint_Type(const char* name) {
    static constexpr const char* names[] = {
        "HARD_POINT_ENGINE", "HARD_POINT_SHIELD_GENERATOR",
        "HARD_POINT_GRAVITY_WELL", "HARD_POINT_FIGHTER_BAY",
        "HARD_POINT_TRACTOR_BEAM", "HARD_POINT_WEAPON_LASER",
        "HARD_POINT_WEAPON_MISSILE", "HARD_POINT_WEAPON_TORPEDO",
        "HARD_POINT_WEAPON_ION_CANNON", "HARD_POINT_WEAPON_MASS_DRIVER",
        "HARD_POINT_WEAPON_SPECIAL", "HARD_POINT_ENABLE_SPECIAL_ABILITY",
        "HARD_POINT_DUMMY_ART"
    };
    if (!name) return -1;
    for (std::int32_t i = 0; i < 13; ++i)
        if (Compare_Case_Insensitive(names[i], name) == 0) return i;
    return -1;
}
}
