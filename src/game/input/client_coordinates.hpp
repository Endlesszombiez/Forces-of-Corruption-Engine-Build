#pragma once
#include <cstdint>
namespace engine::input {
// Reads the two signed client-coordinate words in native message order.
float* Normalize_Client_Coordinates(float* out,const std::uint32_t* packed);
}
