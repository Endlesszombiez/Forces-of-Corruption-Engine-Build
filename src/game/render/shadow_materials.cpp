#include "shadow_materials.hpp"
#include "terrain_shadow_resources.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
void Erase(Shadow_Material_Node* node) noexcept {
 while(!node->Nil){Erase(node->Right);auto* next=node->Left;foundation::Deallocate_Sized(node,sizeof(*node));node=next;}
}
struct Store {
 Shadow_Material_Registry Registry{};
 Store(){game_stl::Construct_Empty(&Registry.Name);Construct_Shadow_Materials(Registry);}
 ~Store(){Destroy_Shadow_Materials(Registry);}
};
}
void Construct_Shadow_Materials(Shadow_Material_Registry& s){
 if(s.Head)return;
 auto* head=static_cast<Shadow_Material_Node*>(foundation::Allocate(sizeof(Shadow_Material_Node)));
 head->Left=head->Parent=head->Right=head;head->Color=head->Nil=1;s.Head=head;s.Count=0;
}
Shadow_Material_Registry* Shadow_Materials(){
 // Resources must outlive registry cleanup, including native static teardown.
 Shadow_Resources();static Store state;Construct_Shadow_Materials(state.Registry);return &state.Registry;
}
void Destroy_Shadow_Material(void* self) noexcept {leaf::Tidy_Shadow_Material_Strings(self);}

void Clear_Shadow_Materials(Shadow_Material_Registry& s){
 s.Flags=0;
 for(auto* p=s.Records.First;p!=s.Records.Last;++p){if(*p){Destroy_Shadow_Material(*p);foundation::Deallocate_Sized(*p,sizeof(Shadow_Material));}}
 s.Records.Last=s.Records.First;s.Name.Size=0;const_cast<char*>(s.Name.c_str())[0]=0;
 if(s.Head){Erase(s.Head->Parent);s.Head->Left=s.Head->Parent=s.Head->Right=s.Head;}s.Count=0;
 Reset_Shadow_Resources(Shadow_Resources());
}
void Destroy_Shadow_Materials(Shadow_Material_Registry& s){
 Clear_Shadow_Materials(s);game_stl::Tidy(&s.Name);game_stl::Free_Storage(&s.Records);s.Records={};
 foundation::Deallocate_Sized(s.Head,sizeof(Shadow_Material_Node));s.Head=nullptr;
}
void Insert_Shadow_Material(Shadow_Material_Registry& s,Shadow_Material* item,std::uint32_t hash){
 Construct_Shadow_Materials(s);auto* head=s.Head;auto* node=head->Parent;auto* found=head;
 struct Position{Shadow_Material_Node* Parent;std::uint32_t Left,Padding;} location{head,0,0};
 while(!node->Nil){location.Parent=node;if(hash<=node->Key){found=node;node=node->Left;location.Left=1;}else{node=node->Right;location.Left=0;}}
 struct Free{void operator()(Shadow_Material_Node* p)const noexcept{foundation::Deallocate_Sized(p,sizeof(Shadow_Material_Node));}};
 std::unique_ptr<Shadow_Material_Node,Free> added;
 if(found->Nil||hash<found->Key){
  if(s.Count==0x555555555555555ull)throw std::length_error("Shadow material tree too long");
  added.reset(static_cast<Shadow_Material_Node*>(foundation::Allocate(sizeof(Shadow_Material_Node))));
  added->Key=hash;added->Value=item;added->Left=added->Parent=added->Right=head;added->Color=added->Nil=0;
 }
 if(s.Records.Last!=s.Records.End)*s.Records.Last++=item;
 else leaf::Insert_Qword_SV(&s.Records,s.Records.Last,&item);
 // Native red/black insertion does not allocate or throw after vector publication.
 if(added)leaf::Insert_Tree_Node_QI(&s,&location,added.release());
}
std::int32_t& Shadow_Material_Parse_Depth() noexcept{static thread_local std::int32_t depth=0;return depth;}
}
