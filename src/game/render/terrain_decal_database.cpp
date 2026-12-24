#include "terrain_decal_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <memory>
#include <string>
#include <utility>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::graphics {
namespace {
using Links=foundation::StringTreeLinks;
std::int32_t depth=0;
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Delete_FX {void operator()(Decal_FX_Definition* p)const noexcept{if(p){Tidy_Decal_FX_Definition(p);foundation::Deallocate_Sized(p,0xa0);}}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Manager {Decal_FX_Manager Value{};Manager(){Construct_Decal_FX_Manager(Value);}~Manager(){Destroy_Decal_FX_Manager(Value);}};
struct Global {Decal_FX_Manager Value{};bool Active=false;~Global(){if(Active)Destroy_Decal_FX_Manager(Value);}};
Global& State(){static Global value;return value;}
std::uint32_t Hash(const char* value){std::string name(value);foundation::Uppercase(name.data());return game::crc32_bytes(name.data(),static_cast<std::uint32_t>(name.size()),0);}
Decal_FX_Node* Find(Decal_FX_Tree& tree,std::uint32_t crc){
 auto* p=tree.Head->Parent;while(!p->IsNil){auto* n=reinterpret_cast<Decal_FX_Node*>(p);if(n->CRC==crc)return n;p=crc<n->CRC?p->Left:p->Right;}return nullptr;
}
void Insert(Decal_FX_Tree& tree,Decal_FX_Node* node){
 auto* parent=tree.Head;auto* p=parent->Parent;std::uint32_t left=0;
 while(!p->IsNil){parent=p;left=node->CRC<reinterpret_cast<Decal_FX_Node*>(p)->CRC;p=left?p->Left:p->Right;}
 struct Position{Links* Parent;std::uint32_t Left;} position{parent,left};
 node->Links={tree.Head,tree.Head,tree.Head,0,0,{}};
 leaf::Insert_Tree_Node_QI(&tree,&position,node);
}
void Upper(std::string& s){if(s.size()<1024)foundation::Uppercase(s.data());}
struct Traversal {
 engine_xml::Document& Doc;engine_xml::Node* Start;std::int32_t Depth;bool Done=false;
 ~Traversal(){depth=Depth;if(!Done)Doc.Selected=Start;}
};
}
std::int32_t Decal_FX_Parse_Depth() noexcept{return depth;}
void Construct_Decal_FX_Manager(Decal_FX_Manager& p){
 auto* head=static_cast<Links*>(foundation::Allocate(sizeof(Decal_FX_Node)));
 *head={head,head,head,1,1,{}};
 p.Loaded=0;game_stl::Construct_Empty(&p.Filename);p.Timestamp=0;p.Objects={head,0};
}
void Clear_Decal_FX_Manager(Decal_FX_Manager& p) noexcept{
 auto& tree=p.Objects;
 if(tree.Head){while(tree.Count){auto* node=reinterpret_cast<Decal_FX_Node*>(tree.Head->Left);Delete_FX{}(node->Value);auto* removed=leaf::Extract_Tree_Node_LH(&tree,node);foundation::Deallocate_Sized(removed,0x30);}}
 p.Loaded=0;p.Filename.Size=0;const_cast<char*>(p.Filename.c_str())[0]=0;
}
void Destroy_Decal_FX_Manager(Decal_FX_Manager& p) noexcept{
 Clear_Decal_FX_Manager(p);foundation::Deallocate_Sized(p.Objects.Head,0x30);p.Objects={};game_stl::Tidy(&p.Filename);
}
Decal_FX_Manager& Terrain_Decal_Database(){auto& p=State();if(!p.Active){Construct_Decal_FX_Manager(p.Value);p.Active=true;}return p.Value;}
void Shutdown_Terrain_Decal_Database() noexcept{auto& p=State();if(p.Active){Destroy_Decal_FX_Manager(p.Value);p.Active=false;}}
Decal_FX_Definition* Find_Decal_FX(Decal_FX_Manager& p,const char* name){auto* node=Find(p.Objects,Hash(name));return node?node->Value:nullptr;}
void Parse_Decal_FX_Definition(void* raw,void* cursor){
 if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);Traversal guard{doc,doc.Selected,depth};
 auto& p=*static_cast<Decal_FX_Definition*>(raw);
 if(depth==0){std::string name;engine_xml::Lookup(cursor,"name",&name);Upper(name);leaf::Assign_String_TA(&p.Name,name.data(),name.size());}
 do {
  std::string key,value;engine_xml::Name(cursor,&key);Upper(key);engine_xml::Text(cursor,&value);Upper(value);
  if(!value.empty()){
   if(value=="TBD")Debug_Printf("Warning: SurfaceFXEventClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());
   else {auto* indexes=static_cast<void**>(foundation::Property_Indexes());if(!leaf::Parse_Named_Property(indexes,&key,&value,raw,foundation::Property_Tables()[3].Data,indexes[3],11,cursor,0))Debug_Printf("Warning: TerrainDecalFXClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",key.c_str(),p.Name.c_str());}
  }
  if(engine_xml::Has_Children(cursor)){
   struct Child {engine_xml::Document& Doc;engine_xml::Node* Parent;int Depth;~Child(){Doc.Selected=Parent;depth=Depth;}} child{doc,doc.Selected,depth};
   const auto status=static_cast<std::int32_t>(engine_xml::Enter(cursor));if(status>=0 && status!=1){++depth;Parse_Decal_FX_Definition(raw,cursor);}
  }
  if(depth<1){guard.Done=true;return;}
  if(engine_xml::Next(cursor)!=0){guard.Done=true;return;}
 }while(true);
}
bool Load_Decal_FX_Database(Decal_FX_Manager& target,const game_stl::String& filename){
 // Native failure publishes the attempted filename while retaining prior entries.
 const std::string path(filename.c_str(),filename.Size);leaf::Assign_String_TA(&target.Filename,path.data(),path.size());
 Document doc;if(engine_xml::Load(doc.Value,path,true))return false;
 Manager stage;
 const auto& nodes=doc.Value.Root->Children;
 for(int i=0;i<nodes.ActiveCount;++i){
  doc.Value.Selected=nodes.Vector[i];std::string name;engine_xml::Lookup(&doc.Value,"Name",&name);foundation::Uppercase(name.data());
  std::unique_ptr<void,Free> raw(foundation::Allocate(sizeof(Decal_FX_Definition)));
  auto* result=static_cast<Decal_FX_Definition*>(leaf::Construct_Decal_FX_VW(raw.get(),&doc.Value));raw.release();std::unique_ptr<Decal_FX_Definition,Delete_FX> value(result);
  leaf::Assign_String_TA(&value->Name,name.data(),name.size());const auto crc=game::crc32_bytes(name.data(),static_cast<std::uint32_t>(name.size()),0);
  if(Find(target.Objects,crc)||Find(stage.Value.Objects,crc))continue;
  std::unique_ptr<Decal_FX_Node,Free> node(static_cast<Decal_FX_Node*>(foundation::Allocate(sizeof(Decal_FX_Node))));node->CRC=crc;node->Value=value.get();Insert(stage.Value.Objects,node.get());value.release();node.release();
 }
 // All parsing/allocations precede publication. Transfer already-owned nodes.
 while(stage.Value.Objects.Count){auto* node=reinterpret_cast<Decal_FX_Node*>(stage.Value.Objects.Head->Left);leaf::Extract_Tree_Node_LH(&stage.Value.Objects,node);Insert(target.Objects,node);}
 return true;
}
}
