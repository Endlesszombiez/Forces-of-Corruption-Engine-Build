#pragma once
#include <cstdint>
struct IDirect3DDevice9;
namespace engine::graphics {
// Startup captures the device's advisory texture-memory estimate. Keep the last
// snapshot through reset/release, matching the recovered application lifetime.
std::uint32_t Device_Texture_Memory() noexcept;
std::uint32_t* Device_Texture_Memory_Storage() noexcept;
void Capture_Device_Texture_Memory(IDirect3DDevice9& device) noexcept;
// Nonmaskable multisampling: UI level0 disables, levelN selects qualityN-1.
// Access to the shared selection and memory snapshot is caller serialized.
std::int32_t Multisample_Quality_Levels() noexcept;
std::uint32_t Set_Multisample_Quality(std::int32_t requested) noexcept;
}
