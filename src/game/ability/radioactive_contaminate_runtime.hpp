#pragma once
namespace engine::abilities {
void Install_Radioactive_Contaminate_Table(void*) noexcept;
void* New_Radioactive_Contaminate();
void* Delete_Radioactive_Contaminate_Adjusted(void*,unsigned);
const char* Radioactive_Contaminate_Name(void*);
bool Radioactive_Contaminate_Property(void*,void*,void*,void*);
}
