#pragma once
namespace engine::abilities {
void Install_Black_Market_Table(void*) noexcept;
void* New_Black_Market();
const char* Black_Market_Name(void*);
bool Black_Market_Property(void*,void*,void*,void*);
}
