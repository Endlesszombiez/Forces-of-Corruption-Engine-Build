#include "scene_end.hpp"
#include "device.hpp"
#include "render_target.hpp"
namespace engine::graphics {
std::uintptr_t End_Render_Scene(){
 Device()->EndScene();std::uintptr_t result=0;
 if(auto* target=static_cast<alD3dRenderTarget*>(Active_Target_Storage()[0]))result=static_cast<std::uint32_t>(target->Unbind());
 if(auto* depth=static_cast<alD3dDepthBuffer*>(*Active_Depth_Storage()))return static_cast<std::uint32_t>(depth->Unbind());
 return result;
}
}
