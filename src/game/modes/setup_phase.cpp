#include "setup_phase.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/signals/attachment.hpp"
#include "game/signals/runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include <stdexcept>
namespace leaf {
void Detach_Setup_Models_Body_PF(void*);
std::uintptr_t Clear_Setup_Attachments_Body_PN(void*);
void Handle_Group_Identity_Event_Body_US(void*,void*,std::uint32_t,void*);
}
namespace engine::modes {
namespace {
struct Owner {void* Object;Owner* Next;bool Busy;bool Receiving;};Owner* owners=nullptr;
Owner* Find(void* p) noexcept{for(auto* n=owners;n;n=n->Next)if(n->Object==p)return n;return nullptr;}
void Forget(void* p) noexcept{auto** at=&owners;while(*at&&(*at)->Object!=p)at=&(*at)->Next;if(*at){auto* n=*at;*at=n->Next;foundation::Deallocate_Sized(n,sizeof(Owner));}}
struct Signal_Operation {void* Object;explicit Signal_Operation(void* p):Object(p){auto* n=Find(p);if(!n||n->Busy||n->Receiving)throw std::logic_error("Setup manager signal unavailable or reentrant");n->Receiving=true;}~Signal_Operation(){if(auto* n=Find(Object))n->Receiving=false;}};
struct Operation {void* Object;explicit Operation(void* p,bool allowSignal=false):Object(p){auto* n=Find(p);if(!n||n->Busy||(!allowSignal&&n->Receiving))throw std::logic_error("Setup manager unavailable or reentrant");n->Busy=true;}~Operation(){if(auto* n=Find(Object))n->Busy=false;}};
void Check_Reference_Operation(void* p){auto* n=Find(static_cast<unsigned char*>(p)-0x10);if(n&&(n->Busy||n->Receiving))throw std::logic_error("Setup manager reference operation reentrant");}
std::uint32_t Retain(void* p){Check_Reference_Operation(p);return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){Check_Reference_Operation(p);auto* ref=static_cast<RefCountClass*>(p);auto before=ref->RefCount;
 try{return ref->RefCountClass::Release();}catch(...){if(before&&ref->RefCount==before-1)ref->RefCountClass::AddRef();throw;}
}
void Dispose(void* p){if(p)reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(p))[2])(p,1);}
bool True(void*) noexcept{return true;}
void Ignore(void*,void*,std::uint32_t,void*) noexcept{}
void* Delete_Base_Listener(void* p,std::uint32_t f){static_cast<MultiLinkedListMember*>(p)->Unlink_All();if(f&1)foundation::Deallocate_Sized(p,0x10);return p;}
void* Delete_Base_Reference(void* p,std::uint32_t f){if(f&1)foundation::Deallocate_Sized(p,0x10);return p;}
#define E(f) reinterpret_cast<void*>(&f)
void* listener_table[]={E(Delete_Setup_Phase),E(Handle_Setup_Phase_Signal),E(True)};
void* reference_table[]={E(Retain),E(Release),E(Delete_Setup_Phase_Reference),E(Dispose)};
void* base_listener[]={E(Delete_Base_Listener),E(Ignore),E(True)};
void* base_reference[]={E(Retain),E(Release),E(Delete_Base_Reference),E(Dispose)};
#undef E
void Install(Setup_Phase& s){s.Table=listener_table;s.ReferenceTable=reference_table;}
void Unlink(void* p){static_cast<MultiLinkedListMember*>(p)->Unlink_All();}
void Destroy_Storage(Setup_Phase& s){
 foundation::Destroy_Pointer_Vector(&s.Models);foundation::Destroy_Pointer_Vector(&s.Attachments);
 if(s.Identities.sentinel)foundation::Destroy_Identity_Map(&s.Identities);
 if(s.Groups.First){leaf::Free_Pointer_Vector_Range_Entry(s.Groups.First,s.Groups.Last);game_stl::Deallocate_Bytes(s.Groups.First,static_cast<std::uint64_t>(s.Groups.End-s.Groups.First)*sizeof(foundation::Pointer_Vector));s.Groups={};}
 game_stl::Tidy(&s.Name);
}
}
std::size_t Setup_Phase_Owner_Count() noexcept{std::size_t count=0;for(auto* n=owners;n;n=n->Next)++count;return count;}
void* Construct_Setup_Phase(void* raw,void* owner){
 if(!raw||!owner||Find(raw))throw std::invalid_argument("Invalid setup manager construction");
 auto* record=static_cast<Owner*>(foundation::Allocate(sizeof(Owner)));*record={raw,owners,false,false};owners=record;Operation operation(raw);
 auto& s=*static_cast<Setup_Phase*>(raw);Install(s);s.Chain=nullptr;s.References=0;s.RegistryValue=0;s.Owner=owner;s.State=0;s.Enabled=1;s.Flag=0;
 s.Name.Pointer=nullptr;s.Name.Size=0;s.Name.Capacity=7;s.Groups={};
 // Preserve opaque map padding just as the recovered constructor does.
 s.Identities.sentinel=nullptr;s.Identities.buckets=s.Identities.buckets_end=s.Identities.buckets_capacity=nullptr;s.Identities.count=0;
 s.Attachments={};s.Models={};s.Drawable=s.Pending=nullptr;for(auto& t:s.Times)t=0x5d5e0b6b;s.Deadline=0x5d5e0b6b;s.Last=s.Last2=nullptr;s.FinalState=0;
 try{
  foundation::Initialize_Identity_Map(&s.Identities);
  auto* generator=*reinterpret_cast<void**>(static_cast<unsigned char*>(owner)+0x18);
  (void)signals::Get_Dispatcher();if(generator)signals::Attach_Registered_Listener(generator,28,raw);
  (void)signals::Get_Dispatcher();if(generator)signals::Attach_Registered_Listener(generator,29,raw);
  (void)signals::Get_Dispatcher();signals::Attach_Registered_Listener(Manager_Field<void,0>(),36,raw);
  leaf::Set_Registry_Value_And_Scaled(&s.RegistryValue,1.0e18f);
 }catch(...){Unlink(raw);Destroy_Storage(s);s.Table=base_listener;s.ReferenceTable=base_reference;Forget(raw);throw;}
 return raw;
}
void* Create_Setup_Phase(void* owner){auto* raw=foundation::Allocate(0x148);try{return Construct_Setup_Phase(raw,owner);}catch(...){foundation::Deallocate_Sized(raw,0x148);throw;}}
void* Replace_Setup_Phase(void* previous,void* owner){
 auto* fresh=Create_Setup_Phase(owner);auto* reference=reinterpret_cast<RefCountClass*>(static_cast<unsigned char*>(fresh)+0x10);reference->AddRef();
 try{if(previous)graphics::Release_Owned_Render_Reference(reinterpret_cast<RefCountClass*>(static_cast<unsigned char*>(previous)+0x10));}
 catch(...){Delete_Setup_Phase(fresh,1);throw;}
 return fresh;
}
void* Delete_Setup_Phase(void* raw,std::uint32_t flags){
 if(Find(raw)){Operation operation(raw);auto& s=*static_cast<Setup_Phase*>(raw);Install(s);
  try{
   leaf::Detach_Setup_Models_Body_PF(raw);leaf::Clear_Setup_Attachments_Body_PN(raw);
   if(s.Drawable){auto* reference=reinterpret_cast<RefCountClass*>(static_cast<unsigned char*>(s.Drawable)+0x40);graphics::Release_Owned_Render_Reference(reference);s.Drawable=nullptr;}
   Destroy_Storage(s);Unlink(raw);s.Table=base_listener;s.ReferenceTable=base_reference;Forget(raw);
  }catch(...){Install(s);throw;}
 }
 if(flags&1)foundation::Deallocate_Sized(raw,0x148);return raw;
}
void* Delete_Setup_Phase_Reference(void* p,std::uint32_t flags){return Delete_Setup_Phase(static_cast<unsigned char*>(p)-0x10,flags);}
void Handle_Setup_Phase_Signal(void* p,void* sender,std::uint32_t kind,void* data){Signal_Operation operation(p);leaf::Handle_Group_Identity_Event_Body_US(p,sender,kind,data);}
void Clear_Setup_Models(void* p){Operation operation(p,true);leaf::Detach_Setup_Models_Body_PF(p);}
std::uintptr_t Clear_Setup_Attachments(void* p){Operation operation(p,true);return leaf::Clear_Setup_Attachments_Body_PN(p);}

}
