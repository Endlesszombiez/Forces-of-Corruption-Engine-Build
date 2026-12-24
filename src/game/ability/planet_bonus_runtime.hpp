#pragma once
namespace engine::abilities {
void Install_Planet_Bonus_Table(void*) noexcept;
void* New_Planet_Bonus();
void* Delete_Planet_Bonus_Adjusted(void*,unsigned);
const char* Planet_Bonus_Name(void*);
bool Planet_Bonus_Property(void*,void*,void*,void*);
}
