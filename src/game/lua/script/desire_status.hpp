#pragma once
#include <cstdint>

namespace engine::lua {
const void* Base_Level_Status_Type() noexcept;
void* New_Base_Level_Status(std::int32_t type);
const void* Desire_Status_Type() noexcept;
void* New_Desire_Status(std::uint32_t type);
}
