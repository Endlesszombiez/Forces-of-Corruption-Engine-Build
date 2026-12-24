#pragma once
#include <cstdint>
namespace engine::lua {
const void* Land_Units_Status_Type() noexcept;
void* Construct_Land_Units_Status(void*);
const void* Formation_Status_Type() noexcept;
void* Construct_Formation_Status(void*);
void* Delete_Formation_Status(void*,std::uint32_t);
}
