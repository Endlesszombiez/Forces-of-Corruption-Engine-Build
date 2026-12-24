#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "targeting_priority_manager.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace engine::ai {
namespace {
struct Weighted_Record {double Weight;std::uint64_t Key;foundation::Name_Reference Name;std::uint64_t Extra;};
static_assert(sizeof(Weighted_Record)==0x28);
using Weighted_Vector=game_stl::Vector<Weighted_Record>;
Weighted_Vector& Weighted(void* p){return *reinterpret_cast<Weighted_Vector*>(static_cast<char*>(p)+0x28);}
struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}explicit Text(const std::string& s):Text(){leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Index {Proposal_Manager Value{};Index(){try{Value.Names.Construct();}catch(...){Destroy_Proposal_Name_Index(Value.Names);throw;}}~Index(){Destroy_Proposal_Name_Index(Value.Names);}};
struct Files {game_stl::Vector<Priority_File> Value{};~Files(){for(auto* p=Value.First;p!=Value.Last;++p)game_stl::Tidy(&p->Name);game_stl::Free_Storage(&Value);}};
struct Delete {void operator()(Targeting_Priority_Record* p)const noexcept{if(p)leaf::Delete_Resource_Record_NT(p,1);}};
using Record=std::unique_ptr<Targeting_Priority_Record,Delete>;
Record New(const game_stl::String& name){auto* raw=static_cast<Targeting_Priority_Record*>(foundation::Allocate(0x88));try{Construct_Targeting_Priority_Record(raw,&name);}catch(...){foundation::Deallocate_Sized(raw,0x88);throw;}return Record(raw);}
void Copy_Weighted(Weighted_Vector& out,const Weighted_Vector& in){
 const auto count=in.First?in.size():0;if(!count)return;
 auto* storage=static_cast<Weighted_Record*>(game_stl::Allocate_Bytes(count*0x28));
 try{leaf::Copy_Record40_Range_QM(nullptr,in.First,in.Last,storage);}catch(...){game_stl::Deallocate_Bytes(storage,count*0x28);throw;}
 out={storage,storage+count,storage+count};
}
void Copy_Dwords(game_stl::Vector<std::uint32_t>& out,const game_stl::Vector<std::uint32_t>& in){const auto count=in.First?in.size():0;if(!count)return;auto* storage=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(count*4));std::memcpy(storage,in.First,count*4);out={storage,storage+count,storage+count};}
Record Clone(const Targeting_Priority_Record& source){
 auto record=New(source.Name);auto& p=*record;
 Copy_Weighted(Weighted(p.Weighted),Weighted(source.Weighted));foundation::Assign_Name_Reference_Vector(&p.Exclusions,&source.Exclusions);p.Exclusions.PendingClear=source.Exclusions.PendingClear;
 p.Category_Exclusions=source.Category_Exclusions;p.Property_Exclusions=source.Property_Exclusions;Copy_Dwords(p.Hardpoint_Priorities,source.Hardpoint_Priorities);Copy_Dwords(p.Hardpoint_Exclusions,source.Hardpoint_Exclusions);return record;
}
foundation::Converter_Names::Node* Find(foundation::Converter_Names& map,const game_stl::String& key){
 void* out[2]{};const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(0,reinterpret_cast<const std::string*>(&key)));
 auto* result=static_cast<void**>(leaf::Find_String_Hash_Position_KO(&map,out,&key,hash));return static_cast<foundation::Converter_Names::Node*>(result[1]);
}
void Add_File(Files& files,const game_stl::String& name,std::uint64_t timestamp){
 Priority_File record{};game_stl::Construct_Empty(&record.Name);record.Timestamp=timestamp;
 try{leaf::Copy_String_Construct(&record.Name,&name);if(files.Value.Last==files.Value.End)leaf::Insert_Named40_Move_SH(&files.Value,files.Value.Last,&record);
 else{*files.Value.Last=record;game_stl::Construct_Empty(&record.Name);++files.Value.Last;}}
 catch(...){game_stl::Tidy(&record.Name);throw;}game_stl::Tidy(&record.Name);
}
void Swap_Payload(Targeting_Priority_Record& live,Targeting_Priority_Record& staged) noexcept{
 std::swap(Weighted(live.Weighted),Weighted(staged.Weighted));
 // Registry owns each wrapper address;only its separately allocated entries move.
 std::swap(live.Exclusions.Entries,staged.Exclusions.Entries);std::swap(live.Exclusions.Count,staged.Exclusions.Count);std::swap(live.Exclusions.CapacityFlags,staged.Exclusions.CapacityFlags);std::swap(live.Exclusions.PendingClear,staged.Exclusions.PendingClear);
 std::swap(live.Category_Exclusions,staged.Category_Exclusions);std::swap(live.Property_Exclusions,staged.Property_Exclusions);std::swap(live.Hardpoint_Priorities,staged.Hardpoint_Priorities);std::swap(live.Hardpoint_Exclusions,staged.Hardpoint_Exclusions);
}
struct Staged_Record {Record Value;Targeting_Priority_Record* Live;foundation::Converter_Names::Node* Node;bool Dirty=false;};
std::string Path(const game_stl::String& name){return ".\\Data\\XML\\"+std::string(name.c_str(),name.Size);}
}
bool Load_Targeting_Priority_Database(Targeting_Priority_Manager& self,const game_stl::String& filename,bool reload){
 if(!filename.Size)return false;Text name(std::string(filename.c_str(),filename.Size));Files files;
 Debug_Printf("Creating targeting priority sets from XML database file %s...\n",name.Value.c_str());
 for(auto* p=self.Files.First;p!=self.Files.Last;++p)Add_File(files,p->Name,p->Timestamp);
 if(!reload){
  Document manifest;if(static_cast<std::int32_t>(engine_xml::Load(manifest.Value,name.Value.c_str(),true))<0)return false;
  do{std::string tag,text;engine_xml::Name(&manifest.Value,&tag);if(tag=="File"){
    engine_xml::Text(&manifest.Value,&text);Text entry(text);auto path=Path(entry.Value);FileClass file(path);
    if(!file.FileClass::Open(0,false)){Debug_Printf("Error: Unable to open listed XML file '%s'\n",path.c_str());return false;}
    Add_File(files,entry.Value,file.FileClass::Get_Date_Time());file.FileClass::Close();
   }
  }while(!engine_xml::Next(&manifest.Value));
 }
 std::vector<bool> selected;std::vector<std::uint64_t> timestamps;bool anyLoad=false;
 for(auto* file=files.Value.First;file!=files.Value.Last;++file){bool load=!reload;auto timestamp=file->Timestamp;
  if(reload){FileClass input(Path(file->Name));if(input.FileClass::Open(0,false)){const auto date=input.FileClass::Get_Date_Time();input.FileClass::Close();if(timestamp<date){timestamp=date;load=true;}}}
  selected.push_back(load);timestamps.push_back(timestamp);anyLoad|=load;
 }
 if(reload&&!anyLoad){std::swap(self.Filename,name.Value);return true;}
 Index index;std::vector<Staged_Record> records;
 for(auto* node=self.Base.Names.Head->Next;node!=self.Base.Names.Head;node=node->Next){
  auto* live=reinterpret_cast<Targeting_Priority_Record*>(node->Value);if(!live){Insert_Proposal_Value(&index.Value,&node->Key,nullptr);continue;}
  auto copy=Clone(*live);auto* p=copy.get();records.push_back({std::move(copy),live,nullptr});Insert_Proposal_Value(&index.Value,&node->Key,p);records.back().Node=Find(index.Value.Names,node->Key);
 }
 std::size_t fileIndex=0;
 for(auto* file=files.Value.First;file!=files.Value.Last;++file,++fileIndex){
  auto path=Path(file->Name);const auto timestamp=timestamps[fileIndex];const bool load=selected[fileIndex];
  if(!load)continue;Document document;
  if(static_cast<std::int32_t>(engine_xml::Load(document.Value,path,true))<0){Debug_Printf("Error: Can't create targeting priority sets from database file %s\n",path.c_str());continue;}
  do{
   std::string original;engine_xml::Lookup(&document.Value,"Name",&original);Text recordName(original);foundation::Uppercase(original.data());Text key(original);auto* node=Find(index.Value.Names,key.Value);Targeting_Priority_Record* object=node?reinterpret_cast<Targeting_Priority_Record*>(node->Value):nullptr;
   if(!object){auto record=New(recordName.Value);object=record.get();records.push_back({std::move(record),nullptr,nullptr});Insert_Proposal_Value(&index.Value,&key.Value,object);node=Find(index.Value.Names,key.Value);if(node&&!node->Value)node->Value=reinterpret_cast<std::uint64_t>(object);records.back().Node=node;}
   if(leaf::Parse_Child_Properties_KS(object,&document.Value))for(auto& staged:records)if(staged.Value.get()==object){staged.Dirty=true;break;}
  }while(!engine_xml::Next(&document.Value));file->Timestamp=timestamp;
 }
 // No allocation or conversion after this point. Record,Weighted and registered
 // vector-wrapper addresses survive reload;staged owners retire displaced buffers.
 for(auto& p:records){if(p.Live){if(p.Dirty)Swap_Payload(*p.Live,*p.Value);p.Node->Value=reinterpret_cast<std::uint64_t>(p.Live);}else p.Value.release();}
 std::swap(self.Base.Names,index.Value.Names);std::swap(self.Files,files.Value);std::swap(self.Filename,name.Value);return true;
}
}
