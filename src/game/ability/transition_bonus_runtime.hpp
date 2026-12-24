#pragma once
namespace engine::abilities {
void Install_Transition_Bonus_Table(void*) noexcept;
void* New_Transition_Bonus();
void* Delete_Transition_Bonus(void*,unsigned flags);
void* Delete_Transition_Bonus_Adjusted(void*,unsigned flags);
}
