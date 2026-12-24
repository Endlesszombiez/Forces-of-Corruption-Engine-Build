#pragma once
namespace engine::abilities {
void Install_Force_Confuse_Table(void*) noexcept;
void* New_Force_Confuse();
void* Delete_Force_Confuse(void*,unsigned flags);
void* Delete_Force_Confuse_Adjusted(void*,unsigned flags);
}
