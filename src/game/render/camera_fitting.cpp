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
namespace {
// Both paths use the same projection and clipping arithmetic. The normal
// ABI owns its heap vectors and debug output. A worker receives only its
// own numeric state, including the shadow distance and target defaults.
template<class Build,class Clip,class Distance>
bool Fit(Camera_Geometry& candidate,const Camera_Geometry& previous,const float* direction,
         const void* bounds,Polygon_List& polygons,Build build,Clip clip,Distance read_distance){
 candidate.TailFlag=1;
 float box[6];std::memcpy(box,bounds,24);if((box[4]*box[4]+box[3]*box[3])+box[5]*box[5]>400000000.f)for(unsigned a=3;a<6;++a)box[a]=20000;
 float height[3];for(unsigned i=0;i<3;++i)height[i]=-previous.Near*previous.Transform[i*4+2]+previous.Transform[i*4+3];
 build(box,height);Camera_Geometry local;Copy_Camera_State(&local,&previous);
 if(!std::isnan(local.Reserved40)&&local.Reserved40!=-1.f){local.FarOverride=local.Reserved40;leaf::Update_Camera_Frusta_QP(&local);}
 clip(local.Frustum);float minimum[3],maximum[3];Polygon_Bounds(&polygons,minimum,maximum);float center[3];for(unsigned i=0;i<3;++i)center[i]=(minimum[i]+maximum[i])*.5f;
 float x=direction[0],y=direction[1],z=direction[2];Normalize(x,y,z,true);float up=1,alternate=0;if(static_cast<double>(std::fabs(z))>.95){alternate=1;up=0;}
 float side_y=up*x-alternate*z,side_z=alternate*y,side_x=-(up*y);float cross_x=side_z*y-side_y*z,cross_y=z*side_x-x*side_z,cross_z=side_y*x-side_x*y;
 Normalize(x,y,z,false);Normalize(side_x,side_y,side_z,false);Normalize(cross_x,cross_y,cross_z,true);
 auto matrix=[&](){candidate.Transform[0]=side_x;candidate.Transform[1]=cross_x;candidate.Transform[2]=x;candidate.Transform[4]=side_y;candidate.Transform[5]=cross_y;candidate.Transform[6]=y;candidate.Transform[8]=side_z;candidate.Transform[9]=cross_z;candidate.Transform[10]=z;};
 auto update=[&](){leaf::Invert_Affine_Matrix_RC(&candidate,candidate.Inverse);leaf::Update_Camera_Frusta_QP(&candidate);};
 matrix();candidate.Transform[3]=center[0];candidate.Transform[7]=center[1];candidate.Transform[11]=center[2];update();Transform_Polygon_Bounds(&polygons,candidate.Inverse,minimum,maximum);
 const float distance=(maximum[2]+read_distance())+1.f;matrix();candidate.Transform[3]=distance*x+center[0];candidate.Transform[7]=distance*y+center[1];candidate.Transform[11]=distance*z+center[2];update();Transform_Polygon_Bounds(&polygons,candidate.Inverse,minimum,maximum);
 const float bias=candidate.Near*candidate.NearScale;candidate.Orthographic=1;candidate.Left=minimum[0];candidate.Right=maximum[0];candidate.Bottom=minimum[1];candidate.Top=maximum[1];
 leaf::Make_Orthographic_Matrix_CB(candidate.Projection,minimum[0],maximum[0],minimum[1],maximum[1],candidate.Near-bias,candidate.Far-bias);leaf::Update_Camera_Frusta_QP(&candidate);
 const float far=-minimum[2];const bool fits=far>=1.f;candidate.Far=fits?far:2.f;candidate.Near=1;Update_Camera_Projection(candidate);leaf::Update_Camera_Frusta_QP(&candidate);
 return fits;
}
}

void Shadow_Fit::Prepare() noexcept {
 // Temporary, non-owning ABI views only for the two bounds reductions.
 // No pointer into the stack is stored on the job or the source tape.
 Polygon_Record records[4]{};
 Polygon_List polygons{records,records+4,records+4};
 std::memcpy(&output,&initial,sizeof output);
 fits=Fit(output,view,direction,bounds,polygons,
  [this](const float* box,const float* height) noexcept {Build_Shadow_Quads(clipped,box,height);},
  [&](const void* frustum) noexcept {
   Clip_Shadow_Quads(clipped,frustum);
   for(unsigned i=0;i<4;++i){
    auto* first=clipped.points[i];
    records[i].Points={first,first+clipped.counts[i],first+Shadow_Polygons::capacity};
   }
  },[this]() noexcept {return distance;});
}

bool Shadow_Fit::Matches(bool actual_fit,const Camera_Geometry& actual) const noexcept {
 // Construct_Float_Defaults_KJ does not set the padding after HasClip
 // or TailFlag. Every other byte, including both frusta, is significant.
 const auto* first=reinterpret_cast<const std::byte*>(&output);
 const auto* second=reinterpret_cast<const std::byte*>(&actual);
 constexpr auto offset=offsetof(Camera_Geometry,Clip);
 constexpr auto bytes=offsetof(Camera_Geometry,Reserved305)-offset;
 if(fits!=actual_fit || std::memcmp(first,second,offsetof(Camera_Geometry,Reserved61)) ||
    std::memcmp(first+offset,second+offset,bytes))return false;
 const auto& work=Camera_Fit_Workspace();
 if(!work.First || work.size()!=4)return false;
 for(unsigned i=0;i<4;++i){
  const auto& face=work.First[i];
  const auto n=clipped.counts[i];
  if(face.Auxiliary.First!=face.Auxiliary.Last)return false;
  if(!n){
   if(face.Points.First!=face.Points.Last)return false;
  }else if(!face.Points.First || face.Points.size()!=n ||
           std::memcmp(face.Points.First,clipped.points[i],n*sizeof(Polygon_Point)))return false;
 }
 return true;
}

void Shadow_Fit::Publish() const {
 // ACT commits a complete result even if the box did not fit. Allocation
 // failure during the copy leaves the previous global workspace intact.
 Owned_Polygons working;
 Copy_Shadow_Quads(working.Values,clipped);
 std::swap(Camera_Fit_Workspace(),working.Values);
}

bool Fit_Camera_To_Box(void* p,const float* direction,const void* bounds,const void* camera,std::uint8_t debug){
 const auto& previous=*static_cast<const Camera_Geometry*>(camera);
 Camera_Geometry candidate;std::memcpy(&candidate,p,sizeof candidate);
 Owned_Polygons working;
 const bool fits=Fit(candidate,previous,direction,bounds,working.Values,
  [&](const float* box,const float* height){Build_Fitting_Polygons(&working.Values,box,height);},
  [&](const void* frustum){Clip_Polygons_To_Frustum(&working.Values,frustum);},
  Shadow_Distance);
 if(debug){Owned_Polygons faces;Build_Frustum_Faces(&faces.Values,previous.Frustum);Draw_Polygon_Outlines(&faces.Values,0,255,0,0);Build_Frustum_Faces(&faces.Values,candidate.Frustum);Draw_Polygon_Outlines(&faces.Values,0,0,255,0);Draw_Polygon_Outlines(&working.Values,255,0,0,1);}
 std::memcpy(p,&candidate,sizeof candidate);std::swap(Camera_Fit_Workspace(),working.Values);return fits;
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x140140280,engine::graphics::Copy_Camera_State);
REIMPL_REPLACE(0x140140780,engine::graphics::Fit_Camera_To_Box);
REIMPL_REPLACE(0x1407eb0d0,engine::graphics::Destroy_Camera_Fit_Workspace);
