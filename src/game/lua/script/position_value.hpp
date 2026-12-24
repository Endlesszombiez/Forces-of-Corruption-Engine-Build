#pragma once
#include <cstdint>
namespace engine::lua {
const void* Position_Type() noexcept;
void* New_Position_Value(std::uint32_t type);
void* Delete_Position_Value(void*,std::uint32_t flags);
}
