#pragma once
namespace engine::abilities {
void Install_Blast_Table(void*) noexcept;
void* New_Blast();
void* Delete_Blast(void*,unsigned);
void* Delete_Blast_Adjusted(void*,unsigned);
const char* Blast_Name(void*);
bool Blast_Property(void*,void*,void*,void*);
}
