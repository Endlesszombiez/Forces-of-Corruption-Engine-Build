#pragma once
namespace engine::abilities {
void Install_Force_Sight_Table(void*) noexcept;
void* New_Force_Sight();
void* Delete_Force_Sight(void*,unsigned);
void* Delete_Force_Sight_Adjusted(void*,unsigned);
const char* Force_Sight_Name(void*);
bool Force_Sight_Property(void*,void*,void*,void*);
}
