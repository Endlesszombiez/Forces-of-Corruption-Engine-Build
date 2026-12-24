#include "trade_routes.hpp"
#include "line_sub.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <exception>
#include <string>
#include <utility>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::graphics {
namespace {
using Links=foundation::StringTreeLinks;
std::int32_t depth=0;Trade_Line_Style* current=nullptr;
void Upper(std::string& text){if(text.size()<0x400)foundation::Uppercase(text.data());}
Trade_Line_Node* Find(Trade_Line_Tree& tree,std::uint32_t crc){auto* p=tree.Head->Parent;while(!p->IsNil){auto* n=reinterpret_cast<Trade_Line_Node*>(p);if(n->CRC==crc)return n;p=crc<n->CRC?p->Left:p->Right;}return nullptr;}
void Insert(Trade_Line_Tree& tree,Trade_Line_Node* node){
 auto* parent=tree.Head;auto* p=parent->Parent;std::uint32_t left=0;
 while(!p->IsNil){parent=p;left=node->CRC<reinterpret_cast<Trade_Line_Node*>(p)->CRC;p=left?p->Left:p->Right;}
 struct Position{Links* Parent;std::uint32_t Left;} position{parent,left};node->Links={tree.Head,tree.Head,tree.Head,0,0,{}};leaf::Insert_Tree_Node_QI(&tree,&position,node);
}
void Parse(Trade_Line& self,engine_xml::Document& doc){
 if(depth==0){std::string name;engine_xml::Lookup(&doc,"Name",&name);Upper(name);leaf::Assign_String_TA(&self.Name,name.data(),name.size());current=nullptr;}
 do {
  std::string name,value;engine_xml::Name(&doc,&name);Upper(name);
  if(name=="SETTINGS_FOR_FACTION"){
   engine_xml::Lookup(&doc,"Name",&value);Upper(value);unsigned index=2;
   if(value=="ENEMY")index=0;else if(value=="ALLY")index=1;else if(value=="GOOD")index=3;else if(value=="EVIL")index=4;else if(value=="CORRUPT")index=5;
   current=&self.Styles[index];current->Scalars[0]=index;
  }else{
   engine_xml::Text(&doc,&value);Upper(value);
   if(current&&!value.empty()){
    if(value=="TBD")Debug_Printf("Warning: TradeRouteLineClass::Parse_Database_Entry() - key %s value is TBD.\n",name.c_str());
    else {auto* indexes=static_cast<void**>(foundation::Property_Indexes());if(!leaf::Parse_Named_Property(indexes,&name,&value,current,foundation::Property_Tables()[12].Data,indexes[12],6,&doc,false))Debug_Printf("Warning: TradeRouteLineClass::Parse_Database_Entry() - Unprocessed entry '%s' in TradeRouteLineClass object.\n",name.c_str());}
   }
  }
  if(engine_xml::Has_Children(&doc)){
   auto* parent=doc.Selected;const auto saved=depth;
   try{const auto status=static_cast<std::int32_t>(engine_xml::Enter(&doc));if(status>=0&&status!=1){++depth;Parse(self,doc);}}
   catch(...){doc.Selected=parent;depth=saved;throw;}
   doc.Selected=parent;depth=saved;
  }
  if(depth==0)return;
 }while(!engine_xml::Next(&doc));
}
struct Stage {Stage* Next;Trade_Line* Entry;Trade_Line_Node* Node;Trade_Line_Node* Destination;std::uint32_t CRC;bool Built,Keep;};
struct Load {Load* Next;Trade_Line_Manager* Owner;Stage* Entries;};
Load* pending=nullptr;
void Drain(Load& load){while(load.Entries){auto* s=load.Entries;if(s->Entry){if(s->Built)leaf::Destroy_Trade_Route_Line_NU(s->Entry);foundation::Deallocate_Sized(s->Entry,0x3c8);s->Entry=nullptr;}if(s->Node)foundation::Deallocate_Sized(s->Node,0x30);load.Entries=s->Next;foundation::Deallocate_Sized(s,sizeof(Stage));}}
void Finish(Load* load){Drain(*load);auto** at=&pending;while(*at!=load)at=&(*at)->Next;*at=load->Next;foundation::Deallocate_Sized(load,sizeof(Load));}
struct Global {Trade_Line_Manager Value{};bool Active=false;~Global(){if(Active)Destroy_Trade_Line_Manager(Value);}};
Global& State(){static Global p;return p;}
struct Filename {game_stl::String Value;Filename(){game_stl::Construct_Empty(&Value);}~Filename(){game_stl::Tidy(&Value);}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
// Only authored definition storage changes; runtime holder and interior Current
// keep their identity, as do Scene,Alpha and visibility through the holder/tail.
void Swap_Definition(Trade_Line& a,Trade_Line& b) noexcept{
 unsigned char temporary[0x3b0];std::memcpy(temporary,&a,sizeof temporary);std::memcpy(&a,&b,sizeof temporary);std::memcpy(&b,temporary,sizeof temporary);
}
}
void Initialize_Trade_Line_Storage(void* raw) noexcept{
 auto& p=*static_cast<Trade_Line*>(raw);std::memset(&p,0,sizeof p);
 for(auto& s:p.Styles){game_stl::Construct_Empty(&s.Blend);game_stl::Construct_Empty(&s.Texture);game_stl::Construct_Empty(&s.Spark);}
 game_stl::Construct_Empty(&p.Name);game_stl::Construct_Empty(&p.Text);p.Kind=2;
}
void* Construct_Trade_Line(void* raw,void* cursor){
 Initialize_Trade_Line_Storage(raw);auto& p=*static_cast<Trade_Line*>(raw);
 try{
  for(auto& style:p.Styles)leaf::Initialize_Effect_Defaults_TF(&style);
  if(cursor)leaf::Parse_Trade_Route_Line_Entry_VP(raw,cursor);
  void* holder=foundation::Allocate(0x20);
  try{leaf::Construct_Line_Holder_OY(holder,0);}catch(...){foundation::Deallocate_Sized(holder,0x20);throw;}
  p.Holder=holder;return raw;
 }catch(...){leaf::Destroy_Trade_Route_Line_NU(raw);throw;}
}
void* Allocate_Trade_Line_Copy(void* source){auto* raw=foundation::Allocate(0x3c8);try{return leaf::Copy_Effect_Settings_TT(raw,source);}catch(...){foundation::Deallocate_Sized(raw,0x3c8);throw;}}
void Parse_Trade_Line(void* raw,void* cursor){
 if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* start=doc.Selected;const auto saved=depth;auto* setting=current;
 try{Parse(*static_cast<Trade_Line*>(raw),doc);}catch(...){depth=saved;current=setting;doc.Selected=start;throw;}
 depth=saved;current=setting;
}
std::int32_t Trade_Line_Parse_Depth() noexcept{return depth;}
const void* Trade_Line_Parse_Current() noexcept{return current;}
void Construct_Trade_Line_Manager(Trade_Line_Manager& p){auto* head=static_cast<Links*>(foundation::Allocate(0x30));*head={head,head,head,1,1,{}};p.Loaded=0;game_stl::Construct_Empty(&p.Filename);p.Timestamp=0;p.Objects={head,0};}
void Drain_Pending_Trade_Line_Loads(){while(pending)Finish(pending);Drain_Pending_Line_Clones();}
void Clear_Trade_Line_Manager(Trade_Line_Manager& p){
 Drain_Pending_Trade_Line_Loads();p.Loaded=0;auto& tree=p.Objects;
 if(tree.Head)while(tree.Count){auto* n=reinterpret_cast<Trade_Line_Node*>(tree.Head->Left);if(n->Value){leaf::Destroy_Trade_Route_Line_NU(n->Value);foundation::Deallocate_Sized(n->Value,0x3c8);n->Value=nullptr;}foundation::Deallocate_Sized(leaf::Extract_Tree_Node_LH(&tree,n),0x30);}
 p.Filename.Size=0;const_cast<char*>(p.Filename.c_str())[0]=0;
}
void Destroy_Trade_Line_Manager(Trade_Line_Manager& p){Clear_Trade_Line_Manager(p);foundation::Deallocate_Sized(p.Objects.Head,0x30);p.Objects={};game_stl::Tidy(&p.Filename);}
Trade_Line_Manager& Trade_Line_Database(){auto& p=State();if(!p.Active){Construct_Trade_Line_Manager(p.Value);p.Active=true;}return p.Value;}
void Initialize_Trade_Line_Database(){(void)Trade_Line_Database();}
void Shutdown_Trade_Line_Database(){auto& p=State();if(p.Active){Destroy_Trade_Line_Manager(p.Value);p.Active=false;}}
bool Load_Trade_Line_Database(Trade_Line_Manager& self,const game_stl::String& filename,bool update){
 Drain_Pending_Trade_Line_Loads();Filename name;leaf::Assign_String_TA(&name.Value,filename.c_str(),filename.Size);const std::string path(name.Value.c_str(),name.Value.Size);auto timestamp=self.Timestamp;
 Debug_Printf("Creating objects from TradeRouteLine database file %s...\n",path.c_str());
 if(update){bool newer=false;{FileClass file(path.c_str());if(file.FileClass::Open(0,false)==1){auto date=file.FileClass::Get_Date_Time();if(timestamp<date){timestamp=date;newer=true;}file.FileClass::Close();}}
  if(!newer){std::swap(self.Filename,name.Value);self.Loaded=1;return true;}
 }
 Document document;if(static_cast<std::int32_t>(engine_xml::Load(document.Value,path,true))<0){Debug_Printf("Error: Can't create TradeRoute Lines from database file %s\n",path.c_str());return false;}
 auto* load=static_cast<Load*>(foundation::Allocate(sizeof(Load)));*load={pending,&self,nullptr};pending=load;
 try{
  do{
   std::string key;engine_xml::Lookup(&document.Value,"Name",&key);foundation::Uppercase(key.data());auto crc=game::crc32_bytes(key.data(),static_cast<std::uint32_t>(key.size()),0);
   auto* stage=static_cast<Stage*>(foundation::Allocate(sizeof(Stage)));*stage={load->Entries,nullptr,nullptr,Find(self.Objects,crc),crc,false,true};load->Entries=stage;
   stage->Entry=static_cast<Trade_Line*>(foundation::Allocate(0x3c8));Construct_Trade_Line(stage->Entry,&document.Value);stage->Built=true;leaf::Assign_String_TA(&stage->Entry->Name,key.data(),key.size());
   for(auto* earlier=stage->Next;earlier;earlier=earlier->Next)if(earlier->Keep&&earlier->CRC==crc){if(update)earlier->Keep=false;else stage->Keep=false;break;}
  }while(!engine_xml::Next(&document.Value));
  for(auto* s=load->Entries;s;s=s->Next){
   if(s->Keep&&!s->Destination){s->Node=static_cast<Trade_Line_Node*>(foundation::Allocate(0x30));s->Node->CRC=s->CRC;s->Node->Value=update?nullptr:s->Entry;}
   if(update||!s->Keep||s->Destination){if(s->Entry->Holder){leaf::Delete_Line_Holder_PG(s->Entry->Holder,1);s->Entry->Holder=nullptr;}}
  }
  // All allocations and throwing retirement finish before publication.
  for(auto* s=load->Entries;s;s=s->Next)if(s->Keep){
   if(update&&s->Destination&&s->Destination->Value)Swap_Definition(*s->Destination->Value,*s->Entry);
   if(s->Node){Insert(self.Objects,s->Node);s->Node=nullptr;if(!update){s->Entry=nullptr;s->Built=false;}}
  }
  std::swap(self.Filename,name.Value);self.Timestamp=timestamp;self.Loaded=1;Finish(load);return true;
 }catch(...){auto failure=std::current_exception();Finish(load);std::rethrow_exception(failure);}
}
}
