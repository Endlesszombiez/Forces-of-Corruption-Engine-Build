#include "hero_models.hpp"
#include "game/render/texture_references.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/model_class.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/memory.hpp"
#include <exception>
#include <stdexcept>
#include <utility>
#include "game/ui/named_category_count.hpp"
namespace engine::ui {
namespace {
namespace g=engine::graphics;
template<class T>T& Field(void* owner,std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(owner)+offset);}
struct Pending {
 void* Owner;Pending* Next;void* Scene;RefCountClass* Template;
 g::Texture_References Groups[2];
};
Pending* pending=nullptr;
Pending* Find(void* owner) noexcept{for(auto* p=pending;p;p=p->Next)if(p->Owner==owner)return p;return nullptr;}
void Forget(void* owner) noexcept{auto** at=&pending;while(*at&&(*at)->Owner!=owner)at=&(*at)->Next;if(*at){auto* old=*at;*at=old->Next;foundation::Deallocate_Sized(old,sizeof(Pending));}}
void Release(RefCountClass*& p){if(p){g::Release_Owned_Render_Reference(p);p=nullptr;}}
void Drain_Vector(g::Texture_References& v,void* scene){
 // Keep each model's owner reference until both memberships have been removed.
 // Successful releases clear their slots; a failed release remains reachable.
 for(int i=0;i<v.Count;++i)if(auto* model=static_cast<RefCountClass*>(v.Data[i])){
  // Resource clearing may already have destroyed the scene and released its
  // membership lease. The vector still owns the remaining model reference.
  if(scene)leaf::SceneClass_Remove_Model_OY(scene,model);
  g::Release_Owned_Render_Reference(model);v.Data[i]=nullptr;
 }
 g::Tidy_Texture_References(&v);
}
Pending& Begin(void* owner){
 g::Drain_Pending_Model_Construction();
 Drain_Hero_Model_Pending(owner);
 auto* p=static_cast<Pending*>(foundation::Allocate(sizeof(Pending)));
 *p={owner,pending,Field<void*>(owner,0xfc8),nullptr,{}};
 for(auto& v:p->Groups)g::Initialize_Texture_References(v);
 pending=p;return *p;
}
void Abort(void* owner,std::exception_ptr failure){
 // If cleanup also throws, Pending remains registered for retry/teardown.
 Drain_Hero_Model_Pending(owner);std::rethrow_exception(failure);
}
void Populate(Pending& p,int heroes,int leaders){
 const int counts[]={heroes,leaders};
 for(unsigned group=0;group<2;++group){if(counts[group]<0)throw std::length_error("Negative hero category count");if(counts[group])g::Resize_Texture_References(&p.Groups[group],counts[group],0,0);}
 for(unsigned group=0;group<2;++group)for(int i=0;i<counts[group];++i){
  // ModelClass clone returns an unreferenced object. Stage its first lease
  // before configuration or Add, whose partial publication can throw.
  auto* model=static_cast<RefCountClass*>((*reinterpret_cast<void*(***)(void*,std::uint32_t)>(p.Template))[4](p.Template,0));
  if(!model)throw std::runtime_error("Hero model clone returned null");
  model->AddRef();p.Groups[group].Data[i]=model;++p.Groups[group].Count;
  leaf::Set_Flag_Pair(model,1);leaf::SceneClass_Add_Model_OY(p.Scene,model);
 }
 Release(p.Template);
 // Construction failure leaves the old publication untouched. Retirement can
 // fail partway: Ready is revoked and remaining old slots support retry.
 Field<std::uint8_t>(p.Owner,0x2798)=0;
 for(unsigned group=0;group<2;++group)Drain_Vector(Field<g::Texture_References>(p.Owner,0x2768+group*0x18),p.Scene);
 for(unsigned group=0;group<2;++group)std::swap(Field<g::Texture_References>(p.Owner,0x2768+group*0x18),p.Groups[group]);
 Field<std::uint8_t>(p.Owner,0x2798)=1;
 Forget(p.Owner);
}
}
void Drain_Hero_Model_Pending(void* owner){
 if(auto* p=Find(owner)){for(auto& v:p->Groups)Drain_Vector(v,p->Scene);Release(p->Template);Forget(owner);}
}
void Clear_Hero_Models(void* owner){
 Drain_Hero_Model_Pending(owner);Field<std::uint8_t>(owner,0x2798)=0;
 void* scene=Field<void*>(owner,0xfc8);
 for(unsigned group=0;group<2;++group)Drain_Vector(Field<g::Texture_References>(owner,0x2768+group*0x18),scene);
}
std::size_t Hero_Model_Pending_Owners() noexcept{std::size_t n=0;for(auto* p=pending;p;p=p->Next)++n;return n;}
void Initialize_Hero_Models(void* owner){
 auto& p=Begin(owner);
 try{
  p.Template=static_cast<RefCountClass*>(leaf::Load_Model_Animations_YP("data/art/models/p_hero_empire_fx.alo",nullptr));
  if(!p.Template){Field<std::uint8_t>(owner,0x2798)=1;Forget(owner);return;}
  p.Template->AddRef();
  Populate(p,Owned_Named_Category_Count(0x27e),Owned_Named_Category_Count(0x295));
 }catch(...){Abort(owner,std::current_exception());}
}
namespace {
struct Corruption_Pending {
 void* Owner;Corruption_Pending* Next;void* Scene;
 RefCountClass* Replacement;RefCountClass* Previous;RefCountClass* Retiring;
 bool Attempted,RestoreOld;
};
Corruption_Pending* corruption_pending=nullptr;
Corruption_Pending* Find_Corruption(void* owner) noexcept{for(auto* p=corruption_pending;p;p=p->Next)if(p->Owner==owner)return p;return nullptr;}
void Forget_Corruption(void* owner) noexcept{auto** at=&corruption_pending;while(*at&&(*at)->Owner!=owner)at=&(*at)->Next;if(*at){auto* p=*at;*at=p->Next;foundation::Deallocate_Sized(p,sizeof(Corruption_Pending));}}
void Drain_Corruption(void* owner){
 if(auto* p=Find_Corruption(owner)){
  if(p->Replacement&&p->Attempted){leaf::SceneClass_Remove_Model_OY(p->Scene,p->Replacement);p->Attempted=false;}
  if(p->Previous&&p->RestoreOld){leaf::SceneClass_Add_Model_OY(p->Scene,p->Previous);p->RestoreOld=false;}
  Release(p->Replacement);Release(p->Retiring);Forget_Corruption(owner);
 }
}
}
std::uintptr_t Initialize_Corruption_Model(void* owner){
 Drain_Corruption(owner);
 auto* p=static_cast<Corruption_Pending*>(foundation::Allocate(sizeof(Corruption_Pending)));
 *p={owner,corruption_pending,Field<void*>(owner,0xfb8),nullptr,nullptr,nullptr,false,false};corruption_pending=p;
 try{
  p->Replacement=static_cast<RefCountClass*>(leaf::Load_Model_Animations_YP("data/art/models/i_tactical_corrupt.alo",nullptr));
  if(!p->Replacement)throw std::runtime_error("Corruption model load failed");
  p->Replacement->AddRef();p->Previous=Field<RefCountClass*>(owner,0x27a0);
  p->Attempted=true;const auto result=leaf::SceneClass_Add_Model_OY(p->Scene,p->Replacement);
  if(p->Previous){
   p->RestoreOld=true;leaf::SceneClass_Remove_Model_OY(p->Scene,p->Previous);
   // Final destruction can retire render/resource fields before throwing.
   // Cross an irreversible boundary: revoke publication and retain the old
   // object strictly for cleanup retry. Never reattach a partly destroyed model.
   p->Retiring=p->Previous;Field<RefCountClass*>(owner,0x27a0)=nullptr;
   p->Previous=nullptr;p->RestoreOld=false;Release(p->Retiring);
  }
  Field<RefCountClass*>(owner,0x27a0)=p->Replacement;p->Replacement=nullptr;
  Forget_Corruption(owner);return result;
 }catch(...){auto failure=std::current_exception();Drain_Corruption(owner);std::rethrow_exception(failure);}
}
void Drain_Command_Model_Pending(void* owner){
 // These private transactions borrow captured scene addresses. Resolve them
 // before Clear_UI_Resources releases the owning scene references.
 g::Drain_Pending_Model_Construction();
 Drain_Corruption(owner);Drain_Hero_Model_Pending(owner);
}
void Clear_Command_Models(void* owner){
 Drain_Command_Model_Pending(owner);Clear_Hero_Models(owner);
 auto& model=Field<RefCountClass*>(owner,0x27a0);
 if(model){if(auto* scene=Field<void*>(owner,0xfb8))leaf::SceneClass_Remove_Model_OY(scene,model);Release(model);}
}
}
