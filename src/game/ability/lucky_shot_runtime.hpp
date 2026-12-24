#pragma once
namespace engine::abilities {
void* Construct_Lucky_Shot(void*);
void* New_Lucky_Shot();
void* Delete_Lucky_Shot(void*,unsigned);
void* Delete_Lucky_Shot_Adjusted(void*,unsigned);
const char* Lucky_Shot_Name(void*);
bool Lucky_Shot_Property(void*,void*,void*,void*);
bool Remove_Lucky_Shot(void*,void*,void*);
}
