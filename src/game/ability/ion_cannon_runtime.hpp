#pragma once
namespace engine::abilities {
void* Construct_Ion_Cannon(void*);
void* New_Ion_Cannon();
void* Delete_Ion_Cannon(void*,unsigned);
void* Delete_Ion_Cannon_Adjusted(void*,unsigned);
const char* Ion_Cannon_Name(void*);
bool Ion_Cannon_Property(void*,void*,void*,void*);
bool Remove_Ion_Cannon(void*,void*,void*);
}
