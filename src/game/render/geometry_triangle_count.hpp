#pragma once
#include <cstdint>

namespace engine::graphics {
// Original13e880: signed count at+24; null geometry returns zero.
std::int32_t Geometry_Triangle_Count(const void* geometry);
}
