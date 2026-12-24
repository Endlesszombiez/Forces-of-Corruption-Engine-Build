#pragma once
#include <cstdint>

namespace gameobject {
// Existing member-count owner: null member returns zero; object must be non-null.
std::int32_t Hardpoint_Count(const void* object);
}
