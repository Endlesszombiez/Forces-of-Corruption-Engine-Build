#pragma once
#include <cstdint>

namespace leaf_f {
// Original27d370; existing native owner in leaf_f_objects.cpp.
void Log_Masked_Formatted(std::uint32_t mask, const char* format, ...);
}
