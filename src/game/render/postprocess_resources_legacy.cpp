#include <windows.h>
#include "game/render/postprocess_resources.hpp"
#include "game/render/transition_effects.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "core/hook.hpp"
#include <memory>
namespace {
long Create_Legacy_Transition(engine::graphics::Transition_Kind kind,void*,alD3dTransitionEffect** out){
    const bool wipe=kind==engine::graphics::Transition_Kind::Linear_Wipe;
    std::unique_ptr<void,void(*)(void*)> storage(foundation::Allocate(wipe?0x58:0x40),foundation::Deallocate);
    *out=static_cast<alD3dTransitionEffect*>(wipe?leaf::Construct_Linear_Wipe_PS(storage.get()):leaf::Construct_Alpha_Fade_OU(storage.get()));
    storage.release();return S_OK;
}
}
namespace leaf {
std::uint32_t Initialize_Transition_Resources_QH(){return engine::graphics::Initialize_Postprocess_Resources(Create_Legacy_Transition,nullptr);}

}
REIMPL_REPLACE(0x14017dc80,leaf::Initialize_Transition_Resources_QH);
