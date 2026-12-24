#pragma once
#include <cstdint>

namespace foundation {
// Original 41b470: pointer-vector bounds at +10/+18, full signed64 SAR3 result.
// Callers retain their own low32/full64 interpretation; no cached count.
std::int64_t Formation_Member_Count(const void* self) noexcept;
// Original 66fc90: unchecked pointer load, signed32 index, no retain.
void* Formation_Member_At(const void* self, std::int32_t index) noexcept;
}
