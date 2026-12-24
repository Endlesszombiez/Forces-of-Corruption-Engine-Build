#pragma once
#include <cstdint>
namespace players {
std::int32_t Color_Count();
std::uint32_t* Color_At(std::int32_t index);
void Reset_Colors();
void Shutdown_Colors();
}
