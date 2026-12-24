#include "game/render/shader_quality.hpp"
#include "frame_begin.hpp"
#include "render_features.hpp"
#include "display_enumeration.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "core/hook.hpp"
void Refresh_Mode_Gates_JE() {
    engine::graphics::Refresh_Render_Resource_Gates();
    if (static_cast<std::int32_t>(engine::graphics::Shader_Quality()) < 3 &&
        static_cast<std::int32_t>(engine::graphics::Water_Quality()) > 1) {
        Apply_Mode_Gated_By_Predicate(1);
    }
    if (static_cast<std::int32_t>(engine::graphics::Shader_Quality()) < 1 &&
        engine::graphics::Water_Quality() != 0) {
        Apply_Mode_Gated_By_Predicate(0);
    }
}
namespace {
bool Prepare_Legacy_Frame(){
    // Commit owned quality before mode gates; requests retain the held capability scan.
    leaf::Apply_Pending_Texture_Quality();Refresh_Mode_Gates_JE();
    return *engine::graphics::Device_Info_Field<std::uint32_t,0x130+0x428>()==0x1002 && !engine::graphics::Shader_Quality();
}
}
namespace leaf {
bool Begin_Render_Frame_ZO(void* target,void* depth,std::uint8_t clear,std::uint8_t color,std::uint8_t stencil,std::uint32_t face){
    return engine::graphics::Begin_Render_Frame(target,depth,clear,color,stencil,face,Prepare_Legacy_Frame,&Reset_D3D_Device_ZG);
}
}
REIMPL_REPLACE(0x14017f080,Refresh_Mode_Gates_JE);
REIMPL_REPLACE(0x140178060,leaf::Begin_Render_Frame_ZO);
