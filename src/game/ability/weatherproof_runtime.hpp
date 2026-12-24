#pragma once
namespace engine::abilities {
void Install_Weatherproof_Table(void*) noexcept;
void* New_Weatherproof();
void* Delete_Weatherproof(void*,unsigned);
void* Delete_Weatherproof_Adjusted(void*,unsigned);
const char* Weatherproof_Name(void*);
bool Weatherproof_Property(void*,void*,void*,void*);
}
