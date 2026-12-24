#include "campaign_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
namespace engine::resources {
namespace {
Campaign_Links* New_Head(std::size_t size){
 auto* head=static_cast<Campaign_Links*>(foundation::Allocate(size));
 head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Is_Nil=1;return head;
}
void Reset(Campaign_Tree& tree) noexcept {if(auto* head=tree.Head)head->Left=head->Parent=head->Right=head;tree.Size=0;}
void Erase_Objects(Campaign_Links* link) noexcept {
 while(!link->Is_Nil){Erase_Objects(link->Right);auto* left=link->Left;auto* node=reinterpret_cast<Campaign_Object_Node*>(link);
  if(node->Value){leaf::Destroy_Planner_Members_OH(node->Value);foundation::Deallocate_Sized(node->Value,0x380);}
  foundation::Deallocate_Sized(node,0x30);link=left;
 }
}
struct Global {Campaign_Database Value{};bool Active=false;~Global(){if(Active)Destroy_Campaign_Database(Value);}};
Global& State(){
 // Registered payload members must outlive the manager's automatic cleanup.
 (void)foundation::Name_Entry_Registry();(void)foundation::Name_Vector_Registry();
 static Global state;return state;
}
}
void Construct_Campaign_Database(Campaign_Database& self){
 self={};game_stl::Construct_Empty(&self.Filename);
 try{self.Objects.Head=New_Head(0x30);self.Files.Head=New_Head(0x50);}catch(...){Destroy_Campaign_Database(self);throw;}
}
void Clear_Campaign_Database(Campaign_Database& self) noexcept {
 if(self.Objects.Head)Erase_Objects(self.Objects.Head->Parent);Reset(self.Objects);
 if(self.Files.Head)foundation::Erase_String_Tree50(&self.Files,&self.Files,self.Files.Head->Parent);Reset(self.Files);
 self.Ready=0;self.Filename.Size=0;const_cast<char*>(self.Filename.c_str())[0]=0;
}
void Destroy_Campaign_Database(Campaign_Database& self) noexcept {
 Clear_Campaign_Database(self);foundation::Deallocate_Sized(self.Files.Head,0x50);foundation::Deallocate_Sized(self.Objects.Head,0x30);
 self.Files={};self.Objects={};game_stl::Tidy(&self.Filename);
}
Campaign_Database* Campaigns(){auto& state=State();if(!state.Active){Construct_Campaign_Database(state.Value);state.Active=true;}return &state.Value;}
void Destroy_Campaigns() noexcept {auto& state=State();if(state.Active){Destroy_Campaign_Database(state.Value);state.Active=false;}}
}
