#pragma once
namespace engine::abilities {
void Install_Personal_Flame_Table(void*) noexcept;
void* New_Personal_Flame();
void* Delete_Personal_Flame(void*,unsigned flags);
void* Delete_Personal_Flame_Adjusted(void*,unsigned flags);
bool Remove_Personal_Flame(void*,void*,void*);
}
