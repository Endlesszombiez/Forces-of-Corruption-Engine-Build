#pragma once
#include <cstdint>
namespace players {
// Existing 294dc0 lookup: configured player colors take precedence.
void* Lookup_Color(std::int32_t index);
// Shared a16e30 mapping to native palette entries. Supported indices: 0..31.
// Unsupported indices throw instead of reading adjacent original data.
float* Fallback_Color(std::int32_t index);
}
