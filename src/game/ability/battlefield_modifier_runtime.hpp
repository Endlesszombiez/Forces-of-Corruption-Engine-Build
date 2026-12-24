#pragma once
namespace engine::abilities {
void Install_Battlefield_Modifier_Table(void*) noexcept;
void* New_Battlefield_Modifier();
void* Delete_Battlefield_Modifier_Adjusted(void*,unsigned flags);
}
