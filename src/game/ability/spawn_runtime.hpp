#pragma once
namespace engine::abilities {
void Install_Spawn_Table(void*) noexcept;
void* New_Spawn();
void* Delete_Spawn_Adjusted(void*,unsigned);
const char* Spawn_Name(void*);
bool Spawn_Property(void*,void*,void*,void*);
}
