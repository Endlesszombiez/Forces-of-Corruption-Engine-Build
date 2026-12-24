#include "terrain_geometry.hpp"
#include "terrain_layer_resources.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>
namespace engine::graphics {
void Build_Terrain_Blend(void* output,void* input,int tile_x,int tile_y,int first,int second){
 auto& out=*static_cast<Terrain_Layer_Pass*>(output);auto& terrain=*static_cast<Terrain_Query_Data*>(input);
 const auto rectangle=Terrain_Patch_Rectangle(terrain,tile_x,tile_y);
 if(!terrain.Cells||!terrain.Materials||first<0||first>=64||second < -1||second>=64)throw std::invalid_argument("Invalid terrain blend source");
 std::array<std::uint16_t,31*31*6> indices{};std::array<std::uint16_t,32*32> mask{};
 std::array<bool,32*32> seen{};int index_count=0,vertex_count=0;
 auto material=[&](int x,int y){const auto value=terrain.Cells[std::size_t(rectangle[1]+y)*terrain.Width+rectangle[0]+x].Material;if(value>=64)throw std::invalid_argument("Invalid terrain blend material");return value;};
 for(int y=0;y<31;++y)for(int x=0;x<31;++x){
  const unsigned corners[]={material(x,y),material(x+1,y),material(x,y+1),material(x+1,y+1)};
  bool include=false;unsigned minimum=65;for(auto value:corners){if(int(value)==first||int(value)==second)include=true;minimum=std::min(minimum,value);}
  if(!include)continue;
  const unsigned a=y*32+x,b=a+32;for(auto value:{a,a+1,b+1,a,b+1,b}){indices[index_count++]=static_cast<std::uint16_t>(value);if(!seen[value]){seen[value]=true;++vertex_count;}}
  // Red is an assignment in the original, not an OR. A later selected cell
  // can erase green written by an earlier cell at a shared grid vertex.
  if(minimum==unsigned(first)||terrain.Materials[first].Cover==1)for(auto value:{a,a+1,b,b+1})mask[value]=0xf00;
  if(second!=-1&&(minimum==unsigned(second)||terrain.Materials[second].Cover==1))for(auto value:{a,a+1,b,b+1})mask[value]|=0xf0;
 }
 for(int y=0;y<32;++y)for(int x=0;x<32;++x){
  const auto type=material(x,y);auto& value=mask[y*32+x];if(type==first)value|=0xf00;if(type==second)value|=0xf0;
  if((value&0xf00)&&!(value&0xf0))value|=0xf;
  if(!(value&0xf00)&&!(value&0xf0))value|=0xf000;
 }
 detail::Upload_Terrain_Layer(out,indices.data(),index_count,mask.data(),vertex_count);
 out.Layer=first;out.Second_Layer=second==-1?0:second;
}
}
REIMPL_REPLACE(0x1401b8a30,engine::graphics::Build_Terrain_Blend);
