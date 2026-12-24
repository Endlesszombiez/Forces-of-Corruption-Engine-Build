#include "hardpoint_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/io/file_class.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::resources {
namespace {
using Links=foundation::StringTreeLinks;
std::int32_t depth=0;
struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}explicit Text(const std::string& s):Text(){leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Delete {void operator()(Hardpoint_Record* p)const noexcept{if(p){Destroy_Hardpoint_Record(*p);foundation::Deallocate_Sized(p,0x4d0);}}};
using Record=std::unique_ptr<Hardpoint_Record,Delete>;
Record New(void* cursor){auto* raw=static_cast<Hardpoint_Record*>(foundation::Allocate(0x4d0));try{leaf::Construct_Hardpoint_WN(raw,cursor);}catch(...){foundation::Deallocate_Sized(raw,0x4d0);throw;}return Record(raw);}
void Copy_String(game_stl::String& to,const game_stl::String& from){leaf::Assign_String_TA(&to,from.c_str(),from.Size);}
void Copy_Record(Hardpoint_Record& to,const Hardpoint_Record& from){
 Copy_String(to.Name,from.Name);Copy_String(to.TypeName,from.TypeName);for(unsigned i=0;i<13;++i)Copy_String(to.Names[i],from.Names[i]);
 Copy_String(to.CategoryName,from.CategoryName);Copy_String(to.Text450,from.Text450);Copy_String(to.Text480,from.Text480);
 foundation::Assign_Name_Reference(&to.Pair208,&from.Pair208);foundation::Assign_Name_Reference(&to.Pair218,&from.Pair218);foundation::Assign_Name_Reference(&to.Pair438,&from.Pair438);
 // Reuse the existing linked-after-allocation list append. Each prefix is owned.
 for(auto* n=from.Entries.Head->Next;n!=from.Entries.Head;n=n->Next)leaf::Append_Pair16_IL(&to.Entries,reinterpret_cast<const char*>(n)+0x10);
 auto* vector=reinterpret_cast<DynamicVectorClass<std::string>*>(&to.Categories);
 foundation::set_string_vector_capacity(vector,static_cast<std::uint32_t>(from.Categories.VectorMax),0,0);
 for(int i=0;i<from.Categories.ActiveCount;++i)Copy_String(to.Categories.Vector[i],from.Categories.Vector[i]);to.Categories.ActiveCount=from.Categories.ActiveCount;
 // These intervals contain only scalar fields and borrowed pointers.
 for(auto span:{std::pair<std::size_t,std::size_t>{0x20,0x28},{0x48,0x60},{0x200,0x208},{0x228,0x3e0},{0x408,0x410},{0x430,0x438},{0x448,0x450},{0x470,0x480},{0x4a0,0x4d0}})
  std::memcpy(reinterpret_cast<char*>(&to)+span.first,reinterpret_cast<const char*>(&from)+span.first,span.second-span.first);
}
void Exchange(Hardpoint_Record& a,Hardpoint_Record& b,DynamicVectorClass<void*>* registry) noexcept{
 // Registration follows payload ownership,including an empty slot on one side.
 for(int i=0;i<registry->ActiveCount;++i){auto*& p=registry->Vector[i];if(p==&a.Pair208)p=&b.Pair208;else if(p==&b.Pair208)p=&a.Pair208;else if(p==&a.Pair218)p=&b.Pair218;else if(p==&b.Pair218)p=&a.Pair218;else if(p==&a.Pair438)p=&b.Pair438;else if(p==&b.Pair438)p=&a.Pair438;}
 std::swap(a,b);
}
template<class T> void Construct_Tree(Hardpoint_Tree<T>& tree){auto* head=static_cast<Links*>(foundation::Allocate(sizeof(Hardpoint_Node<T>)));*head={head,head,head,1,1,{}};tree={head,0};}
template<class T> Hardpoint_Node<T>* Find(Hardpoint_Tree<T>& tree,std::uint32_t key){auto* n=tree.Head->Parent;while(!n->IsNil){auto* p=reinterpret_cast<Hardpoint_Node<T>*>(n);if(key==p->Key)return p;n=key<p->Key?n->Left:n->Right;}return nullptr;}
template<class T> Hardpoint_Node<T>* Insert(Hardpoint_Tree<T>& tree,std::uint32_t key){
 if(auto* p=Find(tree,key))return p;
 auto* n=static_cast<Hardpoint_Node<T>*>(foundation::Allocate(sizeof(Hardpoint_Node<T>)));*n={};n->Key=key;
 if constexpr(sizeof(T)==sizeof(Hardpoint_File))game_stl::Construct_Empty(&n->Value.Filename);
 auto* parent=tree.Head;auto* p=parent->Parent;std::uint32_t left=0;while(!p->IsNil){parent=p;left=key<reinterpret_cast<Hardpoint_Node<T>*>(p)->Key;p=left?p->Left:p->Right;}
 struct Position {Links* Parent;std::uint32_t Left,Padding;} position{parent,left,0};n->Links={tree.Head,tree.Head,tree.Head,0,0,{}};
 leaf::Insert_Tree_Node_QI(&tree,&position,n);return n;
}
Links* Next(Links* n){if(!n->Right->IsNil){n=n->Right;while(!n->Left->IsNil)n=n->Left;return n;}auto* p=n->Parent;while(!p->IsNil&&n==p->Right){n=p;p=p->Parent;}return p;}
void Reset(Links* head){*head={head,head,head,1,1,{}};}
void Clear_Files(Hardpoint_Tree<Hardpoint_File>& tree)noexcept{if(!tree.Head)return;foundation::Erase_String_Tree50(&tree,&tree,tree.Head->Parent);Reset(tree.Head);tree.Size=0;}
void Clear_Index(Hardpoint_Tree<Hardpoint_Record*>& tree)noexcept{if(!tree.Head)return;foundation::Erase_Trivial_Tree_Storage(tree.Head->Parent,0x30);Reset(tree.Head);tree.Size=0;}
struct Stage {Hardpoint_Manager Value{};Stage(){Construct_Hardpoint_Manager(Value);}~Stage(){Clear_Index(Value.Objects);Destroy_Hardpoint_Manager(Value);}};
struct Global {Hardpoint_Manager Value{};bool Active=false;~Global(){if(Active)Destroy_Hardpoint_Manager(Value);}};
Global& State(){static Global value;return value;}
std::uint32_t Hash(const std::string& s){return game::crc32_bytes(s.data(),static_cast<std::uint32_t>(s.size()),0);}
std::string Path(const game_stl::String& s){return ".\\Data\\XML\\"+std::string(s.c_str(),s.Size);}
void Parse_Node(Hardpoint_Record& record,engine_xml::Document& doc){
 std::string name,text;engine_xml::Name(&doc,&name);engine_xml::Text(&doc,&text);
 if(!text.empty()){
  if(text=="TBD")Debug_Printf("Warning: HardPointDataClass::Parse_Database_Entry() - %s key %s value is TBD.\n",record.Name.c_str(),name.c_str());
  else{auto** indexes=static_cast<void**>(foundation::Property_Indexes());if(!leaf::Parse_Named_Property(indexes,&name,&text,&record,foundation::Property_Tables()[16].Data,indexes[16],62,&doc,0))Debug_Printf("Warning: HardPointDataClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",name.c_str(),record.Name.c_str());}
 }
 if(!engine_xml::Enter(&doc)){++depth;do{Parse_Node(record,doc);}while(!engine_xml::Next(&doc));engine_xml::Leave(&doc);--depth;}
}
}
std::int32_t Hardpoint_Parse_Depth() noexcept{return depth;}
void Parse_Hardpoint_Record(Hardpoint_Record& record,void* cursor){
 if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* start=doc.Selected;const auto oldDepth=depth;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Start;int Depth;~Restore(){Doc.Selected=Start;depth=Depth;}} restore{doc,start,oldDepth};
 if(!depth){std::string name;engine_xml::Lookup(&doc,"Name",&name);leaf::Assign_String_TA(&record.Name,name.data(),name.size());record.NameFlags=Hash(name);}
 Parse_Node(record,doc);
}
void Destroy_Hardpoint_Record(Hardpoint_Record& r)noexcept{
 game_stl::Tidy(&r.Text480);game_stl::Tidy(&r.Text450);foundation::Destroy_Name_Reference(&r.Pair438);r.Pair438.Value=nullptr;game_stl::Tidy(&r.CategoryName);
 modes::Install_Vector_Table(&r.Categories,modes::Vector_Kind::Strings);foundation::clear_string_vector(reinterpret_cast<DynamicVectorClass<std::string>*>(&r.Categories));
 if(r.Entries.Head){leaf::Clear_List32_QE(&r.Entries);foundation::Deallocate_Sized(r.Entries.Head,0x20);r.Entries={};}
 foundation::Destroy_Name_Reference(&r.Pair218);foundation::Destroy_Name_Reference(&r.Pair208);r.Pair208.Value=r.Pair218.Value=nullptr;
 for(unsigned i=13;i;--i)game_stl::Tidy(&r.Names[i-1]);game_stl::Tidy(&r.TypeName);game_stl::Tidy(&r.Name);
}
void Assign_Hardpoint_Record(Hardpoint_Record& to,const Hardpoint_Record& from){if(&to==&from)return;auto fresh=New(nullptr);Copy_Record(*fresh,from);auto* registry=foundation::Name_Entry_Registry();Exchange(to,*fresh,registry);}
void Construct_Hardpoint_Manager(Hardpoint_Manager& p){p={};game_stl::Construct_Empty(&p.Filename);try{Construct_Tree(p.Objects);Construct_Tree(p.Files);}catch(...){Destroy_Hardpoint_Manager(p);throw;}}
void Clear_Hardpoint_Manager(Hardpoint_Manager& p)noexcept{
 if(p.Objects.Head){for(auto* n=p.Objects.Head->Left;n!=p.Objects.Head;n=Next(n)){auto& value=reinterpret_cast<Hardpoint_Node<Hardpoint_Record*>*>(n)->Value;Delete{}(value);value=nullptr;}Clear_Index(p.Objects);}
 Clear_Files(p.Files);game_stl::Tidy(&p.Filename);game_stl::Construct_Empty(&p.Filename);p.Loaded=0;
}
void Destroy_Hardpoint_Manager(Hardpoint_Manager& p)noexcept{Clear_Hardpoint_Manager(p);foundation::Deallocate_Sized(p.Files.Head,0x50);foundation::Deallocate_Sized(p.Objects.Head,0x30);p.Files={};p.Objects={};}
Hardpoint_Manager* Hardpoints(){foundation::Name_Entry_Registry();auto& s=State();if(!s.Active){Construct_Hardpoint_Manager(s.Value);s.Active=true;}return &s.Value;}
void Destroy_Hardpoints()noexcept{auto& s=State();if(s.Active){Destroy_Hardpoint_Manager(s.Value);s.Active=false;}}
bool Load_Hardpoint_Database(Hardpoint_Manager& self,const game_stl::String& filename,bool reload){
 if(!filename.Size)return false;Text name(std::string(filename.c_str(),filename.Size));Stage stage;auto& out=stage.Value;
 Debug_Printf("Creating hardpoints from XML database file %s...\n",name.Value.c_str());
 if(!reload){Document manifest;if(static_cast<std::int32_t>(engine_xml::Load(manifest.Value,name.Value.c_str(),true))<0)return false;
  do{std::string text;engine_xml::Text(&manifest.Value,&text);Text file(text);auto path=Path(file.Value);FileClass input(path);
   if(!input.FileClass::Open(0,false)){Debug_Printf("Error: Unable to open XML file '%s'\n",path.c_str());continue;}
   auto* node=Insert(out.Files,Hash(text));Copy_String(node->Value.Filename,file.Value);node->Value.Timestamp=input.FileClass::Get_Date_Time();input.FileClass::Close();
  }while(!engine_xml::Next(&manifest.Value));
 }else for(auto* n=self.Files.Head->Left;n!=self.Files.Head;n=Next(n)){auto* source=reinterpret_cast<Hardpoint_Node<Hardpoint_File>*>(n);auto* node=Insert(out.Files,source->Key);Copy_String(node->Value.Filename,source->Value.Filename);node->Value.Timestamp=source->Value.Timestamp;}
 for(auto* n=self.Objects.Head->Left;n!=self.Objects.Head;n=Next(n)){auto* source=reinterpret_cast<Hardpoint_Node<Hardpoint_Record*>*>(n);Insert(out.Objects,source->Key)->Value=source->Value;}
 struct Change {Record Value;Hardpoint_Record* Live;Hardpoint_Node<Hardpoint_Record*>* Node;};std::vector<Change> changes;
 for(auto* n=out.Files.Head->Left;n!=out.Files.Head;n=Next(n)){
  auto& file=reinterpret_cast<Hardpoint_Node<Hardpoint_File>*>(n)->Value;auto timestamp=file.Timestamp;bool changed=!reload;auto path=Path(file.Filename);
  if(reload){FileClass input(path);if(input.FileClass::Open(0,false)){const auto current=input.FileClass::Get_Date_Time();if(current>timestamp){timestamp=current;changed=true;}input.FileClass::Close();}}
  if(!changed)continue;Document document;if(static_cast<std::int32_t>(engine_xml::Load(document.Value,path,true))<0){Debug_Printf("Error: Can't create hardpoints from database file %s\n",path.c_str());return false;}
  do{auto record=New(&document.Value);std::string canonical(record->Name.c_str(),record->Name.Size);foundation::Uppercase(canonical.data());leaf::Assign_String_TA(&record->Name,canonical.data(),canonical.size());record->NameFlags=Hash(canonical);
   auto* node=Insert(out.Objects,record->NameFlags);bool found=false;for(auto& change:changes)if(change.Node==node){change.Value=std::move(record);found=true;break;}
   if(!found){changes.push_back({std::move(record),node->Value,node});}
  }while(!engine_xml::Next(&document.Value));file.Timestamp=timestamp;
 }
 // Publication and displaced-owner destruction perform no allocation.
 auto* registry=foundation::Name_Entry_Registry();
 for(auto& change:changes){if(change.Live){Exchange(*change.Live,*change.Value,registry);std::swap(change.Live->Name,change.Value->Name);std::swap(change.Live->NameFlags,change.Value->NameFlags);change.Node->Value=change.Live;}else change.Node->Value=change.Value.release();}
 std::swap(self.Objects,out.Objects);std::swap(self.Files,out.Files);std::swap(self.Filename,name.Value);self.Loaded=1;return true;
}
}
