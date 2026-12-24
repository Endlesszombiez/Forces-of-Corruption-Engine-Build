#include "texture_quality.hpp"
#include "texture_loading.hpp"
#include "texture_cache.hpp"
#include "asset_manager_state.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
Render_Readiness_State& Render_Readiness() noexcept {static Render_Readiness_State state;return state;}
void Set_Texture_Quality(std::int32_t reduction) {
    const auto clamped=reduction>4?4:reduction<0?0:reduction;
    void* owner=*Asset_Manager_Storage();
    *Texture_Quality_Field()=static_cast<std::uint32_t>(clamped);
    auto& queue=Driver_Texture_Reloads(owner);
    Driver_Texture_Cache(owner).Prepare_Reloads(queue);
    queue.Drain();
}
void Reload_Textures_If_Ready(std::uint8_t force) {
    if(Render_Readiness().Resources_Initialized)
        Driver_Texture_Cache(*Asset_Manager_Storage()).Reload_Changed(force!=0);
}
}
namespace leaf {
void Reload_Textures_If_Enabled_SZ(std::uint8_t force) {engine::graphics::Reload_Textures_If_Ready(force);}
}
REIMPL_REPLACE(0x14013ec00,engine::graphics::Set_Texture_Quality);
REIMPL_REPLACE(0x14013e840,leaf::Reload_Textures_If_Enabled_SZ);
