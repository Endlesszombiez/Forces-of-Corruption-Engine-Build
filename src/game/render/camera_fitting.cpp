#include "camera_fitting.hpp"
#include "irradiance.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include <cmath>
#include <cstring>
#include <utility>
namespace engine::graphics {
namespace {
void Normalize(float& x,float& y,float& z,bool yfirst){const float length=std::sqrt((yfirst?y*y+x*x:x*x+y*y)+z*z);if(length>0){const float factor=1.f/length;x*=factor;y*=factor;z*=factor;}}
void Copy_Words(std::byte* d,const std::byte* s,unsigned count){for(unsigned i=0;i<count;++i){std::uint32_t value;std::memcpy(&value,s+i*4,4);std::memcpy(d+i*4,&value,4);}}
}
Polygon_List& Camera_Fit_Workspace() noexcept{static Owned_Polygons workspace;return workspace.Values;}
void Destroy_Camera_Fit_Workspace() noexcept{Destroy_Polygons(&Camera_Fit_Workspace());}
void* Copy_Camera_State(void* destination,const void* source){auto* d=static_cast<std::byte*>(destination);auto* s=static_cast<const std::byte*>(source);Copy_Words(d,s,24);d[0x60]=s[0x60];Copy_Words(d+0x64,s+0x64,36);Copy_Words(d+0xf4,s+0xf4,66);Copy_Words(d+0x1fc,s+0x1fc,66);d[0x304]=s[0x304];return destination;}
bool Fit_Camera_To_Box(void* p,const float* direction,const void* bounds,const void* camera,std::uint8_t debug){
 auto& previous=*static_cast<const Camera_Geometry*>(camera);Camera_Geometry candidate;std::memcpy(&candidate,p,sizeof candidate);candidate.TailFlag=1;
 float box[6];std::memcpy(box,bounds,24);if((box[4]*box[4]+box[3]*box[3])+box[5]*box[5]>400000000.f)for(unsigned a=3;a<6;++a)box[a]=20000;
 float height[3];for(unsigned i=0;i<3;++i)height[i]=-previous.Near*previous.Transform[i*4+2]+previous.Transform[i*4+3];
 Owned_Polygons working;Build_Fitting_Polygons(&working.Values,box,height);Camera_Geometry local;Copy_Camera_State(&local,camera);
 if(!std::isnan(local.Reserved40)&&local.Reserved40!=-1.f){local.FarOverride=local.Reserved40;leaf::Update_Camera_Frusta_QP(&local);}
 Clip_Polygons_To_Frustum(&working.Values,local.Frustum);float minimum[3],maximum[3];Polygon_Bounds(&working.Values,minimum,maximum);float center[3];for(unsigned i=0;i<3;++i)center[i]=(minimum[i]+maximum[i])*.5f;
 float x=direction[0],y=direction[1],z=direction[2];Normalize(x,y,z,true);float up=1,alternate=0;if(static_cast<double>(std::fabs(z))>.95){alternate=1;up=0;}
 float side_y=up*x-alternate*z,side_z=alternate*y,side_x=-(up*y);float cross_x=side_z*y-side_y*z,cross_y=z*side_x-x*side_z,cross_z=side_y*x-side_x*y;
 Normalize(x,y,z,false);Normalize(side_x,side_y,side_z,false);Normalize(cross_x,cross_y,cross_z,true);
 auto matrix=[&](){candidate.Transform[0]=side_x;candidate.Transform[1]=cross_x;candidate.Transform[2]=x;candidate.Transform[4]=side_y;candidate.Transform[5]=cross_y;candidate.Transform[6]=y;candidate.Transform[8]=side_z;candidate.Transform[9]=cross_z;candidate.Transform[10]=z;};
 auto update=[&](){leaf::Invert_Affine_Matrix_RC(&candidate,candidate.Inverse);leaf::Update_Camera_Frusta_QP(&candidate);};
 matrix();candidate.Transform[3]=center[0];candidate.Transform[7]=center[1];candidate.Transform[11]=center[2];update();Transform_Polygon_Bounds(&working.Values,candidate.Inverse,minimum,maximum);
 const float distance=(maximum[2]+Shadow_Distance())+1.f;matrix();candidate.Transform[3]=distance*x+center[0];candidate.Transform[7]=distance*y+center[1];candidate.Transform[11]=distance*z+center[2];update();Transform_Polygon_Bounds(&working.Values,candidate.Inverse,minimum,maximum);
 const float bias=candidate.Near*candidate.NearScale;candidate.Orthographic=1;candidate.Left=minimum[0];candidate.Right=maximum[0];candidate.Bottom=minimum[1];candidate.Top=maximum[1];
 leaf::Make_Orthographic_Matrix_CB(candidate.Projection,minimum[0],maximum[0],minimum[1],maximum[1],candidate.Near-bias,candidate.Far-bias);leaf::Update_Camera_Frusta_QP(&candidate);
 const float far=-minimum[2];const bool fits=far>=1.f;candidate.Far=fits?far:2.f;candidate.Near=1;Update_Camera_Projection(candidate);leaf::Update_Camera_Frusta_QP(&candidate);
 if(debug){Owned_Polygons faces;Build_Frustum_Faces(&faces.Values,previous.Frustum);Draw_Polygon_Outlines(&faces.Values,0,255,0,0);Build_Frustum_Faces(&faces.Values,candidate.Frustum);Draw_Polygon_Outlines(&faces.Values,0,0,255,0);Draw_Polygon_Outlines(&working.Values,255,0,0,1);}
 std::memcpy(p,&candidate,sizeof candidate);std::swap(Camera_Fit_Workspace(),working.Values);return fits;
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x140140280,engine::graphics::Copy_Camera_State);
REIMPL_REPLACE(0x140140780,engine::graphics::Fit_Camera_To_Box);
REIMPL_REPLACE(0x1407eb0d0,engine::graphics::Destroy_Camera_Fit_Workspace);
