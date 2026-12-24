#pragma once
#include <cstdint>
namespace engine::graphics {
void Store_Four_Floats(void* color, float x, float y, float z, float w);
void Set_Color_From_Bytes(void* color, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a);
// Truncates and retains low bytes; does not clamp. Stores in channel order so
// aliased output pointers observe the same read/write order as recovered code.
void Float_Color_To_Bytes(const float* color, std::uint8_t* r, std::uint8_t* g,
                          std::uint8_t* b, std::uint8_t* a);
}
