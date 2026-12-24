#include "game/render/transform_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/render_features.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/mesh_render.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include <system_error>
#include "camera_geometry.hpp"
#include "terrain_renderer_patches.hpp"
#include "game/foundation/array_storage.hpp"
#include <bit>
#include "terrain_shadow_resources.hpp"
#include "terrain_shadow.hpp"
#include "primitive_buffers.hpp"
#include "asset_manager.hpp"
#include "asset_manager_state.hpp"
#include "texture.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/net/packet_pool.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
Shadow_Batch_List::Shadow_Batch_List() noexcept : Sentinel{} {Sentinel.RingPrev=Sentinel.RingNext=&Sentinel;}
Shadow_Batch_List::~Shadow_Batch_List(){Clear();}
void Shadow_Batch_List::Clear() noexcept {
 while(Sentinel.RingNext!=&Sentinel)net::Detach_Membership(this,Sentinel.RingNext->Reserved18);
 Cache=-999;Cached_Node=nullptr;
}
void Shadow_Batch_List::Transfer(Shadow_Batch_List& old) noexcept {
 Clear();if(!old.Count)return;
 Sentinel.RingPrev=old.Sentinel.RingPrev;Sentinel.RingNext=old.Sentinel.RingNext;
 Sentinel.RingPrev->RingNext=&Sentinel;Sentinel.RingNext->RingPrev=&Sentinel;
 for(auto* n=Sentinel.RingNext;n!=&Sentinel;n=n->RingNext)n->Owner=this;
 Count=old.Count;old.Count=0;old.Sentinel.RingPrev=old.Sentinel.RingNext=&old.Sentinel;
 old.Cache=-999;old.Cached_Node=nullptr;
}
Shadow_Batch::~Shadow_Batch(){foundation::Deallocate(Items.First);}
namespace {
struct Store {
 game_stl::Vector<Shadow_Resource> Resources{};
 Shadow_Batch* Batches=nullptr;
 std::int32_t Count=0,Capacity=0;
 ~Store(){Clear_Shadow_Resources(&Resources);foundation::Deallocate(Resources.First);Destroy_Shadow_Batches();}
};
Store& State(){static Store s;return s;}
void Reserve_Batches(std::int32_t count){
 auto& s=State();if(count<=s.Capacity)return;
 const auto capacity=std::max<std::int64_t>(count,std::int64_t(s.Capacity)+std::max(s.Capacity/10,10));
 if(capacity>INT32_MAX)throw std::length_error("Shadow batch capacity exceeded");
 auto* fresh=static_cast<Shadow_Batch*>(foundation::Allocate(std::size_t(capacity)*sizeof(Shadow_Batch)));
 for(int i=0;i<capacity;++i)::new(fresh+i)Shadow_Batch;
 for(int i=0;i<s.Count;++i){auto& a=fresh[i];auto& b=s.Batches[i];
  a.Key=b.Key;a.Vertex_Buffer=b.Vertex_Buffer;a.Vertex_Count=b.Vertex_Count;a.Vertex_Start=b.Vertex_Start;
  a.Index_Count=b.Index_Count;a.Index_Start=b.Index_Start;a.Index_Buffer=b.Index_Buffer;
  a.Members.Transfer(b.Members);a.Items=b.Items;b.Items={};
 }
 for(int i=0;i<s.Capacity;++i)s.Batches[i].~Shadow_Batch();foundation::Deallocate(s.Batches);
 s.Batches=fresh;s.Capacity=static_cast<int>(capacity);
}
void Reserve_Resources(game_stl::Vector<Shadow_Resource>& v){
 if(v.Last!=v.End)return;
 const auto size=v.First?std::size_t(v.Last-v.First):0;
 const auto capacity=size+std::max<std::size_t>(size/10,10);
 if(capacity>INT32_MAX)throw std::length_error("Shadow resource capacity exceeded");
 auto* p=static_cast<Shadow_Resource*>(foundation::Allocate(capacity*sizeof(Shadow_Resource)));
 if(size)std::memcpy(p,v.First,size*sizeof(Shadow_Resource));foundation::Deallocate(v.First);
 v.First=p;v.Last=p+size;v.End=p+capacity;
}
DynamicVectorClass<Terrain_Shadow_Blob*>& Terrain_References(void* p){
 if(!p)throw std::invalid_argument("Null terrain owner");
 return *reinterpret_cast<DynamicVectorClass<Terrain_Shadow_Blob*>*>(static_cast<std::byte*>(p)+0x140);
}
}
void* Shadow_Resources() noexcept {return &State().Resources;}
void* Shadow_Batch_Data_Field() noexcept {return &State().Batches;}
std::int32_t* Shadow_Batch_Count_Field() noexcept {return &State().Count;}
Shadow_Resource* Shadow_Resource_At(void* self,std::int32_t index) noexcept {
 auto& v=*static_cast<game_stl::Vector<Shadow_Resource>*>(self);
 return index>=0&&v.First&&index<v.Last-v.First?v.First+index:nullptr;
}
void Add_Shadow_Batch(std::uint32_t key){auto& s=State();if(s.Count==INT32_MAX)throw std::length_error("Shadow batch count exceeded");Reserve_Batches(s.Count+1);s.Batches[s.Count++].Key=key;}
std::int32_t Append_Shadow_Resource(void* self,void* texture,std::int32_t kind,void* shader){
 auto& v=*static_cast<game_stl::Vector<Shadow_Resource>*>(self);Reserve_Resources(v);
 auto& s=State();if(s.Count==INT32_MAX)throw std::length_error("Shadow batch count exceeded");Reserve_Batches(s.Count+1);
 auto* t=static_cast<RefCountClass*>(texture);auto* e=static_cast<RefCountClass*>(shader);
 const auto index=static_cast<std::int32_t>(v.Last-v.First);
 if(t)t->AddRef();if(e)e->AddRef();*v.Last++={t,kind,0,e};s.Batches[s.Count++].Key=index;return index;
}
void Clear_Shadow_Batches() noexcept {
 auto& s=State();for(int i=0;i<s.Count;++i){s.Batches[i].Members.Clear();s.Batches[i].~Shadow_Batch();::new(s.Batches+i)Shadow_Batch;}s.Count=0;
}
void Destroy_Shadow_Batches() noexcept {auto& s=State();for(int i=0;i<s.Capacity;++i)s.Batches[i].~Shadow_Batch();foundation::Deallocate(s.Batches);s.Batches=nullptr;s.Count=s.Capacity=0;}
void Clear_Shadow_Resources(void* self) {
 auto& v=*static_cast<game_stl::Vector<Shadow_Resource>*>(self);
 // Deferred renderer deletion can fail to allocate its callback. Keep the
 // remaining references retryable, including the record currently being freed.
 auto release=[](RefCountClass*& p){if(!p)return;try{p->Release();}catch(...){if(!p->RefCount)p->AddRef();throw;}p=nullptr;};
 for(auto* p=v.First;p!=v.Last;++p){release(p->Shader);release(p->Texture);}v.Last=v.First;
}
void Destroy_Shadow_Resources(void* self) {Clear_Shadow_Resources(self);auto& v=*static_cast<game_stl::Vector<Shadow_Resource>*>(self);foundation::Deallocate(v.First);v={};}
void Reset_Shadow_Resources(void* self) {Clear_Shadow_Resources(self);Clear_Shadow_Batches();}
std::int32_t Initialize_Shadow_Resources(void* self){
 auto* manager=*Asset_Manager_Field<Asset_Manager*>();if(!manager)throw std::logic_error("Shadow resources require asset manager");
 auto* shadow=manager->Textures.Find_Load("w_shadow_blob.tga",true,false,0);
 auto* light=manager->Textures.Find_Load("w_light_blob.tga",true,false,0);
 Append_Shadow_Resource(self,shadow,3,nullptr);return Append_Shadow_Resource(self,light,1,nullptr);
}
void Append_Terrain_Shadow_Geometry(void* object,void** vertices,std::uint16_t** indices,std::uint32_t* base,int quality){
 const auto& s=*static_cast<Terrain_Shadow_Blob*>(object);
 if((s.Blend==12&&quality<=0)||!s.Active||!s.Project||!s.Terrain)return;
 if(!s.Vertex_Count&&!s.Index_Count)return;
 if(s.Vertex_Count>0){std::memmove(*vertices,s.Vertices,std::size_t(s.Vertex_Count)*sizeof(Shadow_Vertex));}
 auto* output=*indices;
 for(int i=0;i<s.Index_Count;++i)*output++=static_cast<std::uint16_t>(s.Indices[i]+static_cast<std::uint16_t>(*base));
 *vertices=static_cast<Shadow_Vertex*>(*vertices)+s.Vertex_Count;*indices=output;*base+=static_cast<std::uint32_t>(s.Vertex_Count);
}
bool Shadow_Batches_Require_Quality() noexcept {
 auto& s=State();for(int i=0;i<s.Count;++i){auto& batch=s.Batches[i];
  if(!batch.Members.Count||batch.Vertex_Count<=0)continue;
  for(auto* n=batch.Members.Sentinel.RingNext;n!=&batch.Members.Sentinel;n=n->RingNext)
   if(static_cast<Terrain_Shadow_Blob*>(static_cast<MultiLinkedListMember*>(n->Reserved18))->Blend==12)return true;
 }return false;
}
void Fill_Terrain_Shadow_Batches(std::int32_t vertex_buffer,std::int32_t index_buffer,int quality){
 auto& s=State();
 auto* vertex_pool=Primitive_Vertex_Buffers_24();auto* index_pool=Primitive_Index_Buffers();
 std::uint64_t vertices_needed=0,indices_needed=0;
 for(int i=0;i<s.Count;++i){const auto& batch=s.Batches[i];
  if(!batch.Members.Count||batch.Vertex_Count<=0)continue;
  if(batch.Index_Count<0)throw std::invalid_argument("Negative shadow index range");
  vertices_needed+=batch.Vertex_Count;indices_needed+=batch.Index_Count;
 }
 if(!vertices_needed)return;
 if(!vertex_pool||!index_pool||!vertex_pool->Locked||!index_pool->Locked||vertex_buffer!=vertex_pool->Current||index_buffer!=index_pool->Current||
    vertex_pool->Cursor<0||index_pool->Cursor<0||vertex_pool->Cursor>vertex_pool->Count||index_pool->Cursor>index_pool->Count||
    vertices_needed>std::uint32_t(vertex_pool->Count-vertex_pool->Cursor)||indices_needed>std::uint32_t(index_pool->Count-index_pool->Cursor))
  throw std::invalid_argument("Shadow geometry exceeds locked primitive ranges");
 for(int i=0;i<s.Count;++i){auto& batch=s.Batches[i];
  if(!batch.Members.Count||batch.Vertex_Count<=0)continue;
  if(vertex_buffer<0||index_buffer<0)throw std::invalid_argument("Shadow geometry requires locked primitive ranges");
  void* vertices=nullptr;void* raw_indices=nullptr;std::int32_t vertex_start=-1,index_start=-1;
  Advance_Primitive_Vertex_24(batch.Vertex_Count,&vertices,&vertex_start);
  Advance_Primitive_Indices(batch.Index_Count,&raw_indices,&index_start);
  if(!vertices||!raw_indices)throw std::runtime_error("Shadow primitive range is not locked");
  batch.Vertex_Buffer=vertex_buffer;batch.Index_Buffer=index_buffer;batch.Vertex_Start=vertex_start;batch.Index_Start=index_start;
  auto* indices=static_cast<std::uint16_t*>(raw_indices);std::uint32_t base=0;
  // Nodes store the member base at +18. Avoid the recovered cached-list view:
  // native membership owns this ring, and mutation is serialized with filling.
  for(auto* n=batch.Members.Sentinel.RingNext;n!=&batch.Members.Sentinel;n=n->RingNext){
   auto* member=static_cast<MultiLinkedListMember*>(n->Reserved18);
   Append_Terrain_Shadow_Geometry(static_cast<Terrain_Shadow_Blob*>(member),&vertices,&indices,&base,quality);
  }
 }
}
std::uint8_t Terrain_Patch_Visibility(void* object,std::int32_t x,std::int32_t y) noexcept {
 if(!object)return 0;const auto& grid=*static_cast<Terrain_Renderer_Patches*>(object);
 if(x<0||y<0||x>=grid.Columns||y>=grid.Rows)return 0;
 const auto index=std::uint64_t(y)*std::uint32_t(grid.Columns)+std::uint32_t(x);
 if(!grid.Patches.Vector||index>=std::uint32_t(grid.Patches.Count())||!grid.Patches.Vector[index])return 0;
 return grid.Patches.Vector[index]->Dirty;
}
bool Terrain_Shadow_Visible(void* object,const Camera_Geometry& camera){
 const auto& shadow=*static_cast<const Terrain_Shadow_Blob*>(object);if(!shadow.Terrain)return false;
 const auto& terrain=*static_cast<const Terrain_Query_Data*>(shadow.Terrain);
 if(!shadow.Enabled&&terrain.Water_Height>shadow.Maximum_Height&&terrain.Water_Kind!=0)return false;
 const auto* plane=camera.Inverse+8;
 const float xy=shadow.Center[1]*plane[1]+shadow.Center[0]*plane[0];
 const float zw=shadow.Center[2]*plane[2]+plane[3];const float depth=-(xy+zw);
 if(depth>camera.FarOverride)return false;
 if(35.f>shadow.Extents[0]&&35.f>shadow.Extents[1])return Terrain_Patch_Visibility(terrain.Renderer,shadow.MinX/31,shadow.MinY/31)!=0;
 const float bounds[]={shadow.Position[0],shadow.Position[1],shadow.Position[2],shadow.Extents[0],shadow.Extents[1],shadow.Extents[2]};
 std::uint32_t mask=0;return Classify_Frustum_Box(camera.Frustum,bounds,&mask)!=1;
}
void Accumulate_Shadow_Geometry_Counts(void* object,std::int32_t* vertices,std::int32_t* indices,int quality) noexcept {
 const auto& shadow=*static_cast<const Terrain_Shadow_Blob*>(object);
 // Counting intentionally does not test Project, unlike the copy operation.
 if((shadow.Blend==12&&quality<=0)||!shadow.Active||!shadow.Terrain)return;
 *vertices=std::bit_cast<std::int32_t>(std::uint32_t(*vertices)+std::uint32_t(shadow.Vertex_Count));
 *indices=std::bit_cast<std::int32_t>(std::uint32_t(*indices)+std::uint32_t(shadow.Index_Count));
}
namespace {
Shadow_Collection_Source* Shadow_Source(void* owner) noexcept {return owner?*reinterpret_cast<Shadow_Collection_Source**>(static_cast<std::byte*>(owner)+8):nullptr;}
}
bool Shadow_Source_Requires_Quality(void* owner) noexcept {
 const auto* source=Shadow_Source(owner);if(!source||source->Count<=0||!source->Shadows)return false;
 for(int i=0;i<source->Count;++i)if(source->Shadows[i]&&source->Shadows[i]->Blend==12)return true;return false;
}
void Collect_Terrain_Shadow_Batches(void* owner,const Camera_Geometry& camera,std::int32_t* totals,int quality){
 auto* source=Shadow_Source(owner);if(!source||!totals||source->Count<0||(source->Count&&!source->Shadows))throw std::invalid_argument("Invalid terrain shadow source");
 auto& state=State();const auto count=state.Count;
 struct Selection {
  Shadow_Batch* Batches=nullptr;int Count=0;
  explicit Selection(int count):Count(count){if(!count)return;Batches=static_cast<Shadow_Batch*>(foundation::Allocate(std::size_t(count)*sizeof(Shadow_Batch)));for(int i=0;i<count;++i)::new(Batches+i)Shadow_Batch;}
  ~Selection(){for(int i=0;i<Count;++i)Batches[i].~Shadow_Batch();foundation::Deallocate(Batches);}
 } staged(count);
 const auto bucket=[&](int resource)->Shadow_Batch& {if(resource<0||!count)throw std::out_of_range("Terrain shadow resource bucket");return staged.Batches[resource>=count?0:resource];};
 for(int i=0;i<source->Count;++i){auto* shadow=source->Shadows[i];if(!shadow)throw std::invalid_argument("Null terrain shadow reference");
  if(Terrain_Shadow_Visible(shadow,camera))net::Attach_Membership(&bucket(shadow->Resource).Members,static_cast<MultiLinkedListMember*>(shadow),true);
 }
 for(auto* p=source->Extras.First;p!=source->Extras.Last;++p){if(!p->Mesh)continue;
  std::uint32_t mask=0;const auto* bounds=reinterpret_cast<const float*>(static_cast<const std::byte*>(p->Mesh)+0xa8);
  if(Classify_Frustum_Box(camera.Frustum,bounds,&mask)!=1)foundation::Append_Qword(&bucket(p->Resource).Items,reinterpret_cast<std::uintptr_t>(p->Mesh));
 }
 std::int32_t vertices=0,indices=0;
 for(int i=0;i<count;++i){auto& b=staged.Batches[i];
  for(auto* n=b.Members.Sentinel.RingNext;n!=&b.Members.Sentinel;n=n->RingNext)
   Accumulate_Shadow_Geometry_Counts(static_cast<Terrain_Shadow_Blob*>(static_cast<MultiLinkedListMember*>(n->Reserved18)),&b.Vertex_Count,&b.Index_Count,quality);
  vertices=std::bit_cast<std::int32_t>(std::uint32_t(vertices)+std::uint32_t(b.Vertex_Count));indices=std::bit_cast<std::int32_t>(std::uint32_t(indices)+std::uint32_t(b.Index_Count));
 }
 // No throwing operations after this point. Retarget membership owners and swap
 // auxiliary vector storage; staged destruction releases the old frame selection.
 for(int i=0;i<count;++i){auto& destination=state.Batches[i];auto& selected=staged.Batches[i];
  destination.Members.Transfer(selected.Members);std::swap(destination.Items,selected.Items);
  destination.Vertex_Count=selected.Vertex_Count;destination.Index_Count=selected.Index_Count;
 }
 totals[0]=std::bit_cast<std::int32_t>(std::uint32_t(totals[0])+std::uint32_t(vertices));totals[2]=std::bit_cast<std::int32_t>(std::uint32_t(totals[2])+std::uint32_t(indices));
}
void Set_Shadow_Source(void* object,void* terrain){
 auto& s=*static_cast<Terrain_Shadow_Blob*>(object);if(s.Terrain==terrain)return;
 if(!terrain){s.Terrain=nullptr;s.Free_Geometry();return;}
 auto* resource=Shadow_Resource_At(Shadow_Resources(),s.Resource);if(!resource)throw std::out_of_range("Terrain shadow resource index");
 auto* old=s.Terrain;const auto blend=s.Blend;s.Terrain=terrain;s.Blend=resource->Kind;
 try{s.Build_Geometry();}catch(...){s.Terrain=old;s.Blend=blend;throw;}
}
void Attach_Terrain_Shadow(void* terrain,void* object){
 auto* shadow=static_cast<Terrain_Shadow_Blob*>(object);if(!shadow)throw std::invalid_argument("Null terrain shadow");
 auto& v=Terrain_References(terrain);
 // Reserve first, then build. No owned reference is published on failure.
 if(v.ActiveCount>=v.VectorMax)foundation::resize_trivial_vector(&v,std::uint32_t(v.VectorMax)+std::max(v.VectorMax/10,10),false,true);
 Set_Shadow_Source(shadow,terrain);shadow->AddRef();v.Vector[v.ActiveCount++]=shadow;
}
std::uintptr_t Detach_Terrain_Shadow(void* terrain,void* object){
 auto& v=Terrain_References(terrain);for(int i=v.ActiveCount-1;i>=0;--i)if(v.Vector[i]==object){
  std::memmove(v.Vector+i,v.Vector+i+1,std::size_t(v.ActiveCount-i-1)*sizeof(void*));--v.ActiveCount;
  return static_cast<Terrain_Shadow_Blob*>(object)->Release();
 }return v.ActiveCount>0?0xffffffffU:std::uintptr_t(-1);
}
}
namespace {void Destroy_Resources(){engine::graphics::Destroy_Shadow_Resources(engine::graphics::Shadow_Resources());}}
REIMPL_REPLACE(0x14014e540,engine::graphics::Append_Shadow_Resource);
REIMPL_REPLACE(0x140136d00,engine::graphics::Add_Shadow_Batch);
REIMPL_REPLACE(0x140136eb0,engine::graphics::Clear_Shadow_Batches);
REIMPL_REPLACE(0x14012fd80,engine::graphics::Set_Shadow_Source);
REIMPL_REPLACE(0x140136b00,engine::graphics::Attach_Terrain_Shadow);
REIMPL_REPLACE(0x140136ba0,engine::graphics::Detach_Terrain_Shadow);
REIMPL_REPLACE(0x1407eb170,Destroy_Resources);
REIMPL_REPLACE(0x1407eae80,engine::graphics::Destroy_Shadow_Batches);

namespace engine::graphics {
namespace {
void Require_Shadow_Draw(HRESULT result) {
 if(FAILED(result))throw std::system_error(static_cast<int>(result),std::system_category(),"Terrain shadow drawing");
}
class Shadow_Draw_Camera {
 Camera_Geometry& Current;Camera_Geometry Saved;bool Active=true;
public:
 explicit Shadow_Draw_Camera(Camera_Geometry& camera):Current(camera),Saved(camera) {
  // Initialize allocation-backed transform storage before changing the camera.
  (void)Transforms();
  try{Current.Near+=0.3f;Current.Far+=0.3f;Update_Camera_Projection(Current);leaf::Update_Camera_Frusta_QP(&Current);leaf::Apply_Camera_Range_TD(&Current);}
  catch(...){try{Restore();}catch(...){}throw;}
 }
 void Restore(){leaf::Apply_Camera_Range_TD(&Saved);Current=Saved;Active=false;}
 ~Shadow_Draw_Camera() noexcept {if(Active){try{Restore();}catch(...){Current=Saved;}}}
};
void Bind_Shadow_Texture(RefCountClass* object) {
 auto* texture=static_cast<alD3dTexture*>(object);
 Require_Shadow_Draw(leaf::Set_Cached_Texture_LY(0,texture?texture->Native_Texture():nullptr));
 for(int state:{1,2}){
  // The sampler helper returns a cache pointer on unchanged state. Only the
  // actual device call's result is an HRESULT; retain its normal cache counters.
  const bool unchanged=Device_Cache_Field<std::uint32_t,0x4e0>()[state]==3;
  const auto result=leaf::Cache_Sampler_State_MF(0,state,3);
  if(!unchanged)Require_Shadow_Draw(static_cast<HRESULT>(result));
 }
}
}
bool Shadow_Draws_Require_Quality() noexcept {
 if(!Render_Features().Stencil)return false;
 auto& state=State();
 for(int i=0;i<state.Count;++i){auto& batch=state.Batches[i];auto* resource=Shadow_Resource_At(Shadow_Resources(),static_cast<int>(batch.Key));
  if(resource&&!resource->Shader&&resource->Kind==8&&((static_cast<std::int32_t>(batch.Members.Count)>0&&batch.Vertex_Count>0)||batch.Items.First!=batch.Items.Last))return true;
 }return false;
}
void Draw_Terrain_Shadow_Batches(Camera_Geometry& camera,int quality) {
 Shadow_Draw_Camera restore(camera);
 auto& state=State();const auto count=state.Count;
 try{
  for(int i=0;i<count;++i){
   if(state.Count<=0)throw std::logic_error("Shadow batches changed during drawing");
   auto& batch=state.Batches[i<state.Count?i:0];
   auto* resource=Shadow_Resource_At(Shadow_Resources(),static_cast<int>(batch.Key));
   if(!resource)throw std::out_of_range("Shadow draw resource");
   const bool pooled=static_cast<std::int32_t>(batch.Members.Count)>0&&batch.Vertex_Count>0;
   if(resource->Shader){
    if(pooled)Require_Shadow_Draw(static_cast<HRESULT>(Draw_Pooled_Effect_Range(batch.Vertex_Buffer,batch.Vertex_Start,batch.Index_Buffer,batch.Index_Start,batch.Vertex_Count,static_cast<std::uint32_t>(batch.Index_Count/3),0,resource->Shader)));
    for(auto* p=batch.Items.First;p!=batch.Items.Last;++p)Require_Shadow_Draw(static_cast<HRESULT>(Draw_Effect_Mesh(*p,resource->Shader)));
   }else{
    Bind_Shadow_Texture(resource->Texture);
    if(pooled)Require_Shadow_Draw(static_cast<HRESULT>(Draw_Pooled_Primitive_Range(batch.Vertex_Buffer,batch.Vertex_Start,batch.Index_Buffer,batch.Index_Start,batch.Vertex_Count,static_cast<std::uint32_t>(batch.Index_Count/3),0,static_cast<unsigned>(resource->Kind),0,0,quality)));
    for(auto* p=batch.Items.First;p!=batch.Items.Last;++p)Require_Shadow_Draw(static_cast<HRESULT>(Draw_Primitive_Mesh(*p,static_cast<unsigned>(resource->Kind),0,0,quality)));
   }
  }
  restore.Restore();
 }catch(...){Invalidate_Device_Bindings();throw;}
 // Publish retirement only after every draw and camera restoration succeeds.
 // On failure the caller can clear/rebuild its target and retry the whole frame.
 for(int i=0;i<count;++i){auto& batch=state.Batches[i<state.Count?i:0];batch.Vertex_Count=batch.Index_Count=0;batch.Vertex_Buffer=batch.Index_Buffer=-1;}
}
}
