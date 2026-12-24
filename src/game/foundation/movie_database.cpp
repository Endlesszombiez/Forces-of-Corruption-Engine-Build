#include "game/video/playback.hpp"
#include "game/core/debug.hpp"
#include "movie_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/text/text_crawl.hpp"
#include "game/xml/document.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
namespace engine::resources {
namespace {
int parse_depth=0;
using Links=foundation::StringTreeLinks;
void Upper(std::string& text){if(!text.empty())foundation::Uppercase(text.data());}
void Upper_Parsed(std::string& text){if(text.size()<0x400){Upper(text);text.resize(std::strlen(text.c_str()));}}
std::uint32_t Hash(const char* text){return leaf::crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0);}
struct Delete_Record {void operator()(Movie_Definition* p)const noexcept{if(p){Destroy_Movie_Definition(p);foundation::Deallocate_Sized(p,0xd8);}}};
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
void Erase(Links* link) noexcept {
 while(!link->IsNil){Erase(link->Right);auto* left=link->Left;auto* node=reinterpret_cast<Movie_Node*>(link);Delete_Record{}(node->Value);foundation::Deallocate_Sized(node,0x30);link=left;}
}
Movie_Node* Find(Movie_Tree& tree,std::uint32_t key){
 if(!tree.Head)return nullptr;auto* link=tree.Head->Parent;
 while(!link->IsNil){auto* node=reinterpret_cast<Movie_Node*>(link);if(key==node->Key)return node;link=key<node->Key?link->Left:link->Right;}return nullptr;
}
void Insert(Movie_Tree& tree,Movie_Node* node){
 auto* parent=tree.Head;auto* link=parent->Parent;std::uint32_t left=0;
 while(!link->IsNil){parent=link;left=node->Key<reinterpret_cast<Movie_Node*>(link)->Key;link=left?link->Left:link->Right;}
 struct Position{Links* Parent;std::uint32_t Left;}pos{parent,left};
 node->Links={tree.Head,tree.Head,tree.Head,0,0,{}};leaf::Insert_Tree_Node_QI(&tree,&pos,node);
}
struct Global {Movie_Database Value{};bool Active=false;~Global(){if(Active)Destroy_Movie_Database(Value);}};
Global& State(){(void)engine::text::Text_Crawl_Database();static Global state;return state;}
}
int Movie_Parse_Depth() noexcept{return parse_depth;}
void Parse_Movie_Definition(void* self,void* cursor){
 if(!cursor)return;auto& object=*static_cast<Movie_Definition*>(self);auto& doc=*static_cast<engine_xml::Document*>(cursor);
 auto* selected=doc.Selected;const auto depth=parse_depth;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Selected;int Depth;~Restore(){Doc.Selected=Selected;parse_depth=Depth;}}restore{doc,selected,depth};
 if(!parse_depth){std::string name;leaf::Lookup_Text_Attribute_BP(cursor,"Name",&name);Upper_Parsed(name);leaf::Assign_String_TA(&object.Name,name.data(),name.size());}
 for(;;){
  std::string key,value;engine_xml::Name(cursor,&key);engine_xml::Text(cursor,&value);Upper_Parsed(key);Upper_Parsed(value);
  if(!value.empty()){
   if(value=="TBD")Debug_Printf("Warning: BinkMovieClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());
   else if(!static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a40750,0x240,17>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(self),reinterpret_cast<std::uint64_t>(cursor),false)))Debug_Printf("Warning: BinkMovieClass::Parse_Database_Entry() - unprocessed entry %s in object %s.\n",key.c_str(),object.Name.c_str());
  }
  if(engine_xml::Has_Children(cursor)){auto child=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(child)>=0&&child!=1){++parse_depth;Parse_Movie_Definition(self,cursor);engine_xml::Leave(cursor);--parse_depth;}}
  if(parse_depth<=0||engine_xml::Next(cursor)!=0)return;
 }
}
void Destroy_Movie_Definition(void* self) noexcept {
 if(!self)return;auto& object=*static_cast<Movie_Definition*>(self);
 if(object.Crawl)engine::text::Delete_Text_Crawl(object.Crawl,1);object.Crawl=nullptr;
 game_stl::Tidy(&object.Crawl_Name);
 for(int i=4;i>=0;--i)if(object.Events[i].Head){leaf::Destroy_String_Int_List_IL(&object.Events[i]);object.Events[i]={};}
 game_stl::Tidy(&object.File);game_stl::Tidy(&object.Name);
}
void* Construct_Movie_Definition(void* self,void* cursor){
 auto& object=*static_cast<Movie_Definition*>(self);
 game_stl::Construct_Empty(&object.Name);game_stl::Construct_Empty(&object.File);game_stl::Construct_Empty(&object.Crawl_Name);
 for(auto& list:object.Events)list={};object.Crawl=nullptr;
 object.Start=0;object.Commandbar_Offset[0]=object.Commandbar_Offset[1]=0;object.Crawl_Start=0;object.Crawl_End=-1;
 object.Credits=object.Overlay=object.Alpha=object.Pause=object.Clear_Music=object.Cannot_Skip=0;
 try{
  for(auto& list:object.Events){auto* head=static_cast<game_stl::ListNode*>(foundation::Allocate(0x38));head->Next=head->Prev=head;list.Head=head;}
  if(cursor)Parse_Movie_Definition(self,cursor);
  if(object.Crawl_Name.Size){object.Crawl=engine::text::Clone_Text_Crawl(engine::text::Text_Crawl_Database(),object.Crawl_Name);if(!object.Crawl)throw std::runtime_error("Movie references an unavailable text crawl");leaf::Read_Crawl_Words_IN(object.Crawl,nullptr);}
  return self;
 }catch(...){Destroy_Movie_Definition(self);throw;}
}
void Construct_Movie_Database(Movie_Database& self){
 self.Enabled=0;game_stl::Construct_Empty(&self.Filename);self.Objects={};
 auto* head=static_cast<Links*>(foundation::Allocate(0x30));head->Left=head->Parent=head->Right=head;head->Color=1;head->IsNil=1;self.Objects.Head=head;
}
void Clear_Movie_Database(Movie_Database& self) noexcept {
 if(!engine::video::Release_Database(self))return;
 if(auto* head=self.Objects.Head){Erase(head->Parent);head->Left=head->Parent=head->Right=head;}self.Objects.Size=0;
 self.Filename.Size=0;const_cast<char*>(self.Filename.c_str())[0]=0;
}
void Destroy_Movie_Database(Movie_Database& self) noexcept {
 if(!engine::video::Release_Database(self))return;
 Clear_Movie_Database(self);foundation::Deallocate_Sized(self.Objects.Head,0x30);self.Objects={};game_stl::Tidy(&self.Filename);self.Enabled=0;
}
Movie_Database& Movies(){auto& state=State();if(!state.Active){Construct_Movie_Database(state.Value);state.Active=true;}return state.Value;}
void Shutdown_Movies() noexcept {auto& state=State();if(state.Active){if(!engine::video::Release_Database(state.Value))return;Destroy_Movie_Database(state.Value);state.Active=false;}}
Movie_Definition* Find_Movie(Movie_Database& self,const char* name){if(!name||!*name||!self.Objects.Size)return nullptr;std::string upper=name;Upper(upper);auto* node=Find(self.Objects,Hash(upper.c_str()));return node?node->Value:nullptr;}
bool Load_Movies(Movie_Database& self,const game_stl::String& filename){
 // Publish filename before parsing, as the original loader does. Reload appends
 // first-wins CRC entries; cleanup of rejected/unpublished records is a repair.
 if(&filename!=&self.Filename)leaf::Assign_String_TA(&self.Filename,filename.c_str(),filename.Size);
 const std::string path=self.Filename.c_str();
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0)return false;
 do{
  std::string name;leaf::Lookup_Text_Attribute_BP(&doc.Value,"Name",&name);Upper(name);const auto key=Hash(name.c_str());
  std::unique_ptr<void,Free> raw(foundation::Allocate(0xd8));auto* object=static_cast<Movie_Definition*>(Construct_Movie_Definition(raw.get(),&doc.Value));raw.release();std::unique_ptr<Movie_Definition,Delete_Record> pending(object);
  leaf::Assign_String_TA(&object->Name,name.data(),name.size());
  if(!Find(self.Objects,key)){
   if(self.Objects.Size==0x555555555555555ull)throw std::length_error("movie database too long");
   std::unique_ptr<Movie_Node,Free> node(static_cast<Movie_Node*>(foundation::Allocate(0x30)));node->Key=key;node->Value=object;Insert(self.Objects,node.get());node.release();pending.release();
  }
 }while(engine_xml::Next(&doc.Value)==0);
 return true;
}
}
