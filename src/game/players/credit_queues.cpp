#include "credit_queues.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/statics/singletons.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include <string_view>
namespace engine::players::credits {
namespace {
struct Pending {void* Subject;std::size_t Bytes;const char* Phase;bool Interrupted;void* Item;Pending* Next;};
// Interrupted records must survive older engine atexit handlers. Trivial
// storage deliberately retains only failed records until process termination.
struct Journal {Pending* Head=nullptr;};
Journal& Log(){static Journal log;return log;}
Pending* Find(void* p) noexcept {for(auto* n=Log().Head;n;n=n->Next)if(n->Subject==p)return n;return nullptr;}
Pending* Begin(void* p,std::size_t bytes){auto* n=static_cast<Pending*>(foundation::Allocate(sizeof(Pending)));*n={p,bytes,"ready",false,nullptr,Log().Head};Log().Head=n;return n;}
void End(Pending* n) noexcept {auto** link=&Log().Head;while(*link!=n)link=&(*link)->Next;*link=n->Next;foundation::Deallocate_Sized(n,sizeof(Pending));}
bool Overlap(std::uintptr_t a,std::size_t as,std::uintptr_t b,std::size_t bs) noexcept {return a<=b?b-a<as:a-b<bs;}
void Check_Interrupted(void* p,std::size_t bytes){auto a=reinterpret_cast<std::uintptr_t>(p);for(auto* n=Log().Head;n;n=n->Next)if(n->Interrupted&&Overlap(a,bytes,reinterpret_cast<std::uintptr_t>(n->Subject),n->Bytes))throw std::logic_error("Credit queue cleanup interrupted; external callback outcome is uncertain and cannot be replayed");}
void Retire(void* p,std::size_t bytes) noexcept {if(p)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(p),bytes);}
template<class T>void Free_Vector(game_stl::Vector<T>& v){if(v.First)Retire(v.First,v.capacity()*sizeof(T));game_stl::Free_Storage(&v);}
void Retire_Reduction(modifiers::Node<float>* n) noexcept {if(!n->Nil){Retire_Reduction(n->Left);Retire_Reduction(n->Right);if(n->First)Retire(n->First,static_cast<std::size_t>(n->End-n->First)*0x30);Retire(n,0x40);}}
void Destroy_Reduction(modifiers::Reduction<float>& v){if(v.Head){Retire_Reduction(v.Head->Parent);Retire(v.Head,0x40);modifiers::Destroy_Modifier_Tree(&v);v.Head=nullptr;}v.Count=0;v.Lower=v.Upper=0;v.HasLower=v.HasUpper=0;}
void Ring_Empty(Ring& r){r.Load=0;r.Head=nullptr;r.Size=0;r.Buckets={};r.Mask=7;r.BucketCount=8;}
void Ring_Contents(Ring& r){if(r.Head){for(auto* n=r.Head->Next;n!=r.Head;){auto* next=n->Next;Destroy_Reduction(n->Values);r.Head->Next=next;next->Previous=r.Head;Retire(n,0x38);foundation::Deallocate_Sized(n,0x38);n=next;}
 Retire(r.Head,0x38);foundation::Deallocate_Sized(r.Head,0x38);r.Head=nullptr;}
 Free_Vector(r.Buckets);r.Size=0;r.Mask=r.BucketCount=0;
}
void Ring_Construct(Ring& r){Ring_Empty(r);auto* head=static_cast<Ring_Node*>(foundation::Allocate(0x38));head->Next=head->Previous=head;r.Head=head;
 try{leaf::Assign_Qword_Storage_KO(&r.Buckets,16,reinterpret_cast<std::uint64_t>(head));r.Load=1.0f;}catch(...){Ring_Contents(r);throw;}
}
void* Lookup(std::int32_t id){return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id);}
void Refund(void* p,float amount){leaf::Player_Add_Credits_NF(p,amount,1);}
void Signal(void* player,void* item){leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),player,3,reinterpret_cast<std::uintptr_t>(item));}
void Delete_Item(void* item){reinterpret_cast<void(*)(void*,std::uint32_t,void*)>((*static_cast<void***>(item))[1])(item,1,item);}
const Callbacks native{Lookup,leaf::Credit_Queue_Refund_Amount_Entry,Refund,Signal,Delete_Item};
void Queue_Contents(Owner& q,const Callbacks& cb){Pending* pending=Find(&q);
 for(auto& vector:q.Entries){for(auto** at=vector.First;at!=vector.Last;++at)if(void* item=*at){
  if(!pending)pending=Begin(&q,0xb8);pending->Item=item;Operation item_operation(item,1);
  try{pending->Phase="player lookup";auto* player=cb.Lookup(q.Player);
   if(player){pending->Phase="refund amount";const auto amount=cb.Amount(item);pending->Phase="refund callback";cb.Refund(player,amount);}
   pending->Phase="signal callback";cb.Signal(player,item);
   pending->Phase="deleting callback";cb.DeleteItem(item);
  }catch(...){pending->Interrupted=true;
   // A deleting callback may have freed before throwing. Remove the writable
   // destination and retain only an opaque token in the diagnostic journal.
   if(pending->Phase==std::string_view("deleting callback")){Retire(at,sizeof(void*));*at=nullptr;}
   reimpl::log("Credit queue cleanup interrupted: owner=%p item=%p phase=%s; callback will not be replayed",&q,item,pending->Phase);throw;
  }
  Retire(at,sizeof(void*));*at=nullptr;pending->Item=nullptr;pending->Phase="ready";
 }vector.Last=vector.First;}
 if(pending)End(pending);
}
void Destroy_Contents(Owner& q,const Callbacks& cb){Queue_Contents(q,cb);Ring_Contents(q.Rings[1]);Ring_Contents(q.Rings[0]);Free_Vector(q.Entries[1]);Free_Vector(q.Entries[0]);}
struct Player_Fields {std::uint8_t Padding[0x360];void* Manager;std::uint8_t Padding368[0x38];void* Extra;std::uint8_t Padding3a8[0x54];std::int32_t Value;std::uint8_t Dirty;};
static_assert(offsetof(Player_Fields,Extra)==0x3a0&&offsetof(Player_Fields,Value)==0x3fc&&offsetof(Player_Fields,Dirty)==0x400);
}
thread_local Operation* Operation::Active=nullptr;
Operation::Operation(void* p,std::size_t bytes):Begin(reinterpret_cast<std::uintptr_t>(p)),Size(bytes),Previous(Active){if(p){Check_Interrupted(p,bytes);for(auto* n=Active;n;n=n->Previous)if(n->Begin&&Overlap(Begin,Size,n->Begin,n->Size))throw std::logic_error("Credit queue lifecycle reentry");}Active=this;}
Operation::~Operation(){Active=Previous;}
const char* Interrupted_Phase(void* p) noexcept {auto* n=Find(p);return n&&n->Interrupted?n->Phase:nullptr;}
const Callbacks& Native_Callbacks() noexcept {return native;}
void* Construct_Ring(void* raw){Operation operation(raw,0x40);Ring_Construct(*static_cast<Ring*>(raw));return raw;}
void Destroy_Ring(void* raw){Operation operation(raw,0x40);Ring_Contents(*static_cast<Ring*>(raw));}
void* Construct(void* raw,std::int32_t player){Operation operation(raw,0xb8);auto& q=*static_cast<Owner*>(raw);q.Entries[0]=q.Entries[1]={};q.Player=player;Ring_Empty(q.Rings[0]);Ring_Empty(q.Rings[1]);
 try{Ring_Construct(q.Rings[0]);Ring_Construct(q.Rings[1]);return raw;}catch(...){Ring_Contents(q.Rings[1]);Ring_Contents(q.Rings[0]);throw;}
}
void* Create(std::int32_t player){auto* raw=foundation::Allocate(0xb8);try{return Construct(raw,player);}catch(...){Retire(raw,0xb8);foundation::Deallocate_Sized(raw,0xb8);throw;}}
void* Replace(void* old,std::int32_t player,const Callbacks& cb){Operation operation(old,0xb8);auto* fresh=Create(player);try{if(old){Destroy_Contents(*static_cast<Owner*>(old),cb);Retire(old,0xb8);foundation::Deallocate_Sized(old,0xb8);}}catch(...){Delete(fresh,1,cb);throw;}return fresh;}
void* Delete(void* raw,std::uint32_t flags,const Callbacks& cb){Operation operation(raw,0xb8);Destroy_Contents(*static_cast<Owner*>(raw),cb);if(flags&1){Retire(raw,0xb8);foundation::Deallocate_Sized(raw,0xb8);}return raw;}
void Release_Player(void* raw,void* argument,void(*removeChild)(void*,void*)){Operation operation(raw,sizeof(Player_Fields));auto& p=*static_cast<Player_Fields*>(raw);
 if(p.Extra)Check_Interrupted(p.Extra,0xb8);
 auto* pending=Find(raw);if(!pending)pending=Begin(raw,sizeof(Player_Fields));
 if(pending->Phase==std::string_view("ready")){
  if(p.Manager){pending->Phase="child removal callback";try{(removeChild?removeChild:leaf::Remove_Global_Child_ST)(p.Manager,argument);}catch(...){pending->Interrupted=true;reimpl::log("Credit queue player release interrupted: player=%p phase=%s; callback will not be replayed",raw,pending->Phase);throw;}}
  pending->Phase="owner cleanup";
 }
 if(p.Extra){Delete(p.Extra,1);p.Extra=nullptr;}
 p.Dirty=1;p.Value=0;End(pending);
}
}
