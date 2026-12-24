#include "terrain_bake_resources.hpp"
#include "terrain_baking.hpp"
#include "render_target.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include <climits>
namespace engine::graphics {
Terrain_Bake_Resources& Terrain_Bake_Resources_For(void* object){if(!object)throw std::invalid_argument("Missing terrain bake renderer");auto& s=*static_cast<Terrain_Bake_Resources*>(object);if(!s.Resolution||s.Resolution>INT32_MAX)throw std::invalid_argument("Invalid terrain bake resolution");return s;}
std::uint8_t& Terrain_Bake_Target_Refresh() noexcept{static std::uint8_t refresh=1;return refresh;}
alD3dRenderTarget* Ensure_Terrain_Bake_Target(void* object){auto& r=Terrain_Bake_Resources_For(object);if(r.Target&&r.Target->Width==int(r.Resolution)&&r.Target->Height==int(r.Resolution)&&r.Target->Texture&&!Terrain_Bake_Target_Refresh())return r.Target;auto* next=static_cast<alD3dRenderTarget*>(Create_Render_Target(int(r.Resolution),int(r.Resolution)));if(!next)return nullptr;next->AddRef();auto* old=r.Target;r.Target=next;if(old)old->Release();return next;}
alD3dDepthBuffer* Ensure_Terrain_Bake_Depth(void* object){auto& r=Terrain_Bake_Resources_For(object);if(r.Depth&&r.Depth->Width==int(r.Resolution)&&r.Depth->Height==int(r.Resolution)&&r.Depth->Surface)return r.Depth;auto* next=static_cast<alD3dDepthBuffer*>(Create_Depth_Buffer_Format(int(r.Resolution),int(r.Resolution),D3DFMT_D16));if(!next)return nullptr;next->AddRef();auto* old=r.Depth;r.Depth=next;if(old)old->Release();return next;}
}

namespace leaf {
void* Ensure_D3d_Depth_Buffer_OU(void* self){return engine::graphics::Ensure_Terrain_Bake_Depth(self);}
}
REIMPL_REPLACE(0x140193f60,leaf::Ensure_D3d_Depth_Buffer_OU);
