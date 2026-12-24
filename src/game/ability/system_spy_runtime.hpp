#pragma once
namespace engine::abilities {
void Install_System_Spy_Table(void*) noexcept;
void* New_System_Spy();
void* Delete_System_Spy_Adjusted(void*,unsigned flags);
}
