#pragma once
namespace engine::abilities {
void Install_Find_Weakness_Table(void*) noexcept;
void* New_Find_Weakness();
void* Delete_Find_Weakness(void*,unsigned flags);
void* Delete_Find_Weakness_Adjusted(void*,unsigned flags);
}
