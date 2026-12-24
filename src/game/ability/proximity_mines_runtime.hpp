#pragma once
namespace engine::abilities {
void Install_Proximity_Mines_Table(void*) noexcept;
void* New_Proximity_Mines();
void* Delete_Proximity_Mines(void*,unsigned);
void* Delete_Proximity_Mines_Adjusted(void*,unsigned);
const char* Proximity_Mines_Name(void*);
bool Proximity_Mines_Property(void*,void*,void*,void*);
}
