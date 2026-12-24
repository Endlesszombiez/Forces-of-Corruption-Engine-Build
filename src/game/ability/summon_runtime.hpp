#pragma once
namespace engine::abilities {
void Install_Summon_Table(void*) noexcept;
void* New_Summon();
void* Delete_Summon(void*,unsigned);
void* Delete_Summon_Adjusted(void*,unsigned);
const char* Summon_Name(void*);
bool Summon_Property(void*,void*,void*,void*);
}
