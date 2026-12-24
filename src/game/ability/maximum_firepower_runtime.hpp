#pragma once
namespace engine::abilities {
void* Construct_Maximum_Firepower(void*);
void* New_Maximum_Firepower();
void* Delete_Maximum_Firepower(void*,unsigned);
void* Delete_Maximum_Firepower_Adjusted(void*,unsigned);
const char* Maximum_Firepower_Name(void*);
bool Maximum_Firepower_Property(void*,void*,void*,void*);
bool Remove_Maximum_Firepower(void*,void*,void*);
}
