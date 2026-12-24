#pragma once
namespace engine::abilities {
void Install_Cable_Table(void*) noexcept;
void* New_Cable_Attack();
void* Delete_Cable(void*,unsigned flags);
void* Delete_Cable_Adjusted(void*,unsigned flags);
}
