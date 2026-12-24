#include "terrain_header.hpp"
#include "terrain_source.hpp"
#include "terrain_source_grid.hpp"
#include "texture.hpp"
#include "texture_cache.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <cstring>
#include <string>
#include <utility>
namespace engine::graphics {
namespace {
struct Text {
 game_stl::String Value;
 Text(){game_stl::Construct_Empty(&Value);}
 ~Text(){game_stl::Tidy(&Value);}
 void Assign(const char* data,std::size_t size){
  Text pending;
  if(size<16){std::memcpy(pending.Value.Buffer,data,size);pending.Value.Buffer[size]=0;pending.Value.Size=size;}
  else{auto* p=static_cast<char*>(game_stl::Allocate_Bytes(size+1));std::memcpy(p,data,size);p[size]=0;pending.Value.Pointer=p;pending.Value.Size=pending.Value.Capacity=size;}
  std::swap(Value,pending.Value);
 }
};
struct Properties {
 float Distance,Detail[2];std::uint32_t Flags114;std::uint8_t Alpha;
 std::uint32_t Water_Height,Water_Kind;float Water_Parameters[4],Water_Colors[3],Water_Distance;std::uint32_t Value2dc;
 explicit Properties(const Terrain_Source& s):Distance(s.Distance),Detail{s.Detail,s.Detail2},Flags114(s.Flags114),Alpha(s.Flag124),Water_Height(s.Water_Height),Water_Kind(s.Water_Enabled),Water_Distance(s.Water_Distance){std::memcpy(Water_Parameters,s.Water_Parameters,16);std::memcpy(Water_Colors,s.Water_Colors,12);std::memcpy(&Value2dc,&s.Unused2DC,4);}
 void Publish(Terrain_Source& s)const noexcept{s.Distance=Distance;s.Detail=Detail[0];s.Detail2=Detail[1];s.Flags114=Flags114;s.Flag124=Alpha;s.Water_Height=Water_Height;s.Water_Enabled=Water_Kind;std::memcpy(s.Water_Parameters,Water_Parameters,16);std::memcpy(s.Water_Colors,Water_Colors,12);s.Water_Distance=Water_Distance;std::memcpy(&s.Unused2DC,&Value2dc,4);}
};
bool End(const ChunkReaderClass& r){return r.Counters[r.Depth-1]==int(r.Headers[r.Depth-1].Size&0x7fffffffu);}
template<class T>void Release(T*& p){if(p){p->Release();p=nullptr;}}
void Empty(game_stl::String& s)noexcept{s.Size=0;const_cast<char*>(s.c_str())[0]=0;}
}
bool Load_Terrain_Header(Terrain_Source& source,ChunkReaderClass& reader,Terrain_Load_Counts& counts,Terrain_Header_Dimensions& dimensions){
 if(reader.Depth<=0||reader.Depth>256||reader.Micro_Active||reader.Cur_Chunk_Id()!=0||reader.Counters[reader.Depth-1]!=0)return false;
 Properties pending(source);Text names[4];names[0].Assign(source.Name.c_str(),std::size_t(source.Name.Size));for(int i=0;i<3;++i)names[i+1].Assign(source.Water_Names[i].c_str(),std::size_t(source.Water_Names[i].Size));
 auto next_counts=counts;Terrain_Header_Dimensions next_dimensions;bool width=false,height=false;
 while(!End(reader)){
  if(!reader.Open_Micro_Chunk())return false;void* destination=nullptr;int bytes=4;
  const auto id=reader.Cur_Micro_Chunk_Id();
  switch(id){
  case 0:destination=&next_dimensions.Width;width=true;break;case 1:destination=&next_dimensions.Height;height=true;break;
  case 4:destination=&next_counts.Cells;break;case 5:destination=&next_counts.Materials;break;
  case 15:destination=&pending.Distance;break;
  case 16:{std::uint32_t triple[3];if(!reader.Read(triple,12,nullptr))return false;std::memcpy(pending.Detail,triple,8);pending.Flags114=triple[2];break;}
  case 14:case 29:case 30:case 31:{std::string text;if(!reader.Read_String(&text,nullptr))return false;names[id==14?0:id-28].Assign(text.data(),text.size());break;}
  case 17:destination=&pending.Alpha;bytes=1;break;
  case 21:destination=&pending.Water_Height;break;case 22:destination=&pending.Water_Kind;break;
  case 23:destination=&pending.Water_Parameters[0];break;case 32:destination=&pending.Water_Parameters[1];break;
  case 24:destination=&pending.Water_Parameters[2];break;case 25:destination=&pending.Water_Parameters[3];break;
  case 26:destination=pending.Water_Colors;bytes=12;break;
  case 33:destination=&pending.Water_Distance;break;case 34:destination=&pending.Value2dc;break;
  default:break;
  }
  if(destination&&!reader.Read(destination,bytes,nullptr))return false;
  if(!reader.Close_Micro_Chunk())return false;
 }
 if(!width||!height||next_dimensions.Width<1||next_dimensions.Height<1||std::int64_t(next_dimensions.Width)*next_dimensions.Height>INT32_MAX||Terrain_Grid_Dimension(next_dimensions.Width-2)!=next_dimensions.Width||Terrain_Grid_Dimension(next_dimensions.Height-2)!=next_dimensions.Height||next_counts.Cells<0||next_counts.Materials<0)return false;
 pending.Publish(source);std::swap(source.Name,names[0].Value);for(int i=0;i<3;++i)std::swap(source.Water_Names[i],names[i+1].Value);
 counts=next_counts;dimensions=next_dimensions;return true;
}
void Reset_Terrain_Load_Textures(Terrain_Source& source){Empty(source.Name);Release(source.Texture);for(int i=0;i<3;++i){Empty(source.Water_Names[i]);Release(source.Water_Textures[i]);}}
void Resolve_Terrain_Load_Textures(Terrain_Source& source,Texture_Cache& cache){
 struct References {alD3dTexture* Values[4]{};~References(){for(auto*& p:Values)Release(p);}void Set(int i,alD3dTexture* p){if(p)p->AddRef();Values[i]=p;}} pending;
 if(source.Name.Size)pending.Set(0,cache.Find_Load(source.Name.c_str(),true,true,0));
 for(int i=0;i<3;++i)pending.Set(i+1,cache.Find_Load(source.Water_Names[i].Size?source.Water_Names[i].c_str():"w_generic_white.tga",true,true,0));
 auto* old=source.Texture;source.Texture=pending.Values[0];pending.Values[0]=static_cast<alD3dTexture*>(old);
 for(int i=0;i<3;++i)std::swap(source.Water_Textures[i],pending.Values[i+1]);
 if(source.Water_Distance!=0&&source.Water_Distance==source.Water_Distance)source.Water_Speed=1/source.Water_Distance;
}
}
