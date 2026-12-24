#include "polygon_geometry.hpp"
#include "cull_queries.hpp"
#include "stream_drawing.hpp"
#include "primitive_buffers.hpp"
#include "primitive_drawing.hpp"
#include "draw_scope.hpp"
#include "render_statistics.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include <stdexcept>
namespace engine::graphics {
namespace {
struct Vertex {Polygon_Point Position;std::uint32_t Color;std::uint64_t Texture;};static_assert(sizeof(Vertex)==24);
std::uint32_t Color(std::uint8_t r,std::uint8_t g,std::uint8_t b){return 0xff000000u|(unsigned(r)<<16)|(unsigned(g)<<8)|b;}
void Finish(std::uint8_t mode){
 const auto unlocked=Unlock_Dynamic_Vertex_Buffer(Primitive_Vertex_24());if(FAILED(unlocked))throw std::runtime_error("Debug vertex unlock failed");
 leaf::Set_Texture_Cached_OV(0,nullptr);leaf::Cache_Sampler_State_MF(0,1,1);leaf::Cache_Sampler_State_MF(0,2,1);Statistics().Samples[Statistics().Index].Values[1]+=1;
 // This is opaque mode0; its behavior does not consult primitive quality.
 detail::Primitive_Draw_Scope scope(0,mode,0,0);if(FAILED(scope.Status))throw std::runtime_error("Debug line primitive mode failed");
 auto* indices=Primitive_Indices();if(indices->Pending>0){Unlock_Dynamic_Index_Buffer(indices);Draw_Indexed_Stream_Range(*Primitive_Vertex_24(),3,*indices,1);}else Draw_Vertex_Buffer(*Primitive_Vertex_24(),3,1,24);scope.Finish(S_OK);
}
Vertex* Lock(std::uint64_t count){if(count>0x7fffffffu)throw std::length_error("Debug line vertex count");std::uint64_t address;Lock_Stream_Vertices(static_cast<std::int32_t>(count),&address);if(!address)throw std::runtime_error("Debug line vertex lock failed");return reinterpret_cast<Vertex*>(address);}
}
void Draw_Polygon_Outlines(void* p,std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t mode){
 const auto& polygons=*static_cast<Polygon_List*>(p);for(auto* polygon=polygons.First;polygon!=polygons.Last;++polygon){const auto count=polygon->Points.size();if(!count)continue;if(count>0x7fffffffu/2)throw std::length_error("Debug polygon size");auto* out=Lock(count*2);for(std::uint64_t i=0;i<count;++i){out[i*2]={polygon->Points.First[i],Color(r,g,b),0};out[i*2+1]={polygon->Points.First[(i+1)%count],Color(r,g,b),0};}Finish(mode);}
}
void Draw_And_Clear_Cull_Boxes(void* p,std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t mode){
 auto& boxes=*static_cast<game_stl::Vector<const float*>*>(p);const auto count=boxes.size();if(count){if(count>0x7fffffffu/24)throw std::length_error("Debug box count");auto* out=Lock(count*24);constexpr unsigned order[]={0,1,1,3,3,2,2,0,0,4,4,5,5,1,4,6,6,2,3,7,7,5,7,6};for(std::uint64_t i=0;i<count;++i){const auto* box=boxes.First[i];Polygon_Point corners[8];for(unsigned x=0;x<2;++x)for(unsigned y=0;y<2;++y)for(unsigned z=0;z<2;++z)corners[x*4+y*2+z]={float(x?-1:1)*box[3]+box[0],float(y?-1:1)*box[4]+box[1],box[2]+float(z?-1:1)*box[5]};for(unsigned j=0;j<24;++j)out[i*24+j]={corners[order[j]],Color(r,g,b),0};}Finish(mode);}if(boxes.First)game_stl::Free_Storage(&boxes);
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x14019c220,engine::graphics::Draw_Polygon_Outlines);
REIMPL_REPLACE(0x1401b4120,engine::graphics::Draw_And_Clear_Cull_Boxes);
