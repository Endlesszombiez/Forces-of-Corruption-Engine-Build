#pragma once
namespace engine::abilities {
void Install_Laser_Defense_Table(void*) noexcept;
void* New_Laser_Defense();
void* Delete_Laser_Defense(void*,unsigned);
void* Delete_Laser_Defense_Adjusted(void*,unsigned);
const char* Laser_Defense_Name(void*);
bool Laser_Defense_Property(void*,void*,void*,void*);
}
