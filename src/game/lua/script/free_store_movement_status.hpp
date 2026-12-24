#pragma once
#include <cstdint>
namespace engine::lua {
const void* Free_Store_Movement_Status_Type() noexcept;
void* Construct_Free_Store_Movement_Status(void*);
void* Delete_Free_Store_Movement_Status(void*,std::uint32_t flags);
}
