#include "asset_registration.hpp"
#include "lens_flare_database.hpp"
#include "lens_flare.hpp"
#include "asset_loading.hpp"
#include "asset_manager_state.hpp"
#include "game/xml/document.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
Lens_Flare_Database database;
bool busy=false,registered=false;
foundation::IdentityNode* failed_releases=nullptr;
struct Guard{Guard(){if(busy||Lens_Flare_Operation_Active())throw std::logic_error("Reentrant lens flare database operation");busy=true;}~Guard(){busy=false;}};
struct Free{void operator()(char* p)const noexcept{foundation::Deallocate(p);}};
struct Release{void operator()(Lens_Flare* p)const{if(p)p->Release();}};
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
void Ensure(){if(database.Map.sentinel)return;foundation::IdentityMap pending{};foundation::Initialize_Identity_Map(&pending);
 try{if(!registered){if(std::atexit(Shutdown_Lens_Flares))throw std::runtime_error("Lens flare exit registration failed");registered=true;}}
 catch(...){foundation::Destroy_Identity_Map(&pending);throw;}database.Map=pending;
}
foundation::IdentityNode* Find(const char* name){
 if(!database.Map.sentinel||!name)return nullptr;
 // The original stores temporary name.c_str() pointers, hashes text, and
 // compares pointer identities. Intern exact names to durable identities here;
 // generic NI insertion continues to compare pointer values as recovered.
 for(auto* node=database.Map.sentinel->next;node!=database.Map.sentinel;node=node->next)if(!std::strcmp(reinterpret_cast<const char*>(node->key),name))return node;return nullptr;
}
foundation::IdentityNode* Detach(foundation::IdentityMap& map){if(!map.sentinel||!map.count)return nullptr;auto* node=map.sentinel->next;map.sentinel->previous->next=nullptr;map.sentinel->next=map.sentinel->previous=map.sentinel;map.count=0;for(auto* b=map.buckets;b!=map.buckets_end;++b)*b={map.sentinel,map.sentinel};return node;}
void Free_Nodes(foundation::IdentityNode* node){
 auto* retry=failed_releases;failed_releases=nullptr;if(retry){auto* last=retry;while(last->next)last=last->next;last->next=node;node=retry;}std::exception_ptr error;
 while(node){auto* next=node->next;bool released=true;try{if(node->value)Release_Owned_Render_Reference(reinterpret_cast<RefCountClass*>(node->value));}catch(...){released=false;if(!error)error=std::current_exception();}
  if(released){foundation::Deallocate(reinterpret_cast<void*>(node->key));foundation::Deallocate(node);}else{node->next=failed_releases;failed_releases=node;}node=next;
 }if(error)std::rethrow_exception(error);
}
}
Lens_Flare_Database& Lens_Flares(){Guard guard;Ensure();return database;}
const Lens_Flare_Database* Peek_Lens_Flares()noexcept{return database.Map.sentinel?&database:nullptr;}
Lens_Flare* Find_Lens_Flare(const char* name){Guard guard;Ensure();auto* node=Find(name);return node?reinterpret_cast<Lens_Flare*>(node->value):nullptr;}
void Clear_Lens_Flares(){Guard guard;Free_Nodes(Detach(database.Map));}
void Shutdown_Lens_Flares(){if(busy||Lens_Flare_Operation_Active())return;Guard guard;auto map=database.Map;database.Map={};std::string filename;filename.swap(database.Filename);database.Loaded=false;database.Generation=0;
 auto* nodes=Detach(map);std::exception_ptr error;try{Free_Nodes(nodes);}catch(...){error=std::current_exception();}if(map.sentinel)foundation::Destroy_Identity_Map(&map);if(error)std::rethrow_exception(error);
}
bool Load_Lens_Flares(const char* filename){Guard guard;Ensure();if(!filename)return false;std::string path(filename);Document doc;if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0)return false;
 do{auto* entry=doc.Value.Selected;if(entry&&entry->Name&&!std::strcmp(entry->Name,"LensFlare")&&engine_xml::Has_Children(&doc.Value)){
  std::string name;engine_xml::Lookup(&doc.Value,"Name",&name);auto* node=Find(name.c_str());Lens_Flare* resource=node?reinterpret_cast<Lens_Flare*>(node->value):nullptr;
  if(!node){auto pending=std::make_unique<Lens_Flare>();pending->Flare_Name=name;std::unique_ptr<char,Free> key(static_cast<char*>(foundation::Allocate(name.size()+1)));std::memcpy(key.get(),name.c_str(),name.size()+1);
   auto* assets=static_cast<Asset_Manager*>(*Asset_Manager_Storage());if(!assets)throw std::runtime_error("Lens flare requires an asset manager");Asset_Registration registration(*assets);registration.Reserve_Renderable();
   pending->AddRef();std::unique_ptr<Lens_Flare,Release> retained(pending.release());std::uint64_t pair[]{reinterpret_cast<std::uint64_t>(key.get()),reinterpret_cast<std::uint64_t>(retained.get())};foundation::IdentityInsertResult inserted{};
   leaf::Insert_Flare_NI(&database.Map,&inserted,pair);key.release();resource=retained.get();registration.Add_Renderable(resource);
  }
  engine_xml::Enter(&doc.Value);Parse_Lens_Flare(resource,&doc.Value);doc.Value.Selected=entry;
 }}while(engine_xml::Next(&doc.Value)==0);
 database.Filename.swap(path);++database.Generation;database.Loaded=true;return true;
}
}
