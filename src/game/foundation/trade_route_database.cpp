#include "game/xml/document.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_api.hpp"
#include <string>
#include <cstring>
#include "trade_route_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
namespace engine::resources {
namespace {
std::int32_t parse_depth=0;
void Parse_Route(TradeRoute& route,engine_xml::Document& doc){
 if(!parse_depth){std::string text;engine_xml::Lookup(&doc,"Name",&text);leaf::Assign_String_TA(&route.Name,text.c_str(),text.size());route.CRC=leaf::crc32_bytes_Entry(text.c_str(),static_cast<std::uint32_t>(text.size()),0);}
 for(;;){
  std::string key,value;engine_xml::Name(&doc,&key);engine_xml::Text(&doc,&value);
  if(!value.empty()){
   if(value=="TBD")Debug_Printf("Warning: TradeRouteClass::Parse_Database_Entry() - %s key %s value is TBD.\n",route.Name.c_str(),key.c_str());
   else {
    auto** indexes=static_cast<void**>(foundation::Property_Indexes());
    if(!leaf::Parse_Named_Property(indexes,&key,&value,&route,foundation::Property_Tables()[11].Data,indexes[11],7,&doc,false))
     Debug_Printf("Warning: TradeRouteClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",key.c_str(),route.Name.c_str());
   }
  }
  if(engine_xml::Has_Children(&doc)){auto kind=engine_xml::Enter(&doc);if(kind>=0&&kind!=1){++parse_depth;Parse_Route(route,doc);engine_xml::Leave(&doc);--parse_depth;}}
  if(parse_depth<1)return;
  if(engine_xml::Next(&doc)!=0)return;
 }
}
template<class T> void Construct_Tree(TradeTree<T>& tree){
 auto* head=static_cast<TradeNode<T>*>(foundation::Allocate(sizeof(TradeNode<T>)));
 head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;
 tree={head,0};
}
template<class T> void Reset_Tree(TradeTree<T>& tree) noexcept {
 if(auto* head=tree.Head){head->Left=head;head->Parent=head;head->Right=head;}tree.Size=0;
}
void Erase_Routes(TradeNode<TradeRoute*>* node) noexcept {
 while(!node->Nil){Erase_Routes(node->Right);auto* left=node->Left;
  if(node->Value){leaf::Destroy_Trade_Route_Data_QM(node->Value);foundation::Deallocate_Sized(node->Value,0x80);}
  foundation::Deallocate_Sized(node,0x30);node=left;
 }
}
struct Global {TradeDatabase Value{};bool Active=false;~Global(){if(Active)Destroy_Trade_Database(Value);}};
Global& State(){static Global state;return state;}
}
std::int32_t Trade_Route_Parse_Depth() noexcept{return parse_depth;}
void Parse_Trade_Route(void* self,void* cursor){
 if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* start=doc.Selected;auto depth=parse_depth;
 try{Parse_Route(*static_cast<TradeRoute*>(self),doc);}catch(...){doc.Selected=start;parse_depth=depth;throw;}
 doc.Selected=start;parse_depth=depth;
}
TradeRoute* New_Trade_Route(void* cursor){
 auto* raw=static_cast<TradeRoute*>(foundation::Allocate(sizeof(TradeRoute)));
 try{return static_cast<TradeRoute*>(Construct_Trade_Route(raw,cursor));}catch(...){foundation::Deallocate_Sized(raw,sizeof(TradeRoute));throw;}
}
void Construct_Trade_Database(TradeDatabase& self){
 self={};game_stl::Construct_Empty(&self.Filename);
 try{Construct_Tree(self.Routes);Construct_Tree(self.Files);}catch(...){Destroy_Trade_Database(self);throw;}
}
void Clear_Trade_Database(TradeDatabase& self) noexcept {
 // Loaded is published at the end of loading; partial owners still require teardown.
 if(self.Routes.Head)Erase_Routes(self.Routes.Head->Parent);Reset_Tree(self.Routes);
 if(self.Files.Head)foundation::Erase_String_Tree50(&self.Files,&self.Files,self.Files.Head->Parent);Reset_Tree(self.Files);
 self.Loaded=0;self.Filename.Size=0;const_cast<char*>(self.Filename.c_str())[0]=0;
}
void Destroy_Trade_Database(TradeDatabase& self) noexcept {
 Clear_Trade_Database(self);foundation::Deallocate_Sized(self.Files.Head,0x50);foundation::Deallocate_Sized(self.Routes.Head,0x30);
 self.Files={};self.Routes={};game_stl::Tidy(&self.Filename);
}
TradeDatabase* Trade_Routes(){auto& self=State();if(!self.Active){Construct_Trade_Database(self.Value);self.Active=true;}return &self.Value;}
void Destroy_Trade_Routes() noexcept {auto& self=State();if(self.Active){Destroy_Trade_Database(self.Value);self.Active=false;}}
}
