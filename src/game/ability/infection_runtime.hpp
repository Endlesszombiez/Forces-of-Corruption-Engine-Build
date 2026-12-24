#pragma once
namespace engine::abilities {
void Install_Infection_Table(void*) noexcept;
void* New_Infection();
void* Delete_Infection_Adjusted(void*,unsigned);
const char* Infection_Name(void*);
bool Infection_Property(void*,void*,void*,void*);
}
