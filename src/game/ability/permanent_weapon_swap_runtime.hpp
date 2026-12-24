#pragma once
namespace engine::abilities {
void Install_Permanent_Weapon_Swap_Table(void*) noexcept;
void* New_Permanent_Weapon_Swap();
void* Delete_Permanent_Weapon_Swap(void*,unsigned);
void* Delete_Permanent_Weapon_Swap_Adjusted(void*,unsigned);
const char* Permanent_Weapon_Swap_Name(void*);
bool Permanent_Weapon_Swap_Property(void*,void*,void*,void*);
}
