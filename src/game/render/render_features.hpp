#pragma once
#include <cstdint>
namespace engine::graphics {
struct Render_Feature_State {
    std::uint8_t Sort=1,Distortion=1,Bloom=1,Stencil=0,Bypass_Distortion=0;
    std::uint32_t Clear_Color=0x007f7f7f;
};
Render_Feature_State& Render_Features() noexcept;
void Set_Frame_Clear_Color(const float* rgb);
void Set_Stencil_Rendering(std::uint8_t value) noexcept;
void Set_Distortion_Rendering(std::uint8_t value) noexcept;
void Set_Bloom_Rendering(std::uint8_t value) noexcept;
// Independent terrain/decorations gates; all five original initial bytes are1.
struct Terrain_Feature_State {std::uint8_t Ground=1,Ribbons=1,Models=1,Shadows=1,Overlay=1;};
Terrain_Feature_State& Terrain_Features() noexcept;
std::uint32_t Terrain_Rendering_Enabled() noexcept;
void Set_Terrain_Rendering_Enabled(std::uint8_t) noexcept;
// Resource availability may clear requested gates; it never enables a gate.
void Refresh_Render_Resource_Gates() noexcept;
}
