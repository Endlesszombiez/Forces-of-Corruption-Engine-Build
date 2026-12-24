#pragma once
namespace engine::abilities {
void Install_Force_Cloak_Table(void*) noexcept;
void* Construct_Force_Cloak(void*);
void* New_Force_Cloak();
void* Delete_Force_Cloak(void*,unsigned);
void* Delete_Force_Cloak_Adjusted(void*,unsigned);
const char* Force_Cloak_Name(void*);
bool Force_Cloak_Property(void*,void*,void*,void*);
}
