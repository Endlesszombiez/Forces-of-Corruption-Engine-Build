#pragma once
namespace engine::abilities {
void Install_Buzz_Droids_Table(void*) noexcept;
void* New_Buzz_Droids();
void* Delete_Buzz_Droids(void*,unsigned);
void* Delete_Buzz_Droids_Adjusted(void*,unsigned);
const char* Buzz_Droids_Name(void*);
bool Buzz_Droids_Property(void*,void*,void*,void*);
}
