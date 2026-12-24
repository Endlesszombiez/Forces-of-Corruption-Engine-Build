#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "hero_clash_types.hpp"
#include "action_runtime.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <memory>
#include <utility>
#include <vector>
namespace engine::modes {
namespace {
using Links=foundation::StringTreeLinks;
using Kind=foundation::Named_Reference_Kind;
struct Text {std::string Value;};
void Reset(Links* h){*h={h,h,h,1,1,{}};}
void Construct(Hero_Clash_Registry& r){auto* h=static_cast<Links*>(foundation::Allocate(0x48));Reset(h);r={h,0,{},0,0};}
void Clear_Tags(Hero_Clash_Registry& r) noexcept {if(!r.Head)return;foundation::Erase_String_Tree_Storage(r.Head->Parent,0x20,0x48);Reset(r.Head);r.Size=0;}
void Clear(Hero_Clash_Registry& r){for(auto** p=r.Types.First;p!=r.Types.Last;++p)if(*p){Destroy_Hero_Clash_Type(**p);foundation::Deallocate_Sized(*p,0x130);*p=nullptr;}r.Types.Last=r.Types.First;Clear_Tags(r);r.Depth=0;}
void Destroy(Hero_Clash_Registry& r){Clear(r);if(r.Types.First)game_stl::Free_Storage(&r.Types);foundation::Deallocate_Sized(r.Head,0x48);r.Head=nullptr;}
struct Owner {Hero_Clash_Registry Value{};Owner(){Construct(Value);}~Owner(){Destroy(Value);}};
Owner& State(){
 // These registries must outlive every registered interior record/action slot.
 foundation::Name_Entry_Registry();foundation::Name_Vector_Registry();foundation::Named_References(Kind::Speech);audio::Sound_References();
 static Owner owner;return owner;
}
Hero_Clash_Tag* Find(Hero_Clash_Registry& r,std::uint32_t key){auto* n=r.Head->Parent;while(!n->IsNil){auto* p=reinterpret_cast<Hero_Clash_Tag*>(n);if(key==p->Key)return p;n=key<p->Key?n->Left:n->Right;}return nullptr;}
void Insert_Tag(Hero_Clash_Registry& r,std::uint32_t key,const std::string& text){
 if(Find(r,key))return;
 auto* n=static_cast<Hero_Clash_Tag*>(foundation::Allocate(0x48));*n={};n->Key=key;game_stl::Construct_Empty(&n->Name);
 try{leaf::Assign_String_TA(&n->Name,text.data(),text.size());}catch(...){game_stl::Tidy(&n->Name);foundation::Deallocate_Sized(n,0x48);throw;}
 auto* parent=r.Head;auto* p=parent->Parent;std::uint32_t left=0;while(!p->IsNil){parent=p;left=key<reinterpret_cast<Hero_Clash_Tag*>(p)->Key;p=left?p->Left:p->Right;}
 struct Position {Links* Parent;std::uint32_t Left,Padding;} position{parent,left,0};n->Links={r.Head,r.Head,r.Head,0,0,{}};leaf::Insert_Tree_Node_QI(&r,&position,n);
}
void Copy_Tags(Hero_Clash_Registry& to,Links* p){if(p->IsNil)return;Copy_Tags(to,p->Left);auto* n=reinterpret_cast<Hero_Clash_Tag*>(p);Insert_Tag(to,n->Key,std::string(n->Name.c_str(),n->Name.Size));Copy_Tags(to,p->Right);}
struct Delete {void operator()(Hero_Clash_Type* p)const{if(p){Destroy_Hero_Clash_Type(*p);foundation::Deallocate_Sized(p,0x130);}}};
using Record=std::unique_ptr<Hero_Clash_Type,Delete>;
Record New(){
 auto* p=static_cast<Hero_Clash_Type*>(foundation::Allocate(0x130));*p={};game_stl::Construct_Empty(&p->Name);p->ClashType=~std::uint32_t{0};for(auto& v:p->FirstAnimations)v=-1;for(auto& v:p->SecondAnimations)v=-1;
 bool vector=false,first=false,second=false;
 try{foundation::Construct_Name_Reference_Vector(&p->Involved,nullptr,false);vector=true;foundation::Construct_Named_Reference(&p->FirstSpeech,Kind::Speech);first=true;foundation::Construct_Named_Reference(&p->SecondSpeech,Kind::Speech);second=true;}
 catch(...){if(second)foundation::Destroy_Named_Reference(&p->SecondSpeech,Kind::Speech);if(first)foundation::Destroy_Named_Reference(&p->FirstSpeech,Kind::Speech);if(vector)foundation::Unregister_Name_Reference_Vector(&p->Involved);foundation::Deallocate_Sized(p,0x130);throw;}
 return Record(p);
}
bool Property(Hero_Clash_Type& record,void* cursor,std::string& key,std::string& value){auto** indexes=static_cast<void**>(foundation::Property_Indexes());const auto& t=foundation::Property_Tables()[1];return leaf::Parse_Named_Property(indexes,&key,&value,&record,t.Data,indexes[1],t.Count,cursor,false);}
void Parse_Nodes(Hero_Clash_Registry& r,Hero_Clash_Type& record,engine_xml::Document& doc){
 do{
 Text key,value;engine_xml::Name(&doc,&key.Value);engine_xml::Text(&doc,&value.Value);
 if(value.Value.size()==3&&std::memcmp(value.Value.c_str(),"TBD",3)==0)Debug_Printf("Warning: HeroClashTypeClass::Parse_Database_Entry() - %s key %s value is TBD.\n",record.Name.c_str(),key.Value.c_str());
 else Property(record,&doc,key.Value,value.Value);
 if(engine_xml::Has_Children(&doc)){
  bool sublist=false;
  if(engine_xml::Lookup(&doc,"SubObjectList",&value.Value)&&value.Value.size()==3&&std::memcmp(value.Value.c_str(),"Yes",3)==0){if(!Property(record,&doc,key.Value,key.Value))Debug_Printf("Warning: HeroClashTypeClass::Parse_Database_Entry() - Unprocessed sub-object list '%s' in object '%s'.\n",key.Value.c_str(),record.Name.c_str());sublist=true;}
  if(!sublist){const auto entered=engine_xml::Enter(&doc);if(static_cast<std::int32_t>(entered)>=0&&entered!=1){++r.Depth;Parse_Nodes(r,record,doc);engine_xml::Leave(&doc);--r.Depth;}}
 }
 if(r.Depth<1)return;
 }while(engine_xml::Next(&doc)==0);
}
void Parse(Hero_Clash_Registry& r,Hero_Clash_Type& record,void* cursor){
 if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);
 struct Restore {Hero_Clash_Registry& Registry;engine_xml::Document& Doc;engine_xml::Node* Selected;std::int32_t Depth;~Restore(){Doc.Selected=Selected;Registry.Depth=Depth;}} restore{r,doc,doc.Selected,r.Depth};
 if(r.Depth==0){Text name,tag;engine_xml::Lookup(&doc,"Name",&name.Value);foundation::Uppercase(name.Value.data());engine_xml::Name(&doc,&tag.Value);foundation::Uppercase(tag.Value.data());
 const auto crc=leaf::crc32_bytes_Entry(tag.Value.c_str(),static_cast<std::uint32_t>(tag.Value.size()),0);leaf::Assign_String_TA(&record.Name,name.Value.c_str(),name.Value.size());Insert_Tag(r,crc,tag.Value);record.Tag=crc;}
 Parse_Nodes(r,record,doc);
}
}
Hero_Clash_Registry* Hero_Clash_Types(){return &State().Value;}
int Initialize_Hero_Clash_Types(){Hero_Clash_Types();return 0;}
void Clear_Hero_Clash_Types(){Clear(*Hero_Clash_Types());}
void Destroy_Hero_Clash_Types(){// Keep the coherent owner reusable across duplicate static exit adapters.
 Clear_Hero_Clash_Types();
}
void Destroy_Hero_Clash_Type(Hero_Clash_Type& r){
 Clear_Action_Objects(r.Actions);if(r.Actions.First)game_stl::Free_Storage(&r.Actions);
 foundation::Destroy_Named_Reference(&r.SecondSpeech,Kind::Speech);foundation::Destroy_Named_Reference(&r.FirstSpeech,Kind::Speech);
 foundation::Destroy_Name_Reference(&r.SecondHero);foundation::Destroy_Name_Reference(&r.FirstHero);foundation::Unregister_Name_Reference_Vector(&r.Involved);
 if(r.Items.First)game_stl::Free_Storage(&r.Items);game_stl::Tidy(&r.Name);
}
void Parse_Hero_Clash_Type(Hero_Clash_Type& r,void* cursor){Parse(*Hero_Clash_Types(),r,cursor);}
bool Load_Hero_Clash_Types(const char* filename){
 if(!filename)return false;
 engine_xml::Document doc;struct Document_Cleanup {engine_xml::Document& Doc;~Document_Cleanup(){engine_xml::Clear(Doc);}} document_cleanup{doc};
 if(static_cast<std::int32_t>(engine_xml::Load(doc,filename,true))<0){Debug_Printf("Error: Can't create hero clash object types from database file %s\n",filename);return false;}
 auto& live=*Hero_Clash_Types();Owner staged;Copy_Tags(staged.Value,live.Head->Parent);std::vector<Record> records;
 do{auto record=New();Parse(staged.Value,*record,&doc);
 if(record->FirstChance+record->SecondChance>1.0f){char message[272];leaf::Format_Narrow_Unbounded_Flagged_IY(message,"Error: (%s) First and Second Hero Win Exchange Chances cannot add up to more than 1.0!\nDefaulting to 30%% win exchange chances for each hero.",record->Name.c_str());leaf::Log_Warn_Message_Popup(message,0,0);record->FirstChance=record->SecondChance=0.3f;}
 records.push_back(std::move(record));
 }while(engine_xml::Next(&doc)==0);
 const auto old=live.Types.First?live.Types.size():0;const auto total=old+records.size();auto** data=static_cast<Hero_Clash_Type**>(game_stl::Allocate_Bytes(total*8));if(old)std::memcpy(data,live.Types.First,old*8);for(std::size_t i=0;i<records.size();++i)data[old+i]=records[i].get();
 if(live.Types.First)game_stl::Free_Storage(&live.Types);live.Types={data,data+total,data+total};std::swap(live.Head,staged.Value.Head);std::swap(live.Size,staged.Value.Size);for(auto& record:records)record.release();return true;
}
}
