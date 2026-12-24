#pragma once
#include <cstdint>
namespace net {
// Borrowed connection; owner serializes lifecycle changes against this lookup.
// Returns the sequencer's measured average, or zero without a sequencer.
std::uint32_t Connection_Round_Trip(void*) noexcept;
}
