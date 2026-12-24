#pragma once
#include <cstdint>
namespace engine::story {
void* Initialize_Subplot(void*);
void* Construct_Unloaded_Subplot(void*,const char* filename);
void Install_Subplot_Table(void*) noexcept;
void* Delete_Subplot(void*,std::uint32_t flags);
void Install_Event_Vector(void*) noexcept;
void Destroy_Event_Vector(void*) noexcept;
void* Delete_Event_Vector(void*,std::uint32_t flags);
}
