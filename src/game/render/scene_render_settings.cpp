#include "scene_render_settings.hpp"
#include "render_state.hpp"
#include "effect_lifecycle.hpp"
#include <bit>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
Scene_Color_State colors;
std::uint32_t Pack(float r,float g,float b) noexcept {
 const auto red=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(r*255.f)));
 const auto green=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(g*255.f)));
 const auto blue=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(b*255.f)));
 return (((green&255u)|(red<<8))<<8)|(blue&255u)|0xff000000u;
}
}
Scene_Color_State& Scene_Colors() noexcept{return colors;}
void Store_Scene_Background(const float* rgb){
 // Preserve original scalar ordering, including overlapping input storage.
 const float r=rgb[0];colors.Background[0]=r;const float g=rgb[1];colors.Background[1]=g;const float b=rgb[2];colors.Background[2]=b;
 colors.Packed_Background=Pack(r,g,b);
}
std::uint32_t Packed_Scene_Background() noexcept{return colors.Packed_Background;}
void Get_Scene_Background(float* out) noexcept{if(out){out[0]=colors.Background[0];out[1]=colors.Background[1];out[2]=colors.Background[2];}}
std::uintptr_t Set_Scene_Fog_Color(const float* rgb){colors.Fog[0]=rgb[0];colors.Fog[1]=rgb[1];colors.Fog[2]=rgb[2];return Set_Render_State(0x22,Pack(rgb[0],rgb[1],rgb[2]));}
void Get_Scene_Fog_Color(float* out) noexcept{out[0]=colors.Fog[0];out[1]=colors.Fog[1];out[2]=colors.Fog[2];}
std::int32_t Set_Scene_Fog_Range(float start,float end){
 const float distance=start-end;
 *Lighting_Field<float,0x140a701dc>()=end;*Lighting_Field<float,0x140a7007c>()=start;
 *Lighting_Field<float,0x140a70128>()=1.f/distance;*Lighting_Field<float,0x140a7012c>()=(-1.f/distance)*end;
 Set_Render_State(0x24,std::bit_cast<std::uint32_t>(start));
 return static_cast<std::int32_t>(Set_Render_State(0x25,std::bit_cast<std::uint32_t>(*Lighting_Field<float,0x140a701dc>())));
}
void Get_Scene_Fog_Range(float* start,float* end) noexcept{if(start)*start=*Lighting_Field<float,0x140a7007c>();if(end)*end=*Lighting_Field<float,0x140a701dc>();}
void Apply_Scene_Render_Settings(void* object){auto& scene=*static_cast<Scene_Render_Settings_View*>(object);Set_Fog_Enable(scene.Fog_Enabled);Set_Scene_Fog_Color(scene.Fog_Color);Set_Scene_Fog_Range(scene.Fog_Start,scene.Fog_End);Store_Scene_Background(scene.Background);}
static_assert(offsetof(Scene_Render_Settings_View,Background)==0x1e4&&offsetof(Scene_Render_Settings_View,Fog_Enabled)==0x204);
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x140196990,engine::graphics::Store_Scene_Background);
REIMPL_REPLACE(0x140196a00,engine::graphics::Get_Scene_Background);
REIMPL_REPLACE(0x140196a70,engine::graphics::Set_Scene_Fog_Color);
REIMPL_REPLACE(0x140196b20,engine::graphics::Set_Scene_Fog_Range);
REIMPL_REPLACE(0x140199b80,engine::graphics::Apply_Scene_Render_Settings);
REIMPL_REPLACE(0x14013d920,engine::graphics::Store_Scene_Background);
REIMPL_REPLACE(0x14013d960,engine::graphics::Set_Scene_Fog_Color);
REIMPL_REPLACE(0x14013d980,engine::graphics::Set_Scene_Fog_Range);
