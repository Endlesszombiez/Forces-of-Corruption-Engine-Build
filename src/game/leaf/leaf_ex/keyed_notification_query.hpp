#pragma once
#include <cstdint>

namespace leaf_ex {
// Existing keyed qword lookup, including zero keys and full-width fallback.
std::uint64_t Find_Keyed_Value_920(void* self, std::uint64_t key);
}
