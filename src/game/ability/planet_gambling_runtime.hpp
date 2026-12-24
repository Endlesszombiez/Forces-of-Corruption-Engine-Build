#pragma once
namespace engine::abilities {
void Install_Planet_Gambling_Table(void*) noexcept;
void* New_Planet_Gambling();
void* Delete_Planet_Gambling_Adjusted(void*,unsigned flags);
const char* Planet_Gambling_Name(void*);
bool Planet_Gambling_Property(void*,void*,void*,void*);
}
