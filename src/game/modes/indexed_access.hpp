#pragma once
#include <cstdint>

namespace engine::modes {
// Existing count and indexed-access owners; manager must be non-null.
std::int32_t Mode_Count(const void* manager);
void* Mode_At(const void* manager, std::int32_t index);
}
