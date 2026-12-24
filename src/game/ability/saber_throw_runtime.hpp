#pragma once
namespace engine::abilities {
void Install_Saber_Throw_Table(void*) noexcept;
void* New_Saber_Throw();
void* Delete_Saber_Throw(void*,unsigned);
void* Delete_Saber_Throw_Adjusted(void*,unsigned);
const char* Saber_Throw_Name(void*);
bool Saber_Throw_Property(void*,void*,void*,void*);
}
