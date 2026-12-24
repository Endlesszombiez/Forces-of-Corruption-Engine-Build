#pragma once
namespace engine::abilities {
void Install_Hero_Protection_Table(void*) noexcept;
void* New_Hero_Protection();
void* Delete_Hero_Protection(void*,unsigned flags);
void* Delete_Hero_Protection_Adjusted(void*,unsigned flags);
}
