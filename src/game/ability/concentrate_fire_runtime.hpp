#pragma once
namespace engine::abilities {
void Install_Concentrate_Fire_Table(void*) noexcept;
void* New_Concentrate_Fire();
void* Delete_Concentrate_Fire(void*,unsigned);
void* Delete_Concentrate_Fire_Adjusted(void*,unsigned);
const char* Concentrate_Fire_Name(void*);
bool Concentrate_Fire_Property(void*,void*,void*,void*);
bool Remove_Concentrate_Fire(void*,void*,void*);
}
