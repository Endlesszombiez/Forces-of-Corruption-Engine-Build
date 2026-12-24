#pragma once
#include <cstdint>
namespace engine::graphics {
// Render-thread updates of an existing grid. Region bounds use terrain sample
// coordinates; the inclusive upper edge expands by one before patch division.
// A failed patch keeps its dirty flags; earlier patches may already be updated.
void Update_Terrain_Renderer_Patch(void*,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t);
void Update_Terrain_Renderer_Region(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t);
void Update_All_Terrain_Renderer_Patches(void*,std::uint8_t,std::uint8_t,std::uint8_t);
void Refresh_Terrain_Renderer_Water(void*);
}
