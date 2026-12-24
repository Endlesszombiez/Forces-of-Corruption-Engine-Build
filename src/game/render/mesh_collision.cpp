#include "mesh_collision.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>
namespace engine::graphics {
namespace {
struct Bounds {float Low[3],High[3];};
struct Node {Bounds Box;std::uint32_t Begin=0,End=0,Child=0;};
float Coordinate(const Mesh_Point& p,unsigned a){return a==0?p.X:a==1?p.Y:p.Z;}
struct Builder {
 std::span<const Mesh_Point> Points;std::span<const Mesh_Triangle> Triangles;
 std::vector<std::uint32_t> Order;std::vector<Node> Nodes;
 Bounds Box(std::uint32_t first,std::uint32_t last){
  Bounds b;for(unsigned a=0;a<3;++a){b.Low[a]=std::numeric_limits<float>::max();b.High[a]=-b.Low[a];}
  for(auto i=first;i<last;++i)for(auto vertex:Triangles[Order[i]].Index)for(unsigned a=0;a<3;++a){auto f=Coordinate(Points[vertex],a);b.Low[a]=std::min(b.Low[a],f);b.High[a]=std::max(b.High[a],f);}
  return b;
 }
 double Centroid(std::uint32_t id,unsigned axis)const {const auto& t=Triangles[id];return (static_cast<double>(Coordinate(Points[t.Index[0]],axis))+Coordinate(Points[t.Index[1]],axis)+Coordinate(Points[t.Index[2]],axis))/3.;}
 void Split(std::uint32_t id,std::uint32_t first,std::uint32_t last){
  Nodes[id]={Box(first,last),first,last,0};if(last-first<=2)return;
  unsigned axis=0;for(unsigned a=1;a<3;++a)if(static_cast<double>(Nodes[id].Box.High[a])-Nodes[id].Box.Low[a]>static_cast<double>(Nodes[id].Box.High[axis])-Nodes[id].Box.Low[axis])axis=a;
  auto middle=first+(last-first)/2;
  std::nth_element(Order.begin()+first,Order.begin()+middle,Order.begin()+last,[&](auto a,auto b){auto ca=Centroid(a,axis),cb=Centroid(b,axis);return ca<cb||(ca==cb&&a<b);});
  const auto child=static_cast<std::uint32_t>(Nodes.size());Nodes[id].Child=child;Nodes.resize(child+2);Split(child,first,middle);Split(child+1,middle,last);
 }
 void Quantize(std::uint32_t id,const Bounds& parent,Mesh_Collision_Data& out){
  const auto& n=Nodes[id];Quantized_Mesh_Node record{};Bounds decoded{};
  for(unsigned a=0;a<3;++a){
   const float span=parent.High[a]-parent.Low[a];
   auto decode=[&](unsigned byte){return static_cast<float>(byte)*0.003921568859368563f*span+parent.Low[a];};
   const double scale=span?255.0/static_cast<double>(span):0.;
   auto low=static_cast<unsigned>(std::clamp(std::floor((static_cast<double>(n.Box.Low[a])-parent.Low[a])*scale),0.,255.));
   auto high=static_cast<unsigned>(std::clamp(std::ceil((static_cast<double>(n.Box.High[a])-parent.Low[a])*scale),0.,255.));
   while(low&&decode(low)>n.Box.Low[a])--low;while(high<255&&decode(high)<n.Box.High[a])++high;
   decoded.Low[a]=decode(low);decoded.High[a]=decode(high);
   if(decoded.Low[a]>n.Box.Low[a]||decoded.High[a]<n.Box.High[a])throw std::range_error("Mesh bounds cannot be quantized conservatively");
   record.Minimum[a]=static_cast<std::uint8_t>(low);record.Maximum[a]=static_cast<std::uint8_t>(high);
  }
  if(n.Child){record.Index=static_cast<std::uint16_t>(n.Child);}
  else {record.Count=static_cast<std::uint16_t>(n.End-n.Begin);record.Index=static_cast<std::uint16_t>(out.Words.size());for(auto i=n.Begin;i<n.End;++i)*out.Words.Last++=static_cast<std::uint16_t>(Order[i]);}
  std::memcpy(&out.Records.First[id],&record,sizeof record);
  if(n.Child){Quantize(n.Child,decoded,out);Quantize(n.Child+1,decoded,out);}
 }
};
struct Owned_Collision {Mesh_Collision_Data Data{};Owned_Collision(){Initialize_Mesh_Collision_Data(&Data);}~Owned_Collision(){Clear_Mesh_Collision_Data(&Data);}};
}
void Build_Mesh_Collision(Mesh_Collision_Data& destination,std::span<const Mesh_Point> points,std::span<const Mesh_Triangle> triangles){
 if(triangles.size()>65535)throw std::length_error("Mesh collision triangle IDs exceed sixteen bits");
 for(const auto& p:points)if(!std::isfinite(p.X)||!std::isfinite(p.Y)||!std::isfinite(p.Z))throw std::invalid_argument("Nonfinite mesh collision position");
 for(const auto& t:triangles)for(auto i:t.Index)if(i>=points.size())throw std::out_of_range("Mesh collision index");
 Owned_Collision next;
 if(!triangles.empty()){
  Builder b{points,triangles};b.Order.resize(triangles.size());std::iota(b.Order.begin(),b.Order.end(),0u);b.Nodes.resize(1);b.Split(0,0,static_cast<std::uint32_t>(triangles.size()));
  if(b.Nodes.size()>65535)throw std::length_error("Mesh collision node IDs exceed sixteen bits");
  Bounds root=b.Nodes[0].Box;
  for(unsigned a=0;a<3;++a){
   // Expand outwards, including flat axes. No external random generator is used.
   const double center=(static_cast<double>(root.High[a])+root.Low[a])*.5,half=(static_cast<double>(root.High[a])-root.Low[a])*.505;
   root.Low[a]=std::nextafter(static_cast<float>(center-half),-std::numeric_limits<float>::infinity());root.High[a]=std::nextafter(static_cast<float>(center+half),std::numeric_limits<float>::infinity());
   if(!std::isfinite(root.Low[a])||!std::isfinite(root.High[a])||!std::isfinite(root.High[a]-root.Low[a]))throw std::range_error("Mesh bounds exceed finite float range");
   next.Data.Origin[a]=root.Low[a];next.Data.Extents[a]=root.High[a];
  }
  next.Data.Records.First=static_cast<Mesh_Geometry_Record*>(game_stl::Allocate_Bytes(b.Nodes.size()*10));next.Data.Records.Last=next.Data.Records.End=next.Data.Records.First+b.Nodes.size();
  next.Data.Words.First=static_cast<std::uint16_t*>(game_stl::Allocate_Bytes(triangles.size()*2));next.Data.Words.Last=next.Data.Words.First;next.Data.Words.End=next.Data.Words.First+triangles.size();b.Quantize(0,root,next.Data);
 }
 Clear_Mesh_Collision_Data(&destination);std::memcpy(destination.Origin,next.Data.Origin,24);destination.Records=next.Data.Records;destination.Words=next.Data.Words;next.Data.Records={};next.Data.Words={};
}
void Build_Mesh_Collision_Entry(void* object,void* triangles,void* vertices){
 const auto& t=*static_cast<game_stl::Vector<Mesh_Triangle>*>(triangles);const auto& p=*static_cast<game_stl::Vector<Mesh_Point>*>(vertices);
 Build_Mesh_Collision(*static_cast<Mesh_Collision_Data*>(object),{p.First,p.size()},{t.First,t.size()});
}
void Build_Mesh_Bounds(void* object){
 auto& mesh=*static_cast<alD3dMesh*>(object);const auto status=Read_Mesh_CPU_Arrays(&mesh);if(FAILED(status))throw std::runtime_error("Mesh bounds readback failed");
 std::vector<Mesh_Triangle> triangles(mesh.CPU.Indices.size()/3);for(std::size_t i=0;i<triangles.size();++i)for(unsigned j=0;j<3;++j)triangles[i].Index[j]=mesh.CPU.Indices.First[i*3+j];
 Owned_Collision next;Build_Mesh_Collision(next.Data,{mesh.CPU.Positions.First,mesh.CPU.Positions.size()},triangles);
 if(!mesh.Collision){mesh.Collision=static_cast<Mesh_Collision_Data*>(foundation::Allocate(sizeof(Mesh_Collision_Data)));Initialize_Mesh_Collision_Data(mesh.Collision);}
 Clear_Mesh_Collision_Data(mesh.Collision);std::memcpy(mesh.Collision->Origin,next.Data.Origin,24);mesh.Collision->Records=next.Data.Records;mesh.Collision->Words=next.Data.Words;next.Data.Records={};next.Data.Words={};
}
}
REIMPL_REPLACE(0x1401a21a0,engine::graphics::Build_Mesh_Collision_Entry);
REIMPL_REPLACE(0x140188ae0,engine::graphics::Build_Mesh_Bounds);
