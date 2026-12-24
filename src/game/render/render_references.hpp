#pragma once
#include <cstdint>
namespace engine::graphics {
enum class Render_Reference : unsigned {Cloud,Fog_Of_War,Sky_Cube,Reflection,Refraction};
void* Render_Reference_Value(Render_Reference slot) noexcept;
// Changed assignments preserve the actual AddRef/Release count in RAX. Original
// no-change paths left incoming RAX untouched;their defined native result is zero.
std::uintptr_t Assign_Render_Reference(Render_Reference slot,void* object);
void Clear_Render_References();
void Release_Render_Reference_On_Exit(Render_Reference slot);
int Initialize_Render_Reference_On_Exit(Render_Reference slot) noexcept;
std::uintptr_t Set_Cloud_Texture(void* object);
std::uintptr_t Set_Fog_Of_War_Texture(void* object);
std::uintptr_t Set_Sky_Cube_Texture(void* object);
std::uintptr_t Set_Reflection_Texture(void* object);
std::uintptr_t Set_Refraction_Texture(void* object);
std::uintptr_t Set_Sky_Cube_If_Compatible(void* object);
void* Cloud_Texture() noexcept;
void* Fog_Of_War_Texture() noexcept;
void* Sky_Cube_Texture() noexcept;
void* Reflection_Texture() noexcept;
void* Refraction_Texture() noexcept;
}
