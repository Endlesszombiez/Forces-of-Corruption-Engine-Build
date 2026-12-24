#pragma once
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

class GameObjectClass;
template<class T> class DynamicVectorClass;

namespace leaf {
// The map preview uses the base amount. AI movement scales it once per stop.
std::optional<std::int32_t> Base_Bribe_Cost_PL(const DynamicVectorClass<GameObjectClass*>& members,
    bool easily_bribed);

struct Fleet_Tolls {
    std::vector<std::int32_t> ByOwner;
    std::int32_t Total = 0;
};

// The caller resolves the route first. Only intermediate planets collect bribes.
// A missing quote rejects the order, while a valid quote can total zero.
std::optional<Fleet_Tolls> Quote_Fleet_Route_PL(void* registry, void* fleet,
    std::span<const std::uint32_t> path, std::int32_t player_count);
}
