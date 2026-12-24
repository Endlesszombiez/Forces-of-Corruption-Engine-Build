#pragma once
#include <cstdint>
namespace engine::graphics {
// Setup and reloads are serialized on the render thread. These bytes describe
// completed initialization, not pending shader/water quality or texture dirtiness.
struct Render_Readiness_State {
    std::uint8_t Application_Initialized=0;
    std::uint8_t Resources_Initialized=0;
};
Render_Readiness_State& Render_Readiness() noexcept;
// Retains original ordering: publish the clamped mip reduction, snapshot all
// cached textures, then drain real reloads. Repeated settings still reload.
void Set_Texture_Quality(std::int32_t reduction);
void Reload_Textures_If_Ready(std::uint8_t force);
}
