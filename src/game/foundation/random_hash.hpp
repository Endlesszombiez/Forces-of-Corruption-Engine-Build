#pragma once
// Pseudo-random and hash helpers. Random state is a 32-bit LCG:
//   state = state * 0x41c64e6d + 0xbdf;  sample = (state >> 10) & 0x7fff.
// The stateless-looking entry points take the state through a pointer; the
// global variant uses the original's process-wide state at 0x140a441ac.
#include <cstdint>

namespace foundation {

// 0x1405f1150: draws from the global state; returns a float in [min, max].
std::uint32_t& Perception_Random_State() noexcept;
float random_range_global(float left, float right);
// 0x1401ffbb0: draws from *state; returns a float in [min, max].
float random_range(std::uint32_t* state, float left, float right);
// 0x1401ffb40: draws from *state; returns an int in [min, max] (both inclusive).
std::int32_t random_integer(std::uint32_t* state, std::int32_t left, std::int32_t right);
// 0x1401ffc00: average of `count` samples in [0, 1), mapped to [-1, 1].
// Returns 0 for count 0.
float random_symmetric_average(std::uint32_t* state, std::uint32_t count);

// 0x1405a3950: (words[1] + words[0]) * 0x261a7 with wrapping int arithmetic.
std::int32_t hash_words2(const std::int32_t* words);
// 0x14059d110: (words[2] + words[1] + words[0]) * 0x261a7.
std::int32_t hash_words3(const std::int32_t* words);
using Words3_Hash=std::uint32_t (*)(const void*);
// Reads exactly twelve record bytes without imposing record type or alignment.
std::uint32_t hash_words3_callback(const void* record);

}  // namespace foundation
