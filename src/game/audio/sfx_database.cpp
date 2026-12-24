#include "game/audio/animation_database.hpp"
#include "sfx_database.hpp"
#include "sfx_definition.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "core/hook.hpp"
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace audio {
namespace {
using Links=foundation::StringTreeLinks;
struct FileNode {Links Link;std::uint32_t CRC,Padding;game_stl::String Name;std::uint64_t Timestamp;};
struct ListNode {game_stl::ListNode Link;game_stl::String Name;std::uint64_t Timestamp;};
static_assert(sizeof(FileNode)==0x50 && offsetof(FileNode,Name)==0x28);
static_assert(sizeof(ListNode)==0x38 && offsetof(ListNode,Timestamp)==0x30);
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct DeleteDefinition {void operator()(SFXDefinition* p)const noexcept{if(p){leaf::Destroy_Named_Sound_Owner_KS(p);foundation::Deallocate_Sized(p,sizeof(*p));}}};
using DefinitionOwner=std::unique_ptr<SFXDefinition,DeleteDefinition>;
struct Change {std::uint32_t Key;SFXDefinition* Final;DefinitionOwner Parsed;};
// This owner contains no automatic SFXDefinition: its embedded reference is
// constructed exactly once by the registered production constructor.
DefinitionOwner Parse(engine_xml::Document& doc,SoundManagerStorage& presets,std::int32_t id){
 std::unique_ptr<void,Free> raw(foundation::Allocate(sizeof(SFXDefinition)));
 auto* value=static_cast<SFXDefinition*>(leaf::Construct_SFX_Definition_VR(raw.get(),&doc,&presets,id));
 raw.release();return DefinitionOwner(value);
}
void Assign(game_stl::String& out,const std::string& text){
 game_stl::String fresh{};game_stl::Construct_Empty(&fresh);
 if(text.size()>15){fresh.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(text.size()+1));fresh.Capacity=text.size();}
 std::memcpy(const_cast<char*>(fresh.c_str()),text.c_str(),text.size()+1);fresh.Size=text.size();
 std::swap(out,fresh);game_stl::Tidy(&fresh);
}
std::string Text(const game_stl::String& text){return {text.c_str(),static_cast<std::size_t>(text.Size)};}
std::uint32_t Crc(const std::string& s){return game::crc32_bytes(s.data(),static_cast<std::uint32_t>(s.size()),0);}
std::uint32_t NameHash(const char* name) noexcept {
 // One-character CRT uppercase retains the lookup's locale semantics without
 // allocating scratch during reference publication or cleanup.
 std::uint32_t hash=0;for(;*name;++name){char c[2]={*name,0};foundation::Uppercase(c);hash=game::crc32_bytes(c,1,hash);}return hash;
}
void Put(foundation::UInt32PointerMap& map,std::uint32_t key,SFXDefinition* value){
 struct Pair {std::uint32_t Key,Padding;std::uint64_t Value;} pair{key,0,reinterpret_cast<std::uint64_t>(value)};
 foundation::UInt32PointerResult result{};leaf::Insert_Unsigned_Qword_NG(&map,&result,&pair);result.Node->Value=pair.Value;
}
void AddList(SoundManagerStorage& stage,const std::string& name,std::uint64_t stamp){
 std::unique_ptr<ListNode,Free> node(static_cast<ListNode*>(foundation::Allocate(sizeof(ListNode))));
 game_stl::Construct_Empty(&node->Name);Assign(node->Name,name);node->Timestamp=stamp;
 auto* head=stage.FileList.Head;node->Link={head,head->Prev};head->Prev->Next=&node->Link;head->Prev=&node->Link;
 ++stage.FileList.Count;node.release();
}
void AddFile(SoundManagerStorage& stage,std::uint32_t crc,const std::string& name,std::uint64_t stamp){
 auto* head=stage.Files.Head;auto* walk=head->Parent;auto* parent=head;std::uint32_t side=0;
 while(!walk->IsNil){auto* file=reinterpret_cast<FileNode*>(walk);if(crc==file->CRC){Assign(file->Name,name);file->Timestamp=stamp;return;}parent=walk;side=crc<file->CRC;walk=side?walk->Left:walk->Right;}
 std::unique_ptr<FileNode,Free> node(static_cast<FileNode*>(foundation::Allocate(sizeof(FileNode))));
 game_stl::Construct_Empty(&node->Name);Assign(node->Name,name);node->Timestamp=stamp;node->CRC=crc;
 node->Link={head,head,head,0,0,{}};struct Position {Links* Parent;std::uint32_t Side;} position{parent,side};
 leaf::Insert_Tree_Node_QI(&stage.Files,&position,node.get());node.release();
}
void CopyFiles(SoundManagerStorage& stage,Links* node){if(node->IsNil)return;CopyFiles(stage,node->Left);auto* file=reinterpret_cast<FileNode*>(node);AddFile(stage,file->CRC,Text(file->Name),file->Timestamp);CopyFiles(stage,node->Right);}
struct Stage {
 SoundManagerStorage Storage{};std::vector<Change> Changes;std::vector<void*> Definitions;
 explicit Stage(SoundManagerStorage& target){Initialize_Sound_Manager_Storage(&Storage);try{
  for(auto* p=target.Resources.Head->Next;p!=target.Resources.Head;p=p->Next)Put(Storage.Resources,p->Key,reinterpret_cast<SFXDefinition*>(p->Value));
  if(target.Definitions.First)Definitions.assign(target.Definitions.First,target.Definitions.Last);
 }catch(...){Destroy_Sound_Manager_Storage(&Storage);throw;}}
 ~Stage(){Destroy_Sound_Manager_Storage(&Storage);}
};
void FinalArrays(Stage& stage,const SoundManagerStorage& target){
 auto& storage=stage.Storage;const auto count=stage.Definitions.size();
 if(count>static_cast<std::size_t>((std::numeric_limits<std::int32_t>::max)()))throw std::length_error("SFX definition count");
 if(count){auto* pointers=static_cast<void**>(game_stl::Allocate_Bytes(count*sizeof(void*)));std::memcpy(pointers,stage.Definitions.data(),count*sizeof(void*));storage.Definitions={pointers,pointers+count,pointers+count};
  auto* bytes=static_cast<unsigned char*>(game_stl::Allocate_Bytes(count*12));storage.Pending={bytes,bytes+count*12,bytes+count*12};std::memset(bytes,0,count*12);
  const auto prior=target.Pending.First?static_cast<std::size_t>(target.Pending.Last-target.Pending.First):0;
  if(prior>count*12)throw std::logic_error("SFX sequence state exceeds definition vector");if(prior)std::memcpy(bytes,target.Pending.First,prior);
 }
}
}
bool Load_SFX_Database(SoundManagerStorage& target,const game_stl::String& filename,bool update){
 // Copy before touching any state; production reload may pass target.Name.
 const auto manifest=Text(filename);Stage stage(target);auto& storage=stage.Storage;Assign(storage.Name,manifest);
 if(update){CopyFiles(storage,target.Files.Head->Parent);auto* head=target.FileList.Head;for(auto* link=head->Next;link!=head;link=link->Next){const auto& file=*reinterpret_cast<const ListNode*>(link);AddList(storage,Text(file.Name),file.Timestamp);}}
 else {Document list;if(engine_xml::Load(list.Value,manifest,true))return false;
  const auto& children=list.Value.Root->Children;for(int i=0;i<children.ActiveCount;++i){const std::string name=children.Vector[i]->Text?children.Vector[i]->Text:"";const auto path=std::string(".\\Data\\XML\\")+name;FileClass file(path);
   if(!file.Open(FILE_ACCESS_READ,false)){std::fprintf(stderr,"Missing SFX definition file %s\n",path.c_str());continue;}
   const auto stamp=file.Get_Date_Time();AddFile(storage,Crc(name),name,stamp);AddList(storage,name,stamp);
  }
 }
 auto* head=storage.FileList.Head;
 for(auto* link=head->Next;link!=head;link=link->Next){auto& entry=*reinterpret_cast<ListNode*>(link);const auto path=std::string(".\\Data\\XML\\")+Text(entry.Name);std::uint64_t stamp=entry.Timestamp;
  if(update){FileClass file(path);if(!file.Open(FILE_ACCESS_READ,false))continue;stamp=file.Get_Date_Time();if(stamp<=entry.Timestamp)continue;}
  Document doc;if(engine_xml::Load(doc.Value,path,true))return false;
  const auto& nodes=doc.Value.Root->Children;
  for(int i=0;i<nodes.ActiveCount;++i){doc.Value.Selected=nodes.Vector[i];const char* name="";const auto& attributes=nodes.Vector[i]->Attributes;
   for(int j=0;j<attributes.ActiveCount;++j)if(std::strcmp(attributes.Vector[j].Key,"Name")==0){name=attributes.Vector[j].Value;break;}
   const auto key=NameHash(name);auto* found=foundation::Find_UInt32_Pointer_Map(&storage.Resources,key);
   auto* prior=found?reinterpret_cast<SFXDefinition*>(found->Value):nullptr;
   if(stage.Definitions.size()>=static_cast<std::size_t>((std::numeric_limits<std::int32_t>::max)()))throw std::length_error("SFX definition count");
   auto parsed=Parse(doc.Value,storage,prior?prior->Id:static_cast<std::int32_t>(stage.Definitions.size()));
   if(prior && !update){std::fprintf(stderr,"Duplicate SFX event %s\n",name);continue;}
   auto change=stage.Changes.begin();for(;change!=stage.Changes.end();++change)if(change->Key==key)break;
   if(change!=stage.Changes.end()){Exchange_SFX_Definitions(*change->Parsed,*parsed);}
   else {auto* final=prior?prior:parsed.get();stage.Changes.push_back({key,final,std::move(parsed)});if(!prior)stage.Definitions.push_back(final);Put(storage.Resources,key,stage.Changes.back().Parsed.get());}
  }
  entry.Timestamp=stamp;
 }
 FinalArrays(stage,target);
 // All allocations and parsing precede this point. Exchange only owned contents:
 // active events and reference registrations retain their object addresses.
 for(auto& change:stage.Changes){if(change.Final!=change.Parsed.get())Exchange_SFX_Definitions(*change.Final,*change.Parsed);else change.Parsed.release();
  foundation::Find_UInt32_Pointer_Map(&storage.Resources,change.Key)->Value=reinterpret_cast<std::uint64_t>(change.Final);
 }
 using std::swap;swap(target.Resources,storage.Resources);swap(target.Definitions,storage.Definitions);swap(target.Pending,storage.Pending);swap(target.Files,storage.Files);swap(target.FileList,storage.FileList);swap(target.Name,storage.Name);
 target.Enabled=1;if(!update){target.Counter=0;target.Flag=0;}return true;
}
std::uint32_t Reload_SFX_Database(void* raw){auto& manager=*static_cast<SoundManagerStorage*>(raw);return Load_SFX_Database(manager,manager.Name,true);}
void Resolve_SFX_References(SoundManagerStorage& manager) noexcept {
 auto* references=Sound_References();for(int i=0;i<references->ActiveCount;++i){auto* reference=references->Vector[i];if(!reference->Name)continue;
  auto* node=foundation::Compare_Case_Insensitive(reference->Name,"None")==0?nullptr:foundation::Find_UInt32_Pointer_Map(&manager.Resources,NameHash(reference->Name));reference->Event=node?reinterpret_cast<void*>(node->Value):nullptr;
 }
}
void Clear_SFX_Database_Definitions(SoundManagerStorage& manager) noexcept {
 Clear_Animation_SFX_Borrows(manager);
 auto* references=Sound_References();for(int i=0;i<references->ActiveCount;++i){auto* reference=references->Vector[i];if(!reference->Event)continue;
  for(auto* node=manager.Resources.Head->Next;node!=manager.Resources.Head;node=node->Next)if(reinterpret_cast<void*>(node->Value)==reference->Event){reference->Event=nullptr;break;}
 }
 for(auto* node=manager.Resources.Head->Next;node!=manager.Resources.Head;node=node->Next)DeleteDefinition{}(reinterpret_cast<SFXDefinition*>(node->Value));
 foundation::Clear_UInt32_Pointer_Map(&manager.Resources);manager.Definitions.Last=manager.Definitions.First;manager.Pending.Last=manager.Pending.First;
}
}
namespace leaf {bool Load_SFX_Event_Database_WU(void* raw,const void* filename,std::uint8_t update){return audio::Load_SFX_Database(*static_cast<audio::SoundManagerStorage*>(raw),*static_cast<const game_stl::String*>(filename),update!=0);}}
REIMPL_REPLACE(0x1402d5df0,leaf::Load_SFX_Event_Database_WU);
REIMPL_REPLACE(0x1402d43f0,audio::Reload_SFX_Database);
