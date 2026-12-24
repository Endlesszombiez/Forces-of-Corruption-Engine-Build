#pragma once
#include <windows.h>
#include <cstdint>
namespace engine::graphics {
std::uint8_t Fog_Enable() noexcept;
std::uintptr_t Set_Fog_Enable(std::uint8_t enabled) noexcept;
// The pass count excludes a recovered final cleanup pass. Errors return a
// checked HRESULT; legacy Begin returns zero on failure.
HRESULT Begin_Effect_Rendering(void* owner,void* context_a,void* context_b,unsigned* passes) noexcept;
HRESULT Begin_Effect_Pass(void* owner,unsigned pass) noexcept;
HRESULT End_Effect_Pass(void* owner) noexcept;
HRESULT End_Effect_Rendering(void* owner) noexcept;
HRESULT Lose_Effect_Device(void* owner) noexcept;
// Quality is explicit until the shared legacy settings owner is migrated.
HRESULT Restore_Effect_Device(void* owner,int maximum,int water_level) noexcept;
}
