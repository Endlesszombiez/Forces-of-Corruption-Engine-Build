#include "terrain_renderer_resources.hpp"
#include "device.hpp"
#include "terrain_renderer_patches.hpp"
#include "terrain_visibility.hpp"
#include "terrain_vector_lifetime.hpp"
#include "render_target.hpp"
#include "effect_globals.hpp"
#include "effect_records.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/foundation/memory.hpp"
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class T>struct Release {void operator()(T* p)const noexcept{if(p)p->Release();}};
template<class T>using Ref=std::unique_ptr<T,Release<T>>;
void Check(HRESULT status){if(FAILED(status))throw std::runtime_error("Terrain renderer resource operation failed");}
constexpr const char* Names[]={"TerrainRenderBump","TerrainRenderBumpDual","TerrainPassability","TerrainWater","TerrainLava","TerrainIce","TerrainFogOfWar","TerrainRenderBaked"};
std::array<alD3dEffect**,8> Slots(Terrain_Renderer_Effects& s){return {&s.Bump,&s.Dual,&s.Passability,&s.Water,&s.Lava,&s.Ice,&s.Fog,&s.Baked};}
void Replace(alD3dEffect*& old,alD3dEffect* next){if(old==next)return;if(next)next->AddRef();auto* previous=old;old=next;if(previous)previous->Release();}
}
std::uint32_t Initialize_Terrain_Renderer_Tree(void* object){
 auto& renderer=*static_cast<Terrain_Renderer_Tree*>(object);
 if(!renderer.Terrain)throw std::invalid_argument("Missing terrain tree source");
 auto* tree=static_cast<Terrain_Query_Tree*>(foundation::Allocate(sizeof(Terrain_Query_Tree)));Initialize_Terrain_Tree(tree);
 try{Build_Terrain_Tree(tree,31,31,renderer.Terrain->Spacing);}catch(...){Destroy_Terrain_Tree_Root(tree);foundation::Deallocate_Sized(tree,sizeof(*tree));throw;}
 auto* old=renderer.Tree;renderer.Tree=tree;if(old){Destroy_Terrain_Tree_Root(old);foundation::Deallocate_Sized(old,sizeof(*old));}return tree->Count;
}
const char* Terrain_Shader_Name(unsigned index){if(index>=std::size(Names))throw std::out_of_range("Terrain shader index");return Names[index];}
void Build_Terrain_Renderer_Grid(void* object){
 auto& grid=*static_cast<Terrain_Renderer_Grid*>(object);
 if(!grid.Terrain||!std::isfinite(grid.Terrain->Spacing)||grid.Terrain->Spacing<=0||!std::isfinite(grid.Terrain->Spacing*31.f))throw std::invalid_argument("Invalid terrain grid spacing");
 auto* device=Device();if(!device)throw std::runtime_error("Missing terrain grid device");
 std::array<std::uint16_t,16*16*6> indices{};std::array<Terrain_Patch_Vertex,17*17> vertices{};unsigned cursor=0;
 for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){const unsigned a=y*17+x,b=a+17;for(auto value:{a,a+1,b+1,a,b+1,b})indices[cursor++]=std::uint16_t(value);}
 float step=grid.Terrain->Spacing*31.f;step*=.0625f;
 for(unsigned y=0;y<17;++y)for(unsigned x=0;x<17;++x){auto& v=vertices[y*17+x];v.Position[0]=v.U=float(x)*step;v.Position[1]=v.V=float(y)*step;v.Normal[2]=1;v.Color=0xffffffff;}
 IDirect3DIndexBuffer9* raw_indices=nullptr;auto status=device->CreateIndexBuffer(sizeof indices,0,D3DFMT_INDEX16,D3DPOOL_MANAGED,&raw_indices,nullptr);Ref<IDirect3DIndexBuffer9> ib(raw_indices);Check(status);
 void* data=nullptr;Check(ib->Lock(0,sizeof indices,&data,0));std::memcpy(data,indices.data(),sizeof indices);Check(ib->Unlock());
 IDirect3DVertexBuffer9* raw_vertices=nullptr;status=device->CreateVertexBuffer(sizeof vertices,0,0x152,D3DPOOL_MANAGED,&raw_vertices,nullptr);Ref<IDirect3DVertexBuffer9> vb(raw_vertices);Check(status);
 Check(vb->Lock(0,sizeof vertices,&data,0));std::memcpy(data,vertices.data(),sizeof vertices);Check(vb->Unlock());
 if(grid.Indices)grid.Indices->Release();if(grid.Vertices)grid.Vertices->Release();
 grid.Indices=ib.release();grid.Vertices=vb.release();grid.Triangle_Count=512;grid.Vertex_Count=289;grid.Format=0x152;grid.Stride=36;
}
void Refresh_Terrain_Renderer_Effects(void* object,int water_level){
 auto& s=*static_cast<Terrain_Renderer_Effects*>(object);
 auto parameter=[](alD3dEffect* effect,const char* name){return Find_Effect_Texture_Index(effect,name);};
 if(s.Bump&&s.Bump_Generation!=s.Bump->Generation()){s.Diffuse=parameter(s.Bump,"diffuseTexture");s.Blend=parameter(s.Bump,"blendTexture");s.Normal=parameter(s.Bump,"normalTexture");s.Bump_Generation=s.Bump->Generation();}
 if(s.Water&&s.Water_Generation!=s.Water->Generation()){s.Bump0=parameter(s.Water,"Bump0Texture");s.Bump1=parameter(s.Water,"Bump1Texture");s.Reflection=parameter(s.Water,"ReflectionTexture");s.Refraction=parameter(s.Water,"RefractionTexture");s.Base=parameter(s.Water,"BaseTexture");s.Water_Generation=s.Water->Generation();}
 if(water_level==1){
  // TerrainClass owns its source water texture at+208; the renderer owns one
  // reference to the converted copy, identified by the source date at+40.
  auto* water=s.Terrain?s.Terrain->Water_Texture:nullptr;
  if(!water){if(s.Water_Copy)s.Water_Copy->Release();s.Water_Copy=nullptr;}
  else if(s.Water_Identity!=water->Date||!s.Water_Copy){
   auto* allocation=foundation::Allocate(sizeof(alD3dTexture2D));
   std::unique_ptr<alD3dTexture2D> copy(static_cast<alD3dTexture2D*>(leaf::Copy_D3d_Texture_PO(allocation,water,D3DFMT_V8U8,-1,-1)));
   if(!copy->Resource)throw std::runtime_error("Terrain water conversion failed");
   copy->AddRef();auto* old=s.Water_Copy;s.Water_Copy=copy.release();s.Water_Identity=water->Date;if(old)old->Release();
  }
 }
 if(s.Lava&&s.Lava_Generation!=s.Lava->Generation()){s.Lava_Base=parameter(s.Lava,"BaseTexture");s.Lava_Crust=parameter(s.Lava,"CrustTexture");s.Lava_Bump=parameter(s.Lava,"CrustBumpTexture");s.Lava_Generation=s.Lava->Generation();}
 if(s.Ice&&s.Ice_Generation!=s.Ice->Generation()){s.Ice_Base=parameter(s.Ice,"IceTexture");s.Ice_Reflection=parameter(s.Ice,"ReflectionTexture");s.Ice_Bump=parameter(s.Ice,"BumpTexture");s.Ice_Generation=s.Ice->Generation();}
 if(s.Fog&&s.Fog_Generation!=s.Fog->Generation())s.Fog_Generation=s.Fog->Generation();
}
void Refresh_Terrain_Renderer_Shaders(void* object,const Effect_Load_Options& options,bool may_load){
 auto& s=*static_cast<Terrain_Renderer_Effects*>(object);std::array<Ref<alD3dEffect>,8> pending;
 for(unsigned i=0;i<pending.size();++i){auto* shader=Find_Engine_Effect(Names[i],options,may_load);if(shader)shader->AddRef();pending[i].reset(shader);}
 const auto slots=Slots(s);for(unsigned i=0;i<slots.size();++i)Replace(*slots[i],pending[i].get());
 Refresh_Terrain_Renderer_Effects(object,options.Water_Level);
}
void Clear_Terrain_Renderer_Effects(void* object)noexcept{auto& s=*static_cast<Terrain_Renderer_Effects*>(object);for(auto** slot:Slots(s))Replace(*slot,nullptr);if(s.Water_Copy)s.Water_Copy->Release();s.Water_Copy=nullptr;}
void Destroy_Terrain_Renderer(void* object)noexcept{
 // The fourteen batch vectors borrow their elements. Tree and patches own their
 // geometry; COM buffers and effect/target wrappers own one reference per slot.
 auto& patches=*static_cast<Terrain_Renderer_Patches*>(object);
 Clear_Terrain_Visibility(object);
 Clear_Terrain_Renderer_Patches(object);
 Clear_Terrain_Renderer_Effects(object);
 auto& grid=*static_cast<Terrain_Renderer_Grid*>(object);
 if(grid.Indices){grid.Indices->Release();grid.Indices=nullptr;}
 if(grid.Vertices){grid.Vertices->Release();grid.Vertices=nullptr;}
 auto& tree=*static_cast<Terrain_Renderer_Tree*>(object);
 if(tree.Tree){Destroy_Terrain_Tree_Root(tree.Tree);foundation::Deallocate_Sized(tree.Tree,sizeof(*tree.Tree));tree.Tree=nullptr;}
 struct Tail {alD3dRenderTarget* Target;alD3dDepthBuffer* Depth;};
 auto& tail=*reinterpret_cast<Tail*>(static_cast<std::byte*>(object)+0x3f8);
 if(tail.Target){tail.Target->Release();tail.Target=nullptr;}
 if(tail.Depth){tail.Depth->Release();tail.Depth=nullptr;}
 for(int i=13;i>=0;--i){
  auto& batch=*reinterpret_cast<game_stl::Vector<void*>*>(static_cast<std::byte*>(object)+0x150+i*0x30);
  if(batch.First)game_stl::Free_Storage(&batch);else batch={};
 }
 Destroy_Terrain_Renderer_Patch_Vector(&patches.Patches);
 patches.Columns=patches.Rows=0;
 patches.VTable=nullptr;
}
void* Delete_Terrain_Renderer(void* object,std::uint32_t flags)noexcept{
 Destroy_Terrain_Renderer(object);
 if(flags&1)foundation::Deallocate_Sized(object,0x418);
 return object;
}
}
REIMPL_REPLACE(0x140190520,engine::graphics::Build_Terrain_Renderer_Grid);

REIMPL_REPLACE(0x1401904c0,engine::graphics::Initialize_Terrain_Renderer_Tree);
