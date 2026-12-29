#pragma once
#include <cstdint>
#include "threat_terms.hpp"

namespace engine::modes {
// A ship can cover many cells. Visibility, ownership and effective type are
// fixed during one synchronous traversal. Never carry them to another query.
class ThreatQuery final {
public:
    ThreatQuery(void* grid, std::uint64_t mask, void* player, std::uint8_t relation,
                float adjustment, void* excluded, void* faction) noexcept
        : grid_(grid), mask_(mask), player_(player), relation_(relation),
          adjustment_(adjustment), excluded_(excluded), faction_(faction) {}
    float Score(std::int32_t x, std::int32_t y);

private:
    struct Entry { void* object; void* type; float weight; bool weighted; };
    Entry* Eligible(void* object);
    float Weight(Entry& entry);
    void* grid_;
    std::uint64_t mask_;
    void* player_;
    std::uint8_t relation_;
    float adjustment_;
    void* excluded_;
    void* faction_;
    Threat_Traversal traversal_;
    Entry entries_[64];
    std::uint64_t occupied_ = 0;
};
}
