#include "terrain_layer_resources.hpp"
#include "terrain_geometry.hpp"
#include "device.hpp"
#include "texture.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class T>struct Release {void operator()(T* p)const noexcept{if(p)p->Release();}};
template<class T>using Com=std::unique_ptr<T,Release<T>>;
void Check(HRESULT result){if(FAILED(result))throw std::runtime_error("Terrain layer resource operation failed");}
}
void Build_Terrain_Layer(void* output,void* input,int tile_x,int tile_y,int layer){
 auto& out=*static_cast<Terrain_Layer_Pass*>(output);auto& terrain=*static_cast<Terrain_Query_Data*>(input);
 const auto rectangle=Terrain_Patch_Rectangle(terrain,tile_x,tile_y);
 if(!terrain.Cells||!terrain.Materials||layer < -1||layer>=64)throw std::invalid_argument("Invalid terrain layer source");
 std::array<std::uint16_t,31*31*6> indices{};std::array<std::uint16_t,32*32> mask{};
 std::array<bool,32*32> seen{};int index_count=0,vertex_count=0;
 auto material=[&](int x,int y){const auto value=terrain.Cells[std::size_t(rectangle[1]+y)*terrain.Width+rectangle[0]+x].Material;if(value>=64)throw std::invalid_argument("Invalid terrain material index");return value;};
 for(int y=0;y<31;++y)for(int x=0;x<31;++x){
  const unsigned corners[]={material(x,y),material(x+1,y),material(x,y+1),material(x+1,y+1)};
  bool include=false;unsigned minimum=65;
  for(auto value:corners){if(int(value)==layer||(layer==-1&&!terrain.Materials[value].Overlay))include=true;minimum=std::min(minimum,value);}
  if(!include)continue;
  const unsigned a=y*32+x,b=a+32;for(auto value:{a,a+1,b+1,a,b+1,b}){indices[index_count++]=static_cast<std::uint16_t>(value);if(!seen[value]){seen[value]=true;++vertex_count;}}
  if(layer!=-1&&(minimum==unsigned(layer)||terrain.Materials[layer].Cover==1))for(auto value:{a,a+1,b,b+1})mask[value]=0xffff;
 }
 if(layer!=-1)for(int y=0;y<32;++y)for(int x=0;x<32;++x)if(material(x,y)==layer)mask[y*32+x]=0xffff;
 detail::Upload_Terrain_Layer(out,indices.data(),index_count,layer==-1?nullptr:mask.data(),vertex_count);out.Layer=layer;
}
namespace detail {
void Upload_Terrain_Layer(Terrain_Layer_Pass& out,const std::uint16_t* indices,int index_count,const std::uint16_t* mask,int vertex_count){
 auto* device=Device();if(!device)throw std::runtime_error("Missing terrain layer device");
 IDirect3DIndexBuffer9* raw_indices=nullptr;Com<IDirect3DIndexBuffer9> pending_indices;
 if(index_count){
  const auto result=device->CreateIndexBuffer(index_count*2,0,D3DFMT_INDEX16,D3DPOOL_MANAGED,&raw_indices,nullptr);pending_indices.reset(raw_indices);Check(result);
  void* memory=nullptr;Check(pending_indices->Lock(0,index_count*2,&memory,0));std::memcpy(memory,indices,index_count*2);Check(pending_indices->Unlock());
 }
 Com<alD3dTexture2D> pending_mask;
 if(mask){
  IDirect3DTexture9* raw=nullptr;const auto result=Create_Empty_Texture(32,32,1,D3DFMT_A4R4G4B4,&raw);Com<IDirect3DTexture9> texture(raw);Check(result);
  D3DLOCKED_RECT lock{};Check(texture->LockRect(0,&lock,nullptr,0));
  for(int y=0;y<32;++y)std::memcpy(static_cast<std::byte*>(lock.pBits)+y*lock.Pitch,mask+y*32,64);
  Check(texture->UnlockRect(0));auto* wrapper=new alD3dTexture2D(texture.get());wrapper->AddRef();pending_mask.reset(wrapper);
 }
 if(out.Vertices)out.Vertices->Release();if(out.Texture)out.Texture->Release();
 out.Vertices=pending_indices.release();out.Texture=pending_mask.release();out.Triangle_Count=index_count/3;out.Vertex_Count=vertex_count;
}
}
}
REIMPL_REPLACE(0x1401b7f20,engine::graphics::Build_Terrain_Layer);
