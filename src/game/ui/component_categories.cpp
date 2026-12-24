#include "component_categories.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstring>
#include <stdexcept>
namespace engine::ui {
namespace {
Component_Category*& Membership(void* p) noexcept{return *reinterpret_cast<Component_Category**>(static_cast<unsigned char*>(p)+0x90);}
void Link(Component_Category_List& list,Component_Category_Node* node,void* value) noexcept{
 auto* head=list.Head;*node={head,head->Previous,value};head->Previous->Next=node;head->Previous=node;++list.Count;
}
void Unlink(Component_Category_List& list,Component_Category_Node* node) noexcept{node->Previous->Next=node->Next;node->Next->Previous=node->Previous;--list.Count;foundation::Deallocate_Sized(node,0x18);}
void Free(Component_Category* p) noexcept{game_stl::Tidy(&p->Name);foundation::Deallocate_Sized(p->Members.Head,0x18);foundation::Deallocate_Sized(p,0x30);}
void Check(const Component_Category_List& list){if(!list.Head)throw std::logic_error("Unconstructed component category list");if(list.Count==0xaaaaaaaaaaaaaaaULL)throw std::length_error("list too long");}
}
Component_Category_List& Component_Categories(void* p) noexcept{return *reinterpret_cast<Component_Category_List*>(static_cast<unsigned char*>(p)+0x650);}
const char* Component_Category_Name(const void* p) noexcept{
 auto* settings=*reinterpret_cast<const unsigned char* const*>(static_cast<const unsigned char*>(p)+0x80);if(!settings)return nullptr;
 const auto& name=*reinterpret_cast<const game_stl::String*>(settings+0x2c0);return name.Size?name.c_str():nullptr;
}
void Append_Component_Category(void* raw,void* gadget){
 auto& group=*static_cast<Component_Category*>(raw);Check(group.Members);
 auto* node=static_cast<Component_Category_Node*>(foundation::Allocate(0x18));Link(group.Members,node,gadget);Membership(gadget)=&group;
}
void Associate_Component_Category(void* owner,void* gadget){
 const auto* name=Component_Category_Name(gadget);if(!name)return;
 auto& groups=Component_Categories(owner);if(!groups.Head)throw std::logic_error("Unconstructed component category list");
 if(Membership(gadget))throw std::logic_error("Component already belongs to a category");
 for(auto* p=groups.Head->Next;p!=groups.Head;p=p->Next){auto* group=static_cast<Component_Category*>(p->Value);if(std::strcmp(name,group->Name.c_str())==0){Append_Component_Category(group,gadget);return;}}
 Check(groups);
 auto* group=static_cast<Component_Category*>(foundation::Allocate(0x30));group->Members={};game_stl::Construct_Empty(&group->Name);
 Component_Category_Node* outer=nullptr;
 try{
  auto* head=static_cast<Component_Category_Node*>(foundation::Allocate(0x18));*head={head,head,nullptr};group->Members.Head=head;
  leaf::Assign_String_TA(&group->Name,name,std::strlen(name));
  // Stage both list nodes before publishing either membership or category.
  outer=static_cast<Component_Category_Node*>(foundation::Allocate(0x18));
  auto* member=static_cast<Component_Category_Node*>(foundation::Allocate(0x18));
  Link(group->Members,member,gadget);Link(groups,outer,group);Membership(gadget)=group;
 }catch(...){foundation::Deallocate_Sized(outer,0x18);Free(group);throw;}
}
void Detach_Component_Category(void* owner,void* gadget) noexcept{
 auto* group=Membership(gadget);if(!group)return;
 auto& groups=Component_Categories(owner);if(!groups.Head)return;
 for(auto* outer=groups.Head->Next;outer!=groups.Head;outer=outer->Next){if(outer->Value!=group)continue;
  for(auto* p=group->Members.Head->Next;p!=group->Members.Head;p=p->Next)if(p->Value==gadget){Unlink(group->Members,p);Membership(gadget)=nullptr;break;}
  if(!group->Members.Count){Unlink(groups,outer);Free(group);}return;
 }
}
void Clear_Component_Categories(void* owner) noexcept{
 auto& groups=Component_Categories(owner);if(!groups.Head)return;
 while(groups.Head->Next!=groups.Head){auto* outer=groups.Head->Next;auto* group=static_cast<Component_Category*>(outer->Value);
  while(group->Members.Head->Next!=group->Members.Head){auto* p=group->Members.Head->Next;if(p->Value && Membership(p->Value)==group)Membership(p->Value)=nullptr;Unlink(group->Members,p);}
  Unlink(groups,outer);Free(group);
 }
}
}
