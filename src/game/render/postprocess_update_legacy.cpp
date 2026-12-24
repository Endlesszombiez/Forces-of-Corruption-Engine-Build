#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/render/render_diagnostics.hpp"
#include "core/hook.hpp"
namespace leaf {
std::uintptr_t Update_Postprocess_TR(float delta){
    auto& state=engine::graphics::Postprocess();if(!state.Mode)return 0;
    // Diagnostic control, names and state reads are owned by the engine.
    if(static_cast<std::int32_t>(engine::graphics::Render_Diagnostics_Level())>=1)engine::graphics::Dump_Render_States();
    return engine::graphics::Update_Primitive_Postprocess(delta);
}
}
REIMPL_REPLACE(0x140181c50,leaf::Update_Postprocess_TR);
