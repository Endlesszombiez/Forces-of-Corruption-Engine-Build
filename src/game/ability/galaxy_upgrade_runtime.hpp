#pragma once
namespace engine::abilities {
void Install_Galaxy_Upgrade_Table(void*) noexcept;
void* New_Galaxy_Upgrade();
void* Delete_Galaxy_Upgrade(void*,unsigned);
void* Delete_Galaxy_Upgrade_Adjusted(void*,unsigned);
const char* Galaxy_Upgrade_Name(void*);
bool Galaxy_Upgrade_Property(void*,void*,void*,void*);
}
