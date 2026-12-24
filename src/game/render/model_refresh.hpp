#pragma once
#include <cstdint>
namespace engine::graphics {
// Original a17050: cleared before the global model refresh pass; only value 1
// permits the recovered model-suppression gate to continue. No native setter
// to 1 has been found. Preserve the byte contract for all known aliases.
inline std::uint8_t& Suppressed_Model_Override() noexcept {
    static constinit std::uint8_t value=0;return value;
}
inline bool Allow_Suppressed_Model_Refresh() noexcept {return Suppressed_Model_Override()==1;}
}
