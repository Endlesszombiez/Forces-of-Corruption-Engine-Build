#pragma once
namespace engine::abilities {
void Install_Enable_Ability_Table(void*) noexcept;
void* New_Enable_Ability();
void* Delete_Enable_Ability(void*,unsigned);
void* Delete_Enable_Ability_Adjusted(void*,unsigned);
const char* Enable_Ability_Name(void*);
bool Enable_Ability_Property(void*,void*,void*,void*);
}
