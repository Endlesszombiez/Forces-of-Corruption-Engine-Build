#pragma once
#include <cstdint>
namespace engine::graphics {
// Submission owns visibility, cloud state, effect refresh and all terrain task
// queues. Exceptions leave earlier tasks queued for caller cleanup.
struct Terrain_Submission_Options {int Shadow_Quality=1,Water_Level=1;};
// Context begins with camera pointer and view flags at+1c. Source/renderer and
// selected resources must outlive tasks; serialize selection through drawing.
void Submit_Visible_Terrain(void* renderer,void* context,const Terrain_Submission_Options&);
}
