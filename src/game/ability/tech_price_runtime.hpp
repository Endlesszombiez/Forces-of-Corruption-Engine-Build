#pragma once
namespace engine::abilities {
void Install_Tech_Price_Table(void*) noexcept;
void* New_Tech_Price();
void* Delete_Tech_Price_Adjusted(void*,unsigned);
const char* Tech_Price_Name(void*);
bool Tech_Price_Property(void*,void*,void*,void*);
}
