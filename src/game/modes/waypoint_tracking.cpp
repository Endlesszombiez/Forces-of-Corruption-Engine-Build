#include "waypoint_tracking.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_api.hpp"
#include <stdexcept>
namespace engine::modes::tracking {
thread_local Operation* Operation::Active=nullptr;
void Operation::Check(void* p){if(p)for(auto* n=Active;n;n=n->Previous)if(n->Object==p)throw std::logic_error("Waypoint tracking lifecycle reentry");}
Operation::Operation(void* p):Object(p),Previous(Active){Check(p);Active=this;}
Operation::~Operation(){Active=Previous;}
namespace {
void Retire(void* p,std::size_t bytes) noexcept{if(p)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(p),bytes);}
template<class T>void Retire_Vector(const game_stl::Vector<T>& v) noexcept{if(v.First)Retire(v.First,v.capacity()*sizeof(T));}
template<class T>void Free_Vector(game_stl::Vector<T>& v){Retire_Vector(v);game_stl::Free_Storage(&v);}
struct Tree_Node {std::uint64_t Prefix[2];Tree_Node* Left;Tree_Node* Right;std::uint64_t Tail;};
struct Element {game_stl::Vector<void*> Entries;Tree_Node* Root;std::uint64_t Tail[2];};
static_assert(sizeof(Tree_Node)==0x28&&sizeof(Element)==0x30);
void Retire_Tree(Tree_Node* n) noexcept{if(n){Retire_Tree(n->Left);Retire_Tree(n->Right);Retire(n,0x28);}}
void Delete_Collection(void* raw){auto& c=*static_cast<Collection*>(raw);
 for(auto** at=c.Elements.First;at!=c.Elements.Last;++at)if(auto* e=static_cast<Element*>(*at)){
  Retire_Tree(e->Root);for(auto** v=e->Entries.First;v!=e->Entries.Last;++v)Retire(*v,0x5c);Retire_Vector(e->Entries);
  // Reuse the existing tree/record/vector cleanup after retiring destinations.
  leaf::Clear_Then_Tidy_Byte_Vector_Entry(e);Retire(e,0x30);foundation::Deallocate_Sized(e,0x30);*at=nullptr;
 }
 c.Elements.Last=c.Elements.First;c.Marker=-1;c.Enabled=1;Free_Vector(c.Elements);Retire(raw,0x38);foundation::Deallocate_Sized(raw,0x38);
}
bool True(void*) noexcept{return true;}
void Ignore(void*,void*,std::uint32_t,void*) noexcept{}
void* Delete_Base(void* p,std::uint32_t flags){static_cast<MultiLinkedListMember*>(p)->Unlink_All();if(flags&1){Retire(p,0x10);foundation::Deallocate_Sized(p,0x10);}return p;}
void* base_table[]={reinterpret_cast<void*>(Delete_Base),reinterpret_cast<void*>(Ignore),reinterpret_cast<void*>(True)};
void* table[]={reinterpret_cast<void*>(Delete),reinterpret_cast<void*>(leaf::Remove_Waypoint_Path_WN),reinterpret_cast<void*>(True)};
void Pairs(Path& p){
 // Validate before touching either vector. A malformed loaded pair can be fixed
 // by its caller and retried without completed holders being visited twice.
 if(p.First.size()!=p.Second.size())throw std::invalid_argument("Mismatched waypoint holder vectors");
 for(std::size_t i=0;i<p.First.size();++i)for(auto* v:{&p.First,&p.Second})if(auto* holder=v->First[i]){
  Destroy_Holder(holder);Retire(holder,0x18);foundation::Deallocate_Sized(holder,0x18);v->First[i]=nullptr;
 }
 Retire_Vector(p.First);Retire_Vector(p.Second);p.First.Last=p.First.First;p.Second.Last=p.Second.First;
}
void Clear_Contents(Manager& m){
 for(auto** at=m.Collections.First;at!=m.Collections.Last;++at)if(*at){Delete_Collection(*at);*at=nullptr;}
 Retire_Vector(m.Collections);m.Collections.Last=m.Collections.First;
 if(m.Map.sentinel){for(auto* n=m.Map.sentinel->next;n!=m.Map.sentinel;n=n->next)if(n->value){Delete_Path(reinterpret_cast<void*>(n->value),1);n->value=0;}
  for(auto* n=m.Map.sentinel->next;n!=m.Map.sentinel;n=n->next)Retire(n,0x20);
  foundation::clear_identity_map(&m.Map);
 }
}
void Destroy_Contents(Manager& m){m.Table=table;Clear_Contents(m);Free_Vector(m.Collections);
 if(m.Map.sentinel){Retire(m.Map.sentinel,0x20);Retire(m.Map.buckets,static_cast<std::size_t>(m.Map.buckets_capacity-m.Map.buckets)*sizeof(foundation::IdentityBucket));foundation::Destroy_Identity_Map(&m.Map);}
 static_cast<MultiLinkedListMember*>(static_cast<void*>(&m))->Unlink_All();m.Table=base_table;
}
}
void* Construct(void* p){Operation operation(p);auto& m=*static_cast<Manager*>(p);m.Table=table;m.Chain=nullptr;
 *reinterpret_cast<std::uint8_t*>(&m.Map.opaque_00)=0;m.Map.maximum_load=0;m.Map.sentinel=nullptr;m.Map.count=0;
 bool map_ready=false;
 try{foundation::Initialize_Identity_Map(&m.Map);map_ready=true;m.Collections={};m.Value=0;m.Timer[0]=m.Timer[1]=0;
  for(std::uint32_t bit=1;bit<=32;bit<<=1){auto* item=foundation::Allocate(0x38);
   try{Construct_Collection(item,bit);auto& c=*static_cast<Collection*>(item);if(bit==16)c.G=1;else if(bit==8)c.H=1;
    if(m.Collections.Last==m.Collections.End)leaf::Insert_Qword_SV(&m.Collections,m.Collections.Last,&item);else *m.Collections.Last++=item;
   }catch(...){foundation::Deallocate_Sized(item,0x38);throw;}
  }
  leaf::Store_Pair_With_Global_Base(m.Timer,30);return p;
 }catch(...){if(map_ready){Clear_Contents(m);Free_Vector(m.Collections);foundation::Destroy_Identity_Map(&m.Map);}throw;}
}
void* Create(){auto* p=foundation::Allocate(0x78);try{return Construct(p);}catch(...){Retire(p,0x78);foundation::Deallocate_Sized(p,0x78);throw;}}
void* Replace(void* old){Operation operation(old);auto* fresh=Create();try{if(old){Destroy_Contents(*static_cast<Manager*>(old));Retire(old,0x78);foundation::Deallocate_Sized(old,0x78);}}catch(...){Delete(fresh,1);throw;}return fresh;}
void Clear(void* p){Operation operation(p);Clear_Contents(*static_cast<Manager*>(p));}
void* Delete(void* p,std::uint32_t flags){Operation operation(p);Destroy_Contents(*static_cast<Manager*>(p));if(flags&1){Retire(p,0x78);foundation::Deallocate_Sized(p,0x78);}return p;}
void Clear_Pairs(void* raw){Operation operation(raw);Pairs(*static_cast<Path*>(raw));}
void* Delete_Path(void* raw,std::uint32_t flags){Operation operation(raw);auto& p=*static_cast<Path*>(raw);if(p.First.size()!=p.Second.size())throw std::invalid_argument("Mismatched waypoint holder vectors");p.Id=-1;p.Triples.Last=p.Triples.First;Pairs(p);p.Active=0;p.Count=0;Free_Vector(p.Second);Free_Vector(p.First);Free_Vector(p.Triples);if(flags&1){Retire(raw,0x58);foundation::Deallocate_Sized(raw,0x58);}return raw;}
std::uintptr_t Destroy_Holder(void* raw){Operation operation(raw);auto& h=*static_cast<Holder*>(raw);std::uintptr_t result=0;
 if(h.Model&&h.Scene)result=reinterpret_cast<std::uintptr_t(*)(void*,void*)>((*static_cast<void***>(h.Scene))[6])(h.Scene,h.Model);
 if(h.Line){result=graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(h.Line));h.Line=nullptr;}
 h.Scene=nullptr;
 if(h.Model){result=graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(h.Model));h.Model=nullptr;}
 // Preserve the recovered re-read after callbacks, retiring a completed release
 // so a later operation cannot revisit it.
 if(h.Line){result=graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(h.Line));h.Line=nullptr;}
 return result;
}
}
