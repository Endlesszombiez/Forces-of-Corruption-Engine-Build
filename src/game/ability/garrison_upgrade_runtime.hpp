#pragma once
namespace engine::abilities {
void Install_Garrison_Upgrade_Table(void*) noexcept;
void* New_Garrison_Upgrade();
void* Delete_Garrison_Upgrade(void*,unsigned);
void* Delete_Garrison_Upgrade_Adjusted(void*,unsigned);
const char* Garrison_Upgrade_Name(void*);
bool Garrison_Upgrade_Property(void*,void*,void*,void*);
}
