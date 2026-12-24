#pragma once
namespace engine::abilities {
void Install_Arc_Table(void*) noexcept;
void* New_Arc_Sweep();
void* Delete_Arc_Adjusted(void*,unsigned flags);
}
