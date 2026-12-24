#include "fogged_models.hpp"
#include "mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/ref_count.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include <stdexcept>
namespace engine::modes::fog {
thread_local Operation* Operation::Active=nullptr;
void Operation::Check(void* p){if(p)for(auto* n=Active;n;n=n->Previous)if(n->Object==p)throw std::logic_error("Fogged model lifecycle reentry");}
Operation::Operation(void* p):Object(p),Previous(Active){Check(p);Active=this;}
Operation::~Operation(){Active=Previous;}
namespace {
void Retire(void* p,std::size_t size) noexcept {if(p)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(p),size);}
void Points(Entry& e){if(e.Points)Retire(e.Points,static_cast<std::size_t>(e.CapacityFlags&0x7fffffffu)*12);foundation::free_dynamic_vector_storage(&e.VectorTable);e.PointCount=0;e.CapacityFlags&=0x80000000u;}
void Release_Model(Entry& e){if(e.Model){graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(e.Model));e.Model=nullptr;}}
void Entry_Contents(Entry& e){Release_Model(e);Points(e);e.ObjectId=0x3fffff;e.Type=nullptr;e.Player=-1;e.Dirty=0;Install_Vector_Table(&e.VectorTable,Vector_Kind::Positions);Points(e);Release_Model(e);}
void Detach(Tree& t,Entry& e){if(t.Scene&&e.Model)reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(t.Scene))[6])(t.Scene,e.Model);}
Node* Next(Node* n){if(!n->Right->Nil){n=n->Right;while(!n->Left->Nil)n=n->Left;return n;}auto* p=n->Parent;while(!p->Nil&&n==p->Right){n=p;p=p->Parent;}return p;}
void Retire_Nodes(Node* n) noexcept {if(!n->Nil){Retire_Nodes(n->Left);Retire_Nodes(n->Right);Retire(n,0x30);}}
void Clear_Contents(Tree& t){if(!t.Head)return;
 for(auto* n=t.Head->Left;n!=t.Head;n=Next(n))if(auto* e=n->Value){
  Operation entry_operation(e);Detach(t,*e);Entry_Contents(*e);Retire(e,0x38);foundation::Deallocate_Sized(e,0x38);n->Value=nullptr;
 }
 Retire_Nodes(t.Head->Parent);foundation::Erase_Trivial_Tree_Storage(t.Head->Parent,0x30);
 t.Head->Left=t.Head->Parent=t.Head->Right=t.Head;t.Size=0;
}
void Destroy_Contents(Tree& t){Clear_Contents(t);if(t.Head){Retire(t.Head,0x30);foundation::Deallocate_Sized(t.Head,0x30);t.Head=nullptr;}t.Size=0;t.Scene=t.Mode=nullptr;}
void Erase_Node(Tree& t,Node* n){auto* removed=leaf::Extract_Tree_Node_LH(&t,n);Retire(removed,0x30);foundation::Deallocate_Sized(removed,0x30);}
struct Object {std::uint8_t Padding[0x50];std::int32_t Id;std::uint32_t Padding54;std::int32_t Player;std::uint8_t Padding5c[0x298-0x5c];void* Type;};
static_assert(offsetof(Object,Id)==0x50&&offsetof(Object,Player)==0x58&&offsetof(Object,Type)==0x298);
struct Position {Node* Parent;std::uint32_t Left;};
Node* Find(Tree& t,std::int32_t key,Position& pos){auto* best=t.Head;auto* p=t.Head->Parent;pos={p,0};while(!p->Nil){pos={p,static_cast<std::uint32_t>(key<=p->Key)};if(pos.Left){best=p;p=p->Left;}else p=p->Right;}return best;}
void* Cache_Contents(Tree& t,Object* object){
 if(!object||!object->Type||!*(static_cast<std::uint8_t*>(object->Type)+0x88))return nullptr;
 Position pos;auto* n=Find(t,object->Id,pos);
 if(n!=t.Head&&!n->Nil&&object->Id>=n->Key){if(n->Value)return n->Value;Erase_Node(t,n);return nullptr;}
 // Validate and allocate both unpublished objects before changing the tree.
 if(t.Size==0x555555555555555ull)throw std::length_error("Fogged model tree too long");
 auto* e=static_cast<Entry*>(foundation::Allocate(0x38));Node* fresh=nullptr;
 try{e->Model=nullptr;Install_Vector_Table(&e->VectorTable,Vector_Kind::Positions);e->Points=nullptr;e->PointCount=0;e->CapacityFlags=0x80000000u;e->ObjectId=object->Id;e->Type=object->Type;e->Player=object->Player;e->Dirty=0;
  fresh=static_cast<Node*>(foundation::Allocate(0x30));fresh->Left=fresh->Parent=fresh->Right=t.Head;fresh->Color=fresh->Nil=0;fresh->Key=object->Id;fresh->Value=e;
  leaf::Insert_Tree_Node_QI(&t,&pos,fresh);return e;
 }catch(...){if(fresh){Retire(fresh,0x30);foundation::Deallocate_Sized(fresh,0x30);}Retire(e,0x38);foundation::Deallocate_Sized(e,0x38);throw;}
}
}
void* Construct(void* raw){Operation operation(raw);auto& t=*static_cast<Tree*>(raw);t.Head=nullptr;t.Size=0;t.Scene=t.Mode=nullptr;
 auto* n=static_cast<Node*>(foundation::Allocate(0x30));n->Left=n->Parent=n->Right=n;n->Color=n->Nil=1;t.Head=n;return raw;
}
bool Capture(void* raw){Operation operation(raw);auto& t=*static_cast<Tree*>(raw);void* mode=game::Active_Game_Mode();void* scene=nullptr;
 if(mode)scene=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(mode))[32])(mode);
 t.Mode=mode;t.Scene=scene;return scene!=nullptr;
}
void* Create(Capture_Function capture){auto* raw=foundation::Allocate(0x20);bool ready=false;try{Construct(raw);ready=true;capture(raw);return raw;}catch(...){if(ready)Destroy_Contents(*static_cast<Tree*>(raw));Retire(raw,0x20);foundation::Deallocate_Sized(raw,0x20);throw;}}
void* Replace(void* old,Capture_Function capture){Operation operation(old);auto* fresh=Create(capture);try{if(old){Destroy_Contents(*static_cast<Tree*>(old));Retire(old,0x20);foundation::Deallocate_Sized(old,0x20);}}catch(...){Delete(fresh,1);throw;}return fresh;}
void Clear(void* raw){Operation operation(raw);Clear_Contents(*static_cast<Tree*>(raw));}
void Release(void* raw){Operation operation(raw);auto& t=*static_cast<Tree*>(raw);Clear_Contents(t);t.Scene=t.Mode=nullptr;}
void* Delete(void* raw,std::uint32_t flags){Operation operation(raw);Destroy_Contents(*static_cast<Tree*>(raw));if(flags&1){Retire(raw,0x20);foundation::Deallocate_Sized(raw,0x20);}return raw;}
void* Delete_Entry(void* raw,std::uint32_t flags){Operation operation(raw);Entry_Contents(*static_cast<Entry*>(raw));if(flags&1){Retire(raw,0x38);foundation::Deallocate_Sized(raw,0x38);}return raw;}
void* Cache(void* raw,void* object){Operation operation(raw);return Cache_Contents(*static_cast<Tree*>(raw),static_cast<Object*>(object));}
void* Remove(void* raw,void* object){Operation operation(raw);auto& t=*static_cast<Tree*>(raw);auto* o=static_cast<Object*>(object);
 if(o&&t.Mode&&t.Scene){Position pos;auto* n=Find(t,o->Id,pos);if(n!=t.Head&&!n->Nil&&o->Id>=n->Key){if(auto* e=n->Value){Operation entry_operation(e);Detach(t,*e);Release_Model(*e);Points(*e);}else Erase_Node(t,n);}}
 auto* e=static_cast<Entry*>(Cache_Contents(t,o));if(e)e->Dirty=1;return e;
}
void Update(void* raw,const Update_Callbacks& cb){Operation operation(raw);auto& t=*static_cast<Tree*>(raw);if(!t.Scene||!t.Mode||!t.Head)return;
 for(auto* n=t.Head->Left;n!=t.Head;){auto* next=Next(n);auto* e=n->Value;
  if(!e){Erase_Node(t,n);n=next;continue;}
  Operation entry_operation(e);if(e->Model)cb.Animate(cb.Context,e->Model);
  bool remove=false;if(!cb.Exists(cb.Context,n->Key))for(std::int32_t i=0;i<e->PointCount;++i)if(!cb.Visible(cb.Context,e->Points[i])){remove=true;break;}
  if(remove){Detach(t,*e);Entry_Contents(*e);Retire(e,0x38);foundation::Deallocate_Sized(e,0x38);n->Value=nullptr;Erase_Node(t,n);}
  n=next;
 }
}
}
