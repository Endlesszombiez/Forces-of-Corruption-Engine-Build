#include "shader_quality.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "core/hook.hpp"
namespace leaf {
void Apply_Pending_Texture_Quality() {
    engine::graphics::Apply_Pending_Owned_Effect_Quality();
}
}
REIMPL_REPLACE(0x140178b10,leaf::Apply_Pending_Texture_Quality);
