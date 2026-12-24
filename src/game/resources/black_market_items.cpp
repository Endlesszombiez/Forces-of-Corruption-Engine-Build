#include "black_market_items.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/xml/document.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/core/debug.hpp"
#include <algorithm>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::resources {
namespace {
constinit Black_Market_List items{};constinit bool ready=false,busy=false,registered=false;int depth=0;
struct Guard{Guard(){if(busy)throw std::logic_error("Reentrant Black Market item mutation");busy=true;}~Guard(){busy=false;}};
using String_Vector=DynamicVectorClass<std::string>;
void Clear_Strings(void* p){foundation::clear_string_vector(static_cast<String_Vector*>(p));}
void* Delete_Strings(void* p,std::uint32_t flags){Guard guard;Clear_Strings(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* Delete_Hashes(void* p,std::uint32_t flags){Guard guard;foundation::free_dynamic_vector_storage(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void Install(Black_Market_Item& item){
 static void* table[]={reinterpret_cast<void*>(&Delete_Black_Market_Item)};
 static void* strings[]={reinterpret_cast<void*>(&Delete_Strings)};static void* hashes[]={reinterpret_cast<void*>(&Delete_Hashes)};
 item.Table=table;item.Ability_Names.VTable=strings;item.Unit_Names.VTable=strings;item.Ability_Hashes.VTable=hashes;
}
void Tidy(Black_Market_Item& item,bool faction=true){
 Clear_Strings(&item.Unit_Names);Clear_Strings(&item.Ability_Names);foundation::free_dynamic_vector_storage(&item.Ability_Hashes);
 game_stl::Tidy(&item.Localized_Description);game_stl::Tidy(&item.Localized_Name);game_stl::Tidy(&item.Icon);
 if(faction)foundation::Destroy_Named_Reference(&item.Faction,foundation::Named_Reference_Kind::Faction);
 game_stl::Tidy(&item.Name);
}
void Clear(Black_Market_List& list){
 auto count=list.ActiveCount;list.ActiveCount=0;
 // Native child teardown allocates nothing. The guard keeps this published storage stable.
 for(int i=count;i>0;--i){auto* item=list.Vector[i-1];list.Vector[i-1]=nullptr;if(item){Tidy(*item);foundation::Deallocate_Sized(item,sizeof(*item));}}
}
void Destroy(Black_Market_List& list){Clear(list);foundation::free_dynamic_vector_storage(&list);}
void* Delete_List(void* self,std::uint32_t flags){Guard guard;Destroy(*static_cast<Black_Market_List*>(self));if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;}
void Install(Black_Market_List& list){static void* table[]={reinterpret_cast<void*>(&Delete_List)};list.VTable=table;}
struct Cursor{engine_xml::Document& Doc;engine_xml::Node* Selected;int Depth;explicit Cursor(engine_xml::Document& d):Doc(d),Selected(d.Selected),Depth(depth){}~Cursor(){Doc.Selected=Selected;depth=Depth;}};
void Append_Hashes(Black_Market_Item& item){
 for(int i=0;i<item.Ability_Names.ActiveCount;++i){const auto& name=item.Ability_Names.Vector[i];auto hash=game::crc32_bytes(name.c_str(),static_cast<std::uint32_t>(name.Size),0);auto& v=item.Ability_Hashes;
  if(v.ActiveCount>=v.VectorMax){auto capacity=static_cast<int>(v.VectorMax);auto growth=std::max(capacity/10,10);if(capacity>0x7fffffff-growth)throw std::length_error("Black Market hash vector too long");foundation::set_dword_vector_capacity(&v,capacity+growth,0,1);}
  v.Vector[v.ActiveCount++]=hash;
 }
}
void Parse(Black_Market_Item& item,engine_xml::Document* doc){
 if(doc){
  if(!depth){std::string name;engine_xml::Lookup(doc,"Name",&name);leaf::Assign_String_TA(&item.Name,name.c_str(),name.size());item.Name_CRC=game::crc32_bytes(name.c_str(),static_cast<std::uint32_t>(name.size()),0);}
  for(;;){std::string key,value;engine_xml::Name(doc,&key);engine_xml::Text(doc,&value);
   if(!value.empty()&&(key.size()>=256||!statics::Script_Dispatch_Thunk<0x140a41ed0,0x300,12>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(&item),reinterpret_cast<std::uint64_t>(doc),false)))
    Debug_Printf("Warning: BlackMarketItem::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",key.c_str(),item.Name.c_str());
   if(engine_xml::Has_Children(doc)){auto result=engine_xml::Enter(doc);if(static_cast<std::int32_t>(result)>=0&&result!=1){++depth;Parse(item,doc);engine_xml::Leave(doc);--depth;}}
   if(depth<=0||engine_xml::Next(doc)!=0)break;
  }
 }
 // Recovered behavior: every recursive return appends all accumulated ability hashes.
 Append_Hashes(item);
}
void Construct(Black_Market_Item& item,void* cursor){
 item={};Install(item);for(auto* text:{&item.Name,&item.Icon,&item.Localized_Name,&item.Localized_Description,&item.Faction.Name})text->Capacity=15;item.Tech_Level=1;
 // Safety default, not recovered constructor behavior: original tutorial fields are indeterminate.
 item.Tutorial_Tech_Level=0;item.Tutorial_Base_Cost=0;bool faction=false;
 try{foundation::Construct_Named_Reference(&item.Faction,foundation::Named_Reference_Kind::Faction);faction=true;if(cursor){auto& doc=*static_cast<engine_xml::Document*>(cursor);Cursor restore(doc);Parse(item,&doc);}else Parse(item,nullptr);}
 catch(...){Tidy(item,faction);throw;}
}
struct Pending{Black_Market_Item* Value;~Pending(){if(Value){Tidy(*Value);foundation::Deallocate_Sized(Value,sizeof(*Value));}}};
}
Black_Market_List& Black_Market_Items(){
 if(busy)throw std::logic_error("Reentrant Black Market list access");if(ready)return items;Guard guard;
 // Registry exit cleanup must be registered before the list that contains its references.
 (void)foundation::Named_References(foundation::Named_Reference_Kind::Faction);items={};Install(items);
 if(!registered){if(std::atexit(Shutdown_Black_Market_Items))throw std::runtime_error("Black Market exit registration failed");registered=true;}ready=true;return items;
}
void Construct_Black_Market_List(Black_Market_List& list){Guard guard;list={};Install(list);}
void Clear_Black_Market_Items(Black_Market_List& list){Guard guard;Clear(list);}
void Destroy_Black_Market_List(Black_Market_List& list){Guard guard;Destroy(list);Install(list);}
void Shutdown_Black_Market_Items(){if(busy||!ready)return;Guard guard;auto pending=items;items={};ready=false;Destroy(pending);}
void* Construct_Black_Market_Item(void* storage,void* cursor){Guard guard;Construct(*static_cast<Black_Market_Item*>(storage),cursor);return storage;}
void Destroy_Black_Market_Item(void* raw){Guard guard;Tidy(*static_cast<Black_Market_Item*>(raw));}
void* Delete_Black_Market_Item(void* raw,std::uint32_t flags){Guard guard;Tidy(*static_cast<Black_Market_Item*>(raw));if(flags&1)foundation::Deallocate_Sized(raw,sizeof(Black_Market_Item));return raw;}
void Parse_Black_Market_Item(void* raw,void* cursor){Guard guard;auto& item=*static_cast<Black_Market_Item*>(raw);if(cursor){auto& doc=*static_cast<engine_xml::Document*>(cursor);Cursor restore(doc);Parse(item,&doc);}else Parse(item,nullptr);}
int Black_Market_Parse_Depth()noexcept{return depth;}
bool Load_Black_Market_Items(Black_Market_List& list,const game_stl::String& filename){Guard guard;std::string path="./Data/XML/";path+=filename.c_str();
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0){Debug_Printf("Error: Can't create Black Market entries from %s\n",path.c_str());return false;}
 do{auto* raw=static_cast<Black_Market_Item*>(foundation::Allocate(sizeof(Black_Market_Item)));try{Construct(*raw,&doc.Value);}catch(...){foundation::Deallocate_Sized(raw,sizeof(*raw));throw;}Pending pending{raw};
  if(list.ActiveCount>=list.VectorMax){auto capacity=static_cast<int>(list.VectorMax);auto growth=std::max(capacity/10,10);if(capacity>0x7fffffff-growth)throw std::length_error("Black Market list too long");leaf::Resize_Pointer_Vector_BV(&list,capacity+growth,0,1);}
  list.Vector[list.ActiveCount++]=pending.Value;pending.Value=nullptr;
 }while(engine_xml::Next(&doc.Value)==0);
 foundation::Resolve_Primary_Faction_References();return true;
}
void* Find_Black_Market_Item(Black_Market_List& list,std::uint32_t key){return leaf::Find_Entry_By_Key_B8_AX(&list,static_cast<std::int32_t>(key));}
void* Black_Market_Item_At(void* self,std::int32_t index){return static_cast<Black_Market_List*>(self)->Vector[index];}
REIMPL_REPLACE(0x14048f420,(+[](void* self){Destroy_Black_Market_List(*static_cast<Black_Market_List*>(self));}));
REIMPL_REPLACE(0x14048f490,Delete_List);
REIMPL_REPLACE(0x1405b00d0,Delete_Black_Market_Item);
REIMPL_REPLACE(0x14048f5a0,Black_Market_Item_At);
}
