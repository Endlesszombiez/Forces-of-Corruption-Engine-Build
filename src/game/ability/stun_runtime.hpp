#pragma once
namespace engine::abilities {
void Install_Stun_Table(void*) noexcept;
void* New_Stun();
void* Delete_Stun(void*,unsigned);
void* Delete_Stun_Adjusted(void*,unsigned);
const char* Stun_Name(void*);
bool Stun_Property(void*,void*,void*,void*);
}
