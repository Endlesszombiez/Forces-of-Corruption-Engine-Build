#pragma once
namespace engine::abilities {
void Install_Stealth_Table(void*) noexcept;
void* Construct_Stealth(void*);
void* New_Stealth();
void* Delete_Stealth_Adjusted(void*,unsigned);
const char* Stealth_Name(void*);
bool Stealth_Property(void*,void*,void*,void*);
}
