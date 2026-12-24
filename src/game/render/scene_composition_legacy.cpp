#include "game/render/render_features.hpp"
#include "game/render/scene_composition.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "core/hook.hpp"
#include <cstdint>
#include <system_error>
namespace {
struct Context {std::uint8_t Prefix[0x20];std::uint8_t Distortion,Bloom;std::uint8_t Padding[2];engine::graphics::Bloom_Settings Settings;};
static_assert(offsetof(Context,Distortion)==0x20&&offsetof(Context,Bloom)==0x21&&offsetof(Context,Settings)==0x24);
void Check(HRESULT hr){if(FAILED(hr))throw std::system_error(static_cast<int>(hr),std::system_category(),"Scene composition");}
}
namespace leaf {
void Render_Bloom_SM(void* self){
 // Availability gates are shared with frame startup and queued rendering.
 if(!engine::graphics::Render_Features().Bloom)return;
 auto& context=*static_cast<Context*>(self);if(!context.Bloom)return;
 Check(engine::graphics::Compose_Bloom(context.Settings));
}
std::uintptr_t Draw_Distortion_Effect_SS(void* self){
 if(!engine::graphics::Render_Features().Distortion||!static_cast<Context*>(self)->Distortion||engine::graphics::Render_Features().Bypass_Distortion)return 0;
 return static_cast<std::uint32_t>(engine::graphics::Compose_Distortion());
}
}
REIMPL_REPLACE(0x140183a30,leaf::Render_Bloom_SM);
REIMPL_REPLACE(0x140183d80,leaf::Draw_Distortion_Effect_SS);
