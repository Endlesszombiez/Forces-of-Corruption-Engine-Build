#pragma once
#include <cstdint>
namespace foundation {
// Read-only view of shared writable process storage; no initialization or reset.
const std::int32_t* Quaternion_Next_Axes() noexcept;
}
