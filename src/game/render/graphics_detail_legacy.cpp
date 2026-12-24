#include "game/profile/player_profile.hpp"
#include "graphics_detail.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "core/hook.hpp"
#include <bit>
namespace leaf {
void* Get_Current_Graphics_Detail_VR(void* output){
 const auto options=player_profile::Graphics_Options();
 auto provider=+[](void*,std::uint32_t level,engine::graphics::Graphics_Detail& detail){return (Get_Graphics_Detail_VH(level,&detail)&0xff)!=0;};
 *static_cast<engine::graphics::Graphics_Detail*>(output)=engine::graphics::Resolve_Graphics_Detail(engine::graphics::Graphics_Settings(),options,provider,nullptr);
 return output;
}
}
REIMPL_REPLACE(0x14025e500,leaf::Get_Current_Graphics_Detail_VR);
