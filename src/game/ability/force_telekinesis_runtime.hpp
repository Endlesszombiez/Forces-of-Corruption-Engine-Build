#pragma once
namespace engine::abilities {
void Install_Telekinesis_Table(void*) noexcept;
void* Resolve_Telekinesis(void* actor) noexcept;
void* New_Telekinesis();
void* Delete_Telekinesis_Adjusted(void*,unsigned flags);
}
