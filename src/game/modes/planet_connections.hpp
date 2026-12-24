#pragma once
#include <cstdint>
namespace engine::modes {
// Borrowed galactic planet links, using the existing table/record accessors.
bool Planet_Connection_Contains(void* behavior,void* planet,void* other);
std::int32_t Planet_Connection_Count(void* behavior,void* planet);
void* Planet_Connection_At(void* behavior,std::int32_t index);
}
