#include "graphics_detail.hpp"
#include <stdexcept>
namespace engine::graphics {
namespace {
// Built-in records recovered byte-for-byte. They differ from XML Default_N.
constexpr Graphics_Detail fallback[]={
 {0,3,2,true,false,false,false,0,.6f,.5f,1,.2f,1024,768,0},
 {0,3,2,true,false,false,false,0,.6f,.5f,1,.2f,1024,768,0},
 {0,3,2,true,false,true,true,0,.8f,.7f,2,.6f,1024,768,0},
 {0,3,2,true,true,true,true,0,1,1,3,1,1280,960,1}
};
Graphics_Detail_State settings;
}
Graphics_Detail_State& Graphics_Settings() noexcept {return settings;}
const Graphics_Detail& Fallback_Graphics_Detail(std::uint32_t level){
 if(level>=std::size(fallback))throw std::out_of_range("graphics detail level");
 return fallback[level];
}
std::uint32_t Reduced_Graphics() noexcept {return settings.Reduced;}
void Set_Reduced_Graphics(std::uint8_t enabled) noexcept {settings.Reduced=enabled;}
Graphics_Detail Resolve_Graphics_Detail(Graphics_Detail_State& state,
 const Graphics_Options& options,Graphics_Detail_Provider provider,void* context){
 auto detail=Fallback_Graphics_Detail(static_cast<std::uint32_t>(options.Level));
 if(!state.Hardware_Failed){
  if(!provider)throw std::invalid_argument("graphics detail provider");
  if(!provider(context,static_cast<std::uint32_t>(options.Level),detail))state.Hardware_Failed=true;
 }
 for(std::size_t i=0;i<options.Overrides.size();++i){
  const auto value=options.Overrides[i];if(value==-1)continue;
  switch(i){
   case 0:detail.Texture=value;break;
   case 1:detail.Shader=value;break;
   case 2:detail.Water=value;break;
   case 3:detail.Shadow_Volumes=value!=0;break;
   case 4:detail.Soft_Shadows=value!=0;break;
   case 5:detail.Heat=value!=0;break;
   case 6:detail.Bloom=value!=0;break;
   case 7:detail.Particles=static_cast<float>(value)*.01f;break;
   case 8:detail.Mesh=static_cast<float>(value)*.01f;break;
   case 9:detail.Shadow_Detail=value;break;
   case 10:detail.Environment=static_cast<float>(value)*.01f;break;
  }
 }
 if(!(0.9f>=detail.Environment))detail.Environment=1;
 detail.Screen_Width=options.Screen_Width;detail.Screen_Height=options.Screen_Height;detail.Screen_AA=options.Screen_AA;
 if(state.Reduced){detail.Particles=.3f;detail.Mesh=0;detail.Shadow_Detail=0;detail.Environment=0;detail.Heat=false;detail.Bloom=false;}
 return detail;
}
}
