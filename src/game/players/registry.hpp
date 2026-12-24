#pragma once
#include "game/players/registry_access.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/statics/msvc_stl.hpp"

namespace players {
void Clear_Owners(game_stl::Vector<void*>& owners, bool release_storage);

struct Registry {
    game_stl::Vector<void*> Owned{};
    foundation::OwnedTrivialVector<void*> Indexed;
    std::int32_t Current = 0;
    Registry() noexcept = default;
    ~Registry();
    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;
};
static_assert(sizeof(Registry) == kRegistryBytes);
static_assert(offsetof(Registry,Owned) == 0);
static_assert(offsetof(Registry,Indexed) == 0x18);
static_assert(offsetof(Registry,Current) == 0x30);
}  // namespace players
