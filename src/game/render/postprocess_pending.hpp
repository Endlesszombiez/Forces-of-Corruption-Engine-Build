#pragma once
#include <cstdint>
namespace engine::graphics {
// Separate deferred request; zero means no pending mode, not current Mode.
inline std::int32_t& Pending_Postprocess_Mode(){static std::int32_t mode=0;return mode;}
}
