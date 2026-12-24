#include "game/foundation/allocator.hpp"
#include "terrain_decal_projection.hpp"
#include "terrain_decal.hpp"
#include "terrain_shadow_resources.hpp"
#include "terrain_normals.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/threading/thread_identity.hpp"
#include "transform_state.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <vector>
#include <windows.h>
namespace engine::graphics {
namespace {
bool Frozen(){return GetCurrentThreadId()==*engine::threading::Main_Id_Field<std::uint32_t>()&&*Render_Pass_Active_Field<std::uint8_t>();}
template<class T>using Values=std::vector<T,foundation::Allocator<T>>;
struct Vertex {Decal_Position P,N;float U,V;};
Vertex Interpolate(const Vertex& a,const Vertex& b,float t){auto mix=[t](float x,float y){return x+t*(y-x);};return {{mix(a.P.X,b.P.X),mix(a.P.Y,b.P.Y),mix(a.P.Z,b.P.Z)},{mix(a.N.X,b.N.X),mix(a.N.Y,b.N.Y),mix(a.N.Z,b.N.Z)},mix(a.U,b.U),mix(a.V,b.V)};}
float Distance(const Vertex& v,int plane){switch(plane){case 0:return v.U;case 1:return 1-v.U;case 2:return v.V;default:return 1-v.V;}}
unsigned Clip(std::array<Vertex,8>& polygon,unsigned count,int plane){
 if(!count)return 0;std::array<Vertex,8> out{};unsigned size=0;auto put=[&](const Vertex& v){if(size==out.size())throw std::length_error("Decal clip polygon");out[size++]=v;};auto a=polygon[count-1];float da=Distance(a,plane);
 for(unsigned i=0;i<count;++i){const auto b=polygon[i];const float db=Distance(b,plane);if((da>=0)!=(db>=0))put(Interpolate(a,b,da/(da-db)));if(db>=0)put(b);a=b;da=db;}
 polygon=out;return size;
}
template<class T>void Store(game_stl::Vector<T>& to,const Values<T>& from){if(from.empty())return;auto* p=static_cast<T*>(game_stl::Allocate_Bytes(from.size()*sizeof(T)));std::memcpy(p,from.data(),from.size()*sizeof(T));to.First=p;to.Last=to.End=p+from.size();}
void Publish(Terrain_Decal& to,Terrain_Decal& from){
 auto* old_vertices=to.Vertices;auto* old_indices=to.Indices;std::memcpy(reinterpret_cast<std::byte*>(&to)+0x20,reinterpret_cast<const std::byte*>(&from)+0x20,0x180);from.Vertices=old_vertices;from.Indices=old_indices;
 std::swap(to.Positions,from.Positions);std::swap(to.Normals,from.Normals);std::swap(to.UVs,from.UVs);std::swap(to.Triangles,from.Triangles);to.Radius=from.Radius;to.Source_Color=from.Source_Color;
}
void Build(Terrain_Decal& d,int quality){
 std::int32_t vertices=0,triangles=0;Accumulate_Shadow_Geometry_Counts(&d,&vertices,&triangles,quality);d.Geometry_Vertices=unsigned(vertices);d.Geometry_Indices=unsigned(triangles);
 Values<Decal_Position> positions,normals;Values<Decal_UV> uvs;Values<std::uint16_t> indices;
 auto emit=[&](const Vertex& v){
  Decal_Position p=v.P;p.Z+=1;std::size_t index=0;for(;index<positions.size();++index){const auto& old=positions[index];if(p.X==old.X&&p.Y==old.Y&&p.Z==old.Z)break;}
  if(index==positions.size()){
   if(index>=65536)throw std::length_error("Decal exceeds16-bit geometry");positions.push_back(p);normals.push_back(v.N);const auto* m=d.Texture_Transform;uvs.push_back({(p.Y*m[1]+p.X*m[0])+(p.Z*m[2]+m[3]),(p.Y*m[5]+p.X*m[4])+(p.Z*m[6]+m[7])});
  }
  indices.push_back(std::uint16_t(index));
 };
 if(d.Geometry_Indices){
  for(int y=d.MinY;y<d.MaxY;++y)for(int x=d.MinX;x<d.MaxX;++x){
   Vertex v[4];const int xy[4][2]={{x,y},{x+1,y},{x+1,y+1},{x,y+1}};
   for(int i=0;i<4;++i){Terrain_Grid_Point(d.Terrain,xy[i][0],xy[i][1],&v[i].P.X);Terrain_Palette_Normal(d.Terrain,xy[i][0],xy[i][1],&v[i].N);auto& p=v[i].P;const auto* m=d.Inverse;v[i].U=(m[0]*p.X+m[1]*p.Y)+(m[2]*p.Z+m[3]);v[i].V=(m[4]*p.X+m[5]*p.Y)+(m[6]*p.Z+m[7]);}
   const int faces[2][3]={{0,1,2},{0,2,3}};for(auto& face:faces){std::array<Vertex,8> polygon{};for(int i=0;i<3;++i)polygon[i]=v[face[i]];unsigned count=3;for(int plane=0;plane<4;++plane)count=Clip(polygon,count,plane);for(unsigned i=1;i+1<count;++i){emit(polygon[0]);emit(polygon[i]);emit(polygon[i+1]);}}
  }
 }
 Store(d.Positions,positions);Store(d.Normals,normals);Store(d.UVs,uvs);Store(d.Triangles,indices);
 d.Source_Triangles=d.Geometry_Indices?unsigned(d.MaxY-d.MinY)*unsigned(d.MaxX-d.MinX)*2:0;
 if(d.Terrain&&d.Geometry_Indices){float point[3],n[3];Sample_Terrain_Surface(d.Terrain,d.Position[0],d.Position[1],point,n);float x=d.Matrix[0],y=d.Matrix[1],z=-((y*n[1]+x*n[0])*(1/n[2]));float length=y*y+x*x+z*z;if(length>0){const float half=length*.5f;float inverse=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(length)>>1));inverse=(1.5f-half*inverse*inverse)*inverse;inverse=(1.5f-inverse*half*inverse)*inverse;x*=inverse;y*=inverse;z*=inverse;}auto channel=[](float value){return std::uint32_t(std::int64_t((value+1)*127.5f))&255;};d.Source_Color=(channel(x)<<16)|(channel(y)<<8)|channel(z);}
}
void Rebuild(Terrain_Decal& d,void* source,const float* position,float angle,const float* size,bool attach,int quality){
 if(Frozen())return;if(!std::isfinite(angle)||!std::isfinite(size[0])||!std::isfinite(size[1])||size[0]<=0||size[1]<=0||!std::isfinite(position[0])||!std::isfinite(position[1])||!std::isfinite(position[2]))throw std::invalid_argument("Invalid decal footprint");
 const float p[3]={position[0],position[1],position[2]},dimensions[2]={size[0],size[1]};Terrain_Decal candidate;
 std::memcpy(reinterpret_cast<std::byte*>(&candidate)+0x20,reinterpret_cast<const std::byte*>(&d)+0x20,0x180);candidate.Vertices=nullptr;candidate.Indices=nullptr;candidate.Terrain=nullptr;candidate.Size[0]=candidate.Size[1]=0;candidate.Vertex_Count=candidate.Index_Count=0;candidate.Radius=d.Radius;candidate.Source_Color=d.Source_Color;
 if(attach){candidate.Start_Time=*reinterpret_cast<const float*>(static_cast<const std::byte*>(source)+0x2e0);candidate.Age=0;candidate.State=0;}
 if(source)Set_Shadow_Source(&candidate,source);candidate.Set_Transform(p,angle,dimensions,candidate.Opacity);
 if(candidate.Active&&candidate.Index_Count&&(candidate.Blend!=12||quality>0)){candidate.Radius=std::sqrt(dimensions[0]*dimensions[0]+dimensions[1]*dimensions[1])*.5f;Build_Terrain_Decal_Projection(candidate,int(candidate.Flags154),int(candidate.Flags158),int(candidate.Reserved15c),int(candidate.Flags160));}Build(candidate,quality);Publish(d,candidate);
}
}
void Build_Terrain_Decal_Projection(Terrain_Decal& d,int x,int y,int samples,int scale){
 if(samples<=0||!scale)throw std::invalid_argument("Invalid decal atlas sampling");float matrix[12]{},inverse[12];const float step=1/std::sqrt(float(samples)),size=1/(float(scale)*step);matrix[0]=matrix[5]=matrix[10]=size;matrix[3]=(1-float(x)*step)*size;matrix[7]=(1-float(y)*step)*size;leaf::Invert_Affine_Matrix_RC(matrix,inverse);
 for(int i=0;i<3;++i){const float a=inverse[i*4],b=inverse[i*4+1],c=inverse[i*4+2];auto* p=d.Texture_Transform+i*4;p[0]=(a*d.Inverse[0]+b*d.Inverse[4])+c*d.Inverse[8];p[1]=(b*d.Inverse[5]+a*d.Inverse[1])+c*d.Inverse[9];p[2]=(a*d.Inverse[2]+b*d.Inverse[6])+c*d.Inverse[10];p[3]=(a*d.Inverse[3]+b*d.Inverse[7])+(c*d.Inverse[11]+inverse[i*4+3]);}d.Reserved15c=unsigned(samples);
}
bool Terrain_Decal_Projection_Requires_Quality(const Terrain_Decal& d) noexcept {const auto* resource=Shadow_Resource_At(Shadow_Resources(),d.Resource);return resource&&resource->Kind==12;}
void Rebuild_Terrain_Decal(Terrain_Decal& d,const float* p,float angle,const float* size,int quality){Rebuild(d,d.Terrain,p,angle,size,false,quality);}
void Attach_Terrain_Decal_Source(Terrain_Decal& d,void* source,int quality){if(Frozen())return;if(!source){d.Terrain=nullptr;d.Free_Geometry();for(auto* p:{&d.Positions,&d.Normals,&d.Coordinates})if(p->First)game_stl::Free_Storage(p);if(d.UVs.First)game_stl::Free_Storage(&d.UVs);if(d.Triangles.First)game_stl::Free_Storage(&d.Triangles);return;}Rebuild(d,source,d.Position,d.Angle,d.Size,true,quality);}
void Set_Terrain_Decal_Source(Terrain_Decal& d,void* source,int quality){if(d.Terrain!=source)Attach_Terrain_Decal_Source(d,source,quality);}
}
