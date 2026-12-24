#include <cstring>
#include "game/foundation/random_hash.hpp"

#include "core/hook.hpp"

namespace foundation {
namespace {

// One LCG step; returns the new state.
std::uint32_t Step(std::uint32_t& state) {
    state = state * 0x41c64e6du + 0xbdfu;
    return state;
}

// Fraction in [0, 1] from a state value (single precision, as the original).
float Fraction(std::uint32_t value) {
    return static_cast<float>((value >> 10) & 0x7fff) / 32767.0f;
}

}  // namespace

std::uint32_t& Perception_Random_State() noexcept {static std::uint32_t value=0xf0f0f0f0u;return value;}

float random_range_global(float left, float right) {
    // Global state DAT_140a441ac.
    std::uint32_t& state = Perception_Random_State();
    float low = left;
    float high = right;
    if (left > right) {  // jbe: no swap when unordered, matching the original
        low = right;
        high = left;
    }
    const float width = high - low;
    return Fraction(Step(state)) * width + low;
}
REIMPL_REPLACE(0x1405f1150, random_range_global);

std::int32_t hash_words2(const std::int32_t* words) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(words[1] + words[0]) * 0x261a7u);
}
REIMPL_REPLACE(0x1405a3950, hash_words2);

std::int32_t hash_words3(const std::int32_t* words) {
    return static_cast<std::int32_t>(
        (static_cast<std::uint32_t>(words[2]) + static_cast<std::uint32_t>(words[1]) + static_cast<std::uint32_t>(words[0])) * 0x261a7u);
}
REIMPL_REPLACE(0x14059d110, hash_words3);

std::uint32_t hash_words3_callback(const void* record) {
    std::int32_t words[3];
    std::memcpy(words,record,sizeof words);
    return static_cast<std::uint32_t>(hash_words3(words));
}

}  // namespace foundation
