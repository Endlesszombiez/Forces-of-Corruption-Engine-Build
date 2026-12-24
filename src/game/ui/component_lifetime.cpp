#include "game/io/dynamic_vector.hpp"
#include "game/render/ref_count.hpp"
#include "component_lifetime.hpp"
#include "component_tables.hpp"
#include "component_categories.hpp"
#include "command_bar_runtime.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
namespace engine::ui {
void Destroy_Component(void* p,std::size_t allocation_size){
 if(!p)return;auto kind=Component_Table_Kind(p);auto** table=Component_Table(kind);
 try{
  // These are resource cleanup slots, not deleting destructors. The native caller supplies no used extra arguments.
  reinterpret_cast<void(*)(void*)>(table[0])(p);
  if(kind==Component_Kind::TextButton)leaf::Destroy_Text_Button_VM(p);
  else if(kind==Component_Kind::Button)leaf::ButtonComponent_Destroy_PS(p);
  else if(kind==Component_Kind::Icon)leaf::IconComponentClass_Destroy_OY(p);
  else {
   if(kind==Component_Kind::Bar){
    // Ordinary slot0 only resets list membership; full destruction also retires
    // the six inline quad copies retained by style/selection setters.
    for(unsigned offset=0xf8;offset<0x2d8;offset+=0x50){auto& ref=*reinterpret_cast<RefCountClass**>(static_cast<unsigned char*>(p)+offset+0x40);if(ref){engine::graphics::Release_Owned_Render_Reference(ref);ref=nullptr;}}
    for(unsigned offset:{0xc8u,0xe0u}){auto** vector=reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(p)+offset);if(vector[0])game_stl::Deallocate_Bytes(vector[0],static_cast<std::uint64_t>(vector[2]-vector[0]));vector[0]=vector[1]=vector[2]=nullptr;}}
   leaf::BaseComponent_Destroy_SF(p);
  }
 }catch(...){Install_Component_Table(p,kind);throw;}
 foundation::Deallocate_Sized(p,allocation_size?allocation_size:Component_Allocation_Size(kind));
}
void Clear_Objective_Widgets(void* owner){
 auto& widgets=*reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<unsigned char*>(owner)+0x20f0);
 for(std::int32_t i=0;i<widgets.ActiveCount;++i)if(auto* widget=widgets.Vector[i]){
  Destroy_Component(widget);widgets.Vector[i]=nullptr;
 }
 widgets.ActiveCount=0;
}
void Clear_Component_Payloads(void* owner){
 struct Node {Node* Left;Node* Parent;Node* Right;unsigned char Color,Nil,Padding[6];unsigned Key,Padding24;void* Value;};
 static_assert(sizeof(Node)==0x30);
 // Revoke component borrowers before retiring their owning tree.
 *reinterpret_cast<void**>(static_cast<unsigned char*>(owner)+0x2160)=nullptr;
 *reinterpret_cast<std::int32_t*>(static_cast<unsigned char*>(owner)+0x2178)=0;
 Clear_Named_Bindings();
 auto* head=*reinterpret_cast<Node**>(static_cast<unsigned char*>(owner)+0x640);if(!head)return;
 auto retire=[&](auto&& recurse,Node* p)->void{if(p->Nil)return;recurse(recurse,p->Left);recurse(recurse,p->Right);if(p->Value){Destroy_Component(p->Value);p->Value=nullptr;}};
 retire(retire,head->Parent);Clear_Component_Categories(owner);
 foundation::Erase_Trivial_Tree_Storage(head->Parent,0x30);head->Left=head->Parent=head->Right=head;
 *reinterpret_cast<std::uint64_t*>(static_cast<unsigned char*>(owner)+0x648)=0;
}
}
