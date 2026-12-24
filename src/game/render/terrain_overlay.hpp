#pragma once
#include "render_task.hpp"
namespace engine::graphics {
struct Terrain_Patch;
// Fog-of-war rendering is independent of the distance-fog device state.
// The byte preserves raw getter/setter values, including noncanonical nonzero.
std::uint32_t Fog_Of_War_Rendering()noexcept;
void Set_Fog_Of_War_Rendering(std::uint8_t)noexcept;
void Draw_Terrain_Overlay_Patch(void*);
struct Terrain_Overlay_Task {Render_Task Base;void* Renderer;std::int32_t Mode;std::uint32_t Reserved;};
static_assert(sizeof(Terrain_Overlay_Task)==0x78&&offsetof(Terrain_Overlay_Task,Mode)==0x70);
void* Construct_Terrain_Overlay_Task(void*,const void*,void*,void*);
Terrain_Overlay_Task* Queue_Terrain_Overlay_Task(void*,void*,void*);
void Draw_Terrain_Overlay_Task(void*,void*);
}
