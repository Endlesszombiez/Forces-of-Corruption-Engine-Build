#pragma once
#include <cstdint>
namespace engine::lua {
const void* Unit_Movement_Status_Type() noexcept;
const void* Unit_Movement_Status_Descriptor(void*);
void* Construct_Unit_Movement_Status(void*);
void* Delete_Unit_Movement_Status(void*,std::uint32_t);
const void* Movement_Status_Type() noexcept;
void* Construct_Movement_Status(void*);
void* Delete_Movement_Status(void*,std::uint32_t);
}

namespace engine::lua {
const void* Land_Movement_Status_Descriptor(void*);
void Install_Land_Movement_Status_Tables(void*);
const void* Space_Movement_Status_Type() noexcept;
const void* Space_Movement_Status_Descriptor(void*);
void Install_Space_Movement_Status_Tables(void*);
void* Delete_Space_Movement_Status(void*,std::uint32_t);
}
