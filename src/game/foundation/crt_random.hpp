#pragma once
#include <cstdint>
namespace foundation {
// This module's native CRT per-thread stream, shared with direct rand/srand.
std::int32_t Crt_Random() noexcept;
void Seed_Crt_Random(std::uint32_t seed) noexcept;
}
