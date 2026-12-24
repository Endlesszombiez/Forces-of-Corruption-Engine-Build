#pragma once
namespace engine::abilities {
void* Construct_Corruption(void*);
void* New_Corruption();
void* Delete_Corruption(void*,unsigned);
void* Delete_Corruption_Adjusted(void*,unsigned);
const char* Corruption_Name(void*);
bool Corruption_Property(void*,void*,void*,void*);
}
