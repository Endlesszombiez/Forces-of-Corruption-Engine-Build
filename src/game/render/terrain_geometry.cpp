#include "terrain_geometry.hpp"
#include "terrain_normals.hpp"
#include "terrain_water.hpp"
#include "device.hpp"
#include "game/foundation/matrix2.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <utility>
namespace engine::graphics {
namespace {
struct Layer_Delete {void operator()(Terrain_Layer_Pass* p)const noexcept{if(p)Destroy_Terrain_Layer_Pass(p);}};
using Layer=std::unique_ptr<Terrain_Layer_Pass,Layer_Delete>;
Layer New_Layer(){return Layer(new(foundation::Allocate(sizeof(Terrain_Layer_Pass)))Terrain_Layer_Pass{});}
void Check(HRESULT status){if(FAILED(status))throw std::runtime_error("Terrain patch buffer operation failed");}
IUnknown* Upload(const std::array<Terrain_Patch_Vertex,1024>& vertices){
 auto* device=Device();if(!device)throw std::runtime_error("Missing terrain patch device");
 IDirect3DVertexBuffer9* buffer=nullptr;const auto status=device->CreateVertexBuffer(sizeof(vertices),0,0x152,D3DPOOL_MANAGED,&buffer,nullptr);
 struct Release {void operator()(IDirect3DVertexBuffer9* p)const noexcept{if(p)p->Release();}};std::unique_ptr<IDirect3DVertexBuffer9,Release> pending(buffer);Check(status);
 void* memory=nullptr;Check(buffer->Lock(0,sizeof(vertices),&memory,0));std::memcpy(memory,vertices.data(),sizeof vertices);Check(buffer->Unlock());return pending.release();
}
void Affine(float low,float high,float& scale,float& bias){float input[]={low,1,high,1},inverse[4];foundation::Invert_Matrix2(input,inverse);scale=inverse[1]*.984375f+inverse[0]*.015625f;bias=inverse[3]*.984375f+inverse[2]*.015625f;}
template<class T>void Swap(foundation::OwnedTrivialVector<T>& a,foundation::OwnedTrivialVector<T>& b)noexcept{
 std::swap(a.Vector,b.Vector);std::swap(a.ActiveCount,b.ActiveCount);const int maximum=a.VectorMax,allocated=a.IsAllocated;a.VectorMax=b.VectorMax;a.IsAllocated=b.IsAllocated;b.VectorMax=maximum;b.IsAllocated=allocated;
}
}
std::array<std::int32_t,4> Terrain_Patch_Rectangle(const Terrain_Query_Data& terrain,int x,int y){
 if(terrain.Width<32||terrain.Height<32||x<0||y<0||x>(terrain.Width-32)/31||y>(terrain.Height-32)/31)throw std::invalid_argument("Invalid terrain patch rectangle");return {x*31,y*31,x*31+31,y*31+31};
}
std::uint32_t Terrain_Stored_Color(void* input,int x,int y){
 const auto& terrain=*static_cast<Terrain_Query_Data*>(input);if(!terrain.Has_Colors)return 0xffffffffu;
 const auto index=std::bit_cast<std::int32_t>(std::uint32_t(y)*std::uint32_t(terrain.Width)+std::uint32_t(x));return terrain.Colors[static_cast<std::int64_t>(index)];
}
void Rebuild_Terrain_Patch(void* output,void* unused,int tile_x,int tile_y,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors){
 (void)unused;auto& patch=*static_cast<Terrain_Patch*>(output);if(!patch.Terrain)throw std::invalid_argument("Missing terrain patch source");
 auto& terrain=*patch.Terrain;const auto rectangle=Terrain_Patch_Rectangle(terrain,tile_x,tile_y);
 patch.Geometry_Dirty|=geometry;patch.Layers_Dirty|=layers;
 const bool rebuild_geometry=patch.Geometry_Dirty!=0,rebuild_layers=patch.Layers_Dirty!=0,rebuild_colors=geometry||colors;
 Terrain_Patch pending(&terrain,patch.Owner);pending.TileX=tile_x;pending.TileY=tile_y;pending.OriginX=rectangle[0];pending.OriginY=rectangle[1];
 std::array<bool,64> used{};
 if(rebuild_layers){
  if(!terrain.Cells||!terrain.Materials)throw std::invalid_argument("Missing terrain patch materials");
  for(int y=rectangle[1];y<=rectangle[3];++y)for(int x=rectangle[0];x<=rectangle[2];++x){const auto material=terrain.Cells[std::size_t(y)*terrain.Width+x].Material;if(material>=64)throw std::invalid_argument("Invalid terrain material index");if(!terrain.Materials[material].Overlay)used[material]=true;}
 }

 if(rebuild_geometry||rebuild_colors){
  auto* normals=Terrain_Normal_Indices(&terrain);
  if(!terrain.Cells||!std::isfinite(terrain.Spacing)||terrain.Spacing<=0||!std::isfinite(terrain.Inverse_Spacing)||!std::isfinite(terrain.Height_Scale)||!normals->Vector||normals->ActiveCount<0||std::uint64_t(terrain.Width)*terrain.Height>std::uint64_t(normals->ActiveCount)||(rebuild_colors&&terrain.Has_Colors&&!terrain.Colors))throw std::invalid_argument("Invalid terrain patch vertex source");
  std::array<Terrain_Patch_Vertex,1024> vertices;float low[]={1e18f,1e18f,1e18f},high[]={-1e18f,-1e18f,-1e18f};
  for(int y=0;y<32;++y)for(int x=0;x<32;++x){
   auto& v=vertices[y*32+x];const int gx=rectangle[0]+x,gy=rectangle[1]+y;
   Terrain_Grid_Point(&terrain,gx,gy,v.Position);Direction_Vector normal;Terrain_Palette_Normal(&terrain,gx,gy,&normal);std::memcpy(v.Normal,&normal,sizeof v.Normal);
   for(int k=0;k<3;++k){if(!std::isfinite(v.Position[k]))throw std::invalid_argument("Nonfinite terrain patch vertex");low[k]=low[k]<v.Position[k]?low[k]:v.Position[k];high[k]=high[k]>v.Position[k]?high[k]:v.Position[k];}
   v.U=v.Position[0];v.V=v.Position[1];const auto alpha=terrain.Cells[std::size_t(gy)*terrain.Width+gx].Flags;v.Color=terrain.Has_Alpha?(0xff000000u|(std::uint32_t(alpha)*0x010101u)):0xffffffffu;
  }
  if(rebuild_geometry){pending.Vertices=Upload(vertices);for(int k=0;k<3;++k){pending.Center[k]=(high[k]+low[k])*.5f;pending.Extent[k]=std::fabs(high[k]-low[k])*.5f;}Affine(low[0],high[0],pending.MaxV,pending.MinV);Affine(low[1],high[1],pending.MaxU,pending.MinU);}
  if(rebuild_colors){for(int y=0;y<32;++y)for(int x=0;x<32;++x)vertices[y*32+x].Color=Terrain_Stored_Color(&terrain,rectangle[0]+x,rectangle[1]+y);pending.Colors=Upload(vertices);}
  if(rebuild_geometry)Refresh_Terrain_Patch_Water(&pending);
 }
 if(rebuild_layers){
  pending.Passes.IsAllocated=patch.Passes.IsAllocated;
  for(int i=0;i<64;++i)if(used[i]){auto pass=New_Layer();Build_Terrain_Layer(pass.get(),&terrain,tile_x,tile_y,i);pending.Passes.Append(pass.get());pass.release();}
  auto base=New_Layer();Build_Terrain_Layer(base.get(),&terrain,tile_x,tile_y,-1);if(base->Triangle_Count!=31*31*2)pending.Base=base.release();
 }
 // All potentially failing work precedes publication. The pending patch then
 // destroys the replaced resources using the production patch destructor.
 patch.TileX=tile_x;patch.TileY=tile_y;patch.OriginX=rectangle[0];patch.OriginY=rectangle[1];patch.Vertex_Count=1024;
 if(rebuild_geometry){std::swap(patch.Vertices,pending.Vertices);std::swap(patch.Water,pending.Water);for(int k=0;k<3;++k){patch.Center[k]=pending.Center[k];patch.Extent[k]=pending.Extent[k];}patch.MinU=pending.MinU;patch.MinV=pending.MinV;patch.MaxU=pending.MaxU;patch.MaxV=pending.MaxV;}
 if(rebuild_colors)std::swap(patch.Colors,pending.Colors);
 if(rebuild_geometry||rebuild_colors){patch.Stride=36;patch.Format=0x152;}
 if(rebuild_layers){Swap(patch.Passes,pending.Passes);std::swap(patch.Base,pending.Base);}
 patch.Geometry_Dirty=patch.Layers_Dirty=0;
}
}
REIMPL_REPLACE(0x1401360f0,engine::graphics::Terrain_Stored_Color);
REIMPL_REPLACE(0x1401b62a0,engine::graphics::Rebuild_Terrain_Patch);
