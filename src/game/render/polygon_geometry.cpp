#include "polygon_geometry.hpp"
#include "camera_geometry.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <utility>
namespace engine::graphics {
namespace {
using Points=game_stl::Vector<Polygon_Point>;
void Reserve(Points& points,std::uint64_t count){
 if(count<=points.capacity())return;
 if(count>std::numeric_limits<std::size_t>::max()/12)throw std::bad_array_new_length();
 auto* first=static_cast<Polygon_Point*>(game_stl::Allocate_Bytes(count*12));const auto size=points.size();
 if(size)std::memcpy(first,points.First,size*12);if(points.First)game_stl::Free_Storage(&points);points={first,first+size,first+count};
}
struct Owned_Points {Points Values{};~Owned_Points(){if(Values.First)game_stl::Free_Storage(&Values);}};
Points& Scratch(){static Owned_Points points;return points.Values;}
void Destroy(Polygon_Record& p) noexcept{if(p.Auxiliary.First)game_stl::Free_Storage(&p.Auxiliary);if(p.Points.First)game_stl::Free_Storage(&p.Points);}
float Min(float a,float b){return a<b?a:b;}float Max(float a,float b){return a>b?a:b;}
void Append(Points& points,const Polygon_Point& point){if(points.Last==points.End)Reserve(points,(std::max)(std::uint64_t{1},points.capacity()+points.capacity()/2+1));*points.Last++=point;}
}
void Destroy_Clip_Workspace() noexcept{auto& scratch=Scratch();if(scratch.First)game_stl::Free_Storage(&scratch);}
void Resize_Polygons(void* p,std::uint64_t count){
 auto& values=*static_cast<Polygon_List*>(p);const auto size=values.size();
 if(count<size){for(auto* it=values.First+count;it!=values.Last;++it)Destroy(*it);values.Last=values.First+count;return;}
 if(count>values.capacity()){
  constexpr auto limit=std::numeric_limits<std::size_t>::max()/sizeof(Polygon_Record);if(count>limit)throw std::bad_array_new_length();
  const auto old=values.capacity();const auto capacity=(std::max)(count,old>limit-old/2?limit:old+old/2);
  auto* first=static_cast<Polygon_Record*>(game_stl::Allocate_Bytes(capacity*sizeof(Polygon_Record)));
  if(size)std::memcpy(first,values.First,size*sizeof(Polygon_Record));
  if(values.First)game_stl::Free_Storage(&values);values={first,first+size,first+capacity};
 }
 if(count>size){std::memset(values.First+size,0,(count-size)*sizeof(Polygon_Record));values.Last=values.First+count;}
}
void Destroy_Polygons(void* p) noexcept{auto& values=*static_cast<Polygon_List*>(p);for(auto* it=values.First;it!=values.Last;++it)Destroy(*it);if(values.First)game_stl::Free_Storage(&values);}
namespace {
template<class Face>
void Fill_Quads(const float* b,float z,Face face){
 const float xs[]={b[0]-b[3],b[0]+b[3]},ys[]={b[1]-b[4],b[1]+b[4]},zs[]={0,150,b[2]-b[5],z};
 for(unsigned i=0;i<4;++i){
  auto* points=face(i);
  for(unsigned j=0;j<4;++j)points[j]={xs[j==0||j==3?0:1],ys[j<2?0:1],zs[i]};
 }
}

// Input and output may not alias. Callers reserve two points per input edge.
Polygon_Point* Clip_Edges(const Polygon_Point* input,std::uint64_t count,const float* plane,
                          Polygon_Point* output) noexcept {
 for(std::uint64_t i=0;i<count;++i){
  const auto a=input[i],b=input[(i+1)%count];
  const float nx=plane[0],ny=plane[1],nz=plane[2],d=plane[3];
  const bool inside_a=!(((nx*a.X+ny*a.Y)+nz*a.Z)-d>=0.f),inside_b=!(((nx*b.X+ny*b.Y)+nz*b.Z)-d>=0.f);
  if(inside_a!=inside_b){
   const float denominator=((b.X-a.X)*nx+(b.Y-a.Y)*ny)+(b.Z-a.Z)*nz;
   float t=0;
   if(std::fabs(denominator)>=.0001f)t=(((nx*d-a.X)*nx+(ny*d-a.Y)*ny)+(nz*d-a.Z)*nz)/denominator;
   const float remaining=1.f-t;
   *output++={b.X*t+a.X*remaining,b.Y*t+a.Y*remaining,b.Z*t+a.Z*remaining};
  }
  if(inside_b)*output++=b;
 }
 return output;
}
}
void Build_Fitting_Polygons(void* p,const void* box,const void* height){
 auto& polygons=*static_cast<Polygon_List*>(p);const auto* b=static_cast<const float*>(box);const float z=static_cast<const float*>(height)[2];
 // Normal callers own four records. Ensure four even for the original's
 // unsafe one-record special case, before any point vectors are accessed.
 Resize_Polygons(p,4);
 Fill_Quads(b,z,[&](unsigned i){
  auto& polygon=polygons.First[i];
  Reserve(polygon.Points,4);
  polygon.Points.Last=polygon.Points.First+4;
  polygon.Auxiliary.Last=polygon.Auxiliary.First;
  return polygon.Points.First;
 });
}
void Build_Shadow_Quads(Shadow_Polygons& data,const float* box,const float* height) noexcept {
 Fill_Quads(box,height[2],[&](unsigned i) noexcept {data.counts[i]=4;return data.points[i];});
}
void Clip_Shadow_Quads(Shadow_Polygons& data,const void* raw) noexcept {
 const auto& frustum=*static_cast<const Camera_Frustum*>(raw);
 Polygon_Point scratch[Shadow_Polygons::capacity];
 // The four independent faces never interact. Alternating buffers for six
 // planes puts each final polygon back in its owning packet without a copy.
 for(unsigned i=0;i<4;++i){
  auto* input=data.points[i];
  auto* output=scratch;
  unsigned count=4;
  for(const auto& plane:frustum.Planes){
   count=static_cast<unsigned>(Clip_Edges(input,count,plane,output)-output);
   std::swap(input,output);
  }
  data.counts[i]=count;
 }
}
void Copy_Shadow_Quads(Polygon_List& polygons,const Shadow_Polygons& data){
 Resize_Polygons(&polygons,4);
 for(unsigned i=0;i<4;++i){
  auto& polygon=polygons.First[i];
  auto& points=polygon.Points;
  const unsigned n=data.counts[i];
  Reserve(points,n);
  if(n)std::memcpy(points.First,data.points[i],n*sizeof(Polygon_Point));
  points.Last=n ? points.First+n : points.First;
  polygon.Auxiliary.Last=polygon.Auxiliary.First;
 }
}
void Build_Frustum_Faces(void* p,const void* f){
 auto& polygons=*static_cast<Polygon_List*>(p);const auto& frustum=*static_cast<const Camera_Frustum*>(f);Resize_Polygons(p,6);
 constexpr unsigned order[6][4]={{0,1,3,2},{3,1,5,7},{1,0,4,5},{0,2,6,4},{3,2,6,7},{4,5,7,6}};
 for(unsigned i=0;i<6;++i){auto& polygon=polygons.First[i];Reserve(polygon.Points,4);polygon.Points.Last=polygon.Points.First;polygon.Auxiliary.Last=polygon.Auxiliary.First;for(auto corner:order[i]){Polygon_Point point;std::memcpy(&point,frustum.Corners[corner],12);Append(polygon.Points,point);}}
}
void Clip_Polygon(void* p,const float* plane){
 auto& polygon=*static_cast<Points*>(p);auto& scratch=Scratch();const auto count=polygon.size();
 // Original scratch starts with32 points. It is owned here and can be released
 // explicitly at the registered exit entry; no executable TLS guard or data.
 Reserve(scratch,(std::max)(count,std::uint64_t{32}));scratch.Last=scratch.First+count;if(count)std::memcpy(scratch.First,polygon.First,count*12);
 Owned_Points output;if(count>std::numeric_limits<std::size_t>::max()/24)throw std::bad_array_new_length();Reserve(output.Values,count*2);
 output.Values.Last=Clip_Edges(scratch.First,count,plane,output.Values.First);
 std::swap(polygon,output.Values);
}
void Clip_Polygons_To_Frustum(void* p,const void* f){auto& polygons=*static_cast<Polygon_List*>(p);const auto& frustum=*static_cast<const Camera_Frustum*>(f);for(const auto& plane:frustum.Planes)for(auto* it=polygons.First;it!=polygons.Last;++it)Clip_Polygon(&it->Points,plane);}
void Polygon_Bounds(void* p,float* minimum,float* maximum){
 const auto& polygons=*static_cast<const Polygon_List*>(p);float lo[3]={1.e18f,1.e18f,1.e18f},hi[3]={-1.e18f,-1.e18f,-1.e18f};
 for(auto* it=polygons.First;it!=polygons.Last;++it)for(auto* point=it->Points.First;point!=it->Points.Last;++point){const float v[]={point->X,point->Y,point->Z};for(unsigned a=0;a<3;++a){lo[a]=Min(v[a],lo[a]);hi[a]=Max(v[a],hi[a]);}}
 if(minimum)std::memcpy(minimum,lo,12);if(maximum)std::memcpy(maximum,hi,12);
}
void Transform_Polygon_Bounds(void* p,const float* matrix,float* minimum,float* maximum){
 const auto& polygons=*static_cast<const Polygon_List*>(p);float lo[3]={1.e18f,1.e18f,1.e18f},hi[3]={-1.e18f,-1.e18f,-1.e18f};float rows[12];std::memcpy(rows,matrix,48);
 for(auto* it=polygons.First;it!=polygons.Last;++it)for(auto* point=it->Points.First;point!=it->Points.Last;++point)for(unsigned a=0;a<3;++a){const auto* m=rows+a*4;const float v=(m[0]*point->X+m[1]*point->Y)+(m[2]*point->Z+m[3]);lo[a]=a==1?Min(lo[a],v):Min(v,lo[a]);hi[a]=Max(v,hi[a]);}
 if(minimum)std::memcpy(minimum,lo,12);if(maximum)std::memcpy(maximum,hi,12);
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x14019d130,engine::graphics::Resize_Polygons);
REIMPL_REPLACE(0x1401414d0,engine::graphics::Destroy_Polygons);
REIMPL_REPLACE(0x14019b6c0,engine::graphics::Build_Fitting_Polygons);
REIMPL_REPLACE(0x14019b030,engine::graphics::Build_Frustum_Faces);
REIMPL_REPLACE(0x14019c9d0,engine::graphics::Clip_Polygon);
REIMPL_REPLACE(0x14019bc50,engine::graphics::Clip_Polygons_To_Frustum);
REIMPL_REPLACE(0x14019bdd0,engine::graphics::Polygon_Bounds);
REIMPL_REPLACE(0x14019bf60,engine::graphics::Transform_Polygon_Bounds);
REIMPL_REPLACE(0x1407ebd70,engine::graphics::Destroy_Clip_Workspace);
