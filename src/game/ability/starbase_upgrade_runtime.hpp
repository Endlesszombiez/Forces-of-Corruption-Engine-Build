#pragma once
namespace engine::abilities {
void Install_Starbase_Upgrade_Table(void*) noexcept;
void* New_Starbase_Upgrade();
void* Delete_Starbase_Upgrade(void*,unsigned);
void* Delete_Starbase_Upgrade_Adjusted(void*,unsigned);
const char* Starbase_Upgrade_Name(void*);
void* Construct_Starbase_Upgrade(void*);
}
