#include "simple_scene_membership.hpp"
#include "camera_geometry.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/allocator.hpp"
#include <memory>
#include <new>
namespace engine::graphics {
namespace {
Renderable* Object(MultiLinkedListNode* node){return node->Reserved18?static_cast<Renderable*>(static_cast<MultiLinkedListMember*>(node->Reserved18)):nullptr;}
bool Contains(Scene_Reference_List& list,Renderable* object){for(auto* n=object->Chain;n;n=n->ChainNext)if(n->Owner==&list)return true;return false;}
void Delete_Tree(Cull_Tree* tree){if(tree)Delete_Cull_Tree(tree,1);}
using Tree_Pointer=std::unique_ptr<Cull_Tree,decltype(&Delete_Tree)>;
Tree_Pointer New_Tree(){auto* memory=foundation::Allocate(sizeof(Cull_Tree));try{return Tree_Pointer(static_cast<Cull_Tree*>(Construct_Cull_Tree(memory)),Delete_Tree);}catch(...){foundation::Deallocate(memory);throw;}}
void Remove_From_Trees(Simple_Scene_Members& scene,Renderable* object){auto* cull=static_cast<Cull_Interface*>(object);if(scene.Static_Tree)Remove_Cull_Object(scene.Static_Tree,cull);if(scene.Dynamic_Tree)Remove_Cull_Object(scene.Dynamic_Tree,cull);}
}
std::uintptr_t Add_Simple_Scene_Object(void* p,void* value){
 if(!value)return 0;
 auto& scene=*static_cast<Simple_Scene_Members*>(p);auto* object=static_cast<Renderable*>(value);
 if(!scene.Renderables.Add(object))return 0;
 ++Membership_Revision(p);
 auto* previous=object->Parent;object->Set_Attachment_Parent(reinterpret_cast<Renderable*>(p));bool attached=false;
 try{
  object->Attach_Scene(p);attached=true;
  if(scene.Static_Tree&&scene.Dynamic_Tree)Add_Cull_Object(object->Flags[2]&1?scene.Dynamic_Tree:scene.Static_Tree,static_cast<Cull_Interface*>(object));
 }catch(...){
  if(attached)object->Detach_Scene(p);
  object->Set_Attachment_Parent(previous);scene.Renderables.Remove(object);throw;
 }
 // The original leaves the final notification/insertion's residual RAX.
 return 0;
}
std::uintptr_t Remove_Simple_Scene_Object(void* p,void* value){
 if(!value)return 0;
 auto& scene=*static_cast<Simple_Scene_Members*>(p);auto* object=static_cast<Renderable*>(value);
 if(!Contains(scene.Renderables,object))return 0;
 ++Membership_Revision(p);
 Remove_From_Trees(scene,object);object->Detach_Scene(p);object->Set_Attachment_Parent(nullptr);
 if(net::Detach_Membership(&scene.Renderables,static_cast<MultiLinkedListMember*>(object)))return object->Release();return 0;
}
std::uintptr_t Clear_Simple_Scene_Culling(void* p){
 ++Membership_Revision(p);
 auto& scene=*static_cast<Simple_Scene_Members*>(p);
 for(auto* n=scene.Renderables.Sentinel.RingNext;n!=&scene.Renderables.Sentinel;n=n->RingNext)Remove_From_Trees(scene,Object(n));
 Delete_Tree(scene.Static_Tree);scene.Static_Tree=nullptr;Delete_Tree(scene.Dynamic_Tree);scene.Dynamic_Tree=nullptr;return 0;
}
void Construct_Simple_Scene_Culling(void* p){
 auto& scene=*static_cast<Simple_Scene_Members*>(p);auto first=New_Tree();auto second=New_Tree();
 try{
  for(auto* n=scene.Renderables.Sentinel.RingNext;n!=&scene.Renderables.Sentinel;n=n->RingNext){auto* object=Object(n);Add_Cull_Object(object->Flags[2]&1?second.get():first.get(),static_cast<Cull_Interface*>(object));}
 }catch(...){
  // Temporary trees have not been split. Explicit removal balances statistics
  // and object links before their banks and registry entries are destroyed.
  for(auto* n=scene.Renderables.Sentinel.RingNext;n!=&scene.Renderables.Sentinel;n=n->RingNext){auto* cull=static_cast<Cull_Interface*>(Object(n));Remove_Cull_Object(first.get(),cull);Remove_Cull_Object(second.get(),cull);}throw;
 }
 Clear_Simple_Scene_Culling(p);scene.Static_Tree=first.release();scene.Dynamic_Tree=second.release();
}
void Enable_Simple_Scene_Culling(void* p,std::uint8_t enabled){auto& scene=*static_cast<Simple_Scene_Members*>(p);if(enabled==1){if(!scene.Static_Tree)Construct_Simple_Scene_Culling(p);}else if(enabled==0&&scene.Static_Tree)Clear_Simple_Scene_Culling(p);}
void Release_Simple_Scene_Objects(void* p){
 ++Membership_Revision(p);
 auto& scene=*static_cast<Simple_Scene_Members*>(p);auto* n=scene.Renderables.Sentinel.RingNext;
 while(n!=&scene.Renderables.Sentinel){
  auto* object=Object(n);object->AddRef();n=n->RingNext;scene.Renderables.Remove(object);Remove_From_Trees(scene,object);
  try{object->Detach_Scene(p);}catch(...){object->Set_Attachment_Parent(nullptr);object->Release();throw;}
  object->Set_Attachment_Parent(nullptr);object->Release();
 }
}
std::uintptr_t Queue_Simple_Scene(void* p,void* context){
 auto& scene=*static_cast<Simple_Scene_Members*>(p);auto* camera=*static_cast<Camera_Geometry**>(context);
 if(scene.Static_Tree){
  const auto result=Queue_Cull_Frustum_Objects(p,context,camera->Frustum,scene.Static_Tree);
  camera=*static_cast<Camera_Geometry**>(context);
  if(!scene.Dynamic_Tree || !camera)return result;
  return Queue_Cull_Frustum_Objects(p,context,camera->FullFrustum,scene.Dynamic_Tree);
 }
 const auto mask=*reinterpret_cast<const std::uint32_t*>(static_cast<const std::byte*>(context)+0x1c);std::uintptr_t result=0;
 for(auto* n=scene.Renderables.Sentinel.RingNext;n!=&scene.Renderables.Sentinel;n=n->RingNext){auto* object=Object(n);result=object->State&mask;if(result!=mask)continue;std::uint32_t planes=0;result=Classify_Frustum_Box(camera->Frustum,object->Cull_Bounds(),&planes);if(result!=1){object->Queue(context);result=0;}}return result;
}
std::uint32_t Intersect_Scene_Cull_Chain(void*,void* p,void* query){
 auto& tree=*static_cast<Cull_Query_Owner*>(p);Build_Cull_Ray_Chain(p,static_cast<std::byte*>(query)+0x18);std::uint8_t result=0;
 for(auto* e=tree.Results;e;e=e->Query_Next){auto* object=static_cast<Renderable*>(static_cast<Cull_Interface*>(e->Object));result|=static_cast<std::uint8_t>(object->Intersect(query));}return result;
}
std::uint32_t Intersect_Simple_Scene(void* p,void* query){
 auto& scene=*static_cast<Simple_Scene_Members*>(p);
 if(scene.Static_Tree){const auto first=Intersect_Scene_Cull_Chain(p,scene.Static_Tree,query);return static_cast<std::uint8_t>(first|Intersect_Scene_Cull_Chain(p,scene.Dynamic_Tree,query));}
 std::uint8_t result=0;for(auto* n=scene.Renderables.Sentinel.RingNext;n!=&scene.Renderables.Sentinel;n=n->RingNext)result|=static_cast<std::uint8_t>(Object(n)->Intersect(query));return result;
}
std::uint32_t Cast_Simple_Scene_Ray(void* p,void* query){
 auto& scene=*static_cast<Simple_Scene_Members*>(p);
 if(scene.Static_Tree){const auto first=Intersect_Cull_Ray_Objects(p,scene.Static_Tree,query);return static_cast<std::uint8_t>(first|Intersect_Cull_Ray_Objects(p,scene.Dynamic_Tree,query));}
 std::uint8_t result=0;for(auto* n=scene.Renderables.Sentinel.RingNext;n!=&scene.Renderables.Sentinel;n=n->RingNext){auto* object=Object(n);if(!(object->Flags[1]&0x40))result|=static_cast<std::uint8_t>(object->Intersect(query));}return result;
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x1401b34a0,engine::graphics::Add_Simple_Scene_Object);
REIMPL_REPLACE(0x1401b3540,engine::graphics::Remove_Simple_Scene_Object);
REIMPL_REPLACE(0x1401b3c70,engine::graphics::Clear_Simple_Scene_Culling);
REIMPL_REPLACE(0x1401b3d60,engine::graphics::Construct_Simple_Scene_Culling);
REIMPL_REPLACE(0x1401b39f0,engine::graphics::Enable_Simple_Scene_Culling);
REIMPL_REPLACE(0x1401b33b0,engine::graphics::Queue_Simple_Scene);
REIMPL_REPLACE(0x1401b2950,engine::graphics::Intersect_Simple_Scene);
REIMPL_REPLACE(0x1401b2a10,engine::graphics::Cast_Simple_Scene_Ray);
REIMPL_REPLACE(0x1401b3f80,engine::graphics::Intersect_Scene_Cull_Chain);
