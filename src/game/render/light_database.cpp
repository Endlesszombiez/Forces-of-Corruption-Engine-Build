#include "light_database.hpp"
#include "light_source.hpp"
#include "light_shadow.hpp"
#include "terrain_shadow.hpp"
#include "terrain_shadow_resources.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/xml/document.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/core/debug.hpp"
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <stdexcept>
namespace game {std::uint32_t crc32_words(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::graphics {
namespace {
Light_Database database;
bool busy=false,registered=false;
foundation::UInt32PointerNode* failed_releases=nullptr;
struct Guard {Guard(){if(busy)throw std::logic_error("Reentrant light database operation");busy=true;}~Guard(){busy=false;}};
struct Release {void operator()(Light_Source* light)const{if(light)light->Release();}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Cursor {engine_xml::Document& Doc;engine_xml::Node* Selected;explicit Cursor(engine_xml::Document& d):Doc(d),Selected(d.Selected){}~Cursor(){Doc.Selected=Selected;}};
template<class F>F Slot(void* p,unsigned n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
void Free_Nodes(foundation::UInt32PointerNode* node){
 // A throwing render resource may restore its own reference. Keep that owned
 // reference reachable and retry on the next explicit clear/shutdown.
 auto* retry=failed_releases;failed_releases=nullptr;
 if(retry){auto* tail=retry;while(tail->Next)tail=tail->Next;tail->Next=node;node=retry;}
 std::exception_ptr error;
 while(node){auto* next=node->Next;auto* light=reinterpret_cast<RefCountClass*>(node->Value);bool released=true;
  try{if(light)Release_Owned_Render_Reference(light);}catch(...){released=false;if(!error)error=std::current_exception();}
  if(released)foundation::Deallocate(node);else{node->Next=failed_releases;failed_releases=node;}
  node=next;
 }if(error)std::rethrow_exception(error);
}
foundation::UInt32PointerNode* Detach(foundation::UInt32PointerMap& map){
 if(!map.Head||!map.Count)return nullptr;auto* first=map.Head->Next;map.Head->Prev->Next=nullptr;map.Head->Next=map.Head->Prev=map.Head;map.Count=0;
 for(auto* b=map.Buckets;b!=map.BucketsEnd;++b)*b={map.Head,map.Head};return first;
}
void Ensure(){if(database.Map.Head)return;foundation::UInt32PointerMap pending{};foundation::Initialize_UInt32_Pointer_Map(&pending);
 try{if(!registered){if(std::atexit(Shutdown_Light_Types))throw std::runtime_error("Light database exit registration failed");registered=true;}}
 catch(...){foundation::Destroy_UInt32_Pointer_Map(&pending);throw;}database.Map=pending;
}
void Enable_Shadow(Light_Source& light,bool enabled){
 if(enabled){if(light.Shadow)return;auto shadow=std::make_unique<Terrain_Shadow_Blob>();shadow->AddRef();shadow->Resource=1;light.Shadow=shadow.release();
  try{light.Refresh_Shadow();if(auto* scene=Find_Renderable_Scene(&light))if(auto* terrain=*reinterpret_cast<void**>(reinterpret_cast<std::byte*>(scene)+0x208))Attach_Terrain_Shadow(terrain,light.Shadow);}
  catch(...){light.Release_Shadow();throw;}
 }else light.Release_Shadow();
}
struct Parsed {float Color[4]{1,1,1,1},Range[4]{40,20,1,1},Other[4]{1,1,1,1},Shadow=0;};
static_assert(sizeof(Parsed)==0x34);
void Parse(Light_Source& light,engine_xml::Document* cursor){
 Parsed parsed;
 if(cursor){Cursor restore(*cursor);do{
  std::string name,text;engine_xml::Name(cursor,&name);engine_xml::Text(cursor,&text);
  if(!text.empty()&&(name.size()>=256||!statics::Script_Dispatch_Thunk<0x140a40570,0x230,9>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&name),reinterpret_cast<std::uint64_t>(&text),reinterpret_cast<std::uint64_t>(&parsed),reinterpret_cast<std::uint64_t>(cursor),false)))
   Debug_Printf("Warning: LightTypeManager::Parse_Database_Entry() - Unprocessed entry '%s'.\n",name.c_str());
 }while(engine_xml::Next(cursor)==0);}
 light.Color[0]=parsed.Color[1];light.Color[1]=parsed.Color[2];light.Color[2]=parsed.Color[3];light.Intensity=parsed.Color[0];
 light.Outer_Radius=parsed.Range[0];light.Inner_Radius=parsed.Range[1];light.Fade_Remaining=parsed.Range[2];light.Fade_Duration=parsed.Range[3];
 // Original parses Other (Blob_Color/Blob_Intensity) without applying it.
 Enable_Shadow(light,parsed.Shadow>0);light.Shadow_Size=parsed.Shadow>0?parsed.Shadow:0;Update_Light_Shadow(&light);
}
}
Light_Database& Light_Types(){if(busy)throw std::logic_error("Reentrant light database access");Guard guard;Ensure();return database;}
const Light_Database* Peek_Light_Types()noexcept{return database.Map.Head?&database:nullptr;}
void Clear_Light_Types(){Guard guard;Free_Nodes(Detach(database.Map));}
void Shutdown_Light_Types(){if(busy)return;Guard guard;auto map=database.Map;database.Map={};database.Loaded=false;database.Generation=0;std::string filename;filename.swap(database.Filename);
 auto* nodes=Detach(map);std::exception_ptr error;try{Free_Nodes(nodes);}catch(...){error=std::current_exception();}if(map.Head)foundation::Destroy_UInt32_Pointer_Map(&map);if(error)std::rethrow_exception(error);
}
void* Find_Light_Type(const char* name){Guard guard;Ensure();if(!name)return nullptr;auto* node=foundation::Find_UInt32_Pointer_Map(&database.Map,game::crc32_words(name,static_cast<std::uint32_t>(std::strlen(name)),0));return node?reinterpret_cast<void*>(node->Value):nullptr;}
void Parse_Light_Type(void* light,void* cursor){if(!light)throw std::invalid_argument("Null light definition");Guard guard;Parse(*static_cast<Light_Source*>(light),static_cast<engine_xml::Document*>(cursor));}
bool Load_Light_Types(const char* filename){Guard guard;Ensure();if(!filename)return false;std::string path(filename);Document doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0){Debug_Printf("Error: Can't create database data from file %s\n",path.c_str());return false;}
 do{auto* entry=doc.Value.Selected;if(entry&&entry->Name&&!std::strcmp(entry->Name,"LightSource")&&engine_xml::Has_Children(&doc.Value)){
  std::string name;engine_xml::Lookup(&doc.Value,"Name",&name);const auto key=game::crc32_words(name.c_str(),static_cast<std::uint32_t>(name.size()),0);
  auto* node=foundation::Find_UInt32_Pointer_Map(&database.Map,key);Light_Source* light=node?reinterpret_cast<Light_Source*>(node->Value):nullptr;
  if(!node){auto pending=std::make_unique<Light_Source>();pending->Light_Name=name;
   pending->AddRef();std::unique_ptr<Light_Source,Release> retained(pending.release());
   struct Entry{std::uint32_t Key,Padding;void* Light;}value{key,0,retained.get()};foundation::UInt32PointerResult inserted{};
   leaf::Insert_Light_Entry_NE(&database.Map,&inserted,&value);light=retained.get();
  }
  Cursor restore(doc.Value);engine_xml::Enter(&doc.Value);Parse(*light,&doc.Value);
 }}while(engine_xml::Next(&doc.Value)==0);
 database.Filename.swap(path);++database.Generation;database.Loaded=true;return true;
}
}
