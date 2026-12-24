#pragma once
#include <array>
#include <bit>
#include <cstdint>
#include <vector>

namespace engine::ai {
// The complete ordered input to Collect_Planets_With_Travel_Pairs_TO and
// Planet_Travel_Distance_PG. No game addresses survive a load or map change.
struct Travel_Inputs {
    std::vector<std::uint32_t> words;
    void Begin(std::uint32_t count, float limit, float divisor) {
        words.clear();
        words.push_back(count);
        words.push_back(std::bit_cast<std::uint32_t>(limit));
        words.push_back(std::bit_cast<std::uint32_t>(divisor));
    }
    void Planet(std::uint32_t object, std::uint32_t type, const float* position,
                bool eligible, std::uint32_t links) {
        words.push_back(object);
        words.push_back(type);
        for (int i=0; i<3; ++i) words.push_back(std::bit_cast<std::uint32_t>(position[i]));
        words.push_back(eligible);
        words.push_back(links);
    }
    void Connection(std::uint32_t target) { words.push_back(target); }
};

struct Travel_Weight_Cache {
    struct Entry {
        Travel_Inputs inputs;
        std::vector<std::uint32_t> ids;
        std::vector<double> weights;
        bool Matches(const Travel_Inputs& candidate) const noexcept {
            return !inputs.words.empty() && inputs.words == candidate.words;
        }
    };
    // One entry per player and policy. Unsupported sizes use the ordinary
    // calculation. Exact input comparison permits multiple changes in a tick.
    std::array<std::array<Entry,2>,16> slots;
    Travel_Inputs scratch;
    std::uint64_t reused=0, calculated=0, verified=0;
    bool audit=false;
    Entry* Select(int player, bool symmetric, int count) noexcept {
        if (player < 0 || static_cast<unsigned>(player) >= slots.size() ||
            count < 64 || count > 512) return nullptr;
        return &slots[player][symmetric];
    }
};
inline Travel_Weight_Cache& Travel_Weights() {
    static thread_local Travel_Weight_Cache cache;
    return cache;
}
}
