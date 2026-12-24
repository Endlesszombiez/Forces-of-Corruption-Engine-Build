#include "shader_quality.hpp"
#include "display_enumeration.hpp"
#include "effect_globals.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
Shader_Quality_State& Shader_Quality_Settings() noexcept {static Shader_Quality_State state;return state;}
std::int32_t Shader_Quality() noexcept {return Shader_Quality_Settings().Current;}
Shader_Quality_State& Water_Quality_Settings() noexcept {static Shader_Quality_State state{2,-1};return state;}
std::int32_t Water_Quality() noexcept {return Water_Quality_Settings().Current;}
std::int32_t Apply_Pending_Owned_Effect_Quality() noexcept {auto& water=Water_Quality_Settings();return Apply_Pending_Effect_Quality(water.Current,water.Pending);}
std::uint32_t Shader_Capability_Level_For(std::uint16_t version) noexcept {
    // Original descending scan compares only 0,0x103,0x104 after the0x200 fast path.
    return version>=0x200?3u:version>=0x104?2u:version>=0x103?1u:0u;
}
std::uint32_t Shader_Capability_Level() noexcept {return Shader_Capability_Level_For(*Device_Info_Field<std::uint16_t,0xcc>());}
void Request_Shader_Quality(std::int32_t requested) noexcept {
    const auto maximum=static_cast<std::int32_t>(Shader_Capability_Level());
    Shader_Quality_Settings().Pending=requested>maximum?maximum:requested;
}
std::int32_t Apply_Pending_Effect_Quality(std::int32_t& water_current,std::int32_t& water_pending) noexcept {
    auto& state=Shader_Quality_Settings();bool changed=false;
    if(state.Pending!=-1&&state.Pending!=state.Current){state.Current=state.Pending;changed=true;}
    if(water_pending!=-1&&water_pending!=water_current){water_current=water_pending;changed=true;}
    HRESULT status=S_FALSE;
    if(changed&&Effects_Initialized())
        status=Reload_All_Cached_Effects(Default_Effect(),Global_Engine_Effect(),{state.Current,water_current});
    state.Pending=-1;water_pending=-1;return status;
}
}
namespace leaf {
void Clamp_Global_Word_Limit_SC(std::int32_t value){engine::graphics::Request_Shader_Quality(value);}
std::uint32_t Scan_Global_Word_Table_SD(){return engine::graphics::Shader_Capability_Level();}
}
REIMPL_REPLACE(0x140178990,engine::graphics::Request_Shader_Quality);
REIMPL_REPLACE(0x140178a70,engine::graphics::Shader_Capability_Level);
REIMPL_REPLACE(0x1401789f0,engine::graphics::Shader_Quality);
REIMPL_REPLACE(0x14013f100,engine::graphics::Shader_Quality);
REIMPL_REPLACE(0x14013f0f0,leaf::Clamp_Global_Word_Limit_SC);
REIMPL_REPLACE(0x14013f110,leaf::Scan_Global_Word_Table_SD);

REIMPL_REPLACE(0x140178a60,engine::graphics::Water_Quality);
REIMPL_REPLACE(0x14013f200,engine::graphics::Water_Quality);
