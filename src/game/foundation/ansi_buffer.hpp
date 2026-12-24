#pragma once
#include <cstdint>
namespace foundation {
// Recovered bounded copy: zero-pad through size, then force the last byte to NUL.
std::int32_t Copy_Ansi(char* buffer,const char* text,std::int32_t size) noexcept;
}
