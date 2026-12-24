#include "terrain_queries.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <immintrin.h>
namespace engine::graphics {
namespace {
std::uint8_t water_queries=1;
constexpr std::uint32_t water_materials[]={0xffffffffu,4,8,7};
int Add(int a,int b){return std::bit_cast<int>(static_cast<unsigned>(a)+static_cast<unsigned>(b));}
int Round(float x,bool up=false){auto i=_mm_cvttss_si32(_mm_set_ss(x));if(i!=INT32_MIN&&float(i)!=x)i+=up?(std::signbit(x)?0:1):(std::signbit(x)?-1:0);return i;}
void Validate(const Terrain_Query_Data& t){if(t.Width<=0||t.Height<=0||!t.Cells||!std::isfinite(t.Spacing)||!std::isfinite(t.Inverse_Spacing)||!std::isfinite(t.Height_Scale))throw std::invalid_argument("Invalid terrain query heightfield");}
float Height(const Terrain_Query_Data& t,int x,int y){return float(t.Cells[std::size_t(std::clamp(y,0,t.Height-1))*t.Width+std::clamp(x,0,t.Width-1)].Height)*t.Height_Scale;}
struct Triangle {const float* Vertex[3];float Edge1[3],Edge2[3];};
bool Triangle_Hit(float* a,float* b,float* c,void* ray,void* hit){Triangle t{{a,b,c},{},{}};for(int k=0;k<3;++k){t.Edge1[k]=b[k]-a[k];t.Edge2[k]=c[k]-a[k];}return Query_Ray_Triangle(ray,&t,hit);}
}
std::uint8_t* Terrain_Water_Query_Field()noexcept{return &water_queries;}
std::uint8_t Terrain_Water_Query_Enabled()noexcept{return water_queries;}
std::uint32_t Terrain_Water_Material(void* p){const auto kind=static_cast<Terrain_Query_Data*>(p)->Water_Kind;if(kind<0||kind>=4)throw std::out_of_range("Terrain water kind");return water_materials[kind];}
float Terrain_Height(void* p,float x,float y){
 const auto& t=*static_cast<Terrain_Query_Data*>(p);Validate(t);const int ix=Round(t.Inverse_Spacing*x),iy=Round(t.Inverse_Spacing*y);
 const float u=(x-float(ix)*t.Spacing)*t.Inverse_Spacing,v=(y-float(iy)*t.Spacing)*t.Inverse_Spacing;
 const float a=Height(t,ix,iy),b=Height(t,ix,Add(iy,1)),c=Height(t,Add(ix,1),iy),d=Height(t,Add(ix,1),Add(iy,1));
 const float left=(b-a)*v+a,right=(d-c)*v+c;return (right-left)*u+left;
}
void Terrain_Grid_Point(void* p,int x,int y,float* out){const auto& t=*static_cast<Terrain_Query_Data*>(p);Validate(t);out[0]=float(x)*t.Spacing;out[1]=float(y)*t.Spacing;out[2]=Height(t,x,y);}
bool Trace_Terrain_Patch(void* p,int x,int y,void* ray,void* hit){
 auto& patch=*static_cast<Terrain_Query_Patch*>(p);x=Add(x,patch.X);y=Add(y,patch.Y);float a[3],b[3],c[3],d[3];
 Terrain_Grid_Point(patch.Terrain,x,y,a);Terrain_Grid_Point(patch.Terrain,Add(x,1),y,b);
 Terrain_Grid_Point(patch.Terrain,Add(x,1),Add(y,1),c);Terrain_Grid_Point(patch.Terrain,x,Add(y,1),d);
 const bool first=Triangle_Hit(a,b,c,ray,hit),second=Triangle_Hit(a,c,d,ray,hit);return first|second;
}
bool Trace_Terrain_Patch_Tree(void* p,void* raw,void* ray,void* hit){
 auto& patch=*static_cast<Terrain_Query_Patch*>(p);auto& node=*static_cast<Terrain_Query_Node*>(raw);
 float box[]={node.Box[0]+patch.Terrain->Spacing*float(patch.X),node.Box[1]+patch.Terrain->Spacing*float(patch.Y),patch.Heights[node.Height_Index][0],node.Box[2],node.Box[3],patch.Heights[node.Height_Index][1]};
 Query_Hit temporary;if(!Query_Ray_Box(static_cast<float*>(ray),box,&temporary))return false;
 if(node.X!=-1)return Trace_Terrain_Patch(p,node.X,node.Y,ray,hit);
 const auto& r=*static_cast<Query_Segment*>(ray);const float dot=(r.Unit[1]*node.Plane[1]+r.Unit[0]*node.Plane[0])+r.Unit[2]*node.Plane[2];
 auto* first=dot>0?node.Right:node.Left;auto* second=dot>0?node.Left:node.Right;
 const bool found=first?Trace_Terrain_Patch_Tree(p,first,ray,hit):false;
 return second&&!found?Trace_Terrain_Patch_Tree(p,second,ray,hit):found;
}
bool Query_Ray_Plane(const void* raw,const void* plane,void* output){
 const auto& ray=*static_cast<const Query_Segment*>(raw);const auto* p=static_cast<const float*>(plane);auto& hit=*static_cast<Query_Hit*>(output);
 const float denominator=(ray.Delta[1]*p[1]+ray.Delta[0]*p[0])+ray.Delta[2]*p[2];
 if(.0001f>std::fabs(denominator))return false;
 const float dot=((ray.Start[0]*p[0]+ray.Start[1]*p[1])+ray.Start[2]*p[2])-p[3],fraction=-dot/denominator;
 if(!(fraction>0)||!(hit.Fraction>fraction))return false;
 hit.Fraction=fraction;std::memcpy(hit.Normal,p,12);
 if(hit.Want_Normal){const float z=fraction*ray.Delta[2]+ray.Start[2],y=fraction*ray.Delta[1]+ray.Start[1],x=fraction*ray.Delta[0]+ray.Start[0];hit.Point[2]=z;hit.Point[1]=y;hit.Point[0]=x;}return true;
}
std::uint32_t Trace_Terrain_Grid(void* raw,void* input,void* output){
 auto& grid=*static_cast<Terrain_Query_Grid*>(raw);auto& ray=*static_cast<Query_Segment*>(input);auto& hit=*static_cast<Query_Hit*>(output);
 if(!grid.Terrain||grid.Width<=0||grid.Height<=0||!grid.Patches||!grid.Tree||!grid.Tree->Root)throw std::invalid_argument("Invalid terrain query renderer");
 float center[3],extent[3];for(int k=0;k<3;++k){center[k]=(ray.Start[k]+ray.End[k])*.5f;extent[k]=std::fabs(ray.End[k]-ray.Start[k])*.5f;}
 const float inverse=1.f/(grid.Terrain->Spacing*31.f);
 auto mn=[](float a,float b){return a<b?a:b;};auto mx=[](float a,float b){return a>b?a:b;};
 const int x0=std::clamp(Round(mn(ray.Start[0],ray.End[0])*inverse),0,grid.Width-1),y0=std::clamp(Round(mn(ray.Start[1],ray.End[1])*inverse),0,grid.Height-1);
 const int x1=std::clamp(Round(mx(ray.Start[0],ray.End[0])*inverse,true),0,grid.Width-1),y1=std::clamp(Round(mx(ray.Start[1],ray.End[1])*inverse,true),0,grid.Height-1);
 std::uint8_t found=0;
 for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){auto* patch=grid.Patches[std::size_t(y)*grid.Width+x];
  if(!patch)throw std::invalid_argument("Missing terrain query patch");
  if(std::fabs(patch->Center[0]-center[0])>extent[0]+patch->Extent[0]||std::fabs(patch->Center[1]-center[1])>extent[1]+patch->Extent[1]||std::fabs(patch->Center[2]-center[2])>extent[2]+patch->Extent[2])continue;
  found|=std::uint8_t(Trace_Terrain_Patch_Tree(patch,grid.Tree->Root,input,output));
 }
 if(found){auto* cell=static_cast<Terrain_Query_Cell*>(leaf::Heightmap_Cell_At_Position_CB(grid.Terrain,hit.Point));if(!grid.Terrain->Materials)throw std::invalid_argument("Missing terrain query materials");hit.Value08=grid.Terrain->Materials[cell->Material].Value;}
 if(grid.Terrain->Water_Kind&&water_queries){const float plane[]={0,0,1,grid.Terrain->Water_Height};if(Query_Ray_Plane(input,plane,output)){hit.Value08=Terrain_Water_Material(grid.Terrain);return 1;}}
 return found;
}
std::uint8_t Trace_Terrain_Segment(void* p,const float* start,const float* end,void* hit){
 Query_Segment ray;Set_Query_Segment(&ray,start,end);auto* renderer=static_cast<Terrain_Query_Data*>(p)->Renderer;
 if(!renderer)throw std::invalid_argument("Missing terrain query renderer");
 // Preserve the terrain-renderer interface, including alternate backends.
 using F=std::uint8_t(*)(void*,const Query_Segment*,void*);return reinterpret_cast<F>((*static_cast<void***>(renderer))[3])(renderer,&ray,hit);
}
}
REIMPL_REPLACE(0x140135140,engine::graphics::Terrain_Height);
REIMPL_REPLACE(0x140135a70,engine::graphics::Terrain_Grid_Point);
REIMPL_REPLACE(0x1401b92a0,engine::graphics::Trace_Terrain_Patch);
REIMPL_REPLACE(0x1401b7160,engine::graphics::Trace_Terrain_Patch_Tree);
REIMPL_REPLACE(0x14018f490,engine::graphics::Trace_Terrain_Grid);
REIMPL_REPLACE(0x140135840,engine::graphics::Trace_Terrain_Segment);
REIMPL_REPLACE(0x14020c180,engine::graphics::Query_Ray_Plane);
REIMPL_REPLACE(0x1401378c0,engine::graphics::Terrain_Water_Query_Enabled);
REIMPL_REPLACE(0x140136820,engine::graphics::Terrain_Water_Material);
