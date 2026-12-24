#pragma once
#include <windows.h>
#include <cstdint>
namespace engine::graphics {
void Clear_Effect_Selection(void* owner) noexcept;
HRESULT Select_Effect_Technique(void* effect,std::int32_t maximum,std::int32_t water_level) noexcept;
std::uintptr_t Set_Effect_Texture(void* effect,std::int32_t index,void* texture);
HRESULT Collect_Effect_Textures(void* effect) noexcept;
}
