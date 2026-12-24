#pragma once
namespace engine::abilities {
void Install_Energy_Weapon_Table(void*) noexcept;
void* New_Energy_Weapon();
void* Delete_Energy_Weapon_Adjusted(void*,unsigned);
const char* Energy_Weapon_Name(void*);
bool Energy_Weapon_Property(void*,void*,void*,void*);
}
