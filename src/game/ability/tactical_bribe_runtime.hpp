#pragma once
namespace engine::abilities {
void Install_Tactical_Bribe_Table(void*) noexcept;
void* Construct_Tactical_Bribe(void*);
void* New_Tactical_Bribe();
void* Delete_Tactical_Bribe_Adjusted(void*,unsigned);
const char* Tactical_Bribe_Name(void*);
bool Tactical_Bribe_Property(void*,void*,void*,void*);
}
