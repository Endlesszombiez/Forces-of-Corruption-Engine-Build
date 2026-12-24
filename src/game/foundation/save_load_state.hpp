#pragma once
#include <cstdint>
namespace foundation {
// Process-wide save/load state, originally zero-filled at a7bed0/5/6/8.
// The generation wraps modulo 2^32. Callers retain their original increment
// and publication order; no scope guard resets flags on exceptions.
std::uint32_t& save_load_generation() noexcept;
std::uint32_t& selected_save_metadata() noexcept;
// Flags retain all eight bits. Getters zero-extend the byte, rather than
// normalizing to bool (legacy-reference consumers still test nonzero).
std::uint32_t load_flag() noexcept;
void set_load_flag(std::uint8_t value) noexcept;
std::uint32_t legacy_reference_flag() noexcept;
void set_legacy_reference_flag(std::uint8_t value) noexcept;
}
