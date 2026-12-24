#pragma once
namespace engine::abilities {
void Install_Enhance_Defense_Table(void*) noexcept;
void* New_Enhance_Defense();
void* Delete_Enhance_Defense(void*,unsigned flags);
void* Delete_Enhance_Defense_Adjusted(void*,unsigned flags);
}
