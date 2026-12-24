#include "light_shadow.hpp"
#include "light_source.hpp"
#include "terrain_shadow.hpp"
#include "terrain_queries.hpp"
#include <cmath>
#include <cstring>
namespace engine::graphics {
void Light_Faded_Color(void* p,float* out){
 auto& l=*static_cast<Light_Source*>(p);const float r=l.Intensity*l.Color[0],g=l.Intensity*l.Color[1],b=l.Intensity*l.Color[2];out[0]=r;out[1]=g;out[2]=b;
 if(l.Fade_Duration>0){const float ratio=l.Fade_Remaining/l.Fade_Duration;float fade=0;if(ratio>=0)fade=ratio<1?ratio:1;out[0]=r*fade;out[1]=g*fade;out[2]=b*fade;}
}
float Light_Distance_Attenuation(void* p,float distance){auto& l=*static_cast<Light_Source*>(p);if(distance>l.Outer_Radius)return 0;const float a=(l.Outer_Radius-distance)/(l.Outer_Radius-l.Inner_Radius);return a>=1?1:a;}
void Update_Light_Shadow(void* p){
 auto& l=*static_cast<Light_Source*>(p);if(!l.Shadow)return;auto* scene=Find_Renderable_Scene(&l);if(!scene)return;
 auto* terrain=*reinterpret_cast<void**>(reinterpret_cast<std::byte*>(scene)+0x208);if(!terrain)return;
 // Updating the parent may change transforms and visibility before sampling.
 if(l.Parent)l.Parent->Update_Parent();
 if((l.Flags[0]&2)||(l.Flags[0]&0xd)){Set_Shadow_Active(l.Shadow,0);return;}
 if(!l.Shadow)return;auto& s=*static_cast<Terrain_Shadow_Blob*>(l.Shadow);
 float color[3];auto set_color=[&](float factor){const float r=color[0]*factor*.1f,g=color[1]*factor*.1f;s.Color[0]=r;s.Color[1]=g;s.Color[2]=g;s.Color[3]=1;};
 const float start[]={l.Transform[3],l.Transform[7],l.Transform[11]},size[]={l.Shadow_Size,l.Shadow_Size};
 if(l.Mode==0){const float height=Terrain_Height(terrain,start[0],start[1]);Light_Faded_Color(p,color);const float factor=Light_Distance_Attenuation(p,start[2]-height);Set_Shadow_Active(&s,1);set_color(factor);s.Set_Transform(start,0,size,1);}
 else if(l.Mode==2){const float end[]={start[0]-l.Transform[2]*l.Outer_Radius,start[1]-l.Transform[6]*l.Outer_Radius,start[2]-l.Transform[10]*l.Outer_Radius};Query_Hit result;
  if(Trace_Terrain_Segment(terrain,start,end,&result)){Set_Shadow_Active(&s,1);s.Set_Transform(result.Point,0,size,1);Light_Faded_Color(p,color);const float x=result.Point[0]-start[0],y=result.Point[1]-start[1],z=result.Point[2]-start[2];set_color(Light_Distance_Attenuation(p,std::sqrt((x*x+y*y)+z*z)));}
  else Set_Shadow_Active(&s,0);
 }
}
}
REIMPL_REPLACE(0x14014b4e0,engine::graphics::Light_Faded_Color);
REIMPL_REPLACE(0x14014b570,engine::graphics::Light_Distance_Attenuation);
REIMPL_REPLACE(0x14014b660,engine::graphics::Update_Light_Shadow);
