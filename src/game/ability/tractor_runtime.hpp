#pragma once
namespace engine::abilities {
void Install_Tractor_Table(void*) noexcept;
void* New_Tractor_Beam();
void* Delete_Tractor(void*,unsigned flags);
void* Delete_Tractor_Adjusted(void*,unsigned flags);
}
