#include "terrain_rendering.hpp"
#include "terrain_patch.hpp"
#include "terrain_renderer_patches.hpp"
#include "terrain_renderer_resources.hpp"
#include "effect_techniques.hpp"
#include "render_statistics.hpp"
#include "render_state.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include <cstring>
#include <climits>
#include "effect_lifecycle.hpp"
#include "transform_state.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/foundation/matrix2.hpp"
namespace engine::graphics {
namespace {
std::uint8_t Baked_Mode=0;
constexpr float Baked_U[]={.01f,0,0,0},Baked_V[]={0,.01f,0,0};
void Check(std::uintptr_t value){if(FAILED(static_cast<HRESULT>(value)))throw std::runtime_error("Terrain material submission failed");}
template<class F> F Backend(alD3dEffect* effect,unsigned slot){return reinterpret_cast<F>((*reinterpret_cast<void***>(effect->Effect))[slot]);}
void Value(alD3dEffect* effect,const char* name,const void* data,unsigned bytes){Check(Backend<HRESULT(*)(void*,const char*,const void*,unsigned)>(effect,20)(effect->Effect,name,data,bytes));}
void Texture(alD3dEffect* effect,int index,void* texture){Check(Set_Effect_Texture(effect,index,texture));}
}
std::uint8_t* Terrain_Baked_Mode_Field() noexcept{return &Baked_Mode;}
std::uint32_t Get_Terrain_Baked_Mode() noexcept{return Baked_Mode;}
void Set_Terrain_Baked_Mode(std::uint8_t value) noexcept{Baked_Mode=value;}
bool Terrain_Uses_Reflection(const void* object) noexcept{
 const auto& s=*static_cast<const Terrain_Renderer_Effects*>(object);if(!s.Terrain)return false;
 const auto kind=s.Terrain->Water_Kind;const auto* effect=kind==1?s.Water:kind==3?s.Ice:nullptr;
 if(!effect)return false;std::int32_t indices[2];std::memcpy(indices,&effect->Invalid,sizeof indices);return indices[0]!=-1;
}
bool Terrain_Uses_Refraction(const void* object) noexcept{
 const auto& s=*static_cast<const Terrain_Renderer_Effects*>(object);if(!s.Terrain||s.Terrain->Water_Kind!=1||!s.Water)return false;
 std::int32_t indices[2];std::memcpy(indices,&s.Water->Invalid,sizeof indices);return indices[1]>0;
}
bool Terrain_High_Quality_Water(const void* object,int water_level) noexcept{
 const auto& s=*static_cast<const Terrain_Renderer_Effects*>(object);return s.Terrain&&s.Terrain->Water_Kind==1&&water_level==2;
}
void Draw_Terrain_Material(void* object,void* input){
 auto& patch=*static_cast<Terrain_Patch*>(object);auto& layer=*static_cast<Terrain_Layer_Pass*>(input);
 if(!patch.Terrain||!patch.Terrain->Materials||!patch.Owner||layer.Layer<0||layer.Layer>=64||layer.Triangle_Count<0||layer.Vertex_Count<0)throw std::invalid_argument("Invalid terrain material source");
 auto& renderer=*static_cast<Terrain_Renderer_Effects*>(patch.Owner);auto* effect=renderer.Bump;if(!effect||!effect->Effect)throw std::invalid_argument("Missing terrain material effect");
 const auto& material=reinterpret_cast<const Terrain_Render_Material*>(patch.Terrain->Materials)[layer.Layer];
 Texture(effect,renderer.Diffuse,material.Texture);Texture(effect,renderer.Blend,layer.Texture);
 const float diffuse[]={material.Diffuse[0],material.Diffuse[1],material.Diffuse[2],1.f};
 const float specular[]={material.Specular[0],material.Specular[1],material.Specular[2],1.f};
 Value(effect,"materialDiffuse",diffuse,sizeof diffuse);Value(effect,"materialSpecular",specular,sizeof specular);
 Value(effect,"shininess",&material.Shininess,sizeof material.Shininess);Value(effect,"diffuseTexU",material.U,sizeof material.U);Value(effect,"diffuseTexV",material.V,sizeof material.V);
 Texture(effect,renderer.Diffuse,material.Texture);Texture(effect,renderer.Blend,layer.Texture);
 if(renderer.Normal!=-1)Texture(effect,renderer.Normal,material.Normal);
 unsigned triangles=unsigned(layer.Triangle_Count);
 if(!Baked_Mode){
  Check(Set_Render_State(D3DRS_ALPHABLENDENABLE,TRUE));Check(Set_Render_State(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA));Check(Set_Render_State(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA));
  Check(leaf::Set_Cached_Indices_LY(layer.Vertices));
 }else{
  Check(Set_Render_State(D3DRS_ALPHABLENDENABLE,FALSE));Texture(effect,renderer.Diffuse,patch.Reference98);
  Value(effect,"diffuseTexU",Baked_U,sizeof Baked_U);Value(effect,"diffuseTexV",Baked_V,sizeof Baked_V);
  // Original callers supplied the shared grid indices externally. Bind the
  // owned renderer buffer explicitly so a prior material draw cannot leak in.
  auto* indices=static_cast<Terrain_Renderer_Patches*>(patch.Owner)->Indices;if(!indices)throw std::invalid_argument("Missing baked terrain indices");
  Check(leaf::Set_Cached_Indices_LY(indices));triangles=1922;
 }
 Check(Backend<HRESULT(*)(void*)>(effect,65)(effect->Effect));Check(leaf::Draw_Indexed_Primitive_NA(D3DPT_TRIANGLELIST,0,0,1024,0,triangles));
 auto* stats=Statistics_Field<Statistics_Frame,16>()+*Statistics_Field<std::int32_t,0>();stats->Values[1]+=1.f;stats->Values[0]+=float(layer.Vertex_Count);
}
void Render_Terrain_Layers(void* object){
 auto& patch=*static_cast<Terrain_Patch*>(object);if(!patch.Owner)throw std::invalid_argument("Missing terrain layer owner");
 auto* effect=static_cast<Terrain_Renderer_Effects*>(patch.Owner)->Bump;if(!effect||!effect->Effect)throw std::invalid_argument("Missing terrain layer effect");
 Check(leaf::Set_Stream_Source_MS(0,patch.Vertices,0,unsigned(patch.Stride)));Check(leaf::Set_Global_FVF_RX(patch.Format));
 Value(effect,"blendTexOffset",&patch.MinV,8);Value(effect,"blendTexScale",&patch.MaxV,8);
 for(int i=0;i<patch.Passes.Count();++i)Draw_Terrain_Material(&patch,patch.Passes[i]);
 auto* stats=Statistics_Field<Statistics_Frame,56>()+*Statistics_Field<std::int32_t,0>();stats->Values[0]+=float(patch.Passes.Count());
}
void Terrain_Baked_Texture_Coordinates(void* object,float* horizontal,float* vertical){
 const auto& patch=*static_cast<Terrain_Patch*>(object);
 if(!patch.Owner||!horizontal||!vertical)throw std::invalid_argument("Missing baked terrain projection input");
 std::uint32_t resolution;std::memcpy(&resolution,static_cast<const std::byte*>(patch.Owner)+0x3f0,sizeof resolution);
 if(!resolution||resolution>INT32_MAX)throw std::invalid_argument("Invalid baked terrain resolution");
 // Both inset values occupy original PE zero-fill, with only direct reads in
 // the two projection users. Own the recovered zero defaults; no half-texel
 // offset is implied. Keep the original matrix algorithm and float rounding.
 constexpr float first_inset=0.f,second_inset=0.f;
 const float reciprocal=1.f/static_cast<float>(resolution),low=reciprocal*first_inset,high=1.f-reciprocal*second_inset;
 float matrix[]={float(patch.OriginX)*20.f,1.f,float(patch.OriginX)*20.f+620.f,1.f},inverse[4];
 foundation::Invert_Matrix2(matrix,inverse);
 horizontal[0]=inverse[1]*high+inverse[0]*low;horizontal[1]=horizontal[2]=0;horizontal[3]=inverse[3]*high+inverse[2]*low;
 matrix[2]=float(patch.OriginY)*20.f;matrix[0]=matrix[2]+620.f;foundation::Invert_Matrix2(matrix,inverse);
 vertical[0]=vertical[2]=0;vertical[1]=inverse[1]*high+inverse[0]*low;vertical[3]=inverse[3]*high+inverse[2]*low;
}
void Draw_Baked_Terrain_Patch(void* object){
 auto& patch=*static_cast<Terrain_Patch*>(object);
 if(!patch.Owner)throw std::invalid_argument("Missing baked terrain owner");
 auto* effect=static_cast<Terrain_Renderer_Effects*>(patch.Owner)->Baked;
 auto* indices=patch.Base?patch.Base->Vertices:static_cast<Terrain_Renderer_Patches*>(patch.Owner)->Indices;
 if(!effect||!effect->Effect||!indices||!patch.Vertices||patch.Stride<=0)throw std::invalid_argument("Missing baked terrain resources");
 if(patch.Base&&(patch.Base->Triangle_Count<0||patch.Base->Vertex_Count<0))throw std::invalid_argument("Invalid baked terrain base layer");
 float u[4],v[4];Terrain_Baked_Texture_Coordinates(&patch,u,v);
 Check(leaf::Set_Stream_Source_MS(0,patch.Vertices,0,unsigned(patch.Stride)));Check(leaf::Set_Global_FVF_RX(patch.Format));Check(leaf::Set_Cached_Indices_LY(indices));
 Check(Set_Render_State(D3DRS_ALPHABLENDENABLE,FALSE));
 const auto texture=Find_Effect_Texture_Index(effect,"diffuseTexture");if(texture<0)throw std::invalid_argument("Missing baked terrain texture parameter");
 Texture(effect,texture,patch.Reference98);Value(effect,"diffuseTexU",u,sizeof u);Value(effect,"diffuseTexV",v,sizeof v);
 Check(Backend<HRESULT(*)(void*)>(effect,65)(effect->Effect));
 Check(leaf::Draw_Indexed_Primitive_NA(D3DPT_TRIANGLELIST,0,0,1024,0,patch.Base?unsigned(patch.Base->Triangle_Count):1922));
 auto* stats=Statistics_Field<Statistics_Frame,16>()+*Statistics_Field<std::int32_t,0>();stats->Values[0]+=patch.Base?float(patch.Base->Vertex_Count):1024.f;stats->Values[1]+=1.f;
}

std::uintptr_t Render_Terrain_Passes(void* object,void* input,void* argument){
 if(!object||!input)throw std::invalid_argument("Missing terrain pass input");
 auto& renderer=*static_cast<Terrain_Renderer_Submission*>(object);std::uint32_t kind;std::memcpy(&kind,static_cast<const std::byte*>(input)+0x1c,sizeof kind);
 const bool baked=renderer.Baked_Ready&&((kind==2||kind==4)||Get_Terrain_Baked_Mode()!=0);
 auto* effect=baked?renderer.Baked:renderer.Normal;if(!effect||!effect->Effect)throw std::invalid_argument("Missing terrain pass effect");
 unsigned passes=0;Check(Begin_Effect_Rendering(effect,input,argument,&passes));bool active_pass=false;
 try{
  // Terrain's recovered interface submits pass zero; a final cleanup pass is
  // handled by End_Effect_Rendering. Never begin/draw a zero-pass technique.
  if(passes){Check(Begin_Effect_Pass(effect,0));active_pass=true;
   for(auto* it=renderer.Visible.First;it!=renderer.Visible.Last;++it){if(!*it)throw std::invalid_argument("Null visible terrain patch");if(baked)Draw_Baked_Terrain_Patch(*it);else Render_Terrain_Layers(*it);}
   active_pass=false;Check(End_Effect_Pass(effect));
  }
 }catch(...){if(active_pass)End_Effect_Pass(effect);End_Effect_Rendering(effect);throw;}
 const auto status=End_Effect_Rendering(effect);Check(status);return static_cast<std::uint32_t>(status);
}

void Draw_Terrain_Stored_Colors(void* object){
 auto& patch=*static_cast<Terrain_Patch*>(object);if(!patch.Owner||!patch.Colors||patch.Vertex_Count<0||patch.Stride<=0)throw std::invalid_argument("Missing terrain stored-color geometry");
 auto& grid=*static_cast<Terrain_Renderer_Patches*>(patch.Owner);if(!grid.Indices)throw std::invalid_argument("Missing terrain stored-color indices");
 Check(leaf::Set_Stream_Source_MS(0,patch.Colors,0,unsigned(patch.Stride)));Check(leaf::Set_Global_FVF_RX(patch.Format));Check(leaf::Set_Cached_Indices_LY(grid.Indices));
 // The second overlay pass changes world Z. Flush the native fixed-function
 // matrices before submitting; vertex constants alone do not apply this change.
 leaf::Flush_Dirty_Transforms(0);
 Check(leaf::Draw_Indexed_Primitive_NA(D3DPT_TRIANGLELIST,0,0,unsigned(patch.Vertex_Count),0,grid.Vertex_Format));
}
std::uintptr_t Render_Terrain_Stored_Color_Passes(void* object,void* input,void* argument){
 auto& renderer=*static_cast<Terrain_Renderer_Effects*>(object);auto* effect=renderer.Passability;
 if(!renderer.Terrain||!effect||!effect->Effect)throw std::invalid_argument("Missing terrain stored-color effect");
 float diffuse[4],specular[4]{};std::memcpy(diffuse,reinterpret_cast<const std::byte*>(renderer.Terrain)+0xa8,sizeof diffuse);
 Value(effect,"materialDiffuse",diffuse,sizeof diffuse);Value(effect,"materialSpecular",specular,sizeof specular);
 unsigned passes=0;Check(Begin_Effect_Rendering(effect,input,argument,&passes));bool active=false;
 try{
  if(passes<2)throw std::invalid_argument("Terrain stored-color effect requires two passes");
  auto& queue=static_cast<Terrain_Renderer_Submission*>(object)->Visible;
  for(unsigned pass=0;pass<2;++pass){
   if(pass==1){const std::uint32_t shifted[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0x3f800000};Set_World_Matrix(shifted);*Inverse_Basis_Dirty_Field()=1;}
   Check(Begin_Effect_Pass(effect,pass));active=true;
   for(auto* it=queue.First;it!=queue.Last;++it){if(!*it)throw std::invalid_argument("Null stored-color terrain patch");Draw_Terrain_Stored_Colors(*it);}
   active=false;Check(End_Effect_Pass(effect));
  }
 }catch(...){if(active)End_Effect_Pass(effect);End_Effect_Rendering(effect);throw;}
 const auto status=End_Effect_Rendering(effect);Check(status);return static_cast<std::uint32_t>(status);
}

}
REIMPL_REPLACE(0x1401378d0,engine::graphics::Set_Terrain_Baked_Mode);
REIMPL_REPLACE(0x1401378e0,engine::graphics::Get_Terrain_Baked_Mode);
REIMPL_REPLACE(0x1401b9430,engine::graphics::Draw_Terrain_Material);
REIMPL_REPLACE(0x1401b5c10,engine::graphics::Render_Terrain_Layers);
REIMPL_REPLACE(0x1401b5dd0,engine::graphics::Draw_Baked_Terrain_Patch);
REIMPL_REPLACE(0x1401b74e0,engine::graphics::Terrain_Baked_Texture_Coordinates);
REIMPL_REPLACE(0x140190770,engine::graphics::Render_Terrain_Passes);
REIMPL_REPLACE(0x1401b6210,engine::graphics::Draw_Terrain_Stored_Colors);
REIMPL_REPLACE(0x1401908d0,engine::graphics::Render_Terrain_Stored_Color_Passes);
