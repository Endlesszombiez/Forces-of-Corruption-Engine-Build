#pragma once
#include <cstdint>

namespace leaf_dh {
// Existing two-table preference lookup: zero-extended first-table position,
// -1 for the exclusion table, and the original binary32 fallback otherwise.
float Attachment_Preference_Score(void* table, std::int32_t value);
}
