#include "retreat_coordinator.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <stdexcept>
#include <string>
namespace engine::modes {
namespace {
// Table identities: StarWarsG.exe SHA256 07daeeaec9d1e751383b1db3f5847b6c66f68785440a6c52c87b85f723d018a4.
constexpr std::uintptr_t targets[3][16]={
 {0x33fb50,0x340890,0x17d070,0x340080,0x340f20,0x76af38,0x76af38,0x76af38,0x76af38,0x76af38,0x76af38,0x76af38,0x3404c0,0x76af38,0x76af38,0x76af38},
 {0x33fb50,0x340890,0x17d070,0x5334a0,0x534b10,0x5337c0,0x17dc70,0x13b7d0,0x532c80,0x5334e0,0x534b20,0x5335f0,0x3404c0,0x533490,0x533080,0x532ee0},
 {0x33fb50,0x340890,0x17d070,0x535490,0x534b10,0x535b40,0x13b7d0,0x17dc70,0x534d90,0x5354d0,0x535c40,0x535900,0x5358f0,0x535240,0x5350d0,0x534f40}};
[[noreturn]] void Abstract_Retreat(){throw std::logic_error("Abstract RetreatCoordinatorClass virtual call");}
void* Resolve(std::uintptr_t rva){
 if(rva==0x76af38)return reinterpret_cast<void*>(Abstract_Retreat);
 void* found=nullptr;for(auto* e=reimpl::replacements();e;e=e->next)if(e->va==0x140000000ull+rva){if(found&&found!=e->target)throw std::logic_error("Conflicting native retreat target "+std::to_string(rva));found=e->target;}
 if(!found)throw std::runtime_error("Missing native retreat target "+std::to_string(rva));return found;
}
std::size_t Index(Retreat_Kind kind){auto index=static_cast<std::size_t>(kind);if(index>=3)throw std::invalid_argument("Invalid retreat kind");return index;}
struct Tables {Retreat_Table Primary[3];Retreat_Reference_Table Reference[3];Tables(){
 for(unsigned k=0;k<3;++k){for(unsigned i=0;i<16;++i)Primary[k][i]=Resolve(targets[k][i]);Reference[k]={Resolve(0x33fb5c),Resolve(0x34089c),Resolve(k==0?0x33fa8c:k==1?0x532b9c:0x534bfc),Resolve(0x1f9d0)};}
}};
Tables& Dispatch(){static Tables tables;return tables;}
struct Owner {void* Object;Owner* Next;bool Busy;};Owner* owners=nullptr;
Owner* Find(void* p) noexcept{for(auto* n=owners;n;n=n->Next)if(n->Object==p)return n;return nullptr;}
void Forget(void* p) noexcept{auto** at=&owners;while(*at&&(*at)->Object!=p)at=&(*at)->Next;if(*at){auto* n=*at;*at=n->Next;foundation::Deallocate_Sized(n,sizeof(Owner));}}
struct Operation {void* Object;explicit Operation(void* p):Object(p){if(auto* n=Find(p)){if(n->Busy)throw std::logic_error("Retreat coordinator lifecycle reentry");n->Busy=true;}}~Operation(){if(auto* n=Find(Object))n->Busy=false;}};
void Check_Reference(void* p){if(auto* n=Find(static_cast<unsigned char*>(p)-8);n&&n->Busy)throw std::logic_error("Retreat coordinator reference reentry");}
void* Delete_Base_Reference(void* p,std::uint32_t flags){if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
void Dispose(void* p){if(p)reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(p))[2])(p,1);}
void* base_reference[]={reinterpret_cast<void*>(Retain_Retreat_Reference),reinterpret_cast<void*>(Release_Retreat_Reference),reinterpret_cast<void*>(Delete_Base_Reference),reinterpret_cast<void*>(Dispose)};
void Reset_Storage(Retreat_Coordinator& s){
 s.Id=-1;s.Owner=nullptr;s.State=0;
 for(auto* vector:{&s.Objects,&s.Pending}){
  if(vector->Vector)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(vector->Vector),static_cast<std::uint64_t>(vector->VectorMax)*sizeof(void*));
  foundation::Free_Dynamic_Vector_Storage(vector,nullptr);
 }
 // The recovered reset writes a qword at +60, unlike construction's dword.
 const std::uint64_t zero=0;std::memcpy(&s.Count,&zero,sizeof zero);
 s.Target=nullptr;s.Context=nullptr;s.Flags=0;s.State7c=0;s.State7e=0;s.Callback=nullptr;
}
void Initialize_Id(void* p,void* context){reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(p))[3])(p,*static_cast<std::uint32_t*>(context));}
}
const Retreat_Table& Native_Retreat_Table(Retreat_Kind k){auto index=Index(k);return Dispatch().Primary[index];}
const Retreat_Reference_Table& Native_Retreat_Reference_Table(Retreat_Kind k){auto index=Index(k);return Dispatch().Reference[index];}
std::size_t Retreat_Owner_Count() noexcept{std::size_t count=0;for(auto* n=owners;n;n=n->Next)++count;return count;}
void* Construct_Retreat(void* raw,Retreat_Kind k){
 if(!raw||Find(raw))throw std::invalid_argument("Invalid retreat construction");
 auto& table=Native_Retreat_Table(k);auto& ref=Native_Retreat_Reference_Table(k);
 auto* record=static_cast<Owner*>(foundation::Allocate(sizeof(Owner)));*record={raw,owners,false};owners=record;Operation operation(raw);
 auto& s=*static_cast<Retreat_Coordinator*>(raw);s.Table=const_cast<void**>(table.data());s.ReferenceTable=const_cast<void**>(ref.data());s.References=0;s.Id=-1;s.Owner=nullptr;s.State=0;
 Install_Vector_Table(&s.Objects,Vector_Kind::Object_Pointers);s.Objects.Vector=nullptr;s.Objects.ActiveCount=0;s.Objects.VectorMax=0;s.Objects.IsAllocated=0;
 Install_Vector_Table(&s.Pending,Vector_Kind::Object_Pointers);s.Pending.Vector=nullptr;s.Pending.ActiveCount=0;s.Pending.VectorMax=0;s.Pending.IsAllocated=0;
 s.Count=0;s.Target=nullptr;s.Context=nullptr;s.Flags=0;s.State7c=0;s.State7e=0;s.Callback=nullptr;return raw;
}
void* Create_Retreat(Retreat_Kind kind){auto* raw=foundation::Allocate(0x88);try{return Construct_Retreat(raw,kind);}catch(...){foundation::Deallocate_Sized(raw,0x88);throw;}}
void* Replace_Retreat(void* previous,Retreat_Kind kind,Retreat_Initializer initialize,void* context){
 auto* fresh=Create_Retreat(kind);try{if(initialize)initialize(fresh,context);if(previous)Delete_Retreat(previous,1);}catch(...){Delete_Retreat(fresh,1);throw;}return fresh;
}
void* Replace_Initialized_Retreat(void* previous,Retreat_Kind kind,std::uint32_t id){return Replace_Retreat(previous,kind,Initialize_Id,&id);}
void Reset_Retreat(void* raw){Operation operation(raw);Reset_Storage(*static_cast<Retreat_Coordinator*>(raw));}
void* Destroy_Retreat(void* raw){Operation operation(raw);auto& s=*static_cast<Retreat_Coordinator*>(raw);
 s.Table=const_cast<void**>(Native_Retreat_Table(Retreat_Kind::Base).data());s.ReferenceTable=const_cast<void**>(Native_Retreat_Reference_Table(Retreat_Kind::Base).data());
 Reset_Storage(s);Delete_Object_Pointers(&s.Pending,0);Delete_Object_Pointers(&s.Objects,0);s.ReferenceTable=base_reference;Forget(raw);return base_reference;
}
void* Delete_Retreat(void* raw,std::uint32_t flags){Destroy_Retreat(raw);if(flags&1)foundation::Deallocate_Sized(raw,0x88);return raw;}
void* Delete_Retreat_Reference(void* ref,std::uint32_t flags){return Delete_Retreat(static_cast<unsigned char*>(ref)-8,flags);}
std::uint32_t Retain_Retreat_Reference(void* p){Check_Reference(p);return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Retain_Retreat(void* p){return Retain_Retreat_Reference(static_cast<unsigned char*>(p)+8);}
std::uint32_t Release_Retreat_Reference(void* p){Check_Reference(p);auto* ref=static_cast<RefCountClass*>(p);auto before=ref->RefCount;try{return ref->RefCountClass::Release();}catch(...){if(before&&ref->RefCount==before-1)ref->RefCountClass::AddRef();throw;}}
std::uint32_t Release_Retreat(void* p){return Release_Retreat_Reference(static_cast<unsigned char*>(p)+8);}
}
REIMPL_REPLACE(0x140532c30,engine::modes::Delete_Retreat);
REIMPL_REPLACE(0x140534c10,engine::modes::Delete_Retreat);
REIMPL_REPLACE(0x14033fa8c,engine::modes::Delete_Retreat_Reference);
REIMPL_REPLACE(0x140532b9c,engine::modes::Delete_Retreat_Reference);
REIMPL_REPLACE(0x140534bfc,engine::modes::Delete_Retreat_Reference);
REIMPL_REPLACE(0x14033fb50,engine::modes::Retain_Retreat);
REIMPL_REPLACE(0x14033fb5c,engine::modes::Retain_Retreat_Reference);
