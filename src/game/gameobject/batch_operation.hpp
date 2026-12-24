#pragma once
#include <cstdint>
namespace gameobject {
// Original byte b155f0: brackets composite rebuild and force creation/restore;
// pending-group setup also reads it. Preserve the recovered byte-level policy.
inline std::uint8_t& Batch_Operation_Flag() noexcept {
    static std::uint8_t value = 0;
    return value;
}
}
