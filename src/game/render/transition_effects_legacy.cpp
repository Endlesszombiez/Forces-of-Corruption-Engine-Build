#include "game/render/transition_effects.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "core/hook.hpp"
#include <memory>
#include <new>
namespace leaf {
void* Construct_Linear_Wipe_PS(void* storage){std::unique_ptr<alD3dEffectInstance> shader(static_cast<alD3dEffectInstance*>(Create_Named_Effect_Instance(engine::graphics::Transition_Shader_Name(engine::graphics::Transition_Kind::Linear_Wipe))));auto* value=::new(storage) alD3dTransitionEffectLinearWipe(shader.get());shader.release();return value;}
void* Construct_Alpha_Fade_OU(void* storage){std::unique_ptr<alD3dEffectInstance> shader(static_cast<alD3dEffectInstance*>(Create_Named_Effect_Instance(engine::graphics::Transition_Shader_Name(engine::graphics::Transition_Kind::Alpha_Fade))));auto* value=::new(storage) alD3dTransitionEffectAlphaFade(shader.get());shader.release();return value;}
}
REIMPL_REPLACE(0x1401b1b10,leaf::Construct_Linear_Wipe_PS);
REIMPL_REPLACE(0x1401b20b0,leaf::Construct_Alpha_Fade_OU);
