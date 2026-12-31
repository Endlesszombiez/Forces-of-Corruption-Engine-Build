#include "segment_box.hpp"
#include "ray_packets.hpp"
#include "cull_queries.hpp"
#include "view_visibility.hpp"
#include "frustum_walk.hpp"
#include "camera_geometry.hpp"
#include "mesh_queries.hpp"
#include "renderable.hpp"
#include <xmmintrin.h>
#include "game/foundation/array_storage.hpp"
namespace engine::graphics {
namespace {
using Entries=game_stl::Vector<Cull_Query_Entry*>;
struct Temporary_Entries {Entries Values{};~Temporary_Entries(){if(Values.First)game_stl::Free_Storage(&Values);}};
void Append(void* vector,void* value){foundation::Append_Qword(vector,reinterpret_cast<std::uintptr_t>(value));}
Renderable* Object(void* cull){return cull?reinterpret_cast<Renderable*>(static_cast<std::byte*>(cull)-0x20):nullptr;}
}
std::uint32_t& Spatial_Prefetch_Mode() noexcept{static std::uint32_t mode=1;return mode;}
void Prefetch_Spatial_NTA(const void* p) noexcept{if(Spatial_Prefetch_Mode()==1)_mm_prefetch(static_cast<const char*>(p),_MM_HINT_NTA);}
void Prefetch_Spatial_T0(const void* p) noexcept{if(Spatial_Prefetch_Mode()==1)_mm_prefetch(static_cast<const char*>(p),_MM_HINT_T0);}
Cull_Query_Statistics& Cull_Statistics() noexcept{static Cull_Query_Statistics statistics{};return statistics;}
namespace {
// Visit root, left, right once. Prepending each accepted entry builds the
// same reverse chain as the old collect-then-link pass without a scratch vector.
// Only link or append here. Render and intersection callbacks can mutate the
// scene, so they must still run after traversal on the completed result.
struct Prepend {
 Cull_Query_Owner& Owner;
 void operator()(Cull_Query_Entry* entry) const {
  entry->Query_Next=Owner.Results;
  Owner.Results=entry;
 }
};
struct Append_Entry {
 void* Output;
 void operator()(Cull_Query_Entry* entry) const {Append(Output,entry);}
};

template<class Emit>
void Visit_Segment(Cull_Query_Node& node,const Segment_Box_Test& segment,const Emit& emit){
 if(node.Entries.First==node.Entries.Last&&!node.Left&&!node.Right)return;
 if(!segment.Intersects(node.Bounds))return;
 for(auto** it=node.Entries.First;it!=node.Entries.Last;++it){
  auto* entry=*it;
  if(it+1!=node.Entries.Last)Prefetch_Spatial_NTA(it[1]->Bounds);
  if(segment.Intersects(entry->Bounds))emit(entry);
 }
 if(node.Left)Visit_Segment(*node.Left,segment,emit);
 if(node.Right)Visit_Segment(*node.Right,segment,emit);
}
template<class Emit>
void Visit_Ray(Cull_Query_Node& node,const float* ray,const Emit& emit){
 if(node.Entries.First==node.Entries.Last&&!node.Left&&!node.Right)return;
 Visit_Segment(node,Segment_Box_Test(ray),emit);
}
}
void Collect_Cull_Frustum(void* p,const void* planes,std::uint32_t mask,void* output,std::uint8_t inside){
 Visit_Frustum(*static_cast<Cull_Query_Node*>(p),planes,mask,inside!=0,Append_Entry{output});
}
void Collect_Cull_Ray(void* p,const float* ray,void* output){
 Visit_Ray(*static_cast<Cull_Query_Node*>(p),ray,Append_Entry{output});
}
void Build_Cull_Frustum_Chain(void* p,const void* planes){
 auto& owner=*static_cast<Cull_Query_Owner*>(p);
 owner.Results=nullptr;
 Visit_Frustum(*owner.Root,planes,0,false,Prepend{owner});
 ++Cull_Statistics().Frustum_Queries;
}
void Build_Projectile_Chain(void* p,const Segment_Box_Test& test,const rays::Ray& ray) {
 auto& owner=*static_cast<Cull_Query_Owner*>(p);
 auto& index=*rays::active;
 owner.Results=nullptr;
 ++index.stats.trees;
 // All callbacks follow publication. Never reuse a result chain across
 // opponents, because a model intersection can update other transforms.
 auto visit=[&](auto&& recurse,Cull_Query_Node& node)->void {
  if(node.Entries.First==node.Entries.Last&&!node.Left&&!node.Right)return;
  if(!test.Intersects(node.Bounds))return;
  if(node.Entries.First!=node.Entries.Last)
   index.Visit(&node,node.Entries.First,static_cast<unsigned>(node.Entries.size()),ray,test,Prepend{owner});
  if(node.Left)recurse(recurse,*node.Left);
  if(node.Right)recurse(recurse,*node.Right);
 };
 visit(visit,*owner.Root);
 ++Cull_Statistics().Ray_Queries;
}
void Build_Cull_Ray_Chain(void* p,const void* ray){
 auto& owner=*static_cast<Cull_Query_Owner*>(p);
 owner.Results=nullptr;
 Visit_Ray(*owner.Root,static_cast<const float*>(ray),Prepend{owner});
 ++Cull_Statistics().Ray_Queries;
}
void Append_Cull_Ray_Objects(void* p,const void* ray,void* output){
 auto& owner=*static_cast<Cull_Query_Owner*>(p);
 Visit_Ray(*owner.Root,static_cast<const float*>(ray),[output](Cull_Query_Entry* entry){Append(output,entry->Object);});
 ++Cull_Statistics().Ray_Queries;
}
void Classify_Cull_Frustum(void* p,const void* planes,void* full,void* partial){auto& node=*static_cast<Cull_Query_Node*>(p);if(node.Entries.First==node.Entries.Last&&!node.Left&&!node.Right)return;std::uint32_t mask=0;auto classification=Classify_Frustum_Box(planes,&node,&mask);if(classification==2){Append(full,p);return;}if(classification==1)return;if(!node.Left&&!node.Right)Append(partial,p);if(node.Left)Classify_Cull_Frustum(node.Left,planes,full,partial);if(node.Right)Classify_Cull_Frustum(node.Right,planes,full,partial);}
void Classify_Cull_Owner_Frustum(void* p,const void* planes,void* full,void* partial){Classify_Cull_Frustum(static_cast<Cull_Query_Owner*>(p)->Root,planes,full,partial);}
std::uintptr_t Queue_Cull_Frustum_Objects(void* scene,void* context,const void* planes,void* p){
 auto queue=[&](void* cull,std::uint32_t mask) {
  auto* object=Object(cull);
  std::uintptr_t result=object->State&mask;
  if(result==mask){
   using Queue=std::uintptr_t(*)(void*,void*);
   result=reinterpret_cast<Queue>((*reinterpret_cast<void***>(object))[8])(object,context);
  }
  return result;
 };
 const auto mask=*reinterpret_cast<const std::uint32_t*>(static_cast<std::byte*>(context)+0x1c);
 auto& owner=*static_cast<Cull_Query_Owner*>(p);
 Cull_Dispatch callbacks;
 const bool bound=visibility::current && visibility::current->Bind(scene,context,planes,owner,callbacks);
 // A failed prediction still needs a stable, ordered callback list. Resolve
 // fresh results before dispatch. On overflow fall back before any callbacks.
 if (bound || ((visibility::current || Cull_Dispatch::Active()) && callbacks.Collect(p,[&](auto emit) {
      Visit_Frustum(*owner.Root,planes,0,false,emit);
     }))) {
  owner.Results=nullptr;
  ++Cull_Statistics().Frustum_Queries;
  visibility::Suspend nested;
  auto* tape=frames::capturing;
  const auto emit=[&](void* cull){return queue(cull,mask);};
  auto* scope=nested.outer;
  const bool split=bound && scope && scope->tick && scope->visited==1 && scope->prefix.submit;
  const auto result=split ? callbacks.Run_Split(emit,[&](unsigned left) {
   if (tape && tape==frames::capturing && scope->publication==visibility::ticks.sequence)
    scope->prefix.submit(scope->prefix.owner,left);
  }) : callbacks.Run(emit);
  if (callbacks.Removed() && tape && frames::capturing==tape) tape->Reject_Reuse("cull_unlink");
  return result;
 }
 visibility::Suspend nested;
 Build_Cull_Frustum_Chain(p,planes);
 std::uintptr_t result=0;
 for(auto* entry=owner.Results;entry;entry=entry->Query_Next) result=queue(entry->Object,mask);
 return result;
}
std::uint32_t Intersect_Cull_Ray_Objects(void*,void* p,void* query){
 Temporary_Entries objects;Append_Cull_Ray_Objects(p,static_cast<std::byte*>(query)+0x18,&objects.Values);std::uint8_t result=0;
 for(std::uint32_t i=0;i<objects.Values.size();++i){auto* object=Object(objects.Values.First[i]);if(!(object->Flags[1]&0x40))result|=static_cast<std::uint8_t>(object->Intersect(query));}return result;
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x1402100a0,engine::graphics::Collect_Cull_Frustum);
REIMPL_REPLACE(0x1402102d0,engine::graphics::Collect_Cull_Ray);
REIMPL_REPLACE(0x14020e9f0,engine::graphics::Build_Cull_Frustum_Chain);
REIMPL_REPLACE(0x14020eac0,engine::graphics::Build_Cull_Ray_Chain);
REIMPL_REPLACE(0x14020ec90,engine::graphics::Append_Cull_Ray_Objects);
REIMPL_REPLACE(0x140210500,engine::graphics::Classify_Cull_Frustum);
REIMPL_REPLACE(0x14020eb90,engine::graphics::Classify_Cull_Owner_Frustum);
REIMPL_REPLACE(0x1401b3f00,engine::graphics::Queue_Cull_Frustum_Objects);
REIMPL_REPLACE(0x1401b4010,engine::graphics::Intersect_Cull_Ray_Objects);
REIMPL_REPLACE(0x140216840,engine::graphics::Prefetch_Spatial_NTA);
REIMPL_REPLACE(0x140216820,engine::graphics::Prefetch_Spatial_T0);
