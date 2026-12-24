#pragma once
#include <cstdint>
namespace behaviors {
// Original a440ec: one writable process-lifetime ring size shared by all readers.
inline std::int32_t& Squad_Leader_Trail_Size() { static std::int32_t size=200; return size; }
}
