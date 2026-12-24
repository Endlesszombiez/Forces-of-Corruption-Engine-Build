#pragma once
namespace engine::abilities {
void Install_Siphon_Credits_Table(void*) noexcept;
void* New_Siphon_Credits();
void* Delete_Siphon_Credits(void*,unsigned flags);
void* Delete_Siphon_Credits_Adjusted(void*,unsigned flags);
}
