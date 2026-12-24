#pragma once
namespace engine::abilities {
void Install_Income_Mod_Table(void*) noexcept;
void* New_Income_Mod();
void* Delete_Income_Mod_Adjusted(void*,unsigned);
const char* Income_Mod_Name(void*);
bool Income_Mod_Property(void*,void*,void*,void*);
}
