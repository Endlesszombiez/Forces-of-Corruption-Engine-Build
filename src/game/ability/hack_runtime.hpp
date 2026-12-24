#pragma once
namespace engine::abilities {
void Install_Hack_Table(void*) noexcept;
void* New_Hack();
const char* Hack_Name(void*);
bool Hack_Property(void*,void*,void*,void*);
}
