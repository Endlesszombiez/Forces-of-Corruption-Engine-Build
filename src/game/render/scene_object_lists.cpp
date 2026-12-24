#include "scene_object_lists.hpp"
#include "particle_constants.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/memory.hpp"
#include <new>
namespace engine::graphics {
namespace {
Renderable* Object(void* member) noexcept{return member?static_cast<Renderable*>(static_cast<MultiLinkedListMember*>(member)):nullptr;}
void Drain(void* list,bool references){
 auto& owner=*static_cast<net::MembershipListLayout*>(list);
 while(owner.Sentinel.RingNext!=&owner.Sentinel){void* removed=nullptr;auto* member=net::Take_Membership(list,&removed);if(references&&member&&reinterpret_cast<std::uintptr_t>(member)!=0x10)Object(member)->Release();}
}
}
Scene_Object_List::~Scene_Object_List(){Clear();}
bool Scene_Object_List::Add(Renderable* p,bool unique){return net::Attach_Membership(this,p?static_cast<MultiLinkedListMember*>(p):nullptr,unique);}
bool Scene_Object_List::Remove(Renderable* p) noexcept{return net::Detach_Membership(this,p?static_cast<MultiLinkedListMember*>(p):nullptr)!=nullptr;}
Renderable* Scene_Object_List::First() const noexcept{return Sentinel.RingNext==&Sentinel?nullptr:Object(Sentinel.RingNext->Reserved18);}
void Scene_Object_List::Clear(){Drain(this,false);}
Scene_Reference_List::~Scene_Reference_List(){Clear();}
bool Scene_Reference_List::Add(Renderable* p,bool unique){if(!Scene_Object_List::Add(p,unique))return false;p->AddRef();return true;}
bool Scene_Reference_List::Remove(Renderable* p){if(!Scene_Object_List::Remove(p))return false;p->Release();return true;}
void Scene_Reference_List::Clear(){Drain(this,true);}
void* Construct_Scene_Object_List(void* p){return ::new(p)Scene_Object_List;}
void* Construct_Scene_Reference_List(void* p){return ::new(p)Scene_Reference_List;}
void* Delete_Scene_Object_List(void* p,std::uint32_t flags){Drain(p,false);Install_Generic_Object_List_Table(p);if(flags&1)foundation::Deallocate(p);return p;}
void* Delete_Scene_Reference_List(void* p,std::uint32_t flags){Drain(p,true);Install_Generic_Object_List_Table(p);if(flags&1)foundation::Deallocate(p);return p;}
Scene_Object_Iterator::Scene_Object_Iterator(void* p) noexcept:Scene(p),List(reinterpret_cast<Generic_Object_List*>(static_cast<std::byte*>(p)+0x220)),Node(List->Sentinel.RingNext){}
void* Scene_Object_Iterator::operator new(std::size_t size){return foundation::Allocate(size);}
void Scene_Object_Iterator::operator delete(void* p) noexcept{foundation::Deallocate(p);}
void* Scene_Object_Iterator::Reset() noexcept{Node=List->Sentinel.RingNext;return List;}
void* Scene_Object_Iterator::Next() noexcept{auto* old=Node;Node=Node->RingNext;return old;}
void* Scene_Object_Iterator::Previous() noexcept{auto* old=Node;Node=Node->RingPrev;return old;}
bool Scene_Object_Iterator::Done() const noexcept{return Node==&List->Sentinel;}
Renderable* Scene_Object_Iterator::Current() const noexcept{return Object(Node->Reserved18);}
std::uintptr_t Scene_Object_Iterator::Remove_Current(){auto* current=Current();Node=Node->RingNext;using Remove=std::uintptr_t(*)(void*,void*);return reinterpret_cast<Remove>((*static_cast<void***>(Scene))[22])(Scene,current);}
void* Create_Scene_Object_Iterator(void* p){return new Scene_Object_Iterator(p);}
void* Delete_Scene_Object_Iterator(void* p,std::uint32_t flags){static_cast<Scene_Object_Iterator*>(p)->~Scene_Object_Iterator();if(flags&1)foundation::Deallocate(p);return p;}
void* Delete_Scene_Iterator_Argument(void*,void* p){if(!p)return nullptr;using Delete=void*(*)(void*,std::uint32_t);return reinterpret_cast<Delete>((*static_cast<void***>(p))[0])(p,1);}
}
namespace {
using Iterator=engine::graphics::Scene_Object_Iterator;
void* Reset_Iterator(Iterator* p){return p->Reset();}
void* Next_Iterator(Iterator* p){return p->Next();}
void* Previous_Iterator(Iterator* p){return p->Previous();}
bool Iterator_Done(const Iterator* p){return p->Done();}
void* Iterator_Current(const Iterator* p){return p->Current();}
std::uintptr_t Iterator_Remove(Iterator* p){return p->Remove_Current();}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x14020a960,engine::graphics::Install_Generic_Object_List_Table);
REIMPL_REPLACE(0x14012ee90,engine::graphics::Delete_Generic_Object_List);
REIMPL_REPLACE(0x14019a320,engine::graphics::Delete_Scene_Object_List);
REIMPL_REPLACE(0x14019a3a0,engine::graphics::Delete_Scene_Reference_List);
REIMPL_REPLACE(0x1401b3600,engine::graphics::Create_Scene_Object_Iterator);
REIMPL_REPLACE(0x1401b3650,engine::graphics::Delete_Scene_Iterator_Argument);
REIMPL_REPLACE(0x1401b48c0,engine::graphics::Delete_Scene_Object_Iterator);
REIMPL_REPLACE(0x1401b48f0,Reset_Iterator);
REIMPL_REPLACE(0x1401b4940,Next_Iterator);
REIMPL_REPLACE(0x1401b4950,Previous_Iterator);
REIMPL_REPLACE(0x1401b4930,Iterator_Done);
REIMPL_REPLACE(0x1401b4910,Iterator_Current);
REIMPL_REPLACE(0x1401b4960,Iterator_Remove);
