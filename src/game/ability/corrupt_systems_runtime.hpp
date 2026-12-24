#pragma once
namespace engine::abilities {
void Install_Corrupt_Systems_Table(void*) noexcept;
void* New_Corrupt_Systems();
void* Delete_Corrupt_Systems(void*,unsigned);
void* Delete_Corrupt_Systems_Adjusted(void*,unsigned);
const char* Corrupt_Systems_Name(void*);
bool Corrupt_Systems_Property(void*,void*,void*,void*);
}
