#pragma once
namespace engine::abilities {
void Install_Combat_Bonus_Table(void*) noexcept;
void* New_Combat_Bonus();
void* Delete_Combat_Bonus_Adjusted(void*,unsigned flags);
}
