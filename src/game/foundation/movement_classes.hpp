#pragma once
#include "enum_conversion.hpp"
namespace foundation {
void*& Movement_Class_Enum_Slot();
bool Initialize_Movement_Class_Enum();
void* Get_Movement_Class_Manager();
void* Peek_Movement_Class_Manager() noexcept;
void Shutdown_Movement_Class_Manager() noexcept;
void* Movement_Class_Holder() noexcept;
void Reset_Movement_Class_Holder() noexcept;
void* Construct_Movement_Class_Manager(void* self);
void* Destroy_Movement_Class_Manager(void* self,std::uint32_t flags);
}
