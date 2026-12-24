#include "terrain_water_effects.hpp"
#include "terrain_renderer_resources.hpp"
#include "terrain_rendering.hpp"
#include "terrain_water.hpp"
#include "texture_transform.hpp"
#include "effect_lifecycle.hpp"
#include "effect_techniques.hpp"
#include "render_references.hpp"
#include "transform_state.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace engine::graphics {
namespace {
void Check(std::uintptr_t status){if(FAILED(static_cast<HRESULT>(status)))throw std::runtime_error("Terrain surface rendering failed");}
template<class F>F Backend(alD3dEffect* effect,unsigned slot){return reinterpret_cast<F>((*reinterpret_cast<void***>(effect->Effect))[slot]);}
void Vector(alD3dEffect* effect,const char* name,const float* value){Check(Backend<HRESULT(*)(void*,const char*,const float*)>(effect,34)(effect->Effect,name,value));}
void Texture(alD3dEffect* effect,int index,void* value){Check(Set_Effect_Texture(effect,index,value));}
const char* Technique(alD3dEffect* effect){
 if(!effect||!effect->Effect||!effect->Technique)throw std::invalid_argument("Missing terrain surface technique");
 const char* name;std::memcpy(&name,effect->Technique_Description,sizeof name);if(!name)throw std::invalid_argument("Missing terrain surface technique name");return name;
}
void Rows(alD3dEffect* effect,const float* p,float time,const char* u,const char* v){float a[4],b[4];Texture_Transform_Rows(p,time,a,b);Vector(effect,u,a);Vector(effect,v,b);}
void Matrix(alD3dEffect* effect,const float* p,float time,void* context){
 if(!context||!*static_cast<void**>(context))throw std::invalid_argument("Missing surface texture camera");
 // Same recovered3x4-to4x4 conversion as2321c0; do not transpose the camera.
 float camera[16],result[16];std::memcpy(camera,*static_cast<void**>(context),48);camera[12]=camera[13]=camera[14]=0.f;camera[15]=1.f;
 Build_Texture_Matrix(p,time,camera,result);Check(Backend<HRESULT(*)(void*,const char*,const float*)>(effect,38)(effect->Effect,"BaseFFTM",result));
}
alD3dEffect* Water(Terrain_Renderer_Effects& r,const Terrain_Surface_Settings& s,void* context){
 auto* effect=r.Water;const auto* technique=Technique(effect);
 const float color[]={s.Color[0],s.Color[1],s.Color[2],s.Alpha};
 if(std::strcmp(technique,"t2")==0){Texture(effect,r.Base,s.Secondary);Matrix(effect,s.Transform,s.Time,context);Vector(effect,"WaterColor",color);}
 else if(std::strcmp(technique,"t1")==0){
  Texture(effect,r.Bump0,r.Water_Copy);Texture(effect,r.Base,s.Secondary);Texture(effect,r.Reflection,Reflection_Texture());
  Rows(effect,s.Rows,s.Time,"BaseTexU","BaseTexV");Rows(effect,s.Rows,s.Time,"Bump0TexU","Bump0TexV");Vector(effect,"WaterColor",color);
  const float angle=s.Time*3.14f;const bool tiny=(std::bit_cast<std::uint32_t>(angle)&0x7f800000u)<=0x1d000000u;
  const float sine=tiny?angle:std::sin(angle),cosine=tiny?1.f:std::cos(angle),amount=s.Reflection_Distortion*.02f;
  Check(leaf::Set_Texture_Stage_State_Counted(1,7,cosine*amount));Check(leaf::Set_Texture_Stage_State_Counted(1,8,-sine*amount));
  Check(leaf::Set_Texture_Stage_State_Counted(1,9,sine*amount));Check(leaf::Set_Texture_Stage_State_Counted(1,10,cosine*amount));
 }else{
  Texture(effect,r.Bump0,s.Base);Texture(effect,r.Bump1,s.Base);Texture(effect,r.Reflection,Reflection_Texture());Texture(effect,r.Refraction,Refraction_Texture());
  Rows(effect,s.Rows,s.Time,"BaseTexU","BaseTexV");float plus[4],minus[4];std::memcpy(plus,s.Rows,16);std::memcpy(minus,s.Rows,16);plus[3]+=.7853982f;minus[3]+=-.7853982f;
  Rows(effect,plus,s.Time,"Bump0TexU","Bump0TexV");Rows(effect,minus,s.Time,"Bump1TexU","Bump1TexV");
  // Only XY are defined by the original and consumed by shipped shaders.
  // Give unused trailing words deterministic owned values instead of stack data.
  float distortion[]={s.Reflection_Distortion*.02f,s.Reflection_Distortion*.02f,0,0};Vector(effect,"ReflectionDistortionScale",distortion);
  distortion[0]=distortion[1]=s.Refraction_Distortion*.02f;Vector(effect,"RefractionDistortionScale",distortion);
  const float factor=s.Reflectivity,other=1.f-factor;
  const float reflected[]={s.Color[0]*factor,factor*s.Color[1],factor*s.Color[2],1.f},refracted[]={s.Color[0]*other,other*s.Color[1],other*s.Color[2],1.f};
  Vector(effect,"WaterReflectC",reflected);Vector(effect,"WaterRefractC",refracted);
 }
 return effect;
}
alD3dEffect* Ice(Terrain_Renderer_Effects& r,const Terrain_Surface_Settings& s,void* context){
 auto* effect=r.Ice;const auto* technique=Technique(effect);Texture(effect,r.Ice_Base,s.Base);const float diffuse[]={s.Color[0],s.Color[1],s.Color[2],1.f};Vector(effect,"IceDiffuse",diffuse);
 if(_stricmp(technique,"t2")==0)Matrix(effect,s.Rows,s.Time,context);
 else if(_stricmp(technique,"t1")==0){Texture(effect,r.Ice_Reflection,Reflection_Texture());Rows(effect,s.Rows,s.Time,"BaseTexU","BaseTexV");}
 else{Texture(effect,r.Ice_Bump,s.Secondary);Texture(effect,r.Ice_Reflection,Reflection_Texture());Rows(effect,s.Rows,s.Time,"BaseTexU","BaseTexV");Rows(effect,s.Transform,s.Time,"BumpTexU","BumpTexV");Check(Backend<HRESULT(*)(void*,const char*,float)>(effect,30)(effect->Effect,"IceReflectionDistortion",s.Reflection_Distortion));}
 return effect;
}
alD3dEffect* Lava(Terrain_Renderer_Effects& r,const Terrain_Surface_Settings& s,void* context){
 auto* effect=r.Lava;const auto* technique=Technique(effect);Texture(effect,r.Lava_Base,s.Base);const float specular[]={s.Color[0],s.Color[1],s.Color[2],1.f};Vector(effect,"CrustSpecular",specular);
 if(_stricmp(technique,"t2")==0)Matrix(effect,s.Rows,s.Time,context);
 else{Texture(effect,r.Lava_Crust,s.Secondary);Texture(effect,r.Lava_Bump,s.Normal);Rows(effect,s.Rows,s.Time,"BaseTexU","BaseTexV");Rows(effect,s.Transform,s.Time,"CrustTexU","CrustTexV");}
 return effect;
}
void Clear_Dynamic_Textures(Terrain_Renderer_Effects& r,int kind){
 if(kind==1&&r.Water){Texture(r.Water,r.Reflection,nullptr);Texture(r.Water,r.Refraction,nullptr);}
 if(kind==3&&r.Ice)Texture(r.Ice,r.Ice_Reflection,nullptr);
}
Terrain_Surface_Settings& Settings(Terrain_Renderer_Effects& r){if(!r.Terrain)throw std::invalid_argument("Missing terrain surface settings");return *reinterpret_cast<Terrain_Surface_Settings*>(r.Terrain);}
void Begin_Legacy(alD3dEffect* effect,void* context){
 unsigned passes=0;Check(Begin_Effect_Rendering(effect,context,nullptr,&passes));
 try{if(!passes)throw std::invalid_argument("Terrain surface requires a visible effect pass");Check(Begin_Effect_Pass(effect,0));}
 catch(...){End_Effect_Rendering(effect);throw;}
}
}
alD3dEffect* Configure_Terrain_Surface_Effect(void* object,void* context){
 if(!object)throw std::invalid_argument("Missing terrain surface renderer");auto& r=*static_cast<Terrain_Renderer_Effects*>(object);const auto& s=Settings(r);
 switch(s.Kind){case 1:return Water(r,s,context);case 2:return Lava(r,s,context);case 3:return Ice(r,s,context);default:throw std::invalid_argument("Invalid terrain surface kind");}
}
std::uintptr_t Begin_Terrain_Water_Effect(void* object,void* context){
 if(!object)throw std::invalid_argument("Missing terrain water renderer");auto& r=*static_cast<Terrain_Renderer_Effects*>(object);
 try{Begin_Legacy(Water(r,Settings(r),context),context);}catch(...){try{Clear_Dynamic_Textures(r,1);}catch(...){}throw;}return S_OK;
}
void Begin_Terrain_Ice_Effect(void* object,void* context){
 if(!object)throw std::invalid_argument("Missing terrain ice renderer");auto& r=*static_cast<Terrain_Renderer_Effects*>(object);
 try{Begin_Legacy(Ice(r,Settings(r),context),context);}catch(...){try{Clear_Dynamic_Textures(r,3);}catch(...){}throw;}
}
std::uintptr_t Render_Terrain_Surface(void* object,void* context){
 if(!object||!context)throw std::invalid_argument("Missing terrain surface input");auto& r=*static_cast<Terrain_Renderer_Effects*>(object);const int kind=Settings(r).Kind;
 alD3dEffect* effect=nullptr;bool active=false,pass=false;
 try{
  effect=Configure_Terrain_Surface_Effect(object,context);
  auto& grid=*static_cast<Terrain_Renderer_Grid*>(object);Check(leaf::Set_Cached_Indices_LY(grid.Indices));Check(leaf::Set_Stream_Source_MS(0,grid.Vertices,0,grid.Stride));Check(leaf::Set_Global_FVF_RX(grid.Format));
  unsigned passes=0;Check(Begin_Effect_Rendering(effect,context,nullptr,&passes));active=true;
  if(passes){Check(Begin_Effect_Pass(effect,0));pass=true;auto& queue=static_cast<Terrain_Renderer_Submission*>(object)->Visible;const float height=Settings(r).Height;
   for(auto* it=queue.First;it!=queue.Last;++it){auto* patch=*it;if(!patch)throw std::invalid_argument("Null terrain surface patch");if(!(patch->Center[2]-patch->Extent[2]>=height)){
    const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;Check(Draw_Terrain_Patch_Water(patch));
   }}pass=false;Check(End_Effect_Pass(effect));
  }
  active=false;Check(End_Effect_Rendering(effect));Clear_Dynamic_Textures(r,kind);
 }catch(...){if(pass)End_Effect_Pass(effect);if(active)End_Effect_Rendering(effect);try{Clear_Dynamic_Textures(r,kind);}catch(...){}throw;}
 return S_OK;
}
}
REIMPL_REPLACE(0x140193280,engine::graphics::Begin_Terrain_Water_Effect);
REIMPL_REPLACE(0x140193b40,engine::graphics::Begin_Terrain_Ice_Effect);
REIMPL_REPLACE(0x140192ea0,engine::graphics::Render_Terrain_Surface);
