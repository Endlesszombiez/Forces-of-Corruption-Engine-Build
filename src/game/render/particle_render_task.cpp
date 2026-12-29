#include "particle_render_task.hpp"
#include "render_task.hpp"
#include "scene_retirement.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
const void* Particle_Render_Task_Identity() noexcept {
    static const Render_Task_Type type{0,static_cast<const Render_Task_Type*>(Render_Task_Identity())};
    return &type;
}
void Install_Particle_Render_Task_Table(void* object) noexcept {
    // Complete alParticleGroupRenderTask table140819c20, in original slot order.
    static void* const table[]={reinterpret_cast<void*>(Delete_Render_Task_78),
        reinterpret_cast<void*>(Particle_Render_Task_Identity),
        reinterpret_cast<void*>(leaf::Draw_Filtered_Primitives_XA),
        reinterpret_cast<void*>(leaf::Prepare_Particle_Task_ZE)};
    Retirement_Watch::Task(static_cast<Render_Task*>(object)->Task);
    static_cast<Render_Task*>(object)->VTable=const_cast<void**>(table);
}
}
REIMPL_REPLACE(0x140175f50,engine::graphics::Particle_Render_Task_Identity);
