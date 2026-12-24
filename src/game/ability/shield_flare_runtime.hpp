#pragma once
namespace engine::abilities {
void Install_Shield_Flare_Table(void*) noexcept;
void* New_Shield_Flare();
void* Delete_Shield_Flare(void*,unsigned);
void* Delete_Shield_Flare_Adjusted(void*,unsigned);
const char* Shield_Flare_Name(void*);
bool Shield_Flare_Property(void*,void*,void*,void*);
}
