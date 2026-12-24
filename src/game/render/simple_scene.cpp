#include "simple_scene.hpp"
#include "light_context.hpp"
#include "game/foundation/memory.hpp"
#include <cstring>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
// Keep explicit render settings out of the recovered object ABI. A node has
// exactly one owning scene and is allocated only after its fields are live.
// This also gives allocation-failure testing a deterministic rollback point.
struct Render_Policy {void* Scene;Render_Policy* Next;Simple_Scene_Frame Frame;Scene_Frame_Options Options;};
Render_Policy* policies=nullptr;
Render_Policy* Find(void* p) noexcept {for(auto* n=policies;n;n=n->Next)if(n->Scene==p)return n;return nullptr;}
Render_Policy& Policy(void* p){auto* n=Find(p);if(!n)throw std::logic_error("Simple scene has no live render policy");return *n;}
void Unregister(void* p) noexcept {auto** at=&policies;while(*at&&(*at)->Scene!=p)at=&(*at)->Next;if(*at){auto* node=*at;*at=node->Next;foundation::Deallocate_Sized(node,sizeof(Render_Policy));}}
void Install(void* p){auto* scene=static_cast<Scene*>(p);*reinterpret_cast<void***>(scene)=Simple_Scene_Table();*reinterpret_cast<void***>(static_cast<MultiLinkedListMember*>(scene))=Simple_Scene_Member_Table();*reinterpret_cast<void***>(static_cast<Cull_Interface*>(scene))=Simple_Scene_Cull_Table();}
void Delete_Tree(Cull_Tree*& tree){if(!tree)return;using Delete=void*(*)(void*,std::uint32_t);reinterpret_cast<Delete>((*reinterpret_cast<void***>(tree))[0])(tree,1);tree=nullptr;}
void* Construct(void* p,Simple_Scene_Frame frame,const Scene_Frame_Options& options){
 if(!p||Find(p))throw std::invalid_argument("Invalid simple scene construction target");
 Construct_Scene(p);auto& scene=*static_cast<Simple_Scene_Members*>(p);
 Construct_Scene_Reference_List(&scene.Renderables);scene.Debug_Camera=0;scene.Fit_Camera=scene.Submit=1;scene.Static_Tree=scene.Dynamic_Tree=nullptr;scene.Light=nullptr;
 try{
  auto* light=new Light_Context_Object;light->AddRef();scene.Light=light;
  auto* policy=static_cast<Render_Policy*>(foundation::Allocate(sizeof(Render_Policy)));::new(policy)Render_Policy{p,policies,frame,options};policies=policy;
 }catch(...){if(scene.Light){scene.Light->Release();scene.Light=nullptr;}Delete_Scene_Reference_List(&scene.Renderables,0);Destroy_Scene(p);throw;}
 Install(p);return p;
}
}
const Renderable_Type* Simple_Scene_Type() noexcept {static const Renderable_Type type{0,Scene_Renderable_Type()};return &type;}
std::size_t Simple_Scene_Policy_Count() noexcept {std::size_t count=0;for(auto* n=policies;n;n=n->Next)++count;return count;}
void* Construct_Simple_Scene(void* p,const Scene_Frame_Options& options){return Construct(p,nullptr,options);}
void* Construct_Simple_Scene_With_Frame(void* p,Simple_Scene_Frame frame){if(!frame)throw std::invalid_argument("Missing simple scene frame callback");return Construct(p,frame,Scene_Frame_Options{0,{0,0},0});}
Simple_Scene_Members* Create_Simple_Scene(const Scene_Frame_Options& options){auto* memory=foundation::Allocate(sizeof(Simple_Scene_Members));try{return static_cast<Simple_Scene_Members*>(Construct_Simple_Scene(memory,options));}catch(...){foundation::Deallocate_Sized(memory,sizeof(Simple_Scene_Members));throw;}}
void Set_Simple_Scene_Render_Options(void* p,const Scene_Frame_Options& options){auto& policy=Policy(p);policy.Options=options;policy.Frame=nullptr;}
void Set_Simple_Scene_Frame(void* p,Simple_Scene_Frame frame){if(!frame)throw std::invalid_argument("Missing simple scene frame callback");Policy(p).Frame=frame;}
void Render_Concrete_Simple_Scene(void* p,std::uint32_t flags){
 // Copy before external callbacks: unrelated scene creation/destruction or a
 // settings change cannot invalidate policy values in the current frame.
 const auto policy=Policy(p);if(policy.Frame)policy.Frame(p,flags);else Render_Simple_Scene(p,flags,policy.Options);
}
void* Destroy_Simple_Scene(void* p){
 Install(p);auto& scene=*static_cast<Simple_Scene_Members*>(p);
 try{
  Release_Simple_Scene_Objects(p);Delete_Tree(scene.Static_Tree);Delete_Tree(scene.Dynamic_Tree);
  if(scene.Light){scene.Light->Release();scene.Light=nullptr;}
  Delete_Scene_Reference_List(&scene.Renderables,0);Destroy_Scene(p);
 }catch(...){
  // Base teardown installs its own tables before releasing terrain. Keep a
  // failed concrete owner reachable through its real deleting entries so a
  // caller can recover the resource and retry virtual destruction.
  Install(p);throw;
 }
 Unregister(p);return p;
}
void* Delete_Simple_Scene(void* p,std::uint32_t flags){Destroy_Simple_Scene(p);if(flags&1)foundation::Deallocate_Sized(p,sizeof(Simple_Scene_Members));return p;}
void* Delete_Simple_Scene_Member(void* p,std::uint32_t flags){return Delete_Simple_Scene(static_cast<std::byte*>(p)-0x10,flags);}
void* Delete_Simple_Scene_Cull(void* p,std::uint32_t flags){return Delete_Simple_Scene(static_cast<std::byte*>(p)-0x20,flags);}
void** Simple_Scene_Table(){
 static void* table[29];static const bool initialized=[](){std::memcpy(table,Base_Scene_Table(),sizeof table);
  table[2]=reinterpret_cast<void*>(Delete_Simple_Scene);table[4]=reinterpret_cast<void*>(Simple_Scene_Type);table[8]=reinterpret_cast<void*>(Queue_Simple_Scene);table[16]=reinterpret_cast<void*>(Intersect_Simple_Scene);table[20]=reinterpret_cast<void*>(Render_Concrete_Simple_Scene);
  table[21]=reinterpret_cast<void*>(Add_Simple_Scene_Object);table[22]=reinterpret_cast<void*>(Remove_Simple_Scene_Object);table[23]=reinterpret_cast<void*>(Create_Scene_Object_Iterator);table[24]=reinterpret_cast<void*>(Delete_Scene_Iterator_Argument);table[26]=reinterpret_cast<void*>(Cast_Simple_Scene_Ray);return true;}();(void)initialized;return table;
}
void** Simple_Scene_Member_Table(){static void* table[]={reinterpret_cast<void*>(Delete_Simple_Scene_Member)};return table;}
void** Simple_Scene_Cull_Table(){static void* table[]={reinterpret_cast<void*>(Delete_Simple_Scene_Cull),Base_Scene_Cull_Table()[1]};return table;}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x1401b4880,engine::graphics::Delete_Simple_Scene);
REIMPL_REPLACE(0x1401b4830,engine::graphics::Delete_Simple_Scene_Member);
REIMPL_REPLACE(0x1401b483c,engine::graphics::Delete_Simple_Scene_Cull);
REIMPL_REPLACE(0x1401b4900,engine::graphics::Simple_Scene_Type);
