#include "game/render/shader_quality.hpp"
// Effect cloning uses the shared owned shader and water limits.
// This boundary is deliberately not a claim of independent resource restore.
#include "game/render/effect_object.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "core/hook.hpp"
namespace leaf {
bool Render_Effect_Is_Ready_WC(void* self) {
    return engine::graphics::Restore_Effect_Device(static_cast<std::byte*>(self)-0x30,
        engine::graphics::Shader_Quality(),engine::graphics::Water_Quality())==S_OK;
}
REIMPL_REPLACE(0x1401ae5f0,leaf::Render_Effect_Is_Ready_WC);
}
namespace engine::graphics {
const Resource_Methods Effect_Resource_Methods={Delete_Effect_Resource,
    +[](void* resource)->std::uint8_t{return leaf::alD3dEffect_On_Lost_Device_MQ(resource);},
    leaf::Render_Effect_Is_Ready_WC};
}
