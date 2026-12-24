#include "queued_passes.hpp"
#include "camera_fitting.hpp"
#include "transform_state.hpp"
#include "scene_render_settings.hpp"
#include "render_features.hpp"
#include "postprocess_resources.hpp"
#include "render_target.hpp"
#include "texture.hpp"
#include "render_statistics.hpp"
#include "primitive_buffers.hpp"
#include "primitive_drawing.hpp"
#include "stream_drawing.hpp"
#include "draw_scope.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include <cstring>
#include <immintrin.h>
#include <system_error>
namespace engine::graphics {
namespace {
void Check(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Scene background");}
struct Camera_Restore {Camera_Geometry Saved;Camera_Restore(){Copy_Camera_State(&Saved,Transform_Field<void,0xc>());}~Camera_Restore(){try{leaf::Apply_Camera_Range_TD(&Saved);}catch(...){}}};
struct Vertex {float X,Y,Z;std::uint32_t Color;float U,V;};
void Texture(unsigned stage,void* texture){leaf::Set_Texture_Cached_OV(stage,texture);leaf::Cache_Sampler_State_MF(stage,1,1);leaf::Cache_Sampler_State_MF(stage,2,1);}
void Draw(unsigned mode,bool textured,std::uint32_t color,int quality){
 std::uint64_t address=0;Lock_Stream_Vertices(6,&address);if(!address)throw std::runtime_error("Background vertex lock failed");
 auto* vertices=reinterpret_cast<Vertex*>(address);constexpr float x[]={-1,1,1,-1,1,-1},y[]={-1,-1,1,-1,1,1};
 for(unsigned i=0;i<6;++i)vertices[i]={x[i],y[i],0,color,textured&&(i==1||i==2||i==4)?1.f:0.f,textured&&(i==0||i==1||i==3)?1.f:0.f};
 Check(Unlock_Dynamic_Vertex_Buffer(Primitive_Vertex_24()));Statistics().Samples[Statistics().Index].Values[1]+=1;
 detail::Primitive_Draw_Scope scope(mode,0,textured?1:0,quality);Check(scope.Status);
 auto* indices=Primitive_Indices();if(indices->Pending>0){Check(Unlock_Dynamic_Index_Buffer(indices));Draw_Indexed_Stream_Range(*Primitive_Vertex_24(),0,*indices,1);}else Draw_Vertex_Buffer(*Primitive_Vertex_24(),0,1,24);
 Check(scope.Finish(S_OK));
}
}
void Draw_Scene_Background(int shader_level){
 Camera_Restore restore;Camera_Geometry working;leaf::Construct_Float_Defaults_KJ(&working);
 constexpr float transform[]={1,0,0,0,0,1,0,0,0,0,1,1};std::memcpy(working.Transform,transform,sizeof transform);
 leaf::Invert_Affine_Matrix_RC(working.Transform,working.Inverse);leaf::Update_Camera_Frusta_QP(&working);
 working.Near=.1f;working.Far=2;Update_Camera_Projection(working);leaf::Update_Camera_Frusta_QP(&working);
 working.Left=working.Bottom=-1;working.Right=working.Top=1;working.Orthographic=1;Update_Camera_Projection(working);leaf::Update_Camera_Frusta_QP(&working);leaf::Apply_Camera_Range_TD(&working);
 constexpr std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};leaf::Set_Matrix_And_Enable_SQ(identity);
 float rgb[3];Get_Scene_Background(rgb);std::uint32_t color=0;for(float channel:rgb)color=(color<<8)|(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(channel*255.f)))&255);Texture(0,nullptr);Draw(8,false,color,shader_level);
 if(Render_Features().Stencil){
  auto* target=Postprocess().Resources.Targets[0];if(!target)throw std::invalid_argument("Missing background scene target");Check(static_cast<HRESULT>(leaf::Copy_Render_Target_To_Back_Buffer_PY(target,0)));
  auto* texture=target->Texture?target->Texture->Native_Texture():nullptr;
  struct Clear_Textures{~Clear_Textures(){for(unsigned i=0;i<4;++i)try{Texture(i,nullptr);}catch(...){}}}clear;
  for(unsigned i=0;i<4;++i)Check(leaf::Set_Cached_Texture_LY(i,texture));Draw(9,true,color,shader_level);
 }
}
}
