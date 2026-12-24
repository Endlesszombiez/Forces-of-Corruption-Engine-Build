#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "terrain_water.hpp"
#include "device.hpp"
#include "game/model/vertex_types.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class T>struct Com_Release {void operator()(T* p)const noexcept{if(p)p->Release();}};
template<class T>using Com=std::unique_ptr<T,Com_Release<T>>;
constexpr int corner_x[]={0,1,0,1},corner_y[]={0,0,1,1};
struct Scratch {
 foundation::OwnedTrivialVector<std::int32_t> Mapping;
 foundation::OwnedTrivialVector<std::uint16_t> Indices;
};
Scratch& Storage(){static Scratch scratch;return scratch;}
template<class T>void Resize(foundation::OwnedTrivialVector<T>& v,std::size_t count){
 if(count>static_cast<std::size_t>(v.VectorMax))foundation::resize_trivial_vector(v.Storage(),static_cast<unsigned>(count),true,false);
 else v.ActiveCount=static_cast<int>(count);
}
enum class Water_Build_Result {Empty,Ready,Failed};
struct Water_Delete {void operator()(Terrain_Water_Pass* p)const noexcept{if(p){Clear_Terrain_Water_Pass(p);foundation::Deallocate_Sized(p,sizeof(*p));}}};
void Empty(Terrain_Water_Pass& p)noexcept{Clear_Terrain_Water_Pass(&p);p.Vertex_Count=p.Triangle_Count=0;p.Format=p.Stride=0;}
}
std::int32_t Draw_Terrain_Water_Pass(void* object){
 if(!object)return E_POINTER;const auto& mesh=*static_cast<Terrain_Water_Pass*>(object);
 auto* type=model::Get_Vertex_Type(static_cast<std::int32_t>(mesh.Format));
 if(!type||!mesh.Vertices||!mesh.Indices||!mesh.Vertex_Count||mesh.Vertex_Count<0||mesh.Triangle_Count<0||mesh.Stride!=type->Methods->Size(type))return E_INVALIDARG;
 auto status=leaf::Set_Cached_Indices_LY(mesh.Indices);if(FAILED(status))return status;
 status=leaf::Set_Stream_Source_MS(0,mesh.Vertices,0,mesh.Stride);if(FAILED(status))return status;
 status=leaf::Set_Global_FVF_RX(type->Methods->Format(type));if(FAILED(status))return status;
 return leaf::Draw_Indexed_Primitive_NA(D3DPT_TRIANGLELIST,0,0,mesh.Vertex_Count,0,mesh.Triangle_Count);
}
std::int32_t Draw_Terrain_Patch_Water(void* object){
 if(!object)return E_POINTER;auto* mesh=static_cast<Terrain_Patch*>(object)->Water;
 return mesh?Draw_Terrain_Water_Pass(mesh):S_OK;
}
void Clear_Terrain_Water_Vertex_Scratch()noexcept{Storage().Mapping.Clear();}
void Clear_Terrain_Water_Index_Scratch()noexcept{Storage().Indices.Clear();}
float Terrain_Water_Alpha(void* p,float depth)noexcept{
 const auto& terrain=*static_cast<Terrain_Query_Data*>(p);
 const float value=depth*terrain.Water_Alpha_Scale;
 const float scaled=value>=0?(value<1?value:1):0;
 const float alpha=(1-terrain.Water_Alpha_Floor)*scaled+terrain.Water_Alpha_Floor;
 return alpha>=0?(alpha<1?alpha:1):0;
}
static Water_Build_Result Build_Mesh(void* output,void* input){
 auto& mesh=*static_cast<Terrain_Water_Pass*>(output);auto& terrain=*static_cast<Terrain_Query_Data*>(input);
 const auto left=mesh.Rectangle[0],top=mesh.Rectangle[1],right=mesh.Rectangle[2],bottom=mesh.Rectangle[3];
 if(terrain.Width<=0||terrain.Height<=0||!terrain.Cells||!terrain.Materials||left<0||top<0||right<left||bottom<top||right>=terrain.Width||bottom>=terrain.Height||!std::isfinite(terrain.Spacing)||!std::isfinite(terrain.Inverse_Spacing)||!std::isfinite(terrain.Height_Scale))throw std::invalid_argument("Invalid terrain water rectangle or heightfield");
 const std::size_t columns=std::size_t(right-left)+1,rows=std::size_t(bottom-top)+1;
 if(columns*rows>65536)throw std::length_error("Terrain water mesh exceeds 16-bit indices");
 if(columns==1||rows==1){Empty(mesh);return Water_Build_Result::Empty;}
 // Reusable engine-owned scratch, serialized on the render thread, replaces
 // executable globals. Registered cleanup and normal C++ shutdown share it.
 auto& mapping=Storage().Mapping;auto& indices=Storage().Indices;
 Resize(mapping,columns*rows);Resize(indices,(columns-1)*(rows-1)*6);
 std::fill_n(mapping.Vector,columns*rows,-1);std::size_t index_count=0;
 for(int y=0;y<bottom-top;++y)for(int x=0;x<right-left;++x){
  bool include=false;
  for(int corner=0;corner<4;++corner){
   const auto& cell=terrain.Cells[std::size_t(top+y+corner_y[corner])*terrain.Width+left+x+corner_x[corner]];
   const float height=float(cell.Height)*terrain.Height_Scale;
   if(!(height>=mesh.Height)||terrain.Materials[cell.Material].Overlay){include=true;break;}
  }
  if(!include)continue;
  const auto a=std::size_t(y)*columns+x,b=a+columns;
  for(auto i:{a,a+1,b+1,a,b+1,b}){indices.Vector[index_count++]=static_cast<std::uint16_t>(i);mapping.Vector[i]=1;}
 }
 std::int32_t used=0;for(std::size_t i=0;i<columns*rows;++i)if(mapping.Vector[i]!=-1)mapping.Vector[i]=used++;
 if(!used){Empty(mesh);return Water_Build_Result::Empty;}
 for(std::size_t i=0;i<index_count;++i)indices.Vector[i]=static_cast<std::uint16_t>(mapping.Vector[indices.Vector[i]]);
 auto* device=Device();if(!device)return Water_Build_Result::Failed;
 if(FAILED(model::Initialize_Vertex_Types()))return Water_Build_Result::Failed;
 const auto format=model::Find_Vertex_Type("alD3dVertNC");auto* type=model::Get_Vertex_Type(format);
 if(!type||type->Methods->Size(type)!=sizeof(Terrain_Water_Vertex))throw std::logic_error("Invalid terrain water vertex format");
 IDirect3DIndexBuffer9* raw_indices=nullptr;
 const UINT index_bytes=static_cast<UINT>(index_count*sizeof(std::uint16_t));
 const auto index_status=device->CreateIndexBuffer(index_bytes,0,D3DFMT_INDEX16,D3DPOOL_MANAGED,&raw_indices,nullptr);
 Com<IDirect3DIndexBuffer9> pending_indices(raw_indices);if(FAILED(index_status)||!pending_indices)return Water_Build_Result::Failed;
 void* data=nullptr;if(FAILED(pending_indices->Lock(0,index_bytes,&data,0)))return Water_Build_Result::Failed;
 std::memcpy(data,indices.Vector,index_bytes);if(FAILED(pending_indices->Unlock()))return Water_Build_Result::Failed;
 IDirect3DVertexBuffer9* raw_vertices=nullptr;const UINT vertex_bytes=used*sizeof(Terrain_Water_Vertex);
 const auto vertex_status=device->CreateVertexBuffer(vertex_bytes,0,type->Methods->Format(type),D3DPOOL_MANAGED,&raw_vertices,nullptr);
 Com<IDirect3DVertexBuffer9> pending_vertices(raw_vertices);if(FAILED(vertex_status)||!pending_vertices)return Water_Build_Result::Failed;
 if(FAILED(pending_vertices->Lock(0,vertex_bytes,&data,0)))return Water_Build_Result::Failed;
 for(std::size_t y=0;y<rows;++y)for(std::size_t x=0;x<columns;++x){
  const auto index=mapping.Vector[y*columns+x];if(index==-1)continue;
  auto& vertex=static_cast<Terrain_Water_Vertex*>(data)[index];Terrain_Grid_Point(&terrain,left+static_cast<int>(x),top+static_cast<int>(y),vertex.Position);
  const float alpha=Terrain_Water_Alpha(&terrain,mesh.Height-vertex.Position[2]);
  vertex.Position[2]=mesh.Height;vertex.Normal[0]=vertex.Normal[1]=0;vertex.Normal[2]=1;vertex.Extra=0xffffffff;
  vertex.Color=(static_cast<std::uint32_t>(static_cast<std::int32_t>(alpha*255.0f))<<24)|0xffffff;
 }
 if(FAILED(pending_vertices->Unlock()))return Water_Build_Result::Failed;
 Clear_Terrain_Water_Pass(&mesh);mesh.Vertices=pending_vertices.release();mesh.Indices=pending_indices.release();
 mesh.Vertex_Count=used;mesh.Triangle_Count=static_cast<int>(index_count/3);mesh.Format=static_cast<std::uint32_t>(format);mesh.Stride=sizeof(Terrain_Water_Vertex);return Water_Build_Result::Ready;
}
bool Build_Terrain_Water_Mesh(void* output,void* input){return Build_Mesh(output,input)==Water_Build_Result::Ready;}
void Refresh_Terrain_Patch_Water(void* object){
 auto& patch=*static_cast<Terrain_Patch*>(object);auto* terrain=patch.Terrain;
 if(!terrain||terrain->Width<32||terrain->Height<32||patch.TileX<0||patch.TileY<0||patch.TileX>(terrain->Width-32)/31||patch.TileY>(terrain->Height-32)/31)throw std::invalid_argument("Invalid terrain water patch");
 auto clear=[&](){Water_Delete{}(patch.Water);patch.Water=nullptr;};
 // Preserve the original unordered comparison when deciding whether to rebuild.
 if(patch.Center[2]-patch.Extent[2]>=terrain->Water_Height){clear();return;}
 std::unique_ptr<Terrain_Water_Pass,Water_Delete> pending(static_cast<Terrain_Water_Pass*>(foundation::Allocate(sizeof(Terrain_Water_Pass))));
 Initialize_Terrain_Water_Pass(pending.get());auto& water=*pending;
 water.Rectangle[0]=patch.TileX*31;water.Rectangle[1]=patch.TileY*31;water.Rectangle[2]=water.Rectangle[0]+31;water.Rectangle[3]=water.Rectangle[1]+31;water.Height=terrain->Water_Height;
 const auto status=Build_Mesh(&water,terrain);
 if(status==Water_Build_Result::Failed)throw std::runtime_error("Terrain water buffer creation failed");
 clear();if(status==Water_Build_Result::Ready)patch.Water=pending.release();
}
}
REIMPL_REPLACE(0x1401b6f30,engine::graphics::Refresh_Terrain_Patch_Water);
REIMPL_REPLACE(0x1401bb220,engine::graphics::Build_Terrain_Water_Mesh);
REIMPL_REPLACE(0x140136ab0,engine::graphics::Terrain_Water_Alpha);
REIMPL_REPLACE(0x1407ebfd0,engine::graphics::Clear_Terrain_Water_Vertex_Scratch);
REIMPL_REPLACE(0x1407ebf60,engine::graphics::Clear_Terrain_Water_Index_Scratch);

REIMPL_REPLACE(0x1401bba40,engine::graphics::Draw_Terrain_Water_Pass);
REIMPL_REPLACE(0x1401b7380,engine::graphics::Draw_Terrain_Patch_Water);
