#include "game_scene.hpp"
#include "camera_object.hpp"
#include "simple_scene.hpp"
#include "scene_object_lists.hpp"
#include "particle_constants.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include <atomic>
#include <cstdlib>
#include <stdexcept>
namespace engine::graphics {
namespace {
// Retain an extracted model if a throwing final release requires teardown retry.
// The allocation belongs to the wrapper and is registered before publication.
struct Owner {void* Scene;Owner* Next;void* Pending;bool Busy;};Owner* owners=nullptr;
Owner* Find(void* scene) noexcept{for(auto* p=owners;p;p=p->Next)if(p->Scene==scene)return p;return nullptr;}
void Forget(void* scene) noexcept{auto** at=&owners;while(*at&&(*at)->Scene!=scene)at=&(*at)->Next;if(*at){auto* p=*at;*at=p->Next;foundation::Deallocate_Sized(p,sizeof(Owner));}}
struct Operation {
 void* Scene;
 explicit Operation(void* p):Scene(p){auto* state=Find(p);if(!state||state->Busy)throw std::logic_error("Game scene operation unavailable or reentrant");state->Busy=true;}
 ~Operation(){if(auto* state=Find(Scene))state->Busy=false;}
};
void* Simple_Child(void* p){return *reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x78);}
std::uint32_t Retain(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Dispose(void* p){if(p)reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(p))[2])(p,1);}
void Release_Field(void*& field){if(field){Release_Owned_Render_Reference(static_cast<RefCountClass*>(field));field=nullptr;}}
void* Delete_Ref_Base(void* p,std::uint32_t f){if(f&1)foundation::Deallocate_Sized(p,0x10);return p;}
void* Get_Owner(void* p){return static_cast<Game_Scene*>(p)->Owner;}
void* Get_Child(void* p){return *reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x80);}
void* Pure_Child(void*){_purecall();return nullptr;}
const void* List_Identity(void*){return Particle_List_Type_Identity();}
#define ENTRY(f) reinterpret_cast<void*>(&f)
void* reference_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Ref_Base),ENTRY(Dispose)};
void* models_table[]={ENTRY(List_Identity),ENTRY(Delete_Game_Scene_Models)};
void* scene_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Game_Scene),ENTRY(Dispose),ENTRY(Game_Scene_Descriptor),
 ENTRY(leaf::SceneClass_Add_Model_OY),ENTRY(leaf::SceneClass_Remove_Model_OY),ENTRY(leaf::SceneClass_Advance_OI),ENTRY(leaf::SceneClass_Set_Parent_OP),ENTRY(Get_Owner),ENTRY(leaf::Apply_Render_Options_TQ),
 ENTRY(leaf::Pick_Nearest_Render_Object_SN),ENTRY(leaf::Pick_Screen_Objects_SI),ENTRY(leaf::SceneClass_Collect_Visible_Models_PQ),ENTRY(leaf::SceneClass_Models_In_Rectangle_OB),ENTRY(Pure_Child)};
void* rts_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Rts_Scene),ENTRY(Dispose),ENTRY(Rts_Scene_Descriptor),
 ENTRY(leaf::SceneClass_Add_Model_OY),ENTRY(leaf::SceneClass_Remove_Model_OY),ENTRY(leaf::SceneClass_Advance_OI),ENTRY(leaf::RtsSceneClass_Set_Camera_OZ),ENTRY(Get_Owner),ENTRY(leaf::Apply_Lighting_And_Render_Options_UA),
 ENTRY(leaf::Pick_Nearest_Render_Object_SN),ENTRY(leaf::Pick_Screen_Objects_SI),ENTRY(leaf::SceneClass_Collect_Visible_Models_PQ),ENTRY(leaf::SceneClass_Models_In_Rectangle_OB),ENTRY(Get_Child)};
void* simple_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Simple_Game_Scene),ENTRY(Dispose),ENTRY(Game_Scene_Descriptor),
 ENTRY(leaf::SceneClass_Add_Model_OY),ENTRY(leaf::SceneClass_Remove_Model_OY),ENTRY(leaf::SceneClass_Advance_OI),ENTRY(Set_Simple_Game_Scene_Camera),ENTRY(Get_Owner),ENTRY(leaf::Apply_Render_Options_TQ),
 ENTRY(leaf::Pick_Nearest_Render_Object_SN),ENTRY(leaf::Pick_Screen_Objects_SI),ENTRY(leaf::SceneClass_Collect_Visible_Models_PQ),ENTRY(leaf::SceneClass_Models_In_Rectangle_OB),ENTRY(Simple_Child)};
#undef ENTRY
void Drain(Game_Scene& scene,Owner& owner){
 auto* list=&scene.ModelsTable;
 Release_Field(owner.Pending);
 while(scene.Sentinel.RingNext!=&scene.Sentinel){void* removed=nullptr;auto* member=static_cast<unsigned char*>(net::Take_Membership(list,&removed));
  if(member && reinterpret_cast<std::uintptr_t>(member)!=0x10){owner.Pending=member-0x10;Release_Field(owner.Pending);}
 }
}
}
const Game_Scene_Type* Game_Scene_Descriptor() noexcept{static const Game_Scene_Type type{0,nullptr};return &type;}
const Game_Scene_Type* Rts_Scene_Descriptor() noexcept{static const Game_Scene_Type type{0,Game_Scene_Descriptor()};return &type;}
std::size_t Game_Scene_Owner_Count() noexcept{std::size_t count=0;for(auto* p=owners;p;p=p->Next)++count;return count;}
void* Construct_Game_Scene(void* raw){
 if(Find(raw))throw std::invalid_argument("Game scene already constructed");
 auto& p=*static_cast<Game_Scene*>(raw);p.Table=scene_table;p.References=0;p.Owner=nullptr;p.ModelsTable=models_table;
 p.Sentinel.RingPrev=p.Sentinel.RingNext=&p.Sentinel;p.Sentinel.ChainNext=nullptr;p.Sentinel.Reserved18=nullptr;p.Sentinel.Owner=nullptr;
 p.Count=0;p.Enabled=1;p.Current=-999;p.Context=nullptr;p.NearDistance=1000;p.FarDistance=10000;p.Color[0]=p.Color[1]=p.Color[2]=1;p.Active=0;
 auto* node=static_cast<Owner*>(foundation::Allocate(sizeof(Owner)));*node={raw,owners,nullptr,false};owners=node;return raw;
}
static void* Destroy_Game_Scene_Internal(void* raw){
 auto& p=*static_cast<Game_Scene*>(raw);auto* state=Find(raw);if(!state){p.Table=reference_table;return reference_table;}
 auto** concrete=p.Table;p.Table=scene_table;p.ModelsTable=models_table;
 try{Drain(p,*state);Install_Generic_Object_List_Table(&p.ModelsTable);Release_Field(p.Owner);}
 catch(...){p.Table=concrete;p.ModelsTable=models_table;throw;}
 p.Table=reference_table;Forget(raw);return reference_table;
}
static std::uint32_t Replace_Game_Scene_Owner_Internal(void* raw,void* incoming){
 auto& p=*static_cast<Game_Scene*>(raw);if(p.Owner==incoming)return 0;
 auto* next=static_cast<RefCountClass*>(incoming);if(next)next->AddRef();std::uint32_t result=0;
 try{if(p.Owner)result=Release_Owned_Render_Reference(static_cast<RefCountClass*>(p.Owner));}
 catch(...){if(next)Release_Owned_Render_Reference(next);throw;}
 p.Owner=incoming;return next?next->RefCount:result;
}
void* Destroy_Game_Scene(void* raw){
 if(!Find(raw))return Destroy_Game_Scene_Internal(raw);
 Operation operation(raw);return Destroy_Game_Scene_Internal(raw);
}
std::uint32_t Replace_Game_Scene_Owner(void* raw,void* incoming){Operation operation(raw);return Replace_Game_Scene_Owner_Internal(raw,incoming);}
void* Delete_Game_Scene(void* p,std::uint32_t flags){Destroy_Game_Scene(p);if(flags&1)foundation::Deallocate_Sized(p,0x78);return p;}
void* Construct_Simple_Game_Scene(void* raw){
 Construct_Game_Scene(raw);Operation operation(raw);auto& base=*static_cast<Game_Scene*>(raw);base.Table=simple_table;
 auto& child=*reinterpret_cast<void**>(static_cast<unsigned char*>(raw)+0x78);child=nullptr;
 void* memory=nullptr;
 try{memory=foundation::Allocate(0x288);child=leaf::alSimpleScene_Construct_OJ(memory);Retain(child);}
 catch(...){if(memory)foundation::Deallocate_Sized(memory,0x288);Destroy_Game_Scene_Internal(raw);throw;}
 return raw;
}
void* Create_Simple_Game_Scene(){auto* raw=foundation::Allocate(0x98);try{return Construct_Simple_Game_Scene(raw);}catch(...){foundation::Deallocate_Sized(raw,0x98);throw;}}
void* Delete_Simple_Game_Scene(void* raw,std::uint32_t flags){
 if(Find(raw)){
  Operation operation(raw);auto& base=*static_cast<Game_Scene*>(raw);base.Table=simple_table;
  try{Release_Field(*reinterpret_cast<void**>(static_cast<unsigned char*>(raw)+0x78));Destroy_Game_Scene_Internal(raw);}
  catch(...){base.Table=simple_table;throw;}
 }
 if(flags&1)foundation::Deallocate_Sized(raw,0x98);return raw;
}
std::uintptr_t Set_Simple_Game_Scene_Camera(void* raw,void* camera){
 Operation operation(raw);auto* child=Simple_Child(raw);
 if(!child)throw std::logic_error("Simple game scene child is unavailable after partial teardown");
 Replace_Game_Scene_Owner_Internal(raw,camera);
 auto* renderCamera=camera?*reinterpret_cast<void**>(static_cast<unsigned char*>(camera)+0x40):nullptr;
 return reinterpret_cast<std::uintptr_t(*)(void*,void*)>((*static_cast<void***>(child))[18])(child,renderCamera);
}
static void* Live_Layer(void* wrapper,bool simple) noexcept {
 const auto* state=Find(wrapper);
 if (!state || state->Busy) return nullptr;
 const auto* scene=static_cast<const Game_Scene*>(wrapper);
 if (scene->Table!=(simple ? simple_table : rts_table) || !scene->Owner) return nullptr;
 auto* child=simple ? Simple_Child(wrapper) : Get_Child(wrapper);
 if (!child || *static_cast<void***>(child)!=Simple_Scene_Table()) return nullptr;
 const auto* camera=static_cast<const Camera_Object*>(scene->Owner)->State;
 return camera && camera==static_cast<const Scene*>(child)->Camera ? child : nullptr;
}
void* Live_Rts_Layer(void* wrapper) noexcept {return Live_Layer(wrapper,false);}
void* Live_Simple_Layer(void* wrapper) noexcept {return Live_Layer(wrapper,true);}
void Install_Rts_Scene(void* p) noexcept{static_cast<Game_Scene*>(p)->Table=rts_table;}
void* Delete_Rts_Scene(void* raw,std::uint32_t flags){
 auto* bytes=static_cast<unsigned char*>(raw);Install_Rts_Scene(raw);
 try{Release_Field(*reinterpret_cast<void**>(bytes+0x80));Clear_Environment_Vector(bytes+0x88);Destroy_Game_Scene(raw);}
 catch(...){Install_Rts_Scene(raw);throw;}
 if(flags&1)foundation::Deallocate_Sized(raw,0x140);return raw;
}
void* Delete_Game_Scene_Models(void* list,std::uint32_t flags){
 auto* scene=reinterpret_cast<Game_Scene*>(static_cast<unsigned char*>(list)-0x18);
 if(auto* state=Find(scene)){Operation operation(scene);Drain(*scene,*state);Install_Generic_Object_List_Table(list);if(flags&1)foundation::Deallocate_Sized(list,0x48);return list;}
 return Delete_Scene_Reference_List(list,flags);
}
}
