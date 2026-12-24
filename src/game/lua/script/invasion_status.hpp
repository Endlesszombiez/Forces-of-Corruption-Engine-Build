#pragma once
#include <cstdint>

namespace engine::lua {
void* Construct_Invasion_Status(void* storage);
void* New_Invasion_Status(std::int32_t type);
const void* Invasion_Status_Type() noexcept;
}
