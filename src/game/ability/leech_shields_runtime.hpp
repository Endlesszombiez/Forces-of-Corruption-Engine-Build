#pragma once
namespace engine::abilities {
void Install_Leech_Shields_Table(void*) noexcept;
void* New_Leech_Shields();
void* Delete_Leech_Shields_Adjusted(void*,unsigned);
const char* Leech_Shields_Name(void*);
bool Leech_Shields_Property(void*,void*,void*,void*);
}
