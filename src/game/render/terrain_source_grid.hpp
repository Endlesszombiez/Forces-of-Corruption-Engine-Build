#pragma once
#include "terrain_renderer.hpp"
namespace engine::graphics {
// Source ABI arrays are cells18, colors30, normal indices48. Their storage is
// owned by the source; material records, source attachments and names survive.
std::int32_t Terrain_Grid_Dimension(std::int32_t) noexcept;
// The recovered rectangle grows to ceil(samples/31)*31+1 through float/SSE
// conversion. Valid sizes must fit the source vectors. Overlapping cell rows
// survive; new cells are zero when initially empty, otherwise ff000000. Colors
// retain their linear prefix and newly exposed colors initialize to zero.
// With rebuild=true stage normals and a complete renderer before publication;
// failure preserves the entire old source/renderer. Success invalidates borrowed
// array pointers. With rebuild=false the caller must serialize a later renderer
// rebuild before drawing, matching the existing worker-thread resize boundary.
std::uintptr_t Resize_Terrain_Source_Grid(void*,std::int32_t,std::int32_t,const Effect_Load_Options&,bool may_load,bool rebuild);
std::uintptr_t Resize_Terrain_Source_Grid_With_Shared_Quality(void*,std::int32_t,std::int32_t);
Terrain_Renderer* Rebuild_Terrain_Source_Renderer(void*,const Effect_Load_Options&,bool may_load);
Terrain_Renderer* Rebuild_Terrain_Source_Renderer_With_Shared_Quality(void*);
}
