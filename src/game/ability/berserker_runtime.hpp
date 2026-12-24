#pragma once
namespace engine::abilities {
void Install_Berserker_Table(void*) noexcept;
void* New_Berserker();
void* Delete_Berserker(void*,unsigned);
void* Delete_Berserker_Adjusted(void*,unsigned);
const char* Berserker_Name(void*);
bool Berserker_Property(void*,void*,void*,void*);
}
