#include "terrain_renderer_patches.hpp"
#include "terrain_geometry.hpp"
#include "terrain_water.hpp"
#include "terrain_vector_lifetime.hpp"
#include "device.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
void Delete_Patches(foundation::OwnedTrivialVector<Terrain_Patch*>& patches)noexcept{
 for(int i=0;i<patches.Count();++i)if(auto* p=patches[i]){p->~Terrain_Patch();foundation::Deallocate_Sized(p,sizeof(*p));patches[i]=nullptr;}
 patches.Clear();
}
struct Pending {
 foundation::OwnedTrivialVector<Terrain_Patch*> Patches;IDirect3DIndexBuffer9* Indices=nullptr;
 ~Pending(){Delete_Patches(Patches);if(Indices)Indices->Release();}
};
void Check(HRESULT result){if(FAILED(result))throw std::runtime_error("Terrain shared patch index operation failed");}
void Build_Indices(Pending& pending){
 auto* device=Device();if(!device)throw std::runtime_error("Missing terrain patch-grid device");
 std::array<std::uint16_t,31*31*6> indices{};
 for(unsigned y=0;y<31;++y)for(unsigned x=0;x<31;++x){const unsigned a=y*32+x,b=a+32,offset=(y*31+x)*6;const unsigned cell[]={a,a+1,b+1,a,b+1,b};for(unsigned k=0;k<6;++k)indices[offset+k]=std::uint16_t(cell[k]);}
 Check(device->CreateIndexBuffer(sizeof indices,0,D3DFMT_INDEX16,D3DPOOL_MANAGED,&pending.Indices,nullptr));
 void* data=nullptr;Check(pending.Indices->Lock(0,sizeof indices,&data,0));std::memcpy(data,indices.data(),sizeof indices);Check(pending.Indices->Unlock());
}
}
void Update_Terrain_Renderer_Patch(void* object,std::int32_t x,std::int32_t y,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors){
 auto& renderer=*static_cast<Terrain_Renderer_Patches*>(object);
 if(x<0||y<0||x>=renderer.Columns||y>=renderer.Rows)throw std::out_of_range("Terrain renderer patch coordinates");
 const auto index=std::int64_t(y)*renderer.Columns+x;
 if(index>=renderer.Patches.Count()||!renderer.Patches[int(index)])throw std::invalid_argument("Missing terrain renderer patch");
 auto* patch=renderer.Patches[int(index)];
 Rebuild_Terrain_Patch(patch,renderer.Terrain,x,y,geometry,layers,colors);
 Update_Terrain_Patch_Heights(patch,renderer.Tree);
}
void Update_Terrain_Renderer_Region(void* object,std::int32_t x0,std::int32_t y0,std::int32_t x1,std::int32_t y1,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors){
 auto& renderer=*static_cast<Terrain_Renderer_Patches*>(object);
 if(renderer.Columns<=0||renderer.Rows<=0)return;
 auto clamp=[](std::int64_t n,int maximum){return int(std::clamp(n,std::int64_t(0),std::int64_t(maximum)));};
 const auto firstX=clamp(x0/31,renderer.Columns-1),firstY=clamp(y0/31,renderer.Rows-1);
 // Widen before adding: extreme bounds clamp to the final patch without wrap.
 const auto lastX=clamp((std::int64_t(x1)+1)/31,renderer.Columns-1),lastY=clamp((std::int64_t(y1)+1)/31,renderer.Rows-1);
 for(int y=firstY;y<=lastY;++y)for(int x=firstX;x<=lastX;++x)Update_Terrain_Renderer_Patch(object,x,y,geometry,layers,colors);
}
void Update_All_Terrain_Renderer_Patches(void* object,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors){
 auto& renderer=*static_cast<Terrain_Renderer_Patches*>(object);
 for(int y=0;y<renderer.Rows;++y)for(int x=0;x<renderer.Columns;++x)Update_Terrain_Renderer_Patch(object,x,y,geometry,layers,colors);
}
void Refresh_Terrain_Renderer_Water(void* object){
 auto& renderer=*static_cast<Terrain_Renderer_Patches*>(object);
 for(int y=0;y<renderer.Rows;++y)for(int x=0;x<renderer.Columns;++x)Refresh_Terrain_Patch_Water(renderer.Patches[y*renderer.Columns+x]);
}
void Clear_Terrain_Renderer_Patches(void* object)noexcept{
 auto& renderer=*static_cast<Terrain_Renderer_Patches*>(object);Delete_Patches(renderer.Patches);
 if(renderer.Indices){renderer.Indices->Release();renderer.Indices=nullptr;}
}
void Build_Terrain_Renderer_Patches(void* object){
 auto& renderer=*static_cast<Terrain_Renderer_Patches*>(object);
 if(!renderer.Terrain||renderer.Terrain->Width<1||renderer.Terrain->Height<1)throw std::invalid_argument("Invalid terrain patch-grid dimensions");
 const int columns=(renderer.Terrain->Width-1)/31,rows=(renderer.Terrain->Height-1)/31;
 const auto count=std::int64_t(columns)*rows;
 if(count>(std::numeric_limits<int>::max)()/2)throw std::length_error("Terrain patch-grid capacity exceeded");
 if(count&&(!renderer.Tree||!renderer.Tree->Root||!renderer.Tree->Count))throw std::invalid_argument("Missing terrain patch-grid tree");
 Pending pending;pending.Patches.IsAllocated=renderer.Patches.IsAllocated;Build_Indices(pending);
 foundation::resize_trivial_vector(pending.Patches.Storage(),std::uint32_t(count),true,false);
 for(int i=0;i<count;++i)pending.Patches[i]=nullptr;
 for(int y=0;y<rows;++y)for(int x=0;x<columns;++x){
  auto* patch=new(foundation::Allocate(sizeof(Terrain_Patch)))Terrain_Patch(renderer.Terrain,object);
  pending.Patches[y*columns+x]=patch;Rebuild_Terrain_Patch(patch,renderer.Terrain,x,y,1,1,1);Update_Terrain_Patch_Heights(patch,renderer.Tree);
 }
 // Publishing cannot fail. Keep the existing vector's allocation flag and
 // install its native compatibility table even when replacing an image-backed view.
 Clear_Terrain_Renderer_Patches(object);Destroy_Terrain_Renderer_Patch_Vector(&renderer.Patches);
 renderer.Patches.Vector=pending.Patches.Vector;renderer.Patches.ActiveCount=pending.Patches.ActiveCount;renderer.Patches.VectorMax=pending.Patches.VectorMax;
 pending.Patches.Vector=nullptr;pending.Patches.ActiveCount=0;pending.Patches.VectorMax=0;
 renderer.Indices=pending.Indices;pending.Indices=nullptr;renderer.Columns=columns;renderer.Rows=rows;renderer.Vertex_Format=0x782;
}
}
