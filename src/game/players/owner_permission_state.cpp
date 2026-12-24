#include "game/players/owner_permission_state.hpp"

namespace {
// Process-lifetime gate for faction and black-market owner restrictions.
std::uint8_t owner_permission_restrictions = 1;
}

std::uint8_t& players::Owner_Permission_Restrictions() noexcept {
    return owner_permission_restrictions;
}
