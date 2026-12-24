#include "terrain_decal.hpp"
#include "primitive_buffers.hpp"
#include "game/foundation/memory.hpp"
#include <cstring>
#include <stdexcept>
#include <immintrin.h>
namespace engine::graphics {
namespace {
float Time(const Terrain_Decal& decal){if(!decal.Terrain)throw std::invalid_argument("Missing decal clock");return *reinterpret_cast<const float*>(static_cast<const std::byte*>(decal.Terrain)+0x2e0);}
std::uint32_t Channel(float value){return static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(value*255.f)));}
bool Emits(const Terrain_Decal& d,int quality){return(d.Mode!=12||quality>0)&&d.Active&&!d.State&&d.Project;}
void Validate(const Terrain_Decal& d,bool lit){
 const auto count=d.Positions.size();if(d.UVs.size()<count||(lit&&d.Normals.size()<count))throw std::invalid_argument("Incomplete decal vertex attributes");
 for(auto* p=d.Triangles.First;p!=d.Triangles.Last;++p)if(*p>=count)throw std::out_of_range("Decal vertex index");
}
}
Terrain_Decal::Terrain_Decal(){Opacity=0;Mode=3;Source_Color=0;Reserved15c=16;Flags160=1;}
Terrain_Decal::~Terrain_Decal(){Terrain=nullptr;if(Triangles.First)game_stl::Free_Storage(&Triangles);if(UVs.First)game_stl::Free_Storage(&UVs);for(auto* p:{&Coordinates,&Normals,&Positions})if(p->First)game_stl::Free_Storage(p);}
void Terrain_Decal::Destroy(){delete this;}
void Update_Terrain_Decal_Age(void* object){auto& d=*static_cast<Terrain_Decal*>(object);d.Age=Time(d)-d.Start_Time;if(d.Lifetime>0&&d.Age>d.Lifetime)d.State=1;}
void Update_Terrain_Decal_Fade(void* object,std::uint32_t* vertices,std::uint32_t* indices,int quality){
 auto& d=*static_cast<Terrain_Decal*>(object);if((d.Mode==12&&quality<3)||!d.Active||d.State)return;
 d.Age=Time(d)-d.Start_Time;float alpha=0;bool expired=false;
 if(d.Lifetime>0&&d.Age>d.Lifetime){d.State=1;expired=true;}else{alpha=d.Opacity;if(d.Lifetime>0)alpha=!(d.Age>d.Lifetime)?((d.Lifetime-d.Age)/d.Lifetime)*alpha:0;}
 float red=d.Color[0],green=d.Color[1],blue=d.Color[2];
 if(d.Mode==1||d.Mode==4){const auto inverse=1.f-alpha;red=1.f-((1.f-red)+inverse);green=1.f-((1.f-green)+inverse);blue=1.f-((1.f-blue)+inverse);}
 else if(d.Mode==3||d.Mode==6){const auto inverse=1.f-alpha;red=(1.f-red)+inverse;green=(1.f-green)+inverse;blue=(1.f-blue)+inverse;}
 d.Packed=d.Mode==12?(d.Source_Color&0xffffff)|(Channel(alpha)<<24):(Channel(alpha)<<24)|((Channel(red)&255)<<16)|((Channel(green)&255)<<8)|(Channel(blue)&255);
 if(!expired){*vertices+=static_cast<std::uint32_t>(d.Positions.size());*indices+=static_cast<std::uint32_t>(d.Triangles.size());}
}
void Emit_Terrain_Decal(void* object,void** vertices,std::uint16_t** indices,std::uint32_t* base,int quality,bool lit){
 const auto& d=*static_cast<const Terrain_Decal*>(object);if(!Emits(d,quality))return;Validate(d,lit);
 auto* out=*indices;for(auto* p=d.Triangles.First;p!=d.Triangles.Last;++p)*out++=static_cast<std::uint16_t>(*p+static_cast<std::uint16_t>(*base));
 if(lit){auto* v=static_cast<Lit_Decal_Vertex*>(*vertices);for(std::size_t i=0;i<d.Positions.size();++i)*v++={d.Positions.First[i],d.Normals.First[i],d.Packed,d.UVs.First[i]};*vertices=v;}
 else{auto* v=static_cast<Shadow_Vertex*>(*vertices);for(std::size_t i=0;i<d.Positions.size();++i){const auto& p=d.Positions.First[i];const auto& uv=d.UVs.First[i];*v++={{p.X,p.Y,p.Z},d.Packed,{uv.U,uv.V}};}*vertices=v;}
 *indices=out;*base+=static_cast<std::uint32_t>(d.Positions.size());
}
Terrain_Decal_Bucket* Terrain_Decal_Buckets(void* renderer)noexcept{return reinterpret_cast<Terrain_Decal_Bucket*>(static_cast<std::byte*>(renderer)+0x150);}
bool Decal_Buckets_Require_Quality(void* renderer)noexcept{for(auto* b=Terrain_Decal_Buckets(renderer),*end=b+14;b!=end;++b)if(b->Vertices>0)for(auto* p=b->Items.First;p!=b->Items.Last;++p)if(*p&&(*p)->Mode==12)return true;return false;}
void Fill_Terrain_Decal_Buckets(void* renderer,int wide,int indices,int quality){
 if(!renderer)throw std::invalid_argument("Missing decal bucket owner");auto* buckets=Terrain_Decal_Buckets(renderer);std::uint64_t vertices_needed=0,indices_needed=0;
 for(int i=0;i<14;++i){const auto& b=buckets[i];if(b.Items.First==b.Items.Last||b.Vertices<=0)continue;
  if(b.Indices<0||b.Vertices>65535||b.Indices>65535)throw std::invalid_argument("Invalid decal bucket counts");
  std::uint64_t vertices=0,ix=0;for(auto* p=b.Items.First;p!=b.Items.Last;++p){if(!*p)throw std::invalid_argument("Null selected decal");if(!Emits(**p,quality))continue;Validate(**p,true);vertices+=(*p)->Positions.size();ix+=(*p)->Triangles.size();}
  if(vertices!=unsigned(b.Vertices)||ix!=unsigned(b.Indices))throw std::invalid_argument("Decal selection/count mismatch");vertices_needed+=vertices;indices_needed+=ix;
 }
 if(!vertices_needed)return;auto* vp=Primitive_Vertex_Buffers_36();auto* ip=Primitive_Index_Buffers();
 if(!vp||!vp->Locked||vp->Current!=wide||vp->Cursor<0||vp->Cursor>vp->Count||vertices_needed>unsigned(vp->Count-vp->Cursor)||
    (indices_needed&&(!ip||!ip->Locked||ip->Current!=indices||ip->Cursor<0||ip->Cursor>ip->Count||indices_needed>unsigned(ip->Count-ip->Cursor))))throw std::invalid_argument("Decal geometry exceeds locked primitive ranges");
 struct Metadata{int V,VS,I,IS;bool Changed=false;} staged[14]{};
 for(int i=0;i<14;++i){auto& b=buckets[i];if(b.Items.First==b.Items.Last||b.Vertices<=0)continue;
  void* vertices=nullptr;void* raw_indices=nullptr;int vs=-1,is=0;Advance_Primitive_Vertex_36(b.Vertices,&vertices,&vs);if(b.Indices)Advance_Primitive_Indices(b.Indices,&raw_indices,&is);
  auto* output=static_cast<std::uint16_t*>(raw_indices);std::uint32_t base=0;for(auto* p=b.Items.First;p!=b.Items.Last;++p)Emit_Terrain_Decal(*p,&vertices,&output,&base,quality,true);
  staged[i]={wide,vs,b.Indices?indices:-1,is,true};
 }
 for(int i=0;i<14;++i)if(staged[i].Changed){auto& b=buckets[i];const auto& m=staged[i];b.Vertex_Buffer=m.V;b.Vertex_Start=m.VS;b.Index_Buffer=m.I;b.Index_Start=m.IS;}
}
}
