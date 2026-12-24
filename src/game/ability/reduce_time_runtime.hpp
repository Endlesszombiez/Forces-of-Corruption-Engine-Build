#pragma once
namespace engine::abilities {
void Install_Reduce_Time_Table(void*) noexcept;
void* New_Reduce_Time();
void* Delete_Reduce_Time(void*,unsigned);
void* Delete_Reduce_Time_Adjusted(void*,unsigned);
const char* Reduce_Time_Name(void*);
bool Reduce_Time_Property(void*,void*,void*,void*);
}
