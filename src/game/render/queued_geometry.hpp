#pragma once
#include <cstdint>
namespace engine::graphics {
// alRenderTask prefix used by streaming submission. Slots 0/2/3 destroy,
// draw, and fill; the member chain is at +8 and counts are at +58/+5c/+60.
struct Queued_Render_Task {
 void** Vtable;void* Chain;void* Source;void* Material;
 std::uint8_t Reserved20[0x38];std::int32_t Line_Vertices,Polygon_Vertices,Indices;
};
// Called after the camera range is applied. Leaves Render_Pass_Active set,
// as required by the following rendering stages. Does not draw or reset pools.
void Prepare_Queued_Geometry(void* context,std::uint32_t passes);
// Remove each membership before invoking the task's deleting destructor.
// Destructors may unlink the same task from other pass lists.
std::uintptr_t Clear_Render_Tasks(void* context);
}
